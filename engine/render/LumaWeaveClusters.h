// LumaWeave bounded 3D clustered light candidate index.
// World-metre axis-aligned cells are a first portable CPU/reference path;
// they are NOT a screen-space 16x16 tile/G-buffer GPU implementation.
// Every cluster stores a capped CSR fast list. On overflow the caller MUST
// scan ALL registry lights and apply exact per-receiver radius/cone tests.
// This fail-open correctness rule avoids silently losing light energy.
#pragma once
#include "LumaWeaveLights.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::render {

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

    LumaClusterBuildStats rebuild(const LumaWeaveRegistry& sources,LumaClusterConfig config);

    bool ready() const {return !cells_.empty();}
    uint64_t sourceRevision() const {return revision_;}
    uint64_t buildGeneration() const {return buildGeneration_;}
    LumaClusterConfig config() const {return config_;}
    bool bounded() const {return bounded_;}
    size_t references() const {return fast_.size();}

    LumaClusterCsrPacket exportCsr(const LumaWeaveRegistry& registry) const;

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
    // LampCell of engine/fledge/lamp_cells.fdg.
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
LumaClusterConfig lumaFitClusterConfig(const LumaWeaveRegistry& sources,float targetCell=1.0f,
                                       uint32_t maxFastPerCell=LumaWeaveClusters::kMaxFastPerCell);

} // namespace nemi::render
