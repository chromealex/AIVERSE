#pragma once
// Bone-anchored PBR wound patch, recessed cavity pocket, upright torso ribcage,
// and limb fracture bone-splinter overlay renderer for VividWoundDeformer. How they lie on the wound: `marks` in fledge/wounds.fdg.

#include "Called.h"
#include "VividEnemyTypes.h"
#include "engine/render/Renderer3D.h"
#include <nemilib/mechanics/anatomy/Anatomy.h>
#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct VividWoundOverlayRenderer final {
    static render::mat4 computeAnchorSkinTransform(const render::Model& model,
                                                   const std::vector<render::mat4>& facePose,
                                                   const render::mat4& modelWorld,
                                                   int anchorNodeIdx) noexcept {
        if (anchorNodeIdx < 0) {
            return modelWorld;
        }
        const auto idx = static_cast<std::size_t>(anchorNodeIdx);
        if (idx >= facePose.size() || idx >= model.bindWorld.size()) {
            return modelWorld;
        }
        return modelWorld * facePose[idx] * model.bindWorld[idx].inverse();
    }

    static void drawPatch(render::Renderer3D& renderer,
                          const ActiveWoundPatch& patch,
                          const render::mat4& skinXf,
                          const EnemyOverlayMeshes& overlays) {
        // what lies there: a hollow with ribs or a broken bone in it, or a mark
        std::array<const render::Model*, 3> models{};
        std::size_t count = 0;
        int what = 0;
        const auto add = [&](const render::Model* model, int bit) {
            models[count++] = model;
            what |= bit;
        };
        if (patch.isCavity && overlays.cavityPlugModel) {
            add(overlays.cavityPlugModel, 1);
            if (patch.zoneId == 3 && !patch.isExit && overlays.exposedRibsModel) add(overlays.exposedRibsModel, 2);
            if (patch.isFracture && patch.zoneId >= 5 && overlays.stumpBoneModel) add(overlays.stumpBoneModel, 4);
        } else {
            add(patch.isExit && overlays.exitWoundModel ? overlays.exitWoundModel : overlays.bulletHoleModel, 0);
        }
        if (!models[0]) return;

        const render::float3 at = skinXf.transformPoint(patch.bindLocalPos);
        const render::float3 normal = skinXf.transformDir(patch.bindLocalNormal);
        const render::float3 up = skinXf.transformDir({0.0f, 1.0f, 0.0f});
        const render::float3 ahead = skinXf.transformDir({0.0f, 0.0f, 1.0f});
        const fl_arr_f32 made = nemi_anatomy_on_wound(at.x, at.y, at.z, normal.x, normal.y, normal.z, up.x, up.y, up.z,
                                                      ahead.x, ahead.y, ahead.z, patch.radiusMeters, what);
        for (std::size_t i = 0; i < count; ++i) {
            render::ModelDraw draw;
            draw.model = models[i];
            std::copy_n(made.ptr + i * 16, 16, draw.world.m);
            renderer.drawModel(draw);
        }
    }

    static void drawAllPatches(render::Renderer3D& renderer,
                               const std::vector<ActiveWoundPatch>& patches,
                               const VividModelBundle& bundle,
                               const lib::mechanics::AnatomyBodyState& anatomy,
                               const std::vector<render::mat4>& facePose,
                               const render::mat4& modelWorld,
                               const EnemyOverlayMeshes& overlays) {
        using namespace render;
        if (patches.empty() || !bundle.asset.head) {
            return;
        }
        const auto& model = *bundle.asset.head;
        for (const auto& patch : patches) {
            const auto stIt = anatomy.zones.find(patch.zoneId);
            if (stIt == anatomy.zones.end() || !stIt->second.isAlive()) {
                continue;
            }
            const mat4 skinXf = computeAnchorSkinTransform(
                model, facePose, modelWorld, patch.anchorNodeIdx);
            drawPatch(renderer, patch, skinXf, overlays);
        }
    }
};

} // namespace nemi::demo::anatomy_fps
