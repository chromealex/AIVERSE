#pragma once
// The Combat Mech and the 8-legged spider of fledge/models.fdg with what their anatomy needs to know of their nodes.

#include "Drawn.h"
#include "SchismMaterialBank.h"
#include "engine/render/Model.h"
#include <array>
#include <cstdint>
#include <map>
#include <memory>
#include <utility>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct MechRigBundle final {
    std::unique_ptr<render::Model> model;
    std::map<int64_t, std::vector<int>> zoneRenderNodes; // All nodes belonging to zoneId
    std::map<int64_t, std::vector<int>> zoneArmorNodes;  // Outer armor shell nodes hidden when Armor breaks
    std::map<int64_t, int> zoneAnchorNode;               // Primary rigid transform node per zoneId
    int reactorMaterialIndex = -1;

    void releaseGpu(gfx::Device& device) {
        if (model) {
            render::releaseModel(device, *model);
            model.reset();
        }
    }
};

struct SpiderLegChainNodes final {
    int64_t zoneId = 0;
    int hipNode = -1;
    int kneeNode = -1;
    int footNode = -1;
    render::float3 home{};
    render::float3 pole{};
};

struct SpiderRigBundle final {
    std::unique_ptr<render::Model> model;
    int bodyNode = -1;
    int abdomenNode = -1;
    std::array<SpiderLegChainNodes, 8> legChains{};
    std::map<int64_t, std::vector<int>> zoneRenderNodes;
    std::map<int64_t, int> zoneAnchorNode;

    void releaseGpu(gfx::Device& device) {
        if (model) {
            render::releaseModel(device, *model);
            model.reset();
        }
    }
};

struct ArchetypeRigBuilders final {
    // Zones as in examples/libraries/mechanics/anatomy/combat_mech.json: 1 chassis, 2 reactor_core, 3 cannon_arm_l, 4 missile_pod_r,
    // 5 strut_leg_l, 6 strut_leg_r. Each has nodes of its frame and of the armour that comes off.
    static MechRigBundle buildCombatMech(gfx::Device& device, const SchismMaterialBank& bank) {
        MechRigBundle out;
        drawn::Thing made = drawn::thing("machine", [&](render::Model& m, int look) {
            const int at = bank.bindMaterial(m, static_cast<SchismMaterialId>(look));
            if (look == static_cast<int>(SchismMaterialId::MechReactorCore)) out.reactorMaterialIndex = at;
            return at;
        });
        collectZones(made, out.zoneAnchorNode, out.zoneRenderNodes);
        for (std::size_t i = 0; i < made.nodes.size(); ++i) {
            if (made.nodes[i].cover) out.zoneArmorNodes[made.nodes[i].zone].push_back(static_cast<int>(i));
        }
        out.model = upload(device, std::move(made.model));
        return out.model ? std::move(out) : MechRigBundle{};
    }

    // Zones as in spider_arachnid.json: 1 body, 2 abdomen, 3..10 the legs. engine/render/SurfaceLocomotion.h moves hip, knee and foot.
    static SpiderRigBundle buildArachnidSpider(gfx::Device& device, const SchismMaterialBank& bank) {
        SpiderRigBundle out;
        drawn::Thing made = drawn::thing("spider", [&](render::Model& m, int look) {
            return bank.bindMaterial(m, static_cast<SchismMaterialId>(look));
        });
        collectZones(made, out.zoneAnchorNode, out.zoneRenderNodes);
        out.bodyNode = out.zoneAnchorNode[1];
        out.abdomenNode = out.zoneAnchorNode[2];
        for (std::size_t i = 0; i < out.legChains.size(); ++i) {
            SpiderLegChainNodes& chain = out.legChains[i];
            chain.zoneId = static_cast<int64_t>(3 + i);
            const std::vector<int>& leg = out.zoneRenderNodes[chain.zoneId];
            chain.hipNode = leg[0];
            chain.kneeNode = leg[1];
            chain.footNode = leg[2];
            const float side = i < 4 ? 1.0f : -1.0f;
            const float z = made.model->nodes[static_cast<std::size_t>(chain.hipNode)].t.z * 1.12f;
            chain.home = {side * 0.74f, -0.48f, z};
            chain.pole = {side * 0.52f, 0.34f, z};
        }
        out.model = upload(device, std::move(made.model));
        return out.model ? std::move(out) : SpiderRigBundle{};
    }

    // Stays when the pane in it breaks.
    static std::unique_ptr<render::Model> buildGlassPaneFrameModel(gfx::Device& device, const SchismMaterialBank& bank) {
        return upload(device, drawn::thing("pane_frame", [&](render::Model& m, int look) {
            return bank.bindMaterial(m, static_cast<SchismMaterialId>(look));
        }).model);
    }

private:
    // The first node of a zone carries it.
    static void collectZones(const drawn::Thing& made, std::map<int64_t, int>& anchors, std::map<int64_t, std::vector<int>>& nodes) {
        for (std::size_t i = 0; i < made.nodes.size(); ++i) {
            anchors.try_emplace(made.nodes[i].zone, static_cast<int>(i));
            nodes[made.nodes[i].zone].push_back(static_cast<int>(i));
        }
    }

    static std::unique_ptr<render::Model> upload(gfx::Device& device, std::unique_ptr<render::Model> model) {
        drawn::keepApart(*model);
        model->finalize();
        if (!render::uploadModel(device, *model)) model.reset();
        return model;
    }
};

} // namespace nemi::demo::anatomy_fps
