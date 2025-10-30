/**
 * @file vulkan_pipeline_builder.h
 * @brief Contains the declaration of the VulkanPipelineBuilder class.
 *
 * @ingroup vulkan_pipeline_builder
 *
 * @details This file contains the declaration of the VulkanPipelineBuilder class, which is responsible for building Vulkan graphics pipelines.
 * The VulkanPipelineBuilder class provides a convenient way to configure and create graphics pipelines using Vulkan API calls.
 *
 * @example
 * The following example shows how to use the VulkanPipelineBuilder class:

 * @code{.cpp}
 * // Create a new pipeline builder
 * VulkanPipelineBuilder builder;
 *
 * // Build the pipeline
 * VkPipeline pipeline = builder.BuildPipeline(device, pass);
 * @endcode
 *
 * @see Template::VulkanPipelineBuilder
 * @sa vulkan_renderer.h
 */

#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace Template
{
    /**
     * @brief Class for building Vulkan graphics pipelines.
     * @ingroup vulkan_pipeline_builder
     *
     * @details The VulkanPipelineBuilder class is responsible for building Vulkan graphics pipelines.
     * It provides a convenient way to configure and create graphics pipelines using Vulkan API calls.
     *
     * @note This class should only be used by the VulkanShader class to build the mesh pipeline.
     *
     * @see Template::VulkanShader
     * @see vulkan_shader.h
     * @sa vulkan_renderer.h
     * @sa shader.h
     */
    class VulkanPipelineBuilder
    {
    public:
        std::vector<VkPipelineShaderStageCreateInfo> ShaderStages; ///< The shader stages.
        VkPipelineVertexInputStateCreateInfo VertexInputInfo;      ///< The vertex input state info.
        VkPipelineInputAssemblyStateCreateInfo InputAssembly;      ///< The input assembly state info.
        VkViewport Viewport;                                       ///< The viewport.
        VkRect2D Scissor;                                          ///< The scissor.
        VkPipelineRasterizationStateCreateInfo Rasterizer;         ///< The rasterizer state info.
        VkPipelineColorBlendAttachmentState ColorBlendAttachment;  ///< The color blend attachment state info.
        VkPipelineMultisampleStateCreateInfo Multisampling;        ///< The multisampling state info.
        VkPipelineLayout PipelineLayout;                           ///< The pipeline layout.
        VkPipelineDepthStencilStateCreateInfo DepthStencil;        ///< The depth stencil state info.

        VkPipeline BuildPipeline(VkDevice& device, VkRenderPass& pass);
    };
} // namespace Template