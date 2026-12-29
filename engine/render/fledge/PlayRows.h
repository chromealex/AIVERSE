// What an Animator plays as the rows of pose_play.fdg, and back. Only for .cpp files that call Fledge.
#pragma once
#include "engine/fledge/Call.h"
#include "engine/render/Animation.h"

#include <array>

namespace nemi::render::play_rows {

inline PlayTrack given(const AnimatorPlayback::Track& t) {
    PlayTrack out{};
    out.clip = t.clip; out.clip2 = t.clip2;
    out.time = t.time; out.speed = t.speed; out.part = t.w2;
    out.loop = t.loop;
    return out;
}

inline AnimatorPlayback::Track taken(const PlayTrack& t) { return {t.clip, t.time, t.speed, t.loop, t.clip2, t.part}; }

inline PlayLayer given(const AnimatorPlayback::Layer& l) {
    PlayLayer out{};
    out.now = given(l.cur); out.before = given(l.prev);
    out.fade = l.fade; out.fade_time = l.fadeDur;
    out.weight = l.weight; out.target = l.target; out.rate = l.weightRate;
    return out;
}

inline void take(AnimatorPlayback::Layer& l, const PlayLayer& from) {
    l.cur = taken(from.now); l.prev = taken(from.before);
    l.fade = from.fade; l.fadeDur = from.fade_time;
    l.weight = from.weight; l.target = from.target; l.weightRate = from.rate;
}

inline std::array<PlayLayer, AnimatorPlayback::kLayers> layersOf(const AnimatorPlayback& p) {
    std::array<PlayLayer, AnimatorPlayback::kLayers> out;
    for (size_t i = 0; i < out.size(); ++i) out[i] = given(p.layers_[i]);
    return out;
}

static_assert(sizeof(AnimatorPlayback::Additive) == sizeof(PlayExtra) && offsetof(AnimatorPlayback::Additive, rate) == offsetof(PlayExtra, rate));

inline int count(const AnimatorPlayback& p) { return int(p.model_->clips.size()); }

inline fl_fn_int__f32 lengths(const AnimatorPlayback& p) {
    return {[](void* model, int32_t clip) {
                const auto& clips = static_cast<const Model*>(model)->clips;
                return size_t(clip) < clips.size() ? clips[size_t(clip)].duration : 0.0f;
            }, const_cast<Model*>(p.model_)};
}

inline void take(AnimatorPlayback& p, const std::array<PlayLayer, AnimatorPlayback::kLayers>& from) {
    for (size_t i = 0; i < from.size(); ++i) take(p.layers_[i], from[i]);
}

} // namespace nemi::render::play_rows
