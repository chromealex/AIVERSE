#pragma once
// Colours of a virtual texture for tests: the program `colours` of engine/render/shaders/page_probe.fdg.
#include "engine/render/shaders/generated/page_probe.h"
#include <cstddef>

namespace nemi::test {

struct PageColours {
    float at[4][4] = {};  // for the four columns of the picture: uv, layer, level
    float how[4] = {};    // rim; 0 one level, 1 between levels, 2 along the pixel; levels; the most places along it
    float modes[4] = {};  // beyond the edges in x and y; the bias of the level
    float steps[4] = {};  // of uv to the next pixel in x and in y
    float other[4] = {};  // where no page is
    float texels[4] = {}; // of the whole texture
    void everywhere(float u, float v, float layer, float level) {
        for (auto& one : at) one[0] = u, one[1] = v, one[2] = layer, one[3] = level;
    }
};
static_assert(sizeof(PageColours) == 9 * 16);

} // namespace nemi::test
