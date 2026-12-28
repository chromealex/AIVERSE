#include "Zstd.h"
#include "Call.h"
#include <algorithm>
#include <cstring>

namespace nemi::fledge {
using namespace detail;

bool unzstd(const void* data, size_t bytes, void* out, size_t size) {
    // The package leaves room for numbers near the end of what an int holds.
    constexpr size_t most = 2147483000;
    if (!bytes || bytes > most || size > most) return false;
    const ThreadMemory memory;
    const auto made = nemi_fdg_unzstd(given({static_cast<const char*>(data), bytes}), int64_t(size));
    if (made.len != int64_t(size)) return false;
    if (size) std::memcpy(out, made.ptr, size);
    // Packs of protected builds go through here: the content does not stay in freed memory.
    if (size) std::memset(made.ptr, 0, size);
    return true;
}

std::string zstd(std::string_view data, int level) {
    if (data.size() > 2000000000) return {};
    const ThreadMemory memory;
    return text(nemi_fdg_zstd(given(data), std::clamp(level, 1, 9)));
}

} // namespace nemi::fledge
