#pragma once

#include <SDL.h>
#include <template_engine/input/input_types.h>
#include <string>

namespace Template
{
    class SDLInputUtilities
    {
    public:
        static GamepadAxis ConvertSDLGamepadAxis(Uint8 axis, int value);

        static bool IsKeyboardKey(const int key);
        static bool IsMouseButton(const int button);
        static bool IsMouseValue(const int value);
        static bool IsMousePosition(const int position);
        static bool IsGamepadButton(const int button);
        static bool IsSDLGamepadAxis(const int axis);
        static bool IsGamepadAxis(const int axis);

        static std::string GetMouseButtonName(const int button);
        static std::string GetMousePositionName(const int position);
        static std::string GetMouseValueName(const int value);
        static std::string GetGamepadButtonName(const int button);
        static std::string GetGamepadAxisName(const int axis);

        static int GetMouseButton(const std::string& button);
        static int GetMousePosition(const std::string& position);
        static int GetMouseValue(const std::string& value);
        static int GetGamepadButton(const std::string& button);
        static int GetGamepadAxis(const std::string& axis);

        static std::string GetActionName(const int action);
        static int GetAction(const std::string& action);
    };
} // namespace Template