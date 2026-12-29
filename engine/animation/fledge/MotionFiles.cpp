// Files of guided motion, their clips, and the talk with programs that make motion: engine/fledge/motion_file.fdg and motion_clip_file.fdg.
#include "engine/animation/director/ExternalMotionProvider.h"
#include "engine/animation/fledge/FileBytes.h"

namespace nemi::animation::director {
namespace {
using namespace fledge::detail;

Json parsed(const fl_str& s) { return Json::parse(text(s)); }

void put(Writing& w, const MotionSequence& s) {
    w.number(int32_t(s.version));
    for (const std::string* t : {&s.name, &s.skeleton, &s.profile, &s.provider}) w.word(*t);
    w.number(s.duration);
    w.number(s.fps);
    w.number(s.seed);
    w.count(s.root.enabled);
    if (const RootTrack& r = s.root; r.enabled) {
        w.floats(r.path.points.empty() ? nullptr : &r.path.points[0].x, r.path.points.size() * 3);
        w.floats(r.timing.empty() ? nullptr : &r.timing[0].time, r.timing.size() * 2);
        w.floats(&r.lookAt.x, 3);
        w.flag(r.path.interpolation == PathInterpolation::CatmullRom);
        w.flag(r.path.closed);
        w.number(int32_t(r.facing));
        w.number(r.yawOffset);
        w.number(r.fixedYaw);
    }
    w.count(s.effectors.size());
    for (const EffectorTrack& e : s.effectors) {
        for (const std::string* t : {&e.id, &e.bone, &e.role}) w.word(*t);
        w.flag(e.space == EffectorSpace::Root);
        w.number(e.fade);
        w.count(e.keys.size());
        for (const EffectorKey& k : e.keys) {
            for (float x : {k.time, k.weight, k.position.x, k.position.y, k.position.z}) w.number(x);
            w.floats(k.rotation ? &k.rotation->x : nullptr, k.rotation ? 4 : 0);
            w.flag(k.contact);
        }
    }
    w.count(s.keyPoses.size());
    for (const KeyPose& k : s.keyPoses) {
        w.word(k.id);
        w.word(k.sourceClip);
        for (float x : {k.time, k.hold, k.sourceTime}) w.number(x);
        w.count(k.bones.size());
        for (const KeyPoseBone& b : k.bones) {
            w.word(b.bone);
            w.floats(&b.rotation.x, 4);
            w.floats(b.translation ? &b.translation->x : nullptr, b.translation ? 3 : 0);
        }
    }
    w.count(s.prompts.size());
    for (const PromptSegment& p : s.prompts) { w.word(p.text); w.number(p.start); w.number(p.end); }
    w.count(s.clips.size());
    for (const ClipReference& c : s.clips) {
        w.word(c.clip);
        for (float x : {c.start, c.offset, c.speed, c.weight}) w.number(x);
        w.flag(c.loop);
    }
    w.count(s.notifies.size());
    for (const SequenceNotify& n : s.notifies) { w.word(n.name); w.number(n.time); }
}

std::vector<SequenceNotify> notifies(Reading& r) {
    std::vector<SequenceNotify> out(r.count());
    for (SequenceNotify& n : out) { n.name = r.word(); r.number(n.time); }
    return out;
}

void get(Reading& r, MotionSequence& s) {
    s.version = r.number<int32_t>();
    for (std::string* t : {&s.name, &s.skeleton, &s.profile, &s.provider}) *t = r.word();
    r.number(s.duration);
    r.number(s.fps);
    r.number(s.seed);
    for (size_t i = r.count(); i > 0; --i) {
        s.root.enabled = true;
        const auto points = r.floats(), timing = r.floats();
        s.root.path.points.resize(points.size() / 3);
        for (size_t k = 0; k < s.root.path.points.size(); ++k) s.root.path.points[k] = {points[3 * k], points[3 * k + 1], points[3 * k + 2]};
        for (size_t k = 0; k + 1 < timing.size(); k += 2) s.root.timing.push_back({timing[k], timing[k + 1]});
        r.floats(&s.root.lookAt.x, 3);
        s.root.path.interpolation = r.flag() ? PathInterpolation::CatmullRom : PathInterpolation::Linear;
        s.root.path.closed = r.flag();
        s.root.facing = FacingMode(r.number<int32_t>());
        r.number(s.root.yawOffset);
        r.number(s.root.fixedYaw);
        s.root.path.build();
    }
    s.effectors.resize(r.count());
    for (EffectorTrack& e : s.effectors) {
        for (std::string* t : {&e.id, &e.bone, &e.role}) *t = r.word();
        e.space = r.flag() ? EffectorSpace::Root : EffectorSpace::World;
        r.number(e.fade);
        e.keys.resize(r.count());
        for (EffectorKey& k : e.keys) {
            for (float* x : {&k.time, &k.weight, &k.position.x, &k.position.y, &k.position.z}) r.number(*x);
            if (const auto q = r.floats(); q.size() == 4) k.rotation = quat{q[0], q[1], q[2], q[3]};
            k.contact = r.flag();
        }
    }
    s.keyPoses.resize(r.count());
    for (KeyPose& k : s.keyPoses) {
        k.id = r.word();
        k.sourceClip = r.word();
        for (float* x : {&k.time, &k.hold, &k.sourceTime}) r.number(*x);
        k.bones.resize(r.count());
        for (KeyPoseBone& b : k.bones) {
            b.bone = r.word();
            r.floats(&b.rotation.x, 4);
            if (const auto p = r.floats(); p.size() == 3) b.translation = float3{p[0], p[1], p[2]};
        }
    }
    s.prompts.resize(r.count());
    for (PromptSegment& p : s.prompts) { p.text = r.word(); r.number(p.start); r.number(p.end); }
    s.clips.resize(r.count());
    for (ClipReference& c : s.clips) {
        c.clip = r.word();
        for (float* x : {&c.start, &c.offset, &c.speed, &c.weight}) r.number(*x);
        c.loop = r.flag();
    }
    s.notifies = notifies(r);
}

std::vector<SequenceDiagnostic> faults(Reading& r) {
    std::vector<SequenceDiagnostic> out(r.count());
    for (SequenceDiagnostic& d : out) { d.path = r.word(); d.message = r.word(); }
    return out;
}

template <class List> GivenTexts names(const List& list) {
    GivenTexts out;
    out.list.reserve(list.size());
    for (const auto& one : list) out.list.push_back(given(one.name));
    return out;
}

// What moves in a clip, in the order of motion_clip_file.fdg.
constexpr render::AnimChannel::Path kPaths[] = {render::AnimChannel::Translation, render::AnimChannel::Rotation, render::AnimChannel::Scale};

void get(Reading& r, render::AnimClip& clip) {
    clip.name = r.word();
    clip.channels.resize(r.count());
    for (render::AnimChannel& c : clip.channels) {
        c.node = r.number<int32_t>();
        c.path = kPaths[r.number<int32_t>()];
        c.comps = c.path == render::AnimChannel::Rotation ? 4 : 3;
        c.interp = r.flag() ? render::AnimChannel::Step : render::AnimChannel::Linear;
        c.times = r.floats();
        c.values = r.floats();
    }
}

} // namespace

MotionSequence parseSequence(const Json& j, std::vector<SequenceDiagnostic>* errors) {
    const ThreadMemory memory;
    const Paper paper(j);
    Reading r(need<fl_arr_u8>([&](auto* to) { return nemi_fdg_motion_file_read(PAPER(paper), to); }));
    MotionSequence s;
    get(r, s);
    if (j.has("providerParams")) s.providerParams = j["providerParams"];
    if (errors)
        for (auto& d : faults(r)) errors->push_back(std::move(d));
    return s;
}

std::vector<SequenceDiagnostic> validate(const MotionSequence& s) {
    const ThreadMemory memory;
    Writing w;
    put(w, s);
    Reading r(need<fl_arr_u8>([&](auto* to) { return nemi_fdg_motion_file_check(w.items(), to); }));
    return faults(r);
}

static std::string written(const MotionSequence& s) {
    const ThreadMemory memory;
    Writing w;
    put(w, s);
    const std::string wishes = s.providerParams.isObject() && !s.providerParams.members().empty() ? s.providerParams.dump(-1) : "";
    return text(need<fl_str>([&](auto* to) { return nemi_fdg_motion_file_write(w.items(), given(wishes), to); }));
}

Json toJson(const MotionSequence& s) { return Json::parse(written(s)); }

Json clipToAuthoringJson(const render::AnimClip& clip, const render::Model& m, const std::string& id) {
    const ThreadMemory memory;
    Writing w, moves;
    size_t many = 0;
    for (const render::AnimChannel& c : clip.channels) {
        if (c.path == render::AnimChannel::Weights) continue;
        ++many;
        moves.number(int32_t(c.node));
        moves.number(int32_t(std::find(std::begin(kPaths), std::end(kPaths), c.path) - std::begin(kPaths)));
        moves.flag(c.interp == render::AnimChannel::Step);
        moves.floats(c.times.data(), c.times.size());
        moves.floats(c.values.data(), c.values.size());
    }
    w.word(id);
    w.count(many);
    w.bytes.insert(w.bytes.end(), moves.bytes.begin(), moves.bytes.end());
    return parsed(need<fl_str>([&](auto* to) { return nemi_fdg_motion_clip_write(w.items(), names(m.nodes), to); }));
}

bool clipFromAuthoringJson(const Json& j, const render::Model& m, float duration, render::AnimClip& out, std::string& error) {
    const ThreadMemory memory;
    const Paper paper(j);
    out = {};
    out.name = j.getStr("id", "motion");
    out.duration = duration;
    fl_arr_u8 bytes{};
    if (!worked(bytes, error, [&](auto* to) { return nemi_fdg_motion_clip_read(PAPER(paper), names(m.nodes), duration, to); })) return false;
    Reading r(bytes);
    get(r, out);
    return true;
}

bool parseExternalProviderManifest(const Json& j, ExternalProviderManifest& out, std::string& error) {
    const ThreadMemory memory;
    const Paper paper(j);
    out = {};
    fl_arr_u8 bytes{};
    if (!worked(bytes, error, [&](auto* to) { return nemi_fdg_motion_maker(PAPER(paper), to); })) return false;
    Reading r(bytes);
    for (std::string* s : {&out.info.id, &out.info.name, &out.info.version}) *s = r.word();
    out.command.resize(r.count());
    for (std::string& s : out.command) s = r.word();
    auto& can = out.info.capabilities;
    r.count();
    for (bool* b : {&can.prompts, &can.rootPath, &can.keyPoses, &can.effectors, &can.referenceClips, &can.deterministic}) *b = r.flag();
    can.remote = true;
    r.number(out.timeoutSeconds);
    return true;
}

std::string externalMotionRequest(const MotionRequest& request, const std::string& providerId) {
    const render::Model& m = *request.skeleton;
    const std::string sequence = written(*request.sequence), wishes = request.sequence->providerParams.dump(-1);
    auto roleMap = request.roles;
    if (roleMap.empty() && request.suggestRoles) roleMap = request.suggestRoles(m);
    GivenTexts roles, held;
    for (const auto& [role, bone] : roleMap) { roles.list.push_back(given(role)); held.list.push_back(given(bone)); }
    std::vector<int> parents;
    std::vector<float> numbers;
    for (const auto& n : m.nodes) {
        parents.push_back(n.parent);
        numbers.insert(numbers.end(), {n.t.x, n.t.y, n.t.z, n.r.x, n.r.y, n.r.z, n.r.w, n.s.x, n.s.y, n.s.z});
    }
    const ThreadMemory memory;
    return text(nemi_fdg_motion_request(given(kExternalMotionProtocol), given(providerId), given(sequence), given(wishes), names(m.nodes), items(std::span(parents)),
                                        items(std::span(numbers)), names(m.clips), roles, held));
}

bool externalMotionReply(const Json& j, const MotionRequest& request, MotionResult& out) {
    const ThreadMemory memory;
    const Paper paper(j);
    const MotionSequence& s = *request.sequence;
    fl_arr_u8 bytes{};
    if (!worked(bytes, out.error, [&](auto* to) { return nemi_fdg_motion_reply(PAPER(paper), names(request.skeleton->nodes), s.duration, to); })) return false;
    Reading r(bytes);
    get(r, out.clip);
    out.clip.duration = s.duration;
    out.clip.name = s.name.empty() ? "motion" : s.name;
    out.clip.sourceFps = s.fps;
    out.notifies = notifies(r);
    if (out.notifies.empty()) out.notifies = s.notifies;
    return true;
}

} // namespace nemi::animation::director
