#include "WindRigModel.h"
#include "PoseCalls.h"

#include <algorithm>
#include <cctype>
#include <exception>
#include <mutex>
#include <stdexcept>

// The parts that sway are made in Fledge: engine/fledge/wind_rig.fdg and wind_settings.fdg.
namespace nemi::render::wind {
namespace {
static_assert(sizeof(WindNode) == sizeof(SwayPart) && offsetof(WindNode, axis) == offsetof(SwayPart, axis) && offsetof(WindNode, flex) == offsetof(SwayPart, flex) &&
              offsetof(WindNode, parent) == offsetof(SwayPart, parent) && offsetof(WindNode, mask) == offsetof(SwayPart, mask) &&
              offsetof(WindNode, depth) == offsetof(SwayPart, depth));
static_assert(sizeof(MaskSamples) == size_t(kMaskSamples));
static_assert(sizeof(WindDebugLine) == sizeof(SwayLine) && offsetof(WindDebugLine, rgba) == offsetof(SwayLine, colour));

void check(int32_t state) {
    if (state) throw std::invalid_argument(nemi_fdg_error());
}

vec3 given(V3 v) { return {v.x, v.y, v.z}; }
V3 taken(vec3 v) { return {v.x, v.y, v.z}; }

template <class T> Items list(const std::vector<T>& from) { return items(std::span(from)); }

fl_arr_u8 bytes(const std::vector<uint8_t>& from) { return list(from); }

// The whole pixels of a picture.
fl_arr_u32 pixels(const std::vector<uint8_t>& from) {
    return {reinterpret_cast<uint32_t*>(const_cast<uint8_t*>(from.data())), int64_t(from.size() / 4)};
}

fl_arr_u8 bytes(const std::vector<MaskSamples>& from) {
    return {const_cast<uint8_t*>(from.empty() ? nullptr : from.front().data()), int64_t(from.size() * size_t(kMaskSamples))};
}

SwayWish wish(const WindNodeDesc& d) {
    SwayWish w{};
    w.pivot = given(d.pivot);
    w.tip = given(d.tip);
    w.parent = d.parent;
    w.mask = -1;
    w.stiffness = d.stiffness.value_or(0.f);
    w.flex = d.flex.value_or(0.f);
    w.own_stiffness = d.stiffness.has_value();
    w.own_flex = d.flex.has_value();
    return w;
}

SwayWind wind(const WindDrawParams& w) { return {w.windX, w.windZ, w.phase, w.gust}; }

// Levels that a file gives, one after the other. The first one takes the place of those that a profile has without a file.
struct Levels {
    std::vector<WindLevel> list;
    fl_fn_str_f32_f32__void call() {
        return {[](void* to, fl_str mask, float stiffness, float flex) { static_cast<Levels*>(to)->list.push_back({text(mask), stiffness, flex}); }, this};
    }
    WindProfile profile(float flutter) {
        WindProfile p;
        if (!list.empty()) p.levels = std::move(list);
        p.leafFlutter = flutter;
        list.clear();
        return p;
    }
};
} // namespace

MaskSamples bakeMaskCurve(const std::vector<std::pair<float, float>>& points) {
    static_assert(sizeof(std::pair<float, float>) == sizeof(vec2));
    MaskSamples out{};
    if (points.empty()) throw std::invalid_argument("wind mask needs at least one point");
    if (!nemi_fdg_sway_bake(list(points), items(std::span(out)))) throw std::invalid_argument("wind mask points must be in [0,1]");
    return out;
}

float sampleMask(const MaskSamples& m, float t) { return nemi_fdg_sway_along(items(std::span(m)), t); }

WindMaskLibrary::WindMaskLibrary() {
    addCurve("rigid", {{0, 0}, {1, 0}});
    addCurve("linear", {{0, 0}, {1, 1}});
    // Trunk: stiff base, bends mostly in the upper part.
    addCurve("trunk", {{0, 0}, {0.25f, 0.03f}, {0.6f, 0.3f}, {1, 1}});
    // Branch: a little at the collar, most at the outer half.
    addCurve("branch", {{0, 0}, {0.15f, 0.05f}, {0.5f, 0.35f}, {1, 1}});
    // Twig: flexible almost from the start.
    addCurve("twig", {{0, 0}, {0.1f, 0.25f}, {0.5f, 0.7f}, {1, 1}});
    // Leaf / card / flag: hinge at the stem, free edge.
    addCurve("leaf", {{0, 0}, {0.05f, 0.5f}, {1, 1}});
    addCurve("tip", {{0, 0}, {0.7f, 0}, {1, 1}});
    addCurve("uniform", {{0, 1}, {1, 1}});
}

uint8_t WindMaskLibrary::add(const std::string& name, const MaskSamples& samples) {
    if (name.empty()) throw std::invalid_argument("wind mask name");
    if (const auto it = byName_.find(name); it != byName_.end()) {
        if (masks_[it->second] != samples) throw std::invalid_argument("wind mask '" + name + "' redefined with a different curve");
        return it->second;
    }
    const auto same = std::find(masks_.begin(), masks_.end(), samples);
    const size_t index = size_t(same - masks_.begin());
    if (same == masks_.end()) {
        if (masks_.size() >= size_t(kMaxMasks)) throw std::length_error("wind mask library full (256)");
        masks_.push_back(samples);
        ++revision_;
    }
    byName_[name] = uint8_t(index);
    return uint8_t(index);
}

uint8_t WindMaskLibrary::require(const std::string& name) const {
    if (const auto m = find(name)) return *m;
    throw std::invalid_argument("unknown wind mask '" + name + "'");
}

const MaskSamples& WindMaskLibrary::mask(uint8_t index) const {
    if (index >= masks_.size()) throw std::out_of_range("wind mask index");
    return masks_[index];
}

void WindMaskLibrary::loadText(const std::string& json) {
    const ThreadMemory memory;
    struct To {
        WindMaskLibrary& library;
        MaskSamples samples{};
        std::exception_ptr wrong; // must not go through the frames of Fledge
    } to{*this, {}, {}};
    check(nemi_fdg_sway_masks(fledge::detail::given(json), items(std::span(to.samples)),
                              {[](void* at, fl_str name) {
                                   To& to = *static_cast<To*>(at);
                                   try {
                                       to.library.add(text(name), to.samples);
                                   } catch (...) {
                                       to.wrong = std::current_exception();
                                   }
                                   return !to.wrong;
                               },
                               &to}));
    if (to.wrong) std::rethrow_exception(to.wrong);
}

void WindMaskLibrary::packAtlas(std::vector<uint8_t>& rgba, int& width, int& height) const {
    width = kTextureWidth;
    const fl_arr_u8 all = bytes(masks_);
    const size_t row = size_t(kTextureWidth) * 4;
    height = int(std::max<size_t>(1, (size_t(all.len) + row - 1) / row));
    rgba.assign(all.ptr, all.ptr + all.len);
    rgba.resize(row * size_t(height));
}

WindProfile WindProfile::fromJson(const Json& j) {
    const ThreadMemory memory;
    Levels levels;
    float flutter = 1;
    check(nemi_fdg_sway_profile(fledge::detail::given(j.dump(-1)), levels.call(), &flutter));
    return levels.profile(flutter);
}

WindRig buildWindRig(const std::vector<WindNodeDesc>& desc, const WindProfile& profile, const WindMaskLibrary& masks, uint64_t seed) {
    if (desc.size() > kMaxNodes) throw std::length_error("wind rig node limit 65534");
    const ThreadMemory memory;
    const auto indexOf = [&](const std::string& name, int other) {
        const auto found = masks.find(name);
        return found ? int(*found) : other;
    };
    std::vector<SwayWish> wishes(desc.size());
    for (size_t i = 0; i < desc.size(); ++i) {
        wishes[i] = wish(desc[i]);
        if (!desc[i].mask.empty()) wishes[i].mask = indexOf(desc[i].mask, -2);
    }
    std::vector<SwayLevel> levels;
    for (const WindLevel& l : profile.levels) levels.push_back({indexOf(l.mask, -1), l.stiffness, l.flex});
    WindRig rig;
    rig.nodes.resize(desc.size());
    if (nemi_fdg_sway_build(list(wishes), list(levels), seed, list(rig.nodes), &rig.unitExponent)) {
        const std::string why = nemi_fdg_error();
        if (why.starts_with("level ")) (void)masks.require(profile.levels.at(size_t(std::stoi(why.substr(6)))).mask);
        if (why.starts_with("part ")) (void)masks.require(desc.at(size_t(std::stoi(why.substr(5)))).mask);
        throw std::invalid_argument(why);
    }
    return rig;
}

void packWindRig(const WindRig& rig, std::vector<uint8_t>& rgba, int& width, int& height) {
    if (rig.nodes.empty() || rig.nodes.size() > kMaxNodes) throw std::invalid_argument("wind rig size");
    width = kTextureWidth;
    height = int((1 + rig.nodes.size() * 4 + size_t(kTextureWidth) - 1) / size_t(kTextureWidth));
    rgba.assign(size_t(width) * size_t(height) * 4, 0);
    nemi_fdg_sway_pack(list(rig.nodes), rig.unitExponent, pixels(rgba));
}

WindRig decodeWindRig(const std::vector<uint8_t>& rgba, int width) {
    if (width != kTextureWidth || rgba.size() < 4) throw std::invalid_argument("wind rig texture");
    const int count = nemi_fdg_sway_count(pixels(rgba));
    if (count == 0) throw std::invalid_argument("wind rig texture header");
    WindRig rig;
    rig.unitExponent = rgba[2];
    rig.nodes.resize(size_t(count));
    nemi_fdg_sway_unpack(pixels(rgba), list(rig.nodes));
    return rig;
}

uint32_t encodeWindVertex(uint16_t node, float flutter, float legacyWeight) { return uint32_t(nemi_fdg_sway_colour(node, flutter, legacyWeight)); }

V3 PackedWindRig::offset(V3 p, V3 normal, uint32_t vertexColor, const WindDrawParams& w) const {
    return taken(nemi_fdg_sway_offset(pixels(rig_), bytes(atlas_), given(p), given(normal), int32_t(vertexColor), wind(w)));
}

uint64_t windTextureKey(const std::vector<uint8_t>& rgba) { return nemi_fdg_sway_key(bytes(rgba)); }

// ---------------------------------------------------------------- models

std::shared_ptr<WindMaskAtlas> WindMaskAtlas::fromLibrary(const WindMaskLibrary& lib) {
    auto a = std::make_shared<WindMaskAtlas>();
    auto pixels = std::make_shared<std::vector<uint8_t>>();
    lib.packAtlas(*pixels, a->width_, a->height_);
    a->key_ = windTextureKey(*pixels);
    a->masks_ = lib.size();
    a->rgba_ = std::move(pixels);
    return a;
}

bool WindMaskAtlas::upload(gfx::Device& dev) {
    if (tex_.valid()) return true;
    gfx::TextureDesc d;
    d.width = width_;
    d.height = height_;
    d.format = gfx::PixelFormat::RGBA8;
    d.filter = gfx::Filter::Nearest;
    d.repeat = false;
    d.mipmaps = false;
    d.data = rgba_->data();
    d.label = "wind mask atlas";
    tex_ = dev.createTexture(d);
    return tex_.valid();
}

namespace {
// Uploads may release CPU pixels; tools still need the bytes. Small, content-keyed and shared: 16 B per part, one entry per unique rig/atlas.
std::shared_ptr<const std::vector<uint8_t>> keptPixels(uint64_t key, std::shared_ptr<const std::vector<uint8_t>> pixels = {}) {
    static std::mutex lock;
    static std::map<uint64_t, std::shared_ptr<const std::vector<uint8_t>>> table;
    const std::lock_guard guard(lock);
    if (pixels) {
        if (table.size() >= 8192 && !table.count(key)) table.erase(table.begin());
        table[key] = pixels;
        return pixels;
    }
    const auto it = table.find(key);
    return it == table.end() ? nullptr : it->second;
}

uint64_t keyFromImageName(const std::string& name) {
    const auto at = name.find('#');
    if (at == std::string::npos) return 0;
    try {
        return std::stoull(name.substr(at + 1));
    } catch (...) {
        return 0;
    }
}

Image dataImage(const std::string& name, std::shared_ptr<const std::vector<uint8_t>> rgba, int w, int h) {
    Image img;
    img.name = name;
    img.width = w;
    img.height = h;
    img.sharedRgba = std::move(rgba);
    img.nearest = true;
    img.repeat = false;
    img.preserveAlphaCoverage = false;
    return img;
}

// Only a pure vertex-motion graph (unchanged fragment colour, e.g. the legacy crown wind) may be superseded; real material graphs are kept.
bool onlyMovesVertices(const Material& m) {
    if (!m.shaderGraph) return false;
    const auto it = m.shaderGraph->outputs.find("color");
    return it != m.shaderGraph->outputs.end() && it->second == "sg_input" && m.shaderGraph->outputs.size() <= 3 && m.shaderGraph->textures.size() <= 2;
}

// What a primitive draws with a material that flutters, moves with the leaves.
void flutterOf(const Model& model, const std::vector<std::string>& names, std::vector<float>& flutter) {
    std::vector<bool> on(model.materials.size());
    for (const auto& name : names)
        if (const int m = model.findMaterial(name); m >= 0) on[size_t(m)] = true;
    for (const auto& mesh : model.meshes)
        for (const auto& p : mesh.primitives)
            if (p.material >= 0 && size_t(p.material) < on.size() && on[size_t(p.material)])
                for (size_t i = p.firstVertex; i < std::min(size_t(p.firstVertex) + p.vertexCount, flutter.size()); ++i) flutter[i] = std::max(flutter[i], 1.f);
}

const WindRule* ruleOf(const WindModelSpec& spec, const std::string& name) {
    const auto lower = [](std::string s) {
        for (char& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
        return s;
    };
    const std::string own = lower(name);
    const WindRule* hit = nullptr; // the last one wins
    for (const WindRule& r : spec.rules) {
        const std::string p = lower(r.node);
        if (!p.empty() && p.back() == '*' ? own.starts_with(p.substr(0, p.size() - 1)) : p == own) hit = &r;
    }
    return hit;
}

// The vertices of a mesh and of its authored coarser forms.
void meshVertices(const Model& m, int mesh, std::vector<int>& ranges, std::vector<bool>& seen) {
    if (mesh < 0 || size_t(mesh) >= m.meshes.size() || seen[size_t(mesh)]) return;
    seen[size_t(mesh)] = true;
    for (const auto& p : m.meshes[size_t(mesh)].primitives)
        if (p.vertexCount) ranges.push_back(int(p.firstVertex)), ranges.push_back(int(p.firstVertex + p.vertexCount));
    for (const auto& lod : m.meshes[size_t(mesh)].lods) meshVertices(m, lod.mesh, ranges, seen);
}
} // namespace

WindBindReport bindWindRig(Model& model, const WindRig& rig, const WindMaskAtlas& atlas, const WindBinding& binding, std::vector<int> materials,
                           const WindMaskLibrary* library) {
    if (model.vb.valid()) throw std::logic_error("wind rig must be bound before GPU upload");
    if (model.skinned()) throw std::invalid_argument("wind rig: skinned models are not supported");
    if (binding.node.size() != model.vertices.size() || (!binding.flutter.empty() && binding.flutter.size() != model.vertices.size()))
        throw std::invalid_argument("wind rig binding size != model vertices");
    for (const auto& n : rig.nodes)
        if (n.mask >= atlas.masks()) throw std::invalid_argument("wind rig uses a mask missing from the atlas");
    WindBindReport rep;
    // The tables are named after their content, so identical prototypes can share them.
    auto pixels = std::make_shared<std::vector<uint8_t>>();
    int w = 0, h = 0;
    packWindRig(rig, *pixels, w, h);
    rep.rigKey = windTextureKey(*pixels);
    keptPixels(rep.rigKey, pixels);
    keptPixels(atlas.key(), atlas.rgba());
    const int rigImage = int(model.images.size());
    model.images.push_back(dataImage("wind-rig#" + std::to_string(rep.rigKey), pixels, w, h));
    Image masks = dataImage("wind-masks#" + std::to_string(atlas.key()), atlas.rgba(), atlas.width(), atlas.height());
    if (atlas.texture().valid()) {
        masks.tex = atlas.texture();
        masks.borrowedTexture = true;
    }
    model.images.push_back(std::move(masks));
    rep.vertices = size_t(nemi_fdg_sway_bind(list(model.vertices), list(binding.node), view(binding.flutter), list(rig.nodes),
                                             library ? bytes(library->masks()) : fl_arr_u8{}));
    if (materials.empty()) {
        std::vector<bool> used(model.materials.size());
        for (const auto& mesh : model.meshes)
            for (const auto& p : mesh.primitives)
                if (p.material >= 0 && size_t(p.material) < used.size()) used[size_t(p.material)] = true;
        for (size_t i = 0; i < used.size(); ++i)
            if (used[i]) materials.push_back(int(i));
    }
    for (int index : materials) {
        if (index < 0 || size_t(index) >= model.materials.size()) throw std::out_of_range("wind rig material index");
        Material& m = model.materials[size_t(index)];
        if (m.shaderGraph && m.shaderGraph != windRigGraph() && !onlyMovesVertices(m))
            throw std::invalid_argument("wind rig: material '" + m.name + "' already has a custom shader graph");
        if (m.vertexColors) ++rep.vertexColorMaterials;
        m.shaderGraph = windRigGraph();
        m.graphTextures[0] = rigImage;
        m.graphTextures[1] = rigImage + 1;
        m.vertexColors = false;
        m.vertexOcclusion = false;
        m.backOcclusion = false;
        ++rep.materials;
    }
    model.batching.mergeRigid = false; // one rig per model; never merge foreign rigs
    model.markMaterialChanged();
    rep.nodes = rig.nodes.size();
    return rep;
}

WindBinding bindNearest(const Model& model, const WindRig& rig, const std::vector<uint8_t>* include) {
    WindBinding b;
    b.node.resize(model.vertices.size());
    nemi_fdg_sway_nearest(list(model.vertices), include ? bytes(*include) : fl_arr_u8{}, list(rig.nodes), list(b.node));
    return b;
}

WindRig rigFromModelNodes(Model& model, const WindModelSpec& spec, const WindMaskLibrary& lib, WindBinding& binding) {
    if (model.vb.valid()) throw std::logic_error("wind rig must be built before GPU upload");
    if (model.skinned() || !model.clips.empty()) throw std::invalid_argument("wind rig from nodes: skinned/animated models keep live nodes");
    if (model.bindWorld.size() != model.nodes.size()) model.finalize();
    // Meshes must belong to one node (a shared mesh cannot carry two node ids).
    std::vector<int> owner(model.meshes.size(), -1);
    for (size_t n = 0; n < model.nodes.size(); ++n) {
        const int mesh = model.nodes[n].mesh;
        if (mesh < 0) continue;
        if (owner[size_t(mesh)] >= 0)
            throw std::invalid_argument("wind rig: mesh '" + model.meshes[size_t(mesh)].name + "' is used by several nodes; split it before rigging");
        owner[size_t(mesh)] = int(n);
    }
    binding.node.assign(model.vertices.size(), kNoNode);
    binding.flutter.assign(model.vertices.size(), 0.f);
    std::vector<int> part(model.nodes.size(), -1); // of each node, or of the nearest one above it
    std::vector<WindNodeDesc> desc;
    std::vector<uint8_t> moved(model.vertices.size());
    std::vector<int> order = model.order; // parents before children
    if (order.empty())
        for (size_t i = 0; i < model.nodes.size(); ++i) order.push_back(int(i));
    for (int n : order) {
        const auto& node = model.nodes[size_t(n)];
        const int above = node.parent < 0 ? -1 : part[size_t(node.parent)];
        part[size_t(n)] = above;
        if (node.mesh < 0) continue;
        const mat4& at = model.bindWorld[size_t(n)];
        std::vector<int> ranges;
        std::vector<bool> seen(model.meshes.size());
        meshVertices(model, node.mesh, ranges, seen);
        WindNodeDesc d;
        d.parent = above;
        d.pivot = {at.m[12], at.m[13], at.m[14]};
        d.tip = taken(nemi_fdg_sway_take(list(model.vertices), whole(ranges), items(std::span(&at, 1)), bytes(moved), int(desc.size()), list(binding.node)));
        if (const WindRule* rule = ruleOf(spec, node.name)) {
            d.mask = rule->mask;
            d.stiffness = rule->stiffness;
            d.flex = rule->flex;
            if (rule->flutter)
                for (size_t r = 0; r < ranges.size(); r += 2)
                    for (size_t i = size_t(ranges[r]); i < std::min(size_t(ranges[r + 1]), model.vertices.size()); ++i) binding.flutter[i] = *rule->flutter;
        }
        part[size_t(n)] = int(desc.size());
        desc.push_back(std::move(d));
    }
    if (desc.empty()) throw std::invalid_argument("wind rig: model has no mesh nodes");
    flutterOf(model, spec.flutterMaterials, binding.flutter);
    // Geometry is now in model space: every node becomes identity.
    for (auto& node : model.nodes) {
        node.t = {0, 0, 0};
        node.r = {};
        node.s = {1, 1, 1};
    }
    model.finalize();
    return buildWindRig(desc, spec.profile, lib, spec.seed);
}

std::optional<ModelWindRigView> findWindRig(const Model& model) {
    for (const auto& m : model.materials) {
        if (m.shaderGraph != windRigGraph()) continue;
        const int r = m.graphTextures[0], a = m.graphTextures[1];
        if (r < 0 || a < 0 || size_t(r) >= model.images.size() || size_t(a) >= model.images.size()) continue;
        const auto kept = [](const Image& i) { return i.sharedRgba ? i.sharedRgba : keptPixels(keyFromImageName(i.name)); };
        ModelWindRigView v;
        v.rig = kept(model.images[size_t(r)]);
        v.atlas = kept(model.images[size_t(a)]);
        if (!v.rig || !v.atlas) continue;
        v.rigWidth = model.images[size_t(r)].width;
        v.atlasWidth = model.images[size_t(a)].width;
        v.decoded = decodeWindRig(*v.rig, v.rigWidth);
        return v;
    }
    return std::nullopt;
}

void windRigDebugLines(const ModelWindRigView& view, const render::mat4& world, const WindDrawParams& params, std::vector<WindDebugLine>& out, int segments,
                       size_t maxParts) {
    segments = std::clamp(segments, 2, 16);
    const size_t before = out.size();
    out.resize(before + std::min(view.decoded.nodes.size(), maxParts) * size_t(segments));
    nemi_fdg_sway_lines(pixels(*view.rig), bytes(*view.atlas), list(view.decoded.nodes), items(std::span(&world, 1)), wind(params), segments,
                        items(std::span(out).subspan(before)));
}

std::shared_ptr<const WindProjectData> windProjectData(const FileReader& read, std::vector<std::string>* warnings) {
    static std::mutex lock;
    static std::map<std::string, std::shared_ptr<const WindProjectData>> cache;
    std::string masks, profiles;
    // Project root first, then a content/ mount (HTML Studio reader).
    if (read) {
        if (!read("wind/masks.json", masks)) read("content/wind/masks.json", masks);
        if (!read("wind/profiles.json", profiles)) read("content/wind/profiles.json", profiles);
    }
    const std::string key = masks + '\x1f' + profiles;
    const std::lock_guard guard(lock);
    if (const auto it = cache.find(key); it != cache.end()) return it->second;
    auto data = std::make_shared<WindProjectData>();
    const auto warned = [&](const char* file, const auto& work) {
        try {
            work();
        } catch (const std::exception& e) {
            if (warnings) warnings->push_back(std::string(file) + ": " + e.what());
        }
    };
    if (!masks.empty()) warned("wind/masks.json", [&] { data->masks.loadText(masks); });
    if (!profiles.empty()) warned("wind/profiles.json", [&] {
        const ThreadMemory memory;
        struct To {
            Levels levels;
            WindProjectData& data;
        } to{{}, *data};
        check(nemi_fdg_sway_profiles(fledge::detail::given(profiles), to.levels.call(),
                                     {[](void* at, fl_str name, float flutter) {
                                          To& to = *static_cast<To*>(at);
                                          to.data.profiles[text(name)] = to.levels.profile(flutter);
                                      },
                                      &to}));
    });
    data->atlas = WindMaskAtlas::fromLibrary(data->masks);
    if (cache.size() > 16) cache.clear();
    cache[key] = data;
    return data;
}

WindModelSpec parseWindSpec(const std::string& json, const WindProjectData& project) {
    const ThreadMemory memory;
    struct To {
        const WindProjectData& project;
        WindModelSpec spec;
        Levels levels;
        bool named = false;
    } to{project, {}, {}};
    SwaySpec found{};
    check(nemi_fdg_sway_model(
        fledge::detail::given(json), to.levels.call(),
        {[](void* at, fl_str name) {
             To& to = *static_cast<To*>(at);
             const auto it = to.project.profiles.find(text(name));
             if (it == to.project.profiles.end()) return false;
             to.spec.profile = it->second;
             return to.named = true;
         },
         &to},
        {[](void* at, fl_str name) { return static_cast<To*>(at)->project.masks.find(text(name)).has_value(); }, &to},
        {[](void* at, fl_str node, fl_str mask, SwayRule r) {
             WindRule rule;
             rule.node = text(node);
             rule.mask = text(mask);
             if (r.own_stiffness) rule.stiffness = r.stiffness;
             if (r.own_flex) rule.flex = r.flex;
             if (r.own_flutter) rule.flutter = r.flutter;
             static_cast<To*>(at)->spec.rules.push_back(std::move(rule));
         },
         &to},
        {[](void* at, fl_str name) { static_cast<To*>(at)->spec.flutterMaterials.push_back(text(name)); }, &to},
        {[](void* at, fl_str name) { static_cast<To*>(at)->spec.materials.push_back(text(name)); }, &to},
        {[](void* at, fl_str name, fl_str mask, SwayWish w) {
             WindNodeDesc d;
             d.pivot = taken(w.pivot);
             d.tip = taken(w.tip);
             d.parent = w.parent;
             d.mask = text(mask);
             if (w.own_stiffness) d.stiffness = w.stiffness;
             if (w.own_flex) d.flex = w.flex;
             WindModelSpec& spec = static_cast<To*>(at)->spec;
             spec.skeletonNames.push_back(text(name));
             spec.skeleton.push_back(std::move(d));
         },
         &to},
        &found));
    if (!to.named) to.spec.profile = to.levels.profile(found.flutter);
    to.spec.seed = uint64_t(found.seed);
    return to.spec;
}

WindBindReport applyWindSpec(Model& model, const WindModelSpec& spec, const WindProjectData& project) {
    WindBinding binding;
    WindRig rig;
    if (!spec.skeleton.empty()) {
        rig = buildWindRig(spec.skeleton, spec.profile, project.masks, spec.seed);
        binding = bindNearest(model, rig);
        binding.flutter.assign(model.vertices.size(), 0.f);
        flutterOf(model, spec.flutterMaterials, binding.flutter);
    } else {
        rig = rigFromModelNodes(model, spec, project.masks, binding);
    }
    std::vector<int> materials;
    for (const auto& name : spec.materials) {
        const int m = model.findMaterial(name);
        if (m < 0) throw std::invalid_argument("wind spec: unknown material '" + name + "'");
        materials.push_back(m);
    }
    return bindWindRig(model, rig, *project.atlas, binding, materials, &project.masks);
}

bool applyWindSidecar(Model& model, const std::string& path, const FileReader& read, std::vector<std::string>* warnings) {
    std::string json;
    if (!read || !read(path + ".wind.json", json)) return false;
    try {
        const auto project = windProjectData(read, warnings);
        applyWindSpec(model, parseWindSpec(json, *project), *project);
        return true;
    } catch (const std::exception& e) {
        if (warnings) warnings->push_back(path + ".wind.json: " + e.what());
        return false;
    }
}

} // namespace nemi::render::wind
