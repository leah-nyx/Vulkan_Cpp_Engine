/**
 * @file vulkan_pipeline_builder.cpp
 * @brief Contains the implementation of the VulkanPipelineBuilder class.
 *
 * @ingroup vulkan_pipeline_builder
 *
 * @details This file contains the implementation of the VulkanPipelineBuilder class, which is responsible for building Vulkan graphics pipelines.
 * The VulkanPipelineBuilder class provides a convenient way to configure and create graphics pipelines using Vulkan API calls.
 *
 * @example
 * The following example shows how to use the VulkanPipelineBuilder class:
 *
 * @code{.cpp}
 * // Create a new pipeline builder
 * VulkanPipelineBuilder builder;
 *
 * // Build the pipeline
 * VkPipeline pipeline = builder.BuildPipeline(device, pass);
 * @endcode
 *
 * @see vulkan_pipeline_builder.h
 * @see Template::VulkanPipelineBuilder
 * @sa vulkan_renderer.h
 */

#include <template_engine/logging/logger.h>
#include "vulkan_pipeline_builder.h"

namespace Template
{
    /**
     * @brief Builds a Vulkan graphics pipeline.
     * @ingroup vulkan_pipeline_builder
     *
     * @details This function builds a Vulkan graphics pipeline using the specified device and render pass.
     * It creates and configures the necessary Vulkan structures, such as viewport state, color blend state, and graphics pipeline info.
     * The function then calls `vkCreateGraphicsPipelines` to create the graphics pipeline.
     * If the pipeline creation is successful, the function returns the created pipeline handle.
     * Otherwise, it logs an error message and returns `VK_NULL_HANDLE`.
     *
     * @param device The Vulkan device.
     * @param pass The Vulkan render pass.
     * @return The created Vulkan pipeline.
     *
     * @note This function should only be called from the VulkanShader class to build the mesh pipeline.
     *
     * @see Template::VulkanShader
     * @see vulkan_shader.h
     * @sa vulkan_renderer.h
     * @sa shader.h
     */
    VkPipeline VulkanPipelineBuilder::BuildPipeline(VkDevice& device, VkRenderPass& pass)
    {
        // Create viewport state info
        VkPipelineViewportStateCreateInfo viewportState { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
        viewportState.viewportCount = 1;
        viewportState.pViewports = &Viewport;
        viewportState.scissorCount = 1;
        viewportState.pScissors = &Scissor;

        // Create color blend state info
        VkPipelineColorBlendStateCreateInfo colorBlendStateCreateInfo { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
        colorBlendStateCreateInfo.logicOpEnable = VK_FALSE;
        colorBlendStateCreateInfo.logicOp = VK_LOGIC_OP_COPY;
        colorBlendStateCreateInfo.attachmentCount = 1;
        colorBlendStateCreateInfo.pAttachments = &ColorBlendAttachment;

        // Create graphics pipeline info
        VkGraphicsPipelineCreateInfo pipelineCreateInfo { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
        pipelineCreateInfo.stageCount = ShaderStages.size();
        pipelineCreateInfo.pStages = ShaderStages.data();
        pipelineCreateInfo.pVertexInputState = &VertexInputInfo;
        pipelineCreateInfo.pInputAssemblyState = &InputAssembly;
        pipelineCreateInfo.pViewportState = &viewportState;
        pipelineCreateInfo.pRasterizationState = &Rasterizer;
        pipelineCreateInfo.pMultisampleState = &Multisampling;
        pipelineCreateInfo.pColorBlendState = &colorBlendStateCreateInfo;
        pipelineCreateInfo.pDepthStencilState = &DepthStencil;
        pipelineCreateInfo.layout = PipelineLayout;
        pipelineCreateInfo.renderPass = pass;
        pipelineCreateInfo.subpass = 0;
        pipelineCreateInfo.basePipelineHandle = VK_NULL_HANDLE;

        VkPipeline newPipeline;

        // Create graphics pipeline
        if (vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipelineCreateInfo, nullptr, &newPipeline) != VK_SUCCESS)
        {
            SPDLOG_CRITICAL("Failed to create pipeline");
            return VK_NULL_HANDLE;
        }

        return newPipeline;
    }
} // namespace Template