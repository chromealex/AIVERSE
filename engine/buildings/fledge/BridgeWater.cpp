#include "engine/buildings/BridgeWater.h"
#include "engine/buildings/BuildingModuleTypes.h"
#include "engine/fledge/Call.h"
#include <exception>
#include <limits>

namespace nemi::building::bridges {
using fledge::detail::SmallMemory;

PierInWater pierInWater(const lib::systems::BridgePierInfo& p, float wide, float deep, uint32_t quarters) {
    const SmallMemory memory;
    const auto w = nemi_fdg_bridge_pier({.x = p.x, .z = p.z, .width = p.width, .length = p.length, .bottom = p.bottomY, .top = p.topY, .sharp = p.hasCutwater}, wide, deep,
        int32_t(quarters & 3));
    return {w.x, w.z, w.radius, w.bottom, w.top, w.turns_aside};
}
FloatInWater floatInWater(const lib::systems::BridgePontoonInfo& p, float wide, float deep, uint32_t quarters) {
    const SmallMemory memory;
    const auto w =
        nemi_fdg_bridge_float({.x = p.x, .y = p.y, .z = p.z, .draft = p.draft, .lift = p.buoyancyAccel, .dips = p.immersionHeight}, wide, deep, int32_t(quarters & 3));
    return {w.x, w.y, w.z, w.lift, w.dips};
}

River lookAtRiver(float ax, float az, float bx, float bz, float bankA, float bankB, const std::function<float(float, float)>& ground,
    const std::function<std::optional<std::pair<float, float>>(int, float, float, float)>& water) {
    static constexpr float kNone = std::numeric_limits<float>::quiet_NaN();
    struct Asked {
        const std::function<float(float, float)>& ground;
        const std::function<std::optional<std::pair<float, float>>(int, float, float, float)>& water;
        std::exception_ptr thrown;
        static float groundAt(void* user, float x, float z) {
            auto& a = *static_cast<Asked*>(user);
            if (a.thrown || !a.ground) return kNone;
            try {
                return a.ground(x, z);
            } catch (...) {
                a.thrown = std::current_exception();
                return kNone;
            }
        }
        static vec2 waterAt(void* user, int32_t look, float x, float bed, float z) {
            auto& a = *static_cast<Asked*>(user);
            if (a.thrown) return {kNone, kNone};
            try {
                const auto w = a.water(look, x, bed, z);
                return w ? vec2{w->first, w->second} : vec2{kNone, kNone};
            } catch (...) {
                a.thrown = std::current_exception();
                return {kNone, kNone};
            }
        }
    } asked{ground, water, {}};
    const SmallMemory memory;
    const auto r = nemi_fdg_bridge_river({ax, az}, {bx, bz}, bankA, bankB, {Asked::groundAt, &asked}, {Asked::waterAt, &asked});
    if (asked.thrown) std::rethrow_exception(asked.thrown);
    return {r.bed, r.water, r.body, r.length};
}
FittingBridge fittingBridge(const River& r, float bankA, float bankB, float width, float clear) {
    const SmallMemory memory;
    const auto b = nemi_fdg_bridge_fits({.bed = r.bed, .water = r.water, .body = r.look, .length = r.length}, bankA, bankB, width, clear);
    return {b.length, b.width, b.deck, b.water};
}
} // namespace nemi::building::bridges

namespace nemi::building::rules {
std::vector<BuildingModuleEventKind> leafNews(const BuildingEcsLeafState& before, const BuildingEcsLeafState& after, bool settled) {
    const auto leaf = [](const BuildingEcsLeafState& s) { return LeafWas{.open = s.physicalPermille, .moves = s.moving, .opens = s.targetOpen}; };
    const fledge::detail::SmallMemory memory;
    const int32_t news = nemi_fdg_leaf_news(leaf(before), leaf(after), settled);
    std::vector<BuildingModuleEventKind> out;
    for (const int32_t kind : {news & 7, news >> 3})
        if (kind != 7) out.push_back(BuildingModuleEventKind(kind));
    return out;
}
} // namespace nemi::building::rules
