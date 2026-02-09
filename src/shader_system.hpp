/**
 * @file shader_system.hpp
 * @brief Shader compilation and reload orchestration.
 * 
 * Purpose: Manages the lifecycle of shader compilation from GLSL to SPIR-V.
 * 
 * Responsibilities:
 * - Invoking glslc to compile shaders.
 * - Managing paths for source and compiled shaders.
 * - Triggering pipeline recreation in the renderer.
 * 
 * Vulkan Object Lifecycle: N/A (Triggers pipeline destruction/recreation).
 * Memory Ownership: N/A.
 */

#pragma once

#include <string>
#include <functional>

class ShaderSystem {
public:
    /**
     * @brief Constructs the shader system.
     * 
     * @param onReload Callback to trigger when shaders are successfully reloaded.
     */
    ShaderSystem(std::function<void()> onReload);

    /**
     * @brief Triggers a full reload of shaders.
     * 
     * What it does: Recompiles all GLSL shaders and calls the reload callback.
     * Why it exists: Core mechanism for hot-reloading.
     */
    void reload();

private:
    /**
     * @brief Compiles a single shader file.
     * 
     * @param sourcePath Path to the .vert or .frag file.
     * @param outputPath Path to the .spv output.
     * @return true if compilation succeeded.
     */
    bool compile(const std::string& sourcePath, const std::string& outputPath);

    std::function<void()> onReload;
};