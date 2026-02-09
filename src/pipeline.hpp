/**
 * @file pipeline.hpp
 * @brief Graphics pipeline management for ShaderLab.
 * 
 * Purpose: Manages the creation and destruction of the Vulkan graphics pipeline 
 * and its layout, including shader module creation.
 * 
 * Responsibilities:
 * - Loading SPIR-V shader files.
 * - Creating VkShaderModule objects.
 * - Configuring the fixed-function pipeline states.
 * - Creating VkPipelineLayout and VkGraphicsPipeline.
 * - Cleaning up pipeline resources.
 * 
 * Vulkan Object Lifecycle:
 * - VkPipeline: Destroyed and recreated during shader hot-reload.
 * - VkPipelineLayout: Destroyed and recreated during shader hot-reload.
 * - VkShaderModule: Temporary objects used during pipeline creation.
 * 
 * Memory Ownership:
 * - Owns the pipeline and pipeline layout handles.
 */

#pragma once

#include "vulkan_context.hpp"
#include <string>

class Pipeline {
public:
    /**
     * @brief Constructs the graphics pipeline.
     * 
     * @param context Reference to the Vulkan context.
     * @param renderPass The render pass this pipeline will be used with.
     * @param extent The swapchain extent for the viewport.
     * @param vertPath Path to the vertex shader SPIR-V.
     * @param fragPath Path to the fragment shader SPIR-V.
     */
    Pipeline(VulkanContext& context, VkRenderPass renderPass, VkExtent2D extent, const std::string& vertPath, const std::string& fragPath);

    /**
     * @brief Destroys the pipeline and its layout.
     */
    ~Pipeline();

    // Disable copying.
    Pipeline(const Pipeline&) = delete;
    Pipeline& operator=(const Pipeline&) = delete;

    VkPipeline graphicsPipeline;
    VkPipelineLayout pipelineLayout;
    VkDescriptorSetLayout descriptorSetLayout;

private:
    /**
     * @brief Creates the descriptor set layout.
     * 
     * What it does: Defines the interface for uniforms (Time, Resolution, etc).
     * Why it exists: Vulkan requires explicit descriptor layouts for shader access.
     * Vulkan implications: Calls vkCreateDescriptorSetLayout.
     */
    void createDescriptorSetLayout();

    /**
     * @brief Creates the graphics pipeline.
     * 
     * What it does: Configures shaders, fixed-function states, and creates the pipeline.
     * Why it exists: Core of the Vulkan rendering state.
     * Vulkan implications: Calls vkCreateGraphicsPipelines.
     * 
     * @param renderPass The render pass.
     * @param extent The viewport extent.
     * @param vertPath Vertex shader path.
     * @param fragPath Fragment shader path.
     */
    void createGraphicsPipeline(VkRenderPass renderPass, VkExtent2D extent, const std::string& vertPath, const std::string& fragPath);

    /**
     * @brief Creates a shader module from raw data.
     * 
     * @param code The SPIR-V byte code.
     * @return VkShaderModule The created module.
     */
    VkShaderModule createShaderModule(const std::vector<char>& code);

    VulkanContext& context;
};