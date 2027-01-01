#pragma once
// The weapons of the armory, from fledge/models.fdg: [1] carbine, [2]/[3] SPAS-12, [4] M67 grenade, [5] plasma cutter; or a shotgun
// from a GLB file.

#include "Drawn.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct ExternalWeaponOverride {
    std::unique_ptr<render::Model> model;
    render::mat4 normalizeXf = render::mat4::identity();
    render::float3 muzzleLocal{0.0f, 0.03f, -0.42f};
};

struct Spas12RigModel {
    std::unique_ptr<render::Model> model;
    int receiverNode = 0;
    int forendNode = 1;
    int boltNode = 2;
    int buckShellNode = 3;
    int slugShellNode = 4;
    render::float3 muzzleLocal{0.0f, 0.025f, -0.56f};
    render::float3 ejectionLocal{0.028f, 0.012f, -0.05f};
};

struct CarbineRigModel {
    std::unique_ptr<render::Model> model;
    int bodyNode = 0;
    int boltNode = 1;
    int magNode = 2;
    render::float3 muzzleLocal{0.0f, 0.018f, -0.54f};
    render::float3 ejectionLocal{0.024f, 0.016f, -0.04f};
};

struct GrenadeRigModel {
    std::unique_ptr<render::Model> model;
    int bodyNode = 0;
    int pinNode = 1;
};

struct SlicerRigModel {
    std::unique_ptr<render::Model> model;
    int chassisNode = 0;
    int emitterHeadNode = 1;
    render::float3 muzzleLocal{0.0f, 0.012f, -0.34f};
};

struct WeaponMeshFactory final {
    static constexpr float kPi = 3.14159265359f;

    static Spas12RigModel buildSpas12(gfx::Device& device) { return load<Spas12RigModel>(device, "shotgun"); }
    static CarbineRigModel buildCarbine(gfx::Device& device) { return load<CarbineRigModel>(device, "carbine"); }
    static GrenadeRigModel buildGrenade(gfx::Device& device) { return load<GrenadeRigModel>(device, "grenade"); }
    static SlicerRigModel buildSlicer(gfx::Device& device) { return load<SlicerRigModel>(device, "slicer"); }

    static ExternalWeaponOverride tryLoadExternalGlb(gfx::Device& device, const std::string& modelPath) {
        using namespace render;
        ExternalWeaponOverride out;
        std::error_code ec;
        if (modelPath.empty() || !std::filesystem::is_regular_file(modelPath, ec)) return out;
        auto readFile = [](const std::string& path, std::string& buf) -> bool {
            std::ifstream f(path, std::ios::binary);
            if (!f) return false;
            f.seekg(0, std::ios::end);
            const auto sz = f.tellg();
            if (sz < 0) return false;
            buf.resize(static_cast<std::size_t>(sz));
            f.seekg(0, std::ios::beg);
            if (sz > 0) f.read(buf.data(), sz);
            return static_cast<bool>(f);
        };
        try {
            std::vector<std::string> warnings;
            auto model = loadModel(modelPath, readFile, &warnings);
            if (!model || model->vertices.empty() || model->meshes.empty()) return out;
            for (auto& mat : model->materials) {
                mat.castShadow = false;
                mat.baseColor = {mat.baseColor.x * 0.28f, mat.baseColor.y * 0.29f, mat.baseColor.z * 0.32f, mat.baseColor.w};
                mat.metallic = std::clamp(std::max(mat.metallic, 0.72f), 0.65f, 0.92f);
                mat.roughness = std::clamp(mat.roughness, 0.36f, 0.56f);
            }
            model->batching.autoLod = false;
            model->batching.mergeRigid = false;
            model->batching.allowGeometryPool = false;
            if (!uploadModel(device, *model)) return out;
            out.normalizeXf = drawn::fit(*model, out.muzzleLocal);
            out.model = std::move(model);
        } catch (const std::exception& ex) {
            std::cerr << "[anatomy-fps-spas] External weapon GLB fallback (" << ex.what() << ")\n";
            out.model.reset();
        }
        return out;
    }

private:
    template <typename Rig>
    static Rig load(gfx::Device& device, const char* name) {
        Rig out;
        std::unique_ptr<render::Model> model = drawn::weapon(name);
        if (render::uploadModel(device, *model)) out.model = std::move(model);
        return out;
    }
};

} // namespace nemi::demo::anatomy_fps
