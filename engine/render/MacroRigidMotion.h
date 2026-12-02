#pragma once
// Depth-based motion of an exclusively owned rigid MACRO surface.
// No base-triangle depth approximation, no per-grain mesh or history.
#include "MacroTemporalStamp.h"
#include "Math3D.h"

namespace aiverse::render::macro {
constexpr uint32_t maxRigidTemporalMembers=32;
struct RigidTemporalFrame {
    TemporalStamp identity{}; // actual route/material/geometry, without world pose
    mat4 world{};
    bool certified=false;
};
inline bool finiteTemporalMatrix(const mat4& m) noexcept {
    for(float v:m.m)if(!std::isfinite(v))return false;
    return true;
}
inline bool sameTemporalTransform(const mat4& a,const mat4& b) noexcept {
    for(unsigned i=0;i<16;++i)if(a.m[i]!=b.m[i])return false;
    return true;
}
// Only proper rigid affine transforms preserve the calibrated chart metric.
// Reject scale, shear, reflection, projective and non-finite matrices.
inline bool rigidTemporalTransform(const mat4& m) noexcept {
    if(!finiteTemporalMatrix(m)||m.at(3,0)!=0.f||m.at(3,1)!=0.f||
       m.at(3,2)!=0.f||m.at(3,3)!=1.f)return false;
    const float3 x{m.at(0,0),m.at(1,0),m.at(2,0)};
    const float3 y{m.at(0,1),m.at(1,1),m.at(2,1)};
    const float3 z{m.at(0,2),m.at(1,2),m.at(2,2)};
    constexpr float e=1e-4f;
    return std::abs(dot(x,x)-1.f)<=e&&std::abs(dot(y,y)-1.f)<=e&&
        std::abs(dot(z,z)-1.f)<=e&&std::abs(dot(x,y))<=e&&
        std::abs(dot(x,z))<=e&&std::abs(dot(y,z))<=e&&
        std::abs(dot(cross(x,y),z)-1.f)<=e;
}
inline bool validRigidTemporalFrame(const RigidTemporalFrame& f) noexcept {
    return f.certified&&!f.identity.uncertain&&!f.identity.surfaceGraphMembers&&f.identity.count>0&&
        f.identity.count<=maxRigidTemporalMembers&&f.identity.count==f.identity.depthMembers&&
        rigidTemporalTransform(f.world);
}
// Current scene depth reconstructs the *actual* current displaced world
// point. The previous projection is composed with the previous object pose
// and inverse current pose. The same matrix MUST feed motion and history
// depth validation. This maps the current material point, not a second
// evaluation of the previous view-dependent relief field.
inline bool rigidMacroPreviousProjection(const RigidTemporalFrame& previous,
        const RigidTemporalFrame& current,const mat4& previousViewProjection,mat4& out) noexcept {
    if(!validRigidTemporalFrame(previous)||!validRigidTemporalFrame(current)||
       previous.identity!=current.identity||!finiteTemporalMatrix(previousViewProjection)||
       sameTemporalTransform(previous.world,current.world))return false;
    const mat4 mapped=previousViewProjection*previous.world*current.world.inverse();
    if(!finiteTemporalMatrix(mapped))return false;
    out=mapped;return true;
}
} // namespace aiverse::render::macro
