#pragma once
// Portable deterministic CPU PBR surface textures for the building style
// grammar. No renderer, platform IO, game or GPU dependency. A project
// texture GUID always overrides the corresponding procedural channel.
// The patterns are in Fledge: engine/fledge/house_surface.fdg, house_sign.fdg.
#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace nemi::lib::systems {
enum class BuildingSurfaceChannel : uint8_t {
    BaseColor, MetallicRoughness, Normal, Occlusion
};
inline constexpr std::array<BuildingSurfaceChannel,4> kBuildingSurfaceChannels{
    BuildingSurfaceChannel::BaseColor, BuildingSurfaceChannel::MetallicRoughness,
    BuildingSurfaceChannel::Normal, BuildingSurfaceChannel::Occlusion
};
struct BuildingSurfacePixels {
    int width=128,height=128;
    std::vector<uint8_t> rgba;
};
inline constexpr std::array<std::string_view,19> kBuildingSurfacePatterns{
    "stone","brick","wood","metal","concrete","ceramic","fabric","organic",
    "rust","coral","glass","soil","paint","circuit","ice","basalt",
    "shingles","plaster","corrugated"
};
bool validBuildingSurfacePattern(std::string_view value); // or none
inline bool validBuildingSurfaceResolution(int size){return size==128||size==256||size==512;}
// Pixels of a pattern that repeats without a seam, the same on every machine. Empty when an argument is wrong.
BuildingSurfacePixels generateBuildingSurface(
    std::string_view pattern,std::string_view materialName,
    uint32_t seed,BuildingSurfaceChannel channel,int resolution=128);
// The board of a sign: 5x7 letters (Latin, Cyrillic, digits) without a font file.
BuildingSurfacePixels generateBuildingSignSurface(
    std::string_view text,uint32_t seed,BuildingSurfaceChannel channel,int width=512,int height=128);
} // namespace nemi::lib::systems
