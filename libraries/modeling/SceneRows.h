#pragma once
// A model of the engine as engine/fledge/model_scene.fdg takes it, for the requests of scene_tools.fdg. Only for the .cpp files of this
// folder.
#include "FledgeMesh.h"

namespace nemi::modeling {

class SceneRows {
public:
    // As it stands, without bones: in the pose of its nodes.
    explicit SceneRows(const Model& model) : model_(model) { rows(model.bindWorld, false); }
    SceneRows(const Model& model, const Pose& pose) : model_(model) {
        std::vector<mat4> world;
        worldMatrices(model, pose, world);
        rows(world, true);
    }

    Json seen(std::string_view what, std::initializer_list<Value> values) const {
        JsonRows given;
        given.list(2 + values.size());
        given.add(names_);
        given.add(materials_);
        for (const Value& v : values) given.add(v.json);
        const fledge::detail::ThreadMemory memory;
        fl_str out{};
        need(nemi_fdg_modeling_seen(fledge::detail::given(what), fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(given.texts.data()), given.texts.size())), fledge::detail::items(std::span(given.rows.data(), given.rows.size())),
                                    all(parents_), all(meshes_), all(at_), all(pieces_), all(model_.indices), all(model_.vertices), all(bones_), all(colours_), &out));
        return Json::parse(fledge::detail::text(out));
    }

    // Without bones (model_pack.fdg).
    std::vector<uint8_t> thumbnail(int width, int height, const mat4& view, float3 eye) const {
        const fledge::detail::ThreadMemory memory;
        fl_arr_u8 out{};
        need(nemi_fdg_modeling_thumbnail(all(at_), all(pieces_), all(model_.indices), all(model_.vertices), all(colours_), width, height, one(view), vec3{eye.x, eye.y, eye.z}, &out));
        return {out.ptr, out.ptr + out.len};
    }

private:
    void rows(const std::vector<mat4>& world, bool bent) {
        std::vector<mat4> palette;
        for (size_t i = 0; i < model_.nodes.size(); ++i) {
            const Node& n = model_.nodes[i];
            names_.push(Json::string(n.name));
            parents_.push_back(n.parent);
            meshes_.push_back(n.mesh);
            if (n.mesh < 0) continue;
            for (const Primitive& p : model_.meshes.at(size_t(n.mesh)).primitives) {
                palette.clear();
                if (bent && n.skin >= 0) paletteMatrices(model_, model_.skins.at(size_t(n.skin)), p, world, palette);
                pieces_.push_back({int32_t(i), int32_t(p.firstIndex), int32_t(p.indexCount), p.material, int32_t(bones_.size()), int32_t(palette.size())});
                bones_.insert(bones_.end(), palette.begin(), palette.end());
            }
        }
        at_ = world;
        for (const Material& m : model_.materials) {
            materials_.push(Json::string(m.name));
            colours_.push_back(m.baseColor);
        }
    }

    const Model& model_;
    Json names_ = Json::array(), materials_ = Json::array();
    std::vector<int32_t> parents_, meshes_;
    std::vector<mat4> at_, bones_;
    std::vector<ScenePiece> pieces_;
    std::vector<float4> colours_;
};

} // namespace nemi::modeling
