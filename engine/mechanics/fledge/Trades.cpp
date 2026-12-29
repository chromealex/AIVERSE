// The C++ side of trades.fdg: exact transfers of a property and hits that are handed on along links.
#include "engine/fledge/Call.h"
#include "engine/mechanics/EcsDamageSystems.h"
#include "engine/mechanics/EcsTransmute.h"
#include <array>

using namespace nemi::fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

namespace nemi::lib::mechanics::transmute::detail {

static_assert(int(Result::InvalidAmount) == 11 && int(Result::Overflow) == 12 && int(Result::Inexact) == 13);

Result calculate(Real x, Real y, Real amount, Balances& next) {
    static_assert(sizeof(Balances) == 2 * sizeof(Real));
    return Result(CALL(trade_moved)(value(x), value(y), value(amount), items(std::span(&next.source, 2))));
}

} // namespace nemi::lib::mechanics::transmute::detail

namespace nemi::lib::mechanics::nexus_detail {

bool stageDamage(World& world, DamageRequest hit, size_t maxHops) {
    const World& read = world;
    const auto canReceive = [&](Entity entity) {
        const auto* hp = read.tryGetConst<HitPointsComponent>(entity);
        return hp && hp->current > 0 && hp->maximum > 0;
    };
    if (maxHops > kNexusMaxHops || hit.amount <= 0 || !canReceive(hit.target)) return false;
    std::array<uint64_t, kNexusMaxHops> peers{};
    std::array<int32_t, kNexusMaxHops> shares{}; // -1: no link, -2: a bad one
    std::array<bool, kNexusMaxHops> takes{};
    size_t hops = 0;
    for (Entity at = hit.target; hops < maxHops; ++hops) {
        const auto* link = read.tryGetConst<NexusDamageLink>(at);
        shares[hops] = !link || !link->shareBps ? -1 : validNexusDamageLink(*link) ? link->shareBps : -2;
        if (shares[hops] < 0) { ++hops; break; }
        at = link->peer;
        peers[hops] = at.packed();
        takes[hops] = canReceive(at);
        if (!takes[hops]) { ++hops; break; }
    }
    const ThreadMemory memory;
    const auto parts = nemi_fdg_trade_shared(hit.target.packed(), hit.amount, items(std::span(peers.data(), hops)), items(std::span(shares.data(), hops)), items(std::span(takes.data(), hops)));
    const auto* queue = read.resourceConst<DamageQueue>();
    if (parts.len <= 0 || !queue || queue->pending.size() > DamageQueue::kMaxRequests - size_t(parts.len)) return false;
    auto& pending = world.resource<DamageQueue>()->pending;
    for (int64_t i = 0; i < parts.len; ++i) pending.push_back({Entity::fromPacked(parts.ptr[i].who), hit.source, hit.shotId, parts.ptr[i].amount});
    return true;
}

} // namespace nemi::lib::mechanics::nexus_detail
