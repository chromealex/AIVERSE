#pragma once
// What the yard of the demo is made of, from fledge/arena.fdg.

#include "Drawn.h"
#include "engine/render/Model.h"
#include "engine/render/Renderer3D.h"
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct SolidBox {
    render::float3 minPt{};
    render::float3 maxPt{};
    bool metallic = false;
};

struct SofArenaBuildingPlacement {
    std::unique_ptr<render::Model> model;
    render::mat4 world = render::mat4::identity();
};

struct SofArenaTreePlacement {
    std::size_t modelIndex = 0;
    render::mat4 world = render::mat4::identity();
};

struct SofArenaSceneData {
    std::unique_ptr<render::Model> groundModel;
    std::unique_ptr<render::Model> propsModel;
    std::vector<SofArenaBuildingPlacement> buildings;
    std::vector<std::unique_ptr<render::Model>> treeModels;
    std::vector<SofArenaTreePlacement> treePlacements;
    render::Mesh markingsMesh{};
    render::Mesh lampFixturesMesh{};
    render::Mesh lampBulbsMesh{};
    std::vector<SolidBox> solids;
};

struct SofArenaBayStructures final {
    static void buildCoverAndProps(gfx::Device& device, SofArenaSceneData& out) {
        out.propsModel = yardModel("props", propsLook);
        out.propsModel->images.push_back(picture("asphalt", 128));
        out.propsModel->images.push_back(picture("container_red", 128, 511u));
        out.propsModel->images.push_back(picture("container_blue", 128, 613u));
        out.propsModel->images.push_back(picture("crate", 128));
        out.propsModel->finalize();
        (void)render::uploadModel(device, *out.propsModel);

        for (const drawn::Solid& s : drawn::yardSolids()) out.solids.push_back({s.low, s.top, s.metallic});
        out.markingsMesh = drawn::marks(device, "lines");
        out.lampFixturesMesh = drawn::marks(device, "poles");
        out.lampBulbsMesh = drawn::marks(device, "bulbs");
    }

    static render::Image picture(const char* name, int size, uint32_t seed = 0) {
        return std::move(drawn::picture(name, size, seed).front());
    }

    struct Look {
        const char* name;
        render::float4 colour;
        float metallic, roughness;
        int picture;
    };

    // "ground" or "props" with the materials that `look` gives, without pictures: finalize and upload it with them.
    static std::unique_ptr<render::Model> yardModel(const char* name, Look (*look)(int)) {
        std::unique_ptr<render::Model> model = drawn::thing(name, [&](render::Model& m, int id) {
            const Look from = look(id);
            render::Material& material = m.materials.emplace_back();
            material.name = from.name;
            material.baseColor = from.colour;
            material.metallic = from.metallic;
            material.roughness = from.roughness;
            material.baseTex = from.picture;
            return static_cast<int>(m.materials.size() - 1);
        }).model;
        model->batching.autoLod = false;
        drawn::addTangents(*model);
        return model;
    }

private:
    static Look propsLook(int id) {
        static constexpr Look kLooks[] = {
            {"sof.concrete", {1.15f, 1.13f, 1.08f, 1.0f}, 0.0f, 0.88f, 0},
            {"sof.container.red", {1.0f, 1.0f, 1.0f, 1.0f}, 0.45f, 0.52f, 1},
            {"sof.container.blue", {1.0f, 1.0f, 1.0f, 1.0f}, 0.45f, 0.52f, 2},
            {"sof.crate", {1.0f, 1.0f, 1.0f, 1.0f}, 0.0f, 0.82f, 3},
            {"sof.steel", {0.16f, 0.19f, 0.22f, 1.0f}, 0.72f, 0.40f, -1}};
        return kLooks[id];
    }
};

} // namespace nemi::demo::anatomy_fps
