// Calls lit_scene.fdg and lit_probes.fdg for StaticPointShadows.h, ProbeEnvironment.h, ProbeTransport.h and StaticPointBounce.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/render/StaticPointBounce.h"
#include <cstddef>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(StaticShadowGeometry::Triangle) == sizeof(LitTri) && offsetof(StaticShadowGeometry::Triangle, surface) == offsetof(LitTri, surface));
static_assert(sizeof(StaticBounceSource) == sizeof(LitBounce) && offsetof(StaticBounceSource, normal) == offsetof(LitBounce, normal));
static_assert(sizeof(PointLight) == sizeof(PointLamp));
static_assert(offsetof(StaticDiffuseProbe, sun) == 3 * sizeof(float4) && offsetof(StaticDiffuseProbe, sky) == 6 * sizeof(float4) &&
              offsetof(StaticDiffuseProbe, skyVisibility) == 9 * sizeof(float4));

float3 StaticShadowGeometry::cubeDirection(int face, float u, float v) { return back(nemi_fdg_lit_cube(face, u, v)); }

void StaticShadowGeometry::build() {
    const ThreadMemory memory;
    rays_.resize(triangles.size());
    nodes_ = copiedAs<fledge::RayNode>(nemi_fdg_lit_tree(listAs<fl_arr_LitTri>(triangles), list(rays_)));
}

float StaticShadowGeometry::distance(float3 origin, float3 direction, float limit, float3* normal, float3* albedo) const {
    const SmallMemory memory;
    if (!normal && !albedo) return nemi_fdg_ray_trace(list(nodes_), list(rays_), value(origin), value(direction), .001f, limit, false).t;
    const LitSeen seen = nemi_fdg_lit_seen(list(nodes_), list(rays_), listAs<fl_arr_LitTri>(triangles), listAs<fl_arr_vec3>(albedos), v3(origin), v3(direction), limit);
    if (normal) *normal = back(seen.normal);
    if (albedo) *albedo = back(seen.color);
    return seen.distance;
}

StaticPointShadow StaticShadowGeometry::bake(float3 origin, float radius, int resolution) const {
    const ThreadMemory memory;
    StaticPointShadow out;
    out.resolution = resolution;
    if (resolution >= 4 && resolution <= 256) {
        out.distances.resize(size_t(6 * resolution * resolution));
        out.normals.resize(out.distances.size());
    }
    if (!nemi_fdg_lit_bake(list(nodes_), list(rays_), v3(origin), radius, resolution, list(out.distances), listAs<fl_arr_vec3>(out.normals)))
        throw std::runtime_error("invalid point shadow bake");
    return out;
}

StaticPointShadow StaticShadowGeometry::bakeMoments(float3 origin, float radius, int resolution, int sub) const {
    const ThreadMemory memory;
    StaticPointShadow out;
    out.resolution = resolution;
    if (resolution >= 4 && resolution <= 64) {
        out.distances.resize(size_t(6 * resolution * resolution));
        out.squares.resize(out.distances.size());
    }
    if (!nemi_fdg_lit_moments(list(nodes_), list(rays_), v3(origin), radius, resolution, sub, list(out.distances), list(out.squares)))
        throw std::runtime_error("invalid probe visibility bake");
    return out;
}

namespace lit {
std::vector<float4> rowsOf(const StaticDiffuseField& f) {
    std::vector<float4> rows;
    rows.reserve(f.probes.size() * kRows);
    for (const auto& probe : f.probes) rows.insert(rows.end(), probe.irradiance.data(), probe.irradiance.data() + kRows);
    return rows;
}

void setRows(StaticDiffuseField& f, const std::vector<float4>& rows) {
    for (size_t i = 0; i < f.probes.size(); ++i) std::memcpy(f.probes[i].irradiance.data(), &rows[i * kRows], kRows * sizeof(float4));
}

StaticDiffuseField viewsOf(const StaticShadowGeometry& geometry, float3 lo, float3 hi, float spacing) {
    const ThreadMemory memory;
    need(text(nemi_fdg_lit_field_fault(v3(lo), v3(hi), spacing)));
    const LitField size = nemi_fdg_lit_field(v3(lo), v3(hi), spacing);
    StaticDiffuseField f;
    f.origin = lo;
    f.spacing = spacing;
    f.nx = size.x;
    f.ny = size.y;
    f.nz = size.z;
    f.probes.resize(size_t(f.nx) * size_t(f.ny) * size_t(f.nz));
    std::vector<float> distances(f.probes.size() * kPixels), squares(distances.size());
    nemi_fdg_lit_views(list(geometry.nodes()), list(geometry.rays()), size, list(distances), list(squares));
    for (size_t i = 0; i < f.probes.size(); ++i) {
        auto& seen = f.probes[i].visibility;
        seen.resolution = 4;
        seen.distances.assign(&distances[i * kPixels], &distances[i * kPixels] + kPixels);
        seen.squares.assign(&squares[i * kPixels], &squares[i * kPixels] + kPixels);
    }
    return f;
}
} // namespace lit

StaticDiffuseField makeDiffuseVolume(const StaticShadowGeometry& geometry, float3 lo, float3 hi, float spacing) { return viewsOf(geometry, lo, hi, spacing); }

float runtimeSkyIrradiance(const StaticShadowGeometry& geometry, const StaticDiffuseField& f, float3 position, float3 n) {
    const ThreadMemory memory;
    const auto rows = rowsOf(f);
    return nemi_fdg_lit_shown_sky(list(geometry.nodes()), list(geometry.rays()), field(f), listAs<fl_arr_vec4>(rows), v3(position), v3(n));
}

void bakeProbeEnvironment(const StaticShadowGeometry& geometry, StaticDiffuseField& f, float3 sunDirection, int samples, float distance, int bounces, bool runtimeSky) {
    const ThreadMemory memory;
    need(text(nemi_fdg_lit_sun_fault(v3(sunDirection), samples, distance, bounces)));
    if (f.probes.size() != size_t(f.nx) * size_t(f.ny) * size_t(f.nz)) throw std::out_of_range("probe count");
    f.occludeAmbient = true;
    const auto rows = rowsOf(f);
    nemi_fdg_lit_environment(list(geometry.nodes()), list(geometry.rays()), listAs<fl_arr_LitTri>(geometry.triangles), listAs<fl_arr_vec3>(geometry.albedos),
                             field(f), listAs<fl_arr_vec4>(rows), v3(sunDirection), samples, distance, bounces, runtimeSky);
    setRows(f, rows);
}

void appendProbeTransport(std::vector<ProbeTransportLink>& links, const StaticShadowGeometry& geometry, const StaticDiffuseField& f, uint32_t receiver, float3 position,
                          float3 normal, float3 direction, float3 albedo) {
    const ThreadMemory memory;
    ProbeTransportLink link;
    link.receiver = receiver;
    link.direction = direction;
    link.normal = normal;
    link.albedo = albedo;
    link.count = nemi_fdg_lit_link(list(geometry.nodes()), list(geometry.rays()), field(f), v3(position), items(std::span(link.sources)), items(std::span(link.weights)));
    if (link.count > 0) links.push_back(link);
}

void propagateProbeTransport(StaticDiffuseField& f, const std::vector<ProbeTransportLink>& links, int samples, int bounces) {
    const ThreadMemory memory;
    std::vector<LitLink> all;
    std::vector<uint32_t> sources;
    std::vector<float> weights;
    for (const auto& link : links) {
        all.push_back({v3(link.normal), v3(link.direction), v3(link.albedo), int32_t(link.receiver), link.count});
        sources.insert(sources.end(), link.sources.begin(), link.sources.end());
        weights.insert(weights.end(), link.weights.begin(), link.weights.end());
    }
    const auto rows = rowsOf(f);
    nemi_fdg_lit_spread(listAs<fl_arr_vec4>(rows), list(all), list(sources), list(weights), samples, bounces);
    setRows(f, rows);
}

std::vector<StaticBounceSource> bakePointBounce(const StaticShadowGeometry& geometry, const std::vector<PointLight>& lights, int samples, float radius, float strength) {
    const ThreadMemory memory;
    const PointLight blank;
    PointLamp first;
    std::memcpy(&first, &blank, sizeof(first));
    fl_arr_LitBounce out;
    if (nemi_fdg_lit_bounce(list(geometry.nodes()), list(geometry.rays()), listAs<fl_arr_LitTri>(geometry.triangles), listAs<fl_arr_vec3>(geometry.albedos),
                            listAs<fl_arr_PointLamp>(lights), first, samples, radius, strength, &out))
        throw std::runtime_error(nemi_fdg_error());
    return copiedAs<StaticBounceSource>(out);
}

StaticDiffuseField bakeDiffuseField(const StaticShadowGeometry& geometry, const std::vector<PointLight>& direct, const std::vector<StaticBounceSource>& bounce, float spacing) {
    const ThreadMemory memory;
    if (direct.empty() || bounce.empty()) {
        need(text(nemi_fdg_lit_field_fault({0, 0, 0}, {0, 0, 0}, spacing)));
        StaticDiffuseField none;
        none.spacing = spacing;
        return none;
    }
    const auto sent = listAs<fl_arr_LitBounce>(bounce);
    const LitSpan box = nemi_fdg_lit_span(listAs<fl_arr_PointLamp>(direct), sent);
    auto f = viewsOf(geometry, back(box.low), back(box.high), spacing);
    const auto rows = rowsOf(f);
    nemi_fdg_lit_lamps(list(geometry.nodes()), list(geometry.rays()), field(f), sent, listAs<fl_arr_vec4>(rows));
    setRows(f, rows);
    return f;
}
} // namespace nemi::render
