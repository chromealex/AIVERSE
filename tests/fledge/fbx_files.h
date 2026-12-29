// Random FBX files for tests: as text and binary, of version 7 with objects that have numbers, and of version 6 with names.
#pragma once
#include "model_digest.h"

namespace fbxfiles {
using namespace modeldigest;
using std::string;

inline int wrong = 0; // now and then something else than the right thing: one of wrong * n
inline bool rare(int n = 60) { return wrong > 0 && below(n * wrong) == 0; }
inline bool half() { return below(2) == 0; }
inline double real(double size = 1) { return double(below(2001) - 1000) / 1000 * size; }
inline int any(int from, int to) { return from + below(to - from + 1); }

struct Value {
    char type; // L D S, or a list: d f i l b
    int64_t whole = 0;
    double number = 0;
    string text{};
    std::vector<double> list{};
    bool packed = false;
};
inline Value L(int64_t v) { return {'L', v}; }
inline Value D(double v) { return {'D', 0, v}; }
inline Value S(string v) { return {'S', 0, 0, std::move(v)}; }
inline Value list(char type, std::vector<double> v) {
    Value out{type};
    out.list = std::move(v);
    out.packed = below(3) == 0;
    return out;
}

struct Element {
    string name;
    std::vector<Value> values{};
    std::vector<Element> kids{};
    bool block = false;
    Element& add(string n, std::vector<Value> v = {}) {
        block = true;
        return kids.emplace_back(Element{std::move(n), std::move(v)});
    }
    Element& open(string n, std::vector<Value> v = {}) {
        Element& e = add(std::move(n), std::move(v));
        e.block = true;
        return e;
    }
};

// As text

inline string shown(double v) {
    char text[40];
    std::snprintf(text, sizeof text, "%.15g", v);
    return text;
}
inline void write(string& out, const Element& e, int depth) {
    out += string(size_t(depth), '\t') + e.name + ": ";
    bool first = true;
    for (const Value& v : e.values) {
        if (!first) out += ", ";
        first = false;
        if (v.type == 'L') out += std::to_string(v.whole);
        else if (v.type == 'D') out += shown(v.number);
        else if (v.type == 'S') {
            // an object is written with the kind of it in front
            const size_t cut = v.text.find(string("\0\1", 2));
            out += "\"" + (cut == string::npos ? v.text : v.text.substr(cut + 2) + "::" + v.text.substr(0, cut)) + "\"";
        } else {
            out += "*" + std::to_string(v.list.size()) + " {\n\t a: ";
            for (size_t i = 0; i < v.list.size(); ++i) out += (i ? (i % 20 ? "," : ",\n") : "") + shown(v.list[i]);
            out += "\n}";
        }
    }
    if (e.block) {
        out += " {\n";
        for (const Element& k : e.kids) write(out, k, depth + 1);
        out += string(size_t(depth), '\t') + "}";
    }
    out += "\n";
}

// As bytes

inline string stored(const string& s) { // zlib without compression
    string out = "\x78\x01";
    size_t at = 0;
    do {
        const size_t n = std::min<size_t>(s.size() - at, 65535);
        put(out, uint8_t(at + n == s.size()));
        put(out, uint16_t(n));
        put(out, uint16_t(~n));
        out += s.substr(at, n);
        at += n;
    } while (at < s.size());
    uint32_t a = 1, b = 0;
    for (const char c : s) { a = (a + uint8_t(c)) % 65521; b = (b + a) % 65521; }
    putHighFirst(out, b << 16u | a);
    return out;
}
inline void write(string& out, const Value& v) {
    if (v.type == 'L') {
        const int64_t w = v.whole;
        if (w >= -30000 && w <= 30000 && w % 3 == 0) { out += 'Y'; put(out, int16_t(w)); }
        else if (w >= -2000000000 && w <= 2000000000 && w % 5) { out += 'I'; put(out, int32_t(w)); }
        else { out += 'L'; put(out, w); }
    } else if (v.type == 'D') {
        if (double(float(v.number)) == v.number) { out += 'F'; put(out, float(v.number)); }
        else { out += 'D'; put(out, v.number); }
    } else if (v.type == 'S') {
        out += 'S';
        put(out, uint32_t(v.text.size()));
        out += v.text;
    } else {
        string data;
        for (const double x : v.list) {
            if (v.type == 'd') put(data, x);
            else if (v.type == 'f') put(data, float(x));
            else if (v.type == 'i') put(data, int32_t(x));
            else if (v.type == 'l') put(data, int64_t(x));
            else put(data, uint8_t(x != 0));
        }
        if (v.packed) data = stored(data);
        out += v.type;
        put(out, uint32_t(v.list.size()));
        put(out, uint32_t(v.packed));
        put(out, uint32_t(data.size()));
        out += data;
    }
}
inline void write(string& out, const Element& e, bool wide) {
    const auto word = [&](string& to, uint64_t v) { if (wide) put(to, v); else put(to, uint32_t(v)); };
    string values;
    for (const Value& v : e.values) write(values, v);
    const size_t start = out.size(), head = (wide ? 24 : 12) + 1 + e.name.size();
    string begin;
    word(begin, 0);
    word(begin, e.values.size());
    word(begin, values.size());
    begin += char(e.name.size());
    out += begin + e.name + values;
    if (e.block) {
        for (const Element& k : e.kids) write(out, k, wide);
        out += string(wide ? 25 : 13, '\0');
    }
    (void)head;
    string end;
    word(end, out.size());
    out.replace(start, end.size(), end);
}
inline string file(const Element& root, int version, bool text) {
    string out;
    if (text) {
        out = "; FBX " + std::to_string(version / 1000) + "." + std::to_string(version / 100 % 10) + ".0 project file\n; ----\n\n";
        for (const Element& e : root.kids) write(out, e, 0);
        return out;
    }
    out = string("Kaydara FBX Binary  \0\x1a\0", 23);
    put(out, uint32_t(version));
    for (const Element& e : root.kids) write(out, e, version >= 7500);
    out += string(version >= 7500 ? 25 : 13, '\0') + string(160, '\0');
    return out;
}

// What objects have

inline string named(const string& name, const char* kind) { return name + string("\0\1", 2) + kind; }

struct Three { double x, y, z; };
struct Props {
    Element& to;
    bool old;
    void add(const string& name, const char* type, const char* about, std::vector<Value> v, const char* flags = "A") const {
        std::vector<Value> all{S(name), S(type)};
        if (!old) all.push_back(S(about));
        all.push_back(S(flags));
        for (Value& x : v) all.push_back(std::move(x));
        to.add(old ? "Property" : "P", std::move(all));
    }
    void number(const string& n, double v) const { add(n, half() ? "Number" : "double", "Number", {D(v)}); }
    void vector(const string& n, const Three& v) const { add(n, half() ? n.c_str() : "Vector3D", "Vector", {D(v.x), D(v.y), D(v.z)}); }
    void colour(const string& n) const {
        const double r = double(below(11)) / 10, g = double(below(11)) / 10, b = double(below(11)) / 10;
        add(n, "Color", "", {D(r), D(g), D(b)});
    }
    void whole(const string& n, int64_t v) const { add(n, half() ? "enum" : "int", "Integer", {L(v)}, ""); }
    void text(const string& n, const string& v) const { add(n, "KString", "", {S(v)}, ""); }
    void time(const string& n, int64_t v) const { add(n, "KTime", "Time", {L(v)}, ""); }
};
inline Props props(Element& e, bool old = false) { return {e.open(old ? "Properties60" : "Properties70"), old}; }

inline double angle() { return below(4) ? double(any(-18, 18)) * 10 : real(180); }
inline double size() { return below(3) ? 1.0 : below(8) ? double(any(1, 12)) / 4 : -1.0; }

inline void place(const Props& p, bool plain = false) {
    if (below(6)) p.vector("Lcl Translation", {real(9), real(9), real(9)});
    if (below(4)) p.vector("Lcl Rotation", {angle(), angle(), angle()});
    if (half()) { const double k = size(); p.vector("Lcl Scaling", {k, below(3) ? k : size(), below(3) ? k : size()}); }
    if (plain) return;
    if (below(4) == 0) p.vector("PreRotation", {angle(), 0, angle()});
    if (below(6) == 0) p.vector("PostRotation", {angle(), angle(), 0});
    if (below(5) == 0) p.vector("RotationPivot", {real(3), real(3), 0});
    if (below(7) == 0) p.vector("RotationOffset", {real(3), 0, real(3)});
    if (below(5) == 0) p.vector("ScalingPivot", {0, real(3), real(3)});
    if (below(7) == 0) p.vector("ScalingOffset", {real(3), 0, 1});
    if (below(4) == 0) p.whole("RotationOrder", below(7));
    if (below(3)) p.add("RotationActive", "bool", "", {L(below(8) != 0)}, "");
    if (below(9) == 0) p.add("RotationSpaceForLimitOnly", "bool", "", {L(below(2))}, "");
    if (below(3) == 0) p.whole("InheritType", below(3));
    if (below(6) == 0) p.vector("GeometricTranslation", {real(2), real(2), 0});
    if (below(8) == 0) p.vector("GeometricRotation", {angle(), angle(), 0});
    if (below(8) == 0) p.vector("GeometricScaling", {size(), size(), 2});
}

struct Shape { int points = 0, faces = 0, corners = 0; };

inline const char* mapping(int k) {
    static const char* const names[] = {"ByPolygonVertex", "ByVertice", "ByPolygon", "AllSame", "ByVertex", "ByEdge", "Strange"};
    return names[k];
}
// One layer with `wide` numbers for each item; now and then with places of the items.
inline void layer(Element& mesh, const Shape& m, const char* type, const char* data, const char* places, int index, int wide, bool unit_only) {
    const int way = below(3) ? 0 : rare(4) ? below(7) : below(4);
    const int need = way == 0 ? m.corners : way == 1 || way == 4 ? m.points : way == 2 ? m.faces : 1;
    const bool shared = below(2);
    int items = shared ? any(1, 9) : need;
    if (rare()) items = any(0, 5);
    std::vector<double> v;
    for (int i = 0; i < items * wide; ++i) v.push_back(unit_only ? double(below(9)) / 8 : below(6) ? double(any(-4, 4)) / 2 : real());
    if (rare()) v.push_back(1);
    Element& e = mesh.open(type, {L(index)});
    e.add("Version", {L(101)});
    e.add("Name", {S("set" + std::to_string(index))});
    e.add("MappingInformationType", {S(mapping(way))});
    e.add("ReferenceInformationType", {S(shared ? below(5) ? "IndexToDirect" : "Index" : "Direct")});
    e.add(data, {list('d', v)});
    if (!shared) return;
    std::vector<double> at;
    for (int i = 0; i < need; ++i) at.push_back(rare(200) ? any(-2, 20) : below(std::max(items, 1)));
    if (rare()) at.resize(at.size() / 2);
    if (!rare()) e.add(places, {list('i', at)});
}
inline Shape form(Element& e) {
    Shape m;
    m.points = any(3, 14);
    std::vector<double> points, corners, edges;
    // points on a bent sheet, so that polygons are nearly flat
    for (int i = 0; i < m.points; ++i) {
        const double x = double(any(-9, 9)), y = double(any(-9, 9));
        points.push_back(x / 2);
        points.push_back(y / 2 + real(0.1));
        points.push_back(below(3) ? (x + y) / 8 : real(2));
    }
    m.faces = any(1, 9);
    for (int f = 0; f < m.faces; ++f) {
        const int n = below(5) ? any(3, 4) : any(1, 8);
        for (int i = 0; i < n; ++i) {
            const int p = rare(300) ? 30 : (below(3) ? f + i : below(m.points)) % m.points;
            corners.push_back(i + 1 < n ? p : -1 - p);
            if (below(3) == 0) edges.push_back(m.corners + i);
        }
        m.corners += n;
    }
    if (rare()) points.push_back(0);
    if (rare()) corners.back() = 0;
    e.add("Vertices", {list('d', points)});
    e.add("PolygonVertexIndex", {list('i', corners)});
    if (half()) e.add("Edges", {list('i', edges)});
    if (half()) {
        Element& s = e.open("LayerElementSmoothing", {L(0)});
        const bool faces = half();
        s.add("MappingInformationType", {S(faces ? "ByPolygon" : "ByEdge")});
        s.add("ReferenceInformationType", {S("Direct")});
        std::vector<double> soft;
        for (size_t i = 0; i < (faces ? size_t(m.faces) : edges.size()); ++i) soft.push_back(below(2));
        s.add("Smoothing", {list('i', soft)});
    }
    if (below(3)) layer(e, m, "LayerElementNormal", "Normals", "NormalsIndex", 0, 3, false);
    const int sets = below(4);
    const bool tangents = half();
    for (int i = 0; i < sets; ++i) layer(e, m, "LayerElementUV", "UV", "UVIndex", i, 2, false);
    if (tangents) {
        layer(e, m, "LayerElementTangent", "Tangents", "TangentsIndex", 0, 3, false);
        if (below(5)) layer(e, m, "LayerElementBinormal", "Binormals", "BinormalsIndex", 0, 3, false);
    }
    const int colours = below(3);
    for (int i = 0; i < colours; ++i) layer(e, m, "LayerElementColor", "Colors", "ColorIndex", i, 4, true);
    if (below(4)) {
        Element& s = e.open("LayerElementMaterial", {L(0)});
        const bool same = below(3) == 0;
        s.add("MappingInformationType", {S(same ? "AllSame" : "ByPolygon")});
        s.add("ReferenceInformationType", {S("IndexToDirect")});
        std::vector<double> which;
        for (int i = 0; i < (same ? 1 : m.faces); ++i) which.push_back(rare() ? any(-1, 9) : below(3));
        s.add("Materials", {list('i', which)});
    }
    if (sets && below(3)) {
        for (int i = 0; i < sets; ++i) {
            Element& l = e.open("Layer", {L(i)});
            const char* const types[] = {"LayerElementNormal", "LayerElementMaterial", "LayerElementUV", "LayerElementTangent", "LayerElementBinormal"};
            for (int k = i ? 2 : 0; k < 5; ++k) {
                Element& x = l.open("LayerElement");
                x.add("Type", {S(types[k])});
                x.add("TypedIndex", {L(k == 2 ? i : 0)});
            }
        }
    }
    return m;
}

constexpr int64_t kSecond = 46186158000;

struct Curve { std::vector<double> times, values, flags, more, uses; };
inline Curve curve(double size) {
    Curve c;
    const int n = below(12) ? any(1, 7) : 0;
    int64_t t = int64_t(any(-1, 5)) * kSecond / 10;
    for (int i = 0; i < n; ++i) {
        c.times.push_back(double(t));
        c.values.push_back(i && below(4) == 0 ? c.values.back() : below(3) ? double(any(-4, 4)) / 4 * size : real(size));
        if (below(4) || i == 0) {
            static const int ways[] = {0x2, 0x102, 0x4, 0x8, 0x108, 0x408, 0x208, 0x1008, 0x2108, 0x4108, 0x1000408, 0x3000408, 0x5108, 0x808};
            c.flags.push_back(ways[below(14)]);
            const float a = float(real(3)), b = float(real(3));
            const auto bits = [](float v) { int32_t o; std::memcpy(&o, &v, 4); return double(o); };
            c.more.push_back(bits(a));
            c.more.push_back(bits(b));
            const int right = any(500, 9000), left = any(500, 9000);
            c.more.push_back(double(right | left << 16));
            c.more.push_back(0);
            c.uses.push_back(1);
        } else c.uses.back() += 1;
        t += int64_t(any(1, 30)) * kSecond / (below(3) ? 30 : 7);
    }
    return c;
}

struct Object { int64_t id; string kind; string name; };

// Version 7: objects with numbers and links between them.
struct Maker {
    Element root{};
    std::vector<std::array<Value, 5>> links{};
    std::vector<Object> all{};
    int64_t next_id = 1000;
    int64_t id(const string& kind, const string& name) {
        all.push_back({next_id, kind, name});
        return next_id++ * (rare(400) ? 0 : 1);
    }
    std::vector<int64_t> of(const string& kind) const {
        std::vector<int64_t> out;
        for (const Object& o : all) if (o.kind == kind) out.push_back(o.id);
        return out;
    }
    int64_t some(const string& kind) {
        const auto ids = of(kind);
        return ids.empty() || rare(200) ? all.empty() ? 0 : all[size_t(below(int(all.size())))].id : ids[size_t(below(int(ids.size())))];
    }
    void link(int64_t from, int64_t to, const string& prop = "", const string& from_prop = "") {
        const char* const way = !prop.empty() ? from_prop.empty() ? "OP" : "PP" : from_prop.empty() ? "OO" : "PO";
        links.push_back({S(way), L(from), L(to), S(from_prop), S(prop)});
    }
    string label(const char* name) { return rare(40) ? "" : below(9) ? name + std::to_string(below(60)) : name; }

    void settings() {
        Element& h = root.open("FBXHeaderExtension");
        h.add("FBXHeaderVersion", {L(1003)});
        h.add("Creator", {S(below(5) ? "FBX SDK/FBX Plugins version 2018.1" : "Blender (stable FBX IO) - 2.80")});
        if (below(3)) {
            Element& i = h.open("SceneInfo", {S(named("GlobalInfo", "SceneInfo")), S("UserData")});
            const Props p = props(i);
            p.text("DocumentUrl", below(3) ? "C:\\work\\scenes\\a.fbx" : "/work/a.fbx");
        }
        Element& g = root.open("GlobalSettings");
        g.add("Version", {L(1000)});
        const Props p = props(g);
        static const int axes[][6] = {{1, 1, 2, 1, 0, 1}, {2, 1, 1, -1, 0, 1}, {1, 1, 2, -1, 0, 1}, {0, 1, 1, 1, 2, 1}, {1, -1, 0, 1, 2, 1}, {1, 1, 1, 1, 0, 1}};
        const int* const a = axes[below(3) ? below(2) : below(6)];
        p.whole("UpAxis", a[0]);
        p.whole("UpAxisSign", a[1]);
        p.whole("FrontAxis", a[2]);
        p.whole("FrontAxisSign", a[3]);
        p.whole("CoordAxis", a[4]);
        p.whole("CoordAxisSign", a[5]);
        static const double units[] = {1, 100, 2.54, 0.1, 30.48, 1};
        if (below(6)) p.number("UnitScaleFactor", units[below(6)]);
        if (below(3)) p.whole("TimeMode", below(20));
        if (half()) p.number("CustomFrameRate", 17);
        Element& d = root.open("Definitions");
        d.add("Version", {L(100)});
        const auto base = [&](const char* type, const char* about, auto fill) {
            Element& t = d.open("ObjectType", {S(type)});
            t.add("Count", {L(3)});
            Element& k = t.open("PropertyTemplate", {S(about)});
            fill(props(k));
        };
        if (half()) base("Model", "FbxNode", [](const Props& q) { q.vector("Lcl Scaling", {1, 1, 1}); q.whole("InheritType", below(3) ? 1 : 0); q.whole("RotationOrder", 0); q.add("RotationActive", "bool", "", {L(0)}, ""); });
        if (half()) base("Material", "FbxSurfacePhong", [](const Props& q) { q.colour("DiffuseColor"); q.number("DiffuseFactor", 1); q.number("ShininessExponent", 20); q.number("TransparencyFactor", below(3) ? 0 : 0.5); });
        if (half()) base("Texture", "FbxFileTexture", [](const Props& q) { q.whole("WrapModeU", below(2)); q.vector("Scaling", {1, 1, 1}); });
        if (half()) base("AnimationLayer", "FbxAnimLayer", [](const Props& q) { q.number("Weight", 100); q.whole("BlendMode", 0); });
    }

    void models(Element& o) {
        const int n = any(1, 9);
        static const char* const kinds[] = {"Null", "LimbNode", "Mesh", "Light", "Camera", "Root"};
        for (int i = 0; i < n; ++i) {
            const char* const kind = kinds[below(3) ? below(3) : below(6)];
            const string name = label("node");
            const int64_t me = id("Model", name);
            Element& e = o.open("Model", {L(me), S(named(name, "Model")), S(kind)});
            e.add("Version", {L(232)});
            const Props p = props(e);
            place(p);
            if (rare()) link(me, some("Model"));
            else link(me, i && below(4) ? all[size_t(below(i))].id : 0);
            if (kind == kinds[3] || kind == kinds[4] || below(4) == 0) {
                const int64_t part = id("NodeAttribute", "");
                Element& a = o.open("NodeAttribute", {L(part), S(named("", "NodeAttribute")), S(kind)});
                a.add("TypeFlags", {S(kind)});
                link(part, me);
            }
        }
    }

    void shapes(Element& o, int64_t mesh, const Shape& m) {
        const int64_t d = id("Morph", "");
        o.open("Deformer", {L(d), S(named("morph", "Deformer")), S("BlendShape")}).add("Version", {L(100)});
        link(d, mesh);
        if (rare()) link(d, some("Model"));
        for (int i = any(0, 4); i > 0; --i) {
            const string name = rare(20) ? "same" : "bend" + std::to_string(i);
            const int64_t c = id("Channel", name);
            Element& e = o.open("Deformer", {L(c), S(named(name, "SubDeformer")), S("BlendShapeChannel")});
            const double weight = below(3) ? double(below(11)) * 10 : real(130);
            if (half()) props(e).number("DeformPercent", weight);
            e.add("DeformPercent", {D(weight)});
            const int keys = below(3) ? 1 : any(1, 3);
            std::vector<double> full;
            for (int k = 0; k < keys; ++k) full.push_back(double(k + 1) * 100 / keys);
            if (rare(20)) full.back() = 0;
            if (below(5)) e.add("FullWeights", {list('d', full)});
            link(c, d);
            for (int k = 0; k < keys; ++k) {
                const string label = "shape" + std::to_string(i * 4 + (rare(20) ? 0 : k));
                const int64_t s = id("Shape", label);
                Element& g = o.open("Geometry", {L(s), S(named(rare() ? "" : label, "Geometry")), S("Shape")});
                std::vector<double> at, moved, turned;
                for (int p = 0; p < m.points + (rare() ? 3 : 0); ++p) if (half()) at.push_back(p);
                if (rare(8) && at.size() > 1) std::swap(at.front(), at.back());
                for (size_t p = 0; p < at.size() * 3; ++p) { moved.push_back(real(2)); turned.push_back(real(1)); }
                g.add("Indexes", {list('i', at)});
                g.add("Vertices", {list('d', moved)});
                if (half()) g.add("Normals", {list('d', turned)});
                link(s, c);
            }
        }
    }

    static std::vector<double> matrix() {
        const double a = real(3), s = std::floor(a * 4) / 4;
        return {1, s, 0, 0, -s, 1, 0, 0, 0, 0.25, 1, 0, real(5), real(5), real(5), 1};
    }
    void skin(Element& o, int64_t mesh, const Shape& m) {
        const int64_t d = id("Skin", "");
        const string name = label("skin");
        Element& e = o.open("Deformer", {L(d), S(named(name, "Deformer")), S("Skin")});
        e.add("Link_DeformAcuracy", {D(50)});
        if (below(3) == 0) e.add("SkinningType", {S(half() ? "DualQuaternion" : "Linear")});
        link(d, rare(20) ? some("Model") : mesh);
        const int bones = below(8) ? any(1, 6) : 100;
        for (int i = 0; i < bones; ++i) {
            const int64_t c = id("Cluster", "");
            Element& k = o.open("Deformer", {L(c), S(named("", "SubDeformer")), S("Cluster")});
            std::vector<double> at, weights;
            for (int p = 0; p < m.points; ++p) {
                if (below(bones > 9 ? 12 : 2)) continue;
                at.push_back(rare(300) ? 99 : p);
                weights.push_back(below(5) ? double(below(11)) / 10 : real());
            }
            if (below(9)) {
                k.add("Indexes", {list('i', at)});
                k.add("Weights", {list('d', weights)});
            }
            if (below(5)) {
                k.add("Transform", {list('d', matrix())});
                k.add("TransformLink", {list('d', matrix())});
            }
            link(c, d);
            if (!rare(20)) link(some("Model"), c);
        }
    }

    void meshes(Element& o) {
        for (int i = any(1, 3); i > 0; --i) {
            const string name = half() ? label("mesh") : "";
            const int64_t me = id("Geometry", name);
            Element e{"Geometry", {L(me), S(named(name, "Geometry")), S("Mesh")}};
            const Shape m = form(e);
            o.block = true;
            o.kids.push_back(std::move(e));
            for (int k = below(5) ? 1 : below(4); k > 0; --k) link(me, some("Model"));
            if (below(3) == 0) shapes(o, me, m);
            if (below(3) == 0) skin(o, me, m);
            if (below(12) == 0) skin(o, me, m);
        }
        if (below(3) == 0) {
            const int64_t pose = id("Pose", "");
            Element& e = o.open("Pose", {L(pose), S(named("", "Pose")), S(below(5) ? "BindPose" : "RestPose")});
            for (int i = any(1, 4); i > 0; --i) {
                Element& k = e.open("PoseNode");
                k.add("Node", {L(some("Model"))});
                k.add("Matrix", {list('d', matrix())});
            }
        }
    }

    static string path() {
        static const char* const names[] = {"a.png", "C:\\work\\tex\\b.png", "..\\tex\\c.png", "/work/tex/d.png", "none.png", "bad.png", "e/f.tga", "", "\\\\host\\g.png"};
        return names[below(9)];
    }
    void pictures(Element& o) {
        for (int i = below(3); i > 0; --i) {
            const int64_t v = id("Video", "");
            Element& e = o.open("Video", {L(v), S(named(label("video"), "Video")), S("Clip")});
            e.add("Type", {S("Clip")});
            e.add("FileName", {S(half() ? "a.png" : path())});
            if (below(3)) e.add("Content", {S(rare(9) ? "x" : below(5) ? "PNG!" : "UE5HIQ==")});
        }
        for (int i = below(6); i > 0; --i) {
            const int64_t t = id("Texture", "");
            const bool layers = below(6) == 0;
            Element& e = o.open(layers ? "LayeredTexture" : "Texture", {L(t), S(named(label("tex"), layers ? "LayeredTexture" : "Texture")), S("")});
            if (!layers && below(9)) {
                const string to = path();
                e.add(half() ? "FileName" : "Filename", {S(to)});
                if (below(3)) e.add("RelativeFilename", {S(path())});
            }
            const Props p = props(e);
            if (below(4) == 0) { p.whole("WrapModeU", below(3)); p.whole("WrapModeV", below(2)); }
            if (below(4) == 0) p.vector("Scaling", {size(), 2, 1});
            if (below(4) == 0) p.vector("Translation", {real(), real(), 0});
            if (below(8) == 0) p.vector("Rotation", {0, 0, angle()});
            if (below(9) == 0) p.vector("TextureRotationPivot", {0.5, 0.5, 0});
            if (below(9) == 0) p.vector("TextureScalingPivot", {0.5, 0, 0});
            if (below(12) == 0) p.add("UVSwap", "bool", "", {L(1)}, "");
            if (below(5) == 0) program(p);
            if (half()) link(some("Video"), t);
        }
        for (const int64_t t : of("Texture")) if (below(4) == 0) { const char* const to = below(3) ? "" : "3dsMax|params|sourceMap"; link(some("Texture"), t, to); }
    }
    static void program(const Props& p) {
        const int k = below(4);
        p.text("3dsMax|MaxTexture", k == 0 ? "MULTIOUTPUT_TO_OSLMap" : "OSLMap");
        if (half()) p.text("3dsMax|params|OSLShaderName", k == 1 ? "OSLBitmap2" : k == 2 ? "UberBitmap" : "Other");
        if (half()) p.add("3dsMax|parameters", "Compound", "", {}, "");
        if (half()) p.add("3dsMax|params|Other Parameters/Connections", "Compound", "", {}, "");
        const string at = half() ? "3dsMax|parameters|" : "3dsMax|params|Other Parameters/Connections|";
        p.text(at + "Filename", path());
        if (half()) p.whole(at + "outputChannelIndex", below(2));
        p.number(at + "sourceMap", 1);
        if (half()) p.number(at + "sourceMap_map", 1);
        if (half()) p.number(at + "sourceMap.connected", 1);
    }

    std::vector<string> material(const Props& p) {
        std::vector<string> maps;
        const auto one = [&](const string& name, int type) {
            if (below(3) == 0) return;
            maps.push_back(name);
            if (type == 0) p.colour(name);
            else if (type == 1) p.number(name, double(below(15)) / 10);
            else if (type == 2) p.whole(name, below(2));
            else p.add(name, "Reference", "", {}, "");
        };
        const auto many = [&](const string& before, std::initializer_list<const char*> names, const char* after) {
            for (const char* n : names) {
                const string s = n;
                one(before + s, s.find("olor") != string::npos && below(9) ? 0 : rare(20) ? 3 : 1);
                maps.push_back(before + s + after);
            }
        };
        const auto classes = [&](int64_t a, int64_t b) {
            p.whole("3dsMax|ClassIDa", int32_t(uint32_t(a)));
            p.whole("3dsMax|ClassIDb", int32_t(uint32_t(b)));
        };
        switch (below(3) ? 0 : any(1, 6)) {
        case 1: classes(0x3d6b1cec, 0xdeadc001); many("3dsMax|Parameters|", {"base_weight", "base_color", "roughness", "metalness", "emission", "emit_color", "cutout", "bump", "roughness_inv"}, "_map"); break;
        case 2: classes(0xf1551e33, 0x37fb1337); many("3dsMax|Parameters|", {"base_weight", "base_color", "specular_roughness", "base_metalness", "emission_weight", "emission_luminance", "emission_color", "geometry_opacity", "bump_map_amt"}, "_map"); break;
        case 3: classes(0x38420192, 0x45fe4e1b); many("3dsMax|", {"main|baseColor", "main|roughness", "main|metalness", "main|normal", "main|ambientOcclusion", "main|emissionColor", "main|Alpha"}, "Map"); one("3dsMax|main|DoubleSided", 2); one("3dsMax|extension|unlit", 2); break;
        case 4: classes(0xd00f1e00, 0xbe77e500); many("3dsMax|main|", {"base_color", "roughness", "metalness", "ao", "norm", "emit_color", "opacity"}, "_map"); one("3dsMax|main|useGlossiness", 2); break;
        case 5: classes(0xd00f1e00, 0x01dbad33); many("3dsMax|main|", {"baseColor", "glossiness", "ao", "norm", "emit_color", "opacity"}, "_map"); one("3dsMax|main|useGlossiness", 2); break;
        case 6: many("", {"base", "base_color", "baseColor", "specular_roughness", "specularRoughness", "metalness", "emission", "emission_color", "emissionColor", "opacity", "color", "roughness", "metallic", "emissive", "ao"}, ""); break;
        default:
            for (const char* n : {"Diffuse", "DiffuseColor", "EmissiveColor", "TransparentColor"}) one(n, 0);
            for (const char* n : {"DiffuseFactor", "EmissiveFactor", "TransparencyFactor", "Shininess", "ShininessExponent"}) one(n, 1);
            maps.push_back("NormalMap");
        }
        return maps;
    }
    void materials(Element& o) {
        for (int i = below(5); i > 0; --i) {
            const string name = label("mat");
            const int64_t me = id("Material", name);
            Element& e = o.open("Material", {L(me), S(named(name, "Material")), S("")});
            static const char* const ways[] = {"phong", "Lambert", "unknown", "lambert"};
            e.add("ShadingModel", {S(ways[below(4)])});
            const auto maps = material(props(e));
            for (int k = below(4); k > 0; --k) if (!maps.empty() && !of("Texture").empty()) { const string to = maps[size_t(below(int(maps.size())))]; link(some("Texture"), me, to); }
            for (int k = any(1, 2); k > 0; --k) link(me, below(12) ? some("Model") : some("Geometry"));
            if (below(4) == 0) shader(o, me, maps);
        }
    }
    void shader(Element& o, int64_t material, const std::vector<string>& maps) {
        const int64_t s = id("Implementation", "");
        static const char* const apis[] = {"ARNOLD_SHADER_ID", "OSL", "SFX_PBS_SHADER", "GLSL"};
        Element& e = o.open("Implementation", {L(s), S(named("impl", "Implementation")), S("")});
        props(e).text("RenderAPI", apis[below(4)]);
        link(material, s);
        const int64_t b = id("BindingTable", "");
        Element& t = o.open("BindingTable", {L(b), S(named("table", "BindingTable")), S("")});
        static const char* const names[] = {"base_color", "baseColor", "specularRoughness", "metalness", "emission", "opacity", "color", "normalCamera"};
        for (int k = below(6); k > 0; --k) {
            const string of = maps.empty() ? "x" : maps[size_t(below(int(maps.size())))];
            const string to = names[below(8)];
            if (half()) t.add("Entry", {S(of), S("FbxPropertyEntry"), S(to), S("FbxSemanticEntry")});
            else t.add("Entry", {S(to), S("FbxSemanticEntry"), S(of), S("FbxPropertyEntry")});
        }
        link(b, s);
    }

    void movement(Element& o, int64_t of, const string& prop, int64_t layer, double scale) {
        const int64_t v = id("AnimationCurveNode", "");
        Element& e = o.open("AnimationCurveNode", {L(v), S(named("T", "AnimCurveNode")), S("")});
        const Props p = props(e);
        const bool single = prop == "DeformPercent" || prop == "Weight" || prop == "RotationOrder";
        if (single) p.number("d|" + prop, real(scale));
        else for (const char* axis : {"d|X", "d|Y", "d|Z"}) if (below(5)) p.number(axis, prop == "Lcl Scaling" ? size() : real(scale));
        link(v, layer);
        link(v, of, prop);
        for (const char* axis : {"d|X", "d|Y", "d|Z"}) {
            if (below(4) == 0) continue;
            const Curve c = curve(scale);
            const int64_t k = id("AnimationCurve", "");
            Element& q = o.open("AnimationCurve", {L(k), S(named("", "AnimCurve")), S("")});
            q.add("Default", {D(0)});
            q.add("KeyVer", {L(4009)});
            q.add("KeyTime", {list('l', c.times)});
            q.add("KeyValueFloat", {list('f', c.values)});
            q.add("KeyAttrFlags", {list('i', c.flags)});
            q.add("KeyAttrDataFloat", {list('f', [&] {
                std::vector<double> f;
                for (const double b : c.more) { const auto w = int32_t(b); float x; std::memcpy(&x, &w, 4); f.push_back(x == x ? double(x) : 0); }
                return f;
            }())});
            q.add("KeyAttrRefCount", {list('i', c.uses)});
            for (const char* side : {"Pre-Extrapolation", "Post-Extrapolation"}) {
                if (below(5)) continue;
                static const char* const kinds[] = {"C", "R", "M", "A", "K"};
                Element& x = q.open(side);
                x.add("Type", {S(kinds[below(5)])});
                x.add("Repetition", {L(any(-1, 3))});
            }
            link(k, v, single ? "d|" + prop : axis);
            if (single) break;
        }
    }
    void movements(Element& o) {
        for (int s = below(3); s > 0; --s) {
            const int64_t stack = id("AnimationStack", "");
            const string name = label("take");
            Element& e = o.open("AnimationStack", {L(stack), S(named(name, "AnimStack")), S("")});
            const Props p = props(e);
            const int64_t begin = int64_t(any(-1, 3)) * kSecond / 5, end = begin + int64_t(any(0, 9)) * kSecond / 4;
            const char* const kind = below(4) ? "Local" : "Reference";
            p.time(string(kind) + "Start", begin);
            if (!rare(20)) p.time(string(kind) + "Stop", end);
            for (int l = below(3) ? 1 : any(1, 3); l > 0; --l) {
                const int64_t layer = id("AnimationLayer", "");
                Element& f = o.open("AnimationLayer", {L(layer), S(named("layer", "AnimLayer")), S("")});
                const Props q = props(f);
                if (half()) q.number("Weight", double(below(12)) * 10);
                if (half()) q.whole("BlendMode", below(4));
                if (below(3) == 0) q.whole("RotationAccumulationMode", below(2));
                if (below(3) == 0) q.whole("ScaleAccumulationMode", below(2));
                link(layer, stack);
                if (below(6) == 0) movement(o, layer, "Weight", layer, 100);
                for (int k = below(5); k > 0; --k) {
                    const int64_t node = some("Model");
                    static const char* const names[] = {"Lcl Translation", "Lcl Rotation", "Lcl Scaling", "PreRotation", "RotationPivot", "RotationOrder", "Visibility", "ScalingPivot"};
                    const int w = below(4) ? below(3) : below(8);
                    movement(o, node, names[w], layer, w == 1 || w == 3 ? 180 : w == 5 ? 6 : 3);
                }
                if (!of("Channel").empty()) for (int k = below(3); k > 0; --k) movement(o, some("Channel"), "DeformPercent", layer, 120);
            }
        }
        if (below(12) == 0 && of("Model").size() > 1) {
            const int64_t a = some("Model"), b = some("Model");
            link(a, b, "Lcl Rotation", "Lcl Rotation");
            if (half()) link(b, some("Model"), "Lcl Rotation", "Lcl Rotation");
        }
    }

    string make(int version, bool text) {
        settings();
        Element o{"Objects"};
        o.block = true;
        models(o);
        meshes(o);
        pictures(o);
        materials(o);
        movements(o);
        root.kids.push_back(std::move(o));
        Element& c = root.open("Connections");
        if (rare(4)) for (size_t i = links.size(); i > 1; --i) std::swap(links[i - 1], links[size_t(below(int(i)))]);
        for (const auto& l : links) {
            std::vector<Value> v{l[0], l[1]};
            if (!l[3].text.empty()) v.push_back(l[3]);
            v.push_back(l[2]);
            if (!l[4].text.empty()) v.push_back(l[4]);
            c.add("C", std::move(v));
        }
        return file(root, version, text);
    }
};

inline string modern() {
    const bool text = below(2) == 0;
    static const int versions[] = {7100, 7300, 7400, 7500, 7700};
    return Maker{}.make(versions[below(text ? 4 : 5)], text);
}
} // namespace fbxfiles
