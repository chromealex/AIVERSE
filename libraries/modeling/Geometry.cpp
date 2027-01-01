// The meshes of model documents, in Fledge: engine/fledge/model_shape.fdg.
// GPU-TWIN: exempt — import-time construction, run once per edit.
#include "FledgeMesh.h"
namespace nemi::modeling {
using namespace fledge::detail;

Mesh geometry(const Json &s, const std::atomic<bool> *cancel) {
    Mesh m;
    const Asked asked(s);
    Shelf shelf(cancel);
    take(m, [&](auto... out) { return nemi_fdg_shape_made(asked.texts(), asked.rows(), shelf.stopped(), shelf.open(), shelf.part(), out...); }, &shelf);
    return m;
}

void modifier(Mesh &m, const Json &op) {
    const Asked asked(op);
    Shelf shelf(nullptr);
    take(m, [&](auto... out) { return nemi_fdg_shape_changed(asked.texts(), asked.rows(), all(m.vertices), all(m.indices), shelf.stopped(), out...); });
}

Mesh remeshVolume(const Mesh &source, int resolution, int dimension, const std::atomic<bool> *cancel) {
    Mesh m;
    Shelf shelf(cancel);
    take(m, [&](auto... out) { return nemi_fdg_shape_even(all(source.vertices), all(source.indices), resolution, dimension, shelf.stopped(), out...); }, &shelf);
    return m;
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
