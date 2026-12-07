// Compact immutable upload-time skinning envelope. Positive normalized
// skin weights form a convex combination of the palette-transformed
// source points. Per-palette-slot boxes bound that combination without
// retaining CPU vertices or evaluating a second animation.
#pragma once
#include "Animation.h"
#include "SunShadowProjection.h"
#include <optional>

namespace aiverse::render {
struct SunVsmSkinPrimitive {
    uint32_t firstIndex=0,indexCount=0,firstVertex=0,vertexCount=0;
    std::vector<uint16_t> palette;
    std::vector<std::optional<SunVsmWorldBounds>> boxes;
};
struct SunVsmSkinCatalog {
    const Model* owner=nullptr;
    uint64_t revision=0;
    gfx::BufferHandle vertex{},index{};
    std::vector<std::vector<std::optional<SunVsmSkinPrimitive>>> meshes;
    bool matches(const Model& m)const{
        return owner==&m&&revision==m.geometryRevision&&vertex==m.vb&&
            index==m.ib&&vertex.valid()&&index.valid()&&meshes.size()==m.meshes.size();
    }
};
inline std::shared_ptr<const SunVsmSkinCatalog> captureSunVsmSkinCatalog(const Model& m) {
    if(m.skins.empty()||m.vertices.empty()||m.indices.empty()||
       !m.vb.valid()||!m.ib.valid()||m.geometryPoolPage||
       m.gpuBaseVertex||m.gpuFirstIndex||m.meshes.size()>65536)return {};
    try{
        auto result=std::make_shared<SunVsmSkinCatalog>();
        result->owner=&m;result->revision=m.geometryRevision;result->vertex=m.vb;result->index=m.ib;
        result->meshes.resize(m.meshes.size());
        size_t budget=65536,parts=65536;
        for(size_t mi=0;mi<m.meshes.size();++mi){
            const auto& mesh=m.meshes[mi];
            if(mesh.primitives.size()>parts)return {};
            parts-=mesh.primitives.size();
            auto& out=result->meshes[mi];out.resize(mesh.primitives.size());
            for(size_t pi=0;pi<mesh.primitives.size();++pi){
                const auto& p=mesh.primitives[pi];
                if(p.jointPalette.empty()||p.morphTargets)continue;
                if(p.jointPalette.size()>size_t(kMaxPaletteJoints)||p.jointPalette.size()>budget||
                   !p.indexCount||p.indexCount%3||!p.vertexCount||
                   uint64_t(p.firstVertex)+p.vertexCount>m.vertices.size()||
                   uint64_t(p.firstIndex)+p.indexCount>m.indices.size())return {};
                budget-=p.jointPalette.size();
                SunVsmSkinPrimitive entry;
                entry.firstIndex=p.firstIndex;entry.indexCount=p.indexCount;
                entry.firstVertex=p.firstVertex;entry.vertexCount=p.vertexCount;
                entry.palette=p.jointPalette;entry.boxes.resize(entry.palette.size());
                // Every actually indexed vertex must belong to this range.
                for(uint64_t j=p.firstIndex;j<uint64_t(p.firstIndex)+p.indexCount;++j){
                    const uint32_t vi=m.indices[size_t(j)];
                    if(vi<p.firstVertex||uint64_t(vi)>=uint64_t(p.firstVertex)+p.vertexCount)return {};
                    const auto& v=m.vertices[vi];
                    if(!SunVsmWorldBounds{v.pos,v.pos}.valid())return {};
                    unsigned sum=0;
                    for(size_t k=0;k<4;++k){
                        if(!v.weights[k])continue;
                        sum+=v.weights[k];
                        if(v.joints[k]>=entry.boxes.size())return {};
                        auto& b=entry.boxes[v.joints[k]];
                        if(!b)b=SunVsmWorldBounds{v.pos,v.pos};
                        else {b->lo=min3(b->lo,v.pos);b->hi=max3(b->hi,v.pos);}
                    }
                    // Shader normalizes nonzero UNORM weights. Zero-weight
                    // vertices collapse to zero and are deliberately refused.
                    if(!sum)return {};
                }
                out[pi]=std::move(entry);
            }
        }
        return result;
    }catch(...){return {};}
}
inline bool sunVsmSkinPrimitiveBounds(const Model& m,size_t mi,size_t pi,
        const Skin& skin,std::span<const mat4> pose,SunVsmWorldBounds& out){
    const auto& catalog=m.sunVsmSkinCatalog;
    if(!catalog||!catalog->matches(m)||mi>=m.meshes.size()||
       pi>=m.meshes[mi].primitives.size()||pi>=catalog->meshes[mi].size())return false;
    const auto& entry=catalog->meshes[mi][pi];
    const auto& p=m.meshes[mi].primitives[pi];
    if(!entry||p.morphTargets||entry->palette!=p.jointPalette||
       entry->firstIndex!=p.firstIndex||entry->indexCount!=p.indexCount||
       entry->firstVertex!=p.firstVertex||entry->vertexCount!=p.vertexCount||
       entry->boxes.size()!=p.jointPalette.size()||pose.size()!=m.nodes.size())return false;
    SunVsmEnvelopeBuilder proof;
    for(size_t j=0;j<entry->boxes.size();++j){
        const size_t joint=p.jointPalette[j];
        if(joint>=skin.joints.size()||joint>=skin.inverseBind.size()||
           skin.joints[joint]<0||size_t(skin.joints[joint])>=pose.size())return false;
        if(!entry->boxes[j])continue;
        const mat4 matrix=modelSkinJointMatrix(skin,joint,pose);
        if(!proof.append(*entry->boxes[j],matrix))return false;
    }
    return proof.finish(out);
}
} // namespace aiverse::render
