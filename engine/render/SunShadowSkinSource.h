// Compact immutable upload-time skinning envelope. Positive normalized
// skin weights form a convex combination of the palette-transformed
// source points. Per-palette-slot boxes bound that combination without
// retaining CPU vertices or evaluating a second animation.
// The code is Fledge: engine/fledge/skin_covers.fdg.
#pragma once
#include "Animation.h"
#include "SunShadowProjection.h"
#include <optional>

namespace nemi::render {
struct SunVsmSkinPrimitive {
    uint32_t firstIndex=0,indexCount=0,firstVertex=0,vertexCount=0;
    std::vector<uint16_t> palette;
    // The whole part, then one box for each slot of the palette. A slot that moves nothing has lo above hi.
    std::vector<SunVsmWorldBounds> boxes;
    const SunVsmWorldBounds& base()const{return boxes.front();}
    uint32_t morphTexel=0;
    std::vector<SunVsmWorldBounds> deltas;
};
struct SunVsmSkinCatalog {
    const Model* owner=nullptr;
    uint64_t revision=0;
    gfx::BufferHandle vertex{},index{};
    gfx::TextureHandle morph{};
    int morphWidth=0;
    std::vector<std::vector<std::optional<SunVsmSkinPrimitive>>> meshes;
    bool matches(const Model& m)const{
        return owner==&m&&revision==m.geometryRevision&&vertex==m.vb&&
            index==m.ib&&vertex.valid()&&index.valid()&&morph==m.morphTex&&
            morphWidth==m.morphTexWidth&&meshes.size()==m.meshes.size();
    }
};
std::shared_ptr<const SunVsmSkinCatalog> captureSunVsmSkinCatalog(const Model& m);
inline const SunVsmSkinPrimitive* sunVsmDeformPrimitive(const Model& m,size_t mi,size_t pi){
    const auto& catalog=m.sunVsmSkinCatalog;
    if(!catalog||!catalog->matches(m)||mi>=m.meshes.size()||
       pi>=m.meshes[mi].primitives.size()||pi>=catalog->meshes[mi].size())return nullptr;
    const auto& entry=catalog->meshes[mi][pi];
    const auto& p=m.meshes[mi].primitives[pi];
    if(!entry||entry->palette!=p.jointPalette||
       entry->firstIndex!=p.firstIndex||entry->indexCount!=p.indexCount||
       entry->firstVertex!=p.firstVertex||entry->vertexCount!=p.vertexCount||
       entry->boxes.size()!=p.jointPalette.size()+1||p.morphTargets<0||
       entry->deltas.size()!=size_t(p.morphTargets)||
       (p.morphTargets&&entry->morphTexel!=p.morphTexel))return nullptr;
    return &*entry;
}
// Room for every face at its weight, which may be negative or above 1. False if something is not finite or too far away.
bool sunVsmMorphBox(const SunVsmWorldBounds& base,std::span<const SunVsmWorldBounds> deltas,const float* weights,SunVsmWorldBounds& out);
inline bool sunVsmMorphPrimitiveBounds(const Model& m,size_t mi,size_t pi,
        const float* weights,SunVsmWorldBounds& out){
    const auto* entry=sunVsmDeformPrimitive(m,mi,pi);
    return entry&&!entry->deltas.empty()&&sunVsmMorphBox(entry->base(),entry->deltas,weights,out);
}
bool sunVsmSkinPrimitiveBounds(const Model& m,size_t mi,size_t pi,const Skin& skin,std::span<const mat4> pose,
        SunVsmWorldBounds& out,const float* weights=nullptr);
} // namespace nemi::render
