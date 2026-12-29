#pragma once
// What the scene of rigid bodies lets in: body_rules.fdg. Without Box3D: a point is three numbers, a turn four with the real part last.
#include "engine/core/FixedMath.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

bool straightTurn(float* turn); // makes its length 1; false for one without a length

struct BodyAsked {
    float size[3], place[3], speed[3], spin[3];
    float radius, half, density, friction, bounce, slows, turnsSlower, falls, mass, inertia;
    int32_t motion, shape, limit, policy; // Motion, ShapeKind, MeshImpactPolicy
    bool bullet, sensor;
};
bool bodyPossible(const BodyAsked& body);
bool meshPossible(const float* points, size_t count, std::span<const int32_t> corners, float leastArea); // 0: any triangle

struct PushAsked {
    float point[3], way[3], moves[3]; // `moves`: the speed of the body at this point
    float speed, most, mass;
};
bool pushedBody(const PushAsked& push, float* impulse); // false if there is none

struct RayFound {
    float part;
    uint32_t body;
};
std::vector<int> firstHits(std::span<const RayFound> hits); // of each body, the nearest first

// The force of wind and pull on a body whose scene has a gravity of its own.
Vec3 weatherForce(Vec3 wind, Vec3 pull, Vec3 own, Real mass, Real falls);
// How hard a magnet may pull a body with this mass and `others` magnets around it; below 0 for a mass that is of no use.
double magnetLimit(double mass, double fastest, size_t others, double own);

struct BoxWish {
    uint64_t key, asset, revision;
    double x, y, z;
    uint64_t owner;
};
struct BoxChanges {
    bool valid = false;            // no key and no owner twice
    std::vector<int> order;        // of the wishes, by key
    std::vector<uint8_t> gone;     // which of `held` go
};
BoxChanges boxChanges(std::span<const BoxWish> wanted, std::span<const BoxWish> held);

} // namespace nemi::fledge
