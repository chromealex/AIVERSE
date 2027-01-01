// The step of a character's body in Fledge (body_walk.fdg) gives what the C++ before gave, on worlds and keys from random numbers.
// With an argument: the time of a step.
#include "engine/actor/ActorModule.h"
#include "engine/core/FixedMath.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
namespace {
struct Digest {
    uint64_t value = 1469598103934665603ull;
    void add(int64_t v) { value = (value ^ uint64_t(v)) * 1099511628211ull; }
    void add(Vec3 v) {
        add(q16(v.x));
        add(q16(v.y));
        add(q16(v.z));
    }
};
struct Dice {
    std::mt19937_64 numbers;
    int64_t in(int64_t low, int64_t high) { return low + int64_t(numbers() % uint64_t(high - low + 1)); }
    Real real(int64_t low, int64_t high) { return fromQ16(in(low * kQ16One, high * kQ16One)); }
};

world::SpatialWorld room(Dice& dice, int boxes) {
    world::SpatialWorld w(8);
    w.add({1, {{-40_fx, -2_fx, -40_fx}, {40_fx, Real{}, 40_fx}}});
    uint32_t id = 2;
    for (int i = 0; i < boxes; ++i) {
        const Vec3 at{dice.real(-14, 14), dice.in(0, 2) ? Real{} : dice.real(0, 3), dice.real(-14, 14)};
        const Vec3 size{dice.real(0, 4) + Real::fromRatio(1, 10), dice.in(0, 1) ? Real::fromRatio(dice.in(5, 45), 100) : dice.real(1, 4), dice.real(0, 4) + Real::fromRatio(1, 10)};
        w.add({id++, {at, at + size}});
    }
    for (int i = 0; i < boxes / 3; ++i) {
        const Vec3 at{dice.real(-14, 14), Real{}, dice.real(-14, 14)};
        const Real wide = dice.real(2, 6), high = dice.real(0, 4);
        w.addTriangle(id++, {at, at + Vec3{wide, high, {}}, at + Vec3{{}, high * Real::fromRatio(dice.in(0, 4), 4), wide}});
    }
    return w;
}

actor::Input keys(Dice& dice, const actor::Input& last) {
    actor::Input in = last;
    if (dice.in(0, 9) == 0) {
        in.forward = int32_t(dice.in(-1000, 1000));
        in.right = dice.in(0, 1) ? 0 : int32_t(dice.in(-1000, 1000));
    }
    if (dice.in(0, 9) == 0) in.yaw = fromQ16(dice.in(0, kQ16One - 1));
    if (dice.in(0, 9) == 0) in.pitch = fromQ16(dice.in(-16000, 16000));
    in.buttons = 0;
    const std::pair<uint32_t, int> chances[] = {{actor::Jump, 5}, {actor::Crouch, 7}, {actor::Sprint, 2}, {actor::Aim, 9}, {actor::Prone, 19}, {actor::Dash, 11}, {actor::Glide, 6}};
    for (const auto& [key, chance] : chances)
        if (dice.in(0, chance) == 0) in.buttons |= key;
    if (dice.in(0, 12) == 0) in.buttons ^= actor::Grapple;
    else in.buttons |= last.buttons & actor::Grapple;
    in.action = dice.in(0, 5) ? actor::Action::None : actor::Action::Interact;
    return in;
}

void seen(Digest& digest, const actor::MotorBody& b) {
    digest.add(b.pos);
    digest.add(b.velocity);
    digest.add(b.grounded | b.crouched << 1 | b.prone << 2);
}

actor::MotorBody someone(Dice& dice) {
    actor::MotorBody b;
    b.pos = {dice.real(-14, 14), dice.real(0, 5), dice.real(-14, 14)};
    b.life = 1;
    b.climbing = dice.in(0, 19) == 0;
    b.downed = dice.in(0, 19) == 0;
    return b;
}
} // namespace

int main(int argc, char**) {
    const auto dt = Real::fromRatio(1, 60);
    Digest plain, modes;
    Dice dice{std::mt19937_64(20261229)};
    int64_t used = 0, thrown = 0;
    for (int round = 0; round < 120; ++round) {
        const auto w = room(dice, 30);
        actor::MotorConfig config;
        config.stepHeight = Real::fromRatio(dice.in(0, 5), 10);
        lib::mechanics::LocomotionModeConfig rules;
        rules.grappleSwing = dice.in(0, 1);
        auto a = someone(dice), b = someone(dice);
        actor::LocomotionBody l;
        actor::Input in;
        for (int tick = 0; tick < 400; ++tick) {
            in = keys(dice, in);
            actor::moveBody(a, in, config, w, dt, 15_fx);
            seen(plain, a);
            actor::moveBodyModes(b, l, in, config, rules, w, dt, 15_fx);
            seen(modes, b);
            modes.add(l.anchor);
            modes.add(l.groundNormal);
            modes.add(l.anchored | l.ceiling << 1 | int(l.state.mode) << 2);
            used |= int64_t(1) << int(l.state.mode);
            thrown += l.anchored;
        }
    }
    std::printf("steps %016llx by modes %016llx, modes %llx, on the rope %lld\n", (unsigned long long)plain.value, (unsigned long long)modes.value, (unsigned long long)used,
                (long long)thrown);
    if (argc > 1) {
        const auto w = room(dice, 30);
        for (int kind = 0; kind < 4; ++kind) {
            const world::SpatialWorld empty(8);
            const auto& around = kind & 1 ? w : empty;
            double best = 1e9;
            for (int again = 0; again < 5; ++again) {
                Dice same{std::mt19937_64(7)};
                auto a = someone(same);
                a.climbing = a.downed = false;
                actor::LocomotionBody l;
                actor::Input in;
                std::vector<actor::Input> all;
                for (int i = 0; i < 20000; ++i) all.push_back(in = keys(same, in));
                const auto start = std::chrono::steady_clock::now();
                for (const auto& i : all) {
                    if (kind & 2) actor::moveBodyModes(a, l, i, {}, {}, around, dt, 15_fx);
                    else actor::moveBody(a, i, {}, around, dt, 15_fx);
                }
                best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / double(all.size()));
            }
            std::printf("%s, %s: %.0f ns\n", kind & 2 ? "by modes" : "step", kind & 1 ? "among boxes" : "nothing around", best);
        }
    }
#if !NEMI_NUMERIC_FLOAT
    if (plain.value != 0x8bd789de748be1d1 || modes.value != 0x772c3dfa92978bfe) return 1;
#endif
    return used ? 0 : 1;
}
