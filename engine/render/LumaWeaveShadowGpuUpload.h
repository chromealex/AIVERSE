// Immutable same-submission transport. No depth texture ownership: the
// Renderer3D atlas owner keeps the resources live through the real fence.
// Optional diagnostic tail is writable by the current hybrid kernel only.
// The code is Fledge: engine/fledge/luma_send.fdg.
#pragma once
#include "LumaWeaveShadowGpuPacket.h"
#include <memory>

namespace nemi::render {
// Diagnostic tail (not part of immutable packet ABI). Each hybrid visibility
// evaluation increments one route; rayQueries counts actual traversal calls.
struct LumaVsmGpuCounters {
    uint32_t mapHits=0,mapMisses=0,rayOnly=0,unshadowed=0;
    uint32_t rayQueries=0,reserved0=0,reserved1=0,reserved2=0;
    uint64_t evaluations()const{return uint64_t(mapHits)+mapMisses+rayOnly+unshadowed;}
    bool valid(uint64_t maximum)const{
        return evaluations()<=maximum&&rayQueries<=uint64_t(mapMisses)+rayOnly&&
            !reserved0&&!reserved1&&!reserved2;
    }
};
static_assert(sizeof(LumaVsmGpuCounters)==32);
struct LumaVsmGpuBinding {
    gfx::BufferHandle sidecar{};
    gfx::TextureHandle atlas{},table{};
    ShadowVisibilityStamp stamp{};
    uint64_t clusterGeneration=0;
    uint32_t sourceCount=0,mapCount=0;
    size_t bytes=0;
    uint32_t wordBase=0; // 16-byte word offset: cells and candidates come first
    uint32_t counterWord=0; // optional diagnostic tail, absolute 16-byte word offset
    bool valid()const{return sidecar.valid()&&atlas.valid()&&table.valid()&&stamp.valid()&&
        clusterGeneration&&sourceCount&&mapCount&&bytes<=kLumaVsmMaxPacketBytes;}
};
class LumaVsmGpuUpload {
public:
    static constexpr size_t kSlots=3;
    LumaVsmGpuUpload()=default;
    LumaVsmGpuUpload(const LumaVsmGpuUpload&)=delete;
    LumaVsmGpuUpload& operator=(const LumaVsmGpuUpload&)=delete;
    bool publish(gfx::Device& d,const LumaVsmGpuPacket& packet,
                 const LumaGpuInputPacket& sources,uint64_t geometry,bool diagnostics=false);
    void revoke(){current_={};}
    LumaVsmGpuBinding bindingForFrame(const gfx::Device& d,uint64_t source,
            uint64_t cluster,uint64_t geometry)const{
        return device_==&d&&current_.valid()&&d.gpuHealthy()&&
            current_.stamp.frameFence==d.gpuSubmissionFence()&&
            current_.stamp.sourceRevision==source&&current_.clusterGeneration==cluster&&
            current_.stamp.geometryRevision==geometry?current_:LumaVsmGpuBinding{};
    }
    void collect(gfx::Device& d);
    bool canRelease()const;
    bool shutdown();
private:
    std::array<int64_t,kSlots*3> slots_{}; // a buffer, its fence, its bytes
    gfx::Device* device_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    uint64_t lastFence_=0;
    LumaVsmGpuBinding current_{};
};
} // namespace nemi::render
