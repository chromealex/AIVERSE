// TerraWeave: one deterministic terrain patch for BOTH visual geometry
// and authoritative collision, built from the same Earthworks height source.
// The host controls ECS tick barriers, GPU lifetime, navmesh and save/replay.
#pragma once
#include "engine/world/TerraWeaveEarthworks.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/world/TerraWeaveSnowRefinement.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct TerrainPatch {
    world::Cell cell{};
    uint32_t resolution=0; // samples per side; 2..129
    int32_t cellSizeMetres=0;
    uint64_t sourceRevision=0;
    std::vector<int32_t> heightsCm;
    // One world-space collision triangle per matching visible triangle.
    // The winding/diagonal matches readChunkCollision: (a,c,b), (a,d,c).
    std::vector<world::Triangle> collision;
    // Trailing to preserve positional initializers from older terrain tests.
    // Adaptive LOD is GPU presentation only; never publish its morphed
    // edge geometry to the authoritative collision owner.
    bool presentationOnly=false;
    // Mesh vertices are local to the chunk; the owner can build the RHI
    // Model using the SAME heights and triangle ordering.
    size_t triangleCount() const {return collision.size();}
    // Derived topology, not a second height authority. A cut patch uses
    // its exact triangle soup for both rendering and native collision.
    bool clippedSurface=false;
    uint64_t surfaceEpoch=0;
    std::vector<RectCm> surfaceHoles; // conservative X/Z nav exclusion bounds
    // Optional optical snow depth at the SAME physical height vertices.
    // Empty for every legacy/non-snow patch. Not serialized soil state.
    std::vector<uint16_t> snowDepthCm;
    // Refined full-height snow patch, not a cavity or visual-only LOD.
    // 0 = original uniform topology; otherwise the nested grid has
    // canonical coarse or fine edge segments as specified by this mask.
    uint32_t snowBaseResolution=0;
    uint8_t snowFineEdges=0;
};

// Heights and triangles in Fledge: engine/fledge/terrain_patch.fdg, TerrainPatch.cpp.
TerrainPatch bakeEarthworksTerrainPatch(const EarthworksLayer& earth,world::Cell cell,
                                        int32_t cellSizeMetres,uint32_t resolution);

inline bool validTerrainPatchTopology(const TerrainPatch& patch) {
    if(patch.resolution<2||patch.resolution>129)return false;
    if(!patch.snowDepthCm.empty()&&
       (!patch.surfaceEpoch||patch.clippedSurface||patch.presentationOnly||
        patch.snowDepthCm.size()!=size_t(patch.resolution)*patch.resolution||
        std::any_of(patch.snowDepthCm.begin(),patch.snowDepthCm.end(),[](auto d){return d>20000;})))return false;
    if(patch.snowBaseResolution){
        const auto count=snowNestedTriangleCount(patch.snowBaseResolution,
                                                patch.resolution,patch.snowFineEdges);
        return count&&patch.surfaceEpoch&&!patch.clippedSurface&&!patch.presentationOnly&&
            patch.surfaceHoles.empty()&&patch.snowDepthCm.size()==size_t(patch.resolution)*patch.resolution&&
            patch.heightsCm.size()==patch.snowDepthCm.size()&&patch.collision.size()==count;
    }
    if(patch.snowFineEdges)return false;
    if(patch.clippedSurface)return patch.surfaceEpoch&&!patch.presentationOnly&&
        !patch.surfaceHoles.empty()&&patch.collision.size()<=65534;
    return patch.surfaceHoles.empty()&&patch.collision.size()==size_t(patch.resolution-1)*size_t(patch.resolution-1)*2;
}

// Compose a full-height derived layer on the existing fixed terrain grid.
// The substrate is never edited. Exactly the same heights and diagonal
// become the render model and the native collision triangles. A clipped
// patch has a different topology owner and cannot enter this path.
TerrainPatch composeTerrainHeightOverlay(TerrainPatch patch,uint64_t epoch,
                                         const std::function<int32_t(int64_t,int64_t)>& offsetCm,bool snowAppearance=false,
                                         uint32_t snowBase=0,uint8_t snowEdges=0);

struct TerrainCollisionRange {
    world::Cell cell{};
    uint32_t firstId=0;
    uint32_t count=0;
    uint64_t revision=0;
    std::vector<uint64_t> generations;
    bool clippedSurface=false;
    uint64_t surfaceEpoch=0;
};

// Transactionally replace the terrain triangles owned by this adapter.
// The host must reserve a unique nonzero collider-ID range for each tile,
// disjoint from gameplay actors and OTHER streamed terrain tiles.
// All validations are performed BEFORE the authoritative SpatialWorld is
// mutated in place; a rejected triangle cannot corrupt the old map.
class TerrainCollisionPublisher {
public:
    const std::map<world::Cell,TerrainCollisionRange>& ranges() const {
        return active_;
    }
    void publish(world::SpatialWorld& spatial,const TerrainPatch& patch,
                 uint32_t firstId) {
        const size_t count=patch.collision.size();
        if(!firstId || (!count&&!patch.clippedSurface) || count>65534u ||
           (count&&uint64_t(firstId)+count-1>UINT32_MAX))
            throw std::invalid_argument("TerraWeave terrain collider ID range");
        if(patch.presentationOnly)
            throw std::invalid_argument(
                "TerraWeave visual LOD cannot replace authoritative collision");
        if(!validTerrainPatchTopology(patch))
            throw std::invalid_argument("TerraWeave invalid terrain topology");
        const uint64_t limit=uint64_t(firstId)+count;
        for(const auto& [tile,old]:active_) {
            if(tile==patch.cell||!count||!old.count)continue;
            const uint64_t a=old.firstId,b=a+old.count;
            if(uint64_t(firstId)<b && a<limit)
                throw std::invalid_argument("TerraWeave overlapping terrain collider ranges");
        }
        if(owner_&&owner_!=&spatial)throw std::logic_error("TerraWeave collision world mismatch");
        const auto old=active_.find(patch.cell);
        if(old!=active_.end()&&!owns(spatial,old->second))
            throw std::logic_error("TerraWeave collision lease changed");
        // Do not steal a foreign actor collider ID.
        for(uint64_t i=firstId;i<limit;++i) {
            const bool owned=old!=active_.end() &&
                i>=old->second.firstId &&
                i<uint64_t(old->second.firstId)+old->second.count;
            if(!owned && spatial.colliders().contains(uint32_t(i)))
                throw std::invalid_argument("TerraWeave terrain collider ID occupied");
        }
        // Prevalidate everything that can fail BEFORE touching the live
        // SpatialWorld, then mutate it in place (no full-world deep copy
        // per tile publish). On a validation failure nothing changes.
        for(size_t i=0;i<count;++i)
            if(!world::SpatialWorld::validTriangle(patch.collision[i]))
                throw std::invalid_argument("TerraWeave collision triangle rejected");
        auto next=active_;
        auto& lease=next.insert_or_assign(patch.cell,TerrainCollisionRange{
            patch.cell,firstId,uint32_t(count),patch.sourceRevision,{},patch.clippedSurface,patch.surfaceEpoch}).first->second;
        lease.generations.resize(count);
        const auto install=[&](world::SpatialWorld& target){
            if(old!=active_.end())for(size_t i=0;i<old->second.count;++i)
                if(!target.removeIfGeneration(old->second.firstId+uint32_t(i),old->second.generations[i]))
                    throw std::logic_error("TerraWeave collision lease changed");
            for(size_t i=0;i<count;++i){
                const uint32_t id=firstId+uint32_t(i);
                if(!target.addTriangle(id,patch.collision[i]))
                    throw std::logic_error("TerraWeave prevalidated collision triangle rejected");
                lease.generations[i]=target.colliderGeneration(id);
            }
        };
        // Topology changes can alter the count/range. Stage in an isolated
        // copy and conditionally exchange the canonical world; caller holds
        // reader exclusion. Ordinary terrain preserves its existing path.
        if(patch.surfaceEpoch||patch.clippedSurface||
           (old!=active_.end()&&(old->second.clippedSurface||old->second.surfaceEpoch))){
            const auto version=spatial.mutationVersion();
            auto candidate=spatial;
            install(candidate);
            if(!spatial.publishCopyIfCurrent(std::move(candidate),version))
                throw std::logic_error("TerraWeave collision world changed before cut commit");
        }else install(spatial);
        active_.swap(next);owner_=&spatial;
    }
    void unload(world::SpatialWorld& spatial,world::Cell cell) {
        const auto it=active_.find(cell);
        if(it==active_.end())return;
        if(owner_!=&spatial||!owns(spatial,it->second))throw std::logic_error("TerraWeave retire lease changed");
        const auto& lease=it->second;
        if(lease.clippedSurface||lease.surfaceEpoch){
            const auto version=spatial.mutationVersion();auto candidate=spatial;
            for(size_t i=0;i<lease.count;++i)
                if(!candidate.removeIfGeneration(lease.firstId+uint32_t(i),lease.generations[i]))
                    throw std::logic_error("TerraWeave cut retire lease changed");
            if(!spatial.publishCopyIfCurrent(std::move(candidate),version))throw std::logic_error("TerraWeave cut retire world changed");
        }else for(size_t i=0;i<lease.count;++i)
            if(!spatial.removeIfGeneration(lease.firstId+uint32_t(i),lease.generations[i]))throw std::logic_error("TerraWeave retire lease changed");
        active_.erase(it);if(active_.empty())owner_=nullptr;
    }
private:
    static bool owns(const world::SpatialWorld& spatial,const TerrainCollisionRange& range){
        if(range.generations.size()!=range.count)return false;
        for(size_t i=0;i<range.count;++i)if(!range.generations[i]||spatial.colliderGeneration(range.firstId+uint32_t(i))!=range.generations[i])return false;
        return true;
    }
    world::SpatialWorld* owner_=nullptr;
    std::map<world::Cell,TerrainCollisionRange> active_;
};

} // namespace nemi::terraweave
