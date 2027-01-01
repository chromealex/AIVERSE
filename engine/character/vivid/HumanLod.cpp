#include "HumanLod.h"
#include "engine/fledge/Call.h"

namespace nemi::vivid {
using namespace fledge::detail;
// Which triangles stay is Fledge: engine/fledge/people_show.fdg.
size_t generateHumanCharacterLods(render::Model& model) {
    static constexpr float pixels[]{600.f, 280.f, 120.f};
    if (model.vertices.empty() || model.indices.empty()) return 0;
    std::vector<bool> used(model.meshes.size(), false);
    for (const auto& n : model.nodes)
        if (n.mesh >= 0 && size_t(n.mesh) < used.size()) used[size_t(n.mesh)] = true;
    std::vector<LevelPart> parts;
    std::vector<int> own; // which part of its mesh each is
    for (size_t i = 0; i < used.size(); ++i) {
        if (!used[i] || !model.meshes[i].lods.empty()) continue;
        for (const auto& p : model.meshes[i].primitives) {
            own.push_back(int(&p - model.meshes[i].primitives.data()));
            parts.push_back({int(i), int(p.firstIndex), int(p.indexCount), p.morphTargets > 0});
        }
    }
    if (parts.empty()) return 0;
    std::vector<render::float3> points;
    points.reserve(model.vertices.size());
    for (const auto& v : model.vertices) points.push_back(v.pos);
    struct Work {
        render::Model& model;
        const std::vector<LevelPart>& parts;
        const std::vector<int>& own;
        size_t end, added = 0;
        render::MeshDef lod{};
    } work{model, parts, own, model.indices.size()};
    const ThreadMemory memory;
    const auto corners = nemi_fdg_people_show_levels(
        items(std::span(points)), view(std::span<const uint32_t>(model.indices)), items(std::span(parts)),
        {[](void* user, int32_t part, int32_t count) {
            Work& w = *static_cast<Work*>(user);
            render::Primitive p = w.model.meshes[size_t(w.parts[size_t(part)].mesh)].primitives[size_t(w.own[size_t(part)])];
            p.firstIndex = uint32_t(w.end);
            p.indexCount = uint32_t(count);
            p.shadowBatched = false;
            p.morphAliasMesh = p.morphAliasPrimitive = -1;
            w.end += size_t(count);
            if (count) w.lod.primitives.push_back(std::move(p));
        }, &work},
        {[](void* user, int32_t mesh, int32_t level, bool kept) {
            Work& w = *static_cast<Work*>(user);
            render::MeshDef lod = std::move(w.lod);
            w.lod = {};
            if (!kept) return;
            auto& of = w.model.meshes[size_t(mesh)];
            lod.name = of.name + "_lod" + std::to_string(level + 1);
            lod.boundsMin = of.boundsMin, lod.boundsMax = of.boundsMax;
            render::ModelLod ref;
            ref.mesh = int(w.model.meshes.size()), ref.maxPixels = pixels[level];
            of.lods.push_back(ref);
            w.model.meshes.push_back(std::move(lod));
            ++w.added;
        }, &work});
    const auto more = copied(corners);
    model.indices.insert(model.indices.end(), more.begin(), more.end());
    return work.added;
}
}
