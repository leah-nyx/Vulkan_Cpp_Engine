/**
 * @file vulkan_renderer.cpp
 * @brief Implements the Vulkan Renderer class for rendering the Template Engine game.
 *
 * @ingroup vulkan_renderer
 *
 * @details This file contains the implementation of the Vulkan Renderer class, which is responsible for rendering the Template Engine game.
 * It provides methods for initializing and shutting down the renderer, as well as rendering the game.
 *
 * @example
 * The following example shows how to create a renderer instance and render a frame:
 *
 * @code{.cpp}
 * // Create a new renderer instance
 * Renderer* renderer = new VulkanRenderer();
 *
 * // Initialize the renderer
 * RendererSettings settings;
 * renderer->Init(settings);
 *
 * // Render a frame
 * renderer->RenderFrame();
 *
 * // Shutdown the renderer
 * renderer->Shutdown();
 * @endcode
 *
 * @note The Vulkan Renderer class is a concrete implementation of the Renderer class.
 * It is responsible for rendering the Template Engine game using Vulkan.
 *
 * @see vulkan_renderer.h
 * @see Template::VulkanRenderer
 * @sa Template::Renderer
 */

#include "vulkan_renderer.h"

#include <template_engine/logging/logger.h>
#include <template_engine/service_locator.h>
#include <template_engine/settings.h>
#include <template_engine/platform/filesystem.h>
#include <VkBootstrap.h>
#include <imgui.h>
#include <backends/imgui_impl_vulkan.h>
#include <backends/imgui_impl_sdl2.h>
#include <glm/gtx/transform.hpp>
#include <cmath>
#include <chrono>
#include <platform/sdl_window.h>
#include "vulkan_initializers.h"
#include "vulkan_types.h"
#include "vulkan_utilities.h"
#include "vulkan_pipeline_builder.h"    
#include "vulkan_shader.h"
#include "vulkan_buffer.h"

namespace Template
{
    /**
     * @brief Constructs a new Vulkan Renderer object.
     * @ingroup vulkan_renderer
     *
     * @param settings The renderer settings.
     *
     * @note This is called by the Service Locator.
     *
     * @see Template::ServiceLocator
     */
    void VulkanRenderer::Init(RendererSettings settings)
    {
        SPDLOG_DEBUG("Copying renderer settings");
        SPDLOG_DEBUG("Application name:{}", settings.ApplicationName);
        _rendererSettings = settings;

        SPDLOG_DEBUG("Initializing render thread");
        initThread();
    }

    /**
     * @brief Shuts down the Vulkan Renderer object.
     * @ingroup vulkan_renderer
     *
     * @note This is called by the Service Locator.
     *
     * @see Template::ServiceLocator
     */
    void VulkanRenderer::Shutdown()
    {
        _renderThreadRunning = false;
        _renderThread.join();
    }

    /**
     * @brief Creates a new shader object.
     * @ingroup vulkan_renderer
     *
     * @details This function creates a new shader object using VulkanRenderer as the parent.
     * 
     * @return A shared pointer to the created shader object.
     *
     * @see Template::Shader
     * @see Template::VulkanShader
     * @see vulkan_shader.h
     * @sa shader.h
     */
    std::shared_ptr<Shader> VulkanRenderer::CreateShader()
    {
        return std::make_shared<VulkanShader>(this);
    }

    /**
     * @brief Creates a new vertex buffer object.
     * @ingroup vulkan_renderer
     *
     * @details This function creates a new vertex buffer object using VulkanRenderer as the parent.
     * 
     * @return A shared pointer to the created vertex buffer object.
     *
     * @see Template::VertexBuffer
     * @see Template::VulkanVertexBuffer
     * @sa vulkan_buffer.h
     * @sa buffer.h
     * @sa Template::VulkanBuffer
     */
    std::shared_ptr<VertexBuffer> VulkanRenderer::CreateVertexBuffer()
    {
        return std::make_shared<VulkanVertexBuffer>(this);
    }

    /**
     * @brief Creates a new index buffer object.
     * @ingroup vulkan_renderer
     *
     * @details This function creates a new index buffer object using VulkanRenderer as the parent.
     * 
     * @return A shared pointer to the created index buffer object.
     *
     * @see Template::IndexBuffer
     * @see Template::VulkanIndexBuffer
     * @sa vulkan_buffer.h
     * @sa buffer.h
     * @sa Template::VulkanBuffer
     */
    std::shared_ptr<IndexBuffer> VulkanRenderer::CreateIndexBuffer()
    {
        return std::make_shared<VulkanIndexBuffer>(this);
    }

    /*
     * PRIVATE
     */
    
    /**
     * @brief Initializes the render thread.
     * @ingroup vulkan_renderer
     */
    void VulkanRenderer::initThread()
    {
        _renderThreadRunning = true;
        _renderThread = std::thread(&VulkanRenderer::renderThread, this);
    }

    /**
     * @brief The render thread.
     * @ingroup vulkan_renderer
     *
     * @details This function is the render thread. It initializes the core Vulkan components, creates the swapchain, creates the commands, creates the render pass, creates the framebuffers, creates the synchronization structures, creates the descriptor sets, loads the textures, loads the meshes, and initializes the scene.
     * It then enters the render loop, which renders a frame, waits for the frame to finish rendering, and then renders the next frame.
     * The render loop also checks the frame time setting and sleeps for the remaining time if the frame is rendered faster than the frame time.
     * If the frame time setting is not found, the render loop sets the frame time to the monitor refresh rate.
     * The render loop continues until the render thread is no longer running.
     *
     * @see Template::VulkanRenderer::renderFrame()
     * @see Template::VulkanRenderer::getCurrentFrame()
     * @see Template::VulkanRenderer::initCore()
     * @see Template::VulkanRenderer::createSwapchain()
     * @see Template::VulkanRenderer::createCommands()
     * @see Template::VulkanRenderer::createDefaultRenderPass()
     * @see Template::VulkanRenderer::createFramebuffers()
     * @see Template::VulkanRenderer::createSyncStructures()
     * @see Template::VulkanRenderer::createDescriptorSets()
     * @see Template::VulkanRenderer::loadTextures()
     * @see Template::VulkanRenderer::loadMeshes()
     * @see Template::VulkanRenderer::initScene()
     * @sa Template::VulkanRenderer::initThread()
     * @sa Template::VulkanRenderer::Init()
     */
    void VulkanRenderer::renderThread()
    {
        SPDLOG_DEBUG("Initializing core Vulkan");
        initCore();

        SPDLOG_DEBUG("Creating swapchain");
        createSwapchain();

        SPDLOG_DEBUG("Creating commands");
        createCommands();

        SPDLOG_DEBUG("Creating render pass");
        createDefaultRenderPass();

        SPDLOG_DEBUG("Creating framebuffers");
        createFramebuffers();

        SPDLOG_DEBUG("Creating sync structures");
        createSyncStructures();

        SPDLOG_DEBUG("Creating descriptor sets");
        createDescriptorSets();

        SPDLOG_DEBUG("Loading textures");
        loadTextures();

        SPDLOG_DEBUG("Loading meshes");
        loadMeshes();

        SPDLOG_DEBUG("Initializing scene");
        initScene();

        SPDLOG_DEBUG("Initializing ImGui");
        initImGui();

        _initialized = true;

        while (_renderThreadRunning)
        {
            std::chrono::high_resolution_clock::time_point start = std::chrono::high_resolution_clock::now();

            renderFrame();

            std::chrono::high_resolution_clock::time_point end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> duration = end - start;

            if (!Settings::Get<double>("frameTime").success)
            {
                SDL_DisplayMode currentDisplayMode;
                int displayCheck = SDL_GetCurrentDisplayMode(0, &currentDisplayMode);

                if (displayCheck != 0)
                {
                    SPDLOG_ERROR("Failed to get current display mode: {}", SDL_GetError());
                    abort();
                }

                SPDLOG_ERROR("Frame time setting not found, setting to monitor refresh rate: {}", 1000.f / (float)currentDisplayMode.refresh_rate);

                Settings::Set<double>("frameTime", 1000 / currentDisplayMode.refresh_rate);
            }

            if (duration < std::chrono::duration<double, std::milli>(Settings::Get<double>("frameTime").value))
            {
                std::this_thread::sleep_for(std::chrono::duration<double, std::milli>(Settings::Get<double>("frameTime").value) - duration);
            }

            _frameTime = duration.count();
            _frameTimeAverage = _frameTimeAverage * 0.9f + _frameTime * 0.1f;
            _fps = 1000.f / _frameTimeAverage;
        }

        SPDLOG_DEBUG("Waiting for device to finish");
        vkDeviceWaitIdle(_device);

        SPDLOG_DEBUG("Destroying objects in delete queue");
        for (const auto& deleteFunction : _mainDeleteQueue)
        {
            deleteFunction();
        }
    }

    /**
     * @brief Renders a frame.
     * @ingroup vulkan_renderer
     *
     * @details This function renders a frame. It waits for the previous frame to finish rendering, acquires the next image, resets the command buffer, updates the scene, begins the render pass, draws the objects, ends the render pass, submits the command buffer, and presents the image.
     * It also increments the frame number.
     *
     * @see Template::VulkanRenderer::getCurrentFrame()
     * @see Template::VulkanRenderer::updateScene()
     * @see Template::VulkanRenderer::drawObjects()
     * @sa Template::VulkanRenderer::renderThread()
     * @sa Template::VulkanRenderer::initThread()
     * @sa Template::VulkanRenderer::Init()
     * @sa Template::VulkanRenderer::Shutdown()
     */
    void VulkanRenderer::renderFrame()
    {
        VK_CHECK(vkWaitForFences(_device, 1, &getCurrentFrame().RenderFence, VK_TRUE, UINT64_MAX));
        VK_CHECK(vkResetFences(_device, 1, &getCurrentFrame().RenderFence));

        uint32_t swapchainImageIndex;

        VkAcquireNextImageInfoKHR acquireNextImageInfo { VK_STRUCTURE_TYPE_ACQUIRE_NEXT_IMAGE_INFO_KHR };
        acquireNextImageInfo.pNext = nullptr;
        acquireNextImageInfo.swapchain = _swapchain;
        acquireNextImageInfo.timeout = 1000000000;
        acquireNextImageInfo.semaphore = getCurrentFrame().PresentSemaphore;
        acquireNextImageInfo.fence = nullptr;
        acquireNextImageInfo.deviceMask = 0x1;

        VK_CHECK(vkAcquireNextImage2KHR(_device, &acquireNextImageInfo, &swapchainImageIndex));

        VK_CHECK(vkResetCommandBuffer(getCurrentFrame().MainCommandBuffer, 0));

        updateScene();

        VkCommandBuffer cmd = getCurrentFrame().MainCommandBuffer;

        VkCommandBufferBeginInfo beginInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
        beginInfo.pNext = nullptr;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        VK_CHECK(vkBeginCommandBuffer(cmd, &beginInfo));

        VkClearValue clearValue
        {
            .color = { 
                0.f,
                0.f,
                0.f,
                1.f 
            }
        };

        VkClearValue depthClearValue
        {
            .depthStencil = {
                .depth = 1.f
            }
        };

        VkRenderPassBeginInfo renderPassBeginInfo { VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO };
        renderPassBeginInfo.pNext = nullptr;
        renderPassBeginInfo.renderPass = _renderPass;
        renderPassBeginInfo.renderArea =
        {
                .offset = {
                        .x = 0,
                        .y = 0
                },
                .extent = _windowExtent
        };
        renderPassBeginInfo.framebuffer = _framebuffers[swapchainImageIndex];

        VkSubpassBeginInfo subpassBeginInfo { VK_STRUCTURE_TYPE_SUBPASS_BEGIN_INFO };
        subpassBeginInfo.pNext = nullptr;
        subpassBeginInfo.contents = VK_SUBPASS_CONTENTS_INLINE;

        // Connect clear values
        VkClearValue clearValues[2] { clearValue, depthClearValue };

        renderPassBeginInfo.clearValueCount = 2;
        renderPassBeginInfo.pClearValues = &clearValues[0];

        vkCmdBeginRenderPass2(cmd, &renderPassBeginInfo, &subpassBeginInfo);

        drawObjects(cmd, _renderObjects.data(), _renderObjects.size());

        renderImGui();

        VkSubpassEndInfo subpassEndInfo { VK_STRUCTURE_TYPE_SUBPASS_END_INFO };
        subpassEndInfo.pNext = nullptr;

        vkCmdEndRenderPass2(cmd, &subpassEndInfo);

        VK_CHECK(vkEndCommandBuffer(cmd));

        VkSubmitInfo2 submitInfo2 { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
        submitInfo2.pNext = nullptr;

        // Semaphores
        VkSemaphoreSubmitInfoKHR presentSemaphoreInfo { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO_KHR };
        presentSemaphoreInfo.pNext = nullptr;
        presentSemaphoreInfo.semaphore = getCurrentFrame().PresentSemaphore;
        presentSemaphoreInfo.value = 0;
        presentSemaphoreInfo.stageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

        submitInfo2.waitSemaphoreInfoCount = 1;
        submitInfo2.pWaitSemaphoreInfos = &presentSemaphoreInfo;

        VkSemaphoreSubmitInfoKHR renderSemaphoreInfo { VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO_KHR };
        renderSemaphoreInfo.pNext = nullptr;
        renderSemaphoreInfo.semaphore = getCurrentFrame().RenderSemaphore;
        renderSemaphoreInfo.value = 0;
        renderSemaphoreInfo.stageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

        submitInfo2.signalSemaphoreInfoCount = 1;
        submitInfo2.pSignalSemaphoreInfos = &renderSemaphoreInfo;

        // Command buffers
        VkCommandBufferSubmitInfoKHR commandBufferInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO_KHR };
        commandBufferInfo.pNext = nullptr;
        commandBufferInfo.commandBuffer = cmd;

        submitInfo2.commandBufferInfoCount = 1;
        submitInfo2.pCommandBufferInfos = &commandBufferInfo;

        VK_CHECK(vkQueueSubmit2(_graphicsQueue, 1, &submitInfo2, getCurrentFrame().RenderFence));

        VkPresentInfoKHR presentInfoKhr { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
        presentInfoKhr.pNext = nullptr;
        presentInfoKhr.swapchainCount = 1;
        presentInfoKhr.pSwapchains = &_swapchain;

        presentInfoKhr.waitSemaphoreCount = 1;
        presentInfoKhr.pWaitSemaphores = &renderSemaphoreInfo.semaphore;

        presentInfoKhr.pImageIndices = &swapchainImageIndex;

        VK_CHECK(vkQueuePresentKHR(_graphicsQueue, &presentInfoKhr));
        
        ++_frameNumber;
    }

    /**
     * @brief Retrieves the current frame data.
     * @ingroup vulkan_renderer
     *
     * @return The current frame data.
     *
     * @see Template::FrameData
     * @sa vulkan_types.h
     * @sa Template::VulkanRenderer::renderFrame()
     */
    FrameData& VulkanRenderer::getCurrentFrame()
    {
        return _frames[_frameNumber % MAX_FRAMES_IN_FLIGHT];
    }

    /**
     * @brief Creates a buffer.
     * @ingroup vulkan_renderer
     *
     * @details This function creates a buffer using the Vulkan Memory Allocator library.
     * It creates a `VkBufferCreateInfo` structure and a `VmaAllocationCreateInfo` structure, and then calls `vmaCreateBuffer` to create the buffer.
     *
     * @param allocSize The size of the buffer.
     * @param usage The usage flags of the buffer.
     * @param memoryUsage The memory usage of the buffer.
     * @return The created buffer.
     *
     * @see Template::AllocatedBuffer
     * @sa vulkan_types.h
     */

    AllocatedBuffer VulkanRenderer::createBuffer(size_t allocSize, VkBufferUsageFlags usage, VmaMemoryUsage memoryUsage)
    {
        VkBufferCreateInfo bufferCreateInfo { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
        bufferCreateInfo.pNext = nullptr;

        bufferCreateInfo.size = allocSize;
        bufferCreateInfo.usage = usage;

        VmaAllocationCreateInfo allocationCreateInfo {};
        allocationCreateInfo.usage = memoryUsage;

        AllocatedBuffer allocatedBuffer {};

        VK_CHECK(vmaCreateBuffer(_allocator, &bufferCreateInfo, &allocationCreateInfo, &allocatedBuffer.Buffer, &allocatedBuffer.Allocation, nullptr));

        return allocatedBuffer;
    }

    /**
     * @brief Pads a uniform buffer size.
     * @ingroup vulkan_renderer
     *
     * @details This function pads a uniform buffer size to the minimum uniform buffer offset alignment.
     * It checks if the minimum uniform buffer offset alignment is greater than 0, and if so, it aligns the size to the minimum uniform buffer offset alignment.
     *
     * @param originalSize The original size of the uniform buffer.
     * @return The padded size of the uniform buffer.
     *
     * @see Template::VulkanRenderer::createBuffer()
     * @sa vulkan_types.h
     */
    size_t VulkanRenderer::padUniformBufferSize(size_t originalSize)
    {
        size_t minUboAlignment = _gpuProperties.limits.minUniformBufferOffsetAlignment;
        size_t alignedSize = originalSize;

        if (minUboAlignment > 0)
        {
            alignedSize = (alignedSize + minUboAlignment - 1) & ~(minUboAlignment - 1);
        }

        return alignedSize;
    }

    /**
     * @brief Initializes core Vulkan components.
     * @ingroup vulkan_renderer
     *
     * @details This function initializes the core Vulkan components.
     * It creates a Vulkan instance, requests a Vulkan surface, selects a physical device, creates a Vulkan device, and creates a VMA allocator.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::initCore()
    {
        // Initialize Vulkan instance
        SPDLOG_DEBUG("Initializing Vulkan instance");
        vkb::InstanceBuilder builder;

        auto builderInstance = builder.set_app_name(_rendererSettings.ApplicationName.c_str())
                .request_validation_layers(true)
                .require_api_version(1, 3, 0)
                .use_default_debug_messenger()
                .build();

        vkb::Instance vkb_inst = builderInstance.value();

        SPDLOG_DEBUG("Assigning _instance and _debug_messenger");
        _instance = vkb_inst.instance;
        _debug_messenger = vkb_inst.debug_messenger;

        // Request Vulkan surface
        SPDLOG_DEBUG("Requesting Vulkan surface");
        SPDLOG_DEBUG("Casting surfaceArgs");
        std::unordered_map<SurfaceArgs, std::any> surfaceArgs
        {
            { SurfaceArgs::INSTANCE, _instance },
            { SurfaceArgs::OUT_SURFACE, &_surface }
        };

        SPDLOG_DEBUG("Requesting draw surface");
        ServiceLocator::GetWindow()->RequestDrawSurface(surfaceArgs);

        // Select physical device
        SPDLOG_DEBUG("Selecting physical device");
        vkb::PhysicalDeviceSelector selector { vkb_inst };
        vkb::PhysicalDevice vkbPhysicalDevice
        {
            selector
                .set_minimum_version(1, 3)
                .set_surface(_surface)
                .select()
                .value()
        };

        // Create Vulkan device
        SPDLOG_DEBUG("Creating Vulkan device");

        vkb::DeviceBuilder deviceBuilder { vkbPhysicalDevice };

        VkPhysicalDeviceSynchronization2FeaturesKHR synchronization2Features { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES_KHR };
        synchronization2Features.pNext = nullptr;
        synchronization2Features.synchronization2 = VK_TRUE;

        VkPhysicalDeviceShaderDrawParametersFeatures drawParametersFeatures { VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_DRAW_PARAMETERS_FEATURES };
        drawParametersFeatures.pNext = nullptr;
        drawParametersFeatures.shaderDrawParameters = VK_TRUE;

        deviceBuilder.add_pNext(&synchronization2Features);
        deviceBuilder.add_pNext(&drawParametersFeatures);
        
        vkb::Device vkbDevice { deviceBuilder.build().value() };

        SPDLOG_DEBUG("Saving devices");
        _device = vkbDevice.device;
        _physicalDevice = vkbPhysicalDevice.physical_device;

        _graphicsQueue = vkbDevice.get_queue(vkb::QueueType::graphics).value();
        _graphicsQueueFamily = vkbDevice.get_queue_index(vkb::QueueType::graphics).value();

        // Create VMA allocator
        SPDLOG_DEBUG("Creating vma allocator");
        VmaAllocatorCreateInfo vmaAllocatorCreateInfo {};
        vmaAllocatorCreateInfo.device = _device;
        vmaAllocatorCreateInfo.physicalDevice = _physicalDevice;
        vmaAllocatorCreateInfo.instance = _instance;

        vmaCreateAllocator(&vmaAllocatorCreateInfo, &_allocator);

        _gpuProperties = vkbDevice.physical_device.properties;

        VkSampleCountFlagBits maxSamples = getMaxUsableSampleCount();
        if (Settings::Get<int>("msaa").success && Settings::Get<int>("msaa").value <= static_cast<int>(maxSamples))
        {
            _msaaSamples = static_cast<VkSampleCountFlagBits>(Settings::Get<int>("msaa").value);
        }
        else if (Settings::Get<int>("msaa").success)
        {
            SPDLOG_ERROR("MSAA setting is greater than the maximum sample count, setting to maximum sample count: {}", maxSamples);
            Settings::Set<int>("msaa", maxSamples);
            _msaaSamples = maxSamples;
        }
        else
        {
            SPDLOG_ERROR("MSAA setting not found, setting to maximum sample count: {}", maxSamples);
            Settings::Set<int>("msaa", maxSamples);
            _msaaSamples = maxSamples;
        }

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            vmaDestroyAllocator(_allocator);
            vkDestroyDevice(_device, nullptr);
            vkDestroySurfaceKHR(_instance, _surface, nullptr);
            vkb::destroy_debug_utils_messenger(_instance, _debug_messenger);
            vkDestroyInstance(_instance, nullptr);
        });
    }

    /**
     * @brief Creates the swapchain.
     * @ingroup vulkan_renderer
     *
     * @details This function creates the swapchain.
     * It creates a `vkb::SwapchainBuilder` object, sets the desired present mode, sets the desired extent, and builds the swapchain.
     * It then stores the swapchain and related images.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::createSwapchain()
    {
        auto [width, height] = ServiceLocator::GetWindow()->GetWindowExtents();
        _windowExtent.width = width;
        _windowExtent.height = height;

        SPDLOG_DEBUG("Creating swapchain builder and swapchain");
        vkb::SwapchainBuilder swapchainBuilder { _physicalDevice, _device, _surface };
        vkb::Swapchain vkbSwapchain = swapchainBuilder
            .use_default_format_selection()
            .set_desired_present_mode(VK_PRESENT_MODE_IMMEDIATE_KHR)
            .set_desired_extent(width, height)
            .build()
            .value();
        
        // Store swapchain and related images
        SPDLOG_DEBUG("Storing swapchain and images");
        _swapchain = vkbSwapchain.swapchain;
        _swapchainImages = vkbSwapchain.get_images().value();
        _swapchainImageViews = vkbSwapchain.get_image_views().value();
        _swapchainImageFormat = vkbSwapchain.image_format;

        // Depth image
        VkExtent3D depthImageExtent { width, height, 1 };

        _depthFormat = VK_FORMAT_D32_SFLOAT;

        VkImageCreateInfo depthImageCreateInfo = VulkanInitializers::ImageCreateInfo(_depthFormat, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, depthImageExtent, 1, _msaaSamples);

        VmaAllocationCreateInfo depthImageAllocationCreateInfo {};
        depthImageAllocationCreateInfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;
        depthImageAllocationCreateInfo.requiredFlags = VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        vmaCreateImage(_allocator, &depthImageCreateInfo, &depthImageAllocationCreateInfo, &_depthImage.Image, &_depthImage.Allocation, nullptr);

        VkImageViewCreateInfo depthImageViewCreateInfo = VulkanInitializers::ImageViewCreateInfo(_depthFormat, _depthImage.Image, VK_IMAGE_ASPECT_DEPTH_BIT);

        VK_CHECK(vkCreateImageView(_device, &depthImageViewCreateInfo, nullptr, &_depthImageView));

        if (_msaaSamples != VK_SAMPLE_COUNT_1_BIT)
        {
            // Color image
            VkImageCreateInfo colorImageCreateInfo = VulkanInitializers::ImageCreateInfo(_swapchainImageFormat, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT, depthImageExtent, 1, _msaaSamples);

            VmaAllocationCreateInfo colorImageAllocationCreateInfo {};
            colorImageAllocationCreateInfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;
            colorImageAllocationCreateInfo.requiredFlags = VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

            vmaCreateImage(_allocator, &colorImageCreateInfo, &colorImageAllocationCreateInfo, &_colorImage.Image, &_colorImage.Allocation, nullptr);

            VkImageViewCreateInfo colorImageViewCreateInfo = VulkanInitializers::ImageViewCreateInfo(_swapchainImageFormat, _colorImage.Image, VK_IMAGE_ASPECT_COLOR_BIT);

            VK_CHECK(vkCreateImageView(_device, &colorImageViewCreateInfo, nullptr, &_colorImageView));
        }

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            vkDestroyImageView(_device, _depthImageView, nullptr);
            vmaDestroyImage(_allocator, _depthImage.Image, _depthImage.Allocation);
            vkDestroyImageView(_device, _colorImageView, nullptr);
            vmaDestroyImage(_allocator, _colorImage.Image, _colorImage.Allocation);
            vkDestroySwapchainKHR(_device, _swapchain, nullptr);
            for (auto& imageView : _swapchainImageViews)
            {
                vkDestroyImageView(_device, imageView, nullptr);
            }
            _swapchainImageViews.clear();
        });
    }

    /**
     * @brief Creates the commands.
     * @ingroup vulkan_renderer
     *
     * @details This function creates the commands.
     * It creates a `VkCommandPoolCreateInfo` structure, and then creates the command pools.
     * It then creates a `VkCommandBufferAllocateInfo` structure, and then allocates the command buffers.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::createCommands()
    {
        SPDLOG_DEBUG("Creating command pool info");
        VkCommandPoolCreateInfo commandPoolCreateInfo = VulkanInitializers::CommandPoolCreateInfo(_graphicsQueueFamily, VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT);

        SPDLOG_DEBUG("Creating command pools");
        for (auto& frame : _frames)
        {
            VK_CHECK(vkCreateCommandPool(_device, &commandPoolCreateInfo, nullptr, &frame.CommandPool));

            VkCommandBufferAllocateInfo commandBufferAllocateInfo = VulkanInitializers::CommandBufferAllocateInfo(frame.CommandPool, 1);

            VK_CHECK(vkAllocateCommandBuffers(_device, &commandBufferAllocateInfo, &frame.MainCommandBuffer));
        }

        SPDLOG_DEBUG("Creating upload pool info");
        VkCommandPoolCreateInfo uploadCommandPoolCreateInfo = VulkanInitializers::CommandPoolCreateInfo(_graphicsQueueFamily, VK_COMMAND_POOL_CREATE_TRANSIENT_BIT);

        SPDLOG_DEBUG("Creating upload command pool");
        VK_CHECK(vkCreateCommandPool(_device, &uploadCommandPoolCreateInfo, nullptr, &_uploadContext.CommandPool));

        VkCommandBufferAllocateInfo uploadCommandBufferAllocateInfo = VulkanInitializers::CommandBufferAllocateInfo(_uploadContext.CommandPool, 1);

        VK_CHECK(vkAllocateCommandBuffers(_device, &uploadCommandBufferAllocateInfo, &_uploadContext.CommandBuffer));

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            for (auto& frame : _frames)
            {
                vkDestroyCommandPool(_device, frame.CommandPool, nullptr);
            }
            vkDestroyCommandPool(_device, _uploadContext.CommandPool, nullptr);
        });
    }

    /**
     * @brief Creates the render pass.
     * @ingroup vulkan_renderer
     *
     * @details This function creates the render pass.
     * It creates a `VkAttachmentDescription2` structure for the color attachment, a `VkAttachmentDescription2` structure for the depth attachment, a `VkAttachmentReference2` structure for the color attachment reference, a `VkAttachmentReference2` structure for the depth attachment reference, a `VkSubpassDescription2` structure for the subpass, a `VkSubpassDependency2` structure for the subpass dependency, a `VkSubpassDependency2` structure for the depth subpass dependency, an array of `VkAttachmentDescription2` structures for the attachments, an array of `VkSubpassDependency2` structures for the subpass dependencies, and a `VkRenderPassCreateInfo2` structure for the render pass.
     * It then creates the render pass.
     *
     * @see Template::VulkanRenderer::initThread()_uploadFence
     */
    void VulkanRenderer::createDefaultRenderPass()
    {
        SPDLOG_DEBUG("Creating color attachment");
        VkAttachmentDescription2 colorAttachment
        {
            .sType = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
            .pNext = nullptr,
            .format = _swapchainImageFormat,
            .samples = _msaaSamples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = _msaaSamples == VK_SAMPLE_COUNT_1_BIT ? VK_IMAGE_LAYOUT_PRESENT_SRC_KHR : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL
        };

        SPDLOG_DEBUG("Creating depth attachment");
        VkAttachmentDescription2 depthAttachment
        {
            .sType = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
            .pNext = nullptr,
            .format = _depthFormat,
            .samples = _msaaSamples,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
        };

        SPDLOG_DEBUG("Creating color resolve attachment");
        VkAttachmentDescription2 colorResolveAttachment
        {
            .sType = VK_STRUCTURE_TYPE_ATTACHMENT_DESCRIPTION_2,
            .pNext = nullptr,
            .format = _swapchainImageFormat,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR
        };

        SPDLOG_DEBUG("Creating Color attachment reference");
        VkAttachmentReference2 colorAttachmentRef
        {
            .sType = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
            .pNext = nullptr,
            .attachment = 0,
            .layout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL
        };

        SPDLOG_DEBUG("Creating depth attachment reference");
        VkAttachmentReference2 depthAttachmentRef
        {
            .sType = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
            .pNext = nullptr,
            .attachment = 1,
            .layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
        };

        SPDLOG_DEBUG("Creating color resolve attachment reference");
        VkAttachmentReference2 colorResolveAttachmentRef
        {
            .sType = VK_STRUCTURE_TYPE_ATTACHMENT_REFERENCE_2,
            .pNext = nullptr,
            .attachment = 2,
            .layout = VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL
        };

        VkAttachmentDescription2* attachments = _msaaSamples == VK_SAMPLE_COUNT_1_BIT ? new VkAttachmentDescription2[2] { colorAttachment, depthAttachment } 
                                                                                      : new VkAttachmentDescription2[3] { colorAttachment, depthAttachment, colorResolveAttachment };

        SPDLOG_DEBUG("Creating subpass");
        VkSubpassDescription2 subpass
        {
            .sType = VK_STRUCTURE_TYPE_SUBPASS_DESCRIPTION_2,
            .pNext = nullptr,
            .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
            .colorAttachmentCount = 1,
            .pColorAttachments = &colorAttachmentRef,
            .pResolveAttachments = _msaaSamples == VK_SAMPLE_COUNT_1_BIT ? nullptr : &colorResolveAttachmentRef,
            .pDepthStencilAttachment = &depthAttachmentRef
        };

        SPDLOG_DEBUG("Creating subpass dependency");
        VkSubpassDependency2 subpassDependency
        {
            .sType = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2,
            .pNext = nullptr,
            .srcSubpass = VK_SUBPASS_EXTERNAL,
            .dstSubpass = 0,
            .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
            .srcAccessMask = 0,
            .dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT
        };

        SPDLOG_DEBUG("Creating depth subpass dependency");
        VkSubpassDependency2 depthSubpassDependency
        {
            .sType = VK_STRUCTURE_TYPE_SUBPASS_DEPENDENCY_2,
            .pNext = nullptr,
            .srcSubpass = VK_SUBPASS_EXTERNAL,
            .dstSubpass = 0,
            .srcStageMask = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
            .dstStageMask = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
            .srcAccessMask = 0,
            .dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT
        };

        VkSubpassDependency2 subpassDependencies[2] { subpassDependency, depthSubpassDependency };

        SPDLOG_DEBUG("Creating render pass info");
        VkRenderPassCreateInfo2 renderPassCreateInfo { VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO_2 };
        renderPassCreateInfo.attachmentCount = _msaaSamples == VK_SAMPLE_COUNT_1_BIT ? 2 : 3;
        renderPassCreateInfo.pAttachments = attachments;
        renderPassCreateInfo.subpassCount = 1;
        renderPassCreateInfo.pSubpasses = &subpass;
        renderPassCreateInfo.dependencyCount = 2;
        renderPassCreateInfo.pDependencies = subpassDependencies;

        SPDLOG_DEBUG("Creating render pass");
        VK_CHECK(vkCreateRenderPass2(_device, &renderPassCreateInfo, nullptr, &_renderPass));

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            vkDestroyRenderPass(_device, _renderPass, nullptr);
        });
    }

    /**
     * @brief Creates the framebuffers.
     * @ingroup vulkan_renderer
     *
     * @details This function creates the framebuffers.
     * It creates a `VkFramebufferCreateInfo` structure, and then resizes the swapchain.
     * It then creates the framebuffers.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::createFramebuffers()
    {
        SPDLOG_DEBUG("Creating framebuffer info");
        VkFramebufferCreateInfo framebufferCreateInfo { VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO };
        framebufferCreateInfo.renderPass = _renderPass;
        framebufferCreateInfo.attachmentCount = _msaaSamples == VK_SAMPLE_COUNT_1_BIT ? 2 : 3;
        framebufferCreateInfo.width = _windowExtent.width;
        framebufferCreateInfo.height = _windowExtent.height;
        framebufferCreateInfo.layers = 1;

        SPDLOG_DEBUG("Resizing swapchain");
        const uint32_t swapchainImageCount = _swapchainImages.size();
        _framebuffers.resize(swapchainImageCount);

        for (unsigned int i { 0 }; i < swapchainImageCount; ++i)
        {
            SPDLOG_DEBUG("Creating framebuffer {}", i);
            VkImageView* attachments = _msaaSamples == VK_SAMPLE_COUNT_1_BIT ? new VkImageView[2] { _swapchainImageViews[i], _depthImageView } 
                                                                             : new VkImageView[3] { _colorImageView, _depthImageView, _swapchainImageViews[i] };

            framebufferCreateInfo.pAttachments = attachments;

            VK_CHECK(vkCreateFramebuffer(_device, &framebufferCreateInfo, nullptr, &_framebuffers[i]));
        }

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            for (auto& framebuffer : _framebuffers)
            {
                vkDestroyFramebuffer(_device, framebuffer, nullptr);
            }
        });
    }

    /**
     * @brief Creates the synchronization structures.
     * @ingroup vulkan_renderer
     *
     * @details This function creates the synchronization structures.
     * It creates a `VkFenceCreateInfo` structure and a `VkSemaphoreCreateInfo` structure, and then creates the fences and semaphores.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::createSyncStructures()
    {
        SPDLOG_DEBUG("Creating fence info");
        VkFenceCreateInfo fenceCreateInfo { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
        fenceCreateInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        SPDLOG_DEBUG("Creating semaphore info");
        VkSemaphoreCreateInfo semaphoreCreateInfo { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };

        SPDLOG_DEBUG("Creating upload fence");
        VkFenceCreateInfo uploadFenceCreateInfo { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
        uploadFenceCreateInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        VK_CHECK(vkCreateFence(_device, &uploadFenceCreateInfo, nullptr, &_uploadContext.Fence));

        SPDLOG_DEBUG("Creating fences and semaphores");
        for (auto& frame : _frames)
        {
            VK_CHECK(vkCreateFence(_device, &fenceCreateInfo, nullptr, &frame.RenderFence));
            VK_CHECK(vkCreateSemaphore(_device, &semaphoreCreateInfo, nullptr, &frame.PresentSemaphore));
            VK_CHECK(vkCreateSemaphore(_device, &semaphoreCreateInfo, nullptr, &frame.RenderSemaphore));
        }

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            vkDestroyFence(_device, _uploadContext.Fence, nullptr);
            for (auto& frame : _frames)
            {
                vkDestroyFence(_device, frame.RenderFence, nullptr);
                vkDestroySemaphore(_device, frame.PresentSemaphore, nullptr);
                vkDestroySemaphore(_device, frame.RenderSemaphore, nullptr);
            }
        });
    }

    /**
     * @brief Creates the descriptor sets.
     * @ingroup vulkan_renderer
     *
     * @details This function creates the descriptor sets.
     * It creates a `VkDescriptorPoolSize` structure for the descriptor pool sizes, a `VkDescriptorPoolCreateInfo` structure for the descriptor pool, a `VkDescriptorSetLayoutBinding` structure for the camera buffer binding, a `VkDescriptorSetLayoutBinding` structure for the scene buffer binding, a `VkDescriptorSetLayoutCreateInfo` structure for the camera buffer layout, a `VkDescriptorSetLayoutBinding` structure for the object buffer binding, a `VkDescriptorSetLayoutCreateInfo` structure for the object buffer layout, and a `VkDescriptorSetAllocateInfo` structure for the descriptor set allocation.
     * It then creates the descriptor pool, descriptor set layouts, and descriptor sets.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::createDescriptorSets()
    {
        std::vector<VkDescriptorPoolSize> poolSizes
        {
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1 },
            { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1 }
        };

        VkDescriptorPoolCreateInfo poolCreateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
        poolCreateInfo.pNext = nullptr;

        poolCreateInfo.flags = 0;
        poolCreateInfo.maxSets = 10;
        poolCreateInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        poolCreateInfo.pPoolSizes = poolSizes.data();

        VK_CHECK(vkCreateDescriptorPool(_device, &poolCreateInfo, nullptr, &_descriptorPool));

        VkDescriptorSetLayoutBinding cameraBufferBinding = VulkanInitializers::DescriptorSetLayoutBinding(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_VERTEX_BIT, 0);
        VkDescriptorSetLayoutBinding sceneBufferBinding = VulkanInitializers::DescriptorSetLayoutBinding(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 1);

        VkDescriptorSetLayoutBinding bindings[2] { cameraBufferBinding, sceneBufferBinding };

        VkDescriptorSetLayoutCreateInfo cameraBufferLayoutCreateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
        cameraBufferLayoutCreateInfo.pNext = nullptr;

        cameraBufferLayoutCreateInfo.bindingCount = 2;
        cameraBufferLayoutCreateInfo.pBindings = bindings;
        cameraBufferLayoutCreateInfo.flags = 0;

        VK_CHECK(vkCreateDescriptorSetLayout(_device, &cameraBufferLayoutCreateInfo, nullptr, &_globalSetLayout));

        VkDescriptorSetLayoutBinding objectBufferBinding = VulkanInitializers::DescriptorSetLayoutBinding(VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, VK_SHADER_STAGE_VERTEX_BIT, 0);

        VkDescriptorSetLayoutCreateInfo objectBufferLayoutCreateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
        objectBufferLayoutCreateInfo.pNext = nullptr;

        objectBufferLayoutCreateInfo.bindingCount = 1;
        objectBufferLayoutCreateInfo.pBindings = &objectBufferBinding;
        objectBufferLayoutCreateInfo.flags = 0;

        VK_CHECK(vkCreateDescriptorSetLayout(_device, &objectBufferLayoutCreateInfo, nullptr, &_objectSetLayout));

        VkDescriptorSetLayoutBinding textureSamplerBinding = VulkanInitializers::DescriptorSetLayoutBinding(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT, 0);

        VkDescriptorSetLayoutCreateInfo textureSamplerLayoutCreateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
        textureSamplerLayoutCreateInfo.pNext = nullptr;

        textureSamplerLayoutCreateInfo.bindingCount = 1;
        textureSamplerLayoutCreateInfo.pBindings = &textureSamplerBinding;
        textureSamplerLayoutCreateInfo.flags = 0;

        VK_CHECK(vkCreateDescriptorSetLayout(_device, &textureSamplerLayoutCreateInfo, nullptr, &_singleTextureSetLayout));

        const size_t sceneDataBufferSize = MAX_FRAMES_IN_FLIGHT * padUniformBufferSize(sizeof(GPUSceneData));
        _sceneDataBuffer = createBuffer(sceneDataBufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
        SPDLOG_DEBUG("Scene data buffer created with size: {}", sceneDataBufferSize);

        for (unsigned int i { 0 }; i < MAX_FRAMES_IN_FLIGHT; ++i)
        {
            auto& frame = _frames[i];

            const size_t objectBufferSize = sizeof(GPUObjectData) * MAX_OBJECTS;
            frame.ObjectBuffer = createBuffer(objectBufferSize, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
            SPDLOG_DEBUG("Frame {} object buffer created with size {}", i, objectBufferSize);

            const size_t cameraBufferSize = sizeof(GPUCameraData);
            frame.CameraBuffer = createBuffer(cameraBufferSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
            SPDLOG_DEBUG("Frame {} camera buffer created with size {}", i, cameraBufferSize);

            VkDescriptorSetAllocateInfo descriptorSetAllocateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
            descriptorSetAllocateInfo.pNext = nullptr;

            descriptorSetAllocateInfo.descriptorPool = _descriptorPool;
            descriptorSetAllocateInfo.descriptorSetCount = 1;
            descriptorSetAllocateInfo.pSetLayouts = &_globalSetLayout;

            VkDescriptorSetAllocateInfo objectDescriptorSetAllocateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
            objectDescriptorSetAllocateInfo.pNext = nullptr;

            objectDescriptorSetAllocateInfo.descriptorPool = _descriptorPool;
            objectDescriptorSetAllocateInfo.descriptorSetCount = 1;
            objectDescriptorSetAllocateInfo.pSetLayouts = &_objectSetLayout;

            VK_CHECK(vkAllocateDescriptorSets(_device, &descriptorSetAllocateInfo, &frame.GlobalDescriptor));
            VK_CHECK(vkAllocateDescriptorSets(_device, &objectDescriptorSetAllocateInfo, &frame.ObjectDescriptor));
            SPDLOG_DEBUG("Allocated descriptor sets for frame {}", i);

            VkDescriptorBufferInfo cameraBufferInfo {};
            cameraBufferInfo.buffer = frame.CameraBuffer.Buffer;
            cameraBufferInfo.offset = 0;
            cameraBufferInfo.range = sizeof(GPUCameraData);

            VkDescriptorBufferInfo sceneBufferInfo {};
            sceneBufferInfo.buffer = _sceneDataBuffer.Buffer;
            sceneBufferInfo.offset = 0;
            sceneBufferInfo.range = sizeof(GPUSceneData);

            VkDescriptorBufferInfo objectBufferInfo {};
            objectBufferInfo.buffer = frame.ObjectBuffer.Buffer;
            objectBufferInfo.offset = 0;
            objectBufferInfo.range = sizeof(GPUObjectData) * MAX_OBJECTS;

            VkWriteDescriptorSet cameraBufferWrite = VulkanInitializers::WriteDescriptorSet(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, frame.GlobalDescriptor, &cameraBufferInfo, 0);
            VkWriteDescriptorSet sceneBufferWrite = VulkanInitializers::WriteDescriptorSet(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, frame.GlobalDescriptor, &sceneBufferInfo, 1);
            VkWriteDescriptorSet objectBufferWrite = VulkanInitializers::WriteDescriptorSet(VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, frame.ObjectDescriptor, &objectBufferInfo, 0);
        
            VkWriteDescriptorSet descriptorWrites[3] { cameraBufferWrite, sceneBufferWrite, objectBufferWrite };

            vkUpdateDescriptorSets(_device, 3, descriptorWrites, 0, nullptr);

            SPDLOG_DEBUG("Descriptor sets updated for frame {}", i);
        }

        SPDLOG_INFO("Descriptor sets created");

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            vkDestroyDescriptorSetLayout(_device, _globalSetLayout, nullptr);
            vkDestroyDescriptorSetLayout(_device, _objectSetLayout, nullptr);
            vkDestroyDescriptorSetLayout(_device, _singleTextureSetLayout, nullptr);
            vkDestroyDescriptorPool(_device, _descriptorPool, nullptr);
            vmaDestroyBuffer(_allocator, _sceneDataBuffer.Buffer, _sceneDataBuffer.Allocation);
            for (auto& frame : _frames)
            {
                vmaDestroyBuffer(_allocator, frame.CameraBuffer.Buffer, frame.CameraBuffer.Allocation);
                vmaDestroyBuffer(_allocator, frame.ObjectBuffer.Buffer, frame.ObjectBuffer.Allocation);
            }
        });
    }

    /**
     * @brief loads the textures.
     * @ingroup vulkan_renderer
     * 
     * @details This function loads the textures.
     * It stores these textures in the `_textures` map.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::loadTextures()
    {
        Texture wormholeGen;
        VulkanUtilities::LoadImage(this, "WormholeGen_4k_BC.png", wormholeGen.Image, wormholeGen.MipLevels);
        if (wormholeGen.MipLevels > _mipLevels) _mipLevels = wormholeGen.MipLevels;

        VkImageViewCreateInfo imageViewCreateInfo = VulkanInitializers::ImageViewCreateInfo(VK_FORMAT_R8G8B8A8_SRGB, wormholeGen.Image.Image, VK_IMAGE_ASPECT_COLOR_BIT, wormholeGen.MipLevels);
        VK_CHECK(vkCreateImageView(_device, &imageViewCreateInfo, nullptr, &wormholeGen.ImageView));

        _textures["wormhole_gen"] = wormholeGen;

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            for (auto& texture : _textures)
            {
                vkDestroyImageView(_device, texture.second.ImageView, nullptr);
                vmaDestroyImage(_allocator, texture.second.Image.Image, texture.second.Image.Allocation);
            }
            _textures.clear();
        });
    }

    /**
     * @brief Loads the shaders and meshes.
     * @ingroup vulkan_renderer
     *
     * @details This function loads the shaders and meshes.
     * It creates a `VulkanShader`, `VulkanVertexBuffer`, and `VulkanIndexBuffer` for each mesh.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::loadMeshes()
    {
        // Wormhole Generator
        auto wormholeGenShader = CreateShader();
        wormholeGenShader->Load("basic.vert.spv", "textured_lit.frag.spv");
        wormholeGenShader->LoadFromObj("WormholeGen.obj");

        _meshes["wormhole_gen"] = wormholeGenShader;

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            _meshes.clear();
            _materials.clear();
        });
    }

    /**
     * @brief Initializes the scene.
     * @ingroup vulkan_renderer
     *
     * @details This function initializes the scene.
     * It creates a sampler and maps the texture to the material.
     * It then creates a render object and adds it to the render objects vector.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::initScene()
    {
        SPDLOG_DEBUG("Initializing scene");

        VkSamplerCreateInfo samplerCreateInfo = VulkanInitializers::SamplerCreateInfo(VK_FILTER_NEAREST, _mipLevels);
        VkSampler sampler;
        VK_CHECK(vkCreateSampler(_device, &samplerCreateInfo, nullptr, &sampler));
        
        Material* wormholeGenMaterial = getMaterial("default");

        VkDescriptorSetAllocateInfo textureSamplerDescriptorSetAllocateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
        textureSamplerDescriptorSetAllocateInfo.pNext = nullptr;

        textureSamplerDescriptorSetAllocateInfo.descriptorPool = _descriptorPool;
        textureSamplerDescriptorSetAllocateInfo.descriptorSetCount = 1;
        textureSamplerDescriptorSetAllocateInfo.pSetLayouts = &_singleTextureSetLayout;

        VK_CHECK(vkAllocateDescriptorSets(_device, &textureSamplerDescriptorSetAllocateInfo, &wormholeGenMaterial->TextureSet));

        VkDescriptorImageInfo textureDescriptorImageInfo {};
        textureDescriptorImageInfo.sampler = sampler;
        textureDescriptorImageInfo.imageView = _textures["wormhole_gen"].ImageView;
        textureDescriptorImageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        VkWriteDescriptorSet textureWrite = VulkanInitializers::WriteDescriptorImage(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, wormholeGenMaterial->TextureSet, &textureDescriptorImageInfo, 0);

        vkUpdateDescriptorSets(_device, 1, &textureWrite, 0, nullptr);

        RenderObject wormholeGen;
        wormholeGen.Mesh = getMesh("wormhole_gen");
        wormholeGen.ObjectMaterial = wormholeGenMaterial;

        glm::mat4 translation { glm::translate(glm::mat4 { 1.f }, glm::vec3(0, 5, 0)) };
        glm::mat4 scale { glm::scale(glm::mat4 { 1.f }, glm::vec3(10, 10, 10)) };
        glm::mat4 rotation { glm::rotate(glm::mat4 { 1.f }, glm::radians(90.f), glm::vec3(1, 0, 0)) };

        wormholeGen.ModelMatrix = translation * rotation * scale;

        _renderObjects.push_back(wormholeGen);

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this, sampler]()
        {
            vkDestroySampler(_device, sampler, nullptr);
            _renderObjects.clear();
        });
    }

    /**
     * @brief Initializes ImGui.
     * @ingroup vulkan_renderer
     *
     * @details This function initializes ImGui.
     * It creates a `VkDescriptorPoolSize` structure for the descriptor pool sizes, and then creates the descriptor pool.
     * It then creates the ImGui context, initializes ImGui for SDL2, and creates the ImGui fonts texture.
     *
     * @see Template::VulkanRenderer::initThread()
     */
    void VulkanRenderer::initImGui()
    {
        std::vector<VkDescriptorPoolSize> poolSizes
        {
            { VK_DESCRIPTOR_TYPE_SAMPLER, 1000 },
            { VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1000 },
            { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1000 },
            { VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1000 },
            { VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, 1000 },
            { VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 1000 }
        };

        VkDescriptorPoolCreateInfo poolCreateInfo { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
        poolCreateInfo.pNext = nullptr;

        poolCreateInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        poolCreateInfo.maxSets = 1000;
        poolCreateInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        poolCreateInfo.pPoolSizes = poolSizes.data();

        VK_CHECK(vkCreateDescriptorPool(_device, &poolCreateInfo, nullptr, &_imguiPool));

        ImGui::CreateContext();

        ImGui_ImplSDL2_InitForVulkan(dynamic_cast<SDLWindow*>(ServiceLocator::GetWindow())->GetWindow());

        ImGui::StyleColorsDark();

        ImGui_ImplVulkan_InitInfo initInfo {};
        initInfo.Instance = _instance;
        initInfo.PhysicalDevice = _physicalDevice;
        initInfo.Device = _device;
        initInfo.QueueFamily = _graphicsQueueFamily;
        initInfo.Queue = _graphicsQueue;
        initInfo.PipelineCache = VK_NULL_HANDLE;
        initInfo.DescriptorPool = _imguiPool;
        initInfo.Allocator = nullptr;
        initInfo.MinImageCount = 3;
        initInfo.ImageCount = 3;
        initInfo.CheckVkResultFn = nullptr;
        initInfo.MSAASamples = _msaaSamples;
        
        ImGui_ImplVulkan_Init(&initInfo, _renderPass);

        immediateSubmit([&](VkCommandBuffer cmd)
        {
            ImGui_ImplVulkan_CreateFontsTexture(cmd);
        });

        ImGui_ImplVulkan_DestroyFontUploadObjects();

        // Add to delete queue
        SPDLOG_DEBUG("Adding to delete queue");
        _mainDeleteQueue.push_front([this]()
        {
            vkDestroyDescriptorPool(_device, _imguiPool, nullptr);
            ImGui_ImplVulkan_Shutdown();
            //ImGui_ImplSDL2_Shutdown();
        });
    }

    /**
     * @brief Updates the positions of the vertices (currently unused).
     * @ingroup vulkan_renderer
     *
     * @see Template::VulkanRenderer::RenderFrame()
     */
    void VulkanRenderer::updateScene(){}

    /**
     * @brief Creates a material.
     *
     * @details This function creates a material and adds it to the materials map.
     *
     * @param pipeline The pipeline to use for the material.
     * @param layout The pipeline layout to use for the material.
     * @param name The name of the material.
     * @return A pointer to the material.
     *
     * @see Template::VulkanShader::Load()
     * @see Template::VulkanRenderer::getMaterial()
     */
    Material* VulkanRenderer::createMaterial(VkPipeline pipeline, VkPipelineLayout layout, const std::string& name)
    {
        Material material;
        material.Pipeline = pipeline;
        material.PipelineLayout = layout;

        _materials[name] = material;

        return &_materials[name];
    }

    /**
     * @brief Gets a material.
     * @ingroup vulkan_renderer
     *
     * @details This function gets a material from the materials map.
     *
     * @param name The name of the material.
     * @return A pointer to the material.
     *
     * @see Template::VulkanRenderer::createMaterial()
     * @see Template::VulkanRenderer::initScene()
     */
    Material* VulkanRenderer::getMaterial(const std::string& name)
    {
        auto it = _materials.find(name);
        if (it != _materials.end())
        {
            return &(*it).second;
        }

        return nullptr;
    }

    /**
     * @brief Creates a mesh.
     * @ingroup vulkan_renderer
     *
     * @details This function creates a mesh and adds it to the meshes map.
     *
     * @param name The name of the mesh.
     * @return A shared pointer to the mesh.
     *
     * @see Template::VulkanRenderer::initScene()
     */
    std::shared_ptr<Shader> VulkanRenderer::getMesh(const std::string& name)
    {
        auto it = _meshes.find(name);
        if (it != _meshes.end())
        {
            return (*it).second;
        }

        return nullptr;
    }

    /**
     * @brief Submits a function to be executed immediately.
     * @ingroup vulkan_renderer
     *
     * @details This function submits a function to be executed immediately.
     * It creates a `VkCommandBufferBeginInfo` structure, and then begins the command buffer.
     * It then executes the function, ends the command buffer, and submits the command buffer.
     *
     * @param function The function to execute.
     *
     * @see Template::VulkanRenderer::creatCommands()
     */
    void VulkanRenderer::immediateSubmit(std::function<void(VkCommandBuffer cmd)>&& function)
    {
        VkCommandBuffer cmd = _uploadContext.CommandBuffer;

        VkCommandBufferBeginInfo beginInfo = VulkanInitializers::CommandBufferBeginInfo(VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT);

        VK_CHECK(vkWaitForFences(_device, 1, &_uploadContext.Fence, true, UINT64_MAX));
        VK_CHECK(vkResetFences(_device, 1, &_uploadContext.Fence));

        VK_CHECK(vkBeginCommandBuffer(cmd, &beginInfo));

        function(cmd);

        VK_CHECK(vkEndCommandBuffer(cmd));

        VkSubmitInfo2 submitInfo2 { VK_STRUCTURE_TYPE_SUBMIT_INFO_2 };
        submitInfo2.pNext = nullptr;

        VkCommandBufferSubmitInfoKHR commandBufferInfo { VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO_KHR };
        commandBufferInfo.pNext = nullptr;
        commandBufferInfo.commandBuffer = cmd;

        submitInfo2.commandBufferInfoCount = 1;
        submitInfo2.pCommandBufferInfos = &commandBufferInfo;
        submitInfo2.waitSemaphoreInfoCount = 0;
        submitInfo2.pWaitSemaphoreInfos = nullptr;
        submitInfo2.signalSemaphoreInfoCount = 0;
        submitInfo2.pSignalSemaphoreInfos = nullptr;

        VK_CHECK(vkQueueSubmit2(_graphicsQueue, 1, &submitInfo2, _uploadContext.Fence));

        VK_CHECK(vkQueueWaitIdle(_graphicsQueue));
        VK_CHECK(vkResetCommandPool(_device, _uploadContext.CommandPool, 0));
    }

    /**
     * @brief Gets the maximum sample count.
     * @ingroup vulkan_renderer
     *
     * @details This function gets the maximum sample count.
     * It uses the framebuffer color sample counts and the framebuffer depth sample counts to determine the maximum sample count.
     *
     * @return The maximum sample count.
     *
     * @see Template::VulkanRenderer::createRenderPass()
     * @see Template::VulkanRenderer::createSwapchain()
     * @sa Template::VulkanRenderer::initCore()
     */
    VkSampleCountFlagBits VulkanRenderer::getMaxUsableSampleCount()
    {
        VkSampleCountFlags counts = _gpuProperties.limits.framebufferColorSampleCounts & _gpuProperties.limits.framebufferDepthSampleCounts;

        if (counts & VK_SAMPLE_COUNT_64_BIT) return VK_SAMPLE_COUNT_64_BIT;
        if (counts & VK_SAMPLE_COUNT_32_BIT) return VK_SAMPLE_COUNT_32_BIT;
        if (counts & VK_SAMPLE_COUNT_16_BIT) return VK_SAMPLE_COUNT_16_BIT;
        if (counts & VK_SAMPLE_COUNT_8_BIT) return VK_SAMPLE_COUNT_8_BIT;
        if (counts & VK_SAMPLE_COUNT_4_BIT) return VK_SAMPLE_COUNT_4_BIT;
        if (counts & VK_SAMPLE_COUNT_2_BIT) return VK_SAMPLE_COUNT_2_BIT;

        return VK_SAMPLE_COUNT_1_BIT;
    }

    void VulkanRenderer::processEvents()
    {
        while (!_eventQueue.empty())
        {
            auto& event = _eventQueue.front();
            _eventQueue.pop();
            
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) _renderThreadRunning = false;
        }
    }

    /**
     * @brief Draws objects to the screen.
     * @ingroup vulkan_renderer
     *
     * @details This function draws objects to the screen.
     * It uploads the camera data, scene data, and object data to the GPU.
     * It then binds the pipeline and descriptor sets, and then draws the objects.
     *
     * @param cmd The command buffer to use.
     * @param first A pointer to the first object in the array of objects to draw.
     * @param count The number of objects to draw.
     *
     * @see Template::VulkanRenderer::RenderFrame()
     * @sa Template::VulkanRenderer::createDescriptorSets()
     * @sa Template::VulkanRenderer::loadMeshes()
     * @sa Template::VulkanRenderer::initScene()
     * @sa Template::VulkanRenderer::updateScene()
     */
    void VulkanRenderer::drawObjects(VkCommandBuffer cmd, RenderObject* first, int count)
    {
        glm::vec3 cameraPosition { 0.f, -6.f, -20.f };

        glm::mat4 view { glm::translate(glm::mat4 { 1.f }, cameraPosition) };

        if (!Settings::Get<double>("fov").success)
        {
            SPDLOG_ERROR("fov not found in settings, setting to default of 90");
            Settings::Set<double>("fov", 90.f);
        }

        double fovDouble = Settings::Get<double>("fov").value;
        float fov = static_cast<float>(fovDouble);

        glm::mat4 projection { glm::perspective(glm::radians(fov), static_cast<float>(_windowExtent.width) / static_cast<float>(_windowExtent.height), 0.1f, 200.f) };
        projection[1][1] *= -1;

        void* data;
        
        //* Camera data
        GPUCameraData cameraData;
        cameraData.Proj = projection;
        cameraData.View = view;
        cameraData.ViewProj = projection * view;

        vmaMapMemory(_allocator, getCurrentFrame().CameraBuffer.Allocation, &data);
        memcpy(data, &cameraData, sizeof(GPUCameraData));
        vmaUnmapMemory(_allocator, getCurrentFrame().CameraBuffer.Allocation);

        //* Scene data
        _sceneData.AmbientColor = { 0.f, 0.f, 0.f, 1.f };

        char* sceneDataPtr;
        vmaMapMemory(_allocator, _sceneDataBuffer.Allocation, reinterpret_cast<void**>(&sceneDataPtr));

        int frameIndex = _frameNumber % MAX_FRAMES_IN_FLIGHT;
        sceneDataPtr += padUniformBufferSize(sizeof(GPUSceneData)) * frameIndex;

        memcpy(sceneDataPtr, &_sceneData, sizeof(GPUSceneData));
        vmaUnmapMemory(_allocator, _sceneDataBuffer.Allocation);

        //* Object data
        vmaMapMemory(_allocator, getCurrentFrame().ObjectBuffer.Allocation, &data);

        GPUObjectData objectData[count];

        for (int i { 0 }; i < count; ++i)
        {
            RenderObject& object = first[i];
            objectData[i].ModelMatrix = glm::rotate(object.ModelMatrix, glm::radians(static_cast<float>(_frameNumber) / 1.5f), glm::vec3(0.0f, 0.0f, 1.0f));
        }
        
        memcpy(data, &objectData, sizeof(GPUObjectData) * count);
        vmaUnmapMemory(_allocator, getCurrentFrame().ObjectBuffer.Allocation);

        std::shared_ptr<Shader> lastShader { nullptr };
        Material* lastMaterial { nullptr };

        VkDescriptorBufferInfo cameraBufferInfo {};
        cameraBufferInfo.buffer = getCurrentFrame().CameraBuffer.Buffer;
        cameraBufferInfo.offset = 0;
        cameraBufferInfo.range = sizeof(GPUCameraData);

        VkDescriptorBufferInfo sceneBufferInfo {};
        sceneBufferInfo.buffer = _sceneDataBuffer.Buffer;
        sceneBufferInfo.offset = 0;
        sceneBufferInfo.range = sizeof(GPUSceneData);

        VkDescriptorBufferInfo objectBufferInfo {};
        objectBufferInfo.buffer = getCurrentFrame().ObjectBuffer.Buffer;
        objectBufferInfo.offset = 0;
        objectBufferInfo.range = sizeof(GPUObjectData) * MAX_OBJECTS;

        VkWriteDescriptorSet cameraBufferWrite = VulkanInitializers::WriteDescriptorSet(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, getCurrentFrame().GlobalDescriptor, &cameraBufferInfo, 0);
        VkWriteDescriptorSet sceneBufferWrite = VulkanInitializers::WriteDescriptorSet(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, getCurrentFrame().GlobalDescriptor, &sceneBufferInfo, 1);
        VkWriteDescriptorSet objectBufferWrite = VulkanInitializers::WriteDescriptorSet(VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, getCurrentFrame().ObjectDescriptor, &objectBufferInfo, 0);
    
        VkWriteDescriptorSet descriptorWrites[3] { cameraBufferWrite, sceneBufferWrite, objectBufferWrite };

        vkUpdateDescriptorSets(_device, 3, descriptorWrites, 0, nullptr);

        for (int i { 0 }; i < count; ++i)
        {
            RenderObject& object { first[i] };

            if (object.ObjectMaterial != lastMaterial)
            {
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, object.ObjectMaterial->Pipeline);
                lastMaterial = object.ObjectMaterial;

                uint32_t dynamicOffset = padUniformBufferSize(sizeof(GPUSceneData)) * frameIndex;

                vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, object.ObjectMaterial->PipelineLayout, 0, 1, &getCurrentFrame().GlobalDescriptor, 1, &dynamicOffset);
                vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, object.ObjectMaterial->PipelineLayout, 1, 1, &getCurrentFrame().ObjectDescriptor, 0, nullptr);
            
                if (object.ObjectMaterial->TextureSet != VK_NULL_HANDLE)
                {
                    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, object.ObjectMaterial->PipelineLayout, 2, 1, &object.ObjectMaterial->TextureSet, 0, nullptr);
                }
            }

            auto shader = dynamic_cast<VulkanShader*>(object.Mesh.get());

            if (object.Mesh != lastShader)
            {
                shader->Bind(cmd);
                lastShader = object.Mesh;
            }

            vkCmdDrawIndexed(cmd, shader->GetIndexBuffer()->GetCount(), 1, 0, 0, i);
        }
    }

    void VulkanRenderer::renderImGui()
    {
        processEvents();

        ImGui_ImplVulkan_NewFrame();
        ImGui_ImplSDL2_NewFrame(dynamic_cast<SDLWindow*>(ServiceLocator::GetWindow())->GetWindow());
        ImGui::NewFrame();

        ImGui::Begin("Settings");

        ImGui::Text("FPS: %f", _fps);

        float fov = static_cast<float>(Settings::Get<double>("fov").value);
        ImGui::SliderFloat("fov", &fov, 0.f, 180.f);
        Settings::Set<double>("fov", fov);

        ImGui::End();

        ImGui::Render();
        ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), getCurrentFrame().MainCommandBuffer);
    }
} // namespace Template
