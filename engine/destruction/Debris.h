// SHATTER D4: the deterministic debris integrator (engine/fledge/rubble.fdg), CPU reference of the GPU twin in
// engine/destruction/GpuDestructionDebris.h.
//
// A debris body is an island of chunks that lost support. In the deterministic numeric mode SHATTER moves gameplay
// debris itself with this integrator (Box3D is float only); in the float mode a physics bridge can own the motion
// instead (engine/destruction/DestructionDebris.h). Every step is pure 32-bit integer arithmetic, so the GPU result is
// bit-identical to this reference in either numeric mode (catalog check BitExact).
//
// Units. Position: Q8 (1/256 m) in pos plus a sub-step fraction 0..255 in 1/65536 m in sub; velocity: 1/65536 m
// per tick; gravity: 1/65536 m per tick^2; half extents: Q8. One tick:
//   age >= lifetime -> expired (bit 1), nothing else changes; otherwise age + 1, and unless resting (bit 0):
//   vel.y -= gravity; vel clamped to +-2^22 per axis; t = sub + vel; sub = t & 255; pos += (t - sub) / 256;
//   ground contact (pos.y - half.y < groundY): pos.y = groundY + half.y, sub.y = 0, vel.y = -vel.y * bounce / 256,
//   vel.x/z *= friction / 256 (integer division truncates toward zero); then |vx| + |vy| + |vz| < restSpeed rests the
//   body (vel = sub = 0). A body that leaves +-2^30 expires.
//
// Rotation and contacts (2026-12-14, simplified rigid motion). Each body also has a DebrisSpin: a Q14 unit quaternion,
// an angular velocity (Q14 rad per tick, |w| <= kMaxDebrisSpin per axis) and its rotated half extents `ext` (the box
// of the rotated box, Q8). A tick has three phases, each per body and order independent:
//   1. integrate (`fall`): the linear step above, then unless resting q += (w x q) / 2 (products >> 15) and
//      q = q * 16384 / isqrt(|q|^2) (bitwise integer square root); ext from |R(q)| x half (half split into 14-bit
//      halves so products stay in 32 bits); ground contact uses ext.y and halves the spin (w * friction / 512).
//   2. contact (`_meet`): against every other live body and every static box (standing chunks, centre/half Q8)
//      that overlaps or touches on all three axes (|d| <= e_i + e_j), the axis of least penetration (ties to the lower axis)
//      pushes the body out: half the depth (rounded up) against a moving body, all of it against a resting body or a
//      static box; pushes are the largest per axis and sign. A body approaching along that axis takes the mean
//      velocity of a moving partner, or bounces (bounce / 256, tangential friction / 256) off a resting one or a box;
//      each contact halves the spin like the ground. Contacts read the phase-1 state of everyone (Jacobi).
//      Overhang: on top of a box or resting body whose footprint does not reach under the body's centre (x or z),
//      the body is not supported there: it gets at least kDebrisSlide ticks of gravity of speed away from that box
//      on that axis and a tipping spin of kDebrisTip, so a slab on the ledge of a neighbouring column slides off.
//   3. apply (`_settle`): pos += push, velocity and spin from phase 2; a body pushed up by a resting body or a box
//      whose speed is below restSpeed rests (vel = sub = spin = 0).
// Ghosts (flag 4): a body born inside another box (irregular pieces have overlapping boxes) ignores every contact and
// is ignored by everyone until it overlaps nothing (strictly) or rests; only the ground stops it meanwhile.
// All three phases are 32-bit integer arithmetic: the GPU twin (three dispatches per tick) matches bit for bit.
// Not a rigid-body solver: no torque from contacts, no friction cones, resting bodies are never woken; good enough for
// gameplay rubble that must be identical on every machine. Full contacts stay the float-mode Box3D bridge.
#pragma once
#include "engine/fledge/Rubble.h"
#include <array>
#include <bit>
#include <cstdint>
#include <span>

namespace nemi::destruction {

inline constexpr std::int32_t kMaxDebrisSpeed = 1 << 22;   // 64 m per tick
inline constexpr std::int32_t kMaxDebrisGround = 1 << 29;  // |groundY| in Q8
inline constexpr std::int32_t kMaxDebrisHalf = 1 << 24;    // half extent in Q8 (65 km)
inline constexpr std::uint32_t kMaxDebrisBodies = 16384;
inline constexpr std::int32_t kDebrisResting = 1, kDebrisExpired = 2, kDebrisGhost = 4;
inline constexpr std::int32_t kDebrisSlide = 4;  // overhang: slide-off speed, ticks of gravity
inline constexpr std::int32_t kDebrisTip = 512;  // overhang: tipping spin, Q14 rad per tick

struct alignas(16) DebrisState {
    std::array<std::int32_t, 4> pos{};   // x, y, z (Q8), flags in w (resting 1, expired 2, ghost 4)
    std::array<std::int32_t, 4> sub{};   // x, y, z (0..255, 1/65536 m), age in ticks in w
    std::array<std::int32_t, 4> vel{};   // x, y, z (1/65536 m per tick), w unused (0)
    std::array<std::int32_t, 4> half{};  // x, y, z half extents (Q8), w unused (0)
};
static_assert(sizeof(DebrisState) == 64);

struct alignas(16) DebrisParams {
    std::array<std::int32_t, 4> motion{};  // gravity, groundY (Q8), bounce (Q8, 0..255), friction (Q8, 0..256)
    std::array<std::int32_t, 4> limits{};  // restSpeed, lifetime (ticks), body count, static box count
    std::array<std::int32_t, 4> shape{};   // topple rate (Q14 rad per tick, 0 = off), 0, 0, 0
};
inline constexpr std::int32_t kMaxDebrisSpin = 2048;  // Q14 rad per tick per axis (0.125)
inline constexpr std::int32_t kMaxDebrisStatics = 1 << 16;
struct alignas(16) DebrisSpin {
    std::array<std::int32_t, 4> rot{0, 0, 0, 16384};  // Q14 unit quaternion x, y, z, w
    std::array<std::int32_t, 4> spin{};               // Q14 rad per tick x, y, z; w unused (0)
    std::array<std::int32_t, 4> ext{};                // rotated half extents (Q8), written by phase 1; w unused
};
static_assert(sizeof(DebrisSpin) == 48);
struct alignas(16) DebrisStatic {
    std::array<std::int32_t, 4> centre{};  // Q8, w unused
    std::array<std::int32_t, 4> half{};    // Q8, w unused
};
static_assert(sizeof(DebrisStatic) == 32);
struct alignas(16) DebrisContact {
    std::array<std::int32_t, 4> push{};  // Q8 push xyz; w: bit 0 touched, bit 1 supported from below, bit 2 ghost inside
    std::array<std::int32_t, 4> vel{};   // velocity after the contacts
    std::array<std::int32_t, 4> spin{};  // spin after the contacts
};
static_assert(sizeof(DebrisContact) == 48);
static_assert(sizeof(DebrisParams) == 48);

namespace debris_detail {
template <class T> std::span<std::int32_t> numbers(std::span<T> list) {
    return {reinterpret_cast<std::int32_t*>(list.data()), list.size_bytes() / 4};
}
template <class T> std::span<const std::int32_t> numbers(std::span<const T> list) {
    return {reinterpret_cast<const std::int32_t*>(list.data()), list.size_bytes() / 4};
}
template <class T> std::span<const std::int32_t> numbers(const T& one) { return numbers(std::span<const T>(&one, 1)); }
inline fledge::RubbleRules rules(const DebrisParams& p) { return std::bit_cast<fledge::RubbleRules>(p); }
}  // namespace debris_detail

inline bool validDebrisParams(const DebrisParams& p) { return fledge::soundRubbleRules(debris_detail::rules(p)); }
inline bool validDebrisState(const DebrisState& s) { return fledge::soundRubbleBody(debris_detail::numbers(s)); }
inline bool validDebrisSpin(const DebrisSpin& s) { return fledge::soundRubbleTurn(debris_detail::numbers(s)); }
inline bool validDebrisStatic(const DebrisStatic& b) { return fledge::soundRubbleBox(debris_detail::numbers(b)); }

// Rotation matrix of a Q14 quaternion (Q14 entries, row major).
inline std::array<std::int32_t, 9> debrisMatrix(const std::array<std::int32_t, 4>& q) { return fledge::rubbleMatrix(q[0], q[1], q[2], q[3]); }
// Half extents of the rotated box.
inline std::array<std::int32_t, 4> debrisExtent(const std::array<std::int32_t, 4>& rot, const std::array<std::int32_t, 4>& half) {
    DebrisSpin s{rot, {}, {}};
    fledge::rubbleAround(debris_detail::numbers(std::span(&s, 1)), half[0], half[1], half[2]);
    return s.ext;
}
// Turns a quaternion by the spin of one tick.
inline void debrisRotate(std::array<std::int32_t, 4>& q, const std::array<std::int32_t, 4>& w) { fledge::rotateRubble(q, w[0], w[1], w[2]); }

// Phase 1 of one body alone. Inputs validated by validDebrisParams / validDebrisState / validDebrisSpin.
inline void debrisIntegrate(DebrisState& s, DebrisSpin& r, const DebrisParams& p) {
    fledge::fallRubble(debris_detail::numbers(std::span(&s, 1)), debris_detail::numbers(std::span(&r, 1)), debris_detail::rules(p));
}
// The original single-body step: phase 1 with no rotation (bit-identical to the D4 integrator).
inline void debrisStep(DebrisState& s, const DebrisParams& p) {
    DebrisSpin r;
    debrisIntegrate(s, r, p);
}
// One tick of all bodies: the three phases. `spins` has one entry per body, `statics` limits[3] entries.
inline void debrisTickReference(std::span<DebrisState> bodies, std::span<DebrisSpin> spins, std::span<const DebrisStatic> statics,
                                const DebrisParams& p) {
    fledge::stepRubble(debris_detail::numbers(bodies), debris_detail::numbers(spins), debris_detail::numbers(statics), debris_detail::rules(p));
}

}  // namespace nemi::destruction
