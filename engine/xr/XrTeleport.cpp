#include "engine/xr/XrTeleport.h"
#include "engine/fledge/Call.h"

namespace nemi::xr {
namespace fc = fledge::detail;
namespace fl = lib::gameplay::enhanced;

Real detail::wrapTurns(Real turns) {
    return fc::value(fc::pick<Real>(nemi_fdg_xr_jump_turn, nemi_fdg_xr_jump_turn_float)(fc::value(turns), fc::value(Real{})));
}

std::vector<XrTeleportResult> applyXrTeleportCommands(World& world, std::span<const XrTeleportCommand> commands,
                                                      Real tickSeconds, const XrTeleportValidator& validate) {
    world.each<XrTeleporter>([&](Entity, XrTeleporter& t) {
        t.cooldownLeft = fxMax(Real{}, t.cooldownLeft - tickSeconds);
    });
    std::vector<XrTeleportResult> results;
    results.reserve(commands.size());
    for (const auto& c : commands) {
        XrTeleportResult r{c.rig, XrTeleportReject::NoRig};
        if (world.alive(c.rig) && world.has<XrRig>(c.rig) && world.has<Transform>(c.rig) && world.has<XrTeleporter>(c.rig)) {
            XrTeleporter& tp = world.get<XrTeleporter>(c.rig);
            Transform& t = world.get<Transform>(c.rig);
            r.reject = XrTeleportReject(fc::pick<Real>(nemi_fdg_xr_jump, nemi_fdg_xr_jump_float)(
                fc::value(t.pos), fc::value(c.target), fc::value(c.turn), fc::value(tp.maxDistance), fc::value(tp.cooldownLeft)));
            if (r.accepted() && validate && !validate(c.rig, c.target)) r.reject = XrTeleportReject::Refused;
            if (r.accepted()) {
                t.pos = c.target;
                t.prevPos = c.target;  // a jump, not motion: no interpolation streak
                t.yaw = fc::value(fc::pick<Real>(nemi_fdg_xr_jump_turn, nemi_fdg_xr_jump_turn_float)(fc::value(t.yaw), fc::value(c.turn)));
                tp.cooldownLeft = tp.cooldownSeconds;
            }
        }
        results.push_back(r);
    }
    return results;
}

namespace {

struct Points {
    const XrVec3* ptr;
    int64_t len;
};

} // namespace

XrTeleportArc computeTeleportArc(const fl::XrPose& aim, const XrArcRay& ray, const XrArcNav& nav, const XrTeleportArcOptions& o) {
    XrTeleportArc arc;
    if (!aim.valid || !ray) return arc;
    const XrStand hand = fc::value(aim);
    const ArcRules rules{o.launchSpeed, o.gravity, o.timeStep, o.maxSlopeDegrees, o.maxDistance, o.minDropBelowOrigin, o.maxSegments};
    {
        const fc::SmallMemory memory;
        const fl_arr_f32 way = nemi_fdg_xr_arc(hand, rules);
        arc.points = fc::copiedAs<XrVec3>(Points{reinterpret_cast<const XrVec3*>(way.ptr), way.len / 3});
    }
    for (size_t i = 1; i < arc.points.size(); ++i) {
        const auto hit = ray(arc.points[i - 1], arc.points[i]);
        if (!hit) continue;
        arc.points.resize(i);
        arc.points.push_back(hit->point);
        arc.hitPoint = hit->point;
        const ArcEnd end = nemi_fdg_xr_arc_end(hand, rules, hit->point.x, hit->point.y, hit->point.z,
                                               hit->normal.x, hit->normal.y, hit->normal.z, hit->walkable);
        arc.hitNormal = {end.x, end.y, end.z};
        arc.status = XrArcStatus(end.status);
        if (!arc.valid()) break;
        const auto to = nav ? nav(hit->point) : std::optional<XrVec3>(hit->point);
        if (to) arc.target = *to;
        else arc.status = XrArcStatus::OffNav;
        break;
    }
    return arc;
}

std::optional<XrTeleportCommand> XrTeleportDriver::update(const fl::InputFlow& input, const fl::XrPose& aimWorld, XrVec3 headOffsetWorld,
                                                          float dt, const XrArcRay& ray, const XrArcNav& nav) {
    if (!(dt > 0) || !std::isfinite(dt)) dt = 0;
    const auto* s = input.state(options_.aimAction);
    const bool held = s && s->active;
    std::optional<XrTeleportCommand> out;
    switch (phase_) {
    case XrTeleportPhase::Idle:
        arc_ = {};
        if (held) { phase_ = XrTeleportPhase::Aiming; arc_ = computeTeleportArc(aimWorld, ray, nav, options_.arc); }
        break;
    case XrTeleportPhase::Aiming:
        if (held) { arc_ = computeTeleportArc(aimWorld, ray, nav, options_.arc); break; }
        if (arc_.valid()) {
            pending_.rig = rig_;
            pending_.target = {xrReal(arc_.target.x - headOffsetWorld.x), xrReal(arc_.target.y), xrReal(arc_.target.z - headOffsetWorld.z)};
            phase_ = XrTeleportPhase::FadingOut;
            if (options_.fadeOutSeconds <= 0) { fade_ = 1; out = pending_; phase_ = XrTeleportPhase::FadingIn; }
        } else phase_ = XrTeleportPhase::Idle;
        arc_.points.clear();
        break;
    case XrTeleportPhase::FadingOut:
        fade_ = std::min(1.0f, fade_ + dt / options_.fadeOutSeconds);
        if (fade_ >= 1) { out = pending_; phase_ = XrTeleportPhase::FadingIn; }
        break;
    case XrTeleportPhase::FadingIn:
        fade_ = options_.fadeInSeconds > 0 ? std::max(0.0f, fade_ - dt / options_.fadeInSeconds) : 0.0f;
        if (fade_ <= 0) phase_ = XrTeleportPhase::Idle;
        break;
    }
    return out;
}

void XrTeleportDriver::cancel() {
    if (phase_ == XrTeleportPhase::Aiming || phase_ == XrTeleportPhase::Idle) { phase_ = XrTeleportPhase::Idle; fade_ = 0; }
    else if (phase_ == XrTeleportPhase::FadingOut) phase_ = XrTeleportPhase::FadingIn;
    arc_ = {};
}

} // namespace nemi::xr
