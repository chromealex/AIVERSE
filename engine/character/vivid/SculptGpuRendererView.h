// Stage 7AS: validate the real Renderer3D ModelItem view/LOD selection
// before a VIVID diagnostic GPU ID pass re-renders a CPU vertex snapshot.
// A renderer-selected GPU vertex override is PROVENANCE only here: do not
// claim the CPU-expanded ID pass uses identical GPU-deformed vertex bytes.
#pragma once
#include "engine/render/Renderer3D.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::vivid {

enum class SculptGpuRendererViewReason : std::uint8_t {
    EligibleCpuSnapshot,
    WrongFrame,
    MissingModel,
    RendererUnsupportedView,
    MissingSelectedMesh,
    PrimitiveIndexMismatch,
    MultipleMeshOwners,
    InvalidMesh,
    IncompleteSelectedMesh
};

struct SculptGpuRendererViewCheck {
    SculptGpuRendererViewReason reason=
        SculptGpuRendererViewReason::MissingModel;
    // Only true if matching Renderer3D's exact pre-render selected mesh,
    // node, primitive index ranges, colour role, and source frame serial.
    bool canRenderDiagnostic=false;
    // True means Renderer3D may read a current-frame 60-byte GPU stream,
    // but the VIVID ID pass still renders CPU-reconstructed positions.
    bool gpuVertexOverridePresent=false;
    uint32_t selectedNode=UINT32_MAX;
    std::vector<std::uint32_t> otherVisibleMeshes;
};

inline const char* sculptGpuRendererViewReasonText(
        SculptGpuRendererViewReason reason) noexcept {
    switch(reason) {
        case SculptGpuRendererViewReason::EligibleCpuSnapshot:
            return "Renderer3D primitive selection matched; CPU-fed GPU diagnostic only";
        case SculptGpuRendererViewReason::WrongFrame:
            return "Renderer3D view belongs to a different frame";
        case SculptGpuRendererViewReason::MissingModel:
            return "Renderer3D did not submit the selected character model";
        case SculptGpuRendererViewReason::RendererUnsupportedView:
            return "Renderer3D chose LOD fade, GPU LOD, batch or shader vertex offset";
        case SculptGpuRendererViewReason::MissingSelectedMesh:
            return "Selected face mesh was not in the rendered colour view";
        case SculptGpuRendererViewReason::PrimitiveIndexMismatch:
            return "Renderer3D selected different primitive index ranges";
        case SculptGpuRendererViewReason::MultipleMeshOwners:
            return "Renderer3D presented ambiguous mesh instancing";
        case SculptGpuRendererViewReason::InvalidMesh:
            return "Renderer3D view referenced a missing mesh/node";
        case SculptGpuRendererViewReason::IncompleteSelectedMesh:
            return "Renderer3D omitted or duplicated a source primitive";
    }
    return "unsupported renderer view";
}

// Uses the real renderer's freshly selected ModelItem provenance. Unlike a
// parallel LOD calculator this cannot accidentally choose an unrelated LOD.
// It is still *pre*-draw candidate evidence, not GPU occlusion proof.
SculptGpuRendererViewCheck validateSculptGpuRendererView(
        const render::Renderer3D::ModelViewProvenance& view,
        const render::Model& source,std::size_t selectedMesh,
        std::uint64_t expectedFrame);
} // namespace nemi::vivid
