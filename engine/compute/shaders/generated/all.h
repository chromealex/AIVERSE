// Made by tools/fledge/shaders.py. Do not edit. All kernels, for tests.
#pragma once
#include "engine/compute/shaders/generated/convex_hull.h"
#include "engine/compute/shaders/generated/cube_sphere.h"
#include "engine/compute/shaders/generated/geodesic_sphere.h"
#include "engine/compute/shaders/generated/heat.h"
#include "engine/compute/shaders/generated/liqua.h"
#include "engine/compute/shaders/generated/liqua_flip.h"
#include "engine/compute/shaders/generated/liqua_flood.h"
#include "engine/compute/shaders/generated/liqua_lattice.h"
#include "engine/compute/shaders/generated/mesh_voxels.h"
#include "engine/compute/shaders/generated/nav_funnel.h"
#include "engine/compute/shaders/generated/orca.h"
#include "engine/compute/shaders/generated/polaris.h"
#include "engine/compute/shaders/generated/resonance.h"
#include "engine/compute/shaders/generated/sdf_bvh.h"
#include "engine/compute/shaders/generated/soft_ground.h"
#include "engine/compute/shaders/generated/sphere_index.h"
#include "engine/compute/shaders/generated/sphere_levels.h"
#include "engine/compute/shaders/generated/sphere_lines.h"
#include "engine/compute/shaders/generated/sphere_route.h"
#include "engine/compute/shaders/generated/splats.h"
#include "engine/compute/shaders/generated/umbra.h"
#include <vector>

namespace nemi::compute {

struct NamedKernel {
    const char* name;
    Kernel kernel;
};

inline std::vector<NamedKernel> allKernels([[maybe_unused]] bool exact) {
    return {
        {"convex_hull sides", convex_hull::sides()},
        {"cube_sphere cells", cube_sphere::cells()},
        {"geodesic_sphere cells", geodesic_sphere::cells()},
        {"heat temperatures", heat::temperatures()},
        {"heat exchange", heat::exchange()},
        {"liqua predict", liqua::predict(exact)},
        {"liqua pressure", liqua::pressure(exact)},
        {"liqua correct", liqua::correct(exact)},
        {"liqua apply", liqua::apply(exact)},
        {"liqua velocity", liqua::velocity(exact)},
        {"liqua viscosity", liqua::viscosity(exact)},
        {"liqua heat", liqua::heat(exact)},
        {"liqua settle", liqua::settle(exact)},
        {"liqua clear", liqua::clear(exact)},
        {"liqua bodies", liqua::bodies(exact)},
        {"liqua_flip gather", liqua_flip::gather(exact)},
        {"liqua_flip relax", liqua_flip::relax(exact)},
        {"liqua_flip advance", liqua_flip::advance(exact)},
        {"liqua_flood inside", liqua_flood::inside(exact)},
        {"liqua_lattice flow", liqua_lattice::flow(exact)},
        {"liqua_lattice smoke", liqua_lattice::smoke(exact)},
        {"mesh_voxels voxels", mesh_voxels::voxels()},
        {"nav_funnel corners", nav_funnel::corners()},
        {"orca velocities", orca::velocities()},
        {"polaris pairForces", polaris::pairForces(exact)},
        {"resonance levels", resonance::levels(exact)},
        {"sdf_bvh query", sdf_bvh::query()},
        {"soft_ground slide", soft_ground::slide()},
        {"sphere_index within", sphere_index::within()},
        {"sphere_index nearest", sphere_index::nearest()},
        {"sphere_levels aggregate", sphere_levels::aggregate()},
        {"sphere_levels dilate", sphere_levels::dilate()},
        {"sphere_levels mask", sphere_levels::mask()},
        {"sphere_lines lineCube", sphere_lines::lineCube()},
        {"sphere_lines lineGeodesic", sphere_lines::lineGeodesic()},
        {"sphere_route places", sphere_route::places()},
        {"sphere_route walkCube", sphere_route::walkCube()},
        {"sphere_route walkGeodesic", sphere_route::walkGeodesic()},
        {"splats light", splats::light()},
        {"splats cells", splats::cells()},
        {"umbra shadows", umbra::shadows(exact)},
    };
}

} // namespace nemi::compute
