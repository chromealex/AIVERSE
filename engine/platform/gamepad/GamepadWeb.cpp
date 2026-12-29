// Web: pads of navigator.getGamepads(), read by Fledge (engine/platform/web/fledge/web/devices.fdg). Pads with the mapping "standard" have the
// layout of W3C (buttons 0..16, axes 0..3), which is that of PadButton / PadAxis.
#include "engine/platform/Gamepad.h"
#include "engine/platform/web/fledge/generated/nemi_web_fdg.h"

namespace nemi::platform::detail {

void pollGamepadBackend(GamepadState (&pads)[kMaxGamepads]) {
    constexpr int kRow = 22;   // whether it is there, 17 buttons, 4 axes
    float raw[kMaxGamepads * kRow] = {};
    nemi_web_fdg_pads({raw, kMaxGamepads * kRow});
    static const PadButton kMap[17] = {PadButton::A, PadButton::B, PadButton::X, PadButton::Y, PadButton::LB, PadButton::RB,
                                       PadButton::Count, PadButton::Count,   // 6, 7: triggers (axes below)
                                       PadButton::Back, PadButton::Start, PadButton::LStick, PadButton::RStick,
                                       PadButton::Up, PadButton::Down, PadButton::Left, PadButton::Right, PadButton::Guide};
    for (int i = 0; i < kMaxGamepads; i++) {
        const float* r = raw + i * kRow;
        GamepadState& p = pads[i];
        p.connected = r[0] > 0.5f;
        if (!p.connected) continue;
        if (p.name.empty()) p.name = "Gamepad";
        for (int b = 0; b < 17; b++) if (kMap[b] != PadButton::Count) p.buttons[int(kMap[b])] = r[1 + b] > 0.5f;
        p.axes[int(PadAxis::LT)] = r[1 + 6];
        p.axes[int(PadAxis::RT)] = r[1 + 7];
        p.axes[int(PadAxis::LX)] = r[18]; p.axes[int(PadAxis::LY)] = r[19];
        p.axes[int(PadAxis::RX)] = r[20]; p.axes[int(PadAxis::RY)] = r[21];
    }
}

} // namespace nemi::platform::detail
