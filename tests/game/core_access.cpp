// Exercise the declarations as consumed by the native ECS scheduler.
#include "engine/game/Internal.h"
#include "engine/game/Native.h"
#include "engine/sim/NativeState.h"
#include "tests/AlwaysCheck.h"
#include <set>
#include <stdexcept>
#include <string>

namespace {
using namespace nemi;
namespace g = game;
struct PrivateComponent {};

void declarations() {
    const std::set<std::string> names{
        "gameplayClock", "economy", "fields", "production", "construction", "settlers",
        "lanes", "garrison", "waves", "neutrals", "dungeon", "orders",
        "mech", "abilities", "effects", "originals", "fidelity", "targeting",
        "fieldops", "weapon.cadence", "movement", "transit", "weapons", "projectiles",
        "encounters", "commerce", "raid", "progression", "environmentDamage", "environment",
        "death", "capture", "creep", "gridfields", "vision", "environment3",
        "modes", "victory", "triggers", "scripts.flush", "scripts", "matchstats",
        "traffic", "commands", "outcome"
    };
    NEMI_TEST_CHECK(names.size() == 45);
    for (const auto& name : names) {
        auto access = g::coreSystemAccess(name);
        // Simulation::setCommandAccess supplies the name of the command phase.
        NEMI_TEST_CHECK(name == "commands" ? access.name.empty() : access.name == name);
        NEMI_TEST_CHECK(access.orderedSideEffects && access.stageName.empty());
        NEMI_TEST_CHECK(!access.writes.empty() || !access.resourceWrites.empty());
        const auto expected = access;
        access.write<PrivateComponent>().writeResource<PrivateComponent>().hasOrderedEffects(false);
        NEMI_TEST_CHECK(g::coreSystemAccess(name).sameDependencies(expected));
    }
    bool rejected = false;
    try {
        (void)g::coreSystemAccess("scripts.unknown");
    } catch (const std::logic_error& e) {
        rejected = std::string(e.what()) == "GameCore system without an access declaration: scripts.unknown";
    }
    NEMI_TEST_CHECK(rejected);
    NEMI_TEST_CHECK(g::coreSystemAccess("production").mayWriteResource(accessId<NeutralSide>()));
    NEMI_TEST_CHECK(g::coreSystemAccess("death").mayWrite(accessId<g::Production>()));
    NEMI_TEST_CHECK(g::coreSystemAccess("commands").mayWriteResource(accessId<NeutralSideOf<g::SidePossessed>>()));

    const auto traffic = g::coreSystemAccess("traffic");
    NEMI_TEST_CHECK(!traffic.structural && !traffic.mayRead(accessId<g::Production>()));
    NEMI_TEST_CHECK(!traffic.mayWriteResource(accessId<NeutralSide>()));
    NEMI_TEST_CHECK(!traffic.mayWriteResource(accessId<NeutralSideOf<g::SidePossessed>>()));
}

void nativeDependencies() {
    using g::NativeOps;
    SystemAccess expected;
    expected.writeResource<g::NativeStore>().hasOrderedEffects();
    NEMI_TEST_CHECK(expected.sameDependencies(g::nativeOpsAccess(NativeOps::None)));
    for (const auto* name : {"orders", "scripts", "triggers", "weapons", "projectiles", "death"})
        expected.include(g::coreSystemAccess(name));
    const auto world = g::nativeOpsAccess(NativeOps::World);
    NEMI_TEST_CHECK(world.sameDependencies(expected));
    NEMI_TEST_CHECK(world.structural && world.mayWrite(accessId<g::Production>()));
    for (const auto op : {NativeOps::Match, NativeOps::Economy, NativeOps::Units})
        expected.include(g::nativeOpsAccess(op));
    NEMI_TEST_CHECK(expected.sameDependencies(g::nativeOpsAccess(NativeOps::All)));
    const auto commands = g::coreSystemAccess("commands");
    auto combined = commands;
    combined.include(expected);
    NEMI_TEST_CHECK(commands.sameDependencies(combined));
}
} // namespace

int main() {
    declarations();
    nativeDependencies();
}
