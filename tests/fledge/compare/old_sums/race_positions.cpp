// Complement tests/world/race_region_respawn_gate_test.cpp with tied places,
// duplicate gates, the vehicle reach boundary, archive bytes and map queries.
#include "engine/vehicles/VehicleRace.h"
#include "engine/core/Archive.h"
#include "engine/data/Json.h"
#include "tests/AlwaysCheck.h"
#include <cstdio>

using namespace nemi;
namespace lm = nemi::lib::mechanics;
namespace v = nemi::vehicles;
static uint64_t sum = 14695981039346656037ull;
static void word(uint64_t x) { sum = (sum ^ x) * 1099511628211ull; }
static void points(const std::vector<Vec3>& list) {
    word(list.size());
    for (auto p : list) { word(p.x.bits()); word(p.y.bits()); word(p.z.bits()); }
}
static Vec3 xyz(int x,int y,int z) { return {Real::fromInt(x),Real::fromInt(y),Real::fromInt(z)}; }

int main() {
    World w;
    const auto rules = Json::parse(R"({"race":{"laps":4,"countdownTicks":10}})");
    const auto map = Json::parse(R"({"players":[{},{"bot":true}],"race":{"checkpoints":[{"x":64,"z":0,"width":8},{"x":324,"z":0,"width":8}]}})");
    const auto a = v::VehicleRace::read(w,rules,map,1_fx,20,{});
    NEMI_TEST_CHECK(a && a->course.laps==4 && a->bots.size()==2 && a->bots[1]);
    v::VehicleRace r = *a;
    auto& c=r.course;
    c.checkpoints[0].respawn=xyz(60,1,0);
    c.checkpoints[1].respawn=xyz(320,1,0);
    std::vector<Entity> cars;
    std::vector<lm::RaceSessionRacer> drivers;
    for (int i=0;i<4;i++) {
        cars.push_back(w.create());
        drivers.push_back({i+1,false});
    }
    auto& s=*r.state(w);
    s.racers=cars;
    s.grid={ {xyz(60,1,0)}, {xyz(10,0,9)}, {xyz(10,0,4)}, {xyz(10,-1,9)} };
    auto course=c;
    course.grid=s.grid;
    s.session=lm::makeRaceSession(course,r.config,drivers,nullptr,0).value();
    word(r.racerOf(w,cars.back()));
    word(r.holds(w,cars[0]));
    points(r.possibleRespawnPositions(w));
    s.started=true;
    word(r.holds(w,cars[0]));
    word(r.crashHurts(w,cars[0]));
    word(r.racerOf(w,Entity{}));
    word(r.view(w,4294967297LL,2).racer);
    word(r.view(w,3,2).countdownTicks);
    points(r.possibleRespawnPositions(w));
    for (int i=0;i<4;i++) {
        auto& control=w.add<v::VehicleDrive>(cars[i]).controller;
        control.position=xyz(324,24+i,0);
        auto& race=r.state(w)->session.race;
        race.route.racers.at(i+1).nextGate=1;
        race.racers.at(i+1).seen=true;
        race.racers.at(i+1).last=control.position;
    }
    auto& state=*r.state(w);
    auto& race=state.session.race;
    auto& car=w.get<v::VehicleDrive>(cars[0]).controller;
    auto& history=race.racers.at(1);
    auto near=[&](){points(r.imminentRespawnPositions(w,20_fx));};
    near();
    car.position.y=25_fx;
    near();
    history.last=car.position;
    near();
    car.gear=17;
    near();
    car.gear=1;
    history.seen=false;
    near();
    history.seen=true;
    points(r.imminentRespawnPositions(w,-1_fx));
    points(r.imminentRespawnPositions(w,Real{}));
    race.route.racers.at(1).nextGate=0;
    race.route.racers.at(1).lap=1;
    near();
    Hasher h;
    r.hash(w,h);
    word(h.value());
    std::string bytes;
    Archive out(&bytes);
    r.io(out,state);
    word(bytes.size());
    for (unsigned char b:bytes) word(b);
    v::RaceState restored;
    Archive in(bytes);
    r.io(in,restored);
    NEMI_TEST_CHECK(in.ok() && in.remaining()==0);
    bytes[0]=0;
    Archive waiting(bytes);
    r.io(waiting,restored);
    NEMI_TEST_CHECK(waiting.ok() && !restored.started);
    bytes[0]=1;
    v::RaceState empty;
    std::string blank;
    Archive writer(&blank);
    r.io(writer,empty);
    Archive reader(blank);
    r.io(reader,empty);
    NEMI_TEST_CHECK(!reader.ok());
    // Started, winner, entity vector and slot vector precede the phase.
    bytes.at(1+4+4+8*state.racers.size()+4+32*state.grid.size())=3;
    Archive bad(bytes);
    r.io(bad,restored);
    NEMI_TEST_CHECK(!bad.ok());
    state.session.phase=lm::RacePhase::Finished;
    word(r.holds(w,cars[0]));
    word(r.crashHurts(w,cars[0]));
    NEMI_TEST_CHECK(!v::VehicleRace::read(w,rules,Json::parse("{}"),1_fx,20,{}) && !r.state(w));
    std::printf("%llu\n",(unsigned long long)sum);
}
