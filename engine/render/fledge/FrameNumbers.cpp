// Calls sun_fit.fdg and stage_times.fdg of engine/fledge for engine/render/FrameNumbers.h.
#include "engine/render/FrameNumbers.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::render {
namespace {

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }

SunMapFit fit(const SunMap& m) { return {std::bit_cast<mat4>(m.matrix), m.texel, m.size, m.depth}; }

fl_arr_f64 flat(std::span<const StageRow> rows) {
    return {rows.empty() ? nullptr : const_cast<double*>(rows[0].data()), int64_t(rows.size() * 8)};
}

} // namespace

SunMapFit sunNearMap(const Camera& camera, float aspect, const SunNearAsk& ask) {
    SunCorner corners[4] = {};
    for (int i = 0; i < 4 && !ask.boxed; ++i) {
        const float w = 1000.0f, h = w / aspect;
        float3 ground{}, origin{}, ray{};
        corners[i].good = camera.screenToGround(i & 1 ? w : 0, i & 2 ? h : 0, w, h, ground);
        camera.screenRay(i & 1 ? w : 0, i & 2 ? h : 0, w, h, origin, ray);
        corners[i].ground = flat(ground), corners[i].ray = flat(ray);
    }
    SunNear a{};
    a.target = flat(camera.target), a.sun = flat(ask.sun), a.low = flat(ask.low), a.high = flat(ask.high);
    a.distance = camera.distance, a.aside = ask.aside, a.towards = ask.towards, a.away = ask.away;
    a.size = ask.size, a.boxed = ask.boxed, a.zero_to_one = ask.zeroToOne;
    return fit(nemi_fdg_sun_near_map(a, {corners, 4}));
}

SunMapFit sunFarMap(const Camera& camera, float3 sun, float radius, int size, bool zeroToOne) {
    SunFar a{};
    a.eye = flat(camera.eye()), a.target = flat(camera.target), a.sun = flat(sun);
    a.radius = radius, a.size = size, a.zero_to_one = zeroToOne;
    return fit(nemi_fdg_sun_far_map(a));
}

bool sunTurned(float3 sun, float3 before) { return nemi_fdg_sun_turned(flat(sun), flat(before)); }

void keepStageTimes(std::span<StageRow> ring, size_t at, const StageRow& start, const StageRow& finish) {
    nemi_fdg_stage_times_keep(flat(ring), int64_t(at), flat({&start, 1}), flat({&finish, 1}));
}

StageTimesSummary stageTimes(std::span<const StageRow> ring, size_t count) {
    StageRow rows[3] = {};
    const StageTimes t = nemi_fdg_stage_times(flat(ring), int64_t(count), flat(rows));
    StageTimesSummary s;
    s.mean = rows[0], s.middle = rows[1], s.slow = rows[2];
    s.spikes = unsigned(t.spikes), s.steady = unsigned(t.steady);
    s.spiking = int(t.spiking), s.lasting = int(t.lasting), s.worstSpike = int(t.worst_spike), s.worstSteady = int(t.worst_steady);
    s.excess = t.excess, s.worstMiddle = t.middle, s.share = t.share, s.known = t.known;
    return s;
}

} // namespace nemi::render
