/**
 * @file window.h
 * @brief Window interface for the Template Engine game.
 *
 * @ingroup window
 *
 * @details This file contains the interface for the Window class in the Template Engine game. The Window class provides functionality for creating and managing a game window.
 * The Window class is an abstract base class that defines the common interface for different window implementations. It provides methods for opening a window, retrieving the window extents, and requesting a draw surface.
 *
 * @example
 * The following example shows how to use the Window class:
 *
 * @code{.cpp}
 * // Create a window instance
 * std::unique_ptr<Template::Window> window = std::make_unique<Template::WindowImpl>();
 *
 * // Open the window
 * Template::WindowData windowData;
 * windowData.title = "Game Window";
 * windowData.width = 800;
 * windowData.height = 600;
 * window->OpenWindow(windowData);
 *
 * // Get the window extents
 * auto [width, height] = window->GetWindowExtents();
 *
 * // Request a draw surface
 * std::unordered_map<Template::SurfaceArgs, std::any> surfaceArgs;
 * surfaceArgs[Template::SurfaceArgs::INSTANCE] = instance;
 * surfaceArgs[Template::SurfaceArgs::ALLOCATORS] = allocators;
 * surfaceArgs[Template::SurfaceArgs::OUT_SURFACE] = surface;
 * window->RequestDrawSurface(surfaceArgs);
 * @endcode
 *
 * @note The Window class is an abstract base class and cannot be instantiated directly.
 * The Template Engine game provides a concrete implementation of the Window class called SDLWindow, which can be used to create and manage a game window in your game.
 *
 * @see Template::Window
 * @sa Template::SDLWindow
 */

#pragma once

#include <string>
#include <unordered_map>
#include <any>
#include <tuple>

namespace Template
{
    /**
     * @brief Arguments for requesting a draw surface.
     *
     * @ingroup window
     */
    enum class SurfaceArgs
    {
        INSTANCE,       ///< Vulkan instance.
        ALLOCATORS,     ///< Vulkan memory allocators.
        OUT_SURFACE     ///< Output surface.
    };
    
    /**
     * @brief Data structure for window properties.
     *
     * @ingroup window
     */
    struct WindowData
    {
        std::string title;      ///< Window title.
        uint32_t width;         ///< Window width.
        uint32_t height;        ///< Window height.
    };

    /**
     * @brief Window interface for the Template Engine game.
     * @ingroup window
     *
     * @details The Window class provides functionality for creating and managing a game window.
     * It is an abstract base class that defines the common interface for different window implementations.
     *
     * @note The Window class is an abstract base class and cannot be instantiated directly.
     * The Template Engine game provides a concrete implementation of the Window class called SDLWindow, which can be used to create and manage a game window in your game.
     *
     * @see Template::SDLWindow
     */
    class Window
    {
    public:
        virtual ~Window() = default;

        /**
         * @brief Virtual function for opening a window.
         * @ingroup window
         *
         * @param data The window data.
         */
        virtual void OpenWindow(WindowData data) = 0;
        
        /**
         * @brief Virtual function for getting the window extents.
         * @ingroup window
         *
         * @return The window extents.
         */
        virtual std::pair<int, int> GetWindowExtents() = 0;
        
        /**
         * @brief Virtual function for requesting a draw surface.
         * @ingroup window
         *
         * @param args The arguments for requesting a draw surface.
         */
        virtual void RequestDrawSurface(std::unordered_map<SurfaceArgs, std::any> args) = 0;
    };
} // namespace Template