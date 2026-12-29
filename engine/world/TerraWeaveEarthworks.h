// TerraWeave Earthworks: deterministic, bounded excavation/fill and
// shoreline terrain edits over a sparse R16-like centimetre overlay.
// Strokes are worked out in Fledge: engine/fledge/earthworks.fdg.
// The native scene owner applies changes to render meshes, physics and navmesh
// after this pure CPU operation; no ECS/renderer mutation happens here.
#pragma once
#include "engine/world/fledge/Forest.h"
#include "engine/world/TerraWeave.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct EarthVertex {
    int64_t x=0,z=0; // integer grid index, NOT world centimetres
    constexpr auto operator<=>(const EarthVertex&)const=default;
};
struct EarthVertexEdit {
    EarthVertex vertex{};
    int32_t beforeCm=0,afterCm=0;
    constexpr bool operator==(const EarthVertexEdit&)const=default;
};
struct EarthworkChange {
    uint64_t revision=0;
    uint64_t movedVolumeCm3=0;
    RectCm dirty{};
    std::vector<EarthVertexEdit> vertices;
};
// Persistent sparse overlay. Base terrain recipe/asset identity is supplied
// separately by the game and MUST match before rehydrating this snapshot.
struct EarthworksSnapshot {
    int32_t spacingCm=0,bedrockCm=0;
    uint64_t revision=0;
    std::vector<std::pair<EarthVertex,int32_t>> heights;
};

enum class EarthworkMode:uint8_t { Dig=0, Fill=1 };
struct EarthworkBrush {
    int64_t centerXcm=0,centerZcm=0;
    int32_t radiusCm=200; // 1..50,000cm
    int32_t depthCm=100;  // 1..20,000cm at brush center
    EarthworkMode mode=EarthworkMode::Dig;
};

class EarthworksLayer {
public:
    using BaseSampler=std::function<int32_t(int64_t,int64_t)>;

    EarthworksLayer(int32_t gridSpacingCm,BaseSampler base,
                    int32_t bedrockCm=-1000000)
        : spacingCm_(gridSpacingCm),base_(std::move(base)),
          bedrockCm_(bedrockCm) {
        if(spacingCm_<10||spacingCm_>10000||!base_)
            throw std::invalid_argument("TerraWeave Earthworks grid/base");
    }
    int32_t spacingCm()const{return spacingCm_;}
    uint64_t revision()const{return revision_;}
    // Transient process-wide mutation identity; not serialized or replayed.
    // Copies may share a cursor until they diverge. Every actual mutation
    // receives a fresh identity, including same-revision snapshot restores.
    uint64_t mutationCursor()const noexcept{return mutationCursor_;}
    template<class Visit>
    bool visitMutationRegionsSince(uint64_t cursor,Visit&& visit)const{
        if(!cursor||!mutationCursor_)return false;
        if(cursor==mutationCursor_)return true;
        for(size_t n=0;n<mutationCount_;++n){
            const auto& entry=mutationRegions_[(mutationHead_+mutationRegions_.size()-1-n)%mutationRegions_.size()];
            if(entry.after!=mutationCursor_&&n==0)return false;
            if(entry.full)return false;
            visit(entry.dirty);
            if(entry.before==cursor)return true;
        }
        return false;
    }
    size_t overrideCount()const{return heights_.size();}
    int32_t bedrockCm()const{return bedrockCm_;}
    // Prevalidated swap for atomic multi-registry game-save restoration.
    // Different generator callbacks remain owned by their respective layers.
    void exchangeSnapshotState(EarthworksLayer& other) {
        if(spacingCm_!=other.spacingCm_ || bedrockCm_!=other.bedrockCm_)
            throw std::invalid_argument("TerraWeave Earthworks incompatible state swap");
        heights_.swap(other.heights_);
        std::swap(revision_,other.revision_);
        recordMutation({},true);other.recordMutation({},true);
    }
    EarthworksSnapshot snapshot()const {
        EarthworksSnapshot out;
        out.spacingCm=spacingCm_;
        out.bedrockCm=bedrockCm_;
        out.revision=revision_;
        out.heights.reserve(heights_.size());
        for(const auto& entry:heights_)out.heights.push_back(entry);
        return out;
    }
    // Transactional restore; rejects malformed data instead of clamping,
    // preserving the exact authoritative soil revision for ECS replay.
    void setSnapshot(const EarthworksSnapshot& snapshot){
        if(snapshot.spacingCm!=spacingCm_ ||
           snapshot.bedrockCm!=bedrockCm_ ||
           snapshot.heights.size()>1000000u)
            throw std::invalid_argument("TerraWeave Earthworks incompatible snapshot");
        std::map<EarthVertex,int32_t> next;
        for(const auto& [key,height]:snapshot.heights) {
            const auto [x,z]=worldPosition(key);
            if(height<bedrockCm_ || height==base_(x,z) ||
               !next.emplace(key,height).second)
                throw std::invalid_argument(
                    "TerraWeave Earthworks invalid/duplicate sparse override");
        }
        heights_.swap(next);
        revision_=snapshot.revision;
        recordMutation({},true);
    }
    const std::map<EarthVertex,int32_t>& overrides()const{return heights_;}

    int32_t heightAt(EarthVertex key)const {
        const auto [x,z]=worldPosition(key);
        const auto it=heights_.find(key);
        return it==heights_.end()?base_(x,z):it->second;
    }
    // Of all vertices on these columns and rows, both in order, row by row. As heightAt, but it goes through the changed ones in their order.
    void heightsAt(std::span<const int64_t> columns,std::span<const int64_t> rows,std::span<int32_t> out)const {
        for(size_t c=0;c<columns.size();++c){
            auto it=heights_.end();
            int left=0;
            for(size_t r=0;r<rows.size();++r){
                const EarthVertex key{columns[c],rows[r]};
                const auto [x,z]=worldPosition(key);
                while(left>0&&it!=heights_.end()&&it->first<key){++it;--left;}
                if(left==0)it=heights_.lower_bound(key);
                left=8;
                out[r*columns.size()+c]=it!=heights_.end()&&it->first==key?it->second:base_(x,z);
            }
        }
    }
    int32_t heightAtWorldVertex(int64_t xCm,int64_t zCm)const {
        if(xCm%spacingCm_||zCm%spacingCm_)
            throw std::invalid_argument("TerraWeave Earthworks requires grid-aligned vertices");
        return heightAt({xCm/spacingCm_,zCm/spacingCm_});
    }
    int32_t sampleHeightCm(int64_t xCm,int64_t zCm)const {
        checkWorld(xCm,zCm);
        // Sample four grid corners. The caller should not query the last
        // grid cell at the absolute +/- world limit: there is no +1 neighbor.
        const int64_t ix=detail::floorDiv(xCm,spacingCm_);
        const int64_t iz=detail::floorDiv(zCm,spacingCm_);
        const int64_t fx=xCm-ix*spacingCm_;
        const int64_t fz=zCm-iz*spacingCm_;
        const int64_t w=spacingCm_;
        const int64_t a=heightAt({ix,iz});
        const int64_t b=heightAt({ix+1,iz});
        const int64_t c=heightAt({ix,iz+1});
        const int64_t d=heightAt({ix+1,iz+1});
        const int64_t sum=a*(w-fx)*(w-fz)+b*fx*(w-fz)+
                          c*(w-fx)*fz+d*fx*fz;
        const int64_t divisor=w*w;
        return static_cast<int32_t>((sum>=0 ?
            sum+divisor/2:sum-divisor/2)/divisor);
    }

    // One vertex edit, useful for NEREID erosion output. Surface updates
    // are snapshots/dirty rectangles consumed by the host next frame.
    EarthworkChange setHeight(EarthVertex key,int32_t nextHeightCm) {
        const auto [x,z]=worldPosition(key);
        if(nextHeightCm<bedrockCm_)
            throw std::out_of_range("TerraWeave Earthworks bedrock");
        EarthworkChange change;
        change.dirty={x,z,x+spacingCm_,z+spacingCm_};
        const int32_t old=heightAt(key);
        if(old==nextHeightCm)return change;
        change.vertices.push_back({key,old,nextHeightCm});
        return commit(std::move(change));
    }

    // Guaranteed all-or-none for an entire stroke. Recompute a final
    // candidate set before mutation; exceptions never publish half a hole.
    EarthworkChange sculpt(EarthworkBrush brush) {
        fledge::EarthFault fault{};
        EarthworkChange change;
        if(brush.mode!=EarthworkMode::Dig && brush.mode!=EarthworkMode::Fill)
            fault=fledge::EarthFault::Brush;
        else
            change.vertices=fledge::strokeEarth(brush,spacingCm_,bedrockCm_,
                [this](int64_t x,int64_t z){return heightAt({x,z});},fault);
        switch(fault){
        case fledge::EarthFault::None:break;
        case fledge::EarthFault::Brush:throw std::invalid_argument("TerraWeave Earthworks brush");
        case fledge::EarthFault::Outside:throw std::out_of_range("TerraWeave Earthworks brush extent");
        case fledge::EarthFault::TooMany:throw std::length_error("TerraWeave Earthworks stroke budget");
        case fledge::EarthFault::TooHigh:throw std::out_of_range("TerraWeave Earthworks height overflow");
        }
        const auto corner=[this](int64_t at){return detail::floorDiv(at,spacingCm_)*spacingCm_;};
        const int64_t r=brush.radiusCm;
        change.dirty={corner(brush.centerXcm-r),corner(brush.centerZcm-r),
                      corner(brush.centerXcm+r)+spacingCm_,corner(brush.centerZcm+r)+spacingCm_};
        if(change.vertices.empty())return change;
        return commit(std::move(change));
    }

    // Replay/undo without any GPU or ECS side effects. Reject conflicting
    // revisions before applying the edit to avoid incorrect multiplayer state.
    EarthworkChange applyEdits(const std::vector<EarthVertexEdit>& edits,
                               uint64_t expectedRevision) {
        if(expectedRevision!=revision_ || edits.size()>65536)
            throw std::invalid_argument("TerraWeave Earthworks stale/big edits");
        EarthworkChange change;
        change.vertices=edits;
        if(edits.empty())return change;
        bool first=true;
        for(const auto& e:edits) {
            const auto [x,z]=worldPosition(e.vertex);
            if(heightAt(e.vertex)!=e.beforeCm ||
               e.afterCm<bedrockCm_)
                throw std::invalid_argument("TerraWeave Earthworks replay conflict");
            if(first){change.dirty={x,z,x+spacingCm_,z+spacingCm_};first=false;}
            else{
                change.dirty.minX=std::min(change.dirty.minX,x);
                change.dirty.minZ=std::min(change.dirty.minZ,z);
                change.dirty.maxX=std::max(change.dirty.maxX,x+spacingCm_);
                change.dirty.maxZ=std::max(change.dirty.maxZ,z+spacingCm_);
            }
        }
        return commit(std::move(change));
    }

private:
    static void checkWorld(int64_t x,int64_t z){
        if(x<-kWorldLimitCm||x>kWorldLimitCm||
           z<-kWorldLimitCm||z>kWorldLimitCm)
            throw std::out_of_range("TerraWeave Earthworks world extent");
    }
    std::pair<int64_t,int64_t> worldPosition(EarthVertex key)const {
        if(key.x<(-kWorldLimitCm+spacingCm_)/spacingCm_||
           key.x>(kWorldLimitCm-spacingCm_)/spacingCm_||
           key.z<(-kWorldLimitCm+spacingCm_)/spacingCm_||
           key.z>(kWorldLimitCm-spacingCm_)/spacingCm_)
            throw std::out_of_range("TerraWeave Earthworks vertex extent");
        return {key.x*spacingCm_,key.z*spacingCm_};
    }
    EarthworkChange commit(EarthworkChange change) {
        if(change.vertices.empty())return change;
        if(heights_.size()+change.vertices.size()>1000000u)
            throw std::length_error("TerraWeave Earthworks sparse edit budget");
        // Copy/swap is a transaction: on allocation failure the old terrain
        // and undo/revision remain intact. Native host persists the returned
        // changes for explicit replay, save or undo.
        auto next=heights_;
        for(const auto& e:change.vertices) {
            const auto [x,z]=worldPosition(e.vertex);
            const int32_t base=base_(x,z);
            if(e.afterCm==base)next.erase(e.vertex);
            else next[e.vertex]=e.afterCm;
            const uint64_t diff=uint64_t(e.afterCm>e.beforeCm ?
                int64_t(e.afterCm)-e.beforeCm:
                int64_t(e.beforeCm)-e.afterCm);
            const uint64_t volume=diff*uint64_t(spacingCm_)*spacingCm_;
            if(change.movedVolumeCm3>std::numeric_limits<uint64_t>::max()-volume)
                throw std::overflow_error("TerraWeave Earthworks volume");
            change.movedVolumeCm3+=volume;
        }
        heights_.swap(next);
        change.revision=++revision_;
        recordMutation(change.dirty,false);
        return change;
    }

    struct MutationRegion {uint64_t before=0,after=0;RectCm dirty{};bool full=false;};
    static uint64_t nextMutationCursor()noexcept{
        static std::atomic<uint64_t> next{1};
        auto value=next.load(std::memory_order_relaxed);
        while(value&&value!=std::numeric_limits<uint64_t>::max()){
            if(next.compare_exchange_weak(value,value+1,std::memory_order_relaxed))return value;
        }
        return 0; // exhausted: readers must refuse reuse
    }
    void recordMutation(RectCm dirty,bool full)noexcept{
        const auto next=nextMutationCursor();
        mutationRegions_[mutationHead_]={mutationCursor_,next,dirty,full};
        mutationHead_=(mutationHead_+1)%mutationRegions_.size();
        mutationCount_=std::min(mutationCount_+1,mutationRegions_.size());
        mutationCursor_=next;
    }
    uint64_t mutationCursor_=nextMutationCursor();
    std::array<MutationRegion,64> mutationRegions_{};
    size_t mutationHead_=0,mutationCount_=0;
    int32_t spacingCm_;
    BaseSampler base_;
    int32_t bedrockCm_;
    uint64_t revision_=0;
    std::map<EarthVertex,int32_t> heights_;
};

} // namespace nemi::terraweave
