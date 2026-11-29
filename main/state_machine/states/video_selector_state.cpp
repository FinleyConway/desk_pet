#include "state_machine/states/video_selector_state.hpp"

#include "lvgl/lvgl_lock.hpp"
#include "state_machine/states/video_player_state.hpp" 

video_selector_state::video_selector_state(app_machine& machine, hardware& hw, bool bad_video) : 
    m_machine(machine),
    m_hw(hw),
    m_bad_video(bad_video)
{   
}

void video_selector_state::init() {
    m_lvgl.init(m_hw.display_driver);
    
    lvgl_lock lock;

    file_browser_create();   
    error_popup_create();    

    if (m_bad_video) {
        error_popup_show(
            "Fail to read video.\nWas the video formatted correctly (.mpjeg)?",
            [](video_selector_state& v) { v.error_popup_hide(); }
        );  
    }

    if (m_hw.storage.is_status_ok()) {
        file_browser_refresh();
    } 
    else {
        error_popup_show(
            "SD card mount error.\nIs the SD card inserted?",
            [](video_selector_state& v) { v.on_mount_retry(); }
        ); 
    }
}

void video_selector_state::deinit() {
    lvgl_lock lock;

    if (m_error.container != nullptr) {
        lv_obj_delete(m_error.container);   
        m_error.container = nullptr; 
        m_error.status_label = nullptr;
    }

    if (m_files.list != nullptr) { 
        lv_obj_delete(m_files.list);   
        m_files.list = nullptr; 
    }

    m_lvgl.deinit();
}

void video_selector_state::on_entry_clicked(lv_event_t* e) {
    auto& self = *static_cast<video_selector_state*>(lv_event_get_user_data(e));
    auto* btn = static_cast<lv_obj_t*>(lv_event_get_target(e));

    // display that the button has been clicked
    lv_obj_add_state(btn, LV_STATE_CHECKED);

    if (!self.m_hw.storage.is_status_ok()) {
        self.error_popup_show(
            "SD card mount error.\nIs the SD card inserted?",
            [](video_selector_state& v) { v.on_mount_retry(); }
        );  
    }
    else {
        // get the file name from button na,e
        const char* name = lv_list_get_button_text(self.m_files.list, btn);

        auto file = self.m_hw.storage.load_file_to_psram(self.m_files.directory + "/" + name);

        if (file.error() == ESP_FAIL) {
            self.error_popup_show(
                "SD card mount error.\nIs the SD card inserted?",
                [](video_selector_state& v) { v.on_mount_retry(); }
            );  
        }
        else if (file.error() == ESP_ERR_INVALID_SIZE) {
            self.error_popup_show(
                "Fail to read video.\nWas the video formatted correctly (.mpjeg)?",
                [](video_selector_state& v) { v.error_popup_hide(); }
            );  
        }
        else if (file.error() == ESP_ERR_NO_MEM) {
            self.error_popup_show(
                "Fail to load to memory?\nVideo file is too large (target: <5MB).",
                [](video_selector_state& v) { v.error_popup_hide(); }
            );  
        }
        else {
            // go back to video playing state with selected video
            self.m_machine.set_state<video_player_state>(
                std::move(file.value())
            );
        }
    }
}

void video_selector_state::file_browser_refresh() {
    lv_obj_clean(m_files.list);

    // create a button for each directory
    esp_err_t err = m_hw.storage.read_directory(m_files.directory, [&](std::string_view entry_name) {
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

    // failed to read directory but status is not ok
    if (err == ESP_FAIL) {
        error_popup_show(
            "SD card mount error.\nIs the SD card inserted?",
            [](video_selector_state& v) { v.on_mount_retry(); }
        );  
    }
}

void video_selector_state::file_browser_create() {
    // allow to scroll when files overfill default screen size
    lv_obj_set_flex_flow(lv_screen_active(), LV_FLEX_FLOW_COLUMN);

    // setup list ui
    m_files.list = lv_list_create(lv_screen_active());
    lv_obj_set_size(m_files.list, LV_PCT(100), LV_PCT(100));
}

void video_selector_state::on_retry_clicked(lv_event_t *e) {
    auto& self = *static_cast<video_selector_state*>(lv_event_get_user_data(e));

    auto cb = self.m_error.error;
    
    if (cb != nullptr) {
        cb(self);
    }
}

void video_selector_state::on_mount_retry() {
    auto& storage = m_hw.storage;
    
    storage.unmount();   
    storage.mount();

    if (storage.is_status_ok()) {
        // show file browser
        error_popup_hide();
        file_browser_refresh();
    } 
    else {
        // resets text back to the error message
        error_popup_show(
            "SD card mount error.\nIs the SD card inserted?",
            [](video_selector_state& v) { v.on_mount_retry(); }
        );  
    }
}

void video_selector_state::error_popup_create() {
    // container
    m_error.container = lv_obj_create(lv_layer_top());
    lv_obj_set_size(m_error.container, LV_PCT(100), LV_PCT(100));
    lv_obj_set_flex_flow(m_error.container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(m_error.container,
        LV_FLEX_ALIGN_CENTER,   // main axis
        LV_FLEX_ALIGN_CENTER,   // cross axis
        LV_FLEX_ALIGN_CENTER
    );  
    lv_obj_set_style_pad_row(m_error.container, 20, 0);
    lv_obj_set_style_border_width(m_error.container, 0, 0);
    lv_obj_set_style_radius(m_error.container, 0, 0);

    // error message
    m_error.status_label = lv_label_create(m_error.container);
    lv_label_set_text(
        m_error.status_label,
        "SD card mount error.\nIs the SD card inserted?"
    );
    lv_obj_set_style_text_align(m_error.status_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(m_error.status_label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(m_error.status_label, LV_PCT(90));

    // retry callback button
    lv_obj_t* btn = lv_button_create(m_error.container);
    lv_obj_add_event_cb(
        btn, 
        video_selector_state::on_retry_clicked, 
        LV_EVENT_CLICKED, this
    );
    lv_obj_t* btn_label = lv_label_create(btn);
    lv_label_set_text(btn_label, "Retry");
    lv_obj_center(btn_label);

    // make popup hidden by default 
    lv_obj_add_flag(m_error.container, LV_OBJ_FLAG_HIDDEN);
}

void video_selector_state::error_popup_show(std::string_view message, error_callback on_retry) {
    m_error.error = on_retry;

    lv_label_set_text(m_error.status_label, message.data());
    lv_obj_remove_flag(m_error.container, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(m_error.container);
}

void video_selector_state::error_popup_hide() {
    lv_obj_add_flag(m_error.container, LV_OBJ_FLAG_HIDDEN);
}