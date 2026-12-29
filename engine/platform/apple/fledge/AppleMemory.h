// What C++ needs for a call of the library in this folder (nemi_apple_fdg.fdg) from a thread that may end. Only for .cpp files.
#pragma once
#include "engine/platform/apple/fledge/generated/nemi_apple_fdg.h"

namespace nemi::platform::apple {

struct Memory {
    Memory() {
        struct End { ~End() { nemi_apple_fdg_thread_end(); } };
        static thread_local const End end;
        (void)&end;
    }
    Memory(const Memory&) = delete;
    Memory& operator=(const Memory&) = delete;
};

} // namespace nemi::platform::apple
