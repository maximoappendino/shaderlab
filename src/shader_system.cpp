/**
 * @file shader_system.cpp
 * @brief Implementation of ShaderSystem.
 */

#include "shader_system.hpp"
#include <iostream>
#include <cstdlib>

ShaderSystem::ShaderSystem(std::function<void()> onReload) : onReload(onReload) {}

void ShaderSystem::reload() {
    std::cout << "--- Starting Shader Reload ---" << std::endl;

    bool vSuccess = compile("shaders/triangle.vert", "shaders_compiled/triangle.vert.spv");
    bool fSuccess = compile("shaders/triangle.frag", "shaders_compiled/triangle.frag.spv");

    if (vSuccess && fSuccess) {
        std::cout << "Shader compilation successful. Recreating pipeline..." << std::endl;
        onReload();
    } else {
        std::cerr << "Shader compilation failed. Keeping old pipeline." << std::endl;
    }
}

bool ShaderSystem::compile(const std::string& sourcePath, const std::string& outputPath) {
    std::string command = "glslc " + sourcePath + " -o " + outputPath;
    std::cout << "Compiling: " << command << std::endl;
    
    int result = std::system(command.c_str());
    return result == 0;
}