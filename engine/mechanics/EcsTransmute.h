#pragma once
#include "engine/core/ECS.h"
#include "engine/core/PhysicalUnits.h"
#include "engine/mechanics/Namespace.h"
#include <cmath>
#include <cstdint>
#include <limits>
#include <utility>

namespace aiverse::lib::mechanics::transmute {

// An opt-in ECS component per property. The existing owner holds the only value.
// Choose one canonical unit per owner field. No runtime field offsets or casts.
template<class Owner, Real Owner::* Field, units::Unit Unit, bool Copyable = false>
struct Rule {
    static_assert(Field != nullptr && Unit < units::Unit::Count);
    using Component = Owner;
    static constexpr auto member = Field;
    static constexpr auto unit = Unit;
    static constexpr bool copyable = Copyable;

    Real minimum{};
    Real maximum{};
    bool enabled = false;
};

enum class Result {
    Allowed, InvalidEntity, SameEntity, MissingProperty, MissingRule,
    Disabled, InvalidRange, InvalidValue, OutOfRange,
    TransferDenied, StaleSequence, InvalidAmount, Overflow, Inexact,
    InsufficientQuantity, InsufficientCapacity, Locked, CopyDenied,
    MissingLease, InvalidDuration, NotActive, InvalidOperation
};

// Separate permission: exchange-only entities cannot be drained. Keep this
// component when disabling an endpoint so its accepted sequence survives.
template<class Property>
struct TransferAccess {
    bool send = false;
    bool receive = false;
    uint64_t lastSent = 0;
    bool allowCopy = false;
};

// One slot on each participant. Each stores only its own return value, so a
// surviving endpoint can unwind independently when the other entity is gone.
template<class Property>
struct Lease {
    Entity source{}, target{};
    uint64_t sequence = 0;
    uint32_t started = 0, expires = 0;
    Real original{};
};

template<class Property>
bool locked(const World& world, Entity entity) {
    const auto* lease = world.tryGetConst<Lease<Property>>(entity);
    return lease && lease->sequence != 0;
}

enum class Operation : uint8_t { Exchange, Transfer, Copy };

struct Transfer {
    Entity source;
    Entity target;
    Real amount{};
    uint64_t sequence = 0; // Positive, strictly increasing per source and property.
};

namespace detail {

inline bool finite(Real value) {
#if AIVERSE_NUMERIC_FLOAT
    return std::isfinite(value.toDouble());
#else
    (void)value;
    return true;
#endif
}

template<class Property>
bool accepts(const Property& rule, Real value) {
    return rule.minimum <= value && value <= rule.maximum;
}

// GPU-TWIN: exempt — one validated command on two entities, no bulk calculation.
// SIMD: exempt — scalar command validation and dependent ECS writes.
template<class Property, class Validate>
Result inspect(const World& world, Entity first, Entity second, Validate validate) {
    if (!world.alive(first) || !world.alive(second)) return Result::InvalidEntity;
    if (first == second) return Result::SameEntity;
    if (locked<Property>(world, first) || locked<Property>(world, second)) return Result::Locked;
    using Owner = typename Property::Component;
    const auto* a = world.tryGetConst<Owner>(first);
    const auto* b = world.tryGetConst<Owner>(second);
    if (!a || !b) return Result::MissingProperty;
    const auto* left = world.tryGetConst<Property>(first);
    const auto* right = world.tryGetConst<Property>(second);
    if (!left || !right) return Result::MissingRule;
    if (!left->enabled || !right->enabled) return Result::Disabled;

    const auto valid = [](const Property& rule) {
        return finite(rule.minimum) && finite(rule.maximum)
            && rule.minimum <= rule.maximum;
    };
    if (!valid(*left) || !valid(*right)) return Result::InvalidRange;
    const Real x = a->*Property::member;
    const Real y = b->*Property::member;
    if (!accepts(*left, x) || !accepts(*right, y)) return Result::InvalidValue;
    return validate(*left, *right, x, y);
}

struct Balances { Real source{}, target{}; };

inline Result calculate(Real x, Real y, Real amount, Balances& next) {
    if (!finite(amount) || amount <= Real{}) return Result::InvalidAmount;
#if !AIVERSE_NUMERIC_FLOAT
    // Both thresholds are representable because amount is strictly positive.
    if (x.raw < std::numeric_limits<int64_t>::min() + amount.raw ||
        y.raw > std::numeric_limits<int64_t>::max() - amount.raw)
        return Result::Overflow;
#endif
    next = {x - amount, y + amount};
#if AIVERSE_NUMERIC_FLOAT
    if (!finite(next.source) || !finite(next.target)) return Result::Overflow;
    // FastTwoSum residual: subtract the larger-magnitude operand first.
    // Reject a debit or credit that loses even part of the requested amount.
    const auto exact = [](Real a, Real b, Real sum) {
        return fxAbs(a) >= fxAbs(b) ? sum - a == b : sum - b == a;
    };
    if (!exact(x, -amount, next.source) || !exact(y, amount, next.target))
        return Result::Inexact;
#endif
    return Result::Allowed;
}

template<class Property>
Result plan(const World& world, Operation op, Transfer command, Balances& next) {
    return inspect<Property>(world, command.source, command.target,
        [&](const Property& from, const Property& to, Real x, Real y) {
            using Access = TransferAccess<Property>;
            const auto* source = world.tryGetConst<Access>(command.source);
            const auto* target = world.tryGetConst<Access>(command.target);
            if (!source || !target || !source->send || !target->receive)
                return Result::TransferDenied;
            if (command.sequence <= source->lastSent) return Result::StaleSequence;
            if (op == Operation::Exchange || op == Operation::Copy) {
                if (command.amount != Real{}) return Result::InvalidAmount;
                if (op == Operation::Copy &&
                    (!Property::copyable || !source->allowCopy || !target->allowCopy))
                    return Result::CopyDenied;
                next = {op == Operation::Exchange ? y : x, x};
                return accepts(from, next.source) && accepts(to, next.target)
                    ? Result::Allowed : Result::OutOfRange;
            }
            if (op != Operation::Transfer) return Result::InvalidOperation;
            const auto result = calculate(x, y, command.amount, next);
            if (result != Result::Allowed) return result;
            if (next.source < from.minimum) return Result::InsufficientQuantity;
            if (next.target > to.maximum) return Result::InsufficientCapacity;
            return Result::Allowed;
        });
}

} // namespace detail

template<class Property>
Result preview(const World& world, Entity first, Entity second) {
    return detail::inspect<Property>(world, first, second,
        [](const Property& left, const Property& right, Real x, Real y) {
            return detail::accepts(left, y) && detail::accepts(right, x)
                ? Result::Allowed : Result::OutOfRange;
        });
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

template<class Property>
Result previewTransfer(const World& world, Transfer command) {
    detail::Balances next;
    return detail::plan<Property>(world, Operation::Transfer, command, next);
}

namespace detail {

// Acquire every mutable reference before publishing amounts, locks and ID.
// A duration of zero here is reserved for permanent operations.
template<class Property>
Result commit(World& world, Operation op, Transfer command, uint32_t tick = 0, uint32_t duration = 0) {
    Balances next;
    const auto result = plan<Property>(world, op, command, next);
    if (result != Result::Allowed) return result;
    using Owner = typename Property::Component;
    using Slot = Lease<Property>;
    if (duration && (!world.has<Slot>(command.source) || !world.has<Slot>(command.target)))
        return Result::MissingLease;
    if (duration > UINT32_MAX - tick) return Result::InvalidDuration;

    auto& from = world.get<Owner>(command.source);
    auto& to = world.get<Owner>(command.target);
    auto& access = world.get<TransferAccess<Property>>(command.source);
    if (duration) {
        auto& a = world.get<Slot>(command.source);
        auto& b = world.get<Slot>(command.target);
        a = {command.source, command.target, command.sequence, tick, tick + duration, from.*Property::member};
        b = a;
        b.original = to.*Property::member;
    }
    from.*Property::member = next.source;
    to.*Property::member = next.target;
    access.lastSent = command.sequence;
    return Result::Allowed;
}

} // namespace detail

template<class Property>
Result transfer(World& world, Transfer command) {
    return detail::commit<Property>(world, Operation::Transfer, command);
}

template<class Property>
Result copy(World& world, Transfer command) {
    return detail::commit<Property>(world, Operation::Copy, command);
}

// Sequenced exchange for command streams. The two-handle overload above is
// the local primitive and deliberately does not own command identity.
template<class Property>
Result exchange(World& world, Transfer command) {
    return detail::commit<Property>(world, Operation::Exchange, command);
}

} // namespace aiverse::lib::mechanics::transmute
