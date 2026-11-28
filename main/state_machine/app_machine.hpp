#pragma once

#include "app/hardware.hpp"
#include "state_machine/machine.hpp"

class video_player_state;
class video_selector_state;

using app_machine = machine<hardware,
    video_player_state,
    video_selector_state
>;