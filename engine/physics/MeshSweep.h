#pragma once
#include <box3d/math_functions.h>

// Two kernels of engine/fledge/mesh_sweep.fdg, which finishes the tick of Scene for meshes with meshCCD.
namespace nemi::physics {
// p and q hold the six corners of two triangles at the ends of a step. Gives which part of it they can go, 1 if they do not meet, and the axis between them.
float meshSweep(const b3Vec3* p, const b3Vec3* q, float skin, b3Vec3& axis);
// The impulse on b, which moves with `relative` against a; `ra` and `rb` are the arms, `inv...` 1 through the mass and the inertias.
b3Vec3 meshImpactImpulse(b3Vec3 relative, b3Vec3 normal, b3Vec3 ra, b3Vec3 rb, float invMass, float invA, float invB, float bounce, float friction);
}
