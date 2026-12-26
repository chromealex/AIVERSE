// Opt-in STRATA indirect command probe: requests queued per scene and submitted inside the model pass.
#pragma once
#include "ModelDraw.h"
#include "Renderer3DFwd.h"
#include <cstdint>
#include <memory>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class StrataIcbProbePass {
public:
    bool queue(Renderer3D& r, strata::StrataMetalIcbProbe& probe,
        const strata::GpuClusterCulling& selector,const strata::GpuMetadataScene& owner,
        const std::string& sourceKey,const Model& source,const strata::ModelAsset& asset,
        const strata::GpuSceneInstance& instance,const strata::GpuPassConfig& pass,
        const strata::GpuSelectionSubmission& selection,bool selectionVerified,
        bool rasterVerified,bool costVerified);
    bool prepare(Renderer3D& r);
    bool submit(Renderer3D& r, uint32_t item,int phase);
    bool itemEligible(const Renderer3D& r, uint32_t item,const strata::StrataMetalRendererRequest& request)const;
    strata::StrataMetalRendererRequest* find(uint32_t item)const;
    const std::vector<std::shared_ptr<strata::StrataMetalRendererRequest>>& strataMetalIcbRequests() const { return strataMetalIcbRequests_; }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::vector<std::shared_ptr<strata::StrataMetalRendererRequest>> strataMetalIcbRequests_;
};

} // namespace aiverse::render
