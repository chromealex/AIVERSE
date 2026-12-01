// Explicit expanded CPU caster publication using the existing BLAS cache and
// paged arena. GPU ownership/upload remains with the receiving renderer.
// Stable 2048-triangle input pages; exact comparison, not a hash certificate.
// Unchanged ordered pages share their original source/BLAS and offsets.
#pragma once
#include "GiGpuPagedBvhArena.h"
#include "GiGpuBvhValidator.h"
#include <cstring>
#include <span>

namespace aiverse::render {
class GiGpuPagedCasterPacket {
public:
    static constexpr size_t kPageTriangles=2048;
    static constexpr size_t kMaxTriangles=GiGpuBvh::kMaxPagedTriangles;
    const GiGpuPagedBvhArena::Stats& stats()const noexcept{return stats_;}
    size_t triangleCount()const noexcept{return previous_.size();}
    size_t pageCount()const noexcept{return arena_.pageCount();}
    void clear(){previous_.clear();builder_={};cache_={};arena_.clear();stats_={};}

    // Publication callback must return true only after actual GPU upload
    // acceptance. Refusal/validation failure leaves the committed CPU arena,
    // BLAS identities and exact input unchanged. The callback owns fences.
    template<class Publish>
    bool publish(std::span<const GiGpuBvhTri> input,Publish&& accept){
        if(input.empty()||input.size()>kMaxTriangles)return false;
        const auto position=[](float4 p){
            return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)&&
                   std::abs(p.x)<=50000000.f&&std::abs(p.y)<=50000000.f&&
                   std::abs(p.z)<=50000000.f&&std::isfinite(p.w);
        };
        const auto colour=[](float v){return std::isfinite(v)&&v>=0.f&&v<=10000.f;};
        for(const auto& t:input)
            if(!position(t.a)||!position(t.b)||!position(t.c)||!colour(t.albedo.x)||
               !colour(t.albedo.y)||!colour(t.albedo.z)||!std::isfinite(t.albedo.w))return false;
        try{
            auto nextBuilder=builder_; // immutable source pointers, not mesh copies
            auto nextCache=cache_;
            const size_t count=(input.size()+kPageTriangles-1)/kPageTriangles;
            const size_t oldCount=(previous_.size()+kPageTriangles-1)/kPageTriangles;
            for(size_t page=0;page<count;++page){
                const size_t first=page*kPageTriangles,n=std::min(kPageTriangles,input.size()-first);
                const auto slice=input.subspan(first,n);
                const bool equal=first<previous_.size()&&
                    std::min(kPageTriangles,previous_.size()-first)==n&&
                    std::memcmp(previous_.data()+first,slice.data(),n*sizeof(GiGpuBvhTri))==0;
                if(equal)continue;
                std::vector<StaticShadowGeometry::Triangle> tris;tris.reserve(n);
                std::vector<float3> albedos;albedos.reserve(n);
                const auto xyz=[](float4 p){return float3{p.x,p.y,p.z};};
                for(const auto& t:slice){
                    tris.push_back({xyz(t.a),xyz(t.b),xyz(t.c),uint32_t(albedos.size())});
                    albedos.push_back(xyz(t.albedo));
                }
                nextBuilder.replace(uint64_t(page),std::move(tris),std::move(albedos));
            }
            for(size_t page=count;page<oldCount;++page)nextBuilder.remove(uint64_t(page));
            const auto snapshot=nextBuilder.publish();
            if(snapshot.triangleCount()!=input.size())return false;
            nextCache.refresh(snapshot,kMaxTriangles);
            auto plan=arena_.plan(snapshot,nextCache);
            const auto validation=giValidateGpuBvh(plan.packet,kMaxTriangles);
            if(!plan.accepted||!validation.valid||
               validation.referencedTriangles!=input.size())return false;
            std::vector<GiGpuBvhTri> nextInput(input.begin(),input.end());
            if(!accept(plan.packet))return false;
            stats_=plan.stats;
            arena_.commit(std::move(plan));
            builder_=std::move(nextBuilder);cache_=std::move(nextCache);
            previous_=std::move(nextInput);
            return true;
        }catch(const std::exception&){return false;}
    }
private:
    std::vector<GiGpuBvhTri> previous_;
    GiChunkedGeometryBuilder builder_;
    GiGpuChunkBvhCache cache_;
    GiGpuPagedBvhArena arena_{GiGpuPagedBvhArena::kExpandedTriangleLimit,
                              GiGpuPagedBvhArena::kExpandedNodeLimit};
    GiGpuPagedBvhArena::Stats stats_{};
};
} // namespace aiverse::render
