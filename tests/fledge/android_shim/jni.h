// The few names of jni.h that engine/platform/android/PlatformAndroid.cpp says, for its test on a computer.
#pragma once
#include <cstdint>
#define JNIEXPORT
#define JNICALL
#define JNI_FALSE 0
struct JNIEnv;
struct JavaVM;
using jclass = void*;
using jstring = void*;
using jint = int32_t;
using jlong = int64_t;
using jboolean = uint8_t;
