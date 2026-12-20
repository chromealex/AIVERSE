#include "engine/game/GameCore.h"
#include "engine/game/TransmuteMap.h"
#include "engine/mechanics/EcsTransmuteHost.h"
#include "tests/AlwaysCheck.h"
#include "examples/native/transmute/TransmuteIntent.h"
#include <aiverselib/BehaviorData.h>
#include <iostream>

using namespace aiverse;
namespace tx = lib::mechanics::transmute;
namespace g = game;

int main(int argc, char** argv) {
    AIVERSE_TEST_CHECK(argc == 3);
    const std::string root = argv[1];
    const auto rules = Json::parseFile(root + "/rules.json");
    auto map = Json::parseFile(root + "/maps/valley.json");
    const auto make = [&] {
        auto sim = std::make_unique<Simulation>(SimConfig{29,20,0,true}, std::make_unique<g::GameCore>());
        sim->setup(rules, map);
        return sim;
    };
    auto legacy = make();
    for (const auto& schema : legacy->persistentSchemas())
        AIVERSE_TEST_CHECK(!schema.id.starts_with("transmute."));
    const auto place = [&](size_t index, const char* json) {
        map.member("entities").at(index).member("components").set("TransmuteBody", Json::parse(json));
    };
    place(2, R"({"massKg":9,"send":true,"credits":4,"cost":2,"maxDurationTicks":2,"restitution":1,"allowCopy":true})");
    place(3, R"({"massKg":1,"receive":true,"allowCopy":true})");
    place(1, R"({"massKg":2,"receive":true})");
    auto sim = make();
    auto& w = sim->world();
    w.enableCowSnapshots(true);
    sim->setAccessAudit(true);
    sim->setAccessDiscovery(true);
    const auto step = [&] {
        sim->step();
        AIVERSE_TEST_CHECK(sim->accessViolations().empty());
        auto check = [&](const SystemAccess& access) {
            const auto& actual = sim->discoveredAccess().at(access.name);
            AIVERSE_TEST_CHECK(actual.declared && actual.runs);
            for (auto id : actual.reads) AIVERSE_TEST_CHECK(access.mayRead(id));
            for (auto id : actual.writes) AIVERSE_TEST_CHECK(access.mayWrite(id));
            for (auto id : actual.resourceReads)
                AIVERSE_TEST_CHECK(access.mayWriteResource(id) || SystemAccess::contains(access.resourceReads, id));
            for (auto id : actual.resourceWrites) AIVERSE_TEST_CHECK(access.mayWriteResource(id));
        };
        check(*sim->commandAccess());
        bool registered = false;
        for (size_t i = 0; i < sim->systemCount(); ++i)
            if (sim->systemAccess(i).name == "transmute.return") {
                check(sim->systemAccess(i));
                registered = true;
            }
        AIVERSE_TEST_CHECK(registered);
    };
    const auto ids = g::mapPlaced(w);
    const auto a = ids.at(2), b = ids.at(3);
    const auto mass = [&](Entity e) { return w.tryGetConst<tx::BodyProperties>(e)->massKg; };
    using enum tx::BodyField;
    using enum tx::BodyAction;
    const auto graph = lib::readAiPlanning(Json::parseFile(argv[2]));
    const auto& tree = graph.definitions.at(0);
    using transmute_example::propose;
    AIVERSE_TEST_CHECK(!propose(tree, false, 1, {a, b, 3_fx, 1}, 2));
    const auto proposal = propose(tree, true, 1, {a, b, 3_fx, 1}, 2);
    AIVERSE_TEST_CHECK(proposal);
    const auto move = *proposal;
    const auto credits = [&] { return w.tryGetConst<tx::ActionBudget>(a)->credits; };
    auto invalid = move;
    invalid.args[3] = 0;
    sim->submit(invalid);
    invalid.args[3] = 3;
    sim->submit(invalid);
    invalid = move;
    invalid.player = 2;
    sim->submit(invalid);
    invalid = move;
    invalid.target = ids.at(1);
    sim->submit(invalid);
    invalid = move;
    invalid.args[2] = INT64_MAX;
    sim->submit(invalid);
    step();
    AIVERSE_TEST_CHECK(mass(a) == 9_fx && mass(b) == 1_fx && mass(ids.at(1)) == 2_fx);
    AIVERSE_TEST_CHECK(credits() == 4);
    sim->submit(move);
    sim->submit(tx::bodyCommand(g::kCmdTransmute, 1, Restitution, Copy, {a, b, {}, 1}, 2));
    step();
    AIVERSE_TEST_CHECK(mass(a) == 6_fx && mass(b) == 4_fx);
    AIVERSE_TEST_CHECK(w.tryGetConst<tx::BodyProperties>(b)->restitution == 1_fx);
    AIVERSE_TEST_CHECK(credits() == 0);
    const auto bytes = sim->serialize();
    auto peer = make();
    std::string error;
    if (!peer->deserialize(bytes, &error)) throw std::runtime_error(error);
    AIVERSE_TEST_CHECK(sim->checksum() == peer->checksum());
    for (int i = 0; i < 3; ++i) {
        if (i == 2) { sim->submit(move); peer->submit(move); }
        step();
        peer->step();
        AIVERSE_TEST_CHECK(sim->checksum() == peer->checksum());
        AIVERSE_TEST_CHECK(mass(a) == (i == 0 ? 6_fx : 9_fx));
    }
    AIVERSE_TEST_CHECK(mass(b) == 1_fx && w.tryGetConst<tx::BodyProperties>(b)->restitution == Real{});
    auto unpaid = move;
    unpaid.args[2] = 2;
    sim->submit(unpaid);
    step();
    AIVERSE_TEST_CHECK(credits() == 0 && mass(a) == 9_fx && mass(b) == 1_fx);
    place(3, R"({"massKg":1,"minMassKg":2})");
    bool rejected = false;
    try { make(); } catch (const std::runtime_error& ex) {
        rejected = std::string(ex.what()).find("TransmuteBody") != std::string::npos;
    }
    AIVERSE_TEST_CHECK(rejected);
    std::cout << "PASS TRANSMUTE GameCore ownership, sequences, restore, expiry and legacy maps\n";
}
