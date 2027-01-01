#pragma once
// A settlement: people with needs, moods and hours of the day, their jobs, stockpiles, workshops, building and alarms (settlement.fdg), grids
// of power, water or gas (power_grid.fdg) and a bot that gives the same commands as a player (settlement_bot.fdg). Whole numbers only; ids
// are positive and everything goes in their order, so the same input gives the same result everywhere.
#include "engine/fledge/Tasks.h"
#include "engine/toolkit/Reservations.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi { class Json; }

namespace nemi::lib::mechanics {

// ---------------------------------------------------------------- the settlement
inline constexpr int64_t kColonyNeedMax=100000;
inline constexpr int64_t kColonyMoodLimit=100000;           // mood range -limit..limit
inline constexpr int kColonyHours=24;
inline constexpr int kColonyLowestPriority=4;               // work priority 1 (highest) .. 4, 0 = disabled
inline constexpr std::size_t kColonyMaxColonists=1024,kColonyMaxJobs=16384,kColonyMaxDefs=4096,kColonyMaxEntries=256;
inline constexpr int64_t kColonyAmountLimit=1000000000000;  // stock / work / capacity bound
inline constexpr int64_t kColonySpeedLimit=100000;          // milli speed multipliers

enum class ColonyBlock:uint8_t {Anything,Work,Sleep,Leisure};
enum class ColonyActivity:uint8_t {Idle,Working,Sleeping,Leisure,Eating,Broken,Incapacitated};
enum class ColonyMoodBand:uint8_t {Breaking,Low,Content,High};
enum class ColonyJobKind:uint8_t {Recipe,Haul,Build,Gather,Response};

// ---- Immutable definitions (bind colonyDefsHash in the save envelope).
struct ColonyMoodStep {int64_t below=0,mood=0;};             // need value < below adds mood (first matching step, ascending below)
struct ColonyNeedDef {
    int64_t id=0,decayPerTick=0,initial=kColonyNeedMax;
    int64_t lowAt=0,criticalAt=0;                            // events + overrides: critical rest -> sleep anywhere, critical meal need -> eat
    int64_t recoveredAt=kColonyNeedMax;                     // sleep/leisure for this need continues until this value
    std::vector<ColonyMoodStep> mood;
};
struct ColonyRestoreDef {ColonyActivity activity=ColonyActivity::Sleeping;int64_t need=0,perTick=0;};
struct ColonyMealDef {int64_t resource=0,need=0,amount=0,ticks=1;}; // eats one unit, restores amount, busy for ticks
struct ColonyWorkTypeDef {int64_t id=0;int defaultPriority=3;};
struct ColonyRecipeDef {int64_t id=0,workstationType=0,workType=0,work=1;systems::Quantities inputs,outputs;};
struct ColonyBlueprintDef {int64_t id=0,workType=0,work=1,workstationType=0;bool needsPower=false;systems::Quantities cost;};
struct ColonyGatherDef {int64_t id=0,workType=0,resource=0,yield=1,work=1;};
struct ColonyHaulDef {int64_t id=0,from=0,to=0,resource=0,keep=0,batch=1,work=1,workType=0;}; // keep `to` stocked from `from`
struct ColonyAlertDef {
    int64_t id=0,workType=0,priority=100,workPerSeverity=1,mood=0;
    bool preempt=true,ignoreSchedule=true;                  // responders drop other jobs / work through sleep blocks
};
struct ColonyConfig {
    int64_t ticksPerHour=60,moodBase=0;
    int64_t breakAt=-60000,lowAt=-20000,highAt=40000;       // mood band thresholds: < breakAt Breaking, < lowAt Low, >= highAt High
    int64_t breakTicks=120,lowSpeedMilli=700,contentSpeedMilli=1000,highSpeedMilli=1200;
    int64_t maxResponseJobs=64;
};
struct ColonyDefs {
    ColonyConfig config;
    std::map<int64_t,ColonyNeedDef> needs;std::vector<ColonyRestoreDef> restores;std::vector<ColonyMealDef> meals;
    int64_t restNeed=0;                                     // need restored by sleeping; critical -> sleep anywhere
    std::map<int64_t,ColonyWorkTypeDef> workTypes;std::map<int64_t,ColonyRecipeDef> recipes;std::map<int64_t,ColonyBlueprintDef> blueprints;
    std::map<int64_t,ColonyGatherDef> gathers;std::map<int64_t,ColonyHaulDef> hauls;std::map<int64_t,ColonyAlertDef> alerts;
};

// ---- Dynamic state (record kind 104).
struct ColonyColonist {
    int64_t id=0;
    std::map<int64_t,int64_t> priorities;                  // work type -> 0..4 (missing: work type default)
    std::map<int64_t,int64_t> skills;                      // work type -> speed milli (missing: 1000)
    std::array<ColonyBlock,kColonyHours> schedule{};
    std::map<int64_t,int64_t> needs;                       // need id -> 0..kColonyNeedMax
    int64_t mood=0;ColonyMoodBand band=ColonyMoodBand::Content;
    ColonyActivity activity=ColonyActivity::Idle;int64_t busyUntil=0,calmUntil=0,job=0,restoring=0; // restoring: need recovered by sleep/leisure; no new break before calmUntil
    bool incapacitated=false;
    bool operator==(const ColonyColonist&)const=default;
};
struct ColonyStockpile {int64_t id=0,capacity=0;systems::Quantities stock;systems::ReservationBook reserved;}; // capacity 0 = unlimited
struct ColonyWorkstation {int64_t id=0,type=0,stockpile=0,recipe=0,target=0,job=0;bool needsPower=false;}; // recipe 0: no bill, target 0: repeat
struct ColonyJob {
    Task task{};ColonyJobKind kind=ColonyJobKind::Recipe;
    int64_t workType=0,ref=0,site=0,from=0,to=0,node=0,amount=0,work=1,progress=0,alert=0,createdAt=0;
    bool blocked=false;
};
struct ColonyAlert {int64_t id=0,kind=0,ref=0,severity=0,raisedAt=0,worked=0;};
struct ColonyState {
    std::map<int64_t,ColonyColonist> colonists;std::map<int64_t,ColonyStockpile> stockpiles;std::map<int64_t,ColonyWorkstation> workstations;
    std::map<int64_t,ColonyJob> jobs;std::map<int64_t,ColonyAlert> alerts;
    int64_t nextJob=1,nextAlert=1,nextStructure=100000,lastCommand=0,lastTick=0;bool initialized=false;
};

// ---- Per-tick input: player/bot commands (same path) and owner facts.
enum class ColonyCommandKind:uint8_t {SetPriority,SetSchedule,SetBill,ClearBill,OrderBuild,OrderGather,CancelJob};
struct ColonyCommand {
    int64_t seq=0;ColonyCommandKind kind=ColonyCommandKind::SetPriority;
    int64_t colonist=0,target=0,ref=0,value=0,stockpile=0; // see colonyCommandValid for per-kind fields
};
struct ColonyRaise {int64_t kind=0,ref=0,severity=1;};
struct ColonyInput {
    std::vector<ColonyCommand> commands;                   // ascending seq; seq <= lastCommand is ignored
    std::vector<ColonyRaise> raise;std::vector<int64_t> clear;      // owner alerts (fire/flood/raid from field/combat owners)
    std::map<int64_t,int64_t> moodModifiers;               // colonist -> extra mood (survival comfort, rooms, ...)
    std::map<int64_t,bool> incapacitated;                  // colonist -> owner health state
    std::vector<int64_t> unpowered;                        // structure ids without power this tick (PowerReport)
    std::map<int64_t,int64_t> gatherAvailable;             // gather node -> amount available now (renewal/ecology owner)
};
enum class ColonyEventKind:uint8_t {
    NeedLow,NeedCritical,NeedRecovered,   // colonist, id = need, value = need value
    MoodBand,MentalBreak,                 // value = new band
    Ate,Starving,                         // id = resource / need
    JobCreated,JobAssigned,JobReleased,JobCompleted,JobBlocked, // job; value = job kind
    Produced,Hauled,Built,Gathered,       // job; id = recipe/haul/blueprint/node; value = amount or new structure id
    AlertRaised,AlertWorked,AlertResolved,// id = alert, value = ref
    CommandIgnored                        // value = seq
};
struct ColonyEvent {ColonyEventKind kind=ColonyEventKind::NeedLow;int64_t colonist=0,job=0,id=0,value=0;};
struct ColonyReport {std::vector<ColonyEvent> events;int64_t working=0,idle=0,sleeping=0,broken=0;};

// ---- What is wrong.
bool colonyQuantitiesValid(const systems::Quantities& q,bool allowEmpty);
std::string colonyDefsError(const ColonyDefs& d); // the first fault, or empty
bool valid(const ColonyDefs& d);
bool valid(const ColonyColonist& c);
bool valid(const ColonyState& s);
bool colonyCommandValid(const ColonyCommand& c); // only its form: what it names may still be missing

// ---- Looking into the maps.
inline int64_t colonyPriority(const ColonyDefs& d,const ColonyColonist& c,int64_t workType){
    if(auto it=c.priorities.find(workType);it!=c.priorities.end())return it->second;
    auto w=d.workTypes.find(workType);return w==d.workTypes.end()?0:w->second.defaultPriority;
}
inline int64_t colonySkill(const ColonyColonist& c,int64_t workType){auto it=c.skills.find(workType);return it==c.skills.end()?1000:it->second;}
inline int64_t colonyHour(const ColonyConfig& c,int64_t tick){return (tick/c.ticksPerHour)%kColonyHours;}
inline int64_t colonyDay(const ColonyConfig& c,int64_t tick){return tick/(c.ticksPerHour*kColonyHours);}
inline int64_t colonyStock(const ColonyStockpile& s,int64_t resource){auto it=s.stock.find(resource);return it==s.stock.end()?0:it->second;}
inline int64_t colonyReserved(const ColonyStockpile& s,int64_t resource){
    int64_t n=0;for(const auto& [t,r]:s.reserved.tickets){(void)t;if(auto it=r.amounts.find(resource);it!=r.amounts.end())n+=it->second;}return n;
}
inline int64_t colonyAvailable(const ColonyStockpile& s,int64_t resource){return colonyStock(s,resource)-colonyReserved(s,resource);}
inline int64_t colonyTotal(const ColonyStockpile& s){int64_t n=0;for(auto [id,v]:s.stock){(void)id;n+=v;}return n;}
inline int64_t colonyStockAll(const ColonyState& s,int64_t resource){int64_t n=0;for(const auto& [id,p]:s.stockpiles){(void)id;n+=colonyStock(p,resource);}return n;}


// ---- Setting up, before or between ticks.
// Hours [sleepFrom, sleepTo) are for sleep and [leisureFrom, leisureTo) for leisure (past midnight too, 24 = 0, -1 = none), others for work.
std::array<ColonyBlock,kColonyHours> colonySchedule(int sleepFrom,int sleepTo,int leisureFrom,int leisureTo);
bool colonyAddColonist(const ColonyDefs& d,ColonyState& s,int64_t id,const std::array<ColonyBlock,kColonyHours>& schedule);
bool colonyAddStockpile(ColonyState& s,int64_t id,int64_t capacity,systems::Quantities stock={});
bool colonyAddWorkstation(ColonyState& s,int64_t id,int64_t type,int64_t stockpile,bool needsPower);
void colonyRemoveColonist(ColonyState& s,int64_t id); // gives back its job and what was reserved for it

// One tick: commands, facts of the owner, needs and moods, what everybody does, new jobs, who takes which, work. Each tick is later than the
// last. Nothing changes and nothing comes back if the definitions, the state or the input are wrong, or if the state names what is not there.
std::optional<ColonyReport> stepColony(const ColonyDefs& d,ColonyState& state,int64_t tick,const ColonyInput& in);

// JSON: nemilib/mechanics/ColonyData.h says how it looks. JsonError says what is wrong and where.
ColonyDefs readColonyDefinitions(const Json& j,const ColonyConfig& config={});

// ---------------------------------------------------------------- power, water, gas
inline constexpr int64_t kPowerAmountLimit=1000000000000;
inline constexpr std::size_t kPowerMaxNodes=65536,kPowerMaxLinks=262144;
enum class PowerNodeKind:uint8_t {Producer,Consumer,Storage,Conduit};
struct PowerNode {
    int64_t id=0,medium=1;PowerNodeKind kind=PowerNodeKind::Conduit;
    int64_t output=0;                 // producer: nominal units per tick (scaled by PowerInput::outputMilli)
    int64_t demand=0,priority=0;      // consumer: units per tick, higher priority is shed later
    int64_t capacity=0,rate=0,charge=0; // storage: capacity, max charge/discharge per tick, current charge
    bool enabled=true,powered=false;  // powered: consumer served last tick (state, saved)
    int64_t reconnectAt=0;            // consumer: shed consumers stay off until this tick (hysteresis)
    bool operator==(const PowerNode&)const=default;
};
struct PowerGridState {std::map<int64_t,PowerNode> nodes;std::vector<std::pair<int64_t,int64_t>> links;int64_t restoreDelayTicks=0,lastTick=0;bool initialized=false;}; // links sorted, first < second; restoreDelayTicks: hysteresis after shedding
struct PowerInput {std::map<int64_t,int64_t> outputMilli;std::map<int64_t,bool> enabled;}; // producer factor 0..100000 (default 1000); node switches
struct PowerComponent {int64_t id=0,medium=0,supply=0,demand=0,served=0,shed=0,charged=0,discharged=0,stored=0,capacity=0;}; // id = lowest node id
enum class PowerEventKind:uint8_t {Shed,Restored,StorageEmpty,StorageFull};
struct PowerEvent {PowerEventKind kind=PowerEventKind::Shed;int64_t node=0,component=0,value=0;};
struct PowerReport {std::vector<PowerComponent> components;std::vector<int64_t> powered,unpowered;std::vector<PowerEvent> events;}; // consumer ids, ascending

bool valid(const PowerNode& n);
bool valid(const PowerGridState& s);
bool powerAddNode(PowerGridState& s,PowerNode n);
bool powerLink(PowerGridState& s,int64_t a,int64_t b); // only the same medium
bool powerUnlink(PowerGridState& s,int64_t a,int64_t b);
bool powerRemoveNode(PowerGridState& s,int64_t id); // and its links
// The parts that links join, by their lowest ids; ids rise in each.
std::vector<std::vector<int64_t>> powerComponents(const PowerGridState& s);
// One tick: every part balances on its own. Consumers go dark by priority, then by id, but smaller ones that still fit stay on; one that went
// dark stays so for restoreDelayTicks.
std::optional<PowerReport> stepPower(PowerGridState& state,int64_t tick,const PowerInput& in);
PowerGridState readPowerGrid(const Json& j);

} // namespace nemi::lib::mechanics

// ---------------------------------------------------------------- the bot
namespace nemi::lib::bots {
enum class ColonyPlanMetric:uint8_t {
    StockPerColonist, // ref = resource, value = stock across stockpiles * 1000 / colonists
    Stock,            // ref = resource
    PowerDeficit,     // facts.powerDeficit (demand not served, units per tick)
    ColdColonists,    // facts.cold
    NeedLow,          // ref = need: colonists at or below the need's lowAt
    Structures,       // ref = workstation type: count
    OpenJobs,         // ref = ColonyJobKind value: open jobs of that kind
    Alerts,           // active alerts
    Colonists,
    Custom            // ref = facts.custom key
};
struct ColonyPlanCondition {ColonyPlanMetric metric=ColonyPlanMetric::Stock;int64_t ref=0;bool below=true;int64_t threshold=0;}; // below: value < threshold, else value >= threshold
enum class ColonyPlanAction:uint8_t {Build,Bill,Gather,Priority};
struct ColonyPlanRule {
    int64_t id=0,priority=0;std::vector<ColonyPlanCondition> when; // all conditions must hold
    ColonyPlanAction action=ColonyPlanAction::Build;
    int64_t ref=0;          // blueprint / recipe / gather def / work type
    int64_t value=0;        // Bill: stock target (0 = repeat); Priority: work priority 0..4
    int64_t stockpile=0;    // Build / Gather stockpile
    int64_t maxOpen=1;      // Build / Gather: open jobs of this ref the rule keeps at most
    int64_t cooldownTicks=0;
};
struct ColonyPlannerConfig {int64_t intervalTicks=60,maxCommands=4;std::vector<ColonyPlanRule> rules;};
struct ColonyGatherOption {int64_t gather=0,node=0,available=0;};
// Owner-supplied facts the colony state does not contain (power, survival bodies, renewal nodes).
struct ColonyPlannerFacts {int64_t powerDeficit=0,cold=0;std::vector<ColonyGatherOption> gatherNodes;std::map<int64_t,int64_t> custom;};
struct ColonyPlannerState {int64_t lastPlan=0,nextSeq=1,lastTick=0;std::map<int64_t,int64_t> readyAt;bool planned=false,initialized=false;};
struct ColonyPlanReport {std::vector<mechanics::ColonyCommand> commands;std::vector<int64_t> fired;}; // fired: rule ids

std::string colonyPlannerError(const ColonyPlannerConfig& c,const mechanics::ColonyDefs& d); // the first fault, or empty
bool valid(const ColonyPlannerState& s);
int64_t colonyPlanMetric(const mechanics::ColonyDefs& d,const mechanics::ColonyState& s,const ColonyPlannerFacts& f,const ColonyPlanCondition& c);
// At most maxCommands commands once in intervalTicks; each tick is later than the last.
std::optional<ColonyPlanReport> planColony(const ColonyPlannerConfig& c,const mechanics::ColonyDefs& d,const mechanics::ColonyState& colony,
                                           const ColonyPlannerFacts& facts,ColonyPlannerState& state,int64_t tick);
ColonyPlannerConfig readColonyPlanner(const Json& j,const mechanics::ColonyDefs& defs); // JSON: nemilib/bots/ColonyPlannerData.h
} // namespace nemi::lib::bots
