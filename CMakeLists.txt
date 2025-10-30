cmake_minimum_required(VERSION 3.26)
project(template_cpp_application VERSION 0.0.1 LANGUAGES CXX)

# Set C++ standard to C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set compiler to g++ if not specified
if(NOT CMAKE_CXX_COMPILER_ID)
    set(CMAKE_CXX_COMPILER_ID "GNU")
    set(CMAKE_CXX_COMPILER "g++")
    message(STATUS "Compiler not specified: defaulting to GNU g++.")
endif()

# Set build type to debug if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
    message(STATUS "Build type not specified: defaulting to Debug.")
endif()

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE}/lib/static)

# Set compiler flags for debug build
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(DEBUG)

    if(MSVC)
        # Compiler is Visual Studio
        add_compile_options(/Zi /Od)

    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        # Compiler is gcc/g++
        add_compile_options(-g -O0 -Wall -Wno-unused)

    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        # Compiler is Clang
        add_compile_options(-g -O0 -Weverything)
    endif()
endif()

# Set compiler flags for release build
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_definitions(RELEASE)

    if(MSVC)
        # Compiler is Visual Studio
        add_compile_options(/O2 /DNDEBUG)

    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        # Compiler is gcc/g++
        add_compile_options(-O3 -DNDEBUG -mwindows)

    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        # Compiler is Clang
        add_compile_options(-O3 -DNDEBUG -mwindows)
    endif()
endif()

add_subdirectory(external/engine)

add_executable(${PROJECT_NAME} src/main.cpp)

# Set output directories
set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE})
install(TARGETS ${PROJECT_NAME}
        RUNTIME DESTINATION ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE}/bin
        LIBRARY DESTINATION ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE}/lib
        ARCHIVE DESTINATION ${CMAKE_SOURCE_DIR}/output/${CMAKE_BUILD_TYPE}/lib/static)

target_link_libraries(${PROJECT_NAME} template_cpp_engine)
