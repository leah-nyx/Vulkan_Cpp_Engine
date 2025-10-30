/**
 * @file sdl_window.cpp
 * @brief Represents an SDL window and provides functions for creating the window, setting the window icon, and retrieving window extents.
 *
 * @ingroup sdl_window
 *
 * @details This class represents an SDL window and provides functions for creating the window, setting the window icon, and retrieving window extents.
 * The class includes a constructor and member functions for opening the window, getting the window extents, and requesting a draw surface.
 * It uses the SDL library for window creation and management, as well as the STB_IMAGE library for loading the window icon.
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
 * @note The SDLWindow class is a concrete implementation of the Window class and can be used to create and manage a game window in your game.
 *
 * @see sdl_window.h
 * @see Template::SDLWindow
 * @see Template::Window
 */

#include <template_engine/logging/logger.h>
#include "sdl_window.h"

#include <SDL2/SDL_vulkan.h>
#include <vulkan/vulkan.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace Template
{
    /**
     * @brief Opens the SDL window with the specified window data.
     * @ingroup sdl_window
     *
     * @details This function opens the SDL window with the specified window data.
     * It initializes SDL, creates the window with the provided width, height, and title, and sets the window flags to enable Vulkan and show the window.
     * The function also loads the window icon from the icon.png file and sets the window icon using the SDL_SetWindowIcon function.
     * If the window creation fails, an error message is logged.
     *
     * @param data The window data containing the width, height, and title of the window.
     */
    void SDLWindow::OpenWindow(WindowData data)
    {
        SDL_Init(SDL_INIT_EVERYTHING);

        auto width = data.width;
        auto height = data.height;

        SPDLOG_DEBUG("Creating window: {} {} {}", width, height, data.title.c_str());
        _window = SDL_CreateWindow(data.title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_VULKAN | SDL_WINDOW_SHOWN);
        SPDLOG_TRACE("Window created: {}", reinterpret_cast<void*>(_window));

        if (_window == nullptr)
        {
            SPDLOG_ERROR("Failed to create window: {}", SDL_GetError());
            return;
        }

        SPDLOG_INFO("Window created successfully");

        int widthIcon, heightIcon, channelsIcon;
        auto* iconPixels = stbi_load("icon.png", &widthIcon, &heightIcon, &channelsIcon, STBI_rgb_alpha);
        SPDLOG_DEBUG("Loading window icon: {} {} {}", widthIcon, heightIcon, channelsIcon);
        SPDLOG_TRACE("Icon pixels: {}", reinterpret_cast<void*>(iconPixels));

        if (iconPixels == nullptr)
        {
            SPDLOG_ERROR("Failed to load window icon: {}", stbi_failure_reason());
            return;
        }

        SDL_Surface* iconSurface = SDL_CreateRGBSurfaceWithFormatFrom(iconPixels, widthIcon, heightIcon, 32, 4 * widthIcon, SDL_PIXELFORMAT_RGBA32);
        SPDLOG_TRACE("Icon surface: {}", reinterpret_cast<void*>(iconSurface));

        if (iconSurface == nullptr)
        {
            SPDLOG_ERROR("Failed to create window icon surface: {}", SDL_GetError());
            return;
        }

        SDL_SetWindowIcon(_window, iconSurface);

        SDL_FreeSurface(iconSurface);
        stbi_image_free(iconPixels);

        SPDLOG_DEBUG("Window icon created successfully");
    }
    
    /**
     * @brief Retrieves the extents of the SDL window.
     * @ingroup sdl_window
     *
     * @details This function retrieves the extents of the SDL window.
     * It uses the SDL_Vulkan_GetDrawableSize function to get the width and height of the window in pixels.
     * The function returns the window extents as a pair of integers.
     *
     * @return The extents of the SDL window as a pair of integers representing the width and height.
     */
    std::pair<int, int> SDLWindow::GetWindowExtents()
    {
        int width, height;
        SDL_Vulkan_GetDrawableSize(_window, &width, &height);
        SPDLOG_DEBUG("Window extents: {} {}", width, height);

        return { width, height };
    }

    /**
     * @brief Requests a draw surface for Vulkan rendering.
     * @ingroup sdl_window
     *
     * @details This function requests a draw surface for Vulkan rendering.
     * It takes a map of surface arguments as input, including the Vulkan instance and a pointer to the output surface.
     * The function casts the surface arguments and checks for any casting errors.
     * If the casting is successful, it creates the window surface using the SDL_Vulkan_CreateSurface function.
     * If the surface creation fails, an error message is logged.
     *
     * @param args The map of surface arguments containing the Vulkan instance and the output surface pointer.
     */
    void SDLWindow::RequestDrawSurface(std::unordered_map<SurfaceArgs, std::any> args)
    {
        // Extract needed info
        try
        {
            auto vkInstance = std::any_cast<VkInstance>(args[SurfaceArgs::INSTANCE]);
            auto* outSurface = std::any_cast<VkSurfaceKHR*>(args[SurfaceArgs::OUT_SURFACE]);

            SPDLOG_TRACE("Instance: {}", reinterpret_cast<void*>(vkInstance));
            SPDLOG_TRACE("Out surface: {}", reinterpret_cast<void*>(outSurface));

            if (vkInstance == VK_NULL_HANDLE)
            {
                throw std::runtime_error("VkInstance is a null handle");
            }

            if (SDL_Vulkan_CreateSurface(_window, vkInstance, outSurface) != SDL_TRUE)
            {
                throw std::runtime_error("Failed to create window surface");
            }
        }
        catch (const std::bad_any_cast& e)
        {
            SPDLOG_ERROR("Failed to cast window surface arguments: {}", e.what());
        }
    }
} // namespace Template
