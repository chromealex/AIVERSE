// Local reflection probes with box projection (any game, any scene).
// A probe is a capture point inside an axis-aligned box (a room, a hall, a corridor). Renderer3D
// bakes it once (load / rebakeReflectionProbes()): six 90-degree faces from `position`, prefiltered on
// the GPU into the same GGX layout as the global environment atlas (EnvironmentIbl.h bands 0..3,
// 128x64 lat-long, 1-texel gutters), one 130x264 tile per probe in a shared RGBA16F atlas.
// Glossy model pixels inside a box take their environment specular from the probe: the reflected ray
// (wpos, R) is intersected with the box and the probe is sampled in the direction hit - position,
// so a floor reflects the walls of its own hall instead of the sky. Diffuse ambient stays global
// (baked GI / light grid own it). Outside every box the shader takes the old global path unchanged.
// Everything here is GPU-free (unit-tested in tests/render/reflection_probes.cpp); the passes are
// in Renderer3DProbes.cpp and the shader side in ReflectionProbeShaders.h.
#pragma once
#include "Math3D.h"
#include "../data/Json.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace aiverse::render {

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

inline float volume(const ReflectionProbe& p) {
    const float3 e = p.boxMax - p.boxMin;
    return std::max(e.x, 0.f) * std::max(e.y, 0.f) * std::max(e.z, 0.f);
}
inline bool contains(const ReflectionProbe& p, float3 x) {
    return x.x >= p.boxMin.x && x.y >= p.boxMin.y && x.z >= p.boxMin.z &&
           x.x <= p.boxMax.x && x.y <= p.boxMax.y && x.z <= p.boxMax.z;
}
// Influence of the probe at x: 1 inside the box (a floor or wall lying on a box face included), fading
// to 0 at blendDistance outside it (door openings, the next room). Same as reflectionProbeWeight()
// in the shaders.
inline float weight(const ReflectionProbe& p, float3 x) {
    const float3 o{std::max(std::max(p.boxMin.x - x.x, x.x - p.boxMax.x), 0.f),
                   std::max(std::max(p.boxMin.y - x.y, x.y - p.boxMax.y), 0.f),
                   std::max(std::max(p.boxMin.z - x.z, x.z - p.boxMax.z), 0.f)};
    const float d = length(o);
    if (d <= 0.f) return 1.f;
    if (p.blendDistance <= 0.f) return 0.f;
    return std::clamp(1.f - d / p.blendDistance, 0.f, 1.f);
}
// Box-projected lookup direction for a ray from x (inside the box) along unit R: the far
// intersection with the box, seen from the capture point. Rough lobes lean back towards R
// (alpha = rough^2), as the projection only holds for a mirror ray. Same as the shaders.
inline float3 boxProject(const ReflectionProbe& p, float3 x, float3 R, float rough = 0.f) {
    auto safe = [](float v) { return std::fabs(v) < 1e-6f ? (v < 0.f ? -1e-6f : 1e-6f) : v; };
    const float3 inv{1.f / safe(R.x), 1.f / safe(R.y), 1.f / safe(R.z)};
    const float3 hi = p.boxMax - x, lo = p.boxMin - x;
    const float3 t1{hi.x * inv.x, hi.y * inv.y, hi.z * inv.z}, t2{lo.x * inv.x, lo.y * inv.y, lo.z * inv.z};
    const float3 tf = max3(t1, t2);
    const float t = std::max(std::min(std::min(tf.x, tf.y), tf.z), 0.f);
    float3 d = x + R * t - p.position;
    const float len = length(d);
    d = len > 1e-5f ? d * (1.f / len) : R;
    const float a = std::clamp(rough, 0.f, 1.f);
    const float3 m = d + (R - d) * (a * a);
    const float ml = length(m);
    return ml > 1e-6f ? m * (1.f / ml) : R;
}

// Front-to-back blend of the active probes at x (they are ordered smallest box first, so a
// nested room wins over the hall around it): probe i gets w_i * (1 - sum of the earlier weights).
struct Blend {
    std::array<int, kMaxActive> index{};
    std::array<float, kMaxActive> weight{};
    int count = 0;
    float total = 0;          // 0 = global environment only, 1 = probes only
};
inline Blend blendAt(const std::vector<ReflectionProbe>& probes, const std::vector<int>& active, float3 x) {
    Blend b;
    for (int i : active) {
        if (b.count >= kMaxActive || b.total >= 1.f) break;
        if (i < 0 || size_t(i) >= probes.size()) continue;
        const float w = weight(probes[size_t(i)], x) * (1.f - b.total);
        if (w <= 0.f) continue;
        b.index[size_t(b.count)] = i;
        b.weight[size_t(b.count)] = w;
        ++b.count;
        b.total += w;
    }
    return b;
}

// Distance from x to the box (0 inside).
inline float distanceTo(const ReflectionProbe& p, float3 x) {
    const float3 c = min3(max3(x, p.boxMin), p.boxMax);
    return length(x - c);
}
// The probes bound this frame: enabled, baked, box visible (predicate), the kMaxActive nearest to
// the camera; returned smallest box first (blend priority), ties by index. Deterministic.
inline std::vector<int> selectActive(const std::vector<ReflectionProbe>& probes, const std::vector<uint8_t>& baked,
                                     float3 camera, const std::function<bool(const ReflectionProbe&)>& visible) {
    std::vector<int> candidates;
    for (size_t i = 0; i < probes.size(); ++i) {
        if (!probes[i].enabled || i >= baked.size() || !baked[i]) continue;
        if (visible && !visible(probes[i])) continue;
        candidates.push_back(int(i));
    }
    std::stable_sort(candidates.begin(), candidates.end(), [&](int a, int b) {
        return distanceTo(probes[size_t(a)], camera) < distanceTo(probes[size_t(b)], camera);
    });
    if (candidates.size() > size_t(kMaxActive)) candidates.resize(size_t(kMaxActive));
    std::stable_sort(candidates.begin(), candidates.end(), [&](int a, int b) {
        const float va = volume(probes[size_t(a)]), vb = volume(probes[size_t(b)]);
        return va != vb ? va < vb : a < b;
    });
    return candidates;
}

// Shader constants (U1 tail of the model shaders, ReflectionProbeShaders.h):
// [0] = (active count, atlas columns, 1 / atlas width, 1 / atlas height)
// probe k: [1+3k] = (boxMin, intensity), [2+3k] = (boxMax, blendDistance), [3+3k] = (position, atlas tile)
inline void packUniforms(const std::vector<ReflectionProbe>& probes, const std::vector<int>& active,
                         const std::vector<int>& tiles, int atlasProbes, float out[kUniformVec4 * 4]) {
    std::fill(out, out + kUniformVec4 * 4, 0.f);
    int n = 0;
    for (int i : active) {
        if (n >= kMaxActive || i < 0 || size_t(i) >= probes.size() || size_t(i) >= tiles.size()) continue;
        const ReflectionProbe& p = probes[size_t(i)];
        float* v = out + 4 * (1 + 3 * n);
        v[0] = p.boxMin.x; v[1] = p.boxMin.y; v[2] = p.boxMin.z; v[3] = p.intensity;
        v[4] = p.boxMax.x; v[5] = p.boxMax.y; v[6] = p.boxMax.z; v[7] = p.blendDistance;
        v[8] = p.position.x; v[9] = p.position.y; v[10] = p.position.z; v[11] = float(tiles[size_t(i)]);
        ++n;
    }
    out[0] = float(n);
    out[1] = float(atlasColumns(atlasProbes));
    out[2] = 1.f / float(atlasWidth(atlasProbes));
    out[3] = 1.f / float(atlasHeight(atlasProbes));
}

// Validation shared by the JSON parser and Renderer3D::setReflectionProbes. Empty = valid.
inline std::string validate(const ReflectionProbe& p) {
    auto finite3 = [](float3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); };
    if (!finite3(p.position) || !finite3(p.boxMin) || !finite3(p.boxMax)) return "position/box not finite";
    const float3 e = p.boxMax - p.boxMin;
    if (!(e.x >= 0.05f && e.y >= 0.05f && e.z >= 0.05f)) return "boxMax must exceed boxMin by >= 0.05 m on every axis";
    if (e.x > 1e5f || e.y > 1e5f || e.z > 1e5f) return "box larger than 100 km";
    if (!contains(p, p.position)) return "position must lie inside the box";
    if (!std::isfinite(p.blendDistance) || p.blendDistance < 0.f || p.blendDistance > 10.f)
        return "blendDistance must be 0..10 m";
    if (p.resolution < 16 || p.resolution > 512) return "resolution must be 16..512";
    if (!std::isfinite(p.intensity) || p.intensity < 0.f || p.intensity > 8.f) return "intensity must be 0..8";
    return {};
}

// JSON: [{ "id", "position": [x,y,z] (default: box centre), "boxMin": [x,y,z], "boxMax": [x,y,z],
//          "blendDistance", "resolution", "intensity", "enabled" }]  (map or recipe "reflectionProbes")
inline std::vector<ReflectionProbe> parse(const Json& j) {
    std::vector<ReflectionProbe> out;
    if (j.isNull()) return out;
    if (!j.isArray()) throw std::runtime_error("reflectionProbes: expected an array");
    if (j.size() > size_t(kMaxProbes))
        throw std::runtime_error("reflectionProbes: at most " + std::to_string(kMaxProbes) + " probes");
    const auto vec3 = [](const Json& v, const std::string& key) {
        if (!v.isArray() || v.size() != 3) throw std::runtime_error("reflectionProbes." + key + ": expected [x,y,z]");
        for (size_t k = 0; k < 3; ++k)
            if (!v[k].isNumber()) throw std::runtime_error("reflectionProbes." + key + ": expected numbers");
        return float3{float(v[0].toDouble()), float(v[1].toDouble()), float(v[2].toDouble())};
    };
    const auto number = [](const Json& o, const char* key, double def) {
        if (!o.has(key)) return def;
        if (!o[key].isNumber()) throw std::runtime_error(std::string("reflectionProbes.") + key + ": expected a number");
        return o[key].toDouble(def);
    };
    for (size_t i = 0; i < j.size(); ++i) {
        const Json& o = j[i];
        const std::string at = "reflectionProbes[" + std::to_string(i) + "]";
        if (!o.isObject()) throw std::runtime_error(at + ": expected an object");
        static const char* known[] = {"id", "position", "boxMin", "boxMax", "blendDistance", "resolution", "intensity", "enabled"};
        for (const auto& [k, v] : o.members())
            if (std::none_of(std::begin(known), std::end(known), [&](const char* n) { return k == n; }))
                throw std::runtime_error("reflectionProbes: unknown key '" + k + "'");
        if (!o.has("boxMin") || !o.has("boxMax")) throw std::runtime_error(at + ": boxMin and boxMax are required");
        ReflectionProbe p;
        p.id = o.getStr("id", "probe" + std::to_string(i));
        p.boxMin = vec3(o["boxMin"], "boxMin");
        p.boxMax = vec3(o["boxMax"], "boxMax");
        p.position = o.has("position") ? vec3(o["position"], "position") : (p.boxMin + p.boxMax) * 0.5f;
        p.blendDistance = float(number(o, "blendDistance", p.blendDistance));
        const double res = number(o, "resolution", p.resolution);
        if (res != std::floor(res)) throw std::runtime_error(at + ".resolution: expected an integer");
        p.resolution = int(std::clamp(res, -1.0, 1e6));
        p.intensity = float(number(o, "intensity", p.intensity));
        if (o.has("enabled") && o["enabled"].type() != Json::Type::Bool)
            throw std::runtime_error(at + ".enabled: expected true/false");
        p.enabled = o.getBool("enabled", true);
        if (auto issue = validate(p); !issue.empty()) throw std::runtime_error(at + " '" + p.id + "': " + issue);
        for (const auto& q : out)
            if (q.id == p.id) throw std::runtime_error(at + ": duplicate id '" + p.id + "'");
        out.push_back(p);
    }
    return out;
}

inline Json toJson(const std::vector<ReflectionProbe>& probes) {
    Json a = Json::array();
    auto vec = [](float3 v) {
        Json r = Json::array();
        r.push(Json::number(double(v.x), 4)); r.push(Json::number(double(v.y), 4)); r.push(Json::number(double(v.z), 4));
        return r;
    };
    for (const auto& p : probes) {
        Json o = Json::object();
        o.set("id", Json::string(p.id));
        o.set("position", vec(p.position));
        o.set("boxMin", vec(p.boxMin));
        o.set("boxMax", vec(p.boxMax));
        o.set("blendDistance", Json::number(double(p.blendDistance), 4));
        o.set("resolution", Json::number(int64_t(p.resolution)));
        o.set("intensity", Json::number(double(p.intensity), 4));
        o.set("enabled", Json::fromBool(p.enabled));
        a.push(std::move(o));
    }
    return a;
}

} // namespace reflection_probe
} // namespace aiverse::render
