// A phone for the test of the window of Android: its screen, OpenGL ES, the files of an APK, events and the log. It writes down each call.
#pragma once
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

struct PlayedPhone {
    int width = 2400, height = 1080;   // of the screen
    int bufferWidth = 0, bufferHeight = 0;
    int density = 420;
    std::string gpu = "Adreno (TM) 730", extensions = "EGL_KHR_image EGL_KHR_surfaceless_context EGL_KHR_fence_sync";
    std::string arguments;   // what a developer set over adb
    int noConfig = 0;    // so many times eglChooseConfig finds nothing
    int noCurrent = 0;   // eglMakeCurrent with a surface fails
    struct File {
        std::string path, bytes;
        const char* mapped = nullptr;   // the bytes when the APK has it unpacked
        bool readable = true;           // whether it can be a buffer
    };
    std::vector<File> files;
    struct Event { int kind, code; bool early; };   // `early`: the system takes it before the game
    std::vector<Event> events;   // the queue; the watchdog of the engine reads it from a thread of its own
    size_t next = 0;
    std::mutex lock;
    std::string text;
    std::vector<std::string> logged;
    void line(const std::string& s) {
        const std::lock_guard<std::mutex> only(lock);
        text += s + "\n";
    }
};
__attribute__((visibility("default"))) PlayedPhone& phone();
