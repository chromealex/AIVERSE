// Stage 7AQ: fail-closed selection compatibility for the experimental ID
// pass. Renderer3D remains the only owner of actual LOD/culling decisions.
// Until the GPU ID path consumes its exact visible mesh/LOD records, a
// Model with authored LOD chains cannot be claimed pixel-parity eligible.
#pragma once
#include "engine/render/Model.h"
#include <cstddef>
#include <cstdint>

namespace nemi::vivid {

enum class SculptGpuPickEligibility : std::uint8_t {
    Eligible, InvalidMesh, MissingOwner, AmbiguousOwner,
    AuthoredLodSelection, InvalidSceneMesh
};

// The normal Renderer3D colour pass may select an alternate authored LOD or
// apply LOD fade; the ID pass draws only the base model mesh, and even other
// occluder LODs could differ. So no mesh of a node may have LODs.
SculptGpuPickEligibility sculptGpuPickEligibility(
        const render::Model& model,std::size_t selectedMesh) noexcept;
const char* sculptGpuPickEligibilityReason(
        SculptGpuPickEligibility value) noexcept;
} // namespace nemi::vivid
