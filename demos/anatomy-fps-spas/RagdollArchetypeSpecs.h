#pragma once
// Box3D ragdoll part specifications (their numbers are in fledge/doll.fdg) for Schism archetypes
// (VIVID Humanoid, Combat Mech, and 6/8-legged Spider / Quadruped).

#include "Called.h"
#include "SchismPhysicsWorld.h"
#include <nemilib/mechanics/anatomy/Anatomy.h>
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

enum class RagdollShapeKind : uint8_t {
    Capsule = 0,
    Box     = 1,
    Sphere  = 2
};

enum class RagdollJointKind : uint8_t {
    None      = 0,
    Spherical = 1,
    Revolute  = 2,
    Weld      = 3
};

struct RagdollPartSpec {
    int nodeIdx = -1;
    int childHintIdx = -1;
    int parentPart = -1;
    int64_t zoneId = 0;
    RagdollShapeKind shapeKind = RagdollShapeKind::Capsule;
    RagdollJointKind jointKind = RagdollJointKind::Spherical;
    float fallbackLen = 0.25f;
    float radius = 0.08f;
    render::float3 boxHalfExtents{0.15f, 0.15f, 0.15f};
    render::float3 hingeAxisLocal{1.0f, 0.0f, 0.0f};
    float coneOrUpperLimit = 0.90f;
    float twistOrLowerLimit = 0.40f;
    float massDensity = 1000.0f;
    float massOverrideKg = 0.0f;
    float linearDamping = 0.65f;
    float angularDamping = 2.60f;
    float springHertz = 1.8f;
    float springDamping = 0.85f;
    float motorMaxTorque = 0.0f;
    SchismPhysicsMaterial material = SchismPhysicsMaterial::Organic;
};

struct SpiderRagdollLegChainDesc {
    int hipNode = -1;
    int kneeNode = -1;
    int footNode = -1;
    int64_t zoneId = 0;
};

// The parts of fledge/doll.fdg on the nodes of a model.
struct RagdollArchetypeSpecs final {
    static std::vector<RagdollPartSpec> build(const render::Model& model, const char* who) {
        constexpr std::size_t kWidth = 18;
        const std::vector<std::string> names = called::lines(nemi_anatomy_doll_joints(called::given(who)));
        const fl_arr_f32 rows = nemi_anatomy_doll(called::given(who));
        std::vector<RagdollPartSpec> parts(static_cast<std::size_t>(rows.len) / kWidth);
        for (std::size_t i = 0; i < parts.size(); ++i) {
            const float* row = rows.ptr + i * kWidth;
            RagdollPartSpec& part = parts[i];
            part.nodeIdx = called::findNode(model, names[i * 2]);
            part.childHintIdx = i * 2 + 1 < names.size() ? called::findNode(model, names[i * 2 + 1]) : -1;
            part.parentPart = static_cast<int>(row[0]);
            part.zoneId = static_cast<int64_t>(row[1]);
            part.shapeKind = static_cast<RagdollShapeKind>(static_cast<int>(row[2]));
            part.jointKind = static_cast<RagdollJointKind>(static_cast<int>(row[3]));
            part.fallbackLen = row[4];
            part.radius = row[5];
            part.boxHalfExtents = called::vec(row + 6);
            part.coneOrUpperLimit = row[9];
            part.twistOrLowerLimit = row[10];
            part.massDensity = row[11];
            part.massOverrideKg = row[12];
            part.linearDamping = row[13];
            part.angularDamping = row[14];
            part.springHertz = row[15];
            part.springDamping = row[16];
            part.motorMaxTorque = row[17];
        }
        return parts;
    }

    static std::vector<RagdollPartSpec> buildHumanoid(const render::Model& model) { return build(model, "person"); }

    static std::vector<RagdollPartSpec> buildCombatMech(const render::Model& model, const lib::mechanics::AnatomyProfileDef& profile) {
        std::vector<RagdollPartSpec> parts = build(model, "machine");
        if (parts[0].nodeIdx < 0) return {};
        std::erase_if(parts, [](const RagdollPartSpec& part) { return part.nodeIdx < 0; }); // all hang on the first
        for (RagdollPartSpec& part : parts) {
            part.material = SchismPhysicsMaterial::Metal;
            const auto it = profile.zones.find(part.zoneId);
            if (it != profile.zones.end() && it->second.massMilli > 0) {
                part.massOverrideKg = std::clamp(static_cast<float>(it->second.massMilli) * 0.001f, 5.0f, 2500.0f);
            }
        }
        return parts;
    }

    // From explicit leg chains, so for any naming.
    static std::vector<RagdollPartSpec> buildSpider(const render::Model& model, const std::vector<SpiderRagdollLegChainDesc>& legChains,
                                                    int64_t bodyZoneId = 1) {
        const std::vector<RagdollPartSpec> made = build(model, "spider");
        std::vector<RagdollPartSpec> parts{made[0]};
        if (parts[0].nodeIdx < 0 && !model.nodes.empty()) parts[0].nodeIdx = 0;
        parts[0].zoneId = bodyZoneId;
        for (const auto& chain : legChains) {
            if (chain.hipNode < 0 || chain.kneeNode < 0) continue;
            const int upper = static_cast<int>(parts.size());
            for (int k = 0; k < 2; ++k) {
                RagdollPartSpec& part = parts.emplace_back(made[static_cast<std::size_t>(k + 1)]);
                part.nodeIdx = k == 0 ? chain.hipNode : chain.kneeNode;
                part.childHintIdx = k == 0 ? chain.kneeNode : chain.footNode;
                part.parentPart = k == 0 ? 0 : upper;
                part.zoneId = chain.zoneId;
            }
        }
        for (RagdollPartSpec& part : parts) part.material = SchismPhysicsMaterial::Chitin;
        return parts;
    }
};

} // namespace nemi::demo::anatomy_fps
