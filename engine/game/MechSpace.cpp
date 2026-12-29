// agent-mech stage 5, SP: free 3D flight on flat maps: units with "altitude" keep their
// own height inside [min, max], climb / dive to the altitude of their move orders (the command point's y), and
// weapons / sight ranges to and from them are measured in 3D. The 2D movement (paths, avoidance) is unchanged.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

Real GameCore::mechContact3D(Simulation& sim, Entity a, Entity b) {
    World& w = sim.world();
    const Vec3 pa = w.get<Transform>(a).pos, pb = w.get<Transform>(b).pos;
    const UnitType& A = rules_->types[w.get<Unit>(a).type];
    const UnitType& B = rules_->types[w.get<Unit>(b).type];
    Real flatDist;
    if (B.structure && w.has<Footprint>(b)) {
        auto& f = w.get<Footprint>(b);
        Real px = fxClamp(pa.x, Real::fromInt(f.x), Real::fromInt(f.x + f.w));
        Real pz = fxClamp(pa.z, Real::fromInt(f.y), Real::fromInt(f.y + f.h));
        flatDist = Vec2{pa.x - px, pa.z - pz}.length();
    } else {
        flatDist = (pa - pb).xz().length();
    }
    const Real dy = pa.y - pb.y;
    const Real d3 = fxSqrt(flatDist * flatDist + dy * dy);
    return fxMax(d3 - A.radius - (B.structure ? Real{} : B.radius), Real{});
}

} // namespace nemi::game
