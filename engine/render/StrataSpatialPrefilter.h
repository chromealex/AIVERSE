#pragma once
#include "engine/spatial/GpuMortonBvhBuild.h"
#include "engine/spatial/GpuWideBvhQuery.h"
#include "engine/spatial/GpuCandidateMask.h"
#include "engine/spatial/GpuMortonMaintenance.h"
#include "engine/spatial/MortonSnapshotPolicy.h"
#include <array>
namespace nemi::render::strata {

// Explicit diagnostic-only borrowed inputs. The source owner must certify
// one conservative world AABB for every original instance ordinal, enclosing
// ALL selectable cluster bounds, including fallback ranges, with numerical
// guard for legacy object-to-clip evaluation. The supplied inward frustum
// must conservatively contain the legacy [-w,w] clip volume in that same
// coordinate frame. Do not certify near-plane-tightened or stale bounds.
// Also certify valid complete resident metadata: skipped instances do not
// exercise STRATA's traversal validation. No CPU readback or auto route.
struct SpatialDiagnosticInput {
    gfx::BufferHandle metadata{};
    spatial::GpuMortonBuffers build{};
    gfx::BufferHandle indices{},counters{},mask{};
    spatial::GpuBounds domain{};
    spatial::GpuQueryParams query{};
    uint64_t frameSerial=0,topologyRevision=0;
    uint64_t maxLogicalBytes=0,maxBuildWork=0;
    bool certified=false;
    // Opt-in persistent mode. Default zero stamp retains one-shot behavior.
    // The owner supplies complete bounds/dirty uploads and must keep every
    // retained build handle and inverse immutable between submissions.
    spatial::MortonSnapshotUpdate persistent{};
    gfx::BufferHandle inverse{},dirtyOrdinals{},dirtyFlags{};
    // Explicit independent storage slot; zero preserves Stage 21 behavior.
    uint32_t storageSlot=0;
    // Metal/Vulkan diagnostic-only exact verification of negative mask decisions.
    bool verifyNegativeMask=false;
    std::array<gfx::BufferHandle,12> handles()const{
        return {build.source,build.keysA,build.keysB,build.leaves,build.entries,
                build.nodes,indices,counters,mask,inverse,dirtyOrdinals,dirtyFlags};
    }
};
// Memory that a tree over the boxes of `plan` may take, for once or to stay (engine/fledge/strata_mask.fdg).
uint64_t spatialDiagnosticLogicalBytes(const spatial::MortonBvhPlan& plan);
uint64_t spatialPersistentLogicalBytes(const spatial::MortonBvhPlan& plan);
} // namespace nemi::render::strata
