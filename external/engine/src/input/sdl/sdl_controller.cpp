#include "sdl_controller.h"
#include <template_engine/platform/filesystem.h>
#include <template_engine/logging/logger.h>

namespace Template
{
    SDLControllerManager::SDLControllerManager()
    {
        auto path = FileSystem::GetConfigsPath() / "gamecontrollerdb.txt";
        if (SDL_GameControllerAddMappingsFromFile(path.string().c_str()) == -1)
        {
            SPDLOG_ERROR("Failed to load controller mappings from file: {}", path.string());
        }

        SDL_GameControllerEventState(SDL_ENABLE);

        SDL_AddEventWatch([](void* data, SDL_Event* event) -> int
            {
                auto controllerManager = static_cast<SDLControllerManager*>(data);
                
                switch (event->type)
                {
                case SDL_CONTROLLERDEVICEADDED:
                    controllerManager->onControllerAdded(event->cdevice.which);
                    break;
                case SDL_CONTROLLERDEVICEREMOVED:
                    controllerManager->onControllerRemoved(event->cdevice.which);
                    break;
                }

                return 0;
            }, this);

        int numJoysticks = SDL_NumJoysticks();
        for (int i = 0; i < numJoysticks; ++i)
        {
            if (SDL_IsGameController(i))
            {
                onControllerAdded(i);
            }
        }
    }

    void SDLControllerManager::Update()
    {
        SDL_GameControllerUpdate();
    }

    void SDLControllerManager::onControllerAdded(int index)
    {
        if (SDL_IsGameController(index))
        {
            auto controller = SDL_GameControllerOpen(index);
            if (controller)
            {
                _controllers.emplace_back(controller);
                SPDLOG_INFO("Added controller: {}", SDL_GameControllerName(controller));
            }
            else
            {
                SPDLOG_ERROR("Failed to open controller: {}", SDL_GetError());
            }
        }
    }

    void SDLControllerManager::onControllerRemoved(int index)
    {
        for (auto&& controller : _controllers)
        {
            if (SDL_GameControllerGetJoystick(controller) == SDL_JoystickFromInstanceID(index))
            {
                SDL_GameControllerClose(controller);
                SPDLOG_INFO("Removed controller: {}", SDL_GameControllerName(controller));
                break;
            }
        }
    }
} // namespace Template