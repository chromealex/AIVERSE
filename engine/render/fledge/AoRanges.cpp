// ao_ranges.fdg for the owners of the trees of hidden corners.
#include "engine/render/HybridAoReactiveHistory.h"
#include "engine/render/LumaWeaveHybridAoInstanceBuild.h"
#include "engine/render/LumaWeaveHybridAoRegionalArena.h"
#include "engine/fledge/Call.h"
#include <cstddef>
#include <cstring>

namespace nemi::render::hybrid {
using fledge::detail::items;
using fledge::detail::SmallMemory;
static_assert(sizeof(HybridAoArenaRange) == sizeof(AoRange) && sizeof(HybridAoGpuTopLevel) == sizeof(AoRange) && sizeof(HybridAoGpuTopLink) == sizeof(AoJoin));

uint64_t HybridAoArenaList::available() const { return uint64_t(nemi_fdg_ao_free_places(items(free_), int(size_))); }

std::optional<HybridAoArenaRange> HybridAoArenaList::allocate(uint32_t count) {
    const AoTaken t = nemi_fdg_ao_piece_take(items(free_), int(size_), count);
    size_ = size_t(t.pieces);
    return t.first < 0 ? std::nullopt : std::optional(HybridAoArenaRange{uint32_t(t.first), count});
}

bool HybridAoArenaList::release(HybridAoArenaRange r) {
    const int n = nemi_fdg_ao_piece_give(items(free_), int(size_), capacity_, {r.first, r.count});
    if (n >= 0) size_ = size_t(n);
    return n >= 0;
}

std::optional<HybridAoGpuTopPlan> hybridAoGpuTopPlan(std::span<const uint32_t> roots, HybridAoArenaRange output, uint32_t capacity) {
    if (roots.empty() || roots.size() > 1024 || output.count != roots.size() - 1) return std::nullopt;
    HybridAoGpuTopPlan p;
    p.links.resize(output.count), p.levels.resize(10);
    const SmallMemory memory;
    const int levels = nemi_fdg_ao_join_trees(items(roots), {output.first, output.count}, capacity, items(std::span(p.links)), items(std::span(p.levels)));
    if (levels < 0) return std::nullopt;
    p.levels.resize(size_t(levels));
    p.root = p.links.empty() ? roots[0] : p.links.back().dst;
    return p;
}

bool hybridAoInstanceRowsGood(std::span<const HybridAoGpuInstanceBuildRow> rows, uint32_t nodes, uint32_t records) {
    const SmallMemory memory;
    return nemi_fdg_ao_parts_good({reinterpret_cast<uint32_t*>(const_cast<HybridAoGpuInstanceBuildRow*>(rows.data())), int64_t(rows.size() * 32)}, 32,
                                  int((offsetof(HybridAoGpuInstanceBuildRow, record) + offsetof(HybridAoGpuInstanceRecord, metrics)) / 4 + 1), nodes, records);
}

std::optional<HybridAoReactiveBox> hybridAoReactiveWorldBox(const std::array<float, 16>& world, const float (&lo)[3], const float (&hi)[3], float halo) noexcept {
    ::mat4 m;
    static_assert(sizeof m == sizeof world);
    std::memcpy(&m, world.data(), sizeof m);
    const AoBoxFound f = nemi_fdg_ao_moved_box(m, {{lo[0], lo[1], lo[2]}, {hi[0], hi[1], hi[2]}}, halo);
    if (!f.good) return std::nullopt;
    return HybridAoReactiveBox{{f.box.low.x, f.box.low.y, f.box.low.z}, {f.box.high.x, f.box.high.y, f.box.high.z}};
}
} // namespace nemi::render::hybrid
