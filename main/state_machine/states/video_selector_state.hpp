#pragma once

#include <string>
#include <string_view>

#include "lvgl/lvgl.hpp"
#include "state_machine/app_machine.hpp"

class video_selector_state {
private:
    using error_callback = void (*)(video_selector_state& v);

public:
    video_selector_state(app_machine& machine, hardware& hw, bool bad_video = false);

public:
    void init();

    void deinit();

private:
    static void on_entry_clicked(lv_event_t* e);

    void file_browser_refresh();

    void file_browser_create();

    static void on_retry_clicked(lv_event_t* e);

    void on_mount_retry();

    void error_popup_create();

    void error_popup_show(std::string_view message, error_callback on_retry);

    void error_popup_hide();

private:
    struct file_browser {
        lv_obj_t* list = nullptr;
        std::string directory = "/sd_card/videos";      
    };

    struct sd_error {
        lv_obj_t* container = nullptr;
        lv_obj_t* status_label = nullptr;
        error_callback error = nullptr;
    };

private:
    app_machine& m_machine;
    hardware& m_hw;

    bool m_bad_video = false;
    sd_error m_error;
    file_browser m_files;
    lvgl m_lvgl;
};