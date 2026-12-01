// Transactional sparse GPU publication for the explicit expanded Luma BVH.
// Two bounded buffer pairs are owned by the existing Luma producer. The
// active pair is never modified by a candidate publication. Checked partial
// writes, including a failed last range, cannot corrupt the active packet.
#pragma once
#include "GiGpuBvhValidator.h"
#include "GiGpuSparsePatch.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstring>
#include <utility>

namespace aiverse::render {
class LumaWeavePagedGeometryUpload {
public:
    struct Stats {
        size_t bytes=0,regions=0,triangleBytes=0,nodeBytes=0;
        size_t residentCapacityBytes=0;
        bool full=false,reusedActive=false;
    };
    LumaWeavePagedGeometryUpload()=default;
    LumaWeavePagedGeometryUpload(const LumaWeavePagedGeometryUpload&)=delete;
    LumaWeavePagedGeometryUpload& operator=(const LumaWeavePagedGeometryUpload&)=delete;
    bool ready()const noexcept{return active_>=0;}
    gfx::BufferHandle triangles()const noexcept{return ready()?slots_[size_t(active_)].tri: gfx::BufferHandle{};}
    gfx::BufferHandle nodes()const noexcept{return ready()?slots_[size_t(active_)].node: gfx::BufferHandle{};}
    const Stats& stats()const noexcept{return stats_;}
    size_t residentCapacityBytes()const noexcept{
        size_t bytes=0;
        for(const auto& s:slots_)bytes+=s.triCapacity*sizeof(GiGpuBvhTri)+s.nodeCapacity*sizeof(GiGpuBvhNode);
        return bytes;
    }

    // Only the owning render thread, outside an encoder, on a backend with
    // a real submission/completion timeline. The producer separately checks
    // its pending compute ticket. A slot can be reused only after all of its
    // prior reads and uploads have completed.
    bool publish(gfx::Device& dev,const GiGpuBvh& bvh){
        const auto fence=dev.gpuSubmissionFence();
        if((device_&&device_!=&dev)||!fence||!dev.gpuHealthy()||
           !dev.canUpdateSharedBuffers()||bvh.triangles.empty()||
           !giValidateGpuBvh(bvh,GiGpuBvh::kMaxPagedTriangles).valid)return false;
        if(ready()&&same(slots_[size_t(active_)].packet.triangles,bvh.triangles)&&
                    same(slots_[size_t(active_)].packet.nodes,bvh.nodes)){
            stats_={};stats_.reusedActive=true;stats_.residentCapacityBytes=residentCapacityBytes();
            return true;
        }
        const int next=active_==0?1:0;
        auto& dst=slots_[size_t(next)];
        if(dst.unfenced||(dst.lastFence&&dev.gpuCompletedFence()<dst.lastFence))return false;
        // Preallocate all CPU state before issuing any RHI write.
        GiGpuBvh candidate;
        GiGpuPatchPlan triPlan,nodePlan;
        size_t tc=0,nc=0;
        try{
            candidate=bvh;
            tc=giGpuGrowCapacity(dst.triCapacity,bvh.triangles.size(),GiGpuBvh::kMaxPagedTriangles);
            nc=giGpuGrowCapacity(dst.nodeCapacity,bvh.nodes.size(),2*GiGpuBvh::kMaxPagedTriangles+4096);
            triPlan=giGpuPlanSparsePatch(dst.packet.triangles,bvh.triangles,
                                        !dst.valid||!dst.tri.valid()||tc>dst.triCapacity);
            nodePlan=giGpuPlanSparsePatch(dst.packet.nodes,bvh.nodes,
                                         !dst.valid||!dst.node.valid()||nc>dst.nodeCapacity);
        }catch(const std::exception&){return false;}
        const bool growTri=!dst.tri.valid()||tc>dst.triCapacity;
        const bool growNode=!dst.node.valid()||nc>dst.nodeCapacity;
        gfx::BufferHandle newTri{},newNode{};
        if(growTri){
            newTri=allocate(dev,tc*sizeof(GiGpuBvhTri));
            if(!newTri.valid())return false;
        }
        if(growNode){
            newNode=allocate(dev,nc*sizeof(GiGpuBvhNode));
            if(!newNode.valid()){if(newTri.valid())dev.destroyBuffer(newTri);return false;}
        }
        device_=&dev;
        // Only the inactive, already fenced slot is being replaced.
        if(growTri){if(dst.tri.valid())dev.destroyBuffer(dst.tri);dst.tri=newTri;dst.triCapacity=tc;}
        if(growNode){if(dst.node.valid())dev.destroyBuffer(dst.node);dst.node=newNode;dst.nodeCapacity=nc;}
        dst.valid=false;
        dst.lastFence=fence; // also quarantine successfully encoded prefixes on refusal
        Stats written;
        written.full=triPlan.full||nodePlan.full;
        const auto upload=[&](const auto& data,const GiGpuPatchPlan& plan,gfx::BufferHandle target,size_t& streamBytes){
            using T=typename std::decay_t<decltype(data)>::value_type;
            for(const auto& r:plan.ranges){
                const size_t bytes=r.count*sizeof(T);
                if(!dev.updateStorageBufferChecked(target,data.data()+r.first,bytes,r.first*sizeof(T)))return false;
                streamBytes+=bytes;written.bytes+=bytes;++written.regions;
            }
            return true;
        };
        if(!upload(bvh.triangles,triPlan,dst.tri,written.triangleBytes)||
           !upload(bvh.nodes,nodePlan,dst.node,written.nodeBytes)||!dev.gpuHealthy())return false;
        dst.packet=std::move(candidate);dst.valid=true;
        active_=next;written.residentCapacityBytes=residentCapacityBytes();stats_=written;
        return true;
    }
    void markRead(gfx::Device& dev)noexcept{
        if(!ready()||device_!=&dev)return;
        auto& slot=slots_[size_t(active_)];
        const auto f=dev.gpuSubmissionFence();
        if(!f)slot.unfenced=true;
        else slot.lastFence=std::max(slot.lastFence,f);
    }
    // Real full-device idle, not merely a compute marker.
    void afterGpuIdle()noexcept{for(auto& s:slots_){s.lastFence=0;s.unfenced=false;}}
    bool shutdown(){
        if(device_){
            for(const auto& s:slots_)
                if(s.unfenced||(s.lastFence&&device_->gpuCompletedFence()<s.lastFence))return false;
            for(auto& s:slots_){
                if(s.tri.valid())device_->destroyBuffer(s.tri);
                if(s.node.valid())device_->destroyBuffer(s.node);
            }
        }
        slots_={};device_=nullptr;active_=-1;stats_={};return true;
    }
private:
    struct Slot {
        gfx::BufferHandle tri{},node{};
        size_t triCapacity=0,nodeCapacity=0;
        GiGpuBvh packet;
        uint64_t lastFence=0;
        bool valid=false,unfenced=false;
    };
    template<class T>static bool same(const std::vector<T>& a,const std::vector<T>& b)noexcept{
        return a.size()==b.size()&&(a.empty()||std::memcmp(a.data(),b.data(),a.size()*sizeof(T))==0);
    }
    static gfx::BufferHandle allocate(gfx::Device& dev,size_t bytes){
        gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Immutable;
        d.size=bytes;d.label="Luma paged BVH publication slot";return dev.createBuffer(d);
    }
    gfx::Device* device_=nullptr;
    std::array<Slot,2> slots_{};
    int active_=-1;
    Stats stats_{};
};
} // namespace aiverse::render
