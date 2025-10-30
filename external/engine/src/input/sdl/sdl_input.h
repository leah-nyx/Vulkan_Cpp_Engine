#pragma once

#include <template_engine/input/input_manager.h>
#include "sdl_controller.h"
#include <SDL.h>
#include <atomic>
#include <thread>
#include <queue>

namespace Template
{

    class SDLInputManager : public InputManager
    {
    public:
        void Init() override;
        void Shutdown() override;

        std::shared_ptr<KeyBinding> CreateKeyBinding(const std::initializer_list<int>& binds, bool isToggle = false) override;
        std::shared_ptr<Action> CreateAction(const int bind) override;
        std::shared_ptr<Action> CreateAction(const std::string& name) override;

        std::vector<int> GetKeys() const override { return _keys; }
        std::vector<int> GetMouseButtons() const override { return _mouseButtons; }
        std::unordered_map<int, double> GetMousePositions() const override { return _mousePositions; }
        std::unordered_map<int, double> GetMouseValues() const override { return _mouseValues; }
        std::vector<int> GetGamepadButtons() const override { return _gamepadButtons; }
        std::unordered_map<int, double> GetGamepadAxes() const override { return _gamepadAxis; }

        ReturnInfo GetBindState(const int action) override;

        void AddBind(const int action, const std::vector<std::shared_ptr<KeyBinding>>& binds) override;
        void RemoveBind(const int action) override;

        void RegisterActionConversionMap(const std::unordered_map<int, std::string>& actionConversions) override { _actionConversions = actionConversions; }
        std::unordered_map<int, std::string> GetActionConversionMap() const override { return _actionConversions; }

        bool IsRunning() const override { return _running; }

    private:
        void loadKeybinds(int profile);
        void saveKeybinds(int profile);

        void initInputThread();
        void inputThread();
        void shutdownInputThread();

        void pollEvents();
        void handleEvents();
        
        void checkMouseMotion();
        void checkMouseScroll();
        void checkGamepadAxisMotion();

        void processKeyboardEvent(const SDL_Event& event);
        void processMouseButtonEvent(const SDL_Event& event);
        void processMouseMotionEvent(const SDL_Event& event);
        void processMouseWheelEvent(const SDL_Event& event);
        void processGamepadButtonEvent(const SDL_Event& event);
        void processGamepadAxisEvent(const SDL_Event& event);

        std::vector<int> _keys;
        std::vector<int> _mouseButtons;
        std::unordered_map<int, double> _mousePositions;
        std::unordered_map<int, double> _mouseValues;
        std::vector<int> _gamepadButtons;
        std::unordered_map<int, double> _gamepadAxis;

        std::unordered_map<int, std::string> _actionConversions;

        SDLControllerManager* _controllerManager;

        std::vector<std::shared_ptr<Action>> _binds;
        std::queue<SDL_Event> _inputQueue;

        std::thread _inputThread;

        int _profile;
        std::string _profileName;

        bool _mouseMotion;
        Uint32 _mouseMotionTime;
        
        bool _mouseScroll;
        Uint32 _mouseScrollTime;

        std::unordered_map<int, bool> _gamepadAxisMotion;
        std::unordered_map<int, Uint32> _gamepadAxisMotionTime;

        std::atomic<bool> _running { false };
    };
} // namespace Template