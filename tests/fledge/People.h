// People made of several skeletons for the tests, and a digest of what is computed from them.
#pragma once
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/render/Animation.h"
#include <string>
#include <vector>

namespace people_tests {
using namespace nemi;
using render::float3;

struct Digest {
    uint64_t h = kFnv64Offset;
    void add(float x) {
        x += 0.0f;
        h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h);
    }
    void add(int x) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&x), sizeof x, h); }
    void add(const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(int(s.size())); }
    void add(float3 v) { add(v.x), add(v.y), add(v.z); }
    void add(const render::mat4& m) { for (float x : m.m) add(x); }
    void add(const render::AnimClip& c) {
        add(c.name), add(c.duration);
        for (const auto& t : c.channels) {
            add(t.node), add(int(t.path)), add(int(t.comps));
            for (float x : t.times) add(x);
            for (float x : t.values) add(x);
        }
    }
};
inline float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

struct Bone {
    const char* name;
    const char* parent;
    float3 place; // in the model
};
inline constexpr const char* no = nullptr;
inline const std::vector<Bone> bones = {
    {"root", no, {0, 0, 0}}, {"pelvis", "root", {0, 1, 0}}, {"spine_01", "pelvis", {0, 1.1f, 0}}, {"spine_02", "spine_01", {0, 1.2f, 0.01f}},
    {"spine_03", "spine_02", {0, 1.35f, 0}}, {"neck_01", "spine_03", {0, 1.5f, 0}}, {"head", "neck_01", {0, 1.6f, 0.02f}},
    {"clavicle_l", "spine_03", {0.05f, 1.45f, 0}}, {"upperarm_l", "clavicle_l", {0.18f, 1.45f, 0}}, {"lowerarm_l", "upperarm_l", {0.4f, 1.25f, 0.02f}},
    {"hand_l", "lowerarm_l", {0.6f, 1.05f, 0.05f}}, {"clavicle_r", "spine_03", {-0.05f, 1.45f, 0}}, {"upperarm_r", "clavicle_r", {-0.18f, 1.45f, 0}},
    {"lowerarm_r", "upperarm_r", {-0.4f, 1.25f, 0.02f}}, {"hand_r", "lowerarm_r", {-0.6f, 1.05f, 0.05f}}, {"thigh_l", "pelvis", {0.1f, 0.95f, 0}},
    {"calf_l", "thigh_l", {0.11f, 0.5f, 0.02f}}, {"foot_l", "calf_l", {0.11f, 0.08f, -0.02f}}, {"thigh_r", "pelvis", {-0.1f, 0.95f, 0}},
    {"calf_r", "thigh_r", {-0.11f, 0.5f, 0.02f}}, {"foot_r", "calf_r", {-0.11f, 0.08f, -0.02f}}, {"VividEye_l", "head", {0.03f, 1.65f, 0.08f}},
    {"VividEye_r", "head", {-0.03f, 1.65f, 0.08f}}};

// Adds a skeleton with the bones that `take` wants; its names get what `call` makes of them.
template <class Take, class Call> void skeleton(render::Model& m, Random& r, float loose, Take&& take, Call&& call) {
    using namespace render;
    std::vector<std::pair<std::string, int>> made;
    std::vector<mat4> world(m.nodes.size());
    for (const Bone& b : bones) {
        if (!take(std::string(b.name))) continue;
        int parent = -1;
        for (const auto& [name, id] : made) if (b.parent && name == b.parent) parent = id;
        Node n;
        n.name = call(std::string(b.name)), n.parent = parent;
        n.r = quat::axisAngle({number(r, 1), number(r, 1), 1.1f}, number(r, 0.8f));
        const mat4 up = parent < 0 ? mat4{} : world[size_t(parent)];
        const float3 p = up.inverse().transformPoint(b.place + float3{number(r, loose), number(r, loose), number(r, loose)});
        n.t = p;
        if (std::string(b.name) == "head") n.s = {1.02f, 1, 0.99f};
        world.push_back(up * mat4::trs(n.t, n.r, n.s));
        made.push_back({b.name, int(m.nodes.size())});
        if (parent >= 0) m.nodes[size_t(parent)].children.push_back(int(m.nodes.size()));
        m.nodes.push_back(n);
    }
}
inline render::Model people(uint32_t seed) {
    using namespace render;
    Random r(seed);
    Model m;
    const auto same = [](std::string s) { return "body/" + s; };
    skeleton(m, r, 0.0f, [](const std::string&) { return true; }, seed & 1 ? same : +[](std::string s) { return s; });
    Random again(seed); // clothes on the same bones, then a face with other turns and without arms or legs
    skeleton(m, again, 0.0f, [](const std::string& s) { return s.find("Eye") == s.npos && s != "head"; }, [](std::string s) { return "coat/" + s; });
    skeleton(m, r, 0.02f, [](const std::string& s) { return s.find("thigh") == s.npos && s.find("calf") == s.npos && s.find("foot") == s.npos && s.find("lowerarm") == s.npos && s.find("hand") == s.npos; },
             [](std::string s) { return "face/" + s; });
    Random third(seed);
    skeleton(m, third, 0.0f, [](const std::string& s) { return s.find("arm") == s.npos || s.find("upper") != s.npos; }, [](std::string s) { return "hood/" + s; });
    Node own;
    own.name = "face/jaw", own.parent = int(m.nodes.size()) - 1, own.t = {0, 0.01f, 0.03f};
    m.nodes.push_back(own);
    MeshDef mesh;
    mesh.name = "Head";
    mesh.morphTargetNames = {"other", "eyeBlinkLeft", "eyeBlinkRight", "mouthSmileLeft", "browInnerUp", "eyeLookInLeft", "eyeLookOutRight", "eyeLookOutLeft", "eyeLookUpLeft", "jawOpen"};
    m.meshes.push_back(mesh);
    Node head;
    head.name = "Head", head.mesh = 0, head.weights[0] = 0.3f, head.weights[9] = 0.05f;
    m.nodes.push_back(head);
    m.finalize();
    m.boundsMin = {-0.5f, 0, -0.2f}, m.boundsMax = {0.5f, 1.8f, 0.2f};
    return m;
}
} // namespace people_tests
