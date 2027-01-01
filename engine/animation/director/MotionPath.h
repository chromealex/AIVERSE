#pragma once
// Motion Director: a root trajectory for guided animation. Presentation/authoring data, float only (the result is an
// animation clip, never simulation state). The curve is in engine/fledge/motion_path.fdg.
//
// GPU-TWIN: exempt — editor authoring: one path per edit, at most kMaxPoints * kSamplesPerSegment arc samples;
// rebuilt only when the author moves a point. Bulk per-frame evaluation of a sequence gets its twin in stage G6.
#include "engine/animation/fledge/MotionDirector.h"
#include "../../render/Math3D.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace nemi::animation::director {

using render::float3;

enum class PathInterpolation : uint8_t { Linear, CatmullRom };

class MotionPath {
public:
    static constexpr size_t kMaxPoints = 1024;
    static constexpr int kSamplesPerSegment = 16;

    std::vector<float3> points;
    PathInterpolation interpolation = PathInterpolation::CatmullRom;
    bool closed = false;

    // Validates the points and builds the arc-length table. Returns false with a reason on bad input; on failure the
    // path keeps its previous table cleared, so sampling returns the first point.
    bool build(std::string* error = nullptr) {
        arc_.clear();
        auto fail = [&](const char* m) { if (error) *error = m; return false; };
        if (points.size() < 2) return fail("path needs at least two points");
        if (points.size() > kMaxPoints) return fail("path has too many points");
        for (auto p : points)
            if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z)) return fail("path point is not finite");
        arc_.resize(segments() * size_t(kSamplesPerSegment) + 1);
        if (!fledge::measureWay(way(), arc_)) { arc_.clear(); return fail("path has zero length"); }
        return true;
    }
    bool built() const { return !arc_.empty(); }
    size_t segments() const { return points.size() < 2 ? 0 : (closed ? points.size() : points.size() - 1); }
    float length() const { return arc_.empty() ? 0.f : arc_.back(); }

    // Position at global parameter u in [0, segments()] (segment index + local t).
    float3 positionAtParameter(float u) const { return fledge::wayPlace(way(), u); }
    float3 tangentAtParameter(float u) const { return fledge::wayDirection(way(), u); }
    // Arc-length parameterisation: distance is clamped to [0, length()].
    float parameterAtDistance(float distance) const { return fledge::wayAfter(way(), distance); }
    float3 positionAtDistance(float distance) const { return fledge::wayPlaceAfter(way(), distance); }
    float3 tangentAtDistance(float distance) const { return fledge::wayDirectionAfter(way(), distance); }
    const std::vector<float>& arcTable() const { return arc_; }
    fledge::MotionWay way() const { return {points, arc_, interpolation == PathInterpolation::CatmullRom, closed}; }

private:
    std::vector<float> arc_;
};

} // namespace nemi::animation::director
