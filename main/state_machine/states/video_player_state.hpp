#pragma once

#include <atomic>
#include <string>
#include <cstdint>

#include "state_machine/app_machine.hpp"
#include "video_player/video_player.hpp"

class video_player_state {
public:
    // default state
    video_player_state(app_machine& machine, hardware& hw);

    // selected video state
    video_player_state(app_machine& machine, hardware& hw, std::string&& path);

public:
    void init();

    void deinit();

private:
    void handle_buttons();

    void toggle_mute();
    void enter_volume_mode() { m_volume_mode = true;  }
    void exit_volume_mode()  { m_volume_mode = false; }
    void on_play_pressed();
    void volume_up();
    void volume_down();
    void change_volume(int8_t delta);

    template<void (video_player_state::*Fn)()>
    static void thunk(void* self) {
        (static_cast<video_player_state*>(self)->*Fn)();
    }

private:
    app_machine& m_machine;
    hardware& m_hw;

    std::string m_path;
    video_player m_player;
    std::atomic<bool> m_volume_mode{false};
    
    static constexpr uint8_t c_volume_increment = 10;
};