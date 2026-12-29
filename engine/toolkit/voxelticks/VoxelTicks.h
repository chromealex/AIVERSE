#pragma once
// voxel-ticks: scheduled block updates for a VoxelWorld - flowing fluids with levels (meta & 7: 0 source, 1..7
// distance; meta & 8: falling), infinite sources, fluid reactions (lava + water -> obsidian / cobblestone),
// falling blocks (sand), and random ticks (grass spreading, crops). Simulation layer: deterministic order
// (due tick, then scheduling sequence), randomness only from the passed engine Random, bounded work per step.
// Every changed block is reported with its old id so the host can call voxel-light relightBlock.
#include "engine/toolkit/voxel/VoxelWorld.h"
#include "engine/core/Random.h"
#include <tuple>
namespace nemi::lib::systems {
struct VoxelFluidReaction{std::uint8_t fluid=0,touching=0;BlockId fromSource=kAir,fromFlowing=kAir;};
struct VoxelTickRules{std::uint32_t randomTicksPerChunk=3,maxUpdatesPerStep=4096,fallTicks=2;std::vector<VoxelFluidReaction> reactions;};
struct VoxelTickState{
    std::set<std::tuple<std::uint64_t,std::uint64_t,BlockPos>> queue; // (due tick, sequence, position)
    std::map<BlockPos,std::uint64_t> due;                              // one pending update per position
    std::uint64_t sequence=0,lastTick=0;bool started=false;
};
struct VoxelChange{BlockPos pos;BlockId oldBlock=kAir;};
struct VoxelTickReport{std::vector<VoxelChange> changed;std::size_t processed=0,randomTicks=0;bool budgetHit=false;};
// Schedules an update of `p` at tick `at`; an earlier pending update of the same block wins.
inline bool scheduleVoxelTick(VoxelTickState& s,BlockPos p,std::uint64_t at){
    auto it=s.due.find(p);
    if(it!=s.due.end()){
        if(it->second<=at)return false;
        for(auto q=s.queue.lower_bound({it->second,0,BlockPos{}});q!=s.queue.end()&&std::get<0>(*q)==it->second;++q)if(std::get<2>(*q)==p){s.queue.erase(q);break;}
    }
    s.due[p]=at;s.queue.insert({at,++s.sequence,p});return true;
}
namespace voxel_ticks_detail{
struct Step{
    const VoxelWorld& w;VoxelWorld* changes;const BlockRegistry& r;VoxelTickState& s;std::uint64_t now;VoxelTickReport* out;
    std::int32_t fallTicks;std::vector<std::int32_t> kinds,meets;ChunkPos last{};const VoxelChunk* chunk=nullptr;
    Step(const VoxelWorld& world,VoxelWorld* to,const BlockRegistry& reg,const VoxelTickRules& rules,VoxelTickState& state,std::uint64_t tick,VoxelTickReport* report):w(world),changes(to),r(reg),s(state),now(tick),out(report),fallTicks(static_cast<std::int32_t>(rules.fallTicks)){
        kinds.reserve(r.defs.size()*10); // rows of voxel_ticks.fdg
        for(const auto& d:r.defs)kinds.insert(kinds.end(),{d.fluid,d.fluidSpread,static_cast<std::int32_t>(d.fluidTicks),d.infiniteSource,d.falls,d.solid,d.replaceable,d.growInto,static_cast<std::int32_t>(d.growChance),d.opacity});
        for(const auto& m:rules.reactions)meets.insert(meets.end(),{m.fluid,m.touching,m.fromSource,m.fromFlowing});
    }
    static std::int32_t what(void* self,std::int32_t x,std::int32_t y,std::int32_t z){
        auto& t=*static_cast<Step*>(self);const BlockPos p{x,y,z};if(!t.w.inBounds(p))return -1;
        const auto c=chunkOf(p);if(!t.chunk||!(c==t.last)){t.chunk=t.w.chunk(c);t.last=c;}
        if(!t.chunk)return -1;const auto i=static_cast<std::size_t>(voxelIndex(p));return t.chunk->blocks[i]<<8|t.chunk->meta[i];}
    static bool set(void* self,std::int32_t x,std::int32_t y,std::int32_t z,std::int32_t block,std::int32_t carried){
        auto& t=*static_cast<Step*>(self);if(!t.changes)return false;const BlockPos p{x,y,z};
        auto old=t.changes->set(p,static_cast<BlockId>(block),static_cast<std::uint8_t>(carried),t.r);if(!old)return false;t.out->changed.push_back({p,*old});return true;}
    static bool later(void* self,std::int32_t x,std::int32_t y,std::int32_t z,std::int32_t ticks){auto& t=*static_cast<Step*>(self);return scheduleVoxelTick(t.s,{x,y,z},t.now+static_cast<std::uint32_t>(ticks));}
    fledge::VoxelWork work(){return {kinds,meets,fallTicks,this,what,set,later};}
};
}
// Schedules the changed block and its six neighbours if they react to neighbour changes (fluids, falling).
inline void notifyVoxelChange(VoxelTickState& s,const VoxelWorld& w,const BlockRegistry& r,const VoxelTickRules& rules,BlockPos p,std::uint64_t now){
    voxel_ticks_detail::Step st(w,nullptr,r,rules,s,now,nullptr);fledge::voxelNotify(st.work(),p.x,p.y,p.z);}
// Runs updates due at or before `tick` (strictly increasing ticks), then random ticks for `active` chunks
// (all resident chunks when null). Returns nullopt for a non-increasing tick.
inline std::optional<VoxelTickReport> stepVoxelTicks(const VoxelTickRules& rules,VoxelTickState& s,VoxelWorld& w,const BlockRegistry& r,std::uint64_t tick,Random& rng,const std::set<ChunkPos>* active=nullptr){
    using namespace voxel_ticks_detail;
    if(s.started&&tick<=s.lastTick)return {};
    s.started=true;s.lastTick=tick;VoxelTickReport out;Step st(w,&w,r,rules,s,tick,&out);const auto work=st.work();
    while(!s.queue.empty()&&std::get<0>(*s.queue.begin())<=tick){
        if(out.processed>=rules.maxUpdatesPerStep){out.budgetHit=true;break;}
        auto [at,seq,p]=*s.queue.begin();(void)at;(void)seq;s.queue.erase(s.queue.begin());s.due.erase(p);++out.processed;
        fledge::voxelTurn(work,p.x,p.y,p.z);
    }
    std::array<std::uint64_t,2> chance{rng.state(),rng.inc()};
    auto randomTick=[&](ChunkPos c,const VoxelChunk& chunk){
        if(chunk.fullyAir())return;auto o=chunkOrigin(c);
        fledge::voxelGrow(work,o.x,o.y,o.z,rules.randomTicksPerChunk,chance);out.randomTicks+=rules.randomTicksPerChunk;
    };
    if(active){for(auto c:*active)if(auto* chunk=w.chunk(c))randomTick(c,*chunk);}
    else{std::vector<ChunkPos> keys;keys.reserve(w.chunks().size());for(const auto& [c,chunk]:w.chunks()){(void)chunk;keys.push_back(c);}for(auto c:keys)if(auto* chunk=w.chunk(c))randomTick(c,*chunk);}
    rng.restore(chance[0],chance[1]);return out;
}
inline std::uint64_t voxelTicksHash(const VoxelTickState& s){VoxelHasher h;h.u64(s.sequence);h.u64(s.lastTick);h.byte(s.started);
    for(const auto& [at,seq,p]:s.queue){h.u64(at);h.u64(seq);h.i32(p.x);h.i32(p.y);h.i32(p.z);}return h.h;}
}
