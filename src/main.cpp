/**
 * @file main.cpp
 * @brief Entry point for ShaderLab.
 * 
 * Purpose: Initializes GLFW, creates the window, and runs the main render loop.
 * 
 * Responsibilities:
 * - Application lifecycle management.
 * - GLFW window and input management.
 * - Coordinating between Renderer, ShaderSystem, and FileWatcher.
 * 
 * Vulkan Object Lifecycle: All objects are initialized here and cleaned up when main returns.
 * Memory Ownership: Owns the Renderer, ShaderSystem, and FileWatcher instances.
 */

#include "renderer.hpp"
#include "shader_system.hpp"
#include "file_watcher.hpp"
#include <iostream>

/**
 * @brief Global callback for framebuffer resizing.
 */
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    auto renderer = reinterpret_cast<Renderer*>(glfwGetWindowUserPointer(window));
    if (renderer) {
        renderer->onWindowResize();
    }
}

int main() {
    // 1. Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "CRITICAL: Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }

    // 2. Configure GLFW for Vulkan
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow* window = glfwCreateWindow(1280, 720, "ShaderLab - Vulkan Playground", nullptr, nullptr);
    if (!window) {
        std::cerr << "CRITICAL: Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    try {
        // 3. Initialize Renderer
        Renderer renderer(window);
        glfwSetWindowUserPointer(window, &renderer);
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

        // 4. Initialize Shader System with reload callback
        ShaderSystem shaderSystem([&]() {
            renderer.recreatePipeline();
        });

        // 5. Initialize File Watcher
        FileWatcher watcher("shaders", [&](const std::string& filename) {
            std::cout << "[Watcher] Change detected: " << filename << std::endl;
            shaderSystem.reload();
        });
        watcher.start();

        std::cout << "\n========================================" << std::endl;
        std::cout << "ShaderLab is active!" << std::endl;
        std::cout << "Watching 'shaders/' for changes." << std::endl;
        std::cout << "Controls:" << std::endl;
        std::cout << "  [ESC] Exit" << std::endl;
        std::cout << "  [R]   Force Recompile & Reload" << std::endl;
        std::cout << "========================================\n" << std::endl;

        // 6. Main Render Loop
        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();

            // Handle manual reload
            if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
                shaderSystem.reload();
            }

            // Handle exit
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(window, true);
            }

            renderer.drawFrame();
        }

        // 7. Cleanup
        renderer.waitIdle();
        watcher.stop();

    } catch (const std::exception& e) {
        std::cerr << "FATAL EXCEPTION: " << e.what() << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    // 8. Termination
    glfwDestroyWindow(window);
    glfwTerminate();

    return EXIT_SUCCESS;
}