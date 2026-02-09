# ShaderLab - Vulkan Shader Playground

A minimal, production-grade Vulkan shader playground implemented in pure C++ and Vulkan 1.3.

## Features

- **Pure Vulkan 1.3**: No helper libraries or abstraction layers.
- **Real-time Hot-Reload**: Fragment and vertex shaders are recompiled and the pipeline is recreated on file save.
- **Native File Watching**: Uses Linux `inotify` for instant change detection.
- **Validation Layers**: Full debug messenger and validation support enabled in debug builds.
- **Dynamic Uniforms**: Time, Resolution, Mouse, and Frame Index passed to shaders.

## Dependencies

- **Vulkan SDK** (1.3+)
- **GLFW**
- **glslc** (part of Vulkan SDK)
- **CMake** (3.22+)
- **C++20 Compiler** (GCC or Clang)

## Build Instructions

1. **Clone the repository** (if applicable).
2. **Create a build directory**:
   ```bash
   mkdir build && cd build
   ```
3. **Configure with CMake**:
   ```bash
   cmake ..
   ```
4. **Compile**:
   ```bash
   make -j$(nproc)
   ```
5. **Run**:
   ```bash
   ./shaderlab
   ```

## Controls

- **[ESC]**: Exit the application.
- **[R]**: Force a manual shader recompile and pipeline recreation.
- **[Mouse]**: Position passed to `ubo.mouse`.

## Project Structure

- `src/`: Core C++ source code.
- `shaders/`: GLSL source files.
- `shaders_compiled/`: SPIR-V binaries (auto-generated).
- `scripts/`: Helper scripts for manual compilation.

## Shader Hot-Reload Usage

Simply edit `shaders/triangle.frag` or `shaders/triangle.vert` in your favorite editor and save. The application will detect the change, invoke `glslc`, and if successful, recreate the Vulkan pipeline while the application is running.

## Debugging

- Check the console output for Vulkan validation layer messages.
- Shader compilation errors will be printed to the console if a hot-reload fails.
- The application uses `VK_EXT_debug_utils` for detailed error reporting.
