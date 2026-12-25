// Trodden plants (engine/render/GroundTread.h): the field, which scene objects press it, and the shader against bend().
#include "engine/render/GroundTreadModel.h"
#include "engine/view/game/GameGroundCoverConfig.h"
#include "engine/view/game/GameTread.h"
#include "tests/TestCheck.h"
#include <cmath>
#include <limits>
#include <string>

using namespace aiverse;
using namespace aiverse::render;
using game::SceneObject;

static float len(const float3& v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

int main() {
    TreadField f;
    f.configure({10.f, 1.f}, 24.f);
    AIVERSE_TEST_CHECK(f.cell() > .05f && f.cell() <= .25f);

    // Nobody walked: nothing moves, not at the edge of the window and not outside.
    f.step({}, 100, 100, 0);
    for (float x : {60.f, 90.f, 100.f, 130.f, 1e6f}) AIVERSE_TEST_CHECK(len(f.bend({x, 0, 100}, 1)) == 0);

    // A walk along +x: every frame a longer step than the body is wide, the trail has no gaps.
    double now = 0;
    for (float x = 95; x <= 105; x += 1.f) f.step({{7, {x, 0, 100}, .3f, 1.f}}, 100, 100, now += .1);
    f.step({}, 100, 100, now += .1);
    for (float x = 95.2f; x < 104.8f; x += .1f) {
        const float3 b = f.bend({x, 0, 100}, .5f);
        AIVERSE_TEST_CHECK(b.x > .3f && b.y < -.2f);                       // lies along the way it went
        const float3 tip{b.x, .5f + b.y, b.z};
        AIVERSE_TEST_CHECK(std::fabs(len(tip) - .5f) < 1e-3f);             // turned about its root: as long as before
    }
    const float3 left = f.bend({100, 0, 99.75f}, .5f), right = f.bend({100, 0, 100.25f}, .5f);
    AIVERSE_TEST_CHECK(left.z < -.05f && right.z > .05f);                  // to both sides of the body
    AIVERSE_TEST_CHECK(len(f.bend({100, 0, 101.5f}, .5f)) == 0);           // not beside the trail
    AIVERSE_TEST_CHECK(len(f.bend({100, 0, 100}, 0)) == 0);                // the root stands still
    AIVERSE_TEST_CHECK(len(f.bend({100, 0, 100}, .5f, 0)) == 0);           // a stone does not bend

    // A plant higher than the body is pushed aside, not felled.
    const float3 at1 = f.bend({100, 0, 100}, 1), at6 = f.bend({100, 0, 100}, 6);
    AIVERSE_TEST_CHECK(std::fabs(len(at6) - len(at1)) < .05f);

    // The camera moves on: the trail stays where it is in the world.
    const float3 before = f.bend({101, 0, 100}, .5f);
    f.step({}, 110, 104, now);
    AIVERSE_TEST_CHECK(len(f.bend({101, 0, 100}, .5f) - before) < 1e-4f);

    // It rises: slowly, only upwards, and stands at the end.
    float last = len(before);
    for (int i = 0; i < 110; ++i) {
        f.step({}, 110, 104, now += .1);
        const float h = len(f.bend({101, 0, 100}, .5f));
        AIVERSE_TEST_CHECK(h <= last + 1e-4f);
        last = h;
        if (i == 5) AIVERSE_TEST_CHECK(h > .9f * len(before));
    }
    AIVERSE_TEST_CHECK(last == 0 && f.live() == 0);

    // One that stands on the place keeps it down, one that is carried off leaves no trail between, time that goes back forgets.
    for (int i = 0; i < 200; ++i) f.step({{9, {110, 0, 104}, .5f, 1.f}}, 110, 104, now += .1);
    AIVERSE_TEST_CHECK(len(f.bend({110.2f, 0, 104}, .5f)) > .3f);
    f.step({{9, {120, 0, 104}, .5f, 1.f}}, 110, 104, now += .1);
    AIVERSE_TEST_CHECK(len(f.bend({115, 0, 104}, .5f)) == 0 && len(f.bend({120.2f, 0, 104}, .5f)) > .3f);
    f.step({}, 110, 104, 1);
    AIVERSE_TEST_CHECK(f.live() == 0 && len(f.bend({120.2f, 0, 104}, .5f)) == 0);

    // Broken input presses nothing; places below zero work.
    const float nan = std::numeric_limits<float>::quiet_NaN();
    f.step({{1, {nan, 0, 104}, .5f, 1}, {2, {110, 0, 104}, 0, 1}, {3, {110, 0, 104}, nan, 1}, {4, {1e9f, 0, 0}, 1, 1}}, 110, 104, 1.1);
    AIVERSE_TEST_CHECK(f.live() == 0);
    f.step({{5, {-50, 0, -70}, .5f, 1}}, -50, -70, 1.2);
    AIVERSE_TEST_CHECK(len(f.bend({-49.8f, 0, -70}, .5f)) > .3f);

    // The roots of a patch: two stalks, a flower that hangs on the second, on a node that stands on its side and is larger.
    Model m;
    const auto card = [&](float x, float y0, float y1, float wide) {
        const uint32_t b = uint32_t(m.vertices.size());
        for (const auto& q : {float2{-wide, y0}, float2{wide, y0}, float2{wide, y1}, float2{-wide, y1}}) {
            ModelVertex v;
            v.pos = {x + q.x, -.25f, q.y};                      // z up in the mesh
            v.uv = {.3f + q.x, .7f};
            m.vertices.push_back(v);
        }
        for (uint32_t i : {0u, 1u, 2u, 0u, 2u, 3u}) m.indices.push_back(b + i);
    };
    card(-.4f, 0, .5f, .01f); card(.4f, 0, .5f, .01f); card(.45f, .52f, .55f, .05f);
    Primitive part;
    part.indexCount = uint32_t(m.indices.size()); part.vertexCount = uint32_t(m.vertices.size());
    MeshDef mesh;
    mesh.primitives.push_back(part);
    m.meshes.push_back(mesh);
    Node node;
    node.mesh = 0;
    m.nodes.push_back(node);
    mat4 stand = mat4::scale({2, 2, 2});                        // x -> x, y -> -z, z -> y
    stand.at(1, 1) = 0; stand.at(2, 1) = -2; stand.at(1, 2) = 2; stand.at(2, 2) = 0;
    m.bindWorld.push_back(stand);
    m.boundsMin = {-.9f, 0, .5f}; m.boundsMax = {1, 1.1f, .5f};
    const auto uvs = m.vertices;
    TreadModel t;
    AIVERSE_TEST_CHECK(writeTreadRoots(m, t) && t.up == 2 && t.reach > 0);
    for (size_t i = 0; i < m.vertices.size(); ++i) {
        const auto& v = m.vertices[i];
        AIVERSE_TEST_CHECK(std::fabs(v.uv.x - uvs[i].uv.x) < 2.f / 8192 && std::fabs(v.uv.y - uvs[i].uv.y) < 2.f / 8192);
        const float a = tread_detail::unpackUv(v.uv.x) * t.reach, b2 = tread_detail::unpackUv(v.uv.y) * t.reach;
        AIVERSE_TEST_CHECK(std::fabs(v.pos.x + a - (i < 4 ? -.4f : .4f)) < .003f && std::fabs(v.pos.y + b2 + .25f) < .003f);
    }
    m.vertices[0].uv.x = 9;                                     // no room in the texture coordinates: left alone
    AIVERSE_TEST_CHECK(!writeTreadRoots(m, t));

    // Which objects press: whatever stands on the ground and can move there.
    game::UnitType walker;
    walker.speed = Real::fromInt(3);
    SceneObject o;
    o.pos = {4, 9, 5};
    TreadBody b;
    AIVERSE_TEST_CHECK(game::treadBody(o, walker, 2.f, 3, b) && b.pos.y == 2.f && b.radius == .5f && b.height > b.radius && b.id != 0);
    auto wrong = [&](auto change) { SceneObject c = o; game::UnitType t = walker; change(c, t); return game::treadBody(c, t, 2.f, 3, b); };
    AIVERSE_TEST_CHECK(!wrong([](auto& c, auto&) { c.visible = false; }));
    AIVERSE_TEST_CHECK(!wrong([](auto& c, auto&) { c.remembered = true; }));
    AIVERSE_TEST_CHECK(!wrong([](auto& c, auto&) { c.isProjectile = true; }));
    AIVERSE_TEST_CHECK(!wrong([](auto& c, auto&) { c.posed = c.poseHasY = true; c.poseY = 5; }));
    AIVERSE_TEST_CHECK(!wrong([](auto&, auto& t) { t.structure = true; }));
    AIVERSE_TEST_CHECK(!wrong([](auto&, auto& t) { t.layer = game::kLayerAir; }));
    AIVERSE_TEST_CHECK(!wrong([](auto&, auto& t) { t.speed = Real{}; }));                      // a tree, a crate at rest
    AIVERSE_TEST_CHECK(wrong([](auto& c, auto& t) { t.speed = Real{}; c.moving = true; }));    // a native body that rolls

    // Settings.
    std::vector<std::string> warnings;
    const char* kinds = R"("kinds": [{"id": "fern", "model": "a.glb", "perCell": {"moss": 1}}, {"id": "stone", "model": "b.glb", "perCell": {"moss": 1}, "bend": 0}])";
    auto c = game::parseGroundCover(Json::parse(std::string("{") + kinds + "}"), &warnings);
    AIVERSE_TEST_CHECK(c.tread && c.recover == 45 && c.kinds[0].bend == 1 && c.kinds[1].bend == 0 && warnings.empty());
    c = game::parseGroundCover(Json::parse(std::string(R"({"tread": {"recover": 8, "typo": 1}, )") + kinds + "}"), &warnings);
    AIVERSE_TEST_CHECK(c.tread && c.recover == 8 && warnings.size() == 1);
    AIVERSE_TEST_CHECK(!game::parseGroundCover(Json::parse(std::string(R"({"tread": false, )") + kinds + "}")).tread);
    return 0;
}
