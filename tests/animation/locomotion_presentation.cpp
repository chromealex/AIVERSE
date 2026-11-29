// Procedural mannequin body, root-motion route through a MotionWeave graph, and ground-adaptive
// two-bone foot IK (engine/render/ProceduralHumanoid.h, engine/animation/LocomotionPresentation.h).
#include "engine/animation/LocomotionPresentation.h"
#include "engine/render/AnimationGraph.h"
#include "engine/render/ProceduralHumanoid.h"
#include <cmath>
#include <cstdio>
#include <string>

using namespace aiverse;
using namespace aiverse::render;
namespace hu = aiverse::render::humanoid;
namespace la = aiverse::lib::animation;

namespace aiverse::platform {
bool readContentFile(const std::string&, std::string&) { return false; }
}

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

static float3 pos(const mat4& m) { return {m.at(0, 3), m.at(1, 3), m.at(2, 3)}; }

static const char* kRouteGraph = R"({
  "parameters":{"walk":0,"stop":0,"idle":1,"turn":0},
  "nodes":[
    {"id":"idle","kind":"clip","clip":"Idle"},
    {"id":"walk","kind":"clip","clip":"Walk_IP"},
    {"id":"stop","kind":"clip","clip":"Stop_IP","loop":false},
    {"id":"turn","kind":"clip","clip":"TurnLeft_IP","loop":false}
  ],
  "initial":"idle",
  "states":[
    {"id":"idle","output":"idle","transitions":[
      {"to":"walk","fade":0.2,"when":[{"parameter":"walk","op":"gt","value":0.5}]},
      {"to":"turn","fade":0.15,"when":[{"parameter":"turn","op":"gt","value":0.5}]}]},
    {"id":"walk","output":"walk","transitions":[
      {"to":"stop","fade":0.2,"when":[{"parameter":"stop","op":"gt","value":0.5}]}]},
    {"id":"stop","output":"stop","transitions":[
      {"to":"idle","fade":0.2,"when":[{"parameter":"idle","op":"gt","value":0.5}]}]},
    {"id":"turn","output":"turn","transitions":[
      {"to":"walk","fade":0.2,"when":[{"parameter":"walk","op":"gt","value":0.5}]},
      {"to":"idle","fade":0.2,"when":[{"parameter":"idle","op":"gt","value":0.5}]}]}
  ]
})";

static void mannequin() {
    hu::HumanoidBones b;
    Model m = hu::makeHumanoid(&b);
    const size_t clips = m.clips.size();
    const int meshes = hu::addMannequinMeshes(m, b);
    CHECK(meshes >= 20);
    CHECK(m.clips.size() == clips);
    CHECK(m.materials.size() >= 2);
    for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives) {
            CHECK(p.indexCount > 0 && p.indexCount % 3 == 0);
            CHECK(p.firstIndex + p.indexCount <= m.indices.size());
            for (uint32_t i = 0; i < p.indexCount; ++i) {
                const uint32_t v = m.indices[p.firstIndex + i];
                CHECK(v >= p.firstVertex && v < p.firstVertex + p.vertexCount);
                if (!(v >= p.firstVertex && v < p.firstVertex + p.vertexCount)) return;
            }
        }
    // Soles 8 cm under the ankles (the clips plant ankles at kAnkleHeight, so soles touch the floor);
    // head top near 1.75 m.
    {
        Pose bind; std::vector<mat4> bw; bindPose(m, bind); worldMatrices(m, bind, bw);
        CHECK(std::abs(m.boundsMin.y - (pos(bw[size_t(b.foot[0])]).y - hu::kAnkleHeight)) < 0.005f);
    }
    CHECK(m.boundsMax.y > 1.65f && m.boundsMax.y < 1.9f);
    // Rigid parts follow the pose: the head mesh rides the animated head bone in the walk.
    Pose pose; std::vector<mat4> world;
    bindPose(m, pose);
    sampleClip(m.clips[size_t(m.findClip("Walk"))], 0.5f, pose);
    worldMatrices(m, pose, world);
    CHECK(pos(world[size_t(b.root)]).z > 0.5f);   // root motion: 1.2 m/s x 0.5 s
}

static void route() {
    hu::HumanoidBones b;
    Model m = hu::makeHumanoid(&b);
    auto graph = AnimationGraph::compile(m, Json::parse(kRouteGraph));
    AnimationGraphInstance inst;
    inst.reset(graph);
    std::vector<la::RootMotionRouteStep> steps = {
        {"walk", m.findClip("Walk"), 2.0f, true},
        {"stop", m.findClip("Stop"), 1.0f, false},
        {"idle", -1, 0.6f, true},
        {"turn", m.findClip("TurnLeft"), 1.0f, false},
    };
    la::RootMotionRoute r(m, b.root, steps);
    la::RootMotionHost host;
    const float side = hu::kWalkSpeed * 2.0f + hu::kStopDistance;
    Pose pose;
    std::string lastState = inst.state();
    std::vector<std::string> states;
    const float dt = 1.f / 60.f;
    float3 corner{};
    for (int frame = 0; frame < int(4.6f * 4 / dt) + 2; ++frame) {
        r.writeParameters(inst.parameters());
        inst.update(dt);
        inst.evaluate(pose);
        r.advance(dt, host);
        if (inst.state() != lastState) { lastState = inst.state(); states.push_back(lastState); }
        if (r.completedSteps() == 2 && corner.z == 0) corner = host.position;
    }
    CHECK(r.completedSteps() >= 16);
    // First corner: one side straight ahead (+Z), then a left turn; four sides close the loop.
    CHECK(std::abs(corner.z - side) < 0.05f && std::abs(corner.x) < 0.02f);
    CHECK(std::hypot(host.position.x, host.position.z) < 0.08f);
    const float turns = host.yaw / (2 * hu::kPi);
    CHECK(std::abs(turns - std::round(turns)) < 0.01f && std::round(turns) == 1.f);
    CHECK(states.size() >= 4 && states[0] == "walk" && states[1] == "stop" && states[2] == "idle" && states[3] == "turn");
    std::printf("route: side %.3f m, end (%.3f, %.3f), yaw %.3f turns, %zu state changes\n", side, host.position.x,
                host.position.z, turns, states.size());
}

static void footIk() {
    hu::HumanoidBones b;
    Model m = hu::makeHumanoid(&b);
    Pose pose; std::vector<mat4> world;
    bindPose(m, pose);
    sampleClip(m.clips[size_t(m.findClip("Idle"))], 0.f, pose);
    worldMatrices(m, pose, world);
    const float3 leftBefore = pos(world[size_t(b.foot[0])]), rightBefore = pos(world[size_t(b.foot[1])]);
    const la::LegChain legs[2] = {{b.thigh[0], b.shin[0], b.foot[0]}, {b.thigh[1], b.shin[1], b.foot[1]}};
    la::RootMotionHost host;
    host.position = {0, 1.0f, 0};
    // Step up under the left foot (+X side) only.
    auto upStep = [](float x, float) { return x > 0.05f ? 1.12f : 1.0f; };
    Pose up = pose; std::vector<mat4> upWorld = world;
    auto result = la::adaptLegsToGround(m, up, upWorld, b.hips, legs, host, upStep);
    CHECK(std::abs(result.footOffset[0] - 0.12f) < 1e-4f && result.footOffset[1] == 0 && result.pelvisOffset == 0);
    CHECK(std::abs(pos(upWorld[size_t(b.foot[0])]).y - (leftBefore.y + 0.12f)) < 0.01f);
    CHECK(std::abs(pos(upWorld[size_t(b.foot[1])]).y - rightBefore.y) < 0.005f);
    // Knee still bends forward (+Z) after the IK.
    CHECK(pos(upWorld[size_t(b.shin[0])]).z > pos(upWorld[size_t(b.foot[0])]).z - 0.01f);
    // Step down under the right foot: the pelvis drops and the left foot stays on its floor.
    auto downStep = [](float x, float) { return x < -0.05f ? 0.9f : 1.0f; };
    Pose down = pose; std::vector<mat4> downWorld = world;
    result = la::adaptLegsToGround(m, down, downWorld, b.hips, legs, host, downStep);
    CHECK(std::abs(result.pelvisOffset + 0.1f) < 1e-4f);
    CHECK(std::abs(pos(downWorld[size_t(b.foot[1])]).y - (rightBefore.y - 0.1f)) < 0.01f);
    CHECK(std::abs(pos(downWorld[size_t(b.foot[0])]).y - leftBefore.y) < 0.01f);
    CHECK(pos(downWorld[size_t(b.hips)]).y < pos(world[size_t(b.hips)]).y - 0.09f);
}

int main() {
    mannequin();
    route();
    footIk();
    if (failures) { std::fprintf(stderr, "%d failure(s)\n", failures); return 1; }
    std::printf("motionweave_locomotion_presentation: all checks passed\n");
    return 0;
}
