#pragma once
#include "engine/mechanics/Namespace.h"
// survival-ecology: body model (core temperature from owner-supplied environment, clothing and shelter;
// wetness; hunger/thirst/stamina interplay; condition) and weather modifiers. Integer math only: temperatures
// in milli-degrees C (core in micro-degrees), meters 0..100000, rates per tick. The owner supplies environment,
// clothing, exertion and food actually eaten (inventory stays with its owner); outputs are statuses and events.
#include "engine/mechanics/fledge/Life.h"
#include <array>
#include <cstddef>
#include <span>
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr int64_t kSurvivalMeterMax=100000;
inline constexpr int64_t kSurvivalTempLimit=200000;          // |milli-degrees| accepted from the owner
inline constexpr std::size_t kSurvivalMaxBodies=65536;

// ---- Weather: owner weather state -> modifiers shared by bodies, power producers, renewal and animals.
struct SurvivalWeather {
    int64_t temperatureMilli=15000;   // air temperature
    int64_t windMilli=0;              // wind speed, milli-metres per second
    int64_t precipitationMilli=0;     // rain/snow intensity 0..1000
    int64_t sunMilli=500;             // daylight/cloud cover 0..1000
};
struct SurvivalWeatherConfig {
    int64_t windChillMilli=600;       // felt milli-degrees per m/s of wind on exposed bodies
    int64_t wetPerTick=200;           // wetness gained per tick at full precipitation (exposed, no waterproofing)
    int64_t ratedWindMilli=12000;     // wind turbines reach nominal output here
    int64_t growMinMilli=2000,growBestMilli=20000,growMaxMilli=35000; // plant growth temperature band
    int64_t rainGrowthMilli=300;      // extra growth at full precipitation
    int64_t stormWindMilli=15000;     // animals shelter / activity drops above this
};
struct SurvivalWeatherEffects {
    int64_t ambientMilli=0,windChillMilli=0,wetPerTick=0;
    int64_t solarMilli=0,windPowerMilli=0; // PowerInput::outputMilli factors for solar / wind producers (0..1000)
    int64_t growthMilli=0;                 // renewal/ecology growth factor (0..1300)
    int64_t activityMilli=1000;            // animal activity factor (0..1000)
};
inline bool valid(const SurvivalWeather& w){return w.temperatureMilli>= -kSurvivalTempLimit&&w.temperatureMilli<=kSurvivalTempLimit&&w.windMilli>=0&&w.windMilli<=200000&&w.precipitationMilli>=0&&w.precipitationMilli<=1000&&w.sunMilli>=0&&w.sunMilli<=1000;}
// Fledge reads the configurations in place.
static_assert(sizeof(SurvivalWeatherConfig)==8*sizeof(int64_t)&&offsetof(SurvivalWeatherConfig,stormWindMilli)==7*sizeof(int64_t));
inline std::span<const int64_t> survivalWords(const SurvivalWeatherConfig& c){return {&c.windChillMilli,8};}
inline bool valid(const SurvivalWeatherConfig& c){return fledge::soundLifeWeather(survivalWords(c));}
inline SurvivalWeatherEffects survivalWeatherEffects(const SurvivalWeatherConfig& c,const SurvivalWeather& w){
    const auto e=fledge::lifeWeather(survivalWords(c),w.temperatureMilli,w.windMilli,w.precipitationMilli,w.sunMilli);
    return {e.ambient,e.chill,e.wet,e.sun,e.wind,e.growth,e.activity};
}

// ---- Body model.
struct SurvivalConfig {
    int64_t coreNormalMilli=37000,comfortLowMilli=16000,comfortHighMilli=27000;
    int64_t coolingMicro=40,heatingMicro=30;   // core micro-degrees per tick per milli-degree outside the comfort band
    int64_t recoveryMicro=2000;                // core drift back to normal per tick inside the band (fed and watered)
    int64_t coldMilli=35500,severeColdMilli=33000,hotMilli=38500,severeHotMilli=40000;
    int64_t exertionHeatMicro=500;             // core gain per tick at full exertion
    int64_t hungerPerTick=8,thirstPerTick=12;  // base decay of the meters
    int64_t exertionHungerMilli=1000,shiverHungerMilli=1000,sweatThirstMilli=100; // extra decay: full exertion, shivering, per degree above comfort
    int64_t staminaDrain=600,staminaRegen=300; // per tick at full exertion / idle (resting doubles regen)
    int64_t lowAt=25000;                       // hungry/thirsty/exhausted threshold
    int64_t wetChillMilli=8000,dryPerTick=40,dryPerDegreeMicro=4000; // full wetness felt cooling; drying base and per degree above comfortLow
    int64_t starveDamage=20,thirstDamage=30,coldDamage=30,heatDamage=30,conditionRegen=10;
    SurvivalWeatherConfig weather;
};
static_assert(sizeof(SurvivalConfig)==35*sizeof(int64_t)&&offsetof(SurvivalConfig,weather)==27*sizeof(int64_t)&&offsetof(SurvivalConfig,lowAt)==18*sizeof(int64_t));
inline std::span<const int64_t> survivalWords(const SurvivalConfig& c){return {&c.coreNormalMilli,35};}
inline std::string survivalConfigError(const SurvivalConfig& c){return fledge::lifeFault(survivalWords(c));}
inline bool valid(const SurvivalConfig& c){return survivalConfigError(c).empty();}
enum SurvivalStatus:uint32_t {
    kSurvivalCold=1,kSurvivalFreezing=2,kSurvivalHot=4,kSurvivalOverheating=8,kSurvivalHungry=16,kSurvivalStarving=32,
    kSurvivalThirsty=64,kSurvivalDehydrated=128,kSurvivalExhausted=256,kSurvivalWet=512,kSurvivalSoaked=1024
};
inline constexpr uint32_t kSurvivalStatusMask=2047;
struct SurvivalBody {
    int64_t id=0,coreMicro=37000000,wetness=0,hunger=kSurvivalMeterMax,thirst=kSurvivalMeterMax,stamina=kSurvivalMeterMax,condition=kSurvivalMeterMax;
    uint32_t status=0;bool dead=false;
    bool operator==(const SurvivalBody&)const=default;
};
struct SurvivalState {std::map<int64_t,SurvivalBody> bodies;int64_t lastTick=0;bool initialized=false;}; // record kind 106
struct SurvivalClothing {int64_t insulationMilli=0,windproofMilli=0,waterproofMilli=0;}; // 0..1000 each
struct SurvivalBodyInput {
    bool sheltered=false;int64_t shelterMilli=15000,shelterInsulationMilli=800; // inside: felt moves toward shelterMilli, no wind/rain
    int64_t heatMilli=0;bool submerged=false;      // nearby fire/heater adds felt degrees; water sets wetness to max
    SurvivalClothing clothing;
    int64_t exertionMilli=0;bool resting=false;    // 0..1000 activity level; sleeping/sitting
    int64_t eatHunger=0,eatThirst=0;               // gained this tick from food/drink the owner consumed
};
struct SurvivalInput {SurvivalWeather weather;std::map<int64_t,SurvivalBodyInput> bodies;}; // bodies without an entry: outdoors, no clothing, idle
enum class SurvivalEventKind:uint8_t {StatusOn,StatusOff,Died};   // value = status bit
struct SurvivalEvent {SurvivalEventKind kind=SurvivalEventKind::StatusOn;int64_t body=0;uint32_t value=0;};
struct SurvivalReport {std::map<int64_t,int64_t> feltMilli;std::vector<SurvivalEvent> events;SurvivalWeatherEffects weather;};

namespace detail_survival {
inline void put(fledge::LifeRow& to,const SurvivalBody& b){to.insert(to.end(),{b.id,b.coreMicro,b.wetness,b.hunger,b.thirst,b.stamina,b.condition,int64_t(b.status),int64_t(b.dead)});}
inline void put(fledge::LifeRow& to,const SurvivalBodyInput& in){
    to.insert(to.end(),{int64_t(in.sheltered),in.shelterMilli,in.shelterInsulationMilli,in.heatMilli,int64_t(in.submerged),in.clothing.insulationMilli,in.clothing.windproofMilli,in.clothing.waterproofMilli,
        in.exertionMilli,int64_t(in.resting),in.eatHunger,in.eatThirst});
}
inline bool rows(fledge::LifeRow& to,const SurvivalState& s){
    if(s.bodies.size()>kSurvivalMaxBodies||s.lastTick<0)return false;
    to.reserve(9*s.bodies.size());
    for(const auto& [id,b]:s.bodies){if(id!=b.id)return false;put(to,b);}
    return true;
}
}
inline bool valid(const SurvivalState& s){fledge::LifeRoom room;auto& rows=room.row();return detail_survival::rows(rows,s)&&fledge::soundLife(rows);}
inline bool survivalAddBody(const SurvivalConfig& c,SurvivalState& s,int64_t id){
    if(id<=0||s.bodies.contains(id)||s.bodies.size()>=kSurvivalMaxBodies)return false;
    SurvivalBody b;b.id=id;b.coreMicro=c.coreNormalMilli*1000;s.bodies.emplace(id,b);return true;
}
// Felt temperature for one body: weather, wind and wetness on exposed skin, shelter, heat sources.
inline int64_t survivalFelt(const SurvivalConfig& c,const SurvivalWeatherEffects& w,const SurvivalBody& b,const SurvivalBodyInput& in){
    const std::array<int64_t,12> care{in.sheltered,in.shelterMilli,in.shelterInsulationMilli,in.heatMilli,in.submerged,in.clothing.insulationMilli,in.clothing.windproofMilli};
    return fledge::lifeFelt(c.wetChillMilli,w.ambientMilli,w.windChillMilli,b.wetness,care);
}
// Colony/mood bridge: discomfort as a negative mood value (cold/hot/wet/hungry/thirsty/exhausted), 0 when fine.
inline int64_t survivalMood(const SurvivalBody& b){return fledge::lifeMood(b.status);}
// The rules are in engine/fledge/life_body.fdg.
inline std::optional<SurvivalReport> stepSurvival(const SurvivalConfig& c,SurvivalState& state,int64_t tick,const SurvivalInput& in){
    std::optional<SurvivalReport> out;
    if(tick<0||(state.initialized&&tick<=state.lastTick))return out;
    fledge::LifeRoom room;auto &bodies=room.row(),&cares=room.row(),&felts=room.row(),&events=room.row();
    if(!detail_survival::rows(bodies,state))return out;
    static constexpr std::array<int64_t,12> kOutdoors{0,15000,800};
    cares.reserve(12*state.bodies.size());felts.resize(state.bodies.size()+7);
    auto next=in.bodies.begin();
    for(const auto& [id,b]:state.bodies){(void)b;
        if(next!=in.bodies.end()&&next->first==id){detail_survival::put(cares,next->second);++next;}
        else cares.insert(cares.end(),kOutdoors.begin(),kOutdoors.end());
    }
    if(next!=in.bodies.end())return out; // care for a body that is not there
    const std::array<int64_t,4> weather{in.weather.temperatureMilli,in.weather.windMilli,in.weather.precipitationMilli,in.weather.sunMilli};
    if(!fledge::stepLife(survivalWords(c),bodies,cares,weather,felts,events))return out;
    auto& r=out.emplace();const int64_t* w=felts.data()+state.bodies.size();r.weather={w[0],w[1],w[2],w[3],w[4],w[5],w[6]};
    const int64_t* at=bodies.data();const int64_t* felt=felts.data();
    for(auto& [id,b]:state.bodies){
        if(!b.dead){
            r.feltMilli.emplace_hint(r.feltMilli.end(),id,*felt);
            b.coreMicro=at[1];b.wetness=at[2];b.hunger=at[3];b.thirst=at[4];b.stamina=at[5];b.condition=at[6];b.status=uint32_t(at[7]);b.dead=at[8]!=0;
        }
        at+=9;++felt;
    }
    r.events.reserve(events.size()/3);
    for(std::size_t i=0;i<events.size();i+=3)r.events.push_back({SurvivalEventKind(events[i]),events[i+1],uint32_t(events[i+2])});
    state.lastTick=tick;state.initialized=true;return out;
}
}
