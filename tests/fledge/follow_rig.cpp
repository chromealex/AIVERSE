// Joints that follow others and what hangs on the head, in Fledge (follow_rig.fdg) against the C++ before: random skeletons with helper joints,
// jaws, eyes, faces with shapes and cards of hair. The numbers are rounded to 1/512, as they come from sines and roots.
#include "engine/character/vivid/Face.h"
#include "engine/character/vivid/MetaHumanAdapter.h"
#include "engine/render/Animation.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <random>
#include <string>

using namespace nemi;
using namespace nemi::vivid;
namespace {
std::mt19937_64 dice;
int in(int low, int high) { return low + int(dice() % uint64_t(high - low + 1)); }
float f(float low, float high) { return low + (high - low) * float(dice() % 65536) / 65536.f; }
render::quat turn() { return render::qnormalize({f(-1, 1), f(-1, 1), f(-1, 1), f(-1, 1)}); }
struct Digest {
    uint64_t h = 1469598103934665603ull;
    void add(int64_t v) { h = (h ^ uint64_t(v)) * 1099511628211ull; }
    void add(float v) { add(int64_t(std::llround(double(v) * 512))); }
    void add(render::quat q) { // q and -q turn the same way
        const float s = std::fabs(q.w) > .01f ? (q.w < 0 ? -1.f : 1.f) : 1.f;
        for (float v : {q.x * s, q.y * s, q.z * s, q.w * s}) add(v);
    }
};
render::Model person() {
    render::Model m;
    std::vector<std::string> names{"root_1", "pelvis", "spine_05", "neck_02", "head", "FACIAL_C_Jaw", "FACIAL_L_Eye", "FACIAL_R_Eye"};
    for (const char* side : {"_l", "_r"})
        for (const char* n : {"upperarm", "lowerarm", "hand", "thigh", "calf", "upperarm_half", "lowerarm_half", "thigh_correctiveRoot", "calf_half", "lowerarm_twist_01", "lowerarm_twist_02"})
            names.push_back(std::string(n) + side);
    const auto find = [&](const std::string& n) { return int(std::find(names.begin(), names.end(), n) - names.begin()); };
    for (const auto& name : names) {
        render::Node n;
        n.name = name;
        n.t = {f(-.3f, .3f), f(-.3f, .3f), f(-.3f, .3f)};
        n.r = in(0, 3) ? turn() : render::quat{};
        if (!in(0, 5)) n.s = {f(.5f, 2), f(.5f, 2), f(.5f, 2)};
        const std::string side = name.size() > 2 ? name.substr(name.size() - 2) : "";
        const auto starts = [&](const char* w) { return name.rfind(w, 0) == 0; };
        n.parent = name == "root_1" ? -1 : name == "pelvis" ? 0 : name == "spine_05" ? 1 : name == "neck_02" ? 2 : name == "head" ? 3 : starts("FACIAL") ? 4
                   : starts("upperarm_half") || starts("lowerarm_half") || starts("calf_half") || starts("thigh_c") ? (in(0, 1) ? find(name.substr(0, name.find('_')) + side) : -2)
                   : starts("lowerarm_twist") || starts("hand") ? find("lowerarm" + side) : starts("lowerarm") ? find("upperarm" + side)
                   : starts("upperarm") ? 2 : starts("calf") ? find("thigh" + side) : 1;
        if (n.parent == -2) n.parent = starts("upperarm") ? 2 : starts("lowerarm") ? find("upperarm" + side) : starts("calf") ? find("thigh" + side) : 1;
        m.nodes.push_back(n);
    }
    render::MeshDef face;
    face.name = "Ada_FaceMesh_LOD0";
    for (size_t i = 0; i < kChannelCount; ++i) face.morphTargetNames.push_back(std::string(channelName(Channel(i))));
    for (int k = 0; k < 3; ++k) {
        render::Primitive p;
        p.material = k;
        p.firstVertex = uint32_t(m.vertices.size());
        p.vertexCount = 8;
        p.firstIndex = uint32_t(m.indices.size());
        p.indexCount = 24;
        for (int v = 0; v < 8; ++v) {
            render::ModelVertex x{};
            x.pos = {f(-.1f, .1f), f(1.5f, 1.8f), f(-.1f, .1f)};
            x.nrm = {0, 1, 0};
            m.vertices.push_back(x);
        }
        for (int v = 0; v < 24; ++v) m.indices.push_back(p.firstVertex + uint32_t(in(0, 7)));
        p.morphTargets = int(kChannelCount);
        p.morphDeltas.resize(kChannelCount * 8 * 6);
        if (in(0, 2) == 0) for (int v = 0; v < 6; ++v) p.morphDeltas[size_t(in(0, int(p.morphDeltas.size()) - 1))] = f(-.001f, .001f);
        face.primitives.push_back(p);
    }
    for (const char* n : {"x_head_shader", "x_teeth_shader", "x_eyeLeft_shader"}) {
        render::Material x;
        x.name = n;
        m.materials.push_back(x);
    }
    m.meshes.push_back(face);
    render::Node holder;
    holder.name = "face";
    holder.mesh = 0;
    m.nodes.push_back(holder);
    for (int k = 0; k < 3; ++k) { // hair beside the head
        render::MeshDef cards;
        cards.name = "Hair_CardsMesh_Group" + std::to_string(k) + "_LOD0";
        auto p = face.primitives[0];
        p.morphTargets = 0;
        p.morphDeltas.clear();
        cards.primitives.push_back(p);
        m.meshes.push_back(cards);
        render::Node n;
        n.name = cards.name;
        n.mesh = k + 1;
        n.t = {f(-1, 1), f(1, 2), f(-1, 1)};
        n.r = turn();
        n.s = {f(.3f, 2), f(.3f, 2), k == 2 && in(0, 3) == 0 ? 0.f : f(.3f, 2)};
        n.parent = in(0, 2) - 1;
        m.nodes.push_back(n);
    }
    for (size_t i = 0; i < m.nodes.size(); ++i)
        if (m.nodes[i].parent >= 0) m.nodes[size_t(m.nodes[i].parent)].children.push_back(int(i));
    m.finalize();
    return m;
}
} // namespace

int main(int argc, char**) {
    dice.seed(5);
    if (argc > 1) {
        const auto m = person();
        const auto rig = buildMetaHumanRig(m);
        render::Pose rest;
        render::bindPose(m, rest);
        double best = 1e30;
        for (int again = 0; again < 9; ++again) {
            const auto from = std::chrono::steady_clock::now();
            for (int k = 0; k < 2000; ++k) {
                auto pose = rest;
                applyMetaHumanRig(rig, m, pose);
            }
            best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / 2000);
        }
        std::printf("%zu joints that follow, jaw %d: %.2f us\n", rig.drivers.size(), rig.jaw, best);
        return 0;
    }
    Digest followed, hung, combed;
    int jaws = 0, eyes = 0, joints = 0, cards = 0;
    for (int round = 0; round < 400; ++round) {
        auto m = person();
        const auto rig = buildMetaHumanRig(m);
        joints += int(rig.drivers.size()), jaws += rig.jaw >= 0, eyes += rig.eyeL >= 0;
        followed.add(int64_t(rig.jaw)), followed.add(int64_t(rig.eyeL)), followed.add(int64_t(rig.eyeR)), followed.add(int64_t(rig.jawOpen.size()));
        render::Pose pose;
        render::bindPose(m, pose);
        for (auto& p : pose) {
            if (in(0, 2)) p.r = render::qnormalize(p.r * (in(0, 3) ? render::quat::axisAngle({f(-1, 1), 1, f(-1, 1)}, f(-.4f, .4f)) : turn()));
            for (auto& w : p.w) w = in(0, 2) ? 0.f : f(0, 1);
        }
        applyMetaHumanRig(rig, m, pose);
        for (const auto& p : pose) followed.add(p.r);
        const int bound = bindMetaHumanGrooms(m);
        cards += bound;
        hung.add(int64_t(bound));
        for (const auto& n : m.nodes) hung.add(int64_t(n.parent)), hung.add(n.t.x), hung.add(n.t.y), hung.add(n.t.z), hung.add(n.r), hung.add(n.s.x), hung.add(n.s.y), hung.add(n.s.z);
        combed.add(int64_t(orientMetaHumanCardTangents(m)));
        for (const auto& v : m.vertices) combed.add(v.tangent.x), combed.add(v.tangent.y), combed.add(v.tangent.z);
    }
    const uint64_t before[] = {0xa3906a000ac01435, 0xca70089087eb952e, 0x2bf055fa7b71e7e8}; // of the C++
    std::printf("followed %016llx hung %016llx combed %016llx (joints %d jaws %d eyes %d cards %d)\n", (unsigned long long)followed.h, (unsigned long long)hung.h, (unsigned long long)combed.h,
                joints, jaws, eyes, cards);
    return followed.h != before[0] || hung.h != before[1] || combed.h != before[2];
}
