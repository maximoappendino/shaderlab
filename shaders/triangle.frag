#version 450

/**
 * @file triangle.frag
 * @brief Playground fragment shader.
 * 
 * Purpose: Provides a visual playground for shader experimentation.
 * 
 * Responsibilities:
 * - Rendering animated colors based on time and UVs.
 * - Utilizing uniforms for dynamic behavior.
 * 
 * Vulkan Object Lifecycle: Compiled to SPIR-V and loaded into a VkPipeline.
 * Recreated during hot-reload.
 * 
 * Memory Ownership: N/A.
 */

layout(location = 0) in vec2 inUV;
layout(location = 0) out vec4 outColor;

layout(binding = 0) uniform UBO {
    float time;
    uint frameIndex;
    vec2 resolution;
    vec2 mouse;
} ubo;

void main() {
    // 1. Basic UV based gradient
    vec2 uv = inUV;
    
    // 2. Animated sine wave pattern
    float wave = sin(uv.x * 10.0 + ubo.time * 2.0) * 0.1;
    float line = smoothstep(0.01, 0.0, abs(uv.y - 0.5 + wave));
    
    // 3. Dynamic color based on time and mouse
    vec3 color1 = vec3(0.1, 0.5, 0.8); // Blueish
    vec3 color2 = vec3(0.8, 0.2, 0.3); // Reddish
    
    vec3 baseColor = mix(color1, color2, 0.5 + 0.5 * sin(ubo.time));
    
    // 4. Interaction (Mouse influence)
    float dist = distance(uv * ubo.resolution, ubo.mouse);
    float glow = exp(-dist * 0.01);
    
    // 5. Final composite
    vec3 finalColor = baseColor * uv.y;
    finalColor += vec3(1.0, 0.8, 0.3) * line;
    finalColor += vec3(0.5, 1.0, 0.5) * glow;
    
    // 6. Output with alpha
    outColor = vec4(finalColor, 1.0);
}