#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: kinematic moving platforms on waypoint paths (Loop, PingPong, Once) with constant
// speed and per-waypoint wait times. Translation only (no rotation). Arriving at a waypoint discards the
// rest of that tick's travel. The collision owner reports which platform each rider stands on (the same
// ground contact it feeds into LocomotionEnvironment); the policy returns, per rider in ascending id, the
// platform's carry delta for this tick and its velocity. Apply the delta to the rider (swept) before its
// own locomotion move; keep env.grounded from the platform contact. Platforms never stop for obstacles.
#include "InteractionConfig.h"
namespace nemi::lib::mechanics {
enum class PlatformMode:uint8_t {Loop,PingPong,Once};
// waits: one entry for every waypoint, or a single entry used for all.
struct PlatformDef {int64_t id=0;uint32_t collider=0;Vec3 half{1_fx,Real::fromRatio(1,4),1_fx};std::vector<Vec3> waypoints;PlatformMode mode=PlatformMode::PingPong;
    Real speed=2_fx;std::vector<uint32_t> waits{0};bool startActive=true;};
using PlatformDefs=std::map<int64_t,PlatformDef>;
namespace detail_platforms {
inline fledge::PlatformRows<Real> rows(PhysRoom& room){auto &words=room.row(),&waits=room.row();auto &numbers=room.places(),&places=room.places();return {words,numbers,places,waits};}
inline void put(const fledge::PlatformRows<Real>& r,int64_t key,const PlatformDef& d){
    const auto from=int64_t(r.places.size()/3),wait=int64_t(r.waits.size());{auto* w=fledge::rowEnd(r.places,3*d.waypoints.size());for(auto p:d.waypoints)physWriteAt(w,p);}r.waits.insert(r.waits.end(),d.waits.begin(),d.waits.end());
    fledge::rowAdd(r.words,key,int64_t(d.mode),from,int64_t(r.places.size()/3),wait,int64_t(r.waits.size()),key!=d.id);fledge::rowAdd(r.numbers,d.half.x,d.half.y,d.half.z,d.speed);
}
}
inline bool valid(const PlatformDef& d){PhysRoom room;const auto r=detail_platforms::rows(room);detail_platforms::put(r,d.id,d);return fledge::soundPlatform(r);}
inline bool valid(const PlatformDefs& defs){if(defs.size()>kPhysMaxObjects)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}

struct PlatformInstance {Vec3 position{},velocity{},delta{};uint32_t target=1,waitUntil=0;int8_t direction=1;bool active=true,waiting=false,finished=false;std::vector<int64_t> riders;};
struct PlatformState {std::map<int64_t,PlatformInstance> platforms;uint32_t lastTick=0;bool initialized=false;};
struct PlatformCommand {int64_t platform=0;bool active=true;};          // start/stop (switches, triggers); a finished Once path stays finished
struct RiderContact {int64_t rider=0,platform=0;};                       // ground contact this tick (0 = not on a platform)
struct RiderCarry {int64_t rider=0,platform=0;Vec3 delta{},velocity{};};
struct PlatformStatus {int64_t platform=0;Vec3 position{},velocity{},delta{};bool moving=false;};
struct PlatformReport {std::vector<PlatformStatus> platforms;std::vector<RiderCarry> carry;std::vector<InteractionEvent> events;};

inline PlatformInstance makePlatform(const PlatformDef& d){PlatformInstance x;x.position=d.waypoints.front();x.active=d.startActive;return x;}
inline bool addPlatform(PlatformState& s,const PlatformDef& d){return valid(d)&&s.platforms.size()<kPhysMaxObjects&&s.platforms.emplace(d.id,makePlatform(d)).second;}
inline world::Bounds platformBounds(const PlatformDef& d,const PlatformInstance& x){return physBox(x.position,d.half);}
// One tick: commands, then platforms in ascending id, then riders in ascending id.
// The rules are in engine/fledge/platforms.fdg.
inline std::optional<PlatformReport> stepPlatforms(const InteractionConfig& c,const PlatformDefs& defs,PlatformState& state,uint32_t tick,Real dt,
    std::span<const PlatformCommand> commands,std::span<const RiderContact> contacts){
    std::optional<PlatformReport> out;
    if(!physTickOk(state.initialized,state.lastTick,tick)||commands.size()>kPhysMaxCommands||contacts.size()>kPhysMaxObjects)return out;
    PhysRoom room;const auto platforms=detail_platforms::rows(room);const auto now=room.rows();auto &riders=room.row(),&orders=room.row(),&stands=room.row(),&aboard=room.row();
    for(const auto& [id,d]:defs)detail_platforms::put(platforms,id,d);
    for(const auto& [id,p]:state.platforms){
        const auto from=int64_t(riders.size());riders.insert(riders.end(),p.riders.begin(),p.riders.end());
        fledge::rowAdd(now.words,id,p.target,p.waitUntil,p.direction,p.active,p.waiting,p.finished,from,int64_t(riders.size()));physPut(now.numbers,p.position);physPut(now.numbers,p.velocity);physPut(now.numbers,p.delta);
    }
    for(const auto& x:commands)fledge::rowAdd(orders,x.platform,x.active);
    std::vector<RiderContact> order(contacts.begin(),contacts.end());std::sort(order.begin(),order.end(),[](const auto& a,const auto& b){return a.rider<b.rider;});
    for(const auto& x:order)fledge::rowAdd(stands,x.rider,x.platform);
    aboard.resize(order.size());fledge::HandTold<Real> told{room.row(),room.places()};told.room(2*state.platforms.size()+order.size()+riders.size());
    if(!fledge::stepPlatformRows(interactionLaws(c),platforms,now,riders,tick,dt,orders,stands,aboard,told))return out;
    auto& r=out.emplace();physEvents(r.events,told);r.platforms.reserve(state.platforms.size());const int64_t* w=now.words.data();const Real* n=now.numbers.data();
    for(auto& [id,p]:state.platforms){
        p.position=physAt(n);p.velocity=physAt(n+3);p.delta=physAt(n+6);p.target=uint32_t(w[1]);p.waitUntil=uint32_t(w[2]);p.direction=int8_t(w[3]);p.active=w[4]!=0;p.waiting=w[5]!=0;p.finished=w[6]!=0;
        p.riders.assign(aboard.begin()+w[7],aboard.begin()+w[8]);r.platforms.push_back({id,p.position,p.velocity,p.delta,p.delta!=Vec3{}});w+=9;n+=9;
    }
    for(const auto& x:order)if(x.platform){const auto& p=state.platforms.at(x.platform);r.carry.push_back({x.rider,x.platform,p.delta,p.velocity});}
    state.lastTick=tick;state.initialized=true;return out;
}
}
