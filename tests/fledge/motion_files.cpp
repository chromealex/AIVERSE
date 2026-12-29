// Files of guided motion and of motion from video over motion_file.fdg, motion_clip_file.fdg and capture_file.fdg. The digests come from
// the C++ that they took the place of.
#include "engine/animation/capture/FaceJson.h"
#include "engine/animation/capture/LandmarkJson.h"
#include "engine/animation/director/ExternalMotionProvider.h"
#include "engine/core/Hash.h"
#include <cstdio>
#include <functional>
#include <string>

using namespace nemi;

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
void add(const std::string& s) {
    for (char c : s) add(uint64_t(uint8_t(c)));
    add(uint64_t(s.size()) << 32);
}
void add(const Json& j) { add(j.dump(-1)); }

Json num(double v, int places = 3) { return Json::number(v, places); }
Json word(const char* s) { return Json::string(s); }
template <class F> Json list(size_t n, F&& f) {
    Json a = Json::array();
    for (size_t i = 0; i < n; ++i) a.push(f(i));
    return a;
}
Json strange() {
    switch (pick(0, 8)) {
    case 0: return Json();
    case 1: return Json::fromBool(once(2));
    case 2: return Json::string("odd");
    case 3: return Json::array();
    case 4: return Json::object();
    case 5: return num(-2);
    case 6: return num(1e9);
    case 7: return list(3, [](size_t i) { return num(double(i)); });
    default: return num(part(-3000, 3000));
    }
}
// The same with some values replaced or left out.
Json broken(const Json& j, int64_t seldom) {
    if (once(seldom)) return strange();
    if (j.isArray()) {
        Json a = Json::array();
        for (const Json& v : j.items()) if (!once(seldom)) a.push(broken(v, seldom));
        return a;
    }
    if (j.isObject()) {
        Json o = Json::object();
        for (const auto& [name, v] : j.members()) if (!once(seldom)) o.set(name, broken(v, seldom));
        return o;
    }
    return j;
}

// Calls it and notes that it threw, if it did.
void guarded(const std::function<void()>& f) {
    try { f(); }
    catch (const std::exception&) { add(uint64_t(77)); }
}

namespace dir = animation::director;
using render::float3;
using render::quat;

float3 spot() { return {part(-9000, 9000), part(-9000, 9000), part(-9000, 9000)}; }
quat turn() {
    if (once(12)) return {1, 1, 0, 0};
    const float c = once(2) ? .6f : .8f, s = c == .6f ? .8f : .6f;
    return once(2) ? quat{0, s, 0, c} : quat{s, 0, 0, -c};
}
std::string name() {
    static const char* const names[] = {"hip", "arm", "root/hand", "Head \"x\"", "", "нога", "walk", "tab\t"};
    return names[pick(0, 7)];
}
float when(float seconds) { return once(20) ? seconds + 1 : once(40) ? NAN : seconds * part(0, 1000); }

dir::MotionSequence sequence() {
    dir::MotionSequence s;
    if (once(20)) s.version = 2;
    s.name = name();
    s.duration = once(20) ? part(-100, 0) : part(10, 9000);
    s.fps = once(20) ? 300.f : part(1000, 60000);
    s.skeleton = name();
    s.profile = name();
    if (once(2)) s.seed = uint64_t(pick(0, 1ll << 50));
    if (once(3)) s.provider = name();
    if (once(2)) s.providerParams.set("referenceSpeed", num(part(0, 5000), 6));
    if (!once(3)) {
        auto& r = s.root;
        r.enabled = true;
        const float3 still = spot();
        const bool same = once(15);
        for (int64_t i = pick(0, 6); i >= 0; --i) r.path.points.push_back(same ? still : spot());
        if (once(2)) r.path.interpolation = dir::PathInterpolation::Linear;
        r.path.closed = once(4);
        r.path.build();
        float t = 0, d = 0;
        for (int64_t i = pick(0, 3); i > 0; --i) {
            r.timing.push_back({t, d});
            t += s.duration * part(once(9) ? -200 : 50, 400);
            d += part(once(9) ? -900 : 0, 4000);
        }
        r.facing = dir::FacingMode(pick(0, 2));
        if (once(2)) r.yawOffset = part(-3000, 3000);
        r.lookAt = spot();
        r.fixedYaw = part(-3000, 3000);
    }
    for (int64_t i = pick(0, 3); i > 0; --i) {
        dir::EffectorTrack e;
        e.id = once(8) ? name() : "t" + std::to_string(i);
        e.bone = name();
        e.role = once(2) ? "LeftHand" : "";
        if (once(2)) e.space = dir::EffectorSpace::Root;
        e.fade = part(once(9) ? -500 : 0, 700);
        float t = 0;
        for (int64_t k = pick(0, 4); k > 0; --k) {
            dir::EffectorKey key;
            key.time = t;
            t += s.duration * part(once(9) ? 0 : 10, 350);
            key.position = spot();
            if (once(2)) key.rotation = turn();
            if (once(2)) key.weight = part(0, 1100);
            key.contact = once(3);
            e.keys.push_back(key);
        }
        s.effectors.push_back(e);
    }
    float at = 0;
    for (int64_t i = pick(0, 3); i > 0; --i) {
        dir::KeyPose k;
        k.id = once(8) ? name() : "p" + std::to_string(i);
        k.time = at;
        k.hold = once(2) ? part(once(9) ? -90 : 0, 300) : 0.f;
        at += s.duration * part(10, 400);
        if (once(2)) { k.sourceClip = name(); k.sourceTime = part(0, 2000); }
        for (int64_t b = pick(0, 3); b > 0; --b) {
            dir::KeyPoseBone bone{name(), turn(), {}};
            if (once(3)) bone.translation = spot();
            k.bones.push_back(bone);
        }
        s.keyPoses.push_back(k);
    }
    for (int64_t i = pick(0, 2); i > 0; --i) { const float a = when(s.duration); s.prompts.push_back({a, once(5) ? a : when(s.duration), name()}); }
    for (int64_t i = pick(0, 2); i > 0; --i)
        s.clips.push_back({name(), when(s.duration), part(0, 900), part(once(9) ? -900 : 1, 2000), part(0, 1050), once(2)});
    for (int64_t i = pick(0, 2); i > 0; --i) s.notifies.push_back({when(s.duration), name()});
    return s;
}

// Numbers that no file can have; the older code wrote words for them that nobody could read.
bool plain(const dir::MotionSequence& s) {
    for (const auto& p : s.prompts) if (!std::isfinite(p.start) || !std::isfinite(p.end)) return false;
    for (const auto& c : s.clips) if (!std::isfinite(c.start)) return false;
    for (const auto& n : s.notifies) if (!std::isfinite(n.time)) return false;
    return true;
}

void tell(const std::vector<dir::SequenceDiagnostic>& list) {
    add(uint64_t(list.size()));
    for (const auto& d : list) { add(d.path); add(d.message); }
}

void sequences() {
    for (int i = 0; i < 1500; ++i) {
        const auto s = sequence();
        tell(validate(s));
        if (!plain(s)) continue;
        const Json j = toJson(s);
        add(j);
        guarded([&] {
            std::vector<dir::SequenceDiagnostic> wrong;
            const auto back = dir::parseSequence(broken(j, 40), &wrong);
            tell(wrong);
            add(toJson(back));
            add(uint64_t(back.root.path.built()));
            tell(validate(back));
        });
    }
}

render::Model figure() {
    render::Model m;
    for (const char* n : {"hip", "arm", "нога"}) {
        render::Node node;
        node.name = n;
        node.parent = int(m.nodes.size()) - 1;
        node.t = {.25f, 1.5f, -2};
        m.nodes.push_back(node);
        m.order.push_back(int(m.nodes.size()) - 1);
    }
    render::AnimClip c;
    c.name = "walk";
    m.clips.push_back(c);
    return m;
}

void clips() {
    const auto m = figure();
    const auto told = [](const render::AnimClip& c) {
        add(c.name);
        for (const auto& ch : c.channels) {
            add(uint64_t(ch.node) << 8 | uint64_t(ch.path) << 4 | uint64_t(ch.interp));
            add(uint64_t(ch.comps));
            for (float t : ch.times) add(uint64_t(int64_t(double(t) * 1e6)));
            for (float v : ch.values) add(uint64_t(int64_t(double(v) * 1e6)));
        }
    };
    for (int i = 0; i < 1500; ++i) {
        render::AnimClip c;
        for (int64_t k = pick(0, 4); k > 0; --k) {
            render::AnimChannel ch;
            ch.node = once(20) ? -1 : once(20) ? 3 : int(pick(0, 2));
            ch.path = render::AnimChannel::Path(pick(0, 2));
            ch.interp = once(2) ? render::AnimChannel::Step : render::AnimChannel::Linear;
            ch.comps = ch.path == render::AnimChannel::Rotation ? 4 : 3;
            float t = 0;
            for (int64_t n = pick(1, 6); n > 0; --n) {
                ch.times.push_back(t);
                t += part(once(30) ? 0 : 1, 300);
                for (int v = 0; v < ch.comps; ++v) ch.values.push_back(part(-9000, 9000));
            }
            c.channels.push_back(ch);
        }
        const Json j = dir::clipToAuthoringJson(c, m, name());
        add(j);
        std::string error;
        render::AnimClip back;
        const Json changed = broken(j, 60);
        if (dir::clipFromAuthoringJson(changed, m, 1.2f, back, error)) told(back);
        else add(error);

        const dir::MotionSequence s = sequence();
        if (!plain(s) || !std::isfinite(s.duration)) continue;
        dir::MotionRequest request;
        request.sequence = &s;
        request.skeleton = &m;
        if (once(2)) request.roles = {{"Hips", "hip"}, {"LeftHand", "arm"}};
        Json reply = Json::object();
        reply.set("ok", Json::fromBool(!once(6)));
        if (once(2)) reply.set("error", word("no"));
        reply.set("clip", changed);
        if (once(2)) reply.set("notifies", broken(list(2, [](size_t k) { Json n = Json::object(); n.set("t", num(double(k))); n.set("name", word("x")); return n; }), 20));
        dir::ExternalProviderManifest manifest;
        manifest.info.id = "my.maker";
        const auto r = dir::external_motion::generate(manifest, [&](const auto&, const std::string& asked, std::string& out, std::string&, auto*) {
            add(asked);
            out = reply.dump(-1);
            return true;
        }, request, nullptr);
        add(r.error);
        if (r.ok) {
            told(r.clip);
            for (const auto& n : r.notifies) { add(n.name); add(uint64_t(int64_t(double(n.time) * 1e6))); }
        }
    }
    for (int i = 0; i < 1500; ++i) {
        static const char* const ids[] = {"acme.motion", "director.x", "Neural", "neural.a", "a_b-1", ""};
        Json j = Json::object();
        j.set("id", word(ids[once(2) ? 0 : pick(0, 5)]));
        if (once(2)) j.set("name", word("Acme"));
        if (once(2)) j.set("version", word("3"));
        j.set("command", list(size_t(pick(once(9) ? 0 : 1, 3)), [](size_t k) { return word(once(20) ? "" : k ? "run.py" : "python3"); }));
        Json can = Json::object();
        for (const char* n : {"prompts", "rootPath", "keyPoses", "effectors", "referenceClips", "deterministic"}) if (once(2)) can.set(n, Json::fromBool(once(2)));
        j.set("capabilities", can);
        if (once(2)) j.set("timeoutSeconds", num(part(-9000, 9000000)));
        dir::ExternalProviderManifest m;
        std::string error;
        if (!parseExternalProviderManifest(broken(j, 60), m, error)) { add(error); continue; }
        add(m.info.id + m.info.name + "/" + m.info.version);
        for (const auto& c : m.command) add(c);
        const auto& c = m.info.capabilities;
        add(uint64_t(c.prompts | c.rootPath << 1 | c.keyPoses << 2 | c.effectors << 3 | c.referenceClips << 4 | c.deterministic << 5 | c.remote << 6));
        add(uint64_t(int64_t(double(m.timeoutSeconds) * 1000)));
    }
}

namespace cap = animation::capture;

Json landmarks() {
    const size_t frames = size_t(pick(once(20) ? 0 : 1, 3));
    const auto time = [](Json& f, size_t i) {
        static const char* const names[] = {"t", "time", "timestamp", "timestamp_ms"};
        if (!once(3)) f.set(names[pick(0, 3)], num(double(i) / 4));
    };
    const int kind = int(pick(0, 3));
    if (kind == 0) { // of a set
        static const char* const sets[] = {"blazepose33", "coco17", "halpe26", "wholebody133", "body25"};
        const size_t set = size_t(pick(0, 4));
        const size_t many = std::array<size_t, 5>{33, 17, 26, 133, 25}[set];
        Json j = Json::object();
        j.set("format", word("landmarks"));
        j.set("set", word(once(30) ? "no" : sets[set]));
        j.set("space", word(once(2) ? "image" : "world"));
        if (once(2)) j.set("fps", num(25));
        if (once(2)) j.set("image", list(2, [](size_t i) { return num(i ? 480 : 640); }));
        if (once(3)) j.set("unit", word("mm"));
        j.set("frames", list(frames, [&](size_t i) {
            Json f = Json::object();
            time(f, i);
            f.set("points", list(once(9) ? many / 2 : many, [&](size_t k) {
                if (k >= 91 && once(30)) return once(2) ? Json() : Json::array();
                return list(size_t(pick(2, 4)), [](size_t c) { return num(c == 3 ? part(0, 1000) : part(-2000, 2000)); });
            }));
            return f;
        }));
        return j;
    }
    if (kind == 1) return list(frames, [&](size_t i) { // OpenPose
        Json f = Json::object(), man = Json::object();
        time(f, i);
        man.set("pose_keypoints_2d", list(size_t(pick(60, 76)), [](size_t) { return num(part(0, 900000)); }));
        f.set("people", list(once(9) ? 0 : 1, [&](size_t) { return man; }));
        return f;
    });
    if (kind == 2) { // MediaPipe
        static const char* const names[] = {"worldLandmarks", "world_landmarks", "pose_world_landmarks", "landmarks", "pose_landmarks"};
        const char* at = names[pick(0, 4)];
        const bool bare = once(4);
        return list(frames, [&](size_t i) {
            const Json points = list(size_t(pick(28, 33)), [](size_t) {
                Json p = Json::object();
                for (const char* c : {"x", "y", "z"}) p.set(c, num(part(-1000, 1000)));
                const char* sure = once(2) ? "visibility" : "presence";
                if (!once(3)) p.set(sure, num(part(0, 1000)));
                return p;
            });
            if (bare) return points;
            Json f = Json::object();
            time(f, i);
            f.set(at, points);
            return f;
        });
    }
    cap::CaptureTrack t;
    t.space = once(2) ? cap::CaptureSpace::Image : cap::CaptureSpace::World;
    t.fps = part(10000, 60000);
    if (once(2)) { t.imageWidth = 640; t.imageHeight = 480; }
    t.source = name();
    for (size_t i = 0; i < frames; ++i) {
        cap::CaptureFrame f;
        f.time = float(i) / 8;
        for (auto& p : f.position) p = spot();
        for (auto& c : f.confidence) c = part(0, 1000);
        t.frames.push_back(f);
    }
    if (once(2)) {
        t.hands.resize(frames);
        t.handSpace = once(2) ? cap::CaptureSpace::Image : cap::CaptureSpace::World;
        for (auto& f : t.hands) for (auto& h : f) {
            for (auto& p : h.point) p = spot();
            for (auto& c : h.confidence) c = part(0, 1000);
        }
        if (frames) add(handFrameJson(t.hands[0]));
    }
    const Json j = toJson(t);
    add(j);
    return j;
}

void captures() {
    for (const auto& s : cap::landmarkSets()) {
        add(s.id + s.name);
        add(uint64_t(s.pointCount));
        for (const auto& m : s.map) { add(uint64_t(m.count)); for (auto i : m.index) add(uint64_t(int64_t(i))); }
    }
    for (int i = 0; i < 1500; ++i) {
        cap::LandmarkImportOptions o;
        if (once(3)) o.fps = part(0, 60000);
        if (once(4)) o.space = once(2) ? cap::CaptureSpace::Image : cap::CaptureSpace::World;
        o.basis.flipY = !once(4);
        o.basis.flipZ = !once(4);
        if (once(4)) o.basis.scale = 2;
        if (once(2)) { o.imageWidth = 1920; o.imageHeight = 1080; }
        const Json j = landmarks();
        guarded([&] {
            const auto r = cap::parseLandmarkJson(once(2) ? j : broken(j, 400), o);
            add(r.error);
            if (!r.ok) return;
            add(r.detected);
            add(uint64_t(r.track.handSpace));
            add(toJson(r.track));
        });
    }
    add(cap::parseLandmarkJson(std::string("{")).error.substr(0, 12));
    for (int i = 0; i < 1500; ++i) {
        cap::FaceTrack t;
        t.fps = part(10000, 60000);
        for (int64_t n = pick(0, 3); n > 0; --n) {
            cap::FaceCaptureFrame f;
            f.time = part(0, 9000);
            f.confidence = part(0, 1000);
            for (float& v : f.value) v = part(0, 1000);
            t.frames.push_back(f);
        }
        Json j = toJson(t);
        add(j);
        if (once(2)) j = list(size_t(pick(0, 3)), [](size_t) {
            static const char* const names[] = {"faceBlendshapes", "face_blendshapes", "blendshapes", "blendShapes"};
            static const char* const keys[] = {"categoryName", "category_name", "name"};
            const auto channel = [] { return once(9) ? "none" : cap::kFaceChannelNames[size_t(pick(0, 51))]; };
            Json f = Json::object(), scores = Json::object();
            if (once(2)) for (int k = 0; k < 9; ++k) { const char* c = channel(); scores.set(c, num(part(-100, 1100))); }
            else {
                scores = list(9, [&](size_t) { Json c = Json::object(); const char* key = keys[pick(0, 2)]; c.set(key, word(channel())); c.set("score", num(part(-100, 1100))); return c; });
                if (once(2)) scores = list(1, [&](size_t) { return scores; });
            }
            f.set(names[pick(0, 3)], scores);
            return f;
        });
        guarded([&] {
            const Json changed = broken(j, 200);
            const auto r = cap::parseFaceJson(changed, part(0, 60000));
            add(r.error);
            if (!r.ok) return;
            add(r.detected + r.track.source);
            add(toJson(r.track));
        });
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
    part_of("sequences", sequences, 0x788d41d3db75c341);
    part_of("clips", clips, 0xbfae62a74902d134);
    part_of("captures", captures, 0xfb5d78d0991a4de8);
    return wrong;
}
