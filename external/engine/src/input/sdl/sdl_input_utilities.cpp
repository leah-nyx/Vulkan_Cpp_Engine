#include "sdl_input_utilities.h"
#include "sdl_input_types.h"
#include <template_engine/logging/logger.h>
#include <template_engine/service_locator.h>


namespace Template
{
    GamepadAxis SDLInputUtilities::ConvertSDLGamepadAxis(Uint8 axis, int value)
    {
        switch (axis)
        {
        case SDL_CONTROLLER_AXIS_LEFTX:
            return value < 0 ? GamepadAxis::LEFT_STICK_LEFT : GamepadAxis::LEFT_STICK_RIGHT;
        case SDL_CONTROLLER_AXIS_LEFTY:
            return value < 0 ? GamepadAxis::LEFT_STICK_UP : GamepadAxis::LEFT_STICK_DOWN;
        case SDL_CONTROLLER_AXIS_RIGHTX:
            return value < 0 ? GamepadAxis::RIGHT_STICK_LEFT : GamepadAxis::RIGHT_STICK_RIGHT;
        case SDL_CONTROLLER_AXIS_RIGHTY:
            return value < 0 ? GamepadAxis::RIGHT_STICK_UP : GamepadAxis::RIGHT_STICK_DOWN;
        case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
            return GamepadAxis::TRIGGER_LEFT;
        case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
            return GamepadAxis::TRIGGER_RIGHT;
        default:
            throw std::invalid_argument("Invalid SDL gamepad axis: " + std::to_string(axis));
        }
    }

    bool SDLInputUtilities::IsKeyboardKey(const int key)
    {
        return key >= 0 && key <= 255;
    }

    bool SDLInputUtilities::IsMouseButton(const int button)
    {
        return button >= 256 && button <= 511;
    }

    bool SDLInputUtilities::IsMouseValue(const int value)
    {
        return value >= 1024 && value <= 1031;
    }

    bool SDLInputUtilities::IsMousePosition(const int position)
    {
        return position >= 1042 && position <= 1045;
    }

    bool SDLInputUtilities::IsGamepadButton(const int button)
    {
        return button >= 512 && button <= 767;
    }

    bool SDLInputUtilities::IsSDLGamepadAxis(const int axis)
    {
        return axis >= 768 && axis <= 1023;
    }

    bool SDLInputUtilities::IsGamepadAxis(const int axis)
    {
        return axis >= 1032 && axis <= 1041;
    }

    std::string SDLInputUtilities::GetMouseButtonName(const int button)
    {
        if (InputStringConverter::MouseButtonToString.find(button) != InputStringConverter::MouseButtonToString.end())
            return InputStringConverter::MouseButtonToString.at(button);
        else throw std::invalid_argument("Invalid mouse button: " + std::to_string(button));
    }

    std::string SDLInputUtilities::GetMousePositionName(const int position)
    {
        if (InputStringConverter::MousePositionToString.find(position) != InputStringConverter::MousePositionToString.end())
            return InputStringConverter::MousePositionToString.at(position);
        else throw std::invalid_argument("Invalid mouse position: " + std::to_string(position));
    }

    std::string SDLInputUtilities::GetMouseValueName(const int value)
    {
        if (InputStringConverter::MouseValueToString.find(value) != InputStringConverter::MouseValueToString.end())
            return InputStringConverter::MouseValueToString.at(value);
        else throw std::invalid_argument("Invalid mouse value: " + std::to_string(value));
    }

    std::string SDLInputUtilities::GetGamepadButtonName(const int button)
    {
        if (InputStringConverter::GamepadButtonToString.find(button) != InputStringConverter::GamepadButtonToString.end())
            return InputStringConverter::GamepadButtonToString.at(button);
        else throw std::invalid_argument("Invalid gamepad button: " + std::to_string(button));
    }

    std::string SDLInputUtilities::GetGamepadAxisName(const int axis)
    {
        if (InputStringConverter::GamepadAxisToString.find(axis) != InputStringConverter::GamepadAxisToString.end())
            return InputStringConverter::GamepadAxisToString.at(axis);
        else throw std::invalid_argument("Invalid gamepad axis: " + std::to_string(axis));
    }

    int SDLInputUtilities::GetMouseButton(const std::string& button)
    {
        for (const auto& [key, value] : InputStringConverter::MouseButtonToString)
        {
            if (value == button) return key;
        }

        throw std::invalid_argument("Invalid mouse button: " + button);
    }

    int SDLInputUtilities::GetMousePosition(const std::string& position)
    {
        for (const auto& [key, value] : InputStringConverter::MousePositionToString)
        {
            if (value == position) return key;
        }

        throw std::invalid_argument("Invalid mouse position: " + position);
    }

    int SDLInputUtilities::GetMouseValue(const std::string& value)
    {
        for (const auto& [key, val] : InputStringConverter::MouseValueToString)
        {
            if (val == value) return key;
        }

        throw std::invalid_argument("Invalid mouse value: " + value);
    }

    int SDLInputUtilities::GetGamepadButton(const std::string& button)
    {
        for (const auto& [key, value] : InputStringConverter::GamepadButtonToString)
        {
            if (value == button) return key;
        }

        throw std::invalid_argument("Invalid gamepad button: " + button);
    }

    int SDLInputUtilities::GetGamepadAxis(const std::string& axis)
    {
        for (const auto& [key, value] : InputStringConverter::GamepadAxisToString)
        {
            if (value == axis) return key;
        }

        throw std::invalid_argument("Invalid gamepad axis: " + axis);
    }

    std::string SDLInputUtilities::GetActionName(const int action)
    {
        if (ServiceLocator::GetInputManager()->GetActionConversionMap().find(action) != ServiceLocator::GetInputManager()->GetActionConversionMap().end())
            return ServiceLocator::GetInputManager()->GetActionConversionMap().at(action);
        else throw std::invalid_argument("Invalid action: " + std::to_string(action));
    }

    int SDLInputUtilities::GetAction(const std::string& action)
    {
        for (const auto& [key, value] : ServiceLocator::GetInputManager()->GetActionConversionMap())
        {
            if (value == action) return key;
        }

        throw std::invalid_argument("Invalid action: " + action);
    }
} // namespace Template