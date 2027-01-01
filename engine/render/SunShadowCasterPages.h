// Reference finite-world rigid caster producer for the existing sun VSM
// depth atlas. No camera-dependent shadow LOD or frustum-culling input.
// The host must certify COMPLETE source submission, stable GPU geometry
// revisions and (opt-in) masked texture generations. No default activation.
// What is compared and chosen is in engine/fledge/shadow_casters.fdg.
#pragma once
#include "SunShadowProjection.h"
#include "SunShadowTerrainSource.h"
#include "SunShadowStrataLeaves.h"
#include "SunShadowDepthAtlas.h"
#include "QualityGovernor.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <limits>
#include <map>
#include <memory>
#include <functional>
#include <span>
#include <vector>

namespace nemi::render {
inline constexpr size_t kSunVsmMaxCasters=65536;
inline constexpr size_t kSunVsmMaxCasterChanges=256;
// Fixed reference pool size. Work is capped by the optional host budget;
// production pool size and performance have not been accepted on hardware.
inline constexpr int kSunVsmReferencePhysicalPages=1024;
inline constexpr size_t kSunVsmReferencePageBudget=kSunVsmMaxPageJobs;

enum class SunVsmCasterLayout : uint8_t { Mesh,Model,Terrain };
enum class SunVsmCasterRefusal : uint8_t {
    None,Incomplete,UnsupportedGeometry,UnsupportedMaterial,InvalidRange,
    Bounds,Capacity,Pipeline,Atlas,WrongFrame
};
// Bounded immutable snapshot of the existing model shadow U3/U4 ABI.
// Exact values participate in history comparison, not pointer identity or
// a lossy pose hash. Texture content revision is separately host-certified.
inline constexpr size_t kSunVsmMaxAnimationCasters=1024;
struct SunVsmAnimationPacket {
    bool skin=false,morph=false,baked=false,windRig=false,canopyWind=false;
    uint8_t canopyVariant=0; // canonical / spatial / exact field
    gfx::TextureHandle morphTexture{},bakedTexture{};
    std::array<gfx::TextureHandle,2> windTextures{};
    std::array<int,2> windHeights{};
    std::array<float,4> windParameters{}; // actual Inst.anim: local wind x/z, phase, gust
    uint32_t bakedJoints=0,bakedRows=0,bakedPaletteCount=0;
    std::array<float,4> bakedSample{}; // actual atlas rows A/B, blend, reserved
    std::array<float,kMaxPaletteJoints> bakedPalette{};
    std::array<float,size_t(kMaxPaletteJoints)*12> joints{};
    std::array<float,2*kMaxMorphTargets+8> weights{};
    bool valid()const;
};
static_assert(kMaxPaletteJoints==80&&kMaxMorphTargets==64);
struct SunVsmCasterDraw {
    gfx::BufferHandle vertex,index;
    uint32_t firstIndex=0,indexCount=0,baseVertex=0;
    uint64_t geometryRevision=0,materialRevision=0,instance=0;
    uint64_t sourceGeneration=0;
    uint64_t vertexStreamRevision=0; // exact content identity, not a handle generation
    uint32_t vertexStreamCount=0;
    uint64_t animationRevision=0;
    std::shared_ptr<const SunVsmAnimationPacket> animation;
    gfx::PipelineHandle animationPipeline{},animationInstancedPipeline{}; // current-frame optimization only
    uint32_t node=0,primitive=0;
    SunVsmCasterLayout layout=SunVsmCasterLayout::Mesh;
    bool doubleSided=false,staticCaster=false;
    // Native terrain uses world-space vertices and primary colour-camera CDLOD.
    // Fence is current submission provenance, not persistent depth identity.
    uint32_t terrainVertexCount=0;
    uint64_t terrainFence=0;
    std::array<float,5> terrainMorph{}; // eye.xyz, start, end
    bool terrainFixedBase=false; // canonical unmorphed resident base geometry
    // Explicit host-certified coverage generation; zero means ordinary opaque.
    // Handles are borrowed only during this submission; previous records
    // retain identity for invalidation, never for GPU access.
    uint64_t alphaEpoch=0;
    gfx::TextureHandle alphaBase{},alphaCoverage{};
    gfx::PipelineHandle alphaPipeline{};
    std::array<float,40> alphaU2{};
    // Keep by-value state only, including for previous snapshots. Never
    // retain pointers into Model, material overrides or frame pose arrays.
    // Current-frame optimization only; exact original record stays the key.
    SunVsmStrataBinding strataLeaves{};
    std::array<float,16> world{};
    std::array<float,6> worldBox{};
    SunVsmWorldBounds bounds()const {
        return {{worldBox[0],worldBox[1],worldBox[2]},
                {worldBox[3],worldBox[4],worldBox[5]}};
    }
    mat4 matrix()const {
        mat4 m;std::copy(world.begin(),world.end(),m.m);return m;
    }
    // The order in which casters are drawn. Neither is before the other: they give the same depth.
    bool operator<(const SunVsmCasterDraw& b)const;
    bool valid()const;
};

// Optional page-local batching. Only U0 varies; all other bound state
// must match exactly. Pipeline availability is not part of depth identity.
bool sunVsmBatchableAnimation(const SunVsmCasterDraw& a);
bool sunVsmCompatibleAnimationBatch(const SunVsmCasterDraw& a,const SunVsmCasterDraw& b);

// Casters as shadow_casters.fdg takes them.
struct SunVsmCasterRecord {
    int64_t geometry=0,material=0,source=0,stream=0,motion=0,instance=0,holes=0,fence=0;
    std::array<float,16> world{};
    std::array<float,6> box{};
    std::array<float,5> morph{};
    int32_t vertex=0,index=0,first=0,count=0,base=0,streamCount=0,node=0,primitive=0,terrainCount=0;
    int32_t holeBase=0,holeCover=0,holePipeline=0,pipeline=0,manyPipeline=0;
    int32_t layout=0,flags=0,ways=0,canopy=0;
    int32_t look=-1,packet=-1;
};
struct SunVsmCasterRecords {
    std::vector<SunVsmCasterRecord> list;
    std::vector<int32_t> order;
    std::vector<int32_t> packets; // of moving casters, whole numbers and floats
    std::vector<float> looks;     // of materials with holes
    void clear(){list.clear();order.clear();packets.clear();looks.clear();}
    void add(const SunVsmCasterDraw& d);
    void pop(); // the last one
};
// What a page draws: caster `at`, `many` of them at once with those after it. 0: it goes with one before.
struct SunVsmPageCast { int32_t at=0,many=0; };
using SunVsmSingleDraw=std::function<bool(const SunVsmCasterDraw&,const mat4&)>;
using SunVsmInstanceDraw=std::function<bool(std::span<const SunVsmCasterDraw* const>,const mat4&)>;
struct SunVsmInstanceBatchStats{
    size_t draws=0,members=0,savedDraws=0;
};
// Bounded contiguous runs of already page-culled original records.
// No allocations, no cross-page ownership and no changes to roster identity.
// A failed checked encode refuses the page, never publishes partial depth.
class SunVsmPageAnimationBatch {
public:
    static constexpr size_t capacity=256;
    SunVsmPageAnimationBatch(const SunVsmSingleDraw& single,const SunVsmInstanceDraw& batch,
            size_t limit,SunVsmInstanceBatchStats& stats):
        single_(single),batch_(batch),limit_(std::min(limit,capacity)),stats_(stats){}
    // How many may be drawn at once, for the choice of the casters of a page.
    int limit()const{return batch_?int(limit_):0;}
    void reset(){count_=0;}
    bool flush(const mat4& matrix){
        const auto count=count_;count_=0;
        return draw(std::span<const SunVsmCasterDraw* const>(members_.data(),count),matrix);
    }
    // Those that are known to go together.
    bool draw(std::span<const SunVsmCasterDraw* const> members,const mat4& matrix){
        if(members.empty())return true;
        if(members.size()==1)return single_(*members[0],matrix);
        if(!batch_(members,matrix))return false;
        ++stats_.draws;stats_.members+=members.size();stats_.savedDraws+=members.size()-1;return true;
    }
    bool append(const SunVsmCasterDraw& record,const mat4& matrix){
        if(!batch_||limit_<2||!sunVsmBatchableAnimation(record)){
            return flush(matrix)&&single_(record,matrix);
        }
        if(count_&&(count_==limit_||!sunVsmCompatibleAnimationBatch(*members_[0],record)))
            if(!flush(matrix))return false;
        members_[count_++]=&record;return true;
    }
private:
    const SunVsmSingleDraw& single_;const SunVsmInstanceDraw& batch_;
    const size_t limit_;SunVsmInstanceBatchStats& stats_;
    std::array<const SunVsmCasterDraw*,capacity> members_{};
    size_t count_=0;
};

bool sunVsmSetCasterTransform(SunVsmCasterDraw& d,const mat4& world,float3 localMin,float3 localMax);
bool sunVsmContainsBounds(const SunVsmWorldBounds& envelope,const SunVsmWorldBounds& b);
struct SunVsmCasterRosterStats {
    size_t casters=0,staticCasters=0,dynamicCasters=0;
    size_t excludedSources=0; // accounted-for, not rasterizable this view
    size_t added=0,removed=0,unchanged=0,dirtyRegions=0;
    bool fullInvalidation=false,complete=false;
    bool staticFullInvalidation=false,dynamicFullInvalidation=false;
    size_t staticDirtyRegions=0,dynamicDirtyRegions=0;
    SunVsmCasterRefusal refusal=SunVsmCasterRefusal::None;
};

// Exact multiset difference, not a hash or a heuristic stationary timer.
// A move is one removed old record + one added new record; their separate
// bounds dirty both footprints without invalidating the gap between them.
// This also handles anonymous repeated geometry, deletion, and reordering.
class SunVsmCasterRoster {
public:
    void begin(){
        if(accepted_)std::swap(records_,previous_);
        accepted_=false;records_.clear();
        current_.clear();animationCasters_=0;lightBounds_.clear();changes_.clear();
        staticChanges_.clear();dynamicChanges_.clear();excludedWorld_.clear();
        excludedLight_.clear();stats_={};sealed_=false;
    }
    void refuse(SunVsmCasterRefusal why){
        if(stats_.refusal==SunVsmCasterRefusal::None)stats_.refusal=why;
        stats_.complete=false;
    }
    bool add(SunVsmCasterDraw d){
        if(sealed_||stats_.refusal!=SunVsmCasterRefusal::None)return false;
        if(current_.size()>=kSunVsmMaxCasters||(d.animation&&!animationCapacityAvailable())){
            refuse(d.valid()?SunVsmCasterRefusal::Capacity:SunVsmCasterRefusal::InvalidRange);return false;
        }
        records_.add(d);
        if(!good(records_)){records_.pop();refuse(SunVsmCasterRefusal::InvalidRange);return false;}
        if(d.animation)++animationCasters_;
        current_.push_back(std::move(d));return true;
    }
    bool animationCapacityAvailable()const{return animationCasters_<kSunVsmMaxAnimationCasters;}
    // Host must enumerate EVERY omitted source, with a conservative bound
    // covering its full possible shadow geometry in the stable envelope.
    // Unknown or excessive coverage refuses the entire view, not just a tile.
    bool exclude(SunVsmWorldBounds bounds){
        if(sealed_||stats_.refusal!=SunVsmCasterRefusal::None)return false;
        if(!bounds.valid()){refuse(SunVsmCasterRefusal::Bounds);return false;}
        if(excludedWorld_.size()>=kSunVsmMaxExcludedBounds){
            refuse(SunVsmCasterRefusal::Capacity);return false;
        }
        excludedWorld_.push_back(bounds);return true;
    }
    bool seal(const SunVsmProjection& p,const SunVsmWorldBounds& envelope,bool complete){
        if(sealed_)return false;
        sealed_=true;
        if(!complete||!p.valid()||!envelope.valid())refuse(SunVsmCasterRefusal::Incomplete);
        if(stats_.refusal!=SunVsmCasterRefusal::None){forgetHistory();return false;}
        if(!compare(p,envelope)){refuse(SunVsmCasterRefusal::Bounds);forgetHistory();return false;}
        stats_.complete=true;return true;
    }
    // Called only when the atlas update has accepted this frame's
    // invalidation stream. A refused/incomplete frame cannot advance history.
    void accept(uint64_t revision){
        if(!stats_.complete||!sealed_||!revision)return;
        accepted_=true; // begin() makes them the previous ones; history never owns sidecars
        previousRevision_=revision;
    }
    void forgetHistory(){previous_.clear();accepted_=false;previousRevision_=0;}
    void suspend(){begin();forgetHistory();}
    const SunVsmCasterRosterStats& stats()const{return stats_;}
    std::span<const SunVsmCasterDraw> draws()const{return current_;}
    const SunVsmCasterRecords& records()const{return records_;}
    std::span<const SunVsmBounds> lightBounds()const{return lightBounds_;}
    // The casters that touch a page, numbers of draws(), in their order: all, only the static ones (0) or only the others (1).
    // `limit`: how many may be drawn at once. Returns how many were looked at.
    size_t cast(SunVsmPage page,int domain,int limit,std::vector<SunVsmPageCast>& out)const;
    std::span<const SunVsmBounds> excludedLightBounds()const{return excludedLight_;}
    std::span<const SunVsmWorldBounds> excludedWorldBounds()const{return excludedWorld_;}
    std::span<const SunVsmCasterChange> changes()const{return changes_;}
    std::span<const SunVsmCasterChange> staticChanges()const{return staticChanges_;}
    std::span<const SunVsmCasterChange> dynamicChanges()const{return dynamicChanges_;}
private:
    static bool good(const SunVsmCasterRecords& r); // the last one
    // Order, places in the map and changes. False: something is not in the envelope.
    bool compare(const SunVsmProjection& p,const SunVsmWorldBounds& envelope);
    std::vector<SunVsmCasterDraw> current_;
    SunVsmCasterRecords records_,previous_;
    std::vector<SunVsmBounds> lightBounds_,excludedLight_;
    std::vector<SunVsmWorldBounds> excludedWorld_;
    std::vector<SunVsmCasterChange> changes_,staticChanges_,dynamicChanges_;
    SunVsmCasterRosterStats stats_;
    uint64_t previousRevision_=0;
    size_t animationCasters_=0;
    bool sealed_=false,accepted_=false;
};

// Exact bounded CPU depth identity. This is intentionally not a hash and
// does not certify that the host enumerated all source owners. A host must
// independently certify completeness for each replay. No GPU sidecars escape.
enum class SunVsmCohortComparison : uint8_t {
    Match, Unavailable, Fence, Refused, Count, InvalidRecord, Record, Exclusion, Allocation
};
class SunVsmCasterCohort {
    SunVsmCasterRecords records_;
    std::vector<SunVsmWorldBounds> exclusions_;
    uint64_t fence_=0;
    bool valid_=false;
    // The records of a roster are valid; terrain must also be of this frame and fixed.
    static bool eligible(const SunVsmCasterRoster& roster,uint64_t fence){
        return std::all_of(roster.draws().begin(),roster.draws().end(),[&](const auto& d){
            return d.layout!=SunVsmCasterLayout::Terrain||(d.terrainFixedBase&&d.terrainFence==fence);});
    }
public:
    bool capture(const SunVsmCasterRoster& roster,uint64_t fence){
        valid_=false;records_.clear();exclusions_.clear();fence_=0;
        if(!fence||!roster.stats().complete||roster.stats().refusal!=SunVsmCasterRefusal::None||
           roster.excludedWorldBounds().size()>kSunVsmMaxExcludedBounds||!eligible(roster,fence))return false;
        try{
            records_=roster.records();
            exclusions_.assign(roster.excludedWorldBounds().begin(),roster.excludedWorldBounds().end());
        }catch(...){records_.clear();exclusions_.clear();return false;}
        fence_=fence;valid_=true;return true;
    }
    bool valid()const noexcept{return valid_;}
    bool hasFixedTerrain()const noexcept{
        return valid_&&std::any_of(records_.list.begin(),records_.list.end(),[](const auto& r){return r.layout==int(SunVsmCasterLayout::Terrain);});
    }
    size_t drawCount()const noexcept{return records_.list.size();}
    size_t exclusionCount()const noexcept{return exclusions_.size();}
    // CPU vector storage only, without the overhead of the allocator. This is not a GPU memory measurement.
    size_t recordStorageBytes()const noexcept{
        return records_.list.capacity()*sizeof(SunVsmCasterRecord)+records_.order.capacity()*sizeof(int32_t)+
            records_.packets.capacity()*sizeof(int32_t)+records_.looks.capacity()*sizeof(float)+exclusions_.capacity()*sizeof(SunVsmWorldBounds);
    }
    SunVsmCohortComparison compare(const SunVsmCasterRoster& candidate,uint64_t fence)const;
    bool matches(const SunVsmCasterRoster& candidate,uint64_t fence)const{
        return compare(candidate,fence)==SunVsmCohortComparison::Match;
    }
};

// Bias the first domain's quota using last-frame demand and current exact
// invalidation. The second domain gets the first's unused job budget in
// this frame. Keep a minimum share when both domains might need new pages.
size_t sunVsmSplitStaticBudget(size_t total,bool history,size_t previousStaticMisses,size_t previousDynamicMisses,
        bool staticDirty,bool dynamicDirty);
size_t sunVsmRemainingPageBudget(size_t total,size_t scheduled);
struct SunVsmCasterPageStats {
    SunVsmCasterRosterStats roster;
    SunVsmDepthStats depth; // combined, or static in split mode
    SunVsmDepthStats dynamicDepth;
    bool splitRequested=false;
    size_t totalPageBudget=0,staticPageBudget=0,dynamicPageBudget=0;
    size_t testedCasters=0,encodedCasters=0;
    size_t encodedStaticCasters=0,encodedDynamicCasters=0;
    SunVsmInstanceBatchStats animationBatches{};
    uint64_t encodedTriangles=0;
    size_t strataPageSelections=0,strataRangeDraws=0;
    uint64_t strataTrianglesAvoided=0;
    size_t strataTreeBuilds=0,strataTreeVisits=0,strataTreeBudgetFallbacks=0;
    size_t strataStreamedSelections=0,strataStreamedFallbacks=0;
    bool sampleBindingReady=false;
    SunVsmCasterRefusal refusal=SunVsmCasterRefusal::None;
};

// Per-renderer diagnostic owner. The host supplies the ordinary rigid sun
// shadow pipeline bindings, preserving shader/depth bias semantics. Only
// checked draws may publish. Uncertified sources never expose a binding.
// Read-only same-frame lease. A publication owns no GPU resources; the
// atlas owner explicitly revokes it before any update or retirement.
class SunVsmPagePublication {
    friend class SunVsmCasterPages;
    bool live_=false;
public:
    SunVsmPagePublication()=default;
    SunVsmPagePublication(const SunVsmPagePublication&)=delete;
    SunVsmPagePublication& operator=(const SunVsmPagePublication&)=delete;
    SunVsmPagePublication(SunVsmPagePublication&&)=delete;
    SunVsmPagePublication& operator=(SunVsmPagePublication&&)=delete;
    const gfx::Device* device=nullptr;
    uint64_t ownerPublication=0;
    SunVsmProjection projection{};
    SunVsmDepthBinding binding{};
    SunVsmCasterCohort cohort{};
    bool readable(const gfx::Device& d,const SunVsmAudience& consumer,
            uint64_t owner,uint64_t epoch)const noexcept{
        return live_&&device==&d&&d.gpuHealthy()&&binding.valid()&&projection.valid()&&
            binding.frameFence==d.gpuSubmissionFence()&&
            binding.frame.spaceRevision==projection.spaceRevision&&
            sunVsmMayShareCasterPublication(projection.audience,consumer,
                ownerPublication,owner,projection.worldEpoch,epoch)&&
            projection.audience.view!=consumer.view;
    }
};

class SunVsmCasterPages {
public:
    using Draw=SunVsmSingleDraw;
    using InstanceDraw=SunVsmInstanceDraw;
    explicit SunVsmCasterPages(int physicalPages=kSunVsmReferencePhysicalPages):physicalPages_(physicalPages){}
    ~SunVsmCasterPages(){revokePublication();}
    // beginScene resets the write-side roster, not the already published
    // same-fence read-only view. Any next write revokes the publication.
    void begin(){roster_.begin();stats_={};binding_={};}
    void suspend(){revokePublication();roster_.suspend();stats_={};binding_={};splitBudgetHistory_=false;}
    SunVsmCasterRoster& roster(){return roster_;}
    const SunVsmCasterRoster& roster()const{return roster_;}
    const SunVsmCasterPageStats& stats()const{return stats_;}
    // Only the same-fence primary owner may survive an explicit receiver-only
    // replay. Do not retain history across arbitrary unrequested frames.
    bool ownsPublication(const SunVsmPagePublication& p)const noexcept{return publication_.get()==&p;}
    bool sameFenceOwner(const gfx::Device& d)const noexcept{
        return atlasDevice_==&d&&lastFence_&&lastFence_==d.gpuSubmissionFence();
    }
    bool update(gfx::Device& d,const SunVsmProjection& p,const SunVsmFrame& f,
                const SunVsmWorldBounds& envelope,std::span<const SunVsmRequest> requests,
                bool complete,const Draw& draw,bool split=false,int pageJobs=kSunVsmMaxPageJobs,
                const InstanceDraw& instanceDraw={},size_t instanceLimit=0) {
        revokePublication();binding_={};stats_={};stats_.splitRequested=split;
        const size_t totalBudget=size_t(clampSunVsmPageJobs(pageJobs));
        stats_.totalPageBudget=totalBudget;
        const auto fence=d.gpuSubmissionFence();
        if((atlasDevice_&&atlasDevice_!=&d)||!fence||fence<=lastFence_||!f.valid()||f.spaceRevision!=p.spaceRevision||!draw){
            roster_.forgetHistory();splitBudgetHistory_=false;
            stats_.refusal=SunVsmCasterRefusal::WrongFrame;return false;
        }
        atlasDevice_=&d;lastFence_=fence;
        // The primary atlas changes meaning on a mode switch. Its old
        // combined/static contents must never be treated as the new domain.
        if(!modeKnown_||previousSplit_!=split){roster_.forgetHistory();splitBudgetHistory_=false;}
        modeKnown_=true;previousSplit_=split;
        const bool sealed=roster_.seal(p,envelope,complete);
        stats_.roster=roster_.stats();
        if(!sealed){
            splitBudgetHistory_=false;stats_.refusal=stats_.roster.refusal;
            if(atlas_.ready())atlas_.update(f,{},0,{},true,{});
            if(dynamicAtlas_.ready())dynamicAtlas_.update(f,{},0,{},true,{});
            stats_.depth=atlas_.stats();stats_.dynamicDepth=dynamicAtlas_.stats();return false;
        }
        // No physical allocation until some receiver demand exists.
        if(!attempted_&&totalBudget&&!requests.empty()){
            attempted_=true;
            atlas_.initialize(d,physicalPages_);
        }
        if(!atlas_.ready()){
            roster_.forgetHistory();splitBudgetHistory_=false;
            if(attempted_)stats_.refusal=SunVsmCasterRefusal::Atlas;
            stats_.depth=atlas_.stats();return false;
        }
        if(split&&!dynamicAttempted_&&totalBudget&&!requests.empty()){
            dynamicAttempted_=true;
            dynamicAtlas_.initialize(d,physicalPages_);
        }
        if(split&&!dynamicAtlas_.ready()){
            roster_.forgetHistory();splitBudgetHistory_=false;
            if(dynamicAttempted_)stats_.refusal=SunVsmCasterRefusal::Atlas;
            stats_.depth=atlas_.stats();stats_.dynamicDepth=dynamicAtlas_.stats();return false;
        }
        const auto draws=roster_.draws();
        std::vector<SunVsmPageCast> casts;
        std::vector<const SunVsmCasterDraw*> together;
        // Project bounded leaf metadata lazily, once per touched caster.
        // Fall back to the original primitive on any proof/budget refusal.
        struct ProjectedStrata {
            std::vector<SunVsmBounds> bounds;
            SunVsmStrataPageTree tree;
        };
        std::map<size_t,ProjectedStrata> strataProjected;
        size_t remainingLeaves=65536,remainingTreeVisits=262144;
        std::vector<SunVsmStrataPageRange> selected,resolved;
        auto encode=[&](const SunVsmRasterPage& page,int domain){
            mat4 matrix;
            if(!p.pageMatrix(page.page,d.info().clipDepthZeroToOne,matrix))return false;
            SunVsmPageAnimationBatch batch(draw,instanceDraw,instanceLimit,stats_.animationBatches);
            stats_.testedCasters+=roster_.cast(page.page,domain,batch.limit(),casts);
            for(size_t k=0;k<casts.size();++k){
                const size_t i=size_t(casts[k].at);
                const auto& original=draws[i];
                bool optimized=false;
                const auto& leaf=original.strataLeaves;
                if(!original.alphaEpoch&&!original.animation&&leaf.valid()){
                    auto found=strataProjected.find(i);
                    if(found==strataProjected.end()&&leaf.leaves->size()<=remainingLeaves){
                        remainingLeaves-=leaf.leaves->size();
                        ProjectedStrata projected;
                        if(sunVsmProjectStrataLeaves(*leaf.leaves,original.matrix(),p,projected.bounds)&&
                           projected.tree.build(*leaf.leaves,projected.bounds))++stats_.strataTreeBuilds;
                        found=strataProjected.emplace(i,std::move(projected)).first;
                    }
                    bool rangesReady=false;
                    if(found!=strataProjected.end()&&found->second.tree.valid()){
                        size_t visits=0;
                        rangesReady=found->second.tree.select(*leaf.leaves,found->second.bounds,
                            page.page,selected,visits,remainingTreeVisits);
                        remainingTreeVisits-=visits;
                        stats_.strataTreeVisits+=visits;
                        if(!rangesReady)++stats_.strataTreeBudgetFallbacks;
                    }
                    const bool resolvedReady=rangesReady&&sunVsmResolveStrataRanges(leaf,selected,resolved);
                    if(rangesReady&&!resolvedReady&&leaf.residentRanges)++stats_.strataStreamedFallbacks;
                    if(resolvedReady){
                        uint64_t indices=0;
                        gfx::BufferInfo ib{};
                        bool valid=d.bufferInfo(leaf.index,ib);
                        for(const auto& range:resolved){
                            const uint64_t end=uint64_t(range.firstIndex)+range.indexCount;
                            if(end>UINT32_MAX||end*sizeof(uint32_t)>ib.logicalBytes)valid=false;
                            indices+=range.indexCount;
                        }
                        if(valid&&indices<original.indexCount){
                            for(const auto& range:resolved){
                                auto part=original;
                                part.index=leaf.index;part.firstIndex=range.firstIndex;
                                part.indexCount=range.indexCount;part.strataLeaves={};
                                if(!draw(part,matrix))return false; // partial write must not publish
                            }
                            ++stats_.strataPageSelections;stats_.strataRangeDraws+=resolved.size();
                            if(leaf.residentRanges)++stats_.strataStreamedSelections;
                            stats_.strataTrianglesAvoided+=(original.indexCount-indices)/3;
                            stats_.encodedTriangles+=indices/3;optimized=true;
                        }
                    }
                }
                if(!optimized){
                    together.clear();
                    for(int m=0;m<casts[k].many;++m)together.push_back(&draws[size_t(casts[k+size_t(m)].at)]);
                    if(!batch.draw(together,matrix))return false;
                    stats_.encodedTriangles+=original.indexCount/3;
                }
                ++stats_.encodedCasters;
                if(draws[i].staticCaster)++stats_.encodedStaticCasters;
                else ++stats_.encodedDynamicCasters;

            }
            return true; // empty, completely certified tile is valid
        };
        if(split){
            // Preserve the host's total job bound, but do not waste a static
            // reservation on resident or already-pending static pages.
            const size_t budget=sunVsmSplitStaticBudget(totalBudget,splitBudgetHistory_,
                previousStaticMisses_,previousDynamicMisses_,
                stats_.roster.staticFullInvalidation||stats_.roster.staticDirtyRegions>0,
                stats_.roster.dynamicFullInvalidation||stats_.roster.dynamicDirtyRegions>0);
            stats_.staticPageBudget=budget;
            auto a=atlas_.update(f,requests,budget,roster_.staticChanges(),
                stats_.roster.staticFullInvalidation,[&](gfx::Device&,const SunVsmRasterPage& page){
                    return encode(page,0);
                },roster_.excludedLightBounds());
            stats_.dynamicPageBudget=sunVsmRemainingPageBudget(totalBudget,
                atlas_.stats().frameFence==fence?atlas_.stats().jobsScheduled:budget);
            auto b=dynamicAtlas_.update(f,requests,stats_.dynamicPageBudget,roster_.dynamicChanges(),
                stats_.roster.dynamicFullInvalidation,[&](gfx::Device&,const SunVsmRasterPage& page){
                    return encode(page,1);
                },roster_.excludedLightBounds());
            binding_=sunVsmPairDepthBindings(a,b);
            stats_.dynamicDepth=dynamicAtlas_.stats();
        }else binding_=atlas_.update(f,requests,totalBudget,roster_.changes(),
            stats_.roster.fullInvalidation,[&](gfx::Device&,const SunVsmRasterPage& page){
                return encode(page,-1);
            },roster_.excludedLightBounds());
        stats_.depth=atlas_.stats();
        if(stats_.depth.frameFence==fence&&(!split||stats_.dynamicDepth.frameFence==fence)){
            roster_.accept(p.spaceRevision);
            splitBudgetHistory_=split;
            previousStaticMisses_=stats_.depth.requestMisses;
            previousDynamicMisses_=stats_.dynamicDepth.requestMisses;
        }else{roster_.forgetHistory();splitBudgetHistory_=false;}
        stats_.sampleBindingReady=binding_.valid();
        if(binding_.valid())bindingProjection_=p;
        return binding_.valid();
    }
    // Borrowed current-frame resources only. A consumer must also pack
    // and validate the matching projection/window/fence via sunVsmPackSampling.
    // No implicit production shader activation.
    SunVsmDepthBinding bindingForFrame(uint64_t fence)const{
        return binding_.valid()&&binding_.frameFence==fence?binding_:SunVsmDepthBinding{};
    }
    std::weak_ptr<const SunVsmPagePublication> publishForViews(const gfx::Device& device,
            const SunVsmProjection& projection,uint64_t ownerPublication){
        const auto binding=bindingForFrame(device.gpuSubmissionFence());
        // Revision numbers are tracker-local: verify the complete light-space
        // basis, depth interval and audience against the actual encoded packet.
        const auto& encoded=bindingProjection_;
        if(atlasDevice_!=&device||!device.gpuHealthy()||
           !ownerPublication||!projection.valid()||!projection.audience.unrestricted()||
           !projection.audience.audience||!binding.valid()||!stats_.roster.complete||
           binding.frame.spaceRevision!=projection.spaceRevision||
           encoded.spaceRevision!=projection.spaceRevision||
           encoded.worldEpoch!=projection.worldEpoch||encoded.audience!=projection.audience||
           !sunVsmSamePoint(encoded.right,projection.right)||
           !sunVsmSamePoint(encoded.up,projection.up)||
           !sunVsmSamePoint(encoded.towardsSun,projection.towardsSun)||
           encoded.minLightZ!=projection.minLightZ||encoded.maxLightZ!=projection.maxLightZ)return {};
        auto next=std::make_shared<SunVsmPagePublication>();
        next->device=&device;next->ownerPublication=ownerPublication;
        next->projection=encoded;next->binding=binding;next->live_=true;
        // A camera-dependent terrain publication is still usable by the
        // legacy externally-certified lane, never the checked cohort lane.
        (void)next->cohort.capture(roster_,binding.frameFence);
        revokePublication();publication_=std::move(next);return publication_;
    }
    // Diagnostic readback only, not a shader binding.
    gfx::TextureHandle depthForReadback()const{
        return binding_.valid()?atlas_.depthForReadback():gfx::TextureHandle{};
    }
    void releaseAfterIdle(){
        revokePublication();atlas_.releaseAfterIdle();dynamicAtlas_.releaseAfterIdle();suspend();
        attempted_=dynamicAttempted_=modeKnown_=false;lastFence_=0;
        atlasDevice_=nullptr;bindingProjection_={};
    }
private:
    void revokePublication()noexcept{if(publication_)publication_->live_=false;publication_.reset();}
    std::shared_ptr<SunVsmPagePublication> publication_;
    const int physicalPages_;
    SunVsmCasterRoster roster_;
    SunShadowDepthAtlas atlas_,dynamicAtlas_;
    SunVsmDepthBinding binding_;
    const gfx::Device* atlasDevice_=nullptr;
    SunVsmProjection bindingProjection_{};
    SunVsmCasterPageStats stats_;
    uint64_t lastFence_=0;
    bool attempted_=false,dynamicAttempted_=false,modeKnown_=false,previousSplit_=false;
    bool splitBudgetHistory_=false;
    size_t previousStaticMisses_=0,previousDynamicMisses_=0;
};
} // namespace nemi::render
