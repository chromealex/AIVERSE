// Montages, the controls of a face, the settings of the network that finds people and the note of a walking network over montage.fdg,
// face_rig.fdg, capture_net.fdg and neural_walk.fdg. The digests come from the C++ that they took the place of.
#include "by_order.h"
#include "engine/animation/AnimationMontage.h"
#include "engine/animation/FacialControlRig.h"
#include "engine/animation/capture/NeuralPoseEstimator.h"
#include "engine/animation/director/NeuralLocomotionProvider.h"
#include "engine/core/Hash.h"

#include <bit>
#include <cstdio>

using namespace nemi;
namespace an = nemi::lib::animation;
namespace cap = nemi::animation::capture;

namespace {

uint64_t state;
uint64_t sum;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
float part(int64_t low, int64_t high) { return float(pick(low, high)) / 1000.f; }
void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v))); }
void add(const std::string& s) {
    for (char c : s) add(uint64_t(uint8_t(c)));
    add(uint64_t(s.size()) << 32);
}
const char* word(std::initializer_list<const char*> list) { return list.begin()[pick(0, int64_t(list.size()) - 1)]; }
const float kNone = std::numeric_limits<float>::quiet_NaN();

render::Model figure() {
    render::Model m;
    for (const char* name : {"Hips", "Spine", "Head", "Face", "Teeth", "Teeth"}) {
        decltype(m.nodes)::value_type n;
        n.name = name;
        n.parent = int(m.nodes.size()) - 1;
        n.t = {part(-900, 900), part(-900, 900), part(-900, 900)};
        n.r = render::qnormalize({part(-900, 900), part(-900, 900), part(-900, 900), part(100, 900)});
        m.nodes.push_back(n);
    }
    for (int i = 0; i < 3; ++i) {
        render::AnimClip c;
        c.name = "clip" + std::to_string(i);
        c.duration = part(200, 3000);
        for (int node = 0; node < 3; ++node) {
            render::AnimChannel turn;
            turn.node = node;
            turn.path = render::AnimChannel::Rotation;
            render::AnimChannel move;
            move.node = node;
            move.path = render::AnimChannel::Translation;
            for (int k = 0; k < 3; ++k) {
                const float t = c.duration * float(k) / 2;
                turn.times.push_back(t);
                move.times.push_back(t);
                const auto q = render::qnormalize({part(-900, 900), part(-900, 900), part(-900, 900), part(-900, 900)});
                for (float x : {q.x, q.y, q.z, q.w}) turn.values.push_back(x);
                for (int x = 0; x < 3; ++x) move.values.push_back(part(-900, 900));
            }
            c.channels.push_back(turn);
            c.channels.push_back(move);
        }
        m.clips.push_back(c);
    }
    for (int i = 0; i < 2; ++i) {
        decltype(m.meshes)::value_type mesh;
        mesh.morphTargetNames = i ? std::vector<std::string>{"bite"} : std::vector<std::string>{"open", "smile", "wink"};
        mesh.primitives.resize(1);
        mesh.primitives[0].morphTargets = int(mesh.morphTargetNames.size());
        m.meshes.push_back(std::move(mesh));
    }
    m.nodes[3].mesh = 0;
    m.nodes[4].mesh = 1;
    m.finalize();
    return m;
}

void add(const render::Pose& p) {
    for (const auto& n : p) {
        for (float x : {n.t.x, n.t.y, n.t.z, n.r.x, n.r.y, n.r.z, n.r.w, n.s.x, n.s.y, n.s.z}) add(x);
        for (int i = 0; i < 4; ++i) add(n.w[i]);
    }
}

void montages() {
    const render::Model m = figure();
    for (int i = 0; i < 1500; ++i) {
        an::MontageDefinition d;
        d.model = &m;
        d.slot = "upper";
        d.maskRoot = int(pick(-1, once(30) ? 9 : 5));
        d.blendIn = once(30) ? -1.f : part(0, 400);
        d.blendOut = once(3) ? 0.f : part(0, 400);
        const int n = int(pick(once(40) ? 0 : 1, 4));
        for (int k = 0; k < n; ++k) {
            an::MontageSection s;
            s.name = once(60) ? "" : "s" + std::to_string(once(60) ? 0 : k);
            s.clip = int(pick(once(60) ? -1 : 0, once(60) ? 3 : 2));
            const float whole = m.clips[size_t(std::clamp(s.clip, 0, 2))].duration;
            s.begin = once(3) ? 0 : whole * part(0, 700);
            s.end = once(60) ? whole + 1 : once(3) ? whole : s.begin + (whole - s.begin) * part(once(60) ? 0 : 5, 1000);
            s.next = int(pick(-1, once(60) ? n : n - 1));
            for (int64_t q = pick(0, 3); q > 0; --q) {
                an::AnimationNotifyKey key;
                key.time = once(90) ? kNone : once(4) ? s.begin : once(4) ? s.end : s.begin + (s.end - s.begin) * part(0, 1000);
                key.name = once(90) ? "" : "n" + std::to_string(q);
                s.notifies.push_back(key);
            }
            d.sections.push_back(s);
        }
        try {
            const auto ready = an::MontageDefinition::compile(d);
            for (uint8_t b : ready->mask) add(uint64_t(b));
            an::MontagePlayer p;
            const int first = int(pick(0, n));
            const float speed = once(20) ? 1e38f : part(once(20) ? 0 : 100, 4000);
            add(uint64_t(p.play(ready, first, speed)));
            render::Pose pose;
            for (int t = 0; t < 12; ++t) {
                p.update(once(30) ? kNone : once(30) ? 100.f : part(0, 300));
                add(uint64_t(p.active()) << 8 | uint64_t(p.section() + 1));
                add(p.time());
                add(p.error());
                for (const auto& e : p.events()) {
                    add(e.name);
                    add(std::bit_cast<uint64_t>(e.absoluteTime));
                    add(uint64_t(e.cycle) << 16 | e.keyIndex);
                }
                render::bindPose(m, pose);
                add(uint64_t(p.apply(m, pose)));
                add(pose);
            }
        } catch (const std::invalid_argument& e) {
            add(std::string(e.what()));
        }
    }
}

Json odd() {
    switch (pick(0, 5)) {
    case 0: return Json();
    case 1: return Json::string("odd");
    case 2: return Json::array();
    case 3: return Json::object();
    case 4: return Json::number(5000.0, 1);
    default: return Json::number(double(part(-3000, 3000)), 3);
    }
}

void faces() {
    const render::Model m = figure();
    for (int i = 0; i < 3000; ++i) {
        render::AnimationParameters told;
        for (const char* name : {"jaw", "smile", "wink", "bite"}) told.values[name] = part(-500, 1500);
        if (once(9)) told.values["wink"] = kNone;
        Json file = Json::object();
        if (!once(60)) file.set("version", once(60) ? Json::number(2.0, 1) : Json::number(int64_t(1)));
        Json list = Json::array();
        for (int64_t k = pick(0, 4); k > 0; --k) {
            Json c = Json::object();
            const auto put = [&](const char* name, Json value) { if (!once(60)) c.set(name, once(60) ? odd() : value); };
            put("parameter", Json::string(word({"jaw", "smile", "wink", "bite", "jaw", "smile", "bite", "none"})));
            const bool teeth = once(9);
            put("node", Json::string(teeth ? word({"Teeth", "Hips"}) : "Face"));
            put("target", Json::string(word({"open", "smile", "wink", "open", "smile", "wink", "bite"})));
            if (once(2)) put("gain", Json::number(double(part(0, once(20) ? 9000 : 4000)), 3));
            if (once(2)) put("bias", Json::number(double(part(-900, 900)), 3));
            if (once(2)) put("halfLife", Json::number(double(part(0, 900)), 3));
            if (once(2)) put("blend", Json::string(once(20) ? "mix" : word({"override", "additive"})));
            list.push(once(60) ? odd() : c);
        }
        if (!once(20)) file.set("morphs", once(60) ? odd() : list);
        try {
            const auto rig = an::FacialControlRig::compile(m, file, told);
            for (const auto& b : rig.bindings()) {
                add(b.parameter + "/" + b.nodeName + "/" + b.morphName);
                add(uint64_t(b.node) << 16 | uint64_t(b.channel) << 1 | uint64_t(b.blend == an::FacialControlRig::Blend::Additive));
                for (float x : {b.gain, b.bias, b.halfLife}) add(x);
            }
            an::FacialControlState kept;
            for (int t = 0; t < 5; ++t) {
                for (auto& v : told.values) v.second = once(60) ? kNone : part(-500, 1500);
                render::Pose pose;
                render::bindPose(m, pose);
                for (int w = 0; w < 3; ++w) pose[3].w[w] = part(0, 1000);
                std::string error;
                const float dt = once(30) ? -1.f : part(0, 90), weight = once(2) ? 1.f : part(0, once(20) ? 2000 : 1000);
                add(uint64_t(an::FacialControlRig::apply(rig, m, told, pose, kept, dt, weight, &error)));
                add(error);
                add(pose);
                for (float x : kept.smoothed) add(x);
            }
        } catch (const std::invalid_argument& e) {
            add(std::string(e.what()));
        }
    }
}

std::string number() {
    return word({"320", " 12px", "1.5", "-2", "0", "x", "+7.25", ".5", "3.", "2e2", "1e", "", "1e-3z", "0.3"});
}

std::string numbers() {
    std::string s = number();
    for (int64_t k = once(9) ? pick(1, 4) : 2; k > 0; --k) (s += ",") += number();
    return s;
}

void networks() {
    for (int i = 0; i < 20000; ++i) {
        cap::EstimatorOptions o;
        if (once(2)) o["preset"] = word({"rtmpose-coco17", "rtmpose-halpe26", "rtmw-wholebody133", "vitpose-coco17", "rtmpose-coco17", "other"});
        if (!once(30)) o["model"] = "a.onnx";
        if (once(4)) o["set"] = word({"blazepose33", "coco17", "halpe26", "wholebody133", "body25", "none"});
        if (once(4)) o["decoder"] = word({"simcc", "heatmap", "simcc", "heatmap", "other"});
        for (const char* name : {"input_width", "input_height", "min_score"}) if (once(4)) o[name] = number();
        for (const char* name : {"simcc_ratio", "padding"}) if (once(9)) o[name] = number();
        for (const char* name : {"track", "bgr"}) if (once(4)) o[name] = word({"0", "1", "yes"});
        for (const char* name : {"mean", "std"}) if (once(6)) o[name] = numbers();
        if (once(4)) o["backend"] = word({"cpu", "gpu", "auto", "other"});
        cap::NeuralPoseSettings s;
        std::string error;
        const bool ok = cap::neuralPoseSettingsFromOptions(o, s, &error);
        add(uint64_t(ok));
        add(error);
        if (!ok) continue;
        add(s.model + "/" + s.set.id);
        add(uint64_t(s.decoder) << 8 | uint64_t(s.backend) << 4 | uint64_t(s.track) << 1 | uint64_t(s.tensor.bgr));
        add(uint64_t(uint32_t(s.tensor.width)) << 32 | uint32_t(s.tensor.height));
        for (float x : {s.simccRatio, s.padding, s.minScore}) add(x);
        for (float x : s.tensor.mean) add(x);
        for (float x : s.tensor.stdev) add(x);
    }
}

void walks() {
    const render::Model m = figure();
    for (int i = 0; i < 600; ++i) {
        Json j = Json::object(), turned = Json::array(), moved = Json::array();
        for (int64_t k = pick(once(20) ? 0 : 1, 4); k > 0; --k) turned.push(once(90) ? odd() : Json::string(word({"Hips", "Spine", "Head", "Face"})));
        for (int64_t k = pick(0, 2); k > 0; --k) moved.push(Json::string(once(30) ? "Tail" : word({"Hips", "Spine"})));
        j.set("joints", once(60) ? odd() : turned);
        if (!once(9)) j.set("translationJoints", moved);
        if (once(2)) j.set("speedScale", once(20) ? odd() : Json::number(double(part(100, 9000)), 3));
        std::string text = j.dump(), error;
        if (once(60)) text.pop_back();
        neural::LocomotionSpec spec;
        const bool ok = neural::LocomotionSpec::fromJson(text, spec, error);
        add(uint64_t(ok));
        add(error);
        if (!ok) continue;
        add(spec.toJson());
        neural::NeuralDataset set;
        std::vector<neural::LocomotionClip> clips;
        for (const auto& c : m.clips) clips.push_back({&c, part(0, 5000)});
        error.clear();
        add(uint64_t(neural::locomotionDataset(m, clips, spec, uint32_t(pick(1, 9)), set, error)));
        add(error);
        for (uint8_t b : set.bytes()) add(uint64_t(b));
    }
}

int wrong;
void part_of(const char* what, void (*run)(), uint64_t want) {
    state = 5;
    sum = 0;
    run();
    if (sum == want) return;
    std::printf("%s: %016llx instead of %016llx\n", what, (unsigned long long)sum, (unsigned long long)want);
    ++wrong;
}

} // namespace

int main() {
    part_of("montages", montages, BY_ORDER(0x6046e93a39a6fcba, 0x99a1f1c7705ed6ca));
    part_of("faces", faces, 0x7f2209d12f7a2a8b);
    part_of("networks", networks, 0x873f08abb5523ae5);
    part_of("walks", walks, 0xfafeab7cd20ac63d);
    return wrong;
}
