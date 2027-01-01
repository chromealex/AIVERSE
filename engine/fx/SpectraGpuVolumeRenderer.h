// Volumes of gas and of shapes between the camera and a scene, over engine/fledge/volume_pictures.fdg. On the thread of the device, which
// outlives the renderer and the gas.
#pragma once
#include "SpectraGpuVolumeGrid.h"
#include "FxLiveAppearance.h"
#include "SpectraFunctionalBatch.h"
#include "engine/compute/Pipeline.h"
#include "engine/render/Renderer3D.h"
#include <array>

namespace nemi::spectra::volume {
struct PointLight {
    float3 position{}, color{1, 1, 1};
    float radius = 5, intensity = 1;
    bool valid() const;
};
struct RenderSettings {
    uint32_t steps = 64, shadowSteps = 4;
    float maxDistance = 1000, ambient = .4f, shadowDistance = 30, anisotropy = .2f;
    std::vector<PointLight> pointLights;
    float scatterFill = 0;          // how much bright smoke fills its shadows
    uint32_t adaptiveHotWeight = 0; // 0: even steps, 1..8: more of them where shapes glow
    functional::ScreenQualityPolicy screenQuality{};
    uint32_t batchMinPrimarySteps = 1; // the times leave at least that many to several effects in one box
    bool batchTileCulling = false;
    bool spatialFunctionCulling = false;      // where the cells of the box save more than they cost
    bool forceSpatialFunctionCulling = false; // or always
    bool filteredContinuousLod = false;       // between two details from 1 to 3
    bool filteredFirstTransition = false;     // and between 0 and 1
    // Of this effect in this view, kept by the caller.
    functional::ScreenQualityState* screenQualityState = nullptr;
    functional::TimingQualityPolicy timingQuality{};
    uint64_t timingQualityKey = 0; // of this effect in this view; 0: no times
    bool valid() const;
};
bool supportsVolumeRender(const gfx::Device& device);
// Tints how a volume shines. False, and `out` as it was, if a number is not right or the size is to change: that belongs to the simulation.
bool composeLiveVolumeMaterial(const Material& base, const fx::LiveFxAppearance& value, Material& out) noexcept;

// Call after the opaque pass and before tone mapping. What comes back is a picture of the renderer, good on this device until the next one;
// no picture, and an error, if it could not be drawn. Nothing waits for the card.
class GpuVolumeRenderer final {
public:
    GpuVolumeRenderer() = default;
    GpuVolumeRenderer(const GpuVolumeRenderer&) = delete;
    GpuVolumeRenderer& operator=(const GpuVolumeRenderer&) = delete;
    ~GpuVolumeRenderer() { shutdown(); }
    const std::string& error() const { return error_; }
    size_t allocatedBytes() const { return size_t(row_[8] + row_[9]); }
    uint64_t functionalUploads() const { return uint64_t(row_[10]); }
    uint64_t functionalBusyRejects() const { return uint64_t(row_[11]); } // frames that found no free buffer
    uint64_t dispatches() const { return uint64_t(row_[12]); }
    void releaseTimingQuality(uint64_t key);
    void shutdown();

    gfx::TextureHandle draw(gfx::Device& device, GpuGasGrid& grid, const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth,
                            const Material& material, const RenderSettings& settings = {}, render::float3 emberTint = {1, 1, 1});
    gfx::TextureHandle drawFunctional(gfx::Device& device, const functional::Definition& definition, float seconds, uint32_t detail,
                                      const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material,
                                      const RenderSettings& settings = {});
    // Shapes in a gas: both add to the light and the smoke of one ray. The gas stays as it is.
    gfx::TextureHandle drawHybrid(gfx::Device& device, GpuGasGrid& grid, const functional::Definition& definition, float seconds, uint32_t detail,
                                  const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material,
                                  const RenderSettings& settings = {}, const functional::HybridSettings& hybrid = {}) {
        return drawHybridContinuous(device, grid, definition, seconds, float(detail), frame, scene, depth, material, settings, hybrid);
    }
    gfx::TextureHandle drawHybridContinuous(gfx::Device& device, GpuGasGrid& grid, const functional::Definition& definition, float seconds, float level,
                                            const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material,
                                            const RenderSettings& settings = {}, const functional::HybridSettings& hybrid = {});
    // Several effects in one box, with one material and one light, each with its own time and detail.
    gfx::TextureHandle drawFunctionalBatch(gfx::Device& device, const functional::BatchSource* sources, size_t count, const render::PostFrame& frame,
                                           gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material, const RenderSettings& settings = {});

private:
    struct Call;
    gfx::TextureHandle shapes(gfx::Device& device, const functional::Definition& definition, float seconds, float level, const render::PostFrame& frame,
                              gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material, const RenderSettings& settings,
                              const GpuVolumeView* gas, const functional::HybridSettings& hybrid);

    gfx::Device* device_ = nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::array<int64_t, 32> row_{};        // of volume_pictures.fdg
    std::array<int64_t, 8 * 22> views_{};  // of volume_times.fdg
    std::string error_;
};
} // namespace nemi::spectra::volume
