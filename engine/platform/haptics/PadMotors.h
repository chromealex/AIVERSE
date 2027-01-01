// The motors of gamepads as devices of the haptics system. Only for the files of Linux and Windows.
#pragma once
#include "engine/platform/Gamepad.h"
#include "engine/platform/Haptics.h"
#include "engine/system/fledge/Glue.h"

namespace nemi::platform::haptics::detail {

// `has` says whether the pad in a place has motors.
template <class Has>
int padDevices(DeviceInfo* out, int max, Has&& has) {
    int n = 0;
    for (int i = 0; i < kMaxGamepadDevices && n < max; ++i) {
        if (!has(i)) continue;
        DeviceInfo& d = out[n++];
        d.index = i;
        d.kind = DeviceKind::Gamepad;
        d.name = platform::gamepad(i).name;
        d.dualMotor = d.amplitude = true;
    }
    return n;
}

} // namespace nemi::platform::haptics::detail
