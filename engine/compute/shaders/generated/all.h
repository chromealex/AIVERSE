// Made by tools/fledge/shaders.py. Do not edit. All kernels, for tests.
#pragma once
#include "engine/compute/shaders/generated/box_rotations.h"
#include "engine/compute/shaders/generated/convex_hull.h"
#include "engine/compute/shaders/generated/convex_pairs.h"
#include "engine/compute/shaders/generated/cube_sphere.h"
#include "engine/compute/shaders/generated/delaunay_fan.h"
#include "engine/compute/shaders/generated/geodesic_sphere.h"
#include "engine/compute/shaders/generated/heat.h"
#include "engine/compute/shaders/generated/level_grid.h"
#include "engine/compute/shaders/generated/liqua.h"
#include "engine/compute/shaders/generated/liqua_flip.h"
#include "engine/compute/shaders/generated/liqua_flood.h"
#include "engine/compute/shaders/generated/liqua_lattice.h"
#include "engine/compute/shaders/generated/loose_tree.h"
#include "engine/compute/shaders/generated/mesh_distance.h"
#include "engine/compute/shaders/generated/mesh_voxels.h"
#include "engine/compute/shaders/generated/nav_funnel.h"
#include "engine/compute/shaders/generated/near_points.h"
#include "engine/compute/shaders/generated/occluders.h"
#include "engine/compute/shaders/generated/orca.h"
#include "engine/compute/shaders/generated/polaris.h"
#include "engine/compute/shaders/generated/portals.h"
#include "engine/compute/shaders/generated/resonance.h"
#include "engine/compute/shaders/generated/sdf_bvh.h"
#include "engine/compute/shaders/generated/shadow_casters.h"
#include "engine/compute/shaders/generated/shape_cast.h"
#include "engine/compute/shaders/generated/soft_ground.h"
#include "engine/compute/shaders/generated/sphere_index.h"
#include "engine/compute/shaders/generated/sphere_levels.h"
#include "engine/compute/shaders/generated/sphere_lines.h"
#include "engine/compute/shaders/generated/sphere_route.h"
#include "engine/compute/shaders/generated/splats.h"
#include "engine/compute/shaders/generated/swept_boxes.h"
#include "engine/compute/shaders/generated/umbra.h"
#include "engine/compute/shaders/generated/voxel_tree.h"
#include <vector>

namespace nemi::compute {

struct NamedKernel {
    const char* name;
    Kernel kernel;
};

inline std::vector<NamedKernel> allKernels([[maybe_unused]] bool exact) {
    return {
        {"box_rotations depths", box_rotations::depths()},
        {"box_rotations turns", box_rotations::turns()},
        {"convex_hull sides", convex_hull::sides()},
        {"convex_pairs pairs", convex_pairs::pairs()},
        {"cube_sphere cells", cube_sphere::cells()},
        {"delaunay_fan fans", delaunay_fan::fans()},
        {"geodesic_sphere cells", geodesic_sphere::cells()},
        {"heat temperatures", heat::temperatures()},
        {"heat exchange", heat::exchange()},
        {"level_grid query", level_grid::query()},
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
        {"loose_tree query", loose_tree::query()},
        {"mesh_distance bake", mesh_distance::bake()},
        {"mesh_distance sampleAt", mesh_distance::sampleAt()},
        {"mesh_voxels voxels", mesh_voxels::voxels()},
        {"nav_funnel corners", nav_funnel::corners()},
        {"near_points nearest", near_points::nearest()},
        {"occluders project", occluders::project()},
        {"occluders corners", occluders::corners()},
        {"occluders resolve", occluders::resolve()},
        {"orca velocities", orca::velocities()},
        {"polaris pairForces", polaris::pairForces(exact)},
        {"portals seen", portals::seen()},
        {"resonance levels", resonance::levels(exact)},
        {"sdf_bvh query", sdf_bvh::query()},
        {"shadow_casters casters", shadow_casters::casters()},
        {"shape_cast firstHits", shape_cast::firstHits()},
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
        {"swept_boxes contacts", swept_boxes::contacts()},
        {"umbra shadows", umbra::shadows(exact)},
        {"voxel_tree rays", voxel_tree::rays()},
    };
}

} // namespace nemi::compute
