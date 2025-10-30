#include "sdl_keybind.h"
#include "sdl_input_utilities.h"
#include <template_engine/logging/logger.h>
#include <template_engine/input/input_types.h>
#include <template_engine/service_locator.h>

namespace Template
{
    /*
     * SDLKeyBinding
     */
    
    SDLKeyBinding::SDLKeyBinding(const std::vector<int>& binds, bool isToggle) : _isToggle(isToggle), _inputManager(ServiceLocator::GetInputManager())
    {
        for (auto& bind : binds) AddBind(bind);
    }

    void SDLKeyBinding::AddBind(const int bind)
    {
        std::vector<int>* vector;

        try
        {
            vector = &getVectorForBind(bind);
        }
        catch (const std::invalid_argument& e)
        {
            SPDLOG_ERROR("Invalid bind: {}", bind);
            return;
        }

        vector->push_back(bind);
    }

    void SDLKeyBinding::RemoveBind(const int bind)
    {
        std::vector<int>* vector;

        try
        {
            vector = &getVectorForBind(bind);
        }
        catch (const std::invalid_argument& e)
        {
            SPDLOG_ERROR("Invalid bind: {}", bind);
            return;
        }

        vector->erase(std::remove(vector->begin(), vector->end(), bind), vector->end());
    }

    void SDLKeyBinding::UpdateBindState()
    {       
        ReturnInfo info { ReturnDevice::KEYBOARD, 1.0 };

        info = checkInputType(_inputManager->GetKeys(), _keys, [](const auto& pressed, const int bind) { return std::find(pressed.begin(), pressed.end(), bind) != pressed.end(); }, info, ReturnDevice::KEYBOARD);
        info = checkInputType(_inputManager->GetMouseButtons(), _mouseButtons, [](const auto& pressed, const int bind) { return std::find(pressed.begin(), pressed.end(), bind) != pressed.end(); }, info, ReturnDevice::MOUSE_BUTTON);
        info = checkInputType(_inputManager->GetGamepadButtons(), _gamepadButtons, [](const auto& pressed, const int bind) { return std::find(pressed.begin(), pressed.end(), bind) != pressed.end(); }, info, ReturnDevice::GAMEPAD_BUTTON);
        info = checkInputType(_inputManager->GetGamepadAxes(), _gamepadAxes, [](const auto& pressed, const int bind) { return pressed.find(bind) != pressed.end() && pressed.at(bind) != 0.0; }, info, ReturnDevice::GAMEPAD_AXIS);
        info = checkInputType(_inputManager->GetMousePositions(), _mousePositions, [](const auto& pressed, const int bind) { return pressed.find(bind) != pressed.end() && pressed.at(bind) != 0.0; }, info, ReturnDevice::MOUSE_VALUE);
        info = checkInputType(_inputManager->GetMouseValues(), _mouseValues, [](const auto& pressed, const int bind) { return pressed.find(bind) != pressed.end() && pressed.at(bind) != 0.0; }, info, ReturnDevice::MOUSE_VALUE);

        _bindState = info;
    }

    bool SDLKeyBinding::HasBind(const int bind)
    {
        std::vector<int>* vector;

        try
        {
            vector = &getVectorForBind(bind);
        }
        catch (const std::invalid_argument& e)
        {
            SPDLOG_ERROR("Invalid bind: {}", bind);
            return false;
        }

        return std::find(vector->begin(), vector->end(), bind) != vector->end();
    }

    std::vector<int>& SDLKeyBinding::getVectorForBind(const int bind)
    {
        if (SDLInputUtilities::IsKeyboardKey(bind)) return _keys;
        else if (SDLInputUtilities::IsMouseButton(bind)) return _mouseButtons;
        else if (SDLInputUtilities::IsGamepadButton(bind)) return _gamepadButtons;
        else if (SDLInputUtilities::IsMousePosition(bind)) return _mousePositions;
        else if (SDLInputUtilities::IsMouseValue(bind)) return _mouseValues;
        else if (SDLInputUtilities::IsGamepadAxis(bind)) return _gamepadAxes;
        else throw std::invalid_argument("Invalid bind");
    }

    /*
     * SDLAction
     */
    SDLAction::SDLAction(const int action) : _action(action), _inputManager(ServiceLocator::GetInputManager())
    {
        try
        {
            _name = _inputManager->GetActionConversionMap().at(action);
        }
        catch (const std::out_of_range& e)
        {
            SPDLOG_ERROR("Invalid action: {}", action);
            _name = "INVALID";
            _action = -1;
        }
    }

    SDLAction::SDLAction(const std::string& name) : _name(name), _inputManager(ServiceLocator::GetInputManager())
    {
        for (auto& [action, actionName] : _inputManager->GetActionConversionMap())
        {
            if (actionName == name)
            {
                _action = action;
                return;
            }
        }

        SPDLOG_ERROR("Invalid action: {}", name);
        _name = "INVALID";
        _action = -1;
    }

    void SDLAction::UpdateBindState(const int bind)
    {
        for (auto& [bindNum, action] : _binds)
        {
            if (action->HasBind(bind))
            {
                action->UpdateBindState();
            }
        }
    }

    ReturnInfo SDLAction::GetBindState()
    {
        for (auto& [bindNum, action] : _binds)
        {
            if (action->GetBindState().device != ReturnDevice::NONE)
            {
                return action->GetBindState();
            }
        }

        return ReturnInfo { ReturnDevice::NONE, 0.0 };
    }

    void SDLAction::AddBind(int bindNum, const std::vector<int>& binds, bool isToggle)
    {
        if (_binds.find(bindNum) != _binds.end())
        {
            SPDLOG_WARN("Bind {} already exists for action {}, overwriting", bindNum, _name);
        }

        _binds[bindNum] = std::make_shared<SDLKeyBinding>(binds, isToggle);
    }

    void SDLAction::AddBind(const std::vector<int>& binds, bool isToggle)
    {
        int bindNum = 0;

        while (_binds.find(bindNum) != _binds.end()) bindNum++;

        _binds[bindNum] = std::make_shared<SDLKeyBinding>(binds, isToggle);
    }

    void SDLAction::Rebind(int bindNum, const std::vector<int>& binds, bool isToggle)
    {
        if (_binds.find(bindNum) == _binds.end())
        {
            SPDLOG_WARN("Bind {} does not exist for action {}, adding", bindNum, _name);
        }

        _binds[bindNum] = std::make_shared<SDLKeyBinding>(binds, isToggle);
    }

    void SDLAction::RemoveBind(int bindNum)
    {
        if (_binds.find(bindNum) == _binds.end())
        {
            SPDLOG_WARN("Bind {} does not exist for action {}, skipping", bindNum, _name);
        }

        _binds.erase(bindNum);
    }

    void SDLAction::ChangeAction(const int action)
    {
        try
        {
            _name = _inputManager->GetActionConversionMap().at(action);
        }
        catch (const std::out_of_range& e)
        {
            SPDLOG_ERROR("Invalid action: {}", action);
            _name = "INVALID";
            _action = -1;
        }
    }

    void SDLAction::ChangeName(const std::string& name)
    {
        for (auto& [action, actionName] : _inputManager->GetActionConversionMap())
        {
            if (actionName == name)
            {
                _action = action;
                return;
            }
        }

        SPDLOG_ERROR("Invalid action: {}", name);
        _name = "INVALID";
        _action = -1;
    }
}