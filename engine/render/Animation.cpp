#include "Animation.h"
#include "SunShadowBakedSource.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>

// The poses are made in Fledge: engine/fledge/pose.fdg, pose_play.fdg and pose_rules.fdg.
namespace nemi::render {
using namespace fledge::detail;

struct PackedChannels {
    std::vector<ClipTrack> tracks;
    std::vector<float> numbers;
};

namespace {
static_assert(sizeof(NodePose) == sizeof(Row) && offsetof(NodePose, r) == offsetof(Row, turn) && offsetof(NodePose, s) == offsetof(Row, size) &&
              offsetof(NodePose, w) == offsetof(Row, bends));
static_assert(sizeof(mat4) == sizeof(::mat4) && alignof(mat4) >= alignof(::mat4));
static_assert(int(AnimChannel::Translation) == Path_Place && int(AnimChannel::Rotation) == Path_Turn && int(AnimChannel::Scale) == Path_Size &&
              int(AnimChannel::Weights) == Path_Bend);
static_assert(int(AnimChannel::Step) == Join_Steps && int(AnimChannel::Linear) == Join_Lines && int(AnimChannel::CubicSpline) == Join_Curves);

fl_arr_f32 numbers(std::span<const NodePose> pose) {
    return {const_cast<float*>(reinterpret_cast<const float*>(pose.data())), int64_t(pose.size() * (sizeof(NodePose) / sizeof(float)))};
}

::mat4 given(const mat4& m) {
    ::mat4 out;
    std::memcpy(&out, &m, sizeof out);
    return out;
}

// The values of a clip once more, in threes and in fours.
fl_arr_vec3 threes(std::span<const float> list) {
    return {reinterpret_cast<vec3*>(const_cast<float*>(list.data())), int64_t(list.size() / 3)};
}

fl_arr_vec4 fours(std::span<const float> list) {
    return {reinterpret_cast<vec4*>(const_cast<float*>(list.data())), int64_t(list.size() / 4)};
}

fl_arr_int whole(std::span<const int> list) {
    return {const_cast<int*>(list.data()), int64_t(list.size())};
}

fl_arr_u8 bytes(const std::vector<uint8_t>* mask) {
    return mask ? fl_arr_u8{const_cast<uint8_t*>(mask->data()), int64_t(mask->size())} : fl_arr_u8{nullptr, 0};
}

int width(const AnimChannel& c) {
    return c.path == AnimChannel::Rotation ? 4 : c.path == AnimChannel::Weights ? int(c.comps) : 3;
}

// What the first value is counted in: turns are fours, places and sizes threes (pose.ClipTrack).
int unit(const AnimChannel& c) {
    return c.path == AnimChannel::Weights ? 1 : width(c);
}

ClipTrack track(const AnimChannel& c, size_t times, size_t values) {
    ClipTrack t{};
    t.node = c.node;
    t.path = decltype(t.path)(c.path);
    t.join = decltype(t.join)(c.interp);
    t.width = width(c);
    // Keys without values would be read past the end of the list.
    const size_t each = size_t(t.width) * (c.interp == AnimChannel::CubicSpline ? 3 : 1);
    t.keys = each ? int(std::min(c.times.size(), c.values.size() / each)) : 0;
    t.times = int(times);
    t.values = int(values) / unit(c);
    return t;
}

PackedChannels packed(const AnimClip& clip) {
    PackedChannels out;
    size_t count = 0;
    for (const AnimChannel& c : clip.channels) count += c.times.size() + c.values.size() + 3;
    out.numbers.reserve(count);
    out.tracks.reserve(clip.channels.size());
    size_t times = 0;
    const AnimChannel* before = nullptr;
    for (const AnimChannel& c : clip.channels) {
        const size_t each = size_t(unit(c));
        // Times as those of the channel before are not stored again: the moment is then looked for once.
        if (!before || before->times != c.times) {
            times = out.numbers.size();
            out.numbers.insert(out.numbers.end(), c.times.begin(), c.times.end());
        }
        before = &c;
        out.numbers.resize((out.numbers.size() + each - 1) / each * each);
        out.tracks.push_back(track(c, times, out.numbers.size()));
        out.numbers.insert(out.numbers.end(), c.values.begin(), c.values.end());
    }
    return out;
}

// The parents are kept from call to call of a thread: a model has them only one by one in its nodes.
const std::vector<int>& parentsOf(const Model& m) {
    thread_local std::vector<int> parents;
    parents.resize(m.nodes.size());
    for (size_t i = 0; i < m.nodes.size(); ++i) parents[i] = m.nodes[i].parent;
    return parents;
}

void put(const AnimClip& clip, float t, Pose& pose, float w, const std::vector<uint8_t>* mask, bool added) {
    if (!(w > 0) || (mask && mask->empty())) return;
    const auto play = [&](std::span<const ClipTrack> tracks, std::span<const float> times, std::span<const float> values) {
        nemi_fdg_pose_sample(items(std::span(pose)), numbers(pose), items(tracks), view(times), view(values), threes(values), fours(values), t, w,
                             bytes(mask), added);
    };
    if (const PackedChannels* p = clip.packed.get()) return play(p->tracks, p->numbers, p->numbers);
    for (const AnimChannel& c : clip.channels) {
        const ClipTrack one = track(c, 0, 0);
        play({&one, 1}, c.times, c.values);
    }
}
} // namespace

void packClip(AnimClip& clip) {
    clip.packed.set(std::make_shared<const PackedChannels>(packed(clip)));
}

void packClips(Model& m) {
    for (AnimClip& clip : m.clips) packClip(clip);
}

void bindPose(const Model& m, Pose& pose) {
    pose.resize(m.nodes.size());
    for (size_t i = 0; i < m.nodes.size(); ++i) {
        pose[i].t = m.nodes[i].t; pose[i].r = m.nodes[i].r; pose[i].s = m.nodes[i].s;
        for (int k = 0; k < kMaxMorphTargets; ++k) pose[i].w[k] = m.nodes[i].weights[k];
    }
}

void sampleClip(const AnimClip& clip, float t, Pose& pose, float w, const std::vector<uint8_t>* mask) {
    put(clip, t, pose, w, mask, false);
}

void sampleClipAdditive(const AnimClip& clip, float t, Pose& pose, float w) {
    put(clip, t, pose, w, nullptr, true);
}

void worldMatrices(const Model& m, const Pose& pose, std::vector<mat4>& world) {
    world.resize(m.nodes.size());
    nemi_fdg_pose_place(items(std::span(pose)), whole(parentsOf(m)), whole(m.order), items(std::span(world)));
}

void paletteMatrices(const Model& m, const Skin& skin, const Primitive& prim, const std::vector<mat4>& world, std::vector<mat4>& out) {
    out.resize(prim.jointPalette.size());
    for (size_t i = 0; i < prim.jointPalette.size(); ++i) {
        const size_t j = prim.jointPalette[i];
        out[i] = modelSkinJointMatrix(skin,j,world);
    }
    (void)m;
}

std::vector<uint8_t> subtreeMask(const Model& m, int root) {
    std::vector<uint8_t> mask(m.nodes.size(), 0);
    if (root < 0 || root >= int(m.nodes.size())) { std::fill(mask.begin(), mask.end(), 1); return mask; }
    std::vector<int> stack{root};
    while (!stack.empty()) {
        int n = stack.back(); stack.pop_back();
        if (mask[size_t(n)]) continue;
        mask[size_t(n)] = 1;
        for (int c : m.nodes[size_t(n)].children) stack.push_back(c);
    }
    return mask;
}

quat rotationOf(const mat4& m) {
    const vec4 q = nemi_fdg_pose_turn_of(given(m));
    return {q.x, q.y, q.z, q.w};
}

void solveTwoBoneIK(const Model& m, Pose& pose, std::vector<mat4>& world, int a, int b, int c, float3 target, float3 pole, float weight) {
    if (m.nodes.size() != pose.size() || world.size() != pose.size()) return;
    nemi_fdg_pose_reach(items(std::span(pose)), items(std::span(world)), whole(parentsOf(m)), whole(m.order), a, b, c, {target.x, target.y, target.z},
                        {pole.x, pole.y, pole.z}, weight);
}

bool prepareAnimationBake(Model& m, float fps, int maxRows) {
    if (!m.baked.pending.empty()) return true;
    int skin = -1;
    for (const auto& nd : m.nodes) if (nd.skin >= 0 && nd.mesh >= 0) { skin = nd.skin; break; }
    if (skin < 0 || m.baked.tex.valid()) return m.baked.tex.valid();
    const Skin& sk = m.skins[size_t(skin)];
    const int joints = int(sk.joints.size()), width = joints * 3;
    if (joints == 0 || width > 2048) return false;
    float total = 0;
    for (const auto& c : m.clips) total += c.duration;
    const int fixedRows = 1 + 2 * int(m.clips.size());
    if (total > 0 && fixedRows + int(std::ceil(total * fps)) > maxRows) fps = std::max(4.0f, float(maxRows - fixedRows) / total);
    Model::Baked b;
    b.skin = skin; b.joints = joints; b.fps = fps;
    int rows = 1;
    for (const auto& c : m.clips) {
        Model::Baked::Clip bc;
        bc.firstRow = rows;
        bc.frames = std::max(1, int(std::ceil(c.duration * fps)) + 1);
        rows += bc.frames;
        b.clips.push_back(bc);
    }
    if (rows > maxRows) return false;
    b.rows = rows;
    std::vector<float> data(size_t(rows) * size_t(width) * 4, 0.0f);
    Pose bind;
    bindPose(m, bind);
    const std::vector<int> parents = parentsOf(m);
    std::vector<mat4> back(sk.inverseBind.begin(), sk.inverseBind.end());
    back.resize(size_t(joints));
    const auto write = [&](const PackedChannels& clip, float length, size_t first, int frames) {
        const auto out = std::span(data).subspan(first * size_t(width) * 4, size_t(std::max(1, frames)) * size_t(width) * 4);
        nemi_fdg_pose_bake(items(std::span(bind)), whole(parents), whole(m.order), whole(sk.joints), items(std::span(back)),
                           items(std::span(m.bindWorld)), items(std::span(clip.tracks)), view(clip.numbers), threes(clip.numbers),
                           fours(clip.numbers), fps, length, frames, fours(out));
    };
    write({}, 0, 0, 0);
    for (size_t i = 0; i < m.clips.size(); ++i)
        write(packed(m.clips[i]), m.clips[i].duration, size_t(b.clips[i].firstRow), b.clips[i].frames);
    b.pending = std::move(data);
    m.baked = std::move(b);
    return true;
}

bool bakeAnimations(gfx::Device& dev, Model& m, float fps, int maxRows) {
    if (m.baked.tex.valid()) return true;
    if (!prepareAnimationBake(m, fps, maxRows)) return false;
    gfx::TextureDesc td;
    td.width = m.baked.joints * 3; td.height = m.baked.rows;
    td.format = gfx::PixelFormat::RGBA32F;
    td.filter = gfx::Filter::Nearest;
    td.data = m.baked.pending.data();
    td.label = "baked animation";
    m.baked.tex = dev.createTexture(td);
    if (!m.baked.tex.valid()) return false;
    // Capture only the successfully uploaded exact atlas before CPU release.
    m.sunVsmBakedCatalog=captureSunVsmBakedCatalog(m);
    std::vector<float>().swap(m.baked.pending);
    return true;
}

int bakedRow(const Model& m, int clip, float time, bool loop) {
    if (clip < 0 || clip >= int(m.baked.clips.size())) return 0;
    const auto& c = m.baked.clips[size_t(clip)];
    int f = int(time * m.baked.fps + 0.5f);
    f = loop && c.frames > 1 ? f % (c.frames - 1) : std::min(f, c.frames - 1); // last frame == first frame for loops
    return c.firstRow + std::max(0, f);
}

// ---------------------------------------------------------------- Animator

namespace {
PlayTrack given(const AnimatorPlayback::Track& t) {
    PlayTrack out{};
    out.clip = t.clip; out.clip2 = t.clip2;
    out.time = t.time; out.speed = t.speed; out.part = t.w2;
    out.loop = t.loop;
    return out;
}

AnimatorPlayback::Track taken(const PlayTrack& t) { return {t.clip, t.time, t.speed, t.loop, t.clip2, t.part}; }

PlayLayer given(const AnimatorPlayback::Layer& l) {
    PlayLayer out{};
    out.now = given(l.cur); out.before = given(l.prev);
    out.fade = l.fade; out.fade_time = l.fadeDur;
    out.weight = l.weight; out.target = l.target; out.rate = l.weightRate;
    return out;
}

void take(AnimatorPlayback::Layer& l, const PlayLayer& from) {
    l.cur = taken(from.now); l.prev = taken(from.before);
    l.fade = from.fade; l.fadeDur = from.fade_time;
    l.weight = from.weight; l.target = from.target; l.weightRate = from.rate;
}

std::array<PlayLayer, AnimatorPlayback::kLayers> layersOf(const AnimatorPlayback& p) {
    std::array<PlayLayer, AnimatorPlayback::kLayers> out;
    for (size_t i = 0; i < out.size(); ++i) out[i] = given(p.layers_[i]);
    return out;
}

static_assert(sizeof(AnimatorPlayback::Additive) == sizeof(PlayExtra) && offsetof(AnimatorPlayback::Additive, rate) == offsetof(PlayExtra, rate));

int count(const AnimatorPlayback& p) { return int(p.model_->clips.size()); }

fl_fn_int__f32 lengths(const AnimatorPlayback& p) {
    return {[](void* model, int32_t clip) {
                const auto& clips = static_cast<const Model*>(model)->clips;
                return size_t(clip) < clips.size() ? clips[size_t(clip)].duration : 0.0f;
            }, const_cast<Model*>(p.model_)};
}
} // namespace

void Animator::setModel(AnimatorPlayback& playback, const Model* m) {
    if (m == playback.model_) return;
    playback.model_ = m;
    for (auto& l : playback.layers_) l = Layer{};
}

void Animator::play(AnimatorPlayback& playback, int layer, int clip, const Play& p) {
    if (!valid(layer) || !playback.model_) return;
    PlayWish wish{};
    wish.clip = clip; wish.speed = p.speed; wish.fade = p.fade; wish.start = p.startTime;
    wish.loop = p.loop; wish.again = p.restart;
    Layer& l = playback.layers_[layer];
    take(l, nemi_fdg_play_start(given(l), layer == 0, wish, count(playback), lengths(playback)));
}

void Animator::stop(AnimatorPlayback& playback, int layer, float fade) {
    if (!valid(layer)) return;
    Layer& l = playback.layers_[layer];
    take(l, nemi_fdg_play_stop(given(l), layer == 0, fade));
}

void Animator::setMask(AnimatorPlayback& playback, int layer, int rootNode) {
    if (!valid(layer) || !playback.model_) return;
    playback.layers_[layer].mask = rootNode < 0 ? std::vector<uint8_t>{} : subtreeMask(*playback.model_, rootNode);
}

bool Animator::seek(AnimatorPlayback& playback, int layer, float seconds) {
    if (!valid(layer) || !playback.model_) return false;
    Layer& l = playback.layers_[layer];
    PlayLayer to;
    if (nemi_fdg_play_seek(given(l), seconds, count(playback), lengths(playback), &to) != 0) return false;
    take(l, to);
    return true;
}

void Animator::setBlend(AnimatorPlayback& playback, int layer, int clip2, float weight) {
    if (!valid(layer) || !playback.model_) return;
    Layer& l = playback.layers_[layer];
    take(l, nemi_fdg_play_mix(given(l), clip2, weight, count(playback)));
}

void Animator::setAdditive(AnimatorPlayback& playback, int slot, int clip, float weight, float fade) {
    if (slot < 0 || !playback.model_) return;
    if (int(playback.additive_.size()) <= slot) playback.additive_.resize(size_t(slot) + 1);
    Additive& a = playback.additive_[size_t(slot)];
    if (a.clip != clip) { a.clip = clip >= 0 && clip < int(playback.model_->clips.size()) ? clip : -1; a.time = 0; }
    a.target = weight;
    a.rate = fade > 0 ? 1.0f / fade : 1000.0f;
}

Animator::BaseSample Animator::baseSample(const AnimatorPlayback& playback) {
    BaseSample s;
    const Layer& L = playback.layers_[0];
    auto t2 = [&](const Track& t) { // time in clip2 at the same phase
        const float d1 = playback.model_->clips[size_t(t.clip)].duration, d2 = playback.model_->clips[size_t(t.clip2)].duration;
        return nemi_fdg_play_second_time(given(t), d1, d2);
    };
    if (L.prev.clip >= 0 && L.fade < 1) {
        s.clipA = L.prev.clip; s.timeA = L.prev.time; s.loopA = L.prev.loop;
        s.clipB = L.cur.clip; s.timeB = L.cur.time; s.loopB = L.cur.loop; s.w = L.fade;
    } else if (L.cur.clip >= 0 && L.cur.clip2 >= 0 && L.cur.w2 > 0) {
        s.clipA = L.cur.clip; s.timeA = L.cur.time; s.clipB = L.cur.clip2; s.timeB = t2(L.cur); s.w = L.cur.w2;
    } else {
        s.clipA = s.clipB = L.cur.clip; s.timeA = s.timeB = L.cur.time; s.loopA = s.loopB = L.cur.loop; s.w = 1;
    }
    return s;
}

void Animator::update(AnimatorPlayback& playback, float dt) {
    if (!playback.model_) return;
    auto layers = layersOf(playback);
    nemi_fdg_play_go_on({layers.data(), int64_t(layers.size())}, items(std::span(playback.additive_)), dt, count(playback), lengths(playback));
    for (size_t i = 0; i < layers.size(); ++i) take(playback.layers_[i], layers[i]);
}

void Animator::evaluate(const AnimatorPlayback& playback, Pose& pose) {
    if (!playback.model_) return;
    bindPose(*playback.model_, pose);
    auto layers = layersOf(playback);
    std::array<PlayStep, 5 * AnimatorPlayback::kLayers> few;
    std::vector<PlayStep> many;
    std::span<PlayStep> steps = few;
    if (!playback.additive_.empty()) {
        many.resize(few.size() + playback.additive_.size());
        steps = many;
    }
    const int used = nemi_fdg_play_steps({layers.data(), int64_t(layers.size())}, items(std::span(playback.additive_)), count(playback),
                                         lengths(playback), items(steps));
    for (const PlayStep& s : steps.first(size_t(used))) {
        if (s.clip < 0) { // back to the pose without any clip
            Pose bind;
            bindPose(*playback.model_, bind);
            nemi_fdg_pose_mix(items(std::span(pose)), items(std::span(bind)), s.weight);
            continue;
        }
        const std::vector<uint8_t>& mask = playback.layers_[s.layer].mask;
        put(playback.model_->clips[size_t(s.clip)], s.time, pose, s.weight, s.added || mask.empty() ? nullptr : &mask, s.added);
    }
}

bool Animator::finished(const AnimatorPlayback& playback, int layer) {
    if (!valid(layer) || !playback.model_) return true;
    const Track& t = playback.layers_[layer].cur;
    return t.clip < 0 || nemi_fdg_play_finished(given(t), playback.model_->clips[size_t(t.clip)].duration);
}

// ---------------------------------------------------------------- procedural

namespace {
static_assert(sizeof(ProcRuntime) == sizeof(PoseRuleState) && offsetof(ProcRuntime, align) == offsetof(PoseRuleState, x));
static_assert(int(ProcAnim::Lean) == RuleKind_Lean && int(ProcAnim::AimPitch) == RuleKind_AimUp && int(ProcAnim::Fall) == RuleKind_Fall &&
              int(ProcAnim::Align) == RuleKind_Ground && int(ProcAnim::Suspension) == RuleKind_Wheel);
static_assert(int(ProcAnim::Scale) == RuleMove_Size && int(ProcAnim::Abs) == RuleWave_Bounce && int(ProcAnim::Const) == RuleWave_Steady);

PoseRule given(const ProcAnim& a) {
    PoseRule r{};
    r.node = a.node; r.event = a.on; r.when = int32_t(a.when); r.wheel = a.wheel;
    r.kind = decltype(r.kind)(a.special);
    r.move = decltype(r.move)(a.channel);
    r.wave = decltype(r.wave)(a.wave);
    r.axis_x = a.axis.x; r.axis_y = a.axis.y; r.axis_z = a.axis.z;
    r.size = a.amp; r.often = a.freq; r.shift = a.phase; r.spin = a.spin;
    r.rise = a.attack; r.decay = a.decay; r.fade = a.fade;
    r.limit = a.limit; r.turn_speed = a.turnSpeed;
    r.usual_speed = a.scaleBySpeed ? std::max(a.speedRef, 1e-3f) : 0.0f;
    r.by_way = a.by == ProcAnim::ByDistance;
    r.own_shift = a.randomPhase;
    return r;
}
} // namespace

void applyProcedural(const std::vector<ProcAnim>& mods, const ProcInputs& in, std::vector<ProcRuntime>& rt, Pose& pose, mat4& objectXf) {
    rt.resize(mods.size());
    if (mods.empty()) return;
    thread_local std::vector<PoseRule> rules;
    rules.clear();
    for (const ProcAnim& a : mods) rules.push_back(given(a));
    PoseNow now{};
    now.time = in.time; now.seconds = in.dt; now.speed = in.speed; now.way = in.distance;
    now.turning = in.turnRate; now.steering = in.steer; now.aim = in.aimYaw; now.aim_up = in.aimPitch;
    now.ground_x = in.groundNormal.x; now.ground_y = in.groundNormal.y; now.ground_z = in.groundNormal.z;
    now.shift = in.phase; now.state = int32_t(in.state); now.aims = in.hasTarget;
    const ::mat4 out = nemi_fdg_pose_rules(items(std::span(rules)), now, view(std::span(in.eventAge)),
                                           view(std::span(in.wheelLift, in.wheelLift ? in.wheelCount : 0)), items(std::span(rt)),
                                           items(std::span(pose)), given(objectXf));
    std::memcpy(objectXf.m, &out, sizeof out);
}

} // namespace nemi::render
