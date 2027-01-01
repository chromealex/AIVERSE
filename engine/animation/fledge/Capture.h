// Capture of motion from video in Fledge: capture_track.fdg, capture_lift.fdg, capture_feet.fdg, capture_pose.fdg, capture_face.fdg and capture_picture.fdg say
// what each number is.
#pragma once
#include "engine/render/Animation.h"
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

// The structs of rules have the bytes of those in Fledge, where fields of a byte come last.
// The frames of a track in the memory of the engine, changed in place.
struct CaptureFrames {
    void* data;
    size_t count;
};
using CaptureMarks = std::span<uint8_t>; // one for each frame
using CaptureSeen = std::span<const uint8_t>;

struct CaptureCleanRules {
    float least = 0;
    int32_t gap = 0;
    float factor = 0, floor = 0, window = 0, cutoff = 0, speed = 0, change = 0, metre = 1, rate = 30;
    bool reject = false, fill = false, smooth = false, live = false, even = false;
};
void cleanCapture(CaptureFrames f, const CaptureCleanRules& r, std::span<float, 2> shaking, std::span<float> bones, std::span<int32_t, 3> counts);
void smoothCapture(CaptureFrames f, const CaptureCleanRules& r);
void followCapture(void* states, CaptureFrames f, float seconds, const CaptureCleanRules& r); // one frame
void captureBones(CaptureFrames f, float least, std::span<float> to);
void evenCapture(CaptureFrames f, std::span<const float> bones, float least);

struct CaptureLiftRules {
    float least = 0, height = 0, angle = 0, focal = 0;
    int32_t window = 0, wide = 0, high = 0;
    bool depth = false, measure = false;
};
void usualBones(float height, std::span<float> to);
float captureScale(CaptureFrames f, std::span<const float> bones, float least, float slack); // of the first frame
std::string liftCapture(CaptureFrames f, const CaptureLiftRules& r, std::span<const float> known, std::span<float, 3> told);

struct CaptureFeetRules {
    float low = 0, high = 0, slow = 0, fast = 0;
    int32_t frames = 0;
    float ankle = 0, ease = 0, least = 0;
};
int captureGround(CaptureFrames f, const CaptureFeetRules& r, std::span<float, 4> to);
void captureStands(CaptureFrames f, const CaptureFeetRules& r, bool byHips, CaptureMarks left, CaptureMarks right);
float captureSlide(CaptureFrames f, CaptureSeen left, CaptureSeen right);
void captureReach(std::span<render::float3, 3> leg, render::float3 target);
void captureHolds(CaptureFrames f, CaptureSeen left, CaptureSeen right, float ease, std::span<float> to);
void holdCapture(CaptureFrames f, CaptureSeen left, CaptureSeen right, const CaptureFeetRules& r);
enum CaptureFeetWish { CaptureHeld = 1, CaptureLevel = 2, CaptureByHips = 4 };
void captureFeet(CaptureFrames f, const CaptureFeetRules& r, int wish, CaptureMarks left, CaptureMarks right, std::span<float, 7> plane, std::span<int32_t, 3> counts);

struct CaptureSkeletonRow {
    const render::Pose& rest;
    std::span<const int> parents, order, nodes;
    std::span<render::mat4> world;
    std::span<render::quat> turns, body;
};
std::string captureRoles(const std::vector<std::string>& names, std::span<const int> parents, const std::vector<std::string>& wanted, std::span<int> nodes);
bool captureRest(const CaptureSkeletonRow& s, float& leg);
void solveCapture(const CaptureSkeletonRow& s, CaptureFrames f, float scale, float least, render::float3 origin, int way, std::span<render::quat> to);
float captureLeg(CaptureFrames f, float least);
void captureFindFingers(const std::vector<std::string>& names, std::span<const int> firsts, std::span<const int> children, int hand, std::span<int> to);
void captureFingers(render::Pose& pose, std::span<const int> parents, std::span<const int> order, std::span<const render::mat4> rest, std::span<const int, 2> hands,
                    std::span<const int, 30> chains, std::span<const int, 2> seen, std::span<const float> points);
void captureFingerRows(std::span<const int> parents, std::span<const render::mat4> rest, std::span<const int, 2> hands, std::span<const int, 30> chains,
                       std::span<std::array<float, 4>, 128> to);
bool captureUsable(std::span<const float> points, int side, float least);

void captureFace(std::span<const float> points, CaptureSeen seen, std::span<float> to);
void captureFaceMeasure(std::span<const float> points, std::span<float, 7> to);
void captureFaceStill(std::span<const float> measures, std::span<float, 5> to);
void captureFaceChannels(std::span<const float, 7> measures, std::span<const float, 5> still, std::span<float> to);
void captureFaceSmooth(std::span<float> frames, float half);
void captureFaceSample(std::span<const float> frames, float now, std::span<float> to);

struct CapturePicture {
    std::span<const uint32_t> pixels;
    int wide = 0, high = 0, turn = 0;
};
void captureCrop(const CapturePicture& p, std::span<const float, 4> part, int wide, int high, std::span<const float, 3> mean, std::span<const float, 3> spread, bool blueFirst,
                 std::span<float> to);
float captureColour(const CapturePicture& p, float x, float y, int which);
void captureMaps(std::span<const float> maps, int many, int high, int wide, int netWide, int netHigh, std::span<float> to);
void captureLines(std::span<const float> columns, std::span<const float> rows, int many, int wide, int high, float ratio, std::span<float> to);
void captureFit(std::span<float, 4> part, float shape, float more);
void captureAround(std::span<const float> points, std::span<const float> sure, float least, int fewest, float shape, float more, std::span<float, 4> to);

} // namespace nemi::fledge
