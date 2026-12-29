#include "engine/xr/XrRig.h"
#include "engine/fledge/Call.h"

namespace nemi::xr {
namespace fc = fledge::detail;
namespace fl = lib::gameplay::enhanced;

void applyXrRigCommands(World& world, std::span<const XrRigCommand> commands, Real tickSeconds) {
    for (const auto& c : commands) {
        if (!world.alive(c.rig) || !world.has<XrRig>(c.rig) || !world.has<Transform>(c.rig)) continue;
        const XrRig& rig = world.get<XrRig>(c.rig);
        Transform& t = world.get<Transform>(c.rig);
        t.prevPos = t.pos;
        Real at[4] = {t.pos.x, t.pos.y, t.pos.z, t.yaw};
        const Real move[3] = {c.move.x, c.move.z, c.turn}, law[3] = {rig.moveSpeed, rig.snapTurn, rig.smoothTurnSpeed};
        fc::pick<Real>(nemi_fdg_xr_step, nemi_fdg_xr_step_float)(fc::items(std::span(at)), fc::items(std::span(move)), fc::items(std::span(law)),
                                                                 fc::value(tickSeconds), rig.turnMode != XrTurnMode::Off);
        t.pos = {at[0], at[1], at[2]};
        t.yaw = at[3];
    }
}

XrRigCommand XrRigDriver::update(const fl::InputFlow& input, const fl::XrInput& xr, const XrRig& rig, float rigYawTurns, float dt) {
    const auto& frame = xr.tracking();
    poses_[size_t(XrNode::Head)] = frame.head;
    for (size_t h = 0; h < 2; ++h) {
        const auto& pad = frame.controllers[h];
        XrPose grip = pad.active ? pad.grip : XrPose{};
        if (!grip.valid && frame.hands[h].tracked) grip = frame.hands[h][fl::XrHandJoint::Palm].pose;
        poses_[size_t(h ? XrNode::RightGrip : XrNode::LeftGrip)] = grip;
        poses_[size_t(h ? XrNode::RightAim : XrNode::LeftAim)] = xr.pointer(fl::XrHand(h));
    }
    const auto* move = input.state(options_.moveAction);
    const auto* turn = input.state(options_.turnAction);
    RigStick s{};
    s.moves = move && move->active;
    if (s.moves) { s.move_x = move->value.x; s.move_y = move->value.y; }
    s.turns = turn != nullptr;
    if (turn && turn->active) s.turn = turn->value.x;
    s.speed = float(rig.moveSpeed.toDouble());
    s.smooth = float(rig.smoothTurnSpeed.toDouble());
    s.yaw = rigYawTurns;
    s.seconds = dt > 0 && std::isfinite(dt) ? dt : 0;
    s.mode = int(rig.turnMode);
    static_assert(sizeof(State) == sizeof(RigDrive) && sizeof(XrPose) == sizeof(XrStand));
    const RigStep step = nemi_fdg_xr_frame(fc::items(std::span(poses_)), fc::items(std::span(&state_, 1)),
        {options_.snapThreshold, options_.snapRearm, options_.vignetteMove, options_.vignetteTurn, options_.vignetteFade}, s);
    XrRigCommand cmd;
    cmd.rig = rig_;
    cmd.move = {xrReal(step.x), Real{}, xrReal(step.z)};
    cmd.turn = step.snap ? (step.snap < 0 ? -rig.snapTurn : rig.snapTurn) : xrReal(step.turn);
    return cmd;
}

void XrRigDriver::recenter(const fl::XrInput& xr) {
    const auto& head = xr.tracking().head;
    if (!head.valid) return;
    state_.yaw = yawOf(head);
    state_.x = head.position.x;
    state_.z = head.position.z;
}

XrPose XrRigDriver::worldPose(XrNode n, fl::XrVec3 at, float rigYawTurns) const {
    return fc::value(nemi_fdg_xr_world(fc::value(poses_[size_t(n)]), at.x, at.y, at.z, rigYawTurns));
}

float XrRigDriver::yawOf(const XrPose& p) { return nemi_fdg_xr_heading(fc::value(p)); }

} // namespace nemi::xr
