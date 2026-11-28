#pragma once

#include "state_machine/app_machine.hpp"

class video_selector_state {
public:
   video_selector_state(app_machine& machine, hardware& hw) {
    
   }

public:
    void init() {
        ESP_LOGI("lol", "selecting video");
    }

    void deinit() {

    }
};