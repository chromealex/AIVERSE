// TerraWeave: bounded, sparse grass patch management and soil disturbance. The work is in Fledge: engine/fledge/grass_cover.fdg.
// A patch represents up to 262,144 potential blades, with no per-blade ECS
// entities, persistent arrays, or iteration during dig/erosion updates.
#pragma once
#include "engine/world/TerraWeaveEarthworks.h"
#include "engine/world/TerraWeaveVegetationSoil.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct GrassCoverChange {
    uint64_t key=0;
    uint32_t beforeCoveragePermille=0;
    uint32_t afterCoveragePermille=0;
    uint64_t earthRevision=0;
};

class GrassCoverRegistry {
public:
    static constexpr size_t kMaxPatches=4096;

    size_t size() const {return patches_.size();}
    void exchangeSnapshotState(GrassCoverRegistry& other) noexcept {
        patches_.swap(other.patches_);
    }
    const GrassPatch* find(uint64_t key) const {
        const auto it=patches_.find(key);
        return it==patches_.end()?nullptr:&it->second;
    }
    std::vector<GrassPatch> snapshot() const {
        std::vector<GrassPatch> result;
        result.reserve(patches_.size());
        for(const auto& [id,patch]:patches_) {
            (void)id;result.push_back(patch);
        }
        return result;
    }
    void setSnapshot(const std::vector<GrassPatch>& patches) {
        if(patches.size()>kMaxPatches)
            throw std::length_error("TerraWeave grass registry budget");
        std::map<uint64_t,GrassPatch> next;
        checkGrassPatches(patches);
        for(const auto& patch:patches) {
            if(!patch.key)
                throw std::invalid_argument("TerraWeave grass patch key must be nonzero");
            if(!next.emplace(patch.key,patch).second)
                throw std::invalid_argument("TerraWeave duplicate grass patch");
        }
        checkDensity(next);
        patches_.swap(next);
    }
    void upsert(GrassPatch patch) {
        validate(patch);
        auto next=patches_; // all-or-none capacity + index update
        if(!next.contains(patch.key) && next.size()>=kMaxPatches)
            throw std::length_error("TerraWeave grass registry budget");
        next.insert_or_assign(patch.key,std::move(patch));
        checkDensity(next);
        patches_.swap(next);
    }
    bool erase(uint64_t key){
        if(!patches_.contains(key))return false;
        patches_.erase(key);
        return true;
    }
    // Replace sparse aggregate cover from a trusted revision-ordered
    // server delta. Does NOT iterate/generate any grass blades.
    void applyAuthoritativeCoverageChanges(
            std::span<const GrassCoverChange> changes,
            uint64_t soilRevision) {
        if(changes.size()>kMaxPatches)
            throw std::length_error("TerraWeave grass network change budget");
        std::set<uint64_t> seen;
        for(const auto& change:changes) {
            const auto it=patches_.find(change.key);
            if(!change.key || !seen.insert(change.key).second ||
               it==patches_.end() ||
               change.beforeCoveragePermille!=it->second.coveragePermille ||
               change.afterCoveragePermille>1000u ||
               change.earthRevision!=soilRevision)
                throw std::invalid_argument("TerraWeave grass network coverage mismatch");
        }
        for(const auto& change:changes)
            patches_.at(change.key).coveragePermille=
                change.afterCoveragePermille;
    }

    void setEnvironment(uint64_t key,PlantEnvironment environment){
        (void)plantAppearance(environment);
        const auto it=patches_.find(key);
        if(it==patches_.end())
            throw std::out_of_range("TerraWeave unknown grass patch");
        it->second.environment=environment;
    }

    // Sorted, bounded GPU/CPU draw packet descriptions; actual blades are
    // generated on demand by sampleGrassBlade or a graphics instancer.
    std::vector<GrassPatchDraw> visible(RectCm region) const {
        validateRect(region);
        std::vector<GrassPatchDraw> out;
        for(const auto& [id,patch]:patches_){
            (void)id;
            if(intersects(region,patch.bounds))
                out.push_back(prepareGrassPatch(patch));
        }
        return out;
    }

    // Excavation, deposition and erosion all disturb plant cover. Only the
    // changed Earthworks vertex cells are visited, not every grass blade.
    // Multiplying overlap area by severity prevents one tiny hole from
    // removing an entire 64m grass patch. Changes are stable in key order.
    std::vector<GrassCoverChange> applyEarthwork(
            const EarthworkChange& earth,int32_t spacingCm) {
        if(spacingCm<10 || spacingCm>10000)
            throw std::invalid_argument("TerraWeave grass earth spacing");
        if(earth.vertices.empty())return {};
        if(earth.vertices.size()>65536)
            throw std::length_error("TerraWeave grass earth edit budget");

        const auto all=list(patches_);
        const auto cover=fledge::digGrass(all,earth.vertices,spacingCm);
        if(cover.empty() && !all.empty())
            throw std::invalid_argument("TerraWeave duplicate grass earth vertex or outside of the world");
        std::vector<GrassCoverChange> changes;
        for(size_t i=0;i<cover.size();++i) {
            auto& patch=patches_.at(all[i]->key);
            const uint32_t before=patch.coveragePermille,after=uint32_t(cover[i]);
            if(before==after)continue;
            patch.coveragePermille=after;
            changes.push_back({patch.key,before,after,earth.revision});
        }
        return changes;
    }

private:
    static bool intersects(RectCm a,RectCm b) {
        return a.maxX>b.minX && b.maxX>a.minX &&
               a.maxZ>b.minZ && b.maxZ>a.minZ;
    }
    static void validateRect(RectCm rect) {
        if(rect.minX>=rect.maxX || rect.minZ>=rect.maxZ ||
           rect.minX<-kWorldLimitCm || rect.minZ<-kWorldLimitCm ||
           rect.maxX>kWorldLimitCm || rect.maxZ>kWorldLimitCm)
            throw std::invalid_argument("TerraWeave invalid grass rectangle");
    }
    static void validate(const GrassPatch& patch){
        if(!patch.key)
            throw std::invalid_argument("TerraWeave grass patch key must be nonzero");
        (void)prepareGrassPatch(patch); // also validates bounded geometry and ecology
    }
    static std::vector<const GrassPatch*> list(const std::map<uint64_t,GrassPatch>& patches){
        std::vector<const GrassPatch*> out;
        out.reserve(patches.size());
        for(const auto& entry:patches)out.push_back(&entry.second);
        return out;
    }
    static void checkDensity(const std::map<uint64_t,GrassPatch>& patches){
        if(fledge::crowdedGrass(list(patches)))
            throw std::length_error("TerraWeave grass local patch density budget");
    }
    std::map<uint64_t,GrassPatch> patches_;
};

} // namespace nemi::terraweave
