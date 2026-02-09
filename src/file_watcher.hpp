/**
 * @file file_watcher.hpp
 * @brief Linux native file watcher using inotify.
 * 
 * Purpose: Monitors the shader directory for file changes and triggers callbacks.
 * 
 * Responsibilities:
 * - Setting up inotify watches.
 * - Running a background thread to poll for events.
 * - Calling a user-provided callback when a file is modified.
 * 
 * Vulkan Object Lifecycle: N/A.
 * Memory Ownership:
 * - Owns the background thread and inotify file descriptors.
 */

#pragma once

#include <string>
#include <functional>
#include <thread>
#include <atomic>
#include <map>

class FileWatcher {
public:
    /**
     * @brief Constructs the file watcher.
     * 
     * @param directory Path to the directory to watch.
     * @param callback Function to call when a file change is detected.
     */
    FileWatcher(const std::string& directory, std::function<void(const std::string&)> callback);

    /**
     * @brief Destroys the watcher and stops the thread.
     */
    ~FileWatcher();

    /**
     * @brief Starts the monitoring thread.
     */
    void start();

    /**
     * @brief Stops the monitoring thread.
     */
    void stop();

private:
    /**
     * @brief The main loop for the monitoring thread.
     */
    void watchLoop();

    std::string directory;
    std::function<void(const std::string&)> callback;
    std::thread watchThread;
    std::atomic<bool> running{false};

    int inotifyFd;
    int watchFd;
};