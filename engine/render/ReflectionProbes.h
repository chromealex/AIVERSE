// Local reflection probes with box projection (any game, any scene).
// A probe is a capture point inside an axis-aligned box (a room, a hall, a corridor). Renderer3D
// bakes it once (load / rebakeReflectionProbes()): six 90-degree faces from `position`, prefiltered on
// the GPU into the same GGX layout as the global environment atlas (EnvironmentIbl.h bands 0..3,
// 128x64 lat-long, 1-texel gutters), one 130x264 tile per probe in a shared RGBA16F atlas.
// Glossy model pixels inside a box take their environment specular from the probe: the reflected ray
// (wpos, R) is intersected with the box and the probe is sampled in the direction hit - position,
// so a floor reflects the walls of its own hall instead of the sky. Diffuse ambient stays global
// (baked GI / light grid own it). Outside every box the shader takes the old global path unchanged.
// Everything here is GPU-free (engine/fledge/mirror_rooms.fdg, unit-tested in tests/render/reflection_probes.cpp); the passes are
// in Renderer3DProbes.cpp and the shader side in ReflectionProbeShaders.h.
#pragma once
#include "Math3D.h"
#include "../data/Json.h"
#include <algorithm>
#include <array>
#include <functional>
#include <string>
#include <vector>

namespace nemi::render {

struct ReflectionProbe {
    std::string id;
    float3 position{0, 0, 0};        // capture point (inside the box)
    float3 boxMin{-1, -1, -1};       // projection / influence box (world, axis aligned)
    float3 boxMax{1, 1, 1};
    float blendDistance = 0.5f;      // fade-out width outside the box faces (m); 0 = hard edge
    int resolution = 128;            // cube face size of the capture (px), 16..512
    float intensity = 1.0f;          // radiance multiplier, 0..8
    bool enabled = true;
};

struct ReflectionProbeStats {
    int probes = 0;          // accepted by setReflectionProbes
    int baked = 0;           // probes with a valid atlas tile
    int pending = 0;         // waiting for a bake
    int active = 0;          // bound to the model shaders this frame (<= kMaxActive)
    int bakedThisFrame = 0;
    int bakes = 0;           // total probe bakes since setReflectionProbes
    float lastBakeMs = 0;    // CPU time of the last frame that baked
    int atlasWidth = 0, atlasHeight = 0;
    std::string error;       // last failure (allocation, shader), empty when fine
};

namespace reflection_probe {

// One row of tiles: 15 x 130 = 1950 px fits the GLES 3 minimum texture size (2048), and every tile
// spans the full atlas height, so the prefilter pass needs only an x offset (no backend-dependent
// vertical viewport orientation).
inline constexpr int kMaxProbes = 15;          // per scene
inline constexpr int kMaxActive = 8;           // per frame, per pixel loop bound
inline constexpr int kAtlasColumns = kMaxProbes;
inline constexpr int kTileWidth = 130;         // 128 + 2 gutter columns (EnvironmentIbl bandWidth)
inline constexpr int kBandHeight = 66;         // 64 + 2 gutter rows (EnvironmentIbl bandHeight)
inline constexpr int kBands = 4;               // GGX roughness 0, 1/3, 2/3, 1 (diffuse band 4 stays global)
inline constexpr int kTileHeight = kBandHeight * kBands;   // 264
inline constexpr int kUniformVec4 = 1 + 3 * kMaxActive;    // header + 3 vec4 per active probe

inline int atlasColumns(int probes) { return std::clamp(probes, 1, kAtlasColumns); }
inline int atlasRows(int probes) { return std::max(1, (std::max(probes, 1) + kAtlasColumns - 1) / kAtlasColumns); }
inline int atlasWidth(int probes) { return atlasColumns(probes) * kTileWidth; }
inline int atlasHeight(int probes) { return atlasRows(probes) * kTileHeight; }
// Tile origin (texel column, row in sampled texture space, row 0 = v 0) of probe tile `tile`.
inline void tileOrigin(int tile, int columns, int& x, int& y) { x = (tile % columns) * kTileWidth; y = (tile / columns) * kTileHeight; }

float volume(const ReflectionProbe& p);
bool contains(const ReflectionProbe& p, float3 x);
// Influence of the probe at x: 1 inside the box (a floor or wall lying on a box face included), fading
// to 0 at blendDistance outside it (door openings, the next room). Same as reflectionProbeWeight()
// in the shaders.
float weight(const ReflectionProbe& p, float3 x);
// Box-projected lookup direction for a ray from x (inside the box) along unit R: the far
// intersection with the box, seen from the capture point. Rough lobes lean back towards R
// (alpha = rough^2), as the projection only holds for a mirror ray. Same as the shaders.
float3 boxProject(const ReflectionProbe& p, float3 x, float3 R, float rough = 0.f);

// Front-to-back blend of the active probes at x (they are ordered smallest box first, so a
// nested room wins over the hall around it): probe i gets w_i * (1 - sum of the earlier weights).
struct Blend {
    std::array<int, kMaxActive> index{};
    std::array<float, kMaxActive> weight{};
    int count = 0;
    float total = 0;          // 0 = global environment only, 1 = probes only
};
Blend blendAt(const std::vector<ReflectionProbe>& probes, const std::vector<int>& active, float3 x);

// The probes bound this frame: enabled, baked, box visible (predicate), the kMaxActive nearest to
// the camera; returned smallest box first (blend priority), ties by index. Deterministic.
std::vector<int> selectActive(const std::vector<ReflectionProbe>& probes, const std::vector<uint8_t>& baked, float3 camera,
                              const std::function<bool(const ReflectionProbe&)>& visible);

// Shader constants (U1 tail of the model shaders, ReflectionProbeShaders.h):
// [0] = (active count, atlas columns, 1 / atlas width, 1 / atlas height)
// probe k: [1+3k] = (boxMin, intensity), [2+3k] = (boxMax, blendDistance), [3+3k] = (position, atlas tile)
void packUniforms(const std::vector<ReflectionProbe>& probes, const std::vector<int>& active, const std::vector<int>& tiles, int atlasProbes,
                  float out[kUniformVec4 * 4]);

// Validation shared by the JSON parser and Renderer3D::setReflectionProbes. Empty = valid.
std::string validate(const ReflectionProbe& p);

// JSON: [{ "id", "position": [x,y,z] (default: box centre), "boxMin": [x,y,z], "boxMax": [x,y,z],
//          "blendDistance", "resolution", "intensity", "enabled" }]  (map or recipe "reflectionProbes")
std::vector<ReflectionProbe> parse(const Json& j);
Json toJson(const std::vector<ReflectionProbe>& probes);

} // namespace reflection_probe
} // namespace nemi::render
