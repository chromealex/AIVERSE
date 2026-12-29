#pragma once
// Places on the ground of a planet: planet_sites.fdg, which says what each number is. `S` is Fixed or FloatReal. A frame is up, then east,
// then what a function names, three numbers each.
#include <cstdint>
#include <span>

namespace nemi::fledge {

// 0 to 4 as GravitySupportStatus, -1 for input that is not sound. `rules`: how far from the ground, least gravity, least cosine.
template <class S> int32_t holdOnGround(std::span<const S, 3> pull, std::span<const S, 3> outward, S clearance, std::span<const S, 3> rules, std::span<S, 7> out);

struct GroundSection {
    int64_t wide = 0, cell = 0, deep = 0; // columns, and centimetres
};
template <class S> bool sectionColumn(std::span<const S, 6> frame, S radius, const GroundSection& s, int64_t x, std::span<S, 3> out);
template <class S> bool sectionFits(std::span<const S, 6> frame, S radius, const GroundSection& s, std::span<S, 3> across);
template <class S> void sectionCorners(std::span<const S, 9> frame, S radius, const GroundSection& s, int64_t x, std::span<S, 12> out);
template <class S> S sectionTop(int64_t clearance, int64_t below, int64_t cell, int64_t mass, int64_t capacity);
template <class S> bool faceOutward(std::span<S, 12> corners, std::span<const S, 3> outward, std::span<S, 3> normal);

// The nearest of `sources` (a place and how far it covers) for a place, or -1.
template <class S> int32_t weatherSource(std::span<const S, 3> place, std::span<const S, 3> middle, S radius, std::span<const int64_t> ids, std::span<const S> sources);
template <class S> uint32_t crownShade(int64_t radius, S far, bool tree, bool above);
template <class S> bool seedLands(std::span<const S, 9> frame, S radius, int64_t east, int64_t south, std::span<S, 3> out);
bool woodSpent(uint64_t first, uint64_t left, uint32_t share);
template <class S> void treeLeans(std::span<const S, 3> pull, std::span<const S, 9> frame, std::span<int64_t, 2> out);
template <class S> bool trunkFrame(std::span<const S, 3> up, std::span<const S, 3> heading, std::span<S, 9> out);

} // namespace nemi::fledge
