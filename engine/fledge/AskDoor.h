#pragma once
// How a module of Fledge asks the C++ object that owns it: a door as in gpu.c, called with `gpu.ask` or `gpu.data_at`. A function value would do
// the same, but Fledge does not know what one keeps, and so frees nothing that is made around its call (docs/fledge/view.md, "Memory").
#include <cstdint>

namespace nemi::fledge {

struct AskDoor {
    struct More {   // NemiGpuMore of gpu.c
        const int64_t* row;
        const void* data;
        int64_t bytes;
        const char* text[6];
        void* to() const { return const_cast<void*>(data); }
    };
    int64_t (*call)(AskDoor*, int32_t what, int64_t a, int64_t b, const More*);   // no `more` without data
    int64_t* list;
    void* self;
};

} // namespace nemi::fledge
