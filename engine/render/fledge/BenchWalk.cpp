#include "engine/render/fledge/BenchWalk.h"

#include "engine/fledge/Call.h"

#include <bit>
#include <stdexcept>

namespace nemi::fledge {
namespace {
using namespace detail;
using render::float3;

void check(int32_t failed) {
    if (!failed) return;
    const char* why = nemi_fdg_error();
    throw std::runtime_error(why ? why : "stopped");
}
void keep(void* user, fl_str s) { static_cast<Texts*>(user)->push_back(text(s)); }

vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
float3 value(vec3 v) { return {v.x, v.y, v.z}; }

static_assert(offsetof(BenchBodyWay, walkSpeed) == offsetof(BodyWay, speed) && offsetof(BenchBodyWay, lag) == offsetof(BodyWay, lag));
static_assert(offsetof(BenchBodyState, fallSpeed) == offsetof(BodyState, falling) && offsetof(BenchBodyState, wasGrounded) == offsetof(BodyState, grounded));
static_assert(offsetof(BenchBodyMove, velocity) == offsetof(WornMove, velocity) && offsetof(BenchBodyMove, flying) == offsetof(WornMove, flying));
} // namespace

BenchDays benchDays(const std::string& scene, std::span<const float> base) {
    const ThreadMemory memory;
    Texts names;
    fl_arr_f32 said{};
    check(nemi_fdg_bench_day(given(scene), items(base), {keep, &names}, &said));
    const auto v = copiedAs<float>(said);
    BenchDays out{v[0], int(v[1]), {}};
    size_t at = 2;
    for (size_t i = 0; i + 1 < names.size(); i += 2, at += 1 + BenchDaySize)
        out.presets.push_back({std::move(names[i]), std::move(names[i + 1]), int(v[at]), {v.begin() + long(at) + 1, v.begin() + long(at + 1 + BenchDaySize)}});
    return out;
}

void benchDayMixed(std::span<const float> from, std::span<const float> to, float x, std::span<float> out) {
    const ThreadMemory memory;
    nemi_fdg_bench_day_mixed(items(from), items(to), x, items(out));
}

BenchTour benchTour(const std::string& track) {
    const ThreadMemory memory;
    fl_arr_f64 said{};
    check(nemi_fdg_bench_tour(given(track), &said));
    const auto v = copiedAs<double>(said);
    BenchTour out;
    out.joined = v[0] != 0;
    for (size_t i = 1; i + 14 < v.size(); i += 15) {
        out.seconds.push_back(v[i]);
        out.all += v[i];
        for (size_t k = 1; k < 15; ++k) out.cameras.push_back(float(v[i + k]));
    }
    return out;
}

bool benchTourJoins(const BenchTour& tour, int shot) {
    const ThreadMemory memory;
    return nemi_fdg_bench_tour_joins(items(std::span(tour.cameras)), tour.joined, shot);
}

BenchTourPlace benchTourSample(const BenchTour& tour, double time) {
    const ThreadMemory memory;
    return std::bit_cast<BenchTourPlace>(nemi_fdg_bench_tour_sample(items(std::span(tour.cameras)), items(std::span(tour.seconds)), tour.all, tour.joined, time));
}

bool benchBodyWanted(const std::string& settings) {
    const ThreadMemory memory;
    bool on = false;
    check(nemi_fdg_bench_body_wanted(given(settings), &on));
    return on;
}

void benchBodyLoad(const std::string& settings, float walkSpeed, BenchBodyWay& way) {
    const ThreadMemory memory;
    BodyWay out{};
    check(nemi_fdg_bench_body_load(given(settings), std::bit_cast<BodyWay>(way), walkSpeed, &out));
    way = std::bit_cast<BenchBodyWay>(out);
}

BenchPose benchBodyStep(BenchBodyState& state, const BenchBodyWay& way, const BenchBodyMove& move) {
    const BodyStep out = nemi_fdg_bench_body_step(std::bit_cast<BodyState>(state), std::bit_cast<BodyWay>(way), std::bit_cast<WornMove>(move));
    state = std::bit_cast<BenchBodyState>(out.state);
    return {value(out.place), {out.turn.x, out.turn.y, out.turn.z, out.turn.w}};
}

float benchFlyFaster(float speed, float steps) { return nemi_fdg_bench_fly_faster(speed, steps); }
float benchFlyFirst(float distance) { return nemi_fdg_bench_fly_first(distance); }
float benchFlyNearest(float zNear, float speed) { return nemi_fdg_bench_fly_nearest(zNear, speed); }
float3 benchFlyStep(float3 eye, float3 ahead, float3 keys, float speed, bool fast, bool fine, double dt) {
    return value(nemi_fdg_bench_fly_step(flat(eye), flat(ahead), flat(keys), speed, fast, fine, dt));
}
float benchFlyAbove(float y, float top, float distance, float clearance, float zNear) { return nemi_fdg_bench_fly_above(y, top, distance, clearance, zNear); }

std::string benchSun(float3 eye, float3 target, float fovY, float aspect, const std::string& targets, const BenchTrace& trace) {
    const ThreadMemory memory;
    const auto met = [](void* user, vec3 from, vec3 way) {
        float3 normal{};
        const float far = (*static_cast<const BenchTrace*>(user))(value(from), value(way), normal);
        return vec4{normal.x, normal.y, normal.z, far};
    };
    fl_str out{};
    check(nemi_fdg_bench_sun({flat(eye), flat(target), fovY, aspect}, given(targets), {met, const_cast<BenchTrace*>(&trace)}, &out));
    return text(out);
}

BenchSwitches benchSwitches(const std::string& walk, const std::string& lamps, size_t first, size_t all, float reach, float seconds) {
    const ThreadMemory memory;
    Texts names;
    BenchSwitches out;
    fl_arr_f64 said{};
    check(nemi_fdg_bench_switches(given(walk), given(lamps), int32_t(first), int32_t(all), reach, seconds, {keep, &names}, {keep, &out.warnings}, &said));
    const auto v = copiedAs<double>(said);
    out.reach = float(v[0]);
    out.seconds = float(v[1]);
    size_t t = 0;
    for (size_t i = 2; i < v.size();) {
        const auto f = [&](size_t k) { return float(v[i + k]); };
        BenchSwitch s{names[t], names[t + 1], names[t + 2], {f(0), f(1), f(2)}, {f(3), f(4), f(5)}, f(6), f(7), v[i + 8] != 0, {}, {}};
        const size_t lights = size_t(v[i + 9]), parts = size_t(v[i + 10]);
        t += 3;
        i += 11;
        for (size_t k = 0; k < lights; ++k) s.lights.push_back(size_t(v[i++]));
        for (size_t k = 0; k < parts; ++k, t += 3) s.parts.push_back({names[t], names[t + 1], names[t + 2]});
        out.list.push_back(std::move(s));
    }
    return out;
}

int benchSwitchPick(std::span<const float> rows, float3 eye, float3 ahead, float reach) {
    const ThreadMemory memory;
    return nemi_fdg_bench_switch_pick(items(rows), flat(eye), flat(ahead), reach);
}

bool benchSwitchFade(std::span<float> levels, std::span<const uint8_t> on, float seconds, double dt) {
    const ThreadMemory memory;
    return nemi_fdg_bench_switch_fade(items(levels), items(on), seconds, dt);
}

bool benchSwitchMeans(const std::string& id, const std::string& path, const std::string& ref) {
    const ThreadMemory memory;
    return nemi_fdg_bench_switch_means(given(id), given(path), given(ref));
}

} // namespace nemi::fledge
