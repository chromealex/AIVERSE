// Sidecar for the future native Luma shadow kernels. The original 80-byte
// light buffer and CSR remain unchanged. No shader/resource ownership here.
// The code is Fledge: engine/fledge/shadow_packet.fdg.
#pragma once
#include "LumaWeaveGpuPacket.h"
#include "VirtualShadowLocalSampling.h"
#include <type_traits>

namespace nemi::render {
inline constexpr uint32_t kLumaVsmNoMap=UINT32_MAX;
inline constexpr uint32_t kLumaVsmPacketVersion=1;
struct alignas(16) LumaVsmGpuSource {
    std::array<uint32_t,4> identity{}; // key lo/hi, lifetime lo/hi
    std::array<uint32_t,4> route{}; // mode, compact map index or UINT32_MAX, ordinal, kind
};
static_assert(sizeof(LumaVsmGpuSource)==32);
struct alignas(16) LumaVsmGpuHeader {
    std::array<uint32_t,4> counts{}; // version, source count, map count, map offset in bytes
    std::array<uint32_t,4> worldGeometry{}; // world epoch lo/hi, geometry revision lo/hi
    std::array<uint32_t,4> sourceFence{}; // source revision lo/hi, submission fence lo/hi
};
static_assert(sizeof(LumaVsmGpuHeader)==48);
inline constexpr size_t kLumaVsmMaxPacketBytes=sizeof(LumaVsmGpuHeader)+
    LumaWeaveRegistry::kMaxSources*sizeof(LumaVsmGpuSource)+kLocalShadowLayers*sizeof(LocalShadowSampleUniforms);
struct LumaVsmGpuPacket {
    ShadowVisibilityStamp stamp{};
    uint64_t clusterGeneration=0;
    LocalShadowRasterBank::Binding binding{};
    LumaVsmGpuHeader header{};
    std::vector<LumaVsmGpuSource> sources;
    std::vector<LocalShadowSampleUniforms> maps;
    size_t bytes()const{return sizeof(header)+sources.size()*sizeof(LumaVsmGpuSource)+maps.size()*sizeof(LocalShadowSampleUniforms);}
    std::vector<uint8_t> serialize()const; // as it lies in the buffer
    // Reconstructs the canonical projections from the actual uploaded lights and
    // bound map identities: misrouted maps or edited bytes never reach the GPU.
    bool matches(const LumaGpuInputPacket& p,uint64_t geometry,uint64_t fence)const;
};
static_assert(std::is_trivially_copyable_v<LumaGpuLight>);

bool packLumaVsmGpuPacket(const LumaWeaveRegistry& certifiedSources,
        const LumaGpuInputPacket& current,const LocalShadowRasterBank::Binding& binding,
        const LocalShadowProjectionSet& projections,ShadowVisibilityStamp stamp,
        LumaVsmGpuPacket& out);
} // namespace nemi::render
