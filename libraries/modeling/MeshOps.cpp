// Modeling library stage M2 mesh operations (docs/modeling.md, "Mesh operations").
// Smoothing and displacement / solidify offsets have GPU twins (GpuMeshOps.h, catalog modeling.mesh_smooth and
// modeling.mesh_displace); remesh is the volume path (twins modeling.sdf_field + modeling.volume_mesh, mesh field baked
// by bake.mesh_distance_grid).
// GPU-TWIN: exempt — decimate is meshoptimizer's quadric simplifier (third-party import-time code, shared with
// AutoLOD and STRATA), and weld / solidify rims are topology construction (control code, linear in the input).
#include <aiverselib/modeling/MeshOps.h>
#include <aiverselib/modeling/Modeling.h>
#include <algorithm>
#include <cmath>
#include <map>
#ifdef AIVERSE_MODELING_MESHOPT
#include "meshoptimizer.h"
#endif

namespace aiverse::modeling {
namespace {
int integerIn(const Json& v, int fallback, int lo, int hi, const std::string& message) {
    if (v.isNull()) return fallback;
    require(v.isNumber() && v.toDouble() == std::floor(v.toDouble()) && v.toDouble() >= lo && v.toDouble() <= hi, message);
    return int(v.toDouble());
}
void recomputeNormals(Mesh& m) { modifier(m, Json::parse(R"({"kind":"normals"})")); }

DisplaceOptions displaceOptions(const Json& op) {
    DisplaceOptions o;
    o.amplitude = number(op["amplitude"], .05f, "displace amplitude");
    o.frequency = number(op["frequency"], 4, "displace frequency");
    o.seed = integerIn(op["seed"], 0, -2147483647, 2147483647, "displace seed must be an integer");
    o.octaves = integerIn(op["octaves"], 1, 1, 8, "displace octaves must be an integer in [1,8]");
    require(std::abs(o.amplitude) <= 10, "displace amplitude must be within [-10,10] metres");
    require(o.frequency > 0 && o.frequency <= 1000, "displace frequency must be in (0,1000]");
    return o;
}
} // namespace

bool meshOperation(Mesh& m, const Json& op, const std::atomic<bool>* cancel) {
    const auto kind = op.getStr("kind");
    if (kind == "weld") {
        const float distance = number(op["distance"], 1e-5f, "weld distance");
        require(distance >= 1e-6f && distance <= 1, "weld distance must be in [0.000001,1] metres");
        std::map<std::array<int64_t, 3>, uint32_t> ids;
        Mesh out;
        std::vector<uint32_t> remap;
        for (const auto& v : m.vertices) {
            const std::array<int64_t, 3> key{int64_t(std::llround(double(v.pos.x) / distance)), int64_t(std::llround(double(v.pos.y) / distance)),
                                             int64_t(std::llround(double(v.pos.z) / distance))};
            auto [it, added] = ids.emplace(key, uint32_t(out.vertices.size()));
            if (added) out.vertices.push_back(v);
            remap.push_back(it->second);
        }
        for (size_t i = 0; i + 2 < m.indices.size(); i += 3) {
            const uint32_t a = remap[m.indices[i]], b = remap[m.indices[i + 1]], c = remap[m.indices[i + 2]];
            if (a != b && b != c && a != c) out.indices.insert(out.indices.end(), {a, b, c});
        }
        require(!out.indices.empty(), "weld removed all faces");
        m = std::move(out);
        recomputeNormals(m);
        return true;
    }
    if (kind == "smooth") {
        const int iterations = integerIn(op["iterations"], 10, 1, 200, "smooth iterations must be an integer in [1,200]");
        const float lambda = number(op["lambda"], .5f, "smooth lambda"), mu = number(op["mu"], -.53f, "smooth mu");
        require(lambda > 0 && lambda <= 1, "smooth lambda must be in (0,1]");
        require(mu >= -1 && mu <= 0, "smooth mu must be in [-1,0] (0 = plain Laplacian, shrinks)");
        const bool pin = op.getBool("pinBoundary", true);
        const auto topology = meshTopology(m);
        scatterPositions(m, topology, taubinSmooth(topology, topology.positions, iterations, lambda, mu, pin));
        recomputeNormals(m);
        return true;
    }
    if (kind == "displace") {
        const auto topology = meshTopology(m);
        const auto moved = displaceAlongNormals(topology, topology.positions, displaceOptions(op));
        require(moved.has_value(), "displace noise coordinate outside range (|position * frequency * 2^octave| < 32768)");
        scatterPositions(m, topology, *moved);
        recomputeNormals(m);
        return true;
    }
    if (kind == "solidify") {
        const float thickness = number(op["thickness"], .02f, "solidify thickness");
        require(thickness > 0 && thickness <= 10, "solidify thickness must be in (0,10] metres");
        const auto topology = meshTopology(m);
        DisplaceOptions inward;inward.noise = false;inward.amplitude = -thickness;
        const auto inner = *displaceAlongNormals(topology, topology.positions, inward);
        Mesh out = m;
        const uint32_t base = uint32_t(out.vertices.size());
        for (size_t i = 0; i < m.vertices.size(); ++i) {
            auto v = m.vertices[i];
            v.pos = inner[topology.remap[i]];
            v.nrm = -v.nrm;
            out.vertices.push_back(v);
        }
        for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
            out.indices.insert(out.indices.end(), {base + m.indices[i], base + m.indices[i + 2], base + m.indices[i + 1]});
        // Rim along open edges: directed edge a -> b of its only triangle, quad (a, a', b') + (a, b', b) faces outward.
        std::map<std::pair<uint32_t, uint32_t>, int> uses;
        for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
            for (int k = 0; k < 3; ++k) {
                const uint32_t a = topology.remap[m.indices[i + k]], b = topology.remap[m.indices[i + (k + 1) % 3]];
                if (a != b) ++uses[{std::min(a, b), std::max(a, b)}];
            }
        for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
            for (int k = 0; k < 3; ++k) {
                const uint32_t a = topology.remap[m.indices[i + k]], b = topology.remap[m.indices[i + (k + 1) % 3]];
                if (a == b || uses[{std::min(a, b), std::max(a, b)}] != 1) continue;
                const float3 pa = topology.positions[a], pb = topology.positions[b], qa = inner[a], qb = inner[b];
                for (const auto& t : {std::array<float3, 3>{pa, qa, qb}, std::array<float3, 3>{pa, qb, pb}}) {
                    const float3 n = normalize(cross(t[1] - t[0], t[2] - t[0]));
                    for (const auto& p : t) {
                        ModelVertex v{};
                        v.pos = p;v.nrm = n;
                        out.indices.push_back(uint32_t(out.vertices.size()));
                        out.vertices.push_back(v);
                    }
                }
            }
        require(out.vertices.size() <= 500000 && out.indices.size() <= 1500000, "solidify exceeds the geometry budget");
        m = std::move(out);
        return true;
    }
    if (kind == "decimate") {
        const float ratio = number(op["ratio"], .5f, "decimate ratio"), error = number(op["error"], .01f, "decimate error");
        require(ratio >= .01f && ratio <= 1, "decimate ratio must be in [0.01,1]");
        require(error > 0 && error <= 1, "decimate error must be in (0,1] (fraction of the mesh extent)");
#ifdef AIVERSE_MODELING_MESHOPT
        const auto topology = meshTopology(m);
        std::vector<uint32_t> indices;indices.reserve(m.indices.size());
        for (size_t i = 0; i + 2 < m.indices.size(); i += 3) {
            const uint32_t a = topology.remap[m.indices[i]], b = topology.remap[m.indices[i + 1]], c = topology.remap[m.indices[i + 2]];
            if (a != b && b != c && a != c) indices.insert(indices.end(), {a, b, c});
        }
        const size_t target = std::max<size_t>(3, size_t(double(indices.size()) * ratio) / 3 * 3);
        std::vector<uint32_t> result(indices.size());
        const unsigned options = op.getBool("lockBorder", false) ? meshopt_SimplifyLockBorder : 0;
        result.resize(meshopt_simplify(result.data(), indices.data(), indices.size(), &topology.positions[0].x, topology.positions.size(),
                                       sizeof(float3), target, error, options, nullptr));
        require(!result.empty(), "decimate removed all faces");
        Mesh out;
        std::vector<int64_t> first(topology.positions.size(), -1);
        for (size_t i = 0; i < m.vertices.size(); ++i)
            if (first[topology.remap[i]] < 0) first[topology.remap[i]] = int64_t(i);
        std::vector<uint32_t> id(topology.positions.size(), UINT32_MAX);
        for (uint32_t u : result) {
            if (id[u] == UINT32_MAX) {
                id[u] = uint32_t(out.vertices.size());
                out.vertices.push_back(m.vertices[size_t(first[u])]);
            }
            out.indices.push_back(id[u]);
        }
        m = std::move(out);
        recomputeNormals(m);
        return true;
#else
        require(false, "decimate needs meshoptimizer (build with AIVERSE_RUNTIME_AUTOLOD or AIVERSE_BUILD_STRATA)");
#endif
    }
    if (kind == "remesh") {
        const int resolution = integerIn(op["resolution"], 64, 8, 256, "remesh resolution must be an integer in [8,256]");
        const int dimension = integerIn(op["dimension"], 64, 4, 128, "remesh dimension must be an integer in [4,128]");
        m = remeshVolume(m, resolution, dimension, cancel);
        return true;
    }
    return false;
}

} // namespace aiverse::modeling
