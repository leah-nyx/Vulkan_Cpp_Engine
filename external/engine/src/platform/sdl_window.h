/**
 * @file sdl_window.h
 * @brief Represents an SDL window and provides functions for creating the window, retrieving window extents, and requesting a draw surface.
 *
 * @ingroup sdl_window
 *
 * @details This class represents an SDL window and provides functions for creating the window, retrieving window extents, and requesting a draw surface.
 * The class inherits from the `Window` base class and overrides its pure virtual functions.
 * It includes a constructor and member functions for opening the window, getting the window extents, and requesting a draw surface.
 * The class uses the SDL library for window creation and management.
 *
 * @example
 * The following example shows how to use the SDLWindow class:
 *
 * @code{.cpp}
 * // Create an instance of the SDLWindow class
 * SDLWindow window;
 *
 * // Open the window
 * WindowData windowData;
 * windowData.title = "Game Window";
 * windowData.width = 800;
 * windowData.height = 600;
 * window.OpenWindow(windowData);
 *
 * // Get the window extents
 * auto [width, height] = window.GetWindowExtents();
 *
 * // Request a draw surface
 * std::unordered_map<SurfaceArgs, std::any> surfaceArgs;
 * surfaceArgs[SurfaceArgs::INSTANCE] = instance;
 * surfaceArgs[SurfaceArgs::OUT_SURFACE] = surface;
 * window.RequestDrawSurface(surfaceArgs);
 * @endcode
 *
 * @note The SDLWindow class is a concrete implementation of the Window class and can be used to create and manage a game window.
 *
 * @see window.h
 * @see Template::SDLWindow
 * @sa window.h
 * @sa Template::Window
 */

#pragma once

#include <SDL2/SDL.h>
#include <template_engine/platform/window.h>

namespace Template
{
    /**
     * @brief Represents an SDL window and provides functions for creating the window, retrieving window extents, and requesting a draw surface.
     * @ingroup sdl_window
     *
     * @details This class represents an SDL window and provides functions for creating the window, retrieving window extents, and requesting a draw surface.
     * The class inherits from the `Window` base class and overrides its pure virtual functions.
     * It includes a constructor and member functions for opening the window, getting the window extents, and requesting a draw surface.
     * The class uses the SDL library for window creation and management.
     */
    class SDLWindow : public Window
    {
        friend class VulkanRenderer;

    public:
        SDLWindow() = default;

        void OpenWindow(WindowData data) override;

        std::pair<int, int> GetWindowExtents() override;

        void RequestDrawSurface(std::unordered_map<SurfaceArgs, std::any> args) override;

        SDL_Window* GetWindow() const { return _window; }

    private:
        SDL_Window* _window = nullptr;  ///< The SDL window.
    };
} // namespace Template