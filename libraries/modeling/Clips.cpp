#include <nemilib/modeling/Modeling.h>
#include "engine/render/AnimationGraph.h"
#include <cmath>
namespace nemi::modeling {
namespace {
Json arr(std::initializer_list<float> v) {
    auto a = Json::array();
    for (float f : v)
        a.push(Json::number(double(f), 8));
    return a;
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
    auto out = Json::object(), nodes = Json::array();
    for (size_t i = 0; i < pose.size(); ++i) {
        auto &p = pose[i];
        auto j = Json::object();
        j.set("id", Json::string(m.nodes[i].name));
        j.set("translation", arr({p.t.x, p.t.y, p.t.z}));
        j.set("rotation", arr({p.r.x, p.r.y, p.r.z, p.r.w}));
        j.set("scale", arr({p.s.x, p.s.y, p.s.z}));
        auto pos = world[i].transformPoint({});
        j.set("worldPosition", arr({pos.x, pos.y, pos.z}));
        nodes.push(j);
    }
    out.set("nodes", nodes);
    return out;
}
Json bake(const Json &doc, const Json &request) {
    auto built = build(doc);
    auto &m = *built.model;
    float duration = number(request["duration"], 1, "duration");
    int fps = int(request.getInt("fps", 30));
    require(duration > 0 && duration <= 60 && fps >= 1 && fps <= 120, "bake requires duration 0..60 and fps 1..120");
    int frames = int(std::ceil(duration * float(fps))) + 1;
    require(size_t(frames) * m.nodes.size() * 3 <= 100000, "bake key budget exceeded");
    auto graph = request.has("graph") ? request["graph"] : evaluateDocument(doc)["graph"];
    AnimationGraphInstance instance;
    instance.reset(AnimationGraph::compile(m, graph));
    parameters(instance, request["parameters"]);
    auto clip = Json::object(), channels = Json::array(), times = Json::array();
    for (int f = 0; f < frames; ++f)
        times.push(Json::number(double(std::min(duration, float(f) / float(fps))), 8));
    for (auto &n : m.nodes)
        for (auto path : {"translation", "rotation", "scale"}) {
            auto c = Json::object();
            c.set("node", Json::string(n.name));
            c.set("path", Json::string(path));
            c.set("times", times);
            c.set("values", Json::array());
            channels.push(c);
        }
    Pose pose;
    for (int f = 0; f < frames; ++f) {
        if (f)
            instance.update(float(times[size_t(f)].toDouble() - times[size_t(f - 1)].toDouble()));
        instance.evaluate(pose);
        require(instance.healthy(), instance.error());
        for (size_t n = 0; n < pose.size(); ++n) {
            auto &p = pose[n];
            channels.at(n * 3).member("values").push(arr({p.t.x, p.t.y, p.t.z}));
            channels.at(n * 3 + 1).member("values").push(arr({p.r.x, p.r.y, p.r.z, p.r.w}));
            channels.at(n * 3 + 2).member("values").push(arr({p.s.x, p.s.y, p.s.z}));
        }
    }
    clip.set("id", Json::string(request.getStr("clip", "Baked")));
    clip.set("channels", channels);
    return clip;
}
} // namespace nemi::modeling
