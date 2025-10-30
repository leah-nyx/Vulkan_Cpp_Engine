/**
 * @file vulkan_renderer.h
 * @brief Declares the Vulkan Renderer class for rendering graphics using Vulkan.
 *
 * @ingroup vulkan_renderer
 *
 * @details This file contains the declaration of the Vulkan Renderer class, which is responsible for rendering graphics using Vulkan.
 * It includes the necessary headers from the template_engine/rendering/renderer.h file for the Renderer class.
 *
 * @example
 * The following example shows how to create a Vulkan renderer instance and render a frame:
 *
 * @code{.cpp}
 * // Create an instance of the Vulkan Renderer class
 * std::unique_ptr<VulkanRenderer> renderer = std::make_unique<VulkanRenderer>();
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
 * It is responsible for rendering graphics using Vulkan.
 *
 * @see Template::VulkanRenderer
 * @see Template::Renderer
 * @sa renderer.h
 */

#pragma once

#include <template_engine/rendering/renderer.h>
#include <vulkan/vulkan.h>
#include <vector>
#include <thread>
#include <deque>
#include <queue>
#include <SDL.h>
#include "vulkan_memory_allocator.h"
#include "vulkan_types.h"

constexpr unsigned int MAX_FRAMES_IN_FLIGHT = 2;    ///< The maximum number of frames to render at once.
constexpr unsigned int MAX_OBJECTS = 100000;        ///< The maximum number of objects in the scene.

namespace Template
{
    /**
     * @brief Renders graphics using Vulkan.
     * @ingroup vulkan_renderer
     *
     * @details The Vulkan Renderer class is responsible for rendering graphics using Vulkan.
     * It provides functions to initialize and shutdown the renderer, as well as render a frame.
     *
     * @note The Vulkan Renderer class is a concrete implementation of the Renderer class.
     * It is responsible for rendering graphics using Vulkan.
     *
     * @see Template::Renderer
     * @sa renderer.h
     */
    class VulkanRenderer : public Renderer
    {
        friend class VulkanShader;
        friend class VulkanVertexBuffer;
        friend class VulkanIndexBuffer;
        friend class VulkanUtilities;
        friend struct VulkanBuffer;

        /*
         * FUNCTIONS
         */
    public:
        void Init(RendererSettings settings) override;
        void Shutdown() override;

        /**
         * @brief Checks whether the renderer is initialized.
         * @ingroup vulkan_renderer
         *
         * @return Whether the renderer is initialized.
         *
         * @note This function is an override of the Renderer::IsInitialized() function.
         *
         * @see Template::Renderer::IsInitialized()
         * @sa renderer.h
         */
        inline bool IsInitialized() const override { return _initialized; }

        std::shared_ptr<Shader> CreateShader() override;
        std::shared_ptr<VertexBuffer> CreateVertexBuffer() override;
        std::shared_ptr<IndexBuffer> CreateIndexBuffer() override;

        void PushInputQueue(const std::any& event) override { _eventQueue.push(std::any_cast<SDL_Event>(event)); }

    private:
        void initCore();
        void createSwapchain();
        void createCommands();
        void createDefaultRenderPass();
        void createFramebuffers();
        void createSyncStructures();
        void createDescriptorSets();
        void loadTextures();
        void loadMeshes();
        void initScene();
        void initImGui();

        void renderFrame();

        FrameData& getCurrentFrame();

        AllocatedBuffer createBuffer(size_t allocSize, VkBufferUsageFlags usage, VmaMemoryUsage memoryUsage);
        size_t padUniformBufferSize(size_t originalSize);

        void immediateSubmit(std::function<void(VkCommandBuffer cmd)>&& function);

        VkSampleCountFlagBits getMaxUsableSampleCount();

        Material* createMaterial(VkPipeline pipeline, VkPipelineLayout pipelineLayout, const std::string& name);
        Material* getMaterial(const std::string& name);
        std::shared_ptr<Shader> getMesh(const std::string& name);

        void updateScene();

        void processEvents();

        void drawObjects(VkCommandBuffer cmd, RenderObject* first, int count);
        void renderImGui();

        /*
         * MEMBERS
         */
        bool _initialized { false };                        ///< Whether the renderer is initialized.

        uint64_t _frameNumber { 0 };                        ///< The current frame number.
        float _fps { 0.0f };                                ///< The current FPS.
        float _frameTime { 0.0f };                          ///< The current frame time.
        float _frameTimeAverage { 0.0f };                   ///< The average frame time.

        RendererSettings _rendererSettings {};              ///< The renderer settings.
        std::deque<std::function<void()>> _mainDeleteQueue; ///< The main delete queue.

        /*
         * CORE VULKAN
         */
        VkInstance _instance;                       ///< Vulkan instance
        VkDebugUtilsMessengerEXT _debug_messenger;  ///< Vulkan debug messenger
        VkPhysicalDevice _physicalDevice;           ///< Physical device
        VkDevice _device;                           ///< Logical device
        VkPhysicalDeviceProperties _gpuProperties;  ///< Physical device properties
        VkSurfaceKHR _surface;                      ///< Surface
        VmaAllocator _allocator;                    ///< Vulkan memory allocator

        /*
         * DESCRIPTOR SETS
         */
        VkDescriptorSetLayout _globalSetLayout;         ///< Global descriptor set layout
        VkDescriptorSetLayout _objectSetLayout;         ///< Object descriptor set layout
        VkDescriptorSetLayout _singleTextureSetLayout;  ///< Single texture descriptor set layout

        VkDescriptorPool _descriptorPool;   ///< Descriptor pool
        VkDescriptorPool _imguiPool;        ///< ImGui descriptor pool

        /*
         * SWAPCHAIN
         */
        VkSwapchainKHR _swapchain;                      ///< Swapchain
        VkFormat _swapchainImageFormat;                 ///< Swapchain image format
        std::vector<VkImage> _swapchainImages;          ///< Swapchain images
        std::vector<VkImageView> _swapchainImageViews;  ///< Swapchain image views
        VkExtent2D _windowExtent;                       ///< Window extent

        /*
         * FRAME STORAGE
         */
        FrameData _frames[MAX_FRAMES_IN_FLIGHT];    ///< Frame data

        /*
         * COMMAND POOLS AND QUEUES
         */
        VkQueue _graphicsQueue;         ///< Graphics queue
        uint32_t _graphicsQueueFamily;  ///< Graphics queue family

        /*
         * RENDER PASSES
         */
        VkRenderPass _renderPass;                       ///< Default render pass
        std::vector<VkFramebuffer> _framebuffers { 3 }; ///< Framebuffers

        /*
         * DEPTH BUFFER
         */
        VkImageView _depthImageView;    ///< Depth image view
        AllocatedImage _depthImage;     ///< Depth image

        VkFormat _depthFormat;  ///< Depth format

        /*
         * SCENE DATA
         */
        GPUSceneData _sceneData;            ///< Scene data
        AllocatedBuffer _sceneDataBuffer;   ///< Scene data buffer

        /*
         * MULTISAMPLING
         */
        VkSampleCountFlagBits _msaaSamples { VK_SAMPLE_COUNT_1_BIT };   ///< MSAA samples

        AllocatedImage _colorImage;     ///< Color image
        VkImageView _colorImageView;    ///< Color image view

        /*
         * RUNTIME OBJECTS
         */
        uint32_t _mipLevels;                    ///< Mipmap levels
        AllocatedImage _defaultTextureImage;    ///< Default texture image

        std::vector<RenderObject> _renderObjects;   ///< List of render objects

        std::unordered_map<std::string, std::shared_ptr<Shader>> _meshes;   ///< Map of meshes by name
        std::unordered_map<std::string, Texture> _textures;                 ///< Map of textures by name
        std::unordered_map<std::string, Material> _materials;               ///< Map of materials by name

        /*
         * UPLOAD CONTEXT
         */
        UploadContext _uploadContext;   ///< Upload context

        /*
         * THREAD
         */
        std::thread _renderThread;  ///< Render thread

        bool _renderThreadRunning { false };    ///< Whether the render thread is running

        void initThread();
        void renderThread();

        /*
         * IMGUI
         */
        std::queue<SDL_Event> _eventQueue;  ///< Event queue
    };
} // namespace Template
