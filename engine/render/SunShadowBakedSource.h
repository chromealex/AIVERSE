// Immutable CPU bounds for the exact published baked joint texture.
// Skin and row blending are convex combinations of transformed vertices.
// Retain one model-space AABB per atlas row, never the atlas or CPU mesh.
// The code is Fledge: engine/fledge/skin_covers.fdg.
#pragma once
#include "Renderer3D.h"
#include "SunShadowSkinSource.h"

namespace nemi::render {
struct SunVsmBakedCatalog {
    const Model* owner=nullptr;
    uint64_t geometryRevision=0,generation=0;
    gfx::TextureHandle texture{};
    int skin=-1,joints=0,rows=0;
    float fps=0;
    std::vector<std::pair<int,int>> clips;
    std::vector<SunVsmWorldBounds> bounds;
    // Maximum absolute linear row sum and absolute base dot magnitude of each row.
    std::vector<double> sizes;
    bool matches(const Model& m)const{
        const auto& b=m.baked;
        if(owner!=&m||!generation||geometryRevision!=m.geometryRevision||
           !m.sunVsmSkinCatalog||!m.sunVsmSkinCatalog->matches(m)||
           !texture.valid()||texture!=b.tex||skin!=b.skin||joints!=b.joints||
           rows!=b.rows||fps!=b.fps||clips.size()!=b.clips.size()||
           bounds.size()!=size_t(rows)||sizes.size()!=bounds.size()*2)return false;
        for(size_t i=0;i<clips.size();++i)
            if(clips[i]!=std::pair{b.clips[i].firstRow,b.clips[i].frames})return false;
        return true;
    }
};
uint64_t nextSunVsmBakedGeneration()noexcept;
// Exactly the legacy bakedRow formula, with checked input before float
// conversion. Shared by actor admission and production VSM packet packing.
bool sunVsmBakedRows(const Model& model,const BakedSample& b,float4& out);
std::shared_ptr<const SunVsmBakedCatalog> captureSunVsmBakedCatalog(const Model& m);
inline bool sunVsmBakedSampleBounds(const Model& m,const BakedSample& sample,SunVsmWorldBounds& out){
    const auto& catalog=m.sunVsmBakedCatalog;
    float4 rows;
    if(!catalog||!catalog->matches(m)||!sunVsmBakedRows(m,sample,rows))return false;
    const auto& a=catalog->bounds[size_t(rows.x)];
    const auto& b=catalog->bounds[size_t(rows.y)];
    if(!a.valid()||!b.valid())return false;
    // Endpoint hull bounds any clamped GPU interpolation, including
    // normalized skin weights. It deliberately does not interpolate AABBs.
    out={min3(a.lo,b.lo),max3(a.hi,b.hi)};
    return out.valid();
}
// Morph happens before baked skinning. The infinity norm bounds the
// displacement under either sampled matrix and every convex skin blend.
bool sunVsmBakedMorphBounds(const Model& m,const BakedSample& sample,size_t mi,size_t pi,const float* weights,SunVsmWorldBounds& out);
} // namespace nemi::render
