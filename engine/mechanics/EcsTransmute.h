#pragma once
#include "engine/core/ECS.h"
#include "engine/core/PhysicalUnits.h"
#include "engine/mechanics/Namespace.h"
#include <cmath>
#include <utility>

namespace aiverse::lib::mechanics::transmute {

// An opt-in ECS component per property. The existing owner holds the only value.
// Choose one canonical unit per owner field. No runtime field offsets or casts.
template<class Owner, Real Owner::* Field, units::Unit Unit>
struct Rule {
    static_assert(Field != nullptr && Unit < units::Unit::Count);
    using Component = Owner;
    static constexpr auto member = Field;
    static constexpr auto unit = Unit;

    Real minimum{};
    Real maximum{};
    bool enabled = false;
};

enum class Result {
    Allowed, InvalidEntity, SameEntity, MissingProperty, MissingRule,
    Disabled, InvalidRange, InvalidValue, OutOfRange
};

// GPU-TWIN: exempt — one validated command on two entities, no bulk calculation.
// SIMD: exempt — scalar command validation and two dependent ECS writes.
template<class Property>
Result preview(const World& world, Entity first, Entity second) {
    if (!world.alive(first) || !world.alive(second)) return Result::InvalidEntity;
    if (first == second) return Result::SameEntity;
    using Owner = typename Property::Component;
    const auto* a = world.tryGetConst<Owner>(first);
    const auto* b = world.tryGetConst<Owner>(second);
    if (!a || !b) return Result::MissingProperty;
    const auto* left = world.tryGetConst<Property>(first);
    const auto* right = world.tryGetConst<Property>(second);
    if (!left || !right) return Result::MissingRule;
    if (!left->enabled || !right->enabled) return Result::Disabled;

    const auto valid = [](const Property& rule) {
        return std::isfinite(rule.minimum.toDouble()) && std::isfinite(rule.maximum.toDouble())
            && rule.minimum <= rule.maximum;
    };
    if (!valid(*left) || !valid(*right)) return Result::InvalidRange;
    const auto accepts = [](const Property& rule, Real value) {
        return rule.minimum <= value && value <= rule.maximum;
    };
    const Real x = a->*Property::member;
    const Real y = b->*Property::member;
    if (!accepts(*left, x) || !accepts(*right, y)) return Result::InvalidValue;
    if (!accepts(*left, y) || !accepts(*right, x)) return Result::OutOfRange;
    return Result::Allowed;
}

// Call in the owner's exclusive command phase, with Property read and Owner write
// access. Preview is advisory. Recheck both live handles and values before writes.
template<class Property>
Result exchange(World& world, Entity first, Entity second) {
    const Result result = preview<Property>(world, first, second);
    if (result != Result::Allowed) return result;
    using Owner = typename Property::Component;
    auto& a = world.get<Owner>(first);
    auto& b = world.get<Owner>(second);
    std::swap(a.*Property::member, b.*Property::member);
    return Result::Allowed;
}

} // namespace aiverse::lib::mechanics::transmute
