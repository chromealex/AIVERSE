// Calls flat_mirror.fdg for PlanarMirror.h.
#include "PlanarMirror.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <stdexcept>

namespace nemi::render::planar_mirror {
using namespace fledge::detail;

static vec3 v3(float3 v) { return {v.x, v.y, v.z}; }
static float3 back(vec3 v) { return {v.x, v.y, v.z}; }
static ::mat4 whole(const render::mat4& m) { return std::bit_cast<::mat4>(m); }

float4 plane(const PlanarMirror& m) {
    const vec4 p = nemi_fdg_mirror_plane(v3(m.center), v3(m.normal));
    return {p.x, p.y, p.z, p.w};
}

mat4 reflection(const float4& p) { return std::bit_cast<render::mat4>(nemi_fdg_mirror_over({p.x, p.y, p.z, p.w})); }

void corners(const PlanarMirror& m, float3 out[4]) {
    const FlatCorners q = nemi_fdg_mirror_corners(v3(m.center), v3(m.normal), v3(m.up), m.halfWidth, m.halfHeight);
    out[0] = back(q.a), out[1] = back(q.b), out[2] = back(q.c), out[3] = back(q.d);
}

mat4 obliqueNearPlane(const mat4& clip, const float4& c, bool zeroToOne) {
    return std::bit_cast<render::mat4>(nemi_fdg_mirror_near(whole(clip), {c.x, c.y, c.z, c.w}, zeroToOne));
}

Footprint footprint(const mat4& viewProj, const float3 quad[4], bool zeroToOne) {
    const FlatSeen s = nemi_fdg_mirror_seen(whole(viewProj), {v3(quad[0]), v3(quad[1]), v3(quad[2]), v3(quad[3])}, zeroToOne);
    return {s.seen, s.left, s.low, s.right, s.high};
}

float distanceTo(const PlanarMirror& m, float3 p) {
    return nemi_fdg_mirror_away(v3(m.center), v3(m.normal), v3(m.up), m.halfWidth, m.halfHeight, v3(p));
}

std::vector<PlanarMirror> parse(const Json& j) {
    const ThreadMemory memory;
    const std::string settings = j.dump(-1);
    fl_arr_FlatMirror read{};
    if (nemi_fdg_mirror_read(given(settings), &read)) throw std::runtime_error(nemi_fdg_error());
    std::vector<PlanarMirror> out(size_t(read.len));
    for (size_t i = 0; i < out.size(); ++i) {
        const FlatMirror& m = read.ptr[i];
        out[i] = {j[i].getStr("id", "mirror" + std::to_string(i)), back(m.center), back(m.normal), back(m.up), m.wide, m.tall, back(m.tint),
                  m.fine, m.far, m.least, m.on, j[i].getStr("mask", ""), {}};
    }
    return out;
}

} // namespace nemi::render::planar_mirror
