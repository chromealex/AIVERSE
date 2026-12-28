#pragma once
// The silhouette of what a picture shows, for models from pictures. Written in Fledge (silhouettes.fdg). A mask has one byte
// for each pixel, row after row: 1 inside, 0 outside. For building models, not for the render loop.
#include "Contours.h"
#include <array>

namespace nemi::fledge {

// The median of red, green and blue along the border of a picture with four bytes for each pixel.
std::array<uint8_t, 3> borderColor(std::span<const uint8_t> rgba, int width, int height);

struct MaskView {
    std::span<const uint8_t> pixels;
    int width, height;
};

struct MaskBounds {
    int left, top, right, bottom; // the last column and row belong to it; right is -1 if the mask is empty
    int pixels;                   // inside
    int dropped;                  // with the pieces that are gone
};

// Takes away the pieces that are smaller than the part `least` of all or than 16 pixels, and if `largest` all but the
// largest; then fills holes if asked.
MaskBounds cleanMask(std::span<uint8_t> mask, int width, int height, float least, bool largest, bool fillHoles);

// Closed outlines of this height with x = 0 in the middle and the lowest point at y = 0, y up. `tolerance` in pixels. These
// three need a mask that is not empty.
FlatOutlines outlineMask(const MaskView& mask, float height, float tolerance);

struct ProfilePoint {
    double radius, height;
};

// From the bottom to the top of a body that is turned around the middle of the silhouette, closed at both ends: `samples`
// points and two at each end.
std::vector<ProfilePoint> turnMask(const MaskView& mask, float height, int samples);

// Of `count` rows at equal distances from the bottom up: the pixels from the first to the last that is inside.
std::vector<uint32_t> maskWidths(const MaskView& mask, int count);

} // namespace nemi::fledge
