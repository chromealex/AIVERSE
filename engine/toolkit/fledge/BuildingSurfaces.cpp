// The C++ side of engine/toolkit/BuildingSurfacePattern.h: the pixels come from house_surface.fdg and house_sign.fdg.
#include "engine/toolkit/BuildingSurfacePattern.h"

#include "engine/fledge/Call.h"

#include <algorithm>

namespace nemi::lib::systems {

using namespace nemi::fledge::detail;

namespace {

// The place in the list is the number of the pattern in Fledge, too.
int patternOf(std::string_view name) {
    const auto at = std::find(kBuildingSurfacePatterns.begin(), kBuildingSurfacePatterns.end(), name);
    return at == kBuildingSurfacePatterns.end() ? -1 : int(at - kBuildingSurfacePatterns.begin());
}

} // namespace

bool validBuildingSurfacePattern(std::string_view value) {
    return value.empty() || patternOf(value) >= 0;
}

BuildingSurfacePixels generateBuildingSurface(std::string_view pattern, std::string_view materialName, uint32_t seed, BuildingSurfaceChannel channel, int resolution) {
    BuildingSurfacePixels out;
    const int kind = patternOf(pattern);
    if (kind < 0 || !validBuildingSurfaceResolution(resolution) || size_t(channel) >= kBuildingSurfaceChannels.size()) return out;
    out.width = out.height = resolution;
    out.rgba.resize(size_t(resolution) * size_t(resolution) * 4);
    const ThreadMemory memory;
    nemi_fdg_house_surface(kind, given(materialName), seed, int32_t(channel), resolution, items(std::span(out.rgba)));
    return out;
}

BuildingSurfacePixels generateBuildingSignSurface(std::string_view text, uint32_t seed, BuildingSurfaceChannel channel, int width, int height) {
    BuildingSurfacePixels out;
    out.width = width;
    out.height = height;
    out.rgba.resize(size_t(width) * size_t(height) * 4, 255);
    const ThreadMemory memory;
    nemi_fdg_house_sign(given(text), seed, int32_t(channel), width, height, items(std::span(out.rgba)));
    return out;
}

} // namespace nemi::lib::systems
