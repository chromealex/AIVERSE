// sun_sources.fdg for the headers SunShadow*.h and LumaCasterDrawRoute.h.
#include "engine/fledge/Call.h"
#include "engine/render/LumaCasterDrawRoute.h"
#include "engine/render/SunShadowActorRoster.h"
#include "engine/render/SunShadowTerrainSource.h"
#include "engine/render/SunShadowVertexStreamSource.h"
#include <algorithm>

namespace nemi::render {
using namespace fledge::detail;
namespace {
vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
float3 point(vec3 v) { return {v.x, v.y, v.z}; }
bool put(const ShadowBox& b, SunVsmWorldBounds& out) {
    if (b.good) out = {point(b.low), point(b.high)};
    return b.good;
}
static_assert(sizeof(std::pair<uint64_t, uint32_t>) == sizeof(FigurePiece));
fl_arr_FigurePiece pieces(const std::vector<std::pair<uint64_t, uint32_t>>& from) {
    return {reinterpret_cast<FigurePiece*>(const_cast<std::pair<uint64_t, uint32_t>*>(from.data())), int64_t(from.size())};
}
} // namespace

bool SunVsmWorldBounds::valid() const { return nemi_fdg_sun_box_good(flat(lo), flat(hi)); }

bool SunVsmEnvelopeBuilder::append(const SunVsmWorldBounds& local, const mat4& world) {
    const Envelope e = nemi_fdg_sun_envelope_with({flat(bounds_.lo), flat(bounds_.hi), count_, !failed_}, flat(local.lo), flat(local.hi), value(world));
    bounds_ = {point(e.low), point(e.high)}, count_ = e.count, failed_ = !e.good;
    return e.good;
}

bool SunVsmEnvelopeBuilder::finish(SunVsmWorldBounds& out) const {
    return put(nemi_fdg_sun_envelope_whole({flat(bounds_.lo), flat(bounds_.hi), count_, !failed_}), out);
}

bool sunVsmPoseInsideEnvelope(const SunVsmWorldBounds& pose, const SunVsmWorldBounds& envelope) {
    return nemi_fdg_sun_envelope_inside(flat(pose.lo), flat(pose.hi), flat(envelope.lo), flat(envelope.hi));
}

bool sunVsmGroundBox(std::span<const float> numbers, int step, int other, std::span<const uint32_t> sides, SunVsmWorldBounds& out) {
    if (numbers.size() > INT32_MAX || sides.size() > INT32_MAX) return false;
    const ThreadMemory memory;
    return put(nemi_fdg_sun_ground_box(items(numbers), step, other, items(std::span(reinterpret_cast<const int32_t*>(sides.data()), sides.size()))), out);
}

float3 SunVsmTerrainMorphState::position(float3 p, float nextHeight) const {
    p.y = nemi_fdg_sun_ground_height(flat(p), nextHeight, flat(eye), start, end);
    return p;
}

SunVsmTerrainLodChoice sunVsmTerrainLodChoice(float3 eye, float3 lo, float3 hi, int levels, float range) {
    const GroundLevel l = nemi_fdg_sun_ground_level(flat(eye), flat(lo), flat(hi), levels, range);
    return {l.level, {eye, l.start, l.end}};
}

int sunVsmTerrainLevelThere(int desired, int levels, uint64_t resident) noexcept { return nemi_fdg_sun_level_there(desired, levels, int64_t(resident)); }

bool sunVsmSamePose(std::span<const mat4> a, std::span<const mat4> b) noexcept {
    static_assert(sizeof(mat4) == 64);
    return nemi_fdg_same_numbers(items(std::span(reinterpret_cast<const float*>(a.data()), a.size() * 16)),
                                 items(std::span(reinterpret_cast<const float*>(b.data()), b.size() * 16)));
}

bool SunVsmActorRoster::begin(std::vector<uint64_t> ids, SunVsmWorldBounds bounds) {
    refused = true, expected.clear(), seen.clear(), attachments.clear();
    if (!bounds.valid() || ids.size() > 4096) return false;
    {
        const ThreadMemory memory;
        if (!nemi_fdg_sun_names_good(items(std::span(ids)))) return false;
    }
    expected = std::move(ids), seen.assign(expected.size(), 0), domain = bounds, refused = false;
    return true;
}

bool SunVsmActorRoster::consume(uint64_t id, const SunVsmWorldBounds& actual) {
    refused = refused || !sunVsmPoseInsideEnvelope(actual, domain) || !nemi_fdg_sun_figure(items(std::span(expected)), items(std::span(seen)), id);
    return !refused;
}

bool SunVsmActorRoster::consumeAttachment(uint64_t parent, uint32_t slot, const SunVsmWorldBounds& actual) {
    const int at = refused || !sunVsmPoseInsideEnvelope(actual, domain)
                       ? -1
                       : nemi_fdg_sun_piece(items(std::span(expected)), items(std::span(seen)), pieces(attachments), parent, slot);
    refused = at < 0;
    if (!refused) attachments.insert(attachments.begin() + at, {parent, slot});
    return !refused;
}

bool SunVsmActorRoster::complete() const { return !refused && nemi_fdg_sun_all_seen(items(std::span(seen))); }

LumaCasterDrawRoute chooseLumaCasterDrawRoute(bool custom, bool posed, bool baked, bool retained, bool dedicated, bool gpu) noexcept {
    return LumaCasterDrawRoute(nemi_fdg_way_to_rays(custom, posed, baked, retained, dedicated, gpu));
}
} // namespace nemi::render
