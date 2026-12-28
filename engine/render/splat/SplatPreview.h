// CPU preview of a splat cloud (docs/splats.md, stage G5), in engine/fledge/splat_picture.fdg: an orbit view around the cloud's bounds, drawn
// with the CPU reference path (projection + stable sort + gather + rasterizer, the same steps the GPU twin is
// checked against) into top-down RGBA8 over a background colour. Used by the MCP splat_preview operation and
// Studio thumbnails; it is a thin composition of reference code, no new algorithm.
#pragma once
#include "engine/render/splat/SplatCloud.h"

#include <cstdint>
#include <vector>

namespace nemi::render::splat {

struct SplatPreviewView {
    int width = 480, height = 320;
    float yawDeg = 30.0f, pitchDeg = 20.0f;   // orbit around the bounds centre
    float distance = 1.6f;                     // times the bounds radius
    float fovYDeg = 50.0f;
    uint32_t background = 0xff201c18u;         // RGBA8, little endian (R in the low byte)
};

struct SplatPreviewResult {
    std::vector<uint8_t> rgba;   // width * height * 4, top row first
    uint32_t visible = 0;
};

SplatPreviewResult renderSplatPreviewCpu(const SplatCloud& cloud, const SplatPreviewView& v);

} // namespace nemi::render::splat
