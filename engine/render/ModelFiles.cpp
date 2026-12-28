// The readers of model files that are in Fledge (engine/fledge/model_*.fdg): a reader gives what it finds piece by piece, and here a
// Model is made of it.
#include "Model.h"
#include "ModelInterchange.h"
#include "engine/fledge/Call.h"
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
    std::string file{};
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

    void part(const DraftPart& p) {
        Primitive out;
        out.firstIndex = uint32_t(p.first_index);
        out.indexCount = uint32_t(p.indices);
        out.firstVertex = uint32_t(p.first_vertex);
        out.vertexCount = uint32_t(p.vertices);
        out.material = p.material;
        m.meshes.back().primitives.push_back(std::move(out));
    }

    void node(const DraftNode& n, const fl_str& name) {
        Node out;
        out.name = text(name);
        out.parent = n.parent;
        out.mesh = n.mesh;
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
        out.alpha = AlphaMode(from.blend);
        out.doubleSided = from.both_sides;
        out.baseTex = from.picture;
        out.normalTex = from.normals;
        out.emissiveTex = from.glow_picture;
        out.uvOffset = {from.u, from.v};
        out.uvScale = {from.u_size, from.v_size};
        m.materials.push_back(std::move(out));
    }

    void channel(const DraftChannel& c) {
        AnimChannel out;
        out.node = c.node;
        out.path = AnimChannel::Path(c.path);
        out.comps = out.path == AnimChannel::Rotation ? 4 : 3;
        times = size_t(c.times);
        out.times.reserve(times);
        out.values.reserve(size_t(c.values));
        m.clips.back().channels.push_back(std::move(out));
    }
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

template <class Reader>
std::unique_ptr<Model> load(Reader reader, const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    if (bytes.size() > kMost) throw std::runtime_error(path + ": the file is larger than 2 GB");
    auto model = std::make_unique<Model>();
    Taker taker{path, read, warnings, *model};
    {
        const ThreadMemory memory;
        fl_arr_DraftVertex vertices{};
        const int status = reader(
            given(bytes), given(path), function<[](Taker& t, fl_str s) { t.warn(text(s)); }>(taker),
            function<[](Taker& t, fl_str s, bool only) { return int32_t(t.picture(text(s), only)); }>(taker),
            function<[](Taker& t, fl_str s) { return bool(t.read(text(s), t.file)); }>(taker),
            function<[](Taker& t) { return given(t.file); }>(taker), function<[](Taker& t, int32_t i) { t.m.indices.push_back(uint32_t(i)); }>(taker),
            function<[](Taker& t, fl_str s) { t.m.meshes.emplace_back().name = text(s); }>(taker),
            function<[](Taker& t, DraftPart p) { t.part(p); }>(taker), function<[](Taker& t, DraftNode n, fl_str s) { t.node(n, s); }>(taker),
            function<[](Taker& t, DraftMaterial m, fl_str s) { t.material(m, s); }>(taker),
            function<[](Taker& t, float length, fl_str s) {
                auto& clip = t.m.clips.emplace_back();
                clip.name = text(s);
                clip.duration = length;
            }>(taker),
            function<[](Taker& t, DraftChannel c) { t.channel(c); }>(taker), function<[](Taker& t, float v) { t.number(v); }>(taker), &vertices);
        if (taker.error) std::rethrow_exception(taker.error);
        if (status) {
            const std::string what = nemi_fdg_error();
            throw std::runtime_error(what.starts_with(path) ? what : path + ": " + what);
        }
        const auto* first = reinterpret_cast<const ModelVertex*>(vertices.ptr);
        model->vertices.assign(first, first + vertices.len);
    }
    model->finalize();
    return model;
}
} // namespace

#if !defined(NEMI_NO_OBJ)
std::unique_ptr<Model> loadObj(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(nemi_fdg_model_obj, path, bytes, read, warnings);
}
#endif

#if !defined(NEMI_NO_LEGACY_MODELS)
std::unique_ptr<Model> loadPly(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(nemi_fdg_model_ply, path, bytes, read, warnings);
}
std::unique_ptr<Model> loadStl(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(nemi_fdg_model_stl, path, bytes, read, warnings);
}
std::unique_ptr<Model> load3ds(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    return load(nemi_fdg_model_3ds, path, bytes, read, warnings);
}
#endif

void generateTangents(std::vector<ModelVertex>& v, const std::vector<uint32_t>& idx, uint32_t first, uint32_t count) {
    const ThreadMemory memory;
    nemi_fdg_model_tangents({reinterpret_cast<DraftVertex*>(v.data()), int64_t(v.size())}, view(std::span(idx)), int32_t(first), int32_t(count));
}
} // namespace nemi::render
