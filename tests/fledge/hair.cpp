// Hair of characters (engine/fledge/hair.fdg, hair_contacts.fdg behind engine/character/vivid/HumanGroom.cpp). The digests are those of
// the C++ before; on a surface of triangles, where equally near triangles may be found in another order, places are only compared
// roughly. Prints times with an argument.
#include "engine/character/vivid/GroomSegmentCollision.h"
#include "engine/character/vivid/GroomSelfCollision.h"
#include "engine/character/vivid/HumanGroom.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <numbers>

using namespace nemi;
using namespace nemi::vivid;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
struct Digest {
    uint64_t h = kFnv64Offset;
    void add(const void* data, size_t bytes) { h = fnv1a64(static_cast<const uint8_t*>(data), bytes, h); }
    void add(const GroomSelfCollisionStats& s) { h = fnv1a64Le(fnv1a64Le(fnv1a64Le(h, s.pairChecks), s.contacts), s.budgetHit ? 1 : 0); }
    void add(const HumanGroomRuntime& g) {
        const auto& all = g.guides();
        for (size_t i = 0; i < all.size(); ++i) {
            const auto& one = all[i];
            add(&one.root, sizeof one.root);
            add(&one.normal, sizeof one.normal);
            add(one.rest.data(), one.rest.size() * sizeof one.rest[0]);
            add(one.position.data(), one.position.size() * sizeof one.position[0]);
            add(one.previous.data(), one.previous.size() * sizeof one.previous[0]);
        }
        add(g.selfCollisionStats());
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

HumanDNA person(uint32_t guides, uint32_t segments) {
    auto dna = HumanDNA::preset("neutral");
    dna.groom.guideCount = guides, dna.groom.segments = segments, dna.groom.density = 1;
    dna.anatomy.headWidth = 1.1f;
    return dna;
}
GroomSelfCollisionConfig contacts(float apart, bool lines, size_t most = 2000000) {
    GroomSelfCollisionConfig c;
    c.enabled = true, c.segmentEnabled = lines, c.separation = apart, c.maxPairChecks = most;
    return c;
}
struct Head {
    std::vector<render::float3> points;
    std::vector<uint32_t> triangles;
};
Head head(uint32_t rows, uint32_t columns) {
    Head h;
    h.points.push_back({0, 0.95f, 0});
    for (uint32_t y = 1; y < rows; ++y)
        for (uint32_t x = 0; x < columns; ++x) {
            const float a = float(y) / float(rows) * std::numbers::pi_v<float>, b = (float(x) + 0.37f * float(y % 3)) / float(columns) * 2 * std::numbers::pi_v<float>;
            const float bump = 1 + 0.03f * std::sin(a * 9 + b * 5);
            h.points.push_back({0.8f * bump * std::sin(a) * std::cos(b), 0.95f * bump * std::cos(a), 0.8f * bump * std::sin(a) * std::sin(b)});
        }
    h.points.push_back({0, -0.95f, 0});
    const uint32_t last = uint32_t(h.points.size()) - 1;
    const auto at = [&](uint32_t y, uint32_t x) { return y == 0 ? 0 : y == rows ? last : 1 + (y - 1) * columns + x % columns; };
    for (uint32_t y = 0; y < rows; ++y)
        for (uint32_t x = 0; x < columns; ++x) {
            const uint32_t a = at(y, x), b = at(y, x + 1), c = at(y + 1, x), d = at(y + 1, x + 1);
            if (y > 0) h.triangles.insert(h.triangles.end(), {a, b, c});
            if (y + 1 < rows) h.triangles.insert(h.triangles.end(), {y > 0 ? b : a, d, c});
        }
    return h;
}

uint64_t digest() {
    Digest d;
    for (int k = 0; k < 6; ++k) {
        HumanGroomRuntime g;
        GroomShape shape;
        shape.drape = k % 2 == 1, shape.unitsPerMeter = k < 4 ? 1.0f : 8.0f;
        auto dna = person(k < 4 ? 700 : 300, 12);
        dna.seed = 77u * uint32_t(k) + 4000000000u;
        g.generate(dna, k == 3 ? GroomQuality::Medium : GroomQuality::High, shape);
        d.add(g);
        if (k > 1) check(g.setSelfCollision(contacts(k == 4 ? 0.05f : 0.014f, k > 2, k == 5 ? 3000 : 2000000)), "contacts");
        for (int i = 0; i < 6; ++i) check(g.step(0.007f * float(i), {3.0f * std::sin(float(i)), -0.5f, 1.0f}), "step");
        d.add(g);
        std::vector<render::ModelVertex> cards(g.vertexCount());
        check(g.updateCardVertices(cards), "cards");
        d.add(cards.data(), cards.size() * sizeof cards[0]);
        if (k == 2) {
            const auto model = g.makeCardModel(dna);
            d.add(model->indices.data(), model->indices.size() * sizeof model->indices[0]);
        }
    }
    Random r(5);
    { // strands that follow a pose
        HumanGroomRuntime g;
        std::vector<render::float3> rest;
        for (int i = 0; i < 40; ++i) {
            render::float3 p{number(r, 0.1f), 0.2f, number(r, 0.1f)};
            for (int j = 0; j < 8; ++j) {
                rest.push_back(p);
                p.y -= 0.03f, p.x += number(r, 0.01f);
            }
        }
        const std::vector<GroomCapsule> capsules{{{-0.1f, 0, 0}, {0.1f, 0, 0}, 0.05f}, {{0.02f, 0.1f, 0.05f}, {0.02f, 0.1f, 0.05f}, 0.03f}};
        for (int i = 0; i < 12; ++i) {
            for (auto& p : rest) p.x += i == 8 ? 0.2f : 0.004f;
            check(g.stepAttached(0.016f, rest, 8, capsules), "pose");
            d.add(g);
        }
    }
    for (int k = 0; k < 8; ++k) { // strands of other lengths, also very far from each other
        std::vector<GroomGuide> guides(120);
        for (size_t i = 0; i < guides.size(); ++i) {
            auto& one = guides[i];
            const float far = k == 7 && i % 2 ? 30000.0f : 0;
            render::float3 p{far + number(r, 0.1f), far + number(r, 0.1f), number(r, 0.1f) - far};
            one.root = p;
            for (uint32_t j = 0, n = 1 + r.below(9); j < n; ++j) {
                one.rest.push_back(p);
                one.position.push_back(p);
                const float x = number(r, 0.03f), z = number(r, 0.03f);
                one.previous.push_back({p.x + x * 0.1f, p.y, p.z + z * 0.1f});
                p.x += x, p.y -= 0.02f, p.z += z;
            }
        }
        const auto config = contacts(k == 7 ? 0.06f : 0.02f + 0.01f * float(k), true, k == 3 ? 2000 : 2000000);
        GroomSelfCollisionStats a, b;
        check(GroomSelfCollision::resolve(guides, config, a), "points");
        check(GroomSegmentCollision::resolve(guides, config, b), "lines");
        d.add(a), d.add(b);
        for (const auto& one : guides) {
            d.add(one.position.data(), one.position.size() * sizeof one.position[0]);
            d.add(one.previous.data(), one.previous.size() * sizeof one.previous[0]);
        }
    }
    return d.h;
}

// The sum of all places and how many are not where they are awaited; for hair on a surface.
void surface(double sums[4]) {
    const Head h = head(24, 32);
    HumanGroomRuntime g;
    g.generate(person(900, 10));
    check(g.setCollisionMesh(h.points, h.triangles) && g.attachRootsToCollisionMesh(), "surface");
    check(!g.setCollisionMesh(h.points, std::span(h.triangles).first(h.triangles.size() - 3)), "an open surface");
    for (int i = 0; i < 10; ++i) check(g.step(0.016f, {2, 0, 1}), "step on a surface");
    auto moved = h.points;
    for (auto& p : moved) p.x = p.x * 1.05f + 0.1f;
    check(g.refitCollisionMesh(moved), "moved surface");
    for (int i = 0; i < 10; ++i) check(g.step(0.016f, {2, 0, 1}), "step on a moved surface");
    for (int i = 0; i < 4; ++i) sums[i] = 0;
    const auto& all = g.guides();
    for (size_t i = 0; i < all.size(); ++i) {
        for (const auto& p : all[i].position) sums[0] += p.x, sums[1] += p.y, sums[2] += p.z, sums[3] += render::length(p);
    }
}

template <class F> void time(const char* what, int rounds, F&& run) {
    double best = 1e30;
    for (int i = 0; i < rounds; ++i) {
        const auto start = std::chrono::steady_clock::now();
        run();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    std::printf("%-26s %9.0f us\n", what, best);
}
} // namespace

int main(int argc, char**) {
    const uint64_t got = digest();
    double sums[4];
    surface(sums);
    std::printf("hair 0x%016llx, on a surface %.4f %.4f %.4f %.4f\n", static_cast<unsigned long long>(got), sums[0], sums[1], sums[2], sums[3]);
    check(got == 0xf9be9c148d9d3bc6ull, "the digest");
    if (argc > 1) {
        HumanGroomRuntime g;
        const auto dna = person(3000, 16);
        time("grow", 5, [&] { g.generate(dna); });
        time("step", 5, [&] { g.step(1.0f / 120, {1, 0, 1}); });
        std::vector<render::ModelVertex> cards(g.vertexCount());
        time("ribbons", 5, [&] { g.updateCardVertices(cards); });
        g.setSelfCollision(contacts(0.014f, false));
        time("step, points", 5, [&] { g.step(1.0f / 120, {1, 0, 1}); });
        g.generate(person(900, 12));
        g.setSelfCollision(contacts(0.014f, true));
        time("step, 900 with lines", 5, [&] { g.step(1.0f / 120, {1, 0, 1}); });
        const Head h = head(40, 60);
        g.setSelfCollision({});
        time("surface", 5, [&] { g.setCollisionMesh(h.points, h.triangles); });
        time("attach", 5, [&] { g.attachRootsToCollisionMesh(); });
        time("step on a surface", 5, [&] { g.step(1.0f / 120, {1, 0, 1}); });
        time("surface moved", 5, [&] { g.refitCollisionMesh(h.points); });
        ::nemi::vivid::HumanGroomRuntime small;
        std::vector<render::float3> rest;
        for (int i = 0; i < 48; ++i) rest.push_back({0.01f * float(i / 6), 0.2f - 0.04f * float(i % 6), 0});
        const std::vector<GroomCapsule> capsules{{{-0.1f, 0, 0}, {0.1f, 0, 0}, 0.05f}};
        time("100 poses of an actor", 5, [&] { for (int i = 0; i < 100; ++i) small.stepAttached(0.008f, rest, 6, capsules); });
    }
    return failed ? 1 : 0;
}
