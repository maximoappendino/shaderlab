/**
 * @file swapchain.hpp
 * @brief Swapchain management for Vulkan.
 * 
 * Purpose: Handles the creation, management, and recreation of the swapchain.
 * 
 * Responsibilities:
 * - Choosing swap surface format, present mode, and extent.
 * - Creating VkSwapchainKHR and its associated VkImage and VkImageView objects.
 * - Handling swapchain recreation during window resize.
 * 
 * Vulkan Object Lifecycle:
 * - VkSwapchainKHR: Recreated on window resize, destroyed on shutdown.
 * - VkImageView: One per swapchain image, recreated with swapchain.
 * 
 * Memory Ownership:
 * - Owns the swapchain handle and image view handles.
 * - Images themselves are owned by the swapchain.
 */

#pragma once

#include "vulkan_context.hpp"
#include <vector>

class SwapChain {
public:
    /**
     * @brief Constructs the swapchain.
     * 
     * @param context Reference to the Vulkan context.
     * @param window GLFW window pointer.
     */
    SwapChain(VulkanContext& context, GLFWwindow* window);

    /**
     * @brief Destroys the swapchain and its resources.
     */
    ~SwapChain();

    // Disable copying.
    SwapChain(const SwapChain&) = delete;
    SwapChain& operator=(const SwapChain&) = delete;

    VkSwapchainKHR swapChain;
    std::vector<VkImage> swapChainImages;
    VkFormat swapChainImageFormat;
    VkExtent2D swapChainExtent;
    std::vector<VkImageView> swapChainImageViews;

private:
    /**
     * @brief Initializes the swapchain.
     * 
     * What it does: Sets up the full swapchain configuration and creates the handles.
     * Why it exists: Encapsulates swapchain creation logic.
     * Vulkan implications: Calls vkCreateSwapchainKHR and vkGetSwapchainImagesKHR.
     * 
     * @param window GLFW window pointer.
     */
    void createSwapChain(GLFWwindow* window);

    /**
     * @brief Creates image views for the swapchain images.
     * 
     * What it does: Creates a VkImageView for each VkImage in the swapchain.
     * Why it exists: Vulkan requires image views to access image data in the pipeline.
     * Vulkan implications: Calls vkCreateImageView.
     */
    void createImageViews();

    /**
     * @brief Selects the best surface format.
     */
    VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availableFormats);

    /**
     * @brief Selects the best present mode.
     */
    VkPresentModeKHR chooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availablePresentModes);

    /**
     * @brief Selects the best swap extent.
     */
    VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, GLFWwindow* window);

    VulkanContext& context;
};