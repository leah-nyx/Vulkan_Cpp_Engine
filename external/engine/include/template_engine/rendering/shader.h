/**
 * @file shader.h
 * @brief Defines the Shader class for managing shaders in the Template Engine game.
 *
 * @ingroup shader
 *
 * @details This file contains the declaration of the Shader class, which is responsible for managing shaders in the Template Engine game.
 * It includes the necessary headers from the template_engine/rendering/buffer.h file for vertex and index buffer functionality.
 *
 * @example
 * The following example shows how to create a shader instance and load shaders from source code or an OBJ file:
 *
 * @code{.cpp}
 * // Create an instance of the Shader class
 * std::unique_ptr<Shader> shader = std::make_unique<Shader>();
 *
 * // Bind the shader
 * shader->Bind();
 *
 * // Bind the shader to a command buffer
 * VkCommandBuffer cmd = " command buffer ";
 * shader->Bind(cmd);
 *
 * // Load vertex and fragment shaders from source code
 * std::string vertexShaderSource = " vertex shader source code ";
 * std::string fragmentShaderSource = " fragment shader source code ";
 * shader->Load(std::move(vertexShaderSource), std::move(fragmentShaderSource));
 *
 * // Load vertex and fragment shaders from an OBJ file
 * std::string filePath = " path to OBJ file ";
 * shader->LoadFromObj(std::move(filePath));
 *
 * // Get the vertex buffer associated with the shader
 * std::shared_ptr<VertexBuffer> vertexBuffer = shader->GetVertexBuffer();
 *
 * // Get the index buffer associated with the shader
 * std::shared_ptr<IndexBuffer> indexBuffer = shader->GetIndexBuffer();
 * @endcode
 *
 * @note The Shader class is an abstract class and cannot be instantiated.
 * The Template Engine game provides concrete implementations of this class for Vulkan.
 *
 * @see Template::Shader
 * @sa vulkan_shader.h
 * @sa Template::VulkanShader
 */

#pragma once

#include <string>
#include <vector>
#include <memory>
#include <vulkan/vulkan.h>
#include <template_engine/rendering/buffer.h>

namespace Template
{
    /**
     * @brief Manages shaders.
     * @ingroup shader
     *
     * @details The Shader class is responsible for managing shaders in the Template Engine game.
     * It provides functions to bind the shader, load shaders from source code or an OBJ file, and retrieve the associated vertex and index buffers.
     *
     * @note The Shader class is an abstract class and cannot be instantiated.
     * The Template Engine game provides concrete implementations of this class for Vulkan.
     *
     * @see Template::VulkanShader
     * @sa vulkan_shader.h
     */
    class Shader
    {
    public:
        virtual ~Shader() = default;

        /**
         * @brief Virtual function for binding the shader.
         * @ingroup shader
         */
        virtual void Bind() = 0;
        
        /**
         * @brief Virtual function for binding the shader.
         * @ingroup shader
         *
         * @param cmd The command buffer to bind the shader to.
         */
        virtual void Bind(VkCommandBuffer cmd) = 0;

        /**
         * @brief Virtual function for loading shaders from source code.
         * @ingroup shader
         *
         * @param vertexShader The vertex shader source code.
         * @param fragmentShader The fragment shader source code.
         */
        virtual void Load(const std::string&& vertexShader, const std::string&& fragmentShader) = 0;

        /**
         * @brief Virtual function for loading shaders from an OBJ file.
         * @ingroup shader
         *
         * @param filePath The path to the OBJ file.
         */
        virtual void LoadFromObj(const std::string&& filePath) = 0;

        /**
         * @brief Virtual function for getting the vertex buffer associated with the shader.
         * @ingroup shader
         *
         * @return The vertex buffer associated with the shader.
         */
        inline virtual std::shared_ptr<VertexBuffer> GetVertexBuffer() const = 0;

        /**
         * @brief Virtual function for getting the index buffer associated with the shader.
         * @ingroup shader
         *
         * @return The index buffer associated with the shader.
         */
        inline virtual std::shared_ptr<IndexBuffer> GetIndexBuffer() const = 0;
    };
} // namespace Template