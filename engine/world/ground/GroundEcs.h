// Soft ground in the world: fields of snow, mud or sand, who walks on them and soft bodies that lie there, as entities. Map section
// "ground" (docs/soft-ground.md). System "ground.step" is the only writer: steps and wheels press, soft bodies move, slopes slide.
#pragma once
#include "SoftBody.h"
#include "engine/core/FixedMath.h"
#include "engine/data/Json.h"
#include "engine/sim/CommonComponents.h"
#include "engine/sim/Simulation.h"
#include <map>
#include <string>

namespace aiverse::ground {

struct GroundVolume {
    GroundField field;
    Vec3 origin{};                                            // metres: the lowest corner, the hard floor
};
struct GroundBody {
    SoftBody body;                                            // coordinates of its field
    Entity field = kNullEntity;
};
// How an entity with a Transform presses the ground.
struct GroundLoad {
    enum Kind : uint8_t { None, Feet, Wheels, Tracks, Belly };
    Kind kind = Feet;
    float mass = 80;                                          // kg
    float width = .1f, length = .28f;                         // of one foot, tyre, track or the belly; Wheels: length is the wheelbase
    float gauge = .2f;                                        // between the left and the right side
    float stride = .7f;                                       // Feet: metres between two steps
    float radius = .35f;                                      // Wheels
    bool operator==(const GroundLoad&) const = default;
};
struct GroundWalker {
    GroundLoad load;
    Vec3 last{};                                              // of the last print
    bool known = false, left = false;
    float sink = 0;                                           // metres, of the last print: a game slows whoever is deep in it
    uint32_t prints = 0;
};
template <class A> void io(A& a, GroundVolume& v) { io(a, v.field); a(v.origin.x, v.origin.y, v.origin.z); }
template <class A> void io(A& a, GroundBody& b) { io(a, b.body); a(b.field); }
template <class A> void io(A& a, GroundWalker& w) {
    auto kind = uint8_t(w.load.kind);
    a(kind);
    if (!a.writing()) { if (kind > GroundLoad::Belly) a.fail(); else w.load.kind = GroundLoad::Kind(kind); }
    for (float* v : {&w.load.mass, &w.load.width, &w.load.length, &w.load.gauge, &w.load.stride, &w.load.radius, &w.sink}) { uint32_t bits = std::bit_cast<uint32_t>(*v); a(bits); *v = std::bit_cast<float>(bits); }
    a(w.last.x, w.last.y, w.last.z, w.known, w.left, w.prints);
}
void stepGround(World& world, uint32_t tickRate);
void installGround(Simulation& sim);
// Height of the soft ground at a place, metres above the world's zero. False: none there.
bool groundHeight(const World& world, float x, float z, float& height);

// {"fields": [{"at": [x, y, z], "size": [w, d], "is": "snow", "depth": 0.4, "cell": 0.1, "heaps": [{"at": [x, z], "radius": 2, "height": 1}],
//    "bodies": [{"is": "clay", "at": [x, y, z], "size": [w, h, d], "cells": [6, 6, 6]}]}],
//  "loads": {"tank": {"kind": "tracks", "mass": 40000, "width": 0.5, "length": 4, "gauge": 2.5}, "ghost": {"kind": "none"}}}
// Throws std::runtime_error with the path of a bad value.
struct GroundScene {
    struct Field { GroundVolume volume; std::vector<SoftBody> bodies; };
    std::vector<Field> fields;
    std::map<std::string, GroundLoad> loads;                  // by unit type
};
GroundScene parseGround(const Json& j, const std::string& path = "ground");
void spawnGround(Simulation& sim, GroundScene& scene);

} // namespace aiverse::ground
