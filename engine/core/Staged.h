#pragma once
// A system in Fledge that works on a copy of its rows: a step that is refused leaves the World as it was, also its shared pages.
// Only for the .cpp files that call Fledge.
#include "engine/core/Columns.h"
#include <algorithm>
#include <numeric>
#include <vector>

namespace nemi::fledge {

enum Step : int32_t { Refused = 0, Nothing = 1, Changed = 2 }; // as in processes.fdg

template <class T> detail::Items rows(const Pool<T>* pool) { return detail::items(pool ? pool->values() : std::span<const T>()); }
template <class T> std::vector<T> copied(const Pool<T>* pool) {
    return pool ? std::vector<T>(pool->values().begin(), pool->values().end()) : std::vector<T>();
}

// Puts all rows of T back.
template <class T> void commit(World& world, const std::vector<T>& next) {
    if (next.empty()) return;
    auto* pool = world.writeColumn<T>();
    std::copy(next.begin(), next.end(), pool->values().begin());
    std::vector<int32_t> all(next.size());
    std::iota(all.begin(), all.end(), 0);
    world.columnTouched<T>(all);
}

// `step(slots, owners, rows)` changes the copy and says how it went. False if it was refused.
template <class T, class F> bool staged(World& world, F&& step) {
    const auto* pool = world.readColumn<T>();
    std::vector<T> next = copied(pool);
    int32_t code;
    {
        const detail::ThreadMemory memory;
        code = int32_t(step(slots(pool), owners(pool), detail::items(std::span(next))));
    }
    if (code == Changed) commit(world, next);
    return code != Refused;
}

} // namespace nemi::fledge
