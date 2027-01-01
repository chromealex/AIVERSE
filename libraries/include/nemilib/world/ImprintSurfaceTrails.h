// Planetary trace producer; canonical IMPRINT Cell/Tracker configuration and
// GameCore Surface remain the owners. No parallel terrain or movement store.
#pragma once
#include "ImprintTrails.h"
#include "engine/world/WorldProcessSurfaceFrame.h"
#include "engine/sim/CommonComponents.h"
#include "engine/game/Components.h"
#include <algorithm>
#include <optional>
#include <vector>

namespace nemi::imprint {
// Only the new position history is persistent. Legacy Tracker X/Z history
// is unused by this producer; never install both producers on one world.
struct SurfaceTrailHistory {
    Entity source=kNullEntity;
    Vec3 last{};
    int32_t body=-1;
    uint32_t processedTick=UINT32_MAX;
    bool initialized=false;
};
inline void io(Archive& a,SurfaceTrailHistory& h){
    a(h.source,h.last.x,h.last.y,h.last.z,h.body,h.processedTick,h.initialized);
    if(!a.writing()&&(h.body< -1||h.body>=game::Surface::kMaxBodies||
        (h.initialized&&(!h.source.valid()||h.body<0))))a.fail();
}
// A tracker follows actual GameCore Transform, after movement and before
// IMPRINT diffusion. Missing position/transit/uncovered cells reset the
// trail: never stamp a phantom path across space or unrepresented ground.
// Existing authored cell link is preferred only when physically colocated;
// otherwise resolve the current cell by sparse canonical index.
inline bool stampSurfaceMotion(World& world,const game::Surface& surface,uint32_t tick){
    namespace wp=lib::worldprocess;
    const World& read=world;
    if(tick==UINT32_MAX||read.countExisting<Tracker>()>kMaxTrackers||
       read.countExisting<SurfaceTrailHistory>()>kMaxTrackers)return false;
    std::vector<std::pair<Entity,Tracker>> tracks;
    read.eachExistingConst<Tracker>([&](Entity e,const Tracker& t){
        if(read.alive(e))tracks.push_back({e,t});
    });
    if(tracks.empty())return true;
    std::sort(tracks.begin(),tracks.end(),[](const auto& a,const auto& b){
        return a.first.packed()<b.first.packed();
    });
    std::vector<Tracker> rows;
    std::vector<SurfaceTrailHistory> histories;
    std::vector<std::optional<wp::SurfaceFrame>> frames;
    std::vector<int64_t> seen;
    std::vector<int32_t> spot,lies;
    const auto under=[&](Entity e){ // the cell of the ground where an entity lies
        const auto* tr=read.tryGetConst<Transform>(e);
        const auto f=tr?wp::surfaceFrame(&surface,tr->pos):std::nullopt;
        return f?f->cell:-1;
    };
    const auto* cells=read.readPool<Cell>();
    if(cells&&cells->size()>kMaxCells)return false;
    for(size_t r=0;cells&&r<cells->size();++r)lies.push_back(cells->dataAt(r).enabled?under(cells->entityAt(r)):-1);
    for(const auto& [e,t]:tracks){
        rows.push_back(t);
        const auto* old=read.tryGetConst<SurfaceTrailHistory>(e);
        histories.push_back(old?*old:SurfaceTrailHistory{});
        seen.push_back(histories.back().processedTick);
        const auto* tr=read.tryGetConst<Transform>(t.source);
        const auto* unit=read.tryGetConst<game::Unit>(t.source);
        frames.push_back(t.enabled&&read.alive(t.source)&&tr&&
            !read.has<game::Transit>(t.source)&&
            !(unit&&(unit->flags&(game::kUnitOffMap|game::kUnitInTransit)))
            ?wp::surfaceFrame(&surface,tr->pos):std::nullopt);
        spot.push_back(frames.back()?frames.back()->cell:-1);
    }
    const auto follows=followOnGround(read,rows,seen,spot,lies,tick);
    if(!follows.good)return false;
    std::vector<int32_t> who,at;
    for(size_t i=0;i<rows.size();++i){
        const auto does=Follow(follows.does[i]);
        if(does==Follow::Skip)continue;
        auto& h=histories[i];
        const auto& t=rows[i];
        const auto oldSource=h.source;
        h.source=t.source;h.processedTick=tick;
        if(does==Follow::Lost){h.initialized=false;h.body=-1;h.last={};continue;}
        const auto& frame=*frames[i];
        const auto previous=h.initialized&&oldSource==t.source&&h.body==frame.body
            ?wp::surfaceFrame(&surface,h.last):std::nullopt;
        const auto distance=previous?wp::surfaceGroundDistance(&surface,*previous,frame):std::nullopt;
        if(distance&&*distance<Real::fromRatio(t.minimumDistance,100))continue;
        if(distance){who.push_back(int32_t(i));at.push_back(follows.takes[i]);}
        h.initialized=true;h.body=frame.body;h.last=frame.origin;
    }
    for(size_t i=0;i<rows.size();++i){
        if(Follow(follows.does[i])==Follow::Skip)continue;
        const Entity e=tracks[i].first;
        if(read.has<SurfaceTrailHistory>(e))world.get<SurfaceTrailHistory>(e)=histories[i];
        else world.add<SurfaceTrailHistory>(e,histories[i]);
    }
    leaveTraces(world,rows,who,at);
    return true;
}
} // namespace nemi::imprint
