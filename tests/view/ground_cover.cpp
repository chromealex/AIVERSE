// terrain.groundCover (engine/view/game/GameGroundCover.h): parsing and the deterministic per-cell placement.
#include "engine/view/game/GameGroundCoverConfig.h"
#include "engine/view/game/GamePictureStones.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <vector>

using namespace aiverse;
using namespace aiverse::game;

int main() {
    std::vector<std::string> warnings;
    const Json j = Json::parse(R"({"radius": 24, "chunk": 4, "seed": 7, "bogus": 1,
        "kinds": [{"id": "fern", "model": ["a.glb", "b.glb"], "perCell": {"moss": 0.25, "soil": 2.5}, "scale": [0.5, 2], "maxSlope": 0.4, "sink": 0.02},
                  {"id": "nothing", "perCell": {"moss": 1}},
                  {"id": "nolayers", "model": "c.glb"}]})");
    const GroundCoverConfig c = parseGroundCover(j, &warnings);
    AIVERSE_TEST_CHECK(c.radius == 24 && c.chunk == 4 && c.seed == 7);
    AIVERSE_TEST_CHECK(c.kinds.size() == 1);                 // the kinds without a model / layers are dropped ...
    AIVERSE_TEST_CHECK(warnings.size() == 3);                // ... with a warning each, plus the unknown key
    const auto& k = c.kinds[0];
    AIVERSE_TEST_CHECK(k.models.size() == 2 && k.layerIds.size() == 2 && k.perCell[1] == 2.5f);
    AIVERSE_TEST_CHECK(k.scaleMin == 0.5f && k.scaleMax == 2.f && std::fabs(k.maxSlope - 0.4f) < 1e-6f);

    // Same cell -> same placements; the expected count holds on average; everything inside the cell and the ranges.
    std::vector<GroundCoverPlacement> a, b;
    groundCoverCell(c, 0, 2.5f, 13, -4, a);
    groundCoverCell(c, 0, 2.5f, 13, -4, b);
    AIVERSE_TEST_CHECK(a.size() == b.size() && (a.size() == 2 || a.size() == 3));
    for (size_t i = 0; i < a.size(); ++i)
        AIVERSE_TEST_CHECK(a[i].x == b[i].x && a[i].z == b[i].z && a[i].yaw == b[i].yaw && a[i].model == b[i].model);
    size_t total = 0;
    for (int z = 0; z < 100; ++z)
        for (int x = 0; x < 100; ++x) {
            std::vector<GroundCoverPlacement> p;
            groundCoverCell(c, 0, 0.25f, x, z, p);
            total += p.size();
            for (const auto& g : p)
                AIVERSE_TEST_CHECK(g.x >= 0 && g.x < 1 && g.z >= 0 && g.z < 1 && g.scale >= 0.5f && g.scale <= 2.f && g.model >= 0 && g.model < 2);
        }
    AIVERSE_TEST_CHECK(total > 2300 && total < 2700);        // 10 000 cells x 0.25
    std::vector<GroundCoverPlacement> none;
    groundCoverCell(c, 0, 0.f, 1, 1, none);
    groundCoverCell(c, 5, 1.f, 1, 1, none);                  // unknown kind
    AIVERSE_TEST_CHECK(none.empty());

    // Kinds that follow the picture of a layer.
    warnings.clear();
    const GroundCoverConfig p = parseGroundCover(Json::parse(R"({"kinds": [
        {"id": "gravel", "stones": "textures/gravel.stones.json", "layer": "gravel", "radius": 200, "minSize": 0.01, "bury": 0.5, "castShadow": true, "maxSlope": 2},
        {"id": "nowhere", "stones": "textures/gravel.stones.json"},
        {"id": "both", "stones": "textures/soil.stones.json", "layer": "soil", "perCell": {"soil": 2}}]})"), &warnings);
    AIVERSE_TEST_CHECK(p.kinds.size() == 2 && warnings.size() == 2);
    const auto& g = p.kinds[0];
    AIVERSE_TEST_CHECK(g.pictured() && g.layer == "gravel" && g.radius == 64 && g.minSize == 0.01f && g.bury == 0.5f && g.castShadow && g.maxSlope == 2 && g.models.empty());
    AIVERSE_TEST_CHECK(!c.kinds[0].pictured() && p.kinds[1].pictured() && p.kinds[1].perCell.empty());

    // The body has the size of the stone, lies along it and goes `bury` of its height into the ground.
    render::PictureStone stone;
    stone.size = 0.1f; stone.wide = 0.6f; stone.high = 0.3f;
    render::PlacedPictureStone at;
    at.x = 12.5; at.z = 7.25; at.turn = 0.7f;
    const render::float3 lo{-0.4f, -0.3f, -0.5f}, hi{0.6f, 0.5f, 0.5f};
    const auto corner = [&](const render::mat4& m, float x, float y, float z) {
        const render::float4 q = m * render::float4{lo.x + (hi.x - lo.x) * x, lo.y + (hi.y - lo.y) * y, lo.z + (hi.z - lo.z) * z, 1};
        return render::float3{q.x, q.y, q.z};
    };
    for (const render::float3 n : {render::float3{0, 1, 0}, render::normalize(render::float3{0.4f, 1, -0.2f})}) {
        const render::mat4 m = GamePictureStones::pose(stone, at, 2, 3, n, 0.25f, lo, hi);
        const auto length = [](render::float3 v) { return std::sqrt(render::dot(v, v)); };
        const render::float3 x = corner(m, 1, 0, 0) - corner(m, 0, 0, 0), y = corner(m, 0, 1, 0) - corner(m, 0, 0, 0), z = corner(m, 0, 0, 1) - corner(m, 0, 0, 0);
        AIVERSE_TEST_CHECK(std::fabs(length(x) - 0.2f) < 1e-5f && std::fabs(length(z) - 0.12f) < 1e-5f && std::fabs(length(y) - 0.08f) < 1e-5f);
        AIVERSE_TEST_CHECK(std::fabs(render::dot(x, y)) < 1e-6f && std::fabs(render::dot(x, z)) < 1e-6f && render::dot(render::cross(x, y), z) > 0);     // no mirror
        const render::float3 ground = corner(m, 0.5f, 0.25f, 0.5f);
        AIVERSE_TEST_CHECK(std::fabs(ground.x - 12.5f) < 1e-4f && std::fabs(ground.y - 3) < 1e-4f && std::fabs(ground.z - 7.25f) < 1e-4f);
        AIVERSE_TEST_CHECK(std::fabs(render::dot(y, n) - length(y)) < 1e-5f);
        if (n.y == 1) AIVERSE_TEST_CHECK(std::fabs(std::atan2(x.z, x.x) - 0.7f) < 1e-4f);
    }

    // Far off a stone goes down into the ground instead of vanishing at an edge; too many stones bring every edge nearer.
    AIVERSE_TEST_CHECK(GamePictureStones::sunk(1, 10) == 0 && GamePictureStones::sunk(7.5f, 10) == 0 && GamePictureStones::sunk(10, 10) == 1);
    AIVERSE_TEST_CHECK(GamePictureStones::sunk(8, 10) > 0 && GamePictureStones::sunk(8, 10) < GamePictureStones::sunk(9, 10));
    float reach = GamePictureStones::kReach;
    for (int i = 0; i < 40; ++i) reach = GamePictureStones::nextReach(reach, size_t(reach * reach * .4f), 6000);     // stones grow with the area
    const float settled = reach;
    AIVERSE_TEST_CHECK(size_t(settled * settled * .4f) <= 6000 && settled * settled * .4f > 4000);
    AIVERSE_TEST_CHECK(GamePictureStones::nextReach(settled, size_t(settled * settled * .4f), 6000) == settled);       // and stays there
    for (int i = 0; i < 100; ++i) reach = GamePictureStones::nextReach(reach, 100, 6000);
    AIVERSE_TEST_CHECK(reach == GamePictureStones::kReach);
    return 0;
}
