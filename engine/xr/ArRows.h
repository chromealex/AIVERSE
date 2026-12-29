#pragma once
// The planes, poses and light of engine/xr/ArSession.h as the rows that engine/fledge/ar.fdg works on. Only for .cpp files of engine/xr.
#include "engine/fledge/Call.h"
#include "engine/xr/ArSession.h"

#include <algorithm>
#include <cstddef>

namespace nemi::xr::rows {

namespace fc = fledge::detail;

static_assert(sizeof(XrPose) == sizeof(XrStand) && offsetof(XrPose, valid) == offsetof(XrStand, valid));
static_assert(sizeof(ArVec2) == 2 * sizeof(float));
static_assert(sizeof(ArUvTransform) == sizeof(ArMap));
static_assert(sizeof(ArFov) == sizeof(ArSight));

inline XrStand stand(const XrPose& p) { return fc::value(p); }
inline XrPose pose(const XrStand& p) { return fc::value(p); }

inline fl_arr_f32 numbers(const std::vector<ArVec2>& points) {
    return {const_cast<float*>(reinterpret_cast<const float*>(points.data())), int64_t(points.size() * 2)};
}

inline ArGlow glow(const ArLightEstimate& l) {
    return {l.intensity, l.colour[0], l.colour[1], l.colour[2], l.mainDirection.x, l.mainDirection.y, l.mainDirection.z, l.valid};
}
inline ArLightEstimate light(const ArGlow& l) {
    return {l.valid, l.power, {l.red, l.green, l.blue}, {l.x, l.y, l.z}};
}

// Planes with their outlines in one row.
struct Sheets {
    std::vector<ArSheet> list;
    std::vector<ArVec2> points;

    void clear() {
        list.clear();
        points.clear();
    }
    void add(const ArPlaneState& p) {
        list.push_back({p.id, p.subsumedBy, stand(p.pose), p.extentX, p.extentZ, int32_t(p.kind), int32_t(p.tracking),
                        int32_t(points.size()), int32_t(p.polygon.size())});
        const std::size_t at = points.size();
        points.resize(at + p.polygon.size());
        std::copy(p.polygon.begin(), p.polygon.end(), points.begin() + std::ptrdiff_t(at));
    }
};

inline ArPlaneState plane(const ArSheet& s, const ArVec2* points) {
    ArPlaneState p;
    p.id = s.id;
    p.kind = ArPlaneKind(s.sort);
    p.pose = pose(s.at);
    p.extentX = s.wide;
    p.extentZ = s.deep;
    p.polygon.assign(points + s.first, points + s.first + s.count);
    p.tracking = ArTracking(s.seen);
    p.subsumedBy = s.into;
    return p;
}

} // namespace nemi::xr::rows
