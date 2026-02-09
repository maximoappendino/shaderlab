/**
 * @file file_watcher.cpp
 * @brief Implementation of FileWatcher using inotify.
 */

#include "file_watcher.hpp"
#include <sys/inotify.h>
#include <unistd.h>
#include <iostream>
#include <vector>

FileWatcher::FileWatcher(const std::string& directory, std::function<void(const std::string&)> callback) 
    : directory(directory), callback(callback), inotifyFd(-1), watchFd(-1) {
    
    inotifyFd = inotify_init1(IN_NONBLOCK);
    if (inotifyFd < 0) {
        throw std::runtime_error("Failed to initialize inotify");
    }

    watchFd = inotify_add_watch(inotifyFd, directory.c_str(), IN_MODIFY | IN_CLOSE_WRITE);
    if (watchFd < 0) {
        close(inotifyFd);
        throw std::runtime_error("Failed to add inotify watch for directory: " + directory);
    }
}

FileWatcher::~FileWatcher() {
    stop();
    if (watchFd >= 0) inotify_rm_watch(inotifyFd, watchFd);
    if (inotifyFd >= 0) close(inotifyFd);
}

void FileWatcher::start() {
    running = true;
    watchThread = std::thread(&FileWatcher::watchLoop, this);
}

void FileWatcher::stop() {
    running = false;
    if (watchThread.joinable()) {
        watchThread.join();
    }
}

void FileWatcher::watchLoop() {
    const size_t bufLen = 1024 * (sizeof(struct inotify_event) + 16);
    char buffer[bufLen];

    while (running) {
        int length = read(inotifyFd, buffer, bufLen);
        if (length < 0) {
            // No events yet (non-blocking)
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        int i = 0;
        while (i < length) {
            struct inotify_event* event = (struct inotify_event*) &buffer[i];
            if (event->len) {
                if (event->mask & (IN_MODIFY | IN_CLOSE_WRITE)) {
                    std::string filename(event->name);
                    // Filter for specific extensions to avoid noise
                    if (filename.find(".vert") != std::string::npos || filename.find(".frag") != std::string::npos) {
                        callback(filename);
                    }
                }
            }
            i += sizeof(struct inotify_event) + event->len;
        }
    }
}