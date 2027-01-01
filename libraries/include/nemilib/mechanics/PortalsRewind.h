#pragma once
#include "engine/mechanics/Namespace.h"
// portals-rewind: linked portals and gameplay time rewind.
// Portals: rectangular one-sided openings linked in pairs. crossPortals tests a body's movement segment against every
// portal (ascending id) and, when it passes through the front of an open portal, maps position, velocity and facing
// into the linked portal's frame (exit moving out of the partner's front, speed kept or scaled), with a per-body
// cooldown against immediate re-entry. portalTransform* expose the same mapping for rendering recursive views
// (apply it `depth` times for portal-in-portal views; presentation code decides the depth).
// Rewind: a bounded history of opaque per-tick snapshots (the owner's mechanics::save bytes or a whole-world snapshot)
// with a rewind energy budget: rewinding N ticks spends N energy, recording refills it. rewindTo restores the newest
// snapshot at or before the target tick and drops the newer history, so a replay after rewind is deterministic.
// This is gameplay rewind (Braid/Prince of Persia style), separate from engine/actor lag-compensation history.
// The rules are in engine/fledge/portals.fdg and rewind.fdg. Record kinds 203 (PortalBodies) and 204 (RewindHistory).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Portals.h"
#include "engine/fledge/InPlace.h"
namespace nemi::lib::mechanics {
// center, normal (front, unit), up (unit, perpendicular to normal), half extents along right and up.
struct Portal {int64_t id=0,link=0;Vec3 center{},normal{0_fx,{},1_fx},up{{},1_fx,{}};Real halfWidth=1_fx,halfHeight=Real::fromRatio(3,2);bool open=true;Real speedScale=1_fx;};
using PortalSet=std::map<int64_t,Portal>;
namespace portalDetail {
inline std::array<int64_t,4> words(int64_t key,const Portal& p){return {p.id,p.link,p.open,key!=p.id};}
inline std::array<Real,12> numbers(const Portal& p){return {p.center.x,p.center.y,p.center.z,p.normal.x,p.normal.y,p.normal.z,p.up.x,p.up.y,p.up.z,p.halfWidth,p.halfHeight,p.speedScale};}
inline std::array<Real,24> both(const Portal& in,const Portal& out){
    std::array<Real,24> n;const auto a=numbers(in),b=numbers(out);std::ranges::copy(b,std::ranges::copy(a,n.begin()).out);return n;
}
inline std::span<Real,3> row(Vec3& v){return fledge::inPlace<Real,3>(v.x);}
struct Rows {std::vector<int64_t> words;std::vector<Real> numbers;operator fledge::DoorRows<Real>()const{return {words,numbers};}};
inline Rows rows(const PortalSet& s){
    Rows r;r.words.reserve(4*s.size());r.numbers.reserve(12*s.size());
    for(auto& [id,p]:s){const auto w=words(id,p);const auto n=numbers(p);r.words.insert(r.words.end(),w.begin(),w.end());r.numbers.insert(r.numbers.end(),n.begin(),n.end());}
    return r;
}
}
inline bool valid(const Portal& p){return fledge::soundOneDoor<Real>(portalDetail::words(p.id,p),portalDetail::numbers(p));}
inline bool valid(const PortalSet& s){return fledge::soundDoors<Real>(portalDetail::rows(s));}
// Local coordinates in the portal frame (right, up, normal).
inline Vec3 toPortalLocal(const Portal& p,Vec3 v){fledge::intoDoor(portalDetail::numbers(p),portalDetail::row(v));return v;}
inline Vec3 fromPortalLocal(const Portal& p,Vec3 l){fledge::outOfDoor(portalDetail::numbers(p),portalDetail::row(l));return l;}
// Entering the front of `in` (local z decreasing through 0) exits the front of `out`: mirror right and depth.
inline Vec3 portalTransformDirection(const Portal& in,const Portal& out,Vec3 d){fledge::turnThrough(portalDetail::both(in,out),portalDetail::row(d));return d;}
inline Vec3 portalTransformPoint(const Portal& in,const Portal& out,Vec3 p){fledge::moveThrough(portalDetail::both(in,out),portalDetail::row(p));return p;}
// Intersection on the front side of an already validated portal, in its local coordinates.
inline std::optional<Vec3> portalPlaneHit(const Portal& p, Vec3 start, Vec3 end) {
    std::array<Real, 6> ends{start.x, start.y, start.z, end.x, end.y, end.z};
    if (!fledge::hitDoor<Real>(portalDetail::numbers(p), ends)) return {};
    return Vec3{ends[0], ends[1], ends[2]};
}

struct PortalBody {int64_t id=0;Vec3 position{},velocity{},facing{0_fx,{},1_fx};};
struct PortalCooldowns {std::map<int64_t,uint32_t> until;uint32_t lastTick=0;bool initialized=false;};
struct PortalCrossing {int64_t body=0,from=0,to=0;Vec3 position{},velocity{},facing{};};
// bodies: positions after this tick's move; previous: positions before it (same order and ids, ascending).
inline std::optional<std::vector<PortalCrossing>> crossPortals(const PortalSet& portals,PortalCooldowns& cd,uint32_t tick,std::span<const PortalBody> previous,
    std::span<const PortalBody> bodies,uint32_t cooldownTicks=2){
    if(previous.size()!=bodies.size()||bodies.size()>kPolicyMaxObjects)return std::nullopt;
    const std::size_t n=bodies.size();std::vector<int64_t> ids(n),waits;std::vector<Real> before(3*n),now(9*n),after(9*n);std::vector<int32_t> through(3*n);
    for(std::size_t i=0;i<n;++i){
        if(bodies[i].id!=previous[i].id)return std::nullopt;
        ids[i]=bodies[i].id;const Vec3 a=previous[i].position,p=bodies[i].position,v=bodies[i].velocity,f=bodies[i].facing;
        std::ranges::copy(std::array{a.x,a.y,a.z},before.begin()+3*i);std::ranges::copy(std::array{p.x,p.y,p.z,v.x,v.y,v.z,f.x,f.y,f.z},now.begin()+9*i);
    }
    waits.reserve(2*(cd.until.size()+n));for(auto& [id,until]:cd.until){waits.push_back(id);waits.push_back(until);}
    int32_t waiting=int32_t(cd.until.size());waits.resize(waits.size()+2*n);
    const auto doors=portalDetail::rows(portals);const fledge::DoorSteps steps{cd.initialized?int64_t(cd.lastTick):-1,tick,cooldownTicks};
    const auto many=fledge::crossDoors<Real>(doors,steps,ids,before,now,waits,waiting,through,after);
    if(many<0)return std::nullopt;
    cd.until.clear();cd.initialized=true;cd.lastTick=tick;
    for(int32_t i=0;i<waiting;++i)cd.until.emplace_hint(cd.until.end(),waits[2*i],uint32_t(waits[2*i+1]));
    std::vector<PortalCrossing> out;out.reserve(std::size_t(many));
    for(int32_t i=0;i<many;++i){const Real* p=after.data()+9*i;out.push_back({ids[through[3*i]],doors.words[4*through[3*i+1]],doors.words[4*through[3*i+2]],{p[0],p[1],p[2]},{p[3],p[4],p[5]},{p[6],p[7],p[8]}});}
    return out;
}
inline void io(Archive& a,PortalCooldowns& s){a(s.until,s.lastTick,s.initialized);}
inline uint16_t stateKind(const PortalCooldowns&){return 203;}
inline bool valid(const PortalCooldowns& s){return policyPositiveKeys(s.until)&&s.until.size()<=kPolicyMaxObjects;}

// ---- Gameplay rewind.
struct RewindConfig {uint32_t capacityTicks=600,maxEnergy=300,refillPerTick=1;std::size_t maxBytes=64u<<20;};
struct RewindHistory {std::map<uint32_t,std::string> snapshots;uint32_t energy=0,lastTick=0;std::size_t bytes=0;bool initialized=false;};
namespace rewindDetail {
inline fledge::RewindRules rules(const RewindConfig& c){return {c.capacityTicks,c.maxEnergy,c.refillPerTick,int64_t(std::min<std::size_t>(c.maxBytes,std::size_t(INT64_MAX)))};}
inline fledge::RewindWords words(const RewindHistory& h){return {h.energy,h.lastTick,int64_t(h.bytes),h.initialized};}
inline void take(RewindHistory& h,const fledge::RewindWords& w){h.energy=uint32_t(w[0]);h.lastTick=uint32_t(w[1]);h.bytes=std::size_t(w[2]);h.initialized=w[3]!=0;}
}
inline bool valid(const RewindConfig& c){return fledge::soundRewind(rewindDetail::rules(c));}
// Record the snapshot of `tick` (strictly increasing). Old entries beyond capacity or the byte budget are dropped.
inline bool recordRewind(const RewindConfig& c,RewindHistory& h,uint32_t tick,std::string snapshot){
    const auto rules=rewindDetail::rules(c);auto w=rewindDetail::words(h);if(!fledge::recordRewindWords(rules,w,tick,snapshot.size()))return false;
    h.snapshots[tick]=std::move(snapshot);
    while(!h.snapshots.empty()&&fledge::dropsRewind(rules,w,h.snapshots.begin()->first,h.snapshots.begin()->second.size()))h.snapshots.erase(h.snapshots.begin());
    rewindDetail::take(h,w);return true;
}
struct RewindResult {uint32_t tick=0;std::string snapshot;uint32_t spent=0;};
// Rewind to targetTick (or the newest snapshot before it). Fails without changes when energy is short or history is empty.
inline std::optional<RewindResult> rewindTo(RewindHistory& h,uint32_t targetTick){
    if(!h.initialized||h.snapshots.empty()||targetTick>h.lastTick)return std::nullopt;
    auto it=h.snapshots.upper_bound(targetTick);if(it==h.snapshots.begin())return std::nullopt;--it;
    auto w=rewindDetail::words(h);const auto spent=fledge::rewindCost(w,it->first);if(spent<0)return std::nullopt;
    for(auto j=std::next(it);j!=h.snapshots.end();j=h.snapshots.erase(j))w[2]-=int64_t(j->second.size());
    rewindDetail::take(h,w);return RewindResult{it->first,it->second,uint32_t(spent)}; // the restored tick stays recorded; recording continues with lastTick+1
}
inline void io(Archive& a,RewindHistory& h){uint64_t b=h.bytes;a(h.snapshots,h.energy,h.lastTick,b,h.initialized);h.bytes=std::size_t(b);}
inline uint16_t stateKind(const RewindHistory&){return 204;}
inline bool valid(const RewindHistory& h){std::size_t n=0;for(auto& [t,s]:h.snapshots){if(s.empty()||t>h.lastTick)return false;n+=s.size();}return n==h.bytes;}
}
