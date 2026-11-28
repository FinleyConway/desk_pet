#pragma once

#include <esp_log.h>
#include <driver/spi_master.h>
#include <driver/i2c_master.h>

#include <esp_lcd_panel_io.h>
#include <esp_lcd_panel_ops.h>
#include <esp_lcd_panel_st7789.h>
#include <esp_lcd_touch_cst816s.h>

#include "core/io/i2c_bus.hpp"
#include "core/io/pinout.hpp"

// https://github.com/waveshareteam/ESP32-S3-Touch-LCD-1.54/blob/main/examples/ESP32-S3-Touch-LCD-1.54-demo/ESP-IDF-5.5.1/05_lvgl_example/main/main.c

struct display_info {
    // screen dimensions
    static constexpr uint16_t width  = 240;
    static constexpr uint16_t height = 240;

    // spi/lcd
    static constexpr spi_host_device_t lcd_host = SPI2_HOST;
    static constexpr uint32_t pixel_clk_hz      = 40 * 1000 * 1000;
    static constexpr uint8_t  lcd_cmd_bits      = 8;
    static constexpr uint8_t  lcd_param_bits    = 8;
    static constexpr uint8_t  spi_queue_depth   = 10;

    // lvgl draw buffers
    static constexpr uint16_t draw_buffer_height = 50;
    static constexpr uint32_t draw_buffer_pixels = width * draw_buffer_height;
};

class display {
public:
    display() = default;
    display(const display &) = delete;
    display &operator=(const display &) = delete;

public:
    void init() {
        init_lcd();
        init_touch();
        set_backlight(true);
    }

    void set_backlight(bool on) {
        gpio_set_level(display_gpio::bl, on); 
    }

    void draw_pixels(uint8_t start_x, uint8_t start_y, uint8_t end_x, uint8_t end_y, const void* data) {
        esp_lcd_panel_draw_bitmap(m_panel, start_x, start_y, end_x, end_y, data);
    }

private:
    void init_lcd() {
        spi_bus_config_t bus = {};
        bus.sclk_io_num     = display_gpio::sck;
        bus.mosi_io_num     = display_gpio::mosi;
        bus.miso_io_num     = GPIO_NUM_NC;
        bus.quadwp_io_num   = GPIO_NUM_NC;
        bus.quadhd_io_num   = GPIO_NUM_NC;
        bus.max_transfer_sz = display_info::draw_buffer_pixels * sizeof(uint16_t);
        ESP_ERROR_CHECK(spi_bus_initialize(display_info::lcd_host, &bus, SPI_DMA_CH_AUTO));

        esp_lcd_panel_io_spi_config_t io_cfg = {};
        io_cfg.dc_gpio_num       = display_gpio::dc;
        io_cfg.cs_gpio_num       = display_gpio::cs;
        io_cfg.pclk_hz           = display_info::pixel_clk_hz;
        io_cfg.lcd_cmd_bits      = display_info::lcd_cmd_bits;
        io_cfg.lcd_param_bits    = display_info::lcd_param_bits;
        io_cfg.spi_mode          = 0;
        io_cfg.trans_queue_depth = display_info::spi_queue_depth;
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(
            (esp_lcd_spi_bus_handle_t)display_info::lcd_host,
            &io_cfg, &m_io)
        );

        esp_lcd_panel_dev_config_t panel_cfg = {};
        panel_cfg.reset_gpio_num = display_gpio::rst;
        panel_cfg.rgb_ele_order  = LCD_RGB_ELEMENT_ORDER_RGB;
        panel_cfg.bits_per_pixel = 16;
        ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(m_io, &panel_cfg, &m_panel));

        ESP_ERROR_CHECK(esp_lcd_panel_reset(m_panel));
        ESP_ERROR_CHECK(esp_lcd_panel_init(m_panel));
        ESP_ERROR_CHECK(esp_lcd_panel_invert_color(m_panel, true));
        ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(m_panel, true));

        gpio_reset_pin(display_gpio::bl);
        gpio_set_direction(display_gpio::bl, GPIO_MODE_OUTPUT);

        set_backlight(false);
    }

    void init_touch() {
        m_i2c_bus = i2c_bus::get();

        esp_lcd_panel_io_i2c_config_t io_cfg = {};
        io_cfg.dev_addr             = ESP_LCD_TOUCH_IO_I2C_CST816S_ADDRESS;
        io_cfg.control_phase_bytes  = 1;
        io_cfg.dc_bit_offset        = 0;
        io_cfg.lcd_cmd_bits         = 8;
        io_cfg.lcd_param_bits       = 0;
        io_cfg.flags.disable_control_phase = 1;
        io_cfg.scl_speed_hz         = i2c::hz;
        ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(m_i2c_bus, &io_cfg, &m_tp_io));

        esp_lcd_touch_config_t tp_cfg = {};
        tp_cfg.x_max        = display_info::width;
        tp_cfg.y_max        = display_info::height;
        tp_cfg.rst_gpio_num = touch_gpio::rst;
        tp_cfg.int_gpio_num = touch_gpio::intt;
        ESP_ERROR_CHECK(esp_lcd_touch_new_i2c_cst816s(m_tp_io, &tp_cfg, &m_tp));
    }

private:
    friend class lvgl;

    esp_lcd_panel_io_handle_t m_io = nullptr;
    esp_lcd_panel_handle_t m_panel = nullptr;
    i2c_master_bus_handle_t m_i2c_bus = nullptr;
    esp_lcd_panel_io_handle_t m_tp_io = nullptr;
    esp_lcd_touch_handle_t m_tp = nullptr;
};