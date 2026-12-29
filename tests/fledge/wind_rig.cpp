// Parts of models that sway in the wind: masks, tables for the graphics card, binding, files (engine/render/WindRig.h, WindRigModel.h).
// The recorded results are those of the C++ before.
#include "engine/render/WindRigModel.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <regex>
#include <stdexcept>
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::wind;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static float unit() { return float(below(2001)) / 1000 - 1; }
static float3 point(float size) {
    const float x = unit() * size, y = unit() * size, z = unit() * size;
    return {x, y, z};
}
static float between(float a, float b) { return a + (b - a) * float(below(1001)) / 1000; }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(float v) {
    if (dump) std::fprintf(dump, "%.9g\n", double(v));
    uint32_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 4);
    for (int i = 0; i < 4; ++i) hash = (hash ^ ((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(int v) { add(float(v)); }
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static void add(const std::string& s) {
    for (char c : s) add(int(c));
}
static void add(uint32_t v) { add(int(v >> 16u)), add(int(v & 65535u)); }
static void add(uint64_t v) { add(uint32_t(v >> 32u)), add(uint32_t(v)); }
static void add(V3 v) { add(v.x), add(v.y), add(v.z); }
static void add(const std::vector<uint8_t>& list) {
    add(int(list.size()));
    for (uint8_t v : list) add(int(v));
}
static void add(const std::optional<float>& v) { add(v ? *v : -7.f); }
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static void add(const WindRig& r) {
    add(r.unitExponent), add(int(r.nodes.size()));
    for (const WindNode& n : r.nodes) add(n.pivot), add(n.axis), add(n.length), add(int(n.parent)), add(int(n.mask)), add(int(n.depth)), add(n.stiffness), add(n.flex), add(n.phase);
}
static void add(const WindProfile& p) {
    add(p.leafFlutter), add(int(p.levels.size()));
    for (const WindLevel& l : p.levels) add(l.mask), add(l.stiffness), add(l.flex);
}
static void add(const WindMaskLibrary& l) {
    add(uint64_t(l.revision()));
    for (const auto& [name, index] : l.namedMasks()) {
        add(name), add(int(index));
        for (uint8_t v : l.mask(index)) add(int(v));
    }
    std::vector<uint8_t> px;
    int w = 0, h = 0;
    l.packAtlas(px, w, h);
    add(w), add(h), add(px);
}

static int failed = 0, refused = 0, done = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}
template <class F> static void run(F&& f) {
    try {
        f();
        ++done;
    } catch (const std::exception& e) {
        ++refused;
        add(std::string(e.what()));
    }
}
template <class F> static void timed(const char* what, int times, F&& f) {
    double best = 1e30;
    for (int r = 0; r < 15; ++r) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / times);
    }
    std::printf("%-24s %10.3f us\n", what, best);
}

#ifdef OLD_WIND
static void load(WindMaskLibrary& l, const std::string& text) { l.loadJson(Json::parse(text)); }
static WindModelSpec spec(const std::string& text, const WindProjectData& p) { return parseWindSpec(Json::parse(text), p); }
#else
static void load(WindMaskLibrary& l, const std::string& text) { l.loadText(text); }
static WindModelSpec spec(const std::string& text, const WindProjectData& p) { return parseWindSpec(text, p); }
#endif

static const char* const names[] = {"rigid", "linear", "trunk", "branch", "twig", "leaf", "tip", "uniform"};
static std::string curveName() { return names[below(8)]; }
static V3 spot(float size) {
    const float3 p = point(size);
    return {p.x, p.y, p.z};
}

static WindProfile profile() {
    WindProfile p;
    if (below(2)) return p;
    p.levels.resize(1 + below(4));
    for (WindLevel& l : p.levels) l.mask = below(40) ? curveName() : "none", l.stiffness = between(-0.2f, 1.2f), l.flex = between(-0.2f, 2.4f);
    return p;
}

static std::vector<WindNodeDesc> parts(int count, float size) {
    std::vector<WindNodeDesc> out;
    for (int i = 0; i < count; ++i) {
        WindNodeDesc d;
        d.parent = i && below(8) ? int(below(uint32_t(i))) : -1;
        if (!below(300)) d.parent = i;
        d.pivot = spot(size), d.tip = below(12) ? d.pivot + spot(size * 0.4f) : d.pivot;
        if (!below(400)) d.tip.y = below(2) ? INFINITY : NAN;
        if (!below(3)) d.mask = below(60) ? curveName() : "what";
        if (!below(3)) d.stiffness = between(-0.5f, 1.5f);
        if (!below(3)) d.flex = between(-0.5f, 2.5f);
        out.push_back(std::move(d));
    }
    return out;
}

static Model model(int nodes, int each, bool shared) {
    Model m;
    for (int i = 0; i < 3; ++i) {
        Material a;
        a.name = "m" + std::to_string(i);
        a.vertexColors = below(2) != 0;
        m.materials.push_back(a);
    }
    for (int n = 0; n < nodes; ++n) {
        Node node;
        node.name = (below(2) ? "Branch" : "leaf") + std::to_string(n);
        node.parent = n && below(6) ? int(below(uint32_t(n))) : -1;
        node.t = point(2);
        const float3 axis = normalize(point(1) + float3{0, 1.5f, 0});
        node.r = quat::axisAngle(axis, between(-2, 2));
        const float a = between(0.5f, 1.5f), b = between(0.5f, 1.5f);
        node.s = {a, b, a};
        if (below(5)) {
            node.mesh = int(m.meshes.size());
            if (shared && !below(8) && node.mesh) node.mesh = int(below(uint32_t(node.mesh)));
            else {
                MeshDef mesh;
                mesh.name = "mesh" + std::to_string(m.meshes.size());
                const int pieces = 1 + int(below(2));
                for (int k = 0; k < pieces; ++k) {
                    Primitive p;
                    p.material = below(9) ? int(below(3)) : -1;
                    p.firstVertex = uint32_t(m.vertices.size());
                    p.vertexCount = below(20) ? uint32_t(each) : 0;
                    p.firstIndex = uint32_t(m.indices.size());
                    p.indexCount = p.vertexCount / 3 * 3;
                    for (uint32_t v = 0; v < p.vertexCount; ++v) {
                        ModelVertex x;
                        x.pos = below(30) ? point(1) : float3{0, 0, 0};
                        x.nrm = normalize(point(1) + float3{0, 1.2f, 0});
                        const float3 t = below(9) ? point(1) : float3{0, 0, 0};
                        x.tangent = {t.x, t.y, t.z, below(2) ? 1.f : -1.f};
                        m.vertices.push_back(x);
                        if (v < p.indexCount) m.indices.push_back(p.firstVertex + v);
                    }
                    mesh.primitives.push_back(p);
                }
                m.meshes.push_back(std::move(mesh));
            }
        }
        m.nodes.push_back(std::move(node));
    }
    m.finalize();
    return m;
}

static void add(const Model& m) {
    for (const ModelVertex& v : m.vertices) add(v.pos), add(v.nrm), add(v.tangent.x), add(v.tangent.y), add(v.tangent.z), add(v.tangent.w), add(v.color);
    for (const Node& n : m.nodes) add(n.t), add(n.r.w), add(n.s);
    for (const Image& i : m.images) add(i.name), add(i.width), add(i.height), add(int(i.nearest)), add(*i.sharedRgba);
    for (const Material& a : m.materials) add(int(a.shaderGraph != nullptr)), add(a.graphTextures[0]), add(a.graphTextures[1]), add(int(a.vertexColors));
}
static void add(const WindBindReport& r) { add(int(r.vertices)), add(int(r.nodes)), add(int(r.materials)), add(int(r.vertexColorMaterials)), add(r.rigKey); }
static void add(const WindBinding& b) {
    for (uint16_t n : b.node) add(int(n));
    for (float f : b.flutter) add(f);
}
static void add(const WindModelSpec& s) {
    add(s.profile), add(s.seed);
    for (const WindRule& r : s.rules) add(r.node), add(r.mask), add(r.stiffness), add(r.flex), add(r.flutter);
    for (const std::string& n : s.flutterMaterials) add(n);
    for (const std::string& n : s.materials) add(n);
    for (const std::string& n : s.skeletonNames) add(n);
    for (const WindNodeDesc& d : s.skeleton) add(d.parent), add(d.pivot), add(d.tip), add(d.mask), add(d.stiffness), add(d.flex);
}
static void lines(const Model& m) {
    const auto view = findWindRig(m);
    add(int(view.has_value()));
    if (!view) return;
    add(view->decoded);
    std::vector<WindDebugLine> out(1);
    const mat4 moved = mat4::translate(point(5));
    const mat4 at = moved * mat4::rotateY(unit()) * mat4::scale({1.5f, 0.5f, 2});
    const WindDrawParams w{unit(), unit(), between(0, 40), between(0, 1)};
    const int pieces = int(below(20));
    windRigDebugLines(*view, at, w, out, pieces, 1 + below(40));
    add(int(out.size()));
    for (const WindDebugLine& l : out) add(l.a), add(l.b), add(l.rgba);
}

static const char* const kMasks = R"({"masks": {"pine": [[0, 0], [0.4, 0.1], [1, 0.9]], "flag": [[0.1, 0.2], [0.05, 0.6], [1, 1]], "same": [[0, 0], [1, 1]]}})";
static const char* const kProfiles = R"({"profiles": {"pine": {"levels": [{"mask": "pine", "stiffness": 0.9, "flex": 0.3}, {"mask": "twig"}, {"flex": 7}], "leafFlutter": 0.5}, "flag": {}}})";
static const char* const kSpec[] = {
    R"({"profile": "pine", "rules": [{"node": "branch*", "mask": "flag", "flex": 1.5}, {"node": "Leaf3", "stiffness": 0.25, "flutter": 0.75}], "flutterMaterials": ["m1", "none"], "seed": 77})",
    R"({"profile": {"levels": [{"mask": "leaf", "stiffness": 0.5, "flex": 2}]}, "materials": ["m0", "m2"], "skeleton": [{"name": "mast", "pivot": [0, 0, 0], "tip": [0, 3, 0], "mask": "pine"}, {"parent": "mast", "pivot": [0, 2, 0], "tip": [1.5, 2, 0], "stiffness": 0.125, "flex": 1}, {"name": "end", "parent": "node1", "pivot": [1, 2, 0], "tip": [2, 1, 1]}], "flutterMaterials": ["m2"]})",
    R"({"skeleton": [{"pivot": [0, 0, 0], "tip": [0, 1, 0]}], "materials": ["m9"]})",
    R"({})"};

// A text with a few places changed.
static std::string spoiled(std::string s) {
    static const char* const bits[] = {"[", "]", "{", "}", ",", ":", "\"", "null", "-3", "5", "0.5", "true", "\"\"", "1e9", "\"mast\"", "[[0,0.5]]"};
    for (uint32_t i = below(3); i < 3; ++i) {
        const size_t at = below(uint32_t(s.size()));
        if (below(2)) s.erase(at, 1 + below(6));
        else s.insert(at, bits[below(16)]);
        if (s.empty()) s = " ";
    }
    return s;
}

// The JSON of the standard: the reader before also took a comma before a bracket, and 05, 1.2.3 and 1e999 for numbers.
static bool standard(const std::string& s) {
    static const std::regex number("-?(0|[1-9][0-9]*)([.][0-9]+)?(e[0-9]{1,2})?");
    char last = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        const char c = s[i];
        if (c == '"') {
            while (++i < s.size() && s[i] != '"') {}
        } else if (std::strchr("-+.0123456789", c)) {
            const size_t end = s.find_first_not_of("-+.0123456789e", i);
            if (!std::regex_match(s.substr(i, end - i), number)) return false;
            i = std::min(end, s.size()) - 1;
        } else if (last == ',' && (c == ']' || c == '}')) return false;
        if (c != ' ') last = c;
    }
    return true;
}

// The reason of a refusal is compared except for what the reader of JSON itself says.
template <class F> static void read(F&& f) {
    try {
        f();
        ++done;
    } catch (const std::exception& e) {
        ++refused;
        const std::string what = e.what();
        add(what.starts_with("wind") || what.starts_with("unknown") ? what : "json");
    }
}

int main() {
    if (const char* at = std::getenv("NEMI_DUMP")) dump = std::fopen(at, "w");
    // Curves and their library.
    for (int i = 0; i < 400; ++i) {
        std::vector<std::pair<float, float>> curve;
        for (uint32_t k = below(7); k > 0; --k) {
            const float t = !below(3) && !curve.empty() ? curve.back().first : between(0, 1);
            curve.push_back({t, between(0, 1)});
        }
        if (!below(12) && !curve.empty()) curve.back().second = below(2) ? NAN : 1.5f;
        run([&] {
            const MaskSamples m = bakeMaskCurve(curve);
            for (uint8_t v : m) add(int(v));
            for (int k = 0; k < 20; ++k) add(sampleMask(m, between(-0.5f, 1.5f)));
        });
    }
    {
        WindMaskLibrary l;
        add(l);
        for (int i = 0; i < 500; ++i) run([&] {
            const std::string name = !below(20) ? "" : "c" + std::to_string(below(400));
            const float a = between(0, 1), b = between(0, 1);
            add(int(l.addCurve(name, {{0, a}, {1, b}})));
        });
        add(l);
        run([&] { l.require("none"); });
        run([&] { WindMaskLibrary().mask(200); });
    }
    const uint32_t curves = taken("curves");

    // Tables of parts and what they do to a point.
    for (int i = 0; i < 500; ++i) {
        const float size = i % 5 == 4 ? std::pow(10.f, between(-3, 7)) : 4;
        const auto list = parts(int(below(60)), size);
        const WindProfile p = profile();
        const uint64_t high = below(1u << 31), seed = (high << 32u) | below(1u << 31);
        run([&] {
            const WindMaskLibrary l;
            const WindRig rig = buildWindRig(list, p, l, seed);
            add(rig);
            std::vector<uint8_t> table, atlas;
            int w = 0, h = 0, aw = 0, ah = 0;
            packWindRig(rig, table, w, h);
            l.packAtlas(atlas, aw, ah);
            add(w), add(h), add(table), add(windTextureKey(table));
            if (!below(4)) {
                const uint32_t which = below(uint32_t(table.size()));
                table[which] = uint8_t(below(256));
            }
            const PackedWindRig packed(table, w, atlas, aw);
            for (int k = 0; k < 12; ++k) {
                const V3 at = spot(size), nrm = spot(1);
                const uint16_t part = uint16_t(below(uint32_t(list.size()) + 2));
                const float flutter = between(-0.2f, 1.2f);
                const uint32_t colour = encodeWindVertex(part, flutter, between(-0.2f, 1.2f));
                add(colour);
                const WindDrawParams wind{unit() * 2, unit() * 2, between(0, 100), between(0, 1)};
                add(packed.offset(at, nrm, colour, below(9) ? wind : WindDrawParams{}));
            }
            if (!below(10)) table.resize(below(uint32_t(table.size())));
            add(decodeWindRig(table, below(20) ? w : 32));
        });
    }
    const uint32_t tables = taken("tables");

    // Models.
    const auto atlas = WindMaskAtlas::fromLibrary(WindMaskLibrary());
    add(atlas->key()), add(int(atlas->masks()));
    for (int i = 0; i < 250; ++i) {
        const int nodes = 1 + int(below(14));
        Model m = model(nodes, 3 + int(below(30)), i % 4 == 3);
        const WindMaskLibrary l;
        const bool own = below(2);
        WindBinding b;
        const auto list = parts(1 + int(below(20)), 3);
        std::vector<uint8_t> only(m.vertices.size());
        for (uint8_t& v : only) v = uint8_t(below(3));
        WindModelSpec s;
        s.profile = profile(), s.seed = below(1000);
        for (uint32_t k = below(4); k > 0; --k) {
            WindRule r;
            r.node = below(2) ? "bRANCH*" : below(3) ? "Leaf" + std::to_string(below(14)) : below(2) ? "*" : "";
            if (below(2)) r.mask = curveName();
            if (below(2)) r.stiffness = between(0, 1);
            if (below(2)) r.flex = between(0, 2);
            if (below(2)) r.flutter = between(0, 1);
            s.rules.push_back(r);
        }
        if (below(2)) s.flutterMaterials = {"m1", "no"};
        run([&] {
            const WindRig rig = own ? rigFromModelNodes(m, s, l, b) : buildWindRig(list, s.profile, l, s.seed);
            if (!own) b = bindNearest(m, rig, below(2) ? &only : nullptr);
            add(rig), add(b);
            if (!below(5) && !b.node.empty()) b.node[below(uint32_t(b.node.size()))] = 5000;
            if (!below(15)) b.node.push_back(1);
            std::vector<int> dresses;
            if (!below(3)) dresses = {int(below(3))};
            if (!below(20)) dresses = {3};
            add(bindWindRig(m, rig, *atlas, b, dresses, below(3) ? &l : nullptr));
        });
        add(m);
        lines(m);
    }
    const uint32_t models = taken("models");

    // Files.
    const auto files = [](const std::string& masks, const std::string& profiles, const std::string& own) {
        return FileReader([=](const std::string& path, std::string& out) {
            const std::string* from = path == "content/wind/masks.json" ? &masks : path == "wind/profiles.json" ? &profiles : path == "tree.wind.json" ? &own : nullptr;
            if (!from || from->empty()) return false;
            out = *from;
            return true;
        });
    };
    const auto project = windProjectData(files(kMasks, kProfiles, ""));
    add(project->masks);
    for (const auto& [name, p] : project->profiles) add(name), add(p);
    for (int i = 0; i < 3000; ++i) {
        const int which = i % 6;
        const std::string text = i < 6 ? (which < 4 ? kSpec[which] : which == 4 ? kMasks : kProfiles) : spoiled(which < 4 ? kSpec[which % 2] : which == 4 ? kMasks : kProfiles);
        if (!standard(text)) continue;
        if (dump) std::fprintf(dump, "## %s\n", text.c_str());
        if (which < 4) read([&] { add(spec(text, *project)); });
        else if (which == 4) {
            WindMaskLibrary l;
            read([&] { load(l, text); });
            add(l);
        } else read([&] {
            std::vector<std::string> warned;
            const auto p = windProjectData(files("", text, ""), &warned);
            for (const auto& [name, one] : p->profiles) add(name), add(one);
            for (const std::string& w : warned) add(w.find(": wind") != std::string::npos ? w : "json");
        });
    }
    for (int i = 0; i < 60; ++i) {
        Model m = model(1 + int(below(8)), 12, false);
        std::vector<std::string> warned;
        const char* const masks = below(3) ? kMasks : "";
        const char* const profiles = below(3) ? kProfiles : "";
        const char* const own = below(8) ? kSpec[below(4)] : "";
        add(int(applyWindSidecar(m, "tree", files(masks, profiles, own), &warned)));
        for (const std::string& w : warned) add(w);
        add(m);
        lines(m);
    }
    const uint32_t texts = taken("texts");
    std::printf("done %d refused %d\n", done, refused);

    if (std::getenv("NEMI_TIME")) {
        state = 9;
        const WindMaskLibrary l;
        std::vector<WindNodeDesc> list;
        for (int i = 0; i < 400; ++i) {
            WindNodeDesc d;
            d.parent = i ? int(below(uint32_t(i))) : -1, d.pivot = spot(4), d.tip = spot(4);
            list.push_back(d);
        }
        const WindRig rig = buildWindRig(list, {}, l, 1);
        std::vector<uint8_t> table, masks;
        int w = 0, h = 0, aw = 0, ah = 0;
        packWindRig(rig, table, w, h), l.packAtlas(masks, aw, ah);
        const PackedWindRig packed(table, w, masks, aw);
        const Model m = model(40, 500, false);
        WindModelSpec s;
        s.rules = {{"branch*", "twig", {}, {}, 0.5f}};
        const WindBinding near = bindNearest(m, rig);
        std::printf("%zu vertices, %zu parts\n", m.vertices.size(), rig.nodes.size());
        float sum = 0;
        timed("rig of 400 parts", 20, [&] { sum += buildWindRig(list, {}, l, 1).nodes[3].phase; });
        timed("table", 20, [&] { packWindRig(rig, table, w, h); });
        timed("table read", 20, [&] { sum += decodeWindRig(table, w).nodes[5].length; });
        timed("key", 100, [&] { sum += float(windTextureKey(table) & 3u); });
        timed("one point", 10000, [&] { sum += packed.offset({1, 2, 3}, {0, 1, 0}, 77, {1, 0.5f, sum, 0}).x * 1e-9f; });
        timed("colour", 100000, [&] { sum += float(encodeWindVertex(5, 0.5f, 0.25f) & 1u); });
        timed("one mask", 100000, [&] { sum += sampleMask(l.mask(2), 0.3f); });
        timed("library", 20, [&] { sum += float(WindMaskLibrary().size()); });
        timed("nearest", 1, [&] { sum += float(bindNearest(m, rig).node[0]); });
        Model copy = m;
        timed("copy of the model", 1, [&] { copy = m; });
        timed("copy and bind", 1, [&] { copy = m, bindWindRig(copy, rig, *atlas, near, {}, &l); });
        timed("copy and rig of nodes", 1, [&] { WindBinding b; copy = m, sum += rigFromModelNodes(copy, s, l, b).nodes[0].phase; });
        bindWindRig(copy = m, rig, *atlas, near);
        const auto view = findWindRig(copy);
        std::vector<WindDebugLine> out;
        timed("lines", 1, [&] { out.clear(), windRigDebugLines(*view, mat4{}, {1, 0, 2, 0.5f}, out); });
        timed("file of a model", 50, [&] { sum += spec(kSpec[1], *project).profile.leafFlutter; });
        if (sum == 7) std::puts("");
    }
    expect("curves", curves, 0x83789bb3);
    expect("tables", tables, 0xddaff60f);
    expect("models", models, 0xca588527);
    expect("texts", texts, 0x890c80fc);
    return failed;
}
