// Nemi InputFlow · XR simulator. Keyboard and mouse drive a virtual headset, two controllers or two tracked
// hands, so XR games, Studio and agents run and test without a headset (InputFlow Stage 68).
//
// The simulator owns its own InputFlow and "XR.Simulator" context (rebindable like any asset); the host forwards
// raw keyboard/mouse into simulator.input() through the usual InputFlowAdapter. step() reads the simulator's
// actions and returns an XrFrame that the host submits to the game's XrInput exactly as an OpenXR or WebXR host
// would. Hand mode builds full 26-joint skeletons, so the gesture recogniser is exercised end to end.
// Presentation-only; nothing here touches ECS. The rules are Fledge: engine/fledge/sim_headset.fdg, and the keys
// are in engine/fledge/input_presets.fdg.
//
// GPU-TWIN: exempt — builds at most 2 × 26 joint poses per frame for testing; control code.
#pragma once

#include "input/InputFlowCore.h"
#include "input/XrInput.h"

#include <array>
#include <cstdint>

namespace nemi::platform {

struct XrSimulatorOptions {
    float eyeHeight = 1.6f;          // metres above the tracking origin
    float moveSpeed = 1.5f;          // head translation, m/s
    float handSpeed = 0.6f;          // hand translation relative to the head, m/s
    float lookRadiansPerPixel = 0.003f;
};

class XrSimulator {
public:
    enum class ActiveHand : std::uint8_t { Left, Right, Both };

    explicit XrSimulator(XrSimulatorOptions options = {});

    // The default, rebindable layout. WASD/QE move the head, right mouse + drag looks, IJKL/UO move the active
    // hand, Tab switches left → right → both, H toggles controllers ↔ tracked hands, left mouse = trigger /
    // pinch, middle mouse or G = grip / grab, P = point, Z/X = primary/secondary, M = menu, arrows = thumbstick.
    static lib::gameplay::inputflow::MappingContext defaultContext();

    lib::gameplay::inputflow::InputFlow& input() { return flow_; }
    void setHandMode(bool trackedHands) { state_.bare = trackedHands; }
    bool handMode() const { return state_.bare; }
    void setActiveHand(ActiveHand h) { state_.active = std::int32_t(h); }
    ActiveHand activeHand() const { return ActiveHand(state_.active); }
    void setHead(lib::gameplay::inputflow::XrVec3 position, float yaw, float pitch) { state_.head = position; state_.yaw = yaw; state_.pitch = pitch; }
    // Focus loss on the simulator's window: release everything it holds.
    void focusLost() { flow_.cancelAll(); }

    lib::gameplay::inputflow::XrFrame step(float dt);

    // A plausible 26-joint hand at `grip` (palm), for tests and the simulator. pinch/grab/point in 0..1.
    static lib::gameplay::inputflow::XrHandSkeleton syntheticHand(const lib::gameplay::inputflow::XrPose& palm,
                                                                  bool right, float pinch, float grab, float point);

    // SimHeadset of engine/fledge/sim_headset.fdg.
    struct State {
        double time = 0;
        lib::gameplay::inputflow::XrVec3 head{};
        std::array<lib::gameplay::inputflow::XrVec3, 2> hands{};   // from where they rest
        float yaw = 0, pitch = 0;
        std::int32_t active = std::int32_t(ActiveHand::Right);
        bool bare = false;
    };

private:
    XrSimulatorOptions options_;
    lib::gameplay::inputflow::InputFlow flow_;
    State state_{};
};

} // namespace nemi::platform
