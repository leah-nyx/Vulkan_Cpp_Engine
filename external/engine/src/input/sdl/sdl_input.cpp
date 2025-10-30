#include "sdl_input.h"
#include "sdl_input_utilities.h"
#include "sdl_keybind.h"
#include <template_engine/settings.h>
#include <template_engine/logging/logger.h>
#include <template_engine/service_locator.h>

namespace Template
{
    void SDLInputManager::Init()
    {
        SDL_Init(SDL_INIT_EVERYTHING);
        initInputThread();
    }

    void SDLInputManager::Shutdown()
    {
        shutdownInputThread();
    }

    std::shared_ptr<KeyBinding> SDLInputManager::CreateKeyBinding(const std::initializer_list<int>& binds, bool isToggle)
    {
        return std::make_shared<SDLKeyBinding>(binds, isToggle);
    }

    std::shared_ptr<Action> SDLInputManager::CreateAction(const int bind)
    {
        return std::make_shared<SDLAction>(bind);
    }

    std::shared_ptr<Action> SDLInputManager::CreateAction(const std::string& name)
    {
        return std::make_shared<SDLAction>(name);
    }

    ReturnInfo SDLInputManager::GetBindState(const int action)
    {
        for (const auto& bind : _binds)
        {
            if (bind->GetAction() == action)
            {
                return bind->GetBindState();
            }
        }

        return ReturnInfo { ReturnDevice::NONE, 0.0 };
    }

    void SDLInputManager::AddBind(const int action, const std::vector<std::shared_ptr<KeyBinding>>& binds)
    {
        for (const auto& bind : _binds)
        {
            if (bind->GetAction() == action)
            {
                for (const auto& b : binds)
                {
                    bind->AddBind(b->GetKeys());
                }
                return;
            }
        }

        _binds.push_back(CreateAction(action));
    }

    void SDLInputManager::RemoveBind(const int action)
    {
        for (auto it = _binds.begin(); it != _binds.end(); ++it)
        {
            if ((*it)->GetAction() == action)
            {
                _binds.erase(it);
                break;
            }
        }
    }

    void SDLInputManager::initInputThread()
    {
        _running = true;
        _inputThread = std::thread(&SDLInputManager::inputThread, this);
    }

    void SDLInputManager::shutdownInputThread()
    {
        _running = false;
        _inputThread.join();
    }

    void SDLInputManager::inputThread()
    {
        std::thread pollThread(&SDLInputManager::pollEvents, this);

        while (_running)
        {
            handleEvents();
        }

        pollThread.join();
    }

    void SDLInputManager::pollEvents()
    {
        while (_running)
        {
            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                _inputQueue.push(event);
                ServiceLocator::GetRenderer()->PushInputQueue(event);
            }
        }
    }

    void SDLInputManager::handleEvents()
    {
        checkMouseMotion();
        checkMouseScroll();
        checkGamepadAxisMotion();

        while (!_inputQueue.empty())
        {
            auto event = _inputQueue.front();
            _inputQueue.pop();

            switch (event.type)
            {
            case SDL_KEYDOWN:
            case SDL_KEYUP:
                processKeyboardEvent(event);
                break;
            case SDL_MOUSEBUTTONDOWN:
            case SDL_MOUSEBUTTONUP:
                processMouseButtonEvent(event);
                break;
            case SDL_MOUSEMOTION:
                processMouseMotionEvent(event);
                break;
            case SDL_MOUSEWHEEL:
                processMouseWheelEvent(event);
                break;
            case SDL_CONTROLLERBUTTONDOWN:
            case SDL_CONTROLLERBUTTONUP:
                processGamepadButtonEvent(event);
                break;
            case SDL_CONTROLLERAXISMOTION:
                processGamepadAxisEvent(event);
                break;
            case SDL_QUIT:
                _running = false;
                break;
            }
        }
    }

    void SDLInputManager::checkMouseMotion()
    {
        if (_mouseMotion && SDL_GetTicks() - _mouseMotionTime > 100)
        {
            _mouseMotion = false;
            _mouseValues[MouseValues::MOUSE_UP] = 0.0;
            _mouseValues[MouseValues::MOUSE_DOWN] = 0.0;
            _mouseValues[MouseValues::MOUSE_LEFT] = 0.0;
            _mouseValues[MouseValues::MOUSE_RIGHT] = 0.0;
        }
    }

    void SDLInputManager::checkMouseScroll()
    {
        if (_mouseScroll && SDL_GetTicks() - _mouseScrollTime > 100)
        {
            _mouseScroll = false;
            _mouseValues[MouseValues::MOUSE_SCROLL_UP] = 0.0;
            _mouseValues[MouseValues::MOUSE_SCROLL_DOWN] = 0.0;
            _mouseValues[MouseValues::MOUSE_SCROLL_LEFT] = 0.0;
            _mouseValues[MouseValues::MOUSE_SCROLL_RIGHT] = 0.0;
        }
    }

    void SDLInputManager::checkGamepadAxisMotion()
    {
        for (auto& axis : _gamepadAxisMotion)
        {
            if (axis.second)
            {
                if (SDL_GetTicks() - _gamepadAxisMotionTime[axis.first] > 100)
                {
                    axis.second = false;
                    _gamepadAxis[axis.first] = 0.0;
                }
            }
        }
    }

    void SDLInputManager::processKeyboardEvent(const SDL_Event& event)
    {
        if (event.key.repeat) return;

        if (event.key.state == SDL_PRESSED)
        {
            _keys.push_back(event.key.keysym.sym);
        }
        else if (event.key.state == SDL_RELEASED)
        {
            for (auto it = _keys.begin(); it != _keys.end(); ++it)
            {
                if (*it == event.key.keysym.sym)
                {
                    _keys.erase(it);
                    break;
                }
            }
        }

        for (const auto& bind : _binds)
        {
            bind->UpdateBindState(event.key.keysym.sym);
        }
    }

    void SDLInputManager::processMouseButtonEvent(const SDL_Event& event)
    {
        if (event.button.state == SDL_PRESSED && event.button.clicks == 1)
        {
            _mouseButtons.push_back(event.button.button);
        }
        else if (event.button.state == SDL_RELEASED)
        {
            for (auto it = _mouseButtons.begin(); it != _mouseButtons.end(); ++it)
            {
                if (*it == event.button.button)
                {
                    _mouseButtons.erase(it);
                    break;
                }
            }
        }

        for (const auto& bind : _binds)
        {
            bind->UpdateBindState(event.button.button);
        }
    }

    void SDLInputManager::processMouseMotionEvent(const SDL_Event& event)
    {
        _mouseMotion = true;
        _mouseMotionTime = SDL_GetTicks();

        _mousePositions[MousePosition::MOUSE_X] = event.motion.x;
        _mousePositions[MousePosition::MOUSE_Y] = event.motion.y;
        _mouseValues[MouseValues::MOUSE_UP] = event.motion.yrel < 0 ? event.motion.yrel : 0.0;
        _mouseValues[MouseValues::MOUSE_DOWN] = event.motion.yrel > 0 ? event.motion.yrel : 0.0;
        _mouseValues[MouseValues::MOUSE_LEFT] = event.motion.xrel < 0 ? event.motion.xrel : 0.0;
        _mouseValues[MouseValues::MOUSE_RIGHT] = event.motion.xrel > 0 ? event.motion.xrel : 0.0;

        for (const auto& bind : _binds)
        {
            bind->UpdateBindState(static_cast<int>(MousePosition::MOUSE_X));
            bind->UpdateBindState(static_cast<int>(MousePosition::MOUSE_Y));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_UP));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_DOWN));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_LEFT));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_RIGHT));
        }
    }

    void SDLInputManager::processMouseWheelEvent(const SDL_Event& event)
    {
        _mousePositions[MousePosition::MOUSE_SCROLL_X] += event.wheel.x;
        _mousePositions[MousePosition::MOUSE_SCROLL_Y] += event.wheel.y;
        _mouseValues[MouseValues::MOUSE_SCROLL_UP] = event.wheel.y > 0 ? event.wheel.y : 0.0;
        _mouseValues[MouseValues::MOUSE_SCROLL_DOWN] = event.wheel.y < 0 ? -event.wheel.y : 0.0;
        _mouseValues[MouseValues::MOUSE_SCROLL_LEFT] = event.wheel.x < 0 ? -event.wheel.x : 0.0;
        _mouseValues[MouseValues::MOUSE_SCROLL_RIGHT] = event.wheel.x > 0 ? event.wheel.x : 0.0;

        for (const auto& bind : _binds)
        {
            bind->UpdateBindState(static_cast<int>(MousePosition::MOUSE_SCROLL_X));
            bind->UpdateBindState(static_cast<int>(MousePosition::MOUSE_SCROLL_Y));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_SCROLL_UP));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_SCROLL_DOWN));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_SCROLL_LEFT));
            bind->UpdateBindState(static_cast<int>(MouseValues::MOUSE_SCROLL_RIGHT));
        }
    }

    void SDLInputManager::processGamepadButtonEvent(const SDL_Event& event)
    {
        if (event.cbutton.state == SDL_PRESSED)
        {
            _gamepadButtons.push_back(event.cbutton.button);
        }
        else if (event.cbutton.state == SDL_RELEASED)
        {
            for (auto it = _gamepadButtons.begin(); it != _gamepadButtons.end(); ++it)
            {
                if (*it == event.cbutton.button)
                {
                    _gamepadButtons.erase(it);
                    break;
                }
            }
        }

        for (const auto& bind : _binds)
        {
            bind->UpdateBindState(event.cbutton.button);
        }
    }

    void SDLInputManager::processGamepadAxisEvent(const SDL_Event& event)
    {
        auto axis = SDLInputUtilities::ConvertSDLGamepadAxis(event.caxis.axis, event.caxis.value);
        auto inverseAxis = SDLInputUtilities::ConvertSDLGamepadAxis(event.caxis.axis, -event.caxis.value);

        _gamepadAxisMotion[axis] = true;
        _gamepadAxisMotionTime[axis] = SDL_GetTicks();
        _gamepadAxis[axis] = event.caxis.value / 32767.0 > Settings::Get<int>("gamepad_deadzone").value ? event.caxis.value / 32767.0 : 0.0;
        if (axis != inverseAxis)
        {
            _gamepadAxisMotion[inverseAxis] = true;
            _gamepadAxisMotionTime[inverseAxis] = SDL_GetTicks();
            _gamepadAxis[inverseAxis] = 0.0;
        }

        for (const auto& bind : _binds)
        {
            bind->UpdateBindState(static_cast<int>(axis));
            if (axis != inverseAxis) bind->UpdateBindState(static_cast<int>(inverseAxis));
        }
    }
} // namespace Template