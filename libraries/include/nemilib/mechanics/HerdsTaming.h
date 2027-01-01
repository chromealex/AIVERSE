#pragma once
#include "engine/mechanics/Namespace.h"
// herds-taming: group behaviour and taming for animals driven by survival-ecology (EcologyAnimals.h decides the state
// of single animals; this package adds the group and the bond with players).
// - Herds: a leader that wanders between goals around a home, members that keep cohesion around the leader with spacing,
//   panic that spreads to the whole herd when one member is alarmed (flee directly away from the threat), leader
//   succession on death (lowest id), and off-screen simulation: far herds move their home along seeded legs and grow or
//   shrink by birth/death rates without simulating members.
// - Taming: trust per (animal, player) raised by feeding preferred food, lost on scares and over time; reaching the
//   threshold makes the animal tamed by that player; tamed animals take Follow / Stay / Guard orders.
// Outputs are desired directions and speeds (length <= 1) plus events; the owner steers bodies (navmesh, flow field).
// Fixed math; record kind 209 (HerdState).
#include "engine/mechanics/PolicyCommon.h"
#include "engine/mechanics/fledge/Life.h"
#include <array>
namespace nemi::lib::mechanics {
struct HerdConfig {Real cohesionRadius=8_fx,spacing=2_fx,wanderRadius=30_fx,arriveRadius=3_fx,fleeDistance=40_fx;uint32_t panicTicks=300,wanderPauseTicks=240;
    int64_t birthPerDayMicro=20000,deathPerDayMicro=10000;uint32_t ticksPerDay=72000;std::size_t maxMembers=64;};
struct Herd {int64_t id=0,species=0,leader=0;Vec3 home{},goal{};std::vector<int64_t> members;uint32_t panicUntil=0,pauseUntil=0;Vec3 threat{};int64_t offscreenCount=0;bool offscreen=false;};
struct TameBond {int64_t trust=0,owner=0;uint32_t lastFed=0;uint8_t order=0;bool tamed=false;};   // order: 0 follow, 1 stay, 2 guard
struct HerdState {std::map<int64_t,Herd> herds;std::map<int64_t,std::map<int64_t,TameBond>> bonds;uint32_t lastTick=0;uint64_t seed=1;bool initialized=false;};   // animal -> player -> bond
struct MemberFact {int64_t id=0;Vec3 position{};bool alive=true,alarmed=false;Vec3 threat{};};
struct HerdSteer {int64_t animal=0;Vec3 direction{};Real speed{};bool fleeing=false;};
enum class HerdEventKind:uint8_t {Panicked,Calmed,LeaderChanged,Born,Died,Fed,Scared,Tamed,OrderChanged};
struct HerdEvent {HerdEventKind kind{};int64_t herd=0,animal=0,player=0,value=0;};   // value: births/deaths of an off-screen herd
struct TamingDef {int64_t species=0,preferredFood=0,trustPerFeed=200,otherFoodTrust=50,scareLoss=300,decayPerDay=100,threshold=1000;uint32_t feedCooldownTicks=600;};
enum class TameCommandKind:uint8_t {Feed,Scare,Order};
struct TameCommand {TameCommandKind kind{};int64_t animal=0,player=0,food=0;uint8_t order=0;};
struct HerdReport {std::vector<HerdSteer> steer;std::vector<HerdEvent> events;};

inline bool valid(const HerdConfig& c){return c.cohesionRadius>Real{}&&c.spacing>Real{}&&c.wanderRadius>Real{}&&c.arriveRadius>Real{}&&c.fleeDistance>Real{}&&c.ticksPerDay>0&&c.maxMembers>0
    &&c.birthPerDayMicro>=0&&c.deathPerDayMicro>=0;}
inline uint32_t herdRand(uint64_t seed,uint32_t tick,int64_t herd,uint32_t salt){return fledge::herdChance(seed,tick,herd,salt);}
inline Vec3 herdGoal(const HerdConfig& c,uint64_t seed,uint32_t tick,const Herd& h){const auto way=fledge::herdWay(c.wanderRadius,seed,tick,h.id);return h.home+Vec3{way[0],{},way[1]};}
inline bool addHerd(HerdState& s,Herd h){if(h.id<=0||s.herds.contains(h.id)||!policyBounded(h.home))return false;std::sort(h.members.begin(),h.members.end());
    if(!policySortedUnique(h.members)||(!h.members.empty()&&h.members.front()<=0))return false;if(!h.leader&&!h.members.empty())h.leader=h.members.front();h.goal=h.home;s.herds.emplace(h.id,h);return true;}

// facts: every member of every on-screen herd this tick (ascending id). Members missing from facts are treated as dead.
// The rules are in engine/fledge/herds.fdg.
inline std::optional<HerdReport> stepHerds(const HerdConfig& c,const std::map<int64_t,TamingDef>& taming,HerdState& state,uint32_t tick,std::span<const MemberFact> facts,
    std::span<const TameCommand> commands,std::span<const int64_t> offscreenHerds={}){
    std::optional<HerdReport> out;
    if(!policyTickOk(state.initialized,state.lastTick,tick)||facts.size()>kPolicyMaxObjects||commands.size()>kPolicyMaxCommands)return out;
    for(const auto& cmd:commands)if(cmd.animal<=0||cmd.player<=0)return out;
    for(auto id:offscreenHerds)if(!state.herds.contains(id))return out;
    fledge::LifeRoom room;fledge::LifePlaces<Real> places;auto &herds=room.row(),&members=room.row(),&who=room.row(),&steers=room.row(),&events=room.row();
    auto &spots=places.row(),&at=places.row(),&ways=places.row();
    static thread_local std::vector<int32_t> order,left;
    const auto fact=[&](const MemberFact& f){who.insert(who.end(),{f.id,int64_t(f.alive),int64_t(f.alarmed)});at.insert(at.end(),{f.position.x,f.position.y,f.position.z,f.threat.x,f.threat.y,f.threat.z});};
    who.reserve(3*facts.size());at.reserve(6*facts.size());
    if(std::is_sorted(facts.begin(),facts.end(),[](const auto& a,const auto& b){return a.id<b.id;}))for(const auto& f:facts)fact(f);
    else{
        order.resize(facts.size());for(std::size_t i=0;i<order.size();++i)order[i]=int32_t(i);
        std::stable_sort(order.begin(),order.end(),[&](int32_t a,int32_t b){return facts[std::size_t(a)].id<facts[std::size_t(b)].id;});
        for(auto i:order)fact(facts[std::size_t(i)]);
    }
    for(const auto& [id,h]:state.herds){
        const auto from=int64_t(members.size());members.insert(members.end(),h.members.begin(),h.members.end());
        const bool far=std::find(offscreenHerds.begin(),offscreenHerds.end(),id)!=offscreenHerds.end();
        herds.insert(herds.end(),{id,h.species,h.leader,h.panicUntil,h.pauseUntil,h.offscreenCount,int64_t(h.offscreen),int64_t(far),from,int64_t(members.size())});
        spots.insert(spots.end(),{h.home.x,h.home.y,h.home.z,h.goal.x,h.goal.y,h.goal.z,h.threat.x,h.threat.y,h.threat.z});
    }
    steers.resize(2*members.size());ways.resize(4*members.size());left.assign(state.herds.size()+1,0);
    const std::array<Real,5> reach{c.cohesionRadius,c.spacing,c.wanderRadius,c.arriveRadius,c.fleeDistance};
    const fledge::HerdPace pace{c.panicTicks,c.wanderPauseTicks,c.birthPerDayMicro,c.deathPerDayMicro,c.ticksPerDay,int64_t(std::min<std::uint64_t>(c.maxMembers,INT64_MAX))};
    if(!fledge::stepHerdRows<Real>(reach,pace,herds,members,spots,who,at,state.seed,tick,steers,ways,left,events))return out;
    auto& r=out.emplace();state.initialized=true;state.lastTick=tick;
    const int64_t* h=herds.data();const Real* s=spots.data();const int32_t* n=left.data();
    for(auto& [id,x]:state.herds){
        x.leader=h[2];x.panicUntil=uint32_t(h[3]);x.pauseUntil=uint32_t(h[4]);x.offscreenCount=h[5];x.offscreen=h[7]!=0;
        if(std::size_t(*n)!=x.members.size())x.members.assign(members.begin()+h[8],members.begin()+h[8]+*n);
        x.home={s[0],s[1],s[2]};x.goal={s[3],s[4],s[5]};x.threat={s[6],s[7],s[8]};h+=10;s+=9;++n;
    }
    r.steer.reserve(std::size_t(*n));
    for(std::size_t i=0;i<std::size_t(*n);++i)r.steer.push_back({steers[2*i],{ways[4*i],ways[4*i+1],ways[4*i+2]},ways[4*i+3],steers[2*i+1]!=0});
    for(std::size_t i=0;i<events.size();i+=4)r.events.push_back({HerdEventKind(events[i]),events[i+1],events[i+2],0,events[i+3]});
    const bool dayEnds=tick%c.ticksPerDay==0;if(commands.empty()&&(!dayEnds||state.bonds.empty()))return out;
    // Taming.
    auto &tastes=room.row(),&bonds=room.row(),&wishes=room.row();events.clear();
    for(const auto& [sp,t]:taming)tastes.insert(tastes.end(),{sp,t.preferredFood,t.trustPerFeed,t.otherFoodTrust,t.scareLoss,t.decayPerDay,t.threshold,t.feedCooldownTicks});
    for(const auto& [a,m]:state.bonds)for(const auto& [p,b]:m)bonds.insert(bonds.end(),{a,p,b.trust,b.owner,b.lastFed,b.order,int64_t(b.tamed)});
    for(const auto& cmd:commands){
        int64_t species=0;for(const auto& [hid,x]:state.herds){(void)hid;if(std::binary_search(x.members.begin(),x.members.end(),cmd.animal))species=x.species;}
        wishes.insert(wishes.end(),{int64_t(cmd.kind),cmd.animal,cmd.player,cmd.food,cmd.order,species});
    }
    fledge::tameAnimals(tastes,bonds,wishes,tick,dayEnds,events);
    for(std::size_t i=0;i<bonds.size();i+=7)state.bonds[bonds[i]][bonds[i+1]]={bonds[i+2],bonds[i+3],uint32_t(bonds[i+4]),uint8_t(bonds[i+5]),bonds[i+6]!=0};
    for(std::size_t i=0;i<events.size();i+=3)r.events.push_back({HerdEventKind(events[i]),0,events[i+1],events[i+2]});
    return out;
}
// Tamed animals with a Follow order leave their herd's steering to the owner: steer toward the player.
inline std::optional<int64_t> tamedOwner(const HerdState& s,int64_t animal){auto it=s.bonds.find(animal);if(it==s.bonds.end())return std::nullopt;for(auto& [p,b]:it->second)if(b.tamed)return p;return std::nullopt;}
inline void io(Archive& a,Herd& h){a(h.id,h.species,h.leader,h.home,h.goal,h.members,h.panicUntil,h.pauseUntil,h.threat,h.offscreenCount,h.offscreen);}
inline void io(Archive& a,TameBond& b){a(b.trust,b.owner,b.lastFed,b.order,b.tamed);}
inline void io(Archive& a,HerdState& s){a(s.herds,s.bonds,s.lastTick,s.seed,s.initialized);}
inline uint16_t stateKind(const HerdState&){return 209;}
inline bool valid(const HerdState& s){if(!policyPositiveKeys(s.herds)||!policyPositiveKeys(s.bonds))return false;for(auto& [id,h]:s.herds)if(id!=h.id||!policySortedUnique(h.members)||!policyBounded(h.home))return false;return true;}
}
