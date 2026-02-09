/**
 * @file renderer.hpp
 * @brief High-level renderer class for ShaderLab.
 * 
 * Purpose: Orchestrates Vulkan context, swapchain, pipeline, and frame rendering.
 * 
 * Responsibilities:
 * - Managing the render loop.
 * - Creating framebuffers and command buffers.
 * - Handling synchronization (semaphores, fences).
 * - Managing uniform buffers (Time, Resolution).
 * - Handling swapchain and pipeline recreation.
 * 
 * Vulkan Object Lifecycle:
 * - VkRenderPass: Recreated with swapchain.
 * - VkFramebuffer: Recreated with swapchain.
 * - VkCommandPool: Created on init, destroyed on shutdown.
 * - VkCommandBuffer: Recorded every frame or when needed.
 * - VkSemaphore, VkFence: Sync objects for frame-to-frame consistency.
 * 
 * Memory Ownership:
 * - Owns all major rendering resources (context, swapchain, pipeline, etc).
 */

#pragma once

#include "vulkan_context.hpp"
#include "swapchain.hpp"
#include "pipeline.hpp"
#include <memory>

/**
 * @brief Structure for the uniform buffer data.
 * Matches std140 layout for GLSL.
 */
struct UniformBufferObject {
    float time;          // offset 0
    uint32_t frameIndex; // offset 4
    float resolution[2]; // offset 8
    float mouse[2];      // offset 16
};

class Renderer {
public:
    /**
     * @brief Constructs the renderer.
     * @param window GLFW window pointer.
     */
    Renderer(GLFWwindow* window);

    /**
     * @brief Destroys the renderer.
     */
    ~Renderer();

    /**
     * @brief Draws a single frame.
     */
    void drawFrame();

    /**
     * @brief Triggers swapchain and pipeline recreation.
     * Called on window resize or when manual recreation is needed.
     */
    void recreateSwapChain();

    /**
     * @brief Recreates only the pipeline (for shader hot-reload).
     */
    void recreatePipeline();

    /**
     * @brief Callback for window resize events.
     */
    void onWindowResize();

    /**
     * @brief Waits for the device to be idle.
     */
    void waitIdle();

private:
    void createRenderPass();
    void createFramebuffers();
    void createCommandPool();
    void createCommandBuffers();
    void createSyncObjects();
    void createUniformBuffers();
    void createDescriptorPool();
    void createDescriptorSets();

    void recordCommandBuffer(VkCommandBuffer commandBuffer, uint32_t imageIndex);
    void updateUniformBuffer(uint32_t currentImage);

    GLFWwindow* window;
    std::unique_ptr<VulkanContext> context;
    std::unique_ptr<SwapChain> swapChain;
    std::unique_ptr<Pipeline> pipeline;

    VkRenderPass renderPass;
    std::vector<VkFramebuffer> swapChainFramebuffers;

    VkCommandPool commandPool;
    std::vector<VkCommandBuffer> commandBuffers;

    std::vector<VkSemaphore> imageAvailableSemaphores;
    std::vector<VkSemaphore> renderFinishedSemaphores;
    std::vector<VkFence> inFlightFences;

    std::vector<VkBuffer> uniformBuffers;
    std::vector<VkDeviceMemory> uniformBuffersMemory;
    std::vector<void*> uniformBuffersMapped;

    VkDescriptorPool descriptorPool;
    std::vector<VkDescriptorSet> descriptorSets;

    uint32_t currentFrame = 0;
    bool framebufferResized = false;
    const int MAX_FRAMES_IN_FLIGHT = 2;

    uint32_t totalFrameCount = 0;
    float startTime;
};