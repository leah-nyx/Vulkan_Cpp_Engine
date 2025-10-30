/**
 * @file service_locator.h
 * @brief Defines the Service Locator class for managing dependencies in the Template Engine game.
 *
 * @ingroup service_locator
 *
 * @details This file contains the declaration of the Service Locator class, which is responsible for managing dependencies in the Template Engine game.
 * It provides static methods for accessing various services, such as the window, renderer, input manager, and logger.
 * The Service Locator class uses the Singleton pattern to ensure that only one instance of each service is created.
 *
 * @example
 * The following example shows how to use the Service Locator class:
 *
 * @code{.cpp}
 * // Provide the window service
 * Window* window = new Window();
 * ServiceLocator::Provide(window);
 *
 * // Provide the renderer service
 * Renderer* renderer = new Renderer();
 * RendererSettings settings;
 * ServiceLocator::Provide(renderer, settings);
 *
 * // Provide the input manager service
 * InputManager* inputManager = new InputManager();
 * ServiceLocator::Provide(inputManager);
 *
 * // Provide the logger service
 * Logger* logger = new Logger();
 * ServiceLocator::Provide(logger);
 *
 * // Access the window service
 * Window* window = ServiceLocator::GetWindow();
 *
 * // Access the renderer service
 * Renderer* renderer = ServiceLocator::GetRenderer();
 *
 * // Access the input manager service
 * InputManager* inputManager = ServiceLocator::GetInputManager();
 *
 * // Access the logger service
 * Logger* logger = ServiceLocator::GetLogger();
 *
 * // Shutdown all services
 * ServiceLocator::ShutdownServices();
 * @endcode
 *
 * @note The Service Locator class is a static class and cannot be instantiated.
 *
 * @see Template::ServiceLocator
 * @sa window.h
 * @sa renderer.h
 * @sa input_manager.h
 * @sa logger.h
 */

#pragma once

#include <memory>
#include <template_engine/platform/window.h>
#include <template_engine/rendering/renderer.h>
#include <template_engine/input/input_manager.h>
#include <template_engine/logging/logger.h>

namespace Template
{
    /**
     * @brief The Service Locator class for managing dependencies in the Template Engine game.
     * @ingroup service_locator
     *
     * @details The Service Locator class is responsible for managing dependencies in the Template Engine game.
     * It provides static methods for accessing various services, such as the window, renderer, input manager, and logger.
     * The Service Locator class uses the Singleton pattern to ensure that only one instance of each service is created.
     */
    class ServiceLocator
    {
    public:
        /**
         * @brief Gets the window service.
         * @ingroup service_locator
         *
         * @return A pointer to the window service.
         */
        static inline Window* GetWindow() { return _window.get(); }

        /**
         * @brief Gets the renderer service.
         * @ingroup service_locator
         *
         * @return A pointer to the renderer service.
         */
        static inline Renderer* GetRenderer() { return _renderer.get(); }

        /**
         * @brief Gets the input manager service.
         * @ingroup service_locator
         *
         * @return A pointer to the input manager service.
         */
        static inline InputManager* GetInputManager() { return _inputManager.get(); }

        /**
         * @brief Gets the logger service.
         * @ingroup service_locator
         *
         * @return A pointer to the logger service.
         */
        static inline Logger* GetLogger() { return _logger.get(); }

        /**
         * @brief Provides the window service.
         * @ingroup service_locator
         *
         * @param window A pointer to the window service.
         */
        static inline void Provide(Window* window)
        {
            if (_window != nullptr)
            {
                SPDLOG_CRITICAL("_window != nullptr");
                return;
            }
            _window = std::unique_ptr<Window>(window);
            SPDLOG_INFO("_window nullptr check complete");
        }

        /**
         * @brief Provides the renderer service.
         * @ingroup service_locator
         *
         * @param renderer A pointer to the renderer service.
         * @param settings The settings for the renderer.
         */
        static inline void Provide(Renderer* renderer, RendererSettings settings)
        {
            if (_renderer != nullptr)
            {
                SPDLOG_CRITICAL("_renderer != nullptr");
                return;
            }
            _renderer = std::unique_ptr<Renderer>(renderer);
            SPDLOG_INFO("_renderer nullptr check complete");
            _renderer->Init(settings);
        }

        /**
         * @brief Provides the input manager service.
         * @ingroup service_locator
         *
         * @param inputManager A pointer to the input manager service.
         */
        static inline void Provide(InputManager* inputManager)
        {
            if (_inputManager != nullptr)
            {
                SPDLOG_CRITICAL("_inputManager != nullptr");
                return;
            }
            _inputManager = std::unique_ptr<InputManager>(inputManager);
            SPDLOG_INFO("_inputManager nullptr check complete");
            _inputManager->Init();
        }

        /**
         * @brief Provides the logger service.
         * @ingroup service_locator
         *
         * @param logger A pointer to the logger service.
         */
        static inline void Provide(Logger* logger)
        {
            if (_logger != nullptr)
            {
                SPDLOG_CRITICAL("_logger != nullptr");
                return;
            }
            _logger = std::unique_ptr<Logger>(logger);
            SPDLOG_INFO("_logger nullptr check complete");
        }

        /**
         * @brief Shuts down all services.
         * @ingroup service_locator
         *
         * @details This method shuts down all services in the correct order.
         */
        static inline void ShutdownServices()
        {
            shutdownRenderer();
            shutdownInputManager();
            shutdownWindow();
            shutdownLogger();
        }

    private:
        static inline std::unique_ptr<Window> _window = nullptr;                ///< The window service.
        static inline std::unique_ptr<Renderer> _renderer = nullptr;            ///< The renderer service.
        static inline std::unique_ptr<InputManager> _inputManager = nullptr;    ///< The input manager service.
        static inline std::unique_ptr<Logger> _logger = nullptr;                ///< The logger service.

        /**
         * @brief Shuts down the window service.
         * @ingroup service_locator
         */
        static inline void shutdownWindow()
        {
            SPDLOG_INFO("Shutting down window");
            _window.reset();
            _window = nullptr;
        }

        /**
         * @brief Shuts down the renderer service.
         * @ingroup service_locator
         */
        static inline void shutdownRenderer()
        {
            SPDLOG_INFO("Shutting down renderer");

            if (!_renderer)
                return;

            _renderer->Shutdown();
            _renderer.reset();
            _renderer = nullptr;
        }

        /**
         * @brief Shuts down the input manager service.
         * @ingroup service_locator
         */
        static inline void shutdownInputManager()
        {
            SPDLOG_INFO("Shutting down input manager");
            _inputManager->Shutdown();
            _inputManager.reset();
            _inputManager = nullptr;
        }

        /**
         * @brief Shuts down the logger service.
         * @ingroup service_locator
         */
        static inline void shutdownLogger()
        {
            SPDLOG_INFO("Shutting down logger");
            _logger.reset();
            _logger = nullptr;
        }
    };
} // namespace Template