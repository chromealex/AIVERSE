// Which triangle of a person is under the pointer, found by the graphics card: the scene is drawn into one pixel of an RGBA8 picture with a
// depth, each triangle in the colour of its number, and the pixel is read some frames later. For Metal, Vulkan, native GLES3 and GL33;
// elsewhere initialize() refuses and the search of the processor (SculptPickBvh) stays the answer, which this does not replace.
// The work is done in engine/fledge/sculpt_ids.fdg.
#pragma once
#include "SculptGpuPickShaders.h"
#include "SculptGpuAlphaMask.h"
#include "SculptGpuVertexSource.h"
#include <array>
#include <cstdint>
#include <memory>
#include <vector>

namespace nemi::gfx {class DeviceDoor;}

namespace nemi::vivid {

class SculptGpuIdPass final {
public:
    struct Completed {
        SculptGpuPickRequest request{};
        std::vector<std::uint8_t> rgba; // empty when the read failed
        bool actualOverride=false; // the triangles came from the vertices of the graphics card
        bool depthValid=false; // of the depth picture, not from the processor
        float depth01=1.f;
    };
    SculptGpuIdPass();
    ~SculptGpuIdPass(); // frees nothing of the device: see shutdownAfterIdle
    SculptGpuIdPass(const SculptGpuIdPass&)=delete;
    SculptGpuIdPass& operator=(const SculptGpuIdPass&)=delete;

    // Before a frame or in one; the device is borrowed until shutdownAfterIdle.
    bool initialize(gfx::Device& device);
    bool supported() const noexcept;
    bool supportsActualGpuVertexStream() const noexcept;
    bool supportsActualGpuMaskedStream() const noexcept;
    bool pending() const noexcept;
    bool hasTargets() const noexcept;

    // The pixel of the last record(), once: false until it is here.
    bool takeCompleted(Completed& out);

    // On the thread of the device, in the frame of the request and outside of any pass; x and y count from the top left. Solid triangles and
    // `occluders`, which have no number, come first, then parts with holes in their picture, which the shader cuts out. With
    // `actualGpuSource` the corners of the person come from the vertices that the card has moved (Metal only); then up to four
    // others whose vertices it moved can hide the person. The caller has made sure that Renderer3D drew all of them that way.
    // One look at a time. False: nothing was asked, and if the device failed in the middle, supported() is false from then on.
    bool record(const render::Model& model,
                const SkinnedWeightSurface& surface,
                std::size_t authorCount,
                std::span<const std::uint32_t> authorIds,
                const render::mat4& viewProj,
                const SculptGpuPickRequest& request,
                std::span<const SculptGpuIdVertex> occluders={},
                std::span<const SculptGpuMaskBatch> maskedOccluders={},
                const SculptGpuVertexSource* actualGpuSource=nullptr,
                bool captureDepth=false,
                const SculptGpuVertexSource* gpuMaskOccluder=nullptr,
                std::span<const SculptGpuVertexSource> gpuMaskOccluders={});

    // Between frames. False when the card may still use what is here: then all of it stays.
    bool shutdownAfterIdle();

private:
    std::unique_ptr<gfx::DeviceDoor> door_;
    std::array<std::int64_t,320> row_{}; // see sculpt_ids.fdg
    std::vector<SculptGpuIdVertex> vertices_;
    SculptGpuPickRequest request_{};
    bool fromGpu_=false;
};

} // namespace nemi::vivid
