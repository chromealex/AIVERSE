#pragma once
#include "engine/compute/shaders/generated/groups.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/core/FixedMath.h"
#include "Flocking.h"
#include "Formations.h"
#include "engine/fledge/GridWays.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of NAV stage 2d, Q47.16 fixed point (number.fdg), bit-identical:
//  - Flock:     flockSteerAll (Flocking.h), one thread per agent over every other agent, obstacle push supplied.
//  - Slots:     formationOffset + formationMarchFrame + formationSlot + formationSlot3D (Formations.h), one thread per
//               member; sin / cos read the same quarter-wave table as fxSinTurns (gpuSinTable).
//  - Conflicts: where two tracks meet, as fledge::gridMeeting, for every pair of agents at once. The ways themselves
//               (fledge::gridTogether) are searched one after the other on the CPU.
// A Vec3 is two uvec4: (x lo, x hi, y lo, y hi), (z lo, z hi, 0, 0).
inline void gpuPushVec3(Vec3 v, std::vector<std::array<uint32_t, 4>>& out) {
    const uint64_t x = uint64_t(q16(v.x)), y = uint64_t(q16(v.y)), z = uint64_t(q16(v.z));
    out.push_back({uint32_t(x), uint32_t(x >> 32), uint32_t(y), uint32_t(y >> 32)});
    out.push_back({uint32_t(z), uint32_t(z >> 32), 0, 0});
}
inline Vec3 gpuReadVec3(const std::array<uint32_t, 4>& a, const std::array<uint32_t, 4>& b) {
    auto f = [](uint32_t lo, uint32_t hi) { return fromQ16(int64_t(uint64_t(lo) | (uint64_t(hi) << 32))); };
    return {f(a[0], a[1]), f(a[2], a[3]), f(b[0], b[1])};
}
inline std::array<uint32_t, 2> gpuGroupWords(Real v) { const uint64_t r = uint64_t(q16(v)); return {uint32_t(r), uint32_t(r >> 32)}; }
// fxSinTurns' quarter-wave table (1025 Q16 entries), read back through fxSinTurns itself.
inline std::vector<uint32_t> gpuSinTable() {
    std::vector<uint32_t> t;
    for (int i = 0; i <= 1024; ++i) t.push_back(uint32_t(q16(fxSinTurns(fromQ16(int64_t(i) * 16)))));
    return t;
}

struct alignas(16) GpuGroupParams {
    std::array<uint32_t, 4> info{};   // count, 0, 0, 0
    std::array<uint32_t, 4> c0{};     // flock: neighbourRadius, separationRadius
    std::array<uint32_t, 4> c1{};     // separation, alignment
    std::array<uint32_t, 4> c2{};     // cohesion, seek
    std::array<uint32_t, 4> c3{};     // obstacle, maxAccel
    std::array<uint32_t, 4> c4{};     // 1/4, -1
};

inline void gpuFlockAgent(const FlockAgent& a, Vec3 goal, Vec3 push, std::vector<std::array<uint32_t, 4>>& out) {
    const uint64_t id = uint64_t(a.id);
    out.push_back({uint32_t(id), uint32_t(id >> 32), 0, 0});
    gpuPushVec3(a.position, out); gpuPushVec3(a.velocity, out); gpuPushVec3(goal, out); gpuPushVec3(push, out);
}
inline GpuGroupParams gpuFlockParams(uint32_t agents, const FlockConfig& c) {
    GpuGroupParams p;
    auto two = [](Real a, Real b) {
        const auto x = gpuGroupWords(a), y = gpuGroupWords(b);
        return std::array<uint32_t, 4>{x[0], x[1], y[0], y[1]};
    };
    p.info = {agents, 0, 0, 0};
    p.c0 = two(c.neighbourRadius, c.separationRadius); p.c1 = two(c.separation, c.alignment);
    p.c2 = two(c.cohesion, c.seek); p.c3 = two(c.obstacle, c.maxAccel); p.c4 = two(Real::fromRatio(1, 4), Real::fromInt(-1));
    return p;
}
struct GpuSlotQuery { int shape = 0, index = 0, count = 1; Real spacing; Vec3 groundDelta, target, leader; Real yawTurns, pitchTurns; };
inline void gpuSlotQuery(const GpuSlotQuery& s, std::vector<std::array<uint32_t, 4>>& out) {
    const auto sp = gpuGroupWords(s.spacing), yw = gpuGroupWords(s.yawTurns), pt = gpuGroupWords(s.pitchTurns);
    out.push_back({uint32_t(s.shape), uint32_t(s.index), uint32_t(s.count), 0});
    out.push_back({sp[0], sp[1], yw[0], yw[1]});
    out.push_back({pt[0], pt[1], 0, 0});
    gpuPushVec3(s.groundDelta, out); gpuPushVec3(s.target, out); gpuPushVec3(s.leader, out);
}
// Tracks (the cell at each tick, -1 on a link) packed for the Conflicts kernel, the twin of fledge::gridMeeting for pairs.
inline constexpr uint32_t kGpuOnLink = 0xfffffffeu;
inline std::vector<uint32_t> gpuTracks(const std::vector<std::vector<int32_t>>& tracks) {
    std::vector<uint32_t> out(tracks.size() + 1);
    uint32_t at = uint32_t(tracks.size() + 1);
    for (size_t i = 0; i < tracks.size(); ++i) { out[i] = at; at += uint32_t(tracks[i].size()); }
    out[tracks.size()] = at;
    for (const auto& t : tracks) for (int32_t cell : t) out.push_back(cell < 0 ? kGpuOnLink : uint32_t(cell));
    return out;
}

class GpuNavGroups {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Flock, Slots, Conflicts };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::groups::flock(), compute::groups::slots(), compute::groups::conflicts()}, "NAV GPU groups"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    bool encodeFlock(gfx::Device& d, gfx::BufferHandle agents, gfx::BufferHandle out, const GpuGroupParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({agents, out})) return false;
        return set_.encode(d, Flock, {agents, out}, &p, sizeof p, p.info[0]);
    }
    bool encodeSlots(gfx::Device& d, gfx::BufferHandle queries, gfx::BufferHandle sinTable, gfx::BufferHandle out, uint32_t count) {
        GpuGroupParams p; p.info = {count, 0, 0, 0};
        if (!count || count > kMaxGpuQueryEntries || !gpuBuffersDistinct({queries, sinTable, out})) return false;
        return set_.encode(d, Slots, {queries, sinTable, out}, &p, sizeof p, count);
    }
    bool encodeConflicts(gfx::Device& d, gfx::BufferHandle paths, gfx::BufferHandle pairs, gfx::BufferHandle out, uint32_t pairCount) {
        GpuGroupParams p; p.info = {pairCount, 0, 0, 0};
        if (!pairCount || pairCount > kMaxGpuQueryEntries || !gpuBuffersDistinct({paths, pairs, out})) return false;
        return set_.encode(d, Conflicts, {paths, pairs, out}, &p, sizeof p, pairCount);
    }
};

} // namespace nemi::nav
