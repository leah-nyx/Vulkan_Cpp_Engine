#pragma once

#include <SDL.h>
#include <template_engine/input/input_types.h>
#include <unordered_map>
#include <string>

namespace Template
{
    namespace InputStringConverter
    {
        static const std::unordered_map<int, std::string> MousePositionToString
        {
            { MousePosition::MOUSE_X, "mouse_x" },
            { MousePosition::MOUSE_Y, "mouse_y" },
            { MousePosition::MOUSE_SCROLL_X, "mouse_scroll_x" },
            { MousePosition::MOUSE_SCROLL_Y, "mouse_scroll_y" }
        };

        static const std::unordered_map<int, std::string> MouseValueToString
        {
            { MouseValues::MOUSE_UP, "mouse_up" },
            { MouseValues::MOUSE_DOWN, "mouse_down" },
            { MouseValues::MOUSE_LEFT, "mouse_left" },
            { MouseValues::MOUSE_RIGHT, "mouse_right" },
            { MouseValues::MOUSE_SCROLL_UP, "mouse_scroll_up" },
            { MouseValues::MOUSE_SCROLL_DOWN, "mouse_scroll_down" },
            { MouseValues::MOUSE_SCROLL_LEFT, "mouse_scroll_left" },
            { MouseValues::MOUSE_SCROLL_RIGHT, "mouse_scroll_right" }
        };

        static const std::unordered_map<int, std::string> MouseButtonToString
        {
            { SDL_BUTTON_LEFT, "mouse_left" },
            { SDL_BUTTON_MIDDLE, "mouse_middle" },
            { SDL_BUTTON_RIGHT, "mouse_right" },
            { SDL_BUTTON_X1, "mouse_x1" },
            { SDL_BUTTON_X2, "mouse_x2" }
        };

        static const std::unordered_map<int, std::string> GamepadButtonToString
        {
            { SDL_CONTROLLER_BUTTON_A, "gamepad_a" },
            { SDL_CONTROLLER_BUTTON_B, "gamepad_b" },
            { SDL_CONTROLLER_BUTTON_X, "gamepad_x" },
            { SDL_CONTROLLER_BUTTON_Y, "gamepad_y" },
            { SDL_CONTROLLER_BUTTON_BACK, "gamepad_back" },
            { SDL_CONTROLLER_BUTTON_GUIDE, "gamepad_guide" },
            { SDL_CONTROLLER_BUTTON_START, "gamepad_start" },
            { SDL_CONTROLLER_BUTTON_LEFTSTICK, "gamepad_left_stick" },
            { SDL_CONTROLLER_BUTTON_RIGHTSTICK, "gamepad_right_stick" },
            { SDL_CONTROLLER_BUTTON_LEFTSHOULDER, "gamepad_left_shoulder" },
            { SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, "gamepad_right_shoulder" },
            { SDL_CONTROLLER_BUTTON_DPAD_UP, "gamepad_dpad_up" },
            { SDL_CONTROLLER_BUTTON_DPAD_DOWN, "gamepad_dpad_down" },
            { SDL_CONTROLLER_BUTTON_DPAD_LEFT, "gamepad_dpad_left" },
            { SDL_CONTROLLER_BUTTON_DPAD_RIGHT, "gamepad_dpad_right" }
        };

        static const std::unordered_map<int, std::string> GamepadAxisToString
        {
            { GamepadAxis::LEFT_STICK_UP, "gamepad_left_stick_up" },
            { GamepadAxis::LEFT_STICK_DOWN, "gamepad_left_stick_down" },
            { GamepadAxis::LEFT_STICK_LEFT, "gamepad_left_stick_left" },
            { GamepadAxis::LEFT_STICK_RIGHT, "gamepad_left_stick_right" },
            { GamepadAxis::RIGHT_STICK_UP, "gamepad_right_stick_up" },
            { GamepadAxis::RIGHT_STICK_DOWN, "gamepad_right_stick_down" },
            { GamepadAxis::RIGHT_STICK_LEFT, "gamepad_right_stick_left" },
            { GamepadAxis::RIGHT_STICK_RIGHT, "gamepad_right_stick_right" },
            { GamepadAxis::TRIGGER_LEFT, "gamepad_trigger_left" },
            { GamepadAxis::TRIGGER_RIGHT, "gamepad_trigger_right" }
        };
    } // namespace InputStringConverter
} // namespace Template