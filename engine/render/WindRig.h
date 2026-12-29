// Nemi hierarchical wind masks (2026-11-21).
//
// How strongly each part of an object sways is described by MASKS: small 1D
// curves along a part (0 = attachment, 1 = tip). Parts form a HIERARCHY (trunk
// -> branch -> twig -> leaf, or mast -> flag, pole -> cable ...). A child part
// moves rigidly with its parent at its attachment point and adds its own
// masked bend on top, so a branch sways with the trunk and whips on its own.
//
// Reuse, from cheap to free:
//   * WindMaskLibrary  - named curves, deduplicated by baked content. One GPU
//                        atlas (WindMaskAtlas) for the whole game; every rig
//                        and every object references masks by index.
//   * WindProfile      - per-hierarchy-level defaults (mask, stiffness, flex):
//                        one profile serves a whole species / object class.
//   * WindRig          - per PROTOTYPE mesh (all instances share it); nodes
//                        only store geometry + optional overrides.
// GPU cost: 16 bytes per rig node (+4 header), 4 bytes per vertex (the vertex
// colour: node index 16 bit, leaf flutter 8 bit, legacy weight 8 bit).
// Masks: 32 samples = 32 bytes each, shared by everything.
//
// This header is pure CPU (no RHI): authoring, baking, packing and the exact
// reference evaluation that the GLSL/MSL in WindRigShader.h mirrors. The work is
// done in Fledge: engine/fledge/wind_rig.fdg and wind_settings.fdg.
// Presentation only: never feed into authoritative simulation.
#pragma once
#include "engine/data/Json.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::render::wind {

inline constexpr int kMaskSamples = 32;          // per mask, uint8
inline constexpr int kMaskTexels = kMaskSamples / 4;
inline constexpr int kTextureWidth = 64;         // texels per row (atlas and rig)
inline constexpr int kMaxLevels = 4;             // hierarchy depth evaluated per vertex
inline constexpr int kMaxMasks = 256;
inline constexpr uint32_t kMaxNodes = 65534;
inline constexpr uint16_t kNoNode = 0xffff;

struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float f) { return {a.x * f, a.y * f, a.z * f}; }
inline float length(V3 a) { return std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z); }

// ------------------------------------------------------------------ masks

using MaskSamples = std::array<uint8_t, kMaskSamples>;

// Piecewise-linear curve through (t, value) points, t and value in [0,1].
MaskSamples bakeMaskCurve(const std::vector<std::pair<float, float>>& points);
float sampleMask(const MaskSamples& m, float t);

// Named, content-deduplicated masks. Index 0 is always "rigid" (all zero).
class WindMaskLibrary {
public:
    WindMaskLibrary();

    // Returns the index of an identical existing mask when one exists, so
    // "trunk" and a project's "pine_trunk" with the same curve share a row.
    uint8_t add(const std::string& name, const MaskSamples& samples);
    uint8_t addCurve(const std::string& name, const std::vector<std::pair<float, float>>& points) {
        return add(name, bakeMaskCurve(points));
    }
    std::optional<uint8_t> find(const std::string& name) const {
        auto it = byName_.find(name);
        if (it == byName_.end()) return std::nullopt;
        return it->second;
    }
    uint8_t require(const std::string& name) const;
    const MaskSamples& mask(uint8_t index) const;
    // The samples of all masks, one after the other.
    const std::vector<MaskSamples>& masks() const { return masks_; }
    size_t size() const { return masks_.size(); }
    size_t names() const { return byName_.size(); }
    std::vector<std::pair<std::string, uint8_t>> namedMasks() const {
        return {byName_.begin(), byName_.end()};
    }
    uint64_t revision() const { return revision_; }

    // {"masks": {"name": [[t, v], ...], ...}}  (project file wind/masks.json)
    void loadJson(const Json& j) { loadText(j.dump(-1)); }
    void loadText(const std::string& json);

    // Atlas bytes: RGBA8, width 64 texels, 8 texels (32 samples) per mask.
    void packAtlas(std::vector<uint8_t>& rgba, int& width, int& height) const;

private:
    std::vector<MaskSamples> masks_;
    std::map<std::string, uint8_t> byName_;
    uint64_t revision_ = 0;
};

// --------------------------------------------------------------- profiles

struct WindLevel {
    std::string mask = "linear";
    float stiffness = 0.5f;   // 0 = slow, soft;   1 = fast, stiff (frequency)
    float flex = 1.0f;        // amplitude multiplier 0..2
};

// Per hierarchy level defaults (level 0 = root part). Shared by every rig of
// a species / class; nodes override only what differs.
struct WindProfile {
    std::vector<WindLevel> levels{{"trunk", 0.85f, 0.35f}, {"branch", 0.55f, 0.75f},
                                  {"twig", 0.35f, 1.1f}, {"leaf", 0.2f, 1.3f}};
    float leafFlutter = 1.0f;  // multiplier of per-vertex flutter weight
    const WindLevel& level(int depth) const { return levels.at(size_t(std::clamp(depth, 0, int(levels.size()) - 1))); }
    // {"levels":[{"mask":"trunk","stiffness":0.85,"flex":0.35},...],"leafFlutter":1}
    static WindProfile fromJson(const Json& j);
};

// ------------------------------------------------------------------- rigs

struct WindNodeDesc {
    int parent = -1;                  // index into the builder's nodes
    V3 pivot, tip;                    // object space metres: attachment and tip
    std::string mask;                 // empty = profile level default
    std::optional<float> stiffness, flex;
};

struct WindNode {
    V3 pivot, axis{0, 1, 0};
    float length = 1;
    float stiffness = 0.5f, flex = 1, phase = 0;
    uint16_t parent = kNoNode;
    uint8_t mask = 0, depth = 0;
};

struct WindRig {
    std::vector<WindNode> nodes;
    int unitExponent = 10;            // pivot unit = 2^(unitExponent-20) m
    float unitMetres() const { return std::ldexp(1.f, unitExponent - 20); }
};

// Resolve descriptors against a profile and library. Nodes must be listed
// parents first. Depth >= kMaxLevels is clamped: deeper parts inherit the
// motion of their 4-level chain (bounded GPU loop).
WindRig buildWindRig(const std::vector<WindNodeDesc>& desc, const WindProfile& profile,
                     const WindMaskLibrary& masks, uint64_t seed = 1);

// ------------------------------------------------------------- packing

// Rig texture: RGBA8, width 64. Texel 0 header, node i at texels 1+4i..4+4i.
//   H : R,G node count (u16) | B unit exponent | A version (1)
//   N0: pivot.x (s16 R lo G hi) | pivot.y (s16 B lo A hi)
//   N1: pivot.z (s16)           | length (u16, units)
//   N2: axis octahedral u, v    | parent (u16, 0xffff root)
//   N3: mask | stiffness | phase | flex/2
void packWindRig(const WindRig& rig, std::vector<uint8_t>& rgba, int& width, int& height);

// Inverse of packWindRig (quantized values). For tools, debug views and
// tests; the GPU reads the same bytes.
WindRig decodeWindRig(const std::vector<uint8_t>& rgba, int width);

// Per-vertex payload, written into ModelVertex::color (RGBA8).
//   R,G node index (u16) | B leaf flutter 0..255 | A legacy sway weight
// The material must ignore vertex colours (Material::vertexColors=false).
uint32_t encodeWindVertex(uint16_t node, float flutter, float legacyWeight);

// Per-draw input, identical to the existing canopy convention (I.anim):
// object-local wind displacement (metres at full weight) x/z, phase, gust.
struct WindDrawParams { float windX = 0, windZ = 0, phase = 0, gust = 0; };

// ------------------------------------------------- reference evaluation
// Decodes the PACKED bytes exactly like the shader (WindRigShader.h).
class PackedWindRig {
public:
    PackedWindRig(const std::vector<uint8_t>& rig, int /*rigWidth*/,
                  const std::vector<uint8_t>& atlas, int /*atlasWidth*/)
        : rig_(rig), atlas_(atlas) {}

    // Returns the object-space offset of a vertex.
    V3 offset(V3 p, V3 normal, uint32_t vertexColor, const WindDrawParams& w) const;

private:
    const std::vector<uint8_t>& rig_;
    const std::vector<uint8_t>& atlas_;
};

// Content key so identical rigs share one GPU texture.
uint64_t windTextureKey(const std::vector<uint8_t>& rgba);

} // namespace nemi::render::wind
