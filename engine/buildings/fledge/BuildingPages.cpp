// engine/buildings/BuildingTextureAtlas.h and BuildingVisualGroups.h in Fledge: building_pages.fdg.
#include "engine/fledge/Call.h"
#include "engine/buildings/BuildingTextureAtlas.h"
#include "engine/buildings/BuildingVisualGroups.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::lib::systems {
using namespace fledge::detail;

BuildingAtlas buildUniqueBuildingAtlas(const StyledMesh& source) {
    const size_t triangles = source.triangles();
    if (triangles == 0 || triangles > 50000) throw std::runtime_error("Unique atlas requires 1..50000 triangles");
    std::vector<PageChart> charts;
    std::vector<PagePlace> corners;
    std::vector<uint8_t> used(source.materials.size());
    charts.reserve(triangles), corners.reserve(3 * triangles);
    for (const auto& part : source.parts) {
        if (part.material < 0 || size_t(part.material) >= source.materials.size() || part.indices.size() % 3)
            throw std::runtime_error("Invalid atlas material or triangle");
        const auto& m = source.materials[size_t(part.material)];
        if (m.surfacePattern.empty() || !validBuildingSurfacePattern(m.surfacePattern) || !validBuildingSurfaceResolution(m.surfaceResolution) ||
            m.uvRotation != 0.f || m.uvScale[0] <= 0.f || m.uvScale[1] <= 0.f || !m.textures.baseColor.empty() || !m.textures.metallicRoughness.empty() ||
            !m.textures.normal.empty() || !m.textures.occlusion.empty() || !m.textures.emissive.empty())
            throw std::runtime_error("Unique atlas supports procedural surfaces with positive UV scale, no UV rotation or imported textures");
        for (const uint32_t i : part.indices) {
            if (i >= source.vertices.size()) throw std::runtime_error("Invalid atlas vertex");
            const auto& uv = source.vertices[i].uv;
            corners.push_back({uv[0] * m.uvScale[0] + m.uvOffset[0], uv[1] * m.uvScale[1] + m.uvOffset[1]});
        }
        PageChart chart{};
        chart.material = part.material;
        charts.resize(charts.size() + part.indices.size() / 3, chart);
        if (!part.indices.empty()) used[size_t(part.material)] = 1;
    }
    BuildingAtlas result;
    {
        const ThreadMemory memory;
        result.size = nemi_fdg_page_lay(items(std::span(corners)), items(std::span(charts)), items(std::span(corners)));
    }
    if (result.size < 0) throw std::runtime_error("Atlas UV outside supported range");
    if (result.size == 0) throw std::runtime_error("Unique building atlas exceeds one 2048 page; use tiled textures");
    result.charts = charts.size();
    auto& mesh = result.mesh;
    mesh.materials = source.materials;
    std::copy_n(source.boundsMin, 3, mesh.boundsMin), std::copy_n(source.boundsMax, 3, mesh.boundsMax);
    for (auto& m : mesh.materials) m.uvScale = {1, 1}, m.uvOffset = {0, 0}, m.uvRotation = 0;
    mesh.vertices.reserve(corners.size());
    for (const auto& part : source.parts) {
        auto& to = mesh.parts.emplace_back();
        to.material = part.material;
        to.indices.reserve(part.indices.size());
        for (const uint32_t i : part.indices) {
            const uint32_t next = uint32_t(mesh.vertices.size());
            auto& v = mesh.vertices.emplace_back(source.vertices[i]);
            v.uv[0] = corners[next].u, v.uv[1] = corners[next].v;
            to.indices.push_back(next);
        }
    }
    // One material source at a time, four common atlas images.
    for (size_t channel = 0; channel < kBuildingSurfaceChannels.size(); ++channel) {
        auto& target = result.maps[channel];
        target.width = target.height = result.size;
        target.rgba.resize(size_t(result.size) * size_t(result.size) * 4);
        const ThreadMemory memory;
        if (channel == 2) nemi_fdg_page_fill(items(std::span(target.rgba)), 128, 128, 255, 255);
        else nemi_fdg_page_fill(items(std::span(target.rgba)), 255, 255, 255, 255);
        for (size_t m = 0; m < used.size(); ++m) {
            if (!used[m]) continue;
            const auto& material = source.materials[m];
            const auto pattern =
                generateBuildingSurface(material.surfacePattern, material.id, material.surfaceSeed, kBuildingSurfaceChannels[channel], material.surfaceResolution);
            if (pattern.rgba.empty()) throw std::runtime_error("Cannot bake atlas source");
            nemi_fdg_page_paint(items(std::span(target.rgba)), result.size, items(std::span(charts)), int(m), items(std::span(pattern.rgba)), pattern.width);
        }
    }
    return result;
}

std::vector<BuildingVisualGroup> buildingVisualGroups(const StyledStructure& source, const StyledMesh& output) {
    const auto& m = source.mesh;
    if (m.parts.size() != output.parts.size() || m.materials.size() != output.materials.size()) throw std::invalid_argument("Room partition mesh layout changed");
    std::map<std::string, int> rooms;
    for (const auto& r : source.roomVisualRanges) {
        if (r.roomId.empty() || r.roomId == "building-shell" || !r.vertexCount || r.firstVertex > m.vertices.size() || r.vertexCount > m.vertices.size() - r.firstVertex)
            throw std::invalid_argument("Invalid room visual range");
        rooms.try_emplace(r.roomId, 0);
    }
    if (rooms.size() > 128) throw std::invalid_argument("Room partition budget exceeded");
    std::vector<BuildingVisualGroup> groups(1);
    groups.front().name = "building-shell";
    for (auto& [id, index] : rooms) index = int(groups.size()), groups.push_back({id, {}});
    std::vector<RoomRange> ranges;
    for (const auto& r : source.roomVisualRanges) ranges.push_back({.first = int(r.firstVertex), .count = int(r.vertexCount), .room = rooms.at(r.roomId)});
    std::vector<RoomPart> parts;
    std::vector<uint32_t> before, after;
    for (size_t p = 0; p < m.parts.size(); ++p) {
        const auto &a = m.parts[p], &b = output.parts[p];
        if (a.material != b.material || a.material < 0 || size_t(a.material) >= m.materials.size() || a.indices.size() % 3 || a.indices.size() != b.indices.size())
            throw std::invalid_argument("Room partition triangle layout changed");
        parts.push_back({.material = a.material, .count = int(a.indices.size())});
        before.insert(before.end(), a.indices.begin(), a.indices.end()), after.insert(after.end(), b.indices.begin(), b.indices.end());
    }
    std::vector<uint32_t> sorted(before.size());
    const ThreadMemory memory;
    const auto found = nemi_fdg_room_groups(items(std::span(ranges)), int(m.vertices.size()), items(std::span(parts)), int(m.materials.size()), view(before),
                                            view(after), int(output.vertices.size()), view(sorted));
    size_t first = 0;
    for (const RoomGroup& g : std::span(found.ptr, size_t(found.len))) {
        if (g.room == -1) throw std::invalid_argument("Overlapping room visual ranges");
        if (g.room == -2) throw std::invalid_argument("Room triangle crosses visual owners");
        if (g.room == -3) throw std::invalid_argument("Invalid room output vertex");
        groups[size_t(g.room)].indices[g.material].assign(sorted.begin() + int64_t(first), sorted.begin() + int64_t(first + size_t(g.count)));
        first += size_t(g.count);
    }
    return groups;
}
} // namespace nemi::lib::systems
