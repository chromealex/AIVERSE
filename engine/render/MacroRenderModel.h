#pragma once
// Explicit opt-in whole-surface Macro3 replacement through existing PBR ModelDraw.
// Source owns its textures; this object owns only derived geometry buffers.
// Caller retains source and this object until renderer packets and GPU reads retire.
#include "MacroSurface.h"
#include "Model.h"
#include "RenderDeviceLifetime.h"
#include <memory>

namespace aiverse::render::macro {

struct RenderBudget {
    uint32_t remainingChecks=128; // bound even rejected root checks per camera
    uint32_t remainingDraws=32;
    uint32_t remainingVertices=65536;
    uint32_t remainingIndices=393216;
    uint64_t remainingCells=65536;
    uint32_t remainingNodes=4096,remainingRegions=1024;
};

struct RenderCost {
    uint32_t vertices=0,indices=0,visitedNodes=0,regions=0;
    uint64_t cells=0;
};

// Stage 06 accepts one rigid square quad, one material, one identity node,
// a single periodic UV repeat and a square power-of-two relief tile.
// Entire outer boundary is anchored to the source plane. No partial replacement.
class ReliefRenderModel {
public:
    ReliefRenderModel()=default;
    ReliefRenderModel(const ReliefRenderModel&)=delete;
    ReliefRenderModel& operator=(const ReliefRenderModel&)=delete;
    ReliefRenderModel(ReliefRenderModel&&)=delete;
    ReliefRenderModel& operator=(ReliefRenderModel&&)=delete;
    ~ReliefRenderModel();

    // CPU only. Source must be uploaded with retained CPU geometry and must
    // have a relief tile baked from its exact current material generation.
    // Rebuild only after successful release at a safe frame boundary.
    bool prepare(const Model& source,const NormalHeightTile& tile,
                 const SurfaceBudget& budget,std::string* error=nullptr);

    // Explicit device-thread staging, not part of a draw or active pass.
    // Existing Model upload owns the buffer allocation; source images are
    // borrowed, with no second texture upload. No replacement until ready.
    bool stage(gfx::Device& device,RenderDeviceLifetime::Lease lease,
               std::string* error=nullptr);

    // Returns a borrowed candidate only when the whole quad is Macro3,
    // revision/device/texture identity is live and view budget can cover it.
    // Whole-root check only (no refinement); caller debits remainingChecks
    // before each attempt and consumes the render cost only on submission.
    const Model* select(const Model& source,const mat4& world,
                        const ViewConfig& view,const RenderBudget& budget,
                        const gfx::Device& device,RenderCost& cost) const;
    static void consume(RenderBudget& budget,const RenderCost& cost);

    // At a pre-render frame boundary after dropping all CPU packets pointing
    // to the derived model; waits for submitted GPU work if necessary.
    // False means retain this object/source and retry; never destroy on failure.
    bool release(gfx::Device& device);

    const Model* preparedModel() const noexcept {return derived_.get();}
    bool resident() const noexcept {return derived_&&derived_->vb.valid()&&derived_->ib.valid();}
private:
    bool sourceCurrent(const Model& source) const noexcept;
    const Model* source_=nullptr;
    uint64_t geometryRevision_=0,materialRevision_=0;
    gfx::BufferHandle sourceVb_{},sourceIb_{};
    std::unique_ptr<Model> derived_;
    Patch patch_;
    RenderCost cost_{};
    RenderDeviceLifetime::Lease lease_;
};

} // namespace aiverse::render::macro
