#pragma once
// Like engine/fledge/Call.h, for the C functions of this library. Only for the .cpp files next to it.
#include "engine/fledge/Call.h"
#include "generated/nemi_editor_fdg.h"
#include <stdexcept>

namespace nemi::fledge::detail {

struct EditorMemory {
    ~EditorMemory() { nemi_editor_fdg_thread_end(); }
};

// `status` is that of a function that can fail.
inline void need(int32_t status) {
    if (status == 0) return;
    const char* why = nemi_editor_fdg_error();
    throw std::runtime_error(why ? why : "Fledge code failed");
}

inline std::string text(const fl_arr_u8& from) {
    return from.len > 0 ? std::string(reinterpret_cast<const char*>(from.ptr), size_t(from.len)) : std::string();
}

} // namespace nemi::fledge::detail
