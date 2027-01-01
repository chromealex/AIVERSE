#pragma once
// Like engine/fledge/Call.h, for the C functions of this library. Only for the .cpp files next to it.
#include "engine/fledge/Call.h"
#include <stdexcept>

// In a namespace of its own: other libraries can have a struct with the same name.
namespace nemi_build_c {
#include "generated/nemi_build_fdg.h"
}
using namespace nemi_build_c;

namespace nemi::fledge::detail {

struct BuildMemory {
    ~BuildMemory() { nemi_build_fdg_thread_end(); }
};

// `status` is that of a function that can fail.
inline void needBuild(int32_t status) {
    if (status == 0) return;
    const char* why = nemi_build_fdg_error();
    throw std::runtime_error(why ? why : "Fledge code failed");
}

} // namespace nemi::fledge::detail
