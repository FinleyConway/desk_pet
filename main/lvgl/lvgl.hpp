#pragma once

#include <lvgl.h>
#include <esp_lvgl_port.h>

#include "core/display.hpp"

class lvgl {
public:
    lvgl() = default;
    lvgl(const lvgl&) = delete;
    lvgl& operator=(const lvgl&) = delete;
    ~lvgl() { deinit(); }

public:
    void init(const display& display) {
        if (m_initialized) return;

        const lvgl_port_cfg_t port_cfg = ESP_LVGL_PORT_INIT_CONFIG();
        ESP_ERROR_CHECK(lvgl_port_init(&port_cfg));

        wait_until_ready();

        lvgl_port_display_cfg_t d = {};
        d.io_handle        = display.m_io;
        d.panel_handle     = display.m_panel;
        d.buffer_size      = display_info::draw_buffer_pixels;
        d.double_buffer    = true;
        d.hres             = display_info::width;
        d.vres             = display_info::height;
        d.monochrome       = false;
        d.flags.buff_dma   = true;
        d.flags.swap_bytes = true;
        m_disp = lvgl_port_add_disp(&d);
        ESP_ERROR_CHECK(m_disp ? ESP_OK : ESP_FAIL);

        lvgl_port_touch_cfg_t t = {};
        t.disp   = m_disp;
        t.handle = display.m_tp;
        m_touch  = lvgl_port_add_touch(&t);
        ESP_ERROR_CHECK(m_touch ? ESP_OK : ESP_FAIL);

        m_initialized = true;
    }

    void deinit() {
        if (!m_initialized) return;

        if (m_touch) {
            ESP_ERROR_CHECK(lvgl_port_remove_touch(m_touch));
            m_touch = nullptr;
        }

        if (m_disp) {
            lvgl_port_remove_disp(m_disp);  
            m_disp = nullptr;
        }

        ESP_ERROR_CHECK(lvgl_port_deinit()); 

        m_initialized = false;
    }

private:
    static void wait_until_ready() {
        // Up to ~1 s for the LVGL task (other core) to finish lv_init()
        for (int i = 0; i < 100 && !lv_is_initialized(); i++) {
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        vTaskDelay(pdMS_TO_TICKS(10));   // let the task reach its main loop
        ESP_ERROR_CHECK(lv_is_initialized() ? ESP_OK : ESP_ERR_TIMEOUT);
    }

private:
    lv_display_t* m_disp = nullptr;
    lv_indev_t* m_touch = nullptr;
    bool m_initialized = false;
};