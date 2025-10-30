cmake_minimum_required(VERSION 3.25)
project(template_cpp_engine VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

# Library find functions
find_package(Vulkan REQUIRED)

# add external libraries
add_subdirectory(external/glm)
add_subdirectory(external/vk-bootstrap)
add_subdirectory(external/spdlog)
add_subdirectory(external/SDL)
add_subdirectory(external/rapidjson)
add_subdirectory(external/concurrentqueue)
add_subdirectory(external/vma)
add_subdirectory(external/tinyobjloader)

set_target_properties(VulkanMemoryAllocator PROPERTIES INTERFACE_SYSTEM_INCLUDE_DIRECTORIES
        $<TARGET_PROPERTY:VulkanMemoryAllocator,INTERFACE_INCLUDE_DIRECTORIES>)

add_library(${PROJECT_NAME} 
        # Core
        src/core/game.cpp

        # Rendering
        src/rendering/vulkan/vulkan_renderer.cpp
        src/rendering/vulkan/vulkan_initializers.cpp
        src/rendering/vulkan/vulkan_utilities.cpp
        src/rendering/vulkan/vulkan_pipeline_builder.cpp
        src/rendering/vulkan/vulkan_shader.cpp
        src/rendering/vulkan/vulkan_buffer.cpp
        src/rendering/vulkan/vulkan_memory_allocator.cpp

        # Input
        src/input/sdl/sdl_input.cpp
        src/input/sdl/sdl_keybind.cpp
        src/input/sdl/sdl_controller.cpp
        src/input/sdl/sdl_input_utilities.cpp

        # Platform
        src/platform/sdl_window.cpp

        # Logging
        src/logging/logger.cpp

        # Settings
        src/settings.cpp

        # ImGui
        external/imgui/imgui.cpp

        external/imgui/imgui_draw.cpp
        external/imgui/imgui_widgets.cpp
        external/imgui/imgui_demo.cpp
        external/imgui/imgui_tables.cpp

        external/imgui/backends/imgui_impl_sdl2.cpp
        external/imgui/backends/imgui_impl_vulkan.cpp
)

target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<INSTALL_INTERFACE:include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        glm
        spdlog
        ${SDL2_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/external/glm
        ${CMAKE_CURRENT_SOURCE_DIR}/external/spdlog/include
        ${CMAKE_CURRENT_SOURCE_DIR}/external/rapidjson/include
        ${Vulkan_INCLUDE_DIRS}
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/external/stb
        ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui
        ${CMAKE_CURRENT_SOURCE_DIR}/external/SDL/include
        ${CMAKE_CURRENT_SOURCE_DIR}/external/tinyobjloader
        ${CMAKE_CURRENT_SOURCE_DIR}/external/concurrentqueue
        SDL2main
        SDL2-static
        rapidjson
        vk-bootstrap
        VulkanMemoryAllocator
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        glm
        SDL2main
        SDL2-static
        ${SDL2_LIBRARIES}
        PRIVATE
        ${Vulkan_LIBRARIES}
        vk-bootstrap
        tinyobjloader
        concurrentqueue
        GPUOpen::VulkanMemoryAllocator
)


# SHADER COMPILATION

file(GLOB_RECURSE GLSL_SOURCE_FILES
    "shaders/*.frag"
    "shaders/*.vert"
    "shaders/*.comp"
)

get_target_property(OUTPUT_DIRECTORY ${PROJECT_NAME} RUNTIME_OUTPUT_DIRECTORY)

foreach(GLSL ${GLSL_SOURCE_FILES})
    get_filename_component(FILE_NAME ${GLSL} NAME)
    set(SPIRV "${OUTPUT_DIRECTORY}/../gamedata/shaders/${FILE_NAME}.spv")
    add_custom_command(TARGET ${PROJECT_NAME} PRE_BUILD
        COMMAND glslc ${GLSL} -o ${SPIRV}
        DEPENDS ${GLSL}
        RESULT_VARIABLE RETURN_CODE
        COMMENT "Compiling shader: ${GLSL}"
    )
    if (NOT ${RETURN_CODE} EQUAL 0)
        message(WARNING "glslc failed with return code: ${RETURN_CODE}")
    endif()
    list(APPEND SPIRV_BINARY_FILES ${SPIRV})
endforeach()
