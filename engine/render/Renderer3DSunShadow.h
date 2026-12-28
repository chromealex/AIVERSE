// Sun shadow maps of the forward renderer: the fitted main map, the far cascade, their precision settings and the
// comparison sampler lit shaders bind.
#pragma once
#include "Math3D.h"
#include "RenderSettings.h"
#include "SunShadowFit.h"
#include "../gfx/Gfx.h"
#include <cstdint>

namespace aiverse::render {
class Renderer3D;

class SunShadowMapPass {
public:
    // Scoped capture override: one shared light frustum for every face of a
    // cubemap (or any view set) so shadows meet at the face seams.
    struct ShadowBoundsState { bool set=false; float3 lo{}, hi{}; };
    bool setPrecision(float lateralMetres,float nearMetres,float farMetres,float biasTexels,float maxFilterTexels=0.f);
    bool setFit(Renderer3D& r, const SunShadowFit& fit);
    bool setCascade(Renderer3D& r, float farRadius, int size = 4096);
    void bind(Renderer3D& r, int slot);
    bool mobileSingleCompare(const Renderer3D& r) const;
    void fit(Renderer3D& r, const Camera3D& cam, float aspect);
    void fitFar(Renderer3D& r, const Camera3D& cam);
    void render(Renderer3D& r);   // Renderer3DShadows.cpp: the sun shadow map pass of render()
    void renderFar(Renderer3D& r);
    const mat4& lightViewProj() const { return lightViewProj_; }
    const ShadowQuality& quality() const { return quality_; }
    float shadowExtent() const { return shadowExtent_; }
    gfx::TextureHandle shadowMap() const { return shadowMap_; }
    int shadowSize() const { return shadowSize_; }
    float shadowTexelWorld() const { return shadowTexelWorld_; }
    void setLightViewProj(const mat4& value) { lightViewProj_ = value; }
    void setShadowExtent(float value) { shadowExtent_ = value; }
    void setShadowTexelWorld(float value) { shadowTexelWorld_ = value; }
    bool hasShadowBounds() const { return hasShadowBounds_; }
    bool hwShadowCompare() const { return hwShadowCompare_; }
    float shadowNormalBiasTexels() const { return shadowNormalBiasTexels_; }
    void shutdown(Renderer3D& r);

private:
    friend class Renderer3D;   // the frame schedule and the public API
    gfx::TextureHandle shadowMap_;
    int shadowSize_ = 0;
    int highShadowSize_ = 2048;
    float shadowTexelWorld_ = 0.05f;   // world size of one shadow-map texel
    float shadowExtent_ = 50.0f;       // world size covered by the shadow map
    gfx::TextureHandle farShadowMap_;   // far sun cascade (setSunShadowCascade), slot kSunFarShadowSlot
    int farShadowSize_ = 0;
    float farShadowRadius_ = 0.0f, farShadowTexelWorld_ = 1.0f, farShadowDepthRange_ = 1.0f;
    bool farShadowActive_ = false, farRenderThisFrame_ = false, farSampleValid_ = false;
    int farRefreshFrames_ = 1, farFramesSince_ = 0;
    mat4 farLightViewProj_;   // fitted this frame (caster culling, the next far render)
    mat4 farSampleViewProj_;  // the matrix the far map was last rendered with (what the shaders read)
    float farSampleTexel_ = 1.0f, farSampleDepthRange_ = 1.0f;
    float3 farSampleSunDir_{};
    float shadowLateralPadding_=2.f,shadowNearPadding_=40.f,shadowFarPadding_=10.f;
    float shadowNormalBiasTexels_=1.5f;
    float shadowMaxFilterTexels_=0.f;   // setShadowPrecision: 0 = world-unit radius only
    bool hasShadowBounds_ = false;
    float3 shadowBoundsMin_{}, shadowBoundsMax_{};
    ShadowQuality quality_ = ShadowQuality::Medium;
    // WebGL and WebGPU pay the same stable-disk cost on desktop browsers.
    // Keep an explicit host override via setMobileShadowFilter(false).
    bool mobileShadowFilter_ = kMobileShadowFilterDefault;
    bool hwShadowCompare_ = false;
    gfx::TextureViewHandle shadowCompareView_{};
    uint32_t shadowCompareViewFor_ = 0;
    gfx::SamplerHandle shadowCompareSampler_{};
    mat4 lightViewProj_;
};

} // namespace aiverse::render
