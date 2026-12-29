#include "SceneBuilder.h"
#include <algorithm>
#include "engine/fledge/JsonOut.h"
#include "engine/fledge/RulesDoc.h"
#include "LightmapUnwrap.h"

namespace nemi::bake {
using namespace fledge::detail;

namespace {
struct Hasher {
    uint64_t h = 1469598103934665603ull;
    void bytes(const void* p, size_t n) { h = fnv1a(p, n, h); }
    template <class T> void pod(const T& v) { bytes(&v, sizeof v); }
    void f3(float3 v) { pod(v.x); pod(v.y); pod(v.z); }
    void str(const std::string& s) { const uint64_t n = s.size(); pod(n); bytes(s.data(), s.size()); }
};
} // namespace

uint64_t hashBakeInput(const BakeScene& sc, const BakeSettings& s) {
    Hasher h;
    h.str("aiverse-lightbake-1");
    h.str(settingsToJson(s));
    h.pod(sc.sourceHash);
    for (const auto& m : sc.materials) {
        h.f3(m.albedo); h.f3(m.emissive); h.pod(m.alphaCutoff); h.pod(m.doubleSided); h.pod(m.vertexColors);
        if (m.texture) { h.pod(m.texture->width); h.pod(m.texture->height); h.bytes(m.texture->rgba.data(), m.texture->rgba.size()); }
    }
    for (const auto& m : sc.meshes) {
        h.bytes(m.pos.data(), m.pos.size() * sizeof(float3)); h.bytes(m.nrm.data(), m.nrm.size() * sizeof(float3));
        h.bytes(m.uv.data(), m.uv.size() * sizeof(float2)); h.bytes(m.uv2.data(), m.uv2.size() * sizeof(float2));
        h.pod(uint64_t(m.colors.size())); h.bytes(m.colors.data(), m.colors.size() * sizeof(uint32_t));
        h.bytes(m.idx.data(), m.idx.size() * 4); h.bytes(m.triMaterial.data(), m.triMaterial.size() * 2);
    }
    for (const auto& i : sc.instances) { h.pod(i.mesh); h.bytes(i.world.m, sizeof i.world.m); h.pod(i.key); h.pod(i.receive); h.pod(i.cast); h.pod(i.scale); h.bytes(i.materials.data(), i.materials.size() * 2); }
    h.pod(sc.sun.on); h.f3(sc.sun.dir); h.f3(sc.sun.color); h.pod(sc.sun.angle);
    h.f3(sc.sky.sky); h.f3(sc.sky.ground); h.pod(sc.sky.intensity);
    for (const auto& l : sc.lights) { h.f3(l.pos); h.f3(l.color); h.pod(l.radius); h.f3(l.dir); h.pod(l.cosOuter); h.pod(l.cosInner); h.pod(l.bakedOnly); }
    h.pod(sc.terrain.instance); h.bytes(sc.terrain.origin, sizeof sc.terrain.origin); h.bytes(sc.terrain.extent, sizeof sc.terrain.extent);
    return h.h;
}

namespace {
// In the order of bake_files.fdg; the same list for both ways.
template <class Settings, class Fn> void eachSetting(Settings& s, Fn&& fn) {
    fn(s.mode); fn(s.texelsPerUnit); fn(s.pageSize); fn(s.minRegion); fn(s.maxRegion); fn(s.padding); fn(s.samples); fn(s.bounces);
    fn(s.aoDistance); fn(s.aoStrength); fn(s.denoise); fn(s.indirectIntensity); fn(s.maskSamples); fn(s.probeSpacing); fn(s.probeHeight);
    fn(s.probeSamples); fn(s.maxProbes); fn(s.threads); fn(s.seed); fn(s.rgbmRange); fn(s.followDaylight); fn(s.directional);
}
std::vector<double> numbers(const BakeSettings& s) {
    std::vector<double> out;
    eachSetting(s, [&](const auto& v) { out.push_back(double(v)); });
    return out;
}
} // namespace

std::string settingsToJson(const BakeSettings& s) {
    const auto all = numbers(s);
    const ThreadMemory memory;
    return fledge::jsonFrom(nemi_fdg_bake_settings_out(items(std::span(all)))).dump(-1);   // threads are not part of the result (bit-identical for any count)
}

bool settingsFromJson(const std::string& text, BakeSettings& s, std::string& error) {
    Json j;
    try { j = Json::parse(text.empty() ? "{}" : text); } catch (const std::exception& e) { error = std::string("bake settings: ") + e.what(); return false; }
    auto all = numbers(s);
    const ThreadMemory memory;
    const fledge::RulesDoc doc(j);
    fl_str wrong{};
    fledge::RulesDoc::done(nemi_fdg_bake_settings_in(doc.texts(), doc.spots(), items(std::span(all)), &wrong));
    const double* at = all.data();
    eachSetting(s, [&](auto& v) { v = std::remove_reference_t<decltype(v)>(*at++); });
    if (wrong.len) error = fledge::detail::text(wrong);
    return !wrong.len;
}

// ---------------------------------------------------------------- scene builder

SceneBuilder::Loaded* SceneBuilder::load(const std::string& path, std::string& error) {
    if (auto it = models_.find(path); it != models_.end()) return it->second.model ? &it->second : nullptr;
    Loaded& l = models_[path];
    try {
        std::vector<std::string> warn;
        if (path.starts_with("surface:")) {
            if (!generatedModel || !(l.model = generatedModel(path))) {
                error = "Missing static surface: " + path;
                return nullptr;
            }
        } else if (path.starts_with("shape:")) {
            const auto file = render::lightmapSidecar(path);
            if (file.empty() || !generatedModel || !(l.model = generatedModel(path))) {
                error = "Unknown generated model: " + path;
                return nullptr;
            }
            std::string bytes;
            if (read_ && read_(file, bytes)) render::applyLightmapUvs(*l.model,bytes);
        } else l.model = render::loadModel(path, read_, &warn);
        for (auto& w : warn) if (w.find(".lmuv") != std::string::npos) warnings.push_back(w);
    } catch (const std::exception& e) {
        error = e.what();
        return nullptr;
    }
    render::Model& m = *l.model;
    std::string sidecar, err;
    const int n = unwrapLightmapUvs(m, tpu_, 2, sidecar, err);
    if (n < 0) warnings.push_back(err);
    if (n > 0) {
        ++unwrapped;
        const auto file = render::lightmapSidecar(path);
        if (!write_ || !write_(file, sidecar)) warnings.push_back(file + ": could not be written (the game will not find these lightmap UVs)");
    }
    scene_.sources.push_back(path);
    // one bake mesh per model mesh (object space)
    l.meshIndex.assign(m.meshes.size(), -1);
    for (size_t mi = 0; mi < m.meshes.size(); ++mi) {
        const auto& md = m.meshes[mi];
        bool skinned = false;
        for (const auto& p : md.primitives) skinned |= !p.jointPalette.empty();
        if (skinned || md.primitives.empty()) continue;
        BakeMesh bm;
        const bool lmuv = render::meshHasLightmapUv(m, int(mi));
        for (const auto& p : md.primitives) {
            const uint32_t base = uint32_t(bm.pos.size());
            uint32_t first = 0, count = 0;
            render::primitiveVertexRange(m, p, first, count);
            for (uint32_t v = 0; v < count; ++v) {
                const auto& mv = m.vertices[first + v];
                bm.pos.push_back(mv.pos); bm.nrm.push_back(mv.nrm); bm.uv.push_back(mv.uv); bm.colors.push_back(mv.color);
                if (lmuv) bm.uv2.push_back(render::lightmapUv(mv));
            }
            for (uint32_t i = 0; i < p.indexCount; ++i) bm.idx.push_back(m.indices[p.firstIndex + i] - first + base);
            bm.triMaterial.insert(bm.triMaterial.end(), p.indexCount / 3, uint16_t(std::max(p.material, 0)));   // model material index (BakeInstance::materials maps it)
        }
        l.meshIndex[mi] = int(scene_.meshes.size());
        scene_.meshes.push_back(std::move(bm));
    }
    return &l;
}

int SceneBuilder::material(Loaded& l, const render::Material& mt, int) {
    BakeMaterial bm;
    bm.albedo = {mt.baseColor.x, mt.baseColor.y, mt.baseColor.z};
    bm.emissive = mt.emissive * mt.emissiveStrength;
    bm.doubleSided = mt.doubleSided;
    bm.vertexColors = mt.vertexColors;
    if (mt.shading == render::ShadingModel::Unlit) { bm.emissive = bm.albedo; bm.albedo = {0, 0, 0}; }   // unlit surfaces glow with their colour
    // This builder imports offline assets. A live graph image cannot be
    // copied into the index-keyed CPU cache (it would copy GPU ownership).
    const auto* source=render::resolveMaterialImage(*l.model,mt,&render::Material::baseTex);
    std::string texName;
    if(source&&!render::runtimeGraphImage(*source)&&!source->rgba.empty()){
        texName = l.model->path + "#" + std::to_string(mt.baseTex);
        auto& img = images_[texName];
        if (!img) img = std::make_shared<render::Image>(*source);
        bm.texture = img;
        if (mt.alpha == render::AlphaMode::Mask) bm.alphaCutoff = mt.alphaCutoff;
    }
    // identical materials (by content) share one entry: deterministic, whatever object holds them
    uint64_t key = fnv1a(texName.data(), texName.size());
    key = fnv1a(&bm.albedo, sizeof bm.albedo, key); key = fnv1a(&bm.emissive, sizeof bm.emissive, key);
    key = fnv1a(&bm.alphaCutoff, sizeof bm.alphaCutoff, key); key = fnv1a(&bm.doubleSided, sizeof bm.doubleSided, key);
    key = fnv1a(&bm.vertexColors, sizeof bm.vertexColors, key);
    if (auto it = materialIds_.find(key); it != materialIds_.end()) return it->second;
    const int id = int(scene_.materials.size());
    scene_.materials.push_back(std::move(bm));
    materialIds_[key] = id;
    return id;
}

bool SceneBuilder::addModel(const std::string& path, const std::vector<mat4>& nodeWorld, const std::vector<render::Material>* overrides,
                            bool receive, float scale, std::string& error, const std::vector<uint8_t>* nodeMask) {
    Loaded* l = load(path, error);
    if (!l) return false;
    const render::Model& m = *l->model;
    const auto& mats = overrides && overrides->size() >= m.materials.size() ? *overrides : m.materials;
    std::vector<uint16_t> map(m.materials.size());
    for (size_t k = 0; k < map.size(); ++k) map[k] = uint16_t(material(*l, mats[k], int(k)));
    for (size_t n = 0; n < m.nodes.size() && n < nodeWorld.size(); ++n) {
        const int mesh = m.nodes[n].mesh;
        if (mesh < 0 || size_t(mesh) >= l->meshIndex.size() || l->meshIndex[size_t(mesh)] < 0) continue;
        if (nodeMask && (n >= nodeMask->size() || !(*nodeMask)[n])) continue;
        BakeInstance in;
        in.mesh = l->meshIndex[size_t(mesh)];
        in.materials = map;
        in.world = nodeWorld[n];
        in.key = lightmapRegionKey(path, int(n), nodeWorld[n]);
        in.receive = receive && !scene_.meshes[size_t(in.mesh)].uv2.empty();
        in.scale = scale;
        in.name = path + ":" + m.nodes[n].name;
        scene_.instances.push_back(std::move(in));
    }
    return true;
}

void SceneBuilder::addTerrain(const std::function<float(float, float)>& heightAt, float x0, float z0, float ex, float ez, float step, float3 albedo) {
    addTerrain(heightAt, {}, 0, 0, 1, x0, z0, ex, ez, step, albedo);
}

void SceneBuilder::addTerrain(std::span<const float> heights, int nx, int nz, float ex, float ez, float step, float3 albedo) {
    addTerrain({}, heights, nx, nz, step, 0, 0, ex, ez, step, albedo);
}

void SceneBuilder::addTerrain(const std::function<float(float, float)>& heightAt, std::span<const float> heights, int nx, int nz, float between,
                              float x0, float z0, float ex, float ez, float step, float3 albedo) {
    const ThreadMemory memory;
    const auto sides = nemi_fdg_bake_ground_sides(ex, ez, step);
    const size_t w = size_t(sides.ptr[0]), h = size_t(sides.ptr[1]);
    BakeMesh bm;
    bm.pos.resize(w * h);
    bm.nrm.resize(w * h);
    bm.uv.resize(w * h);
    bm.idx.resize((w - 1) * (h - 1) * 6);
    nemi_fdg_bake_ground_mesh(nx, nz, between, view(heights),
                              {[](void* to, float x, float z) { return (*static_cast<const std::function<float(float, float)>*>(to))(x, z); },
                               const_cast<std::function<float(float, float)>*>(&heightAt)},
                              x0, z0, ex, ez, int32_t(w), items(std::span(bm.pos)), items(std::span(bm.nrm)), items(std::span(bm.uv)), view(bm.idx));
    bm.uv2 = bm.uv;
    BakeMaterial mt; mt.albedo = albedo;
    bm.triMaterial.assign(bm.idx.size() / 3, uint16_t(scene_.materials.size()));
    scene_.materials.push_back(mt);
    BakeInstance in;
    in.mesh = int(scene_.meshes.size());
    in.name = "terrain";
    scene_.meshes.push_back(std::move(bm));
    scene_.terrain.instance = int(scene_.instances.size());
    scene_.terrain.origin[0] = x0; scene_.terrain.origin[1] = z0;
    scene_.terrain.extent[0] = ex; scene_.terrain.extent[1] = ez;
    scene_.instances.push_back(std::move(in));
}

} // namespace nemi::bake
