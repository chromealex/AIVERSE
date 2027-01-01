#pragma once
// MIMIC (video mocap) — ground, foot contacts, root trajectory and foot locking on a world capture track.
//
//   fitGround      robust plane through the lowest foot point of every frame (handles a tilted camera); alignToGround
//                  turns the track so the ground is Y = 0 with +Y up.
//   detectContacts per foot: height above ground + horizontal speed with hysteresis and a minimum duration.
//   reconstructRoot for hip-centred estimators (MediaPipe world landmarks, RTMW3D): the body moves so that planted
//                  feet stay still; flight phases keep the last velocity.
//   lockFeet       during a contact the ankle/heel/toe are pinned to the contact's mean position (eased in and out)
//                  and the knee is re-solved with a two-bone IK that keeps thigh and shin lengths; nothing goes
//                  below the ground.
// Every step but the contact hysteresis is per frame (the hysteresis is a second, sequential pass per foot), which is
// the layout of the GPU twin (GpuCapture.h footLock, tolerance). Presentation data only.
// GPU-TWIN: exempt — fitGround / detectContacts / reconstructRoot / footLockTargets: one robust fit over one point
// per frame, hysteresis runs and root integration are sequential in time and tiny (catalog animation.capture_contacts).
#include "engine/animation/capture/TrackCleanup.h"

namespace nemi::animation::capture {

struct ContactSettings {
    float heightOn = 0.05f, heightOff = 0.08f;   // metres above ground (lowest of heel / toe / ankle - ankleHeight)
    float speedOn = 0.35f, speedOff = 0.7f;      // horizontal metres per second
    int minFrames = 3;                           // shorter contacts / gaps are removed
    float ankleHeight = 0.08f;                   // used when a foot has no heel or toe point
    float blendSeconds = 0.08f;                  // foot-lock ease in / out
    float minConfidence = 0.3f;
};

struct GroundPlane {
    bool ok = false;
    float3 normal{0, 1, 0};
    float height = 0;                // plane: dot(normal, p) = height
    int inliers = 0;
};

struct FootContacts {
    std::vector<uint8_t> left, right;          // 1 = planted
    std::vector<uint8_t>& side(int s) { return s ? right : left; }
    const std::vector<uint8_t>& side(int s) const { return s ? right : left; }
};

struct FootReport {
    GroundPlane ground;
    FootContacts contacts;
    int contactSegments = 0;
    float slideBefore = 0, slideAfter = 0;     // mean horizontal foot speed while planted, m/s
    float penetrationAfter = 0;                // deepest foot point below ground after locking, metres
    bool lockReverted = false;                 // locking would have increased slide; the unlocked frames were kept
};

inline fledge::CaptureFeetRules feetRules(const ContactSettings& s) {
    return {s.heightOn, s.heightOff, s.speedOn, s.speedOff, s.minFrames, s.ankleHeight, s.blendSeconds, s.minConfidence};
}

// Plane through the lowest foot point of each frame, refit three times without points more than 3 cm above it.
inline GroundPlane fitGround(const CaptureTrack& t, const ContactSettings& cs = {}) {
    std::array<float, 4> plane{};
    const int n = fledge::captureGround(framesOf(t), feetRules(cs), plane);
    if (n < 0) return {};
    return {true, {plane[0], plane[1], plane[2]}, plane[3], n};
}

// Contacts on a ground-aligned track (ground Y = 0). Speeds are horizontal, from central differences.
inline FootContacts detectContacts(const CaptureTrack& t, const ContactSettings& cs = {}, bool hipCentred = false) {
    FootContacts c;
    c.left.assign(t.frames.size(), 0); c.right.assign(t.frames.size(), 0);
    fledge::captureStands(framesOf(t), feetRules(cs), hipCentred, c.left, c.right);
    return c;
}

// Contacts of a hip-centred track, where foot speeds are relative to the moving pelvis. The lower foot is planted
// when it is near the ground; the other foot too when it is near the ground and moves with the planted one (both
// planted feet share the pelvis' reverse velocity). Running flight (both feet high) gives no contact.
inline FootContacts detectContactsHipCentred(const CaptureTrack& t, const ContactSettings& cs = {}) { return detectContacts(t, cs, true); }

inline float footSlide(const CaptureTrack& t, const FootContacts& c) { return fledge::captureSlide(framesOf(t), c.left, c.right); }

// Two-bone IK in capture space: moves the knee so hip→knee→ankle reaches `target` with the original lengths.
inline void captureTwoBoneIK(float3 hip, float3& knee, float3& ankle, float3 target) {
    std::array<float3, 3> leg{hip, knee, ankle};
    fledge::captureReach(leg, target);
    knee = leg[1]; ankle = leg[2];
}

// Pins planted feet (eased) and keeps every foot point above the ground. Track must be ground-aligned.
inline void lockFeet(CaptureTrack& t, const FootContacts& c, const ContactSettings& cs = {}) { fledge::holdCapture(framesOf(t), c.left, c.right, feetRules(cs)); }

struct FootSettings {
    ContactSettings contacts{};
    bool alignGround = true;
    bool hipCentred = false;         // estimator reports joints relative to the pelvis (no global translation)
    bool lock = true;
};

// Ground → contacts → (root) → contacts again on the moving track → foot lock.
inline FootReport processFeet(CaptureTrack& t, const FootSettings& s = {}) {
    FootReport r;
    if (t.space != CaptureSpace::World || t.frames.size() < 3) return r;
    r.contacts.left.assign(t.frames.size(), 0); r.contacts.right.assign(t.frames.size(), 0);
    std::array<float, 7> plane{};
    std::array<int32_t, 3> counts{};
    fledge::captureFeet(framesOf(t), feetRules(s.contacts), (s.lock ? fledge::CaptureHeld : 0) | (s.alignGround ? fledge::CaptureLevel : 0) | (s.hipCentred ? fledge::CaptureByHips : 0),
                        r.contacts.left, r.contacts.right, plane, counts);
    if (counts[0] >= 0) r.ground = {true, {plane[0], plane[1], plane[2]}, plane[3], counts[0]};
    r.slideBefore = plane[4]; r.slideAfter = plane[5]; r.penetrationAfter = plane[6];
    r.contactSegments = counts[1]; r.lockReverted = counts[2] != 0;
    return r;
}

} // namespace nemi::animation::capture
