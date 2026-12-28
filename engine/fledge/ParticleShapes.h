#pragma once
// Forms and pictures of particles that need no file, over fx_shapes.fdg.
#include <cstdint>
#include <string_view>
#include <vector>

namespace nemi::fledge {
struct ParticleShape {
    std::vector<float> vertices; // eight for each: place, normal, place in the picture
    std::vector<uint32_t> corners;
};
ParticleShape particleShape(std::string_view name); // cube, sphere, capsule, cylinder, plane, quad; empty for another name

constexpr int kParticlePicture = 64; // pixels of a side
std::vector<uint8_t> particlePictures(); // soft, spark, ring and smoke side by side, RGBA
} // namespace nemi::fledge
