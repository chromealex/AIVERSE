// TerraWeave BranchLOD: local structural mesh detail, not whole-tree decimation.
// Every branch keeps a stable parent and bound; the existing Renderer3D can
// select its own MeshDef::lods per branch based on projected screen size.
// Cosmetic render geometry only; never substitute for authoritative collision.
#pragma once
#include "engine/world/TerraWeaveArborMesh.h"
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace nemi::terraweave {

enum class BranchDetail : uint8_t { Full = 0, Reduced = 1, Minimal = 2 };

// An individual structural branch and only its leaf clusters. Geometry stays
// in tree-local centimetres so the original branch hierarchy remains stable.
// Full: radialSegments (default 8), every leaf and crossed cards.
// Reduced: 4-6 sides, roughly half of the local leaf clusters.
// Minimal: 3 sides + one local leaf cluster as a single alpha-card plane.
// The trunk is never culled. A whole-tree billboard is a separate far-tier.
ArborMesh buildArborBranchMesh(const TreeSkeleton& tree,
                               size_t branchIndex, BranchDetail detail,
                               ArborMeshSettings base = {8, true});

} // namespace nemi::terraweave
