#pragma once
// Depth-based motion of an exclusively owned rigid MACRO surface.
// No base-triangle depth approximation, no per-grain mesh or history.
#include "MacroTemporalStamp.h"
#include "Math3D.h"

namespace nemi::render::macro {
constexpr uint32_t maxRigidTemporalMembers=32;
struct RigidTemporalFrame {
    TemporalStamp identity{}; // actual route/material/geometry, without world pose
    mat4 world{};
    bool certified=false;
};
inline bool sameTemporalTransform(const mat4& a,const mat4& b) noexcept {
    for(unsigned i=0;i<16;++i)if(a.m[i]!=b.m[i])return false;
    return true;
}
// Only proper rigid affine transforms preserve the calibrated chart metric.
// Reject scale, shear, reflection, projective and non-finite matrices.
bool rigidTemporalTransform(const mat4& m) noexcept;
bool validRigidTemporalFrame(const RigidTemporalFrame& f) noexcept;
// Current scene depth reconstructs the *actual* current displaced world
// point. The previous projection is composed with the previous object pose
// and inverse current pose. The same matrix MUST feed motion and history
// depth validation. This maps the current material point, not a second
// evaluation of the previous view-dependent relief field.
bool rigidMacroPreviousProjection(const RigidTemporalFrame& previous,
        const RigidTemporalFrame& current,const mat4& previousViewProjection,mat4& out) noexcept;
} // namespace nemi::render::macro
