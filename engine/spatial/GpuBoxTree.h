#pragma once
#include "engine/compute/shaders/generated/loose_tree.h"
#include "engine/fledge/SpaceIndex.h"
#include "GpuComputeKernel.h"
#include <cstring>

namespace nemi::spatial {

// Which of many boxes meet a box, on the GPU: one thread per question walks an R-tree that Fledge makes
// (fledge::boxTree) in whole numbers and gives the ids in ascending order. A row holds the maxResults smallest ids and
// how many there are in all.
struct alignas(16) GpuBoxTreeNode {
    std::array<int32_t,4> lo{},hi{};
    std::array<uint32_t,4> info{};          // first entry, entry count, first child, child count
};
struct alignas(16) GpuBoxTreeEntry {
    std::array<int32_t,4> lo{},hi{};
    std::array<uint32_t,4> info{};          // id
};
static_assert(sizeof(GpuBoxTreeNode)==48&&sizeof(GpuBoxTreeEntry)==48);
struct GpuBoxTreePacket {
    std::vector<GpuBoxTreeNode> nodes;          // the root first
    std::vector<uint32_t> children;
    std::vector<GpuBoxTreeEntry> entries;
};
struct alignas(16) GpuBoxTreeParams {
    std::array<uint32_t,4> info{}; // queries, max results, nodes, 0
};
// False if a box does not fit 32 bits or an id is not from 0 to 2^32-1.
inline bool packGpuBoxes(std::span<const fledge::SpaceBox> boxes,GpuBoxTreePacket& out){
    out={};
    const auto rows=fledge::boxTree(boxes);
    if(rows.size()<3)return false;
    out.nodes.resize(size_t(rows[0]));out.children.resize(size_t(rows[1]));out.entries.resize(size_t(rows[2]));
    const int32_t* at=rows.data()+3;
    const auto take=[&](auto& to){if(!to.empty())std::memcpy(static_cast<void*>(to.data()),at,to.size()*sizeof(to[0]));at+=to.size()*sizeof(to[0])/4;};
    take(out.nodes);take(out.children);take(out.entries);
    return true;
}

class GpuBoxTree {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,5);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::loose_tree::query()},"SPATIUM GPU box tree");
    }
    // queries: int4 lo, int4 hi per box; rows: queries*(maxResults+1) uints [count, ids ascending...].
    bool query(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle children,gfx::BufferHandle entries,gfx::BufferHandle queries,
               gfx::BufferHandle rows,const GpuBoxTreeParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[1]>4096||!p.info[2]||
           !gpuBuffersDistinct({nodes,children,entries,queries,rows}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,nodes,size_t(p.info[2])*sizeof(GpuBoxTreeNode))||!bufferFits(d,queries,size_t(p.info[0])*32)||
           !bufferFits(d,rows,size_t(p.info[0])*(p.info[1]+1)*4))return false;
        return set_.encode(d,0,{nodes,children,entries,queries,rows},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
