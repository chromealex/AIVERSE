// NEREID: universal ECS cascade/waterfall geometry and pure CPU presentation mesh.
// Fixed-point source is game-independent; floating vertex generation never
// writes to authoritative water bodies, physics or network checksums.
#pragma once
#include "NereidGeometry.h"
#include "engine/world/fledge/WaterSheet.h"
#include "engine/sim/Simulation.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::lib::nereid {

struct WaterCascadePoint {
    Vec3 position{};
    Real halfWidth=1_fx;
};
struct WaterCascadeComponent {
    // Each pair forms a descending ribbon; horizontal shelves are allowed.
    std::vector<WaterCascadePoint> points;
    Vec2 widthAxis{1_fx,0_fx}; // world X/Z ribbon width direction
    Real foam=Real::fromRatio(3,5); // 0..1
    Real speed=6_fx;                  // optical flow hint, metres/second
    bool enabled=true;
};
// Optional authoritative linkage from a cascade Entity to upstream and
// downstream water-body Entities. Rendering resolves their current surface
// levels, but never changes the ECS cascade geometry or water body.
struct WaterCascadeConnectionsComponent {
    Entity inlet=kNullEntity;
    Entity outlet=kNullEntity;
    Real transitionLength=2_fx;
    bool enabled=true;
};
// An optional, separately versioned join policy. Keeps existing v1
// WaterCascadeConnectionsComponent archives compatible.
struct WaterCascadeJoinPolicyComponent {
    Real widthBlend=1_fx; // blend authored cascade width to linked bank
    bool requireFootprint=true;
};
// The source of truth for velocities stays in WaterBody + the linked
// water cascade. This optional policy only changes WaterSample.flow near
// a cascade mouth, NOT WaterBody.flow, velocity integration or water mass.
struct WaterCascadeFlowPolicyComponent {
    Real radius=8_fx;                 // mouth influence X/Z metres
    Real blend=Real::fromRatio(3,4); // 0..1 local flow matching
    Real speedLimit=30_fx;            // max resulting outflow m/s
    bool enabled=true;
};
inline void io(Archive& a,WaterCascadeFlowPolicyComponent& p) {
    a(p.radius,p.blend,p.speedLimit,p.enabled);
}

inline void io(Archive& a,WaterCascadeJoinPolicyComponent& p) {
    a(p.widthBlend,p.requireFootprint);
}
inline void io(Archive& a,WaterCascadeConnectionsComponent& c) {
    a(c.inlet,c.outlet,c.transitionLength,c.enabled);
}
inline constexpr size_t kMaxWaterCascadePoints=128;
inline std::span<const Real> cascadeNumbers(const WaterCascadeComponent& c) {
    static_assert(sizeof(WaterCascadePoint)==4*sizeof(Real));
    return {reinterpret_cast<const Real*>(c.points.data()),c.points.size()*4};
}
inline bool validWaterCascade(const WaterCascadeComponent& c) {
    return c.enabled && WaterMath::goodFall(cascadeNumbers(c),c.widthAxis.x,c.widthAxis.y,c.foam,c.speed);
}

// Strictly presentation-side vertex layout. A separate RHI upload layer
// converts this to MeshBuilder without adding any game dependency.
struct WaterCascadeVertex {
    float x=0,y=0,z=0,nx=0,ny=0,nz=1,foam=0,u=0,v=0;
};
struct WaterCascadeMesh {
    std::vector<WaterCascadeVertex> vertices;
    std::vector<uint32_t> indices;
    bool empty()const{return indices.empty();}
};
struct WaterCascadeMeshOptions {
    double originX=0,originY=0,originZ=0;
    uint8_t stepsPerSegment=4; // 1..16
    float uvScale=0.1f;
    uint32_t maxVertices=8192;
};

inline WaterCascadeMesh buildWaterCascadeMesh(
        const WaterCascadeComponent& cascade,
        WaterCascadeMeshOptions options={}) {
    WaterCascadeMesh out;
    if(!validWaterCascade(cascade) ||
       options.stepsPerSegment<1 || options.stepsPerSegment>16 ||
       options.maxVertices<8 || options.maxVertices>65536 ||
       !std::isfinite(options.uvScale) || options.uvScale<=0 ||
       !std::isfinite(options.originX) ||
       !std::isfinite(options.originY) ||
       !std::isfinite(options.originZ))return out;
    if((cascade.points.size()-1)*options.stepsPerSegment>options.maxVertices/8)return out;
    std::vector<double> points;
    points.reserve(4*cascade.points.size());
    for(const auto& p:cascade.points)
        for(const Real v:{p.position.x,p.position.y,p.position.z,p.halfWidth})points.push_back(v.toDouble());
    fledge::waterFall(points,{cascade.widthAxis.x.toDouble(),cascade.widthAxis.y.toDouble(),cascade.foam.toDouble(),
        options.originX,options.originY,options.originZ,int32_t(options.stepsPerSegment),options.uvScale},out);
    return out;
}
inline void io(Archive& a,WaterCascadePoint& p) {
    a(p.position,p.halfWidth);
}
inline void io(Archive& a,WaterCascadeComponent& c) {
    a(c.widthAxis.x,c.widthAxis.y,c.foam,c.speed,c.enabled);
    const uint32_t count=a.count(c.points.size());
    if(count>kMaxWaterCascadePoints){a.fail();return;}
    if(!a.writing())c.points.assign(count,{});
    for(uint32_t i=0;i<count && a.ok();++i)a(c.points[i]);
}
inline void registerNereidCascadePersistence(Simulation& sim) {
    sim.registerPersistentComponent<WaterCascadeComponent>("nereid.cascade",1);
    sim.registerPersistentComponent<WaterCascadeConnectionsComponent>(
        "nereid.cascade_connections",1);
    sim.registerPersistentComponent<WaterCascadeJoinPolicyComponent>(
        "nereid.cascade_join_policy",1);
    sim.registerPersistentComponent<WaterCascadeFlowPolicyComponent>(
        "nereid.cascade_flow_policy",1);
}
} // namespace nemi::lib::nereid
