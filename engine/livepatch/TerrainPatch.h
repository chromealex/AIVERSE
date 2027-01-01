#pragma once
// LivePatch terrain edits on a paused frame (Kind Logic, target "terrain"): MARKUP's agent (or a person in MARKUP)
// sculpts the ground and paints its materials while the game is paused, without a rebuild, on every platform.
//
// Payload: UTF-8 JSON
//   {"strokes": [
//      {"tool": "sculpt", "op": "raise|lower|smooth|flatten|noise|set|erode|stamp", "points": [[x, z], ...],
//       "radius": R, "strength": S, "hardness": 0..1, "seed": N, "stamp": "crater|mesa|dunes|rocks", "angle": radians},
//      {"tool": "paint", "layer": 0..3, "points": [[x, z], ...], "radius": R, "strength": 0..1, "hardness": 0..1}
//   ]}
// x, z, radius in world units (map cells); strength as in the Studio brush (sculpt: world units; set: target height;
// smooth / flatten / erode and paint: 0..1). Each point is one dab of the shared kernel engine/world/TerrainBrush.h,
// the same code the Studio Scene brush and terrain_sculpt run, so the paused edit equals the authored one.
//
// The host owns the terrain: `current` copies the live detail heights and splat weights (prepare never changes live
// data), `install` swaps a state in (the visual terrain; on heightfield maps the host also moves the simulation
// corners and reports the new checksum). Rollback installs the exact copy taken at prepare.
#include "LivePatchSession.h"
#include "engine/fledge/PatchPayloads.h"
#include "engine/world/TerrainBrush.h"
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::livepatch {

struct TerrainStroke {
    bool paint = false;                 // false: sculpt
    world::terrain_brush::Op op = world::terrain_brush::Op::Raise;
    int layer = 0;
    std::vector<std::pair<float, float>> points;
    float radius = 2, strength = 1, hardness = 0, angle = 0;
    uint32_t seed = 1;
    std::string stamp = "rocks";
};
struct TerrainCandidate { std::vector<TerrainStroke> strokes; };

// Detail heights (int16, 1/16 units) and RGBA8 splat of a w x h cell map with k samples per cell.
struct TerrainState {
    int w = 0, h = 0, k = 0;
    std::vector<int16_t> heights;
    std::vector<uint8_t> splat;         // empty = no painted weights yet
    int sw() const { return w * k + 1; }
    int sh() const { return h * k + 1; }
    bool valid() const { return w > 0 && h > 0 && k > 0 && heights.size() == size_t(sw()) * size_t(sh()) &&
                                (splat.empty() || splat.size() == heights.size() * 4); }
};

inline std::optional<TerrainCandidate> parseTerrainCandidate(std::span<const uint8_t> bytes, std::string* why = nullptr) {
    const auto rows = fledge::patchStrokes(bytes, why);
    if (!rows) return {};
    static const char* const stamps[] = {"crater", "mesa", "dunes", "rocks"};
    TerrainCandidate out;
    for (const double *at = rows->data(), *end = at + rows->size(); at < end;) {
        auto& t = out.strokes.emplace_back();
        t.paint = at[0] != 0; t.op = world::terrain_brush::Op(int(at[1])); t.layer = int(at[2]);
        t.radius = float(at[3]); t.strength = float(at[4]); t.hardness = float(at[5]); t.angle = float(at[6]);
        t.seed = uint32_t(at[7]); t.stamp = stamps[int(at[8])];
        t.points.resize(size_t(at[9]));
        at += 10;
        for (auto& p : t.points) { p = {float(at[0]), float(at[1])}; at += 2; }
    }
    return out;
}

// Runs the candidate on `state` (a copy owned by the caller). Returns the touched sample rect.
inline world::terrain_brush::Rect applyTerrainCandidate(const TerrainCandidate& c, TerrainState& state) {
    namespace tb = world::terrain_brush;
    tb::Rect touched;
    if (!state.valid()) return touched;
    for (const auto& s : c.strokes) {
        if (s.paint) {
            if (state.splat.empty()) {   // first paint: everything on layer 0
                state.splat.assign(state.heights.size() * 4, 0);
                for (size_t i = 0; i < state.splat.size(); i += 4) state.splat[i] = 255;
            }
            for (const auto& [x, z] : s.points)
                tb::grow(touched, tb::paintSplat({state.splat.data(), state.sw(), state.sh(), state.k}, x, z, s.radius, s.layer, s.strength, s.hardness));
            continue;
        }
        const auto stamp = s.op == tb::Op::Stamp ? tb::builtinStamp(s.stamp, s.seed) : std::vector<float>{};
        const tb::Stamp image{stamp.data(), stamp.empty() ? 0 : tb::kBuiltinStampSize, stamp.empty() ? 0 : tb::kBuiltinStampSize};
        for (const auto& [x, z] : s.points) {
            tb::Dab d;
            d.op = s.op; d.x = x; d.z = z; d.radius = s.radius; d.strength = s.strength; d.hardness = s.hardness;
            d.angle = s.angle; d.seed = s.seed;
            tb::grow(touched, tb::applyDab({state.heights.data(), state.sw(), state.sh(), state.k}, d, &image));
        }
    }
    return touched;
}

struct TerrainPatchHost {
    std::function<bool()> editable;                                   // local, paused at the owner barrier
    std::function<bool(TerrainState&, std::string*)> current;         // copy of the live terrain (read only)
    std::function<bool(const TerrainState&)> install;                 // swap a state in; false = unchanged
};

class PreparedTerrainPatch final : public PreparedPatch {
public:
    PreparedTerrainPatch(TerrainPatchHost host, TerrainState before, TerrainState after)
        : host_(std::move(host)), before_(std::move(before)), after_(std::move(after)) {}
    Mutation publish() noexcept override {
        try {
            if (published_ || !host_.editable || !host_.editable()) return Mutation::Unchanged;
            if (!host_.install(after_)) return Mutation::Unchanged;
            published_ = true;
            return Mutation::Done;
        } catch (...) { return Mutation::Indeterminate; }
    }
    Mutation rollback() noexcept override {
        try {
            if (!published_ || !host_.editable || !host_.editable()) return Mutation::Unchanged;
            if (!host_.install(before_)) return Mutation::Indeterminate;
            published_ = false;
            return Mutation::Done;
        } catch (...) { return Mutation::Indeterminate; }
    }
private:
    TerrainPatchHost host_;
    TerrainState before_, after_;
    bool published_ = false;
};

class TerrainPatchAdapter final : public Adapter {
public:
    explicit TerrainPatchAdapter(TerrainPatchHost host) : host_(std::move(host)) {}
    bool supports(Kind k, std::string_view target) const noexcept override {
        return k == Kind::Logic && target == "terrain" && bool(host_.current) && bool(host_.install);
    }
    std::unique_ptr<PreparedPatch> prepare(const Envelope& e, std::span<const uint8_t> payload) override {
        if (!supports(e.kind, e.target)) return {};
        std::string why;
        const auto c = parseTerrainCandidate(payload, &why);
        if (!c) { lastError_ = why; return {}; }
        if (!host_.editable || !host_.editable()) { lastError_ = "not at the paused barrier"; return {}; }
        TerrainState before;
        if (!host_.current(before, &why) || !before.valid()) { lastError_ = why.empty() ? "this map has no editable terrain" : why; return {}; }
        TerrainState after = before;
        if (applyTerrainCandidate(*c, after).empty()) { lastError_ = "every stroke is outside the map"; return {}; }
        return std::make_unique<PreparedTerrainPatch>(host_, std::move(before), std::move(after));
    }
    const std::string& lastError() const noexcept { return lastError_; }
private:
    TerrainPatchHost host_;
    std::string lastError_;
};

} // namespace nemi::livepatch
