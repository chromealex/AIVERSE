#pragma once
// Makes a render::Model of what engine/fledge/model_given.fdg gives piece by piece. Only for .cpp files that call such a reader.
#include "engine/fledge/Call.h"
#include "engine/render/BspVisibility.h"
#include "engine/render/Model.h"
#include "engine/render/Subsurface.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <exception>
#include <memory>

namespace nemi::render::taking {
using namespace fledge::detail;

static_assert(sizeof(ModelVertex) == sizeof(DraftVertex) && offsetof(ModelVertex, uv) == offsetof(DraftVertex, u) &&
              offsetof(ModelVertex, tangent) == offsetof(DraftVertex, tx) && offsetof(ModelVertex, color) == offsetof(DraftVertex, colour) &&
              offsetof(ModelVertex, weights) == offsetof(DraftVertex, weights));

// Gets the pieces. An exception must not go through Fledge: it is kept, and what comes after it is left out.
struct ModelTaker {
    Model& m;
    std::exception_ptr error{};

    explicit ModelTaker(Model& to) : m(to) {}

    int keep(Image image) {
        m.images.push_back(std::move(image));
        return int(m.images.size()) - 1;
    }
    int draw(std::string name, int width, bool repeat, std::string_view pixels) {
        Image image;
        image.name = std::move(name);
        image.width = width;
        image.height = width > 0 ? int(pixels.size() / 4 / size_t(width)) : 0;
        image.repeat = repeat;
        image.rgba.assign(pixels.begin(), pixels.end());
        return keep(std::move(image));
    }


    void corners(const DraftCorners& c) {
        static_assert(sizeof c == 17 * sizeof(uint32_t));
        const auto* first = reinterpret_cast<const uint32_t*>(&c.a);
        m.indices.insert(m.indices.end(), first, first + c.count);
    }

    void part(const DraftPart& p) {
        Primitive out;
        out.firstIndex = uint32_t(p.first_index);
        out.indexCount = uint32_t(p.indices);
        out.firstVertex = uint32_t(p.first_vertex);
        out.vertexCount = uint32_t(p.vertices);
        out.material = p.material;
        out.lightmapUv = p.baked;
        m.meshes.back().primitives.push_back(std::move(out));
    }

    void node(const DraftNode& n, const fl_str& name) {
        Node out;
        out.name = text(name);
        out.parent = n.parent;
        out.mesh = n.mesh;
        out.skin = n.skin;
        out.light = n.light;
        out.t = {n.x, n.y, n.z};
        out.r = {n.qx, n.qy, n.qz, n.qw};
        out.s = {n.sx, n.sy, n.sz};
        m.nodes.push_back(std::move(out));
    }

    void material(const DraftMaterial& from, const fl_str& name) { m.materials.push_back(made(from, name)); }
    static Material made(const DraftMaterial& from, const fl_str& name) {
        Material out;
        out.name = text(name);
        out.baseColor = {from.red, from.green, from.blue, from.alpha};
        out.metallic = from.metal;
        out.roughness = from.rough;
        out.emissive = {from.glow_red, from.glow_green, from.glow_blue};
        out.emissiveStrength = from.glow_strength;
        out.team = TeamMode(from.team);
        out.alpha = AlphaMode(from.blend);
        out.alphaCutoff = from.cutoff;
        out.doubleSided = from.both_sides;
        if (from.unlit) out.shading = ShadingModel::Unlit;
        if (from.eye) {
            out.shading = ShadingModel::Eye;
            out.eyeOptics = {from.cornea_x, from.cornea_y, from.cornea_z, from.cornea_w};
            out.humanProfile = {from.bends_light, from.tears};
        }
        if (from.mix_material >= 0) out.macroParticleMix = {from.mix_material, uint32_t(from.mix_seed), from.mix_part, from.mix_cell, from.mix_by_alpha};
        out.castShadow = from.shadow;
        out.vertexColors = from.vertex_colours;
        out.baseTex = from.picture;
        out.normalTex = from.normals;
        out.emissiveTex = from.glow_picture;
        out.mrTex = from.metal_picture;
        out.occlusionTex = from.occlusion_picture;
        out.teamTex = from.team_picture;
        out.uvOffset = {from.u, from.v};
        out.uvScale = {from.u_size, from.v_size};
        out.uvRotation = from.uv_turn;
        out.normalScale = from.bumps;
        out.occlusionStrength = from.occlusion;
        out.shadowDiffusion = from.shadow_spread;
        out.thinTransmission = from.through;
        return out;
    }

    void joint(const DraftJoint& j) {
        static_assert(sizeof j == 4 + sizeof(mat4));
        Skin& skin = m.skins.back();
        skin.joints.push_back(j.node);
        std::memcpy(skin.inverseBind.emplace_back().m, &j.ax, sizeof(mat4));
    }

    void channel(const DraftChannel& c) {
        AnimChannel out;
        out.node = c.node;
        out.path = AnimChannel::Path(c.path);
        out.interp = AnimChannel::Interp(c.join);
        const int keys = c.times * (out.interp == AnimChannel::CubicSpline ? 3 : 1);
        out.comps = out.path == AnimChannel::Rotation ? 4 : out.path == AnimChannel::Weights ? uint8_t(c.values / std::max(keys, 1)) : 3;
        times = size_t(c.times);
        out.times.reserve(times);
        out.values.reserve(size_t(c.values));
        m.clips.back().channels.push_back(std::move(out));
    }
    BspVisibility& sight() {
        if (!seen) seen = std::make_shared<BspVisibility>();
        return *seen;
    }
    // Lists and names: `More` in exports/render.fdg.
    void more(int32_t what, std::string_view bytes) {
        const auto fill = [](auto& list, std::string_view bytes) {
            list.resize(bytes.size() / sizeof list[0]);
            if (!list.empty()) std::memcpy(list.data(), bytes.data(), list.size() * sizeof list[0]);
        };
        const auto after = [&](size_t skipped) { return bytes.substr(std::min(skipped, bytes.size())); };
        switch (what) {
        case More_Planes: fill(sight().planes, bytes); break;
        case More_Branches: fill(sight().branches, bytes); break;
        case More_Leaves: fill(sight().leafClusters, bytes); break;
        case More_Clusters: fill(sight().primitiveClusters.emplace_back(), bytes); break;
        case More_Rows: fill(sight().rows, bytes); break;
        case More_RowBytes: std::memcpy(&sight().rowBytes, bytes.data(), sizeof sight().rowBytes); break;
        case More_Baked: fill(sight().lightmapImages, bytes); break;
        case More_Variant: m.variants.emplace_back(bytes); break;
        case More_LightName: m.lights.emplace_back().name = bytes; break;
        case More_Light: {
            float v[8];
            int kind;
            std::memcpy(v, bytes.data(), sizeof v);
            std::memcpy(&kind, v, sizeof kind);
            ModelLight& l = m.lights.back();
            l.type = ModelLight::Type(kind);
            l.color = {v[1], v[2], v[3]};
            l.intensity = v[4];
            l.range = v[5];
            l.innerCone = v[6];
            l.outerCone = v[7];
            break;
        }
        case More_NodeBends: std::memcpy(m.nodes.back().weights, bytes.data(), std::min(bytes.size(), sizeof m.nodes.back().weights)); break;
        case More_MeshBends: fill(m.meshes.back().weights, bytes); break;
        case More_BendName: m.meshes.back().morphTargetNames.emplace_back(bytes); break;
        case More_Simpler: {
            ModelLod& lod = m.meshes.back().lods.emplace_back();
            std::memcpy(&lod.mesh, bytes.data(), 4);
            std::memcpy(&lod.maxPixels, bytes.data() + 4, 4);
            fill(lod.morphSourceForTarget, after(8));
            break;
        }
        case More_Looks: fill(m.meshes.back().primitives.back().variantMaterial, bytes); break;
        case More_Moves: {
            Primitive& p = m.meshes.back().primitives.back();
            std::memcpy(&p.morphTargets, bytes.data(), 4);
            fill(p.morphDeltas, after(4));
            break;
        }
        case More_Times:
            std::memcpy(&m.clips.back().sourceStart, bytes.data(), 4);
            std::memcpy(&m.clips.back().sourceFps, bytes.data() + 4, 4);
            break;
        case More_Scatter: m.materials.back().subsurface = subsurfaceFrom(bytes); break;
        }
    }
    std::shared_ptr<BspVisibility> seen{};
    size_t times = 0; // of the last channel

    void number(float v) {
        AnimChannel& c = m.clips.back().channels.back();
        (c.times.size() < times ? c.times : c.values).push_back(v);
    }
    // After the last piece.
    void finish(const fl_arr_DraftVertex& vertices) {
        if (m.vertices.empty()) {
            const auto* first = reinterpret_cast<const ModelVertex*>(vertices.ptr);
            m.vertices.assign(first, first + vertices.len);
        }
        m.bspVisibility = std::move(seen);
    }
};

// A call of `Do` with the Taker behind `ctx`.
template <class Taker, auto Do, class Out, class... In> Out call(void* ctx, In... in) {
    Taker& t = *static_cast<Taker*>(ctx);
    if (!t.error) {
        try {
            return Do(t, in...);
        } catch (...) { t.error = std::current_exception(); }
    }
    return Out();
}
// The same as the function type that a reader takes.
template <class Taker, auto Do> struct Function {
    Taker& t;
    template <class F> operator F() const { return {pointer(decltype(F::fn){}), &t}; }
    template <class Out, class... In> static auto pointer(Out (*)(void*, In...)) { return &call<Taker, Do, Out, In...>; }
};
template <auto Do, class Taker> Function<Taker, Do> function(Taker& t) { return {t}; }

// `with` gets the functions of model_given.Taker in their order.
template <class T, class With> auto pieces(T& taker, With&& with) {
    return with(
        function<[](T& t, DraftCorners c) { t.corners(c); }>(taker),
        function<[](T& t, fl_str s) { t.m.meshes.emplace_back().name = text(s); }>(taker),
        function<[](T& t, DraftPart p) { t.part(p); }>(taker),
        function<[](T& t, int32_t j) { t.m.meshes.back().primitives.back().jointPalette.push_back(uint16_t(j)); }>(taker),
        function<[](T& t, DraftNode n, fl_str s) { t.node(n, s); }>(taker),
        function<[](T& t, DraftMaterial m, fl_str s) { t.material(m, s); }>(taker),
        function<[](T& t, fl_str s) { t.m.skins.emplace_back().name = text(s); }>(taker),
        function<[](T& t, DraftJoint j) { t.joint(j); }>(taker),
        function<[](T& t, float length, fl_str s) {
            auto& clip = t.m.clips.emplace_back();
            clip.name = text(s);
            clip.duration = length;
        }>(taker),
        function<[](T& t, DraftChannel c) { t.channel(c); }>(taker), function<[](T& t, float v) { t.number(v); }>(taker),
        function<[](T& t, int32_t what, fl_str bytes) { t.more(what, text(bytes)); }>(taker));
}

} // namespace nemi::render::taking
