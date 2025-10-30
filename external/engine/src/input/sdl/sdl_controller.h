#pragma once

#include <SDL.h>
#include <vector>

namespace Template
{
    class SDLControllerManager
    {
    public:
        SDLControllerManager();
        ~SDLControllerManager() = default;

        void Update();

        int GetNumControllers() const { return static_cast<int>(_controllers.size()); }

        SDL_GameController* GetController(int index) const { return _controllers[index]; }

    private:
        std::vector<SDL_GameController*> _controllers;

        void onControllerAdded(int index);
        void onControllerRemoved(int index);
    };
} // namespace Template