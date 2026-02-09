#!/bin/bash

# File: compile_shaders.sh
# Purpose: Manual shader compilation script.

mkdir -p shaders_compiled

echo "Compiling vertex shader..."
glslc shaders/triangle.vert -o shaders_compiled/triangle.vert.spv

echo "Compiling fragment shader..."
glslc shaders/triangle.frag -o shaders_compiled/triangle.frag.spv

echo "Done."