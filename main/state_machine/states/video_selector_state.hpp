#pragma once

#include <string>

#include "lvgl/lvgl.hpp"
#include "state_machine/app_machine.hpp"

class video_selector_state {
public:
    video_selector_state(app_machine& machine, hardware& hw);

public:
    void init();

    void deinit();

private:
    static void on_entry_clicked(lv_event_t* e);

    void file_browser_refresh();

    void file_browser_create();

    static void on_mount_retry(lv_event_t* e);

    void error_popup_create();

    void error_popup_show();

    void error_popup_hide();

private:
    struct file_browser {
        lv_obj_t* list = nullptr;
        std::string directory = "/sd_card/videos";      
    };

    struct sd_error {
        lv_obj_t* container = nullptr;
        lv_obj_t* status_label = nullptr;
    };

private:
    app_machine& m_machine;
    hardware& m_hw;

    sd_error m_error;
    file_browser m_files;
    lvgl m_lvgl;
};