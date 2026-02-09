/**
 * @file vulkan_context.hpp
 * @brief Core Vulkan initialization and management.
 * 
 * Purpose: Initializes the Vulkan instance, physical device, logical device, 
 * and handles the debug messenger and surface creation.
 * 
 * Responsibilities:
 * - Instance and device lifecycle management.
 * - Physical device selection based on suitability.
 * - Queue family management.
 * - Debugging and validation layer setup.
 * 
 * Vulkan Object Lifecycle:
 * - VkInstance: Created on init, destroyed on shutdown.
 * - VkPhysicalDevice: Handle only, not destroyed.
 * - VkDevice: Created on init, destroyed on shutdown.
 * - VkSurfaceKHR: Created on init, destroyed on shutdown.
 * - VkDebugUtilsMessengerEXT: Created if validation layers are enabled, destroyed on shutdown.
 * 
 * Memory Ownership:
 * - This class owns the primary Vulkan handles (Instance, Device, Surface).
 */

#pragma once

#include <vulkan/vulkan.h>
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vector>
#include <optional>
#include <string>

/**
 * @brief Structure to store queue family indices.
 * 
 * What it does: Holds indices for different types of Vulkan queues.
 * Why it exists: Vulkan requires identifying which queues support graphics or presentation.
 * Vulkan implications: Used during device and swapchain creation.
 */
struct QueueFamilyIndices {
    std::optional<uint32_t> graphicsFamily;
    std::optional<uint32_t> presentFamily;

    /**
     * @brief Checks if all required queue families are found.
     * @return true if both graphics and present families are found.
     */
    bool isComplete() {
        return graphicsFamily.has_value() && presentFamily.has_value();
    }
};

/**
 * @brief Structure to store swapchain support details.
 * 
 * What it does: Queries and stores capabilities of the surface/device combination.
 * Why it exists: To determine if a device can support the required swapchain features.
 * Vulkan implications: Queries surface capabilities, formats, and present modes.
 */
struct SwapChainSupportDetails {
    VkSurfaceCapabilitiesKHR capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> presentModes;
};

class VulkanContext {
public:
    /**
     * @brief Constructs the Vulkan context.
     * 
     * What it does: Triggers the full Vulkan initialization sequence.
     * Why it exists: Entry point for Vulkan setup.
     * Vulkan implications: Initializes Vulkan runtime for the application.
     * 
     * @param window The GLFW window handle.
     */
    VulkanContext(GLFWwindow* window);

    /**
     * @brief Destroys the Vulkan context.
     * 
     * What it does: Safely destroys all owned Vulkan handles in reverse order.
     * Why it exists: To ensure clean resource cleanup and prevent leaks.
     * Vulkan implications: Calls vkDestroyDevice, vkDestroyInstance, etc.
     */
    ~VulkanContext();

    // Disable copying to prevent double-free of Vulkan handles.
    VulkanContext(const VulkanContext&) = delete;
    VulkanContext& operator=(const VulkanContext&) = delete;

    VkInstance instance;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    VkDevice device;
    VkQueue graphicsQueue;
    VkQueue presentQueue;
    VkSurfaceKHR surface;
    VkDebugUtilsMessengerEXT debugMessenger;

    /**
     * @brief Finds queue families for a specific physical device.
     * 
     * What it does: Queries a physical device for its available queue families.
     * Why it exists: Necessary for logical device creation.
     * Vulkan implications: Calls vkGetPhysicalDeviceQueueFamilyProperties.
     * 
     * @param device The physical device to query.
     * @return QueueFamilyIndices The found indices.
     */
    QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);

    /**
     * @brief Queries swapchain support for a physical device.
     * 
     * What it does: Retrieves surface capabilities, formats, and present modes.
     * Why it exists: Required to verify device suitability and configure the swapchain.
     * Vulkan implications: Calls vkGetPhysicalDeviceSurfaceCapabilitiesKHR, etc.
     * 
     * @param device The physical device to query.
     * @return SwapChainSupportDetails The support details.
     */
    SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device);

private:
    /**
     * @brief Creates the Vulkan instance.
     * 
     * What it does: Sets up application info, extensions, and layers.
     * Why it exists: The first step in any Vulkan application.
     * Vulkan implications: Calls vkCreateInstance.
     */
    void createInstance();

    /**
     * @brief Initializes the debug messenger.
     * 
     * What it does: Hooks into Vulkan's validation layers for error reporting.
     * Why it exists: Essential for development to catch API misuse.
     * Vulkan implications: Uses vkCreateDebugUtilsMessengerEXT.
     */
    void setupDebugMessenger();

    /**
     * @brief Creates the window surface.
     * 
     * What it does: Interfaces with GLFW to create a platform-specific surface.
     * Why it exists: Vulkan needs a surface to present images to.
     * Vulkan implications: Calls glfwCreateWindowSurface.
     * 
     * @param window GLFW window pointer.
     */
    void createSurface(GLFWwindow* window);

    /**
     * @brief Selects the best available physical device (GPU).
     * 
     * What it does: Enumerates GPUs and selects one based on requirements.
     * Why it exists: To find hardware capable of running the shader playground.
     * Vulkan implications: Calls vkEnumeratePhysicalDevices.
     */
    void pickPhysicalDevice();

    /**
     * @brief Creates the logical device and queues.
     * 
     * What it does: Initializes the interface to the physical device.
     * Why it exists: Logical device is what we use for most Vulkan commands.
     * Vulkan implications: Calls vkCreateDevice.
     */
    void createLogicalDevice();

    /**
     * @brief Checks if a physical device meets requirements.
     * 
     * @param device The device to check.
     * @return true if suitable.
     */
    bool isDeviceSuitable(VkPhysicalDevice device);

    /**
     * @brief Checks if required device extensions are supported.
     * 
     * @param device The device to check.
     * @return true if all required extensions are available.
     */
    bool checkDeviceExtensionSupport(VkPhysicalDevice device);

    /**
     * @brief Gets the list of required instance extensions.
     */
    std::vector<const char*> getRequiredExtensions();

    /**
     * @brief Verifies validation layer support.
     */
    bool checkValidationLayerSupport();

    /**
     * @brief Populates the debug messenger create info.
     */
    void populateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo);

    // Validation layers to enable in debug builds.
    const std::vector<const char*> validationLayers = {
        "VK_LAYER_KHRONOS_validation"
    };

    // Required device extensions (Swapchain).
    const std::vector<const char*> deviceExtensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };

#ifdef NDEBUG
    const bool enableValidationLayers = false;
#else
    const bool enableValidationLayers = true;
#endif
};