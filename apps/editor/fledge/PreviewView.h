#pragma once
// The window of Studio that shows one model, over preview_view.fdg: a click or a drag, and the ways of its camera.
#include "engine/spatial/FloatVector.h"
#include <cstdint>

namespace nemi::fledge {
// What stays between two samples of the input.
struct PreviewHand {
    double travel = 0, touchTravel = 0; // of this press in pixels, not above 5
    int32_t held = 0, armed = 0;        // a button is down; its release would be a click
    int32_t touched = 0, several = 0, touchArmed = 0;
};
struct PreviewPress {
    render::float2 motion{}, touchMotion{};
    int32_t left = 0, middle = 0, right = 0, shift = 0;
    int32_t starts = 0, ends = 0; // of a click
    int32_t finger0 = 0, finger1 = 0;
    int32_t touchStarts = 0, touchEnds = 0;
};
struct PreviewAct {
    PreviewHand hand;
    int32_t picks = 0, drags = 0, touchDrags = 0;
};
PreviewAct previewPress(const PreviewHand& before, const PreviewPress& press);

struct PreviewView {
    double x, y, z, distance, yaw, pitch; // looks at the point; angles in degrees
};
struct PreviewWay {
    double seconds = 0, height = 1;          // since the last sample; of the window in pixels
    render::float2 look{}, orbit{}, pan{};   // in pixels
    render::float3 move{};                   // to the right, up and ahead, not longer than 1
    float zoom = 0;
    int32_t quick = 0;
};
PreviewView previewMoved(const PreviewView& view, const PreviewWay& way);
} // namespace nemi::fledge
