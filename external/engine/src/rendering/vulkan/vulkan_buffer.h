/**
 * @file vulkan_buffer.h
 * @brief Contains the definitions of the VulkanBuffer struct, VulkanVertexBuffer class, and VulkanIndexBuffer class for managing Vulkan buffers.
 *
 * @ingroup buffer
 *
 * @details This file contains the definitions of the VulkanBuffer struct, VulkanVertexBuffer class, and VulkanIndexBuffer class.
 * The VulkanBuffer struct represents a Vulkan buffer and provides functions for uploading data to the buffer.
 * The VulkanVertexBuffer class is a concrete implementation of the VertexBuffer abstract class and represents a Vulkan vertex buffer.
 * It provides functions for binding the buffer, uploading vertex data, and retrieving the vertices.
 * The VulkanIndexBuffer class is a concrete implementation of the IndexBuffer abstract class and represents a Vulkan index buffer.
 * It provides functions for binding the buffer, uploading index data, and retrieving the indices.
 * The file also includes the necessary headers and defines the member variables and functions of the classes.
 *
 * @example
 * The following example shows how to use the VulkanBuffer struct, VulkanVertexBuffer class, and VulkanIndexBuffer class:
 * 
 * @code{.cpp}
 * // Create a new Vulkan buffer
 * auto buffer = std::make_shared<VulkanBuffer>(renderer->GetAllocator(), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
 *
 * // Upload data to the Vulkan buffer
 * buffer->UploadData(vertices);
 *
 * // Create a new Vulkan vertex buffer
 * auto vertexBuffer = std::make_shared<VulkanVertexBuffer>(renderer);
 *
 * // Upload vertex data to the Vulkan vertex buffer
 * vertexBuffer->UploadData(vertices);
 *
 * // Bind the Vulkan vertex buffer
 * vertexBuffer->Bind();
 *
 * // Create a new Vulkan index buffer
 * auto indexBuffer = std::make_shared<VulkanIndexBuffer>(renderer);
 *
 * // Upload index data to the Vulkan index buffer
 * indexBuffer->UploadData(indices);
 *
 * // Bind the Vulkan index buffer
 * indexBuffer->Bind();
 * @endcode
 *
 * @note These classes are concrete implementations of the VertexBuffer and IndexBuffer abstract classes.
 *
 * @see buffer.h
 * @see Template::VulkanBuffer
 * @see Template::VulkanVertexBuffer
 * @see Template::VulkanIndexBuffer
 * @sa vulkan_renderer.h
 */

#pragma once

#include <template_engine/rendering/buffer.h>
#include <vector>
#include "vulkan_renderer.h"

namespace Template
{
    /**
     * @brief Represents a Vulkan buffer and provides functions for uploading data to the buffer.
     * @ingroup vulkan_buffer
     *
     * @details This struct represents a Vulkan buffer and provides functions for uploading data to the buffer.
     * It includes a constructor and a destructor for creating and destroying the buffer.
     * The struct also includes functions for uploading data to the buffer and retrieving information about the buffer.
     *
     * @note This struct is used by the VulkanVertexBuffer and VulkanIndexBuffer classes to manage Vulkan buffers.
     *
     * @see Template::VulkanVertexBuffer
     * @see Template::VulkanIndexBuffer
     * @sa buffer.h
     */
    struct VulkanBuffer
    {
        VulkanBuffer(VmaAllocator* allocator, VkBufferUsageFlags usageFlags, VmaMemoryUsage memoryUsage, VulkanRenderer* renderer);
        ~VulkanBuffer();

        void UploadData(int* data, uint32_t bufferSize);
        void UploadData(uint32_t bufferSize);

        /**
         * @brief Retrieves the Vulkan buffer.
         * @ingroup vulkan_buffer
         *
         * @details This function retrieves the Vulkan buffer.
         *
         * @return The Vulkan buffer.
         */
        [[nodiscard]] VkBuffer GetBuffer() const { return _buffer.Buffer; }

        /**
         * @brief Retrieves the VMA allocation for the Vulkan buffer.
         * @ingroup vulkan_buffer
         *
         * @details This function retrieves the VMA allocation for the Vulkan buffer.
         *
         * @return The VMA allocation for the Vulkan buffer.
         */
        [[nodiscard]] VmaAllocation GetAllocation() const { return _buffer.Allocation; }

        /**
         * @brief Retrieves the size of the Vulkan buffer.
         * @ingroup vulkan_buffer
         *
         * @details This function retrieves the size of the Vulkan buffer.
         *
         * @return The size of the Vulkan buffer.
         */
        [[nodiscard]] size_t GetBufferSize() const { return _bufferSize; }

        /**
         * @brief Checks if the Vulkan buffer is allocated.
         * @ingroup vulkan_buffer
         *
         * @details This function checks if the Vulkan buffer is allocated.
         *
         * @return True if the Vulkan buffer is allocated, false otherwise.
         */
        [[nodiscard]] inline bool IsAllocated() const { return _buffer.Buffer != VK_NULL_HANDLE; }

    private:
        void createBuffer(uint32_t bufferSize);
        void clearBuffer();

        VulkanRenderer* _renderer;                                  ///< The VulkanRenderer object used for rendering.

        VmaAllocator* _allocator { nullptr };                       ///< The VMA allocator used for allocating memory for the buffer.
        VkBufferUsageFlags _usageFlags;                             ///< The Vulkan buffer usage flags.
        VmaMemoryUsage _memoryUsage;                                ///< The VMA memory usage for the buffer.
        size_t _bufferSize { 0 };                                   ///< The size of the Vulkan buffer.

        AllocatedBuffer _buffer { VK_NULL_HANDLE, VK_NULL_HANDLE }; ///< The AllocatedBuffer struct containing the Vulkan buffer and VMA allocation.
    };

    /**
     * @brief Represents a Vulkan vertex buffer and provides functions for managing the buffer.
     * @ingroup vulkan_vertex_buffer
     *
     * @details This class represents a Vulkan vertex buffer and provides functions for managing the buffer.
     * It is a concrete implementation of the VertexBuffer abstract class.
     * The class includes a constructor and member functions for binding the buffer, uploading vertex data, and retrieving the vertices.
     *
     * @note This class is a concrete implementation of the VertexBuffer abstract class.
     *
     * @see Template::VertexBuffer
     * @sa buffer.h
     */
    class VulkanVertexBuffer : public VertexBuffer
    {
    public:
        explicit VulkanVertexBuffer(VulkanRenderer* renderer);
        ~VulkanVertexBuffer() override;

        void Bind() const override;
        void Bind(VkCommandBuffer cmd) const override;

        void UploadData(const std::vector<Vertex>& vertices) override;

        /**
         * @brief Retrieves the vertices from the Vulkan vertex buffer.
         * @ingroup vulkan_vertex_buffer
         *
         * @details This function retrieves the vertices from the Vulkan vertex buffer.
         *
         * @return The vector of vertices.
         */
        inline std::vector<Vertex> GetVertices() const override { return _vertices; }

    private:
        VulkanRenderer* _renderer;                          ///< The VulkanRenderer object used for rendering.
        std::shared_ptr<VulkanBuffer> _buffer { nullptr };  ///< The shared pointer to the Vulkan buffer.
        std::vector<Vertex> _vertices;                      ///< The vector of vertices.
    };

    /**
     * @brief Represents a Vulkan index buffer and provides functions for managing the buffer.
     * @ingroup vulkan_index_buffer
     *
     * @details This class represents a Vulkan index buffer and provides functions for managing the buffer.
     * It is a concrete implementation of the IndexBuffer abstract class.
     * The class includes a constructor and member functions for binding the buffer, uploading index data, and retrieving the indices.
     *
     * @note This class is a concrete implementation of the IndexBuffer abstract class.
     *
     * @see Template::IndexBuffer
     * @sa buffer.h
     */
    class VulkanIndexBuffer : public IndexBuffer
    {
    public:
        explicit VulkanIndexBuffer(VulkanRenderer* renderer);
        ~VulkanIndexBuffer() override;

        void Bind() const override;
        void Bind(VkCommandBuffer cmd) const override;

        void UploadData(const std::vector<uint32_t>& indices) override;

        /**
         * @brief Retrieves the number of indices in the Vulkan index buffer.
         * @ingroup vulkan_index_buffer
         *
         * @details This function retrieves the number of indices in the Vulkan index buffer.
         *
         * @return The number of indices.
         */
        inline size_t GetCount() const override { return _count; }

        /**
         * @brief Retrieves the indices from the Vulkan index buffer.
         * @ingroup vulkan_index_buffer
         *
         * @details This function retrieves the indices from the Vulkan index buffer.
         *
         * @return The vector of indices.
         */
        inline std::vector<uint32_t> GetIndices() const override { return _indices; }

    private:
        VulkanRenderer* _renderer;                          ///< The VulkanRenderer object used for rendering.
        std::shared_ptr<VulkanBuffer> _buffer { nullptr };  ///< The shared pointer to the Vulkan buffer.
        size_t _count { 0 };                                ///< The number of indices.
        std::vector<uint32_t> _indices;                     ///< The vector of indices.
    };
} // namespace Template