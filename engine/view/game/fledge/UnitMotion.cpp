// Calls of unit_motion.fdg: a frame of an object that goes, turns and plays clips.
#include "engine/view/game/GameView.h"
#include "engine/render/fledge/PlayRows.h"

namespace nemi::game {
using namespace fledge::detail;
using namespace render::play_rows;

void GameView::MotionStep::go(What what, EntityAnimState& st, const ModelChoice& ch) {
    static_assert(sizeof(MotionState) == sizeof(UnitMotion) && offsetof(MotionState, yaw) == offsetof(UnitMotion, yaw) &&
                  offsetof(MotionState, eventAge) == offsetof(UnitMotion, attack) && offsetof(MotionState, castAge) == offsetof(UnitMotion, cast) &&
                  offsetof(MotionState, prevClip) == offsetof(UnitMotion, clip0) && offsetof(MotionState, dead) == offsetof(UnitMotion, dead));
    static_assert(sizeof(AdditiveSpec) == sizeof(UnitExtra) && offsetof(AdditiveSpec, weight) == offsetof(UnitExtra, weight));
    heard.clear();
    UnitNow now{};
    now.place = {place.x, place.y, place.z};
    now.facing = {facing.x, facing.y, facing.z};
    now.seconds = dt; now.turn_speed = turnSpeed;
    now.wanted = wantedSpeed; now.stride = stride;
    now.state = int(told);
    UnitStep step{int(state), -2, -2, -2, moving};
    const Items motion{static_cast<MotionState*>(&st), 1, sizeof(MotionState)}, steps{&step, 1, sizeof(step)};
    const fl_fn_int__void tell{[](void* self, int32_t event) { static_cast<std::vector<int>*>(self)->push_back(event); }, &heard};
    const SmallMemory memory;
    if (what == Way) {
        nemi_fdg_unit_step(Way, motion, now, steps, {}, {}, 0, {}, {}, {}, 0, {}, -1, -1, false, tell);
    } else {
        auto& playback = st.anim.playback();
        if (playback.additive_.size() < ch.additive.size()) playback.additive_.resize(ch.additive.size());
        auto layers = layersOf(playback);
        nemi_fdg_unit_step(what, motion, now, steps, items(std::span(ch.clips)), items(std::span(ch.clipNumbers)), int(ch.clipEvents.size()),
                           items(std::span(layers)), items(std::span(playback.additive_)), items(std::span(ch.additive)), count(playback), lengths(playback),
                           weaponClip, weaponNode, shoots, tell);
        take(playback, layers);
        const int masks[] = {step.masks0, step.masks1, step.masks2};
        for (int i = 0; i < render::Animator::kLayers; ++i) if (masks[i] != -2) st.anim.setMask(i, masks[i]);
    }
    state = uint32_t(step.state);
    moving = step.moving;
}

uint32_t GameView::stateBits(const EntityAnim& st, const SceneObject& o, bool moving) const {
    return uint32_t(nemi_fdg_unit_state(value(static_cast<const MotionState&>(st)), int(toldState(looks_[o.modelType()], o)), moving));
}

} // namespace nemi::game
