// VIVID cross-RHI CPU fallback for GLES3/WebGL2 and non-compute devices.
// Keeps the same full ModelVertex override contract as GPU Actor Stream.
#pragma once
#include "FaceShapeBinding.h"
#include "SparseMorph.h"
#include "engine/render/Renderer3D.h"
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nemi::vivid {
class CpuActorStream {
public:
    bool initialize(gfx::Device& device,const render::Model& model,
                    const SparseMorphLibrary& morphs,
                    std::span<const render::ModelVertex> base);
    // Once per presentation frame. Some GLES3/WebGL2 devices have no frame
    // serial: it is checked where the backend advertises one.
    bool dispatch(const FaceFrame& face,const FaceShapeBinding& binding,
                  float influence=1.0f);
    bool attach(render::ModelDraw& draw) const noexcept;
    bool shutdownAfterIdle();
    bool ready() const noexcept {return device_&&model_&&morphs_&&buffer_.valid();}
    const std::string& lastError() const noexcept{return error_;}
private:
    friend class HumanRetirementQueue;
    // Called ONLY by a completed GPU token or explicit idle barrier.
    void releaseAfterGpuCompletion() noexcept;
    gfx::Device* device_=nullptr;
    const render::Model* model_=nullptr;
    std::unique_ptr<const SparseMorphLibrary> morphs_;
    gfx::BufferHandle buffer_{};
    std::vector<render::ModelVertex> base_,output_;
    std::vector<MorphVertex> originalMorph_,currentMorph_;
    std::vector<float> weights_;
    std::uint64_t lastFrame_=0;
    bool hasOutput_=false;
    std::string error_;
};
} // namespace nemi::vivid
