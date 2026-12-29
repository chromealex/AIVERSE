#pragma once
// Penetration, explosions and throws: rows of numbers for shots.fdg, which says what stands where. S is a number of the simulation.
#include "engine/mechanics/fledge/Life.h"

namespace nemi::fledge {

template <class S> bool soundShotMaterial(int64_t id, std::span<const S, 4> numbers);
template <class S> bool soundShotMaterials(LifeWords ids, std::span<const S> numbers);
template <class S> bool soundShot(std::span<const S, 3> laws, int64_t most);
// `out` has room for five numbers of each layer and `told` for one of each and one before them. -1 if something is wrong.
template <class S> int32_t shotThrough(LifeWords ids, std::span<const S> numbers, std::span<const S, 3> laws, int64_t most, LifeWords of, std::span<const S> layers, std::span<S, 3> shot, std::span<S> out, std::span<int32_t> told);

template <class S> bool soundBlast(std::span<const S, 5> laws, int64_t most);
template <class S> S blastFelt(std::span<const S, 5> laws, S distance);
template <class S> using BlastSeen = S (*)(void*, int32_t);
// Targets and hits are the structs of C++ as they lie, in words of 64 bits; as many hits as there is room for. How many, or -1 if something is wrong.
template <class S> int32_t blastHits(std::span<const S, 5> laws, int64_t most, std::span<const S, 3> at, LifeWords targets, BlastSeen<S> seen, void* world, std::span<int64_t> hits);

template <class S> void throwOf(std::span<const S, 3> way, S gravity, S u, std::span<S, 5> out);
template <class S> int32_t throwsTo(std::span<const S, 3> way, S speed, S gravity, std::span<S, 10> out);
template <class S> bool soundLead(int64_t tries, S enough);
template <class S> int32_t leadTo(int64_t tries, S enough, bool high, std::span<const S, 9> places, S speed, S gravity, std::span<S, 8> out);

} // namespace nemi::fledge
