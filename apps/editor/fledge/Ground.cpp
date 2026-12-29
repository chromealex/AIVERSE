#include "Ground.h"
#include "Call.h"
#include "engine/render/MeshBuilder.h"
#include <array>

namespace nemi::fledge {
using namespace detail;

// The functions for one height are called for each point of a mesh: their memory stays until the thread ends.
static void keepUntilThreadEnds() {
    thread_local const EditorMemory memory;
    (void)memory;
}

float groundCorner(const GroundOfMap& map, int x, int z) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_corner(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level, x, z);
}

std::vector<float> groundCorners(const GroundOfMap& map, int step) {
    const EditorMemory memory;
    return copiedAs<float>(nemi_editor_fdg_ground_corners(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level, step));
}

float groundHeight(const GroundOfMap& map, float x, float z) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_height(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level,
                                         map.detailScale, items(map.detail), x, z);
}

float drawnGroundHeight(const GroundOfMap& map, float x, float z) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_drawn(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level,
                                        map.detailScale, items(map.detail), x, z);
}

GroundHeights groundHeights(const GroundOfMap& map) {
    keepUntilThreadEnds();
    const auto made = nemi_editor_fdg_ground_span(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level);
    return {made.low, made.high};
}

RegionBorders regionBorders(const GroundOfMap& map, std::span<const char> regions, GroundArea area, bool onGround, char chosen) {
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_ground_borders(map.w, map.h, items(map.corners), items(map.fine), items(map.levels), map.level,
                                                     items(regions), value(area), onGround, uint8_t(chosen));
    RegionBorders out{copiedAs<BorderSegment>(made), 1};
    out.stride = out.segments.back().letter;
    out.segments.pop_back();
    return out;
}

void coverTop(std::span<float> top, int w, int h, std::span<const float> triangles) {
    const EditorMemory memory;
    nemi_editor_fdg_ground_cover(w, h, items(top), items(triangles));
}

float topHeight(std::span<const float> top, int w, int h, float x, float z, float other) {
    keepUntilThreadEnds();
    return nemi_editor_fdg_ground_top(w, h, items(top), x, z, other);
}

GroundHoles groundHoles(const GroundSquares& s, std::span<const int64_t> shafts, std::span<const int64_t> filled) {
    const EditorMemory memory;
    const auto made = nemi_editor_fdg_ground_holes(s.w, s.h, s.scale, s.step, items(s.heights), items(shafts), items(filled));
    constexpr const char* why[] = {"", "Caverns terrain cut work budget", "Caverns terrain cut triangle budget", "Caverns entrance polygon triangulation"};
    const float* at = made.ptr + 3;
    const auto count = size_t(made.ptr[2]);
    GroundHoles out;
    out.refused = int(made.ptr[1]);
    out.why = why[int(made.ptr[0])];
    out.squares.assign(at, at + count);
    out.counts.assign(at + count, at + 2 * count);
    out.triangles.assign(at + 2 * count, static_cast<const float*>(made.ptr + made.len));
    return out;
}

void addGround(render::MeshBuilder& to, const GroundSquares& s, std::span<const char> cells, const GroundHoles& holes) {
    const size_t whole = size_t((s.w * s.scale + s.step - 1) / s.step) * size_t((s.h * s.scale + s.step - 1) / s.step) - holes.squares.size();
    const size_t cut = holes.triangles.size() / 9;
    const auto base = int32_t(to.vertexCount());
    const auto room = to.grow(whole * 4 + cut * 3, whole * 6 + cut * 3);
    const EditorMemory memory;
    nemi_editor_fdg_ground_mesh(s.w, s.h, s.scale, s.step, items(s.heights), items(cells), items(std::span(holes.squares)), items(std::span(holes.counts)),
                                items(std::span(holes.triangles)), base, items(room.vertices), items(room.indices));
}

void addGroundTriangles(render::MeshBuilder& to, std::span<const float> triangles) {
    const auto base = uint32_t(to.vertexCount());
    const auto room = to.grow(triangles.size() / 3, triangles.size() / 3);
    for (size_t i = 0; i < room.indices.size(); ++i) room.indices[i] = base + uint32_t(i);
    const EditorMemory memory;
    nemi_editor_fdg_ground_triangles(items(triangles), items(room.vertices));
}

uint32_t groundColour(char cell) {
    static const auto all = [] {
        const EditorMemory memory;
        std::array<uint32_t, 256> out;
        std::memcpy(out.data(), nemi_editor_fdg_ground_colours().ptr, sizeof out);
        return out;
    }();
    return all[uint8_t(cell)];
}

} // namespace nemi::fledge
