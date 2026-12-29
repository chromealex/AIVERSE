#pragma once
// What happens on the ground of a planet, step by step: planet_steps.fdg, which says what each number is. `S` is Fixed or FloatReal.
#include <cstdint>
#include <span>

namespace nemi::fledge {

// A bank that water takes or feeds. Heights are sixteenths of a metre, a wish is hundredths of these.
int32_t heightCm(int32_t height);
int32_t bankWish(int32_t before, int32_t roseCm, int32_t sankCm);
int32_t bankSteps(int32_t wish, int32_t low, int32_t high, int32_t floor, int32_t roof);

enum class Footing : int32_t { Holds, Loses, NeverStood };
template <class S> bool soundGap(S most);
template <class S> Footing footing(std::span<const S> gaps, S most, uint32_t least);

template <class S> bool standsIn(std::span<const S, 15> is, std::span<const S, 12> frame);
template <class S> bool soundWay(std::span<const S, 3> ahead, S least);
// `out`: up, ahead, the size of the pull. 1: strong enough to walk, 0: not, -1: too strong.
template <class S> int32_t upright(std::span<const S, 3> pull, std::span<const S, 9> frame, std::span<const S, 3> ahead, S least, std::span<S, 7> out);
template <class S> bool grounded(S high, S ground);
template <class S> bool fieldFits(S radius, int64_t wide, int64_t cell, int64_t deep);

template <class S> bool soundReach(S reach);
template <class S> bool soundPlace(std::span<const S, 3> place);
template <class S> int32_t nearWires(std::span<const S, 3> from, std::span<const S> places, std::span<const int64_t> ids, S reach, std::span<int32_t> which, std::span<S> far);

template <class S> bool soundAir(std::span<const S, 4> parts, S snow);
template <class S> bool soundDistance(S far);
template <class S> uint32_t plantsDrink(uint32_t water, S wet);

bool usedUp(uint32_t fell, uint32_t moved, uint32_t woodMade, uint32_t woodSeen, uint64_t woodLeft, uint32_t now);
// Kinds and keys by turns; -1 for those that `among` does not have. False: `among` has one twice, or one without a kind or a key.
bool keyRows(std::span<const int64_t> ids, std::span<const int64_t> among, std::span<int32_t> out);

} // namespace nemi::fledge
