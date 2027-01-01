#pragma once
// Doors that lead into one another, seams, things as large as they look and turning time back (nemilib/mechanics/PortalsRewind.h, Parallax.h,
// portals-rewind/). In Fledge: portals.fdg, parallax.fdg, rewind.fdg, which say what stands where in the rows.
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

using DoorWords = std::array<int64_t, 4>;
template <class S> using DoorNumbers = std::array<S, 12>;
template <class S> struct DoorRows {
    std::span<const int64_t> words;
    std::span<const S> numbers;
};
// Two doors, the first is the one that is gone into.
template <class S> struct SeamRows {
    std::array<int64_t, 8> words;
    std::array<S, 24> numbers;
};
// The world of the owner: `ask` holds the question, `look` answers it.
template <class S> struct SeamWorld {
    std::array<S, 3> ask{};
    bool (*loaded)(void*, int32_t) = nullptr;
    void* world = nullptr;
};

template <class S> bool soundDoors(const DoorRows<S>& doors);
template <class S> bool soundOneDoor(const DoorWords& words, const DoorNumbers<S>& numbers);
template <class S> void intoDoor(const DoorNumbers<S>& door, std::span<S, 3> v);
template <class S> void outOfDoor(const DoorNumbers<S>& door, std::span<S, 3> v);
template <class S> void turnThrough(const std::array<S, 24>& doors, std::span<S, 3> v);
template <class S> void moveThrough(const std::array<S, 24>& doors, std::span<S, 3> v);
template <class S> bool hitDoor(const DoorNumbers<S>& door, std::span<S, 6> ends); // writes where, seen from the door
// Gives how many went through, -1 if something is not sound. `through`: body, door, other door of each; `after`: its nine numbers.
struct DoorSteps {
    int64_t last, tick, pause; // last: -1 for none
};
template <class S>
int32_t crossDoors(const DoorRows<S>& doors, const DoorSteps& t, std::span<const int64_t> ids, std::span<const S> before, std::span<const S> now, std::span<int64_t> waits, int32_t& waiting,
                   std::span<int32_t> through, std::span<S> after);
template <class S> bool beyondSeam(const SeamRows<S>& seam, std::span<S, 6> at);
template <class S> bool passSeam(const SeamRows<S>& seam, std::span<S, 16> body, int32_t kind, uint32_t tick, std::array<int64_t, 2>& spent, SeamWorld<S>* world);
template <class S> bool wayOfSeam(const SeamRows<S>& seam, std::array<int64_t, 2> link, std::array<S, 2> costs, std::span<S, 6> ends, SeamWorld<S>& world);
template <class S> bool seenBeyond(const SeamRows<S>& seam, std::span<S, 6> at, const std::array<S, 6>& ends, SeamWorld<S>& world);

template <class S> struct ParallaxWorld {
    std::array<S, 13> ask{};
    int64_t (*look)(void*, int32_t) = nullptr;
    void* world = nullptr;
};
struct ParallaxVerdict {
    int32_t reason;
    int64_t support;
};
using CarriedWords = std::array<int64_t, 4>;
template <class S> bool soundParallaxView(const std::array<S, 6>& view);
template <class S> bool soundParallaxLimits(const std::array<S, 4>& limits);
template <class S> bool previewPlacement(const CarriedWords& words, const std::array<S, 4>& numbers, int64_t id, const std::array<S, 20>& n, std::array<S, 7>& out);
template <class S> ParallaxVerdict reviewPlacement(const CarriedWords& words, const std::array<S, 4>& numbers, int64_t id, const std::array<S, 20>& n, std::array<S, 7>& out, S gap, ParallaxWorld<S>& world);
template <class S> bool makeDenser(const CarriedWords& words, std::array<S, 4>& numbers, S scale);

using RewindRules = std::array<int64_t, 4>;
using RewindWords = std::array<int64_t, 4>;
bool soundRewind(const RewindRules& rules);
bool recordRewindWords(const RewindRules& rules, RewindWords& s, uint32_t tick, size_t size);
bool dropsRewind(const RewindRules& rules, RewindWords& s, uint32_t oldest, size_t size);
int64_t rewindCost(RewindWords& s, uint32_t to); // -1: not enough energy
void writePieceSample(const std::array<int64_t, 4>& words, std::span<uint8_t, 18> out);
bool readPieceSample(std::span<const uint8_t> from, std::array<int64_t, 4>& words);
bool soundPieceHistory(uint32_t window, const RewindWords& s, size_t many, uint32_t first, uint32_t newest);
bool inPieceWindow(uint32_t window, uint32_t sample, uint32_t now);
struct PieceVerdict {
    int32_t reason, debris;
};
PieceVerdict restoresPiece(const std::array<int64_t, 9>& facts, std::span<const int64_t> debris, bool (*ask)(void*, int32_t, int32_t), void* owner);

} // namespace nemi::fledge
