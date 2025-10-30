/**
 * @file vulkan_utilities.h
 * @brief Contains utility functions for Vulkan operations in the Template Engine.
 *
 * @ingroup vulkan_utilities
 *
 * @details This file contains the declaration of utility functions for Vulkan operations in the Template Engine.
 * It includes a function for loading shader modules from shader files and a macro for checking Vulkan errors.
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
 * AllocatedImage image;
 * if (!VulkanUtilities::LoadImage(ServiceLocator::GetRenderer(), "textures/texture.png", image))
 * {
 *     // Handle error
 * }
 *
 * // Check the result of a Vulkan function call
 * VK_CHECK(vkCreateBuffer(device, &bufferCreateInfo, nullptr, &buffer));
 * @endcode
 *
 * @note The utility functions are used internally by the Template Engine and should not be used outside of the rendering classes.
 *
 * @see Template::VulkanUtilities
 * @see VK_CHECK(x)
 */

#pragma once

#include <template_engine/logging/logger.h>
#include <vulkan/vulkan.h>
#include "vulkan_renderer.h"

/**
 * @def VK_CHECK(x)
 * @brief Macro for checking Vulkan errors.
 * @ingroup vulkan_utilities
 *
 * @details This macro checks the result of a Vulkan function call and logs an error message if the result is not VK_SUCCESS.
 * If an error is detected, the macro logs the error code and aborts the program.
 *
 * @param x The Vulkan function call to check.
 */
#define VK_CHECK(x)                                             \
    do                                                          \
    {                                                           \
        VkResult err = x;                                       \
        if (err)                                                \
        {                                                       \
            SPDLOG_CRITICAL("Detected Vulkan error: {}", err);  \
            abort();                                            \
        }                                                       \
    } while (0)                                                 \

namespace Template
{
    /**
     * @brief Class containing utility functions for Vulkan operations.
     * @ingroup vulkan_utilities
     *
     * @details The VulkanUtilities class contains utility functions for Vulkan operations in the Template Engine.
     * It provides a function for loading shader modules from shader files.
     *
     * @note The utility functions are used internally by the Template Engine and should not be used outside of the rendering classes.
     *
     * @see vulkan_utilities.cpp
     * @sa VK_CHECK(x)
     */
    class VulkanUtilities
    {
    public:
        static bool LoadShaderModule(const std::string& shaderName, VkDevice device, VkShaderModule& outShaderModule);
        static bool LoadImage(VulkanRenderer* renderer, const std::string& file, AllocatedImage& outImage, uint32_t& mipLevels);
    };
} // namespace Template

