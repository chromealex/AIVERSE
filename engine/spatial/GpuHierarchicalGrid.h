#pragma once
#include "engine/compute/shaders/generated/level_grid.h"
#include "GpuComputeKernel.h"
#include "HierarchicalSpatial.h"
#include <map>

namespace nemi::spatial {

// GPU twin of the multi-level hash grid query (HierarchicalSpatial::query,
// SPATIUM stage 47). packGpuHierarchicalGrid takes a snapshot: per level a
// table of occupied cells sorted by (z, y, x), each listing the entries that
// cover it; entries spanning more than kGpuHGridMaxEntryCells cells, the
// oversized fallback and levels coarser than 2^30 go to a scan list. One GPU
// thread per query box enumerates the query's cells on each level (binary
// search in the level table; wide queries scan the level's table instead) and
// reports an entry only from the cell holding the lower corner of the
// entry/query overlap, so every id is reported once. Rows hold ascending ids
// and equal HierarchicalSpatial::query bit for bit. 3D, int32 coordinates,
// uint32 ids (packing fails otherwise); rows hold the maxResults smallest
// ids (count is the full count).
inline constexpr uint32_t kGpuHGridMaxEntryCells=64;
inline constexpr uint32_t kGpuHGridMaxQueryCells=256; // FEW in level_grid.fdg
struct alignas(16) GpuHGridLevel {
    std::array<int32_t,4> cmin{},cmax{};   // occupied cell bounds
    std::array<uint32_t,4> info{};          // cell size, first cell, cell count, 0
};
struct alignas(16) GpuHGridCell {
    std::array<int32_t,4> key{};            // cell x, y, z, 0
    std::array<uint32_t,4> info{};          // first cell-entry slot, count, 0, 0
};
struct alignas(16) GpuHGridEntry {
    std::array<int32_t,4> lo{},hi{};
    std::array<uint32_t,4> info{};          // id
};
static_assert(sizeof(GpuHGridLevel)==48&&sizeof(GpuHGridCell)==32&&sizeof(GpuHGridEntry)==48);
struct GpuHGridPacket {
    std::vector<GpuHGridLevel> levels;
    std::vector<GpuHGridCell> cells;
    std::vector<uint32_t> cellEntries;      // entry indices
    std::vector<GpuHGridEntry> entries;
    std::vector<uint32_t> scan;             // entry indices checked by every query
};
struct alignas(16) GpuHGridParams {
    std::array<uint32_t,4> info{};          // queries, max results, levels, scan count
};
struct GpuHGridBuffers {
    gfx::BufferHandle levels,cells,cellEntries,entries,scan,queries,rows;
};
inline int64_t gpuHGridFloor(int64_t v,int64_t size){return v>=0?v/size:(v+1)/size-1;}

template<class Id>
bool packGpuHierarchicalGrid(const lib::algorithms::HierarchicalSpatial<3,Id>& grid,GpuHGridPacket& out){
    out={};
    bool ok=true;
    using Key=std::array<int32_t,3>;   // z, y, x (sort order)
    std::map<std::size_t,std::pair<int64_t,std::map<Key,std::vector<uint32_t>>>> levels;
    grid.visitEntries([&](std::size_t level,int64_t size,const Id& id,const auto& b){
        if constexpr(sizeof(Id)>4){if(uint64_t(id)>0xffffffffull)ok=false;}
        GpuHGridEntry e;
        for(int a=0;a<3;++a){
            if(b.min[a]<INT32_MIN||b.max[a]>INT32_MAX)ok=false;
            e.lo[a]=int32_t(std::clamp<int64_t>(b.min[a],INT32_MIN,INT32_MAX));
            e.hi[a]=int32_t(std::clamp<int64_t>(b.max[a],INT32_MIN,INT32_MAX));
        }
        e.info={uint32_t(id),0,0,0};
        const uint32_t index=uint32_t(out.entries.size());
        out.entries.push_back(e);
        if(size<=0||size>(int64_t(1)<<30)){out.scan.push_back(index);return;}
        std::array<int64_t,3> lo{},hi{};uint64_t cells=1;
        for(int a=0;a<3;++a){
            lo[a]=gpuHGridFloor(e.lo[a],size);hi[a]=gpuHGridFloor(e.hi[a],size);
            cells*=uint64_t(hi[a]-lo[a]+1);
            if(cells>kGpuHGridMaxEntryCells)break;
        }
        if(cells>kGpuHGridMaxEntryCells){out.scan.push_back(index);return;}
        auto& table=levels[level];table.first=size;
        for(int64_t z=lo[2];z<=hi[2];++z)for(int64_t y=lo[1];y<=hi[1];++y)for(int64_t x=lo[0];x<=hi[0];++x)
            table.second[{int32_t(z),int32_t(y),int32_t(x)}].push_back(index);
    });
    for(const auto& [level,table]:levels){
        GpuHGridLevel L;
        L.cmin={INT32_MAX,INT32_MAX,INT32_MAX,0};L.cmax={INT32_MIN,INT32_MIN,INT32_MIN,0};
        L.info={uint32_t(table.first),uint32_t(out.cells.size()),uint32_t(table.second.size()),0};
        for(const auto& [key,list]:table.second){
            GpuHGridCell c;c.key={key[2],key[1],key[0],0};
            c.info={uint32_t(out.cellEntries.size()),uint32_t(list.size()),0,0};
            out.cellEntries.insert(out.cellEntries.end(),list.begin(),list.end());
            for(int a=0;a<3;++a){L.cmin[a]=std::min(L.cmin[a],c.key[a]);L.cmax[a]=std::max(L.cmax[a],c.key[a]);}
            out.cells.push_back(c);
        }
        out.levels.push_back(L);
    }
    return ok;
}

class GpuHierarchicalGrid {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,7);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::level_grid::query()},"SPATIUM GPU multi-level grid");
    }
    // queries: int4 lo, int4 hi per box; rows: queries*(maxResults+1) uints.
    bool query(gfx::Device& d,const GpuHGridBuffers& b,const GpuHGridParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[1]>4096||
           !gpuBuffersDistinct({b.levels,b.cells,b.cellEntries,b.entries,b.scan,b.queries,b.rows}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.levels,size_t(p.info[2])*sizeof(GpuHGridLevel))||!bufferFits(d,b.scan,size_t(p.info[3])*4)||
           !bufferFits(d,b.queries,size_t(p.info[0])*32)||!bufferFits(d,b.rows,size_t(p.info[0])*(p.info[1]+1)*4))return false;
        return set_.encode(d,0,{b.levels,b.cells,b.cellEntries,b.entries,b.scan,b.queries,b.rows},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
