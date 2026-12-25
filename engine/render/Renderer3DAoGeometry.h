// Opaque geometry offered to ray-traced ambient occlusion: host providers and the automatic capture of drawn sources.
#pragma once
#include "HybridAoReceiverRegion.h"
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <functional>
#include <memory>
#include <optional>

namespace aiverse::render {
class Renderer3D;

class OpaqueAoGeometry {
public:
    // Per-scene source, installed AFTER beginScene. The callback must supply
    // immutable current-world geometry, including all relevant offscreen
    // occluders and evaluated deformation. No certification from draw lists.
    using OpaqueAoGeometryProvider=std::function<bool(uint64_t,hybrid::HybridAoGeometrySnapshot&)>;
    // Mutually exclusive GPU geometry provider: returns current-submission
    // indexed streams after their deformation/streaming writes are encoded.
    using OpaqueAoGpuGeometryProvider=std::function<bool(uint64_t,hybrid::HybridAoGpuGeometrySnapshot&)>;
    bool begin(Renderer3D& r, const hybrid::HybridAoAutomaticCaptureSettings& settings);
    hybrid::HybridAoAutomaticCaptureStats stats()const;
    hybrid::HybridAoReceiverRegion receiverRegion()const noexcept;
    void cancel() noexcept;
    void addSource(Renderer3D& r, const RtSourceItem& item);
    void rejectSource() noexcept;
    bool captureActive()const;
    void captureModel(Renderer3D& r, const ModelDraw& d,bool deformableStream) noexcept;
    bool publish(Renderer3D& r, uint64_t token,hybrid::HybridAoGpuGeometrySnapshot& out);
    void reset() noexcept;
    void invalidateModels();
    void release(Renderer3D& r);
    const std::shared_ptr<hybrid::HybridAoRendererCapture>& capture() const { return automaticAoCapture_; }
    const std::shared_ptr<hybrid::HybridAoRendererCapture>& automaticAoCapture() const { return automaticAoCapture_; }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    OpaqueAoGeometryProvider opaqueAoGeometryProvider_{};
    OpaqueAoGpuGeometryProvider opaqueAoGpuGeometryProvider_{};
    std::shared_ptr<hybrid::HybridAoRendererCapture> automaticAoCapture_;
    bool automaticAoCaptureAllowed_{};
};

} // namespace aiverse::render
