#pragma once
// PRISMA volume/profile resolver. No RHI, no games, no ECS dependency.
// Coordinates use the rendering world's float3 (never simulation Fixed).
#include "PrismaData.h"
#include "Math3D.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace nemi::render {

enum class PrismaVolumeShape { Global, Sphere, Box };

// ECS/native projects may store these values in their own components.
// No game-specific entity, actor or camera class is required.
struct PrismaVolumeEffectMask {
    PrismaType type = PrismaType::ColorGrade;
    std::vector<uint8_t> numeric; // flattened catalog params, 1 = explicitly authored
    bool enabled = false, minQuality = false, text = false, graph = false;
};

struct PrismaVolume {
    std::string id;            // optional stable name for map overrides
    bool overrideEnabled = false; // partial profiles must not reset camera HDR/enable
    bool overrideHdr = false;
    PrismaVolumeShape shape = PrismaVolumeShape::Global;
    float3 center{};
    float3 halfExtents{1, 1, 1};   // axis-aligned local extent for Box
    float radius = 1;             // Sphere radius, metres/world units
    float blendDistance = 0;      // outside-border falloff in world units
    float weight = 1;             // user weight, clamped [0,1]
    int priority = 0;             // ascending order, later higher priority wins
    uint32_t layerMask = 0xffffffffu;
    bool enabled = true;
    PrismaSettings profile;
    std::vector<PrismaVolumeEffectMask> effectMasks; // empty => native C++ full-profile behavior
};

// Deterministic: priority-ascending, insertion order for equal priorities.
// A volume influences a camera INSIDE its shape and fades linearly OUTSIDE
// its boundary over blendDistance. No temporal state; replay-safe for fixed input.
class PrismaVolumeStack {
public:
    std::vector<PrismaVolume> volumes;

    static float influence(const PrismaVolume& v, float3 camera, uint32_t cameraMask = 0xffffffffu);
    // HDR, chain enabled, LUT paths, graphs and boolean settings are discrete: the incoming value counts from an influence of 0.5.
    PrismaSettings resolve(const PrismaSettings& base, float3 camera, uint32_t cameraMask = 0xffffffffu) const;
};

} // namespace nemi::render
