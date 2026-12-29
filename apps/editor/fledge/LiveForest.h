#pragma once
// How Studio shows the living forest of a planet, over live_forest.fdg: simple far plants in chunks, what is drawn and kept, how plants fade,
// the leaves of a season, the wind, trunks that lie.
#include "engine/render/Math3D.h"
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {
struct LivingPlant {
    render::float3 at{}, up{}, east{};
    int32_t size = 0, foliage = 0; // of 1000
    int32_t shrub = 0;
    int32_t known = 0; // 0: no place, 1: a place, 2: also its directions
};
// `right`, `up`, `ahead`: the frame of a far plant; `h`: height, `w`: half of the width. `seen`: 0 if it can not be drawn.
struct LivingShape {
    render::float3 right, up, ahead;
    float h, w;
    int32_t seen, leafy;
    render::mat4 frame(render::float3 at, render::float3 scale) const;
};
// Six for each plant that is seen: two crossed triangles.
struct LivingCorner {
    render::float3 at, facing;
    int32_t leafy;
};
struct LivingChunk {
    int32_t first, count, there; // plants of a list; is the chunk in memory already
};
enum class LivingChunkState : int32_t { Stays, Over, Beside, Behind }; // Over: no room in memory; Beside, Behind: not in the picture
struct LivingPick {
    float distance;
    int32_t chunk, bytes;
    LivingChunkState state;
};
struct LivingFade {
    float before; // how much of its full look a plant had
    int32_t far, known;
};
struct LivingSeason {
    int32_t season, cover; // of 10
};
struct LivingSway {
    float x, z, phase;
};
struct LivingTrunk {
    render::float3 center, axis, right;
    float radius, half;
    int32_t turned;                    // is `right` known
    int32_t trunkRadius, trunkHeight;  // of the grown tree in centimetres, 0: a plain log
};

std::vector<LivingShape> forestShapes(std::span<const LivingPlant> plants, float flora);
std::vector<LivingCorner> forestCorners(std::span<const LivingPlant> plants, float flora);
// In the order of drawing. `inner`: the ball of the planet that hides what is behind it.
std::vector<LivingPick> forestPlan(const render::Camera& camera, float aspect, float inner, std::span<const LivingPlant> plants,
                                   std::span<const LivingChunk> chunks, float flora, int plantBytes, int chunkBytes);
std::vector<float> forestFades(std::span<const LivingFade> plants, float step, bool jumps, int most);
LivingSeason forestSeason(int64_t foliage, std::optional<int64_t> season, bool evergreen);
render::float4 forestLeaves(render::float4 color, LivingSeason season, bool evergreen);
LivingSway forestSway(double x, double z, uint64_t tick, uint64_t key);
std::optional<render::mat4> forestTrunk(const LivingTrunk& trunk);
uint32_t forestRoots(int64_t depth, int64_t exposed); // 1..3, 0: covered
} // namespace nemi::fledge
