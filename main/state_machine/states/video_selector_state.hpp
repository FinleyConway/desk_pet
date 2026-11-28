#pragma once

#include "lvgl/lvgl.hpp"
#include "state_machine/app_machine.hpp"

class video_selector_state {
public:
    video_selector_state(app_machine& machine, hardware& hw) : 
        m_machine(machine),
        m_hw(hw)
    {   
    }

public:
    void init() {
        m_lvgl.init(m_hw.display_driver);
    }

    void deinit() {
        m_lvgl.deinit();
    }

private:
    app_machine& m_machine;
    hardware& m_hw;

    lvgl m_lvgl;
};