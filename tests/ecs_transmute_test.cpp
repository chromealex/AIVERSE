#include "engine/mechanics/EcsTransmute.h"
#include "tests/AlwaysCheck.h"
#include <limits>

using namespace aiverse;
namespace tx = aiverse::lib::mechanics::transmute;

namespace {
struct Prop {
    Real mass{};
    Real bounce{};
    bool operator==(const Prop&) const = default;
};
using Mass = tx::Rule<Prop, &Prop::mass, units::Unit::Kilogram>;
using Bounce = tx::Rule<Prop, &Prop::bounce, units::Unit::Ratio>;

void exercise(bool cow) {
    World world;
    world.enableCowSnapshots(cow);
    const Entity coin = world.create();
    const Entity weight = world.create();
    const Prop light{1_fx, 0_fx};
    const Prop heavy{9_fx, 1_fx};
    world.add<Prop>(coin, light);
    world.add<Prop>(weight, heavy);
    world.add<Mass>(coin, Mass{1_fx, 9_fx, true});
    world.add<Bounce>(weight, Bounce{0_fx, 1_fx, true});
    world.trackComponentChanges<Prop>();
    const auto checkOriginal = [&](const World& state) {
        AIVERSE_TEST_CHECK(*state.tryGetConst<Prop>(coin) == light);
        AIVERSE_TEST_CHECK(*state.tryGetConst<Prop>(weight) == heavy);
        AIVERSE_TEST_CHECK(state.peekComponentChanges<Prop>().entities.empty());
    };
    using enum tx::Result;
    const auto reject = [&](tx::Result expected) {
        AIVERSE_TEST_CHECK(tx::preview<Mass>(world, coin, weight) == expected);
        AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, coin, weight) == expected);
        checkOriginal(world);
    };
    reject(MissingRule);
    world.add<Mass>(weight, Mass{1_fx, 9_fx, false});
    reject(Disabled);
    world.get<Mass>(weight).enabled = true;
    AIVERSE_TEST_CHECK(tx::preview<Mass>(world, coin, weight) == Allowed);
    world.get<Mass>(weight).minimum = 2_fx;
    reject(OutOfRange); // The earlier preview cannot bypass the receiving limit.
    world.get<Mass>(weight).minimum = 10_fx;
    reject(InvalidRange);
    world.get<Mass>(weight).minimum = 1_fx;
    world.get<Mass>(coin).maximum = 8_fx;
    reject(OutOfRange);
    world.get<Mass>(coin).minimum = 2_fx;
    reject(InvalidValue);
#if AIVERSE_NUMERIC_FLOAT
    world.get<Mass>(coin).maximum = Real::fromDouble(std::numeric_limits<double>::infinity());
    reject(InvalidRange);
#endif
    world.get<Mass>(coin) = Mass{1_fx, 9_fx, true};
    AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, coin, coin) == SameEntity);
    AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, coin, world.create()) == MissingProperty);
    AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, coin, kNullEntity) == InvalidEntity);
    const World before = world;
    AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, coin, weight) == Allowed);
    AIVERSE_TEST_CHECK((*world.tryGetConst<Prop>(coin) == Prop{9_fx, 0_fx}));
    AIVERSE_TEST_CHECK((*world.tryGetConst<Prop>(weight) == Prop{1_fx, 1_fx}));
    const auto changed = world.drainComponentChanges<Prop>();
    AIVERSE_TEST_CHECK(changed.entities.size() == 2 && changed.entities.contains(coin.packed())
        && changed.entities.contains(weight.packed()));
    checkOriginal(before);
    AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, weight, coin) == Allowed);
    world.drainComponentChanges<Prop>();
    checkOriginal(world);
    world.destroy(weight);
    const Entity replacement = world.create();
    AIVERSE_TEST_CHECK(replacement.index == weight.index && replacement != weight);
    world.add<Prop>(replacement, heavy);
    world.add<Mass>(replacement, Mass{1_fx, 9_fx, true});
    world.drainComponentChanges<Prop>();
    AIVERSE_TEST_CHECK(tx::exchange<Mass>(world, coin, weight) == InvalidEntity);
    AIVERSE_TEST_CHECK(*world.tryGetConst<Prop>(replacement) == heavy);
    AIVERSE_TEST_CHECK(*world.tryGetConst<Prop>(coin) == light);
    AIVERSE_TEST_CHECK(world.peekComponentChanges<Prop>().entities.empty());
}
} // namespace

int main() {
    exercise(false);
    exercise(true);
}
