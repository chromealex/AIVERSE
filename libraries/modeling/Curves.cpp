// Stage M9: curves and curve-driven geometry (docs/modeling.md "Curves").
// This file reads and checks the descriptions; engine/fledge/curves.fdg makes the points and the surfaces.
// sampleCurve turns a curve description (point list, centripetal Catmull-Rom, cubic Bezier, circle, rounded
// rectangle, rounded polyline corners, arclength resampling) into points; sweepGeometry, loftGeometry and
// latheGeometry build surfaces on a (ring x profile) grid with caps, twist, scale, UVs along arclength and optional
// smooth normals. The `extrude`, `sweep` and `lathe` geometry kinds route here; plain point lists keep their meaning.
//
// GPU-TWIN: exempt — authoring-time construction from a bounded description (at most 4096 path and 512 profile
// samples, evaluated once per document build and cached by GeometryCache); the frame transport along a path is
// sequential. Bulk work on the result goes through the twinned mesh operations (GpuMeshOps.h).
#include <nemilib/modeling/Modeling.h>
#include "engine/fledge/Curves.h"
#include <algorithm>
#include <cmath>
namespace nemi::modeling {
namespace {
constexpr float pi = 3.14159265358979323846f;
constexpr size_t kMaxPathSamples = 4096, kMaxProfileSamples = 512;

float3 point(const Json &v, int dims, const char *what) {
    require(v.isArray() && int(v.size()) == dims, std::string(what) + " point needs " + std::to_string(dims) + " coordinates");
    float3 p{number(v[0], 0, what), number(v[1], 0, what), dims == 3 ? number(v[2], 0, what) : 0.f};
    return p;
}
std::vector<float3> points(const Json &j, int dims, size_t minimum, const char *what) {
    require(j.isArray() && j.size() >= minimum && j.size() <= 1024,
            std::string(what) + " needs " + std::to_string(minimum) + "..1024 points");
    std::vector<float3> out;
    for (auto &v : j.items())
        out.push_back(point(v, dims, what));
    return out;
}
int samplesOf(const Json &s, int fallback, int lo, int hi, const char *what) {
    const auto n = s.getInt("samples", fallback);
    require(n >= lo && n <= hi, std::string(what) + " samples outside " + std::to_string(lo) + ".." + std::to_string(hi));
    return int(n);
}
bool flag(const Json &s, const char *key, bool fallback) {
    if (!s.has(key)) return fallback;
    require(s[key].type() == Json::Type::Bool, std::string(key) + " must be boolean");
    return s[key].boolean();
}
float signedArea(const std::vector<fledge::FlatPoint> &p) {
    float a = 0;
    for (size_t i = 0; i < p.size(); ++i) {
        const auto u = p[i], v = p[(i + 1) % p.size()];
        a += u.x * v.y - u.y * v.x;
    }
    return a * .5f;
}
fledge::EditPlace place(float3 v) { return {v.x, v.y, v.z}; }
Mesh taken(fledge::SurfaceMesh made) {
    require(made.failure.empty(), made.failure);
    Mesh m;
    m.vertices.reserve(made.vertices.size());
    for (const auto &p : made.vertices) {
        ModelVertex v{};
        v.pos = {p.position.x, p.position.y, p.position.z};
        v.nrm = {p.normal.x, p.normal.y, p.normal.z};
        v.uv = {p.u, p.v};
        m.vertices.push_back(v);
    }
    m.indices = std::move(made.indices);
    return m;
}
bool smoothType(const Json &spec) {
    if (!spec.isObject()) return false;
    const auto type = spec.getStr("type", "polyline");
    return type == "catmullRom" || type == "bezier" || type == "circle" || (type == "polyline" && spec.has("round"));
}
quat turnDegrees(float3 euler) {
    const float k = pi / 180;
    return quat::axisAngle({0, 1, 0}, euler.y * k) * quat::axisAngle({1, 0, 0}, euler.x * k) * quat::axisAngle({0, 0, 1}, euler.z * k);
}
fledge::FlatPoint scale2(const Json &v, const char *what) {
    if (v.isNull()) return {1, 1};
    if (v.isNumber()) { const float s = number(v, 1, what); require(s > 0, std::string(what) + " must be positive"); return {s, s}; }
    require(v.isArray() && v.size() == 2, std::string(what) + " must be a number or [x, y]");
    const fledge::FlatPoint s{number(v[0], 1, what), number(v[1], 1, what)};
    require(s.x > 0 && s.y > 0, std::string(what) + " must be positive");
    return s;
}
// Profile in 2D, counter-clockwise when closed (returns whether it was reversed).
std::vector<fledge::FlatPoint> profile2(const Json &spec, bool closedDefault, bool &closed) {
    const auto c = sampleCurve(spec, 2, closedDefault);
    closed = c.closed;
    require(c.points.size() >= (closed ? 3u : 2u) && c.points.size() <= kMaxProfileSamples, "profile needs 3..512 samples");
    std::vector<fledge::FlatPoint> p;
    for (auto q : c.points) p.push_back({q.x, q.y});
    if (closed) {
        const float a = signedArea(p);
        require(std::abs(a) > 1e-9f, "profile has zero area");
        if (a < 0) std::reverse(p.begin(), p.end());
    }
    return p;
}
} // namespace

CurveSamples sampleCurve(const Json &spec, int dims, bool closedDefault) {
    require(dims == 2 || dims == 3, "curve dimension must be 2 or 3");
    CurveSamples out;
    out.closed = closedDefault;
    std::vector<float3> given;
    fledge::CurveStyle style{};
    style.kind = fledge::CurveKind::Points;
    style.flat = dims == 2;
    if (spec.isArray()) {
        given = points(spec, dims, 2, "curve");
    } else {
        require(spec.isObject(), "curve must be a point list or an object");
        const auto type = spec.getStr("type", "polyline");
        if (spec.has("closed")) {
            require(spec["closed"].type() == Json::Type::Bool, "curve closed must be boolean");
            out.closed = spec["closed"].boolean();
        }
        const float3 centre = spec.has("center") ? point(spec["center"], dims, "curve center") : float3{};
        if (type == "polyline") {
            given = points(spec["points"], dims, 2, "polyline");
            if (spec.has("round")) {
                style.kind = fledge::CurveKind::Line;
                style.radius = number(spec["round"], 0, "round");
                require(style.radius >= 0, "round must be nonnegative");
                if (style.radius > 0) style.steps = samplesOf(spec, 6, 1, 64, "round");
            }
        } else if (type == "catmullRom") {
            style.kind = fledge::CurveKind::CatmullRom;
            given = points(spec["points"], dims, 2, "catmullRom");
            style.steps = samplesOf(spec, 8, 1, 64, "catmullRom");
            // axisEnds (set by lathe): an end on the axis (x = 0) mirrors its neighbour across the axis, so the
            // revolved surface meets the axis at a right angle (a dome, not a point).
            style.mirrored = spec.getBool("axisEnds", false);
        } else if (type == "bezier") {
            style.kind = fledge::CurveKind::Bezier;
            given = points(spec["points"], dims, 3, "bezier");
            style.steps = samplesOf(spec, 12, 1, 64, "bezier");
            require(out.closed ? given.size() % 3 == 0 : given.size() % 3 == 1,
                    "bezier needs anchor, handle, handle, anchor ... (3k+1 points open, 3k closed)");
        } else if (type == "circle") {
            style.kind = fledge::CurveKind::Circle;
            style.radius = number(spec["radius"], .5f, "circle radius");
            require(style.radius > 0, "circle radius must be positive");
            style.steps = samplesOf(spec, 32, 3, 1024, "circle");
            style.arc = number(spec["angle"], 360, "circle angle");
            require(style.arc > 0 && style.arc <= 360, "circle angle outside (0, 360]");
            style.centre = place(centre);
            if (style.arc >= 360 && !spec.has("closed")) out.closed = true;
        } else if (type == "rect") {
            const auto size = spec["size"];
            require(size.isArray() && size.size() == 2, "rect size must be [width, height]");
            const float w = number(size[0], 1, "rect size") * .5f, h = number(size[1], 1, "rect size") * .5f;
            require(w > 0 && h > 0, "rect size must be positive");
            if (!spec.has("closed")) out.closed = true;
            const float r = number(spec["radius"], 0, "rect radius");
            require(r >= 0, "rect radius must be nonnegative");
            auto planar = [&](float a, float b) { return centre + (dims == 2 ? float3{a, b, 0} : float3{a, 0, b}); };
            given = {planar(-w, -h), planar(w, -h), planar(w, h), planar(-w, h)};
            style.kind = fledge::CurveKind::Line;
            style.radius = std::min(r, std::min(w, h));
            if (r > 0) style.steps = samplesOf(spec, 6, 1, 64, "rect");
        } else {
            require(false, "unknown curve type " + type + " (polyline, catmullRom, bezier, circle, rect)");
        }
        if (spec.has("resample")) {
            const auto count = spec.getInt("resample", 0);
            require(count >= 2 && count <= int(kMaxPathSamples), "resample outside 2..4096");
            style.resample = int(count);
        }
        // offset (stage M10): parallel curve at a signed distance, mitred joins (limit 4x). 2D curves in (x, y), 3D
        // curves in (x, z) with y kept; positive is to the right of travel, i.e. outward for counter-clockwise closed curves.
        if (spec.has("offset")) {
            style.moved = 1;
            style.offset = number(spec["offset"], 0, "curve offset");
            require(std::abs(style.offset) <= 1000, "curve offset must be within +/-1000");
        }
    }
    style.closed = out.closed;
    std::vector<fledge::EditPlace> places;
    places.reserve(given.size());
    for (auto p : given) places.push_back(place(p));
    auto drawn = fledge::drawCurve(places, style);
    require(drawn.failure.empty(), drawn.failure);
    out.points.reserve(drawn.points.size());
    for (const auto &p : drawn.points) out.points.push_back({p.x, p.y, p.z});
    out.length = std::move(drawn.lengths);
    return out;
}

Json curveJson(const CurveSamples &c) {
    Json pts = Json::array();
    for (auto p : c.points) {
        Json q = Json::array();
        for (float x : {p.x, p.y, p.z}) q.push(Json::number(double(x), 5));
        pts.push(q);
    }
    Json r = Json::object();
    r.set("points", pts);
    r.set("closed", Json::fromBool(c.closed));
    r.set("length", Json::number(double(c.length.back()), 5));
    r.set("count", Json::number(int64_t(c.points.size())));
    return r;
}

Mesh sweepGeometry(const Json &s, const std::vector<float3> *fixedPath) {
    bool closedProfile = true;
    auto p = profile2(s["profile"], true, closedProfile);
    CurveSamples path;
    if (fixedPath) {
        path.points = *fixedPath;
        path.length = {0, length((*fixedPath)[1] - (*fixedPath)[0])};
    } else {
        require(!s["path"].isNull(), "sweep needs a path");
        path = sampleCurve(s["path"], 3, false);
    }
    const bool closedPath = path.closed;
    require(path.points.size() >= (closedPath ? 3u : 2u), "sweep path needs at least 2 points (3 when closed)");
    const float twist = number(s["twist"], 0, "twist") * pi / 180;
    // scale: number, [start, end] numbers, or [[sx, sy], [sx, sy]] (profile axes), linear in path length.
    fledge::FlatPoint s0{1, 1}, s1{1, 1};
    const auto &sv = s["scale"];
    if (sv.isArray() && sv.size() == 2 && (sv[0].isArray() || sv[0].isNumber())) {
        s0 = scale2(sv[0], "scale");
        s1 = scale2(sv[1], "scale");
    } else if (!sv.isNull()) {
        s0 = s1 = scale2(sv, "scale");
    }
    const bool fixedUp = s.has("up");
    const float3 up = fixedUp ? vector3(s["up"], {0, 1, 0}, "up") : float3{0, 1, 0};
    require(!fixedUp || length(up) > 1e-6f, "up must be nonzero");
    // Without `up` the frames are carried along the path from u = +X (the original sweep).
    std::vector<fledge::EditPlace> places;
    places.reserve(path.points.size());
    for (auto q : path.points) places.push_back(place(q));
    const bool smooth = flag(s, "smooth", smoothType(s["profile"]) || smoothType(s["path"]));
    const bool caps = closedProfile && !closedPath && flag(s, "caps", true);
    return taken(fledge::sweepOutline(p, places, path.length, {twist, s0, s1, place(up), fixedUp, !closedProfile, closedPath, smooth, caps}));
}

Mesh loftGeometry(const Json &s) {
    const auto &sections = s["sections"];
    require(sections.isArray() && sections.size() >= 2 && sections.size() <= 64, "loft needs 2..64 sections");
    std::vector<fledge::LoftSection> secs;
    std::vector<fledge::FlatPoint> outlines;
    bool closed = true;
    size_t most = 0;
    for (size_t i = 0; i < sections.size(); ++i) {
        const auto &x = sections[i];
        require(x.isObject(), "loft section must be an object");
        bool c = true;
        const auto profile = profile2(x["profile"], true, c);
        const float3 at = vector3(x["at"], {0, 0, float(i)}, "section at");
        const quat q = turnDegrees(vector3(x["rotate"], {0, 0, 0}, "section rotate"));
        secs.push_back({place(at), q.x, q.y, q.z, q.w, scale2(x["scale"], "section scale"), int32_t(profile.size())});
        require(i == 0 || c == closed, "loft sections must all be closed or all open");
        closed = c;
        most = std::max(most, profile.size());
        outlines.insert(outlines.end(), profile.begin(), profile.end());
    }
    const auto count = s.getInt("samples", int64_t(std::max<size_t>(most, closed ? 3 : 2)));
    require(count >= (closed ? 3 : 2) && size_t(count) <= kMaxProfileSamples, "loft samples outside 3..512");
    const bool smooth = flag(s, "smooth", true);
    const int steps = smooth && secs.size() > 2 ? int(s.getInt("steps", 8)) : 1;
    require(steps >= 1 && steps <= 64, "loft steps outside 1..64");
    const bool smoothNormals = flag(s, "smoothNormals", smooth), caps = closed && flag(s, "caps", true);
    return taken(fledge::loftOutlines(outlines, secs, {int32_t(count), steps, !closed, smoothNormals, caps}));
}

Mesh latheGeometry(const Json &s) {
    bool closed = false;
    Json profileSpec = s["profile"];
    if (profileSpec.isObject() && profileSpec.getStr("type") == "catmullRom" && !profileSpec.has("axisEnds"))
        profileSpec.set("axisEnds", Json::fromBool(true));
    auto p = profile2(profileSpec, false, closed);
    for (auto q : p) require(q.x >= 0, "lathe radius must be nonnegative");
    const auto seg = s.getInt("segments", 24);
    require(seg >= 3 && seg <= 256, "segments outside limits");
    const float angle = number(s["angle"], 360, "angle");
    require(angle > 0 && angle <= 360, "angle outside (0, 360]");
    const bool full = angle >= 360;
    const bool smooth = flag(s, "smooth", smoothType(s["profile"])), caps = !full && flag(s, "caps", true);
    return taken(fledge::turnOutline(p, {int32_t(seg), angle * pi / 180, full, !closed, smooth, caps}));
}
} // namespace nemi::modeling
