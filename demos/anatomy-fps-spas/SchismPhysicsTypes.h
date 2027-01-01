#pragma once
// Shared Box3D collision categories, physics materials, shard descriptors, and math/OBB
// cooking helpers for Schism. Included by SchismShardPhysicsPool.h and SchismPhysicsWorld.h.

#include "SofArenaLevel.h"
#include "engine/fledge/Breaking.h"
#include <box3d/box3d.h>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace nemi::demo::anatomy_fps {

enum SchismCollisionCategory : uint64_t {
    kCatArenaStatic = 1ull << 0,
    kCatRagdoll     = 1ull << 1,
    kCatHeavyDebris = 1ull << 2,
    kCatLightShards = 1ull << 3,
    kCatAllDynamic  = kCatRagdoll | kCatHeavyDebris | kCatLightShards,
    kCatAllRayQuery = kCatArenaStatic | kCatRagdoll | kCatHeavyDebris | kCatLightShards
};

enum class SchismPhysicsMaterial : uint8_t {
    Organic  = 0,
    Glass    = 1,
    Concrete = 2,
    Metal    = 3,
    Chitin   = 4
};

struct SchismMaterialProps {
    float density = 1000.0f;
    float friction = 0.72f;
    float restitution = 0.06f;
    float linearDamping = 0.40f;
    float angularDamping = 1.20f;
    bool lightShardCategory = false;
};

inline constexpr SchismMaterialProps schismMaterialProps(SchismPhysicsMaterial mat) noexcept {
    switch (mat) {
        case SchismPhysicsMaterial::Glass:
            return {2500.0f, 0.35f, 0.22f, 0.12f, 0.28f, true};
        case SchismPhysicsMaterial::Concrete:
            return {2300.0f, 0.80f, 0.05f, 0.24f, 0.65f, false};
        case SchismPhysicsMaterial::Metal:
            return {7800.0f, 0.55f, 0.15f, 0.18f, 0.45f, false};
        case SchismPhysicsMaterial::Chitin:
            return {1350.0f, 0.62f, 0.12f, 0.30f, 0.85f, false};
        case SchismPhysicsMaterial::Organic:
        default:
            return {1000.0f, 0.72f, 0.06f, 0.45f, 1.40f, false};
    }
}

struct SchismShardRaycastHit {
    bool hit = false;
    float distance = 0.0f;
    render::float3 point{};
    render::float3 normal{0.0f, 1.0f, 0.0f};
    uint32_t shardId = 0;
    uint32_t userTag = 0;
    b3BodyId body{};
    SchismPhysicsMaterial material = SchismPhysicsMaterial::Organic;
};

struct DynamicShardDesc {
    render::float3 position{};
    render::quat rotation{};
    render::float3 halfExtents{0.05f, 0.05f, 0.05f};
    render::float3 linearVelocity{};
    render::float3 angularVelocity{};
    const render::float3* hullPoints = nullptr;
    int hullPointCount = 0;
    float capsuleLength = 0.0f;
    float capsuleRadius = 0.0f;
    float massOverrideKg = 0.0f;
    SchismPhysicsMaterial material = SchismPhysicsMaterial::Concrete;
    bool forceLightCategory = false;
    bool highSpeedBullet = false;
    uint32_t userTag = 0;
};

// Shared Box3D math, OBB conversion, mass scaling, and userData tag helpers.
struct SchismPhysicsUtil final {
    static constexpr float kMinHalfExtent = 0.015f;
    static constexpr uint32_t kTagStaticProp   = 1u;
    static constexpr uint32_t kTagDynamicShard = 2u;
    static constexpr uint32_t kTagKindShift = 28u;
    static constexpr uint32_t kTagKindMask  = 0xFu;
    static constexpr uint32_t kTagIdMask    = 0x0FFFFFFFu;

    struct CookedPieceFrame {
        render::float3 scaledHalfExtents{};
        render::quat worldRotation{};
        float uniformScale = 1.0f;
    };

    static b3Vec3 toB3Vec(render::float3 v) noexcept { return {v.x, v.y, v.z}; }
    static render::float3 fromB3Vec(b3Vec3 v) noexcept { return {v.x, v.y, v.z}; }

    static b3Quat toB3Quat(render::quat q) noexcept {
        const render::quat n = render::qnormalize(q);
        return {{n.x, n.y, n.z}, n.w};
    }

    static render::quat fromB3Quat(b3Quat q) noexcept {
        return render::qnormalize({q.v.x, q.v.y, q.v.z, q.s});
    }

    static render::quat qconjugate(render::quat q) noexcept {
        return {-q.x, -q.y, -q.z, q.w};
    }

    static void* packTag(uint32_t kind, uint32_t id) noexcept {
        const uintptr_t packed =
            (static_cast<uintptr_t>(kind & kTagKindMask) << kTagKindShift) |
            static_cast<uintptr_t>(id & kTagIdMask);
        return reinterpret_cast<void*>(packed);
    }

    static uint32_t unpackKind(void* p) noexcept {
        return static_cast<uint32_t>((reinterpret_cast<uintptr_t>(p) >> kTagKindShift) & kTagKindMask);
    }

    static uint32_t unpackId(void* p) noexcept {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p) & kTagIdMask);
    }

    static void rescaleBodyMass(b3BodyId body, float targetMassKg) noexcept {
        if (targetMassKg <= 0.0f || !std::isfinite(targetMassKg)) {
            return;
        }
        b3MassData md = b3Body_GetMassData(body);
        if (md.mass <= 1e-5f) {
            return;
        }
        const float r = targetMassKg / md.mass;
        md.mass = targetMassKg;
        md.inertia.cx = {md.inertia.cx.x * r, md.inertia.cx.y * r, md.inertia.cx.z * r};
        md.inertia.cy = {md.inertia.cy.x * r, md.inertia.cy.y * r, md.inertia.cy.z * r};
        md.inertia.cz = {md.inertia.cz.x * r, md.inertia.cz.y * r, md.inertia.cz.z * r};
        b3Body_SetMassData(body, md);
    }

    // The box of a piece as a body: it turns with the prop.
    static CookedPieceFrame cookPieceFrame(const fledge::BreakPiece& piece, const render::mat4& propWorld) noexcept {
        using namespace render;
        const float3 x = propWorld.transformDir({1.0f, 0.0f, 0.0f});
        const float3 y = propWorld.transformDir({0.0f, 1.0f, 0.0f});
        const float3 z = propWorld.transformDir({0.0f, 0.0f, 1.0f});
        CookedPieceFrame out;
        out.uniformScale = std::max(1e-4f, (length(x) + length(y) + length(z)) * (1.0f / 3.0f));

        const float3 ax0 = normalize(x);
        const float3 ax2 = normalize(cross(ax0, y));
        const float3 ax1 = cross(ax2, ax0);
        mat4 rotM = mat4::identity();
        rotM.m[0] = ax0.x; rotM.m[1] = ax0.y; rotM.m[2] = ax0.z;
        rotM.m[4] = ax1.x; rotM.m[5] = ax1.y; rotM.m[6] = ax1.z;
        rotM.m[8] = ax2.x; rotM.m[9] = ax2.y; rotM.m[10] = ax2.z;
        out.worldRotation = qnormalize(rotationOf(rotM));

        const auto half = [&](int k) {
            return std::max(kMinHalfExtent, (piece.high[k] - piece.low[k]) * 0.5f * out.uniformScale);
        };
        out.scaledHalfExtents = {half(0), half(1), half(2)};
        return out;
    }
};

} // namespace nemi::demo::anatomy_fps
