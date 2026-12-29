// Modeling library: a model at a moment of a clip or of its graph, and a graph as a clip (docs/modeling.md). The answers are made in
// engine/fledge/model_moments.fdg.
#include "FledgeMesh.h"
#include "engine/render/AnimationGraph.h"
#include <cmath>
namespace nemi::modeling {
namespace {
// Of each node its place, its turn and its size, in a row.
Json numbers(const Pose &pose) {
    auto out = Json::array();
    for (const auto &p : pose) {
        auto one = Json::array();
        for (const float v : {p.t.x, p.t.y, p.t.z, p.r.x, p.r.y, p.r.z, p.r.w, p.s.x, p.s.y, p.s.z}) one.push(same(v));
        out.push(one);
    }
    return out;
}
void parameters(AnimationGraphInstance &instance, const Json &p) {
    require(p.isNull() || p.isObject(), "parameters must be object");
    for (auto &[key, v] : p.members()) {
        bool ok = v.isArray() ? instance.parameters().set(key, vector3(v, {}, key))
                              : instance.parameters().set(key, number(v, 0, key));
        require(ok, "invalid graph parameter '" + key + "'");
    }
}
} // namespace
Pose samplePose(const Model &m, const Json &request) {
    float t = number(request["time"], 0, "time");
    require(t >= 0 && t <= 600, "sample time must be 0..600");
    Pose pose;
    bindPose(m, pose);
    if (request["graph"].isObject()) {
        AnimationGraphInstance instance;
        instance.reset(AnimationGraph::compile(m, request["graph"]));
        parameters(instance, request["parameters"]);
        int frames = int(std::ceil(t * 60));
        for (int f = 0; f < frames; ++f)
            instance.update(std::min(1.f / 60.f, t - float(f) / 60.f));
        instance.evaluate(pose);
        require(instance.healthy(), instance.error());
    } else {
        int clip = m.findClip(request.getStr("clip"));
        require(clip >= 0 || request.getStr("clip").empty(), "unknown clip");
        if (clip >= 0)
            sampleClip(m.clips[size_t(clip)], t, pose);
    }
    return pose;
}
Json sample(const Model &m, const Json &request) {
    const Pose pose = samplePose(m, request);
    std::vector<mat4> world;
    worldMatrices(m, pose, world);
    auto names = Json::array(), moment = numbers(pose);
    for (size_t i = 0; i < pose.size(); ++i) {
        names.push(word(m.nodes[i].name));
        const float3 at = world[i].transformPoint({});
        for (const float v : {at.x, at.y, at.z}) moment.at(i).push(same(v));
    }
    return done("sampled", {names, moment});
}
Json bake(const Json &doc, const Json &request) {
    const auto built = build(doc);
    const Model &m = *built.model;
    auto names = Json::array(), moments = Json::array();
    for (const Node &n : m.nodes) names.push(word(n.name));
    const Json times = done("moments", {request, names});
    AnimationGraphInstance instance;
    instance.reset(AnimationGraph::compile(m, request.has("graph") ? request["graph"] : evaluateDocument(doc)["graph"]));
    parameters(instance, request["parameters"]);
    Pose pose;
    for (size_t f = 0; f < times.size(); ++f) {
        if (f) instance.update(float(times[f].toDouble() - times[f - 1].toDouble()));
        instance.evaluate(pose);
        require(instance.healthy(), instance.error());
        moments.push(numbers(pose));
    }
    return done("baked", {word(request.getStr("clip", "Baked")), names, times, moments});
}
} // namespace nemi::modeling
