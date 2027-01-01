// Immutable GPU morph asset shared by VIVID character instances.
// Owns uploaded bind-pose positions, sparse CSR, original 60B ModelVertex
// data, and the two GPU compute programs. Does NOT own per-instance weights,
// deformation output or any skeletal animation (MotionWeave owns those).
#pragma once

#include "GpuMorph.h"
#include "GpuMorphMeshStream.h"
#include "engine/render/Model.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>

namespace nemi::vivid {

class GpuMorphSharedAsset final {
public:
    static std::shared_ptr<GpuMorphSharedAsset> create(
        gfx::Device& device, const SparseMorphLibrary& library,
        std::span<const render::ModelVertex> original,
        std::string* error = nullptr);

    ~GpuMorphSharedAsset() { release(); }
    GpuMorphSharedAsset(const GpuMorphSharedAsset&) = delete;
    GpuMorphSharedAsset& operator=(const GpuMorphSharedAsset&) = delete;
    bool ready() const noexcept { return device_; }
    gfx::Device* device() const noexcept { return device_; }
    std::size_t vertexCount() const noexcept { return card_.at(FaceCard::Count); }
    std::size_t targetCount() const noexcept { return card_.at(FaceCard::Shapes); }
    std::size_t gpuBytes() const noexcept { return gpuBytes_; }
    // All [0,1] sparse weight combinations, including accumulation slack.
    // Immutable asset-level interval, not a readback or a sampled pose.
    bool positionEnvelope(render::float3& lo,render::float3& hi) const noexcept {
        if(!positionEnvelopeValid_)return false;
        lo=positionLo_;hi=positionHi_;return true;
    }
    bool positionEnvelope(float (&box)[6]) const noexcept {
        const float all[6]={positionLo_.x,positionLo_.y,positionLo_.z,positionHi_.x,positionHi_.y,positionHi_.z};
        std::copy(all,all+6,box);
        return positionEnvelopeValid_;
    }
    // Asset-wide upper bound on nonzero-weight packed joint indices.
    std::uint32_t requiredPaletteSlots() const noexcept { return requiredPaletteSlots_; }
    const std::string& lastError() const noexcept { return error_; }

    // Borrowed: actors hold the shared_ptr until the card is done with them.
    const FaceCard& card() const noexcept { return card_; }

private:
    GpuMorphSharedAsset() = default;
    bool initialize(gfx::Device&,const SparseMorphLibrary&,
                    std::span<const render::ModelVertex>);
    void release() noexcept;

    gfx::Device* device_ = nullptr;
    FaceCard card_;
    std::size_t gpuBytes_ = 0;
    render::float3 positionLo_{},positionHi_{};
    bool positionEnvelopeValid_=false;
    std::uint32_t requiredPaletteSlots_=0;
    std::string error_;
};

} // namespace nemi::vivid
