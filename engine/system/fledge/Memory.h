// What C++ needs for a call of the library in this folder (nemi_system_fdg.fdg). Only for .cpp files.
#pragma once
#include "engine/system/fledge/generated/nemi_system_fdg.h"

namespace nemi::native {

// Held during calls. The functions give numbers and free what they made; a thread keeps one small block, which goes with it.
struct Memory {
#ifdef _WIN32 // the end of a thread is too late there (engine/fledge/Call.h)
    Memory() { ++open; }
    ~Memory() {
        if (--open == 0) nemi_system_fdg_thread_end();
    }
    static inline thread_local int open = 0;
#else
    Memory() {
        struct End {
            ~End() { nemi_system_fdg_thread_end(); }
        };
        static thread_local const End end;
        (void)&end;
    }
#endif
    Memory(const Memory&) = delete;
    Memory& operator=(const Memory&) = delete;
};

} // namespace nemi::native
