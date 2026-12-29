#include "engine/platform/Gamepad.h"
#include "engine/platform/Haptics.h"
#include <cstdio>
#include <cstring>
#include <chrono>
using namespace nemi::platform;
static GamepadState pads[kMaxGamepads];
namespace nemi::platform { const GamepadState& gamepad(int i) { return pads[i]; } }
#ifdef OUTER
#include "engine/system/fledge/Memory.h"
#endif
int main() {
#ifdef OUTER
    const nemi::native::Memory outer;
#endif
    setvbuf(stdout, nullptr, _IONBF, 0);
    const auto& b = haptics::detail::platformBackend(); printf("%s\n", std::string(b.name).c_str());
    for (int k = 0; k < 160; ++k) {
        detail::pollGamepadBackend(pads);
        for (int i = 0; i < 4; ++i) { printf("%d %d '%s'", i, pads[i].connected, pads[i].name.c_str()); for (bool x : pads[i].buttons) printf(" %d", x); for (float x : pads[i].axes) printf(" %a", double(x)); printf("\n"); }
        haptics::DeviceInfo d[8]; const int n = b.devices(d, k % 5 == 0 ? 1 : 8); for (int i = 0; i < n; ++i) printf("dev %d %s %d %d %d\n", d[i].index, d[i].name.c_str(), int(d[i].kind), d[i].dualMotor, d[i].amplitude);
        const float v[] = {0, 0.1f, 0.5f, 1, 2, -1}; b.motors(k % 6 - 1, v[k % 6], v[(k / 6) % 6]); if (k % 9 == 0) b.stop(0);
    }
    for (int r = 0; r < 3; ++r) { const auto t = std::chrono::steady_clock::now(); for (int i = 0; i < 20000; ++i) detail::pollGamepadBackend(pads); fprintf(stderr, "# poll %.0f ns\n", std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count() / 20000); }
}
