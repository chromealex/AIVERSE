#pragma once
#include "engine/mechanics/Namespace.h"
// Stealth and senses: a generic per-agent perception policy (not grid fog of war). Sight cones with
// near/peripheral ranges, hearing with occlusion and budgets, footprint/scent markers, per observer-target
// suspicion meters, alert propagation to allies, search behaviour, disguises and hiding spots.
// The owner supplies poses, multipliers, LOS and occlusion; the policy returns perception records and events.
// It never moves agents. Fixed math, integer ticks, deterministic order (stable ascending IDs).
#include "engine/core/Fixed.h"
#include "engine/fledge/Senses.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr Real kSensesCoordLimit=Real::fromInt(100000);
inline constexpr std::size_t kSensesMaxAgents=4096,kSensesMaxNoises=4096,kSensesMaxCandidates=4096,kSensesMaxMarkers=65536,
    kSensesMaxAlerts=65536,kSensesMaxPoints=64,kSensesMaxList=64;
inline constexpr int64_t kSensesFull=1000,kSensesMaxScale=4000,kSensesMaxMeter=1000000000;
inline constexpr uint32_t kSensesMaxBudget=10000000,kSensesMaxTicks=10000000;

enum class Awareness:uint8_t {Unaware,Suspicious,Searching,Alert};
enum class SenseKind:uint8_t {None,Sight,Hearing,Trail,Alert};
enum class SightZone:uint8_t {None,Near,Focus,Peripheral};

// ---- Configuration. Distances in Fixed metres, angles in turns (yaw around +Y, yaw 0 faces +Z),
// strengths/multipliers in milli (1000 = full), meters in owner milli-units, durations in ticks.
struct SightConfig {
    Real nearRange=2_fx,range=20_fx,halfAngle=Real::fromRatio(1,8),peripheralRange=8_fx,peripheralHalfAngle=Real::fromRatio(1,4);
    int64_t nearMilli=1000,farMilli=250,peripheralMilli=400,minMilli=10;uint32_t maxQueries=4096; // LOS calls per tick
};
struct HearingConfig {int64_t thresholdMilli=20;uint32_t maxNoises=32,maxQueries=256;Real maxRadius=200_fx;};
struct TrailConfig {uint32_t lifetime=600;Real range=3_fx;uint32_t maxMarkers=1024;int64_t minMilli=20;};
struct SuspicionConfig {int64_t maximum=1000,suspiciousAt=200,searchingAt=500,alertAt=1000,sightGain=60,hearingGain=300,trailGain=15,decayPerTick=2;uint32_t decayDelay=90;};
struct AlertConfig {Real radius=15_fx;uint32_t delay=30;int64_t receivedMilli=500;uint32_t maxPending=1024;bool relay=false;};
struct SearchConfig {uint32_t giveUpTicks=900;Real pointRadius=1_fx,candidateRadius=12_fx;uint32_t maxPoints=6;};
struct HidingConfig {Real enterRange=Real::fromRatio(3,2);};
struct SensesConfig {SightConfig sight;HearingConfig hearing;TrailConfig trail;SuspicionConfig suspicion;AlertConfig alert;SearchConfig search;HidingConfig hiding;};

inline Awareness awarenessOf(const SuspicionConfig& c,int64_t meter){return Awareness(fledge::senseLevel(meter,c.suspiciousAt,c.searchingAt,c.alertAt));}

// ---- Immutable definitions (see SensesData.h for JSON).
// A disguise fools observers of the listed teams: their stimuli from the wearer are scaled by scaleMilli
// inside the allowed zones (empty = everywhere) and by trespassScaleMilli elsewhere. Any action listed in
// blownBy blows it for everyone until the owner equips a disguise again.
struct DisguiseDef {int64_t id=0;std::vector<int64_t> factions,zones,blownBy;int64_t scaleMilli=250,trespassScaleMilli=1000;};
struct HidingSpot {int64_t id=0;Vec3 position{};uint32_t capacity=1;};
struct SenseDefinitions {std::map<int64_t,DisguiseDef> disguises;std::map<int64_t,HidingSpot> spots;};

// ---- Per-tick owner input. Lists may come in any order; IDs must be unique and positive.
// Team 0 is unaffiliated. Observers never sense themselves or targets of their own nonzero team.
struct SenseAgent {
    int64_t id=0,team=0;Vec3 position{};Real yaw{},eyeHeight=Real::fromRatio(17,10); // feet position; eye = position + eyeHeight up
    int64_t sightMilli=1000,hearingMilli=1000,trailMilli=1000;                          // sensitivities, 0 disables the sense
};
struct SenseTarget {
    int64_t id=0,team=0;Vec3 position{};                                       // point tested for sight
    int64_t lightMilli=1000,coverMilli=1000,stanceMilli=1000,visibilityMilli=1000; // owner multipliers 0..4000
    int64_t zone=0;std::vector<int64_t> actions;                               // zone for disguises, actions performed this tick
    int64_t equipDisguise=-1,enterHiding=0;bool exitHiding=false;              // -1 keep, 0 remove, >0 equip; spot id to enter
    bool leaveTrail=false;int64_t trailMilli=1000;                             // deposit a footprint/scent marker this tick
};
// source 0 = anonymous disturbance (thrown object, alarm); it can raise suspicion up to Searching only.
struct NoiseEvent {int64_t id=0,source=0,team=0;Vec3 position{};Real radius{};int64_t loudnessMilli=1000;};
struct SearchCandidate {int64_t id=0;Vec3 position{};int64_t spot=0;}; // spot: hiding spot checked when this point is reached
struct SensesInput {std::vector<SenseAgent> observers;std::vector<SenseTarget> targets;std::vector<NoiseEvent> noises;std::vector<SearchCandidate> candidates;};

// ---- Dynamic state (persisted by SensesPersistence.h, kinds 48..52).
struct AwarenessRecord {int64_t meter=0;Awareness level=Awareness::Unaware;Vec3 lastKnown{};uint32_t lastKnownTick=0,lastStimulus=0;SenseKind lastSense=SenseKind::None;};
struct SearchPoint {int64_t candidate=0,spot=0;Vec3 position{};}; // candidate 0 = the last known position itself
struct SearchState {bool active=false;int64_t target=0;Vec3 lastKnown{};std::vector<SearchPoint> points;uint32_t next=0,startedAt=0,deadline=0;};
struct ObserverState {std::map<int64_t,AwarenessRecord> targets;SearchState search;};
struct TrailMarker {int64_t id=0,owner=0,team=0;Vec3 position{};uint32_t placedAt=0;int64_t strengthMilli=0;};
struct PendingAlert {uint32_t deliverAt=0,sentAt=0;int64_t to=0,from=0,target=0;Vec3 position{};};
struct DisguiseState {int64_t disguise=0;uint32_t since=0;bool blown=false;};
struct HidingState {int64_t spot=0;uint32_t enteredAt=0;std::vector<int64_t> revealedTo;}; // observers who saw the entry or found it
struct SensesState {
    std::map<int64_t,ObserverState> observers;std::vector<TrailMarker> markers;int64_t nextMarker=1;std::vector<PendingAlert> alerts;
    std::map<int64_t,DisguiseState> disguises;std::map<int64_t,HidingState> hiding;uint32_t lastTick=0;bool initialized=false;
};

// ---- The words that Fledge reads (senses.fdg says what each is).
namespace detail {
static_assert(sizeof(Real)==8&&sizeof(SenseAgent)==80&&offsetof(SenseAgent,position)==16&&offsetof(SenseAgent,sightMilli)==56);
static_assert(sizeof(NoiseEvent)==64&&offsetof(NoiseEvent,radius)==48&&sizeof(SearchCandidate)==40&&offsetof(SearchCandidate,spot)==32);
class SenseRow {
    std::vector<int64_t>& w_;
    enum:std::size_t {Tick,Begun,Last,NextTrace,Watchers,Targets=6,Noises=8,Goals=10,Disguises=12,Spots=14,Minds=16,Known=18,Points=20,Traces=22,Letters=24,Worn=26,Hidden=28,Rules=30,Head=67};
    template<class T> static int64_t word(T v){if constexpr(std::is_same_v<T,Real>)return std::bit_cast<int64_t>(v);else return int64_t(v);}
    template<class... T> void put(std::size_t& at,T... v){((w_[at++]=word(v)),...);}
    void put(std::size_t& at,Vec3 v){put(at,v.x,v.y,v.z);}
    // Room for a list; what its entries point to comes behind it.
    std::size_t open(std::size_t list,std::size_t many,std::size_t words){const auto at=w_.size();w_[list]=int64_t(at);w_[list+1]=int64_t(many);w_.resize(at+many*words);return at;}
    void behind(std::size_t& at,const std::vector<int64_t>& list){const auto from=w_.size();w_.insert(w_.end(),list.begin(),list.end());put(at,from,list.size());}
    template<class T> void whole(std::size_t list,const std::vector<T>& from){
        static_assert(std::is_trivially_copyable_v<T>);const auto at=open(list,from.size(),sizeof(T)/8);if(!from.empty())std::memcpy(w_.data()+at,from.data(),from.size()*sizeof(T));
    }
public:
    explicit SenseRow(std::vector<int64_t>& w):w_(w){w_.assign(Head,0);w_[NextTrace]=1;}
    std::span<const int64_t> words()const{return w_;}
    std::size_t targets()const{return std::size_t(w_[Targets]);}
    std::size_t watchers()const{return std::size_t(w_[Watchers]);}
    std::size_t goals()const{return std::size_t(w_[Goals]);}
    Vec3 place(int64_t at)const{const auto* p=w_.data()+at;return {std::bit_cast<Real>(p[0]),std::bit_cast<Real>(p[1]),std::bit_cast<Real>(p[2])};}
    std::size_t add(Vec3 v){auto at=w_.size();w_.resize(at+3);auto to=at;put(to,v);return at;}
    void add(const SensesConfig& c){
        const auto& s=c.sight;const auto& h=c.hearing;const auto& t=c.trail;const auto& m=c.suspicion;const auto& a=c.alert;const auto& q=c.search;std::size_t at=Rules;
        put(at,s.nearRange,s.range,s.halfAngle,s.peripheralRange,s.peripheralHalfAngle,h.maxRadius,t.range,a.radius,q.pointRadius,q.candidateRadius,c.hiding.enterRange);
        put(at,s.nearMilli,s.farMilli,s.peripheralMilli,s.minMilli,s.maxQueries,h.thresholdMilli,h.maxNoises,h.maxQueries,t.lifetime,t.maxMarkers,t.minMilli);
        put(at,m.maximum,m.suspiciousAt,m.searchingAt,m.alertAt,m.sightGain,m.hearingGain,m.trailGain,m.decayPerTick,m.decayDelay,a.delay,a.receivedMilli,a.maxPending,a.relay,q.giveUpTicks,q.maxPoints);
    }
    void add(const SenseDefinitions& d){
        auto at=open(Disguises,d.disguises.size(),10);
        for(const auto& [id,x]:d.disguises){put(at,id,x.id,x.scaleMilli,x.trespassScaleMilli);behind(at,x.factions);behind(at,x.zones);behind(at,x.blownBy);}
        at=open(Spots,d.spots.size(),6);
        for(const auto& [id,x]:d.spots){put(at,id,x.id);put(at,x.position);put(at,x.capacity);}
    }
    void add(const std::vector<SenseAgent>& watchers,const std::vector<SenseTarget>& targets,const std::vector<NoiseEvent>& noises,const std::vector<SearchCandidate>& goals){
        whole(Watchers,watchers);whole(Noises,noises);whole(Goals,goals);
        auto at=open(Targets,targets.size(),17);
        for(const auto& t:targets){
            put(at,t.id,t.team);put(at,t.position);put(at,t.lightMilli,t.coverMilli,t.stanceMilli,t.visibilityMilli,t.zone);behind(at,t.actions);
            put(at,t.equipDisguise,t.enterHiding,t.exitHiding,t.leaveTrail,t.trailMilli);
        }
    }
    void add(const SensesState& s,uint32_t tick=0){
        w_[Tick]=tick;w_[Begun]=s.initialized;w_[Last]=s.lastTick;w_[NextTrace]=s.nextMarker;
        std::size_t known=0,points=0;for(const auto& [id,o]:s.observers){(void)id;known+=o.targets.size();points+=o.search.points.size();}
        auto at=open(Minds,s.observers.size(),14);auto k=open(Known,known,9);auto p=open(Points,points,5);
        for(const auto& [id,o]:s.observers){
            const auto& q=o.search;put(at,id,k,o.targets.size(),q.active,q.target);put(at,q.lastKnown);put(at,p,q.points.size(),q.next,q.startedAt,q.deadline,0);
            for(const auto& [t,r]:o.targets){put(k,t,r.meter,r.level);put(k,r.lastKnown);put(k,r.lastKnownTick,r.lastStimulus,r.lastSense);}
            for(const auto& x:q.points){put(p,x.candidate,x.spot);put(p,x.position);}
        }
        at=open(Traces,s.markers.size(),8);
        for(const auto& m:s.markers){put(at,m.id,m.owner,m.team);put(at,m.position);put(at,m.placedAt,m.strengthMilli);}
        at=open(Letters,s.alerts.size(),8);
        for(const auto& a:s.alerts){put(at,a.deliverAt,a.sentAt,a.to,a.from,a.target);put(at,a.position);}
        at=open(Worn,s.disguises.size(),4);
        for(const auto& [id,d]:s.disguises)put(at,id,d.disguise,d.since,d.blown);
        at=open(Hidden,s.hiding.size(),5);
        for(const auto& [id,h]:s.hiding){put(at,id,h.spot,h.enteredAt);behind(at,h.revealedTo);}
    }
};
// The words of the call before are used again.
inline std::vector<int64_t>& senseWords(){static thread_local std::vector<int64_t> words;return words;}
}
// Empty when valid; otherwise the first problem as "section.field: reason".
inline std::string sensesConfigError(const SensesConfig& c){detail::SenseRow row(detail::senseWords());row.add(c);return fledge::sensesWrong<Real>(row.words());}
inline bool valid(const SensesConfig& c){return sensesConfigError(c).empty();}
inline bool valid(const SenseDefinitions& d){detail::SenseRow row(detail::senseWords());row.add(d);return fledge::soundSenseRules<Real>(row.words());}
inline bool valid(const SensesState& s){detail::SenseRow row(detail::senseWords());row.add(s);return fledge::soundSenseState<Real>(row.words());}
namespace detail {
inline SensesState senseStateWith(){SensesState s;s.initialized=true;s.lastTick=std::numeric_limits<uint32_t>::max();return s;}
}
inline bool valid(const ObserverState& o){auto s=detail::senseStateWith();s.observers[1]=o;return valid(s);}
inline bool valid(const AwarenessRecord& r){ObserverState o;o.targets[0]=r;return valid(o);}
inline bool valid(const SearchState& q){ObserverState o;o.search=q;return valid(o);}
inline bool valid(const DisguiseState& d){auto s=detail::senseStateWith();s.disguises[1]=d;return valid(s);}
inline bool valid(const HidingState& h){auto s=detail::senseStateWith();s.hiding[1]=h;return valid(s);}

// ---- Outputs. PerceivedTarget is the compact record bots and the owner consume: one per observer-target
// pair the observer is aware of (meter > 0 or under search), sorted by (observer, target).
struct PerceivedTarget {
    int64_t observer=0,target=0;          // target 0 = anonymous disturbance
    Awareness level=Awareness::Unaware;int64_t suspicion=0;
    Vec3 lastKnown{};uint32_t lastKnownTick=0;SenseKind lastSense=SenseKind::None; // sensed or shared by an ally
    bool sensedNow=false,visibleNow=false;int64_t strengthNow=0; // this tick's strongest stimulus (milli, 0..1000)
    bool searching=false;                 // the observer's active search is about this target
};
enum class SenseEventKind:uint8_t {
    AwarenessChanged, // value = new level, extra = old level
    AlertSent,        // observer = sender, value = receiver
    AlertReceived,    // observer = receiver, value = sender
    AlertDropped,     // value = receiver (absent receiver or pending limit)
    SearchStarted,SearchUpdated, // value = number of points
    SearchPointReached, // value = candidate id, extra = point index
    SearchFound,SearchGaveUp,   // extra = points reached
    DisguiseEquipped, // value = disguise id (0 = removed)
    DisguiseBlown,    // value = action id
    HidingEntered,    // value = spot, extra = observers that saw the entry
    HidingRefused,    // value = spot
    HidingExited,     // value = spot, extra = 1 when it was automatic (left the spot)
    HidingRevealed,   // observer found the target, value = spot
    NoiseDropped      // value = noise id (noise budget)
};
struct SenseEvent {SenseEventKind kind=SenseEventKind::AwarenessChanged;int64_t observer=0,target=0,value=0,extra=0;};
struct SensesReport {
    std::vector<PerceivedTarget> perceived;std::vector<SenseEvent> events;
    uint32_t losQueries=0,losSkipped=0,occlusionQueries=0,occlusionSkipped=0,noisesDropped=0;
};

// ---- Helpers.
inline Vec3 eyeOf(const SenseAgent& a){return a.position+Vec3{{},a.eyeHeight,{}};}
struct SightSample {SightZone zone=SightZone::None;Real distance{};int64_t baseMilli=0,strength=0;}; // before LOS
// Zones: Focus (cone, strength falls from near to far over nearRange..range), Near (any bearing within
// nearRange) and Peripheral (wider cone up to peripheralRange); the strongest wins (Focus on ties).
// The owner's light/cover/stance/visibility multipliers and the observer's sightMilli then scale it (cap 1000).
inline SightSample sampleSight(const SightConfig& c,const SenseAgent& o,const SenseTarget& t){
    detail::SenseRow row(detail::senseWords());SensesConfig all;all.sight=c;row.add(all);row.add({o},{t},{},{});
    SightSample s;std::array<int64_t,2> strengths;s.zone=SightZone(fledge::senseSight<Real>(row.words(),int32_t(row.watchers()),int32_t(row.targets()),strengths,s.distance));
    s.baseMilli=strengths[0];s.strength=strengths[1];return s;
}
// Linear falloff to zero at the noise radius, before occlusion and listener sensitivity (0..4000).
inline int64_t noiseStrength(const NoiseEvent& n,Vec3 ear){
    const std::array<Real,4> noise{n.position.x,n.position.y,n.position.z,n.radius};return fledge::senseLoud<Real>(noise,n.loudnessMilli,ear.x,ear.y,ear.z);
}
inline int64_t trailStrength(const TrailConfig& c,const TrailMarker& m,uint32_t tick){return fledge::senseFaded(c.lifetime,m.placedAt,m.strengthMilli,tick);}
// Milli scale applied to suspicion gains of an observer team from a disguised target in a zone.
inline int64_t disguiseScale(const SenseDefinitions& defs,const SensesState& s,int64_t target,int64_t observerTeam,int64_t zone){
    auto it=s.disguises.find(target);if(it==s.disguises.end()||it->second.blown)return kSensesFull;
    detail::SenseRow row(detail::senseWords());row.add(defs);return fledge::senseDisguised(row.words(),it->second.disguise,observerTeam,zone);
}
// Search points: the last known position first, then candidates within candidateRadius by (distance, id).
inline std::vector<SearchPoint> planSearch(const SearchConfig& c,Vec3 lastKnown,const std::vector<SearchCandidate>& sorted){
    detail::SenseRow row(detail::senseWords());SensesConfig all;all.search=c;row.add(all);row.add({},{},{},sorted);
    std::vector<int32_t> goals;for(std::size_t i=0;i<sorted.size();++i)goals.push_back(int32_t(row.goals()+5*i));
    const auto place=row.add(lastKnown);const auto told=fledge::sensePlan<Real>(row.words(),int32_t(place),goals,c.maxPoints);
    std::vector<SearchPoint> out;for(std::size_t i=0;i+2<told.size();i+=3)out.push_back({told[i],told[i+1],row.place(told[i+2])});
    return out;
}
inline std::optional<SearchPoint> searchGoal(const SensesState& s,int64_t observer){
    auto it=s.observers.find(observer);if(it==s.observers.end()||!it->second.search.active||it->second.search.next>=it->second.search.points.size())return std::nullopt;
    return it->second.search.points[it->second.search.next];
}
inline const AwarenessRecord* awarenessRecord(const SensesState& s,int64_t observer,int64_t target){
    auto it=s.observers.find(observer);if(it==s.observers.end())return nullptr;auto r=it->second.targets.find(target);return r==it->second.targets.end()?nullptr:&r->second;
}
inline bool hidden(const SensesState& s,int64_t target){return s.hiding.contains(target);}
// Entity destroyed or despawned: drop it as observer, target, alert party, marker owner, wearer and hider.
inline void removeSenseAgent(SensesState& s,int64_t id){
    s.observers.erase(id);
    for(auto& [o,os]:s.observers){(void)o;os.targets.erase(id);if(os.search.active&&os.search.target==id)os.search=SearchState{};}
    std::erase_if(s.alerts,[&](const PendingAlert& a){return a.to==id||a.from==id||a.target==id;});
    std::erase_if(s.markers,[&](const TrailMarker& m){return m.owner==id;});
    s.disguises.erase(id);s.hiding.erase(id);
    for(auto& [t,h]:s.hiding){(void)t;std::erase(h.revealedTo,id);}
}

namespace detail {
// Reads what a step tells, number by number, and writes the new state.
struct SenseTold {
    const int64_t* at;const SenseRow& row;
    int64_t next(){return *at++;}
    uint32_t tick(){return uint32_t(next());}
    Vec3 place(){return row.place(next());}
    // What it knew before and knows still keeps its memory.
    void known(std::map<int64_t,AwarenessRecord>& all){
        auto it=all.begin();
        for(auto many=next();many>0;--many){
            const auto target=next();while(it!=all.end()&&it->first<target)it=all.erase(it);
            if(it==all.end()||it->first!=target)it=all.emplace_hint(it,target,AwarenessRecord{});
            auto& r=it->second;r.meter=next();r.level=Awareness(next());r.lastKnown=place();r.lastKnownTick=tick();r.lastStimulus=tick();r.lastSense=SenseKind(next());++it;
        }
        all.erase(it,all.end());
    }
    void search(SearchState& q){
        q.active=next()!=0;if(!q.active){q=SearchState{};return;}
        q.target=next();q.lastKnown=place();q.next=tick();q.startedAt=tick();q.deadline=tick();
        auto points=std::vector<SearchPoint>(std::size_t(next()));for(auto& p:points){p.candidate=next();p.spot=next();p.position=place();}
        q.points=std::move(points);
    }
    void observers(std::map<int64_t,ObserverState>& all,std::size_t many){
        for(;many>0;--many){
            const auto id=next();auto it=all.lower_bound(id);
            if(it==all.end()||it->first!=id){if(at[0]==0&&at[1]==0){at+=2;continue;}it=all.emplace_hint(it,id,ObserverState{});}
            known(it->second.targets);search(it->second.search);
            if(it->second.targets.empty()&&!it->second.search.active)all.erase(it);
        }
    }
    void markers(SensesState& s,uint32_t now){
        const auto gone=std::span(at+1,std::size_t(at[0]));at+=1+gone.size();
        if(!gone.empty()){
            std::size_t i=0,skip=0;std::erase_if(s.markers,[&](const TrailMarker&){const bool out=skip<gone.size()&&gone[skip]==int64_t(i);++i;skip+=out;return out;});
        }
        s.nextMarker=next();
        for(auto many=next();many>0;--many){TrailMarker m;m.id=next();m.owner=next();m.team=next();m.position=place();m.placedAt=now;m.strengthMilli=next();s.markers.push_back(m);}
    }
    void rest(SensesState& s){
        auto alerts=std::vector<PendingAlert>(std::size_t(next()));
        for(auto& a:alerts){a.deliverAt=tick();a.sentAt=tick();a.to=next();a.from=next();a.target=next();a.position=place();}
        s.alerts=std::move(alerts);
        s.disguises.clear();for(auto many=next();many>0;--many){const auto id=next();DisguiseState d;d.disguise=next();d.since=tick();d.blown=next()!=0;s.disguises.emplace_hint(s.disguises.end(),id,d);}
        s.hiding.clear();
        for(auto many=next();many>0;--many){
            const auto id=next();HidingState h;h.spot=next();h.enteredAt=tick();const auto knows=next();h.revealedTo.assign(at,at+knows);at+=knows;s.hiding.emplace_hint(s.hiding.end(),id,std::move(h));
        }
    }
};
}

// One call per authoritative tick, strictly increasing ticks. Order: expire markers, deliver due alerts,
// disguise equip/blow, hiding exits, sight (observer id, then target id; los(observer,target) only for
// samples >= sight.minMilli, at most sight.maxQueries), hiding entries (observers whose LOS succeeded this
// tick saw the entry), hearing (noise budget by loudness desc then id; occlusion(listener,noise) returns
// milli 0..1000, at most hearing.maxQueries), trails, marker deposits, suspicion, alert broadcasts, search.
// Observers absent from the input are frozen; alerts addressed to them are dropped.
// nullopt: invalid config/definitions/state/input or repeated/backwards tick; state untouched.
template<class Los,class Occlusion>
std::optional<SensesReport> stepSenses(const SensesConfig& c,const SenseDefinitions& defs,SensesState& state,uint32_t tick,
    const SensesInput& raw,Los&& los,Occlusion&& occlusion){
    static thread_local std::vector<int64_t> words,told;detail::SenseRow row(words);
    row.add(c);row.add(defs);row.add(raw.observers,raw.targets,raw.noises,raw.candidates);row.add(state,tick);
    struct Asked {const SensesInput& in;std::remove_reference_t<Los>& los;std::remove_reference_t<Occlusion>& occlusion;} asked{raw,los,occlusion};
    fledge::senseStep<Real>(row.words(),{&asked,
        [](void* p,int32_t o,int32_t t)->bool{auto& a=*static_cast<Asked*>(p);return a.los(static_cast<const SenseAgent&>(a.in.observers[std::size_t(o)]),static_cast<const SenseTarget&>(a.in.targets[std::size_t(t)]));},
        [](void* p,int32_t o,int32_t n)->int64_t{auto& a=*static_cast<Asked*>(p);return int64_t(a.occlusion(static_cast<const SenseAgent&>(a.in.observers[std::size_t(o)]),static_cast<const NoiseEvent&>(a.in.noises[std::size_t(n)])));}},told);
    if(told.empty())return std::nullopt;
    detail::SenseTold t{told.data(),row};SensesReport r;
    r.losQueries=t.tick();r.losSkipped=t.tick();r.occlusionQueries=t.tick();r.occlusionSkipped=t.tick();r.noisesDropped=t.tick();
    r.events.resize(std::size_t(t.next()));for(auto& e:r.events){e.kind=SenseEventKind(t.next());e.observer=t.next();e.target=t.next();e.value=t.next();e.extra=t.next();}
    r.perceived.resize(std::size_t(t.next()));
    for(auto& p:r.perceived){
        p.observer=t.next();p.target=t.next();p.level=Awareness(t.next());p.suspicion=t.next();p.lastKnown=t.place();p.lastKnownTick=t.tick();p.lastSense=SenseKind(t.next());
        p.visibleNow=t.next()!=0;p.strengthNow=t.next();p.sensedNow=p.strengthNow>0;p.searching=t.next()!=0;
    }
    t.observers(state.observers,raw.observers.size());t.markers(state,tick);t.rest(state);state.lastTick=tick;state.initialized=true;
    return r;
}
// The same step without LOS/occlusion geometry: everything in range is visible and unoccluded.
inline std::optional<SensesReport> stepSensesOpen(const SensesConfig& c,const SenseDefinitions& defs,SensesState& state,uint32_t tick,const SensesInput& in){
    return stepSenses(c,defs,state,tick,in,[](const SenseAgent&,const SenseTarget&){return true;},[](const SenseAgent&,const NoiseEvent&){return kSensesFull;});
}
}
