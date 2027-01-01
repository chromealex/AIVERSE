#pragma once
// ArborMeshSettings as Fledge takes them. Only for the .cpp files here.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveArborMesh.h"

namespace nemi::fledge::detail {
inline Look treeLook(const terraweave::ArborMeshSettings& s) {
    const auto whole = [](uint32_t n) { return int32_t(std::min<uint32_t>(n, uint32_t(kMost))); };
    Look l{};
    l.sides = whole(s.radialSegments); l.planes = whole(s.leafPlanes); l.rings = whole(s.longitudinalSegments);
    l.curve_rings = whole(s.curveSegments); l.sprays = whole(s.sprayPairs); l.cover = whole(s.leafCoveragePermille);
    l.bent = whole(s.limbCurvaturePermille); l.dead = whole(s.deadwoodPermille); l.droop = s.sprayDroop;
    l.two_sided = s.doubleSidedLeaves; l.needles = s.naturalConifer; l.compact = s.compactConifer; l.broad = s.naturalBroadleaf;
    l.flare = s.trunkFlare; l.leader = s.includeLeader; l.roots = s.organicRootFlare; l.curved = s.organicBranches;
    return l;
}
// What a level of detail changes of them (tree_model.fdg).
inline terraweave::ArborMeshSettings cutTo(terraweave::ArborMeshSettings s, const Look& l) {
    s.radialSegments = uint32_t(l.sides); s.leafPlanes = uint32_t(l.planes); s.longitudinalSegments = uint32_t(l.rings); s.sprayPairs = uint32_t(l.sprays);
    s.doubleSidedLeaves = l.two_sided; s.trunkFlare = l.flare; s.includeLeader = l.leader;
    return s;
}
} // namespace nemi::fledge::detail
