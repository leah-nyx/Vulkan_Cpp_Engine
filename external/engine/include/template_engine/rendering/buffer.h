/**
 * @file buffer.h
 * @brief Defines the VertexBuffer and IndexBuffer classes for managing vertex and index buffers in the Template Engine game.
 *
 * @ingroup buffer
 *
 * @details This file contains the declaration of the VertexBuffer and IndexBuffer classes, which are responsible for managing vertex and index buffers in the Template Engine game.
 * These classes provide functions to bind the buffers, upload data to the buffers, and retrieve the buffer data.
 *
 * @example
 * The following example shows how to use the VertexBuffer and IndexBuffer classes:
 *
 * @code{.cpp}
 * // Create an instance of the VertexBuffer class
 * std::unique_ptr<VertexBuffer> vertexBuffer = std::make_unique<VertexBuffer>();
 *
 * // Bind the vertex buffer
 * vertexBuffer->Bind();
 *
 * // Upload vertex data to the buffer
 * std::vector<Vertex> vertices = { " vertex data " };
 * vertexBuffer->UploadData(vertices);
 *
 * // Get the vertices from the buffer
 * std::vector<Vertex> bufferVertices = vertexBuffer->GetVertices();
 *
 * // Create an instance of the IndexBuffer class
 * std::unique_ptr<IndexBuffer> indexBuffer = std::make_unique<IndexBuffer>();
 *
 * // Bind the index buffer
 * indexBuffer->Bind();
 *
 * // Upload index data to the buffer
 * std::vector<uint32_t> indices = { " index data " };
 * indexBuffer->UploadData(indices);
 *
 * // Get the count of indices in the buffer
 * size_t indexCount = indexBuffer->GetCount();
 *
 * // Get the indices from the buffer
 * std::vector<uint32_t> bufferIndices = indexBuffer->GetIndices();
 * @endcode
 *
 * @note The VertexBuffer and IndexBuffer classes are abstract classes and cannot be instantiated.
 * The Template Engine game provides concrete implementations of these classes for Vulkan.
 *
 * @see Template::VertexBuffer
 * @see Template::IndexBuffer
 * @sa vulkan_buffer.h
 * @sa Template::VulkanVertexBuffer
 * @sa Template::VulkanIndexBuffer
 * @sa Template::VulkanBuffer
 */

#pragma once

#include <vector>
#include <template_engine/rendering/types.h>
#include <vulkan/vulkan.h>

namespace Template
{
    /**
     * @brief Manages vertex buffers.
     * @ingroup buffer
     *
     * @details The VertexBuffer class is responsible for managing vertex buffers in the Template Engine game.
     * It provides functions to bind the vertex buffer, upload data to the buffer, and retrieve the buffer data.
     *
     * @note The VertexBuffer class is an abstract class and cannot be instantiated.
     * The Template Engine game provides a concrete implementation of this class for Vulkan.
     *
     * @see Template::VulkanVertexBuffer
     * @sa vulkan_buffer.h
     * @sa Template::VulkanBuffer
     */
    class VertexBuffer
    {
    public:
        virtual ~VertexBuffer() = default;

        /**
         * @brief Virtual function for binding the vertex buffer.
         * @ingroup buffer
         */
        virtual void Bind() const = 0;
        
        /**
         * @brief Virtual function for binding the vertex buffer.
         * @ingroup buffer
         *
         * @param cmd The command buffer to bind the vertex buffer to.
         */
        virtual void Bind(VkCommandBuffer cmd) const = 0;

        /**
         * @brief Virtual function for uploading data to the vertex buffer.
         * @ingroup buffer
         *
         * @param vertices The vertices to upload to the vertex buffer.
         */
        virtual void UploadData(const std::vector<Vertex>& vertices) = 0;

        /**
         * @brief Virtual function for getting the vertices from the vertex buffer.
         * @ingroup buffer
         *
         * @return The vertices from the vertex buffer.
         */
        inline virtual std::vector<Vertex> GetVertices() const = 0;
    };

    /**
     * @brief Manages index buffers.
     * @ingroup buffer
     *
     * @details The IndexBuffer class is responsible for managing index buffers in the Template Engine game.
     * It provides functions to bind the index buffer, upload data to the buffer, retrieve the count of indices, and retrieve the buffer data.
     *
     * @note The IndexBuffer class is an abstract class and cannot be instantiated.
     * The Template Engine game provides a concrete implementation of this class for Vulkan.
     *
     * @see Template::VulkanIndexBuffer
     * @sa vulkan_buffer.h
     * @sa Template::VulkanBuffer
     */
    class IndexBuffer
    {
    public:
        virtual ~IndexBuffer() = default;

        /**
         * @brief Virtual function for binding the index buffer.
         * @ingroup buffer
         */
        virtual void Bind() const = 0;

        /**
         * @brief Virtual function for binding the index buffer.
         * @ingroup buffer
         *
         * @param cmd The command buffer to bind the index buffer to.
         */
        virtual void Bind(VkCommandBuffer cmd) const = 0;

        /**
         * @brief Virtual function for uploading data to the index buffer.
         * @ingroup buffer
         *
         * @param indices The indices to upload to the index buffer.
         */
        virtual void UploadData(const std::vector<uint32_t>& indices) = 0;

        /**
         * @brief Virtual function for getting the count of indices in the index buffer.
         * @ingroup buffer
         *
         * @return The count of indices in the index buffer.
         */
        virtual size_t GetCount() const = 0;

        /**
         * @brief Virtual function for getting the indices from the index buffer.
         * @ingroup buffer
         *
         * @return The indices from the index buffer.
         */
        inline virtual std::vector<uint32_t> GetIndices() const = 0;
    };
} // namespace Template