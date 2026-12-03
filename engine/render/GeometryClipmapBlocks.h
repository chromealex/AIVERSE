// Immutable block ranges of the EXISTING five clipmap index variants.
// The original triangles are reordered, never retessellated. A two-cell block
// contains the full collapsed outer edge pair and never splits a triangle.
#pragma once
#include "engine/render/GeometryClipmapDrawData.h"
#include <tuple>

namespace aiverse::render {
struct GeometryClipmapBlock {
    uint32_t firstIndex=0,indexCount=0;
    uint16_t minX=0,minZ=0,maxX=0,maxZ=0;
    uint32_t area2=0; // twice the X/Z area in local sample cells
};

class GeometryClipmapBlockTemplates {
    struct Variant {
        std::vector<uint32_t> indices;
        std::vector<GeometryClipmapBlock> blocks;
    };
public:
    static constexpr uint32_t blockCells=2;
    explicit GeometryClipmapBlockTemplates(uint32_t q):q_(q) {
        const GeometryClipmapTemplates original(q);
        const uint32_t m=4*q,b=m/blockCells;
        const auto verts=original.vertices();
        for(uint32_t v=0;v<5;++v) {
            const auto idx=original.indices(static_cast<GeometryClipmapTopology>(v));
            // First count ranges, then stable scatter, avoiding one heap
            // allocation per block. Partition by actual triangle bounds.
            std::vector<GeometryClipmapBlock> bins(size_t(b)*b);
            const auto classify=[&](size_t k) {
                const auto a=verts[idx[k]],c=verts[idx[k+1]],d=verts[idx[k+2]];
                const uint32_t x0=std::min({a.x,c.x,d.x}),z0=std::min({a.z,c.z,d.z});
                const uint32_t x1=std::max({a.x,c.x,d.x}),z1=std::max({a.z,c.z,d.z});
                if(x0>=x1||z0>=z1||x1>m||z1>m||
                   x0/blockCells!=(x1-1)/blockCells||z0/blockCells!=(z1-1)/blockCells)
                    throw std::logic_error("GeometryClipmap triangle crosses immutable block");
                const int32_t area=(int32_t(c.x)-a.x)*(int32_t(d.z)-a.z)-
                                   (int32_t(c.z)-a.z)*(int32_t(d.x)-a.x);
                if(area>=0)throw std::logic_error("GeometryClipmap block winding");
                return std::tuple{size_t(z0/blockCells)*b+x0/blockCells,
                    uint16_t(x0),uint16_t(z0),uint16_t(x1),uint16_t(z1),uint32_t(-area)};
            };
            for(size_t k=0;k<idx.size();k+=3) {
                const auto [key,x0,z0,x1,z1,area]=classify(k);
                auto& block=bins[key];
                if(!block.indexCount) {
                    block.minX=x0;block.minZ=z0;block.maxX=x1;block.maxZ=z1;
                }else {
                    block.minX=std::min(block.minX,x0);block.minZ=std::min(block.minZ,z0);
                    block.maxX=std::max(block.maxX,x1);block.maxZ=std::max(block.maxZ,z1);
                }
                block.indexCount+=3;block.area2+=area;
            }
            auto& out=variants_[v];
            out.indices.resize(idx.size());
            uint32_t first=0;
            for(auto& block:bins) {
                block.firstIndex=first;first+=block.indexCount;
                if(block.indexCount)out.blocks.push_back(block);
            }
            if(first!=idx.size())throw std::logic_error("GeometryClipmap block count");
            std::vector<uint32_t> cursor(bins.size());
            for(size_t k=0;k<idx.size();k+=3) {
                const auto key=std::get<0>(classify(k));
                const auto dst=bins[key].firstIndex+cursor[key];
                std::copy_n(idx.data()+k,3,out.indices.data()+dst);
                cursor[key]+=3;
            }
        }
    }
    uint32_t quarterCells()const noexcept{return q_;}
    std::span<const uint32_t> indices(GeometryClipmapTopology t)const {
        return variants_.at(size_t(t)).indices;
    }
    std::span<const GeometryClipmapBlock> blocks(GeometryClipmapTopology t)const {
        return variants_.at(size_t(t)).blocks;
    }
    GeometryClipmapVertex vertex(uint32_t index)const {
        const uint32_t n=4*q_+1;
        if(index>=n*n)throw std::out_of_range("GeometryClipmap block vertex");
        return {uint16_t(index%n),uint16_t(index/n)};
    }
private:
    uint32_t q_;
    std::array<Variant,5> variants_;
};

struct GeometryClipmapBlockDraw {
    uint32_t level=0,block=0;
    int32_t minHeightCm=0,maxHeightCm=0;
    auto operator<=>(const GeometryClipmapBlockDraw&)const=default;
};

// Conservative homogeneous-frustum AABB test. No perspective division.
// Near plane follows the current RHI depth convention. The relative
// tolerance accounts for float transform/height rounding; invalid or
// numerically ambiguous transforms keep the block instead of culling it.
// Caller must supply bounds enclosing the exact shader geometry; the
// masked draw path uses unmorphed source heights at all referenced vertices.
inline bool geometryClipmapBlockVisible(const GeometryClipmapLevel& level,
        const GeometryClipmapBlock& block,const GeometryClipmapBlockDraw& draw,
        const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,
        bool zeroToOne) {
    if(draw.minHeightCm>draw.maxHeightCm||
       origin.x< -kGeometryClipmapLimitCm||origin.x>kGeometryClipmapLimitCm||
       origin.z< -kGeometryClipmapLimitCm||origin.z>kGeometryClipmapLimitCm||
       origin.y<std::numeric_limits<int32_t>::min()||origin.y>std::numeric_limits<int32_t>::max())
        return true;
    // Match the actual shader's centimetre-to-float operation before
    // evaluating its homogeneous transform in double precision.
    const auto metres=[](int64_t cm){return double(float(cm)*0.01f);};
    const double xs[2]={metres(level.originXcm-origin.x+int64_t(block.minX)*level.spacingCm),
                        metres(level.originXcm-origin.x+int64_t(block.maxX)*level.spacingCm)};
    const double zs[2]={metres(level.originZcm-origin.z+int64_t(block.minZ)*level.spacingCm),
                        metres(level.originZcm-origin.z+int64_t(block.maxZ)*level.spacingCm)};
    const auto vertical=[&](int32_t cm){return double(float(cm)*0.01f-float(origin.y)*0.01f);};
    const double ys[2]={vertical(draw.minHeightCm),vertical(draw.maxHeightCm)};
    std::array<bool,6> allOutside{true,true,true,true,true,true};
    for(double x:xs)for(double y:ys)for(double z:zs) {
        const double p[4]={x,y,z,1.0};
        double clip[4]{},scale=1.0;
        for(unsigned row=0;row<4;++row)for(unsigned col=0;col<4;++col) {
            const double term=double(vp[col*4+row])*p[col];
            clip[row]+=term;scale+=std::abs(term);
        }
        if(!std::isfinite(scale))return true;
        const double eps=scale*2e-6+1e-5;
        const double w=clip[3];
        const double dist[6]={w+clip[0],w-clip[0],w+clip[1],w-clip[1],
                              zeroToOne?clip[2]:w+clip[2],w-clip[2]};
        for(size_t i=0;i<6;++i)allOutside[i]=allOutside[i]&&dist[i]<-eps;
    }
    return std::none_of(allOutside.begin(),allOutside.end(),[](bool v){return v;});
}
} // namespace aiverse::render
