// Modeling library: a model as a .glb file (docs/modeling.md, "Export"). The file is made in engine/fledge/glb_model.fdg; here the model is
// listed for it.
#include "FledgeMesh.h"
#include "engine/render/Subsurface.h"
// PNG files: a static copy of stb_image_write, until Fledge has a package for them that every platform can build.
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_IMAGE_WRITE_STATIC
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

namespace nemi::modeling {
namespace {
Json whole(int64_t v) { return Json::number(v); }
Json row(std::initializer_list<Json> items) {
    auto a = Json::array();
    for (const Json& x : items) a.push(x);
    return a;
}
template <class List> Json numbers(const List& list) {
    auto a = Json::array();
    for (const auto v : list) {
        if constexpr (std::is_floating_point_v<std::remove_cv_t<decltype(v)>>) a.push(same(v));
        else a.push(whole(v));
    }
    return a;
}
Json reals(std::initializer_list<float> list) { return numbers(list); }

struct Listing {
    std::vector<float> floats;
    std::vector<uint8_t> pictures;
    size_t put(std::span<const float> list) {
        const size_t at = floats.size();
        floats.insert(floats.end(), list.begin(), list.end());
        return at;
    }

    Json node(const Model& m, const Node& n) {
        auto weights = Json::array();
        if (n.mesh >= 0) {
            const auto& parts = m.meshes.at(size_t(n.mesh)).primitives;
            if (!parts.empty()) weights = numbers(std::span(n.weights, size_t(parts[0].morphTargets)));
        }
        return row({word(n.name), whole(n.parent), whole(n.mesh), whole(n.skin), reals({n.t.x, n.t.y, n.t.z}), reals({n.r.x, n.r.y, n.r.z, n.r.w}), reals({n.s.x, n.s.y, n.s.z}),
                    numbers(n.children), weights});
    }

    Json image(const Image& i) {
        require(i.width > 0 && i.height > 0 && size_t(i.width) <= i.rgba.size() / 4 / size_t(i.height) && i.rgba.size() == size_t(i.width) * size_t(i.height) * 4,
                "GLB export: texture CPU pixels unavailable");
        const size_t at = pictures.size();
        const auto keep = [](void* to, void* data, int size) {
            auto& all = *static_cast<std::vector<uint8_t>*>(to);
            all.insert(all.end(), static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
        };
        stbi_write_png_to_func(keep, &pictures, i.width, i.height, 4, i.rgba.data(), i.width * 4);
        require(pictures.size() > at, "GLB export: PNG encoding failed");
        return row({word(i.name), whole(i.repeat), whole(i.nearest), whole(int64_t(at)), whole(int64_t(pictures.size() - at))});
    }

    static Json material(const Material& t) {
        auto j = Json::object();
        const auto picture = [&](const char* name, int id) { if (id >= 0) j.set(name, whole(id)); };
        j.set("name", word(t.name));
        j.set("colour", reals({t.baseColor.x, t.baseColor.y, t.baseColor.z, t.baseColor.w}));
        j.set("metal", same(t.metallic));
        j.set("rough", same(t.roughness));
        j.set("glow", reals({t.emissive.x, t.emissive.y, t.emissive.z}));
        picture("picture", t.baseTex), picture("metalPicture", t.mrTex), picture("normals", t.normalTex), picture("occlusionPicture", t.occlusionTex), picture("glowPicture", t.emissiveTex);
        j.set("bumps", same(t.normalScale));
        j.set("occlusion", same(t.occlusionStrength));
        j.set("cutoff", same(t.alphaCutoff));
        j.set("bothSides", Json::fromBool(t.doubleSided));
        j.set("coloured", Json::fromBool(t.vertexColors));
        j.set("through", same(t.thinTransmission));
        j.set("spread", same(t.shadowDiffusion));
        if (t.alpha == AlphaMode::Mask) j.set("blend", word("mask"));
        else if (t.alpha == AlphaMode::Additive) j.set("blend", word("additive"));
        else if (t.alpha == AlphaMode::AdditiveUnweighted) j.set("blend", word("additive-unweighted"));
        else if (alphaBlended(t.alpha)) j.set("blend", word("blend"));
        if (t.uvOffset.x != 0 || t.uvOffset.y != 0 || t.uvScale.x != 1 || t.uvScale.y != 1 || t.uvRotation != 0)
            j.set("moved", reals({t.uvOffset.x, t.uvOffset.y, t.uvScale.x, t.uvScale.y, t.uvRotation}));
        if (t.shading == ShadingModel::Eye && t.eyeOptics.z > 0)
            j.set("eye", reals({t.eyeOptics.x, t.eyeOptics.y, t.eyeOptics.z, t.eyeOptics.w, t.humanProfile.x, t.humanProfile.y}));
        if (t.subsurface.mode != SubsurfaceMode::None) j.set("scatter", subsurfaceToJson(t.subsurface));
        return j;
    }

    Json mesh(const MeshDef& d) {
        auto j = Json::object(), parts = Json::array(), levels = Json::array(), shapes = Json::array();
        for (const Primitive& p : d.primitives) {
            parts.push(row({whole(p.firstIndex), whole(p.indexCount), whole(p.firstVertex), whole(p.vertexCount), whole(p.material), whole(p.morphTargets),
                            whole(int64_t(p.morphTargets ? put(p.morphDeltas) : 0)), numbers(p.jointPalette), whole(int64_t(p.morphDeltas.size()))}));
        }
        for (const ModelLod& l : d.lods) levels.push(row({whole(l.mesh), same(l.maxPixels)}));
        for (const auto& name : d.morphTargetNames) shapes.push(word(name));
        j.set("name", word(d.name));
        j.set("parts", parts);
        j.set("levels", levels);
        j.set("weights", numbers(d.weights));
        j.set("shapes", shapes);
        return j;
    }

    Json skin(const Skin& s) {
        const size_t at = floats.size();
        for (const mat4& m : s.inverseBind)
            for (int c = 0; c < 4; ++c)
                for (int r = 0; r < 4; ++r) floats.push_back(m.at(r, c));
        return row({word(s.name), numbers(s.joints), whole(int64_t(at)), whole(int64_t(s.inverseBind.size()))});
    }

    Json clip(const AnimClip& c) {
        auto channels = Json::array();
        for (const AnimChannel& t : c.channels)
            channels.push(row({whole(t.node), whole(t.path), whole(t.interp), whole(int64_t(put(t.times))), whole(int64_t(t.times.size())), whole(int64_t(put(t.values))),
                               whole(int64_t(t.values.size())), whole(t.comps)}));
        return row({word(c.name), channels});
    }
};
} // namespace

std::string exportGlb(const Model& m) { return exportGlb(m, Json()); }

std::string exportGlb(const Model& m, const Json& assetExtras) {
    // A file holds what the CPU has. A picture that a graph makes while the game runs has to be baked before.
    for (const Image& i : m.images) require(!runtimeGraphImage(i), "GLB export: runtime graph image requires offline bake");
    for (const Material& t : m.materials) require(!t.proceduralGraphPins, "GLB export: runtime material binding requires offline bake");
    Listing l;
    auto d = Json::object();
    const auto list = [&](const char* name, const auto& all, const auto& one) {
        auto a = Json::array();
        for (const auto& x : all) a.push(one(x));
        d.set(name, a);
    };
    d.set("extras", assetExtras);
    list("nodes", m.nodes, [&](const Node& n) { return l.node(m, n); });
    list("images", m.images, [&](const Image& i) { return l.image(i); });
    list("materials", m.materials, [&](const Material& t) { return Listing::material(t); });
    list("meshes", m.meshes, [&](const MeshDef& x) { return l.mesh(x); });
    list("skins", m.skins, [&](const Skin& s) { return l.skin(s); });
    list("clips", m.clips, [&](const AnimClip& c) { return l.clip(c); });
    JsonRows given;
    given.add(d);
    const fledge::detail::ThreadMemory memory;
    fl_arr_u8 out{};
    need(nemi_fdg_modeling_glb(fledge::detail::items(std::span(reinterpret_cast<const uint8_t*>(given.texts.data()), given.texts.size())), fledge::detail::items(std::span(given.rows.data(), given.rows.size())),
                               all(m.vertices), all(m.indices), all(l.floats), all(l.pictures), &out));
    return std::string(reinterpret_cast<const char*>(out.ptr), size_t(out.len));
}

} // namespace nemi::modeling
