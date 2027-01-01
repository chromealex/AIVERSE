#pragma once
// Shared GPU geometry pool eligibility for rigid models; usable by any game
// or asset importer before upload. Never caches camera/LOD/material decisions.
#include "Model.h"
#include <cstdint>

namespace nemi::render {

// CPU-only, read-only diagnostic. No geometry page or GPU handle is allocated.
enum class RigidGeometryPoolBlock : uint8_t {
    None = 0, ClusterGeometry, Skin, AnimationClips, MaterialVariants,
    MorphTexture, DeformableMesh, RigidLodsDisabled, InvalidLodReference,
    MorphPrimitive, JointPalette, PrimitiveVariant
};

inline const char* rigidGeometryPoolBlockName(RigidGeometryPoolBlock reason) {
    switch (reason) {
    case RigidGeometryPoolBlock::None: return "eligible rigid geometry";
    case RigidGeometryPoolBlock::ClusterGeometry: return "streamed/cluster geometry";
    case RigidGeometryPoolBlock::Skin: return "skinned geometry";
    case RigidGeometryPoolBlock::AnimationClips: return "authored animation clips";
    case RigidGeometryPoolBlock::MaterialVariants: return "authored material variants";
    case RigidGeometryPoolBlock::MorphTexture: return "morph texture";
    case RigidGeometryPoolBlock::DeformableMesh: return "deformable mesh";
    case RigidGeometryPoolBlock::RigidLodsDisabled: return "rigid LOD pooling disabled";
    case RigidGeometryPoolBlock::InvalidLodReference: return "invalid rigid LOD reference/threshold";
    case RigidGeometryPoolBlock::MorphPrimitive: return "morph target primitive";
    case RigidGeometryPoolBlock::JointPalette: return "skinned primitive joint palette";
    case RigidGeometryPoolBlock::PrimitiveVariant: return "primitive material variants";
    }
    return "unknown geometry pool exclusion";
}

// Always conservative: authored clips, skins, morphs, clusters and variants
// still require dedicated buffers. Rigid LODs only change indexed triangles
// inside the original immutable GPU geometry. Renderer3D continues to select
// visibility/LOD and check every material/MDI submission independently.
// engine/fledge/pool_page.fdg.
RigidGeometryPoolBlock rigidGeometryPoolBlock(const Model& model, bool allowRigidLods);

inline bool rigidGeometryPoolCandidate(const Model& model, bool allowRigidLods) {
    return rigidGeometryPoolBlock(model, allowRigidLods) == RigidGeometryPoolBlock::None;
}

} // namespace nemi::render
