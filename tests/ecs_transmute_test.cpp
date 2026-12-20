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

void exerciseTransfer(bool cow) {
    using enum tx::Result;
    using Access = tx::TransferAccess<Mass>;
    World world;
    world.enableCowSnapshots(cow);
    const Entity source = world.create();
    const Entity target = world.create();
    world.add<Prop>(source, Prop{8_fx, 1_fx});
    world.add<Prop>(target, Prop{2_fx, 0_fx});
    world.add<Mass>(source, Mass{1_fx, 9_fx, true});
    world.add<Mass>(target, Mass{1_fx, 9_fx, true});
    world.add<Access>(source, Access{true, false});
    world.trackComponentChanges<Prop>();
    world.trackComponentChanges<Access>();
    const auto reject = [&](tx::Transfer command, tx::Result expected) {
        const auto beforeSource = *world.tryGetConst<Prop>(source);
        const auto beforeTarget = *world.tryGetConst<Prop>(target);
        const auto beforeSeq = world.tryGetConst<Access>(source)->lastSent;
        world.drainComponentChanges<Prop>();
        world.drainComponentChanges<Access>();
        AIVERSE_TEST_CHECK(tx::previewTransfer<Mass>(world, command) == expected);
        AIVERSE_TEST_CHECK(tx::transfer<Mass>(world, command) == expected);
        AIVERSE_TEST_CHECK(*world.tryGetConst<Prop>(source) == beforeSource);
        AIVERSE_TEST_CHECK(*world.tryGetConst<Prop>(target) == beforeTarget);
        AIVERSE_TEST_CHECK(world.tryGetConst<Access>(source)->lastSent == beforeSeq);
        AIVERSE_TEST_CHECK(world.peekComponentChanges<Prop>().entities.empty());
        AIVERSE_TEST_CHECK(world.peekComponentChanges<Access>().entities.empty());
    };
    const tx::Transfer first{source, target, Real::fromRatio(3, 2), 7};
    reject(first, TransferDenied);
    world.add<Access>(target, Access{false, true});
    reject({target, source, 1_fx, 1}, TransferDenied);
    reject({source, source, 1_fx, 1}, SameEntity);
    reject({source, target, 1_fx, 0}, StaleSequence);
    reject({source, target, 0_fx, 1}, InvalidAmount);
    reject({source, target, -1_fx, 1}, InvalidAmount);
    reject({source, target, 8_fx, 1}, InsufficientQuantity);
    AIVERSE_TEST_CHECK(tx::previewTransfer<Mass>(world, first) == Allowed);
    world.get<Mass>(target).maximum = 3_fx;
    reject(first, InsufficientCapacity);
    world.get<Mass>(target).maximum = 9_fx;
    const World before = world;
    AIVERSE_TEST_CHECK(tx::transfer<Mass>(world, first) == Allowed);
    AIVERSE_TEST_CHECK(world.tryGetConst<Prop>(source)->mass == Real::fromRatio(13, 2));
    AIVERSE_TEST_CHECK(world.tryGetConst<Prop>(target)->mass == Real::fromRatio(7, 2));
    AIVERSE_TEST_CHECK(world.tryGetConst<Access>(source)->lastSent == 7);
    AIVERSE_TEST_CHECK(world.tryGetConst<Access>(target)->lastSent == 0);
    AIVERSE_TEST_CHECK(world.peekComponentChanges<Prop>().entities.size() == 2);
    AIVERSE_TEST_CHECK(world.peekComponentChanges<Access>().entities.size() == 1);
    reject(first, StaleSequence);
    reject({source, target, 1_fx, 6}, StaleSequence);
    world = before;
    AIVERSE_TEST_CHECK(tx::transfer<Mass>(world, first) == Allowed);
    AIVERSE_TEST_CHECK(tx::transfer<Mass>(world, {source, target, Real::fromRatio(11, 2), 8}) == Allowed);
    AIVERSE_TEST_CHECK((*world.tryGetConst<Prop>(source) == Prop{1_fx, 1_fx}));
    AIVERSE_TEST_CHECK((*world.tryGetConst<Prop>(target) == Prop{9_fx, 0_fx}));

#if AIVERSE_NUMERIC_FLOAT
    const auto high = Real::fromDouble(std::numeric_limits<double>::max());
    const auto low = -high;
    reject({source, target, Real::fromDouble(std::numeric_limits<double>::quiet_NaN()), 9}, InvalidAmount);
    reject({source, target, Real::fromDouble(std::numeric_limits<double>::infinity()), 9}, InvalidAmount);
#else
    const auto high = Real::fromRaw(std::numeric_limits<int64_t>::max());
    const auto low = Real::fromRaw(std::numeric_limits<int64_t>::min());
#endif
    world.get<Mass>(source) = Mass{low, high, true};
    world.get<Mass>(target) = Mass{low, high, true};
    world.get<Prop>(source).mass = low;
    world.get<Prop>(target).mass = 0_fx;
    reject({source, target, high, 9}, Overflow);
    world.get<Prop>(source).mass = high;
    world.get<Prop>(target).mass = high;
    reject({source, target, high, 9}, Overflow);
#if AIVERSE_NUMERIC_FLOAT
    world.get<Prop>(source).mass = 2_fx;
    reject({source, target, 1_fx, 9}, Inexact);
    world.get<Prop>(target).mass = 1_fx;
    world.get<Prop>(source).mass = high;
    reject({source, target, 1_fx, 9}, Inexact);
#endif
}
} // namespace

int main() {
    exercise(false);
    exercise(true);
    exerciseTransfer(false);
    exerciseTransfer(true);
}
