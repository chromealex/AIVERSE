#include "Zstd.h"
#include "Call.h"
#include <algorithm>
#include <span>

namespace nemi::fledge {
using namespace detail;

bool unzstd(const void* data, size_t bytes, void* out, size_t size) {
    // The package leaves room for numbers near the end of what an int holds.
    constexpr size_t most = 2147483000;
    if (!bytes || bytes > most || size > most) return false;
    const ThreadMemory memory;
    // Straight to its place: packs of protected builds go through here, and their content is not to stay in freed memory.
    return nemi_fdg_unzstd(given({static_cast<const char*>(data), bytes}), items(std::span(static_cast<uint8_t*>(out), size))) == int64_t(size);
}

std::string zstd(std::string_view data, int level) {
    if (data.size() > 2000000000) return {};
    const ThreadMemory memory;
    return text(nemi_fdg_zstd(given(data), std::clamp(level, 1, 9)));
}

} // namespace nemi::fledge
