// The memory of nemi_gfx_fdg on one thread: calls leave some, and it goes when the last user of the thread does, a device for example.
#pragma once
#include "generated/nemi_gfx_fdg.h"

namespace nemi::gfx {

struct CallerMemory {
    CallerMemory() { ++users; }
    ~CallerMemory() {
        if (--users == 0) nemi_gfx_fdg_thread_end();
    }
    CallerMemory(const CallerMemory&) = delete;
    CallerMemory& operator=(const CallerMemory&) = delete;

    static inline thread_local int users = 0;
};

} // namespace nemi::gfx
