#pragma once
// The rules of tornadoes, written in Fledge: tornado.fdg, which says what the numbers in these lists are. engine/physis/PhysisTornado.h is
// what other code uses. `S` is Fixed or FloatReal.
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>

namespace nemi::fledge {

// The structs of one tornado as lists; the nature is empty if it has none.
template <class S> struct TornadoLists {
    std::span<S> storm, track, nature;
    std::span<uint32_t> ticks;
    std::span<uint8_t> marks;
    std::span<uint64_t> dice, natureDice;
};
struct NewPieces {
    uint32_t most, lasts, owner, age; // the owner is an entity
    uint32_t* next;                   // name
    int32_t many, mine;               // in the list, and of this owner
};
template <class S> struct GroundLists {
    int32_t side; // of a cell in metres
    std::span<int32_t> at;
    std::span<S> deep;
    int32_t counts[2]; // cells, changes
};

template <class S> struct TornadoRules {
    using Numbers = std::span<const S>;
    using Places = std::span<const BasicVec3<S>>;
    using Words = std::span<uint32_t>;
    using Live = std::span<const uint8_t>;
    using Grid = std::span<const int32_t>; // corner, width, height, side of a cell; empty without a grid
    using Lists = TornadoLists<S>;
    struct Box {
        int32_t at[4]; // first x and z, last x and z
        size_t cells() const { return size_t(at[2] - at[0] + 1) * size_t(at[3] - at[1] + 1); }
    };

    static S envelope(uint64_t age, uint32_t lasts, uint32_t ramp);
    static void probes(const Lists& l, std::span<BasicVec3<S>, 5> out);
    static void blow(const Lists& l, std::span<const S, 5> deep, S envelope);
    static Box window(const Lists& l, S radius, Grid grid);
    static void circle(const Lists& l, S radius, int32_t side, const Box& box, std::span<uint8_t> live); // only the place of the storm counts
    static uint32_t fire(const Lists& l, int32_t side, const Box& box, std::span<S> cells, Live live);
    static size_t room(const Lists& l, int32_t side);
    static uint32_t scour(const Lists& l, GroundLists<S>& ground, Grid grid, const Box& box, Numbers water, Live live);
    static size_t embers(const Lists& l, const NewPieces& p, std::span<S> list, Words words);
    static size_t debris(const Lists& l, const NewPieces& p, std::span<S> list, Words words);
    static void raise(std::span<S> list, int32_t step, size_t from, Numbers ground, S up);
    static void launch(std::span<S> list, int32_t step, size_t from, Places wind, S up);
    static void fly(std::span<S> list, Words words, Places wind, Places pull, S seconds);
    static void flyEmbers(std::span<S> list, Places wind, Places pull, S seconds);
    static size_t settle(std::span<S> list, Words words, Places wind, Numbers ground);
    static size_t glow(std::span<S> list, Words words, Numbers ground);
    static bool catches(const Lists& owner, std::span<S, 4> cell, S deep);
    static S harmFar(const Lists& l, bool heat);
    static void harm(const Lists& l, bool heat, Places places, std::span<S> out);
    static void move(const Lists& l, int32_t mode, bool loops, uint32_t& next, Places way, Grid grid);
    static void lift(std::span<S> things, Words words, Places places, Places wind);
    static void carry(std::span<S> things, std::span<BasicVec3<S>> places, Places wind, Places pull, S seconds);
    static uint32_t drop(std::span<S> things, Words words, std::span<BasicVec3<S>> places, Numbers ground);
};

// The cell of the changed ground (four words each, x and z first), -1 if it has none.
int32_t findGround(std::span<const int32_t> at, int32_t x, int32_t z);

} // namespace nemi::fledge
