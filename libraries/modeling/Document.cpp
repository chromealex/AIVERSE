#include "FledgeMesh.h"
#include <nemilib/modeling/Generators.h>
#include <nemilib/modeling/Joints.h>
#include "engine/render/AnimationGraph.h"
#include "engine/render/fledge/ModelTaker.h"
#include <bit>
#include <cmath>
namespace nemi::modeling {
using namespace fledge::detail;

void require(bool c, const std::string &s) {
    if (!c)
        throw std::runtime_error("modeling: " + s);
}
float number(const Json &v, float d, const std::string &p) {
    if (v.isNull())
        return d;
    require(v.isNumber() && std::isfinite(v.toDouble()) && std::abs(v.toDouble()) <= 1000000,
            p + ": expected finite number within +/-1000000");
    return float(v.toDouble());
}
float3 vector3(const Json &v, float3 d, const std::string &p) {
    if (v.isNull())
        return d;
    require(v.isArray() && v.size() == 3, p + ": expected three numbers");
    return {number(v[0], 0, p), number(v[1], 0, p), number(v[2], 0, p)};
}
// All of it is Fledge: model_build.fdg, model_paint.fdg, document_edit.fdg, document_parts.fdg, document_joints.fdg and document_tools.fdg.
Json evaluateDocument(const Json& doc) { return done("values", {doc}); }
Json emptyDocument() { return done("empty"); }
Json robotDocument() { return done("robot"); }
Json catalog() { return done("catalog"); }
Json edit(const Json& doc, const Json& commands) { return done("edit", {doc, commands}); }
Json builtinParts() { return done("parts"); }
Json expandParts(const Json& doc) { return done("expand", {doc}); }
Json textureBakeCatalog() { return done("bakes"); }
Json jointCatalog() { return done("joint kinds"); }
Json applyJoints(const Json& doc) { return done("joined", {doc}); }
Json jointList(const Json& doc) { return done("joints", {doc}); }
Json setJointValues(const Json& doc, const Json& values, bool clamp) { return done("joint values", {doc, values, Json::fromBool(clamp)}); }
Json setJoint(const Json& doc, const std::string& node, const Json& spec) { return done("joint", {doc, word(node), spec}); }
Json jointClip(const Json& doc, const Json& request) { return done("joint clip", {doc, request}); }
Json mirrorNode(const Json& doc, const std::string& node, const std::string& newId, const std::string& axis) {
    return done("mirror", {doc, word(node), word(newId), word(axis)});
}
Json generatorCatalog() { return done("generators"); }
Json expandGenerators(const Json& doc) { return done("grow", {doc}); }
Json generateDocument(const std::string& kind, const Json& parameters, uint64_t seed, const Json& options) {
    return done("generate", {word(kind), parameters, Json::number(int64_t(std::min<uint64_t>(seed, INT64_MAX))), options});
}
Json generatorVariants(const std::string& kind, const Json& parameters, uint64_t seed, int count, const Json& options) {
    return done("variants", {word(kind), parameters, Json::number(int64_t(seed)), Json::number(int64_t(count)), options});
}
namespace {
// A build in the middle: the pieces of the model, and the meshes that earlier builds left.
struct Building : render::taking::ModelTaker {
    Building(Model& to, GeometryCache* cache) : ModelTaker(to), cache(cache) {}

    std::vector<std::string> said{};
    GeometryCache* cache;
    Mesh known{}; // the last that was found
    std::string key{}; // of `made`
    Mesh made{};

    int find(const std::string& text) {
        store();
        if (!cache) return -1;
        const std::lock_guard lock(cache->mutex);
        const auto it = cache->meshes.find(text);
        if (it == cache->meshes.end()) return -1;
        known = it->second;
        return int(known.vertices.size());
    }
    void store() {
        if (cache && !key.empty()) {
            const std::lock_guard lock(cache->mutex);
            while (!cache->meshes.empty() && cache->vertices + made.vertices.size() > 500000) {
                const auto it = cache->meshes.begin();
                cache->vertices -= it->second.vertices.size();
                cache->meshes.erase(it);
            }
            const size_t count = made.vertices.size();
            if (cache->meshes.emplace(std::move(key), std::move(made)).second) cache->vertices += count;
        }
        key.clear();
        made = {};
    }
};
} // namespace

// engine/fledge/model_build.fdg.
Build build(const Json& input, const std::atomic<bool>* cancel, GeometryCache* cache) {
    using render::taking::function;
    auto model = std::make_unique<Model>();
    model->path = "authoring";
    Building b(*model, cache);
    Shelf shelf(cancel);
    const Asked asked(input);
    {
        const ThreadMemory memory;
        fl_arr_DraftVertex vertices{};
        const int32_t failed = render::taking::pieces(b, [&](auto... piece) {
            return nemi_fdg_modeling_build(
                asked.texts(), asked.rows(), shelf.stopped(), shelf.open(), shelf.part(),
                function<[](Building& b, fl_str s) { b.said.push_back(text(s)); }>(b),
                function<[](Building& b, fl_str name, int32_t width, bool repeat, fl_str pixels) { return int32_t(b.draw(text(name), width, repeat, text(pixels))); }>(b),
                function<[](Building& b, fl_str key) { return int32_t(b.find(text(key))); }>(b),
                function<[](Building& b) { return int32_t(b.known.indices.size()); }>(b),
                function<[](Building& b, int32_t i) { return std::bit_cast<Full>(b.known.vertices[size_t(i)]); }>(b),
                function<[](Building& b, int32_t i) { return int32_t(b.known.indices[size_t(i)]); }>(b),
                function<[](Building& b, fl_str key) { b.key = b.cache ? text(key) : ""; }>(b),
                function<[](Building& b, Full p) { if (b.cache) b.made.vertices.push_back(std::bit_cast<ModelVertex>(p)); }>(b),
                function<[](Building& b, int32_t c) { if (b.cache) b.made.indices.push_back(uint32_t(c)); }>(b), piece..., &vertices);
        });
        b.store();
        if (b.error) std::rethrow_exception(b.error);
        shelf.need(failed);
        b.finish(vertices);
    }
    model->finalize();
    const Json graph = Json::parse(b.said.at(1));
    if (!graph.isNull()) AnimationGraph::compile(*model, graph);
    Json report = Json::parse(b.said[0]);
    Json bounds = Json::object();
    const auto corner = [](float3 p) {
        auto j = Json::array();
        for (float v : {p.x, p.y, p.z}) j.push(Json::number(double(v), 8));
        return j;
    };
    bounds.set("min", corner(model->boundsMin));
    bounds.set("max", corner(model->boundsMax));
    report.set("bounds", bounds);
    return {std::move(model), report};
}
} // namespace nemi::modeling
