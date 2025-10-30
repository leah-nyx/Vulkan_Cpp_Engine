/**
 * @file types.h
 * @brief Defines various types used in the Template Engine game.
 *
 * @ingroup renderer_types
 *
 * @details This file contains the declaration of various types used in the Template Engine game, including the Vertex struct, MeshPushConstants struct, GPUCameraData struct, GPUSceneData struct, and GPUObjectData struct.
 * It includes the necessary headers from the glm library for vector and matrix functionality.
 *
 * @example
 * The following example shows how to use the types defined in this file:
 *
 * @code{.cpp}
 * // Define a vertex with position, color, UV, and normal attributes
 * Vertex vertex;
 * vertex.Position = glm::vec3(0.0f, 0.0f, 0.0f);
 * vertex.Color = glm::vec3(1.0f, 1.0f, 1.0f);
 * vertex.Uv = glm::vec2(0.0f, 0.0f);
 * vertex.Normal = glm::vec3(0.0f, 0.0f, 1.0f);
 *
 * // Compare two vertices for equality
 * Vertex otherVertex;
 * bool isEqual = (vertex == otherVertex);
 *
 * // Define mesh push constants with data and render matrix
 * MeshPushConstants pushConstants;
 * pushConstants.Data = glm::vec4(1.0f, 2.0f, 3.0f, 4.0f);
 * pushConstants.RenderMatrix = glm::mat4(1.0f);
 *
 * // Define GPU camera data with view, projection, and view-projection matrices
 * GPUCameraData cameraData;
 * cameraData.View = glm::mat4(1.0f);
 * cameraData.Proj = glm::mat4(1.0f);
 * cameraData.ViewProj = glm::mat4(1.0f);
 *
 * // Define GPU scene data with fog color, distances, ambient color, sun direction, and sun color
 * GPUSceneData sceneData;
 * sceneData.FogColor = glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
 * sceneData.FogDistances = glm::vec4(0.0f, 100.0f, 0.0f, 0.0f);
 * sceneData.AmbientColor = glm::vec4(0.2f, 0.2f, 0.2f, 1.0f);
 * sceneData.SunDirection = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
 * sceneData.SunColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
 *
 * // Define GPU object data with model matrix
 * GPUObjectData objectData;
 * objectData.ModelMatrix = glm::mat4(1.0f);
 * @endcode
 *
 * @note The types defined in this file are used in the Template Engine game for rendering functionality.
 * You should only use these types within the Template::VulkanRenderer class.
 *
 * @see Template::Vertex
 * @see Template::MeshPushConstants
 * @see Template::GPUCameraData
 * @see Template::GPUSceneData
 * @see Template::GPUObjectData
 * @sa vulkan_renderer.h
 * @sa Template::VulkanRenderer
 */

#pragma once

#include <glm/glm.hpp>

namespace Template
{
    /**
     * @brief Defines the attributes of a vertex.
     * @ingroup renderer_types
     *
     * @details The Vertex struct defines the attributes of a vertex in the Template Engine game, including position, color, UV, and normal.
     * It provides an equality operator for comparing two vertices.
     *
     * @note The Vertex struct is used when loading meshes in the Template Engine game.
     * This should only be used when creating meshes without loading from a file.
     *
     * @see Template::VulkanShader::LoadFromObj()
     * @sa vulkan_shader.h
     * @sa Template::VulkanShader
     */
    struct Vertex
    {
        glm::vec3 Position; ///< The position of the vertex.
        glm::vec3 Color;    ///< The color of the vertex.
        glm::vec2 Uv;       ///< The UV coordinates of the vertex.
        glm::vec3 Normal;   ///< The normal vector of the vertex.

        /**
         * @brief Checks if two vertices are equal.
         * @ingroup renderer_types
         *
         * @param other The other vertex to compare.
         * @return True if the vertices are equal, false otherwise.
         */
        bool operator==(const Vertex& other) const
        {
            return Position == other.Position && Color == other.Color && Uv == other.Uv && Normal == other.Normal;
        }
    };

    /**
     * @brief Defines the push constants for a mesh.
     * @ingroup renderer_types
     *
     * @details The MeshPushConstants struct defines the push constants for a mesh in the Template Engine game, including data and render matrix.
     *
     * @note The MeshPushConstants struct is not currently used due to storage buffers being more efficient.
     *
     * @sa Template::GPUObjectData
     * @sa Template::VulkanRenderer
     */
    struct MeshPushConstants
    {
        glm::vec4 Data;         ///< The data for the mesh.
        glm::mat4 RenderMatrix; ///< The render matrix for the mesh.
    };

    /**
     * @brief Defines the GPU camera data.
     * @ingroup renderer_types
     *
     * @details The GPUCameraData struct defines the GPU camera data in the Template Engine game, including view, projection, and view-projection matrices.
     *
     * @note The GPUCameraData struct is used when rendering the scene in the Template Engine game.
     * It uses uniform buffers to upload data to the GPU.
     *
     * @sa Template::VulkanRenderer
     */
    struct GPUCameraData
    {
        glm::mat4 View;     ///< The view matrix for the camera.
        glm::mat4 Proj;     ///< The projection matrix for the camera.
        glm::mat4 ViewProj; ///< The view-projection matrix for the camera.
    };

    /**
     * @brief Defines the GPU scene data.
     * @ingroup renderer_types
     *
     * @details The GPUSceneData struct defines the GPU scene data in the Template Engine game, including fog color, distances, ambient color, sun direction, and sun color.
     *
     * @note The GPUSceneData struct is used when rendering the scene in the Template Engine game.
     * It uses dynamic uniform buffers to upload data to the GPU.
     *
     * @sa Template::VulkanRenderer
     */
    struct GPUSceneData
    {
        glm::vec4 FogColor;     ///< The fog color for the scene.
        glm::vec4 FogDistances; ///< The fog distances for the scene.
        glm::vec4 AmbientColor; ///< The ambient color for the scene.
        glm::vec4 SunDirection; ///< The sun direction for the scene.
        glm::vec4 SunColor;     ///< The sun color for the scene.
    };

    /**
     * @brief Defines the GPU object data.
     * @ingroup renderer_types
     *
     * @details The GPUObjectData struct defines the GPU object data in the Template Engine game, including the model matrix.
     *
     * @note The GPUObjectData struct is used when rendering the scene in the Template Engine game.
     * It uses storage buffers to upload data to the GPU.
     *
     * @sa Template::VulkanRenderer
     */
    struct GPUObjectData
    {
        glm::mat4 ModelMatrix; ///< The model matrix for the object.
    };
} // namespace Template