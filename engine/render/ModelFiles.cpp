// The readers of model files that are in Fledge (engine/fledge/model_*.fdg): a reader gives what it finds piece by piece, and here a
// Model is made of it.
#include "Model.h"
#include "BspVisibility.h"
#include "GltfDress.h"
#include "ModelInterchange.h"
#include "Subsurface.h"
#include "engine/core/WorkerPool.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <atomic>
#include <optional>
#include <thread>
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

    std::vector<std::string> said{};
    bool once = false; // no warning twice
    void warn(std::string_view text) {
        if (!warnings) return;
        if (once && std::find(said.begin(), said.end(), text) != said.end()) return;
        warnings->push_back(path + ": " + std::string(said.emplace_back(text)));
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

    // Pictures inside of a file of glTF, unpacked side by side when the first is asked for.
    struct Embedded {
        int source;
        std::string bytes;
        Image image{};
        bool good = false;
    };
    std::vector<Embedded> embedded{};
    bool unpacked = false;
    std::map<int, Image> pictures{}; // from files, by their number in glTF

    void unpack() {
        unpacked = true;
        std::atomic<size_t> next{0};
        const size_t workers = std::min<size_t>({embedded.size(), 8, std::max(1u, std::thread::hardware_concurrency())});
        const auto work = [&](size_t) {
            for (size_t i; (i = next.fetch_add(1)) < embedded.size();) {
                embedded[i].good = decodeImage(embedded[i].bytes, embedded[i].image);
                embedded[i].bytes = {};
            }
        };
        if (workers > 1) runOnThreads(workers, work);
        else work(0);
    }

    // A texture of glTF is an image of its own. The last that uses a picture takes its pixels.
    int texture(const DraftTexture& t, const std::string& at, std::string name, const std::string& suffix) {
        if (!unpacked) unpack();
        Image* from = nullptr;
        if (t.inside) {
            const auto it = std::find_if(embedded.begin(), embedded.end(), [&](const Embedded& e) { return e.source == t.source; });
            if (it != embedded.end() && it->good) from = &it->image;
        } else if (const auto known = pictures.find(t.source); known != pictures.end()) from = &known->second;
        else {
            Image image;
            image.name = std::move(name);
            if (readModelImage(at, read, image)) from = &pictures.emplace(t.source, std::move(image)).first->second;
        }
        if (!from) return -1;
        Image image = t.last ? std::move(*from) : *from;
        image.nearest = t.near;
        image.repeat = t.repeats;
        image.name += suffix;
        return keep(std::move(image));
    }

    // What GltfDress.cpp adds to a material before it is given.
    std::optional<Json> document{};
    std::map<int, Material> dressed{};
    int dress(int number, const DraftMaterial& from, const fl_str& name, const fl_str& json, std::string_view textures) {
        if (!document) document = Json::parse(text(json));
        std::vector<int> images(textures.size() / sizeof(int));
        if (!images.empty()) std::memcpy(images.data(), textures.data(), textures.size());
        Material out = made(from, name);
        once = true;
        dressGltf(m, *document, size_t(number), images, out, [&](const std::string& what) { warn(what); });
        const int normals = out.normalTex;
        dressed.insert_or_assign(number, std::move(out));
        return normals;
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

    void material(const DraftMaterial& from, const fl_str& name) {
        Material out = made(from, name);
        if (const auto more = dressed.find(int(m.materials.size())); more != dressed.end()) {
            const Material& d = more->second;
            out.macro = d.macro;
            out.macroDerivedHeightTex = d.macroDerivedHeightTex;
            out.macroSurfaceRay = d.macroSurfaceRay;
            out.normalScale = d.normalScale;
        }
        m.materials.push_back(std::move(out));
    }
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
        const fl_arr_u8 data{reinterpret_cast<uint8_t*>(const_cast<char*>(bytes.data())), int64_t(bytes.size())};
        model->vertices.resize(size_t(nemi_fdg_model_vertices(format, data)));
        fl_arr_DraftVertex vertices{};
        const int status = nemi_fdg_model_file(
            format, data, given(path), {reinterpret_cast<DraftVertex*>(model->vertices.data()), int64_t(model->vertices.size())}, function<[](Taker& t, fl_str s) { t.warn(text(s)); }>(taker),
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
            function<[](Taker& t, int32_t source, fl_str s, fl_str bytes) {
                auto& e = t.embedded.emplace_back(Taker::Embedded{source, text(bytes)});
                e.image.name = text(s);
            }>(taker),
            function<[](Taker& t, DraftTexture p, fl_str at, fl_str s, fl_str suffix) { return int32_t(t.texture(p, text(at), text(s), text(suffix))); }>(taker),
            function<[](Taker& t, fl_str s, int32_t picture) { t.m.imageAliases.emplace(text(s), picture); }>(taker),
            function<[](Taker& t, int32_t i, DraftMaterial m, fl_str s, fl_str json, fl_str pictures) {
                return int32_t(t.dress(i, m, s, json, text(pictures)));
            }>(taker),
            function<[](Taker& t, DraftCorners c) { t.corners(c); }>(taker),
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
            function<[](Taker& t, int32_t what, fl_str bytes) { t.more(what, text(bytes)); }>(taker), &vertices);
        if (taker.error) std::rethrow_exception(taker.error);
        if (status) {
            const std::string what = nemi_fdg_error();
            throw std::runtime_error(what.starts_with(path) ? what : path + ": " + what);
        }
        if (model->vertices.empty()) {
            const auto* first = reinterpret_cast<const ModelVertex*>(vertices.ptr);
            model->vertices.assign(first, first + vertices.len);
        }
        model->bspVisibility = std::move(taker.seen);
    }
    model->finalize();
    return model;
}
} // namespace

std::unique_ptr<Model> loadGltf(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Gltf, path, bytes, read, warnings);
}

#if !defined(NEMI_NO_OBJ)
std::unique_ptr<Model> loadObj(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Obj, path, bytes, read, warnings);
}
#endif

#if !defined(NEMI_NO_FBX)
std::unique_ptr<Model> loadFbx(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(ModelFormat_Fbx, path, bytes, read, warnings);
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
