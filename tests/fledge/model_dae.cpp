// Collada files that Fledge reads (engine/render/ModelFiles.cpp), whole and spoiled. The recorded result is that of the C++ that the
// Fledge code took the place of.
#include "model_digest.h"
using namespace modeldigest;
using std::string;

static bool beside(const string& path, string& out) {
    if (path.find("none") != string::npos) return false;
    out = path.find("bad") != string::npos ? "x" : picture(char(path.size()));
    return true;
}

// Now and then something else than the right thing.
static int often = 0;
static bool rare(int n = 60) { return often > 0 && below(n * often) == 0; }
static string id(const char* kind, int i) { return kind + std::to_string(rare() ? i + 7 : i); }
static string a(const char* key, const string& value) { return rare(150) ? string() : string(" ") + key + "=\"" + value + "\""; }
static string e(const string& name, const string& attributes, const string& inside) {
    if (inside.empty() && below(2)) return "<" + name + attributes + "/>";
    return "<" + name + attributes + ">" + inside + "</" + name + (below(9) ? ">" : " >\n");
}
static string gap() { return below(8) ? " " : "\n\t "; }
static string list(int n, float size = 1) {
    string s;
    for (int i = 0; i < n; ++i) s += (rare(3000) ? "1.#QNAN" : rare(3000) ? "1e39" : rare(3000) ? "+.5e1" : number(unit() * size)) + gap();
    return s;
}
static string floats(const string& name, int count, int stride, const string& data, int offset = 0) {
    return e("source", a("id", name), e("float_array", a("count", std::to_string(count * stride)), data) +
             (rare() ? "" : e("technique_common", "", e("accessor", a("source", "#x") + a("count", std::to_string(rare() ? count + 1 : count)) +
              (offset ? a("offset", std::to_string(offset)) : "") + (stride == 1 && below(2) ? "" : a("stride", std::to_string(stride))), ""))));
}
static string words(const string& name, const char* kind, const std::vector<string>& w) {
    string s;
    for (const auto& x : w) s += x + gap();
    return e("source", a("id", name), e(kind, "", s) + e("technique_common", "", e("accessor", a("count", std::to_string(w.size())), "")));
}
static string input(const string& kind, const string& source, int offset = -1, int set = -1) {
    return e("input", a("semantic", kind) + a("source", "#" + source) + (offset >= 0 ? a("offset", std::to_string(rare(900) ? 70 : offset)) : "") +
             (set >= 0 ? a("set", std::to_string(set)) : ""), "");
}
static string color() { return e("color", "", list(rare() ? 2 : 3 + below(2))); }
static string look() {
    if (below(3) == 0) return e("texture", a("texture", below(3) ? "smp" + std::to_string(below(3)) : id("im", below(4))) + a("texcoord", "UV"), "");
    return color();
}
static string one(const char* name, float v) { return e(name, "", e("float", "", number(v))); }

static string materials() {
    string images, effects, all;
    const char* paths[] = {"a.png", "./b.tga", "file:///g/c%20d.png", "file://g/e.png", "none.png", "bad.png", "..\\d\\f.png", " x&amp;y.png "};
    for (int i = 0; i < 4; ++i) {
        const string p = paths[below(8)];
        images += e("image", a("id", "im" + std::to_string(i)), rare() ? "" : e("init_from", "", below(4) ? p : e("ref", "", p)));
    }
    for (int i = 0; i < 4; ++i) {
        const char* kinds[] = {"phong", "blinn", "lambert", "constant", "toon"};
        const char* modes[] = {"A_ONE", "RGB_ZERO", "A_ZERO", "RGB_ONE"};
        string s, params;
        if (below(5)) s += e("diffuse", "", look());
        if (below(3) == 0) s += e("emission", "", look());
        if (below(2)) s += one("shininess", below(2) ? unit() : unit() * 100);
        if (below(3) == 0) s += e("transparent", below(2) ? a("opaque", modes[below(4)]) : "", look());
        if (below(3) == 0) s += one("transparency", (unit() + 1) / 2);
        for (int k = 0; k < 3; ++k) {
            const string n = std::to_string(k), im = id("im", below(4));
            if (below(3)) {
                params += e("newparam", a("sid", "sf" + n), e("surface", a("type", "2D"), rare() ? "" : e("init_from", "", im)));
                params += e("newparam", a("sid", "smp" + n), e("sampler2D", "", e("source", "", gap() + "sf" + n)));
            } else {
                params += e("newparam", a("sid", "smp" + n), e("sampler2D", "", e("instance_image", a("url", "#" + im), "")));
            }
        }
        if (below(4) == 0) s += e("extra", "", e("technique", "", e("double_sided", "", below(2) ? "1" : below(2) ? " true" : "0")));
        string more = below(3) ? "" : e("extra", "", e("technique", "", e("bump", "", e("texture", a("texture", "smp0"), ""))));
        effects += e("effect", a("id", "fx" + std::to_string(i)), e(rare() ? "profile_GLES" : "profile_COMMON", "", params + e("technique", "", e(kinds[rare() ? 4 : below(4)], "", s) + more)));
        all += e("material", a("id", "mat" + std::to_string(i)) + (below(2) ? a("name", "M&#x41;&lt;" + std::to_string(i)) : ""), e("instance_effect", a("url", "#" + id("fx", i)), ""));
    }
    return e("library_images", "", images) + e("library_effects", "", effects) + e("library_materials", "", all);
}

static int places[4];
static string geometry(int g) {
    const string n = "geo" + std::to_string(g);
    const int count = places[g], normals = 1 + below(9), uvs = 1 + below(9), colors = 1 + below(4), offset = below(4) ? 0 : 3;
    string s = floats(n + "p", count, 3, list(offset + count * 3, 10), offset) + floats(n + "n", normals, 3, list(normals * 3)) +
               floats(n + "t", uvs, 2, list(uvs * 2)) + floats(n + "u", uvs, 3, list(uvs * 3)) + floats(n + "c", colors, below(2) ? 3 : 4, list(colors * 4, 2));
    const bool inside = below(6) == 0;
    s += e("vertices", a("id", n + "v"), input("POSITION", n + "p") + (inside ? input("NORMAL", n + "n") : ""));
    const int whole = inside ? std::min(count, normals) : count;
    if (rare()) s += e("lines", "", "");
    for (int k = 1 + below(3); k > 0; --k) {
        const char* kinds[] = {"triangles", "polylist", "polygons", "trifans", "tristrips", "linestrips"};
        const string kind = kinds[rare() ? 5 : below(5)];
        std::vector<int> sizes{whole};
        string p = input("VERTEX", rare() ? "other" : n + "v", 0), counts;
        const bool together = below(4) == 0;
        if (below(2)) { if (!together) sizes.push_back(normals); p += input("NORMAL", n + "n", together ? 0 : int(sizes.size()) - 1); if (together) sizes[0] = std::min(sizes[0], normals); }
        if (below(2)) { sizes.push_back(uvs); p += input("TEXCOORD", n + "t", int(sizes.size()) - 1, below(3)); }
        if (below(5) == 0) { sizes.push_back(uvs); p += input("TEXCOORD", n + "u", int(sizes.size()) - 1, below(3)); }
        if (below(4) == 0) { sizes.push_back(colors); p += input("COLOR", n + "c", int(sizes.size()) - 1); }
        if (below(9) == 0) { sizes.push_back(5); p += input("TANGENT", "nothing", int(sizes.size()) - 1); }
        auto corners = [&](int c) {
            string t;
            for (int i = 0; i < c; ++i) for (const int m : sizes) t += std::to_string(rare(3000) ? m : below(m)) + gap();
            return t;
        };
        const int shapes = below(12) ? 1 + below(6) : 0;
        if (kind == "triangles") p += e("p", "", corners(shapes * 3));
        else if (kind == "polylist") {
            int all = 0;
            for (int i = 0; i < shapes; ++i) { const int c = rare() ? below(3) : 3 + below(4); all += c; counts += std::to_string(c) + gap(); }
            p += e("vcount", "", counts) + e("p", "", corners(rare() ? all - 1 : all));
        } else for (int i = 0; i < shapes; ++i) p += below(12) ? e("p", "", corners(3 + below(4))) : e("ph", "", e("p", "", corners(4)) + e("h", "", corners(3)));
        s += e(kind, (below(5) ? a("material", "sym" + std::to_string(below(3))) : "") + a("count", std::to_string(shapes)), p);
    }
    return e("geometry", a("id", n) + (below(2) ? a("name", "G" + n) : ""), rare() ? e("convex_mesh", "", s) : e("mesh", "", s));
}

static int nodes = 0;
static bool byId = false;
static string bindings() {
    if (rare()) return "";
    string s;
    for (int i = 0; i < 3; ++i) if (!rare()) s += e("instance_material", a("symbol", "sym" + std::to_string(i)) + a("target", "#" + id("mat", below(4))), "");
    return e("bind_material", "", e("technique_common", "", s));
}
static string turn(float most) { return list(3) + number(unit() * most); }
static string step(int k) {
    const string sid = below(12) ? a("sid", "s" + std::to_string(k)) : "";
    switch (below(9)) {
    case 0: return e("matrix", sid, "1 0 0 " + number(unit()) + " 0 0 1 " + number(unit()) + " 0 -1 0 0 0 0 0 1");
    case 1: return e("matrix", sid, list(12) + "0 0 0 1");
    case 2: return e("lookat", sid, list(9, 5));
    case 3: return rare() ? e("skew", sid, list(7)) : e("scale", sid, list(3, 2));
    case 4: return e("scale", sid, below(3) ? "1 1 1" : "2 2 -2");
    case 5: case 6: return e("rotate", sid, below(2) ? "0 0 1 " + number(unit() * 200) : turn(180));
    default: return e("translate", sid, list(rare(900) ? 2 : 3, 10));
    }
}
static string node(int depth, bool bone) {
    const int number = nodes++;
    const string n = std::to_string(number);
    string s;
    for (int k = below(4); k >= 0; --k) s += step(k);
    if (below(3) == 0) s += e("instance_geometry", a("url", "#" + id("geo", below(4))), bindings());
    if (below(4) == 0) s += e("instance_controller", a("url", "#" + id("con", below(4))), (below(3) ? e("skeleton", "", "#" + id("n", below(4))) : "") + bindings());
    if (below(9) == 0) s += e("instance_node", a("url", "#lib" + std::to_string(below(rare(200) ? 4 : 2))), "");
    if (bone) for (int k = depth > 5 ? 0 : below(4); k > 0; --k) s += node(depth + 1, true);
    string more;
    if (below(3)) { more = a("sid", "b" + n) + a("type", "JOINT"); }
    return e("node", a("id", "n" + n) + (below(3) ? a("name", "N" + n) : "") + more, s);
}

static string controller(int c) {
    const string n = "con" + std::to_string(c);
    if (below(9) == 0) return e("controller", a("id", n), e("morph", a("source", "#" + id("geo", below(4))), ""));
    const int g = below(4), joints = below(6) ? 1 + below(6) : 90 + below(30), weights = 1 + below(9);
    std::vector<string> names;
    for (int i = 0; i < joints; ++i) names.push_back((byId ? "n" : below(9) ? "b" : "N") + std::to_string(joints > 9 ? i : below(std::max(1, nodes - 1))));
    string counts, v, matrices;
    for (int i = rare() ? 1 : 0; i < places[g]; ++i) {
        const int k = below(9) ? 1 + below(5) : below(8);
        counts += std::to_string(k) + " ";
        for (int j = 0; j < k; ++j) v += std::to_string(rare(600) ? -1 : below(joints)) + " " + std::to_string(rare(3000) ? weights : below(weights)) + " ";
    }
    if (rare()) v.resize(v.size() / 2);
    for (int i = 0; i < joints; ++i) matrices += list(12, 3) + "0 0 0 1 ";
    string s = below(2) ? e("bind_shape_matrix", "", list(12, 2) + "0 0 0 1") : "";
    s += words(n + "j", byId ? "IDREF_array" : "Name_array", names) + floats(n + "m", joints, 16, matrices) + floats(n + "w", weights, 1, list(weights) );
    if (!rare()) s += e("joints", "", input("JOINT", n + "j") + (rare(20) ? "" : input("INV_BIND_MATRIX", n + "m")));
    if (!rare()) s += e("vertex_weights", a("count", "1"), input("JOINT", n + "j", 0) + input("WEIGHT", n + "w", 1) + e("vcount", "", counts) + e("v", "", v));
    return e("controller", a("id", n) + (below(2) ? a("name", "C" + n) : ""), e("skin", a("source", "#" + (rare(20) ? "con0" : id("geo", g))), s));
}

static int moves = 0;
static string animation(int depth) {
    const string n = "an" + std::to_string(moves++);
    const int keys = 1 + below(5);
    string times, all;
    float t = rare() ? -1.f : float(below(3)) / 4;
    std::vector<string> joins;
    const char* kinds[] = {"LINEAR", "STEP", "BEZIER", "HERMITE"};
    const int kind = below(4);
    const char* members[] = {"", "", ".X", ".Y", ".Z", ".ANGLE", "(3)", "(0)(3)", "(1)(1)", ".Q", "(9", "(99)"};
    const string member = members[rare(4) ? below(12) : below(9)];
    const int stride = member.empty() ? (below(2) ? 3 : below(2) ? 4 : 16) : 1;
    for (int i = 0; i < keys; ++i) {
        times += number(t) + " ";
        t += rare() ? -1.f : float(1 + below(8)) / 8;
        joins.push_back(kinds[rare(4) ? below(4) : kind < 3 ? kind : 0]);
    }
    all += floats(n + "i", keys, 1, times) + floats(n + "o", keys, stride, list(keys * stride, below(2) ? 3 : 200)) + words(n + "k", "Name_array", joins);
    const int bend = below(3) ? 2 : 1;
    string bends[2];
    for (auto& b : bends) for (int i = 0; i < keys; ++i) for (int k = 0; k < stride; ++k) b += (bend == 2 ? number(float(below(20)) / 10) + " " : "") + number(unit() * 9) + " ";
    all += floats(n + "a", keys, stride * bend, bends[0]) + floats(n + "b", keys, stride * bend, bends[1]);
    all += e("sampler", a("id", n + "s"), input("INPUT", n + "i") + (rare() ? "" : input("OUTPUT", n + "o")) + (below(9) ? input("INTERPOLATION", n + "k") : "") +
             (kind == 2 && !rare(9) ? input("IN_TANGENT", n + "a") + input("OUT_TANGENT", n + "b") : ""));
    for (int k = 1 + below(2); k > 0; --k)
        all += e("channel", a("source", "#" + n + (rare() ? "x" : "s")) + a("target", rare() ? "mat0" : (below(9) ? "" : "./") + id("n", below(std::max(1, std::min(nodes, 4)))) + "/s" + std::to_string(below(rare(4) ? 5 : 3)) + member), "");
    if (depth < 3) for (int k = below(3); k > 1; --k) all += animation(depth + 1);
    return e("animation", a("id", n), all);
}

static string dae() {
    nodes = moves = 0;
    byId = below(4) == 0;
    const char* ups[] = {"Y_UP", "Z_UP", " X_UP ", "Q"};
    string s = "<?xml version=\"1.0\"?>\n<!-- a > b -->\n", in;
    if (below(5)) in += e("asset", "", (below(2) ? e("unit", a("name", "inch") + a("meter", below(5) ? "0.0254" : below(2) ? "1" : "0"), "") : "") + (below(4) ? e("up_axis", "", ups[rare() ? 3 : below(3)]) : ""));
    in += materials();
    string shapes, scene, library, controllers, animations, clips;
    for (int i = 0; i < 4; ++i) { places[i] = 3 + below(12); shapes += geometry(i); }
    for (int i = 1 + below(3); i > 0; --i) scene += node(0, true);
    if (below(9) == 0) while (nodes < 100) scene += node(1, true);
    for (int i = 0; i < 3; ++i) library += e("node", a("id", "lib" + std::to_string(i)), step(0) + (below(2) ? e("instance_geometry", a("url", "#geo1"), bindings()) : e("instance_node", a("url", "#lib" + std::to_string(rare() ? 0 : i + 1)), "")));
    for (int i = 0; i < 4; ++i) controllers += controller(i);
    for (int i = below(5); i > 0; --i) animations += animation(0);
    if (moves && below(3) == 0) for (int i = 1 + below(3); i > 0; --i) {
        string use;
        for (int k = 1 + below(3); k > 0; --k) use += e("instance_animation", a("url", "#" + id("an", below(moves))), "");
        clips += e("animation_clip", a("id", "clip" + std::to_string(i)) + (below(2) ? a("name", "Clip") : "") + (below(2) ? a("start", number(float(below(5)) / 4)) : "") + (below(2) ? a("end", number(float(below(9)) / 4)) : ""), use);
    }
    if (rare()) scene = "";
    in += e("library_geometries", "", shapes) + e("library_controllers", "", controllers) + e("library_nodes", "", library);
    if (!animations.empty()) in += e("library_animations", "", animations);
    if (!clips.empty()) in += e("library_animation_clips", "", clips);
    in += e("library_visual_scenes", "", e("visual_scene", a("id", "vs"), scene));
    if (below(5)) in += e("scene", "", e("instance_visual_scene", a("url", "#" + (rare() ? string("no") : string("vs"))), ""));
    return s + e(rare(300) ? "KML" : "COLLADA", a("version", "1.4.1"), in);
}

static string wide(const string& s, bool high) {
    string out = high ? "\xfe\xff" : "\xff\xfe";
    for (const char c : s) { out += high ? '\0' : c; out += high ? c : '\0'; }
    return out;
}

int main() {
    moving = &loose; // places and sizes of nodes come from sines too
    Counts counts;
    for (int i = 0; i < 4000; ++i) {
        often = i % 4;
        string file = dae();
        if (i % 7 == 1) spoil(file);
        if (i % 50 == 3) file = wide(file, below(2));
        load(loadDae, below(4) ? "g/a.dae" : "a.dae", file, beside, counts);
    }
    std::printf("model_dae: %d read, %d refused, %08x %08x\n", counts.read, counts.refused, hash, loose);
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want = 0x04de0bc7u;
#else
    const uint32_t want = 0x7a3cd2a4u;
#endif
    return hash == want ? 0 : 1;
}
