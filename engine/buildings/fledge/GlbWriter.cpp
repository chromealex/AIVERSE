// engine/buildings/BuildingGlbWriter.h in Fledge: glb_out.fdg. Here is what the parts of a building are for the file.
#include "engine/buildings/BuildingGlbWriter.h"
#include "engine/buildings/BuildingPngEncoder.h"
#include "engine/buildings/BuildingVisualGroups.h"
#include "engine/fledge/Call.h"
#include <cmath>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace nemi::lib::systems::buildingExport {
using namespace fledge::detail;

namespace {
std::string png(const BuildingSurfacePixels& p) {
    const auto bytes = nemi::building::encodeBuildingPngRgba(p.rgba, p.width, p.height);
    return {bytes.begin(), bytes.end()};
}
} // namespace

int Glb::picture(const std::string& key, const std::function<std::string()>& make) {
    if (const auto it = pictureOf_.find(key); it != pictureOf_.end()) return it->second;
    pictures_.push_back(make());
    return pictureOf_[key] = int(pictures_.size()) - 1;
}

int Glb::generated(const StyleMaterial& m, int channel) {
    if (atlas_) return atlas_[channel];
    const auto kind = static_cast<BuildingSurfaceChannel>(channel);
    const std::string tail = ":" + std::to_string(m.surfaceSeed) + ":" + std::to_string(channel);
    if (!m.signText.empty())
        return picture("sign:" + m.signText + tail, [&] { return png(generateBuildingSignSurface(m.signText, m.surfaceSeed, kind, 512, 128)); });
    if (m.surfacePattern.empty()) return -1;
    return picture("surface:" + m.id + ":" + m.surfacePattern + ":" + std::to_string(m.surfaceResolution) + tail, [&] {
        const auto pixels = generateBuildingSurface(m.surfacePattern, m.id, m.surfaceSeed, kind, m.surfaceResolution);
        if (pixels.rgba.empty()) throw std::runtime_error("Cannot generate authored PBR surface");
        return png(pixels);
    });
}

int Glb::look(const StyleMaterial& m, bool early) {
    const auto texture = [&](const std::string& guid) {
        if (guid.empty()) return -1;
        return picture("guid:" + guid, [&] {
            std::vector<uint8_t> bytes;
            std::string issue;
            if (!textureReader || !textureReader(guid, bytes, issue)) throw std::runtime_error(issue.empty() ? "GLB texture asset unresolved: " + guid : issue);
            return std::string(bytes.begin(), bytes.end());
        });
    };
    Look l{m, {}, early};
    const std::string* own[] = {&m.textures.baseColor, &m.textures.metallicRoughness, &m.textures.normal, &m.textures.occlusion};
    for (int i = 0; i < 4; ++i) l.pictures[i] = own[i]->empty() ? generated(m, i) : texture(*own[i]);
    l.pictures[4] = texture(m.textures.emissive);
    looks_.push_back(std::move(l));
    return int(looks_.size()) - 1;
}

int Glb::points(const StyledMesh& m) {
    static_assert(sizeof(StyledVertex) == 8 * sizeof(float));
    const int first = int(points_.size() / 8);
    const auto* from = reinterpret_cast<const float*>(m.vertices.data());
    points_.insert(points_.end(), from, from + m.vertices.size() * 8);
    return first;
}

void Glb::part(int look, const std::vector<uint32_t>& corners) {
    parts_.push_back({look, int(corners_.size()), int(corners.size())});
    corners_.insert(corners_.end(), corners.begin(), corners.end());
    ++meshes_.back().parts;
}

Glb::Mesh& Glb::mesh(const StyledMesh& m, const std::string& name, int firstPoint) {
    Mesh& out = meshes_.emplace_back();
    out.name = name, out.firstPoint = firstPoint, out.points = int(m.vertices.size()), out.firstPart = int(parts_.size());
    std::copy_n(m.boundsMin, 3, out.low), std::copy_n(m.boundsMax, 3, out.high);
    return out;
}

void Glb::add(const StyledMesh& m, const std::string& name, const StyledStructure* source) {
    if (m.vertices.empty()) return;
    const int first = points(m);
    std::vector<int> looks(m.materials.size(), -1);
    const auto put = [&](int material, const std::vector<uint32_t>& corners) {
        if (corners.empty()) return;
        if (material < 0 || size_t(material) >= looks.size()) throw std::invalid_argument("Invalid GLB primitive");
        int& l = looks[size_t(material)];
        if (l < 0) l = look(m.materials[size_t(material)], false);
        part(l, corners);
    };
    if (source && !source->roomVisualRanges.empty()) {
        for (const auto& group : buildingVisualGroups(*source, m)) {
            mesh(m, group.name, first);
            for (const auto& [material, corners] : group.indices) put(material, corners);
        }
    } else {
        mesh(m, name, first);
        for (const auto& p : m.parts) put(p.material, p.indices);
    }
}

void Glb::addAtlas(const BuildingAtlas& atlas, const std::string& name, const StyledStructure* source) {
    int pages[4];
    for (size_t i = 0; i < 4; ++i) pages[i] = picture("atlas:" + std::to_string(pictures_.size()), [&] { return png(atlas.maps[i]); });
    struct Use {
        const int*& atlas;
        ~Use() { atlas = nullptr; }
    } use{atlas_};
    atlas_ = pages;
    add(atlas.mesh, name, source);
}

void Glb::addSemanticLods(const StyledStructure& building, const std::string& name) {
    const auto& base = building.mesh;
    if (base.vertices.empty() || !base.triangles() || building.visualLods.size() > 3) throw std::invalid_argument("Invalid building LOD base or level count");
    float previous = std::numeric_limits<float>::infinity();
    size_t triangles = base.triangles();
    uint32_t detail = 0;
    std::vector<const StyledMesh*> all{&base};
    for (const auto& level : building.visualLods) {
        const auto& m = level.mesh;
        if (!std::isfinite(level.maxPixels) || level.maxPixels <= 0 || level.maxPixels >= previous || level.detailLevel <= detail || !m.triangles() ||
            m.triangles() >= triangles || m.vertices.empty() || m.materials != base.materials)
            throw std::invalid_argument("Invalid semantic GLB LOD");
        previous = level.maxPixels, triangles = m.triangles(), detail = level.detailLevel;
        all.push_back(&m);
    }
    std::vector<int> looks(base.materials.size(), -2);
    for (const auto* m : all)
        for (const auto& p : m->parts) {
            if (p.indices.empty()) continue;
            if (p.material < 0 || size_t(p.material) >= looks.size()) throw std::invalid_argument("Invalid GLB primitive");
            looks[size_t(p.material)] = -1;
        }
    for (size_t i = 0; i < looks.size(); ++i)
        if (looks[i] == -1) looks[i] = look(base.materials[i], true);
    for (size_t i = 0; i < all.size(); ++i) {
        Mesh& out = mesh(*all[i], i ? name + "/lod" + std::to_string(building.visualLods[i - 1].detailLevel) : name, points(*all[i]));
        if (i) out.node = false, out.maxPixels = building.visualLods[i - 1].maxPixels;
        else out.levels = int(all.size()) - 1;
        for (const auto& p : all[i]->parts)
            if (!p.indices.empty()) part(looks[size_t(p.material)], p.indices);
    }
}

void Glb::addLights(const std::vector<StyledBuildingLight>& lights) { lights_.insert(lights_.end(), lights.begin(), lights.end()); }

void Glb::finish(const std::function<void(const uint8_t*, size_t)>& take) const {
    const auto three = [](const auto& v) { return vec3{v[0], v[1], v[2]}; };
    GivenTexts names, lookNames, lightNames, pictures(pictures_);
    std::vector<GlbMesh> meshes;
    std::vector<GlbPart> parts;
    std::vector<GlbLook> looks;
    std::vector<GlbLight> lights;
    for (const Mesh& m : meshes_) {
        names.list.push_back(given(m.name));
        meshes.push_back({.first_point = m.firstPoint, .points = m.points, .first_part = m.firstPart, .parts = m.parts, .levels = m.levels,
                          .low = three(m.low), .high = three(m.high), .most = m.maxPixels, .node = m.node});
    }
    for (const Part& p : parts_) parts.push_back({.look = p.look, .first = p.first, .count = p.count});
    for (const Look& l : looks_) {
        const auto& m = l.material;
        lookNames.list.push_back(given(m.id));
        GlbLook g{};
        g.color = three(m.color), g.glow = three(m.emissive), g.turn = {m.uvScale[0], m.uvScale[1], m.uvOffset[0], m.uvOffset[1]}, g.angle = m.uvRotation;
        g.metallic = m.metallic, g.roughness = m.roughness, g.strength = m.emissiveStrength, g.normal_scale = m.normalScale, g.hollow = m.occlusionStrength;
        g.base = l.pictures[0], g.rough = l.pictures[1], g.normal = l.pictures[2], g.shade = l.pictures[3], g.light = l.pictures[4], g.early = l.early;
        looks.push_back(g);
    }
    for (const auto& l : lights_) {
        lightNames.list.push_back(given(l.id));
        GlbLight g{};
        g.at = three(l.position), g.color = three(l.color), g.intensity = l.intensity, g.range = l.range;
        lights.push_back(g);
    }
    const ThreadMemory memory;
    fl_arr_u8 out{};
    if (nemi_fdg_glb_write(items(std::span(points_)), items(std::span(corners_)), items(std::span(meshes)), names, items(std::span(parts)), items(std::span(looks)),
                           lookNames, pictures, items(std::span(lights)), lightNames, &out))
        throw std::runtime_error(nemi_fdg_error());
    take(out.ptr, size_t(out.len));
}

std::vector<uint8_t> Glb::file() const {
    std::vector<uint8_t> out;
    finish([&](const uint8_t* bytes, size_t n) { out.assign(bytes, bytes + n); });
    return out;
}

void Glb::write(const std::string& path) const {
    finish([&](const uint8_t* bytes, size_t n) {
        std::ofstream f(path, std::ios::binary);
        f.write(reinterpret_cast<const char*>(bytes), std::streamsize(n));
        if (!f) throw std::runtime_error("cannot write " + path);
    });
}
} // namespace nemi::lib::systems::buildingExport
