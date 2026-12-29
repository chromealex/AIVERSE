// Transactional sparse GPU publication for the explicit expanded Luma BVH.
// Two bounded buffer pairs are owned by the existing Luma producer. The
// active pair is never modified by a candidate publication. Checked partial
// writes, including a failed last range, cannot corrupt the active packet.
// The code is Fledge: engine/fledge/luma_send.fdg.
#pragma once
#include "GiGpuBvhValidator.h"
#include "LumaGpuAlphaPacket.h"
#include "LumaGpuReliefPacket.h"
#include "LumaGpuTerrainReliefNativePacket.h"
#include "../gfx/Gfx.h"
#include <array>
#include <functional>
#include <type_traits>
#include <utility>

namespace nemi::render {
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
    size_t residentCapacityBytes()const noexcept;

    // Only the owning render thread, outside an encoder, on a backend with
    // a real submission/completion timeline. The producer separately checks
    // its pending compute ticket. A slot can be reused only after all of its
    // prior reads and uploads have completed.
    bool publish(gfx::Device& dev,const GiGpuBvh& bvh);
    bool publishAlpha(gfx::Device& dev,LumaGpuAlphaPacket&& alpha);
    // The trusted encoder receives only the inactive slot and must encode
    // all initialization, expansion and refit passes in this submission.
    // Success is an encoded candidate, NOT a completed/validated GPU packet.
    // Consumers must bind status and admit only the exact current frame.
    template<class Encode>
    bool publishGpuRefit(gfx::Device& dev,size_t triangles,size_t nodes,Encode&& encode,size_t extraNodes=0){
        return publishMade(dev,triangles,nodes,extraNodes,const_cast<void*>(static_cast<const void*>(&encode)),
            [](void* user,int32_t tri,int32_t node,int32_t status)->bool {
                return (*static_cast<std::remove_reference_t<Encode>*>(user))(gfx::BufferHandle{uint32_t(tri)},
                    gfx::BufferHandle{uint32_t(node)},gfx::BufferHandle{uint32_t(status)});
            });
    }
    void markRead(gfx::Device& dev)noexcept;
    // Real full-device idle, not merely a compute marker.
    void afterGpuIdle()noexcept{for(auto& s:slots_){s.lastFence=0;s.unfenced=false;}}
    bool shutdown();
private:
    // Only the same-view producer may upload ALR2, after preparing its
    // matching native pipeline and rechecking the live source receipts.
    friend class LumaWeaveScreenMetal;
    bool publishRelief(gfx::Device& dev,LumaGpuReliefPacket&& relief);
    bool publishTerrainRelief(gfx::Device& dev,const LumaGpuTerrainReliefNativePacket& terrain,
            uint64_t sceneToken,uint64_t revision);
    bool publishPhysical(gfx::Device& dev,const GiGpuBvh& bvh,const std::function<bool()>& current={});
    bool publishMade(gfx::Device& dev,size_t triangles,size_t nodes,size_t extraNodes,void* user,
                     bool (*encode)(void*,int32_t,int32_t,int32_t));
    struct Slot { // PagedSlot of luma_send.fdg
        int64_t triCapacity=0,nodeCapacity=0,lastFence=0;
        gfx::BufferHandle tri{},node{},status{};
        bool valid=false,unfenced=false,gpuRefit=false;
    };
    gfx::Device* device_=nullptr;
    std::array<Slot,2> slots_{};
    std::array<GiGpuBvh,2> packets_{}; // what is in the buffers of a valid slot
    int32_t active_=-1;
    Stats stats_{};
};
} // namespace nemi::render
