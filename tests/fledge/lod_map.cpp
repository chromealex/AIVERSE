// How a coarse face lies on the fine one (lod_map.fdg) and vertices for parts where two skins meet: the same as the C++ that did it before.
#include "engine/character/vivid/SkinLodSeamRemap.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
struct Dice {
    uint64_t s = 21;
    uint32_t next(uint32_t n) {
        s = s * 6364136223846793005ull + 1442695040888963407ull;
        return uint32_t(s >> 33) % n;
    }
    float share() { return float(next(1u << 20)) / float((1u << 20) - 1); }
};
uint64_t hash = 14695981039346656037ull;
void add(const void* data, size_t n) {
    for (size_t i = 0; i < n; ++i) hash = (hash ^ static_cast<const unsigned char*>(data)[i]) * 1099511628211ull;
}
void add(const std::string& t) { add(t.c_str(), t.size() + 1); }
template <class T> void add(const std::vector<T>& list) { add(list.data(), list.size() * sizeof(T)); }

MorphLodMapping mapping(Dice& dice, int n) {
    MorphLodMapping m;
    m.sourceVertices = 1 + dice.next(5000), m.sourceTriangles = 1 + dice.next(9000);
    m.sourceFingerprint = "00ff12345678abcd";
    uint32_t id = 0;
    for (int i = 0; i < n; ++i) {
        const float a = dice.share(), b = dice.share() * (1 - a);
        m.samples.push_back({dice.next(m.sourceTriangles), {a, b, 1 - a - b}, dice.share() * 0.01f});
        m.targetVertexIds.push_back(id += 1 + dice.next(3));
    }
    return m;
}
void add(const MorphLodMapping& m) {
    add(&m.sourceVertices, 4), add(&m.sourceTriangles, 4), add(m.sourceFingerprint), add(m.samples), add(m.targetVertexIds);
}
const char* const kValues[] = {"0", "1", "-1", "0.5", "5000000", "5000001", "\"a\"", "\"00FF12345678abcd\"", "null", "[]", "[0,0,1]", "[0.5,0.5,0.5]", "{}", "3", "4294967296"};
void change(Json& j, Dice& dice) {
    if (j.isArray() && j.size() > 0 && dice.next(5) != 0) return change(j.at(dice.next(uint32_t(j.size()))), dice);
    if (j.isObject() && j.size() > 0) {
        const std::string key = j.members()[dice.next(uint32_t(j.members().size()))].first;
        if (dice.next(3) != 0 && j[key].isArray()) return change(j.member(key), dice);
        j.set(key, Json::parse(kValues[dice.next(std::size(kValues))]));
        return;
    }
    j = Json::parse(kValues[dice.next(std::size(kValues))]);
}
// Four strips of a cloth; some hang on other joints than those they share vertices with.
render::Model model(Dice& dice, uint32_t wide) {
    render::Model m;
    m.nodes.resize(6), m.skins.resize(2), m.meshes.resize(2);
    m.nodes[0].mesh = 0, m.nodes[0].skin = 0, m.nodes[1].mesh = 1, m.nodes[1].skin = 1;
    for (int s = 0; s < 2; ++s) m.skins[size_t(s)].joints = {2, 3, 4, 5}, m.skins[size_t(s)].inverseBind.resize(4);
    m.vertices.resize(size_t(wide) * 5);
    for (size_t i = 0; i < m.vertices.size(); ++i) m.vertices[i].pos = {float(i % wide), float(i / wide), 0}, m.vertices[i].weights[0] = 255;
    for (uint32_t strip = 0; strip < 4; ++strip) {
        render::Primitive p;
        p.jointPalette = dice.next(2) ? std::vector<uint16_t>{0, 1, 2} : std::vector<uint16_t>{2, 1, 0};
        p.firstIndex = uint32_t(m.indices.size());
        for (uint32_t x = 0; x + 1 < wide; ++x)
            for (const uint32_t i : {strip * wide + x, strip * wide + x + 1, (strip + 1) * wide + x}) m.indices.push_back(i);
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
        if (dice.next(3) == 0) {
            p.morphTargets = 2, p.firstVertex = strip * wide, p.vertexCount = 2 * wide;
            for (uint32_t i = 0; i < p.vertexCount * 12; ++i) p.morphDeltas.push_back(dice.share());
        }
        p.shadowBatched = true;
        m.meshes[strip / 2].primitives.push_back(p);
    }
    return m;
}
SparseMorphLibrary shapes(Dice& dice, uint32_t vertices) {
    MorphTargetInput t{"smile", {}};
    for (uint32_t i = 0; i < vertices; i += 1 + dice.next(3)) t.deltas.push_back({i, {dice.share(), 0, 1}, {}, {}});
    return SparseMorphLibrary::compile(vertices, {t});
}
} // namespace

int main(int argc, char**) {
    Dice dice;
    int good = 0, split = 0;
    for (int round = 0; round < 4000; ++round) {
        MorphLodMapping m = mapping(dice, 1 + int(dice.next(6)));
        if (dice.next(4) == 0) m.targetVertexIds.clear();
        Json j = m.toJson();
        add(j.dump(-1));
        for (uint32_t n = dice.next(3); n > 0; --n) change(j, dice);
        try {
            add(MorphLodMapping::fromJson(j));
            ++good;
        } catch (const std::exception&) {
            add("wrong");
        }
    }
    for (int round = 0; round < 1500; ++round) {
        std::vector<render::float3> points(3 + dice.next(20));
        for (auto& p : points) p = {dice.share(), -dice.share(), dice.next(9) ? 0.0f : -0.0f};
        std::vector<uint32_t> triangles(3 * (1 + dice.next(9)));
        for (auto& i : triangles) i = dice.next(uint32_t(points.size()) + (dice.next(200) == 0));
        try {
            add(MorphLodMapping::fingerprint(points, triangles));
        } catch (const std::invalid_argument&) {
            add("wrong");
        }
        render::Model body = model(dice, 3 + dice.next(6));
        auto face = shapes(dice, uint32_t(body.vertices.size()));
        try {
            const auto result = SkinSeamSplit::apply(body, face, dice.next(5) ? 65536 : 8);
            split += result.primitives > 0;
            for (const auto& c : result.clones) add(&c.source, 4), add(&c.target, 4), add(&c.mesh, 8), add(&c.primitive, 8);
            MorphLodMapping lod = mapping(dice, 60);
            for (uint32_t i = 0; i < 60; ++i) lod.targetVertexIds[i] = i;
            add(SkinLodSeamRemap::expandTarget(lod, result.clones, dice.next(2)));
        } catch (const std::invalid_argument&) {
            add("wrong");
        }
        add(body.indices);
        for (const auto& v : body.vertices) add(&v.pos, 12);
        for (const auto& mesh : body.meshes)
            for (const auto& p : mesh.primitives) add(&p.firstVertex, 4), add(&p.vertexCount, 4), add(p.morphDeltas), add(&p.shadowBatched, 1);
        for (const auto& d : face.gpuDeltas()) add(&d.vertex, 4), add(d.position, 12);
    }
    std::printf("lod_map: %d of 4000 good, %d split, %016llx\n", good, split, (unsigned long long)hash);
    if (argc > 1) {
        const auto time = [](const char* name, int n, const std::function<void()>& f) {
            const auto from = std::chrono::steady_clock::now();
            for (int i = 0; i < n; ++i) f();
            std::printf("  %s %.1f us\n", name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
        };
        const auto m = mapping(dice, 5000);
        const Json j = m.toJson();
        std::vector<render::float3> points(20000, render::float3{0.5f, 0.25f, 1});
        std::vector<uint32_t> triangles(120000, 7u);
        time("mark of 20000 vertices", 100, [&] { (void)MorphLodMapping::fingerprint(points, triangles); });
        time("check of 5000 spots", 2000, [&] { m.validate(); });
        time("read them", 20, [&] { (void)MorphLodMapping::fromJson(j); });
        time("write them", 20, [&] { (void)m.toJson(); });
        Dice same;
        const render::Model body = model(same, 3000);
        const auto face = shapes(same, uint32_t(body.vertices.size()));
        time("split strips of 3000", 50, [&] {
            auto b = body;
            auto f = face;
            (void)SkinSeamSplit::apply(b, f);
        });
    }
    return hash == 0xa4d3ffbf0d909fb3ull || argc > 1 ? 0 : 1;
}
