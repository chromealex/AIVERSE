// The ground of a map in the editor (Ground.h): corners, heights, borders of regions and the top of models. The digest was
// recorded when 300000 random results were equal to those of the C++ before.
#include "by_order.h"
#include "apps/editor/fledge/Ground.h"
#include "engine/data/Checksums.h"
#include "engine/render/MeshBuilder.h"
#include "tests/TestCheck.h"
#include <limits>
#include <random>

using namespace nemi;

namespace {
struct Digest {
    std::vector<uint8_t> all;
    void add(float v) {
        const auto* at = reinterpret_cast<const uint8_t*>(&v);
        all.insert(all.end(), at, at + sizeof v);
    }
};
}

int main() {
    std::mt19937 random(11);
    Digest digest;
    const auto between = [&](float a, float b) { return a + (b - a) * float(random() % 4097) / 4096.f; };
    for (int turn = 0; turn < 40; ++turn) {
        const int w = 1 + int(random() % 40), h = 1 + int(random() % 40), scale = int(random() % 4);
        std::vector<int16_t> corners(turn % 2 ? size_t(w + 1) * size_t(h + 1) : 0), fine(size_t(w) * size_t(h)), detail;
        std::vector<int8_t> levels(fine.size());
        std::vector<char> regions(fine.size());
        if (scale) detail.resize(size_t(w * scale + 1) * size_t(h * scale + 1));
        for (auto& v : corners) v = int16_t(int(random() % 90) - 45);
        for (auto& v : fine) v = int16_t(random() % 40);
        for (auto& v : detail) v = int16_t(int(random() % 2000) - 1000);
        for (auto& v : levels) v = int8_t(random() % 10);
        for (auto& v : regions) v = ".ABC"[random() % 4];
        const fledge::GroundOfMap map{w, h, corners, fine, levels, between(.5f, 3), scale, detail};
        for (int i = 0; i < 50; ++i) {
            const float x = between(-2, float(w) + 2), z = between(-2, float(h) + 2);
            digest.add(fledge::groundCorner(map, int(x), int(z)));
            digest.add(fledge::groundHeight(map, x, z));
            digest.add(fledge::drawnGroundHeight(map, x, z));
        }
        const auto heights = fledge::groundHeights(map);
        digest.add(heights.low);
        digest.add(heights.high);
        const auto borders = fledge::regionBorders(map, regions, {0, 0, w, h}, turn % 3 != 0, 'B');
        for (const auto& s : borders.segments)
            for (const float v : {s.a.x, s.a.y, s.a.z, s.b.x, s.b.y, s.b.z, float(s.letter)}) digest.add(v);
        std::vector<float> top(size_t(2 * w + 1) * size_t(2 * h + 1), -std::numeric_limits<float>::infinity());
        std::vector<float> triangles(9 * 12);
        for (auto& v : triangles) v = between(-3, 20);
        fledge::coverTop(top, 2 * w + 1, 2 * h + 1, triangles);
        for (int i = 0; i < 50; ++i)
            digest.add(fledge::topHeight(top, 2 * w + 1, 2 * h + 1, between(-2, float(w) + 2), between(-2, float(h) + 2), -7));
    }
    {   // a dense view: fewer lines, not more segments
        const std::vector<int8_t> none;
        std::vector<char> regions(260 * 260);
        for (size_t i = 0; i < regions.size(); ++i) regions[i] = "ABC"[(i / 260 + i % 260) % 3];
        const auto borders = fledge::regionBorders({260, 260, {}, {}, none, 1.5f, 0, {}}, regions, {0, 0, 260, 260}, false, 'B');
        NEMI_TEST_CHECK(borders.stride > 1 && borders.segments.size() <= 32768);
    }
    const uint32_t made = data::crc32(digest.all);
    if (made != BY_ORDER(0xd531a003u, 0xa9a2282du)) std::fprintf(stderr, "digest %08x\n", made);
    NEMI_TEST_CHECK(made == BY_ORDER(0xd531a003u, 0xa9a2282du));
    digest.all.clear();
    for (int turn = 0; turn < 60; ++turn) {
        const int w = 1 + int(random() % 30), h = 1 + int(random() % 30), scale = 1 + int(random() % 3), step = 1 + int(random() % 4);
        std::vector<float> heights(size_t((w * scale + step - 1) / step + 1) * size_t((h * scale + step - 1) / step + 1));
        for (auto& y : heights) y = turn % 3 ? between(-2, 2) : 0;
        std::vector<char> cells(size_t(w) * size_t(h));
        for (auto& c : cells) c = ".~=#R,/+?"[random() % 9];
        const fledge::GroundSquares squares{w, h, scale, step, heights};
        render::MeshBuilder mesh;
        mesh.addVertex({}, {}, 0);
        fledge::addGround(mesh, squares, cells, {});
        for (const auto& v : mesh.vertices())
            for (const float x : {v.pos.x, v.pos.y, v.pos.z, v.nrm.x, v.nrm.y, v.nrm.z, float(v.rgba & 0xffffff)}) digest.add(x);
        for (const uint32_t i : mesh.indices()) digest.add(float(i));
        // Corners of holes come from the sines of the C library, so only their numbers are looked at.
        const int64_t shafts[] = {w * 50, h * 50, 100, -500, 60, w * 100, 0, 100, -500, 60}; // in the middle, over the edge
        const auto holes = fledge::groundHoles(squares, shafts, {});
        render::MeshBuilder open;
        fledge::addGround(open, squares, cells, holes);
        const size_t cut = holes.triangles.size() / 9;
        NEMI_TEST_CHECK(!*holes.why && holes.refused == (cut ? 1 : 2));
        NEMI_TEST_CHECK(open.indices().size() / 3 == (mesh.indices().size() / 3 - 2 * holes.squares.size()) + cut);
        for (const uint32_t i : open.indices()) NEMI_TEST_CHECK(i < open.vertexCount());
        const int64_t ball[] = {w * 50, 0, h * 50, 500};
        NEMI_TEST_CHECK(fledge::groundHoles(squares, shafts, ball).refused == 2);
    }
    const uint32_t meshes = data::crc32(digest.all);
    if (meshes != 0x0ed6d89fu) std::fprintf(stderr, "meshes %08x\n", meshes);
    NEMI_TEST_CHECK(meshes == 0x0ed6d89fu);
    std::puts("ground: ok");
}
