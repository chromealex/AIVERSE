// Public Senses.h queries and the exact records of a guard search.
// Compile against the current numeric mode and nemi_fledge library.
#include "engine/mechanics/SensesPersistence.h"
#include <cstdio>
#include <cstdlib>

using namespace nemi;
using namespace nemi::lib::mechanics;

static uint64_t sum = 14695981039346656037ull;
static void word(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
static void record(const SensesState& s) {
    auto bytes=save(s);
    if(bytes.empty()) std::abort();
    for(unsigned char c : bytes) word(c);
}
static Vec3 pos(int x,int z) { return {Real::fromInt(x),{},Real::fromInt(z)}; }

int main() {
    SensesConfig c;
    SenseAgent guard;
    guard.id=1; guard.team=1; guard.eyeHeight=2_fx;
    SenseTarget t;
    t.id=10; t.team=2;
    for(int x=-5;x<=5;++x) for(int z=-3;z<=22;++z) {
        t.position=pos(x,z);
        t.position.y=2_fx;
        t.lightMilli=(x+5)*200;
        t.coverMilli=800;
        const auto sight=sampleSight(c.sight,guard,t);
        word(int(sight.zone)); word(std::bit_cast<uint64_t>(sight.distance));
        word(sight.baseMilli); word(sight.strength);
        word(noiseStrength({1,10,2,t.position,12_fx,950},eyeOf(guard)));
        word(int(awarenessOf(c.suspicion,sight.strength)));
    }
    SensesInput in;
    guard.eyeHeight={};
    in.observers={guard};
    in.candidates={{2,pos(1,0),0},{4,pos(-3,0),0},{5,pos(3,0),0},{9,pos(50,0),0}};
    c.search.maxPoints=3;
    c.search.giveUpTicks=20;
    for(auto& goal : planSearch(c.search,{},in.candidates)) word(goal.candidate);
    SensesState s;
    for(uint32_t tick=0;tick<=23;++tick) {
        if(tick<2) in.noises={{tick+1,0,0,{},10_fx,1000}};
        else in.noises.clear();
        if(tick==4) in.observers[0].position=pos(1,0);
        auto r=stepSensesOpen(c,{},s,tick,in);
        if(!r) std::abort();
        for(const auto& e:r->events) {
            word(int(e.kind)); word(e.observer); word(e.target); word(e.value); word(e.extra);
        }
        auto goal=searchGoal(s,1);
        word(goal ? goal->candidate : -1);
        record(s);
    }
    SenseDefinitions d;
    d.disguises[7]={7,{1},{5},{8},200,900};
    s.disguises[10]={7,3,false};
    for(int team:{1,2}) for(int zone:{4,5}) word(disguiseScale(d,s,10,team,zone));
    s.hiding[10]={2,3,{1}};
    s.hiding[20]={3,3,{1,10,30}};
    s.observers[10]={};
    auto& o=s.observers.at(1);
    o.targets[10]={};
    o.search.active=true; o.search.target=10; o.search.points={{}}; o.search.deadline=100;
    s.alerts={{24,22,10,1,20},{25,22,1,10,20},{26,22,20,1,10},{27,22,20,1,30}};
    s.markers={{1,10,2,{},4,900},{2,20,2,{},4,800}}; s.nextMarker=3;
    for(int tick:{3,4,300,604}) word(trailStrength(c.trail,s.markers[0],tick));
    record(s);
    removeSenseAgent(s,10);
    record(s);
    std::printf("%llu\n",static_cast<unsigned long long>(sum));
}
