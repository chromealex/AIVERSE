#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-controllers: one race from the starting grid to the results, on top of RaceCourse (checkpoints, laps,
// standings, wrong way, respawns) and the race bot (bots/RaceBot.h). Host-independent: a top-down, first-person or
// native host owns the vehicles and calls two functions per authoritative tick:
//
//   1. raceSessionInputs(...) before the vehicles step: the pedals of every racer this tick. Countdown, a finished
//      racer and a finished race hold the brakes; computer racers get the race bot's input; players keep their own.
//   2. stepRaceSession(...) after the vehicles step (and the host's collisions): every racer's position / velocity ->
//      checkpoints, laps, standings, respawns (the host teleports with respawnVehicle) and the race phase.
//
// Phases: Countdown (grid, brakes held) -> Running at goTick -> Finished when every racer finished, `finishGraceTicks`
// after the first finisher, or `timeoutTicks` after the start. Fixed math, integer ticks, no randomness; the state is
// a versioned mechanics::save / load record (kind 128, VehiclePersistence.h) and hashes with vehicleHash.
#include "engine/mechanics/RaceCourse.h"
#include "engine/bots/RaceBot.h"
#include "engine/mechanics/fledge/RaceSession.h"
#include <algorithm>
#include <map>
#include <optional>
#include <span>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr uint32_t kRaceSessionMaxTicks=100000000;
struct RaceSessionConfig{
    uint32_t countdownTicks=180;      // brakes held on the grid this long after the session starts
    uint32_t finishGraceTicks=600;    // the race ends this long after the first finisher (0 = wait for everybody)
    uint32_t timeoutTicks=0;          // the race ends this long after the start signal (0 = never)
    RaceConfig race;bots::RaceBotConfig bot;
};
enum class RacePhase:uint8_t{Countdown,Running,Finished};
struct RaceSessionRacer{int64_t id=0;bool bot=false;};
struct RaceSessionState{
    RacePhase phase=RacePhase::Countdown;
    uint32_t goTick=0,firstFinishTick=0,endTick=0,lastInputTick=0,lastTick=0;
    RaceState race;std::map<int64_t,bots::RaceBotState> bots;   // computer racers only
    std::vector<RaceStanding> standings;                         // after the last stepRaceSession (grid order before)
    bool firstFinished=false,inputsInitialized=false,initialized=false;
};
// What the host knows about one racer this tick: its vehicle pose and, for players, the pedals they hold.
struct RaceDriver{int64_t racer=0;Vec3 position{},velocity{};Real yaw{};VehicleInput input{};};
struct RaceSessionInput{int64_t racer=0;VehicleInput input{};bool bot=false;bool operator==(const RaceSessionInput& o)const{
    return racer==o.racer&&bot==o.bot&&input.throttle==o.input.throttle&&input.brake==o.input.brake&&input.steer==o.input.steer&&input.handbrake==o.input.handbrake;}};
enum class RaceSessionEventKind:uint8_t{None,Started,Ended};
struct RaceSessionReport{RaceReport race;std::vector<RaceSessionEventKind> session;};

// The rules and the state as race_session.fdg takes them.
namespace raceDetail {
inline fledge::SessionRules rules(const RaceSessionConfig& c){return {c.countdownTicks,c.finishGraceTicks,c.timeoutTicks};}
inline fledge::SessionWords words(const RaceSessionState& s){
    return {int64_t(s.phase),s.goTick,s.firstFinishTick,s.endTick,s.lastInputTick,s.lastTick,s.firstFinished,s.inputsInitialized,s.initialized};}
inline void back(const fledge::SessionWords& w,RaceSessionState& s){
    s.phase=RacePhase(w[0]);s.goTick=uint32_t(w[1]);s.firstFinishTick=uint32_t(w[2]);s.endTick=uint32_t(w[3]);s.lastInputTick=uint32_t(w[4]);
    s.lastTick=uint32_t(w[5]);s.firstFinished=w[6]!=0;s.inputsInitialized=w[7]!=0;s.initialized=w[8]!=0;}
template<class M> std::vector<int64_t> ids(const M& m){std::vector<int64_t> out;out.reserve(m.size());for(const auto& [id,v]:m)out.push_back(id);return out;}
}
inline bool valid(const RaceSessionConfig& c){return fledge::soundSessionRules(raceDetail::rules(c))&&valid(c.race)&&bots::valid(c.bot);}
inline bool valid(const RaceSessionState& s){
    if(!valid(s.race))return false;
    for(const auto& [id,b]:s.bots)if(!bots::valid(b))return false;
    std::vector<int64_t> places;places.reserve(s.standings.size());for(const auto& st:s.standings)places.push_back(st.racer);
    return fledge::soundSession(raceDetail::words(s),raceDetail::ids(s.race.racers),raceDetail::ids(s.bots),places);
}
// racers: ascending unique positive ids (also the team: free-for-all). A course with computer racers needs a
// racing line (line == nullptr or invalid -> nullopt). startTick: the first tick the host will step.
inline std::optional<RaceSessionState> makeRaceSession(const RaceCourse& course,const RaceSessionConfig& cfg,std::span<const RaceSessionRacer> racers,
                                                       const bots::RaceLine* line,uint32_t startTick){
    if(!valid(cfg)||racers.size()>kRaceMaxRacers)return {};
    std::vector<int64_t> who;std::vector<std::pair<int64_t,int64_t>> ids;bool anyBot=false;
    for(const auto& r:racers){who.push_back(r.id);ids.push_back({r.id,r.id});anyBot=anyBot||r.bot;}
    const auto words=fledge::startSession(raceDetail::rules(cfg),who,anyBot,line&&bots::valid(*line),startTick);if(!words)return {};
    auto race=makeRace(course,ids);if(!race)return {};
    RaceSessionState s;s.race=std::move(*race);raceDetail::back(*words,s);
    for(const auto& r:racers)if(r.bot)s.bots[r.id]={};
    s.standings=raceStandings(course,s.race);
    return s;
}
inline bool raceSessionRunning(const RaceSessionState& s,uint32_t tick){return s.phase!=RacePhase::Finished&&tick>=s.goTick;}
// Ticks until the start signal (0 once the race runs); for HUD countdowns.
inline uint32_t raceSessionCountdown(const RaceSessionState& s,uint32_t tick){return tick>=s.goTick?0:s.goTick-tick;}
inline int64_t raceSessionWinner(const RaceSessionState& s){return raceWinner(s.race);}
inline const RaceStanding* raceSessionStanding(const RaceSessionState& s,int64_t racer){for(const auto& st:s.standings)if(st.racer==racer)return &st;return nullptr;}
// What a HUD shows to one racer (every host and client draws the same thing; racer 0 = a spectator).
struct RaceView{
    bool enabled=false;uint8_t phase=0;int64_t racer=0;uint16_t place=0,racers=0,lap=0,laps=0,checkpoint=0,checkpoints=0;
    uint32_t countdownTicks=0;bool wrongWay=false,finished=false;int64_t winner=0;
    std::vector<int64_t> order;   // racer ids by place
    bool operator==(const RaceView&)const=default;
};
inline RaceView raceView(const RaceCourse& c,const RaceSessionState& s,int64_t racer,uint32_t tick){
    RaceView v;v.enabled=true;v.phase=uint8_t(s.phase);v.racer=racer;v.racers=uint16_t(s.race.racers.size());v.laps=uint16_t(c.laps);
    v.checkpoints=uint16_t(c.checkpoints.size());v.countdownTicks=raceSessionCountdown(s,tick);v.winner=raceSessionWinner(s);
    for(const auto& st:s.standings){
        v.order.push_back(st.racer);
        if(st.racer==racer){v.place=uint16_t(st.place);v.lap=uint16_t(fledge::shownLap(st.lap,st.finished,c.laps));
            v.checkpoint=uint16_t(st.nextCheckpoint);v.wrongWay=st.wrongWay;v.finished=st.finished;}
    }
    return v;
}

// Phase 1 (before the vehicles step). drivers: one entry per racer that has a vehicle this tick (any order);
// racers without an entry are skipped. Returns the pedals per racer in ascending racer order, nullopt (state
// untouched) on invalid input or a repeated tick.
inline std::optional<std::vector<RaceSessionInput>> raceSessionInputs(const RaceSessionConfig& cfg,const bots::RaceLine* line,RaceSessionState& s,uint32_t tick,
                                                                     std::span<const RaceDriver> drivers){
    if(!valid(cfg)||!valid(s)||drivers.size()>kRaceMaxRacers||(!s.bots.empty()&&(!line||!bots::valid(*line))))return {};
    std::vector<int64_t> who;std::vector<Real> at;std::array<bool,kRaceMaxRacers> finished{};std::size_t many=0;who.reserve(drivers.size());at.reserve(6*drivers.size());
    for(const auto& d:drivers){who.push_back(d.racer);at.insert(at.end(),{d.position.x,d.position.y,d.position.z,d.velocity.x,d.velocity.y,d.velocity.z});}
    for(const auto& [id,r]:s.race.route.racers)finished[many++]=r.finished;
    auto words=raceDetail::words(s);const auto racers=uint32_t(s.race.racers.size());
    const auto plan=fledge::sessionPedals<Real>(words,raceDetail::ids(s.race.racers),std::span<const bool>(finished.data(),many),raceDetail::ids(s.bots),who,at,tick);if(!plan)return {};
    auto bots=s.bots;std::vector<RaceSessionInput> out;out.reserve(plan->size());
    for(const auto& p:*plan){
        const auto& d=drivers[std::size_t(p.driver)];RaceSessionInput r;r.racer=d.racer;const auto bot=bots.find(d.racer);r.bot=bot!=bots.end();
        if(p.role==fledge::Pedals::Hold){r.input.brake=1_fx;r.input.handbrake=true;}
        else if(p.role==fledge::Pedals::Own)r.input=d.input;
        else {
            std::vector<bots::RaceBotOpponent> opponents;opponents.reserve(plan->size());
            for(const auto& o:*plan)if(o.driver!=p.driver){const auto& other=drivers[std::size_t(o.driver)];opponents.push_back({other.racer,other.position,other.velocity});}
            uint32_t place=1;if(auto st=raceSessionStanding(s,d.racer))place=std::clamp<uint32_t>(st->place,1,racers);
            const auto decision=bots::stepRaceBot(cfg.bot,*line,bot->second,tick,{d.position,d.velocity,d.yaw,place,racers,opponents});
            if(!decision)return {};
            r.input=decision->input;
        }
        out.push_back(r);
    }
    s.bots=std::move(bots);raceDetail::back(words,s);return out;
}

// Phase 2 (after the vehicles step). samples: every racer's position / velocity (see stepRace); respawnRequests:
// racers the host wants reset (off the track, destroyed). Returns nullopt (state untouched) on invalid input.
inline std::optional<RaceSessionReport> stepRaceSession(const RaceCourse& course,const RaceSessionConfig& cfg,RaceSessionState& s,uint32_t tick,
                                                        std::span<const RaceSample> samples,std::span<const int64_t> respawnRequests={}){
    if(!valid(cfg)||!valid(s))return {};
    auto words=raceDetail::words(s);const auto now=fledge::beginSession(words,tick);if(now==fledge::SessionStep::Refused)return {};
    RaceSessionReport report;if(now==fledge::SessionStep::Over){raceDetail::back(words,s);return report;}
    auto race=s.race;const bool running=now!=fledge::SessionStep::Waiting;
    if(now==fledge::SessionStep::Started){
        // Standing on the grid is not being stuck: the counters start with the race.
        for(auto& [id,r]:race.racers){r.slowFor=0;r.wrongWayFor=0;}
        report.session.push_back(RaceSessionEventKind::Started);
    }
    // Respawn requests before the start are meaningless: the grid holds everybody.
    auto raceCfg=cfg.race;if(!running){raceCfg.stuckTicks=0;raceCfg.respawnWrongWayTicks=0;}
    auto stepped=stepRace(course,raceCfg,race,tick,samples,running?respawnRequests:std::span<const int64_t>{});if(!stepped)return {};
    report.race=std::move(*stepped);
    const bool came=std::any_of(report.race.events.begin(),report.race.events.end(),[](const RaceEvent& e){return e.kind==RaceEventKind::Finished;});
    if(fledge::finishSession(raceDetail::rules(cfg),words,tick,came,raceFinished(race)))report.session.push_back(RaceSessionEventKind::Ended);
    s.race=std::move(race);s.standings=report.race.standings;raceDetail::back(words,s);return report;
}
}
