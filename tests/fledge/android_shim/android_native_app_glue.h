// The parts of Android's glue that a game uses, for its test on a computer (played_android.cpp).
#pragma once
#include <android/input.h>
#include <cstdint>
#include <jni.h>

struct AAssetManager;
struct ANativeWindow;
struct ANativeActivity {
    JavaVM* vm;
    void* clazz;
    const char* internalDataPath;
    AAssetManager* assetManager;
};
struct android_app;
struct android_poll_source {
    void (*process)(android_app*, android_poll_source*);
};
struct android_app {
    void (*onAppCmd)(android_app*, int32_t);
    int32_t (*onInputEvent)(android_app*, AInputEvent*);
    ANativeActivity* activity;
    AInputQueue* inputQueue;
    ANativeWindow* window;
    int destroyRequested;
};
enum { APP_CMD_INIT_WINDOW = 1, APP_CMD_TERM_WINDOW = 2, APP_CMD_GAINED_FOCUS = 6, APP_CMD_LOST_FOCUS = 7, APP_CMD_DESTROY = 15 };
extern "C" int ALooper_pollOnce(int wait, int* file, int* events, void** data);
