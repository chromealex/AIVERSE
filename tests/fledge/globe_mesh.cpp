// Meshes of planets in the editor (apps/editor/fledge/GlobeMesh.h). The digest was recorded when 160 random planets of Studio, written and
// from a running game, were equal to those of the C++ before. Directions here are plain ones, so that no sine is in it.
#include "apps/editor/fledge/GlobeMesh.h"
#include "engine/data/Checksums.h"
#include "engine/render/MeshBuilder.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <cstdio>
#include <random>
using namespace nemi;

namespace {
std::mt19937 random_(23);
int below(int n) { return int(random_() % unsigned(n)); }

void addWay(std::vector<float>& to, int face, float a, float b) {
    const float x = 2 * a - 1, y = 2 * b - 1, k = 1 / std::sqrt(1 + x * x + y * y);
    const float s = face % 2 ? -1.f : 1.f;
    const float way[3] = {s * k, x * k, y * k};
    for (int i = 0; i < 3; ++i) to.push_back(way[(i + face / 2) % 3]);
}

void digest(std::vector<uint8_t>& all, const render::MeshBuilder& mesh) {
    const auto put = [&](const void* from, size_t size) {
        const auto* at = static_cast<const uint8_t*>(from);
        all.insert(all.end(), at, at + size);
    };
    for (const auto& v : mesh.vertices()) {
        const float at[] = {v.pos.x + 0.f, v.pos.y + 0.f, v.pos.z + 0.f, v.nrm.x + 0.f, v.nrm.y + 0.f, v.nrm.z + 0.f};
        put(at, sizeof at);
        put(&v.rgba, 4);
    }
    put(mesh.indices().data(), mesh.indices().size() * 4);
}
} // namespace

int main() {
    std::vector<uint8_t> all;
    for (int turn = 0; turn < 40; ++turn) {
        const int n = 2 + below(20), scale = 1 + below(3), side = 1 + below(n);
        std::vector<int16_t> heights(size_t(6) * size_t(n * scale + 1) * size_t(n * scale + 1));
        for (auto& h : heights) h = int16_t(below(80) - 40);
        const fledge::GlobeHeights ground{n * scale, scale, heights, 1 / 16.f};
        std::vector<float> ways;
        for (int f = 0; f < 6; ++f)
            for (int y = 0; y <= side; ++y)
                for (int x = 0; x <= side; ++x) addWay(ways, f, float(x) / float(side), float(y) / float(side));
        std::vector<uint32_t> colours(size_t(6) * size_t(side) * size_t(side));
        for (auto& c : colours) c = random_();
        render::MeshBuilder mesh;
        const auto made = fledge::addGlobe(mesh, ground, {side, 20, ways, colours, turn % 2 == 0});
        NEMI_TEST_CHECK(made && made->extent > 17 && made->extent < 23 && mesh.vertexCount() == colours.size() * 4);
        for (const auto& v : mesh.vertices()) NEMI_TEST_CHECK(turn % 2 == 0 || render::dot(v.pos, v.nrm) > 0);
        digest(all, mesh);
        NEMI_TEST_CHECK(fledge::globeHeight(ground, 5, float(n) + 3, -1) == heights[size_t(5 * (n * scale + 1)) * size_t(n * scale + 1) + size_t(n * scale)] / 16.f);

        // Squares of a running game: those with all corners meet the others in straight lines.
        fledge::LiveGlobe live;
        live.cells = n;
        live.step = 2;
        live.side = (n + 1) / 2 + 1;
        live.radius = 20;
        const auto at = [&](int f, int x, int y) { return int16_t((f * 31 + x * 7 + y * 13) % 40); };
        for (int f = 0; f < 6; ++f)
            for (int y = 0; y < live.side; ++y)
                for (int x = 0; x < live.side; ++x) {
                    const int cx = std::min(n, x * 2), cy = std::min(n, y * 2);
                    live.heights.push_back(at(f, cx, cy));
                    addWay(live.ways, f, float(cx) / float(n), float(cy) / float(n));
                }
        for (int f = 0; f < 6; ++f)
            for (int x = 0; x < std::min(2, live.side - 1); ++x) {
                live.patches.insert(live.patches.end(), {f, x, 0});
                for (int j = 0; j <= std::min(2, n); ++j)
                    for (int i = x * 2; i <= std::min(n, x * 2 + 2); ++i) {
                        live.fine.push_back(at(f, i, j));
                        addWay(live.fineWays, f, float(i) / float(n), float(j) / float(n));
                    }
            }
        const std::vector<char> letters(size_t(6 * n * n), '~');
        live.cellLetters = letters;
        render::MeshBuilder whole, faces;
        NEMI_TEST_CHECK(fledge::addLiveGlobe(whole, live));
        size_t squares = 0;
        for (live.only = 0; live.only < 6; ++live.only) {
            faces.clear();
            NEMI_TEST_CHECK(fledge::addLiveGlobe(faces, live));
            squares += faces.vertexCount();
        }
        NEMI_TEST_CHECK(squares == whole.vertexCount());
        digest(all, whole);
        live.only = -1;
        live.radius = 0;
        for (auto& h : live.heights) h = 0;
        NEMI_TEST_CHECK(!fledge::addLiveGlobe(faces, live));
    }
    const uint32_t made = data::crc32(all);
    if (made != 0x3b27ef2bu) std::fprintf(stderr, "digest %08x\n", made);
    NEMI_TEST_CHECK(made == 0x3b27ef2bu);
    std::puts("globe mesh: ok");
}
