cmake_minimum_required(VERSION 3.22)
project(shaderlab VERSION 0.1.0 LANGUAGES CXX)

# File: CMakeLists.txt
# Purpose: Build configuration for ShaderLab.
# Responsibilities:
# - Detecting dependencies (Vulkan, GLFW, Threads).
# - Configuring C++20 features.
# - Setting up automated shader compilation via glslc.
# - Linking required libraries.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Find Dependencies
find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Threads REQUIRED)

# 2. Source Files
set(SOURCES
    src/main.cpp
    src/vulkan_context.cpp
    src/shader_system.cpp
    src/file_watcher.cpp
    src/pipeline.cpp
    src/swapchain.cpp
    src/renderer.cpp
)

# 3. Executable Configuration
add_executable(shaderlab ${SOURCES})

target_include_directories(shaderlab PRIVATE 
    ${Vulkan_INCLUDE_DIRS} 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(shaderlab PRIVATE 
    Vulkan::Vulkan 
    glfw 
    Threads::Threads
)

# 4. Shader Compilation Logic
find_program(GLSLC_EXECUTABLE glslc)
if(NOT GLSLC_EXECUTABLE)
    message(FATAL_ERROR "glslc not found. Please install the Vulkan SDK and ensure it is in your PATH.")
endif()

# Directory for compiled SPIR-V
set(SHADERS_OUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/shaders_compiled")
file(MAKE_DIRECTORY ${SHADERS_OUT_DIR})

# Function to register a shader for compilation
function(compile_shader SHADER_PATH)
    get_filename_component(SHADER_NAME ${SHADER_PATH} NAME)
    set(INPUT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${SHADER_PATH}")
    set(OUTPUT_FILE "${SHADERS_OUT_DIR}/${SHADER_NAME}.spv")

    add_custom_command(
        OUTPUT ${OUTPUT_FILE}
        COMMAND ${GLSLC_EXECUTABLE} ${INPUT_FILE} -o ${OUTPUT_FILE}
        DEPENDS ${INPUT_FILE}
        COMMENT "Compiling shader: ${SHADER_NAME}"
        VERBATIM
    )
    
    # Propagate the output file to the parent scope
    set(SHADER_SPVS ${SHADER_SPVS} ${OUTPUT_FILE} PARENT_SCOPE)
endfunction()

# Register shaders
compile_shader("shaders/triangle.vert")
compile_shader("shaders/triangle.frag")

# Create a target for shaders and make the executable depend on it
add_custom_target(compile_shaders ALL DEPENDS ${SHADER_SPVS})
add_dependencies(shaderlab compile_shaders)

# 5. Build Options
if(MSVC)
    target_compile_options(shaderlab PRIVATE /W4)
else()
    target_compile_options(shaderlab PRIVATE -Wall -Wextra -Wpedantic)
endif()