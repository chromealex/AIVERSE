// Close combat in Fledge (combat.fdg, which says what each number is), for Fixed and for FloatReal.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

inline constexpr int32_t kCombatUnsound = -1, kCombatAsks = 2;

// Blows: how many, then eight numbers of each in rising order of who it is: its number, five ticks, and from where up to where in the same list
// the blows stand that it may go on with.
using BlowRows = std::vector<int64_t>;
// Shapes as they lie in the memory of their owner: a number, the kind and eleven numbers. Those that strike have two ticks after the number.
inline constexpr size_t kStruckShapeWords = 13, kStrikingShapeWords = 14;
struct StrikerRows {
    BlowRows blows;
    std::vector<int64_t> groups; // the blow of each group of `shapes`
    std::vector<int32_t> starts; // of the group g from starts[g] up to starts[g + 1]
    std::vector<int64_t> shapes;
};
struct Struck {
    int64_t blow = 0, age = -1;
    const void* attacker = nullptr; // number, team, place and yaw
    const void* own = nullptr;      // its shapes
    size_t owns = 0;
    const void* bodies = nullptr; // each `step` words of 8 bytes, as the attacker
    size_t step = 0, many = 0;
    std::span<const int32_t> starts;
    std::span<const int64_t> shapes; // of all bodies
    std::span<const int64_t> hit;    // before, in rising order
    bool friends = false;
};

bool soundBlows(const BlowRows& blows);
// `asked`: 0 nobody was asked yet, 1 allowed, 2 refused; `who` gets the blow to ask for. `known`: the blows were
// found sound before.
int32_t strike(const BlowRows& blows, bool known, std::span<int64_t, 2> state, std::span<uint32_t, 3> ticks, std::span<uint8_t, 1> begun, uint32_t tick, int64_t wanted, int32_t asked, int64_t& who);
// Under 0 if it is there.
int32_t risingSlot(std::span<const int64_t> list, int64_t id);
int32_t dodge(std::span<const uint32_t, 4> rules, std::span<uint32_t, 3> ticks, std::span<uint8_t, 2> marks, uint32_t tick, bool wanted, int32_t asked);
struct PoiseRows {
    std::span<const int64_t, 3> rules;
    std::span<const uint32_t, 5> stuns;
    std::span<int64_t, 1> poise;
    std::span<uint32_t, 3> ticks;
    std::span<uint8_t, 3> marks;
};
bool steadyPoise(const PoiseRows& rows, uint32_t tick);
int64_t shakePoise(const PoiseRows& rows, uint32_t tick, int64_t harm, int32_t contact);
bool parryStun(const PoiseRows& rows, uint32_t tick);

template <class S> bool soundShape(std::span<const S, 12> shape, int32_t kind);
template <class S> void placeShape(std::span<const S, 12> shape, std::span<const S, 4> pose, std::span<S, 12> out);
template <class S> bool shapesOverlap(std::span<const S, 12> a, int32_t aKind, std::span<const S, 12> b, int32_t bKind);
template <class S> bool soundStrikes(const StrikerRows& striker);
// For each body that is hit its place, the shape that hits and the one that is hit; [-1] if something is not sound.
template <class S> void strikeBodies(const StrikerRows& striker, const Struck& struck, std::vector<int32_t>& out);
template <class S> bool stepGuard(S arc, std::span<const uint32_t, 2> rules, std::span<uint32_t, 2> ticks, std::span<uint8_t, 4> marks, uint32_t tick, bool held);
template <class S> bool guardCovers(S arc, S dx, S dz, S yaw);

template <class S> struct LockRows {
    std::span<const S, 3> rules;
    std::span<const int64_t, 2> weights;
    std::span<const S, 4> eye;
    const void* candidates = nullptr; // 40 bytes each: number, place, 1 if it can be a target
    size_t count = 0;
};
template <class S> int64_t bestTarget(const LockRows<S>& rows);
template <class S> S lockScore(const LockRows<S>& one); // of the only candidate, under 0 if it does not fit
template <class S> int32_t holdTarget(const LockRows<S>& rows, std::span<int64_t, 1> target, std::span<uint32_t, 1> last, std::span<uint8_t, 1> begun, uint32_t tick, bool toggle, int32_t way);

} // namespace nemi::fledge
