#pragma once
// The player of the machine in a fight: rows of numbers for duels.fdg, which says what stands where.
#include "engine/core/Random.h"
#include "engine/fledge/Combat.h"
#include "engine/mechanics/fledge/Feeds.h"

namespace nemi::fledge {

template <class S> bool soundSkill(int64_t reacts, int64_t decides, int64_t misreads, S beside);
template <class S> bool soundSeenBlow(std::span<const int64_t, 5> words);

// Whom it sees and covers: the structs of C++ as they lie, in words of 64 bits.
template <class S> bool soundSeen(LifeWords seen);
template <class S> bool soundOneSeen(LifeWords seen);
template <class S> int32_t duelTarget(std::span<const S, 3> from, int64_t me, int64_t team, LifeWords seen, int64_t prefer); // the first of its words, or -1

inline constexpr size_t kBladeWords = 36, kBladeNumbers = 14, kBladeMemory = 24;
template <class S> bool soundBlade(std::span<const int64_t, kBladeWords> words, std::span<const S, kBladeNumbers> numbers);
bool soundBladeMemory(std::span<const int64_t, 11> memory);
template <class S> int32_t stepBlade(std::span<int64_t, kBladeWords> words, std::span<S, kBladeNumbers> numbers, const BlowRows& blows, bool known, LifeWords met, LifeWords seen, uint32_t tick, Random& rng);

inline constexpr size_t kGunWords = 25, kGunNumbers = 26, kGunMemory = 16;
template <class S> bool soundGun(std::span<const int64_t, kGunWords> words, std::span<const S, kGunNumbers> numbers);
template <class S> bool soundGunMemory(std::span<const int64_t, 9> memory, std::span<const S, 2> beside);
template <class S> bool soundShooter(int64_t id, int64_t team, int64_t health, std::span<const S, 10> numbers);
template <class S> bool soundCovers(LifeWords covers);
template <class S> int32_t bestCover(int64_t costs, std::span<const S, 3> from, LifeWords covers);
template <class S> int32_t stepGun(std::span<int64_t, kGunWords> words, std::span<S, kGunNumbers> numbers, FeedLaws laws, std::span<const uint32_t, 8> state, LifeWords seen, LifeWords covers, uint32_t tick, Random& rng);

} // namespace nemi::fledge
