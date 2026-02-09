#!/bin/bash

# File: watch_shaders.sh
# Purpose: External file watcher if the C++ one is not used.
# Requirements: inotify-tools

DIRECTORY="shaders"

echo "Watching $DIRECTORY for changes..."

inotifywait -m -e modify "$DIRECTORY" | while read path action file; do
    if [[ "$file" == *.vert ]] || [[ "$file" == *.frag ]]; then
        echo "Change detected in $file, recompiling..."
        ./scripts/compile_shaders.sh
    fi
done