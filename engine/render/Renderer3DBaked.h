// Baked lightmaps and light probes of a map (BakedLighting.h) as the forward renderer binds them.
#pragma once
#include "Renderer3DItems.h"
#include "RenderSettings.h"
#include <cstdint>

namespace aiverse::render {
class Renderer3D;

class BakedLightingBinding {
public:
    using ModelItem = renderer3d_detail::ModelItem;
    void setQuality(Renderer3D& r, BakedQuality q);
    void bindTerrain(Renderer3D& r, int uniformSlot, int lightmapSlot, int maskSlot);
    void assign(Renderer3D& r, ModelItem& it, const ModelDraw& d, int node);
    void bind(Renderer3D& r, const ModelItem& it);
    const BakedQuality& bakedQuality() const { return bakedQuality_; }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    // baked lighting (Renderer3DBaked.cpp)
    const BakedLighting* baked_ = nullptr;
    BakedQuality bakedQuality_ = BakedQuality::High;
    uint32_t bakedLightmapped_ = 0, bakedProbed_ = 0, bakedCountLm_ = 0, bakedCountPr_ = 0;
};

} // namespace aiverse::render
