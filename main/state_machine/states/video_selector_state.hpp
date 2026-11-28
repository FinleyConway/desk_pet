#pragma once

#include <atomic>
#include <string>
#include <string_view>

#include "lvgl/lvgl.hpp"
#include "lvgl/lvgl_lock.hpp"
#include "state_machine/app_machine.hpp"

class video_selector_state {
private:
    struct file_browser {
        lv_obj_t* list = nullptr;
        std::string directory = "/sd_card/videos";      
    };

public:
    video_selector_state(app_machine& machine, hardware& hw) : 
        m_machine(machine),
        m_hw(hw)
    {   
    }

public:
    void init() {
        m_lvgl.init(m_hw.display_driver);

        lvgl_lock lock;
        file_browser_create();
    }

    void deinit() {
        lvgl_lock lock;

        if (m_files.list != nullptr) { 
            lv_obj_delete(m_files.list);   
            m_files.list = nullptr; 
        }

        m_lvgl.deinit();
    }

private:
    static void on_entry_clicked(lv_event_t* e) {
        auto& self = *static_cast<video_selector_state*>(lv_event_get_user_data(e));
        auto* btn = static_cast<lv_obj_t*>(lv_event_get_target(e));

        // display that the button has been clicked
        lv_obj_add_state(btn, LV_STATE_CHECKED);

        // get the file name from button na,e
        const char* name = lv_list_get_button_text(self.m_files.list, btn);

        // go back to video playing state with selected video
        // heap alloc due to std::string&&
        self.m_machine.set_state<video_player_state>(
            std::move(self.m_files.directory + "/" + name)
        );
    }

    void file_browser_refresh() {
        lv_obj_clean(m_files.list);

        // create a button for each directory
        m_hw.storage.read_directory(m_files.directory, [&](std::string_view entry_name) {
            // create a button named after the read directory entry
            lv_obj_t* btn = lv_list_add_button(
                m_files.list,
                LV_SYMBOL_FILE,
                entry_name.data()
            );                       

            // make this button clickable
            lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
            lv_obj_add_event_cb(
                btn, 
                video_selector_state::on_entry_clicked, 
                LV_EVENT_CLICKED, this
            );
        });
    }

    void file_browser_create() {
        // allow to scroll when files overfill default screen size
        lv_obj_set_flex_flow(lv_screen_active(), LV_FLEX_FLOW_COLUMN);

        // setup list ui
        m_files.list = lv_list_create(lv_screen_active());
        lv_obj_set_size(m_files.list, LV_PCT(100), LV_PCT(100));

        file_browser_refresh();
    }

private:
    app_machine& m_machine;
    hardware& m_hw;

    file_browser m_files;
    lvgl m_lvgl;
};