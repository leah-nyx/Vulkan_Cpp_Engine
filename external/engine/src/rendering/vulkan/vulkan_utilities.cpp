/**
 * @file vulkan_utilities.cpp
 * @brief Contains utility functions for Vulkan operations in the Template Engine.
 *
 * @ingroup vulkan_utilities
 *
 * @details This file contains the implementation of utility functions for Vulkan operations in the Template Engine.
 * It includes a function for loading shader modules from shader files.
 *
 * @example
 * The following example shows how to use the utility functions:
 *
 * @code{.cpp}
 * // Load a shader module
 * VkShaderModule shaderModule;
 * if (!VulkanUtilities::LoadShaderModule("shaders/vert.spv", device, shaderModule))
 * {
 *     // Handle error
 * }
 *
 * // Load an image
 * VkImage image;
 * if (!VulkanUtilities::LoadImage(ServiceLocator::GetRenderer(), "textures/texture.png", &image))
 * {
 *     // Handle error
 * }
 * @endcode
 *
 * @note The utility functions are used internally by the Template Engine and should not be used outside of the rendering classes.
 *
 * @see vulkan_utilities.h
 * @see Template::VulkanUtilities
 */

#include "vulkan_utilities.h"
#include <fstream>
#include <vector>
#include <stb_image.h>
#include <template_engine/platform/filesystem.h>
#include "vulkan_initializers.h"

namespace Template
{
    /**
     * @brief Loads a shader module from a shader file.
     * @ingroup vulkan_utilities
     *
     * @details This function loads a shader module from the specified shader file.
     * It opens the file, reads its contents into a buffer, and creates a Vulkan shader module using the buffer data.
     * If the shader module creation is successful, the function returns true and assigns the created shader module to the `outShaderModule` parameter.
     * Otherwise, it returns false and logs an error message.
     *
     * @param shaderName The name of the shader file.
     * @param device The Vulkan device.
     * @param outShaderModule The output shader module.
     * @return True if the shader module is loaded successfully, false otherwise.
     */
    bool VulkanUtilities::LoadShaderModule(const std::string& shaderName, VkDevice device, VkShaderModule &outShaderModule)
    {
        SPDLOG_DEBUG("Loading shader file: {}", shaderName);
        std::ifstream file(FileSystem::GetShadersPath() / shaderName, std::ios::ate | std::ios::binary);

        if(!file.is_open())
        {
            SPDLOG_CRITICAL("Failed to open file: {}", shaderName);
            return false;
        }
        
        size_t filesize = static_cast<size_t>(file.tellg());
        std::vector<uint32_t> buffer(filesize / sizeof(uint32_t));

        file.seekg(0);
        file.read((char*)buffer.data(), filesize);
        file.close();

        VkShaderModuleCreateInfo shaderModuleCreateInfo { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
        shaderModuleCreateInfo.codeSize = buffer.size() * sizeof(uint32_t);
        shaderModuleCreateInfo.pCode = buffer.data();
        shaderModuleCreateInfo.flags = 0;

        VkShaderModule shaderModule;
        if (vkCreateShaderModule(device, &shaderModuleCreateInfo, nullptr, &shaderModule) != VK_SUCCESS)
        {
            SPDLOG_CRITICAL("Failed to create shader module from shader: {}", shaderName);
            return false;
        }

        outShaderModule = shaderModule;
        SPDLOG_DEBUG("Shader successfully loaded: {}", shaderName);
        return true;
    }

    /**
     * @brief Loads an image from a file.
     * @ingroup vulkan_utilities
     *
     * @details This function loads an image from the specified file.
     * It uses the stb_image library to load the image data into a buffer.
     * The function then creates a Vulkan image and copies the image data to the image.
     * If the image is loaded successfully, the function returns true and assigns the created image to the `outImage` parameter.
     * Otherwise, it returns false and logs an error message.
     *
     * @param renderer The VulkanRenderer object used for rendering.
     * @param file The name of the image file.
     * @param outImage The output image.
     * @return True if the image is loaded successfully, false otherwise.
     */
    bool VulkanUtilities::LoadImage(VulkanRenderer* renderer, const std::string& file, AllocatedImage& outImage, uint32_t& mipLevels)
    {
        int texWidth, texHeight, texChannels;

        auto path = FileSystem::GetTexturesPath() / file;

        auto* pixels = stbi_load(path.c_str(), &texWidth, &texHeight, &texChannels, STBI_rgb_alpha);

        if (!pixels)
        {
            SPDLOG_CRITICAL("Failed to load texture image: {}", file);
            return false;
        }

        void* pixelData = pixels;
        VkDeviceSize imageSize = texWidth * texHeight * 4;

        mipLevels = mipLevels == 0 ? static_cast<uint32_t>(std::floor(std::log2(std::max(texWidth, texHeight)))) + 1 : mipLevels;

        VkFormat imageFormat = VK_FORMAT_R8G8B8A8_SRGB;

        AllocatedBuffer stagingBuffer = renderer->createBuffer(imageSize, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VMA_MEMORY_USAGE_CPU_ONLY);

        void* data;
        vmaMapMemory(renderer->_allocator, stagingBuffer.Allocation, &data);
        memcpy(data, pixelData, static_cast<size_t>(imageSize));
        vmaUnmapMemory(renderer->_allocator, stagingBuffer.Allocation);

        stbi_image_free(pixels);

        VkExtent3D imageExtent = { static_cast<uint32_t>(texWidth), static_cast<uint32_t>(texHeight), 1 };

        VkImageCreateInfo imageCreateInfo = VulkanInitializers::ImageCreateInfo(imageFormat, VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT, imageExtent, mipLevels);

        AllocatedImage newImage;

        VmaAllocationCreateInfo imageAllocCreateInfo = {};
        imageAllocCreateInfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;

        vmaCreateImage(renderer->_allocator, &imageCreateInfo, &imageAllocCreateInfo, &newImage.Image, &newImage.Allocation, nullptr);

        renderer->immediateSubmit([&](VkCommandBuffer cmd)
        {
            VkImageSubresourceRange baseImageSubresourceRange { VK_IMAGE_ASPECT_COLOR_BIT, 0, mipLevels, 0, 1 };
            
            VkImageMemoryBarrier2 imageMemoryBarrierToTransfer { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
            imageMemoryBarrierToTransfer.srcStageMask = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT_KHR;
            imageMemoryBarrierToTransfer.srcAccessMask = 0;
            imageMemoryBarrierToTransfer.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR;
            imageMemoryBarrierToTransfer.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT_KHR;
            imageMemoryBarrierToTransfer.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            imageMemoryBarrierToTransfer.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            imageMemoryBarrierToTransfer.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            imageMemoryBarrierToTransfer.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
            imageMemoryBarrierToTransfer.image = newImage.Image;
            imageMemoryBarrierToTransfer.subresourceRange = baseImageSubresourceRange;

            VkDependencyInfo dependencyInfoToTransfer { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
            dependencyInfoToTransfer.pNext = nullptr;
            dependencyInfoToTransfer.dependencyFlags = 0;
            dependencyInfoToTransfer.memoryBarrierCount = 0;
            dependencyInfoToTransfer.pMemoryBarriers = nullptr;
            dependencyInfoToTransfer.bufferMemoryBarrierCount = 0;
            dependencyInfoToTransfer.pBufferMemoryBarriers = nullptr;
            dependencyInfoToTransfer.imageMemoryBarrierCount = 1;
            dependencyInfoToTransfer.pImageMemoryBarriers = &imageMemoryBarrierToTransfer;

            vkCmdPipelineBarrier2(cmd, &dependencyInfoToTransfer);

            VkBufferImageCopy2 imageCopyRegion { VK_STRUCTURE_TYPE_BUFFER_IMAGE_COPY_2 };
            imageCopyRegion.pNext = nullptr;

            imageCopyRegion.bufferOffset = 0;
            imageCopyRegion.bufferRowLength = 0;
            imageCopyRegion.bufferImageHeight = 0;

            imageCopyRegion.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            imageCopyRegion.imageSubresource.mipLevel = 0;
            imageCopyRegion.imageSubresource.baseArrayLayer = 0;
            imageCopyRegion.imageSubresource.layerCount = 1;
            
            imageCopyRegion.imageExtent = imageExtent;

            VkCopyBufferToImageInfo2 copyBufferToImageInfo { VK_STRUCTURE_TYPE_COPY_BUFFER_TO_IMAGE_INFO_2 };
            copyBufferToImageInfo.pNext = nullptr;
            copyBufferToImageInfo.srcBuffer = stagingBuffer.Buffer;
            copyBufferToImageInfo.dstImage = newImage.Image;
            copyBufferToImageInfo.dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            copyBufferToImageInfo.regionCount = 1;
            copyBufferToImageInfo.pRegions = &imageCopyRegion;

            vkCmdCopyBufferToImage2(cmd, &copyBufferToImageInfo);

            int32_t mipWidth = texWidth;
            int32_t mipHeight = texHeight;

            for (uint32_t i { 1 }; i < mipLevels; ++i)
            {
                VkImageSubresourceRange mipSubresourceRange { VK_IMAGE_ASPECT_COLOR_BIT, i - 1, 1, 0, 1 };

                VkImageMemoryBarrier2 imageMemoryBarrierToBlit { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
                imageMemoryBarrierToBlit.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR;
                imageMemoryBarrierToBlit.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT_KHR;
                imageMemoryBarrierToBlit.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR;
                imageMemoryBarrierToBlit.dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT_KHR;
                imageMemoryBarrierToBlit.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
                imageMemoryBarrierToBlit.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                imageMemoryBarrierToBlit.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                imageMemoryBarrierToBlit.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
                imageMemoryBarrierToBlit.image = newImage.Image;
                imageMemoryBarrierToBlit.subresourceRange = mipSubresourceRange;

                VkDependencyInfo dependencyInfoToBlit { VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
                dependencyInfoToBlit.pNext = nullptr;
                dependencyInfoToBlit.dependencyFlags = 0;
                dependencyInfoToBlit.memoryBarrierCount = 0;
                dependencyInfoToBlit.pMemoryBarriers = nullptr;
                dependencyInfoToBlit.bufferMemoryBarrierCount = 0;
                dependencyInfoToBlit.pBufferMemoryBarriers = nullptr;
                dependencyInfoToBlit.imageMemoryBarrierCount = 1;
                dependencyInfoToBlit.pImageMemoryBarriers = &imageMemoryBarrierToBlit;

                vkCmdPipelineBarrier2(cmd, &dependencyInfoToBlit);

                VkImageBlit2 imageBlit { VK_STRUCTURE_TYPE_IMAGE_BLIT_2 };
                imageBlit.pNext = nullptr;
                
                imageBlit.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                imageBlit.srcSubresource.mipLevel = i - 1;
                imageBlit.srcSubresource.baseArrayLayer = 0;
                imageBlit.srcSubresource.layerCount = 1;
                imageBlit.srcOffsets[0] = { 0, 0, 0 };
                imageBlit.srcOffsets[1] = { mipWidth, mipHeight, 1 };

                imageBlit.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
                imageBlit.dstSubresource.mipLevel = i;
                imageBlit.dstSubresource.baseArrayLayer = 0;
                imageBlit.dstSubresource.layerCount = 1;
                imageBlit.dstOffsets[0] = { 0, 0, 0 };
                imageBlit.dstOffsets[1] = { mipWidth > 1 ? mipWidth / 2 : 1, mipHeight > 1 ? mipHeight / 2 : 1, 1 };

                VkBlitImageInfo2 blitImageInfo { VK_STRUCTURE_TYPE_BLIT_IMAGE_INFO_2 };
                blitImageInfo.pNext = nullptr;
                blitImageInfo.srcImage = newImage.Image;
                blitImageInfo.srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                blitImageInfo.dstImage = newImage.Image;
                blitImageInfo.dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
                blitImageInfo.regionCount = 1;
                blitImageInfo.pRegions = &imageBlit;
                blitImageInfo.filter = VK_FILTER_LINEAR;

                vkCmdBlitImage2(cmd, &blitImageInfo);

                VkImageMemoryBarrier2 imageMemoryBarrierToShaderRead = imageMemoryBarrierToBlit;
                imageMemoryBarrierToShaderRead.srcAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT_KHR;
                imageMemoryBarrierToShaderRead.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR;
                imageMemoryBarrierToShaderRead.dstAccessMask = VK_ACCESS_2_SHADER_READ_BIT_KHR;
                imageMemoryBarrierToShaderRead.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR;
                imageMemoryBarrierToShaderRead.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
                imageMemoryBarrierToShaderRead.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;

                VkDependencyInfo dependencyInfoToShaderRead = dependencyInfoToBlit;
                dependencyInfoToShaderRead.pImageMemoryBarriers = &imageMemoryBarrierToShaderRead;

                vkCmdPipelineBarrier2(cmd, &dependencyInfoToShaderRead);

                mipWidth = mipWidth > 1 ? mipWidth / 2 : 1;
                mipHeight = mipHeight > 1 ? mipHeight / 2 : 1;
            }

            VkImageSubresourceRange mipImageSubresourceRange { VK_IMAGE_ASPECT_COLOR_BIT, mipLevels - 1, 1, 0, 1 };
            
            VkImageMemoryBarrier2 imageMemoryBarrierToShaderRead = imageMemoryBarrierToTransfer;
            imageMemoryBarrierToShaderRead.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT_KHR;
            imageMemoryBarrierToShaderRead.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT_KHR;
            imageMemoryBarrierToShaderRead.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT_KHR;
            imageMemoryBarrierToShaderRead.dstAccessMask = VK_ACCESS_2_SHADER_READ_BIT_KHR;
            imageMemoryBarrierToShaderRead.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
            imageMemoryBarrierToShaderRead.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

            VkDependencyInfo dependencyInfoToShaderRead = dependencyInfoToTransfer;
            dependencyInfoToShaderRead.pImageMemoryBarriers = &imageMemoryBarrierToShaderRead;

            vkCmdPipelineBarrier2(cmd, &dependencyInfoToShaderRead);
        });

        vmaDestroyBuffer(renderer->_allocator, stagingBuffer.Buffer, stagingBuffer.Allocation);

        outImage = newImage;
        return true;
    }
} // namespace Template