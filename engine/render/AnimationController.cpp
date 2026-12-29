#include "AnimationController.h"
#include "AnimationGraph.h"
#include "ModelClips.h"
#include "PoseCalls.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>

// Controllers are in Fledge: engine/fledge/controller_settings.fdg reads them, controller.fdg plays them.
namespace nemi::render {
struct AnimationController::Parts {
    std::vector<std::string> names; // of the parameters
    std::vector<ControlMotion> motions;
    std::vector<ControlChild> children;
    std::vector<ControlState> states;
    std::vector<std::string> stateNames;
    std::vector<std::string> layerNames;
    std::vector<ControlWay> ways;
    std::vector<ControlCondition> conditions;
    std::vector<ControlLayer> layers;
    std::vector<std::string> layerNames;
    std::vector<ControlInput> inputs;
    std::vector<int> triggers;
    std::vector<std::vector<float>> masks; // per layer, per node 0..1; empty = whole model
    std::vector<float> lengths;            // of the clips of the model
    bool shapes = false;                   // whether a clip uses shapes; if not, all poses have those of the bind pose
};

namespace {
using Playback = ControllerPlayback;
static_assert(sizeof(Playback::Play) == sizeof(ControlPlay) && offsetof(Playback::Play, speed) == offsetof(ControlPlay, speed));
static_assert(sizeof(Playback::Layer) == sizeof(ControlNow) && offsetof(Playback::Layer, cutNext) == offsetof(ControlNow, cut_next) &&
              offsetof(Playback::Layer, coverage) == offsetof(ControlNow, cover) && offsetof(Playback::Layer, frozen) == offsetof(ControlNow, frozen));

// Room for the library, not filled before.
struct Scratch {
    float numbers[640]; // ROOM in engine/fledge/controller.fdg
    operator fl_arr_f32() { return {numbers, int64_t(std::size(numbers))}; }
};

struct Reader {
    const Model& model;
    const AnimationParameters& parameters;
    AnimationController::Parts& parts;
};

Reader& reader(void* x) { return *static_cast<Reader*>(x); }

template <class T, class F, std::vector<T> AnimationController::Parts::*List>
F into(Reader& to) {
    return {[](void* x, T item) { (reader(x).parts.*List).push_back(item); }, &to};
}

void takeMask(void* x, ControlMask mask) {
    Reader& r = reader(x);
    std::vector<float>& to = r.parts.masks[size_t(mask.layer)];
    if (mask.node < 0) to.assign(r.model.nodes.size(), mask.part);
    else to[size_t(mask.node)] = mask.part;
}
} // namespace

std::shared_ptr<const AnimationController> AnimationController::compile(const Model& model, const Json& j, const AnimationParameters& params) {
    auto parts = std::make_shared<Parts>();
    for (const AnimClip& clip : model.clips) {
        parts->lengths.push_back(clip.duration);
        for (const AnimChannel& c : clip.channels) parts->shapes = parts->shapes || c.path == AnimChannel::Weights;
    }
    Reader to{model, params, *parts};
    const ThreadMemory memory;
    const std::string settings = j.dump(-1);
    using P = Parts;
    if (nemi_fdg_control_read(
            given(settings), {[](void* x, fl_str name) { return reader(x).model.findClip(text(name)); }, &to},
            {[](void* x, fl_str path) { return findNodePath(reader(x).model, text(path)); }, &to},
            {[](void* x, fl_str name) { return reader(x).parameters.values.count(text(name)) != 0; }, &to}, view(parts->lengths),
            {[](void* x, fl_str name) { reader(x).parts.names.push_back(text(name)); }, &to},
            into<ControlMotion, fl_fn_ControlMotion__void, &P::motions>(to), into<ControlChild, fl_fn_ControlChild__void, &P::children>(to),
            {[](void* x, ControlState state, fl_str name) {
                 reader(x).parts.states.push_back(state);
                 reader(x).parts.stateNames.push_back(text(name));
             }, &to},
            into<ControlWay, fl_fn_ControlWay__void, &P::ways>(to), into<ControlCondition, fl_fn_ControlCondition__void, &P::conditions>(to),
            {[](void* x, ControlLayer layer, fl_str name) {
                 reader(x).parts.layers.push_back(layer);
                 reader(x).parts.layerNames.push_back(text(name));
                 reader(x).parts.masks.emplace_back();
             }, &to},
            into<ControlInput, fl_fn_ControlInput__void, &P::inputs>(to), into<int, fl_fn_int__void, &P::triggers>(to), {takeMask, &to}) != 0)
        throw std::runtime_error(nemi_fdg_error());
    return std::make_shared<AnimationController>(model, std::move(parts));
}

const std::vector<std::string>& AnimationController::layerNames() const { return parts_->layerNames; }

// ---------------------------------------------------------------- player

void AnimationControllerPlayer::reset(ControllerPlayback& playback, std::shared_ptr<const AnimationController> c) {
    playback = {};
    playback.controller_ = std::move(c);
    if (!playback.controller_) return;
    const AnimationController::Parts& parts = playback.controller_->parts();
    bindPose(*playback.controller_->model(), playback.bind_);
    playback.layers_.resize(parts.layers.size());
    for (size_t i = 0; i < playback.layers_.size(); ++i) playback.layers_[i].current.state = parts.layers[i].start;
    playback.lastTrigger_.assign(parts.triggers.size(), 0);
    playback.latched_.assign(parts.triggers.size(), 0);
}

const std::string& ControllerPlayback::state(size_t layer) const {
    static const std::string none;
    if (!controller_ || layer >= layers_.size()) return none;
    const Layer& s = layers_[layer];
    const AnimationController::Parts& parts = controller_->parts();
    return parts.stateNames[size_t(parts.layers[layer].first + (s.next.state >= 0 ? s.next.state : s.current.state))];
}

float ControllerPlayback::normalizedTime(size_t layer) const {
    if (layer >= layers_.size()) return 0;
    const Layer& s = layers_[layer];
    return float(s.next.state >= 0 ? s.next.time : s.current.time);
}

float ControllerPlayback::transition(size_t layer) const {
    if (layer >= layers_.size() || layers_[layer].next.state < 0) return -1;
    const Layer& s = layers_[layer];
    return s.fadeDuration > 0 ? std::clamp(s.fade / s.fadeDuration, 0.f, 1.f) : 1.f;
}

bool ControllerPlayback::triggerLatched(const std::string& name) const {
    if (!controller_) return false;
    const AnimationController::Parts& parts = controller_->parts();
    for (size_t i = 0; i < parts.triggers.size(); ++i)
        if (parts.names[size_t(parts.triggers[i])] == name) return latched_[i] != 0;
    return false;
}

void AnimationControllerPlayer::read(const ControllerPlayback& playback, const AnimationParameters& params) {
    playback.values_.clear();
    for (const std::string& name : playback.controller_->parts().names) {
        const auto i = params.values.find(name);
        playback.values_.push_back(i == params.values.end() ? std::numeric_limits<float>::quiet_NaN() : i->second); // not a number: there is none
    }
}

float AnimationControllerPlayer::make(const ControllerPlayback& playback, Pose* pose, int cut) {
    const Model& model = *playback.controller_->model();
    const AnimationController::Parts& parts = playback.controller_->parts();
    Scratch scratch;
    const auto plan = [&](std::span<ControlStep> steps) {
        return nemi_fdg_control_steps(items(std::span(parts.motions)), items(std::span(parts.children)), items(std::span(parts.states)),
                                      items(std::span(parts.layers)), view(parts.lengths), view(playback.values_), items(std::span(playback.layers_)), scratch, cut,
                                      items(steps));
    };
    std::array<ControlStep, 64> few;
    std::vector<ControlStep> many;
    std::span<ControlStep> steps = few;
    ControlPlan all = plan(steps);
    if (size_t(all.count) > few.size()) {
        many.resize(size_t(all.count));
        steps = many;
        all = plan(steps);
    }
    if (playback.places_.size() < size_t(all.places)) playback.places_.resize(size_t(all.places), playback.bind_);
    const auto place = [&](int i) -> Pose& { return i == 0 && pose ? *pose : playback.places_[size_t(i)]; };
    const auto shapes = [&](const Pose& of) { return parts.shapes ? numbers(of) : fl_arr_f32{}; };
    if (pose) *pose = playback.bind_;
    PackedChannels made;
    for (const ControlStep& s : steps.first(size_t(all.count))) {
        Pose& to = place(s.to);
        switch (s.work) {
            case ControlDo_Rest:
                if (parts.shapes) to = playback.bind_;
                else nemi_fdg_pose_rest(rows(to), rows(playback.bind_));
                break;
            case ControlDo_Copy: to = place(s.from); break;
            case ControlDo_Clip: {
                const PackedChannels& clip = channelsOf(model.clips[size_t(s.from)], made);
                nemi_fdg_pose_sample(rows(to), shapes(to), items(std::span(clip.tracks)), view(clip.numbers), view(clip.numbers), threes(clip.numbers),
                                     fours(clip.numbers), s.time, 1, {nullptr, 0}, false);
                break;
            }
            case ControlDo_Mix: {
                if (s.part <= 0) break;
                const Pose& from = place(s.from);
                if (s.part >= 1) to = from;
                else nemi_fdg_pose_towards(rows(to), shapes(to), rows(from), shapes(from), s.part);
                break;
            }
            case ControlDo_Kept:
                to = playback.kept_[size_t(s.from)].pose;
                if (parts.layers[size_t(s.from)].added) place(s.to + 1) = playback.kept_[size_t(s.from)].reference;
                break;
            case ControlDo_Lay: {
                static const Pose nothing;
                const Pose &layer = place(1), &still = parts.layers[size_t(s.from)].added ? place(2) : nothing;
                nemi_fdg_pose_lay(rows(to), shapes(to), rows(layer), shapes(layer), rows(still), shapes(still), view(parts.masks[size_t(s.from)]), s.part);
                break;
            }
        }
    }
    return all.cover;
}

void AnimationControllerPlayer::update(ControllerPlayback& playback, float dt, AnimationParameters& params) {
    if (!playback.controller_ || !std::isfinite(dt) || dt < 0) return;
    const AnimationController::Parts& parts = playback.controller_->parts();
    read(playback, params);
    const SmallMemory memory;
    Scratch scratch;
    const int cut = nemi_fdg_control_go_on(
        items(std::span(parts.motions)), items(std::span(parts.children)), items(std::span(parts.states)), items(std::span(parts.ways)),
        items(std::span(parts.conditions)), items(std::span(parts.layers)), items(std::span(parts.inputs)), whole(parts.triggers), view(parts.lengths),
        view(playback.values_), items(std::span(playback.layers_)), view(playback.lastTrigger_), {playback.latched_.data(), int64_t(playback.latched_.size())}, scratch, dt);
    for (const ControlInput& in : parts.inputs) params.set(parts.names[size_t(in.to)], playback.values_[size_t(in.to)]);
    if (!cut) return;
    playback.kept_.resize(parts.layers.size());
    for (size_t i = 0; i < parts.layers.size(); ++i) {
        if (!(cut >> i & 1)) continue;
        playback.layers_[i].coverage = make(playback, nullptr, int(i));
        playback.kept_[i].pose = playback.places_[1];
        if (parts.layers[i].added) playback.kept_[i].reference = playback.places_[2];
    }
}

void AnimationControllerPlayer::evaluate(const ControllerPlayback& playback, Pose& pose, const AnimationParameters& params) {
    if (!playback.controller_) { pose.clear(); return; }
    const SmallMemory memory;
    read(playback, params);
    make(playback, &pose, -1);
}
} // namespace nemi::render
