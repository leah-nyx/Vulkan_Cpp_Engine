/**
 * @file vulkan_shader.cpp
 * @brief Implements the VulkanShader class for loading and binding shaders.
 *
 * @ingroup vulkan_shader
 *
 * @details This file contains the implementation of the VulkanShader class, which is responsible for loading and binding shaders.
 * It includes the necessary headers from the template_engine/rendering/shader.h file for the Shader class.
 *
 * @example
 * The following example shows how to create a Vulkan shader instance and load a shader from an OBJ file:
 *
 * @code{.cpp}
 * // Create an instance of the Vulkan Shader class
 * std::unique_ptr<VulkanShader> shader = std::make_unique<VulkanShader>();
 *
 * // Load the shader
 * shader->Load("shaders/vert.spv", "shaders/frag.spv");
 *
 * // Load a mesh from an OBJ file
 * shader->LoadFromObj("models/monkey.obj");
 *
 * // Bind the shader
 * shader->Bind();
 * @endcode
 *
 * @note The VulkanShader class is a concrete implementation of the Shader class.
 * It is responsible for loading and binding shaders using Vulkan.
 *
 * @see vulkan_shader.h
 * @see Template::VulkanShader
 */

#include "vulkan_shader.h"
#include "vulkan_utilities.h"
#include "vulkan_initializers.h"
#include "vulkan_pipeline_builder.h"
#include "vulkan_types.h"
#include <template_engine/logging/logger.h>
#include <template_engine/platform/filesystem.h>

#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

namespace Template
{
    /**
     * @brief Constructs a new VulkanShader object.
     * @ingroup vulkan_shader
     *
     * @details This function constructs a new VulkanShader object with the specified renderer.
     *
     * @param renderer The renderer to use.
     */
    VulkanShader::VulkanShader(VulkanRenderer* renderer) : _renderer(std::move(renderer)) {}

    /**
     * @brief Destroys the VulkanShader object.
     * @ingroup vulkan_shader
     *
     * @details This function destroys the VulkanShader object and frees any resources used by it.
     */
    VulkanShader::~VulkanShader()
    {
        SPDLOG_DEBUG("Destroying mesh pipeline");
        vkDestroyPipeline(_renderer->_device, _meshPipeline, nullptr);

        SPDLOG_DEBUG("Destroying mesh pipeline layout");
        vkDestroyPipelineLayout(_renderer->_device, _meshPipelineLayout, nullptr);
    }

    /**
     * @brief Binds the shader.
     * @ingroup vulkan_shader
     *
     * @details This function binds the shader.
     * It binds the mesh pipeline and binds the vertex and index buffers.
     */
    void VulkanShader::Bind()
    {
        vkCmdBindPipeline(_renderer->getCurrentFrame().MainCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, _meshPipeline);
        _vertexBuffer->Bind();
        _indexBuffer->Bind();
    }
    
    /**
     * @brief Binds the shader.
     * @ingroup vulkan_shader
     *
     * @details This function binds the shader.
     * It binds the mesh pipeline and binds the vertex and index buffers.
     *
     * @param cmd The command buffer to bind the shader to.
     */
    void VulkanShader::Bind(VkCommandBuffer cmd)
    {
        vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, _meshPipeline);
        _vertexBuffer->Bind(cmd);
        _indexBuffer->Bind(cmd);
    }

    /**
     * @brief Loads the shader from the specified files.
     * @ingroup vulkan_shader
     *
     * @details This function loads the shader from the specified files.
     * It loads the vertex and fragment shaders from the specified files and creates the mesh pipeline layout.
     * It then creates a mesh pipeline using the VulkanPipelineBuilder class.
     *
     * @param vertexShader The vertex shader file.
     * @param fragmentShader The fragment shader file.
     *
     * @see Template::VulkanPipelineBuilder
     * @sa vulkan_pipeline_builder.h
     * @sa vulkan_renderer.h
     * @sa vulkan_types.h
     */
    void VulkanShader::Load(const std::string&& vertexShader, const std::string&& fragmentShader)
    {
        VkShaderModule vertShader;
        if (VulkanUtilities::LoadShaderModule(vertexShader, _renderer->_device, vertShader))
        {
            SPDLOG_DEBUG("Successfully loaded vertex shader module {}", vertexShader);
        }

        VkShaderModule fragShader;
        if (VulkanUtilities::LoadShaderModule(fragmentShader, _renderer->_device, fragShader))
        {
            SPDLOG_DEBUG("Successfully loaded fragment shader module {}", fragmentShader);
        }

        SPDLOG_DEBUG("Creating mesh pipeline layout");
        VkPipelineLayoutCreateInfo meshPipelineLayoutInfo = VulkanInitializers::PipelineLayoutCreateInfo();

        VkPushConstantRange pushConstantRange {};
        pushConstantRange.offset = 0;
        pushConstantRange.size = sizeof(MeshPushConstants);
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;

        meshPipelineLayoutInfo.pushConstantRangeCount = 1;
        meshPipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

        VkDescriptorSetLayout setLayouts[3] = { _renderer->_globalSetLayout, _renderer->_objectSetLayout, _renderer->_singleTextureSetLayout };

        meshPipelineLayoutInfo.setLayoutCount = 3;
        meshPipelineLayoutInfo.pSetLayouts = setLayouts;

        VK_CHECK(vkCreatePipelineLayout(_renderer->_device, &meshPipelineLayoutInfo, nullptr, &_meshPipelineLayout));

        SPDLOG_DEBUG("Creating pipeline builder");
        VulkanPipelineBuilder pipelineBuilder;
        pipelineBuilder.ShaderStages.push_back(VulkanInitializers::PipelineShaderStageCreateInfo(VK_SHADER_STAGE_VERTEX_BIT, vertShader));
        pipelineBuilder.ShaderStages.push_back(VulkanInitializers::PipelineShaderStageCreateInfo(VK_SHADER_STAGE_FRAGMENT_BIT, fragShader));
        
        auto vertexBindings = GetVertexInputDescription();
        pipelineBuilder.VertexInputInfo = VulkanInitializers::PipelineVertexInputStateCreateInfo();

        pipelineBuilder.VertexInputInfo.vertexBindingDescriptionCount = vertexBindings.Bindings.size();
        pipelineBuilder.VertexInputInfo.pVertexBindingDescriptions = vertexBindings.Bindings.data();
        
        pipelineBuilder.VertexInputInfo.vertexAttributeDescriptionCount = vertexBindings.Attributes.size();
        pipelineBuilder.VertexInputInfo.pVertexAttributeDescriptions = vertexBindings.Attributes.data();

        pipelineBuilder.InputAssembly = VulkanInitializers::PipelineInputAssemblyStateCreateInfo(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);

        // Build viewport
        SPDLOG_DEBUG("Building viewport");
        pipelineBuilder.Viewport = 
        {
                .x = 0.f,
                .y = 0.f,
                .width = static_cast<float>(_renderer->_windowExtent.width),
                .height = static_cast<float>(_renderer->_windowExtent.height),
                .minDepth = 0.f,
                .maxDepth = 1.f
        };

        pipelineBuilder.Scissor =
        {
                .offset = { 0, 0 },
                .extent = _renderer->_windowExtent
        };

        pipelineBuilder.Rasterizer = VulkanInitializers::PipelineRasterizationStateCreateInfo(VK_POLYGON_MODE_FILL);
        pipelineBuilder.Multisampling = VulkanInitializers::PipelineMultisampleStateCreateInfo(_renderer->_msaaSamples);
        pipelineBuilder.ColorBlendAttachment = VulkanInitializers::PipelineColorBlendAttachmentState();
        pipelineBuilder.DepthStencil = VulkanInitializers::PipelineDepthStencilStateCreateInfo(true, true, VK_COMPARE_OP_LESS_OR_EQUAL);
        pipelineBuilder.PipelineLayout = _meshPipelineLayout;

        SPDLOG_DEBUG("Building mesh pipeline");
        _meshPipeline = pipelineBuilder.BuildPipeline(_renderer->_device, _renderer->_renderPass);

        _renderer->createMaterial(_meshPipeline, _meshPipelineLayout, "default");

        SPDLOG_DEBUG("Destroying shader modules");
        vkDestroyShaderModule(_renderer->_device, fragShader, nullptr);
        vkDestroyShaderModule(_renderer->_device, vertShader, nullptr);
    }

    /**
     * @brief Loads a mesh from an OBJ file.
     * @ingroup vulkan_shader
     *
     * @details This function loads a mesh from an OBJ file.
     * It uses the tinyobjloader library to load the OBJ file.
     * It then creates a vertex buffer and an index buffer using the loaded vertices and indices.
     * The color of each vertex is temporarily set to the normal of the vertex.
     *
     * @param fileName The name of the OBJ file.
     *
     * @see tinyobj::LoadObj
     * @sa vulkan_renderer.h
     * @sa vulkan_types.h
     */
    void VulkanShader::LoadFromObj(const std::string&& fileName)
    {
        tinyobj::attrib_t attrib;

        std::vector<tinyobj::shape_t> shapes;
        std::vector<tinyobj::material_t> materials;

        std::string warning;
        std::string error;

        std::string path = (FileSystem::GetModelsPath() / fileName).string();

        tinyobj::LoadObj(&attrib, &shapes, &materials, &warning, &error, path.c_str(), FileSystem::GetModelsPath().string().c_str());

        if (!warning.empty())
        {
            SPDLOG_WARN(warning);
        }

        if (!error.empty())
        {
            SPDLOG_ERROR(error);
        }

        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        // Loop over shapes
        for (const auto& shape : shapes)
        {
            // Loop over faces(polygon)
            size_t indexOffset = 0;
            for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); ++f)
            {
                // Hardcode to triangles
                size_t fv = 3;

                // Loop over vertices in the face.
                for (size_t v = 0; v < fv; ++v)
                {
                    // access to vertex
                    tinyobj::index_t idx = shape.mesh.indices[indexOffset + v];

                    // Vertex position
                    tinyobj::real_t vx = attrib.vertices[3 * idx.vertex_index + 0];
                    tinyobj::real_t vy = attrib.vertices[3 * idx.vertex_index + 1];
                    tinyobj::real_t vz = attrib.vertices[3 * idx.vertex_index + 2];

                    // Vertex color
                    tinyobj::real_t red;
                    tinyobj::real_t green;
                    tinyobj::real_t blue;
                    if (!attrib.colors.empty())
                    {
                        red = attrib.colors[3 * idx.vertex_index + 0];
                        green = attrib.colors[3 * idx.vertex_index + 1];
                        blue = attrib.colors[3 * idx.vertex_index + 2];
                    }
                    else
                    {
                        red = 1.0f;
                        green = 1.0f;
                        blue = 1.0f;
                    }

                    // Vertex normal
                    tinyobj::real_t nx;
                    tinyobj::real_t ny;
                    tinyobj::real_t nz;
                    if (!attrib.normals.empty())
                    {
                        nx = attrib.normals[3 * idx.normal_index + 0];
                        ny = attrib.normals[3 * idx.normal_index + 1];
                        nz = attrib.normals[3 * idx.normal_index + 2];
                    }
                    else
                    {
                        nx = 0.0f;
                        ny = 0.0f;
                        nz = 0.0f;
                    }

                    // Vertex texcoord
                    tinyobj::real_t tx;
                    tinyobj::real_t ty;
                    if (!attrib.texcoords.empty())
                    {
                        tx = attrib.texcoords[2 * idx.texcoord_index + 0];
                        ty = attrib.texcoords[2 * idx.texcoord_index + 1];
                    }
                    else
                    {
                        tx = 0.0f;
                        ty = 0.0f;
                    }

                    Vertex vertex {};
                    vertex.Position = { vx, vy, vz };
                    vertex.Color = { red, green, blue };
                    vertex.Normal = { nx, ny, nz };
                    vertex.Uv = { tx, 1 - ty };

                    auto it = std::find(vertices.begin(), vertices.end(), vertex);
                    if (it != vertices.end())
                    {
                        indices.push_back(static_cast<uint32_t>(std::distance(vertices.begin(), it)));
                    }
                    else
                    {
                        indices.push_back(static_cast<uint32_t>(vertices.size()));
                        vertices.push_back(vertex);
                    }
                }

                indexOffset += fv;
            }
        }

        SPDLOG_DEBUG("Loaded {} vertices and {} indices", vertices.size(), indices.size());
        SPDLOG_DEBUG("Creating vertex and index buffers");

        _vertexBuffer = _renderer->CreateVertexBuffer();
        _vertexBuffer->UploadData(vertices);

        _indexBuffer = _renderer->CreateIndexBuffer();
        _indexBuffer->UploadData(indices);
    }
} // namespace Template
