// Transactional sparse GPU publication for the explicit expanded Luma BVH.
// Two bounded buffer pairs are owned by the existing Luma producer. The
// active pair is never modified by a candidate publication. Checked partial
// writes, including a failed last range, cannot corrupt the active packet.
#pragma once
#include "GiGpuBvhValidator.h"
#include "GiGpuSparsePatch.h"
#include "LumaGpuAlphaPacket.h"
#include "LumaGpuReliefPacket.h"
#include "LumaGpuTerrainReliefNativePacket.h"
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
        bool full=false,reusedActive=false,gpuRefit=false; // GPU refit uses separate encode accounting
    };
    LumaWeavePagedGeometryUpload()=default;
    LumaWeavePagedGeometryUpload(const LumaWeavePagedGeometryUpload&)=delete;
    LumaWeavePagedGeometryUpload& operator=(const LumaWeavePagedGeometryUpload&)=delete;
    bool ready()const noexcept{return active_>=0;}
    gfx::BufferHandle triangles()const noexcept{return ready()?slots_[size_t(active_)].tri: gfx::BufferHandle{};}
    gfx::BufferHandle nodes()const noexcept{return ready()?slots_[size_t(active_)].node: gfx::BufferHandle{};}
    bool gpuRefitActive()const noexcept{return ready()&&slots_[size_t(active_)].gpuRefit;}
    gfx::BufferHandle status()const noexcept{return gpuRefitActive()?slots_[size_t(active_)].status:gfx::BufferHandle{};}
    const Stats& stats()const noexcept{return stats_;}
    size_t residentCapacityBytes()const noexcept{
        size_t bytes=0;
        for(const auto& s:slots_)bytes+=s.triCapacity*sizeof(GiGpuBvhTri)+s.nodeCapacity*sizeof(GiGpuBvhNode)+
            (s.status.valid()?sizeof(uint32_t):0);
        return bytes;
    }

    // Only the owning render thread, outside an encoder, on a backend with
    // a real submission/completion timeline. The producer separately checks
    // its pending compute ticket. A slot can be reused only after all of its
    // prior reads and uploads have completed.
    bool publish(gfx::Device& dev,const GiGpuBvh& bvh){
        if(!giValidateGpuBvh(bvh,GiGpuBvh::kMaxPagedTriangles).valid)return false;
        return publishPhysical(dev,bvh);
    }
    bool publishAlpha(gfx::Device& dev,LumaGpuAlphaPacket&& alpha){
        if(alpha.tail_.empty()||alpha.bvh_.triangles.empty()||alpha.bvh_.nodes.empty())return false;
        try{
            GiGpuBvh physical=std::move(alpha.bvh_);
            physical.nodes.insert(physical.nodes.end(),alpha.tail_.begin(),alpha.tail_.end());
            return publishPhysical(dev,physical);
        }catch(const std::exception&){return false;}
    }
private:
    // Only the same-view producer may upload ALR2, after preparing its
    // matching native pipeline and rechecking the live source receipts.
    friend class LumaWeaveScreenMetal;
    bool publishRelief(gfx::Device& dev,LumaGpuReliefPacket&& relief){
        if((dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)||
           relief.nodes_.empty()||
           relief.nodes_[0].meta[0]!=LumaGpuReliefPacket::kMagic||
           relief.bvh_.triangles.empty()||relief.bvh_.nodes.empty())return false;
        try{
            GiGpuBvh physical=std::move(relief.bvh_);
            physical.nodes.insert(physical.nodes.end(),relief.nodes_.begin(),relief.nodes_.end());
            return publishPhysical(dev,physical);
        }catch(const std::exception&){return false;}
    }
    bool publishTerrainRelief(gfx::Device& dev,const LumaGpuTerrainReliefNativePacket& terrain,
            uint64_t sceneToken,uint64_t revision){
        if(terrain.fixed()||terrain.logicalNodes()==0||terrain.triangleCount()!=terrain.triangles().size()||
           (dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan)||
           !terrain.current(dev,sceneToken,revision)||
           !giValidateGpuBvh(terrain.geometry_,GiGpuBvh::kMaxPagedTriangles).valid)return false;
        try{
            GiGpuBvh physical=terrain.geometry_;
            physical.nodes.insert(physical.nodes.end(),terrain.nodes_.begin(),terrain.nodes_.end());
            return publishPhysical(dev,physical,[&]{return terrain.current(dev,sceneToken,revision);});
        }catch(const std::exception&){return false;}
    }
    bool publishPhysical(gfx::Device& dev,const GiGpuBvh& bvh,const std::function<bool()>& current={}){
        const auto fence=dev.gpuSubmissionFence();
        if((device_&&device_!=&dev)||!fence||!dev.gpuHealthy()||
           !dev.canUpdateSharedBuffers()||bvh.triangles.empty()||
           bvh.triangles.size()>GiGpuBvh::kMaxPagedTriangles||bvh.nodes.size()>LumaGpuAlphaPacket::kMaxPhysicalNodes||
           (current&&!current()))return false;
        if(ready()&&!gpuRefitActive()&&slots_[size_t(active_)].valid&&
                    same(slots_[size_t(active_)].packet.triangles,bvh.triangles)&&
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
            nc=giGpuGrowCapacity(dst.nodeCapacity,bvh.nodes.size(),LumaGpuAlphaPacket::kMaxPhysicalNodes);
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
        if(current&&!current())return false;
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
           !upload(bvh.nodes,nodePlan,dst.node,written.nodeBytes)||!dev.gpuHealthy()||
           (current&&!current()))return false;
        dst.packet=std::move(candidate);dst.valid=true;dst.gpuRefit=false;
        active_=next;written.residentCapacityBytes=residentCapacityBytes();stats_=written;
        return true;
    }
public:
    // The trusted encoder receives only the inactive slot and must encode
    // all initialization, expansion and refit passes in this submission.
    // Success is an encoded candidate, NOT a completed/validated GPU packet.
    // Consumers must bind status and admit only the exact current frame.
    template<class Encode>
    bool publishGpuRefit(gfx::Device& dev,size_t triangles,size_t nodes,Encode&& encode,size_t extraNodes=0){
        const auto fence=dev.gpuSubmissionFence();
        if((device_&&device_!=&dev)||(dev.info().backend!=gfx::Backend::Metal&&
           !(dev.info().backend==gfx::Backend::Vulkan&&dev.supportsBufferPushConstantCompute(6)&&
             dev.supportsStorageBufferCopy()))||
           !fence||!dev.frameSerial()||!dev.gpuHealthy()||!dev.canUpdateSharedBuffers()||
           !triangles||triangles>GiGpuBvh::kMaxPagedTriangles||
           !nodes||nodes>2*triangles+4096||extraNodes>LumaGpuAlphaPacket::kMaxPhysicalNodes-nodes)return false;
        const int next=active_==0?1:0;
        auto& dst=slots_[size_t(next)];
        if(dst.unfenced||(dst.lastFence&&dev.gpuCompletedFence()<dst.lastFence))return false;
        size_t tc=0,nc=0;
        try{
            tc=giGpuGrowCapacity(dst.triCapacity,triangles,GiGpuBvh::kMaxPagedTriangles);
            nc=giGpuGrowCapacity(dst.nodeCapacity,nodes+extraNodes,LumaGpuAlphaPacket::kMaxPhysicalNodes);
        }catch(const std::exception&){return false;}
        const bool growTri=!dst.tri.valid()||tc>dst.triCapacity;
        const bool growNode=!dst.node.valid()||nc>dst.nodeCapacity;
        const bool newStatusNeeded=!dst.status.valid();
        gfx::BufferHandle tri{},node{},status{};
        if(growTri)tri=allocate(dev,tc*sizeof(GiGpuBvhTri));
        if(growNode)node=allocate(dev,nc*sizeof(GiGpuBvhNode));
        if(newStatusNeeded)status=allocate(dev,sizeof(uint32_t));
        if((growTri&&!tri.valid())||(growNode&&!node.valid())||(newStatusNeeded&&!status.valid())){
            for(auto h:{tri,node,status})if(h.valid())dev.destroyBuffer(h);
            return false;
        }
        device_=&dev;
        if(growTri){if(dst.tri.valid())dev.destroyBuffer(dst.tri);dst.tri=tri;dst.triCapacity=tc;}
        if(growNode){if(dst.node.valid())dev.destroyBuffer(dst.node);dst.node=node;dst.nodeCapacity=nc;}
        if(newStatusNeeded)dst.status=status;
        // GPU writes invalidate the CPU sparse mirror, even on failure.
        // Set the fence BEFORE the first possible write/exception.
        dst.valid=false;dst.gpuRefit=false;dst.packet={};dst.lastFence=fence;
        try{
            if(!encode(dst.tri,dst.node,dst.status)||!dev.gpuHealthy())return false;
        }catch(const std::exception&){return false;}
        dst.gpuRefit=true;active_=next;
        stats_={};stats_.gpuRefit=true;stats_.residentCapacityBytes=residentCapacityBytes();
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
                if(s.status.valid())device_->destroyBuffer(s.status);
            }
        }
        slots_={};device_=nullptr;active_=-1;stats_={};return true;
    }
private:
    struct Slot {
        gfx::BufferHandle tri{},node{},status{};
        size_t triCapacity=0,nodeCapacity=0;
        GiGpuBvh packet;
        uint64_t lastFence=0;
        bool valid=false,unfenced=false,gpuRefit=false;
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
