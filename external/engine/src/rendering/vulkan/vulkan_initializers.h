/**
 * @file vulkan_initializers.h
 * @brief Contains helper functions for initializing Vulkan structures.
 *
 * @ingroup vulkan_initializers
 *
 * @details This file contains the implementation of helper functions for initializing Vulkan structures.
 * These functions provide convenient ways to create Vulkan structures with default values and set specific fields.
 *
 * @example
 * The following example shows how to use the helper functions:
 *
 * @code{.cpp}
 * // Create a command pool
 * VkCommandPoolCreateInfo poolInfo = VulkanInitializers::CommandPoolCreateInfo(queueFamilyIndex);
 * VkCommandPool pool;
 * VK_CHECK(vkCreateCommandPool(device, &poolInfo, nullptr, &pool));
 *
 * // Allocate command buffers
 * VkCommandBufferAllocateInfo allocInfo = VulkanInitializers::CommandBufferAllocateInfo(pool, 1);
 * VkCommandBuffer cmdBuffer;
 * VK_CHECK(vkAllocateCommandBuffers(device, &allocInfo, &cmdBuffer));
 * @endcode
 *
 * @see Template::VulkanInitializers
 * @sa vulkan_utils.h
 * @sa vulkan_renderer.h
 */

#pragma once

#include <vulkan/vulkan.h>
#include "vulkan_renderer.h"

namespace Template
{
    /**
     * @brief Contains helper functions for initializing Vulkan structures.
     * @ingroup vulkan_initializers
     *
     * @details The VulkanInitializers class contains helper functions for initializing Vulkan structures.
     * These functions provide convenient ways to create Vulkan structures with default values and set specific fields.
     *
     * @see vulkan_utils.h
     */
    class VulkanInitializers
    {
    public:
        // DEVICE INITIALIZERS

        static VkCommandPoolCreateInfo CommandPoolCreateInfo(uint32_t queueFamilyIndex, VkCommandPoolCreateFlags flags = 0);
        static VkCommandBufferAllocateInfo CommandBufferAllocateInfo(VkCommandPool pool, uint32_t count = 1, VkCommandBufferLevel level = VK_COMMAND_BUFFER_LEVEL_PRIMARY);

        // RENDER PASS INITIALIZERS

        static VkPipelineShaderStageCreateInfo PipelineShaderStageCreateInfo(VkShaderStageFlagBits stage, VkShaderModule shaderModule);
        static VkPipelineVertexInputStateCreateInfo PipelineVertexInputStateCreateInfo();
        static VkPipelineInputAssemblyStateCreateInfo PipelineInputAssemblyStateCreateInfo(VkPrimitiveTopology topology);
        static VkPipelineRasterizationStateCreateInfo PipelineRasterizationStateCreateInfo(VkPolygonMode polygonMode);
        static VkPipelineMultisampleStateCreateInfo PipelineMultisampleStateCreateInfo(VkSampleCountFlagBits samples);
        static VkPipelineColorBlendAttachmentState PipelineColorBlendAttachmentState();
        static VkPipelineLayoutCreateInfo PipelineLayoutCreateInfo();
        static VkPipelineDepthStencilStateCreateInfo PipelineDepthStencilStateCreateInfo(bool depthTest, bool depthWrite, VkCompareOp compareOp);

        // IMAGE INITIALIZERS

        static VkImageCreateInfo ImageCreateInfo(VkFormat format, VkImageUsageFlags usageFlags, VkExtent3D extent, uint32_t mipLevels = 1, VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT);
        static VkImageViewCreateInfo ImageViewCreateInfo(VkFormat format, VkImage image, VkImageAspectFlags aspectFlags, uint32_t mipLevels = 1);

        // DESCRIPTOR INITIALIZERS

        static VkDescriptorSetLayoutBinding DescriptorSetLayoutBinding(VkDescriptorType type, VkShaderStageFlags stageFlags, uint32_t binding);
        static VkWriteDescriptorSet WriteDescriptorSet(VkDescriptorType type, VkDescriptorSet dstSet, VkDescriptorBufferInfo* bufferInfo, uint32_t binding);

        // SUBMIT INFO INITIALIZERS

        static VkCommandBufferBeginInfo CommandBufferBeginInfo(VkCommandBufferUsageFlags flags = 0);
        static VkSubmitInfo2 SubmitInfo(VkCommandBuffer* cmd);

        // TEXTURE INITIALIZERS

        static VkSamplerCreateInfo SamplerCreateInfo(VkFilter filters, float mipLevels = 0.0f, VkSamplerAddressMode addressMode = VK_SAMPLER_ADDRESS_MODE_REPEAT);
        static VkWriteDescriptorSet WriteDescriptorImage(VkDescriptorType type, VkDescriptorSet dstSet, VkDescriptorImageInfo* imageInfo, uint32_t binding);
    };
} // namespace Template