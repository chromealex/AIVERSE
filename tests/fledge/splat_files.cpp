// Readers of scans made of soft points (engine/fledge/splat_*.fdg): random files of all kinds, with and without faults, and one number for all that
// comes out of them. The number was recorded with the C++ that was there before.
#include "by_order.h"
#include "engine/data/Json.h"
#include "engine/fledge/Zstd.h"
#include "engine/render/splat/SplatAspl.h"
#include "engine/render/splat/SplatConvert.h"
#include "model_digest.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>

using namespace nemi::render::splat;
using modeldigest::add;
using modeldigest::below;
using modeldigest::hash;
using modeldigest::loose;
using modeldigest::put;
using modeldigest::putHighFirst;
using modeldigest::state;
using modeldigest::unit;

static int refused = 0, points = 0;

static std::span<const uint8_t> bytes(const std::string& s) { return {reinterpret_cast<const uint8_t*>(s.data()), s.size()}; }

static void addAll(const std::vector<float>& list, uint32_t& to) {
    for (const float v : list) add(v, to);
}

static void addCloud(const SplatCloud& c) {
    add(int64_t(c.count));
    add(int64_t(c.shDegree));
    add(int64_t(c.antialiased));
    for (const auto* list : {&c.position, &c.scale, &c.rotation, &c.opacity, &c.shDc, &c.shRest}) addAll(*list, loose);
}

static void addChunks(const std::vector<SplatChunk>& chunks) {
    for (const SplatChunk& c : chunks) {
        for (const float v : {c.centre[0], c.centre[1], c.centre[2], c.radius}) add(v, loose);
        add(int64_t(c.first));
        add(int64_t(c.count));
    }
}

static void addResult(const SplatImportResult& r) {
    add(int64_t(r.ok));
    add(int64_t(r.format));
    if (!r.ok) {
        ++refused;
        add(int64_t(r.error.empty()));
        return;
    }
    points += int(r.cloud.count);
    for (const int64_t v : {int64_t(r.sourceFrame), int64_t(r.declaredCount), int64_t(r.dropped), int64_t(r.sourceShDegree)}) add(v);
    for (const auto& w : r.warnings) add(w);
    addCloud(r.cloud);
    addChunks(r.chunks);
}

static bool faults = true;

static float number() {
    if (!faults) return unit() * 4 + 4.01f;
    switch (below(60)) {
    case 0: return 0;
    case 1: return std::nanf("");
    case 2: return INFINITY;
    case 3: return -1000;
    case 4: return unit() * 1e6f;
    default: return unit() * 4;
    }
}

struct Column { std::string name, type; int kind; };

static std::string ply(int count) {
    static const char* types[][2] = {{"char", "int8"}, {"uchar", "uint8"}, {"short", "int16"}, {"ushort", "uint16"}, {"int", "int32"}, {"uint", "uint32"}, {"float", "float32"}, {"double", "float64"}};
    std::vector<Column> columns;
    const bool plain = below(3) > 0;
    const auto column = [&](const std::string& name, int kind = -1) {
        if (kind < 0) kind = plain || below(4) ? 6 : below(8);
        columns.push_back({name, types[kind][below(2)], kind});
    };
    const int degree = below(4), rest = shRestCount(degree) * 3 + (below(8) ? 0 : below(5));
    for (const char* name : {"x", "y", "z"}) column(name);
    if (!below(3)) for (const char* name : {"nx", "ny", "nz"}) column(name);
    const int colour = below(8);
    if (colour) for (int k = 0; k < 3; ++k) column("f_dc_" + std::to_string(k));
    if (colour < 2) for (const char* name : {"red", "green", "blue"}) column(name, below(4) ? 1 : 6);
    for (int k = 0; k < rest; ++k) column("f_rest_" + std::to_string(k));
    column("opacity");
    for (int k = 0; k < 3; ++k) column("scale_" + std::to_string(k));
    for (int k = 0; k < 4; ++k) column("rot_" + std::to_string(k));
    if (!below(3))
        for (size_t i = columns.size(); i-- > 1;) {
            const size_t with = size_t(below(int(i) + 1));
            std::swap(columns[i], columns[with]);
        }
    if (!below(30)) columns.erase(columns.begin() + below(int(columns.size())));
    const int order = below(5); // 0: text, 1: high bytes first
    std::string out = std::string("ply\nformat ") + (order == 0 ? "ascii" : order == 1 ? "binary_big_endian" : "binary_little_endian") + " 1.0\ncomment a scan\n";
    const bool before = !below(4), lists = below(2);
    if (before) out += lists ? "element face 3\nproperty list uchar int vertex_indices\n" : "element camera 2\nproperty float f\nproperty uchar b\n";
    out += "element vertex " + std::to_string(below(40) ? count : count + 1) + "\n";
    for (const auto& c : columns) out += "property " + c.type + " " + c.name + "\n";
    if (!below(60)) out += "property list uchar int more\n";
    out += "end_header\n";
    const auto value = [&](double v, int kind) {
        const auto write = [&](auto typed) {
            if (order == 0) {
                char text[40];
                std::snprintf(text, sizeof text, "%.9g ", double(typed));
                out += text;
            } else if (order == 1) putHighFirst(out, typed);
            else put(out, typed);
        };
        if (kind < 6) v = std::isfinite(v) ? std::fmod(std::fabs(v), 120) : 0;
        switch (kind) {
        case 0: write(int8_t(v)); break;
        case 1: write(uint8_t(v)); break;
        case 2: write(int16_t(-v)); break;
        case 3: write(uint16_t(v)); break;
        case 4: write(int32_t(-v)); break;
        case 5: write(uint32_t(v)); break;
        case 6: write(order == 0 && !std::isfinite(v) ? 1.f : float(v)); break;
        default: write(order == 0 && !std::isfinite(v) ? 1. : v); break;
        }
    };
    if (before && lists) for (int i = 0; i < 3; ++i) {
        const int n = below(4);
        value(n, 1);
        for (int k = 0; k < n; ++k) value(k, 4);
    } else if (before) for (int i = 0; i < 2; ++i) { value(i, 6); value(i, 1); }
    for (int i = 0; i < count; ++i) {
        for (const auto& c : columns) value(number(), c.kind);
        if (order == 0) out += '\n';
    }
    return out;
}

static std::string dotSplat(int count) {
    std::string out;
    for (int i = 0; i < count; ++i) {
        for (int k = 0; k < 3; ++k) put(out, number());
        for (int k = 0; k < 3; ++k) put(out, std::fabs(number()));
        for (int k = 0; k < 8; ++k) out += char(below(256));
    }
    return out;
}

static uint32_t check(const std::string& s) { // of gzip
    uint32_t c = ~0u;
    for (const char b : s) {
        c ^= uint8_t(b);
        for (int k = 0; k < 8; ++k) c = c >> 1 ^ (c & 1 ? 0xedb88320u : 0u);
    }
    return ~c;
}

static std::string gzip(const std::string& s) {
    std::string out("\x1f\x8b\x08\0\0\0\0\0\0\xff", 10);
    size_t at = 0;
    do {
        const size_t n = std::min<size_t>(s.size() - at, 1 + size_t(below(65535)));
        out += char(at + n == s.size());
        put(out, uint16_t(n));
        put(out, uint16_t(~n));
        out += s.substr(at, n);
        at += n;
    } while (at < s.size());
    put(out, check(s));
    put(out, uint32_t(s.size()));
    return out;
}

static std::string spz(int count) {
    const int version = 1 + below(4), degree = below(8) ? below(4) : 4;
    const int more = degree == 4 ? 24 : shRestCount(degree);
    std::string parts[6];
    const int sizes[6] = {count * 3 * (version == 1 ? 2 : 3), count, count * 3, count * 3, count * (version >= 3 ? 4 : 3), count * more * 3};
    for (int k = 0; k < 6; ++k) for (int i = 0; i < sizes[k]; ++i) parts[k] += char(below(256));
    std::string head = "NGSP";
    put(head, uint32_t(version));
    put(head, uint32_t(below(40) ? count : count + 1));
    head += char(degree);
    head += char(below(24));
    head += char(below(4));
    if (version < 4) {
        head += char(0);
        for (const auto& p : parts) head += p;
        return gzip(head);
    }
    const int streams = degree ? 6 : 5;
    head += char(streams);
    put(head, uint32_t(32));
    head.resize(32, 0);
    std::string body;
    for (int k = 0; k < streams; ++k) {
        const std::string packed = nemi::fledge::zstd(parts[k], 1 + below(3));
        put(head, uint64_t(packed.size()));
        put(head, uint64_t(parts[k].size()));
        body += packed;
    }
    return head + body;
}

static SplatCloud cloud(int count) {
    SplatCloud c;
    c.resize(uint32_t(count), uint8_t(below(4)));
    c.antialiased = below(2);
    const float wide = below(4) ? 10.f : 0.f;
    for (auto& v : c.position) v = unit() * wide + 3;
    for (auto& v : c.scale) v = std::exp(unit() * 4 - 4);
    for (auto& v : c.rotation) v = unit();
    for (auto& v : c.opacity) v = float(1 + below(1000)) / 1000;
    for (auto& v : c.shDc) v = unit() * (below(50) ? 2.f : 20.f);
    const float most = below(6) ? 0.7f : 0.f;
    for (auto& v : c.shRest) v = unit() * most;
    if (below(8)) canonicaliseRotations(c);
    return c;
}

// The numbers of an accessor in one of the kinds that its use allows.
struct Gltf {
    nemi::Json root = nemi::Json::parse(R"({"asset":{"version":"2.0"},"extensionsUsed":["KHR_gaussian_splatting"],"buffers":[],"bufferViews":[],"accessors":[],"meshes":[],"nodes":[]})");
    std::string data;
    static nemi::Json whole(int64_t v) { return nemi::Json::number(v); }
    static int width(int type) { return type == 5120 || type == 5121 ? 1 : type == 5122 || type == 5123 ? 2 : 4; }
    void one(int type, bool parts, double v) {
        const double most[] = {127, 255, 32767, 65535, 0, 0, 0};
        const double scaled = parts ? v * most[type - 5120] : v;
        switch (type) {
        case 5120: put(data, int8_t(scaled)); break;
        case 5121: put(data, uint8_t(std::fabs(scaled))); break;
        case 5122: put(data, int16_t(scaled)); break;
        case 5123: put(data, uint16_t(std::fabs(scaled))); break;
        case 5125: put(data, uint32_t(std::fabs(scaled))); break;
        default: put(data, float(v)); break;
        }
    }
    int view(size_t from, int step) {
        nemi::Json v = nemi::Json::object();
        v.set("buffer", whole(0));
        if (from || below(2)) v.set("byteOffset", whole(int64_t(from)));
        v.set("byteLength", whole(int64_t(data.size() - from)));
        if (step) v.set("byteStride", whole(step));
        root.member("bufferViews").push(v);
        return int(root["bufferViews"].size()) - 1;
    }
    // `make` writes the numbers of a row.
    template <class Make> int accessor(int count, int channels, int type, bool parts, bool step, const Make& make) {
        nemi::Json a = nemi::Json::object();
        a.set("count", whole(count));
        a.set("type", nemi::Json::string(channels == 1 ? "SCALAR" : channels == 3 ? "VEC3" : "VEC4"));
        a.set("componentType", whole(type));
        if (parts || !below(5)) a.set("normalized", nemi::Json::fromBool(parts));
        const auto row = [&] { double v[4]; make(v); for (int c = 0; c < channels; ++c) one(type, parts, v[c]); };
        const bool some = !below(6), all = !some || below(2);
        const int size = width(type) * channels;
        while (data.size() % 4) data += char(7);
        if (all) {
            const size_t from = data.size();
            const int stride = step && below(2) ? (size + 3) / 4 * 4 + 4 * below(3) : 0;
            for (int i = 0; i < count; ++i) {
                row();
                if (stride && i + 1 < count) data.resize(from + size_t(stride) * size_t(i + 1), char(9));
            }
            a.set("bufferView", whole(view(from, stride)));
        }
        if (some) {
            std::vector<int> which;
            for (int i = 0; i < count; ++i) if (!below(3)) which.push_back(i);
            if (which.empty()) which.push_back(below(count));
            const int small[] = {5121, 5123, 5125}, kind = small[below(3)];
            while (data.size() % 4) data += char(7);
            size_t from = data.size();
            for (const int i : which) one(kind, false, i);
            nemi::Json indices = nemi::Json::object();
            indices.set("bufferView", whole(view(from, 0)));
            indices.set("componentType", whole(kind));
            while (data.size() % 4) data += char(7);
            from = data.size();
            for (size_t i = 0; i < which.size(); ++i) row();
            nemi::Json values = nemi::Json::object();
            values.set("bufferView", whole(view(from, 0)));
            nemi::Json sparse = nemi::Json::object();
            sparse.set("count", whole(int64_t(which.size())));
            sparse.set("indices", indices);
            sparse.set("values", values);
            a.set("sparse", sparse);
        }
        root.member("accessors").push(a);
        return int(root["accessors"].size()) - 1;
    }
    nemi::Json primitive(int count, bool plain) {
        const std::string name = "KHR_gaussian_splatting";
        nemi::Json all = nemi::Json::object();
        const auto numbers = [](double size) { return [size](double* v) { for (int c = 0; c < 4; ++c) v[c] = double(unit()) * size; }; };
        const auto turn = [](double* v) {
            double sum = 0;
            for (int c = 0; c < 4; ++c) { v[c] = double(unit()) + (c == 3 ? 1.5 : 0); sum += v[c] * v[c]; }
            for (int c = 0; c < 4; ++c) v[c] /= std::sqrt(sum);
        };
        const auto above = [](double* v) { for (int c = 0; c < 4; ++c) v[c] = std::fabs(double(unit())); };
        const auto large = [](double* v) { for (int c = 0; c < 4; ++c) v[c] = 1 + below(5); };
        all.set("POSITION", whole(accessor(count, 3, 5126, false, true, numbers(9))));
        const int turns[] = {5126, 5120, 5122}, kind = below(3);
        all.set(name + ":ROTATION", whole(accessor(count, 4, turns[kind], kind > 0, true, turn)));
        if (below(2)) all.set(name + ":SCALE", whole(accessor(count, 3, 5126, false, true, above)));
        else { const bool parts = below(2); all.set(name + ":SCALE", parts ? whole(accessor(count, 3, 5123, true, true, above)) : whole(accessor(count, 3, 5121, false, true, large))); }
        const int covers[] = {5126, 5121, 5123}, cover = below(3);
        all.set(name + ":OPACITY", whole(accessor(count, 1, covers[cover], cover > 0, true, above)));
        const int degree = below(4);
        for (int l = 0; l <= degree; ++l)
            for (int i = 0; i <= l * 2; ++i)
                all.set(name + ":SH_DEGREE_" + std::to_string(l) + "_COEF_" + std::to_string(i), whole(accessor(count, 3, 5126, false, true, numbers(1))));
        nemi::Json p = nemi::Json::object();
        p.set("mode", whole(0));
        p.set("attributes", all);
        if (!below(4)) {
            const int kinds[] = {5121, 5123, 5125}, index = kinds[below(3)];
            p.set("indices", whole(accessor(1 + below(count * 2), 1, index, false, false, [&](double* v) { v[0] = below(count); })));
        }
        nemi::Json e = nemi::Json::parse(plain ? R"({"kernel":"ellipse","colorSpace":"lin_rec709_display"})" : R"({"kernel":"ellipse","colorSpace":"srgb_rec709_display","projection":"perspective"})");
        nemi::Json extensions = nemi::Json::object();
        extensions.set(name, e);
        p.set("extensions", extensions);
        return p;
    }
    nemi::Json node() {
        nemi::Json n = nemi::Json::object();
        const auto list = [](std::initializer_list<float> v) {
            nemi::Json a = nemi::Json::array();
            for (const float x : v) a.push(nemi::Json::number(double(x), 7));
            return a;
        };
        if (!below(4)) {
            const float x = 1 + unit() * 0.5f, y = 1 + unit() * 0.5f, z = 1 + unit() * 0.5f, tx = unit(), ty = unit();
            n.set("matrix", list({0, x, 0, 0, -y, 0, 0, 0, 0, 0, z, 0, tx, ty, 2, 1}));
            return n;
        }
        if (below(2)) { const float x = unit(), y = unit(), z = unit(); n.set("translation", list({x, y, z})); }
        if (below(2)) {
            const float x = unit(), y = unit(), z = unit(), w = unit() + 1.5f, size = std::sqrt(x * x + y * y + z * z + w * w);
            n.set("rotation", list({x / size, y / size, z / size, w / size}));
        }
        if (below(2)) {
            const float x = 1 + unit() * 0.6f, y = 1 + unit() * 0.6f, z = 1 + unit() * 0.6f;
            const bool even = below(3) > 0;
            n.set("scale", list({x, even ? x : y, even ? x : z}));
        }
        return n;
    }
};

static std::string base64(const std::string& s) {
    const char* digits = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    for (size_t i = 0; i < s.size(); i += 3) {
        const size_t n = std::min<size_t>(3, s.size() - i);
        uint32_t v = 0;
        for (size_t k = 0; k < 3; ++k) v = v << 8 | (k < n ? uint8_t(s[i + k]) : 0u);
        for (size_t k = 0; k < 4; ++k) out += k <= n ? digits[v >> (18 - 6 * k) & 63] : '=';
    }
    return out;
}

static std::string beside; // the file next to a scan

static std::string gltf(int count) {
    Gltf g;
    const bool plain = below(2);
    const int meshes = 1 + below(2), nodes = below(6) ? 1 + below(4) : 0;
    for (int m = 0; m < meshes; ++m) {
        nemi::Json list = nemi::Json::array(), mesh = nemi::Json::object();
        if (!below(3)) list.push(nemi::Json::parse(R"({"mode":4})"));
        list.push(g.primitive(1 + below(count), plain || !below(30)));
        mesh.set("primitives", list);
        g.root.member("meshes").push(mesh);
    }
    for (int i = 0; i < nodes; ++i) {
        nemi::Json n = g.node();
        if (below(4)) n.set("mesh", Gltf::whole(below(meshes)));
        if (i + 1 < nodes && below(2)) { nemi::Json next = nemi::Json::array(); next.push(Gltf::whole(i + 1)); n.set("children", next); }
        g.root.member("nodes").push(n);
    }
    if (!below(20)) g.root.set("animations", nemi::Json::array());
    while (g.data.size() % 4) g.data += char(0);
    nemi::Json buffer = nemi::Json::object();
    buffer.set("byteLength", Gltf::whole(int64_t(g.data.size())));
    const int where = below(3); // in the .glb, in the text, in a file
    if (where == 1) buffer.set("uri", nemi::Json::string("data:application/octet-stream;base64," + base64(g.data)));
    if (where == 2) {
        buffer.set("uri", nemi::Json::string(below(4) ? "some%20scan.bin" : below(2) ? "../a.bin" : "a:b"));
        beside = g.data;
    }
    g.root.member("buffers").push(buffer);
    std::string text = g.root.dump(-1);
    if (where) return text;
    while (text.size() % 4) text += ' ';
    std::string out = "glTF";
    put(out, uint32_t(2));
    put(out, uint32_t(28 + text.size() + g.data.size()));
    put(out, uint32_t(text.size()));
    put(out, 0x4e4f534au);
    out += text;
    put(out, uint32_t(g.data.size()));
    put(out, 0x004e4942u);
    return out + g.data;
}

static void stream(const std::string& file, const SplatImportOptions& o) {
    int shown = 0;
    const auto read = [&](uint64_t at, void* to, size_t size) {
        if (at > file.size() || size > file.size() - at) return false;
        std::memcpy(to, file.data() + at, size);
        return true;
    };
    const uint32_t pages = uint32_t(1 + below(3));
    const auto r = streamSplatAspl(file.size(), read, o, [&](SplatImportResult&& page) { ++shown; addResult(page); }, pages);
    add(int64_t(shown));
    add(int64_t(bool(r)));
    if (r) addResult(*r);
}

static void aspl(int count, const SplatImportOptions& o) {
    SplatCloud c = cloud(count);
    if (!below(20)) c.scale[size_t(below(count * 3))] = 0;
    SplatAsplWriteOptions w;
    w.compress = !below(3);
    w.zstdLevel = 1 + below(4);
    std::vector<uint8_t> out;
    std::string error;
    const bool made = writeSplatAspl(c, out, &error, w);
    add(int64_t(made));
    add(error);
    if (!made) { ++refused; return; }
    std::string file(out.begin(), out.end());
    add(out.data(), out.size(), loose);
    if (!below(10)) file.resize(file.size() - size_t(1 + below(40)));
    addResult(importSplats("a.aspl", bytes(file), o));
    stream(file, o);
}

static void edit(int count) {
    SplatImportResult scan;
    scan.ok = true;
    scan.cloud = cloud(count);
    SplatConvertOptions o;
    if (below(2)) {
        o.crop.valid = true;
        for (size_t k = 0; k < 3; ++k) { o.crop.lo[k] = 3 - float(below(10)); o.crop.hi[k] = 2.5f + float(below(10)); }
    }
    if (below(2)) o.minOpacity = float(below(12)) / 10;
    if (below(2)) o.scale = float(below(40)) / 10;
    o.alignGround = below(2);
    std::string error;
    const bool ok = prepareSplatConversion(scan, o, error);
    add(int64_t(ok));
    add(error);
    if (!ok) { ++refused; return; }
    add(int64_t(scan.dropped));
    addCloud(scan.cloud);
    const SplatChunkOrder order = buildSplatChunkOrder(scan.cloud);
    add(order.order.data(), order.order.size() * 4, loose);
    addChunks(order.chunks);
}

static void once(int what) {
    const int count = 1 + below(below(10) ? 40 : 900);
    SplatImportOptions o;
    o.convertToEngineAxes = below(3) > 0;
    o.dropInvalid = below(4) > 0;
    o.maxShDegree = below(3) ? 3 : below(4);
    if (!below(30)) o.maxSplats = uint32_t(1 + below(40));
    o.readBuffer = [](const std::string& path, std::string& to) { to = beside; return path == "some scan.bin"; };
    if (what == 4) { aspl(count, o); return; }
    if (what == 5) { edit(count); return; }
    std::string file = what == 0 ? ply(count) : what == 1 ? dotSplat(count) : what == 2 ? spz(count) : gltf(std::min(count, 60));
    if (!below(12)) file.resize(file.size() - std::min(file.size(), size_t(1 + below(30))));
    const char* names[] = {"A.PLY", "a.splat", "a.spz", "a.gltf"};
    add(int64_t(detectSplatFormat(names[what], bytes(file))));
    add(int64_t(isGaussianSplatPly(bytes(file))));
    addResult(importSplats(names[what], bytes(file), o));
}

static void speeds() {
    const std::string only = std::getenv("NEMI_TIME"); // 1: all
    const auto time = [&](const char* name, const auto& run) {
        if (only != "1" && only != name) return;
        double best = 1e9, first = 0;
        for (int i = 0; i < (std::getenv("NEMI_REPEAT") ? 4000 : 5); ++i) {
            const auto from = std::chrono::steady_clock::now();
            run();
            const double took = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
            if (!i) first = took;
            best = std::min(best, took);
        }
        std::printf("%-8s %8.2f ms, the first time %.2f\n", name, best, first);
    };
    if (const char* path = std::getenv("NEMI_FILE")) { // of its own
        std::string file;
        if (FILE* f = std::fopen(path, "rb")) {
            char part[65536];
            while (const size_t n = std::fread(part, 1, sizeof part, f)) file.append(part, n);
            std::fclose(f);
        }
        time("1", [&] { importSplats(path, bytes(file)); });
        return;
    }
    const int count = 100000;
    faults = false;
    SplatCloud c = cloud(count);
    while (c.shDegree != 3) c = cloud(count);
    std::string head = "ply\nformat binary_little_endian 1.0\nelement vertex 100000\n", body;
    for (const char* name : {"x", "y", "z", "nx", "ny", "nz", "f_dc_0", "f_dc_1", "f_dc_2"}) head += std::string("property float ") + name + "\n";
    for (int k = 0; k < 45; ++k) head += "property float f_rest_" + std::to_string(k) + "\n";
    for (const char* name : {"opacity", "scale_0", "scale_1", "scale_2", "rot_0", "rot_1", "rot_2", "rot_3"}) head += std::string("property float ") + name + "\n";
    for (int i = 0; i < count * 62; ++i) put(body, unit());
    const std::string scan = head + "end_header\n" + body;
    time("ply", [&] { importSplats("a.ply", bytes(scan)); });
    std::string text = "ply\nformat ascii 1.0\nelement vertex 5000\n" + head.substr(head.find("property")) + "end_header\n";
    for (int i = 0; i < 5000 * 62; ++i) { char v[32]; std::snprintf(v, sizeof v, "%.7g ", double(unit())); text += v; }
    time("text", [&] { importSplats("a.ply", bytes(text)); });
    const std::string plain = dotSplat(count);
    time(".splat", [&] { importSplats("a.splat", bytes(plain)); });
    std::string packed;
    for (const int version : {3, 4}) {
        do { packed = spz(count); } while (version == 4 ? packed.substr(0, 4) != "NGSP" || packed[12] != 3 : packed.size() < size_t(count) * 60);
        time(version == 4 ? "spz 4" : "spz", [&] { importSplats("a.spz", bytes(packed)); });
    }
    std::vector<uint8_t> out;
    time("write", [&] { writeSplatAspl(c, out, nullptr, {false, 1}); });
    time("aspl", [&] { importSplats("a.aspl", out); });
    time("order", [&] { buildSplatChunkOrder(c); });
    std::string scene;
    do { scene = gltf(20000); } while (scene.substr(0, 4) != "glTF" || !importSplats("a.glb", bytes(scene)).ok);
    time("glb", [&] { importSplats("a.glb", bytes(scene)); });
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) { speeds(); return 0; }
    const int rounds = argc > 1 ? std::atoi(argv[1]) : 1500;
    if (argc > 2) state = uint64_t(std::atoll(argv[2]));
    for (int i = 0; i < rounds; ++i) {
        once(i % 6);
        if (std::getenv("NEMI_LINES")) std::printf("%d %d %08x %08x\n", i, i % 6, hash, loose);
    }
    std::printf("%08x %08x, %d refused, %d points\n", hash, loose, refused, points);
    return argc > 1 || (hash == BY_ORDER(0xe53362c4u, 0xe26477fcu) && loose == BY_ORDER(0x46f4d904u, 0x8fd4a1d5u)) ? 0 : 1;
}
