#pragma once
// The rules of cloth, written in Fledge (cloth.fdg); engine/cloth/Cloth.h is what other code uses. Places and speeds are three numbers.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {
struct ClothLink { uint32_t a, b; float rest, softness; bool over; };
struct ClothTraits {
    int32_t cells, substeps, rounds;
    float width, height, mass, stretch, bend, damping, thickness;
};
struct ClothAir {
    float pull[3], pin[3];
    float floor;
};
std::vector<float> clothPoints(const ClothTraits& traits);
std::vector<ClothLink> clothLinks(const ClothTraits& traits, std::span<const float> rest);
// The memory of one cloth. `before` and `forces` (one of each link) are for the work.
struct ClothMemory {
    std::span<const ClothLink> links;
    std::span<const float> rest;
    std::span<float> place, before, speed, forces;
    std::span<const float> weights;
};
// Returns the square of the highest speed. A capsule is 7 numbers.
float stepCloth(const ClothTraits& traits, const ClothAir& air, std::span<const float> capsules, const ClothMemory& cloth, float seconds);
float clothStretch(std::span<const ClothLink> links, std::span<const float> place);
bool clothHealthy(std::span<const float> place);
} // namespace nemi::fledge
