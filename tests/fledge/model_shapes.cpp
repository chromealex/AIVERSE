// The modeling library (libraries/modeling) over the parts of it that are in Fledge: mesh_brush.fdg, joint_reach.fdg, paint_bake.fdg,
// element_mesh.fdg, fur_coat.fdg, view_draw.fdg, view_match.fdg. The digests come from the C++ that these took the place of. With a file as the second argument it
// writes a digest for each case, to find the first one that differs.
#include "engine/core/Hash.h"
#include <nemilib/modeling/AssetPack.h>
#include <nemilib/modeling/Fur.h>
#include <nemilib/modeling/Generators.h>
#include <nemilib/modeling/Inspector.h>
#include <nemilib/modeling/ImageMatch.h>
#include <nemilib/modeling/Joints.h>
#include <nemilib/modeling/JointSweep.h>
#include <nemilib/modeling/MeshOps.h>
#include <nemilib/modeling/Modeling.h>
#include <nemilib/modeling/Outline.h>
#include <nemilib/modeling/Sculpt.h>
#include <nemilib/modeling/SculptDocument.h>
#include <nemilib/modeling/TextureBake.h>

#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>

using namespace nemi;
using namespace nemi::modeling;
namespace nemi::platform {
bool readContentFile(const std::string&, std::string&) { return false; }
} // namespace nemi::platform

namespace {

uint64_t state, sum;
FILE* list = nullptr;
std::filesystem::path examples;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
float part(float low, float high) { return low + (high - low) * float(pick(0, 1 << 20)) / float(1 << 20); }
float3 three(float low, float high) {
    const float x = part(low, high), y = part(low, high), z = part(low, high);
    return {x, y, z};
}
float3 way() { return normalize(three(-1, 1)); }
void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v == 0 ? 0.f : v))); }
void add(float3 v) { add(v.x), add(v.y), add(v.z); }
void add(const float4& v) { add(v.x), add(v.y), add(v.z), add(v.w); }
void add(const std::array<float, 4>& v) { for (float x : v) add(x); }
void add(const std::string& s) {
    uint64_t h = s.size();
    for (char c : s) h = (h ^ uint8_t(c)) * 1099511628211ull;
    add(h);
}
template <class T> void addBytes(const std::vector<T>& v) { add(std::string(reinterpret_cast<const char*>(v.data()), v.size() * sizeof(T))); }

void note(const std::string& what) {
    if (std::getenv("SAY")) std::printf("^ %s\n", what.c_str());
    if (list) std::fprintf(list, "%016llx %s\n", (unsigned long long)sum, what.c_str()), sum = 0;
}
// What is not the same in every run is left out.
void put(const Json& j);
void add(const Json& j) {
    if (std::getenv("SAY")) std::printf("%s\n", j.dump(-1).c_str());
    put(j);
}
void put(const Json& j) {
    if (j.isObject()) {
        for (const auto& [k, v] : j.members()) if (k != "milliseconds") add(k), put(v);
    } else if (j.isArray()) {
        add(uint64_t(j.size()));
        for (const auto& v : j.items()) put(v);
    } else add(j.dump(-1));
}

void add(const Mesh& m) {
    add(uint64_t(m.vertices.size()));
    for (const auto& v : m.vertices) add(v.pos), add(v.nrm), add(v.uv.x), add(v.uv.y), add(uint64_t(v.color));
    addBytes(m.indices);
}

uint32_t wordAt(const std::string& s, size_t at) {
    uint32_t v = 0;
    std::memcpy(&v, s.data() + at, 4);
    return v;
}
// A .glb with pictures by what it says: PNG files of the same picture may be packed in another way.
void addFile(const std::string& glb) {
    const size_t length = wordAt(glb, 12);
    const Json root = Json::parse(glb.substr(20, length));
    if (!root["images"].size()) return add(glb);
    const std::string all = glb.substr(28 + length);
    const auto bytes = [&](const Json& view) { return all.substr(size_t(root["bufferViews"][size_t(view.integer())]["byteOffset"].integer()), size_t(root["bufferViews"][size_t(view.integer())]["byteLength"].integer())); };
    for (const auto& [k, v] : root.members()) if (k != "bufferViews" && k != "buffers") add(k), put(v);
    for (const auto& a : root["accessors"].items()) add(bytes(a["bufferView"]));
    for (const auto& i : root["images"].items()) {
        Image image;
        add(uint64_t(decodeImage(bytes(i["bufferView"]), image)));
        add(uint64_t(image.width)), add(uint64_t(image.height)), addBytes(image.rgba);
    }
}

bool attempt(const std::function<void()>& what) {
    try {
        what();
        return true;
    } catch (const std::exception& e) {
        std::string said = e.what();
        if (said.starts_with("modeling: ")) said.erase(0, 10);
        if (std::getenv("SAY")) std::printf("%s\n", said.c_str());
        add(said);
        return false;
    }
}

Json at(const char* text) { return Json::parse(text); }
Json num(float v) { return Json::number(double(v), 4); }
Json row(std::initializer_list<float> v) {
    auto a = Json::array();
    for (float x : v) a.push(num(x));
    return a;
}

Mesh bumpy() {
    auto g = Json::object();
    const bool ball = once(2);
    g.set("kind", Json::string(ball ? "sphere" : once(3) ? "cylinder" : "bevelBox"));
    g.set("rings", Json::number(pick(5, 24)));
    g.set("segments", Json::number(pick(6, 30)));
    g.set("radius", num(part(.4f, 1.2f)));
    auto m = geometry(g);
    if (once(3)) m.indices.resize(m.indices.size() / 6 * 3); // open
    return m;
}

void brushes() {
    for (int turn = 0; turn < 60; ++turn) {
        const auto t = meshTopology(bumpy());
        std::vector<SculptDab> dabs;
        for (int64_t k = pick(1, 6); k > 0; --k) {
            SculptStroke s;
            s.brush = SculptBrush(pick(0, 5));
            s.sign = once(2) ? 1.f : -1.f;
            s.radius = part(.05f, .7f);
            s.strength = part(0, 1);
            s.spacing = part(.1f, 1.5f);
            s.symmetry = uint32_t(pick(0, 7));
            float3 p = way();
            for (int64_t n = pick(0, 9); n > 0; --n) {
                s.points.push_back({p, once(9) ? float3{} : way(), part(-.1f, 1.2f)});
                if (!once(5)) p = p + three(-.3f, .3f);
            }
            const auto made = sculptDabs(s);
            for (const auto& d : made) add(d.center), add(d.normal), add(d.radius), add(d.strength), add(d.sign), add(uint64_t(d.brush)), add(uint64_t(d.clip));
            dabs.insert(dabs.end(), made.begin(), made.end());
        }
        note("dabs " + std::to_string(turn));
        for (const auto& v : sculptApply(t, sculptState(t.positions), dabs)) add(v);
        note("sculpt " + std::to_string(turn));
        for (const auto& p : smoothStep(t, t.positions, part(-1, 1), once(2))) add(p);
        for (const auto& p : taubinSmooth(t, t.positions, int(pick(1, 9)), part(0, 1), part(-1, 0), once(2))) add(p);
        for (float v : weldedCurvature(t)) add(v);
        note("smooth " + std::to_string(turn));
        const DisplaceOptions o{!once(6), part(-.2f, .2f), once(9) ? 40000.f : part(.5f, 30), int(pick(-9, 9)), int(pick(1, 8))};
        if (const auto moved = displaceAlongNormals(t, t.positions, o)) for (const auto& p : *moved) add(p);
        const auto one = displacement(o, three(-20, 20));
        add(one ? *one : -7.f);
        note("displace " + std::to_string(turn));
    }
}

void joints() {
    for (int turn = 0; turn < 60; ++turn) {
        JointSweepInput in;
        in.movingPoints = uint32_t(pick(1, 20)), in.otherPoints = uint32_t(pick(0, 20));
        in.movingTriangles = uint32_t(pick(1, 20)), in.otherTriangles = uint32_t(pick(0, 20));
        in.samples = uint32_t(pick(1, 5));
        const auto four = [](float3 p) { return std::array<float, 4>{p.x, p.y, p.z, 0}; };
        const auto spot = [&] { return once(3) ? float3{float(pick(-2, 2)), float(pick(-2, 2)), float(pick(-2, 2))} : three(-2, 2); };
        for (uint32_t i = 0; i < in.movingPoints + in.otherPoints; ++i) in.points.push_back(four(spot()));
        for (uint32_t i = 0; i < 3 * (in.movingTriangles + in.otherTriangles); ++i) in.triangles.push_back(four(spot()));
        for (uint32_t k = 0; k < in.samples; ++k) {
            const auto m = mat4::trs(three(-1, 1), quat::axisAngle(way(), part(-3, 3)), {1, 1, 1});
            for (const auto& x : {m, m.inverse()})
                for (int r = 0; r < 3; ++r) in.transforms.push_back({x.at(r, 0), x.at(r, 1), x.at(r, 2), x.at(r, 3)});
        }
        std::vector<float> distance;
        std::vector<uint32_t> inside;
        jointSweepAll(in, distance, inside);
        for (float d : distance) add(d);
        addBytes(inside);
        const uint32_t item = uint32_t(pick(0, in.items() - 1));
        float d;
        uint32_t i;
        jointSweepItem(in, item, d, i);
        add(d), add(uint64_t(i));
        note("joint " + std::to_string(turn));
    }
}

void bakes() {
    for (int turn = 0; turn < 24; ++turn) {
        auto m = bumpy();
        const auto t = meshTopology(m);
        const auto k = weldedCurvature(t);
        std::vector<float3> p, n;
        std::vector<float> c;
        for (size_t v = 0; v < m.vertices.size(); ++v) {
            p.push_back(m.vertices[v].pos), n.push_back(normalize(m.vertices[v].nrm + three(-.1f, .1f))), c.push_back(k[t.remap[v]]);
        }
        const auto source = makeBakeSource(p, n, c, m.indices, uint32_t(once(4) ? 0 : pick(1, 40)));
        add(uint64_t(source.nodes.size()));
        addBytes(source.nodes);
        addBytes(source.tris);
        addBytes(source.directions);
        addBytes(source.rotations);
        note("source " + std::to_string(turn));
        const BakeTraceSettings reach{part(.01f, .4f), part(.05f, 1), 2e-5f};
        WearSettings w;
        const auto layer = [] { return WearLayer{three(0, 1), once(4) ? 0.f : part(0, 1), part(0, 1), part(0, 1), part(.1f, 1)}; };
        w.baseColor = three(0, 1), w.roughness = part(0, 1), w.metallic = part(0, 1), w.curvatureRadius = part(.01f, 2), w.noiseFrequency = part(1, 20);
        w.chipFrequency = part(1, 60), w.seed = int(pick(-9, 99)), w.edge = layer(), w.dirt = layer(), w.chips = layer();
        for (int i = 0; i < 400; ++i) {
            const size_t a = size_t(pick(0, int64_t(p.size()) - 1));
            BakeTexel x;
            x.pos = bakeF4(p[a] + three(-.05f, .05f)), x.nrm = bakeF4(normalize(n[a] + three(-.2f, .2f))), x.tan = bakeF4(once(20) ? float3{} : way(), once(2) ? 1.f : -1.f);
            x.key = {uint32_t(pick(0, 1 << 22)), 0, 0, 0};
            const auto s = bakeTraceTexel(source, x, reach);
            add(s.normal), add(s.surface), add(s.position);
            note("look " + std::to_string(turn) + " " + std::to_string(i));
            const auto worn = bakeWearTexel(s, w);
            add(worn.color), add(worn.extra);
            note("wear " + std::to_string(turn) + " " + std::to_string(i));
        }
    }
}

void elements() {
    for (int turn = 0; turn < 300; ++turn) {
        GenBox b;
        for (size_t i = 0; i < b.size(); ++i) b[i] = i < 3 ? part(-9, 9) : i < 6 ? part(.01f, 4) : i < 9 ? part(-4, 4) : once(3) ? 0.f : i < 11 ? part(0, 1) : part(-1, 1);
        for (uint32_t k = 0; k < kGenBoxVertices; ++k) { const auto v = genBoxVertex(b, k); add(v.p), add(v.n), add(v.uv.x), add(v.uv.y); }
        const float3 from = three(-9, 9), to = once(9) ? from : once(5) ? from + float3{0, part(.1f, 3), 0} : from + three(-2, 2);
        const GenTube t{from.x, from.y, from.z, to.x, to.y, to.z, part(.01f, 1), part(.01f, 1)};
        const uint32_t sides = uint32_t(pick(3, 16));
        for (uint32_t k = 0; k < genTubeVertices(sides); ++k) { const auto v = genTubeVertex(t, k, sides); add(v.p), add(v.n), add(v.uv.x), add(v.uv.y); }
        const float3 up = once(5) ? float3{0, 1, 0} : way();
        const GenCard c{from.x, from.y, from.z, up.x, up.y, up.z, part(.1f, 2), part(-7, 7)};
        for (uint32_t k = 0; k < kGenCardVertices; ++k) { const auto v = genCardVertex(c, k); add(v.p), add(v.n), add(v.uv.x), add(v.uv.y); }
        note("element " + std::to_string(turn));
    }
    for (int turn = 0; turn < 60; ++turn) {
        FurTile t;
        t.size = 64u << pick(0, 3), t.columns = uint32_t(pick(8, t.size / 2)), t.rows = uint32_t(pick(2, t.size / 4)), t.seed = uint32_t(pick(0, 1000000));
        t.density = part(0, 1), t.comb = part(-1, 1), t.variation = part(0, 1), t.style = float(pick(0, 3)), t.occlusion = once(3) ? 0.f : part(0, 1);
        add(uint64_t(validFurTile(t)));
        for (int i = 0; i < 200; ++i) {
            const auto s = furTexel(t, uint32_t(pick(0, int64_t(t.size) * t.size - 1)));
            add(s.tone), add(s.coverage), add(s.slopeX), add(s.slopeY);
        }
        note("fur " + std::to_string(turn));
    }
}

// A model with everything that comes from it.
void model(const Json& doc, const std::string& name) {
    std::unique_ptr<Model> m;
    const bool made = attempt([&] {
        auto b = build(doc);
        add(b.report);
        m = std::move(b.model);
    });
    if (made && m) {
        note(name + " report");
        attempt([&] { addFile(exportGlb(*m)); });
        for (const auto& image : m->images) addBytes(image.rgba);
        note(name + " file");
        attempt([&] { add(describeModel(*m)); });
        attempt([&] { add(collisionShapes(*m)); });
        note(name + " shapes");
    } else note(name + " refused");
}

Json shape() {
    auto g = Json::object();
    switch (pick(0, 6)) {
    case 0: g.set("kind", Json::string("sphere")), g.set("rings", Json::number(pick(4, 14))), g.set("segments", Json::number(pick(5, 16))); break;
    case 1: g.set("kind", Json::string("cylinder")), g.set("segments", Json::number(pick(3, 16))); break;
    case 2: g.set("kind", Json::string("bevelBox")), g.set("size", row({part(.4f, 2), part(.4f, 2), part(.4f, 2)})); break;
    case 3: g = at(R"({"kind":"lathe","profile":{"type":"catmullRom","points":[[0,-0.5],[0.5,-0.4],[0.3,0.1],[0.4,0.5],[0,0.6]],"samples":4},"segments":14})"); break;
    case 4: g = at(R"({"kind":"sweep","profile":{"type":"rect","size":[0.3,0.2],"round":0.05},"path":{"type":"bezier","points":[[0,0,0],[0,1,0],[1,1,0],[1,1,1]],"samples":6},"twist":40,"caps":true})"); break;
    case 5: g = at(R"({"kind":"boxes","boxes":[[0,0,0,1,0.2,1],[0,0.4,0,0.3,0.7,0.3,0.2,0.4,0],[0,1,0,1,0.4,1,0,0.3,0,0,0.5,0.2,-1]]})"); break;
    default: g.set("kind", Json::string("box")), g.set("size", row({part(.4f, 2), part(.4f, 2), part(.4f, 2)}));
    }
    auto list = Json::array();
    for (int64_t n = pick(0, 3); n > 0; --n) {
        auto o = Json::object();
        const auto kind = [&](const char* k) { o.set("kind", Json::string(k)); };
        switch (pick(0, 13)) {
        case 0: kind("weld"), o.set("distance", num(part(.0001f, .1f))); break;
        case 1: kind("smooth"), o.set("iterations", Json::number(pick(1, 12))), o.set("pinBoundary", Json::fromBool(once(2))); break;
        case 2: kind("displace"), o.set("amplitude", num(part(-.1f, .1f))), o.set("octaves", Json::number(pick(1, 5))), o.set("seed", Json::number(pick(0, 99))); break;
        case 3: kind("solidify"), o.set("thickness", num(part(.01f, .1f))); break;
        case 4: kind("decimate"), o.set("ratio", num(part(.2f, 1))); break;
        case 5: kind("extrude"), o.set("select", at(R"({"normal":[0,1,0],"angle":40})")), o.set("distance", num(part(-.2f, .3f))), o.set("scale", num(part(.4f, 1.3f))); break;
        case 6: kind("unwrap"), o.set("resolution", Json::number(int64_t(256))); break;
        case 7: kind("subdivide"); break;
        case 8: kind("smoothSubdivision"); break;
        case 9: kind("bevelEdges"), o.set("amount", num(part(.01f, .08f))), o.set("segments", Json::number(pick(1, 4))); break;
        case 10: kind("symmetrize"), o.set("axis", Json::string(once(2) ? "x" : "z")); break;
        case 11: kind("uv"), o.set("mode", Json::string(once(2) ? "box" : "cylindrical")); break;
        case 12: kind("mirror"), o.set("axis", Json::string("y")), o.set("offset", row({0, 2, 0})); break;
        default: {
            kind("sculpt"), o.set("showMask", Json::fromBool(once(2)));
            auto strokes = Json::array();
            for (int64_t k = pick(1, 3); k > 0; --k) {
                SculptStroke s;
                s.brush = SculptBrush(pick(0, 4)), s.radius = part(.1f, .6f), s.strength = part(.1f, 1), s.symmetry = uint32_t(pick(0, 7));
                auto stroke = Json::object();
                const char* names[] = {"pull", "smooth", "flatten", "mask", "maskInvert"};
                stroke.set("brush", Json::string(names[size_t(s.brush)])), stroke.set("radius", num(s.radius)), stroke.set("strength", num(s.strength));
                if (once(2)) stroke.set("symmetry", Json::string("xz"));
                auto points = Json::array();
                for (int64_t q = pick(1, 5); q > 0; --q) { const auto a = three(-1, 1), b = way(); points.push(row({a.x, a.y, a.z, b.x, b.y, b.z, part(0, 1)})); }
                stroke.set("points", points), strokes.push(stroke);
            }
            o.set("strokes", strokes);
        }
        }
        list.push(o);
    }
    g.set("modifiers", list);
    return g;
}

void shapes() {
    for (int turn = 0; turn < 160; ++turn) {
        const Json g = shape();
        attempt([&] { add(geometry(g)); });
        note("shape " + std::to_string(turn) + " " + (list ? g.dump(-1) : ""));
    }
}

std::string text(const std::filesystem::path& p) {
    std::ifstream in(p, std::ios::binary);
    std::stringstream s;
    s << in.rdbuf();
    return s.str();
}
std::vector<std::filesystem::path> files(const char* folder, const char* kind) {
    std::vector<std::filesystem::path> out;
    for (const auto& e : std::filesystem::directory_iterator(examples / folder)) if (e.path().extension() == kind) out.push_back(e.path());
    std::sort(out.begin(), out.end());
    return out;
}

void furs() {
    for (int turn = 0; turn < 40; ++turn) {
        auto f = Json::object();
        const char* styles[] = {"short", "natural", "spotted", "wavy"};
        const char* flows[] = {"v", "-v", "u", "-u"};
        f.set("style", Json::string(styles[pick(0, 3)])), f.set("flow", Json::string(flows[pick(0, 3)])), f.set("size", Json::number(int64_t(64)));
        f.set("tufts", Json::number(pick(0, 500))), f.set("seed", Json::number(pick(0, 9999))), f.set("length", num(part(.02f, .2f))), f.set("radius", num(.004f));
        for (const char* k : {"density", "relief", "variation", "occlusion", "softness", "clump", "guard", "shadowDiffusion"}) if (once(2)) f.set(k, num(part(0, 1)));
        for (const char* k : {"comb", "fade", "taper", "exposure"}) if (once(2)) f.set(k, num(part(-.9f, .9f)));
        if (once(2)) f.set("lockWidth", num(part(.005f, .02f)));
        f.set("splitTips", Json::fromBool(once(2))), f.set("lay", num(part(0, 2))), f.set("repeat", num(part(.5f, 3))), f.set("along", num(part(.5f, 3)));
        if (once(3)) f.set("select", at(R"({"normal":[0,1,0],"angle":70})"));
        auto doc = at(R"({"version":1,"materials":[{"id":"skin","color":[0.5,0.4,0.3,1]}],"nodes":[{"id":"body","material":"skin","geometry":{"kind":"sphere"}}]})");
        doc.member("nodes").at(0).set("fur", f);
        if (once(2)) doc.member("nodes").at(0).set("geometry", at(R"({"kind":"cylinder","segments":9,"modifiers":[{"kind":"uv","mode":"box"}]})"));
        model(doc, "coat " + std::to_string(turn));
    }
}

// Descriptions of every kind with every change, some of them wrong.
float odd(float low, float high) { return once(25) ? part(low - (high - low), high + (high - low)) : part(low, high); }
Json odds(std::initializer_list<std::pair<float, float>> v) {
    auto a = Json::array();
    for (auto [low, high] : v) a.push(num(odd(low, high)));
    if (once(60)) a.push(Json::string("x"));
    if (once(60) && a.size()) a.eraseAt(0);
    return a;
}
template <size_t N> const char* any(const char* const (&words)[N]) { return words[pick(0, N - 1)]; }

Json points(int dims, int64_t least, int64_t most, bool turned) {
    auto out = Json::array();
    float x = turned ? part(0, .3f) : 0, y = 0, z = 0;
    for (int64_t i = pick(least, most); i > 0; --i) {
        auto p = Json::array();
        p.push(num(x)), p.push(num(y));
        if (dims == 3) p.push(num(z));
        x = turned ? std::abs(x + part(-.4f, .5f)) : x + part(-.5f, 1), y += part(turned ? .05f : -.6f, .7f), z += part(-.5f, .5f);
        out.push(p);
    }
    return out;
}
Json curve(int dims, bool turned) {
    if (once(4)) return points(dims, 2, 6, turned);
    auto c = Json::object();
    const std::string type = any({"polyline", "catmullRom", "bezier", "circle", "rect", "circle", "rect", "catmullRom"});
    if (!once(9)) c.set("type", Json::string(type));
    if (type == "bezier") c.set("points", points(dims, 4, once(12) ? 6 : 4, turned));
    else if (type == "circle") c.set("radius", num(odd(.1f, 1))), once(3) ? c.set("angle", num(odd(20, 360))) : c;
    else if (type == "rect") c.set("size", odds({{.2f, 1}, {.2f, 1}})), once(2) ? c.set("radius", num(odd(0, .4f))) : c;
    if (type == "polyline" || type == "catmullRom" || once(9)) c.set("points", points(dims, 2, 6, turned));
    if (type == "polyline" && once(2)) c.set("round", num(odd(0, .3f)));
    if (once(3)) c.set("samples", Json::number(pick(once(9) ? 0 : 3, 12)));
    if (once(4)) c.set("closed", once(20) ? Json::string("yes") : Json::fromBool(once(2)));
    if (once(6)) c.set("center", dims == 2 ? odds({{-1, 1}, {-1, 1}}) : odds({{-1, 1}, {-1, 1}, {-1, 1}}));
    if (once(6)) c.set("resample", Json::number(pick(once(9) ? 0 : 3, 40)));
    if (once(6)) c.set("offset", num(odd(-.1f, .1f)));
    return c;
}
Json flagged(Json j, std::initializer_list<const char*> names) {
    for (const char* n : names) if (once(3)) j.set(n, once(40) ? Json::number(int64_t(1)) : Json::fromBool(once(2)));
    return j;
}

Json described() {
    auto g = Json::object();
    const std::string kind = any({"box", "bevelBox", "sphere", "cylinder", "cone", "lathe", "loft", "sweep", "extrude", "mesh", "boxes", "skeleton", "foliage", "lathe", "sweep", "loft", "ring"});
    if (!once(40)) g.set("kind", Json::string(kind));
    if (once(3)) g.set("segments", Json::number(pick(once(9) ? 1 : 3, 12)));
    if (once(3)) g.set("radius", num(odd(.1f, 1)));
    if (once(3)) g.set("height", num(odd(.1f, 2)));
    if (kind == "box" || kind == "bevelBox") {
        if (once(2)) g.set("size", odds({{.3f, 2}, {.3f, 2}, {.3f, 2}}));
        if (once(2)) g.set("bevel", num(odd(.01f, .14f))), g.set("steps", Json::number(pick(once(9) ? 1 : 2, 5)));
    } else if (kind == "sphere") g.set("rings", Json::number(pick(once(9) ? 1 : 3, 9)));
    else if (kind == "cylinder") g.set("topRadius", num(odd(0, 1)));
    else if (kind == "lathe") {
        g.set("profile", curve(2, true)), g = flagged(g, {"smooth", "caps"});
        if (once(3)) g.set("angle", num(odd(30, 360)));
    } else if (kind == "sweep" || kind == "extrude") {
        g.set("profile", curve(2, false)), g = flagged(g, {"smooth", "caps"});
        if (!once(30)) g.set("path", curve(3, false));
        if (once(3)) g.set("twist", num(odd(-200, 200)));
        if (once(3)) g.set("scale", once(2) ? num(odd(.2f, 2)) : odds({{.2f, 2}, {.2f, 2}}));
        else if (once(4)) g.set("scale", at("[[1,0.5],[0.5,2]]"));
        if (once(4)) g.set("up", odds({{-1, 1}, {-1, 1}, {-1, 1}}));
    } else if (kind == "loft") {
        auto sections = Json::array();
        const bool open = once(4);
        for (int64_t i = 0, n = pick(once(20) ? 1 : 2, 4); i < n; ++i) {
            auto s = Json::object();
            s.set("profile", open ? points(2, 3, 5, false) : curve(2, false));
            if (!open && !once(9)) s.set("profile", at(once(2) ? R"({"type":"circle","samples":9})" : R"({"type":"rect","size":[1,0.7],"radius":0.1})"));
            if (once(2)) s.set("at", odds({{-.3f, .3f}, {-.3f, .3f}, {float(i), float(i) + 1}}));
            if (once(3)) s.set("rotate", odds({{-30, 30}, {-30, 30}, {-30, 30}}));
            if (once(3)) s.set("scale", num(odd(.4f, 2)));
            sections.push(s);
        }
        g.set("sections", sections), g = flagged(g, {"smooth", "caps", "smoothNormals"});
        if (once(3)) g.set("samples", Json::number(pick(once(9) ? 1 : 4, 20)));
        if (once(3)) g.set("steps", Json::number(pick(once(9) ? 0 : 1, 6)));
    } else if (kind == "mesh") {
        if (once(3)) {
            std::string text;
            const int64_t n = pick(3, 9);
            for (int64_t i = 0; i < 12 * n; ++i) text += "0123456789abcdef"[pick(0, 15)];
            for (int64_t i = pick(1, 8) * 3; i > 0; --i) text += "0", text += "0123456789"[pick(0, once(9) ? 9 : n - 1)], text += "00";
            if (once(20)) text[size_t(pick(0, int64_t(text.size()) - 1))] = 'G';
            g.set("q16", Json::string(text)), g.set("vertexCount", Json::number(n));
        } else {
            const auto m = bumpy();
            const size_t n = std::min<size_t>(m.vertices.size(), 200);
            auto places = Json::array(), corners = Json::array(), normals = Json::array(), uvs = Json::array(), colors = Json::array();
            for (size_t i = 0; i < n; ++i) {
                const auto& v = m.vertices[i];
                places.push(row({v.pos.x, v.pos.y, v.pos.z})), normals.push(once(900) ? row({0, 0, 0}) : row({v.nrm.x, v.nrm.y, v.nrm.z}));
                uvs.push(once(900) ? row({1}) : row({v.uv.x, v.uv.y})), colors.push(row({part(0, 1), part(0, once(900) ? 9.f : 1.f), part(0, 1)}));
            }
            for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
                if (std::max({m.indices[i], m.indices[i + 1], m.indices[i + 2]}) < n + size_t(once(900))) for (int k = 0; k < 3; ++k) corners.push(Json::number(int64_t(m.indices[i + size_t(k)])));
            g.set("vertices", places), g.set("indices", corners);
            if (once(3)) g.set("normals", normals);
            if (once(3)) g.set("uvs", uvs);
            if (once(3)) g.set("colors", colors);
        }
    } else if (kind == "boxes" || kind == "skeleton" || kind == "foliage") {
        auto list = Json::array();
        const int64_t width = kind == "boxes" ? (once(2) ? 13 : once(2) ? 6 : 9) : 8;
        for (int64_t i = pick(once(30) ? 0 : 1, 6); i > 0; --i) {
            auto r = Json::array();
            for (int64_t k = 0; k < width; ++k) r.push(num(k < 3 || (kind != "boxes" && k < 6) ? part(-2, 2) : k < 6 || kind != "boxes" ? odd(.05f, 1) : k < 9 ? part(-3, 3) : odd(0, 1)));
            if (once(60)) r.push(num(1));
            list.push(r);
        }
        g.set(kind == "boxes" ? "boxes" : kind == "skeleton" ? "segments" : "cards", list);
        if (kind == "skeleton" && once(2)) g.set("sides", Json::number(pick(once(9) ? 1 : 3, 9)));
    }
    return g;
}

Json changed() {
    auto m = Json::object();
    const std::string kind = any({"bevel", "bevelEdges", "fillet", "symmetrize", "reflect", "smoothSubdivision", "transform", "mirror", "array", "subdivide", "simplify", "normals", "uvAtlas", "uv",
        "weld", "smooth", "displace", "solidify", "decimate", "extrude", "unwrap", "sculpt", "weld", "unwrap", "sculpt", "extrude", "remesh", "melt"});
    m.set("kind", Json::string(kind));
    const auto maybe = [&](const char* name, float low, float high) { if (once(2)) m.set(name, num(odd(low, high))); };
    const auto whole = [&](const char* name, int64_t low, int64_t high) { if (once(2)) m.set(name, once(30) ? num(1.5f) : Json::number(pick(once(15) ? low - 2 : low, high))); };
    const auto choose = [&](const char* name) {
        if (once(2)) return;
        auto s = Json::object();
        if (once(2)) s.set("normal", odds({{-1, 1}, {-1, 1}, {-1, 1}})), s.set("angle", num(odd(5, 120)));
        if (once(3)) s.set("min", row({-9, part(-.5f, .5f), -9}));
        if (once(3)) s.set("max", row({9, part(0, 1), 9}));
        m.set(name, s);
    };
    if (kind == "bevel") maybe("amount", .01f, .1f);
    else if (kind == "bevelEdges" || kind == "fillet") {
        maybe("amount", .01f, .1f), whole("segments", 1, 4), maybe("angle", 5, 90), m = flagged(m, {"convex", "concave"});
        if (once(4)) m.set("min", row({-9, 0, -9}));
    } else if (kind == "symmetrize" || kind == "reflect" || kind == "mirror" || kind == "array") {
        if (once(2)) m.set("axis", Json::string(any({"x", "y", "z", "x", "y", "z", "w"})));
        if (kind == "symmetrize") maybe("at", -.2f, .2f), once(2) ? m.set("keep", Json::string(any({"negative", "negative", "negative", "both"}))) : m;
        if (kind == "array") whole("count", 1, 4), once(2) ? m.set("offset", odds({{-1, 1}, {-1, 1}, {-1, 1}})) : m;
    } else if (kind == "smoothSubdivision" || kind == "subdivide") m.set("levels", Json::number(pick(once(15) ? 0 : 1, 2)));
    else if (kind == "transform") {
        if (once(2)) m.set("translation", odds({{-1, 1}, {-1, 1}, {-1, 1}}));
        if (once(2)) m.set("rotation", odds({{-3, 3}, {-3, 3}, {-3, 3}}));
        if (once(2)) m.set("scale", odds({{.3f, 2}, {.3f, 2}, {.3f, 2}}));
    } else if (kind == "simplify") maybe("cell", .01f, .5f);
    else if (kind == "uvAtlas") maybe("padding", 0, .2f);
    else if (kind == "uv") maybe("scale", .1f, 3), once(2) ? m.set("mode", Json::string(any({"box", "planar", "cylindrical", "planar", "cylindrical", "round"}))) : m;
    else if (kind == "weld") maybe("distance", .0001f, .2f);
    else if (kind == "smooth") whole("iterations", 1, 12), maybe("lambda", .1f, 1), maybe("mu", -.9f, 0), m = flagged(m, {"pinBoundary"});
    else if (kind == "displace") maybe("amplitude", -.1f, .1f), maybe("frequency", .5f, 20), whole("seed", 0, 1000), whole("octaves", 1, 4);
    else if (kind == "solidify") maybe("thickness", .01f, .2f);
    else if (kind == "decimate") maybe("ratio", .05f, 1), maybe("error", .001f, .2f), m = flagged(m, {"lockBorder"});
    else if (kind == "extrude") maybe("distance", -.3f, .3f), maybe("scale", .3f, 1.5f), choose("select"), once(4) ? m.set("direction", odds({{-1, 1}, {-1, 1}, {-1, 1}})) : m;
    else if (kind == "unwrap") whole("resolution", 64, 700), whole("padding", 0, 6);
    else if (kind == "remesh") m.set("resolution", Json::number(pick(once(9) ? 5 : 8, 16))), m.set("dimension", Json::number(int64_t(16)));
    else if (kind == "sculpt") {
        auto strokes = Json::array();
        for (int64_t i = pick(0, 4); i > 0; --i) {
            auto s = Json::object();
            s.set("brush", Json::string(any({"push", "pull", "smooth", "flatten", "mask", "unmask", "maskInvert", "maskClear", "push", "pull", "mask", "comb"})));
            for (auto [name, low, high] : std::initializer_list<std::tuple<const char*, float, float>>{{"radius", .1f, .8f}, {"strength", 0, 1}, {"spacing", .1f, 1}}) if (once(2)) s.set(name, num(odd(low, high)));
            if (once(3)) s.set("symmetry", Json::string(any({"x", "xz", "yz", "xyz", "w"})));
            auto touched = Json::array();
            for (int64_t k = pick(once(30) ? 0 : 1, 5); k > 0; --k) {
                const float3 p = way() * part(.3f, 1);
                touched.push(once(2) ? row({p.x, p.y, p.z}) : once(2) ? row({p.x, p.y, p.z, p.x, p.y, p.z}) : row({p.x, p.y, p.z, p.x, p.y, p.z, odd(0, 1)}));
            }
            s.set("points", touched), strokes.push(s);
        }
        m.set("strokes", strokes), m = flagged(m, {"showMask"});
    }
    return m;
}

void add(const CurveSamples& c) {
    for (const auto& p : c.points) add(p);
    addBytes(c.length), add(uint64_t(c.closed));
}

void changes() {
    Mesh before;
    for (int turn = 0; turn < 500; ++turn) {
        const std::string name = "change " + std::to_string(turn);
        const int dims = once(2) ? 2 : 3;
        const auto line = curve(dims, false);
        attempt([&] { add(sampleCurve(line, dims, once(2))); });
        note(name + " curve");
        auto g = described();
        Mesh m;
        const bool good = attempt([&] { add(m = geometry(g)); });
        note(name + " " + g.getStr("kind"));
        if (!good) continue;
        for (int64_t i = pick(0, 3); i > 0; --i) {
            const auto op = changed();
            attempt([&] {
                auto next = m;
                modifier(next, op);
                add(next);
                for (const auto& v : next.vertices) add(v.tangent.w), add(uint64_t(v.color));
                if (next.indices.size() < 30000) m = std::move(next);
            });
            note(name + " " + op.getStr("kind"));
        }
        if (!before.indices.empty() && m.indices.size() < 1500 && before.indices.size() < 1500)
            attempt([&] { add(booleanMesh(m, before, any({"union", "subtract", "intersect", "subtract", "union", "intersect", "xor"}))); });
        note(name + " both");
        before = std::move(m);
    }
}

Json field(int64_t i, std::vector<std::string>& names) {
    static const char* const shapes[] = {"sphere", "box", "cylinder", "roundedBox", "capsule", "torus", "cone", "ellipsoid", "plane", "noise", "densityTexture", "mesh", "sphere", "box"};
    static const char* const joins[] = {"union", "subtract", "intersect", "smoothUnion", "smoothSubtract", "smoothIntersect", "shell", "offset", "noise"};
    auto f = Json::object();
    const std::string kind = once(200) ? "blob" : i < 2 || once(3) ? any(shapes) : any(joins);
    const std::string id = once(200) ? "" : "f" + std::to_string(once(200) ? 0 : i);
    f.set("id", Json::string(id)), f.set("op", Json::string(kind));
    const auto earlier = [&](const char* name) { f.set(name, Json::string(names.empty() || once(200) ? "none" : names[size_t(once(2) ? int64_t(names.size()) - 1 : pick(0, int64_t(names.size()) - 1))])); };
    const auto maybe = [&](const char* name, float low, float high) { if (once(2)) f.set(name, num(once(150) ? -part(low, high) : part(low, high))); };
    if (kind == "shell" || kind == "offset" || (kind == "noise" && i)) earlier("input");
    else if (kind.starts_with("union") || kind.starts_with("subtract") || kind.starts_with("intersect") || kind.starts_with("smooth")) earlier("a"), earlier("b"), maybe("k", .02f, .3f);
    maybe("thickness", .05f, .3f), maybe("amount", .01f, .1f), maybe("radius", .05f, .5f), maybe("tube", .05f, .2f), maybe("topRadius", 0, .3f);
    maybe("frequency", .5f, 6), maybe("amplitude", .02f, .2f), maybe("threshold", .2f, .7f);
    if (once(3)) f.set("seed", Json::number(pick(0, 1000)));
    if (once(2)) f.set("center", row({part(-.5f, .5f), part(-.5f, .5f), part(-.5f, .5f)}));
    if (once(2)) f.set("size", row({part(.3f, 1.5f), part(.3f, 1.5f), part(.3f, once(100) ? -1.f : 1.5f)}));
    if (once(3)) f.set("rotation", row({part(-3, 3), part(-3, 3), part(-3, 3)}));
    if (once(5)) f.set("mirror", Json::string(any({"x", "y", "z", "xz", "xyz", "xz", "w"})));
    if (once(5)) {
        auto r = Json::object();
        r.set("spacing", row({part(.2f, .8f), once(2) ? 0 : part(.2f, .8f), part(.2f, .8f)}));
        if (!once(9)) r.set("count", row({float(pick(1, 4)), float(pick(1, 3)), float(pick(1, once(30) ? 70 : 3))}));
        f.set("repeat", r);
    }
    if (once(6)) f.set("twist", num(part(-3, 3)));
    if (once(6)) f.set("bend", num(part(-1, 1)));
    if (kind == "densityTexture") {
        const int64_t n = pick(once(20) ? 1 : 2, 6);
        auto t = Json::array();
        for (int64_t k = n * n * n - (once(50) ? 1 : 0); k > 0; --k) t.push(once(3000) ? num(.5f) : Json::number(pick(0, 255)));
        f.set("dimension", Json::number(n)), f.set("texels", t);
    }
    if (kind == "mesh") {
        auto g = at(any({R"({"kind":"box","size":[0.7,0.5,0.6]})", R"({"kind":"sphere","segments":9,"rings":6})", R"({"kind":"cylinder","segments":7,"height":0.8})", R"({"kind":"outline","contours":[[[0,0],[0.5,0],[0.5,0.4]]],"depth":0.3})", R"({"kind":"foliage","cards":[[0,0,0,0,1,0,1,1]]})", R"({"kind":"volumeCsg"})", R"({"kind":"sphere","segments":8,"rings":5})", R"({"kind":"box","modifiers":[{"kind":"subdivide","levels":1}]})"}));
        f.set("geometry", g), f.set("dimension", Json::number(pick(once(30) ? 3 : 6, 16)));
    }
    names.push_back(id);
    return f;
}

Json volume() {
    auto g = Json::object();
    g.set("kind", Json::string("volumeCsg"));
    std::vector<std::string> names;
    auto fields = Json::array();
    for (int64_t i = 0, n = pick(once(100) ? 0 : 1, once(50) ? 49 : 7); i < n; ++i) fields.push(field(i, names));
    g.set("fields", fields), g.set("root", Json::string(names.empty() || once(100) ? "f" : names.back()));
    if (!once(9)) g.set("resolution", Json::number(once(100) ? 3 : once(60) ? pick(65, 90) : pick(4, 20)));
    if (once(2)) g.set("min", row({part(-1.5f, -.4f), part(-1.5f, -.4f), part(-1.5f, -.4f)})), g.set("max", row({part(.4f, 1.5f), part(.4f, 1.5f), part(once(50) ? -2 : .4f, 1.5f)}));
    if (once(9)) g.set("skipEmpty", Json::fromBool(false));
    return g;
}

Json solid() {
    auto g = Json::object();
    const std::string kind = any({"cable", "text", "svg", "outline"});
    g.set("kind", Json::string(kind));
    const auto maybe = [&](const char* name, float low, float high) { if (once(2)) g.set(name, num(once(60) ? part(low - 2 * (high - low), high) : part(low, high))); };
    if (kind == "cable") {
        auto anchors = Json::array();
        for (int64_t i = 0, n = pick(once(20) ? 1 : 2, 4); i < n; ++i) anchors.push(row({float(i) * 2 + part(-.4f, .4f), part(1, 3), part(-1, 1)}));
        g.set("anchors", anchors);
        maybe("sag", 0, 1), maybe("radius", .01f, .05f), maybe("uvRepeat", .5f, 2), maybe("spacing", .1f, .3f);
        if (once(4)) g.set("down", row({part(-.3f, .3f), part(-1, once(9) ? 1.f : -.5f), part(-.3f, .3f)}));
        if (once(4)) g.set("bundleAxis", row({part(-1, 1), part(-1, 1), part(-1, 1)}));
        if (once(2)) g.set("segments", Json::number(pick(once(20) ? 1 : 2, 9)));
        if (once(2)) g.set("sides", Json::number(pick(once(20) ? 2 : 3, 9)));
        if (once(2)) g.set("strands", Json::number(pick(once(20) ? 0 : 1, 4)));
        if (once(3)) g.set("caps", once(20) ? num(1) : Json::fromBool(once(2)));
        return g;
    }
    maybe("depth", 0, .3f), maybe("bevel", 0, .05f), maybe("smoothAngle", 5, 90);
    if (once(3)) g.set("bevelSegments", Json::number(pick(once(20) ? 0 : 1, 5)));
    if (once(2)) g.set("bevelProfile", Json::string(any({"chamfer", "round", "round", "round", "flat"})));
    if (once(3)) g.set("anchor", Json::string(any({"bottom", "baseline", "center", "center", "top"})));
    g = flagged(g, {"front", "back"});
    if (once(9)) g.set("depth", num(0));
    if (once(30)) g.set("radius", num(-1));
    if (kind == "text") {
        g.set("text", Json::string(any({"Nemi", "B8&\n%g", "\xd0\x9f\xd1\x80\xd0\xb8\xd0\xb2\xd0\xb5\xd1\x82", "i j\nWA", "A\xe4\xb8\x96" "B", "", " "})));
        if (once(3)) g.set("font", Json::string(any({"inter", "inter-semibold", "", "none.ttf", "none", "inter"})));
        maybe("size", .05f, 1), maybe("letterSpacing", -.05f, .3f), maybe("lineSpacing", .5f, 2), maybe("tolerance", .002f, .05f);
        if (once(3)) g.set("align", Json::string(any({"left", "right", "center", "left", "right", "middle"})));
    } else if (kind == "svg") {
        g.set("svg", Json::string(any({"<svg viewBox='0 0 10 10'><rect x='1' y='1' width='8' height='6' rx='2'/><circle cx='5' cy='4' r='1.5'/></svg>",
            "<svg><g transform='rotate(30 10 10)'><path d='M0 0 C 10 0 10 10 20 10 L 20 20 Q 5 30 0 20 Z M4 6 L4 12 L9 12 Z'/></g><text>x</text><use href='#a'/><line x1='0' x2='3'/></svg>",
            "<svg><polygon points='0,0 5,9 9,1'/><ellipse cx='12' cy='5' rx='2' ry='4'/><path fill='none' d='M0 0L1 1L2 0Z'/><image/><image/></svg>", "<html/>", ""})));
        if (once(3)) g.set("file", Json::string("none.svg"));
        maybe("width", 0, 2), maybe("height", 0, 2), maybe("tolerance", .001f, .05f);
    } else {
        auto contours = Json::array();
        for (int64_t c = pick(once(30) ? 0 : 1, 3); c > 0; --c) {
            auto ring = Json::array();
            const float x = part(-1, 1), y = part(-1, 1), wide = part(.1f, 1);
            const int64_t n = pick(once(30) ? 2 : 3, 14);
            for (int64_t i = 0; i < n; ++i) {
                const float a = 6.2831853f * float(i) / float(n), r = wide * part(.5f, 1);
                ring.push(row({x + r * std::cos(a), y + r * std::sin(a)}));
            }
            if (once(80)) ring.push(row({1}));
            contours.push(ring);
        }
        g.set("contours", contours);
    }
    return g;
}

void solids() {
    for (int turn = 0; turn < 600; ++turn) {
        const auto g = once(2) ? volume() : solid();
        Mesh m;
        const bool good = attempt([&] { add(m = geometry(g)); });
        note("solid " + std::to_string(turn) + " " + g.getStr("kind"));
        const std::string kind = g.getStr("kind");
        if (kind == "text" || kind == "svg" || kind == "outline") attempt([&] {
            const auto about = outlineInfo(g);
            if (about.getInt("triangles")) add(about); // the size of nothing was a very large number
        });
        note("solid " + std::to_string(turn) + " about");
        if (!good || !once(4)) continue;
        attempt([&] { add(remeshVolume(m, int(pick(once(9) ? 7 : 8, once(40) ? 70 : 14)), int(pick(6, 14)))); });
        note("solid " + std::to_string(turn) + " even");
    }
}



// A few bodies seen from somewhere, one of them as the picture for the other.
ViewRender seen() {
    auto nodes = Json::array();
    for (int64_t i = pick(1, 3); i > 0; --i) {
        auto n = Json::object();
        n.set("id", Json::string("n" + std::to_string(i))), n.set("material", Json::string(once(2) ? "red" : "grey"));
        n.set("geometry", shape());
        n.set("position", row({part(-1, 1), part(-1, 1), part(-1, 1)}));
        const float half = part(-3, 3);
        const float3 axis = way() * std::sin(half);
        n.set("rotation", row({axis.x, axis.y, axis.z, std::cos(half)}));
        nodes.push(n);
    }
    auto doc = at(R"({"version":1,"materials":[{"id":"red","color":[0.8,0.2,0.1,1]},{"id":"grey","color":[0.4,0.45,0.5,1]}]})");
    doc.set("nodes", nodes);
    auto ask = Json::object();
    if (!once(5)) ask.set("view", Json::string(any({"front", "back", "left", "right", "top", "bottom", "iso", "custom", "custom", "custom", "iso", "front", "wrong"})));
    if (once(2)) ask.set("yaw", Json::number(part(-7, 7), 4)), ask.set("pitch", Json::number(part(-2, 2), 4));
    if (once(3)) ask.set("projection", Json::string(any({"ortho", "perspective", "ortho", "perspective", "fisheye"})));
    if (once(4)) ask.set("fov", Json::number(part(1, 175), 2));
    ask.set("width", Json::number(once(40) ? 12 : pick(16, 160)));
    if (once(2)) ask.set("height", Json::number(pick(16, 160)));
    if (once(3)) ask.set("margin", Json::number(part(-.01f, .41f), 3));
    if (once(4)) ask.set("outline", Json::fromBool(false));
    return renderView(*build(doc).model, viewSpec(ask));
}

void pictures() {
    for (int turn = 0; turn < 260; ++turn) {
        const std::string name = "picture " + std::to_string(turn);
        std::unique_ptr<ViewRender> a, b;
        attempt([&] { a = std::make_unique<ViewRender>(seen()); });
        note(name + " refused");
        if (!a) continue;
        add(a->camera), add(a->metresPerPixel), add(a->right), add(a->up), add(a->forward), add(a->low), add(a->high);
        note(name + " camera");
        for (const auto& t : a->triangles) for (const auto& v : t) add(v);
        addBytes(a->triangleNode), addBytes(a->raster.triangle), addBytes(a->raster.depth);
        note(name + " raster");
        addBytes(a->rgba);
        note(name + " paint");
        attempt([&] { b = std::make_unique<ViewRender>(seen()); });
        note(name + " other");
        if (!b) continue;
        auto rgba = b->rgba;
        const int W = b->raster.width, H = b->raster.height;
        if (once(2)) for (size_t i = 0; i < rgba.size() / 4; ++i) if (b->raster.triangle[i] < 0) rgba[4 * i + 3] = uint8_t(pick(0, 140));
        for (int64_t i = pick(0, 60); i > 0; --i) rgba[size_t(pick(0, int64_t(rgba.size()) - 1))] = uint8_t(pick(0, 255));
        auto ask = Json::object();
        if (once(2)) ask.set("mode", Json::string(any({"auto", "alpha", "color", "color", "depth"})));
        if (once(2)) ask.set("threshold", Json::number(pick(-1, 262)));
        if (once(4)) ask.set("background", row({float(pick(-9, 270)), float(pick(0, 255)), part(200, 255)}));
        if (once(3)) ask.set("minArea", Json::number(part(-.05f, .55f), 4));
        if (once(3)) ask.set("keepLargest", Json::fromBool(once(2)));
        if (once(3)) ask.set("fillHoles", Json::fromBool(true));
        attempt([&] {
            const auto s = extractSilhouette(rgba, W, H, ask);
            addBytes(s.mask), add(uint64_t(s.classify.background)), add(uint64_t(s.classify.alphaMode)), add(uint64_t(s.classify.threshold2));
            for (int v : {s.minX, s.minY, s.pixels}) if (s.pixels) add(uint64_t(v));
            addBytes(maskImage(s));
            note(name + " mask");
            add(silhouetteSummary(s, int(pick(1, 12))));
            note(name + " summary");
            auto how = Json::object();
            if (once(2)) how.set("fit", Json::string(any({"height", "width", "stretch", "none"})));
            if (once(2)) how.set("bands", Json::number(pick(-2, 60)));
            std::vector<uint8_t> overlay;
            add(matchSilhouettes(*a, s, how, once(3) ? nullptr : &overlay));
            note(name + " report");
            addBytes(overlay);
            note(name + " overlay");
            attempt([&] { add(silhouetteContours(s, part(-.01f, 3), part(.2f, 5))); });
            attempt([&] { add(latheProfile(s, part(.1f, 3), int(pick(2, 70)))); });
        });
        note(name + " lines");
    }
}

void documents() {
    for (const auto& p : files(".", ".json")) {
        if (p.stem() == "fur-bear" || p.stem() == "fur-bear-pc") continue; // large; the coats are above
        model(Json::parse(text(p)), p.stem().string());
    }
    for (const auto& p : files("scripts", ".lua")) {
        if (p.stem() == "vase_from_picture") continue; // needs the working folder
        attempt([&] { model(runModelingScript(text(p)), p.stem().string()); });
        note(p.stem().string());
    }
    for (const char* kind : {"building", "room", "stairs", "fence", "tree", "bush", "rock"})
        for (uint64_t seed = 1; seed < 4; ++seed) model(generateDocument(kind, Json(), seed), std::string(kind) + std::to_string(seed));
}

// One value somewhere inside becomes another one, or goes away.
Json spoiled(const Json& j) {
    const size_t many = j.isObject() ? j.members().size() : j.isArray() ? j.size() : 0;
    if (!many || once(9)) switch (pick(0, 13)) {
        case 0: return Json();
        case 1: return Json::string("");
        case 2: return Json::string(any({"x", "lid", "base", "bolt", "size", "a b", "hinge", "ball", "slider", "joint", "steel"}));
        case 3: return Json::number(int64_t(pick(-3, 3)));
        case 4: return Json::number(2e6);
        case 5: return Json::fromBool(once(2));
        case 6: return row({part(-1, 1), part(-1, 1), part(-1, 1)});
        case 7: return Json::array();
        case 8: return Json::object();
        case 9: return Json::parse(any({R"({"param":"open"})", R"({"param":"size","scale":2,"offset":0.01})", R"({"param":"nothing"})", R"({"param":3})"}));
        case 10: return row({part(-1, 1), part(-1, 1), part(-1, 1), part(-1, 1)});
        case 11: return row({0, 0, 0});
        default: return j.isNumber() ? Json::number(j.toDouble() * part(-2, 3)) : Json::number(part(0, 100), 5);
    }
    const size_t at = size_t(pick(0, int64_t(many) - 1));
    const bool drop = once(12);
    Json out = j.isObject() ? Json::object() : Json::array();
    size_t i = 0;
    if (j.isObject()) {
        for (const auto& [k, v] : j.members()) {
            if (i != at) out.set(k, v);
            else if (!drop) out.set(k, spoiled(v));
            ++i;
        }
    } else for (const auto& v : j.items()) {
        if (i != at) out.push(v);
        else if (!drop) {
            out.push(spoiled(v));
            if (once(20)) out.push(v);
        }
        ++i;
    }
    return out;
}

std::string name_in(const Json& doc) {
    const Json nodes = doc["nodes"];
    return nodes.isArray() && nodes.size() && !once(15) ? nodes[size_t(pick(0, int64_t(nodes.size()) - 1))].getStr("id") : any({"", "lid", "nothing", "w.0.tyre"});
}

void asked(const Json& doc, const std::string& name) {
    Json plain;
    attempt([&] { add(evaluateDocument(doc)); });
    note(name + " values");
    attempt([&] { add(expandParts(doc)); });
    note(name + " parts");
    attempt([&] { add(expandGenerators(doc)); });
    note(name + " generators");
    attempt([&] { add(jointList(doc)); });
    note(name + " joints");
    auto values = Json::object();
    for (int64_t i = pick(0, 2); i >= 0; --i) values.set(name_in(doc), once(3) ? row({part(-50, 50), part(-50, 50), part(-50, 50)}) : Json::number(part(-40, 120), 5));
    if (once(4)) values = spoiled(values);
    attempt([&] { add(setJointValues(doc, values, !once(3))); });
    note(name + " joint values");
    Json spec = Json::parse(any({R"({"type":"hinge","axisWorld":[0,1,1],"pivotWorld":[0.1,0.2,0.3],"limits":[-90,90],"value":45})", R"({"type":"slider","axis":[0,0,2],"value":0.2})",
                                 R"({"type":"ball","cone":40,"value":[10,20,30],"pivotWorld":[0,1,0]})", R"({"type":"fixed"})", "null"}));
    if (once(3)) spec = spoiled(spec);
    attempt([&] { add(setJoint(doc, name_in(doc), spec)); });
    note(name + " joint");
    auto clip = Json::object(), keys = Json::object(), times = Json::array();
    float at = 0;
    for (int64_t i = pick(0, 3); i >= 0; --i, at += part(.01f, 2)) {
        auto key = Json::array();
        key.push(Json::number(at, 5)), key.push(once(4) ? row({part(-9, 9), part(-9, 9), part(-9, 9)}) : Json::number(part(0, 100), 5));
        times.push(key);
    }
    keys.set(name_in(doc), times);
    clip.set("clip", Json::string("Open")), clip.set("keys", keys);
    if (once(3)) clip.set("interpolation", Json::string(any({"step", "linear", "cubic"})));
    if (once(4)) clip = spoiled(clip);
    attempt([&] { add(jointClip(doc, clip)); });
    note(name + " joint clip");
    attempt([&] { add(mirrorNode(doc, name_in(doc), once(9) ? name_in(doc) : "other", any({"x", "y", "z", "z", "w"}))); });
    note(name + " mirror");
    Json stroke = Json::parse(any({R"({"brush":"pull","radius":0.2,"strength":0.1,"points":[[0,0,0.3,0,0,1],[0.1,0,0.3,0,1,0,0.5]],"symmetry":"xz"})", R"({"brush":"maskInvert"})",
                                   R"({"brush":"smooth","radius":0.4,"points":[[0,1,0,0,1,0]],"spacing":0.4})", R"({"brush":"unmask","radius":0.3,"strength":1,"points":[[0,1,0,0,1,0]]})"}));
    if (once(3)) stroke = spoiled(stroke);
    attempt([&] { add(sculptDocument(doc, name_in(doc), stroke)); });
    note(name + " sculpt");
    auto edits = Json::array();
    for (int64_t i = pick(0, 4); i >= 0; --i) {
        auto e = Json::object();
        e.set("op", Json::string(any({"put", "put", "put", "remove", "remove", "parameters", "graph", "other"})));
        e.set("collection", Json::string(any({"nodes", "nodes", "materials", "clips", "skins", "parts", "other"})));
        e.set("id", Json::string(once(3) ? any({"steel", "new", "a b", "Open"}) : name_in(doc)));
        e.set("value", once(6) ? Json() : Json::parse(R"({"geometry":{"kind":"sphere"},"id":"old"})"));
        e.set("values", Json::parse(R"({"open":20,"wide":1.25})"));
        edits.push(once(8) ? spoiled(e) : e);
    }
    if (once(9)) edits.push(Json::parse(R"({"op":"replace","document":{"version":1,"nodes":[]}})"));
    attempt([&] { add(edit(doc, edits)); });
    note(name + " edit");
}

const char* const sources[] = {
    R"({"version":1,"parameters":{"open":0},"materials":[{"id":"default"}],"clips":[],"skins":[],"graph":null,"nodes":[
{"id":"base","translation":[0,0.25,0],"geometry":{"kind":"box","size":[1,0.5,0.6]}},
{"id":"lid","parent":"base","translation":[0,0.275,0],"geometry":{"kind":"box","size":[1,0.05,0.6]},"joint":{"type":"hinge","axis":[-1,0,0],"pivot":[0,0.25,-0.3],"limits":[0,110],"value":{"param":"open"},"physics":{"motor":2}}},
{"id":"drawer","parent":"base","rotation":[0,0.3,0,1],"translation":[0,-0.1,0.25],"geometry":{"kind":"box","size":[0.8,0.2,0.1]},"joint":{"type":"slider","axis":[0,0.1,1],"limits":[0,0.4],"value":0.1}},
{"id":"knob","parent":"drawer","translation":[0,0,0.08],"scale":[1,2,1],"geometry":{"kind":"sphere","radius":0.03},"joint":{"type":"ball","axis":[0,0,1],"cone":30,"value":[10,5,0]}},
{"id":"plate","parent":"base","translation":[0.3,0,0.31],"geometry":{"kind":"box","size":[0.1,0.1,0.01]},"joint":{"type":"fixed"}}]})",
    R"({"version":1,"parameters":{"size":0.05,"open":20},"materials":[{"id":"default"},{"id":"steel","metallic":1}],"clips":[{"id":"Turn","channels":[{"node":"k","path":"joint","times":[0,0.5,2],"values":[0,33,-20]},{"node":"w","path":"translation","times":[0],"values":[[0,1,0]]}]}],"skins":[],"graph":null,"nodes":[
{"id":"w","translation":[0,1,0],"instance":{"part":"wheel","pattern":{"kind":"linear","count":4,"offset":[0,0,1.5]}}},
{"id":"r","rotation":[0,0,0.2,1],"instance":{"part":"bolt","material":"steel","parameters":{"length":{"param":"size","scale":2},"shaftRadius":0.01},"pattern":{"kind":"radial","count":6,"radius":0.5,"axis":"y"}}},
{"id":"k","joint":{"type":"hinge","value":{"param":"open","scale":0.5,"offset":3}},"instance":{"part":"bracket","parameters":{"w":0.6}}},
{"id":"a","parent":"k","geometry":{"kind":"box"}},{"id":"b","geometry":{"kind":"ref","node":"a","modifiers":[{"kind":"transform","scale":[2,1,1]}]}}],
"parts":[{"id":"bracket","parameters":{"w":0.4},"nodes":[{"id":"plate","construction":true,"geometry":{"kind":"box","size":[{"param":"w"},0.05,0.2]}},
{"id":"hole","construction":true,"geometry":{"kind":"cylinder","radius":0.03,"height":0.2}},{"id":"cut","geometry":{"kind":"boolean","operation":"subtract","a":"plate","b":"hole"}},
{"id":"pin","translation":[0.15,0.03,0],"instance":{"part":"bolt"}}]}]})",
    R"({"version":1,"parameters":{"size":3},"materials":[{"id":"default"}],"clips":[],"skins":[],"nodes":[
{"id":"home","translation":[1,0,2],"generator":{"kind":"stairs","seed":4,"parameters":{"height":{"param":"size"}}}},{"id":"tree","generator":{"kind":"tree"}},
{"id":"fence","generator":{"kind":"fence","path":{"kind":"catmullRom","points":[[0,0],[4,1],[6,5]]}}},
{"id":"posts","instance":{"part":"wheel","pattern":{"kind":"grid","count":[3,1,2],"spacing":[1,1,2]}}},
{"id":"along","instance":{"part":"bolt","pattern":{"kind":"curve","count":5,"align":true,"curve":{"points":[[0,0,0],[1,0,0],[2,1,0],[3,1,2]]}}}}]})"};

// Everything that takes a document and gives one, for good documents and spoiled ones.
void edits() {
    add(emptyDocument()), add(robotDocument()), add(builtinParts()), add(generatorCatalog()), add(jointCatalog()), add(textureBakeCatalog());
    note("constants");
    const Json known = catalog();
    for (const auto& [k, v] : known.members()) add(k), add(v), note("catalog " + k);
    std::vector<Json> all;
    for (const char* s : sources) all.push_back(Json::parse(s));
    all.push_back(robotDocument());
    for (const auto& p : files(".", ".json")) if (!p.stem().string().starts_with("fur-bear")) all.push_back(Json::parse(text(p)));
    for (size_t i = 0; i < all.size(); ++i) asked(all[i], "good " + std::to_string(i));
    for (int turn = 0; turn < 3000; ++turn) {
        const size_t i = size_t(once(12) ? pick(0, int64_t(all.size()) - 1) : pick(0, 2));
        Json doc = spoiled(all[i]);
        if (once(3)) doc = spoiled(doc);
        asked(doc, "edit " + std::to_string(turn));
    }
    const Json kinds = generatorCatalog();
    for (int turn = 0; turn < 900; ++turn) {
        const std::string kind = any({"building", "room", "stairs", "fence", "tree", "bush", "rock"});
        auto values = Json::object();
        for (const auto& k : kinds["kinds"].items())
            if (k.getStr("id") == kind)
                for (const auto& p : k["parameters"].items())
                    if (once(4)) values.set(p.getStr("name"), Json::number(part(p["min"].isNumber() ? float(p["min"].toDouble()) : 0.f, p["max"].isNumber() ? float(p["max"].toDouble()) : 5.f), 4));
        if (once(9)) values = spoiled(values);
        const uint64_t seed = uint64_t(pick(0, 100000));
        Json options = once(2) ? Json() : Json::parse(any({R"({"vary":false})", R"({"expanded":false})", R"({"path":[[0,0],[3,1],[3,4]]})", R"({"path":{"kind":"circle","radius":4},"expanded":false})", R"({"path":{"kind":"circle","radius":4}})", "3"}));
        if (once(5)) attempt([&] { add(generatorVariants(kind, values, seed, int(pick(-1, 20)), options)); });
        else attempt([&] { add(generateDocument(once(30) ? "castle" : kind, values, seed, options)); });
        note(kind + " " + std::to_string(turn));
    }
}

const char* const whole[] = {
    // skins, weights, bones, clips
    R"({"version":1,"materials":[{"id":"skin","color":[0.8,0.5,0.4],"metallic":0.1,"roughness":0.6,"thinTransmission":0.2,"subsurface":"skin"},{"id":"glass","color":[0.2,0.3,0.9,0.4],"emissive":[0.1,2,0],"doubleSided":true,"subsurface":{"mode":"thin","strength":0.7,"color":[1,0.2,0.1]}}],
"nodes":[{"id":"hip","translation":[0,1,0],"rotation":[0,0,0.1,1]},{"id":"knee","parent":"hip","translation":[0,-0.5,0.1],"rotation":[0.2,0,0,2],"scale":[1,1.2,1]},{"id":"foot","parent":"knee","translation":[0,-0.5,0]},
{"id":"leg","translation":[0,0.5,0],"scale":[1,2,1.5],"material":"skin","skin":"bones","geometry":{"kind":"mesh","vertices":[[0,0,0],[0.3,0,0],[0,1,0],[0.2,0.4,0.3]],"indices":[0,1,2,0,2,3,1,3,2,0,3,1]},"weights":[[[0,1]],[[0,0.3],[1,0.7]],[[2,1],[0,1],[1,1]],[[0,0.1],[1,0.2],[2,0.3]]]},
{"id":"shoe","parent":"foot","material":"glass","skin":"bones","bindJoint":"foot","geometry":{"kind":"box","size":[0.2,0.1,0.4]}},{"id":"sock","skin":"bones","geometry":{"kind":"cylinder","segments":7}},{"id":"hat","parent":"hip","geometry":{"kind":"sphere","rings":5,"segments":6}}],
"skins":[{"id":"bones","joints":["hip","knee","foot"]}],
"clips":[{"id":"Walk","channels":[{"node":"hip","times":[0,0.5,1],"values":[[0,0,0,1],[0.3,0,0,2],[0,0.1,0,1]]},{"node":"knee","path":"translation","interpolation":"step","times":[0.2,0.7],"values":[[0,-0.5,0],[0,-0.4,0.2]]},
{"node":"foot","path":"scale","interpolation":"cubic","times":[0,1.5],"values":[[0,0,0],[1,1,1],[0,1,0],[0,0,0],[1,2,1],[0,0,0]]},{"node":"hip","path":"translation","times":[0.1],"values":[[0,1,0]]}]},
{"id":"Turn","channels":[{"node":"hat","interpolation":"cubic","times":[0,1],"values":[[0,0,0,0],[0,0,0.2,3],[0,0.4,0,0],[0.1,0,0,0],[0,0.5,0,1],[0,0,0,0]]}]}],
"inspector":{"planes":[{"normal":[0,1,0.2],"offset":0.7,"speed":0.3}],"marks":[{"kind":"line","anchors":[{"node":"leg","face":1,"weights":[0.2,0.3,0.5]},{"node":"hat","face":3,"weights":[1,0,0]}]},{"kind":"surface","anchors":[{"node":"hat","face":2,"weights":[0.5,0.5,0]},{"node":"hat","face":40,"weights":[0,0.5,0.5]}]}]}})",
    // meshes out of others, simpler levels, colours
    R"({"version":1,"materials":[{"id":"steel","color":[0.5,0.5,0.6],"metallic":1},{"id":"paint"}],"lod":{"levels":[{"ratio":0.6,"maxPixels":300},{"error":0.05},{"ratio":0.2,"error":0.1,"maxPixels":40}]},
"nodes":[{"id":"block","construction":true,"geometry":{"kind":"box","size":[1,1,1]}},{"id":"hole","construction":true,"geometry":{"kind":"cylinder","radius":0.3,"height":2,"segments":9}},{"id":"ball","construction":true,"geometry":{"kind":"sphere","radius":0.6,"rings":6,"segments":8}},
{"id":"cut","material":"steel","geometry":{"kind":"boolean","operation":"subtract","a":"block","b":"hole"}},{"id":"all","translation":[2,0,0],"geometry":{"kind":"boolean","operation":"intersect","operands":["block","ball","hole"],"modifiers":[{"kind":"weld"}]}},
{"id":"copy","parent":"cut","translation":[0,2,0],"scale":[1,0.5,2],"material":"paint","geometry":{"kind":"ref","node":"cut","modifiers":[{"kind":"transform","scale":[2,1,1]}]}},{"id":"again","lod":false,"geometry":{"kind":"ref","node":"hole"}},
{"id":"box","translation":[0,0,3],"geometry":{"kind":"box","size":[1,1,1]}},{"id":"coloured","material":"paint","geometry":{"kind":"mesh","vertices":[[0,0,0],[1,0,0],[0,1,0]],"indices":[0,1,2],"colors":[[1,0,0],[0,1,0],[0,0,1]]}},{"id":"empty","parent":"copy"}],
"inspector":{"box":[[-0.4,-0.3,-0.2],[0.4,0.3,0.7]],"isolate":"cut","opacity":{"cut":0.5,"box":0.2},"hidden":["box"],"marks":[{"kind":"angle","anchors":[{"node":"cut","local":[1,0,0]},{"node":"box","local":[0,0,0]},{"node":"copy","local":[0,1,0]}]},
{"kind":"diameter","text":"wide","anchors":[{"node":"cut","local":[0,0,0]},{"node":"all","local":[0,1,0]}]},{"kind":"region","anchors":[{"node":"cut","local":[1,0,0]},{"node":"cut","local":[0,0,0]},{"node":"cut","local":[0,1,0]},{"node":"empty","local":[0,1,0]}]},{"kind":"label","text":"x","anchors":[{"node":"empty","local":[1,2,3]}]},
{"kind":"arrow","anchors":[{"node":"cut","local":[1,0,0]},{"node":"cut","local":[0,0,0]}]}]}})",
    // baked textures
    R"({"version":1,"materials":[{"id":"iron","color":[0.4,0.2,0.2],"metallic":0.8,"roughness":0.4}],"lod":{"levels":[{"ratio":0.5}]},
"nodes":[{"id":"fine","construction":true,"translation":[0,0.02,0],"geometry":{"kind":"sphere","rings":12,"segments":16,"modifiers":[{"kind":"displace","amplitude":0.05,"seed":3}]}},
{"id":"rough","material":"iron","geometry":{"kind":"sphere","rings":6,"segments":8},"bake":{"source":"fine","resolution":32,"aoSamples":6,"maps":["normal","occlusion","curvature"],"lods":true,"wear":"oldMetal","padding":2}},
{"id":"own","translation":[2,0,0],"rotation":[0,0.3,0,1],"scale":[1,1.5,1],"geometry":{"kind":"bevelBox","size":[1,0.6,0.8]},"bake":{"resolution":24,"distance":0.03,"aoDistance":0.4,"aoSamples":3,"wear":{"preset":"dustyStone","seed":5,"noiseFrequency":7,"curvatureRadius":0.08,"edge":{"amount":0.9,"color":[1,0.5,0.1]},"dirt":{"amount":0.3,"roughness":0.7}}}},
{"id":"plain","translation":[-2,0,0],"material":"iron","geometry":{"kind":"box"},"bake":{"resolution":16,"maps":["normal"],"padding":0}}]})",
    // hair
    R"({"version":1,"materials":[{"id":"skin","color":[0.5,0.4,0.3,1]},{"id":"dark","color":[0.1,0.1,0.1]}],
"nodes":[{"id":"body","material":"skin","geometry":{"kind":"sphere","rings":8,"segments":10},"fur":{"size":64,"tufts":60,"length":0.1,"style":"natural","occlusion":0.4,"splitTips":true,"lockWidth":0.01,"exposure":0.3}},
{"id":"head","parent":"body","translation":[0,1,0],"material":"skin","geometry":{"kind":"sphere","rings":6,"segments":8},"fur":{"size":64,"tufts":3,"style":"natural","occlusion":0.4,"exposure":0.3,"select":{"normal":[0,1,0],"angle":60}}},
{"id":"tail","material":"dark","lod":false,"geometry":{"kind":"cylinder","segments":8},"fur":{"size":64,"columns":12,"rows":4,"seed":9,"density":0.5,"comb":-0.4,"variation":0.2,"relief":0,"tufts":40,"shadowDiffusion":0.2}},{"id":"nose","material":"dark","geometry":{"kind":"box","size":[0.1,0.1,0.1]}}]})"};

// Something inside of one node, skin, clip or material becomes something else.
Json bent(const Json& doc) {
    if (!doc.isObject() || !doc["nodes"].size()) return doc;
    const char* const list = any({"nodes", "nodes", "nodes", "nodes", "skins", "clips", "clips", "materials", "inspector", "lod"});
    const Json from = doc[list];
    if (!from.isArray() || !from.size()) return from.isNull() || from.isArray() ? bent(doc) : [&] { Json out = doc; out.set(list, spoiled(from)); return out; }();
    Json out = doc, items = Json::array();
    const size_t at = size_t(pick(0, int64_t(from.size()) - 1));
    for (size_t i = 0; i < from.size(); ++i) {
        if (i != at) { items.push(from[i]); continue; }
        Json item = from[i];
        if (!item.isObject() || item.members().empty()) return doc;
        const auto& members = item.members();
        const std::string key = members[size_t(pick(0, int64_t(members.size()) - 1))].first;
        item.set(key, spoiled(item[key]));
        items.push(item);
    }
    out.set(list, items);
    return out;
}

// Whole documents, with the pieces of the models that a file does not show; good ones and spoiled ones.
void builds() {
    GeometryCache cache;
    const auto one = [&](const Json& doc, const std::string& name) {
        std::unique_ptr<Model> m;
        attempt([&] {
            auto b = build(doc, nullptr, once(2) ? &cache : nullptr);
            add(b.report);
            m = std::move(b.model);
        });
        note(name + " report");
        if (!m) return;
        attempt([&] { addFile(exportGlb(*m)); });
        note(name + " file");
        for (const auto& i : m->images) add(i.name), add(uint64_t(i.width)), add(uint64_t(i.repeat)), addBytes(i.rgba);
        note(name + " pictures");
        for (const auto& t : m->materials) add(t.name), add(t.baseColor), add(t.shadowDiffusion), add(t.thinTransmission), add(uint64_t(t.vertexColors)), add(uint64_t(t.alpha)), add(uint64_t(t.subsurface.mode)), add(t.subsurface.strength), add(t.subsurface.color);
        note(name + " materials");
        for (const auto& d : m->meshes) {
            add(d.name);
            for (const auto& p : d.primitives) add(uint64_t(p.firstVertex)), add(uint64_t(p.vertexCount)), add(uint64_t(p.firstIndex)), add(uint64_t(p.indexCount)), add(uint64_t(p.material)), addBytes(p.jointPalette);
            for (const auto& l : d.lods) add(uint64_t(l.mesh)), add(l.maxPixels);
        }
        for (const auto& v : m->vertices) add(v.pos), add(v.nrm), add(v.tangent), addBytes(std::vector<uint8_t>{v.joints[0], v.joints[1], v.joints[2], v.joints[3], v.weights[0], v.weights[1], v.weights[2], v.weights[3]});
        note(name + " meshes");
        auto request = Json::object();
        if (m->clips.size()) request.set("clip", Json::string(m->clips[0].name)), request.set("time", Json::number(part(0, 1), 4));
        attempt([&] { add(inspectModel(*m, doc["inspector"], once(2) ? request : Json())); });
        note(name + " inspected");
    };
    std::vector<Json> all;
    for (const char* s : whole) all.push_back(Json::parse(s));
    for (size_t i = 0; i < all.size(); ++i) for (int k = 0; k < 3; ++k) one(all[i], "whole " + std::to_string(i));
    one(robotDocument(), "robot");
    for (int turn = 0; turn < 4000; ++turn) {
        const size_t i = size_t(turn % 4);
        Json doc = once(20) ? spoiled(all[i]) : bent(all[i]);
        if (once(4)) doc = bent(doc);
        one(doc, "build " + std::to_string(turn));
    }
}

Json flags(std::initializer_list<const char*> texts) {
    Json out = Json::object();
    for (const char* t : texts)
        if (once(3)) {
            const Json one = Json::parse(t);
            for (const auto& [k, v] : one.members()) out.set(k, v);
        }
    if (once(6) && out.members().size()) {
        const std::string key = out.members()[size_t(pick(0, int64_t(out.members().size()) - 1))].first;
        out.set(key, spoiled(out[key]));
    }
    return out;
}

// What tools ask of a model that is built: measures, bodies, pieces, places, strokes, weights, clips, joints.
void questions() {
    const char* const small = R"({"version":1,"materials":[{"id":"stone"},{"id":"red","color":[1,0,0]}],"nodes":[{"id":"rock","material":"stone","translation":[0,0.5,0],"rotation":[0.1,0.2,0,1],"geometry":{"kind":"sphere","radius":0.5,"rings":6,"segments":8}},
{"id":"slab","translation":[0,-0.2,0],"scale":[1,2,1],"material":"red","geometry":{"kind":"box","size":[2,0.2,2]}},{"id":"far","parent":"rock","translation":[3,1,0],"scale":[2,1,1],"geometry":{"kind":"bevelBox","size":[0.6,0.4,0.5]}},
{"id":"dot","translation":[0,4,0],"geometry":{"kind":"box","size":[0.001,0.001,0.001]}},{"id":"none"}]})";
    std::vector<Json> all{Json::parse(small), robotDocument(), Json::parse(R"({"version":1,"nodes":[{"id":"none"}]})")};
    for (size_t i = 0; i < 2; ++i) all.push_back(Json::parse(sources[i]));
    for (size_t i = 0; i < 2; ++i) all.push_back(Json::parse(whole[i]));
    std::vector<std::unique_ptr<Model>> models;
    for (const Json& d : all) models.push_back(build(d).model);
    for (int turn = 0; turn < 2000; ++turn) {
        const size_t i = size_t(pick(0, int64_t(all.size()) - 1));
        const Json& doc = all[i];
        const Model& m = *models[i];
        const std::string name = std::to_string(turn) + " of " + std::to_string(i);
        const auto node = [&] { return once(25) ? std::string("nobody") : m.nodes[size_t(pick(0, int64_t(m.nodes.size()) - 1))].name; };
        const auto named = [&](Json j, const char* key, int64_t in) {
            if (once(in)) j.set(key, Json::string(node()));
            return j;
        };
        const float yaw = part(-3, 3), pitch = part(-1.2f, 1.6f);
        switch (turn < int(all.size()) ? 0 : turn % 11) {
        case 0: {
            const Model& own = *models[size_t(turn) % models.size()];
            attempt([&] { add(describeModel(own)); });
            note(name + " measures");
            Json shape;
            attempt([&] { add(shape = collisionShapes(own, flags({R"({"mode":"mesh"})"}))); });
            attempt([&] { add(physicsBodies(shape, "a", any({"static", "static", "dynamic", "kinematic", "loose"}), three(-3, 3))); });
            note(name + " bodies");
            break;
        }
        case 1:
            if (once(4)) {
                const std::string own = i == 0 && !once(5) ? any({"rock", "slab", "far"}) : node();
                attempt([&] {
                    const Json all = fractureDocument(doc, own, int(pick(1, once(9) ? 34 : 7)), once(3) ? 0xfedcba9876543210ull : uint64_t(turn));
                    add(all);
                    note(name + " pieces");
                    add(destructionAsset(all, own, flags({R"({"healthPerCubicMeter":300.5})", R"({"strengthPerSquareMeter":1e12})", R"({"massPerCubicMeter":-2})", R"({"intact":false})", R"({"anchorBelow":0.2})", R"({"id":"x"})", R"({"model":"m.glb"})", R"({"material":3})", R"({"interiorMaterial":"red"})"})));
                });
                note(name + " asset");
            }
            break;
        case 2: {
            const Json options = named(named(flags({R"({"radius":0.6})", R"({"radius":30})", R"({"grid":0.25})", R"({"targets":["face","grid"]})", R"({"targets":["edge","vertex"]})", R"({"targets":["corner"]})"}), "node", 4), "exclude", 4);
            attempt([&] { add(snapPoint(m, three(-1.5f, 1.5f), options)); });
            note(name + " snap");
            break;
        }
        case 3: {
            const std::string a = node(), b = node();
            const Json options = flags({R"({"origin":[0.1,3,0.2]})", R"({"origin":[-2,0.3,0.4]})", R"({"direction":[0,-2,0]})", R"({"direction":[1,0.1,0]})", R"({"offset":0.05})", R"({"align":false})", R"({"spin":35})", R"({"forward":[1,1,0]})"});
            attempt([&] { add(placeOnSurface(doc, a, b, options)); });
            note(name + " place");
            break;
        }
        case 4: {
            const auto camera = previewCamera(m, yaw, pitch);
            add(camera.target), add(camera.distance), add(camera.zNear), add(camera.zFar);
            for (int k = 0; k < 4; ++k)
                attempt([&] {
                    const auto hit = pickModel(m, camera, part(.2f, .8f), part(.2f, once(40) ? 2.f : .8f), once(30) ? -1.f : part(.6f, 2));
                    add(uint64_t(hit.node)), add(uint64_t(hit.triangle)), add(hit.distance), add(hit.position), add(hit.normal), add(hit.localNormal);
                    add(pickJson(m, hit));
                });
            note(name + " pick");
            break;
        }
        case 5: {
            const std::string own = node(), mode = any({"translate", "rotate", "scale", "translate", "rotate", "scale", "bend"});
            const Json steps = flags({R"({"move":0.1})", R"({"angle":15})", R"({"scale":0.25})"});
            attempt([&] { add(gizmoEdit(doc, own, mode, part(-1, 1), part(-1, once(20) ? 9.f : 1.f), yaw, pitch, steps)); });
            note(name + " drag");
            break;
        }
        case 6: {
            Json ask = named(flags({R"({"yaw":1.2})", R"({"pitch":0.9})", R"({"aspect":1.7})", R"({"brush":"smooth"})", R"({"radiusView":0.1})", R"({"radius":0.3})", R"({"strength":0.4,"spacing":0.2})", R"({"symmetry":"x"})"}), "node", 4);
            Json points = Json::array();
            for (int64_t k = pick(1, 9); k > 0; --k) points.push(once(2) ? row({part(.3f, .7f), part(.3f, .7f)}) : row({part(-.1f, 1.1f), part(.3f, .7f), part(-.5f, 1.5f)}));
            ask.set("points", once(15) ? spoiled(points) : points);
            attempt([&] { add(sculptScreenStroke(doc, ask)); });
            note(name + " stroke");
            break;
        }
        case 7: {
            Json ask = named(flags({R"({"skin":"bones"})", R"({"node":"leg"})", R"({"node":"shoe"})", R"({"skin":"bones"})"}), "node", 5);
            attempt([&] { add(autoWeights(all[5], ask)); });
            note(name + " weights");
            break;
        }
        case 8: {
            Json ask = flags({R"({"duration":0.7})", R"({"fps":12})", R"({"clip":"Wave"})"}), tracks = Json::array();
            for (int64_t k = pick(once(20) ? 0 : 1, 3); k > 0; --k) {
                Json t = flags({R"({"path":"translation"})", R"({"path":"scale"})", R"({"wave":"spin"})", R"({"wave":"fold"})", R"({"wave":"recoil"})", R"({"axis":[1,2,0]})", R"({"amplitude":0.7})", R"({"frequency":2.5})", R"({"phase":0.3})", R"({"offset":-0.2})"});
                t.set("node", Json::string(node()));
                tracks.push(t);
            }
            ask.set("tracks", once(20) ? spoiled(tracks) : tracks);
            attempt([&] { add(generateClip(doc, ask)); });
            note(name + " clip");
            break;
        }
        case 9: {
            const Json ask = named(flags({R"({"prefix":"new-"})", R"({"prefix":"b."})", R"({"translation":[1,2,3]})"}), "node", 1);
            attempt([&] { add(duplicateParts(doc, ask)); });
            note(name + " copies");
            break;
        }
        default: {
            const size_t k = size_t(once(12) ? int64_t(i) : pick(3, 4));
            attempt([&] { add(jointPhysics(*models[k], all[k], flags({R"({"prefix":"door"})", R"({"root":"dynamic"})", R"({"motion":"kinematic"})", R"({"origin":[1,2,3]})", R"({"density":250})"}))); });
            note(name + " joint bodies");
            if (!once(4)) break;
            Json options = flags({R"({"samples":7})", R"({"from":-20})", R"({"to":0.6})", R"({"tolerance":0.01})", R"({"against":["base","plate"]})", R"({"spacing":0.1})"});
            if (!options.has("samples")) options.set("samples", Json::number(int64_t(4)));
            if (!options.has("spacing")) options.set("spacing", num(.15f));
            attempt([&] { add(jointSweep(all[k], k == 3 ? any({"lid", "drawer", "knob", "base"}) : k == 4 ? "k" : node(), options)); });
            note(name + " joint sweep");
        }
        }
    }
}

Json packed(size_t models) {
    Json j = at(R"({"id":"tavern-props","version":"1.2.3","title":"Tavern props","title-ru":"\u0422\u0430\u0432\u0435\u0440\u043d\u0430","summary":"Four props.","summary-pt-BR":"Quatro",
        "description":"Made \"by hand\".\nTwice.","description-de":"Von Hand","license":"CC0-1.0","authors":["A","B C"],"homepage":"https://example.org","tags":["props","wood","props"],
        "minEngine":"5.0.0","dependencies":{"other-pack":"^1.0.0"},"mount":"models/a/b","models":[],"lod":{"levels":[{"ratio":0.4,"maxPixels":200}]},"includeSources":false,"thumbnails":false,
        "previewYaw":0.3333333,"previewPitch":-0.2})");
    for (const char* k : {"version", "title-ru", "summary-pt-BR", "description", "description-de", "license", "authors", "homepage", "tags", "minEngine", "dependencies", "mount", "lod", "includeSources",
                          "thumbnails", "previewYaw", "previewPitch"})
        if (once(3)) j.erase(k);
    if (once(6)) j.set("lod", Json::fromBool(once(2)));
    auto list = Json::array();
    for (size_t i = 0; i < models; ++i) {
        const std::string name = "m_" + std::to_string(i);
        list.push(once(2) ? Json::string(name) : at((R"({"name":")" + name + R"(","title":")" + any({"Big one", "", "x"}) + R"(","title-ko":"k"})").c_str()));
    }
    j.set("models", list);
    return j;
}

// Packages of models: what is asked for, the files, the pictures.
void packs() {
    for (int turn = 0; turn < 4000; ++turn) {
        Json j = packed(size_t(pick(1, 5)));
        for (int64_t k = pick(0, 2); k > 0; --k) j = spoiled(j);
        if (once(3)) {
            const std::string key = any({"id", "version", "license", "minEngine", "homepage", "mount", "summary", "summary-ru", "title-xx", "description-", "title-en-GB", "authors", "tags"});
            const std::string value = any({"a", "ab", "A-b", "-ab", "a-", "1.2", "1.2.3", "1.2.3.4", "1..3", " 1.2.3", "01.2.30", "http://x", "https://", "a/b", "/a", "a//b", "a/", "../a", "a/./b", "a\\b", "c:/a", "Nemi",
                                           "OFL-1.1", "ofl-1.1", "", "a.b"});
            j.set(key, key == "authors" || key == "tags" ? row({}) : Json::string(value));
            if (key == "authors" || key == "tags") {
                auto all = Json::array();
                for (int64_t k = pick(0, 26); k > 0; --k) all.push(Json::string(std::string(size_t(once(30) ? pick(0, 90) : 5), char(pick('a', 'e')))));
                if (once(4)) all.push(Json::string(value));
                j.set(key, all);
            }
        }
        if (once(20)) {
            std::string far;
            for (int64_t k = pick(239, 241); k > 0; --k) far += once(2) ? "\xd1\x8f" : "a";
            j.set("summary-ja", Json::string(far));
        }
        attempt([&] { add(assetPackSpec(j)); });
        note("spec " + std::to_string(turn));
    }
    std::string content;
    for (int turn = 0; turn < 40; ++turn) {
        add(contentHash(content));
        content.push_back(char(pick(0, 255)));
    }
    note("marks");
    std::vector<Json> docs{robotDocument()};
    for (size_t i = 0; i < 3; ++i) docs.push_back(Json::parse(whole[i]));
    for (const char* kind : {"stairs", "rock", "fence"}) docs.push_back(generateDocument(kind, Json(), 2));
    for (int turn = 0; turn < 60; ++turn) {
        const auto built = build(docs[size_t(turn) % docs.size()]);
        for (auto& v : built.model->vertices) if (once(3)) v.color = uint32_t(pick(0, 0xffffffffll));
        attempt([&] { addBytes(renderThumbnail(*built.model, int(pick(once(9) ? 0 : 1, 90)), int(pick(1, 90)), part(-4, 4), part(-2, 2))); });
        note("thumbnail " + std::to_string(turn));
    }
    for (const size_t many : {1, 2, 3, 4, 5, 9, 10, 17, 38, 1, 2, 3}) {
        const Json spec = packed(many);
        std::vector<AssetPackInput> all;
        for (size_t i = 0; i < many; ++i) {
            AssetPackInput in{"m_" + std::to_string(i), docs[size_t(pick(0, int64_t(docs.size()) - 1))], ""};
            if (many > 5 && i > 1) in.document = docs[1];
            if (once(4)) in.document.set("lod", at(R"({"levels":[{"ratio":0.7,"maxPixels":400},{"ratio":0.3,"maxPixels":80.125},{"ratio":0.1,"maxPixels":20}]})"));
            if (once(4)) in.document.set("inspector", Json::object());
            if (once(3) || many > 20) {
                const int w = int(pick(1, 60)), h = int(pick(1, 60));
                std::vector<uint8_t> rgb;
                for (int k = 0; k < w * h * 3; ++k) rgb.push_back(uint8_t(pick(0, 255)));
                in.previewImage = once(9) ? "no picture" : encodeJpeg(rgb, w, h, int(pick(0, 101)));
            }
            all.push_back(std::move(in));
        }
        if (once(12)) all.pop_back();
        if (once(12)) std::swap(all.front(), all.back());
        attempt([&] {
            const auto pack = buildAssetPack(spec, all);
            add(pack.manifest), add(pack.catalog), add(pack.report);
            for (const auto& f : pack.files) {
                add(f.path);
                add(f.bytes);
                if (std::getenv("SAY") || list) note(f.path);
            }
        });
        note("pack of " + std::to_string(many));
    }
}

// A model at a moment, and what moves as a clip.
void moments() {
    std::vector<Json> docs{robotDocument()};
    for (size_t i = 0; i < 3; ++i) docs.push_back(Json::parse(whole[i]));
    for (int turn = 0; turn < 200; ++turn) {
        Json doc = docs[size_t(turn) % docs.size()];
        const auto clips = evaluateDocument(doc)["clips"];
        const auto clip = [&] { return clips.size() && !once(12) ? clips[size_t(pick(0, int64_t(clips.size()) - 1))].getStr("id") : std::string(any({"", "nothing"})); };
        const auto graph = [&] {
            const std::string node = evaluateDocument(doc)["nodes"][0].getStr("id");
            return at((R"({"nodes":[{"id":"c","kind":"clip","clip":")" + clip() + R"("},{"id":"r","kind":"rig","input":"c","units":[{"op":"transform","bone":")" + node + R"(","rotation":[0,0,0.4]}]}],"output":")" + any({"c", "r", "r", "?"}) + "\"}").c_str());
        };
        Json request = Json::object();
        request.set("clip", Json::string(clip()));
        if (!once(9)) request.set("time", num(part(once(30) ? -1 : 0, 4)));
        if (once(5)) request.set("graph", graph());
        const auto model = build(doc).model;
        attempt([&] { add(sample(*model, request)); });
        note("sample " + std::to_string(turn));
        if (!once(9)) request.set("duration", num(part(once(20) ? -1 : 0, once(9) ? 61 : 2)));
        if (!once(9)) request.set("fps", Json::number(int64_t(pick(once(20) ? 0 : 1, once(9) ? 121 : 40))));
        if (!once(9)) request.set("graph", graph());
        attempt([&] { add(bake(doc, request)); });
        note("bake " + std::to_string(turn));
    }
}

// Models with all that a file can hold.
void exported() {
    std::vector<Json> docs{robotDocument()};
    for (size_t i = 0; i < 3; ++i) docs.push_back(Json::parse(whole[i]));
    const auto name = [] { return std::string(any({"a", "Left \"arm\"", "\xd0\xba\xd0\xbe\xd1\x82", "tab\tline\n", "", "x\\y"})); };
    const auto index = [](size_t count) { return once(60) ? int(count) : int(pick(-1, int64_t(count) - 1)); };
    for (int turn = 0; turn < 600; ++turn) {
        auto built = build(docs[size_t(turn) % docs.size()]);
        Model& m = *built.model;
        for (auto& i : m.images) i.repeat = once(2), i.nearest = once(3);
        for (int64_t k = pick(0, 2); k > 0; --k) {
            Image i;
            i.name = name(), i.width = int(pick(1, 9)), i.height = int(pick(once(40) ? 0 : 1, 7)), i.repeat = once(2);
            for (int64_t c = i.width * i.height * 4; c > 0; --c) i.rgba.push_back(uint8_t(pick(0, 255)));
            m.images.push_back(std::move(i));
        }
        for (auto& t : m.materials) {
            if (once(3)) t.name = name();
            if (once(2)) t.baseColor = {part(0, 1), part(0, 1), part(0, 2), part(0, 1)}, t.metallic = part(0, 1), t.roughness = part(0, 1), t.emissive = three(0, 4);
            for (int* slot : {&t.baseTex, &t.mrTex, &t.normalTex, &t.occlusionTex, &t.emissiveTex}) if (once(3)) *slot = index(m.images.size());
            if (once(3)) t.normalScale = part(0, 3), t.occlusionStrength = part(0, 1);
            if (once(2)) t.alpha = AlphaMode(pick(0, 4)), t.alphaCutoff = part(0, 1);
            if (once(3)) t.uvOffset = {part(-1, 1), 0}, t.uvScale = {1, part(-1, 3)}, t.uvRotation = part(-3, 3);
            if (once(4)) t.shading = ShadingModel::Eye, t.eyeOptics = {part(0, 1), part(0, 1), part(-1, 1), part(0, 1)}, t.humanProfile.x = part(1, 2);
            t.doubleSided = once(2), t.vertexColors = once(2);
            if (once(3)) t.thinTransmission = part(0, 1);
            if (once(3)) t.shadowDiffusion = part(0, 1);
        }
        for (auto& d : m.meshes) {
            if (once(4)) d.name = name();
            if (once(5)) for (int64_t k = pick(1, 3); k > 0; --k) d.weights.push_back(part(0, 1)), d.morphTargetNames.push_back(name());
            if (once(6)) d.lods.push_back({int(pick(0, 3)), part(1, 900)});
            for (auto& p : d.primitives)
                if (once(5)) {
                    p.morphTargets = int(pick(1, 3));
                    for (size_t k = size_t(p.morphTargets) * p.vertexCount * 6 - size_t(once(20)); k > 0; --k) p.morphDeltas.push_back(part(-1, 1));
                }
        }
        for (auto& n : m.nodes) {
            if (once(5)) n.name = name();
            if (once(4)) for (float& w : n.weights) w = part(0, 1);
        }
        for (auto& c : m.clips) {
            if (once(3)) c.name = name();
            if (once(3)) c.channels.push_back({int(pick(0, 2)), AnimChannel::Weights, AnimChannel::Interp(pick(0, 2)), {0, .5f}, {0, 1, .2f, .3f}, 2});
        }
        if (once(3)) for (auto& v : m.vertices) v.color = uint32_t(pick(0, 0xffffffff));
        attempt([&] { addFile(once(3) ? exportGlb(m, at(R"({"made":"here","n":[1,2.5]})")) : exportGlb(m)); });
        note("file " + std::to_string(turn));
    }
}

struct Section {
    const char* name;
    void (*run)();
    uint64_t want;
};

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) return std::puts("usage: model_shapes <examples/modeling> [list]"), 2;
    examples = argv[1];
    if (argc > 2) list = std::fopen(argv[2], "w"), std::setvbuf(list, nullptr, _IOLBF, 1 << 12);
    const Section sections[] = {
        {"brushes", brushes, 0x0a35e3634c8e7ad0}, {"joints", joints, 0x7d4835c5d094156f}, {"bakes", bakes, 0x2aac65ee38e2621f}, {"elements", elements, 0x5d05cf53a3b15f8a}, {"shapes", shapes, 0x8d7f8e45e1830a07}, {"furs", furs, 0x3dca18f4ce76927c}, {"changes", changes, 0xeeef5753083804e0}, {"solids", solids, 0x782d1831b6d8258a}, {"pictures", pictures, 0x0809029d9e4dfec0}, {"edits", edits, 0x345d868351019ad6}, {"builds", builds, 0x7f3dd2f370d6cc8b}, {"exported", exported, 0xae6262a140922d85}, {"packs", packs, 0x854b39e1db52318a}, {"moments", moments, 0x904ea45b71247c0b}, {"questions", questions, 0xe82dd48ef1b5334c}, {"documents", documents, 0x4ad1c1652c6df92d},
    };
    int wrong = 0;
    const char* only = std::getenv("ONLY");
    for (const auto& s : sections) {
        if (only && std::string(only) != s.name) continue;
        state = 1, sum = 0;
        const auto start = std::chrono::steady_clock::now();
        s.run();
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        const bool good = list || sum == s.want;
        wrong += !good;
        std::printf("%s %s 0x%016llx, %.1f ms\n", good ? "ok  " : "FAIL", s.name, (unsigned long long)sum, ms);
    }
    if (list) std::fclose(list);
    return wrong != 0;
}
