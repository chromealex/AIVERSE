// Nemi XR · OpenXR suggested bindings (roadmap xr-ar, stage X2).
//
// One table maps every supported OpenXR interaction profile onto the canonical InputFlow XR controls
// (engine/platform/input/XrInput.h). The OpenXR host creates one action per OpenXrAction with /user/hand/left
// and /user/hand/right subaction paths and suggests these bindings; profiles whose extension is not enabled,
// or that the runtime rejects, are skipped one by one. Data only: no OpenXR headers, testable anywhere.
// Paths follow the OpenXR 1.0 specification, section "Interaction Profile Paths". The table itself is
// engine/fledge/xr_runtime.fdg; OpenXrBindings.cpp reads it once.
//
// GPU-TWIN: exempt — static data table read once per session.
#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

namespace nemi::xr {

enum class OpenXrActionKind : std::uint8_t { Float, Boolean, Vector2, Pose, Haptic };

// One OpenXR action per canonical control family. Float actions also accept boolean inputs (0/1) per the spec.
enum class OpenXrAction : std::uint8_t {
    Trigger, Grip, Thumbstick, Trackpad,
    Primary, Secondary, Menu, ThumbstickClick, TrackpadClick,
    TriggerTouch, ThumbstickTouch, PrimaryTouch, SecondaryTouch, ThumbrestTouch, TrackpadTouch,
    Pinch, Grasp,  // XR_EXT_hand_interaction analog values
    GripPose, AimPose, Haptic,
    Count
};

struct OpenXrActionInfo { std::string_view name, localized; OpenXrActionKind kind; };
std::span<const OpenXrActionInfo> openXrActions();  // in the order of OpenXrAction

enum OpenXrHandMask : std::uint8_t { kLeftHand = 1, kRightHand = 2, kBothHands = 3 };

struct OpenXrBinding {
    OpenXrAction action;
    std::uint8_t hands;          // OpenXrHandMask
    std::string_view component;  // appended to /user/hand/<left|right>
};

struct OpenXrProfile {
    std::string_view path;       // /interaction_profiles/...
    std::string_view extension;  // empty = core OpenXR 1.0
    std::span<const OpenXrBinding> bindings;
};

// Order matters only for readability; the runtime picks the profile that matches the connected device.
std::span<const OpenXrProfile> openXrProfiles();

// Extensions the host enables when the runtime offers them (all optional).
std::span<const std::string_view> openXrInputExtensions();

// The state of all actions of one hand, two numbers for each (the second is y of a Vector2), as buttons and axes of XrInput.h.
void openXrPad(std::span<const float, 2 * std::size_t(OpenXrAction::Count)> values, std::span<float> buttons, std::span<float> axes);

// A vibration as the runtime takes it: nanoseconds, or -1 for its shortest pulse, and 0 Hz for its own pitch.
struct OpenXrBuzz { std::int64_t nanoseconds; float amplitude, frequencyHz; };
OpenXrBuzz openXrBuzz(float amplitude, float seconds, float frequencyHz);

} // namespace nemi::xr
