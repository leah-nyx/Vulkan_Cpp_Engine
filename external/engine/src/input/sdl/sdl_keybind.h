#pragma once

#include <template_engine/input/keybind.h>
#include <template_engine/input/input_manager.h>
#include <SDL.h>
#include <unordered_map>

namespace Template
{
    class SDLKeyBinding : public KeyBinding
    {
    public:
        SDLKeyBinding(const std::vector<int>& binds = {}, bool isToggle = false);

        void AddBind(const int bind) override;
        void RemoveBind(const int bind) override;

        void UpdateBindState() override;

        ReturnInfo GetBindState() const override { return _bindState; }
        
        bool HasBind(const int bind) override;

        bool IsToggle() const override { return _isToggle; }
        void SetToggle(bool toggle) override { _isToggle = toggle; }

        std::vector<int> GetKeys() const override { return _keys; }
        std::vector<int> GetMouseButtons() const override { return _mouseButtons; }
        std::vector<int> GetMousePositions() const override { return _mousePositions; }
        std::vector<int> GetMouseValues() const override { return _mouseValues; }
        std::vector<int> GetGamepadButtons() const override { return _gamepadButtons; }
        std::vector<int> GetGamepadAxes() const override { return _gamepadAxes; }

    private:
        std::vector<int>& getVectorForBind(const int bind);

        template <typename Container, typename Equality>
        ReturnInfo checkInputType(Container pressed, const std::vector<int>& binds, Equality equality, ReturnInfo current, ReturnDevice device)
        {
            if (current.device != ReturnDevice::NONE) return current;

            for (auto& bind : binds)
            {
                if (equality(pressed, bind))
                {
                    current.device = device;
                    if (typeid(Container) == typeid(std::vector<int>))
                    {
                        current.value = 1.0;
                    }
                    else
                    {
                        current.value = pressed[bind];
                    }
                    break;
                }
                else
                {
                    current.device = ReturnDevice::NONE;
                    current.value = 0.0;
                    return current;
                }
            }

            return current;
        }

        std::vector<int> _keys;
        std::vector<int> _mouseButtons;
        std::vector<int> _gamepadButtons;
        std::vector<int> _mousePositions;
        std::vector<int> _mouseValues;
        std::vector<int> _gamepadAxes;

        ReturnInfo _bindState;

        bool _isToggle;

        InputManager* _inputManager;
    };

    class SDLAction : public Action
    {
    public:
        SDLAction() = default;
        SDLAction(const int action);
        SDLAction(const std::string& name);

        void UpdateBindState(const int bind) override;

        ReturnInfo GetBindState() override;

        void AddBind(int bindNum, const std::vector<int>& binds, bool isToggle = false) override;
        void AddBind(const std::vector<int>& binds, bool isToggle = false) override;
        void Rebind(int bindNum, const std::vector<int>& binds, bool isToggle = false) override;

        void RemoveBind(int bindNum) override;

        void ClearBinds() override { _binds.clear(); }

        void ChangeAction(const int action) override;
        void ChangeName(const std::string& name) override;

        int GetAction() const override { return _action; }
        std::string GetName() const override { return _name; }

        std::unordered_map<int, std::shared_ptr<KeyBinding>> GetBinds() const override { return _binds; }

    private:
        int _action;
        std::string _name;
        std::unordered_map<int, std::shared_ptr<KeyBinding>> _binds;

        InputManager* _inputManager;
    };
} // namespace Template