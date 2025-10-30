/**
 * @file vulkan_types.h
 * @brief Contains various Vulkan-related types and structures used in the Template Engine.
 *
 * @ingroup renderer_types
 *
 * @details This file contains the declaration of various Vulkan-related types and structures used in the Template Engine.
 * It includes types for allocated images and buffers, vertex input descriptions, materials, render objects, frame data, and more.
 *
 * @example
 * The following example shows how to use the Vulkan types and structures:
 *
 * @code{.cpp}
 * // Create an allocated image
 * AllocatedImage image;
 *
 * // Create an allocated buffer
 * AllocatedBuffer buffer;
 *
 * // Create a vertex input description
 * VertexInputDescription vertexInputDescription = GetVertexInputDescription();
 *
 * // Create a material
 * Material material;
 *
 * // Create a render object
 * RenderObject renderObject;
 *
 * // Create frame data
 * FrameData frameData;
 * @endcode
 *
 * @note The Vulkan types and structures are used internally by the Template Engine and should not be used outside of the rendering classes.
 *
 * @see Template::AllocatedImage
 * @see Template::AllocatedBuffer
 * @see Template::VertexInputDescription
 * @see Template::Material
 * @see Template::RenderObject
 * @see Template::FrameData
 * @see Template::GetVertexInputDescription
 * @sa vulkan_renderer.h
 */

#pragma once

#include <vector>
#include <vulkan/vulkan.h>
#include <template_engine/rendering/types.h>
#include <template_engine/logging/logger.h>
#include <vk_mem_alloc.h>

namespace Template
{
    /**
     * @brief Structure representing an allocated Vulkan image.
     * @ingroup renderer_types
     */
    struct AllocatedImage
    {
        VkImage Image;              ///< The Vulkan image handle.
        VmaAllocation Allocation;   ///< The VMA allocation handle.
    };

    /**
     * @brief Structure representing an allocated Vulkan buffer.
     * @ingroup renderer_types
     */
    struct AllocatedBuffer
    {
        VkBuffer Buffer;            ///< The Vulkan buffer handle.
        VmaAllocation Allocation;   ///< The VMA allocation handle.
    };

    /**
     * @brief Structure representing the description of vertex input for a graphics pipeline.
     * @ingroup renderer_types
     */
    struct VertexInputDescription
    {
        std::vector<VkVertexInputBindingDescription> Bindings {};       ///< The vertex input binding descriptions.
        std::vector<VkVertexInputAttributeDescription> Attributes {};   ///< The vertex input attribute descriptions.
        VkPipelineVertexInputStateCreateFlags Flags { 0 };              ///< The vertex input state flags.
    };

    /**
     * @brief Structure representing a material used in rendering.
     * @ingroup renderer_types
     */
    struct Material
    {
        VkDescriptorSet TextureSet { VK_NULL_HANDLE };  ///< The Vulkan descriptor set for textures.
        VkPipeline Pipeline;                            ///< The Vulkan pipeline handle.
        VkPipelineLayout PipelineLayout;                ///< The Vulkan pipeline layout handle.

        /**
         * @brief Equality comparison operator for materials.
         * @param other The other material to compare with.
         * @return True if the materials are equal, false otherwise.
         */
        bool operator==(const Material& other) const
        {
            return Pipeline == other.Pipeline && PipelineLayout == other.PipelineLayout && TextureSet == other.TextureSet;
        }
    };

    /**
     * @brief Structure representing a render object in the scene.
     * @ingroup renderer_types
     */
    struct RenderObject
    {
        std::shared_ptr<Shader> Mesh;   ///< The mesh shader of the render object.
        Material* ObjectMaterial;       ///< The material of the render object.
        glm::mat4 ModelMatrix;          ///< The model matrix of the render object.
    };

    /**
     * @brief Structure representing per-frame data used in rendering.
     * @ingroup renderer_types
     */
    struct FrameData
    {
        VkSemaphore PresentSemaphore;       ///< The Vulkan semaphore for presenting the frame.
        VkSemaphore RenderSemaphore;        ///< The Vulkan semaphore for rendering the frame.

        VkFence RenderFence;                ///< The Vulkan fence for rendering the frame.

        VkCommandPool CommandPool;          ///< The Vulkan command pool for rendering the frame.

        VkCommandBuffer MainCommandBuffer;  ///< The Vulkan command buffer for rendering the frame.

        AllocatedBuffer CameraBuffer;       ///< The allocated Vulkan buffer for camera data.
        AllocatedBuffer ObjectBuffer;       ///< The allocated Vulkan buffer for object data.

        VkDescriptorSet GlobalDescriptor;   ///< The Vulkan descriptor set for global data.
        VkDescriptorSet ObjectDescriptor;   ///< The Vulkan descriptor set for object data.
    };

    /**
     * @brief Structure representing the context for uploading data to the GPU.
     * @ingroup renderer_types
     */
    struct UploadContext
    {
        VkFence Fence;
        VkCommandPool CommandPool;
        VkCommandBuffer CommandBuffer;
    };

    struct Texture
    {
        AllocatedImage Image;
        VkImageView ImageView;

        uint32_t MipLevels { 0 };
    };

    /**
     * @brief Retrieves the vertex input description for the Template Engine.
     * @ingroup renderer_types
     *
     * @details This function creates and returns the vertex input description for the Template Engine.
     * It specifies the binding and attribute descriptions for the vertex input of a graphics pipeline.
     *
     * @return The vertex input description.
     */
    inline VertexInputDescription GetVertexInputDescription()
    {
        VertexInputDescription vertexInputDescription {};

        // Create binding description
        VkVertexInputBindingDescription binding {};
        binding.binding = 0;
        binding.stride = sizeof(Vertex);
        binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
        vertexInputDescription.Bindings.push_back(binding);

        // Create attribute descriptions
        vertexInputDescription.Attributes.push_back({
            .location = 0,
            .binding = 0,
            .format = VK_FORMAT_R32G32B32_SFLOAT,
            .offset = static_cast<uint32_t>(offsetof(Vertex, Position))
        });
        vertexInputDescription.Attributes.push_back({
            .location = 1,
            .binding = 0,
            .format = VK_FORMAT_R32G32B32_SFLOAT,
            .offset = static_cast<uint32_t>(offsetof(Vertex, Color))
        });
        vertexInputDescription.Attributes.push_back({
            .location = 2,
            .binding = 0,
            .format = VK_FORMAT_R32G32_SFLOAT,
            .offset = static_cast<uint32_t>(offsetof(Vertex, Uv))
        });
        vertexInputDescription.Attributes.push_back({
            .location = 3,
            .binding = 0,
            .format = VK_FORMAT_R32G32B32_SFLOAT,
            .offset = static_cast<uint32_t>(offsetof(Vertex, Normal))
        });

        return vertexInputDescription;
    }
} // namespace Template