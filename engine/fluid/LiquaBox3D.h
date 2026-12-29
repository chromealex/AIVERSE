#pragma once
// Float-mode bridge between LIQUA and Box3D bodies (engine/physics/World.h): the physics engine owns the bodies,
// LIQUA reads their poses before a substep and returns the liquid's impulses after it, which gives buoyancy, drag
// and splashes pushing objects around. Box3D is float and not lockstep-deterministic, so this bridge is for the
// float numeric mode; deterministic projects drive LiquaBodyLink from their own fixed-point integrator.
#include "Liqua.h"
#include <box3d/box3d.h>
#include <vector>

namespace nemi::fluid {

struct LiquaBox3DBody {
    b3BodyId body{};
    LiquaShape shape = LiquaShape::Box;
    float halfExtents[3]{0.5f, 0.5f, 0.5f};   // metres; sphere: radius in [0]
};

template <class S>
inline BasicLiquaBody<S> liquaBodyFromBox3D(const LiquaBox3DBody& b) {
    const b3Pos pos = b3Body_GetPosition(b.body);
    const b3Quat q = b3Body_GetRotation(b.body);
    const auto n = fledge::liquidBodyFromPose<S>({pos.x, pos.y, pos.z, b.halfExtents[0], b.halfExtents[1], b.halfExtents[2], q.v.x, q.v.y, q.v.z, q.s});
    return {b.shape, n[0], n[1], {n[2], n[3], n[4]}};
}

// Before the liquid step: poses of all bridged bodies (in order) into the solver.
template <class S>
inline bool liquaSyncBox3DBodies(BasicLiquaSolver<S>& solver, const std::vector<LiquaBox3DBody>& bodies) {
    std::vector<BasicLiquaBody<S>> out;
    out.reserve(bodies.size());
    for (const auto& b : bodies) out.push_back(liquaBodyFromBox3D<S>(b));
    return solver.setBodies(out);
}

// After the liquid step: apply what the liquid did to each body.
template <class S>
inline void liquaApplyBox3DImpulses(const BasicLiquaSolver<S>& solver, const std::vector<LiquaBox3DBody>& bodies) {
    for (size_t i = 0; i < bodies.size() && i < solver.bodies().size(); ++i) {
        const auto j = solver.bodyImpulse(i), a = solver.bodyAngularImpulse(i);
        b3Body_ApplyLinearImpulseToCenter(bodies[i].body, b3Vec3{float(j.x.toDouble()), float(j.y.toDouble()), float(j.z.toDouble())}, true);
        b3Body_ApplyAngularImpulse(bodies[i].body, b3Vec3{float(a.x.toDouble()), float(a.y.toDouble()), float(a.z.toDouble())}, true);
    }
}

} // namespace nemi::fluid
