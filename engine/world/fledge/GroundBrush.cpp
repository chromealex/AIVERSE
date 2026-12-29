// engine/world/TerrainBrush.h and TerrainScatter.h in Fledge: ground_brush.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/TerrainBrush.h"
#include "engine/world/TerrainScatter.h"
#include <bit>
#include <exception>
#include <optional>

namespace nemi::world {
using namespace fledge::detail;
namespace terrain_brush {
namespace {
Rect rect(const BrushRect& r) { return {r.x0, r.z0, r.x1, r.z1}; }
} // namespace

bool parseOp(const std::string& s, Op& out) {
    const SmallMemory memory;
    const int op = nemi_fdg_brush_named(given(s));
    if (op >= 0) out = Op(op);
    return op >= 0;
}
std::string opName(Op o) {
    const SmallMemory memory;
    return text(nemi_fdg_brush_name(int(o)));
}
Rect dabRect(const HeightGrid& g, float x, float z, float radius) { return rect(nemi_fdg_brush_rect(g.sw, g.sh, g.k, x, z, radius)); }
Rect splatRect(int sw, int sh, int k, float x, float z, float radius) { return rect(nemi_fdg_brush_paint_rect(sw, sh, k, x, z, radius)); }
Rect applyDab(HeightGrid g, const Dab& d, const Stamp* stamp) {
    if (!g.valid()) return {};
    const bool has = stamp && stamp->valid();
    const SmallMemory memory;
    std::optional<ThreadMemory> samples; // of the ground before the dab
    if (d.op == Op::Smooth || d.op == Op::Erode) samples.emplace();
    return rect(nemi_fdg_brush_dab(items(std::span(g.samples, size_t(g.sw) * size_t(g.sh))), g.sw, g.sh, g.k,
                                   {.x = d.x, .z = d.z, .radius = d.radius, .strength = d.strength, .hardness = d.hardness, .angle = d.angle, .what = int(d.op),
                                    .seed = int32_t(d.seed)},
                                   has ? view(std::span(stamp->v, size_t(stamp->w) * size_t(stamp->h))) : fl_arr_f32{}, has ? stamp->w : 0, has ? stamp->h : 0));
}
Rect paintSplat(SplatGrid g, float x, float z, float radius, int layer, float strength, float hardness) {
    if (!g.valid()) return {};
    const SmallMemory memory;
    return rect(nemi_fdg_brush_paint(items(std::span(g.rgba, size_t(g.sw) * size_t(g.sh) * 4)), g.sw, g.sh, g.k, x, z, radius, layer, strength, hardness));
}
bool builtinStampName(const std::string& n) { return nemi_fdg_brush_is_stamp(given(n)); }
std::vector<float> builtinStamp(const std::string& name, uint32_t seed) {
    const ThreadMemory memory;
    return copiedAs<float>(nemi_fdg_brush_stamp(given(name), int32_t(seed)));
}
} // namespace terrain_brush

namespace terrain_scatter {
std::vector<Placement> scatter(const Settings& s, const std::function<float(float, float)>& height, const std::vector<std::pair<float, float>>& existing) {
    // What `height` throws waits here until the Fledge call is over.
    struct Asked {
        const std::function<float(float, float)>& height;
        std::exception_ptr thrown;
        static float at(void* user, float x, float z) {
            auto& a = *static_cast<Asked*>(user);
            if (a.thrown) return 0;
            try {
                return a.height(x, z);
            } catch (...) {
                a.thrown = std::current_exception();
                return 0;
            }
        }
    } asked{height, nullptr};
    std::vector<float> there;
    for (const auto& [x, z] : existing) there.insert(there.end(), {x, z});
    const ThreadMemory memory;
    const auto out = nemi_fdg_brush_strew({.x = s.x, .z = s.z, .radius = s.radius, .density = s.densityPer100, .apart = s.minSpacing, .steepest = s.maxSlopeDeg,
                                          .lowest = s.minHeight, .highest = s.maxHeight, .least = s.scaleMin, .most = s.scaleMax, .seed = int32_t(s.seed),
                                          .turned = s.randomYaw},
                                         view(std::span<const float>(there)), {Asked::at, &asked});
    if (asked.thrown) std::rethrow_exception(asked.thrown);
    return copiedAs<Placement>(out);
}
} // namespace terrain_scatter
} // namespace nemi::world
