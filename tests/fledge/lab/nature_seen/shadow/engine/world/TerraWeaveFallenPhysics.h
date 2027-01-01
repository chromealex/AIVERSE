#pragma once
#include "engine/world/TerraWeaveRootEvents.h"
#include "box3d/math_functions.h"
#include "../../lab_log.h"
#include <map>
#define Scene SceneLab
#define FallenPlantPhysics FallenPlantPhysicsLab
#define TerraWeaveForestScene TerraWeaveForestSceneLab
namespace nemi::physics {
using BodyHandle = uint32_t; constexpr BodyHandle kNoBody = 0;
inline float part(uint32_t h, int k) { return float(h) * 0.25f + float(k) * 1.5f; }
struct Scene {
    std::map<uint32_t, bool> live; std::uint64_t now = 0;
    bool valid(uint32_t h) const { auto i = live.find(h); return i != live.end() && i->second; }
    std::uint64_t tick() const { return now; }
    b3Vec3 position(uint32_t h) const { return {part(h, 0), part(h, 1), part(h, 2)}; }
    b3Quat rotation(uint32_t h) const { return h & 1 ? b3Quat{{0.6f, 0, 0}, 0.8f} : b3Quat{{0, 0, 0}, 1}; }
    b3Vec3 linearVelocity(uint32_t h) const { return {part(h, 3), part(h, 4), part(h, 5)}; }
    b3Vec3 angularVelocity(uint32_t h) const { return {part(h, 6), part(h, 7), part(h, 8)}; }
    bool setTransform(uint32_t h, b3Vec3 p, b3Quat q) { lab::tag(20); lab::whole(h); for (float v : {p.x, p.y, p.z, q.v.x, q.v.y, q.v.z, q.s}) lab::f(v); return h % 11 != 0; }
    bool setLinearVelocity(uint32_t, b3Vec3 p) { for (float v : {p.x, p.y, p.z}) lab::f(v); return true; }
    bool setAngularVelocity(uint32_t, b3Vec3 p) { for (float v : {p.x, p.y, p.z}) lab::f(v); return true; }
};
}
namespace nemi::terraweave {
struct FallenPlantBodySpec {};
struct ForestTreeIdentity { uint64_t key; uint32_t species; };
struct TerraWeaveForestScene { bool removeTree(ForestTreeIdentity t) { lab::tag(23); lab::whole(t.species); lab::raw(t.key, 8); return true; } };
struct FallenPlantPhysics {
    physics::Scene* scene; std::map<AnchoredPlantId, uint32_t> at; uint32_t last = 0;
    uint32_t body(AnchoredPlantId id) const { auto i = at.find(id); return i == at.end() ? 0 : i->second; }
    uint32_t spawn(const PlantFallEvent& e, FallenPlantBodySpec, TerraWeaveForestScene*) {
        lab::tag(21); lab::whole(e.id.speciesId); lab::raw(e.id.key, 8); lab::whole(int(e.habit)); lab::raw(e.xCm, 8); lab::raw(e.zCm, 8);
        for (std::int64_t v : {std::int64_t(e.plantedHeightCm), std::int64_t(e.fallDirectionXPermille), std::int64_t(e.fallDirectionZPermille), std::int64_t(e.supportPermille), std::int64_t(e.exposedCm)}) lab::whole(v);
        lab::raw(e.sourceSoilRevision, 8); lab::raw(e.tick, 8);
        if (const auto h = body(e.id); h && scene->valid(h)) return h;
        ++last; if (last % 7 == 0) throw std::length_error("full"); if (last % 5 == 0) return 0;
        at[e.id] = last; scene->live[last] = true; return last;
    }
    bool erase(AnchoredPlantId id, TerraWeaveForestScene*, bool stands) { lab::tag(22); lab::whole(id.speciesId); lab::raw(id.key, 8); lab::tag(stands); auto i = at.find(id); if (i == at.end()) return false; scene->live.erase(i->second); at.erase(i); return true; }
};
}
