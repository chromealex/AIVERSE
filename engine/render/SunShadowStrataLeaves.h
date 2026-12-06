// Exact full-resolution STRATA leaf coverage for sun-shadow pages.
// No camera LOD, new geometry, GPU allocation or residency mutation.
#pragma once
#include "StrataBuilder.h"
#include "Model.h"
#include "SunShadowProjection.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <memory>
#include <vector>

namespace aiverse::render {
struct SunVsmStrataLeaf {
    uint32_t firstIndex=0,indexCount=0; // relative to primitive sidecar
    SunVsmWorldBounds local{};
};
struct SunVsmStrataBinding {
    gfx::BufferHandle index{};
    uint32_t firstIndex=0;
    std::shared_ptr<const std::vector<SunVsmStrataLeaf>> leaves;
    bool valid()const{return index.valid()&&leaves&&!leaves->empty();}
};
inline constexpr size_t kSunVsmMaxStrataLeaves=4096;
inline constexpr size_t kSunVsmMaxStrataProofIndices=3u*1024u*1024u;

// Verify exact oriented triangle multiset, including duplicates. A cyclic
// permutation preserves winding; a reversal does not. Do not accept merely
// equal counts, since a malformed/cooked hierarchy can omit a triangle.
inline std::array<uint32_t,3> sunVsmOrientedTriangle(uint32_t a,uint32_t b,uint32_t c){
    return std::min({std::array<uint32_t,3>{a,b,c},
                     std::array<uint32_t,3>{b,c,a},
                     std::array<uint32_t,3>{c,a,b}});
}
inline bool sunVsmBuildStrataLeaves(const strata::Asset& asset,
        std::span<const uint32_t> original,std::span<const ModelVertex> vertices,
        std::vector<SunVsmStrataLeaf>& out){
    out.clear();
    if(original.empty()||original.size()%3||original.size()>kSunVsmMaxStrataProofIndices||
       vertices.empty()||asset.indices.empty()||asset.nodes.size()>kSunVsmMaxStrataLeaves*8||
       asset.nodes.size()!=asset.bounds.size()||!strata::validate(asset.nodes,asset.roots))return false;
    try{
        std::vector<SunVsmStrataLeaf> leaves;
        std::vector<std::array<uint32_t,3>> expected,actual;
        expected.reserve(original.size()/3);actual.reserve(original.size()/3);
        for(size_t i=0;i<original.size();i+=3){
            if(original[i]>=vertices.size()||original[i+1]>=vertices.size()||original[i+2]>=vertices.size())return false;
            expected.push_back(sunVsmOrientedTriangle(original[i],original[i+1],original[i+2]));
        }
        size_t count=0;
        for(size_t n=0;n<asset.nodes.size();++n){
            const auto& node=asset.nodes[n];
            if(node.childCount)continue;
            if(!node.resident||leaves.size()>=kSunVsmMaxStrataLeaves||
               node.firstIndex>asset.indices.size()||node.indexCount>asset.indices.size()-node.firstIndex||
               node.indexCount>original.size()-count)return false;
            const auto& bounds=asset.bounds[n];
            const SunVsmWorldBounds box{{bounds.min[0],bounds.min[1],bounds.min[2]},
                                        {bounds.max[0],bounds.max[1],bounds.max[2]}};
            if(!box.valid())return false;
            for(size_t i=node.firstIndex;i<size_t(node.firstIndex)+node.indexCount;i+=3){
                const auto a=asset.indices[i],b=asset.indices[i+1],c=asset.indices[i+2];
                for(auto v:{a,b,c}){
                    if(v>=vertices.size())return false;
                    const auto p=vertices[v].pos;
                    if(!sunVsmFinitePoint(p)||p.x<box.lo.x||p.y<box.lo.y||p.z<box.lo.z||
                       p.x>box.hi.x||p.y>box.hi.y||p.z>box.hi.z)return false;
                }
                actual.push_back(sunVsmOrientedTriangle(a,b,c));
            }
            count+=node.indexCount;
            leaves.push_back({node.firstIndex,node.indexCount,box});
        }
        if(count!=original.size())return false;
        std::sort(expected.begin(),expected.end());std::sort(actual.begin(),actual.end());
        if(expected!=actual)return false;
        std::sort(leaves.begin(),leaves.end(),[](const auto& a,const auto& b){return a.firstIndex<b.firstIndex;});
        for(size_t i=1;i<leaves.size();++i)
            if(uint64_t(leaves[i-1].firstIndex)+leaves[i-1].indexCount>leaves[i].firstIndex)return false;
        out.swap(leaves);return true;
    }catch(...){return false;}
}
struct SunVsmStrataPageRange {uint32_t firstIndex=0,indexCount=0;};
// Preproject once per immutable caster/view, then use the same conservative
// intersection predicate as ordinary VSM caster records.
inline bool sunVsmProjectStrataLeaves(std::span<const SunVsmStrataLeaf> leaves,
        const mat4& world,const SunVsmProjection& projection,std::vector<SunVsmBounds>& out){
    out.clear();
    if(leaves.empty()||leaves.size()>kSunVsmMaxStrataLeaves||!projection.valid())return false;
    for(float a:world.m)if(!std::isfinite(a))return false;
    if(world.m[3]!=0||world.m[7]!=0||world.m[11]!=0||world.m[15]!=1)return false;
    try{
        std::vector<SunVsmBounds> staged;staged.reserve(leaves.size());
        for(const auto& leaf:leaves){
            if(!leaf.local.valid())return false;
            SunVsmWorldBounds box{{1e30f,1e30f,1e30f},{-1e30f,-1e30f,-1e30f}};
            for(int i=0;i<8;++i){
                const auto v=world.transformPoint({i&1?leaf.local.hi.x:leaf.local.lo.x,
                    i&2?leaf.local.hi.y:leaf.local.lo.y,i&4?leaf.local.hi.z:leaf.local.lo.z});
                if(!sunVsmFinitePoint(v))return false;
                box.lo=min3(box.lo,v);box.hi=max3(box.hi,v);
            }
            const auto bounds=projection.projectBounds(box);
            if(!bounds.valid())return false;
            staged.push_back(bounds);
        }
        out.swap(staged);return true;
    }catch(...){return false;}
}
inline bool sunVsmSelectStrataPageRanges(std::span<const SunVsmStrataLeaf> leaves,
        std::span<const SunVsmBounds> projected,SunVsmPage page,
        std::vector<SunVsmStrataPageRange>& out){
    out.clear();
    if(!page.valid()||leaves.empty()||leaves.size()!=projected.size()||
       leaves.size()>kSunVsmMaxStrataLeaves)return false;
    try{
        std::vector<SunVsmStrataPageRange> selected;
        for(size_t i=0;i<leaves.size();++i){
            const auto& leaf=leaves[i];
            const uint64_t end=uint64_t(leaf.firstIndex)+leaf.indexCount;
            if(!leaf.indexCount||leaf.indexCount%3||end>UINT32_MAX||!projected[i].valid()||
               (i&&uint64_t(leaves[i-1].firstIndex)+leaves[i-1].indexCount>leaf.firstIndex))return false;
            if(!projected[i].touches(page))continue;
            if(!selected.empty()&&uint64_t(selected.back().firstIndex)+selected.back().indexCount==leaf.firstIndex)
                selected.back().indexCount+=leaf.indexCount;
            else selected.push_back({leaf.firstIndex,leaf.indexCount});
        }
        out.swap(selected);return true; // empty is a fully verified empty page
    }catch(...){return false;}
}
} // namespace aiverse::render
