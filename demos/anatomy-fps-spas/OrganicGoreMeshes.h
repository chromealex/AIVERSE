#pragma once
// Sculpted organic, mechanical, and arachnid gore/damage overlay meshes for Schism.
// All models borrow resident GPU textures from SchismMaterialBank (zero duplicate texture uploads).

#include "Drawn.h"
#include "SchismMaterialBank.h"
#include "engine/render/Model.h"
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct OrganicGoreMeshSet final {
    // Organic VIVID humanoid assets
    std::array<std::unique_ptr<render::Model>, 3> gibModels;
    std::unique_ptr<render::Model> stumpFleshModel;
    std::unique_ptr<render::Model> stumpBoneModel;
    std::unique_ptr<render::Model> exposedRibsModel;
    std::unique_ptr<render::Model> bloodPoolModel;
    std::unique_ptr<render::Model> bulletHoleModel;
    std::unique_ptr<render::Model> exitWoundModel;
    std::unique_ptr<render::Model> cavityPlugModel;
    std::unique_ptr<render::Model> wallBloodBurstModel;
    std::unique_ptr<render::Model> wallBloodStreakModel;

    // Non-humanoid overlays (Combat Mech & 8-Legged Spider)
    std::unique_ptr<render::Model> mechArmorHoleModel;
    std::unique_ptr<render::Model> mechStumpCapModel;
    std::unique_ptr<render::Model> mechOilSplatModel;
    std::unique_ptr<render::Model> spiderIchorStumpModel;
    std::unique_ptr<render::Model> spiderIchorSplatModel;

    void init(gfx::Device& device, const SchismMaterialBank& bank) {
        const auto make = [&](std::string_view name, SchismMaterialId look = SchismMaterialId::OrganicFlesh) {
            std::unique_ptr<render::Model> model = drawn::thing(name, [&](render::Model& m, int id) {
                return bank.bindMaterial(m, static_cast<SchismMaterialId>(id));
            }, static_cast<int>(look)).model;
            drawn::keepApart(*model);
            model->finalize();
            if (!render::uploadModel(device, *model)) model.reset();
            return model;
        };
        stumpFleshModel = make("stump");
        stumpBoneModel = make("stump_bone");
        exposedRibsModel = make("ribs");
        bloodPoolModel = make("splat", SchismMaterialId::BloodPool);
        bulletHoleModel = make("dent", SchismMaterialId::BulletHole);
        exitWoundModel = make("dent", SchismMaterialId::ExitWound);
        cavityPlugModel = make("hollow");
        if (cavityPlugModel) cavityPlugModel->materials[0].doubleSided = true;
        wallBloodBurstModel = make("splat", SchismMaterialId::WallBloodBurst);
        wallBloodStreakModel = make("splat", SchismMaterialId::WallBloodStreak);
        for (std::size_t v = 0; v < gibModels.size(); ++v) gibModels[v] = make("piece_" + std::to_string(v));

        mechArmorHoleModel = make("dent", SchismMaterialId::MechArmorHole);
        mechStumpCapModel = make("machine_stump");
        mechOilSplatModel = make("splat", SchismMaterialId::MechOilSplat);
        spiderIchorStumpModel = make("spider_stump");
        spiderIchorSplatModel = make("splat", SchismMaterialId::SpiderIchorSplat);
    }

    void shutdown(gfx::Device& device) {
        visitModels(*this, [&](std::unique_ptr<render::Model>& m) {
            if (m) {
                render::releaseModel(device, *m);
                m.reset();
            }
        });
    }

    // Collects all resident gore/overlay/decal models for startup pipeline prewarming
    // (`Renderer3D::warmModelPipelinesChecked`) to eliminate mid-combat first-blood hitches.
    void collectWarmupModels(std::vector<const render::Model*>& out) const {
        visitModels(*this, [&](const std::unique_ptr<render::Model>& m) {
            if (m) out.push_back(m.get());
        });
    }

private:
    template <typename Self, typename Fn>
    static void visitModels(Self& self, Fn&& fn) {
        for (auto& g : self.gibModels) fn(g);
        fn(self.stumpFleshModel);
        fn(self.stumpBoneModel);
        fn(self.exposedRibsModel);
        fn(self.bloodPoolModel);
        fn(self.bulletHoleModel);
        fn(self.exitWoundModel);
        fn(self.cavityPlugModel);
        fn(self.wallBloodBurstModel);
        fn(self.wallBloodStreakModel);
        fn(self.mechArmorHoleModel);
        fn(self.mechStumpCapModel);
        fn(self.mechOilSplatModel);
        fn(self.spiderIchorStumpModel);
        fn(self.spiderIchorSplatModel);
    }
};

} // namespace nemi::demo::anatomy_fps
