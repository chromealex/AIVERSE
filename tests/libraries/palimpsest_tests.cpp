#include <aiverselib/mechanics/portals-rewind/Palimpsest.h>
#include "tests/AlwaysCheck.h"
#include <iostream>

using namespace aiverse;
using namespace aiverse::lib::mechanics;

int main() {
    World world;
    const auto bridge = world.create(), neighbour = world.create();
    world.add<StructureState>(bridge);
    world.add<StructureState>(neighbour);
    auto& structure = world.get<StructureState>(bridge);
    auto& other = world.get<StructureState>(neighbour);
    auto& history = world.add<PalimpsestHistory>(bridge, PalimpsestHistory{bridge, 7, 4});
    AIVERSE_TEST_CHECK(!history.record(world, bridge, 0));
    StructurePiece deck;
    deck.id = 7;
    deck.box.max = {1_fx, 1_fx, 1_fx};
    deck.anchored = true;
    deck.armor = 2;
    AIVERSE_TEST_CHECK(addPiece(structure, deck) && addPiece(other, deck));
    const auto unchanged = save(other);
    AIVERSE_TEST_CHECK(!unchanged.empty());
    AIVERSE_TEST_CHECK(!history.record(world, neighbour, 8));
    AIVERSE_TEST_CHECK(history.record(world, bridge, 8));
    const auto before = save(history);
    AIVERSE_TEST_CHECK(!before.empty());
    structure.pieces.at(7).health = -1;
    AIVERSE_TEST_CHECK(!history.record(world, bridge, 9));
    structure.pieces.at(7).health = 15;
    AIVERSE_TEST_CHECK(!history.record(world, bridge, 8));
    AIVERSE_TEST_CHECK(!history.record(world, bridge, 7));
    AIVERSE_TEST_CHECK(save(history) == before);
    AIVERSE_TEST_CHECK(history.record(world, bridge, 10));
    structure.pieces.erase(7);
    structure.lastTick = 11;
    AIVERSE_TEST_CHECK(history.record(world, bridge, 11));
    const auto collapsed = save(structure);
    AIVERSE_TEST_CHECK(!history.at(world, bridge, 7, 9));
    AIVERSE_TEST_CHECK(!history.at(world, neighbour, 7, 8));
    AIVERSE_TEST_CHECK(!history.at(world, bridge, 8, 8));
    AIVERSE_TEST_CHECK(!history.at(world, bridge, 7, 12));
    const PalimpsestSample expected{true, 100, 2, true}, damaged{true, 15, 2, true};
    AIVERSE_TEST_CHECK(history.at(world, bridge, 7, 8) == expected);
    AIVERSE_TEST_CHECK(history.at(world, bridge, 7, 11) == PalimpsestSample{});
    AIVERSE_TEST_CHECK(history.at(world, bridge, 7, 10) == damaged);
    AIVERSE_TEST_CHECK(save(structure) == collapsed && save(other) == unchanged);

    PalimpsestHistory loaded;
    const auto bytes = save(history);
    AIVERSE_TEST_CHECK(load(bytes, loaded) && save(loaded) == bytes);
    AIVERSE_TEST_CHECK(loaded.at(world, bridge, 7, 8) == expected);
    AIVERSE_TEST_CHECK(policyHash(history) == policyHash(loaded));
    AIVERSE_TEST_CHECK(!load(bytes.substr(0, bytes.size() - 1), loaded));
    AIVERSE_TEST_CHECK(!load(bytes + "x", loaded) && save(loaded) == bytes);
    auto malformed = palimpsest::encode(expected);
    malformed.front() = 3;
    AIVERSE_TEST_CHECK(!palimpsest::decode(malformed));

    AIVERSE_TEST_CHECK(history.record(world, bridge, 12));
    AIVERSE_TEST_CHECK(!history.at(world, bridge, 7, 8));
    AIVERSE_TEST_CHECK(history.at(world, bridge, 7, 10) == damaged);
    AIVERSE_TEST_CHECK(history.record(world, bridge, UINT32_MAX - 1));
    AIVERSE_TEST_CHECK(history.record(world, bridge, UINT32_MAX));
    AIVERSE_TEST_CHECK(history.at(world, bridge, 7, UINT32_MAX - 1).has_value());
    AIVERSE_TEST_CHECK(!history.record(world, bridge, 0));
    AIVERSE_TEST_CHECK(valid(history));
    world.destroy(bridge);
    const auto next = world.create();
    AIVERSE_TEST_CHECK(next.index == bridge.index && next.gen != bridge.gen);
    world.add<StructureState>(next);
    AIVERSE_TEST_CHECK(addPiece(world.get<StructureState>(next), deck));
    AIVERSE_TEST_CHECK(!loaded.at(world, bridge, 7, 8) && !loaded.at(world, next, 7, 8));
    AIVERSE_TEST_CHECK(!loaded.record(world, next, 12));
    AIVERSE_TEST_CHECK(!world.has<PalimpsestHistory>(next));
    PalimpsestHistory invalid(next, 7, palimpsest::maxTicks + 1);
    AIVERSE_TEST_CHECK(!invalid.record(world, next, 0));
    std::cout << "PALIMPSEST exact structural history, generation, gaps, eviction, persistence passed\n";
}
