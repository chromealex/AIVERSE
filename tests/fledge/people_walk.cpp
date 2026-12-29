// Walks for people of several skeletons (engine/fledge/people_walk.fdg behind engine/character/vivid/HumanWalkPreview.cpp). The digests are those of
// the C++ before. Prints times with an argument.
#include "by_order.h"
#include "People.h"
#include "engine/character/vivid/HumanWalkPreview.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <sstream>

using namespace people_tests;
using namespace nemi::vivid;
namespace {
// A captured walk along +X with the arms stretched out in its first frame.
render::BvhMotion capture(uint32_t seed, float seconds) {
    Random r(seed);
    std::ostringstream s;
    int joints = 0;
    const auto joint = [&](const char* kind, const std::string& name, float x, float y, float z) {
        s << kind << " " << name << "\n{\n OFFSET " << x << " " << y << " " << z << "\n CHANNELS " << (joints ? "3" : "6 Xposition Yposition Zposition")
          << " Zrotation Yrotation Xrotation\n";
        ++joints;
    };
    const auto end = [&](float x, float y, float z) { s << " End Site\n {\n  OFFSET " << x << " " << y << " " << z << "\n }\n"; };
    s << "HIERARCHY\n";
    joint("ROOT", "Hips", 0, 0, 0);
    for (const float side : {1.f, -1.f}) {
        const std::string name = side > 0 ? "Left" : "Right";
        joint("JOINT", name + "UpLeg", 9 * side, -5, 0), joint("JOINT", name + "Leg", 0, -40, 0), joint("JOINT", name + "Foot", 0, -40, 0);
        joint("JOINT", name + "ToeBase", 0, -4, 12), end(0, 0, 3), s << "}\n}\n}\n}\n";
    }
    joint("JOINT", "LowerBack", 0, 8, 0), joint("JOINT", "Spine", 0, 12, 0), joint("JOINT", "Spine1", 0, 18, 0);
    joint("JOINT", "Neck", 0, 14, 0), joint("JOINT", "Head", 0, 9, 0), end(0, 10, 0), s << "}\n}\n";
    for (const float side : {1.f, -1.f}) {
        const std::string name = side > 0 ? "Left" : "Right";
        joint("JOINT", name + "Shoulder", 4 * side, 9, 0), joint("JOINT", name + "Arm", 10 * side, 1, 0), joint("JOINT", name + "ForeArm", 26 * side, 0, 0);
        joint("JOINT", name + "Hand", 24 * side, 0, 0), end(8 * side, 0, 0), s << "}\n}\n}\n}\n";
    }
    s << "}\n}\n}\n}\n";
    const int fps = 60, frames = int(seconds * float(fps)) + 1;
    s << "MOTION\nFrames: " << frames + 1 << "\nFrame Time: " << 1.f / float(fps) << "\n";
    const float lean = number(r, 10), look = number(r, 20), step = 20 + number(r, 4);
    for (int f = -1; f < frames; ++f) {
        std::vector<float> v(size_t(3 + joints * 3), 0.f);
        if (f >= 0) {
            const float t = float(f) / float(fps), w = 6.28318530718f / 1.0f, swing = std::sin(w * t);
            v[0] = 110 * t, v[1] = 84 + 1.5f * std::cos(2 * w * t), v[4] = 90;
            const auto set = [&](int j, float z, float y, float x) { v[size_t(3 + j * 3)] = z, v[size_t(4 + j * 3)] = y, v[size_t(5 + j * 3)] = x; };
            set(1, 0, 0, -step * swing), set(2, 0, 0, 12 + 12 * std::max(0.f, std::sin(w * t + 1.2f)));
            set(5, 0, 0, step * swing), set(6, 0, 0, 12 + 12 * std::max(0.f, -std::sin(w * t + 1.2f)));
            set(9, 0, 3 * swing, lean), set(11, 0, -5 * swing, 0), set(13, 0, 0, look);
            set(15, -70, 0, 9 * swing), set(16, 0, -12, 0), set(19, 70, 0, -9 * swing), set(20, 0, 12, 0);
        }
        for (float x : v) s << x << " ";
        s << "\n";
    }
    return render::parseBvhMotion(s.str());
}
void add(Digest& d, const HumanWalkPreviewStats& s) {
    for (int x : {s.completeRigs, s.relaxedArms, s.aPoseArms, s.tPoseArms, s.unknownArms, s.headChannels}) d.add(x);
}
void add(Digest& d, const HumanMocapWalk& w) {
    d.add(w.clip);
    for (float x : {w.strideLength, w.speed, w.maxStanceSlide, w.loopMismatch, w.trunkLeanCorrection, w.gazeCorrection, w.gazePitchMin, w.gazePitchMax, w.keyTime}) d.add(x);
    for (int x : {w.completeRigs, w.copiedRigs, w.partialRigs, w.mappedBones, w.firstFrame, w.lastFrame, w.cycles}) d.add(x);
    for (size_t k = 0; k < 2; ++k) {
        for (float x : w.stance[k]) d.add(x);
        for (float x : w.toeStance[k]) d.add(x);
        const auto& leg = w.legs[k];
        for (int x : {leg.hip, leg.knee, leg.ankle, leg.ball, w.toeNode[k]}) d.add(x);
        d.add(leg.sourceAnkle), d.add(leg.sourceBall), d.add(w.toeLocal[k]);
    }
}
template <class F> void tried(Digest& d, F&& f) {
    try { f(); }
    catch (const std::invalid_argument& e) { d.add(std::string(e.what())); }
}
template <class F> void time(const char* name, F&& f) {
    double best = 1e18;
    for (int k = 0; k < 9; ++k) {
        const auto a = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count());
    }
    std::printf("%-34s %10.1f us\n", name, best);
}
// Bones that the walks look for by other names, or not at all.
void change(render::Model& m, uint32_t seed) {
    const auto rename = [&](const std::string& from, const std::string& to) {
        for (auto& n : m.nodes) {
            if (n.name.size() >= from.size() && n.name.compare(n.name.size() - from.size(), from.size(), from) == 0) {
                n.name.replace(n.name.size() - from.size(), from.size(), to);
            }
        }
    };
    if (seed % 8 == 1) rename("thigh_l", "LeftUpLeg");
    if (seed % 8 == 5) rename("pelvis", "Hips");
    if (seed % 4 == 2) rename("spine_03", "spine_05"), rename("spine_02", "spine_03");
    if (seed % 5 == 3) rename("root", "root.001");
    if (seed % 7 == 5) rename("spine_01", "neck_02");
    if (seed % 7 == 6) rename("foot_r", "hoof_r");
    if (seed % 7 == 4) m.nodes[size_t(m.nodes.size() / 2)].name = "root"; // a skeleton in a skeleton
    if (seed % 3 == 0) { // a suit on the same bones as the first skeleton, a little aside
        const int first = int(m.nodes.size());
        for (int i = 0; i < 23; ++i) {
            render::Node n = m.nodes[size_t(i)];
            n.name = "suit/" + n.name.substr(n.name.rfind('/') + 1);
            if (n.parent >= 0) n.parent += first;
            else n.t = n.t + float3{0.5f, 0, 0.25f};
            for (int& child : n.children) child += first;
            m.nodes.push_back(n);
        }
        m.finalize();
    }
    if (seed % 2 == 0) { // balls of the feet of the first skeleton
        for (const std::string side : {"_l", "_r"}) {
            for (size_t i = 0; i < 24; ++i) {
                if (m.nodes[i].name.size() < 6 || m.nodes[i].name.substr(m.nodes[i].name.size() - 6) != "foot" + side) continue;
                render::Node ball;
                ball.name = "ball" + side, ball.parent = int(i), ball.t = {0, -0.04f, 0.12f};
                m.nodes[i].children.push_back(int(m.nodes.size()));
                m.nodes.push_back(ball);
                break;
            }
        }
        m.finalize();
    }
}
} // namespace
int main(int argc, char**) {
    const render::WalkCycleSettings settings;
    if (argc > 1) {
        const auto m = people(3);
        const auto walk = capture(3, 3.2f);
        time("made walk", [&] { humanWalkPreviewClip(m, settings); });
        time("made walk with a captured body", [&] { humanWalkPreviewClip(m, settings, nullptr, &walk); });
        time("captured walk", [&] { humanMocapWalk(m, walk); });
        return 0;
    }
    Digest made, captured, loops;
    int walks = 0;
    for (uint32_t seed = 1; seed <= 18; ++seed) {
        auto m = people(seed);
        change(m, seed);
        const auto walk = capture(seed, seed % 3 ? 3.2f : 1.9f);
        HumanWalkPreviewStats stats;
        tried(made, [&] { made.add(humanWalkPreviewClip(m, settings, &stats)); });
        add(made, stats);
        tried(captured, [&] { captured.add(humanWalkPreviewClip(m, settings, &stats, &walk)); });
        add(captured, stats);
        render::BvhWalkCycleOptions options;
        if (seed % 6 == 0) options.cycles = 3;
        tried(loops, [&] { add(loops, humanMocapWalk(m, walk, options)), ++walks; });
    }
    std::printf("walks %d\nmade %016llx\ncaptured %016llx\nloops %016llx\n", walks, (unsigned long long)made.h, (unsigned long long)captured.h, (unsigned long long)loops.h);
    return made.h == BY_ORDER(0x9b8b65ca5a320bb4, 0xf3304bffc750c8d2) && captured.h == BY_ORDER(0xdcb9744a8e32935c, 0x1e75f4f2278c44e5) && loops.h == BY_ORDER(0x28b34e63d5647aed, 0x62916bc198e7ca64) ? 0 : 1;   // of the C++ before
}
