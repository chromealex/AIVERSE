// What C++ needs for a call of the library in this folder (nemi_system_fdg.fdg). Only for .cpp files.
#pragma once
#include "engine/fledge/ThreadEnd.h"
#include "engine/system/fledge/generated/nemi_system_fdg.h"

namespace nemi::native {

// Held during calls. The functions give numbers and free what they made; a thread keeps one small block, which goes with it.
struct Memory {
    struct End {
        static void run() { nemi_system_fdg_thread_end(); }
        ~End() { run(); }
    };
#ifdef _WIN32
    Memory() { fledge::detail::atThreadEnd<End>(); }
#else
    Memory() {
        static thread_local const End end;
        (void)&end;
    }
#endif
    Memory(const Memory&) = delete;
    Memory& operator=(const Memory&) = delete;
};

} // namespace nemi::native
