#pragma once

#include <template_engine/input/input_types.h>
#include <unordered_map>
#include <memory>
#include <string>
#include <vector>
#include "input_types.h"
#include "keybind.h"

namespace Template
{
    /**
     * @brief Virtual class representing a keybind.
     * @ingroup keybind
     */
    class KeyBinding
    {
    public:
        virtual ~KeyBinding() = default;

        KeyBinding() = default;

        virtual void AddBind(const int bind) = 0; 
        virtual void RemoveBind(const int bind) = 0;

        virtual void UpdateBindState() = 0;

        virtual ReturnInfo GetBindState() const = 0;

        virtual bool HasBind(const int bind) = 0;

        virtual bool IsToggle() const = 0;
        virtual void SetToggle(bool toggle) = 0;

        virtual std::vector<int> GetKeys() const = 0;
        virtual std::vector<int> GetMouseButtons() const = 0;
        virtual std::vector<int> GetMousePositions() const = 0;
        virtual std::vector<int> GetMouseValues() const = 0;
        virtual std::vector<int> GetGamepadButtons() const = 0;
        virtual std::vector<int> GetGamepadAxes() const = 0;
    };

    class Action
    {
    public:
        virtual ~Action() = default;

        Action() = default;

        virtual void UpdateBindState(const int bind) = 0;

        virtual ReturnInfo GetBindState() = 0;

        virtual void AddBind(int bindNum, const std::vector<int>& binds, bool isToggle = false) = 0;
        virtual void AddBind(const std::vector<int>& binds, bool isToggle = false) = 0;
        virtual void Rebind(int bindNum, const std::vector<int>& binds, bool isToggle = false) = 0;

        virtual void RemoveBind(int bindNum) = 0;

        virtual void ClearBinds() = 0;

        virtual void ChangeAction(const int action) = 0;
        virtual void ChangeName(const std::string& name) = 0;

        virtual int GetAction() const = 0;
        virtual std::string GetName() const = 0;

        virtual std::unordered_map<int, std::shared_ptr<KeyBinding>> GetBinds() const = 0;
    };
} // namespace Template