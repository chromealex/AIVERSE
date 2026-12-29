#pragma once
// Rows for one call on the stack of the caller; a row that does not fit gets memory of its own. For calls that are over in some tens of
// nanoseconds, where finding the rows of the thread (CallRows) would take as long as the call.
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

template <size_t N> class SmallRows {
public:
    SmallRows() {} // leaves the room as it is
    SmallRows(const SmallRows&) = delete;
    SmallRows& operator=(const SmallRows&) = delete;
    std::span<int64_t> row(size_t size) {
        if (size <= N - used) return {room + (used += size) - size, size};
        more.emplace_back(size); // a list that moves leaves its items where they are
        return more.back();
    }

private:
    int64_t room[N];
    size_t used = 0;
    std::vector<std::vector<int64_t>> more;
};

} // namespace nemi::fledge
