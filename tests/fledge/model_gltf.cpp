// glTF files that Fledge reads (engine/render/ModelFiles.cpp), whole and wrong. The recorded result is that of the C++ that the Fledge code
// took the place of.
#include "model_digest.h"
#include <utility>
using namespace modeldigest;
using std::string;

static string buffer, views, accessors; // of the file that is being made
static int viewCount = 0, accessorCount = 0, often = 0;
static bool rare(int n = 60) { return often > 0 && below(n * often) == 0; }
static string s(int64_t v) { return std::to_string(v); }

static bool beside(const string& path, string& out) {
    if (path.find("none") != string::npos) return false;
    out = path.find(".bin") != string::npos ? buffer : path.find("bad") != string::npos ? "x" : picture(char(path.size()));
    return true;
}

struct Fields { // an object with commas where they belong
    string text;
    int most = 200; // how seldom a field is left out
    void operator()(const char* key, const string& value) {
        if (rare(most)) return;
        text += string(text.empty() ? "" : ",") + (below(20) ? "" : " ") + '"' + key + "\":" + (rare(most * 2) ? (below(2) ? "null" : "\"x\"") : value);
    }
    string done() const { return "{" + text + "}"; }
};
static string q(const string& v) { return '"' + v + '"'; }
static string list(int n, float size = 1, float move = 0) {
    string out;
    for (int i = 0; i < n; ++i) out += (i ? "," : "") + number(unit() * size + move);
    return "[" + out + "]";
}
static string join(const std::vector<string>& all) {
    string out;
    for (const auto& v : all) out += (out.empty() ? "" : ",") + v;
    return "[" + out + "]";
}

static int view(const string& bytes, int stride = 0, bool whole = false) {
    while (buffer.size() % 4) buffer += '\x55';
    const int before = std::exchange(often, whole ? 0 : often); // what is behind a short picture differs from run to run
    Fields v{"", 1500};
    v("buffer", rare(1500) ? "1" : "0");
    if (!buffer.empty() || below(2)) v("byteOffset", s(int64_t(buffer.size())));
    v("byteLength", s(int64_t(bytes.size()) - (rare(300) ? 1 : 0)));
    if (stride) v("byteStride", s(stride));
    often = before;
    buffer += bytes;
    views += (views.empty() ? "" : ",") + v.done();
    return viewCount++;
}

static void put(string& to, int kind, double v) {
    switch (kind) {
    case 5120: modeldigest::put(to, int8_t(v)); break;
    case 5121: modeldigest::put(to, uint8_t(v)); break;
    case 5122: modeldigest::put(to, int16_t(v)); break;
    case 5123: modeldigest::put(to, uint16_t(v)); break;
    case 5125: modeldigest::put(to, uint32_t(v)); break;
    default: modeldigest::put(to, float(v));
    }
}
static int size(int kind) { return kind < 5122 ? 1 : kind < 5124 ? 2 : 4; }

// `make` gives a number for a component type.
template <class F> static int accessor(const char* type, int count, int kind, bool parts, F make) {
    const string t = type;
    const int width = t == "SCALAR" ? 1 : t == "VEC2" ? 2 : t == "VEC3" ? 3 : t == "VEC4" ? 4 : t == "MAT3" ? 9 : 16;
    const int row = width * size(kind), stride = below(3) ? 0 : (row + 3) / 4 * 4 + 4 * below(3), front = below(3) ? 0 : 4 * below(3);
    Fields a{"", 1500};
    if (rare(20)) a("name", "\"n\"");
    if (below(25)) {
        string bytes(size_t(front), '\x33');
        for (int i = 0; i < count; ++i) {
            for (int c = 0; c < width; ++c) put(bytes, kind, make());
            if (stride && i + 1 < count) bytes.resize(bytes.size() + size_t(stride - row), '\x22');
        }
        a("bufferView", s(view(bytes, stride)));
        if (front || below(2)) a("byteOffset", s(front));
    }
    if (below(12) == 0 && count > 2) {
        const int some = 1 + below(2), index = below(2) ? 5123 : below(2) ? 5121 : 5125;
        string at, values;
        for (int i = 0; i < some; ++i) {
            put(at, index, rare(20) ? count : i + below(count - 1));
            for (int c = 0; c < width; ++c) put(values, kind, make());
        }
        Fields sparse, which, what;
        which("bufferView", s(view(at)));
        which("componentType", s(index));
        what("bufferView", s(view(values)));
        sparse("count", s(some + (rare(100) ? 9 : 0)));
        sparse("indices", which.done());
        sparse("values", what.done());
        a("sparse", sparse.done());
    }
    a("componentType", s(rare(1500) ? 5124 : kind));
    a("count", s(count + (rare(900) ? 1 : 0)));
    a("type", q(rare(1500) ? "VEC9" : type));
    if (parts || below(9) == 0) a("normalized", parts ? "true" : "false");
    accessors += (accessors.empty() ? "" : ",") + a.done();
    return accessorCount++;
}

static int floats(const char* type, int count, float size = 10) {
    return accessor(type, count, 5126, false, [&] { return double(unit() * size); });
}
static int packed(const char* type, int count) { // parts of 1 in small numbers, or numbers
    switch (below(6)) {
    case 0: return accessor(type, count, 5121, true, [] { return double(below(256)); });
    case 1: return accessor(type, count, 5123, true, [] { return double(below(65536)); });
    case 2: return accessor(type, count, 5120, true, [] { return double(below(256) - 128); });
    case 3: return accessor(type, count, 5122, below(2), [] { return double(below(65536) - 32768); });
    default: return floats(type, count, 1);
    }
}

static string text(const string& v) {
    string out;
    const char* letters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (size_t i = 0; i < v.size(); i += 3) {
        uint32_t w = 0;
        for (size_t k = 0; k < 3; ++k) w = w << 8 | (i + k < v.size() ? uint8_t(v[i + k]) : 0);
        for (size_t k = 0; k < 4; ++k) out += k <= std::min<size_t>(3, v.size() - i) ? letters[w >> (18 - 6 * k) & 63] : '=';
    }
    if (rare(20)) out.insert(out.size() / 2, "\\n ");
    return out;
}

static string normalPicture() { // 4 x 4, for MACRO
    string t(18, '\0');
    t[2] = 2; t[12] = 4; t[14] = 4; t[16] = 32; t[17] = 0x28;
    for (int i = 0; i < 16; ++i) t += string("\xfa", 1) + char(118 + below(20)) + char(118 + below(20)) + "\xff";
    return t;
}

static int textures = 0, mats = 0, nodes = 0, meshes = 0;
static string info(bool more = false) {
    Fields t, move, ext;
    t("index", s(rare(50) ? 9 : below(textures + 1) - (below(4) ? 0 : 1)));
    if (below(9) == 0) t("texCoord", s(below(2)));
    if (more) t("scale", number(unit() + 1));
    if (more) t("strength", number(unit() + 1));
    if (below(5) == 0) {
        move("offset", list(rare(20) ? 3 : 2));
        move("scale", list(2, 2));
        move("rotation", number(unit()));
        ext("KHR_texture_transform", move.done());
        t("extensions", ext.done());
    }
    return t.done();
}
static string number01() { return number((unit() + 1) / 2 * (rare(40) ? 3 : 1)); }

static string material() {
    Fields m, pbr, ext, extra;
    if (below(3)) m("name", q("M\\u00e9" + s(below(9))));
    if (below(2)) pbr("baseColorFactor", list(rare(20) ? 3 : 4));
    if (below(2)) pbr("baseColorTexture", info());
    if (below(2)) pbr("metallicFactor", number01());
    if (below(2)) pbr("roughnessFactor", number01());
    if (below(3) == 0) pbr("metallicRoughnessTexture", info());
    if (below(5)) m("pbrMetallicRoughness", pbr.done());
    if (below(3) == 0) m("normalTexture", below(2) ? "{\"index\":0}" : info(true));
    if (below(4) == 0) m("occlusionTexture", info(true));
    if (below(4) == 0) m("emissiveTexture", info());
    if (below(4) == 0) m("emissiveFactor", list(3));
    if (below(3) == 0) m("alphaMode", q(below(3) ? below(2) ? "MASK" : "BLEND" : "OPAQUE"));
    if (below(5) == 0) m("alphaCutoff", number01());
    if (below(5) == 0) m("doubleSided", below(2) ? "true" : "false");
    if (below(9) == 0) ext("KHR_materials_unlit", "{}");
    if (below(9) == 0) ext("KHR_materials_emissive_strength", "{\"emissiveStrength\":" + number(unit() * 9) + "}");
    if (below(6) == 0) ext("KHR_materials_diffuse_transmission", "{\"diffuseTransmissionFactor\":" + number01() + ",\"diffuseTransmissionColorFactor\":" + list(3) + (below(4) ? "}" : ",\"diffuseTransmissionTexture\":{}}"));
    if (below(6) == 0) ext("KHR_materials_volume", "{\"thicknessFactor\":" + number01() + ",\"attenuationDistance\":" + number01() + ",\"attenuationColor\":" + list(3, .5f, .5f) + ",\"thicknessTexture\":" + info() + "}");
    if (below(9) == 0) ext("KHR_materials_transmission", "{\"transmissionFactor\":" + number01() + "}");
    if (below(6) == 0) {
        Fields sg;
        if (below(2)) sg("diffuseFactor", list(4));
        if (below(2)) sg("diffuseTexture", info());
        if (below(2)) sg("glossinessFactor", number01());
        if (below(3) == 0) sg("specularGlossinessTexture", info());
        ext("KHR_materials_pbrSpecularGlossiness", sg.done());
    }
    const char* blends[] = {"opaque", "mask", "blend", "alpha", "additive", "additive-unweighted"};
    if (below(12) == 0) extra("aiverseBlend", q(rare(10) ? "x" : blends[below(6)]));
    if (below(12) == 0) extra("aiverseShadowDiffusion", number01());
    if (below(12) == 0) extra("aiverseThinTransmission", number01());
    if (below(12) == 0) extra("aiverseEye", string("{\"version\":1,\"optics\":[0.3,0.2,") + number01() + ",0.01]" + (below(2) ? ",\"ior\":1.4,\"tearFilm\":0.5}" : "}"));
    if (below(12) == 0) extra("aiverseSubsurface", below(2) ? q(below(2) ? "wax" : "stone") : "{\"mode\":\"wrap\",\"strength\":" + number01() + ",\"thicknessTexture\":" + info() + "}");
    if (below(9) == 0) extra("aiverseMacro", "{\"version\":1,\"mode\":\"" + string(below(3) ? "normal" : below(2) ? "granular" : "normalHeight") + "\",\"tileMetres\":[0.5,0.5]" + (below(2) ? "" : ",\"heightTexture\":{\"index\":0}") + (below(3) ? "}" : ",\"maxDetail\":2}"));
    if (below(6) == 0) extra("aiverseMacroParticleMix", "{\"version\":1,\"material\":" + s(below(mats + 1)) + ",\"seed\":" + s(int64_t(below(1 << 30)) * 4) + ",\"fraction\":" + number01() + (below(2) ? "}" : ",\"weightSource\":\"COLOR_0.a\",\"cellMetres\":0.002}"));
    if (!ext.text.empty()) m("extensions", ext.done());
    if (!extra.text.empty()) m("extras", extra.done());
    return m.done();
}

static string pictures() {
    const char* paths[] = {"a.png", "b%20c.png", "d/\\u00e9.tga", "none.png", "bad.png", "e%C3%A9.png"};
    std::vector<string> images, all;
    const int count = 1 + below(4);
    for (int i = 0; i < count; ++i) {
        Fields f;
        if (below(3) == 0) f("name", q("im" + s(below(3))));
        const string bytes = below(9) == 0 ? string("bad") : i == 0 ? normalPicture() : picture(char(i));
        if (i == 0 || below(2)) f("bufferView", s(view(bytes, 0, true)));
        else if (below(2)) f("uri", q("data:image/x;base64," + (rare(9) ? "*" : text(bytes))));
        else f("uri", q(paths[below(rare(1) ? 6 : 3)]));
        images.push_back(f.done());
    }
    textures = below(6);
    for (int i = 0; i < textures; ++i) {
        Fields f;
        if (below(3) == 0) f("name", q("t" + s(below(3))));
        if (!rare(30)) f("source", s(i == 0 ? 0 : below(count)));
        if (below(2)) f("sampler", s(below(rare(9) ? 4 : 2)));
        all.push_back(f.done());
    }
    return "\"images\":" + join(images) + ",\"textures\":" + join(all) + ",\"samplers\":[{\"magFilter\":9728,\"wrapS\":33071,\"wrapT\":33071},{\"magFilter\":9729,\"wrapS\":" + (below(2) ? "10497" : "33071") + "}]";
}

static std::vector<int> jointsOf; // of each skin
static string primitive(int bends, bool named, int joints) {
    Fields p, at, ext;
    const int count = 3 + below(20), mode = below(4) ? 4 : below(2) ? 5 : rare(9) ? below(4) : 6;
    if (!rare(200)) at("POSITION", s(below(5) ? floats("VEC3", count) : packed("VEC3", count)));
    if (below(3)) at("NORMAL", s(packed("VEC3", count - (rare(9) ? 1 : 0))));
    if (below(3)) at("TEXCOORD_0", s(packed("VEC2", count)));
    if (below(5) == 0) at("TEXCOORD_1", s(packed("VEC2", count)));
    if (below(5) == 0) at("TANGENT", s(packed("VEC4", count)));
    if (below(4) == 0) at("COLOR_0", s(packed(below(2) ? "VEC3" : "VEC4", count)));
    if (joints && below(9)) {
        const int most = std::min(joints, 255);
        at("JOINTS_0", s(accessor("VEC4", count - (rare(99) ? 1 : 0), below(2) ? 5121 : 5123, false, [&] { return double(below(most)); })));
        at("WEIGHTS_0", s(below(2) ? accessor("VEC4", count, 5121, true, [] { return double(below(3) ? below(256) : 0); })
                                   : accessor("VEC4", count, 5126, false, [] { return below(3) ? double(unit()) : 0.; })));
        if (below(9) == 0) at("JOINTS_1", "0");
    }
    p("attributes", at.done());
    if (below(3)) {
        const int corners = mode == 4 ? 3 * (1 + below(joints > 80 ? 60 : 8)) + (rare(9) ? 1 : 0) : 2 + below(9);
        p("indices", s(accessor("SCALAR", corners, below(2) ? 5123 : below(2) ? 5121 : 5125, false, [&] { return double(rare(3000) ? count : below(count)); })));
    }
    if (mode != 4 || below(4) == 0) p("mode", s(mode));
    if (below(5)) p("material", s(below(mats + (rare(9) ? 2 : 0))));
    if (bends) {
        std::vector<string> targets;
        for (int i = named && rare(60) ? 1 : 0; i < bends; ++i) {
            Fields t;
            if (below(9)) t("POSITION", s(floats("VEC3", count, 1)));
            if (below(2)) t("NORMAL", s(floats("VEC3", count, 1)));
            targets.push_back(t.done());
        }
        p("targets", join(targets));
    }
    if (below(5) == 0) ext("KHR_materials_variants", "{\"mappings\":[{\"material\":" + s(below(mats + 1)) + ",\"variants\":[" + s(below(3)) + "]},{\"material\":0,\"variants\":[" + s(below(3)) + ",1]}]}");
    if (rare(200)) ext("KHR_draco_mesh_compression", "{}");
    if (!ext.text.empty()) p("extensions", ext.done());
    return p.done();
}

static string gltf() {
    buffer.clear(); views.clear(); accessors.clear();
    viewCount = accessorCount = 0;
    Fields f;
    f("asset", below(20) ? "{\"version\":\"2.0\"}" : below(2) ? "{}" : rare(4) ? "{\"version\":\"1.0\"}" : "{\"version\":\"2.1\"}");
    if (below(6) == 0) f("extensionsUsed", "[\"KHR_materials_unlit\",\"KHR_materials_ior\",\"X_thing\"]");
    if (rare(60)) f("extensionsRequired", below(2) ? "[\"KHR_draco_mesh_compression\"]" : "[\"KHR_mesh_quantization\",\"X_thing\"]");
    f.text += (f.text.empty() ? "" : ",") + pictures();
    std::vector<string> all;
    mats = 1 + below(4);
    for (int i = 0; i < mats; ++i) all.push_back(material());
    f("materials", join(all));
    all.clear();
    const int skins = below(3), lights = below(3);
    nodes = below(6) == 0 && skins ? 100 : 2 + below(6);
    meshes = 1 + below(3);
    jointsOf.clear();
    for (int i = 0; i < skins; ++i) {
        const int joints = nodes == 100 ? 90 + below(10) : 1 + below(6);
        jointsOf.push_back(joints);
        Fields k;
        if (below(2)) k("name", q("S" + s(i)));
        std::vector<string> js;
        for (int j = 0; j < joints; ++j) js.push_back(s(rare(900) ? nodes : below(nodes)));
        k("joints", join(js));
        if (below(5)) k("inverseBindMatrices", s(floats("MAT4", joints)));
        all.push_back(k.done());
    }
    if (skins) f("skins", join(all));
    all.clear();
    std::vector<int> skinOf(size_t(meshes), -1);
    for (int i = 0; i < nodes; ++i) {
        Fields n;
        if (below(3)) n("name", q("N" + s(below(nodes))));
        if (below(5) == 0) n("matrix", below(3) ? list(16) : "[0,2,0,0,-2,0,0,0,0,0,2,0,1,2,3,1]");
        if (below(2)) n("translation", list(3, 9));
        if (below(2)) n("rotation", list(4));
        if (below(3) == 0) n("scale", list(3, 2));
        if (below(nodes == 100 ? 20 : 2)) {
            const int mesh = below(meshes);
            n("mesh", s(rare(60) ? meshes + 1 : mesh));
            if (skins && below(3)) {
                if (skinOf[size_t(mesh)] < 0) skinOf[size_t(mesh)] = below(skins);
                n("skin", s(rare(60) ? skins : skinOf[size_t(mesh)]));
            }
        }
        std::vector<string> kids;
        for (int k = below(3); k > 0 && i + 1 < nodes; --k) kids.push_back(s(rare(900) ? nodes : i + 1 + below(nodes - i - 1)));
        if (!kids.empty()) n("children", join(kids));
        if (below(9) == 0) n("weights", list(1 + below(3)));
        if (below(20) == 0) n("camera", "0");
        if (lights && below(5) == 0) n("extensions", "{\"KHR_lights_punctual\":{\"light\":" + s(rare(60) ? lights : below(lights)) + "}}");
        all.push_back(n.done());
    }
    f("nodes", join(all));
    all.clear();
    const bool simpler = meshes > 1 && below(3) == 0;
    const int bends = below(3) ? 0 : 1 + below(3);
    const bool named = bends && (simpler || below(2));
    for (int i = 0; i < meshes; ++i) {
        Fields m, extra;
        if (below(3)) m("name", q("G" + s(i)));
        std::vector<string> ps;
        const int skin = skinOf[simpler ? 0 : size_t(i)];
        for (int k = 1 + below(3); k > 0; --k) ps.push_back(primitive(bends, named, skin >= 0 ? jointsOf[size_t(skin)] : 0));
        m("primitives", join(ps));
        if (bends && below(2)) m("weights", list(bends));
        if (named) {
            std::vector<string> names;
            for (int k = 0; k < bends; ++k) names.push_back(q("b" + s(rare(60) ? 0 : (k + i) % bends)));
            extra("targetNames", join(names));
        }
        if (simpler && i == 0) {
            string levels;
            for (int k = 1; k < meshes; ++k) levels += (levels.empty() ? "" : ",") + ("{\"mesh\":" + s(rare(60) ? 0 : k) + ",\"maxPixels\":" + s(rare(60) ? 900 : 300 / k) + "}");
            extra(below(2) ? "aiverseLods" : "rtsLods", "[" + levels + "]");
        }
        if (!extra.text.empty()) m("extras", extra.done());
        all.push_back(m.done());
    }
    f("meshes", join(all));
    all.clear();
    for (int i = below(3); i > 0; --i) {
        Fields a;
        if (below(2)) a("name", q("A" + s(i)));
        std::vector<string> samplers, channels;
        for (int k = 1 + below(3); k > 0; --k) {
            const char* paths[] = {"translation", "rotation", "scale", "weights", "pointer"};
            const int keys = 1 + below(5), path = below(rare(9) ? 5 : 4), join = below(3), each = join == 2 ? 3 : 1;
            Fields sampler, channel, target;
            float t = 0;
            sampler("input", s(accessor("SCALAR", keys, 5126, false, [&] { return double(t += .25f); })));
            const int rows = keys * each * (path == 3 ? std::max(1, bends) : 1) - (rare(40) ? 1 : 0);
            sampler("output", s(packed(path == 1 ? "VEC4" : path == 3 ? "SCALAR" : "VEC3", std::max(1, rows))));
            if (join != 1 || below(2)) sampler("interpolation", q(join == 0 ? "STEP" : join == 1 ? "LINEAR" : "CUBICSPLINE"));
            target("node", s(below(nodes + (rare(9) ? 2 : 0))));
            target("path", q(paths[path]));
            channel("sampler", s(int64_t(samplers.size())));
            channel("target", target.done());
            samplers.push_back(sampler.done());
            channels.push_back(channel.done());
        }
        a("samplers", join(samplers));
        a("channels", join(channels));
        all.push_back(a.done());
    }
    f("animations", join(all));
    Fields ext;
    if (below(3) == 0) ext("KHR_materials_variants", "{\"variants\":[{\"name\":\"red\"},{},{\"name\":\"blue\"}]}");
    if (lights) {
        const char* kinds[] = {"point", "spot", "directional"};
        std::vector<string> ls;
        for (int i = 0; i < lights; ++i) {
            Fields l;
            if (below(2)) l("name", q("L"));
            l("type", q(rare(60) ? "area" : kinds[below(3)]));
            if (below(2)) l("color", list(3, .5f, .5f));
            if (below(2)) l("intensity", number(unit() * 9 + (rare(20) ? 0.f : 9.f)));
            if (below(3) == 0) l("range", number(unit() + (rare(20) ? 0.f : 1.5f)));
            if (below(2)) l("spot", "{\"innerConeAngle\":0.2,\"outerConeAngle\":" + number(unit() * .5f + .8f) + "}");
            ls.push_back(l.done());
        }
        ext("KHR_lights_punctual", "{\"lights\":" + join(ls) + "}");
    }
    if (!ext.text.empty()) f("extensions", ext.done());
    if (below(3)) {
        std::vector<string> roots;
        for (int i = 0; i < nodes; i += 1 + below(3)) roots.push_back(s(i));
        f("scenes", "[{\"nodes\":" + join(roots) + "},{\"nodes\":[0]}]");
        if (below(2)) f("scene", s(below(3)));
    }
    f("bufferViews", "[" + views + "]");
    f("accessors", "[" + accessors + "]");
    const bool glb = below(2);
    while (buffer.size() % 4) buffer += '\0';
    Fields b;
    b("byteLength", s(int64_t(buffer.size()) + (rare(300) ? 9 : 0)));
    if (!glb) b("uri", q(below(2) ? "data:application/octet-stream;base64," + text(buffer) : rare(60) ? "none.bin" : "x%20y.bin"));
    f("buffers", "[" + b.done() + "]");
    string json = f.done();
    if (!glb) return json;
    while (json.size() % 4) json += ' ';
    string head, body;
    modeldigest::put(body, uint32_t(json.size()));
    body += "JSON" + json;
    modeldigest::put(body, uint32_t(buffer.size()));
    body += string("BIN\0", 4) + buffer;
    head = "glTF";
    modeldigest::put(head, uint32_t(rare(200) ? 1 : 2));
    modeldigest::put(head, uint32_t(body.size() + 12));
    if (rare(100)) body.resize(size_t(below(int(body.size()))));
    return head + body;
}

int main() {
    Counts counts;
    for (int i = 0; i < 4000; ++i) {
        often = i % 5;
        const string file = gltf();
        load(loadGltf, below(4) ? "g/a.gltf" : "a.glb", file, beside, counts);
    }
    std::printf("model_gltf: %d read, %d refused, %08x %08x\n", counts.read, counts.refused, hash, loose);
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want = 0xd34acaecu;
#else
    const uint32_t want = 0xf5911118u;
#endif
    return hash == want ? 0 : 1;
}
