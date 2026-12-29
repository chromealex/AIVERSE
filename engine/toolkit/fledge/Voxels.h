#pragma once
// Worlds of blocks (engine/toolkit/voxel*): making pieces, their light, picture and bytes, fluids and growth, lines and boxes. In Fledge: voxel_maker.fdg,
// voxel_light.fdg, voxel_faces.fdg, voxel_files.fdg, voxel_saves.fdg, voxel_ticks.fdg, voxel_ways.fdg.
#include "engine/core/FixedMath.h"
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

using VoxelBlocks = std::span<uint16_t, 4096>;
using VoxelBytes4096 = std::span<uint8_t, 4096>;

// ---- Making a piece. Rows of numbers in the order of voxel_maker.fdg.
struct VoxelPlan {
    std::vector<int64_t> settings, lands, ores;
};
void makeVoxels(const VoxelPlan& plan, std::array<int32_t, 3> piece, VoxelBlocks blocks);
int32_t voxelHeight(const VoxelPlan& plan, int64_t x, int64_t z);
size_t voxelLand(const VoxelPlan& plan, int64_t x, int64_t z);
bool voxelCave(const VoxelPlan& plan, int64_t x, int64_t y, int64_t z, int64_t ground);
std::string voxelPlanWrong(const VoxelPlan& plan, size_t blocks);
int64_t voxelNoise(int64_t seed, int64_t x, int64_t y, int64_t z, int64_t scale, int64_t salt);

// ---- Light. `find` gives a piece (VoxelChunk) or nothing, `tell` hears which ones have another picture now. Gives how many places were looked at.
struct VoxelLighting {
    std::span<const uint8_t> opacity, emission;
    int32_t highest;
    void* self;
    void* (*find)(void* self, int32_t x, int32_t y, int32_t z);
    bool (*tell)(void* self, int32_t x, int32_t y, int32_t z);
};
size_t lightVoxelPiece(const VoxelLighting& how, int32_t x, int32_t y, int32_t z);
size_t lightVoxelChange(const VoxelLighting& how, int32_t x, int32_t y, int32_t z);

// ---- Picture.
struct VoxelRoom {
    std::span<const uint16_t> blocks;
    std::span<const uint8_t> carried, light;
    std::span<const bool> there;
    std::span<const int32_t> kinds;
    bool merge, shade, smooth, closed;
};
// Vertex: VoxelVertex, 32 bytes.
template <class Vertex> struct VoxelPicture {
    std::array<std::vector<Vertex>, 3> corners;
    std::array<std::vector<uint32_t>, 3> triangles;
};
void voxelPicture(const VoxelRoom& room, void* to, void (*take)(void* to, int layer, const void* corners, size_t count, std::span<const uint32_t> triangles));
std::vector<uint32_t> voxelSorted(const void* corners, size_t count, std::span<const uint32_t> triangles, float x, float y, float z);

// ---- Bytes.
std::vector<uint8_t> packVoxels(std::span<const uint16_t, 4096> blocks, std::span<const uint8_t, 4096> carried, uint32_t version);
std::optional<uint32_t> unpackVoxels(std::span<const uint8_t> bytes, size_t known, VoxelBlocks blocks, VoxelBytes4096 carried);
uint16_t countVoxels(std::span<const uint16_t, 4096> blocks);
std::vector<uint8_t> packVoxelRegion(std::span<const int32_t> places, std::span<const int32_t> ends, std::span<const uint8_t> bytes);
std::optional<std::vector<int32_t>> unpackVoxelRegion(std::span<const uint8_t> bytes, size_t known, size_t most); // x, y, z, first byte, size

// ---- Rows of numbers in a save of a game (voxel_saves.fdg). `shape`: lowest and highest piece, pieces across, number of the last edit.
std::vector<int64_t> packVoxelWorld(std::array<int64_t, 4> shape, std::span<const int32_t> here, std::span<const int32_t> places, std::span<const int32_t> ends,
                                    std::span<const uint8_t> bytes);
// How many pieces were loaded and their places, then of each changed piece its place, the first number of its bytes in `row` and how many bytes.
std::optional<std::vector<int32_t>> unpackVoxelWorld(std::span<const int64_t> row, size_t known, size_t most);
inline void voxelBytes(std::span<const int64_t> row, int32_t first, int32_t size, std::vector<uint8_t>& out) {
    out.resize(size_t(size));
    for (size_t i = 0; i < out.size(); ++i) out[i] = uint8_t(uint64_t(row[size_t(first) + i / 8]) >> (8 * (i % 8)));
}
bool voxelTurnsGood(std::span<const int64_t> row, size_t most);

// ---- What blocks do by themselves.
struct VoxelWork {
    std::span<const int32_t> kinds, meets;
    int32_t fallWait;
    void* self;
    int32_t (*what)(void* self, int32_t x, int32_t y, int32_t z);
    bool (*set)(void* self, int32_t x, int32_t y, int32_t z, int32_t block, int32_t carried);
    bool (*later)(void* self, int32_t x, int32_t y, int32_t z, int32_t ticks);
};
void voxelTurn(const VoxelWork& work, int32_t x, int32_t y, int32_t z);
void voxelNotify(const VoxelWork& work, int32_t x, int32_t y, int32_t z);
void voxelGrow(const VoxelWork& work, int32_t x, int32_t y, int32_t z, uint32_t times, std::array<uint64_t, 2>& chance);

// ---- Lines and boxes.
struct VoxelAsk {
    void* self;
    bool (*fn)(void* self, int32_t x, int32_t y, int32_t z);
};
template <class F> VoxelAsk voxelAsk(F& f) {
    return {&f, [](void* self, int32_t x, int32_t y, int32_t z) { return bool((*static_cast<F*>(self))(x, y, z)); }};
}
struct VoxelMeeting {
    std::array<int32_t, 3> at, before;
    int32_t side;
    Real t;
    bool met;
};
VoxelMeeting voxelLine(const Vec3& from, const Vec3& by, int32_t most, VoxelAsk stops);
bool voxelBlocked(std::span<const Real, 6> box, VoxelAsk solid);
int32_t voxelGo(std::span<Real, 6> box, std::span<Real, 3> by, Real longest, VoxelAsk solid); // bits of the axes that something stopped; 8: too far

} // namespace nemi::fledge
