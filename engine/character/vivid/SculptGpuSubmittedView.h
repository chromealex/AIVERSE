// Stage 7AW — match Renderer3D's *encoded* main-colour draw commands to
// its earlier staged source/LOD/instance view, never a VIVID-side guess.
// Only direct original-primitive draws are accepted by the GPU-ID oracle.
// ICB/MDI, pipeline failures, truncated or reordered model sources fail closed.
#pragma once
#include "SculptGpuRendererView.h"
#include <cstddef>
#include <cstdint>

namespace nemi::vivid {

enum class SculptGpuSubmittedViewReason : std::uint8_t {
    Accepted, WrongFrame, NoMainSubmission, Incomplete,
    MissingOriginalDraw, IncompatibleDraw
};

const char* sculptGpuSubmittedViewReasonText(
        SculptGpuSubmittedViewReason reason) noexcept;

struct SculptGpuSubmittedViewCheck {
    SculptGpuSubmittedViewReason reason=
        SculptGpuSubmittedViewReason::NoMainSubmission;
    bool accepted=false;
    std::size_t checkedPrimitives=0;
};

// This is strictly a *command-encoding* fact. It is NOT a framebuffer/depth
// visibility result; async GPU ID pixels and the CPU BVH continue to have
// their own independently validated frame/revision/click tokens.
SculptGpuSubmittedViewCheck validateSculptGpuSubmittedView(
        const render::Renderer3D::ModelViewProvenance& staged,
        const render::Renderer3D::ModelSubmissionProvenance& submitted,
        const render::Model& source,std::size_t selectedMesh,
        std::uint64_t expectedFrame);
// Stage 7AZ: verify both actually encoded independent actor draws
// before an ID pass borrows two separate renderer-owned 60B streams.
// This checks frame/primitive/LOD/instance provenance, not hardware
// depth or pixel visibility (which the native Metal test measures).
bool sculptGpuPairedRendererViewsAccepted(
        const render::Renderer3D::ModelViewProvenance& selectedView,
        const render::Renderer3D::ModelSubmissionProvenance& selectedEncoded,
        const render::Model& selectedModel,std::size_t selectedMesh,
        const render::Renderer3D::ModelViewProvenance& blockerView,
        const render::Renderer3D::ModelSubmissionProvenance& blockerEncoded,
        const render::Model& blockerModel,std::size_t blockerMesh,
        std::uint64_t frame);

} // namespace nemi::vivid
