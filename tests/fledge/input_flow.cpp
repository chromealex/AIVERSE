// Actions of a player (engine/fledge/input_flow.fdg): random actions, contexts, chords, changes and controls give the digest of the C++ that the
// Fledge code took the place of.
#include "engine/platform/input/EnhancedInputCore.h"
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi::lib::gameplay::enhanced;

static std::mt19937 source;
static uint64_t digest = 14695981039346656037ull;
static int below(int n) { return int(source() % unsigned(n)); }
static float between(float a, float b) { return a + (b - a) * (float(below(4097)) / 4096.f); }
static void add(uint64_t x) { for (int i = 0; i < 8; ++i) { digest ^= x >> (i * 8) & 255; digest *= 1099511628211ull; } }
static void add(const std::string& s) { add(uint64_t(s.size())); for (const char c : s) { digest ^= uint8_t(c); digest *= 1099511628211ull; } }
static void add(const Value& v) { for (float f : {v.x, v.y, v.z}) { uint32_t bits; f += 0.f; std::memcpy(&bits, &f, 4); add(uint64_t(bits)); } }
static void add(std::span<const ActionEvent> events) { for (const ActionEvent& e : events) { add(e.action); add(uint64_t(e.phase)); add(e.value); } }
static std::string named(const char* first, int n) { return first + std::to_string(below(n)); }

static Modifier modifier() {
    switch (below(6)) {
    case 0: { const float x = between(-2, 2), y = between(-2, 2), z = between(-2, 2); return Modifier::scale(x, y, z); }
    case 1: return Modifier::negate();
    case 2: return Modifier::deadZone(between(-0.1f, 1.1f));
    case 3: return Modifier::swapXY();
    case 4: { Modifier m = Modifier::swapXY(); for (int& from : m.swizzle) from = below(5) - 1; return m; }
    default: return Modifier::normalize();
    }
}

static Trigger trigger() {
    const float s = below(4) ? between(0, 0.15f) : between(-0.1f, 0);
    switch (below(12)) {
    case 0: return Trigger::down();
    case 1: return Trigger::pressed();
    case 2: return Trigger::released();
    case 3: return Trigger::hold(s);
    case 4: return Trigger::tap(s);
    case 6: return Trigger::doubleTap(s);
    case 7: return Trigger::holdAndRelease(s);
    case 8: return Trigger::pulse(s);
    case 5: case 10: return Trigger::chord(named("a", 9));
    default: return Trigger::notChord(named("a", 9));
    }
}

template <class T> static std::vector<T> some(T (*one)()) {
    std::vector<T> list;
    while (!below(3)) list.push_back(one());
    return list;
}

static Control control() {
    Control c;
    c.device = Device(below(4) ? 0 : below(10));
    c.code = below(6);
    c.deviceIndex = below(8) ? 0 : below(3);
    return c;
}

static Action action(int n) {
    Action a;
    a.name = named("a", n);
    a.type = ValueType(below(4));
    a.modifiers = some(modifier);
    a.triggers = some(trigger);
    return a;
}

static MappingContext context(int actions) {
    MappingContext c;
    c.name = named("c", 5);
    for (int left = below(14); left > 0; --left) {
        Mapping m;
        if (!below(6)) m.id = unsigned(below(9));
        if (!below(2000)) m.id = UINT64_MAX - unsigned(below(2));
        m.action = named("a", actions);
        m.control = control();
        m.modifiers = some(modifier);
        m.triggers = some(trigger);
        m.consume = below(3) != 0;
        c.mappings.push_back(m);
    }
    return c;
}

static void change(InputFlow& f, int actions) {
    switch (below(30)) {
    case 0: add(uint64_t(f.defineAction(action(actions)))); break;
    case 1: add(uint64_t(f.registerContext(context(actions)))); break;
    case 2: { const std::string c = named("c", 6); add(uint64_t(f.activateContext(c, below(3)))); break; }
    case 3: f.deactivateContext(named("c", 5)); break;
    case 4: if (!below(4)) f.clearContexts(); break;
    case 5: {
        const std::string c = named("c", 5);
        const uint64_t id = unsigned(below(12));
        const Control to = control();
        add(uint64_t(f.rebind(c, id, to, RebindPolicy(below(3)))));
        break;
    }
    case 6: { const Device d = Device(below(10)); f.cancelDevices({Device::Keyboard, d}, below(3) - 1); break; }
    case 7: f.cancelAll(); if (below(2)) add(f.events()); break;
    case 8: {
        uint64_t total = 0;
        const bool active = below(2) != 0;
        for (const BindingConflict& c : f.conflicts(active, below(3) ? 1000 : size_t(below(5)), &total)) {
            add(uint64_t(c.control.device) << 32 | uint64_t(c.control.code));
            add(c.higherContext); add(c.lowerContext); add(c.higherAction); add(c.lowerAction);
            add(c.higherMappingId); add(c.lowerMappingId); add(uint64_t(c.shadowed));
        }
        add(total);
        break;
    }
    case 9: { InputFlow other = f; f = other; break; }
    default: break;
    }
}

int main() {
    for (unsigned i = 0; i < 1500; ++i) {
        source.seed(i);
        InputFlow f;
        const int actions = 1 + below(9);
        for (int a = 0; a < actions * 2; ++a) f.defineAction(action(actions));
        for (int c = 0; c < 4; ++c) f.registerContext(context(actions));
        for (int c = 0; c < 3; ++c) { const std::string name = named("c", 5); f.activateContext(name, below(3)); }
        for (int t = 0; t < 60; ++t) {
            for (int n = below(4); n > 0; --n) {
                const Control c = control();
                if (below(5)) f.setControl(c, below(3) ? float(below(2)) : below(30) ? between(-1, 1) : NAN);
                else f.addDelta(c, between(-1, 1));
            }
            change(f, actions);
            add(f.update(below(40) ? between(0, 0.05f) : NAN));
            for (int a = 0; a < actions; ++a) {
                const ActionState* s = f.state("a" + std::to_string(a));
                add(uint64_t(s ? 1 + s->active + 2 * s->triggered : 0));
                if (s) add(s->value);
            }
        }
        for (const std::string& name : f.registeredContexts()) for (const Mapping& m : f.context(name)->mappings) { add(m.id); add(uint64_t(m.control.code)); }
        for (const std::string& name : f.activeContexts()) add(name);
        const float x = between(-1, 1);
        add(applyModifiers({x, 0.5f, -0.25f}, some(modifier)));
    }

    // many controls at once are the same as one after the other
    bool same = true;
    InputFlow one, all;
    for (InputFlow* f : {&one, &all}) {
        f->defineAction({"Move", ValueType::Axis3D});
        MappingContext c{"Pad"};
        for (int i = 0; i < 100; ++i) c.bind("Move", {Device::GamepadAxis, i, 1}, {Modifier::scale(float(i % 7))});
        f->registerContext(c);
        f->activateContext("Pad");
    }
    for (int t = 0; t < 10; ++t) {
        float values[100];
        for (int i = 0; i < 100; ++i) { values[i] = between(-1, 1); one.setControl({Device::GamepadAxis, i, 1}, values[i]); }
        all.setControls(Device::GamepadAxis, 1, values);
        one.update(0.01f);
        all.update(0.01f);
        same = same && one.state("Move")->value.x == all.state("Move")->value.x && one.state("Move")->active;
    }

    constexpr uint64_t kBefore = 0x47aed7e89c61da92ull;
    std::printf("fledge input: digest %016llx, before %016llx, many at once %s\n", (unsigned long long)digest, (unsigned long long)kBefore, same ? "same" : "other");
    return digest == kBefore && same ? 0 : 1;
}
