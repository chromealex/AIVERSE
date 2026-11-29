// LumaWeave bounded 3D clustered light candidate index.
// World-metre axis-aligned cells are a first portable CPU/reference path;
// they are NOT a screen-space 16x16 tile/G-buffer GPU implementation.
// Every cluster stores a capped CSR fast list. On overflow the caller MUST
// scan ALL registry lights and apply exact per-receiver radius/cone tests.
// This fail-open correctness rule avoids silently losing light energy.
#pragma once
#include "LumaWeaveLights.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace aiverse::render {

struct LumaClusterConfig {
    float3 origin{};
    float3 cellSize{8,8,8};
    int nx=8,ny=4,nz=8;
    uint32_t maxFastPerCell=48;
    size_t maxFastReferences=1u<<20;
    // Opt-in: when every source's bounds lie inside the grid, receivers outside
    // it get no light (no full scan). Ignored (stays conservative) otherwise.
    bool bounded=false;
};

struct LumaClusterBuildStats {
    size_t clusters=0,sources=0;
    size_t occupied=0,overflows=0;
    size_t references=0,spatialTests=0;
    size_t maxCellLights=0;     // largest per-cluster total (fast list + overflow)
    bool bounded=false;         // every source's bounds lie inside the grid
    uint64_t registryRevision=0;
};

struct LumaClusterCandidates {
    std::span<const uint32_t> fastIndices{};
    bool requiresFullScan=true; // TRUE outside grid or on per-cluster cap/budget overflow
    uint32_t potentialCount=0;
};

// ABI suitable for a Metal/Vulkan read-only structured buffer.
// Flags bit0: the fast list was truncated, MUST use full light registry.
struct LumaGpuClusterEntry {
    uint32_t first=0,count=0,total=0,flags=0;
};
static_assert(sizeof(LumaGpuClusterEntry)==16);
struct LumaClusterCsrPacket {
    LumaClusterConfig config{};
    uint64_t sourceRevision=0;
    uint64_t buildGeneration=0;
    bool bounded=false; // grid encloses every source: receivers outside get no light
    std::vector<LumaGpuClusterEntry> cells;
    std::vector<uint32_t> indices;
};

class LumaWeaveClusters {
public:
    static constexpr size_t kMaxCells=16384;
    static constexpr uint32_t kMaxFastPerCell=64;

    LumaClusterBuildStats rebuild(const LumaWeaveRegistry& sources,
                                  LumaClusterConfig config) {
        const auto finite=[](float3 v) {
            return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);
        };
        if(!finite(config.origin)||!finite(config.cellSize)||
           config.cellSize.x<.25f||config.cellSize.y<.25f||config.cellSize.z<.25f ||
           config.cellSize.x>10000||config.cellSize.y>10000||config.cellSize.z>10000||
           config.nx<1||config.ny<1||config.nz<1||
           config.nx>256||config.ny>256||config.nz>256||
           uint64_t(config.nx)*uint64_t(config.ny)*uint64_t(config.nz)>kMaxCells ||
           !config.maxFastPerCell || config.maxFastPerCell>kMaxFastPerCell ||
           !config.maxFastReferences ||config.maxFastReferences>kMaxCells*kMaxFastPerCell)
            throw std::invalid_argument("invalid LumaWeave cluster budget/volume");

        // Flat per-cell counters and one (cell, light) list, then a stable
        // counting sort: same lists and order as per-cell buckets, without
        // thousands of small allocations per rebuild (moving lights rebuild
        // every frame).
        const size_t n=size_t(config.nx)*size_t(config.ny)*size_t(config.nz);
        std::vector<uint32_t> totals(n,0),fastCounts(n,0);
        std::vector<uint8_t> overflows(n,0);
        std::vector<std::pair<uint32_t,uint32_t>> hits;   // accepted (cell, light), light order
        hits.reserve(std::min<size_t>(config.maxFastReferences,sources.lights().size()*64));
        LumaClusterBuildStats stats;
        stats.clusters=n;
        stats.sources=sources.lights().size();
        stats.registryRevision=sources.revision();
        size_t used=0;
        bool bounded=config.bounded;
        const auto axis=[](float3 v,int a){return a==0?v.x:a==1?v.y:v.z;};
        const int dims[3]={config.nx,config.ny,config.nz};
        for(uint32_t id=0;id<sources.lights().size();++id) {
            const auto& light=sources.lights()[id];
            const auto box=lumaLightBounds(light); // tubes reach past their radius
            int lower[3]={},upper[3]={};
            bool intersectsGrid=true;
            for(int a=0;a<3;++a) {
                const double low=(double(axis(box.min,a))-
                                  axis(config.origin,a))/axis(config.cellSize,a);
                const double high=(double(axis(box.max,a))-
                                   axis(config.origin,a))/axis(config.cellSize,a);
                if(low<0 || high>=dims[a])bounded=false;
                if(high<0 || low>=dims[a]){intersectsGrid=false;break;}
                lower[a]=int(std::clamp(std::floor(low),0.0,double(dims[a]-1)));
                upper[a]=int(std::clamp(std::floor(high),0.0,double(dims[a]-1)));
            }
            if(!intersectsGrid)continue;
            for(int z=lower[2];z<=upper[2];++z)
            for(int y=lower[1];y<=upper[1];++y)
            for(int x=lower[0];x<=upper[0];++x) {
                const float3 lo{config.origin.x+x*config.cellSize.x,
                                config.origin.y+y*config.cellSize.y,
                                config.origin.z+z*config.cellSize.z};
                const float3 hi=lo+config.cellSize;
                ++stats.spatialTests;
                double dsquared=0;
                for(int a=0;a<3;++a) {
                    const double p=axis(light.position,a);
                    const double d=std::max({double(axis(lo,a))-p,0.0,
                                             p-double(axis(hi,a))});
                    dsquared+=d*d;
                }
                if(light.kind!=LumaLightKind::Tube &&
                   dsquared>double(light.radius)*light.radius)continue;
                const size_t linear=size_t(x)+size_t(config.nx)*
                                    (size_t(y)+size_t(config.ny)*size_t(z));
                ++totals[linear];
                if(fastCounts[linear]<config.maxFastPerCell &&
                   used<config.maxFastReferences) {
                    hits.push_back({uint32_t(linear),id});
                    ++fastCounts[linear];
                    ++used;
                } else overflows[linear]=1;
            }
        }
        std::vector<Cell> next(n);
        uint32_t offset=0;
        for(size_t c=0;c<n;++c) {
            stats.maxCellLights=std::max<size_t>(stats.maxCellLights,totals[c]);
            if(totals[c])++stats.occupied;
            if(overflows[c])++stats.overflows;
            next[c]={offset,fastCounts[c],totals[c],overflows[c]!=0};
            offset+=fastCounts[c];
        }
        std::vector<uint32_t> nextIndices(used);
        std::vector<uint32_t> cursor(n);
        for(size_t c=0;c<n;++c)cursor[c]=next[c].first;
        for(const auto& [cell,id]:hits)nextIndices[cursor[cell]++]=id;
        stats.references=nextIndices.size();
        stats.bounded=bounded;
        if(buildGeneration_==std::numeric_limits<uint64_t>::max())
            throw std::overflow_error("LumaWeave cluster build generation exhausted");
        cells_.swap(next);
        fast_.swap(nextIndices);
        config_=config;
        bounded_=bounded;
        revision_=sources.revision();
        ++buildGeneration_;
        return stats;
    }

    bool ready() const {return !cells_.empty();}
    uint64_t sourceRevision() const {return revision_;}
    uint64_t buildGeneration() const {return buildGeneration_;}
    LumaClusterConfig config() const {return config_;}
    bool bounded() const {return bounded_;}
    size_t references() const {return fast_.size();}

    LumaClusterCsrPacket exportCsr(const LumaWeaveRegistry& registry) const {
        if (!ready() || registry.revision()!=revision_)
            throw std::logic_error("cannot export stale/unconfigured LumaWeave clusters");
        LumaClusterCsrPacket result;
        result.config=config_;
        result.sourceRevision=revision_;
        result.buildGeneration=buildGeneration_;
        result.bounded=bounded_;
        result.indices=fast_;
        result.cells.reserve(cells_.size());
        for(const auto& c:cells_) result.cells.push_back(
            {c.first,c.count,c.total,c.overflow?1u:0u});
        return result;
    }

    LumaClusterCandidates query(float3 p,const LumaWeaveRegistry& sources) const {
        if(sources.revision()!=revision_)
            throw std::logic_error("stale LumaWeave cluster/light snapshot");
        if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))
            throw std::invalid_argument("nonfinite LumaWeave receiver position");
        if(!ready())return {};
        const auto index=[&](double v,double o,double cell,int dim)->int {
            const double rel=(v-o)/cell;
            if(rel<0 || rel>=dim)return -1;
            return int(rel);
        };
        const int x=index(p.x,config_.origin.x,config_.cellSize.x,config_.nx);
        const int y=index(p.y,config_.origin.y,config_.cellSize.y,config_.ny);
        const int z=index(p.z,config_.origin.z,config_.cellSize.z,config_.nz);
        if(x<0||y<0||z<0) { // outside: no light when bounded, else full slow path
            if(bounded_)return {{},false,0};
            return {};
        }
        const auto& cell=cells_[size_t(x)+size_t(config_.nx)*
                               (size_t(y)+size_t(config_.ny)*size_t(z))];
        if (!cell.count) return {{},cell.overflow,cell.total};
        return {std::span<const uint32_t>(fast_.data()+cell.first,cell.count),
                cell.overflow,cell.total};
    }

private:
    struct Cell {uint32_t first=0,count=0,total=0;bool overflow=false;};
    LumaClusterConfig config_{};
    std::vector<Cell> cells_;
    std::vector<uint32_t> fast_;
    uint64_t revision_=0,buildGeneration_=0;
    bool bounded_=false;
};

// Grid that encloses every source's bounds (so receivers outside it get no
// light and never fall back to a full registry scan), with cubic cells of
// about `targetCell` metres, enlarged until the cell count fits kMaxCells.
// No sources: a single cell at the origin.
inline LumaClusterConfig lumaFitClusterConfig(const LumaWeaveRegistry& sources,
                                              float targetCell=1.0f,
                                              uint32_t maxFastPerCell=LumaWeaveClusters::kMaxFastPerCell) {
    LumaClusterConfig config;
    config.maxFastPerCell=maxFastPerCell;
    config.maxFastReferences=LumaWeaveClusters::kMaxCells*maxFastPerCell;
    config.bounded=true;
    if(!std::isfinite(targetCell)||targetCell<.25f)targetCell=.25f;
    if(sources.lights().empty()) {
        config.cellSize={targetCell,targetCell,targetCell};config.nx=config.ny=config.nz=1;
        return config;
    }
    float3 lo{1e30f,1e30f,1e30f},hi{-1e30f,-1e30f,-1e30f};
    for(const auto& light:sources.lights()) {
        const auto b=lumaLightBounds(light);
        lo={std::min(lo.x,b.min.x),std::min(lo.y,b.min.y),std::min(lo.z,b.min.z)};
        hi={std::max(hi.x,b.max.x),std::max(hi.y,b.max.y),std::max(hi.z,b.max.z)};
    }
    // Pad half a millimetre-scale margin so bounds on a cell face stay inside.
    const float pad=1e-3f;
    lo=lo-float3{pad,pad,pad};hi=hi+float3{pad,pad,pad};
    const float3 extent=hi-lo;
    float cell=targetCell;
    for(int attempt=0;attempt<64;++attempt) {
        const int nx=std::max(1,int(std::ceil(extent.x/cell)))+1;
        const int ny=std::max(1,int(std::ceil(extent.y/cell)))+1;
        const int nz=std::max(1,int(std::ceil(extent.z/cell)))+1;
        if(nx<=256&&ny<=256&&nz<=256&&uint64_t(nx)*ny*nz<=LumaWeaveClusters::kMaxCells) {
            config.origin=lo;config.cellSize={cell,cell,cell};
            config.nx=nx;config.ny=ny;config.nz=nz;
            return config;
        }
        cell*=1.15f;
    }
    throw std::invalid_argument("LumaWeave sources span too large a volume for the cluster grid");
}

} // namespace aiverse::render
