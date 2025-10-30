/**
 * @file vulkan_initializers.cpp
 * @brief Defines the vulkan initializers
 *
 * @ingroup vulkan_initializers
 *
 * @details This file contains the implementation of the vulkan initializers.
 * It provides functions for creating vulkan initializers.
 *
 * @example
 * The following code snippet shows how to create a command pool and a command buffer.
 *
 * @code{.cpp}
 * // Create a command pool
 * VkCommandPoolCreateInfo commandPoolCreateInfo = VulkanInitializers::CommandPoolCreateInfo(queueFamilyIndex, VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT);
 * VkCommandPool commandPool;
 * VK_CHECK(vkCreateCommandPool(device, &commandPoolCreateInfo, nullptr, &commandPool));
 *
 * // Create a command buffer
 * VkCommandBufferAllocateInfo commandBufferAllocateInfo = VulkanInitializers::CommandBufferAllocateInfo(commandPool, 1, VK_COMMAND_BUFFER_LEVEL_PRIMARY);
 * VkCommandBuffer commandBuffer;
 * VK_CHECK(vkAllocateCommandBuffers(device, &commandBufferAllocateInfo, &commandBuffer));
 * @endcode
 *
 * @note These functions should be used instead of the vulkan create info structs, as they provide default values for the fields, making it easier to create vulkan objects.
 *
 * @see vulkan_initializers.h
 * @see Template::VulkanInitializers
 * @sa vulkan_utilities.h
 * @sa vulkan_renderer.h
 */

#include "vulkan_initializers.h"
#include <template_engine/logging/logger.h>
#include "vulkan_utilities.h"

namespace Template
{
    /**
     * @brief Creates a vulkan command pool create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan command pool create info.
     * It sets the sType, pNext, queueFamilyIndex, and flags fields.
     *
     * @param queueFamilyIndex The queue family index.
     * @param flags The command pool create flags.
     * @return The vulkan command pool create info.
     */
    VkCommandPoolCreateInfo VulkanInitializers::CommandPoolCreateInfo(uint32_t queueFamilyIndex, VkCommandPoolCreateFlags flags)
    {
        SPDLOG_DEBUG("Creating command pool info");
        VkCommandPoolCreateInfo commandPoolCreateInfo { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
        commandPoolCreateInfo.pNext = nullptr;
        commandPoolCreateInfo.queueFamilyIndex = queueFamilyIndex;
        commandPoolCreateInfo.flags = flags;
        
        return commandPoolCreateInfo;
    }

    /**
     * @brief Creates a vulkan command buffer allocate info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan command buffer allocate info.
     * It sets the sType, pNext, commandPool, commandBufferCount, and level fields.
     *
     * @param pool The command pool.
     * @param count The command buffer count.
     * @param level The command buffer level.
     * @return The vulkan command buffer allocate info.
     */
    VkCommandBufferAllocateInfo VulkanInitializers::CommandBufferAllocateInfo(VkCommandPool pool, uint32_t count, VkCommandBufferLevel level)
    {
        SPDLOG_DEBUG("Creating command buffer info");
        VkCommandBufferAllocateInfo commandBufferAllocateInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
        commandBufferAllocateInfo.pNext = nullptr;
        commandBufferAllocateInfo.commandPool = pool;
        commandBufferAllocateInfo.commandBufferCount = count;
        commandBufferAllocateInfo.level = level;

        return commandBufferAllocateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline shader stage create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline shader stage create info.
     * It sets the sType, pNext, stage, module, and pName fields.
     *
     * @param stage The shader stage.
     * @param shaderModule The shader module.
     * @return The vulkan pipeline shader stage create info.
     */
    VkPipelineShaderStageCreateInfo VulkanInitializers::PipelineShaderStageCreateInfo(VkShaderStageFlagBits stage, VkShaderModule shaderModule)
    {
        SPDLOG_DEBUG("Creating pipeline shader stage info");
        VkPipelineShaderStageCreateInfo shaderStageCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO };
        shaderStageCreateInfo.pNext = nullptr;
        shaderStageCreateInfo.stage = stage;
        shaderStageCreateInfo.module = shaderModule;
        shaderStageCreateInfo.pName = "main";
        
        return shaderStageCreateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline vertex input state create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline vertex input state create info.
     * It sets the sType, pNext, vertexBindingDescriptionCount, vertexAttributeDescriptionCount, pVertexBindingDescriptions, and pVertexAttributeDescriptions fields.
     *
     * @return The vulkan pipeline vertex input state create info.
     */
    VkPipelineVertexInputStateCreateInfo VulkanInitializers::PipelineVertexInputStateCreateInfo()
    {
        SPDLOG_DEBUG("Creating pipeline vertex input state info");
        VkPipelineVertexInputStateCreateInfo pipelineVertexInputStateCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
        pipelineVertexInputStateCreateInfo.pNext = nullptr;

        // No vertex bindings or attributes
        pipelineVertexInputStateCreateInfo.vertexBindingDescriptionCount = 0;
        pipelineVertexInputStateCreateInfo.vertexAttributeDescriptionCount = 0;

        return pipelineVertexInputStateCreateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline input assembly state create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline input assembly state create info.
     * It sets the sType, pNext, topology, and primitiveRestartEnable fields.
     *
     * @param topology The primitive topology.
     * @return The vulkan pipeline input assembly state create info.
     */
    VkPipelineInputAssemblyStateCreateInfo VulkanInitializers::PipelineInputAssemblyStateCreateInfo(VkPrimitiveTopology topology)
    {
        SPDLOG_DEBUG("Creating pipeline input assembly state info");
        VkPipelineInputAssemblyStateCreateInfo pipelineInputAssemblyStateCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
        pipelineInputAssemblyStateCreateInfo.pNext = nullptr;
        pipelineInputAssemblyStateCreateInfo.topology = topology;
        pipelineInputAssemblyStateCreateInfo.primitiveRestartEnable = VK_FALSE;
        
        return pipelineInputAssemblyStateCreateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline rasterization state create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline rasterization state create info.
     * It sets the sType, pNext, depthClampEnable, rasterizerDiscardEnable, polygonMode, lineWidth, cullMode, frontFace, depthBiasEnable, depthBiasConstantFactor, depthBiasClamp, and depthBiasSlopeFactor fields.
     *
     * @param polygonMode The polygon mode.
     * @return The vulkan pipeline rasterization state create info.
     */
    VkPipelineRasterizationStateCreateInfo VulkanInitializers::PipelineRasterizationStateCreateInfo(VkPolygonMode polygonMode)
    {
        SPDLOG_DEBUG("Creating pipeline rasterization state info");
        VkPipelineRasterizationStateCreateInfo pipelineRasterizationStateCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
        pipelineRasterizationStateCreateInfo.pNext = nullptr;
        pipelineRasterizationStateCreateInfo.depthClampEnable = VK_FALSE;
        pipelineRasterizationStateCreateInfo.rasterizerDiscardEnable = VK_FALSE;

        pipelineRasterizationStateCreateInfo.polygonMode = polygonMode;
        pipelineRasterizationStateCreateInfo.lineWidth = 1.0f;
        pipelineRasterizationStateCreateInfo.cullMode = VK_CULL_MODE_NONE;
        pipelineRasterizationStateCreateInfo.frontFace = VK_FRONT_FACE_CLOCKWISE;

        pipelineRasterizationStateCreateInfo.depthBiasEnable = VK_FALSE;
        pipelineRasterizationStateCreateInfo.depthBiasConstantFactor = 0.f;
        pipelineRasterizationStateCreateInfo.depthBiasClamp = 0.f;
        pipelineRasterizationStateCreateInfo.depthBiasSlopeFactor = 0.f;

        return pipelineRasterizationStateCreateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline multisample state create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline multisample state create info.
     * It sets the sType, pNext, sampleShadingEnable, rasterizationSamples, minSampleShading, pSampleMask, alphaToCoverageEnable, and alphaToOneEnable fields.
     *
     * @return The vulkan pipeline multisample state create info.
     */
    VkPipelineMultisampleStateCreateInfo VulkanInitializers::PipelineMultisampleStateCreateInfo(VkSampleCountFlagBits samples)
    {
        SPDLOG_DEBUG("Creating pipeline multisampling state info");
        VkPipelineMultisampleStateCreateInfo pipelineMultisampleStateCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
        pipelineMultisampleStateCreateInfo.pNext = nullptr;

        pipelineMultisampleStateCreateInfo.sampleShadingEnable = VK_FALSE;
        pipelineMultisampleStateCreateInfo.rasterizationSamples = samples;
        pipelineMultisampleStateCreateInfo.minSampleShading = 1.0f;
        pipelineMultisampleStateCreateInfo.pSampleMask = nullptr;
        pipelineMultisampleStateCreateInfo.alphaToCoverageEnable = VK_FALSE;
        pipelineMultisampleStateCreateInfo.alphaToOneEnable = VK_FALSE;

        return pipelineMultisampleStateCreateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline color blend attachment state.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline color blend attachment state.
     * It sets the colorWriteMask and blendEnable fields.
     *
     * @return The vulkan pipeline color blend attachment state.
     */
    VkPipelineColorBlendAttachmentState VulkanInitializers::PipelineColorBlendAttachmentState()
    {
        SPDLOG_DEBUG("Creating pipeline color blend attachment state");
        VkPipelineColorBlendAttachmentState pipelineColorBlendAttachmentState {};
        pipelineColorBlendAttachmentState.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        pipelineColorBlendAttachmentState.blendEnable = VK_FALSE;
        
        return pipelineColorBlendAttachmentState;
    }

    /**
     * @brief Creates a vulkan pipeline layout create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline layout create info.
     * It sets the sType, pNext, flags, setLayoutCount, pSetLayouts, pushConstantRangeCount, and pPushConstantRanges fields.
     *
     * @return The vulkan pipeline layout create info.
     */
    VkPipelineLayoutCreateInfo VulkanInitializers::PipelineLayoutCreateInfo()
    {
        SPDLOG_DEBUG("Creating pipeline layout info");
        VkPipelineLayoutCreateInfo pipelineLayoutCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
        pipelineLayoutCreateInfo.pNext = nullptr;

        pipelineLayoutCreateInfo.flags = 0;
        pipelineLayoutCreateInfo.setLayoutCount = 0;
        pipelineLayoutCreateInfo.pSetLayouts = nullptr;
        pipelineLayoutCreateInfo.pushConstantRangeCount = 0;
        pipelineLayoutCreateInfo.pPushConstantRanges = nullptr;

        return pipelineLayoutCreateInfo;
    }

    /**
     * @brief Creates a vulkan image create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan image create info.
     * It sets the sType, pNext, imageType, format, extent, mipLevels, arrayLayers, samples, tiling, usage, sharingMode, and initialLayout fields.
     *
     * @param format The image format.
     * @param usageFlags The image usage flags.
     * @param extent The image extent.
     * @return The vulkan image create info.
     */
    VkImageCreateInfo VulkanInitializers::ImageCreateInfo(VkFormat format, VkImageUsageFlags usageFlags, VkExtent3D extent, uint32_t mipLevels, VkSampleCountFlagBits samples)
    {
        SPDLOG_DEBUG("Creating image info");
        VkImageCreateInfo imageCreateInfo { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
        imageCreateInfo.pNext = nullptr;

        imageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
        imageCreateInfo.format = format;
        imageCreateInfo.extent = extent;
        imageCreateInfo.mipLevels = mipLevels;
        imageCreateInfo.arrayLayers = 1;
        imageCreateInfo.samples = samples;
        imageCreateInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageCreateInfo.usage = usageFlags;
        imageCreateInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        imageCreateInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

        return imageCreateInfo;
    }

    /**
     * @brief Creates a vulkan image view create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan image view create info.
     * It sets the sType, pNext, image, viewType, format, components, subresourceRange, and flags fields.
     *
     * @param format The image format.
     * @param image The image.
     * @param aspectFlags The image aspect flags.
     * @return The vulkan image view create info.
     */
    VkImageViewCreateInfo VulkanInitializers::ImageViewCreateInfo(VkFormat format, VkImage image, VkImageAspectFlags aspectFlags, uint32_t mipLevels)
    {
        SPDLOG_DEBUG("Creating image view info");
        VkImageViewCreateInfo imageViewCreateInfo { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
        imageViewCreateInfo.pNext = nullptr;

        imageViewCreateInfo.image = image;
        imageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        imageViewCreateInfo.format = format;
        imageViewCreateInfo.components = { VK_COMPONENT_SWIZZLE_IDENTITY };
        imageViewCreateInfo.subresourceRange.aspectMask = aspectFlags;
        imageViewCreateInfo.subresourceRange.baseMipLevel = 0;
        imageViewCreateInfo.subresourceRange.levelCount = mipLevels;
        imageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
        imageViewCreateInfo.subresourceRange.layerCount = 1;

        return imageViewCreateInfo;
    }

    /**
     * @brief Creates a vulkan pipeline depth stencil state create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan pipeline depth stencil state create info.
     * It sets the sType, pNext, depthTestEnable, depthWriteEnable, depthCompareOp, depthBoundsTestEnable, minDepthBounds, maxDepthBounds, and stencilTestEnable fields.
     *
     * @param depthTest The depth test flag.
     * @param depthWrite The depth write flag.
     * @param compareOp The compare operation.
     * @return The vulkan pipeline depth stencil state create info.
     */
    VkPipelineDepthStencilStateCreateInfo VulkanInitializers::PipelineDepthStencilStateCreateInfo(bool depthTest, bool depthWrite, VkCompareOp compareOp)
    {
        SPDLOG_DEBUG("Creating pipeline depth stencil state info");
        VkPipelineDepthStencilStateCreateInfo pipelineDepthStencilStateCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
        pipelineDepthStencilStateCreateInfo.pNext = nullptr;

        pipelineDepthStencilStateCreateInfo.depthTestEnable = depthTest ? VK_TRUE : VK_FALSE;
        pipelineDepthStencilStateCreateInfo.depthWriteEnable = depthWrite ? VK_TRUE : VK_FALSE;
        pipelineDepthStencilStateCreateInfo.depthCompareOp = depthTest ? compareOp : VK_COMPARE_OP_ALWAYS;
        pipelineDepthStencilStateCreateInfo.depthBoundsTestEnable = VK_FALSE;
        pipelineDepthStencilStateCreateInfo.minDepthBounds = 0.0f;
        pipelineDepthStencilStateCreateInfo.maxDepthBounds = 1.0f;
        pipelineDepthStencilStateCreateInfo.stencilTestEnable = VK_FALSE;

        return pipelineDepthStencilStateCreateInfo;
    }

    /**
     * @brief Creates a vulkan descriptor set layout binding.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan descriptor set layout binding.
     * It sets the descriptorType, stageFlags, binding, descriptorCount, and pImmutableSamplers fields.
     *
     * @param type The descriptor type.
     * @param stageFlags The shader stage flags.
     * @param binding The binding.
     * @return The vulkan descriptor set layout binding.
     */
    VkDescriptorSetLayoutBinding VulkanInitializers::DescriptorSetLayoutBinding(VkDescriptorType type, VkShaderStageFlags stageFlags, uint32_t binding)
    {
        SPDLOG_DEBUG("Creating descriptor set layout binding");
        VkDescriptorSetLayoutBinding setLayoutBinding {};
        setLayoutBinding.descriptorType = type;
        setLayoutBinding.stageFlags = stageFlags;
        setLayoutBinding.binding = binding;
        setLayoutBinding.descriptorCount = 1;
        setLayoutBinding.pImmutableSamplers = nullptr;

        return setLayoutBinding;
    }

    /**
     * @brief Creates a vulkan write descriptor set.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan write descriptor set.
     * It sets the dstSet, descriptorType, dstBinding, pBufferInfo, and descriptorCount fields.
     *
     * @param type The descriptor type.
     * @param dstSet The destination set.
     * @param bufferInfo The buffer info.
     * @param binding The binding.
     * @return The vulkan write descriptor set.
     */
    VkWriteDescriptorSet VulkanInitializers::WriteDescriptorSet(VkDescriptorType type, VkDescriptorSet dstSet, VkDescriptorBufferInfo* bufferInfo, uint32_t binding)
    {
        SPDLOG_DEBUG("Creating write descriptor set");
        VkWriteDescriptorSet writeDescriptorSet { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
        writeDescriptorSet.pNext = nullptr;
        writeDescriptorSet.dstSet = dstSet;
        writeDescriptorSet.descriptorType = type;
        writeDescriptorSet.dstBinding = binding;
        writeDescriptorSet.pBufferInfo = bufferInfo;
        writeDescriptorSet.descriptorCount = 1;

        return writeDescriptorSet;
    }

    /**
     * @brief Creates a vulkan command buffer begin info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan command buffer begin info.
     * It sets the sType, pNext, flags, and pInheritanceInfo fields.
     *
     * @param flags The command buffer usage flags.
     * @return The vulkan command buffer begin info.
     */
    VkCommandBufferBeginInfo VulkanInitializers::CommandBufferBeginInfo(VkCommandBufferUsageFlags flags)
    {
        SPDLOG_DEBUG("Creating command buffer begin info");
        VkCommandBufferBeginInfo commandBufferBeginInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        commandBufferBeginInfo.pNext = nullptr;
        commandBufferBeginInfo.flags = flags;
        commandBufferBeginInfo.pInheritanceInfo = nullptr;

        return commandBufferBeginInfo;
    }

    /**
     * @brief Creates a vulkan submit info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan submit info.
     * It sets the sType, pNext, waitSemaphoreCount, pWaitSemaphores, pWaitDstStageMask, commandBufferCount, pCommandBuffers, signalSemaphoreCount, and pSignalSemaphores fields.
     *
     * @param cmd The command buffer.
     * @return The vulkan submit info.
     */
    VkSubmitInfo2 VulkanInitializers::SubmitInfo(VkCommandBuffer* cmd)
    {
        SPDLOG_DEBUG("Creating submit info");
        VkSubmitInfo2 submitInfo { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
        submitInfo.pNext = nullptr;

        VkCommandBufferSubmitInfoKHR commandBufferSubmitInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO_KHR };
        commandBufferSubmitInfo.pNext = nullptr;
        commandBufferSubmitInfo.commandBuffer = *cmd;

        submitInfo.waitSemaphoreInfoCount = 0;
        submitInfo.pWaitSemaphoreInfos = nullptr;
        submitInfo.commandBufferInfoCount = 1;
        submitInfo.pCommandBufferInfos = &commandBufferSubmitInfo;
        submitInfo.signalSemaphoreInfoCount = 0;
        submitInfo.pSignalSemaphoreInfos = nullptr;

        return submitInfo;
    }

    /**
     * @brief Creates a vulkan sampler create info.
     * @ingroup vulkan_initializers
     *
     * @details This function creates a vulkan sampler create info.
     * It sets the sType, pNext, magFilter, minFilter, addressModeU, addressModeV, addressModeW, borderColor, unnormalizedCoordinates, compareEnable, compareOp, mipmapMode, mipLodBias, minLod, maxLod, anisotropyEnable, and maxAnisotropy fields.
     *
     * @param filters The sampler filters.
     * @param samplerAddressMode The sampler address mode.
     * @return The vulkan sampler create info.
     */
    VkSamplerCreateInfo VulkanInitializers::SamplerCreateInfo(VkFilter filters, float mipLevels, VkSamplerAddressMode samplerAddressMode)
    {
        SPDLOG_DEBUG("Creating sampler info");
        VkSamplerCreateInfo samplerCreateInfo { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
        samplerCreateInfo.pNext = nullptr;

        samplerCreateInfo.magFilter = filters;
        samplerCreateInfo.minFilter = filters;
        samplerCreateInfo.addressModeU = samplerAddressMode;
        samplerCreateInfo.addressModeV = samplerAddressMode;
        samplerCreateInfo.addressModeW = samplerAddressMode;

        samplerCreateInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;
        samplerCreateInfo.unnormalizedCoordinates = VK_FALSE;
        samplerCreateInfo.compareEnable = VK_FALSE;
        samplerCreateInfo.compareOp = VK_COMPARE_OP_ALWAYS;
        samplerCreateInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        samplerCreateInfo.mipLodBias = 0.0f;
        samplerCreateInfo.minLod = 0.0f;
        samplerCreateInfo.maxLod = mipLevels - 1;
        samplerCreateInfo.anisotropyEnable = VK_FALSE;
        samplerCreateInfo.maxAnisotropy = 1.0f;

        return samplerCreateInfo;
    }

    VkWriteDescriptorSet VulkanInitializers::WriteDescriptorImage(VkDescriptorType type, VkDescriptorSet dstSet, VkDescriptorImageInfo* imageInfo, uint32_t binding)
    {
        SPDLOG_DEBUG("Creating write descriptor set");
        VkWriteDescriptorSet writeDescriptorSet { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
        writeDescriptorSet.pNext = nullptr;
        
        writeDescriptorSet.dstSet = dstSet;
        writeDescriptorSet.descriptorType = type;
        writeDescriptorSet.dstBinding = binding;
        writeDescriptorSet.pImageInfo = imageInfo;
        writeDescriptorSet.descriptorCount = 1;

        return writeDescriptorSet;
    }
} // namespace Template
