// The readers of model files that are in Fledge (engine/fledge/model_*.fdg): a reader gives what it finds piece by piece, and here a
// Model is made of it.
#include "Model.h"
#include "BspVisibility.h"
#include "ModelInterchange.h"
#include "engine/fledge/Call.h"
#include <cstring>
#include <exception>
#include <memory>
#include <stdexcept>

namespace nemi::render {
using namespace fledge::detail;

namespace {
static_assert(sizeof(ModelVertex) == sizeof(DraftVertex) && offsetof(ModelVertex, uv) == offsetof(DraftVertex, u) &&
              offsetof(ModelVertex, tangent) == offsetof(DraftVertex, tx) && offsetof(ModelVertex, color) == offsetof(DraftVertex, colour) &&
              offsetof(ModelVertex, weights) == offsetof(DraftVertex, weights));

// Gets the pieces. An exception must not go through Fledge: it is kept, and what comes after it is left out.
struct Taker {
    const std::string& path;
    const FileReader& read;
    std::vector<std::string>* warnings;
    Model& m;
    interchange::TextureLoader near{path, interchange::dirOf(path), read, warnings, m, {}};
    std::map<std::string, int> exact{};
    std::string file{}; // the last one that was read, or pixels
    std::exception_ptr error{};

    void warn(std::string_view text) {
        if (warnings) warnings->push_back(path + ": " + std::string(text));
    }

    int picture(std::string name, bool only) {
        if (!only) return near.load(std::move(name));
        if (const auto known = exact.find(name); known != exact.end()) return known->second;
        const std::string at = near.dir + name;
        std::string bytes;
        Image image;
        image.name = name;
        int number = -1;
        if (!read(at, bytes)) warn("texture '" + at + "' not found");
        else if (!decodeImage(bytes, image)) warn("texture '" + name + "': unsupported format");
        else {
            number = int(m.images.size());
            m.images.push_back(std::move(image));
        }
        exact[name] = number;
        return number;
    }

    // The picture in the file at `path`; pictures that several models use are kept decoded.
    int exactly(const std::string& at, std::string name) {
        Image image;
        image.name = std::move(name);
        return readModelImage(at, read, image) ? keep(std::move(image)) : -1;
    }
    int keep(Image image) {
        m.images.push_back(std::move(image));
        return int(m.images.size()) - 1;
    }
    // The last file that was read, as a picture.
    int decode(std::string name, bool repeat) {
        Image image;
        image.name = std::move(name);
        if (!decodeImage(file, image)) return -1;
        image.repeat = repeat;
        return keep(std::move(image));
    }
    const std::string& pixels(int of) {
        const auto& from = m.images.at(size_t(of)).rgba;
        return file.assign(from.begin(), from.end());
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
        out.t = {n.x, n.y, n.z};
        out.r = {n.qx, n.qy, n.qz, n.qw};
        out.s = {n.sx, n.sy, n.sz};
        m.nodes.push_back(std::move(out));
    }

    void material(const DraftMaterial& from, const fl_str& name) {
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
        m.materials.push_back(std::move(out));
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
        out.comps = out.path == AnimChannel::Rotation ? 4 : 3;
        times = size_t(c.times);
        out.times.reserve(times);
        out.values.reserve(size_t(c.values));
        m.clips.back().channels.push_back(std::move(out));
    }
    // A list of render::BspVisibility, by the numbers in exports/render.fdg.
    void sight(int what, std::string_view bytes) {
        if (!seen) seen = std::make_shared<BspVisibility>();
        const auto fill = [&](auto& list) {
            list.resize(bytes.size() / sizeof list[0]);
            if (!list.empty()) std::memcpy(list.data(), bytes.data(), list.size() * sizeof list[0]);
        };
        switch (what) {
        case 0: fill(seen->planes); break;
        case 1: fill(seen->branches); break;
        case 2: fill(seen->leafClusters); break;
        case 3: fill(seen->primitiveClusters.emplace_back()); break;
        case 4: fill(seen->rows); break;
        case 5: std::memcpy(&seen->rowBytes, bytes.data(), sizeof seen->rowBytes); break;
        default: fill(seen->lightmapImages); break;
        }
    }
    std::shared_ptr<BspVisibility> seen{};
    size_t times = 0; // of the last channel

    void number(float v) {
        AnimChannel& c = m.clips.back().channels.back();
        (c.times.size() < times ? c.times : c.values).push_back(v);
    }
};

// A call of `Do` with the Taker behind `ctx`.
template <auto Do, class Out, class... In> Out call(void* ctx, In... in) {
    Taker& t = *static_cast<Taker*>(ctx);
    if (!t.error) {
        try {
            return Do(t, in...);
        } catch (...) { t.error = std::current_exception(); }
    }
    return Out();
}
// The same as the function type that a reader takes.
template <auto Do> struct Function {
    Taker& t;
    template <class F> operator F() const { return {pointer(decltype(F::fn){}), &t}; }
    template <class Out, class... In> static auto pointer(Out (*)(void*, In...)) { return &call<Do, Out, In...>; }
};
template <auto Do> Function<Do> function(Taker& t) { return {t}; }

std::unique_ptr<Model> load(ModelFormat format, const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    if (bytes.size() > kMost) throw std::runtime_error(path + ": the file is larger than 2 GB");
    auto model = std::make_unique<Model>();
    Taker taker{path, read, warnings, *model};
    {
        const ThreadMemory memory;
        fl_arr_DraftVertex vertices{};
        const int status = nemi_fdg_model_file(
            format, given(bytes), given(path), function<[](Taker& t, fl_str s) { t.warn(text(s)); }>(taker),
            function<[](Taker& t, fl_str s, bool only) { return int32_t(t.picture(text(s), only)); }>(taker),
            function<[](Taker& t, fl_str at, fl_str s) { return int32_t(t.exactly(text(at), text(s))); }>(taker),
            function<[](Taker& t, fl_str s) { return bool(t.read(text(s), t.file)); }>(taker),
            function<[](Taker& t) { return given(t.file); }>(taker),
            function<[](Taker& t, fl_str s, bool repeat) { return int32_t(t.decode(text(s), repeat)); }>(taker),
            function<[](Taker& t, int32_t of) { return int32_t(t.m.images.at(size_t(of)).width); }>(taker),
            function<[](Taker& t, int32_t of) { return given(t.pixels(of)); }>(taker),
            function<[](Taker& t, int32_t of, fl_str pixels) {
                const std::string to = text(pixels);
                t.m.images.at(size_t(of)).rgba.assign(to.begin(), to.end());
            }>(taker),
            function<[](Taker& t, fl_str s, int32_t width, bool repeat, fl_str pixels) {
                return int32_t(t.draw(text(s), width, repeat, text(pixels)));
            }>(taker),
            function<[](Taker& t, int32_t i) { t.m.indices.push_back(uint32_t(i)); }>(taker),
            function<[](Taker& t, fl_str s) { t.m.meshes.emplace_back().name = text(s); }>(taker),
            function<[](Taker& t, DraftPart p) { t.part(p); }>(taker),
            function<[](Taker& t, int32_t j) { t.m.meshes.back().primitives.back().jointPalette.push_back(uint16_t(j)); }>(taker),
            function<[](Taker& t, DraftNode n, fl_str s) { t.node(n, s); }>(taker),
            function<[](Taker& t, DraftMaterial m, fl_str s) { t.material(m, s); }>(taker),
            function<[](Taker& t, fl_str s) { t.m.skins.emplace_back().name = text(s); }>(taker),
            function<[](Taker& t, DraftJoint j) { t.joint(j); }>(taker),
            function<[](Taker& t, float length, fl_str s) {
                auto& clip = t.m.clips.emplace_back();
                clip.name = text(s);
                clip.duration = length;
            }>(taker),
            function<[](Taker& t, DraftChannel c) { t.channel(c); }>(taker), function<[](Taker& t, float v) { t.number(v); }>(taker),
            function<[](Taker& t, int32_t what, fl_str bytes) { t.sight(what, text(bytes)); }>(taker), &vertices);
        if (taker.error) std::rethrow_exception(taker.error);
        if (status) {
            const std::string what = nemi_fdg_error();
            throw std::runtime_error(what.starts_with(path) ? what : path + ": " + what);
        }
        const auto* first = reinterpret_cast<const ModelVertex*>(vertices.ptr);
        model->vertices.assign(first, first + vertices.len);
        model->bspVisibility = std::move(taker.seen);
    }
    model->finalize();
    return model;
}
} // namespace

#if !defined(NEMI_NO_OBJ)
std::unique_ptr<Model> loadObj(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Obj, path, bytes, read, warnings);
}
#endif

#if !defined(NEMI_NO_LEGACY_MODELS)
std::unique_ptr<Model> load3do(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Ta3do, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadDae(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Dae, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadBsp(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Bsp, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadMdl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Mdl, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadMdx(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Mdx, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadPly(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Ply, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadStl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Stl, path, bytes, read, warnings);
}
std::unique_ptr<Model> load3ds(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Max3ds, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadVox(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Vox, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadW3d(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_W3d, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadVxl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Vxl, path, bytes, read, warnings);
}
#endif

void generateTangents(std::vector<ModelVertex>& v, const std::vector<uint32_t>& idx, uint32_t first, uint32_t count) {
    const ThreadMemory memory;
    nemi_fdg_model_tangents({reinterpret_cast<DraftVertex*>(v.data()), int64_t(v.size())}, view(std::span(idx)), int32_t(first), int32_t(count));
}
} // namespace nemi::render
