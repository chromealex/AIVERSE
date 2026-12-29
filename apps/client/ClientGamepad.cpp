#include "ClientGamepad.h"

#include <algorithm>

namespace nemi::client {

using platform::Key;
using platform::PadAxis;
using platform::PadButton;
namespace pad = fledge::pad;

ClientGamepad::Binding ClientGamepad::parseBinding(const std::string& s) {
    Binding b;
    b.kind = pad::kindOf(s);
    if (b.kind == pad::Action) b.action = s;
    if (b.kind == pad::Key && (b.key = keyFromName(s.substr(4))) == Key::Unknown) b.kind = pad::None;
    return b;
}

int ClientGamepad::slotFromName(const std::string& s) {
    if (s == "lt") return kLT;
    if (s == "rt") return kRT;
    PadButton b = platform::padButtonFromName(s);
    return b == PadButton::Count ? -1 : int(b);
}

void ClientGamepad::configure(const Json& manifest) {
    const Json& g = manifest["gamepad"];
    enabled_ = g.getBool("enabled", true);
    rules_.dead = std::clamp(float(g["deadZone"].toDouble(0.2)), 0.f, 0.9f);
    rules_.speed = float(g["cursorSpeed"].toDouble(900));
    rules_.pan = float(g["panSpeed"].toDouble(1));
    rules_.zoom = float(g["zoomSpeed"].toDouble(1));
    const Json& snap = g["snap"];
    snapTargets_ = snap.isString() ? snap.str() : snap.getStr("targets", "structures");
    rules_.radius = float(snap["radius"].toDouble(70));
    rules_.flick = snap.getBool("flick", true);
    rules_.snaps = snapTargets_ != "none";
    for (auto& b : bindings_) b = Binding{};
    pairs_.clear();
    pairActions_.clear();
    bindings_[int(PadButton::A)] = parseBinding("click");
    bindings_[int(PadButton::B)] = parseBinding("rightClick");
    bindings_[int(PadButton::Start)] = parseBinding("key:Escape");
    for (PadButton d : {PadButton::Up, PadButton::Down, PadButton::Left, PadButton::Right}) bindings_[int(d)] = parseBinding("pan");
    auto chord = [&](const std::string& key, const std::string& what) {
        const size_t plus = key.find('+');
        if (plus == std::string::npos) return;
        const int held = slotFromName(key.substr(0, plus)), button = slotFromName(key.substr(plus + 1));
        const Binding does = parseBinding(what);
        if (held < 0 || button < 0) return;
        const pad::Pair pair{held, button, does.kind == pad::Action, does.action.rfind("send:", 0) == 0};
        size_t at = 0;
        while (at < pairs_.size() && (pairs_[at].held != held || pairs_[at].button != button)) ++at;
        if (at == pairs_.size()) { pairs_.emplace_back(); pairActions_.emplace_back(); }
        pairs_[at] = pair;
        pairActions_[at] = does.action;
    };
    for (const auto& [name, v] : g["buttons"].members()) {
        int b = slotFromName(name);
        if (b >= 0) bindings_[b] = parseBinding(v.str());
    }
    for (const auto& [name, v] : g["chords"].members()) chord(name, v.str());
    rules_.helds = 0;
    for (const auto& c : pairs_) if (c.held != c.button) rules_.helds |= 1 << c.held;
}

ClientGamepad::Frame ClientGamepad::update(const platform::GamepadState& state, float dt, float w, float h, const std::vector<Target>& targets) {
    Frame f;
    if (!enabled_ || !state.connected) return f;
    pad::Sticks sticks{state.axis(PadAxis::LX), state.axis(PadAxis::LY), state.axis(PadAxis::RX), state.axis(PadAxis::RY), state.axis(PadAxis::LT), state.axis(PadAxis::RT)};
    for (int i = 0; i < kLT; ++i) {
        sticks.down |= int32_t(state.buttons[i]) << i;
        sticks.was |= int32_t(state.prev[i]) << i;
    }
    std::array<int32_t, pad::kSlots> kinds;
    for (int i = 0; i < kSlots; ++i) kinds[size_t(i)] = bindings_[i].kind;
    static_assert(sizeof(Target) == 2 * sizeof(float));
    std::array<pad::Said, 19> said;
    const pad::Way way = pad::frame(hand_, since_, rules_, sticks, dt, w, h, {targets.empty() ? nullptr : &targets[0].x, targets.size() * 2}, kinds, pairs_, said);
    if (!hand_.active) return f;
    for (int32_t i = 0; i < way.count; ++i) {
        const pad::Said& s = said[size_t(i)];
        if (s.what == pad::Does || s.what == pad::PairDoes) {
            f.actions.push_back({s.what == pad::Does ? bindings_[s.which].action : pairActions_[size_t(s.which)], hand_.x, hand_.y, s.x, s.y});
            continue;
        }
        platform::Event e;
        e.x = hand_.x;
        e.y = hand_.y;
        const bool down = s.what == pad::Pressed;
        const Binding& b = bindings_[s.which];
        if (s.what == pad::Moved) e.type = platform::EventType::MouseMove;
        else if (s.what == pad::Wheel) { e.type = platform::EventType::MouseWheel; e.wheelY = f.zoom = s.x; }
        else if (b.kind == pad::Key) { e.type = down ? platform::EventType::KeyDown : platform::EventType::KeyUp; e.key = b.key; }
        else { e.type = down ? platform::EventType::MouseDown : platform::EventType::MouseUp; e.button = b.kind - pad::Click; }
        f.events.push_back(e);
    }
    f.aiming = hand_.aiming;
    f.originX = hand_.fromX;
    f.originY = hand_.fromY;
    f.panX = way.x;
    f.panY = way.y;
    return f;
}

} // namespace nemi::client
