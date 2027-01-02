// Made by tools/fledge/shaders.py. Do not edit. All kernels, for tests.
#pragma once
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "engine/compute/shaders/generated/ao_trace.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "engine/compute/shaders/generated/block_textures.h"
#include "engine/compute/shaders/generated/bounced_light.h"
#include "engine/compute/shaders/generated/box_rotations.h"
#include "engine/compute/shaders/generated/brick_field.h"
#include "engine/compute/shaders/generated/brick_paths.h"
#include "engine/compute/shaders/generated/candidate_mask.h"
#include "engine/compute/shaders/generated/caves.h"
#include "engine/compute/shaders/generated/cell_fields.h"
#include "engine/compute/shaders/generated/cell_search.h"
#include "engine/compute/shaders/generated/circles.h"
#include "engine/compute/shaders/generated/cloth.h"
#include "engine/compute/shaders/generated/convex_hull.h"
#include "engine/compute/shaders/generated/convex_pairs.h"
#include "engine/compute/shaders/generated/corridor.h"
#include "engine/compute/shaders/generated/cube_sphere.h"
#include "engine/compute/shaders/generated/debris.h"
#include "engine/compute/shaders/generated/delaunay_fan.h"
#include "engine/compute/shaders/generated/dents.h"
#include "engine/compute/shaders/generated/depth_copy.h"
#include "engine/compute/shaders/generated/depth_levels.h"
#include "engine/compute/shaders/generated/depth_pyramid.h"
#include "engine/compute/shaders/generated/emitter.h"
#include "engine/compute/shaders/generated/emitter_code.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "engine/compute/shaders/generated/field_sparse.h"
#include "engine/compute/shaders/generated/field_trace.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/flat_vision.h"
#include "engine/compute/shaders/generated/fracture_cells.h"
#include "engine/compute/shaders/generated/fur.h"
#include "engine/compute/shaders/generated/gas.h"
#include "engine/compute/shaders/generated/geodesic_sphere.h"
#include "engine/compute/shaders/generated/graph_field.h"
#include "engine/compute/shaders/generated/grid_field.h"
#include "engine/compute/shaders/generated/grid_paths.h"
#include "engine/compute/shaders/generated/grid_planner.h"
#include "engine/compute/shaders/generated/grid_query.h"
#include "engine/compute/shaders/generated/groups.h"
#include "engine/compute/shaders/generated/heat.h"
#include "engine/compute/shaders/generated/joint_sweep.h"
#include "engine/compute/shaders/generated/jump_flood.h"
#include "engine/compute/shaders/generated/kept_query.h"
#include "engine/compute/shaders/generated/level_grid.h"
#include "engine/compute/shaders/generated/light_baker.h"
#include "engine/compute/shaders/generated/light_clusters.h"
#include "engine/compute/shaders/generated/liqua.h"
#include "engine/compute/shaders/generated/liqua_flip.h"
#include "engine/compute/shaders/generated/liqua_flood.h"
#include "engine/compute/shaders/generated/liqua_lattice.h"
#include "engine/compute/shaders/generated/liqua_surface.h"
#include "engine/compute/shaders/generated/load_paths.h"
#include "engine/compute/shaders/generated/loose_tree.h"
#include "engine/compute/shaders/generated/luma_denoise.h"
#include "engine/compute/shaders/generated/luma_direct.h"
#include "engine/compute/shaders/generated/luma_rays.h"
#include "engine/compute/shaders/generated/macro_screen.h"
#include "engine/compute/shaders/generated/map_distance.h"
#include "engine/compute/shaders/generated/map_noise.h"
#include "engine/compute/shaders/generated/mesh_distance.h"
#include "engine/compute/shaders/generated/mesh_points.h"
#include "engine/compute/shaders/generated/mesh_voxels.h"
#include "engine/compute/shaders/generated/mixed_filter.h"
#include "engine/compute/shaders/generated/mixed_probes.h"
#include "engine/compute/shaders/generated/mixed_rays.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "engine/compute/shaders/generated/mixed_surface.h"
#include "engine/compute/shaders/generated/morton_tree.h"
#include "engine/compute/shaders/generated/motion.h"
#include "engine/compute/shaders/generated/motion_capture.h"
#include "engine/compute/shaders/generated/nav_funnel.h"
#include "engine/compute/shaders/generated/nav_layers.h"
#include "engine/compute/shaders/generated/near_points.h"
#include "engine/compute/shaders/generated/neighbour_grid.h"
#include "engine/compute/shaders/generated/neural.h"
#include "engine/compute/shaders/generated/noise.h"
#include "engine/compute/shaders/generated/note_voices.h"
#include "engine/compute/shaders/generated/occluders.h"
#include "engine/compute/shaders/generated/orca.h"
#include "engine/compute/shaders/generated/outline.h"
#include "engine/compute/shaders/generated/packed_bvh.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/compute/shaders/generated/parts.h"
#include "engine/compute/shaders/generated/picture_match.h"
#include "engine/compute/shaders/generated/ploc_tree.h"
#include "engine/compute/shaders/generated/polaris.h"
#include "engine/compute/shaders/generated/portals.h"
#include "engine/compute/shaders/generated/pose_image.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "engine/compute/shaders/generated/puff_order.h"
#include "engine/compute/shaders/generated/radix_sort.h"
#include "engine/compute/shaders/generated/ray_boxes.h"
#include "engine/compute/shaders/generated/ray_casters.h"
#include "engine/compute/shaders/generated/ray_view.h"
#include "engine/compute/shaders/generated/resonance.h"
#include "engine/compute/shaders/generated/ripples.h"
#include "engine/compute/shaders/generated/rt_deform.h"
#include "engine/compute/shaders/generated/rt_denoise.h"
#include "engine/compute/shaders/generated/scene_draws.h"
#include "engine/compute/shaders/generated/scene_occlusion.h"
#include "engine/compute/shaders/generated/sculpt.h"
#include "engine/compute/shaders/generated/sdf_bvh.h"
#include "engine/compute/shaders/generated/shadow_casters.h"
#include "engine/compute/shaders/generated/shape_cast.h"
#include "engine/compute/shaders/generated/shape_field.h"
#include "engine/compute/shaders/generated/sky_light.h"
#include "engine/compute/shaders/generated/soft_ground.h"
#include "engine/compute/shaders/generated/sparse_paths.h"
#include "engine/compute/shaders/generated/speech.h"
#include "engine/compute/shaders/generated/sphere_index.h"
#include "engine/compute/shaders/generated/sphere_levels.h"
#include "engine/compute/shaders/generated/sphere_lines.h"
#include "engine/compute/shaders/generated/sphere_route.h"
#include "engine/compute/shaders/generated/splat_view.h"
#include "engine/compute/shaders/generated/splats.h"
#include "engine/compute/shaders/generated/strata_select.h"
#include "engine/compute/shaders/generated/swept_boxes.h"
#include "engine/compute/shaders/generated/terrain_brush.h"
#include "engine/compute/shaders/generated/texture_baker.h"
#include "engine/compute/shaders/generated/triangle_pairs.h"
#include "engine/compute/shaders/generated/umbra.h"
#include "engine/compute/shaders/generated/video_colors.h"
#include "engine/compute/shaders/generated/vivid.h"
#include "engine/compute/shaders/generated/voice_noise.h"
#include "engine/compute/shaders/generated/volume.h"
#include "engine/compute/shaders/generated/volume_mesh.h"
#include "engine/compute/shaders/generated/volume_paths.h"
#include "engine/compute/shaders/generated/volume_view.h"
#include "engine/compute/shaders/generated/voxel_tree.h"
#include "engine/compute/shaders/generated/wide_query.h"
#include <vector>

namespace nemi::compute {

struct NamedKernel {
    const char* name;
    Kernel kernel;
};

inline std::vector<NamedKernel> allKernels([[maybe_unused]] bool exact) {
    return {
        {"ao_hardware indexTriangles", ao_hardware::indexTriangles()},
        {"ao_hardware allRight", ao_hardware::allRight()},
        {"ao_hardware shorter", ao_hardware::shorter()},
        {"ao_hardware compare", ao_hardware::compare()},
        {"ao_hardware decisions", ao_hardware::decisions()},
        {"ao_hardware answers", ao_hardware::answers()},
        {"ao_screen ask", ao_screen::ask()},
        {"ao_screen spread", ao_screen::spread()},
        {"ao_screen sums", ao_screen::sums()},
        {"ao_screen shares", ao_screen::shares()},
        {"ao_screen moved", ao_screen::moved()},
        {"ao_screen poseBoxes", ao_screen::poseBoxes()},
        {"ao_screen steady", ao_screen::steady()},
        {"ao_screen apply", ao_screen::apply()},
        {"ao_trace trace", ao_trace::trace()},
        {"ao_trace traceCopies", ao_trace::traceCopies()},
        {"ao_trace traceHoles", ao_trace::traceHoles()},
        {"ao_trace traceCopiesHoles", ao_trace::traceCopiesHoles()},
        {"ao_trace traceThrough", ao_trace::traceThrough()},
        {"ao_trace traceCopiesThrough", ao_trace::traceCopiesThrough()},
        {"ao_trace traceHint", ao_trace::traceHint()},
        {"ao_tree gather", ao_tree::gather()},
        {"ao_tree gatherHoles", ao_tree::gatherHoles()},
        {"ao_tree boxes", ao_tree::boxes()},
        {"ao_tree keys", ao_tree::keys()},
        {"ao_tree merge", ao_tree::merge()},
        {"ao_tree placePairs", ao_tree::placePairs()},
        {"ao_tree numbers", ao_tree::numbers()},
        {"ao_tree placeNumbers", ao_tree::placeNumbers()},
        {"ao_tree copies", ao_tree::copies()},
        {"ao_tree quality", ao_tree::quality()},
        {"ao_tree joins", ao_tree::joins()},
        {"block_textures packBlocks", block_textures::packBlocks()},
        {"block_textures halve", block_textures::halve()},
        {"bounced_light bounce", bounced_light::bounce()},
        {"box_rotations depths", box_rotations::depths()},
        {"box_rotations turns", box_rotations::turns()},
        {"brick_field sweep", brick_field::sweep()},
        {"brick_field directions", brick_field::directions()},
        {"brick_paths costsWithin", brick_paths::costsWithin()},
        {"brick_paths search", brick_paths::search()},
        {"candidate_mask mark", candidate_mask::mark()},
        {"caves atPoints", caves::atPoints()},
        {"caves onGrid", caves::onGrid()},
        {"caves count", caves::count()},
        {"caves crossedEdges", caves::crossedEdges()},
        {"caves vertices", caves::vertices()},
        {"caves triangles", caves::triangles()},
        {"cell_fields rowDistances", cell_fields::rowDistances()},
        {"cell_fields columnDistances", cell_fields::columnDistances()},
        {"cell_fields joinSides", cell_fields::joinSides()},
        {"cell_fields spreadBegin", cell_fields::spreadBegin()},
        {"cell_fields spread", cell_fields::spread()},
        {"cell_fields volumeBegin", cell_fields::volumeBegin()},
        {"cell_fields volumePlant", cell_fields::volumePlant()},
        {"cell_fields volumeStep", cell_fields::volumeStep()},
        {"cell_search search", cell_search::search()},
        {"cell_search descend", cell_search::descend()},
        {"circles points", circles::points()},
        {"circles lines", circles::lines()},
        {"circles crossings", circles::crossings()},
        {"circles arcs", circles::arcs()},
        {"cloth cloth", cloth::cloth()},
        {"convex_hull sides", convex_hull::sides()},
        {"convex_pairs pairs", convex_pairs::pairs()},
        {"corridor rays", corridor::rays()},
        {"corridor cutCorners", corridor::cutCorners()},
        {"corridor steer", corridor::steer()},
        {"cube_sphere cells", cube_sphere::cells()},
        {"debris moveBodies", debris::moveBodies()},
        {"debris meet", debris::meet()},
        {"debris settle", debris::settle()},
        {"delaunay_fan fans", delaunay_fan::fans()},
        {"dents pushPoints", dents::pushPoints()},
        {"depth_copy depthCopy", depth_copy::depthCopy()},
        {"depth_levels farthest", depth_levels::farthest()},
        {"depth_levels nearestAndFarthest", depth_levels::nearestAndFarthest()},
        {"depth_pyramid build", depth_pyramid::build()},
        {"depth_pyramid query", depth_pyramid::query()},
        {"emitter admit", emitter::admit()},
        {"emitter givePlaces", emitter::givePlaces()},
        {"emitter birth", emitter::birth()},
        {"emitter stepSparks", emitter::stepSparks()},
        {"emitter gatherLiving", emitter::gatherLiving()},
        {"emitter kill", emitter::kill()},
        {"emitter killSource", emitter::killSource()},
        {"emitter grow", emitter::grow()},
        {"emitter command", emitter::command()},
        {"emitter draw", emitter::draw()},
        {"emitter packRows", emitter::packRows()},
        {"emitter packLists", emitter::packLists()},
        {"emitter_code runAlone", emitter_code::runAlone()},
        {"field_make distances", field_make::distances()},
        {"field_make distancesTree", field_make::distancesTree()},
        {"field_make carve", field_make::carve()},
        {"field_make terrain", field_make::terrain()},
        {"field_make planet", field_make::planet()},
        {"field_make planetRegion", field_make::planetRegion()},
        {"field_make join", field_make::join()},
        {"field_sparse trace", field_sparse::trace()},
        {"field_sparse traceWaiting", field_sparse::traceWaiting()},
        {"field_trace traceLevels", field_trace::traceLevels()},
        {"field_trace traceVolume", field_trace::traceVolume()},
        {"field_trace surface", field_trace::surface()},
        {"field_trace answers", field_trace::answers()},
        {"field_words packValues", field_words::packValues()},
        {"field_words packWithFacts", field_words::packWithFacts()},
        {"field_words facts", field_words::facts()},
        {"field_words pairFacts", field_words::pairFacts()},
        {"field_words packSigned", field_words::packSigned()},
        {"field_words publish", field_words::publish()},
        {"field_words publishSigned", field_words::publishSigned()},
        {"flat_query query", flat_query::query()},
        {"flat_query reset", flat_query::reset()},
        {"flat_vision see", flat_vision::see()},
        {"fracture_cells label", fracture_cells::label()},
        {"fracture_cells measure", fracture_cells::measure()},
        {"fur undercoat", fur::undercoat()},
        {"gas flow", gas::flow()},
        {"gas fromParticles", gas::fromParticles()},
        {"gas toParticles", gas::toParticles()},
        {"geodesic_sphere cells", geodesic_sphere::cells()},
        {"graph_field clear", graph_field::clear()},
        {"graph_field plant", graph_field::plant()},
        {"graph_field sweep", graph_field::sweep()},
        {"graph_field follow", graph_field::follow()},
        {"grid_field clear", grid_field::clear()},
        {"grid_field plant", grid_field::plant()},
        {"grid_field sweep", grid_field::sweep()},
        {"grid_field directions", grid_field::directions()},
        {"grid_field clusterClear", grid_field::clusterClear()},
        {"grid_field clusterSweep", grid_field::clusterSweep()},
        {"grid_paths aStar", grid_paths::aStar()},
        {"grid_paths anyAngle", grid_paths::anyAngle()},
        {"grid_paths leap", grid_paths::leap()},
        {"grid_paths bothEnds", grid_paths::bothEnds()},
        {"grid_paths pull", grid_paths::pull()},
        {"grid_planner begin", grid_planner::begin()},
        {"grid_planner change", grid_planner::change()},
        {"grid_planner search", grid_planner::search()},
        {"grid_planner follow", grid_planner::follow()},
        {"grid_query query", grid_query::query()},
        {"groups flock", groups::flock()},
        {"groups slots", groups::slots()},
        {"groups conflicts", groups::conflicts()},
        {"heat temperatures", heat::temperatures()},
        {"heat exchange", heat::exchange()},
        {"joint_sweep sweep", joint_sweep::sweep()},
        {"jump_flood clear", jump_flood::clear()},
        {"jump_flood plant", jump_flood::plant()},
        {"jump_flood jump", jump_flood::jump()},
        {"jump_flood distances", jump_flood::distances()},
        {"kept_query update", kept_query::update()},
        {"kept_query compact", kept_query::compact()},
        {"level_grid query", level_grid::query()},
        {"light_baker bake", light_baker::bake()},
        {"light_clusters assign", light_clusters::assign()},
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
        {"liqua_surface amount", liqua_surface::amount()},
        {"liqua_surface triangles", liqua_surface::triangles()},
        {"liqua_surface toDraw", liqua_surface::toDraw()},
        {"load_paths damage", load_paths::damage()},
        {"load_paths begin", load_paths::begin()},
        {"load_paths nextLayer", load_paths::nextLayer()},
        {"load_paths findBelow", load_paths::findBelow()},
        {"load_paths passDown", load_paths::passDown()},
        {"load_paths shareDown", load_paths::shareDown()},
        {"load_paths bending", load_paths::bending()},
        {"loose_tree query", loose_tree::query()},
        {"luma_denoise denoise", luma_denoise::denoise()},
        {"luma_denoise denoiseShaded", luma_denoise::denoiseShaded()},
        {"luma_direct direct", luma_direct::direct()},
        {"luma_direct directShaded", luma_direct::directShaded()},
        {"luma_direct directShadedStatus", luma_direct::directShadedStatus()},
        {"luma_direct directAlpha", luma_direct::directAlpha()},
        {"luma_direct directAlphaStatus", luma_direct::directAlphaStatus()},
        {"luma_direct directRelief", luma_direct::directRelief()},
        {"luma_direct directReliefStatus", luma_direct::directReliefStatus()},
        {"luma_direct directTerrain", luma_direct::directTerrain()},
        {"luma_direct directTerrainStatus", luma_direct::directTerrainStatus()},
        {"luma_direct directMaps", luma_direct::directMaps()},
        {"luma_direct directMapsCounted", luma_direct::directMapsCounted()},
        {"luma_direct directShadedMaps", luma_direct::directShadedMaps()},
        {"luma_direct directShadedMapsCounted", luma_direct::directShadedMapsCounted()},
        {"luma_rays distances", luma_rays::distances()},
        {"luma_rays distancesAlpha", luma_rays::distancesAlpha()},
        {"luma_rays distancesRelief", luma_rays::distancesRelief()},
        {"luma_rays distancesReliefStatus", luma_rays::distancesReliefStatus()},
        {"luma_rays distancesTerrain", luma_rays::distancesTerrain()},
        {"luma_rays distancesTerrainStatus", luma_rays::distancesTerrainStatus()},
        {"macro_screen evaluate", macro_screen::evaluate()},
        {"macro_screen resolve", macro_screen::resolve()},
        {"macro_screen capture", macro_screen::capture()},
        {"macro_screen compose", macro_screen::compose()},
        {"macro_screen feather", macro_screen::feather()},
        {"map_distance begin", map_distance::begin()},
        {"map_distance relax", map_distance::relax()},
        {"map_noise noise", map_noise::noise()},
        {"mesh_distance bake", mesh_distance::bake()},
        {"mesh_distance sampleAt", mesh_distance::sampleAt()},
        {"mesh_points smoothPoints", mesh_points::smoothPoints()},
        {"mesh_points movePoints", mesh_points::movePoints()},
        {"mesh_voxels voxels", mesh_voxels::voxels()},
        {"mixed_filter steady", mixed_filter::steady()},
        {"mixed_filter smoothed", mixed_filter::smoothed()},
        {"mixed_filter larger", mixed_filter::larger()},
        {"mixed_probes fromProbes", mixed_probes::fromProbes()},
        {"mixed_probes fallsFromProbes", mixed_probes::fallsFromProbes()},
        {"mixed_probes intoProbes", mixed_probes::intoProbes()},
        {"mixed_probes found", mixed_probes::found()},
        {"mixed_rays fuse", mixed_rays::fuse()},
        {"mixed_rays oneDistance", mixed_rays::oneDistance()},
        {"mixed_rays hardwareAnswers", mixed_rays::hardwareAnswers()},
        {"mixed_rays lightOf", mixed_rays::lightOf()},
        {"mixed_rays contacts", mixed_rays::contacts()},
        {"mixed_rays softContacts", mixed_rays::softContacts()},
        {"mixed_rays sentOn", mixed_rays::sentOn()},
        {"mixed_screen march", mixed_screen::march()},
        {"mixed_screen screenRays", mixed_screen::screenRays()},
        {"mixed_screen screenRaysKept", mixed_screen::screenRaysKept()},
        {"mixed_screen colours", mixed_screen::colours()},
        {"mixed_screen enlarge", mixed_screen::enlarge()},
        {"mixed_screen compose", mixed_screen::compose()},
        {"mixed_screen composeGuided", mixed_screen::composeGuided()},
        {"mixed_screen placeLevel", mixed_screen::placeLevel()},
        {"mixed_screen makeLevel", mixed_screen::makeLevel()},
        {"mixed_screen unanswered", mixed_screen::unanswered()},
        {"mixed_screen groupsOf", mixed_screen::groupsOf()},
        {"mixed_screen noAnswers", mixed_screen::noAnswers()},
        {"mixed_screen putAnswers", mixed_screen::putAnswers()},
        {"mixed_surface nearest", mixed_surface::nearest()},
        {"mixed_surface places", mixed_surface::places()},
        {"mixed_surface materialsOf", mixed_surface::materialsOf()},
        {"mixed_surface surfaces", mixed_surface::surfaces()},
        {"mixed_surface darken", mixed_surface::darken()},
        {"mixed_surface mirrorRays", mixed_surface::mirrorRays()},
        {"mixed_surface mirrorInputs", mixed_surface::mirrorInputs()},
        {"mixed_surface mirrorLight", mixed_surface::mirrorLight()},
        {"mixed_surface mirrorInto", mixed_surface::mirrorInto()},
        {"mixed_surface pagesOf", mixed_surface::pagesOf()},
        {"mixed_surface texels", mixed_surface::texels()},
        {"mixed_surface layerTexels", mixed_surface::layerTexels()},
        {"morton_tree keys", morton_tree::keys()},
        {"morton_tree mergeRuns", morton_tree::mergeRuns()},
        {"morton_tree place", morton_tree::place()},
        {"morton_tree leaves", morton_tree::leaves()},
        {"morton_tree trees", morton_tree::trees()},
        {"morton_tree invert", morton_tree::invert()},
        {"morton_tree clear", morton_tree::clear()},
        {"morton_tree mark", morton_tree::mark()},
        {"morton_tree updateLeaves", morton_tree::updateLeaves()},
        {"morton_tree updateTrees", morton_tree::updateTrees()},
        {"morton_tree packNodes", morton_tree::packNodes()},
        {"motion evaluate", motion::evaluate()},
        {"motion_capture smoothPoints", motion_capture::smoothPoints()},
        {"motion_capture evenBones", motion_capture::evenBones()},
        {"motion_capture pictureScale", motion_capture::pictureScale()},
        {"motion_capture solve", motion_capture::solve()},
        {"motion_capture fingers", motion_capture::fingers()},
        {"motion_capture face", motion_capture::face()},
        {"motion_capture smoothFace", motion_capture::smoothFace()},
        {"motion_capture keepFeet", motion_capture::keepFeet()},
        {"nav_funnel corners", nav_funnel::corners()},
        {"nav_layers solids", nav_layers::solids()},
        {"nav_layers filterFloors", nav_layers::filterFloors()},
        {"nav_layers floors", nav_layers::floors()},
        {"nav_layers connect", nav_layers::connect()},
        {"nav_layers erodeBegin", nav_layers::erodeBegin()},
        {"nav_layers erode", nav_layers::erode()},
        {"nav_layers erodeEnd", nav_layers::erodeEnd()},
        {"nav_layers regionsBegin", nav_layers::regionsBegin()},
        {"nav_layers regions", nav_layers::regions()},
        {"nav_layers sidesBegin", nav_layers::sidesBegin()},
        {"nav_layers sidesJump", nav_layers::sidesJump()},
        {"nav_layers simplify", nav_layers::simplify()},
        {"near_points nearest", near_points::nearest()},
        {"neighbour_grid keys", neighbour_grid::keys()},
        {"neighbour_grid clear", neighbour_grid::clear()},
        {"neighbour_grid findRanges", neighbour_grid::findRanges()},
        {"neighbour_grid neighbours", neighbour_grid::neighbours()},
        {"neighbour_grid nearest", neighbour_grid::nearest()},
        {"neural pointwise", neural::pointwise()},
        {"neural matrices", neural::matrices()},
        {"neural convolution", neural::convolution()},
        {"neural convolutionBack", neural::convolutionBack()},
        {"neural pool", neural::pool()},
        {"neural measureRows", neural::measureRows()},
        {"neural scaleRows", neural::scaleRows()},
        {"neural reduce", neural::reduce()},
        {"neural copy", neural::copy()},
        {"neural gather", neural::gather()},
        {"neural pad", neural::pad()},
        {"neural resize", neural::resize()},
        {"neural longMemory", neural::longMemory()},
        {"neural gated", neural::gated()},
        {"neural quantize", neural::quantize()},
        {"neural matricesOfBytes", neural::matricesOfBytes()},
        {"neural convolutionOfBytes", neural::convolutionOfBytes()},
        {"neural gatherEach", neural::gatherEach()},
        {"neural gatherRows", neural::gatherRows()},
        {"neural scatterRows", neural::scatterRows()},
        {"neural runningSum", neural::runningSum()},
        {"neural placesNotZero", neural::placesNotZero()},
        {"neural noise", neural::noise()},
        {"noise onPlane", noise::onPlane()},
        {"noise inSpace", noise::inSpace()},
        {"note_voices render", note_voices::render()},
        {"occluders project", occluders::project()},
        {"occluders corners", occluders::corners()},
        {"occluders resolve", occluders::resolve()},
        {"orca velocities", orca::velocities()},
        {"outline rings", outline::rings()},
        {"packed_bvh firstHits", packed_bvh::firstHits()},
        {"particles moveToImage", particles::moveToImage()},
        {"particles moveToBuffer", particles::moveToBuffer()},
        {"particles packSeen", particles::packSeen()},
        {"particles sortByDepth", particles::sortByDepth()},
        {"parts make", parts::make()},
        {"picture_match draw", picture_match::draw()},
        {"picture_match mask", picture_match::mask()},
        {"picture_match compare", picture_match::compare()},
        {"ploc_tree keys", ploc_tree::keys()},
        {"ploc_tree begin", ploc_tree::begin()},
        {"ploc_tree findNearest", ploc_tree::findNearest()},
        {"ploc_tree flags", ploc_tree::flags()},
        {"ploc_tree join", ploc_tree::join()},
        {"ploc_tree count", ploc_tree::count()},
        {"ploc_tree finish", ploc_tree::finish()},
        {"ploc_tree flatten", ploc_tree::flatten()},
        {"ploc_tree updateLeaves", ploc_tree::updateLeaves()},
        {"ploc_tree updateRound", ploc_tree::updateRound()},
        {"polaris pairForces", polaris::pairForces(exact)},
        {"portals seen", portals::seen()},
        {"pose_image crop", pose_image::crop()},
        {"pose_image peaks", pose_image::peaks()},
        {"pose_image lines", pose_image::lines()},
        {"probe_lamps fromLamps", probe_lamps::fromLamps()},
        {"probe_lamps fromNearLamps", probe_lamps::fromNearLamps()},
        {"probe_lamps shadowRays", probe_lamps::shadowRays()},
        {"probe_lamps beforeShadows", probe_lamps::beforeShadows()},
        {"probe_lamps shadows", probe_lamps::shadows()},
        {"probe_lamps sumUp", probe_lamps::sumUp()},
        {"probe_lamps addSums", probe_lamps::addSums()},
        {"probe_lamps publish", probe_lamps::publish()},
        {"probe_lamps surfacesOf", probe_lamps::surfacesOf()},
        {"probe_light sendRays", probe_light::sendRays()},
        {"probe_light evidence", probe_light::evidence()},
        {"probe_light hitQueries", probe_light::hitQueries()},
        {"probe_light lightBack", probe_light::lightBack()},
        {"probe_light intoLight", probe_light::intoLight()},
        {"probe_light intoDistances", probe_light::intoDistances()},
        {"probe_light blend", probe_light::blend()},
        {"probe_light scroll", probe_light::scroll()},
        {"probe_light ask", probe_light::ask()},
        {"probe_light twoGrids", probe_light::twoGrids()},
        {"probe_light pixelQueries", probe_light::pixelQueries()},
        {"probe_light receivers", probe_light::receivers()},
        {"probe_light changes", probe_light::changes()},
        {"puff_order sortPuffs", puff_order::sortPuffs()},
        {"radix_sort count", radix_sort::count()},
        {"radix_sort scan", radix_sort::scan()},
        {"radix_sort add", radix_sort::add()},
        {"radix_sort scatter", radix_sort::scatter()},
        {"ray_boxes firstHits", ray_boxes::firstHits()},
        {"ray_casters fromVertices", ray_casters::fromVertices()},
        {"ray_casters scan", ray_casters::scan()},
        {"ray_casters fromClusters", ray_casters::fromClusters()},
        {"ray_casters refit", ray_casters::refit()},
        {"ray_view view", ray_view::view()},
        {"resonance levels", resonance::levels(exact)},
        {"ripples seen", ripples::seen()},
        {"ripples nearest", ripples::nearest()},
        {"rt_deform bend", rt_deform::bend()},
        {"rt_deform bendChecked", rt_deform::bendChecked()},
        {"rt_denoise overFrames", rt_denoise::overFrames()},
        {"rt_denoise overNeighbours", rt_denoise::overNeighbours()},
        {"rt_denoise enlarge", rt_denoise::enlarge()},
        {"scene_draws choose", scene_draws::choose()},
        {"scene_draws seen", scene_draws::seen()},
        {"scene_draws runs", scene_draws::runs()},
        {"scene_occlusion split", scene_occlusion::split()},
        {"scene_occlusion splitPacked", scene_occlusion::splitPacked()},
        {"sculpt touch", sculpt::touch()},
        {"sdf_bvh query", sdf_bvh::query()},
        {"shadow_casters casters", shadow_casters::casters()},
        {"shape_cast firstHits", shape_cast::firstHits()},
        {"shape_field valuesAt", shape_field::valuesAt()},
        {"sky_light allBands", sky_light::allBands()},
        {"soft_ground slide", soft_ground::slide()},
        {"sparse_paths search", sparse_paths::search()},
        {"sparse_paths line", sparse_paths::line()},
        {"speech render", speech::render()},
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
        {"splat_view projectSplats", splat_view::projectSplats()},
        {"splat_view putInOrder", splat_view::putInOrder()},
        {"splats light", splats::light()},
        {"splats cells", splats::cells()},
        {"strata_select selectClusters", strata_select::selectClusters()},
        {"strata_select clear", strata_select::clear()},
        {"strata_select finish", strata_select::finish()},
        {"strata_select encode", strata_select::encode()},
        {"swept_boxes contacts", swept_boxes::contacts()},
        {"terrain_brush measure", terrain_brush::measure()},
        {"terrain_brush sculpt", terrain_brush::sculpt()},
        {"terrain_brush keep", terrain_brush::keep()},
        {"terrain_brush paint", terrain_brush::paint()},
        {"texture_baker look", texture_baker::look()},
        {"texture_baker wear", texture_baker::wear()},
        {"triangle_pairs separate", triangle_pairs::separate()},
        {"triangle_pairs meet", triangle_pairs::meet()},
        {"triangle_pairs bounce", triangle_pairs::bounce()},
        {"umbra shadows", umbra::shadows(exact)},
        {"video_colors toRgba", video_colors::toRgba()},
        {"video_colors toBrightness", video_colors::toBrightness()},
        {"video_colors toColours", video_colors::toColours()},
        {"video_colors halve", video_colors::halve()},
        {"vivid morph", vivid::morph()},
        {"vivid packVertices", vivid::packVertices()},
        {"vivid sculptCorners", vivid::sculptCorners()},
        {"vivid sculptMaskedCorners", vivid::sculptMaskedCorners()},
        {"voice_noise gains", voice_noise::gains()},
        {"volume press", volume::press()},
        {"volume_mesh samplesOf", volume_mesh::samplesOf()},
        {"volume_mesh vertices", volume_mesh::vertices()},
        {"volume_paths search", volume_paths::search()},
        {"volume_view gas", volume_view::gas()},
        {"volume_view shapes", volume_view::shapes()},
        {"volume_view manyShapes", volume_view::manyShapes()},
        {"volume_view shapesInGas", volume_view::shapesInGas()},
        {"voxel_tree rays", voxel_tree::rays()},
        {"wide_query query", wide_query::query()},
    };
}

} // namespace nemi::compute
