#include "CapturedBake.h"
#include "SceneBuilder.h"
#include "StaticSurface.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstring>
#include <set>

namespace nemi::bake {
using namespace fledge::detail;
namespace {
constexpr float3 ground{0.30f, 0.28f, 0.24f};

// Resolve textures once on the worker. Keep the BVH independent of live terrain resources.
void shadeTerrain(BakeScene& scene, const CapturedBake& in, const ReadFn& read, std::string& warnings) {
    auto& mesh = scene.meshes[size_t(scene.instances[size_t(scene.terrain.instance)].mesh)];
    render::Image images[4];
    for (size_t k = 0; k < in.layers.size(); ++k) {
        const auto& path = in.layers[k].texture;
        std::string bytes;
        if (!path.empty() && (!read || !read(path, bytes) || !render::decodeImage(bytes, images[k]))) {
            warnings += "Missing terrain texture: " + path + " (using tint only)\n";
            images[k] = {};
        }
    }
    scene.materials[mesh.triMaterial.front()].albedo = {1, 1, 1};
    std::vector<BakeLayer> layers;
    for (size_t k = 0; k < in.layers.size(); ++k) {
        const auto& l = in.layers[k];
        layers.push_back({l.tint.x, l.tint.y, l.tint.z, l.scale, images[k].width, images[k].height});
    }
    auto all = [](const auto& list) { return items(std::span(list)); };
    const ThreadMemory memory;
    mesh.colors = copiedAs<uint32_t>(nemi_fdg_bake_ground_colours(all(mesh.pos), all(in.weights), all(layers), all(images[0].rgba), all(images[1].rgba),
                                                      all(images[2].rgba), all(images[3].rgba), value(ground), in.splatStrength));
}
} // namespace
void markStaticNodes(CapturedBake& input, std::vector<CapturedBake::Draw>& previous) {
    if (!input.buildShapes) {
        auto shape = [](const CapturedBake::Draw& d) { return d.path.starts_with("shape:"); };
        std::erase_if(input.draws,shape);
        std::erase_if(previous,shape);
    }
    const bool compare = previous.size() == input.draws.size();
    for (size_t i = 0; i < input.draws.size(); ++i) {
        auto& d = input.draws[i];
        d.still.assign(d.nodeWorld.size(), 1);
        if (!compare || previous[i].path != d.path || previous[i].nodeWorld.size() != d.nodeWorld.size()) continue;
        for (size_t n = 0; n < d.nodeWorld.size(); ++n)
            d.still[n] = std::memcmp(d.nodeWorld[n].m, previous[i].nodeWorld[n].m, sizeof d.nodeWorld[n].m) == 0;
    }
    previous.clear();
}

CapturedBakeResult runCapturedBake(const CapturedBake& in, const ReadFn& read,
                                   const WriteFn& write, const ProgressFn& progress) {
    CapturedBakeResult result;
    {
        std::vector<BakeLayer> layers;
        for (const auto& l : in.layers) layers.push_back({l.tint.x, l.tint.y, l.tint.z, l.scale, 0, 0});
        const ThreadMemory memory;
        result.error = text(nemi_fdg_bake_ground_problem(in.nx, in.nz, int64_t(in.heights.size()), int64_t(in.weights.size()), in.step, in.ex, in.ez,
                                                         in.splatStrength, items(std::span(layers))));
        if (!result.error.empty()) return result;
    }
    BakeScene scene;
    SceneBuilder sb(scene, read, write, in.settings.texelsPerUnit);
    std::string err;
    CapturedBake::Generated shapes;
    if (in.buildShapes && std::any_of(in.draws.begin(),in.draws.end(),[](const auto& d){return d.path.starts_with("shape:");})) {
        shapes = in.buildShapes();
    }
    sb.generatedModel = [&](const std::string& path) -> std::unique_ptr<render::Model> {
        if (auto it=in.surfaces.find(path);it!=in.surfaces.end() && it->second) return it->second->model();
        for (auto& [name,model] : shapes) if (model && model->path == path) return std::move(model);
        return {};
    };
    std::set<std::string> failed;
    for (const auto& d : in.draws)
        if (!failed.count(d.path) && !sb.addModel(d.path, d.nodeWorld, d.materials.empty() ? nullptr : &d.materials, true, 1, err, &d.still)) {
            result.warnings += err + "\n";   // once per model
            failed.insert(d.path);
        }
    if (in.nx >= 2 && in.nz >= 2) sb.addTerrain(in.heights, in.nx, in.nz, in.ex, in.ez, in.step, ground);
    if (!in.layers.empty()) shadeTerrain(scene, in, read, result.warnings);
    scene.sun = in.sun; scene.sky = in.sky; scene.lights = in.lights;
    result.generatedUvs = sb.unwrapped != 0;
    for (const auto& w : sb.warnings) result.warnings += w + "\n";
    result.hash = hashBakeInput(scene, in.settings);
    if (!in.force && result.hash == in.oldHash) {
        result.unchanged = true;
        return result;
    }
    LightmapData data;
    if (bakeLighting(scene, in.settings, data, result.error, progress, &result.stats))
        saveLightmapData(in.folder, data, write, result.error);
    return result;
}
} // namespace nemi::bake
