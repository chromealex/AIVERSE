#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: checkpoints and race positions on top of match-rules route gates (MatchObjectives.h:
// RouteGate, crossesGate, RouteState, stepRoute). The owner reports each racer's position and velocity every tick;
// this policy detects ordered gate crossings, counts laps, ranks racers by (finished place, lap, checkpoint,
// distance to the next checkpoint, earlier last checkpoint, id), detects driving the wrong way and requests
// respawns at the last passed checkpoint. The last checkpoint is the finish line; the grid lies just after it.
#include "engine/mechanics/MatchObjectives.h"
#include "engine/mechanics/VehicleControllers.h"
#include <map>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kRaceMaxCheckpoints=1024,kRaceMaxRacers=256;
struct RaceCheckpoint{RouteGate gate{};Vec3 respawn{};Real respawnYaw{};};
struct RaceGridSlot{Vec3 position{};Real yaw{};};
struct RaceCourse{std::vector<RaceCheckpoint> checkpoints;uint32_t laps=3;std::vector<RaceGridSlot> grid;};
struct RaceConfig{
    uint32_t wrongWayTicks=45;Real wrongWaySpeed=Real::fromInt(2);   // backwards along the course faster than this for that long
    uint32_t respawnWrongWayTicks=240;                                  // auto respawn after driving the wrong way this long (0 = never)
    Real stuckSpeed=Real::fromRatio(1,2);uint32_t stuckTicks=0;       // auto respawn when slower than stuckSpeed this long (0 = never)
};
enum class RaceEventKind:uint8_t{None,CheckpointPassed,LapCompleted,Finished,WrongWay,WrongWayCleared,RespawnRequested};
// value: checkpoint index, lap, place, ticks, checkpoint index of the respawn.
struct RaceEvent{RaceEventKind kind=RaceEventKind::None;int64_t racer=0,value=0;bool operator==(const RaceEvent&)const=default;};
struct RaceRacerState{Vec3 last{};uint32_t wrongWayFor=0,slowFor=0,respawns=0,finishTick=0;bool wrongWay=false,seen=false;};
struct RaceState{RouteState route;std::map<int64_t,RaceRacerState> racers;uint32_t lastTick=0;bool initialized=false;};
struct RaceSample{int64_t racer=0;Vec3 position{},velocity{};};
struct RaceRespawn{int64_t racer=0;Vec3 position{};Real yaw{};uint32_t checkpoint=0;bool operator==(const RaceRespawn&)const=default;};
struct RaceStanding{int64_t racer=0;uint32_t place=0,lap=0,nextCheckpoint=0;Real distanceToNext{};bool finished=false,wrongWay=false;bool operator==(const RaceStanding&)const=default;};
struct RaceReport{std::vector<RaceEvent> events;std::vector<RaceStanding> standings;std::vector<RaceRespawn> respawns;};

// The course and its state as race.fdg takes them.
namespace raceDetail {
static_assert(sizeof(RaceCheckpoint)==12*sizeof(Real)&&sizeof(RaceGridSlot)==4*sizeof(Real)&&sizeof(RaceSample)==7*sizeof(Real));
inline fledge::RacePlaces<Real> places(const RaceCourse& c){
    return {{reinterpret_cast<const Real*>(c.checkpoints.data()),12*c.checkpoints.size()},{reinterpret_cast<const Real*>(c.grid.data()),4*c.grid.size()}};
}
inline std::array<int64_t,4> rules(const RaceCourse& c,const RaceConfig& r){return {c.laps,r.wrongWayTicks,r.respawnWrongWayTicks,r.stuckTicks};}
inline std::array<Real,2> speeds(const RaceConfig& r){return {r.wrongWaySpeed,r.stuckSpeed};}
// Empty if the racers of the route are not the ones of the race.
inline std::optional<fledge::RaceRows<Real>> rows(const RaceState& s){
    if(s.route.racers.size()!=s.racers.size())return {};
    fledge::RaceRows<Real> out;const auto route=objectiveDetail::row(s.route);out.route.assign(route.begin(),route.end());
    out.racers=objectiveDetail::racers(s.route);out.states.resize(6*s.racers.size());out.last.resize(3*s.racers.size());
    auto* w=out.states.data();auto* p=out.last.data();auto same=s.route.racers.begin();
    for(const auto& [id,r]:s.racers){
        if((same++)->first!=id)return {};
        
        w[0]=r.wrongWayFor;w[1]=r.slowFor;w[2]=r.respawns;w[3]=r.finishTick;w[4]=r.wrongWay;w[5]=r.seen;w+=6;p[0]=r.last.x;p[1]=r.last.y;p[2]=r.last.z;p+=3;
    }
    return out;
}
inline void back(const fledge::RaceRows<Real>& rows,RaceState& s){
    objectiveDetail::back(rows.route,rows.racers,s.route);const auto* w=rows.states.data();const auto* p=rows.last.data();
    for(auto& [id,r]:s.racers){r={{p[0],p[1],p[2]},uint32_t(w[0]),uint32_t(w[1]),uint32_t(w[2]),uint32_t(w[3]),w[4]!=0,w[5]!=0};w+=6;p+=3;}
}
inline std::vector<RaceStanding> standings(const RaceCourse& c,const fledge::RaceRows<Real>& rows){
    std::vector<Real> far;const auto order=fledge::raceOrder<Real>(places(c),rows,far);std::vector<RaceStanding> out;out.reserve(order.size());
    for(auto i:order){const auto* r=&rows.racers[7*std::size_t(i)];out.push_back({r[0],uint32_t(out.size()+1),uint32_t(r[2]),uint32_t(r[3]),far[std::size_t(i)],r[6]!=0,rows.states[6*std::size_t(i)+4]!=0});}
    return out;
}
inline RaceRespawn respawn(const RaceCourse& c,int64_t racer,int64_t checkpoint,int64_t slot){
    if(slot>=0){const auto& g=c.grid[std::size_t(slot)];return {racer,g.position,g.yaw,uint32_t(checkpoint)};}
    const auto& p=c.checkpoints[std::size_t(checkpoint)];return {racer,p.respawn,p.respawnYaw,uint32_t(checkpoint)};
}
}
inline bool valid(const RaceCourse& c){return fledge::soundCourse(raceDetail::places(c),c.laps);}
inline bool valid(const RaceConfig& c){return fledge::soundRaceRules<Real>(raceDetail::rules({},c),raceDetail::speeds(c));}
inline bool valid(const RaceState& s){const auto rows=raceDetail::rows(s);return rows&&fledge::soundRace(*rows,s.lastTick);}
inline RouteConfig raceRouteConfig(const RaceCourse& c){return {uint32_t(c.checkpoints.size()),c.laps};}
// racers: (racer id, team id), both positive; team = racer id for free-for-all.
inline std::optional<RaceState> makeRace(const RaceCourse& c,std::span<const std::pair<int64_t,int64_t>> racers){
    if(!valid(c)||racers.size()>kRaceMaxRacers)return {};auto route=makeRoute(racers);if(!route)return {};
    RaceState s;s.route=*route;for(auto [id,team]:racers){(void)team;s.racers[id]={};}return s;
}
// Ranking used by stepRace (also callable on a restored state): finished by place, then lap, checkpoint,
// distance to the next checkpoint (planar), earlier last checkpoint tick, smaller id.
inline std::vector<RaceStanding> raceStandings(const RaceCourse& c,const RaceState& s){
    const auto rows=raceDetail::rows(s);if(!rows)return {};
    return raceDetail::standings(c,*rows);
}
// Respawn pose: the last passed checkpoint (the finish line after a lap), else the racer's grid slot (racer order),
// else the finish line checkpoint.
inline RaceRespawn raceRespawnPoint(const RaceCourse& c,const RaceState& s,int64_t racer){
    const auto at=fledge::raceStart(objectiveDetail::racers(s.route),racer,c.checkpoints.size(),c.grid.size());
    return at.checkpoint<0?RaceRespawn{racer}:raceDetail::respawn(c,racer,at.checkpoint,at.slot);
}

// One call per strictly increasing tick with every racer's sample (missing racers keep their last position).
// respawnRequests: racers the owner wants reset (stuck, off track, destroyed). Every RespawnRequested is mirrored
// in report.respawns; the owner teleports the vehicle (respawnVehicle) before the next tick. The policy already
// moves the racer's tracked position there, so the teleport never counts as a crossing.
inline std::optional<RaceReport> stepRace(const RaceCourse& c,const RaceConfig& cfg,RaceState& s,uint32_t tick,std::span<const RaceSample> samples,std::span<const int64_t> respawnRequests={}){
    using namespace raceDetail;
    if(!vehicleDetail::tickOk(s.initialized,s.lastTick,tick))return {};
    auto row=rows(s);if(!row||!fledge::soundRace(*row,s.lastTick))return {};
    const auto told=fledge::stepRaceRows<Real>(rules(c,cfg),speeds(cfg),places(c),*row,samples.data(),samples.size(),respawnRequests,tick);if(fledge::unsound(told))return {};
    back(*row,s);s.lastTick=tick;s.initialized=true;
    RaceReport report;report.events.reserve(told.size()/4);
    for(std::size_t i=0;i<told.size();i+=4){
        const RaceEvent e{RaceEventKind(told[i]),told[i+1],told[i+2]};report.events.push_back(e);
        if(e.kind==RaceEventKind::RespawnRequested)report.respawns.push_back(respawn(c,e.racer,e.value,told[i+3]));
    }
    report.standings=standings(c,*row);return report;
}
inline bool raceFinished(const RaceState& s){return s.route.finishers==s.route.racers.size();}
// Racer with place 1 once someone finished, else 0.
inline int64_t raceWinner(const RaceState& s){for(const auto& [id,p]:s.route.racers)if(p.place==1)return id;return 0;}
}
