/**
 * @file vulkan_buffer.cpp
 * @brief Implementation of the VulkanBuffer, VulkanVertexBuffer, and VulkanIndexBuffer classes.
 *
 * @ingroup buffer
 *
 * @details This file contains the implementation of the VulkanBuffer, VulkanVertexBuffer, and VulkanIndexBuffer classes.
 * These classes provide functionality for creating and managing Vulkan buffers for vertex and index data.
 * The VulkanBuffer class is a base class that handles the creation and destruction of Vulkan buffers.
 * The VulkanVertexBuffer and VulkanIndexBuffer classes inherit from VulkanBuffer and provide additional functionality for binding and uploading data specific to vertex and index buffers.
 *
 * @example
 * The following example shows how to use the VulkanBuffer, VulkanVertexBuffer, and VulkanIndexBuffer classes:
 *
 * @code{.cpp}
 * // Create a new VulkanBuffer object
 * auto buffer = std::make_shared<VulkanBuffer>(&_allocator, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
 *
 * // Upload data to the buffer
 * buffer->UploadData((int*)vertices.data(), bufferSize);
 *
 * // Create a new VulkanVertexBuffer object
 * auto vertexBuffer = std::make_shared<VulkanVertexBuffer>(this);
 *
 * // Upload vertex data to the vertex buffer
 * vertexBuffer->UploadData(vertices);
 *
 * // Bind the vertex buffer
 * vertexBuffer->Bind();
 *
 * // Create a new VulkanIndexBuffer object
 * auto indexBuffer = std::make_shared<VulkanIndexBuffer>(this);
 *
 * // Upload index data to the index buffer
 * indexBuffer->UploadData(indices);
 *
 * // Bind the index buffer
 * indexBuffer->Bind();
 * @endcode
 *
 * @see vulkan_buffer.h
 * @see Template::VulkanBuffer
 * @see Template::VulkanVertexBuffer
 * @see Template::VulkanIndexBuffer
 * @sa Template::VulkanRenderer
 * @sa buffer.h
 * @sa Template::VertexBuffer
 * @sa Template::IndexBuffer
 */

#include <template_engine/logging/logger.h>
#include "vulkan_buffer.h"
#include "vulkan_utilities.h"

namespace Template
{
    /*
     * VulkanBuffer
     */

    /**
     * @brief Constructs a VulkanBuffer object with the specified allocator, usage flags, and memory usage.
     * @ingroup vulkan_buffer
     *
     * @details This constructor initializes a VulkanBuffer object with the specified allocator, usage flags, and memory usage.
     * It takes ownership of the allocator and stores it in the `_allocator` member variable.
     * The usage flags and memory usage are stored in the `_usageFlags` and `_memoryUsage` member variables, respectively.
     *
     * @param allocator The VmaAllocator used for buffer allocation and deallocation.
     * @param usageFlags The VkBufferUsageFlags specifying the intended usage of the buffer.
     * @param memoryUsage The VmaMemoryUsage specifying the memory usage of the buffer.
     */
    VulkanBuffer::VulkanBuffer(VmaAllocator* allocator, VkBufferUsageFlags usageFlags, VmaMemoryUsage memoryUsage, VulkanRenderer* renderer)
        : _allocator(std::move(allocator)), _usageFlags(std::move(usageFlags)), _memoryUsage(std::move(memoryUsage)), _renderer(std::move(renderer)) {}

    /**
     * @brief Destructor for the VulkanBuffer object.
     * @ingroup vulkan_buffer
     *
     * @details This destructor clears the buffer by calling the `clearBuffer` function.
     */
    VulkanBuffer::~VulkanBuffer()
    {
        clearBuffer();
    }

    /**
     * @brief Uploads data to the buffer.
     * @ingroup vulkan_buffer
     *
     * @details This function uploads the specified data to the buffer.
     * If the buffer size does not match the specified data size or the buffer is not yet created, a new buffer is created with the specified size.
     * The data is then copied to the buffer using `memcpy`.
     *
     * @param data A pointer to the data to be uploaded.
     * @param bufferSize The size of the data to be uploaded.
     *
     * @see VulkanRenderer::createVertexBuffer
     * @see VulkanRenderer::createIndexBuffer
     * @sa vulkan_renderer.h
     * @sa vulkan_buffer.h
     */
    void VulkanBuffer::UploadData(int* data, uint32_t bufferSize)
    {
        if (_bufferSize != bufferSize || _buffer.Buffer != VK_NULL_HANDLE)
        {
            createBuffer(bufferSize);
        }

        void* tempData;
        AllocatedBuffer stagingBuffer = _renderer->createBuffer(bufferSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VMA_MEMORY_USAGE_CPU_ONLY);

        vmaMapMemory(*_allocator, stagingBuffer.Allocation, &tempData);
        memcpy(tempData, data, bufferSize);
        vmaUnmapMemory(*_allocator, stagingBuffer.Allocation);

        _renderer->immediateSubmit([&](VkCommandBuffer cmd)
        {
            VkBufferCopy2 bufferCopy { VK_STRUCTURE_TYPE_BUFFER_COPY_2 };
            bufferCopy.pNext = nullptr;
            bufferCopy.srcOffset = 0;
            bufferCopy.dstOffset = 0;
            bufferCopy.size = bufferSize;

            VkCopyBufferInfo2 copyBufferInfo { VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2 };
            copyBufferInfo.pNext = nullptr;
            copyBufferInfo.srcBuffer = stagingBuffer.Buffer;
            copyBufferInfo.dstBuffer = _buffer.Buffer;
            copyBufferInfo.regionCount = 1;
            copyBufferInfo.pRegions = &bufferCopy;

            vkCmdCopyBuffer2(cmd, &copyBufferInfo);
        });

        vmaDestroyBuffer(*_allocator, stagingBuffer.Buffer, stagingBuffer.Allocation);
    }

    /**
     * @brief Uploads data to the buffer without specifying the data.
     * @ingroup vulkan_buffer
     *
     * @details This function uploads data to the buffer without specifying the data.
     * If the buffer size does not match the specified size or the buffer is not yet created, a new buffer is created with the specified size.
     *
     * @param bufferSize The size of the data to be uploaded.
     *
     * @see VulkanRenderer::createVertexBuffer
     * @see VulkanRenderer::createIndexBuffer
     * @sa vulkan_renderer.h
     * @sa vulkan_buffer.h
     */
    void VulkanBuffer::UploadData(uint32_t bufferSize)
    {
        if (_bufferSize != bufferSize || _buffer.Buffer != VK_NULL_HANDLE)
        {
            createBuffer(bufferSize);
        }
    }

    /**
     * @brief Creates a new buffer with the specified size.
     * @ingroup vulkan_buffer
     *
     * @details This function creates a new buffer with the specified size.
     * It first clears the existing buffer by calling the `clearBuffer` function.
     * Then, it sets the `_bufferSize` member variable to the specified size.
     * It creates a `VkBufferCreateInfo` struct with the specified size and usage flags.
     * It also creates a `VmaAllocationCreateInfo` struct with the specified memory usage.
     * Finally, it calls `vmaCreateBuffer` to create the buffer and allocation.
     *
     * @param bufferSize The size of the buffer to be created.
     *
     * @see VulkanBuffer::clearBuffer
     * @sa vulkan_buffer.h
     * @sa vulkan_renderer.h
     */
    void VulkanBuffer::createBuffer(uint32_t bufferSize)
    {
        clearBuffer();
        _bufferSize = bufferSize;

        _buffer = _renderer->createBuffer(_bufferSize, _usageFlags, _memoryUsage);
    }

    /**
     * @brief Clears the buffer.
     * @ingroup vulkan_buffer
     *
     * @details This function clears the buffer by destroying the buffer and resetting the member variables.
     * If the buffer is not `VK_NULL_HANDLE`, it calls `vmaDestroyBuffer` to destroy the buffer and deallocate the memory.
     * It then sets the `_buffer.Buffer` and `_buffer.Allocation` member variables to `VK_NULL_HANDLE`.
     *
     * @see VulkanBuffer::createBuffer
     * @sa vulkan_buffer.h
     * @sa vulkan_renderer.h
     */
    void VulkanBuffer::clearBuffer()
    {
        if (_buffer.Buffer != VK_NULL_HANDLE)
        {
            vmaDestroyBuffer(*_allocator, _buffer.Buffer, _buffer.Allocation);
            _buffer.Buffer = VK_NULL_HANDLE;
            _buffer.Allocation = VK_NULL_HANDLE;
        }
    }

    /*
     * VulkanVertexBuffer
     */

    /**
     * @brief Constructs a VulkanVertexBuffer object with the specified renderer.
     * @ingroup vulkan_vertex_buffer
     *
     * @details This constructor initializes a VulkanVertexBuffer object with the specified renderer.
     * It creates a shared pointer to a VulkanBuffer object with the specified allocator, usage flags, and memory usage.
     * The VulkanBuffer object is stored in the `_buffer` member variable.
     *
     * @param renderer The VulkanRenderer used for buffer creation and management.
     *
     * @see Template::VulkanVertexBuffer
     * @see Template::VulkanBuffer
     * @sa vulkan_buffer.h
     * @sa vulkan_renderer.h
     */
    VulkanVertexBuffer::VulkanVertexBuffer(VulkanRenderer* renderer) : _renderer(std::move(renderer))
    {
        _buffer = std::make_shared<VulkanBuffer>(&_renderer->_allocator, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, VMA_MEMORY_USAGE_GPU_ONLY, _renderer);
        SPDLOG_TRACE("Buffer: {}", reinterpret_cast<void*>(_buffer.get()));
    }

    /**
     * @brief Destructor for the VulkanVertexBuffer object.
     * @ingroup vulkan_vertex_buffer
     *
     * @details This destructor destroys the VulkanVertexBuffer object by resetting the shared pointer to the VulkanBuffer object.
     *
     * @see Template::VulkanVertexBuffer
     * @see Template::VulkanBuffer
     */
    VulkanVertexBuffer::~VulkanVertexBuffer()
    {
        SPDLOG_DEBUG("Destroying vertex buffer");
        if (_buffer != nullptr)
        {
            _buffer.reset();
            _buffer = nullptr;
        }
    }

    /**
     * @brief Binds the vertex buffer.
     * @ingroup vulkan_vertex_buffer
     *
     * @details This function binds the vertex buffer to the current frame's main command buffer.
     * If the buffer is allocated, it calls `vkCmdBindVertexBuffers` to bind the buffer.
     *
     * @see Template::VulkanRenderer::getCurrentFrame()
     * @see Template::VulkanBuffer
     * @sa vulkan_buffer.h
     */
    void VulkanVertexBuffer::Bind() const
    {
        if (_buffer && _buffer->IsAllocated())
        {
            VkDeviceSize offset { 0 };
            VkBuffer buffers[1] { _buffer->GetBuffer() };
            vkCmdBindVertexBuffers(_renderer->getCurrentFrame().MainCommandBuffer, 0, 1, buffers, &offset);
        }
    }

    /**
     * @brief Binds the vertex buffer to the specified command buffer.
     * @ingroup vulkan_vertex_buffer
     *
     * @details This function binds the vertex buffer to the specified command buffer.
     * If the buffer is allocated, it calls `vkCmdBindVertexBuffers` to bind the buffer.
     *
     * @param cmd The command buffer to bind the vertex buffer to
     *
     * @see Template::VulkanBuffer
     */
    void VulkanVertexBuffer::Bind(VkCommandBuffer cmd) const
    {
        if (_buffer && _buffer->IsAllocated())
        {
            VkDeviceSize offset { 0 };
            VkBuffer buffers[1] { _buffer->GetBuffer() };
            vkCmdBindVertexBuffers(cmd, 0, 1, buffers, &offset);
        }
    }

    /**
     * @brief Uploads vertex data to the vertex buffer.
     * @ingroup vulkan_vertex_buffer
     *
     * @details This function uploads the specified vertex data to the vertex buffer.
     * It calculates the buffer size based on the number of vertices and the size of each vertex.
     * It then calls the `UploadData` function of the VulkanBuffer object to upload the data.
     *
     * @param vertices The vertex data to be uploaded.
     *
     * @see Template::VulkanBuffer::UploadData()
     * @sa Template::VulkanBuffer
     */
    void VulkanVertexBuffer::UploadData(const std::vector<Vertex>& vertices)
    {
        SPDLOG_DEBUG("Uploading vertex data");
        auto bufferSize = vertices.size() * sizeof(Vertex);
        _buffer->UploadData((int*)vertices.data(), bufferSize);
    }

    /*
     * VulkanIndexBuffer
     */

    /**
     * @brief Constructs a VulkanIndexBuffer object with the specified renderer.
     * @ingroup vulkan_index_buffer
     *
     * @details This constructor initializes a VulkanIndexBuffer object with the specified renderer.
     * It creates a shared pointer to a VulkanBuffer object with the specified allocator, usage flags, and memory usage.
     * The VulkanBuffer object is stored in the `_buffer` member variable.
     *
     * @param renderer The VulkanRenderer used for buffer creation and management.
     *
     * @see Template::VulkanIndexBuffer
     * @see Template::VulkanBuffer
     * @sa vulkan_buffer.h
     * @sa vulkan_renderer.h
     */
    VulkanIndexBuffer::VulkanIndexBuffer(VulkanRenderer* renderer) : _renderer(std::move(renderer))
    {
        _buffer = std::make_shared<VulkanBuffer>(&_renderer->_allocator, VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, VMA_MEMORY_USAGE_GPU_ONLY, _renderer);
        SPDLOG_TRACE("Buffer: {}", reinterpret_cast<void*>(_buffer.get()));
    }

    /**
     * @brief Destructor for the VulkanIndexBuffer object.
     * @ingroup vulkan_index_buffer
     *
     * @details This destructor destroys the VulkanIndexBuffer object by resetting the shared pointer to the VulkanBuffer object.
     *
     * @see Template::VulkanIndexBuffer
     */
    VulkanIndexBuffer::~VulkanIndexBuffer()
    {
        SPDLOG_DEBUG("Destroying index buffer");
        if (_buffer != nullptr)
        {
            _buffer.reset();
            _buffer = nullptr;
        }
    }

    /**
     * @brief Binds the index buffer.
     * @ingroup vulkan_index_buffer
     *
     * @details This function binds the index buffer to the current frame's main command buffer.
     * If the buffer is allocated, it calls `vkCmdBindIndexBuffer` to bind the buffer.
     *
     * @see Template::VulkanRenderer::getCurrentFrame()
     * @see Template::VulkanBuffer
     * @sa vulkan_buffer.h
     */
    void VulkanIndexBuffer::Bind() const
    {
        if (_buffer && _buffer->IsAllocated())
        {
            VkDeviceSize offset { 0 };
            vkCmdBindIndexBuffer(_renderer->getCurrentFrame().MainCommandBuffer, _buffer->GetBuffer(), offset, VK_INDEX_TYPE_UINT32);
        }
    }

    /**
     * @brief Binds the index buffer to the specified command buffer.
     * @ingroup vulkan_index_buffer
     *
     * @details This function binds the index buffer to the specified command buffer.
     * If the buffer is allocated, it calls `vkCmdBindIndexBuffer` to bind the buffer.
     *
     * @param cmd The command buffer to bind the index buffer to.
     *
     * @see Template::VulkanBuffer
     */
    void VulkanIndexBuffer::Bind(VkCommandBuffer cmd) const
    {
        if (_buffer && _buffer->IsAllocated())
        {
            VkDeviceSize offset { 0 };
            vkCmdBindIndexBuffer(cmd, _buffer->GetBuffer(), offset, VK_INDEX_TYPE_UINT32);
        }
    }

    /**
     * @brief Uploads index data to the index buffer.
     * @ingroup vulkan_index_buffer
     *
     * @details This function uploads the specified index data to the index buffer.
     * It calculates the buffer size based on the number of indices and the size of each index.
     * It then calls the `UploadData` function of the VulkanBuffer object to upload the data.
     *
     * @param indices The index data to be uploaded.
     *
     * @see Template::VulkanBuffer::UploadData()
     */
    void VulkanIndexBuffer::UploadData(const std::vector<uint32_t>& indices)
    {
        SPDLOG_DEBUG("Uploading index data");
        auto bufferSize = indices.size() * sizeof(uint32_t);
        _count = indices.size();
        _buffer->UploadData((int*)indices.data(), bufferSize);
    }
} // namespace Template