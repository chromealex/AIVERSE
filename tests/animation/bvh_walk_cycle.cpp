// MotionWeave: render::retargetBvhWalkCycle on a synthetic capture (no third-party data).
// The source walks along +X in a T-pose rig; the target is the relaxed-arm procedural humanoid
// facing +Z. Checks: the gait cycle is found, the clip loops, root travel follows the target's
// forward axis, the rest-pose alignment brings T-pose-relative arm motion onto hanging arms,
// the lowest foot stays on the bind ground, and the root speed matches the captured stride.
// Posture levelling: a capture that leans and looks up (relative to its rest frame) is brought to the
// requested trunk lean and a level gaze, keeping its per-frame motion.
#include "HumanoidLocomotionFixture.h"
#include "engine/render/BvhWalkCycle.h"
#include "engine/render/WalkLoopQuality.h"
#include "../AlwaysCheck.h"
#include <cmath>
#include <cstdio>
#include <sstream>

using namespace aiverse;
using namespace aiverse::render;

namespace {
std::string syntheticBvh(float period, float seconds, float fps, float headX = 0, float backX = 0, float growth = 0) {
    std::ostringstream s;
    s << "HIERARCHY\nROOT Hips\n{\n OFFSET 0 0 0\n CHANNELS 6 Xposition Yposition Zposition Zrotation Yrotation Xrotation\n";
    const auto leg = [&](const char* side, float x) {
        s << " JOINT " << side << "UpLeg\n {\n  OFFSET " << x << " -5 0\n  CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "  JOINT " << side << "Leg\n  {\n   OFFSET 0 -40 0\n   CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "   JOINT " << side << "Foot\n   {\n    OFFSET 0 -40 0\n    CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "    JOINT " << side << "ToeBase\n    {\n     OFFSET 0 -4 12\n     CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "     End Site\n     {\n      OFFSET 0 0 3\n     }\n    }\n   }\n  }\n }\n";
    };
    leg("Left", 9); leg("Right", -9);
    s << " JOINT LowerBack\n {\n  OFFSET 0 8 0\n  CHANNELS 3 Zrotation Yrotation Xrotation\n"
      << "  JOINT Spine1\n  {\n   OFFSET 0 30 0\n   CHANNELS 3 Zrotation Yrotation Xrotation\n"
      << "   JOINT Neck\n   {\n    OFFSET 0 14 0\n    CHANNELS 3 Zrotation Yrotation Xrotation\n"
      << "    JOINT Head\n    {\n     OFFSET 0 9 0\n     CHANNELS 3 Zrotation Yrotation Xrotation\n"
      << "     End Site\n     {\n      OFFSET 0 10 0\n     }\n    }\n   }\n";
    const auto arm = [&](const char* side, float x) {
        s << "   JOINT " << side << "Arm\n   {\n    OFFSET " << x * 14 << " 10 0\n    CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "    JOINT " << side << "ForeArm\n    {\n     OFFSET " << x * 26 << " 0 0\n     CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "     JOINT " << side << "Hand\n     {\n      OFFSET " << x * 24 << " 0 0\n      CHANNELS 3 Zrotation Yrotation Xrotation\n"
          << "      End Site\n      {\n       OFFSET " << x * 8 << " 0 0\n      }\n     }\n    }\n   }\n";
    };
    arm("Left", 1); arm("Right", -1);
    s << "  }\n }\n}\n";
    const int frames = int(seconds * fps) + 1;
    s << "MOTION\nFrames: " << frames + 1 << "\nFrame Time: " << 1.f / fps << "\n";
    // Channel order: Hips(6) LUp LLeg LFoot LToe RUp RLeg RFoot RToe LowerBack Spine1 Neck Head LArm LFore LHand RArm RFore RHand.
    const auto frame = [&](bool rest, float t) {
        std::vector<float> v(6 + 18 * 3, 0.f);
        if (!rest) {
            const float w = 6.28318530718f / period;
            v[0] = 110.f * t;                                   // walks along +X ...
            v[1] = 84.f + 1.5f * std::cos(2 * w * t);
            v[4] = 90.f;                                        // ... facing +X (Y rotation)
            const auto set = [&](int joint, float z, float y, float x) { v[size_t(6 + joint * 3)] = z; v[size_t(7 + joint * 3)] = y; v[size_t(8 + joint * 3)] = x; };
            const float sw = std::sin(w * t) * (1.f + growth * t);   // growth: a non-periodic capture
            set(0, 0, 0, -22 * sw); set(1, 0, 0, 12 + 12 * std::max(0.f, std::sin(w * t + 1.2f)));
            set(4, 0, 0, 22 * sw);  set(5, 0, 0, 12 + 12 * std::max(0.f, -std::sin(w * t + 1.2f)));
            set(8, 0, 0, backX); set(11, 0, 0, headX);          // optional trunk lean / head tilt (posture levelling)
            set(12, -78, 0, 0); set(13, 0, -12, 0);              // left arm down from T, small elbow bend
            set(15, 78, 0, 0);  set(16, 0, 12, 0);
        }
        for (size_t i = 0; i < v.size(); ++i) s << (i ? " " : "") << v[i];
        s << "\n";
    };
    frame(true, 0);
    for (int f = 0; f < frames; ++f) frame(false, float(f) / fps);
    return s.str();
}
} // namespace

int main() {
    motionweave_fixture::HumanoidBones b;
    Model model = motionweave_fixture::makeHumanoidSkeleton(&b);
    model.finalize();
    const BvhMotion motion = parseBvhMotion(syntheticBvh(1.0f, 3.2f, 60.f));
    AIVERSE_TEST_CHECK(motion.frames.size() > 100);
    std::vector<BvhRetargetBone> bones;
    const auto add = [&](const char* s, int t, const char* aim = "", int ta = -1) {
        BvhRetargetBone bone; bone.source = s; bone.target = t; bone.sourceAim = aim; bone.targetAim = ta; bones.push_back(bone);
    };
    {
        BvhRetargetBone hips; hips.source = "Hips"; hips.target = b.hips; hips.sourceAim = "Spine1"; hips.targetAim = b.upperChest;
        hips.sourceSideL = "LeftUpLeg"; hips.sourceSideR = "RightUpLeg"; hips.targetSideL = b.thigh[0]; hips.targetSideR = b.thigh[1];
        bones.push_back(hips);
    }
    add("LowerBack", b.spine, "Spine1", b.upperChest);
    add("Spine1", b.upperChest, "Neck", b.neck);
    add("Neck", b.neck, "Head", b.head);
    add("Head", b.head);
    const char* sides[2] = {"Left", "Right"};
    for (int s = 0; s < 2; ++s) {
        const std::string p = sides[s];
        add((p + "UpLeg").c_str(), b.thigh[s], (p + "Leg").c_str(), b.shin[s]);
        add((p + "Leg").c_str(), b.shin[s], (p + "Foot").c_str(), b.foot[s]);
        add((p + "Foot").c_str(), b.foot[s], (p + "ToeBase").c_str(), b.toe[s]);
        add((p + "Arm").c_str(), b.upperArm[s], (p + "ForeArm").c_str(), b.foreArm[s]);
        add((p + "ForeArm").c_str(), b.foreArm[s], (p + "Hand").c_str(), b.hand[s]);
    }
    std::array<BvhWalkLeg, 2> legs{BvhWalkLeg{b.thigh[0], b.shin[0], b.foot[0], b.toe[0], "LeftFoot", "LeftToeBase"},
                                   BvhWalkLeg{b.thigh[1], b.shin[1], b.foot[1], b.toe[1], "RightFoot", "RightToeBase"}};
    const BvhWalkCycle cycle = retargetBvhWalkCycle(motion, model, b.root, b.hips, bones, legs);
    // One gait period (1 s), frames after the rest pose.
    AIVERSE_TEST_CHECK(std::fabs(cycle.clip.duration - 1.0f) < 0.05f);
    AIVERSE_TEST_CHECK(cycle.firstFrame >= 1 && cycle.lastFrame > cycle.firstFrame);
    AIVERSE_TEST_CHECK(cycle.mappedBones == int(bones.size()));
    // Stride: 110 source units/s over 1 s, scaled by leg lengths (target 0.84 / source 80).
    AIVERSE_TEST_CHECK(std::fabs(cycle.strideLength - 110.f * cycle.clip.duration * 0.84f / 80.f) < 0.03f);
    AIVERSE_TEST_CHECK(std::fabs(cycle.speed - cycle.strideLength / cycle.clip.duration) < 1e-4f);
    // Loop: every rotation key at the end equals the start; root travel = stride along +Z.
    for (const auto& c : cycle.clip.channels) {
        AIVERSE_TEST_CHECK(c.times.size() >= 2 && c.values.size() == c.times.size() * c.comps);
        const size_t last = c.values.size() - c.comps;
        if (c.path == AnimChannel::Rotation) {
            const quat a{c.values[0], c.values[1], c.values[2], c.values[3]};
            const quat z{c.values[last], c.values[last + 1], c.values[last + 2], c.values[last + 3]};
            AIVERSE_TEST_CHECK(std::fabs(dot(a, z)) > 0.9995f);
        } else if (c.node == b.root) {
            AIVERSE_TEST_CHECK(std::fabs(c.values[last + 2] - c.values[2] - cycle.strideLength) < 1e-3f);
            AIVERSE_TEST_CHECK(std::fabs(c.values[last] - c.values[0]) < 1e-3f);
        }
    }
    // Pose checks over the cycle.
    Pose bind; bindPose(model, bind);
    std::vector<mat4> bindWorld; worldMatrices(model, bind, bindWorld);
    float lowestError = 0, armDown = 1, forwardKnee = 0;
    for (int k = 0; k < 30; ++k) {
        Pose p = bind;
        sampleClip(cycle.clip, cycle.clip.duration * float(k) / 30.f, p);
        std::vector<mat4> w; worldMatrices(model, p, w);
        float low = 1e30f;
        for (int s = 0; s < 2; ++s) {
            low = std::min(low, w[size_t(b.foot[s])].transformPoint({}).y - bindWorld[size_t(b.foot[s])].transformPoint({}).y);
            low = std::min(low, w[size_t(b.toe[s])].transformPoint({}).y - bindWorld[size_t(b.toe[s])].transformPoint({}).y);
            // The source arm hangs 78 degrees down from its T-pose: the target arm (hanging in its bind)
            // must hang too, not be raised by the T/relaxed rest difference.
            const float3 arm = normalize(w[size_t(b.foreArm[s])].transformPoint({}) - w[size_t(b.upperArm[s])].transformPoint({}));
            armDown = std::min(armDown, -arm.y);
            // Knees bend forward (+Z, the target's facing), never sideways.
            const float3 hip = w[size_t(b.thigh[s])].transformPoint({}), knee = w[size_t(b.shin[s])].transformPoint({});
            const float3 ankle = w[size_t(b.foot[s])].transformPoint({});
            const float3 mid = (hip + ankle) * 0.5f;
            forwardKnee = std::max(forwardKnee, knee.z - mid.z);
            AIVERSE_TEST_CHECK(std::fabs(knee.x - mid.x) < 0.03f);
        }
        lowestError = std::max(lowestError, std::fabs(low));
    }
    AIVERSE_TEST_CHECK(lowestError < 0.02f);
    AIVERSE_TEST_CHECK(armDown > 0.9f);
    AIVERSE_TEST_CHECK(forwardKnee > 0.01f);
    // Posture levelling: the capture leans its back 14 degrees and tilts its head 25 degrees.
    {
        const BvhMotion tilted = parseBvhMotion(syntheticBvh(1.0f, 3.2f, 60.f, -25.f, 14.f));
        const auto gaze = [&](const AnimClip& clip, float& lo, float& hi, float& lean) {
            lo = 1e9f; hi = -1e9f; lean = 0;
            const quat hb = rotationOf(bindWorld[size_t(b.head)]), cb = rotationOf(bindWorld[size_t(b.upperChest)]);
            for (int k = 0; k < 30; ++k) {
                Pose p = bind; sampleClip(clip, clip.duration * float(k) / 30.f, p);
                std::vector<mat4> w; worldMatrices(model, p, w);
                const float3 f = (rotationOf(w[size_t(b.head)]) * quat{-hb.x, -hb.y, -hb.z, hb.w}).rotate({0, 0, 1});
                const float g = std::atan2(f.y, std::sqrt(f.x * f.x + f.z * f.z)) * 57.2958f;
                lo = std::min(lo, g); hi = std::max(hi, g);
                const float3 u = (rotationOf(w[size_t(b.upperChest)]) * quat{-cb.x, -cb.y, -cb.z, cb.w}).rotate({0, 1, 0});
                lean += std::atan2(u.z, u.y) * 57.2958f / 30.f;
            }
        };
        float lo, hi, lean;
        const BvhWalkCycle raw = retargetBvhWalkCycle(tilted, model, b.root, b.hips, bones, legs);
        gaze(raw.clip, lo, hi, lean);
        // Unlevelled, the capture's posture arrives as is: trunk 14 degrees forward, gaze 25 - 14 = 11 up.
        AIVERSE_TEST_CHECK(lean > 12.f && lo > 8.f);
        BvhWalkCycleOptions options;
        options.trunkBase = b.spine; options.trunkTop = b.upperChest; options.neckBase = b.neck; options.head = b.head;
        const BvhWalkCycle level = retargetBvhWalkCycle(tilted, model, b.root, b.hips, bones, legs, options);
        gaze(level.clip, lo, hi, lean);
        std::fprintf(stderr, "levelled gaze %.1f..%.1f lean %.1f (corrections %.1f / %.1f)\n", lo, hi, lean, level.trunkLeanCorrection, level.gazeCorrection);
        AIVERSE_TEST_CHECK(lo > -3.f && hi < 3.f);                           // gaze level over the whole cycle
        AIVERSE_TEST_CHECK(std::fabs(lean - options.trunkLeanDegrees) < 2.f);
        AIVERSE_TEST_CHECK(std::fabs(level.gazePitchMin - lo) < 1.5f && std::fabs(level.gazePitchMax - hi) < 1.5f);
        AIVERSE_TEST_CHECK(std::fabs(level.strideLength - raw.strideLength) < 1e-3f);   // legs and travel untouched
    }
    // Stance data: each leg planted for part of the cycle and swinging for another; cyclic.
    for (int s = 0; s < 2; ++s) {
        const auto& w = cycle.stance[size_t(s)];
        AIVERSE_TEST_CHECK(w.size() == size_t(cycle.lastFrame - cycle.firstFrame + 1));
        AIVERSE_TEST_CHECK(std::fabs(w.front() - w.back()) < 1e-6f);
        float lo = 1, hi = 0;
        for (float v : w) { lo = std::min(lo, v); hi = std::max(hi, v); }
        AIVERSE_TEST_CHECK(lo < 0.05f && hi > 0.5f);
        AIVERSE_TEST_CHECK(std::fabs(bvhWalkStanceAt(cycle, s, cycle.clip.duration) - w.front()) < 1e-4f);
    }
    AIVERSE_TEST_CHECK(cycle.cycles == 1 && std::fabs(cycle.keyTime - 1.f / 60.f) < 1e-6f);
    // Two gait cycles per loop: twice the duration and stride, same speed, still a closed loop, and each
    // leg planted twice as often.
    {
        BvhWalkCycleOptions two; two.cycles = 2;
        const BvhWalkCycle loop2 = retargetBvhWalkCycle(motion, model, b.root, b.hips, bones, legs, two);
        AIVERSE_TEST_CHECK(loop2.cycles == 2 && std::fabs(loop2.clip.duration - 2.0f) < 0.06f);
        AIVERSE_TEST_CHECK(std::fabs(loop2.speed - cycle.speed) < 0.03f * cycle.speed);
        AIVERSE_TEST_CHECK(std::fabs(loop2.strideLength - 2.f * cycle.strideLength) < 0.06f * cycle.strideLength);
        for (const auto& c : loop2.clip.channels)
            if (c.path == AnimChannel::Rotation) {
                const size_t last = c.values.size() - 4;
                const quat a{c.values[0], c.values[1], c.values[2], c.values[3]};
                const quat z{c.values[last], c.values[last + 1], c.values[last + 2], c.values[last + 3]};
                AIVERSE_TEST_CHECK(std::fabs(dot(a, z)) > 0.9995f);
            }
        const auto rises = [](const std::vector<float>& w) {   // planted onsets in one loop (cyclic)
            int n = 0;
            for (size_t k = 1; k < w.size(); ++k) n += w[k - 1] < 0.5f && w[k] >= 0.5f;
            return n;
        };
        for (int s = 0; s < 2; ++s) {
            AIVERSE_TEST_CHECK(rises(cycle.stance[size_t(s)]) >= 1);
            AIVERSE_TEST_CHECK(rises(loop2.stance[size_t(s)]) == 2 * rises(cycle.stance[size_t(s)]));
        }
        // A capture shorter than the requested loop is rejected (the caller falls back to fewer cycles).
        BvhWalkCycleOptions four; four.cycles = 4;
        bool shortRejected = false;
        try { (void)retargetBvhWalkCycle(motion, model, b.root, b.hips, bones, legs, four); } catch (const std::invalid_argument&) { shortRejected = true; }
        AIVERSE_TEST_CHECK(shortRejected);
    }
    // Run-time stance lock: the clip played along a curve (the placement turns 1.2 rad/s about the
    // walker, the path carries the travel). Without the lock a planted ankle skates sideways; with it the
    // planted ankle stays within the capped offset of its anchor and the swing leg is untouched.
    {
        const float turnRate = 1.2f, fps = 60.f;
        const float speed = cycle.speed;
        const auto placement = [&](float t) {   // circle of radius speed / turnRate; root travel removed
            const float a = turnRate * t, r = speed / turnRate;
            return mat4::translate({r * (1 - std::cos(a)), 0, r * std::sin(a)}) * mat4::rotateY(a);
        };
        float skateFree = 0, skateLocked = 0, maxCorrection = 0;
        BvhWalkStanceLock lock;
        std::array<float3, 2> lastFree{}, lastLocked{};
        int planted = 0;
        for (int f = 0; f < int(3 * fps); ++f) {
            const float t = float(f) / fps, ct = std::fmod(t, cycle.clip.duration);
            Pose p = bind; sampleClip(cycle.clip, ct, p);
            p[size_t(b.root)].t = bind[size_t(b.root)].t;   // the path carries the travel
            const mat4 place = placement(t);
            std::vector<mat4> w; worldMatrices(model, p, w);
            std::array<float3, 2> freeAnkle{};
            for (int s = 0; s < 2; ++s) freeAnkle[size_t(s)] = place.transformPoint(w[size_t(b.foot[s])].transformPoint({}));
            const std::array<float, 2> weight{bvhWalkStanceAt(cycle, 0, ct), bvhWalkStanceAt(cycle, 1, ct)};
            maxCorrection = std::max(maxCorrection, lock.apply(model, p, place, legs, weight));
            worldMatrices(model, p, w);
            for (int s = 0; s < 2; ++s) {
                const float3 locked = place.transformPoint(w[size_t(b.foot[s])].transformPoint({}));
                if (f > 0 && weight[size_t(s)] > 0.5f) {
                    float3 a = freeAnkle[size_t(s)] - lastFree[size_t(s)], c = locked - lastLocked[size_t(s)];
                    a.y = c.y = 0;
                    skateFree += length(a); skateLocked += length(c); ++planted;
                }
                if (weight[size_t(s)] < 0.01f) {   // swing: the lock leaves the leg as sampled
                    AIVERSE_TEST_CHECK(length(locked - freeAnkle[size_t(s)]) < 1e-4f);
                }
                lastFree[size_t(s)] = freeAnkle[size_t(s)]; lastLocked[size_t(s)] = locked;
            }
        }
        std::fprintf(stderr, "stance lock on a curve: planted samples %d, skate free %.4f locked %.4f, max correction %.4f\n",
                     planted, skateFree, skateLocked, maxCorrection);
        AIVERSE_TEST_CHECK(planted > 8);
        AIVERSE_TEST_CHECK(skateFree > 0.02f);
        AIVERSE_TEST_CHECK(skateLocked < 0.75f * skateFree);   // the straight synthetic stance leg cannot reach every anchor
        AIVERSE_TEST_CHECK(maxCorrection <= lock.maxOffset + 1e-4f);
    }
    // Loop quality (render::measureWalkLoop) and the toe pivot: the toe point is the rig's ball joint, it
    // has its own cyclic stance weights, the loop closes (C0) and the toe lock never skates more than the
    // ankle-only lock.
    {
        for (int s = 0; s < 2; ++s) {
            AIVERSE_TEST_CHECK(cycle.toeNode[size_t(s)] == b.toe[s]);
            const auto& t = cycle.toeStance[size_t(s)];
            AIVERSE_TEST_CHECK(t.size() == cycle.stance[size_t(s)].size() && std::fabs(t.front() - t.back()) < 1e-6f);
        }
        const auto measure = [&](const BvhWalkCycle& c) {
            WalkLoopQualityOptions o; o.toeNode = c.toeNode; o.toeLocal = c.toeLocal;
            return measureWalkLoop(model, c.clip, legs, c.stance, c.keyTime, o);
        };
        const WalkLoopQuality q = measure(cycle);
        AIVERSE_TEST_CHECK(q.keys == cycle.lastFrame - cycle.firstFrame);
        AIVERSE_TEST_CHECK(q.seamGap < 1e-3f);
        AIVERSE_TEST_CHECK(std::fabs(length(q.stride) - cycle.strideLength) < 1e-3f && q.stride.z > 0);
        for (int s = 0; s < 2; ++s) AIVERSE_TEST_CHECK(q.legs[size_t(s)].plants >= 1);
        BvhWalkCycleOptions ankleOnly; ankleOnly.lockToes = false;
        const WalkLoopQuality qa = measure(retargetBvhWalkCycle(motion, model, b.root, b.hips, bones, legs, ankleOnly));
        const float skate = q.legs[0].skateDistance + q.legs[1].skateDistance, skateAnkle = qa.legs[0].skateDistance + qa.legs[1].skateDistance;
        std::fprintf(stderr, "toe pivot: skate %.4f (ankle-only %.4f), seam ratio %.2f\n", skate, skateAnkle, q.seamRatio);
        AIVERSE_TEST_CHECK(skate <= skateAnkle * 1.05f + 1e-3f);
    }
    // Seam cross-fade: a capture whose swing grows over time never repeats exactly, so the linear
    // closure leaves a velocity jump at the loop point; blending the end into the frames that lead into
    // the loop start removes it (velocity at the seam within the clip's own step-to-step variation).
    {
        const BvhMotion growing = parseBvhMotion(syntheticBvh(1.0f, 4.0f, 60.f, 0.f, 0.f, 0.15f));
        const auto seam = [&](float blend, int& keys) {
            BvhWalkCycleOptions o; o.loopBlendSeconds = blend;
            const BvhWalkCycle c = retargetBvhWalkCycle(growing, model, b.root, b.hips, bones, legs, o);
            keys = c.seamBlendKeys;
            for (const auto& ch : c.clip.channels)
                if (ch.path == AnimChannel::Rotation) {   // still a closed loop
                    const size_t last = ch.values.size() - 4;
                    AIVERSE_TEST_CHECK(std::fabs(dot(quat{ch.values[0], ch.values[1], ch.values[2], ch.values[3]},
                                                     quat{ch.values[last], ch.values[last + 1], ch.values[last + 2], ch.values[last + 3]})) > 0.9995f);
                }
            return measureWalkLoop(model, c.clip, legs, c.stance, c.keyTime);
        };
        int linearKeys = -1, blendKeys = -1;
        const WalkLoopQuality linear = seam(0.f, linearKeys), blended = seam(0.25f, blendKeys);
        std::fprintf(stderr, "seam: linear jump %.4f (ratio %.2f), blended jump %.4f (ratio %.2f, %d keys)\n",
                     linear.seamJump, linear.seamRatio, blended.seamJump, blended.seamRatio, blendKeys);
        AIVERSE_TEST_CHECK(linearKeys == 0 && blendKeys == 15);
        AIVERSE_TEST_CHECK(blended.seamGap < 1e-3f);
        AIVERSE_TEST_CHECK(blended.seamJump < linear.seamJump);
        AIVERSE_TEST_CHECK(blended.seamRatio < 2.f);
    }
    // Malformed input is rejected, not guessed.
    bool rejected = false;
    try { (void)retargetBvhWalkCycle(motion, model, b.root, -1, bones, legs); } catch (const std::invalid_argument&) { rejected = true; }
    AIVERSE_TEST_CHECK(rejected);
    return 0;
}
