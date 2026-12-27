// W1.9: real GameCore pre-tick destination admission with async collision.
#include "engine/actor/ActorModule.h"
#include "engine/game/GameCore.h"
#include "engine/pack/Sha256.h"
#include "tests/AlwaysCheck.h"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <thread>

using namespace nemi;
namespace wd=nemi::world;

namespace {
const std::map<std::string,std::string> kFiles{
    {"near.json",R"({"terrain":{"resolution":2,"heights":[0,0,0,0]}})"},
    {"far.json",R"({"terrain":{"resolution":2,"heights":[0,0,0,0]}})"}
};
std::string sha(const std::string& content) {
    auto h=pack::sha256(content.data(),content.size());
    return pack::toHex(h.data(),h.size());
}
Json worldManifest() {
    auto j=Json::parse(R"({"async":true,"version":1,"cellSize":16,
        "maxResidentBytes":4194304,"maxResidentChunks":2,
        "maxStagingBytes":4194304,"maxJobs":2,"retryUpdates":1,
        "assets":{},"chunks":[]})");
    for(const auto& [name,content]:kFiles)
        j.member("assets").set(name,Json::string(sha(content)));
    auto add=[&](const char* file,int cell) {
        auto chunk=Json::object();
        chunk.set("file",Json::string(file));
        chunk.set("cell",Json::parse("["+std::to_string(cell)+",0,0]"));
        chunk.set("reservedBytes",Json::number(int64_t(1048576)));
        j.member("chunks").push(std::move(chunk));
    };
    add("near.json",0);
    add("far.json",20); // x in [320,336), beyond regular player interest
    return j;
}
std::unique_ptr<Simulation> create(bool streamed=true) {
    Json rules=Json::parse(R"({"actor":{
        "tickRate":60,"maxPlayers":2,"mode":"deathmatch",
        "weapon":{"range":20}},"regionOwnership":{}})");
    Json map=Json::parse(R"({"players":[{"team":1},{"team":2}],
        "spawns":[[4,2,4],[8,2,4]],"colliders":[]})");
    if(streamed)map.set("world",worldManifest());
    auto sim=std::make_unique<Simulation>(
        SimConfig{73,60,0,true},std::make_unique<game::GameCore>());
    sim->setup(rules,map);
    return sim;
}
std::unique_ptr<Simulation> createTyped(bool streamed=true) {
    // Actual ActorHost vehicleTypes -> shared VehicleDrive controller and
    // two defined seat slots. No mocked GameModule or duplicate car physics.
    Json rules=Json::parse(R"({"actor":{
        "tickRate":60,"maxPlayers":2,"mode":"deathmatch",
        "mechanics":{"enabled":true},
        "vehicleTypes":{"vehicles":[
            {"id":1,"kind":"wheeled","seats":[
                {"id":1,"role":"driver","entryMilli":[-400,0,200]},
                {"id":2,"role":"passenger","entryMilli":[400,0,200]}
            ]}
        ]},"weapon":{"range":20}},"regionOwnership":{}})");
    Json map=Json::parse(R"({"players":[{"team":1},{"team":2}],
        "spawns":[[4,2,4],[8,2,4]],"colliders":[],
        "vehicles":[{"pos":[12,2,4],"type":1}]})");
    if(streamed)map.set("world",worldManifest());
    auto sim=std::make_unique<Simulation>(
        SimConfig{73,60,0,true},std::make_unique<game::GameCore>());
    sim->setup(rules,map);
    return sim;
}
struct TypedActors {
    Entity car=kNullEntity,driver=kNullEntity,passenger=kNullEntity;
};
TypedActors seatTyped(Simulation& sim) {
    auto& host=actor::host(sim);
    auto& ecs=sim.world();
    const auto cars=host.vehicleEntities(sim);
    NEMI_TEST_CHECK(cars.size()==1);
    const Entity car=cars.front();
    const Entity driver=host.characterEntity(sim,1);
    const Entity passenger=host.characterEntity(sim,2);
    auto* drive=ecs.tryGet<vehicles::VehicleDrive>(car);
    auto* value=ecs.tryGet<actor::Vehicle>(car);
    NEMI_TEST_CHECK(drive && value && value->id!=0);
    drive->seats.occupants={{1,1},{2,2}};
    vehicles::seatDriver(ecs,car,*drive,driver,1,0);
    value->driver=1;
    ecs.get<actor::CharacterBody>(driver).vehicle=value->id;
    ecs.get<actor::CharacterBody>(passenger).vehicle=value->id;
    // The passenger also has a real reverse link, not just a seat manifest.
    vehicles::VehicleOccupant reverse;
    reverse.vehicle=car;
    ecs.add<vehicles::VehicleOccupant>(passenger,reverse);
    return {car,driver,passenger};
}
wd::AssetReader reader(std::atomic<bool>& remote) {
    return [&remote](const std::string& path,std::string& out){
        auto it=kFiles.find(path);
        if(it==kFiles.end())return false;
        if(path=="far.json" && !remote.load())return false;
        out=it->second;
        return true;
    };
}
void progressOne(Simulation& sim) {
    const auto start=std::chrono::steady_clock::now();
    const auto before=sim.tick();
    while(sim.tick()==before) {
        sim.step();
        NEMI_TEST_CHECK(std::chrono::steady_clock::now()-start<
                           std::chrono::seconds(10));
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
void testFailedDestinationPreservesAuthoritativeState() {
    std::atomic<bool> remote{false};
    auto a=create(),b=create();
    actor::host(*a).setContentReader(reader(remote));
    actor::host(*b).setContentReader(reader(remote));
    const Entity ea=actor::host(*a).characterEntity(*a,1);
    const Entity eb=actor::host(*b).characterEntity(*b,1);
    const Vec3 destination{324_fx,2_fx,4_fx};
    std::string error;
    NEMI_TEST_CHECK(actor::host(*a).requestRegionMove(*a,ea,destination,&error));
    NEMI_TEST_CHECK(actor::host(*b).requestRegionMove(*b,eb,destination,&error));
    NEMI_TEST_CHECK(a->checksum()==b->checksum());
    // A redundant request is idempotent and retains the same saved payload.
    const auto before=a->checksum();
    NEMI_TEST_CHECK(actor::host(*a).requestRegionMove(*a,ea,destination,&error));
    NEMI_TEST_CHECK(a->checksum()==before);
    const uint64_t rngBefore=a->rng().state();
    const uint32_t tickBefore=a->tick();
    const auto posBefore=a->world().get<actor::CharacterBody>(ea).pos;
    actor::Input input;
    input.sequence=1;
    input.forward=1000;
    auto cmd=actor::command(1,input);
    cmd.tick=tickBefore;
    a->inject(cmd);b->inject(cmd);
    for(int attempts=0;attempts<8;++attempts) {
        a->step();
        NEMI_TEST_CHECK(a->tick()==tickBefore);
        NEMI_TEST_CHECK(a->rng().state()==rngBefore);
        NEMI_TEST_CHECK(a->checksum()==before);
        NEMI_TEST_CHECK(a->executedCommands().empty());
        NEMI_TEST_CHECK(a->world().get<actor::CharacterBody>(ea).pos.x==posBefore.x);
        NEMI_TEST_CHECK(a->world().resourceConst<wd::RegionMoveRequests>()
                            ->destinations.size()==1);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    // Remote chunk succeeds, and both peers process the *same* pending
    // command and staged destination on their next actual tick.
    remote=true;
    progressOne(*a);
    progressOne(*b);
    NEMI_TEST_CHECK(a->tick()==tickBefore+1);
    NEMI_TEST_CHECK(a->executedCommands().size()==1);
    NEMI_TEST_CHECK(a->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
    NEMI_TEST_CHECK(a->world().resourceConst<wd::RegionMoveRequests>()->applied==1);
    NEMI_TEST_CHECK(a->world().get<actor::CharacterBody>(ea).pos.x>320_fx);
    NEMI_TEST_CHECK(a->checksum()==b->checksum());
    const auto payload=a->serialize();
    auto restored=create();
    actor::host(*restored).setContentReader(reader(remote));
    NEMI_TEST_CHECK(restored->deserialize(payload,&error));
    NEMI_TEST_CHECK(restored->checksum()==a->checksum());
    for(int i=0;i<5;++i) {
        progressOne(*a);
        progressOne(*restored);
        NEMI_TEST_CHECK(a->checksum()==restored->checksum());
    }
}
// A request created *inside* the tick cannot use a readyToStep check from
// earlier in that tick. It waits for the next admission decision instead.
void testLateGameplayCommandWaitsForNextAdmission() {
    auto sim=create(false);
    auto& host=actor::host(*sim);
    const Entity actor=host.characterEntity(*sim,1);
    const Vec3 target{68_fx,2_fx,4_fx};
    int commands=0;
    sim->insertSystem(0,"test.stageLater",[&](Simulation& s){
        if(commands++==0) {
            std::string error;
            NEMI_TEST_CHECK(host.requestRegionMove(s,actor,target,&error));
        }
    });
    const auto original=sim->world().get<actor::CharacterBody>(actor).pos;
    sim->step();
    NEMI_TEST_CHECK(sim->tick()==1);
    NEMI_TEST_CHECK(sim->world().get<actor::CharacterBody>(actor).pos.x==original.x);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.size()==1);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()->applied==0);
    sim->step();
    NEMI_TEST_CHECK(sim->tick()==2);
    NEMI_TEST_CHECK(sim->world().get<actor::CharacterBody>(actor).pos.x>=64_fx);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()->applied==1);
}

void testOutOfBoundsRegionMoveRejected() {
    auto sim=create(false);
    auto& host=actor::host(*sim);
    const Entity entity=host.characterEntity(*sim,1);
    std::string error;
    const auto checksum=sim->checksum();
    const Vec3 original=sim->world().get<actor::CharacterBody>(entity).pos;
    // The private SpatialWorld::cells() helper must not be used by
    // movement admission. The world-limit check is the public contract.
    NEMI_TEST_CHECK(!host.requestRegionMove(
        *sim,entity,{100001_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(error=="destination exceeds world limits");
    NEMI_TEST_CHECK(sim->checksum()==checksum);
    NEMI_TEST_CHECK(sim->world().get<actor::CharacterBody>(entity).pos==original);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                       ->destinations.empty());
}

void testTrustedStableIdGateway() {
    auto sim=create(false);
    auto& host=actor::host(*sim);
    const Entity actor=host.characterEntity(*sim,1);
    const auto* identity=sim->world().tryGetConst<wd::RegionStableIdentity>(actor);
    NEMI_TEST_CHECK(identity && identity->id!=0);
    // Deliberately choose an identity unrelated to the current handle. This
    // models a restored actor binding without changing its gameplay components.
    auto* ledger=sim->world().resource<wd::RegionEntityLedger>();
    const auto previous=identity->id;
    const auto cell=ledger->find(previous)->owner;
    const auto id=ledger->nextIdentity()+1000;
    NEMI_TEST_CHECK(id!=actor.packed()+1);
    NEMI_TEST_CHECK(ledger->despawn(previous,cell)&&ledger->spawn(id,cell));
    sim->world().get<wd::RegionStableIdentity>(actor).id=id;
    host.invalidateRegionOwnershipCaches(*sim);
    host.synchronizeRegionOwnership(*sim);
    const auto original=sim->checksum();
    std::string error;
    NEMI_TEST_CHECK(!host.requestRegionMoveByStableId(
        *sim,0,{64_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(!host.requestRegionMoveByStableId(
        *sim,id+1000000,{64_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(!host.requestRegionMoveByStableId(
        *sim,previous,{64_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(sim->checksum()==original);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
    NEMI_TEST_CHECK(host.requestRegionMoveByStableId(
        *sim,id,{68_fx,2_fx,4_fx},&error));
    const auto* queued=sim->world().resourceConst<wd::RegionMoveRequests>();
    NEMI_TEST_CHECK(queued && queued->destinations.size()==1 && queued->destinations.contains(id));
    sim->step();
    NEMI_TEST_CHECK(sim->tick()==1);
    NEMI_TEST_CHECK(sim->world().get<actor::CharacterBody>(actor).pos.x>=64_fx);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
}

void testQueuedDestinationSurvivesSave() {
    auto original=create(false);
    auto& host=actor::host(*original);
    const Entity actor=host.characterEntity(*original,1);
    const Vec3 destination{100_fx,2_fx,4_fx};
    std::string error;
    NEMI_TEST_CHECK(host.requestRegionMove(
        *original,actor,destination,&error));
    const auto checksum=original->checksum();
    const auto bytes=original->serialize();
    NEMI_TEST_CHECK(!bytes.empty() && uint8_t(bytes[4])==(nemi::kDeterministicSimulation?10:15));
    auto recovered=create(false);
    NEMI_TEST_CHECK(recovered->deserialize(bytes,&error));
    NEMI_TEST_CHECK(recovered->checksum()==checksum);
    NEMI_TEST_CHECK(recovered->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.size()==1);
    original->step();
    recovered->step();
    NEMI_TEST_CHECK(original->checksum()==recovered->checksum());
    NEMI_TEST_CHECK(recovered->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
    NEMI_TEST_CHECK(recovered->world().get<actor::CharacterBody>(actor).pos.x>=96_fx);
}

void testTypedSeatSafety() {
    auto sim=createTyped(false);
    auto group=seatTyped(*sim);
    auto& ecs=sim->world();
    auto& host=actor::host(*sim);
    const auto hash=sim->checksum();
    const auto queueBefore=ecs.resourceConst<wd::RegionMoveRequests>()
                               ->destinations.size();
    std::string error;

    // Inconsistent occupied passenger is refused before any request is
    // stored or any controller/character position is changed.
    ecs.get<actor::CharacterBody>(group.passenger).vehicle=0;
    const auto broken=sim->checksum();
    NEMI_TEST_CHECK(!host.requestRegionMove(
        *sim,group.car,{64_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(sim->checksum()==broken);
    NEMI_TEST_CHECK(ecs.resourceConst<wd::RegionMoveRequests>()
                        ->destinations.size()==queueBefore);
    ecs.get<actor::CharacterBody>(group.passenger).vehicle=
        ecs.get<actor::Vehicle>(group.car).id;
    NEMI_TEST_CHECK(sim->checksum()==hash);

    // An extra reverse-only occupant must not be left behind.
    const Entity extra=ecs.create();
    vehicles::VehicleOccupant orphan;
    orphan.vehicle=group.car;
    ecs.add<vehicles::VehicleOccupant>(extra,orphan);
    NEMI_TEST_CHECK(!host.requestRegionMove(
        *sim,group.car,{64_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(ecs.resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
    ecs.destroy(extra);
    NEMI_TEST_CHECK(host.requestRegionMove(
        *sim,group.car,{64_fx,2_fx,4_fx},&error));
    NEMI_TEST_CHECK(ecs.resourceConst<wd::RegionMoveRequests>()
                        ->destinations.size()==1);
}

void testTypedVehicleAdmissionAndRestore() {
    std::atomic<bool> remote{false};
    auto a=createTyped(),b=createTyped();
    auto actorsA=seatTyped(*a),actorsB=seatTyped(*b);
    actor::host(*a).setContentReader(reader(remote));
    actor::host(*b).setContentReader(reader(remote));
    const Vec3 destination{324_fx,2_fx,4_fx};
    std::string error;
    NEMI_TEST_CHECK(actor::host(*a).requestRegionMove(
        *a,actorsA.car,destination,&error));
    NEMI_TEST_CHECK(actor::host(*b).requestRegionMove(
        *b,actorsB.car,destination,&error));
    NEMI_TEST_CHECK(!actor::host(*a).requestRegionMove(
        *a,actorsA.passenger,{325_fx,2_fx,4_fx},&error));
    const auto initialHash=a->checksum();
    const auto initialTick=a->tick();
    const auto initialRng=a->rng().state();
    const auto old=vehicles::driveOf(a->world(),actorsA.car)->controller.position;
    for(int i=0;i<6;++i) {
        a->step();
        NEMI_TEST_CHECK(a->tick()==initialTick);
        NEMI_TEST_CHECK(a->rng().state()==initialRng);
        NEMI_TEST_CHECK(a->checksum()==initialHash);
        NEMI_TEST_CHECK(vehicles::driveOf(a->world(),actorsA.car)
                            ->controller.position==old);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    remote=true;
    progressOne(*a);
    progressOne(*b);
    NEMI_TEST_CHECK(a->checksum()==b->checksum());
    auto& ecs=a->world();
    const auto* drive=vehicles::driveOf(ecs,actorsA.car);
    NEMI_TEST_CHECK(drive);
    NEMI_TEST_CHECK(drive->controller.position.x>320_fx);
    NEMI_TEST_CHECK(ecs.get<actor::Vehicle>(actorsA.car).pos.x>320_fx);
    NEMI_TEST_CHECK(drive->controller.velocity.lengthSq()<1_fx);
    NEMI_TEST_CHECK(drive->driver==actorsA.driver);
    NEMI_TEST_CHECK(drive->seats.occupants.size()==2);
    NEMI_TEST_CHECK(ecs.get<actor::CharacterBody>(actorsA.driver).pos.x>320_fx);
    NEMI_TEST_CHECK(ecs.get<actor::CharacterBody>(actorsA.passenger).pos.x>320_fx);
    const auto* reverse=ecs.tryGetConst<vehicles::VehicleOccupant>(actorsA.driver);
    NEMI_TEST_CHECK(reverse && reverse->vehicle==actorsA.car);
    NEMI_TEST_CHECK(reverse->position.x>320_fx);
    const auto* ledger=ecs.resourceConst<wd::RegionEntityLedger>();
    const wd::Cell region{10,0,0};
    for(Entity entity:{actorsA.car,actorsA.driver,actorsA.passenger}) {
        const auto* identity=ecs.tryGetConst<wd::RegionStableIdentity>(entity);
        NEMI_TEST_CHECK(identity && ledger->find(identity->id));
        NEMI_TEST_CHECK(ledger->find(identity->id)->owner==region);
    }

    // ActorHost's v10 disk serializer captures the real VehicleDrive
    // controller + seat state, and the W1 ledger/queue native ECS resources.
    const std::string saved=a->serialize();
    NEMI_TEST_CHECK(!saved.empty());
    auto loaded=createTyped();
    actor::host(*loaded).setContentReader(reader(remote));
    NEMI_TEST_CHECK(loaded->deserialize(saved,&error));
    NEMI_TEST_CHECK(loaded->checksum()==a->checksum());
    const auto* loadedDrive=vehicles::driveOf(loaded->world(),actorsA.car);
    NEMI_TEST_CHECK(loadedDrive &&
                       loadedDrive->controller.position==drive->controller.position);
    NEMI_TEST_CHECK(loadedDrive->seats.occupants.size()==2);
    const Vec3 originalControllerPosition=loadedDrive->controller.position;
    loaded->world().enableCowSnapshots();
    SimSnapshot snap;
    loaded->saveState(snap);
    const auto checksum=loaded->checksum();
    NEMI_TEST_CHECK(actor::host(*loaded).requestRegionMove(
        *loaded,actorsA.car,{6_fx,2_fx,4_fx},&error));
    progressOne(*loaded);
    NEMI_TEST_CHECK(loaded->checksum()!=checksum);
    loaded->loadState(snap);
    NEMI_TEST_CHECK(loaded->checksum()==checksum);
    NEMI_TEST_CHECK(vehicles::driveOf(loaded->world(),actorsA.car)
                        ->controller.position==originalControllerPosition);
}

// Even after a car has driven back near players, the original map spawn
// remains a possible round-reset destination and must be collision-resident.
void testImpossibleCollisionBudgetReportsError() {
    Json rules=Json::parse(R"({"actor":{"tickRate":60,
        "maxPlayers":2,"mode":"deathmatch",
        "weapon":{"range":20}},"regionOwnership":{}})");
    Json map=Json::parse(R"({"players":[{"team":1},{"team":2}],
        "spawns":[[4,2,4],[8,2,4]],"colliders":[]})");
    auto manifest=worldManifest();
    manifest.set("maxResidentChunks",Json::number(int64_t(1)));
    map.set("world",manifest);
    auto sim=std::make_unique<Simulation>(
        SimConfig{99,60,0,true},std::make_unique<game::GameCore>());
    sim->setup(rules,map);
    const Entity entity=actor::host(*sim).characterEntity(*sim,1);
    std::string error;
    NEMI_TEST_CHECK(actor::host(*sim).requestRegionMove(
        *sim,entity,{324_fx,2_fx,4_fx},&error));
    std::atomic<bool> remote{true};
    actor::host(*sim).setContentReader(reader(remote));
    const auto baseline=sim->checksum();
    sim->step();
    NEMI_TEST_CHECK(sim->tick()==0);
    NEMI_TEST_CHECK(sim->checksum()==baseline);
    NEMI_TEST_CHECK(actor::host(*sim).collisionAdmissionError()==
                       "collision pin set exceeds maxResidentChunks");
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.size()==1);
    // A budget failure is not a network/cache failure: changing the
    // destination to a nearby cell eliminates the second demanded chunk.
    NEMI_TEST_CHECK(actor::host(*sim).requestRegionMove(
        *sim,entity,{9_fx,2_fx,4_fx},&error));
    progressOne(*sim);
    NEMI_TEST_CHECK(actor::host(*sim).collisionAdmissionError().empty());
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()
                        ->destinations.empty());
}

void testOriginalVehicleResetDestinationPreloaded() {
    Json rules=Json::parse(R"({"actor":{"tickRate":60,"maxPlayers":2,
        "mode":"bomb","mechanics":{"enabled":true},
        "weapon":{"range":20}},"regionOwnership":{}})");
    Json map=Json::parse(R"({"players":[{"team":1},{"team":2}],
        "spawns":[[4,2,4],[8,2,4]],"colliders":[],
        "bombSites":[{"min":[1,0,1],"max":[3,3,3]}],
        "vehicles":[{"pos":[324,2,4],"speed":15}]})");
    map.set("world",worldManifest());
    auto sim=std::make_unique<Simulation>(
        SimConfig{91,60,0,true},std::make_unique<game::GameCore>());
    sim->setup(rules,map);
    auto cars=actor::host(*sim).vehicleEntities(*sim);
    NEMI_TEST_CHECK(cars.size()==1);
    // Live car near players. Its remote original spawn is NOT required
    // during ordinary gameplay when no round reset can happen this tick.
    sim->world().get<actor::Vehicle>(cars[0]).pos={12_fx,2_fx,4_fx};
    std::atomic<bool> remote{false};
    actor::host(*sim).setContentReader(reader(remote));
    progressOne(*sim);
    NEMI_TEST_CHECK(sim->tick()==1);
    NEMI_TEST_CHECK(actor::host(*sim).collisionAdmissionError().empty());
    // Mark a due round reset. Its original remote spawn is now mandatory.
    actor::host(*sim).state(*sim).match.end=sim->tick();
    const auto hash=sim->checksum();
    const auto rng=sim->rng().state();
    sim->step();
    NEMI_TEST_CHECK(sim->tick()==1 && sim->checksum()==hash);
    NEMI_TEST_CHECK(sim->rng().state()==rng);
    NEMI_TEST_CHECK(sim->world().get<actor::Vehicle>(cars[0]).pos.x==12_fx);
    remote=true;
    progressOne(*sim);
    NEMI_TEST_CHECK(sim->tick()==2);
    NEMI_TEST_CHECK(sim->world().get<actor::Vehicle>(cars[0]).pos.x==324_fx);
}

void testStaticAndOccupiedMove() {
    auto sim=create(false);
    auto& host=actor::host(*sim);
    auto& ecs=sim->world();
    // No driving block: create a plain arcade car for the stage fixture.
    // It remains the existing actor::Vehicle, not a second vehicle model.
    Entity car=ecs.create();
    ecs.add<actor::Vehicle>(car,actor::Vehicle{500,{12_fx,2_fx,4_fx},{},Real{},15_fx,1,500});
    host.synchronizeRegionOwnership(*sim);
    const Entity driver=host.characterEntity(*sim,1);
    const Entity passenger=host.characterEntity(*sim,2);
    ecs.get<actor::CharacterBody>(driver).vehicle=500;
    ecs.get<actor::CharacterBody>(passenger).vehicle=500;
    std::string error;
    NEMI_TEST_CHECK(host.requestRegionMove(
        *sim,car,{36_fx,2_fx,4_fx},&error));
    // A second request for an occupant of this car must be rejected.
    NEMI_TEST_CHECK(!host.requestRegionMove(
        *sim,driver,{40_fx,2_fx,4_fx},&error));
    const auto original=sim->tick();
    sim->step();
    NEMI_TEST_CHECK(sim->tick()==original+1);
    NEMI_TEST_CHECK(sim->world().resourceConst<wd::RegionMoveRequests>()->applied==1);
    NEMI_TEST_CHECK(ecs.get<actor::Vehicle>(car).pos.x==36_fx);
    const wd::Cell region{1,0,0};
    auto* ledger=ecs.resourceConst<wd::RegionEntityLedger>();
    for(Entity e:{car,driver,passenger}) {
        const auto* tag=ecs.tryGetConst<wd::RegionStableIdentity>(e);
        NEMI_TEST_CHECK(tag && ledger->find(tag->id));
        NEMI_TEST_CHECK(ledger->find(tag->id)->owner==region);
    }
}
}
int main() {
    testFailedDestinationPreservesAuthoritativeState();
    testLateGameplayCommandWaitsForNextAdmission();
    testQueuedDestinationSurvivesSave();
    testOutOfBoundsRegionMoveRejected();
    testTrustedStableIdGateway();
    testStaticAndOccupiedMove();
    testOriginalVehicleResetDestinationPreloaded();
    testImpossibleCollisionBudgetReportsError();
    testTypedSeatSafety();
    testTypedVehicleAdmissionAndRestore();
    std::cout<<"PASS staged region move admission, retry, save, and occupied group\n";
}
