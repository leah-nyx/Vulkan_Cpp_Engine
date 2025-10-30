/**
 * @file game.cpp
 * @brief Implements the Game class for managing the Template Engine game.
 *
 * @ingroup game
 *
 * @details This file contains the implementation of the Game class, which is responsible for managing the Template Engine game.
 * It provides methods for initializing and shutting down game services, as well as running the game loop.
 *
 * @example
 * The following example shows how to create a game instance and run the game:
 *
 * @code{.cpp}
 * // Create a new game instance
 * Game game("My Game");
 *
 * // Initialize game services
 * game.initializeServices();
 *
 * // Run the game loop
 * game.Run();
 *
 * // Shut down game services
 * game.shutdownServices();
 * @endcode
 *
 * @note The Game class is an abstract base class and cannot be instantiated directly.
 * The Template Engine game provides a concrete implementation of the Game class called TemplateGame, which can be used to manage your game.
 *
 * @see Template::Game
 * @sa TemplateGame
 */

#include <template_engine/core/game.h>
#include <template_engine/service_locator.h>
#include <template_engine/logging/logger.h>
#include <rendering/vulkan/vulkan_renderer.h>
#include <template_engine/settings.h>
#include <platform/sdl_window.h>
#include <input/sdl/sdl_input.h>

/**
 * @namespace Template
 * @brief The default namespace for the Template Engine.
 *
 * @ingroup core
 *
 * @details This namespace contains all classes, functions, and variables used by the Template Engine, except for the main function and the TemplateGame class.
 */
namespace Template
{
    /**
     * @brief Constructs a new Game object with the specified window title.
     * @ingroup game
     *
     * @param windowTitle The title of the game window.
     */
    Game::Game(const std::string& windowTitle) : _title(std::move(windowTitle))
    {
        initializeServices();
    }

    /**
     * @brief Destroys the Game object and shuts down game services.
     * @ingroup game
     */
    Game::~Game()
    {
        shutdownServices();
    }

    /**
     * @brief Runs the game loop.
     * @ingroup game
     *
     * @details The game loop polls events, calculates delta time, and updates the game state.
     * It continues running until the game is no longer running (e.g., when the window is closed).
     *
     * @note Due to this function polling events, it should be called in the main thread, and no other logic should be run in the main thread.
     * Any window events will block the main thread until they are processed, so it is recommended to not run any other logic in the main thread.
     *
     * @sa Template::Game::initializeServices()
     * @sa Template::Game::shutdownServices()
     * @sa TemplateGame
     */
    void Game::Run()
    {
        while (ServiceLocator::GetInputManager()->IsRunning())
        {
            // Calculate deltaTime
            auto currentTime = std::chrono::high_resolution_clock::now();
            float deltaTime = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - _lastUpdate).count();
            _lastUpdate = std::chrono::high_resolution_clock::now();
        }

        SPDLOG_INFO("Game loop stopped");
    }

    /**
     * @brief Initializes game services.
     * @ingroup game
     *
     * @details This method initializes the logger, window, input system, and renderer services.
     * It also opens the game window and sets up the renderer settings.
     */
    void Game::initializeServices()
    {
        // Initialize logger
        SPDLOG_INFO("Initializing logger");
        ServiceLocator::Provide(new Logger());
        SPDLOG_TRACE("Logger initialized, address: {}", reinterpret_cast<void*>(ServiceLocator::GetLogger()));
        
        // Provide a window
        SPDLOG_INFO("Providing window");
        ServiceLocator::Provide(new SDLWindow());
        SPDLOG_TRACE("Window provided, address: {}", reinterpret_cast<void*>(ServiceLocator::GetWindow()));
        
        // Open window
        if (!Settings::Get<int>("windowWidth").success)
        {
            SPDLOG_ERROR("Failed to get window width setting, using default");
            Settings::Set("windowWidth", 1280);
        }

        if (!Settings::Get<int>("windowHeight").success)
        {
            SPDLOG_ERROR("Failed to get window height setting, using default");
            Settings::Set("windowHeight", 720);
        }

        SPDLOG_INFO("Opening window");
        ServiceLocator::GetWindow()->OpenWindow({
            .title = _title,
            .width = static_cast<unsigned int>(Settings::Get<int>("windowWidth").value),
            .height = static_cast<unsigned int>(Settings::Get<int>("windowHeight").value)
        });

        // Initialize input system
        SPDLOG_INFO("Initializing input system");
        ServiceLocator::Provide(new SDLInputManager());
        SPDLOG_TRACE("Input system initialized, address: {}", reinterpret_cast<void*>(ServiceLocator::GetInputManager()));

        // Initialize renderer
        SPDLOG_DEBUG("Initializing renderer settings");
        RendererSettings settings
        {
            .ApplicationName = _title
        };

        SPDLOG_INFO("Initializing renderer");
        ServiceLocator::Provide(new VulkanRenderer(), settings);
        SPDLOG_TRACE("Renderer initialized, address: {}", reinterpret_cast<void*>(ServiceLocator::GetRenderer()));
    }

    /**
     * @brief Shuts down game services.
     * @ingroup game
     *
     * @details This method shuts down all game services by calling the `ShutdownServices()` method on the ServiceLocator.
     */
    void Game::shutdownServices()
    {
        SPDLOG_INFO("Shutting down services");
        ServiceLocator::ShutdownServices();
    }
} // namespace Template
