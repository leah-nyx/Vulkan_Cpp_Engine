/**
 * @file input_manager.h
 * @brief Defines the InputManager class for handling input events.
 *
 * @ingroup input_manager
 *
 * @details This file contains the declaration of the InputManager class in the Template Engine game. The InputManager class is an abstract base class for handling input events.
 * The InputManager class provides various pure virtual functions for initializing and shutting down the input manager, as well as retrieving input-related information such as keys, mouse buttons, mouse values, and gamepad axes. It also provides a function for getting the state of a specific action binding and registering input events.
 *
 * @example
 * The following example shows how to use the InputManager class:
 *
 * @code{.cpp}
 * // Create a derived class from InputManager
 * class MyInputManager : public InputManager
 * {
 *     // Implement the pure virtual functions
 *     // ...
 * };
 *
 * // Use the InputManager class
 * InputManager* inputManager = new MyInputManager();
 * inputManager->Init();
 *
 * // Get the list of keys
 * std::vector<SDL_Keycode>& keys = inputManager->GetKeys();
 *
 * // Get the state of a specific action binding
 * Actions action = Actions::PLAYER_ONE_UP;
 * ReturnInfo bindState = inputManager->GetBindState(action);
 *
 * // Register an input event
 * SDL_Event event;
 * inputManager->RegisterInput(event);
 *
 * // Clean up
 * inputManager->Shutdown();
 * delete inputManager;
 * @endcode
 *
 * @note The InputManager class is an abstract base class and cannot be instantiated directly.
 * The Template Engine game provides a concrete implementation of the InputManager class called SDLInputManager, which can be used to handle input events in your game.
 *
 * @see Template::InputManager
 * @sa Template::SDLInputManager
 */

#pragma once

#include <vector>
#include <unordered_map>
#include <memory>
#include "input_types.h"
#include "keybind.h"

namespace Template
{
    class InputManager
    {
    public:
        /**
            * @brief Initializes the input manager.
            * @ingroup input_manager
            */
        InputManager() = default;

        virtual ~InputManager() = default;

        /**
            * @brief Virtual function for initializing the input manager.
            * @ingroup input_manager
            */
        virtual void Init() = 0;

        /**
            * @brief Virtual function for shutting down the input manager.
            * @ingroup input_manager
            */
        virtual void Shutdown() = 0;

        virtual std::shared_ptr<KeyBinding> CreateKeyBinding(const std::initializer_list<int>& binds = {}, bool isToggle = false) = 0;
        virtual std::shared_ptr<Action> CreateAction(const int bind) = 0;
        virtual std::shared_ptr<Action> CreateAction(const std::string& name) = 0;

        /**
            * @brief Virtual function for getting the list of keys.
            * @ingroup input_manager
            *
            * @return The list of keys.
            */
        virtual std::vector<int> GetKeys() const = 0;

        /**
            * @brief Virtual function for getting the list of mouse buttons.
            * @ingroup input_manager
            *
            * @return The list of mouse buttons.
            */
        virtual std::vector<int> GetMouseButtons() const = 0;

        /**
            * @brief Virtual function for getting the list of mouse values.
            * @ingroup input_manager
            *
            * @return The list of mouse values.
            */
        virtual std::unordered_map<int, double> GetMousePositions() const = 0;

        /**
            * @brief Virtual function for getting the list of mouse value deltas.
            * @ingroup input_manager
            *
            * @return The list of mouse value deltas.
            */
        virtual std::unordered_map<int, double> GetMouseValues() const = 0;

        /**
            * @brief Virtual function for getting the list of gamepad buttons.
            * @ingroup input_manager
            *
            * @return The list of gamepad buttons.
            */
        virtual std::vector<int> GetGamepadButtons() const = 0;

        /**
            * @brief Virtual function for getting the list of gamepad axes.
            * @ingroup input_manager
            *
            * @return The list of gamepad axes.
            */
        virtual std::unordered_map<int, double> GetGamepadAxes() const = 0;

        /**
            * @brief Virtual function for getting the state of a specific action binding.
            * @ingroup input_manager
            *
            * @param action The action binding to get the state of.
            * @return The state of the action binding.
            */
        virtual ReturnInfo GetBindState(const int action) = 0;

        virtual void AddBind(const int action, const std::vector<std::shared_ptr<KeyBinding>>& binds) = 0;
        virtual void RemoveBind(const int action) = 0;

        virtual void RegisterActionConversionMap(const std::unordered_map<int, std::string>& map) = 0;
        virtual std::unordered_map<int, std::string> GetActionConversionMap() const = 0;

        virtual bool IsRunning() const = 0;
    };
} // namespace Template