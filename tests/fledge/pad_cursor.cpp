// The gamepad that plays like a mouse (engine/fledge/pad_cursor.fdg behind apps/client/ClientGamepad.h): settings, buttons and sticks by
// chance. The sum is that of the C++ that did it before.
#include <cinttypes>
#include <cmath>
#include <cstdio>
#include <cstring>
#include "apps/client/ClientGamepad.h"
#include "engine/core/Hash.h"
#include "engine/core/Random.h"

using namespace nemi;
using client::ClientGamepad;

int main() {
    Hasher all;
    Random chance(11);
    const char* names[] = {"a", "b", "x", "y", "lb", "rb", "back", "start", "lstick", "rstick", "up", "down", "left", "right", "guide", "lt", "rt", "zz"};
    const char* deeds[] = {"click", "rightClick", "middleClick", "pan", "upgrade", "cancel", "send:50", "send:5", "ability:2", "convert:x", "event:e", "key:Q", "key:nope", "junk", ""};
    const auto below = [&](uint32_t n) { return int(chance.below(n)); };
    const auto name = [&] { return std::string(names[below(18)]); };
    const auto deed = [&] { return std::string(deeds[below(15)]); };
    const auto number = [&](float v) { uint32_t bits; std::memcpy(&bits, &v, 4); all.u32(bits); };
    for (int game = 0; game < 600; ++game) {
        std::string json = "{\"gamepad\":{\"deadZone\":0." + std::to_string(below(9));
        json += ",\"cursorSpeed\":" + std::to_string(below(2000)) + ",\"panSpeed\":1.5,\"zoomSpeed\":0.7,\"snap\":{\"targets\":\"";
        json += below(4) ? "all" : "none";
        json += "\",\"radius\":" + std::to_string(20 + below(100)) + ",\"flick\":";
        json += below(3) ? "true" : "false";
        json += "},\"buttons\":{";
        for (int i = 0, n = below(8); i < n; ++i) { json += i ? ",\"" : "\""; json += name(); json += "\":\"" + deed() + "\""; }
        json += "},\"chords\":{";
        for (int i = 0, n = below(8); i < n; ++i) { json += i ? ",\"" : "\""; json += name(); json += "+"; json += name(); json += "\":\"" + deed() + "\""; }
        ClientGamepad pad;
        pad.configure(Json::parse(json + "}}}"));
        platform::GamepadState state;
        state.connected = true;
        for (int frame = 0; frame < 600; ++frame) {
            std::memcpy(state.prev, state.buttons, sizeof state.buttons);
            if (below(3) == 0) for (int i = 0; i < 3; ++i) { bool& b = state.buttons[below(15)]; b = !b && below(2); }
            if (below(4) == 0) {
                const int axis = below(6);
                float v = float(below(2001)) / 1000 - 1;
                if (below(3) == 0) v = 0;
                state.axes[axis] = axis > 3 ? std::abs(v) : v;
                if (below(3) == 0) state.axes[0] = state.axes[1] = 0;
            }
            if (below(200) == 0) { const float x = float(below(800)); pad.mouseUsed(x, float(below(600))); }
            std::vector<ClientGamepad::Target> targets;
            for (int i = 0, n = below(5); i < n; ++i) { const float x = float(below(800)); targets.push_back({x, float(below(600))}); }
            const auto f = pad.update(state, float(1 + below(40)) / 1000, 800, 600, targets);
            all.u32(pad.active()); all.u32(f.aiming);
            for (float v : {pad.cursorX(), pad.cursorY(), f.originX, f.originY, f.panX, f.panY, f.zoom}) number(v);
            for (const auto& e : f.events) {
                all.u32(uint32_t(e.type)); all.u32(uint32_t(e.key)); all.u32(uint32_t(e.button));
                for (float v : {e.x, e.y, e.wheelY}) number(v);
            }
            for (const auto& a : f.actions) { all.bytes(a.what.data(), a.what.size()); for (float v : {a.x, a.y, a.originX, a.originY}) number(v); }
        }
    }
    const bool ok = all.value() == 0xa1a4d56c3f18b15d;
    std::printf("pad cursor: %016" PRIx64 " %s\n", all.value(), ok ? "ok" : "failed");
    return ok ? 0 : 1;
}
