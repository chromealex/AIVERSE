// One picture for a whole building and its triangles by room (engine/fledge/building_pages.fdg behind engine/buildings/BuildingTextureAtlas.h
// and BuildingVisualGroups.h). The digests are those of the C++ before. Prints times with an argument.
#include "engine/buildings/BuildingTextureAtlas.h"
#include "engine/buildings/BuildingVisualGroups.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cstdio>
#include <stdexcept>
#include <string>

using namespace nemi;
using namespace nemi::lib::systems;
namespace {
int failed = 0;
template <class T> void add(uint64_t& h, const T& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); }
template <class T> void list(uint64_t& h, const std::vector<T>& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(v.data()), v.size() * sizeof(T), h), add(h, v.size()); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s %016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected %016llx\n", what, (unsigned long long)wanted), ++failed;
}
float number(Random& r, float low, float high) { return low + (high - low) * float(r.below(100001)) / 100000.0f; }

StyledMesh made(Random& r, int parts, int triangles, float wide) {
    StyledMesh m;
    for (int i = 0; i < parts + 1; ++i) {
        StyleMaterial s;
        s.id = "m" + std::to_string(i), s.surfacePattern = std::string(kBuildingSurfacePatterns[r.below(uint32_t(kBuildingSurfacePatterns.size()))]);
        s.surfaceSeed = r.below(1000), s.uvScale = {number(r, 0.2f, 2), number(r, 0.2f, 2)}, s.uvOffset = {number(r, -1, 1), number(r, -1, 1)};
        m.materials.push_back(s);
    }
    for (int p = 0; p < parts; ++p) {
        StyledPart part;
        part.material = int(r.below(uint32_t(parts)));
        for (int i = 0; i < triangles / parts; ++i) {
            const float u = number(r, -5, 5), v = number(r, -5, 5);
            for (int k = 0; k < 3; ++k) {
                StyledVertex x{{number(r, 0, 9), number(r, 0, 9), 1}, {0, 1, 0}, {u + number(r, 0, wide), r.below(20) ? v + number(r, 0, wide) : v}};
                part.indices.push_back(uint32_t(m.vertices.size()));
                m.vertices.push_back(x);
            }
        }
        m.parts.push_back(part);
    }
    return m;
}
StyledStructure split(Random& r, const StyledMesh& m, uint32_t rooms) {
    StyledStructure s;
    s.mesh = m;
    uint32_t at = 0;
    while (at < m.vertices.size()) {
        const uint32_t n = std::min(uint32_t(m.vertices.size()) - at, 3 * (1 + r.below(40)));
        if (r.below(4)) {
            std::string name = "room-"; // not in one expression: the order of the calls must be the same everywhere
            name += std::to_string(r.below(rooms));
            s.roomVisualRanges.push_back({name, at, n});
        }
        at += n;
    }
    return s;
}
template <class F> std::string error(const F& f) {
    try {
        f();
    } catch (const std::exception& e) { return e.what(); }
    return "none";
}
template <class F> double ms(const F& f) {
    double best = 1e9;
    for (int i = 0; i < 7; ++i) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count());
    }
    return best;
}
} // namespace

int main(int argc, char**) {
    Random r(3);
    uint64_t pages = kFnv64Offset, rooms = kFnv64Offset, errors = kFnv64Offset;
    for (const auto& [parts, triangles, wide] : {std::tuple{1, 1, 1.0f}, {2, 40, 0.5f}, {3, 300, 1.5f}, {5, 2500, 1.0f}, {4, 4000, 3.0f}, {3, 9000, 2.0f}, {3, 14000, 0.0f}}) {
        const auto m = made(r, parts, triangles, wide);
        const auto a = buildUniqueBuildingAtlas(m);
        add(pages, a.size), add(pages, a.charts), list(pages, a.mesh.vertices);
        for (const auto& p : a.mesh.parts) add(pages, p.material), list(pages, p.indices);
        for (const auto& p : a.maps) add(pages, p.width), list(pages, p.rgba);
        for (const auto& s : a.mesh.materials) add(pages, s.uvScale), add(pages, s.uvOffset);
        const auto s = split(r, m, 1 + r.below(30));
        for (const auto* out : {&s.mesh, &a.mesh})
            for (const auto& g : buildingVisualGroups(s, *out)) {
                for (const char c : g.name) add(rooms, c);
                for (const auto& [material, indices] : g.indices) add(rooms, material), list(rooms, indices);
            }
    }
    const auto m = made(r, 2, 30, 1);
    const auto wrong = [&](auto change) {
        auto one = m;
        change(one);
        for (const char c : error([&] { (void)buildUniqueBuildingAtlas(one); })) add(errors, c);
        auto s = split(r, m, 3);
        for (const char c : error([&] { (void)buildingVisualGroups(s, one); })) add(errors, c);
    };
    wrong([](auto& x) { x.parts.clear(); });
    wrong([](auto& x) { x.parts[0].material = 9; });
    wrong([](auto& x) { x.parts[0].indices.pop_back(); });
    wrong([](auto& x) { x.parts[1].indices[4] = 90000; });
    wrong([](auto& x) { x.vertices[x.parts[1].indices[4]].uv[1] = 3e6f; });
    wrong([](auto& x) { x.vertices[x.parts[1].indices[4]].uv[0] = 0.0f / 0.0f; });
    wrong([](auto& x) { x.materials[size_t(x.parts[0].material)].uvRotation = 1; });
    wrong([](auto& x) { for (int i = 0; i < 9; ++i) x.parts[0].indices.insert(x.parts[0].indices.end(), x.parts[0].indices.begin(), x.parts[0].indices.end()); for (auto& v : x.vertices) v.uv[0] *= 90, v.uv[1] *= 80; });
    auto s = split(r, m, 3);
    s.roomVisualRanges.push_back(s.roomVisualRanges[0]);
    for (const char c : error([&] { (void)buildingVisualGroups(s, m); })) add(errors, c);
    s.roomVisualRanges = {{"a", 1, 3}};
    for (const char c : error([&] { (void)buildingVisualGroups(s, m); })) add(errors, c);
    same("pages", pages, 0x674a3ed0c292ed6a), same("rooms", rooms, 0xa41362120a1b60ed), same("errors", errors, 0x970b644864f80537);
    if (argc > 1) {
        const auto big = made(r, 4, 8000, 1.5f);
        const auto parts = split(r, big, 20);
        std::printf("patterns alone %.2f ms\n", ms([&] {
            for (const auto c : kBuildingSurfaceChannels)
                for (int i = 0; i < 4; ++i) (void)generateBuildingSurface(big.materials[size_t(i)].surfacePattern, "m", 1, c, 128);
        }));
        std::printf("a page of 8000 triangles %.2f ms\n", ms([&] { (void)buildUniqueBuildingAtlas(big); }));
        std::printf("8000 triangles by room %.3f ms\n", ms([&] { (void)buildingVisualGroups(parts, big); }));
        const auto small = made(r, 2, 40, 1);
        const auto few = split(r, small, 2);
        std::printf("40 triangles by room %.2f us\n", ms([&] { for (int i = 0; i < 1000; ++i) (void)buildingVisualGroups(few, small); }));
    }
    if (failed) return 1;
    std::printf("pages are what they were\n");
    return 0;
}
