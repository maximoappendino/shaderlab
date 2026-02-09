/**
 * @file utils.hpp
 * @brief Common utilities and error handling for ShaderLab.
 * 
 * Purpose: Provides helper functions and macros for Vulkan result checking,
 * file reading, and debug logging.
 * 
 * Responsibilities:
 * - Resource reading (shader files).
 * - Vulkan error checking and reporting.
 * - Alignment and math helpers.
 * 
 * Vulkan Object Lifecycle: N/A (Header only utilities).
 * Memory Ownership: N/A.
 */

#pragma once

#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <string>

/**
 * @brief Macro for checking Vulkan return codes.
 * 
 * What it does: Checks if a VkResult is VK_SUCCESS.
 * Why it exists: To provide a consistent way to handle Vulkan errors throughout the codebase.
 * Vulkan implications: Directly interacts with VkResult codes.
 */
#define VK_CHECK(result)                                                               \
    if (result != VK_SUCCESS) {                                                        \
        throw std::runtime_error("Vulkan Error: " + std::to_string(result)); \
    }

namespace utils {

    /**
     * @brief Reads a binary file (usually SPIR-V) into a vector of bytes.
     * 
     * What it does: Opens a file in binary mode and reads its entire contents.
     * Why it exists: To load compiled shaders from disk into memory for Vulkan shader module creation.
     * Vulkan implications: Provides the raw data needed for VkShaderModuleCreateInfo.
     * 
     * @param filename Path to the file.
     * @return std::vector<char> The file content.
     */
    inline std::vector<char> readFile(const std::string& filename) {
        std::ifstream file(filename, std::ios::ate | std::ios::binary);

        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + filename);
        }

        size_t fileSize = (size_t)file.tellg();
        std::vector<char> buffer(fileSize);

        file.seekg(0);
        file.read(buffer.data(), fileSize);
        file.close();

        return buffer;
    }

    /**
     * @brief Aligns a value to a specified alignment.
     * 
     * What it does: Rounds up a value to the next multiple of alignment.
     * Why it exists: Used for Vulkan memory alignment requirements (e.g. uniform buffer offsets).
     * Vulkan implications: Ensures memory offsets comply with hardware requirements.
     * 
     * @param value The value to align.
     * @param alignment The alignment requirement.
     * @return size_t The aligned value.
     */
    inline size_t align(size_t value, size_t alignment) {
        return (value + alignment - 1) & ~(alignment - 1);
    }

} // namespace utils