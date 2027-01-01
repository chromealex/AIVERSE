#pragma once
// Magazines, charging and what is mounted on a weapon: rows of numbers for feeds.fdg, which says what stands where.
#include "engine/mechanics/fledge/Life.h"

namespace nemi::fledge {

// Rules and states are the structs of WeaponMods.h as they lie, in words of 32 bits.
using FeedLaws = std::span<const uint32_t, 15>;
bool soundFeed(FeedLaws laws);
bool soundFeedState(std::span<const uint32_t, 8> state);
bool feedFits(FeedLaws laws, std::span<const uint32_t, 8> state);
using FeedDraw = int64_t (*)(void*, int64_t);
bool stepFeedRows(FeedLaws laws, std::span<uint32_t, 8> state, uint32_t tick, bool fire, bool reload, bool cancel, FeedDraw draw, void* store, std::span<int64_t, 9> told);

template <class S> struct ChargeLaws {
    std::array<int64_t, 4> whole;
    S base;
    std::span<const uint32_t> tiers; // four words of each tier
    std::span<const S> worth;        // the same tiers, two numbers of each
};
template <class S> bool soundChargeLaws(const ChargeLaws<S>& laws);
bool soundChargeState(std::span<const uint32_t, 3> state);
template <class S> void chargeReleased(const ChargeLaws<S>& laws, int64_t held, std::span<int64_t, 3> told, std::span<S, 2> out);
template <class S> int32_t stepChargeRows(const ChargeLaws<S>& laws, std::span<uint32_t, 3> state, uint32_t tick, bool held, bool cancel, std::span<int64_t, 3> told, std::span<S, 2> out);

// One row of words (the stats, the slots, the parts, the changes, what is mounted) and one of numbers (limits, changes, room for results).
template <class S> struct MountRows {
    std::array<int32_t, 4> many; // stats, slots, parts, changes
    std::span<int64_t> words;
    std::span<S> numbers;
};
enum class MountCheck : int32_t { Frame, Parts, Mounted };
template <class S> bool soundMounts(const MountRows<S>& rows, MountCheck check);
bool soundMounted(LifeWords mounted);
template <class S> bool mountedStats(const MountRows<S>& rows); // the results are the last of the numbers

} // namespace nemi::fledge
