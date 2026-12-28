// Modeling library: parametric object generators (docs/modeling.md, "Generators"; header Generators.h).
//
// engine/fledge/generators.fdg makes the nodes and materials of each kind: lists of elements (boxes, skeleton tubes,
// foliage cards), plus cone / sphere / volumeCsg / sweep nodes where those fit better. This file puts them into documents
// and meshes the elements. A fence along a curve takes its points from the curves (sampleCurve).
//
// GPU-TWIN: exempt — layout is control code (a few hundred elements decided by branching rules); the bulk
// meshing of the emitted elements has its twin in GpuGenerators.h (modeling.generator_mesh), rocks reuse the
// modeling.sdf_field / modeling.volume_mesh twins and conifer / canopy roughness the modeling.mesh_displace twin.
#include <nemilib/modeling/Generators.h>
#include <nemilib/modeling/Modeling.h>
#include "engine/fledge/Generators.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace nemi::modeling {
namespace {

struct Kind {
    std::string id;
    std::vector<std::pair<std::string, float>> parameters; // name and default
};
const Json& catalogJson() {
    static const Json catalog = Json::parse(fledge::generatorKinds());
    return catalog;
}
const std::vector<Kind>& kinds() {
    static const std::vector<Kind> all = [] {
        std::vector<Kind> out;
        for (auto& k : catalogJson()["kinds"].items()) {
            Kind& kind = out.emplace_back(Kind{k.getStr("id"), {}});
            for (auto& p : k["parameters"].items()) kind.parameters.emplace_back(p.getStr("name"), number(p["default"], 0, "default"));
        }
        return out;
    }();
    return all;
}
int findKind(const std::string& id) {
    for (size_t i = 0; i < kinds().size(); ++i)
        if (id == kinds()[i].id) return int(i);
    require(false, "unknown generator '" + id + "' (building, room, stairs, fence, tree, bush, rock)");
    return 0;
}

std::vector<float> resolve(int which, const Json& given, uint64_t seed, bool vary) {
    const Kind& kind = kinds()[size_t(which)];
    require(given.isNull() || given.isObject(), "generator parameters must be an object");
    for (auto& [k, v] : given.members()) {
        bool known = false;
        for (auto& p : kind.parameters) known = known || k == p.first;
        require(known, "generator '" + kind.id + "' has no parameter '" + k + "'");
    }
    std::vector<float> wanted;
    for (auto& [name, usual] : kind.parameters)
        wanted.push_back(given.has(name) ? number(given[name], usual, name) : std::numeric_limits<float>::quiet_NaN());
    auto settled = fledge::generatorSettings(which, seed, vary, wanted);
    require(settled.failure.empty(), settled.failure);
    return std::move(settled.values);
}

Json num(float v) { return Json::number(double(v), 5); }

// The path of a fence in the XZ plane: a curve (docs/modeling.md "Curves": catmullRom, bezier, circle, rect, rounded
// polyline), resampled by arclength so posts stand at even spacing along it, or a list of points.
std::vector<fledge::FlatPoint> fencePath(const Json& path, float postSpacing) {
    std::vector<fledge::FlatPoint> out;
    if (path.isObject()) {
        const CurveSamples probe = sampleCurve(path, 2);
        require(probe.points.size() >= 2 && !probe.length.empty(), "fence path curve is empty");
        const float total = probe.length.back();
        require(total > 0.05f && total <= 5000, "fence path length must be 0.05..5000 m");
        Json spec = path;
        const int n = std::clamp(int(std::ceil(total / std::max(.25f, postSpacing * .5f))), 2, 1024);
        spec.set("resample", Json::number(int64_t(probe.closed ? n : n + 1)));
        const CurveSamples c = sampleCurve(spec, 2);
        for (auto& q : c.points) out.push_back({q.x, q.y});
        if (c.closed && !c.points.empty()) out.push_back({c.points[0].x, c.points[0].y});
    } else if (path.isArray() && path.size() >= 2) {
        require(path.size() <= 256, "fence path has at most 256 points");
        for (auto& p : path.items()) {
            require(p.isArray() && p.size() == 2, "fence path points are [x, z]");
            out.push_back({number(p[0], 0, "path"), number(p[1], 0, "path")});
        }
    }
    return out;
}

// {"materials", "nodes"}
Json run(int which, const std::vector<float>& settings, uint64_t seed, const Json& spec) {
    const Kind& kind = kinds()[size_t(which)];
    std::vector<fledge::FlatPoint> way;
    if (kind.id == "fence")
        for (size_t i = 0; i < settings.size(); ++i)
            if (kind.parameters[i].first == "postSpacing") way = fencePath(spec["path"], settings[i]);
    return Json::parse(fledge::generateModel(which, seed, settings, way));
}
uint64_t seedOf(const Json& v) {
    if (v.isNull()) return 1;
    require(v.isNumber() && v.toDouble() >= 0 && v.toDouble() <= 2147483647.0 && std::floor(v.toDouble()) == v.toDouble(),
            "generator seed must be an integer in [0, 2147483647]");
    return uint64_t(v.toDouble());
}
// Generator parameters may reference document parameters ({"param": name, scale?, offset?}).
Json bindDocumentParameters(const Json& given, const Json& docParameters) {
    if (!given.isObject()) return given;
    auto out = Json::object();
    for (auto& [k, v] : given.members()) {
        if (v.isObject() && v.has("param")) {
            const auto name = v.getStr("param");
            require(docParameters.has(name), "generator parameter '" + k + "' references unknown parameter '" + name + "'");
            out.set(k, Json::number(double(number(docParameters[name], 0, name) * number(v["scale"], 1, "scale") + number(v["offset"], 0, "offset")), 6));
        } else {
            out.set(k, v);
        }
    }
    return out;
}
} // namespace

Json generatorCatalog() { return catalogJson(); }

Json generateDocument(const std::string& kindId, const Json& parameters, uint64_t seed, const Json& options) {
    const int which = findKind(kindId);
    const Kind& kind = kinds()[size_t(which)];
    require(options.isNull() || options.isObject(), "generator options must be an object");
    require(seed <= 2147483647ull, "generator seed must be an integer in [0, 2147483647]");
    const bool vary = options["vary"].boolean(true), expanded = options["expanded"].boolean(true);
    const auto settings = resolve(which, parameters, seed, vary);
    Json doc = emptyDocument();
    auto resolved = Json::object();
    for (size_t i = 0; i < settings.size(); ++i) resolved.set(kind.parameters[i].first, num(settings[i]));
    doc.set("generated", Json::object());
    doc.member("generated").set("kind", Json::string(kind.id));
    doc.member("generated").set("seed", Json::number(int64_t(seed)));
    doc.member("generated").set("parameters", resolved);
    if (!expanded) {
        auto node = Json::object();
        node.set("id", Json::string(kind.id));
        auto g = Json::object();
        g.set("kind", Json::string(kind.id));
        g.set("seed", Json::number(int64_t(seed)));
        g.set("parameters", resolved);
        if (options.has("path")) g.set("path", options["path"]);
        node.set("generator", g);
        doc.member("nodes").push(node);
        return doc;
    }
    const Json made = run(which, settings, seed, options);
    doc.set("materials", made["materials"]);
    doc.set("nodes", made["nodes"]);
    return doc;
}

Json generatorVariants(const std::string& kind, const Json& parameters, uint64_t seed, int count, const Json& options) {
    require(count >= 1 && count <= 64, "variant count must be 1..64");
    auto out = Json::array();
    for (int i = 0; i < count; ++i) {
        const uint64_t s = fledge::generatorVariant(seed, i);
        Json doc = generateDocument(kind, parameters, s, options);
        auto e = Json::object();
        e.set("seed", Json::number(int64_t(s)));
        e.set("parameters", doc["generated"]["parameters"]);
        e.set("document", doc);
        out.push(e);
    }
    return out;
}

Json expandGenerators(const Json& doc) {
    bool any = false;
    for (auto& n : doc["nodes"].items()) any = any || n.has("generator");
    if (!any) return doc;
    Json next = doc;
    auto nodes = Json::array();
    Json materials = doc["materials"].isArray() ? doc["materials"] : Json::array();
    int generators = 0;
    for (auto& n : doc["nodes"].items()) {
        if (!n.has("generator")) {
            nodes.push(n);
            continue;
        }
        require(++generators <= 64, "a document has at most 64 generator nodes");
        const Json& g = n["generator"];
        require(g.isObject(), "generator must be an object");
        require(!n.has("geometry") && !n.has("instance"), "generator node '" + n.getStr("id") + "' cannot also have geometry or instance");
        const int which = findKind(g.getStr("kind"));
        const uint64_t seed = seedOf(g["seed"]);
        const auto settings = resolve(which, bindDocumentParameters(g["parameters"], doc["parameters"]), seed, g["vary"].boolean(true));
        const Json made = run(which, settings, seed, g);
        const std::string id = n.getStr("id");
        const Json map = g["materials"].isObject() ? g["materials"] : Json::object();
        auto matId = [&](const std::string& name) { return map.has(name) ? map.getStr(name) : id + "." + name; };
        for (auto& m : made["materials"].items()) {
            if (map.has(m.getStr("id"))) continue;
            Json mm = m;
            mm.set("id", Json::string(matId(m.getStr("id"))));
            bool exists = false;
            for (auto& e : materials.items()) exists = exists || e.getStr("id") == mm.getStr("id");
            if (!exists) materials.push(mm);
        }
        Json group = n;
        group.erase("generator");
        nodes.push(group);
        for (auto& child : made["nodes"].items()) {
            Json c = child;
            c.set("id", Json::string(id + "." + child.getStr("id")));
            c.set("parent", Json::string(id));
            c.set("material", Json::string(matId(child.getStr("material"))));
            nodes.push(c);
        }
    }
    require(nodes.size() <= 512, "expanded document exceeds 512 nodes");
    next.set("nodes", nodes);
    next.set("materials", materials);
    return next;
}

bool generatorGeometry(const Json& s, Mesh& m) {
    const auto kind = s.getStr("kind");
    auto rows = [&](const char* key, size_t width, size_t cap) {
        const Json& list = s[key];
        require(list.isArray() && list.size() >= 1 && list.size() <= cap, kind + " needs 1.." + std::to_string(cap) + " " + key);
        std::vector<std::vector<float>> out;
        out.reserve(list.size());
        for (auto& row : list.items()) {
            require(row.isArray() && (row.size() == width || (kind == "boxes" && (row.size() == 6 || row.size() == 9 || row.size() == 11))),
                    kind + " " + key + " entries have " + std::to_string(width) + " numbers");
            std::vector<float> e;
            for (auto& x : row.items()) e.push_back(number(x, 0, key));
            out.push_back(std::move(e));
        }
        return out;
    };
    auto emit = [&](const GenVertex& g) {
        ModelVertex v{};
        v.pos = g.p;
        v.nrm = g.n;
        v.uv = g.uv;
        m.vertices.push_back(v);
    };
    if (kind == "boxes") {
        for (auto& e : rows("boxes", 13, 20000)) {
            GenBox b{0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0};
            for (size_t i = 0; i < e.size(); ++i) b[i] = e[i];
            require(b[3] > 0 && b[4] > 0 && b[5] > 0, "box sizes must be positive");
            require(b[9] >= 0 && b[9] <= 1 && b[10] >= 0 && b[10] <= 1, "box tapers must be 0..1");
            require(std::abs(b[11]) <= 1 && std::abs(b[12]) <= 1, "box shifts must be -1..1");
            const uint32_t base = uint32_t(m.vertices.size());
            for (uint32_t k = 0; k < kGenBoxVertices; ++k) emit(genBoxVertex(b, k));
            genQuadIndices(m.indices, base, 6);
        }
        return true;
    }
    if (kind == "skeleton") {
        const int64_t sides = s.getInt("sides", 7);
        require(sides >= 3 && sides <= 16, "skeleton sides must be 3..16");
        for (auto& e : rows("segments", 8, 20000)) {
            GenTube t;
            std::copy(e.begin(), e.end(), t.begin());
            require(t[6] > 0 && t[7] > 0, "skeleton radii must be positive");
            const uint32_t base = uint32_t(m.vertices.size());
            for (uint32_t k = 0; k < genTubeVertices(uint32_t(sides)); ++k) emit(genTubeVertex(t, k, uint32_t(sides)));
            genTubeIndices(m.indices, base, uint32_t(sides));
        }
        return true;
    }
    if (kind == "foliage") {
        for (auto& e : rows("cards", 8, 20000)) {
            GenCard c;
            std::copy(e.begin(), e.end(), c.begin());
            require(c[6] > 0, "foliage card size must be positive");
            const uint32_t base = uint32_t(m.vertices.size());
            for (uint32_t k = 0; k < kGenCardVertices; ++k) emit(genCardVertex(c, k));
            genQuadIndices(m.indices, base, 6);
        }
        return true;
    }
    return false;
}

} // namespace nemi::modeling
