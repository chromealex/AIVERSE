// Optional presentation-only morph publication. Exactly the floats written to
// the existing R32F atlas are retained for checked selected-surface readers.
// No second mesh, GPU texture, simulation state, or shader binding.
#pragma once
#include "engine/render/GeometryClipmapSeamTransition.h"
#include <memory>

namespace nemi::render {
struct GeometryClipmapBakedMorphSettings {
    float morphCells=0.f;
    int64_t tileSpanCm=0;
    bool operator==(const GeometryClipmapBakedMorphSettings&)const=default;
};
bool validGeometryClipmapBakedMorphSettings(const GeometryClipmapPlan& p,
        GeometryClipmapBakedMorphSettings settings);
struct GeometryClipmapBakedMorph {
    GeometryClipmapHeightWindow window;
    GeometryClipmapBakedMorphSettings settings;
    const GeometryClipmapHeightPages* source=nullptr; // non-owning identity
    int32_t minHeightCm=0,maxHeightCm=0; // conservative atlas-wide bounds
    std::vector<float> metres;
};
using GeometryClipmapBakedMorphLease=std::shared_ptr<const GeometryClipmapBakedMorph>;

bool geometryClipmapBakedMorphMatches(const GeometryClipmapBakedMorph& baked,
        const GeometryClipmapHeightWindow& window,GeometryClipmapBakedMorphSettings settings);
float geometryClipmapBakedMorphHeight(const GeometryClipmapBakedMorph& baked,
        uint32_t level,int64_t x,int64_t z);

// Only a full batch can replace every texel. Evaluate all levels against the
// canonical source, never against already-morphed parent levels. On refusal
// the original upload batch is left unchanged. The renderer publishes the
// lease only after every checked upload succeeds.
GeometryClipmapBakedMorphLease bakeGeometryClipmapMorph(GeometryClipmapHeightPages& pages,
        GeometryClipmapHeightBatch& batch,GeometryClipmapBakedMorphSettings settings);
} // namespace nemi::render
