// A Java of this computer for tests of the code for Android, found while the test runs.
#pragma once
#include <cstdint>
#include <cstdlib>
#include <dlfcn.h>
#include <filesystem>
#include <string>
#include <vector>

namespace java {

class Machine {
public:
    bool start(const std::string& classes = {}) {
        std::vector<std::filesystem::path> homes;
        if (const char* home = std::getenv("JAVA_HOME")) homes.emplace_back(home);
        std::error_code no;
        for (const auto& e : std::filesystem::directory_iterator("/usr/lib/jvm", no)) homes.push_back(e.path());
        for (const auto& home : homes) {
            void* library = dlopen((home / "lib/server/libjvm.so").c_str(), RTLD_NOW | RTLD_GLOBAL);
            if (!library) continue;
            std::string path = "-Djava.class.path=" + classes;
            struct { char* text; void* more; } option{path.data(), nullptr};
            struct { int version, count; void* options; bool strict; } wish{0x00010008, 1, &option, false};
            const auto make = reinterpret_cast<int (*)(void**, void**, void*)>(dlsym(library, "JNI_CreateJavaVM"));
            if (make && make(&vm_, &env_, &wish) == 0) return true;
        }
        return false;
    }
    void* vm() const { return vm_; }

    // A new object that stays; the numbers are places in the table of functions (jni.h)
    int64_t make(const char* of) const {
        void* cls = call<void*>(6, of);
        void* made = cls ? call<void*>(30, cls, call<void*>(33, cls, "<init>", "()V"), static_cast<const void*>(nullptr)) : nullptr;
        return made ? int64_t(reinterpret_cast<intptr_t>(call<void*>(21, made))) : 0;
    }

private:
    template <class R, class... A> R call(int place, A... a) const { return reinterpret_cast<R (*)(void*, A...)>((*static_cast<void***>(env_))[place])(env_, a...); }
    void *vm_ = nullptr, *env_ = nullptr;
};

} // namespace java
