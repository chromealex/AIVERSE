#include "AnimationMotion.h"
#include "PoseCalls.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

// Motion matching is in Fledge: engine/fledge/pose_search.fdg.
namespace nemi::render {
namespace {
[[noreturn]] void fail(const std::string& s) { throw std::runtime_error("motion matching: " + s); }

// The lists of the settings, one item after the other.
struct Reader {
    const Model& model;
    const AnimationParameters& parameters;
    MotionDatabase& to;
    std::vector<std::pair<int, bool>> clips{};
};

SearchRules rulesOf(const MotionDatabase& d) {
    SearchRules r{};
    r.root = d.root; r.fps = d.fps; r.interval = d.interval; r.blend = d.blend; r.bias = d.continuationBias;
    r.most = int(d.maxCandidates); r.strip = d.stripRoot;
    r.ahead_x = d.facingAxis.x; r.ahead_y = d.facingAxis.y; r.ahead_z = d.facingAxis.z;
    return r;
}

static_assert(sizeof(MotionDatabase::Frame) == sizeof(Moment) && sizeof(float4) == sizeof(vec4));
} // namespace

std::shared_ptr<const MotionDatabase> MotionDatabase::compile(const Model& m, const Json& j, const AnimationParameters& p) {
    auto d = std::make_shared<MotionDatabase>();
    d->model = &m;
    Reader to{m, p, *d};
    SearchRules r{};
    if (nemi_fdg_motion_read(given(j.dump(-1)),
            {[](void* x, fl_str name) { return static_cast<Reader*>(x)->model.findNode(text(name)); }, &to},
            {[](void* x, fl_str name) { return static_cast<Reader*>(x)->model.findClip(text(name)); }, &to},
            {[](void* x, fl_str name) { return static_cast<Reader*>(x)->parameters.vectors.count(text(name)) != 0; }, &to},
            {[](void* x, int32_t bone) { static_cast<Reader*>(x)->to.bones.push_back(bone); }, &to},
            {[](void* x, float time, fl_str name, fl_str facing) {
                 static_cast<Reader*>(x)->to.trajectory.push_back({time, text(name), text(facing)});
             }, &to},
            {[](void* x, int32_t clip, bool loop) { static_cast<Reader*>(x)->clips.push_back({clip, loop}); }, &to},
            {[](void* x, float w) { static_cast<Reader*>(x)->to.weights.push_back(w); }, &to}, &r) != 0)
        fail(nemi_fdg_error());
    d->root = r.root; d->fps = r.fps; d->interval = r.interval; d->blend = r.blend; d->continuationBias = r.bias;
    d->maxCandidates = size_t(r.most); d->stripRoot = r.strip; d->facingAxis = {r.ahead_x, r.ahead_y, r.ahead_z};
    bindPose(m, d->bind_);
    for (const Node& n : m.nodes) d->parents_.push_back(n.parent);
    for (const auto& clip : m.clips) for (const auto& c : clip.channels) if (c.path == AnimChannel::Weights) d->morphFree = false;
    d->clipLoops.assign(m.clips.size(), 1);
    for (const auto& [clip, loop] : to.clips) {
        d->clipLoops[size_t(clip)] = loop;
        int count = 0;
        if (nemi_fdg_motion_moments(m.clips[size_t(clip)].duration, d->fps, &count) != 0) fail(nemi_fdg_error());
        if (d->frames.size() + size_t(count) > 8192) fail("database exceeds 8192 frames; reduce fps/clips");
        for (int i = 0; i < count; ++i) d->frames.push_back({clip, float(i) / d->fps});
    }
    std::vector<float> all, row;
    all.reserve(d->frames.size() * d->weights.size());
    for (const Frame& f : d->frames) {
        d->features(f.clip, f.time, row);
        all.insert(all.end(), row.begin(), row.end());
    }
    d->ready_.resize(size_t(nemi_fdg_motion_room(int(d->frames.size()), int(d->weights.size()))));
    nemi_fdg_motion_ready(view(all), view(d->weights), view(d->ready_));
    return d;
}

void MotionDatabase::row(int clip, float time, bool all, std::vector<float>& out) const {
    const AnimClip& c = model->clips[size_t(clip)];
    PackedChannels made;
    const PackedChannels& channels = channelsOf(c, made);
    std::vector<TrailTime> trails;
    size_t count = bones.size() * 6;
    if (all) {
        count = weights.size();
        for (const Trajectory& t : trajectory) {
            TrailTime one{};
            one.time = t.time;
            one.faces = !t.facing.empty();
            trails.push_back(one);
        }
    }
    out.assign(count, 0.0f);
    if (out.empty()) return;
    nemi_fdg_motion_features(rows(bind_), whole(parents_), whole(model->order), items(std::span(channels.tracks)), view(channels.numbers),
                             threes(channels.numbers), fours(channels.numbers), c.duration, rulesOf(*this), whole(bones), items(std::span(trails)),
                             loops(clip), time, view(out));
}

void MotionDatabase::poseFeatures(int clip, float time, std::vector<float>& out) const { row(clip, time, false, out); }
void MotionDatabase::features(int clip, float time, std::vector<float>& out) const { row(clip, time, true, out); }

size_t MotionDatabase::search(std::span<const float> query, int continuing, float time, float& cost) const {
    const MotionFound found = nemi_fdg_motion_search(rulesOf(*this), items(std::span(frames)), view(ready_), view(query), view(weights),
                                               Moment{continuing, time});
    cost = found.cost;
    return size_t(found.at);
}

void MotionPlayer::reset(MotionPlayback& playback, std::shared_ptr<const MotionDatabase> db) {
    playback.db_ = std::move(db);
    playback.clip_ = -1;
    playback.time_ = playback.untilSearch_ = playback.fade_ = playback.cost_ = 0;
    playback.source_.clear();
    playback.query_.clear();
}

void MotionPlayer::update(MotionPlayback& playback, float dt, const AnimationParameters& parameters) {
    if (!playback.db_ || !std::isfinite(dt) || dt < 0) return;
    const MotionDatabase& db = *playback.db_;
    const SearchRules rules = rulesOf(db);
    MotionNow now{};
    now.clip = playback.clip_; now.time = playback.time_; now.until = playback.untilSearch_; now.fade = playback.fade_; now.cost = playback.cost_;
    now = nemi_fdg_motion_go_on(rules, now, dt, now.clip < 0 ? 0.0f : db.model->clips[size_t(now.clip)].duration, db.loops(now.clip));
    playback.time_ = now.time; playback.untilSearch_ = now.until; playback.fade_ = now.fade;
    if (now.clip >= 0 && now.until > 0) return;

    db.poseFeatures(now.clip < 0 ? db.frames[0].clip : now.clip, now.time, playback.query_);
    playback.query_.resize(db.weights.size());
    size_t at = db.bones.size() * 6;
    const auto put = [&](float x, float y, float z) { for (float v : {x, y, z}) playback.query_[at++] = v; };
    const auto find = [&](const std::string& name, float3 other) {
        const auto it = parameters.vectors.find(name);
        return it == parameters.vectors.end() ? other : it->second;
    };
    for (const auto& t : db.trajectory) {
        const float3 place = find(t.parameter, {});
        put(place.x, place.y, place.z);
        if (t.facing.empty()) continue;
        const vec3 facing = nemi_fdg_motion_flat(given(find(t.facing, db.facingAxis)), given(db.facingAxis));
        put(facing.x, facing.y, facing.z);
    }
    const size_t selected = db.search(playback.query_, now.clip, now.time, playback.cost_);
    const MotionDatabase::Frame& f = db.frames[selected];
    if (nemi_fdg_motion_other(rules, now, MotionFound{int32_t(selected), playback.cost_}, Moment{f.clip, f.time})) {
        if (now.clip >= 0) { // a fade from the pose of this frame, which may be in a fade itself
            Pose frozen;
            evaluate(playback, frozen);
            playback.source_ = std::move(frozen);
        } else playback.source_.clear(); // the first one starts at once, not from the pose without a clip
        playback.clip_ = f.clip;
        playback.time_ = f.time;
        playback.fade_ = 0;
    }
    playback.untilSearch_ = db.interval;
}

void MotionPlayer::evaluate(const MotionPlayback& playback, Pose& out) {
    if (!playback.db_) { out.clear(); return; }
    const MotionDatabase& db = *playback.db_;
    out = db.bind_;
    if (playback.clip_ >= 0) sampleClip(db.model->clips[size_t(playback.clip_)], playback.time_, out);
    if (db.stripRoot) {
        out[size_t(db.root)].t = db.bind_[size_t(db.root)].t;
        out[size_t(db.root)].r = db.bind_[size_t(db.root)].r;
    }
    if (playback.source_.size() != out.size() || !(db.blend > 0) || playback.fade_ >= db.blend) return;
    const fl_arr_f32 none{nullptr, 0};
    nemi_fdg_pose_come_from(rows(out), db.morphFree ? none : numbers(out), rows(playback.source_), db.morphFree ? none : numbers(playback.source_),
                            std::clamp(playback.fade_ / db.blend, 0.0f, 1.0f));
}
} // namespace nemi::render
