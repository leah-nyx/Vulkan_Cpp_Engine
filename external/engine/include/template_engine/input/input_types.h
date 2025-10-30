#pragma once

namespace Template
{
    /**
     * @brief Enumerates the possible mouse values.
     * @ingroup input_types
     *
     * @details The MouseValues enum represents the possible mouse values, such as mouse up, mouse down, mouse left, mouse right, scroll X, and scroll Y.
     */
    enum MouseValues
    {
        MOUSE_UP = 1024,    ///< Mouse up. 1024 is used to avoid conflicts with SDL and GLFW.
        MOUSE_DOWN,         ///< Mouse down.
        MOUSE_LEFT,         ///< Mouse left.
        MOUSE_RIGHT,        ///< Mouse right.
        MOUSE_SCROLL_UP,    ///< Mouse scroll up.
        MOUSE_SCROLL_DOWN,  ///< Mouse scroll down.
        MOUSE_SCROLL_LEFT,  ///< Mouse scroll left.
        MOUSE_SCROLL_RIGHT  ///< Mouse scroll right.
    };

    /**
     * @brief Enumerates the possible gamepad axes.
     * @ingroup input_types
     *
     * @details The GamepadAxis enum represents the possible gamepad axes, such as left up, left down, left left, left right, right up, right down, right left, right right, trigger left, and trigger right.
     */
    enum GamepadAxis
    {
        LEFT_STICK_UP = 1032,   //< Left stick up. 1032 is used to avoid conflicts with SDL and GLFW.
        LEFT_STICK_DOWN,        ///< Left stick down.
        LEFT_STICK_LEFT,        ///< Left stick left.
        LEFT_STICK_RIGHT,       ///< Left stick right.
        RIGHT_STICK_UP,         ///< Right stick up.
        RIGHT_STICK_DOWN,       ///< Right stick down.
        RIGHT_STICK_LEFT,       ///< Right stick left.
        RIGHT_STICK_RIGHT,      ///< Right stick right.
        TRIGGER_LEFT,           ///< Trigger left.
        TRIGGER_RIGHT           ///< Trigger right.
    };

    /**
     * @brief Enumerates the possible mouse position values.
     * @ingroup input_types
     *
     * @details The MousePosition enum represents the possible mouse position values, such as X, Y, scroll X, and scroll Y.
     */
    enum MousePosition
    {
        MOUSE_X = 1042, ///< Mouse X. 1042 is used to avoid conflicts with SDL and GLFW.
        MOUSE_Y,        ///< Mouse Y.
        MOUSE_SCROLL_X, ///< Scroll X.
        MOUSE_SCROLL_Y  ///< Scroll Y.
    };

    /**
     * @brief Enumerates the possible return devices.
     * @ingroup input_types
     *
     * @details The ReturnDevice enum represents the possible return devices, such as keyboard, mouse button, mouse value, gamepad button, gamepad axis, and none.
     */
    enum class ReturnDevice
    {
        KEYBOARD,       ///< SDL_Keycode
        MOUSE_BUTTON,   ///< MouseButton
        MOUSE_VALUE,    ///< MouseValues
        GAMEPAD_BUTTON, ///< SDL_GameControllerButton
        GAMEPAD_AXIS,   ///< SDL_GameControllerAxis
        NONE = 0        ///< None
    };

    /**
     * @brief Stores information about a return value.
     * @ingroup input_types
     *
     * @details The ReturnInfo struct stores information about a return value, including the device type and the value.
     * Device type is important for knowing how to interpret the value.
     * For example, a value of 1 (pressed) on a keyboard is a lot different than a value of 1 (1 pixel) on a mouse.
     */
    struct ReturnInfo
    {
        ReturnDevice device { ReturnDevice::NONE }; ///< The device type.
        double value { 0.0 };                       ///< The value.
    };
} // namespace Template