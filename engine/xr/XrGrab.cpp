#include "engine/xr/XrGrab.h"
#include "engine/fledge/Call.h"

namespace nemi::xr {
namespace fc = fledge::detail;
namespace fl = lib::gameplay::enhanced;
namespace {

Vec3 shortened(const Vec3& v, Real most) {
    return fc::value(fc::pick<Real>(nemi_fdg_xr_short, nemi_fdg_xr_short_float)(fc::value(v), fc::value(most)));
}
Vec3 quantised(const XrVec3& v) { return {xrReal(v.x), xrReal(v.y), xrReal(v.z)}; }

} // namespace

std::vector<XrThrow> applyXrGrabCommands(World& world, std::span<const XrGrabCommand> commands) {
    std::vector<XrThrow> throws;
    for (const auto& c : commands) {
        if (c.hand > 1 || !world.alive(c.rig) || !world.has<Transform>(c.rig)) continue;
        if (!world.alive(c.target) || !world.has<XrGrabbable>(c.target) || !world.has<Transform>(c.target)) continue;
        const XrGrabbable g = world.get<XrGrabbable>(c.target);
        const Vec3 rigPos = world.get<Transform>(c.rig).pos;
        const std::uint8_t bit = std::uint8_t(1u << c.hand);
        XrHeld* held = world.tryGet<XrHeld>(c.target);
        if (c.op != XrGrabOp::Grab && (!held || held->rig != c.rig || !(held->hands & bit))) continue;
        switch (c.op) {
        case XrGrabOp::Grab: {
            const Vec3 at = world.get<Transform>(c.target).pos;
            const Real reach = c.remote ? (g.allowRemote ? g.remoteDistance : Real{}) : g.nearDistance;
            if (!fc::pick<Real>(nemi_fdg_xr_reaches, nemi_fdg_xr_reaches_float)(fc::value(c.handPosition), fc::value(rigPos), fc::value(at),
                                                                                fc::value(reach), fc::value(g.maxHoldDistance))) break;
            if (held && held->rig != c.rig) break;                       // someone else holds it
            if (held) held->hands = g.twoHanded ? std::uint8_t(held->hands | bit) : bit;
            else world.add<XrHeld>(c.target, XrHeld{c.rig, bit, at, {}});
            break;
        }
        case XrGrabOp::Hold:
            held->targetPosition = rigPos + shortened(c.position - rigPos, g.maxHoldDistance);
            held->targetOrientation = c.orientation;
            fc::pick<Real>(nemi_fdg_xr_upright, nemi_fdg_xr_upright_float)(fc::Items{&held->targetOrientation, 4, sizeof(Real)});
            break;
        case XrGrabOp::Release:
            held->hands = std::uint8_t(held->hands & ~bit);
            if (held->hands) break;                                      // still held by the other hand
            world.remove<XrHeld>(c.target);
            throws.push_back({c.target, shortened(c.velocity, g.maxThrowSpeed), shortened(c.angularVelocity, g.maxThrowSpin)});
            break;
        }
    }
    return throws;
}

detail::XrMotion detail::heldMotion(const XrPose& from, const XrPose& to, float seconds, float maxSpeed) {
    return fc::value(nemi_fdg_xr_driven(fc::value(from), fc::value(to), seconds, maxSpeed));
}

std::pair<XrVec3, XrVec3> XrThrowEstimator::estimate(double window) const {
    static_assert(sizeof(Sample) == sizeof(XrSample));
    const detail::XrMotion m = fc::value(nemi_fdg_xr_thrown(fc::items(std::span(samples_)), int32_t(head_), int32_t(count_), window));
    return {m.velocity, m.spin};
}

std::vector<XrGrabCommand> XrGrabDriver::update(const fl::InputFlow& input, const std::array<XrPose, 2>& hands,
                                                const std::array<XrPose, 2>& aims, double time) {
    std::vector<XrGrabCommand> out;
    grabbed_ = {false, false};
    for (size_t h = 0; h < 2; ++h) {
        auto& s = hand_[h];
        const auto* st = input.state(options_.grabActions[h]);
        const XrPose& hp = hands[h];
        const bool down = st && st->active && hp.valid;
        if (down && !s.target.valid() && !s.wasDown) {
            bool remote = false;
            Entity e = near_ ? near_(hp.position, options_.nearRadius) : kNullEntity;
            if (!e.valid() && options_.remote && ray_ && aims[h].valid) {
                e = ray_(aims[h].position, fl::xrRotate(aims[h].orientation, {0, 0, -1}), options_.rayDistance);
                remote = e.valid();
            }
            if (e.valid() && poseOf_) {
                s.target = e;
                // A remote grab pulls the object into the hand.
                s.offset = fc::value(nemi_fdg_xr_hold(fc::value(hp), fc::value(poseOf_(e)), remote));
                s.estimator.clear();
                XrGrabCommand c = base(int(h), XrGrabOp::Grab, hp);
                c.target = e;
                c.remote = remote;
                out.push_back(c);
                grabbed_[h] = true;
            }
        }
        if (s.target.valid()) {
            XrGrabCommand c = base(int(h), down ? XrGrabOp::Hold : XrGrabOp::Release, hp);
            c.target = s.target;
            if (down) {
                const XrPose at = fc::value(nemi_fdg_xr_held(fc::value(hp), fc::value(s.offset)));
                s.estimator.add(time, at.position, at.orientation);
                c.position = quantised(at.position);
                const XrQuat& q = at.orientation;
                c.orientation = {xrReal(q.x), xrReal(q.y), xrReal(q.z), xrReal(q.w)};
            } else {
                const auto [v, w] = s.estimator.estimate();
                c.velocity = quantised(v);
                c.angularVelocity = quantised(w);
                s.target = kNullEntity;
            }
            out.push_back(c);
        }
        s.wasDown = down;
    }
    return out;
}

std::vector<XrGrabCommand> XrGrabDriver::releaseAll() {
    std::vector<XrGrabCommand> out;
    for (size_t h = 0; h < 2; ++h) {
        auto& s = hand_[h];
        if (s.target.valid()) {
            XrGrabCommand c = base(int(h), XrGrabOp::Release, {});
            c.target = s.target;
            out.push_back(c);
        }
        s = {};
    }
    return out;
}

XrGrabCommand XrGrabDriver::base(int h, XrGrabOp op, const XrPose& hp) const {
    XrGrabCommand c;
    c.rig = rig_;
    c.hand = std::uint8_t(h);
    c.op = op;
    c.handPosition = quantised(hp.position);
    return c;
}

} // namespace nemi::xr
