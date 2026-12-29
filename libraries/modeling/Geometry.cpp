// The meshes of model documents. Shapes, curves and modifiers are Fledge code: engine/fledge/shape_asked.fdg, curve_asked.fdg and
// mesh_change.fdg; volumes, cables, text and drawings come from the other files of this folder.
// GPU-TWIN: exempt — import-time construction, run once per edit.
#include "FledgeMesh.h"
#include <nemilib/modeling/Outline.h>
namespace nemi::modeling {
using namespace fledge::detail;

Mesh geometry(const Json &s, const std::atomic<bool> *cancel) {
    const auto stop = [&] {
        if (cancel && cancel->load()) throw std::runtime_error("build cancelled");
    };
    stop();
    Mesh m;
    const Asked asked(s);
    if (!take(m, [&](auto... out) { return nemi_fdg_shape_made(asked.texts(), asked.rows(), out...); })) {
        const auto kind = s.getStr("kind");
        m = kind == "volumeCsg" ? volumeCsgGeometry(s, cancel) : kind == "cable" ? cableGeometry(s, cancel) : outlineGeometry(s, cancel);
        require(!m.indices.empty(), "geometry is empty");
        modifier(m, Json());
    }
    for (auto &op : s["modifiers"].items()) {
        stop();
        modifier(m, op);
    }
    return m;
}

void modifier(Mesh &m, const Json &op) {
    if (op.getStr("kind") == "remesh") {
        const auto whole = [&](const char *name, int other, int low, int high, const char *wrong) {
            const float n = number(op[name], float(other), name);
            require(n >= float(low) && n <= float(high) && n == float(int(n)), wrong);
            return int(n);
        };
        const int resolution = whole("resolution", 64, 8, 256, "remesh resolution must be an integer in [8,256]");
        m = remeshVolume(m, resolution, whole("dimension", 64, 4, 128, "remesh dimension must be an integer in [4,128]"));
        return modifier(m, Json());
    }
    const Asked asked(op);
    require(take(m, [&](auto... out) { return nemi_fdg_shape_changed(asked.texts(), asked.rows(), all(m.vertices), all(m.indices), out...); }),
            "unknown modifier '" + op.getStr("kind") + "'");
}

Mesh booleanMesh(const Mesh &a, const Mesh &b, const std::string &op) {
    Mesh m;
    take(m, [&](auto... out) { return nemi_fdg_shape_combined(all(a.vertices), all(a.indices), all(b.vertices), all(b.indices), given(op), out...); });
    return m;
}

CurveSamples sampleCurve(const Json &spec, int dims, bool closedDefault) {
    const Asked asked(spec);
    const ThreadMemory memory;
    CurveSamples out;
    out.length.resize(4097);
    int32_t closed[2] = {closedDefault, 0};
    fl_arr_Vec3 points{};
    need(nemi_fdg_curve_asked(asked.texts(), asked.rows(), dims, {closed, 2}, all(out.length), &points));
    out.points = copiedAs<float3>(points);
    out.length.resize(size_t(closed[1]));
    out.closed = closed[0] != 0;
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
} // namespace nemi::modeling
