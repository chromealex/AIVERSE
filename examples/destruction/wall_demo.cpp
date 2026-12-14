// SHATTER D9 demo: a brick gate (two pillars and a lintel) hit at the foot of one pillar. The blast breaks the
// bricks it reaches (each splits into runtime Voronoi pieces, D5), a second blast clears the pieces, the load paths
// (D3) re-route the whole span onto the other pillar, the lintel joint overloads and the free part falls as one
// debris body (D4) onto the ground. Writes one PNG per frame from the CPU capture backend.
//
// usage: aiverse_shatter_wall_demo OUT_DIR [frames=90] [width=960] [height=540]
//
// Same code path as a game: Simulation + destruction::install, damage through applyAreaDamage on a tick.
// GPU-TWIN: exempt — demo/tool glue; the SHATTER kernels it drives are twinned.
#include "engine/destruction/Asset.h"
#include "engine/render/CameraPng.h"
#include "engine/render/HeadlessModelFrame.h"
#include "engine/render/Model.h"
#include "engine/sim/Simulation.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <memory>
#include <string>

using namespace aiverse;
namespace ds = aiverse::destruction;

namespace {
struct Host final : GameModule {
    std::string name() const override { return "shatter-wall-demo"; }
    void setup(Simulation& sim, const Json&, const Json&) override { ds::install(sim); }
    void applyCommand(Simulation&, const Command&) override {}
    void hashState(Simulation&, Hasher&) override {}
    int result(Simulation&) override { return 0; }
    bool serializeState(Simulation&, Archive& ar) override { return ar.ok(); }
};

constexpr int kSpan = 32;                // quarter metres: 8 m
constexpr int kBrickW = 4, kBrickH = 2;  // brick 1 m x 0.5 m x 1 m
constexpr int kPillarRows = 5, kRows = 7;

Real q(int quarters) { return Real::fromRatio(quarters, 4); }

// Two brick pillars (2 m wide) carrying a two-course lintel across an 8 m span, running bond everywhere.
ds::Asset gateAsset(std::int64_t bondStrength) {
    ds::Asset a;
    a.id = "demo.brick_gate";
    for (int row = 0; row < kRows; ++row) {
        std::vector<std::pair<int, int>> spans;
        if (row < kPillarRows) spans = {{0, 8}, {kSpan - 8, kSpan}};
        else spans = {{0, kSpan}};
        const int shift = row % 2 ? kBrickW / 2 : 0;
        for (const auto& [from, to] : spans)
            for (int x0 = from - shift; x0 < to; x0 += kBrickW) {
                const int lo = std::max(from, x0), hi = std::min(to, x0 + kBrickW);
                if (hi <= lo) continue;
                ds::AssetChunk c;
                c.id = "brick_" + std::to_string(row) + "_" + std::to_string(lo);
                c.anchored = row == 0;
                c.health = 120;
                c.mass = std::uint32_t(hi - lo);  // 4 per full brick
                c.box = {{q(lo), q(row * kBrickH), q(-2)}, {q(hi), q((row + 1) * kBrickH), q(2)}};
                a.chunks.push_back(c);
            }
    }
    for (int i = 0; i < int(a.chunks.size()); ++i)
        for (int j = i + 1; j < int(a.chunks.size()); ++j) {
            const auto &A = a.chunks[std::size_t(i)].box, &B = a.chunks[std::size_t(j)].box;
            // Faces only: overlap on one axis of the wall plane, touch on the other.
            const bool x = A.min.x < B.max.x && B.min.x < A.max.x, y = A.min.y < B.max.y && B.min.y < A.max.y;
            if ((x && (A.max.y == B.min.y || B.max.y == A.min.y)) || (y && (A.max.x == B.min.x || B.max.x == A.min.x)))
                // Lintel joints are mortar only; pillar courses carry the whole gate.
                a.bonds.push_back({i, j, A.min.y >= q(kPillarRows * kBrickH) && B.min.y >= q(kPillarRows * kBrickH) ? bondStrength : 400});
        }
    ds::RuntimeFracture rf;
    rf.pieces = 6;
    rf.grid = 10;
    rf.maxLevel = 1;
    a.runtime = rf;
    return a;
}

std::uint32_t rgb(float r, float g, float b) {
    auto c = [](float v) { return std::uint32_t(std::clamp(v, 0.f, 1.f) * 255.f + .5f); };
    return c(r) | c(g) << 8 | c(b) << 16 | 0xff000000u;
}

void addBox(render::Model& m, render::float3 lo, render::float3 hi, std::uint32_t color) {
    static const int faces[6][4] = {{0, 2, 3, 1}, {4, 5, 7, 6}, {0, 1, 5, 4}, {2, 6, 7, 3}, {0, 4, 6, 2}, {1, 3, 7, 5}};
    static const render::float3 normals[6] = {{-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}};
    for (int f = 0; f < 6; ++f) {
        const auto base = std::uint32_t(m.vertices.size());
        for (int k = 0; k < 4; ++k) {
            const int c = faces[f][k];
            render::ModelVertex v;
            v.pos = {c & 4 ? hi.x : lo.x, c & 2 ? hi.y : lo.y, c & 1 ? hi.z : lo.z};
            v.nrm = normals[f];
            v.color = color;
            m.vertices.push_back(v);
        }
        for (std::uint32_t i : {0u, 1u, 2u, 0u, 2u, 3u}) m.indices.push_back(base + i);
    }
}

render::float3 f3(const Vec3& v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }

std::unique_ptr<render::Model> frameModel(const World& w) {
    auto m = std::make_unique<render::Model>();
    addBox(*m, {-6, -.3f, -4}, {14, 0, 5}, rgb(.42f, .45f, .40f));  // ground
    w.eachExistingConst<ds::Chunk>([&](Entity e, const ds::Chunk& c) {
        if (!w.alive(e) || c.dormant) return;
        const auto* member = w.tryGetConst<fracture::Member>(e);
        if (member && member->broken && !w.tryGetConst<ds::DebrisPiece>(e)) return;  // replaced by its pieces
        const auto* piece = w.tryGetConst<ds::DebrisPiece>(e);
        if (piece && piece->gone) return;
        const auto b = ds::chunkBox(w, e);
        const float tint = float(e.index * 2654435761u % 97) / 97.f * .12f;
        std::uint32_t color = rgb(.70f + tint, .38f + tint * .5f, .28f);       // standing brick
        if (c.level > 0) color = rgb(.86f, .62f + tint, .44f);                  // runtime split piece
        else if (piece) color = rgb(.55f + tint, .30f, .24f);                   // fallen brick
        // Mortar gap: shrink each box by 1.5 cm so neighbours read as separate bricks.
        const render::float3 lo = f3(b.min), hi = f3(b.max);
        const float g = .015f;
        addBox(*m, {lo.x + g, lo.y + g, lo.z + g}, {hi.x - g, hi.y - g, hi.z - g}, color);
    });
    render::MeshDef mesh;
    render::Primitive prim;
    prim.indexCount = std::uint32_t(m->indices.size());
    prim.vertexCount = std::uint32_t(m->vertices.size());
    mesh.primitives.push_back(prim);
    m->meshes.push_back(mesh);
    render::Node node;
    node.mesh = 0;
    m->nodes.push_back(node);
    m->finalize();
    m->boundsMin = {-.5f, -.3f, -1.5f};  // fixed framing for every frame
    m->boundsMax = {8.5f, 3.8f, 1.5f};
    return m;
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: aiverse_shatter_wall_demo OUT_DIR [frames] [width] [height]\n");
        return 2;
    }
    const std::filesystem::path out = argv[1];
    const int frames = argc > 2 ? std::atoi(argv[2]) : 90, width = argc > 3 ? std::atoi(argv[3]) : 960,
              height = argc > 4 ? std::atoi(argv[4]) : 540;
    std::filesystem::create_directories(out);
    auto sim = std::make_unique<Simulation>(SimConfig{1, 30, 0, false}, std::make_unique<Host>());
    sim->setup(Json::object(), Json::object());
    auto& w = sim->world();
    w.get<ds::DebrisSettings>(ds::root(w)).tickRate = 30;
    const auto asset = gateAsset(8);
    if (!ds::instantiate(w, asset, {}).valid()) {
        std::fprintf(stderr, "wall does not fit the budgets\n");
        return 1;
    }
    constexpr int kHitTick = 8;
    for (int f = 0; f < frames; ++f) {
        if (f == kHitTick && !ds::applyAreaDamage(w, {1, {q(28), q(2), q(-3)}, Real::fromRatio(11, 10), 900})) {
            std::fprintf(stderr, "blast rejected\n");
            return 1;
        }
        if (f == kHitTick + 6 && !ds::applyAreaDamage(w, {2, {q(28), q(2), q(-3)}, Real::fromRatio(11, 10), 900})) return 1;
        sim->step();
        const auto model = frameModel(w);
        const auto pixels = render::renderHeadlessModelFrame(*model, "cpu", width, height, .5f, .22f);
        char name[32];
        std::snprintf(name, sizeof name, "frame_%03d.png", f);
        if (!render::cameraWritePngRgba8((out / name).string(), width, height, pixels)) return 1;
    }
    const auto st = ds::stats(w);
    std::printf("ticks %u debris %u resting %u active %u checksum %llu\n", unsigned(sim->tick()), unsigned(st.debrisBodies),
                unsigned(st.restingBodies), unsigned(st.active), static_cast<unsigned long long>(sim->checksum()));
    // The run doubles as a smoke test: past the blast the lintel must have snapped and fallen.
    if (frames > kHitTick + 20 && st.debrisBodies < 1) {
        std::fprintf(stderr, "expected the lintel to fall\n");
        return 1;
    }
    return 0;
}
