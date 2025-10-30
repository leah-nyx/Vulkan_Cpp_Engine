/**
 * @file renderer.h
 * @brief Defines the Renderer class for rendering functionality in the Template Engine game.
 *
 * @ingroup rendering
 *
 * @details This file contains the declaration of the Renderer class, which is responsible for rendering functionality in the Template Engine game.
 * It includes the necessary headers from the template_engine/rendering directory for shader, vertex buffer, and index buffer functionality.
 *
 * @example
 * The following example shows how to create a renderer instance and render a frame:
 *
 * @code{.cpp}
 * // Create an instance of the Renderer class
 * std::unique_ptr<Renderer> renderer = std::make_unique<Renderer>();
 *
 * // Initialize the renderer
 * RendererSettings settings;
 * settings.ApplicationName = "Template Engine";
 * renderer->Init(settings);
 *
 * // Create a shader
 * std::shared_ptr<Shader> shader = renderer->CreateShader();
 *
 * // Create a vertex buffer
 * std::shared_ptr<VertexBuffer> vertexBuffer = renderer->CreateVertexBuffer();
 *
 * // Create an index buffer
 * std::shared_ptr<IndexBuffer> indexBuffer = renderer->CreateIndexBuffer();
 *
 * // Render a frame
 * renderer->renderFrame();
 *
 * // Shutdown the renderer
 * renderer->Shutdown();
 * @endcode
 *
 * @note The Renderer class is an abstract class and cannot be instantiated.
 * The Template Engine game provides concrete implementations of this class for Vulkan.
 *
 * @see Template::Renderer
 * @sa vulkan_renderer.h
 * @sa Template::VulkanRenderer
 */

#pragma once

#include <template_engine/rendering/shader.h>
#include <template_engine/rendering/buffer.h>
#include <string>
#include <memory>
#include <any>

namespace Template
{
    /**
     * @brief Defines the settings for the Renderer class.
     * @ingroup rendering
     *
     * @details The RendererSettings struct defines the settings for the Renderer class, including the application name.
     */
    struct RendererSettings
    {
        std::string ApplicationName; ///< The name of the application.
    };

    /**
     * @brief Provides rendering functionality for the game.
     * @ingroup rendering
     *
     * @details The Renderer class is responsible for rendering functionality in the Template Engine game.
     * It provides functions to initialize and shutdown the renderer, as well as create shaders, vertex buffers, and index buffers.
     *
     * @note The Renderer class is an abstract class and cannot be instantiated.
     * The Template Engine game provides concrete implementations of this class for Vulkan.
     *
     * @see Template::VulkanRenderer
     * @sa vulkan_renderer.h
     */
    class Renderer
    {
    public:
        virtual ~Renderer() = default;

        /**
         * @brief Virtual function for initializing the renderer with the specified settings.
         * @ingroup rendering
         *
         * @param settings The settings for the renderer.
         */
        virtual void Init(RendererSettings settings) = 0;

        /**
         * @brief Virtual function for shutting down the renderer.
         * @ingroup rendering
         */
        virtual void Shutdown() = 0;

        /**
         * @brief Virtual function to check if the renderer is initialized.
         * @ingroup rendering
         *
         * @return True if the renderer is initialized, false otherwise.
         */
        virtual bool IsInitialized() const = 0;

        /**
         * @brief Virtual function for creating a shader.
         * @ingroup rendering
         *
         * @return A shared pointer to the shader.
         */
        virtual std::shared_ptr<Shader> CreateShader() = 0;

        /**
         * @brief Virtual function for creating a vertex buffer.
         * @ingroup rendering
         *
         * @return A shared pointer to the vertex buffer.
         */
        virtual std::shared_ptr<VertexBuffer> CreateVertexBuffer() = 0;

        /**
         * @brief Virtual function for creating an index buffer.
         * @ingroup rendering
         *
         * @return A shared pointer to the index buffer.
         */
        virtual std::shared_ptr<IndexBuffer> CreateIndexBuffer() = 0;

        virtual void PushInputQueue(const std::any& event) = 0;
    };
} // namespace Template