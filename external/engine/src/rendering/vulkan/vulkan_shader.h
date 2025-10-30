/**
 * @file vulkan_shader.h
 * @brief Contains the declaration of the VulkanShader class.
 *
 * @ingroup vulkan_shader
 *
 * @details This file contains the declaration of the VulkanShader class, which is responsible for loading and binding shaders using Vulkan.
 * The VulkanShader class provides a convenient way to load and bind shaders using Vulkan API calls.
 *
 * @example
 * The following example shows how to create a VulkanShader instance and load shaders from source code or an OBJ file:
 *
 * @code{.cpp}
 * // Create a new shader
 * std::shared_ptr<VulkanShader> shader = std::make_shared<VulkanShader>();
 *
 * // Load the shader
 * shader->Load("shaders/vert.spv", "shaders/frag.spv");
 *
 * // Load a mesh from an OBJ file
 * shader->LoadFromObj("models/monkey.obj");
 *
 * // Bind the shader
 * shader->Bind();
 * @endcode
 *
 * @note The VulkanShader class is a concrete implementation of the Shader class.
 * It is responsible for loading and binding shaders using Vulkan.
 *
 * @see Template::VulkanShader
 * @see Template::Shader
 * @sa shader.h
 */

#pragma once

#include <template_engine/rendering/shader.h>
#include "vulkan_renderer.h"
#include "vulkan_buffer.h"

namespace Template
{
    /**
     * @brief Loads and binds shaders using Vulkan.
     * @ingroup vulkan_shader
     *
     * @details The VulkanShader class is responsible for loading and binding shaders using Vulkan.
     * It provides functions to load shaders from source code or an OBJ file, as well as bind the shader.
     *
     * @note The VulkanShader class is a concrete implementation of the Shader class.
     * It is responsible for loading and binding shaders using Vulkan.
     *
     * @see Template::Shader
     * @sa shader.h
     */
    class VulkanShader : public Shader
    {
        friend class VulkanRenderer;
        
    public:
        VulkanShader(VulkanRenderer* renderer);
        ~VulkanShader() override;

        void Bind() override;
        void Bind(VkCommandBuffer cmd) override;
        void Load(const std::string&& vertexShader, const std::string&& fragmentShader) override;
        void LoadFromObj(const std::string&& fileName) override;

        /**
         * @brief Gets the vertex buffer associated with the shader.
         * @ingroup vulkan_shader
         *
         * @return A shared pointer to the vertex buffer associated with the shader.
         */
        inline std::shared_ptr<VertexBuffer> GetVertexBuffer() const override { return _vertexBuffer; }

        /**
         * @brief Gets the index buffer associated with the shader.
         * @ingroup vulkan_shader
         *
         * @return A shared pointer to the index buffer associated with the shader.
         */
        inline std::shared_ptr<IndexBuffer> GetIndexBuffer() const override { return _indexBuffer; }

    private:
        VulkanRenderer* _renderer { nullptr };  ///< The renderer instance.

        // Vulkan handles
        VkPipelineLayout _meshPipelineLayout { VK_NULL_HANDLE };    ///< The mesh pipeline layout.
        VkPipeline _meshPipeline { VK_NULL_HANDLE };                ///< The mesh pipeline.

        // Buffers
        std::shared_ptr<VertexBuffer> _vertexBuffer { nullptr };    ///< The vertex buffer.
        std::shared_ptr<IndexBuffer> _indexBuffer { nullptr };      ///< The index buffer.
    };
} // namespace Template
