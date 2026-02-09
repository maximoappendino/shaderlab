#version 450

/**
 * @file triangle.vert
 * @brief Fullscreen triangle vertex shader.
 * 
 * Purpose: Generates a fullscreen triangle using only gl_VertexIndex.
 * 
 * Responsibilities:
 * - Emitting vertex positions for a triangle covering [-1, 1] range.
 * - Passing UV coordinates to the fragment shader.
 * 
 * Vulkan Object Lifecycle: Compiled to SPIR-V and loaded into a VkPipeline.
 * Memory Ownership: N/A.
 */

layout(location = 0) out vec2 outUV;

void main() {
    // Generate a triangle that covers the whole screen
    // Vertices: (-1, -1), (3, -1), (-1, 3)
    outUV = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);
    gl_Position = vec4(outUV * 2.0f - 1.0f, 0.0f, 1.0f);
}