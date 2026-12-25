// Renderer3D: baked lighting (agent-lightbake) — which model items take a lightmap or the light
// probes, and the GI bindings of their draws. Shader side: ModelShaders.h LIGHTMAP / PROBES, BakedShaders.h.
#include "Renderer3D.h"
#include "BakedLighting.h"
#include "BspVisibility.h"
#include <cstdlib>
#include <string>

namespace aiverse::render {

BakedQuality Renderer3D::defaultBakedQualityFor(const gfx::Device&, bool mobile) {
    if (const char* q = std::getenv("AIVERSE_BAKED")) {   // testing override: off|low|high
        const std::string v = q;
        return v == "off" ? BakedQuality::Off : v == "low" ? BakedQuality::Low : BakedQuality::High;
    }
    return mobile ? BakedQuality::Low : BakedQuality::High;
}

void BakedLightingBinding::setQuality(Renderer3D& r, BakedQuality q) {
    if (q == bakedQuality_) return;
    bakedQuality_ = q;
    if (!r.dev_) return;
    // AIVERSE_GIQ is baked into the shader variants
    for (auto& [k, p] : r.modelPipes_) r.dev_->destroyPipeline(p);
    for (auto& [k, s] : r.modelShaders_) if (s.shader.valid()) r.dev_->destroyShader(s.shader);
    r.pendingModelPipes_.clear(); r.modelPipes_.clear(); r.modelShaders_.clear();
}

void BakedLightingBinding::assign(Renderer3D& r, ModelItem& it, const ModelDraw& d, int node) {
    it.gi = 0; it.lmPage = -1;
    if (bakedQuality_ == BakedQuality::Off || it.mat->shading == ShadingModel::Unlit) return;
    const auto& bsp=it.model->bspVisibility;
    if (bsp && it.prim->lightmapUv && it.meshIndex==0 && it.primitiveIndex<bsp->lightmapImages.size()) {
        const int image=bsp->lightmapImages[it.primitiveIndex];
        if (image>=0 && size_t(image)<it.model->images.size() && it.model->images[size_t(image)].tex.valid()) {
            it.gi=1; it.lmPage=int16_t(-2-image); it.anim={1,1,0,0}; ++bakedCountLm_;
            return;
        }
    }
    if (!r.bakedActive()) return;
    if (it.joints < 0 && !it.baked && it.morph < 0 && it.prim->lightmapUv && !it.model->path.empty()) {
        if (const auto* r = baked_->find(it.model->path, node, it.world)) {
            it.gi = 1; it.lmPage = int16_t(r->page);
            ++bakedCountLm_;
            it.anim = {r->st[0], r->st[1], r->st[2], r->st[3]};
            return;
        }
    }
    (void)d;
    if (it.morph < 0 && baked_->probeTexture().valid()) { it.gi = 2; ++bakedCountPr_; }
}

float BakedLighting::daylightScale(const Lighting& l) const {
    const auto& data = data_;
    if (data.referenceDaylight <= 0) return 1;
    auto linear = [](float3 c) { return float3{c.x*c.x,c.y*c.y,c.z*c.z}; };
    return data.daylightScale(bake::LightmapData::daylight(linear(l.skyColor),linear(l.groundColor),
        linear(l.sunColor)*l.sunIntensity,normalize(l.sunDir).y));
}

void BakedLightingBinding::bind(Renderer3D& r, const ModelItem& it) {
    if (it.gi==1 && it.lmPage<=-2) {
        float gi[16]{};
        gi[7]=1.f; gi[11]=3.f; // Normalized RGB irradiance; direct sunlight is already baked.
        r.dev_->setUniforms(4,gi,sizeof gi);
        r.dev_->setTexture(7,it.model->images[size_t(-2-it.lmPage)].tex);
        r.dev_->setTexture(8,r.white_);
        return;
    }
    float gi[16];
    baked_->giBlock(gi);
    const float scale = baked_->daylightScale(r.lighting);
    if (it.gi == 1) {
        gi[3] = baked_->data().directional ? 1.f : 0.f;
        gi[7] *= scale;
    } else gi[7] = scale; // probes use linear coefficients, no RGBM decoding
    r.dev_->setUniforms(4, gi, sizeof gi);
    if (it.gi == 1) {
        const auto& pg = baked_->pages()[size_t(it.lmPage)];
        r.dev_->setTexture(7, pg.lightmap);
        r.dev_->setTexture(8, pg.mask.valid() ? pg.mask : r.white_);
    } else {
        r.dev_->setTexture(8, baked_->probeTexture());
    }
}

void BakedLightingBinding::bindTerrain(Renderer3D& r, int uniformSlot, int lightmapSlot, int maskSlot) {
    float b[12] = {};
    if (r.bakedActive() && baked_->terrainBlock(b)) {
        b[5] *= baked_->daylightScale(r.lighting);
        const auto& pg = baked_->pages()[size_t(baked_->data().terrain.page)];
        r.dev_->setTexture(lightmapSlot, pg.lightmap);
        r.dev_->setTexture(maskSlot, pg.mask.valid() ? pg.mask : r.white_);
    } else {
        r.dev_->setTexture(lightmapSlot, r.black_);
        r.dev_->setTexture(maskSlot, r.white_);
    }
    r.dev_->setUniforms(uniformSlot, b, sizeof b);
}

} // namespace aiverse::render
