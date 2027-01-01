// Nemi XR · in-world UI panels (roadmap xr-ar, stage X6).
//
//  * Scene (ECS): a panel is an Entity with Transform (centre, yaw) + XrWorldPanel (size in metres, pitch, pixel
//    size and density of its UI document, which interactions it accepts). Saved and edited like any component.
//  * Presentation (client): XrWorldUiDriver points at panels with each hand's aim ray (pinch or trigger through the
//    UiSelectLeft / UiSelectRight actions of the XR.UI context) or touches them with the index fingertip (poke),
//    and produces ordinary platform::Event pointer events in the panel's logical points. The game forwards them to
//    the panel's UiLayer::handleEvent(), so widgets, focus and text input behave exactly as on a screen; there is
//    no second UI system. The driver activates the XR.UI InputFlow context only while a ray is on a panel, keeps
//    a pressed pointer captured by its panel, and reports per hand whether it points at UI (so grab and teleport
//    can stand down), the hit point for drawing a laser and cursor, and hover/press edges for a vibration tick.
// Coordinates: Nemi right-handed, +Y up, metres. A panel's face looks along its local +Z (towards a viewer
// standing in front of it); pitch tilts the face upward, in turns.
//
// GPU-TWIN: exempt — a handful of panels × two hands of ray/plane tests per frame; control code.
// The numbers and the state machine of the hands are in Fledge: engine/fledge/xr_panel.fdg.
#pragma once

#include "engine/core/ECS.h"
#include "engine/core/Fixed.h"
#include "engine/platform/Platform.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/sim/CommonComponents.h"

#include <array>
#include <cmath>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::xr {

using lib::gameplay::enhanced::XrVec3;

// ---- Scene component ------------------------------------------------------------------------------------
struct XrWorldPanel {
    Real width = Real::fromRatio(6, 10), height = Real::fromRatio(4, 10);  // metres
    Real pitch{};                       // turns, positive tilts the face upward
    std::int32_t pixelWidth = 1200, pixelHeight = 800;  // UI target size (UiLayer::setViewport)
    Real density = Real::fromInt(2);    // pixels per logical point (UiLayer::setViewport)
    bool ray = true, poke = true;       // accepted interactions
    std::string document;               // UI document shown on the panel (game content path)
    bool operator==(const XrWorldPanel&) const = default;
};

// Presentation snapshot of one panel in world space.
struct XrPanelFrame {
    Entity entity = kNullEntity;
    XrVec3 centre{}, right{1, 0, 0}, up{0, 1, 0}, normal{0, 0, 1};
    float halfWidth = 0.3f, halfHeight = 0.2f;
    float logicalWidth = 600, logicalHeight = 400;  // pixel size / density
    bool ray = true, poke = true;
};

XrPanelFrame panelFrame(Entity e, const Transform& t, const XrWorldPanel& p);

// All panels in the world, for this frame (call after interpolation if panels move).
std::vector<XrPanelFrame> collectXrPanels(World& world);

struct XrPanelHit {
    Entity panel = kNullEntity;
    float distance = 0;   // along the ray (ray hits) or signed depth in front of the face (poke)
    float u = 0, v = 0;   // 0..1 from the top-left corner
    float x = 0, y = 0;   // logical points for platform::Event
    XrVec3 point{};
    bool inside = false;
};

// Ray against the panel plane, front face only. With `clampToPanel` (captured pointer) a hit outside the rectangle
// is still returned with inside = false and clamped coordinates.
std::optional<XrPanelHit> rayPanel(const XrPanelFrame& f, XrVec3 origin, XrVec3 dir, float maxDistance,
                                   bool clampToPanel = false);

// Fingertip against the panel: distance = signed depth in front of the face (negative = pushed through).
XrPanelHit pokePanel(const XrPanelFrame& f, XrVec3 tip);

// ---- Presentation driver --------------------------------------------------------------------------------
struct XrUiEvent {
    Entity panel = kNullEntity;
    platform::Event event;
};

enum class XrUiMode : std::int32_t { None, Ray, Poke };

struct XrWorldUiDriverOptions {
    std::string context = "XR.UI";
    int contextPriority = 10;
    std::array<std::string, 2> selectActions{"UiSelectLeft", "UiSelectRight"};
    float maxRayDistance = 5.0f;
    float pokeHover = 0.05f;      // fingertip closer than this in front of a panel → poke mode
    float pokePress = 0.0f;       // touching the face presses
    float pokeRelease = 0.012f;   // back out this far to release (hysteresis)
    float pokeBehind = 0.04f;     // deeper than this behind the face no longer counts as a touch
};

class XrWorldUiDriver {
public:
    explicit XrWorldUiDriver(XrWorldUiDriverOptions options = {}) : options_(std::move(options)) {}

    // Once per frame after InputFlow::update(). `aims` are world aim poses (XrRigDriver::worldPose), `tips` world
    // index fingertip poses (invalid when the hand is not tracked). The driver may activate/deactivate the XR.UI
    // context on `input`; the select action is read from the state InputFlow produced this frame.
    std::vector<XrUiEvent> update(lib::gameplay::enhanced::InputFlow& input,
                                  const std::array<lib::gameplay::enhanced::XrPose, 2>& aims,
                                  const std::array<lib::gameplay::enhanced::XrPose, 2>& tips,
                                  std::span<const XrPanelFrame> panels);

    // Focus or tracking lost, or the UI closed: release everything and clear hover.
    std::vector<XrUiEvent> cancel(lib::gameplay::enhanced::InputFlow& input);

    bool pointing(lib::gameplay::enhanced::XrHand h) const { return hands_[std::size_t(h)].mode != XrUiMode::None; }
    XrUiMode mode(lib::gameplay::enhanced::XrHand h) const { return hands_[std::size_t(h)].mode; }
    bool pressed(lib::gameplay::enhanced::XrHand h) const { return hands_[std::size_t(h)].pressed; }
    const XrPanelHit& hit(lib::gameplay::enhanced::XrHand h) const { return hands_[std::size_t(h)].hit; }  // laser end, cursor
    bool hoverEntered(lib::gameplay::enhanced::XrHand h) const { return hands_[std::size_t(h)].hoverEdge; }
    bool pressedThisFrame(lib::gameplay::enhanced::XrHand h) const { return hands_[std::size_t(h)].pressEdge; }

private:
    struct Hand {
        Entity panel = kNullEntity;
        XrUiMode mode = XrUiMode::None;
        XrPanelHit hit{};
        bool pressed = false, hoverEdge = false, pressEdge = false;
    };

    XrWorldUiDriverOptions options_;
    std::array<Hand, 2> hands_{};
};

} // namespace nemi::xr
