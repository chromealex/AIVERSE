// Model files that Fledge reads (engine/render/ModelFiles.cpp): OBJ, PLY, STL and 3DS, whole and spoiled. The recorded result is that
// of the C++ that the Fledge code took the place of.
#include "model_digest.h"
#include <map>
using namespace modeldigest;

static std::string picture() { // TGA, 2 x 1
    std::string t(18, '\0');
    t[2] = 2;
    t[12] = 2;
    t[14] = 1;
    t[16] = 32;
    t[17] = 0x28;
    return t + std::string("\x10\x20\x30\xff\x40\x50\x60\xff", 8);
}

static bool beside(const std::string& path, std::string& out) {
    if (path == "m/a.mtl")
        out = "# two\nnewmtl red one\nKd 1 0.5 .25\nNs 30\nd 0.5\nmap_Kd -s 1 1 1 T.tga\nnewmtl b\r\n  Ke 0 0 0\nmap_Ke t.TGA\nPm 1\nPr 0.3\nbump none.png\n"
              "newmtl c\nmap_Bump T.tga\nmap_Ks x\nTr 0.0005\nKd 1 2\n";
    else if (path == "m/T.tga") out = picture();
    else return false;
    return true;
}

static std::string obj() {
    std::string f = below(3) ? "mtllib a.mtl\n" : "mtllib none.mtl\r\n# text\n\n";
    int v = 0, t = 0, n = 0;
    const char* names[] = {"red one", "b", "c", "d"};
    for (int lines = 5 + below(60); lines > 0; --lines) {
        const int kind = below(12);
        if (kind < 4 || v < 3) {
            f += (below(5) ? "v " : "  v\t") + number(unit()) + " " + number(unit()) + "  " + number(unit());
            if (below(6) == 0) f += " " + number(unit()) + " 0.5 1";
            if (below(20) == 0) f += " 0.25";
            ++v;
        } else if (kind == 4) f += "vt " + number(unit()) + " " + number(unit()), ++t;
        else if (kind == 5) f += "vn " + number(unit()) + " " + number(unit()) + " " + number(unit()), ++n;
        else if (kind < 10) {
            f += "f";
            const bool withT = t && below(2), withN = n && below(2);
            for (int c = 3 + below(3); c > 0; --c) {
                f += " " + std::to_string(below(3) ? 1 + below(v) : -1 - below(v));
                if (withT || withN) f += "/";
                if (withT) f += std::to_string(below(3) ? 1 + below(t) : -1 - below(t));
                if (withN) f += "/" + std::to_string(1 + below(n));
            }
        } else if (kind == 10) f += std::string("usemtl ") + names[below(4)];
        else f += below(2) ? "o part " + std::to_string(below(9)) : "g";
        f += below(5) ? "\n" : "\r\n";
    }
    return f;
}

static std::string ply() {
    const int order = below(3), vertices = 3 + below(12), faces = 1 + below(10);
    const bool normals = below(2), coordinates = below(2), colours = below(2), bytes = below(2), corner = below(4) == 0, faceColours = below(4) == 0;
    const bool extra = below(3) == 0, wide = below(3) == 0;
    std::string f = "ply\nformat " + std::string(order == 0 ? "ascii" : order == 1 ? "binary_little_endian" : "binary_big_endian") + " 1.0\n";
    if (below(4) == 0) f += "comment TextureFile  T.tga\n";
    if (below(6) == 0) f += "comment up_axis Z\n";
    const std::string real = wide ? "double" : "float32";
    f += "element vertex " + std::to_string(vertices) + "\n";
    for (const char* n : {"x", "y", "z"}) f += "property " + real + " " + n + "\n";
    if (normals) for (const char* n : {"nx", "ny", "nz"}) f += "property float " + std::string(n) + "\n";
    if (coordinates) f += "property float s\nproperty float t\n";
    if (colours) for (const char* n : {"red", "green", "blue", "alpha"}) f += "property " + std::string(bytes ? "uchar " : "float ") + n + "\n";
    if (extra) f += "element other 2\nproperty list ushort short junk\nproperty int8 w\n";
    f += "element face " + std::to_string(faces) + "\nproperty list uchar " + (wide ? "uint" : "int") + " vertex_indices\n";
    if (corner) f += "property list int float texcoord\n";
    if (faceColours) f += "property ushort red\nproperty ushort green\nproperty ushort blue\n";
    f += "end_header\n";
    const auto value = [&]<class T>(T v) {
        if (order == 0) f += (std::is_floating_point_v<T> ? number(float(v)) : std::to_string(int64_t(v))) + (below(6) ? " " : "\n");
        else if (order == 1) put(f, v);
        else putHighFirst(f, v);
    };
    for (int i = 0; i < vertices; ++i) {
        for (int k = 0; k < 3; ++k) wide ? value(double(unit())) : value(unit());
        if (normals) for (int k = 0; k < 3; ++k) value(unit());
        if (coordinates) for (int k = 0; k < 2; ++k) value(unit());
        if (colours) for (int k = 0; k < 4; ++k) bytes ? value(uint8_t(below(256))) : value(unit());
    }
    if (extra)
        for (int i = 0; i < 2; ++i) {
            const int count = below(4);
            value(uint16_t(count));
            for (int k = 0; k < count; ++k) value(int16_t(below(9) - 4));
            value(int8_t(-1));
        }
    for (int i = 0; i < faces; ++i) {
        const int count = 2 + below(4);
        value(uint8_t(count));
        for (int k = 0; k < count; ++k) value(int32_t(below(vertices)));
        if (corner) {
            value(int32_t(count * 2));
            for (int k = 0; k < count * 2; ++k) value(unit());
        }
        if (faceColours) for (int k = 0; k < 3; ++k) value(uint16_t(below(65536)));
    }
    return f;
}

static std::string stl() {
    std::string f;
    if (below(2)) {
        for (int solids = 1 + below(3); solids > 0; --solids) {
            f += below(4) ? "solid part one\n" : "SOLID\n";
            for (int i = below(5); i > 0; --i) {
                f += " facet normal " + (below(3) ? number(unit()) + " 0 " + number(unit()) : std::string("0 0 0")) + "\n  outer loop\n";
                for (int k = 3 + below(2); k > 0; --k) f += "   vertex " + number(unit()) + " " + number(unit()) + "\t" + number(unit()) + "\n";
                f += "  endloop\n endfacet\n";
            }
            if (below(8)) f += "endsolid part\n";
        }
        return f;
    }
    f = below(2) ? "solid of bytes" : below(2) ? "COLOR=\x10\x80\xf0\xff MATERIAL=" : "any";
    f.resize(80, below(2) ? ' ' : '\0');
    const uint32_t count = uint32_t(1 + below(8));
    put(f, count);
    for (uint32_t i = 0; i < count; ++i) {
        const bool flat = below(3) == 0;
        for (int k = 0; k < 12; ++k) put(f, k < 3 && flat ? 0.f : unit());
        put(f, uint16_t(below(65536)));
    }
    if (below(5) == 0) f += "end";
    return f;
}

static std::string piece(uint16_t kind, const std::string& inside) {
    std::string p;
    put(p, kind);
    put(p, uint32_t(inside.size() + 6));
    return p + inside;
}
static std::string named(const std::string& s) { return s + '\0'; }

static std::string track(int parts, int first) {
    std::string t(10, '\0');
    const int count = below(5);
    put(t, uint32_t(count));
    int frame = first;
    for (int i = 0; i < count; ++i) {
        put(t, uint32_t(frame));
        frame += below(12);
        const uint16_t bends = uint16_t(below(4) ? 0 : below(32));
        put(t, bends);
        for (int k = 0; k < 5; ++k) if (bends >> k & 1) put(t, unit());
        for (int k = 0; k < parts; ++k) put(t, parts == 4 && k == 0 ? unit() * 3 : unit());
    }
    return t;
}

static std::string studio() {
    std::string editor;
    const char* names[] = {"Red", "Blue", "Lost"};
    for (int i = 0; i < 2; ++i) {
        std::string m = piece(0xA000, named(names[i]));
        std::string floats, half;
        for (int k = 0; k < 3; ++k) put(floats, std::fabs(unit()));
        put(half, int16_t(below(101)));
        m += piece(0xA020, below(2) ? piece(0x11, {char(below(256)), char(below(256)), 9}) + (below(2) ? piece(0x12, "abc") : "") : piece(0x10, floats));
        if (below(2)) m += piece(0xA040, piece(0x30, half));
        if (below(3) == 0) m += piece(0xA050, piece(0x30, half));
        if (below(3) == 0) m += piece(0xA084, piece(0x31, floats));
        if (below(3) == 0) m += piece(0xA081, "");
        if (below(3) == 0) m += piece(0xA230, "");
        std::string size;
        put(size, unit());
        if (below(3) == 0) m += piece(0xA200, piece(0xA300, named(below(2) ? "t.TGA" : "none.tga")) + piece(0xA354, size) + piece(0xA35A, size));
        if (below(5) == 0) m += piece(0xA210, piece(0xA300, named("T.TGA")));
        editor += piece(0xAFFF, m);
    }
    const int objects = 1 + below(3), first = below(3) * 5;
    for (int o = 0; o < objects; ++o) {
        const int vertices = 3 + below(9), faces = 1 + below(9);
        std::string places, coordinates, matrix, list, groups, smooth;
        put(places, uint16_t(vertices));
        put(coordinates, uint16_t(vertices));
        for (int i = 0; i < vertices * 3; ++i) put(places, unit());
        for (int i = 0; i < vertices * 2; ++i) put(coordinates, unit());
        for (int i = 0; i < 12; ++i) put(matrix, below(2) ? unit() : i % 4 == 0 ? 1.f : 0.f);
        put(list, uint16_t(faces));
        for (int i = 0; i < faces; ++i) {
            for (int k = 0; k < 3; ++k) put(list, uint16_t(below(vertices)));
            put(list, uint16_t(7));
            put(smooth, uint32_t(below(4)));
        }
        for (int g = below(3); g > 0; --g) {
            std::string group = named(names[below(3)]);
            const int count = below(faces + 1);
            put(group, uint16_t(count));
            for (int i = 0; i < count; ++i) put(group, uint16_t(below(faces)));
            groups += piece(0x4130, group);
        }
        std::string mesh = piece(0x4110, places) + (below(2) ? piece(0x4140, coordinates) : "") + (below(3) ? piece(0x4160, matrix) : "") +
                           piece(0x4120, list + groups + (below(3) ? piece(0x4150, smooth) : ""));
        editor += piece(0x4000, named("Object" + std::to_string(o)) + piece(0x4100, mesh));
    }
    std::string movement;
    if (below(3)) {
        std::string frames;
        put(frames, uint32_t(first));
        put(frames, uint32_t(first + below(60)));
        if (below(4)) movement += piece(0xB008, frames);
        for (int n = 1 + below(5); n > 0; --n) {
            std::string id, head = named(below(5) ? "Object" + std::to_string(below(4)) : "$$$DUMMY"), pivot;
            put(id, uint16_t(below(6)));
            head += std::string(4, '\0');
            put(head, uint16_t(below(3) ? below(6) : 0xFFFF));
            for (int k = 0; k < 3; ++k) put(pivot, unit());
            std::string node = (below(3) ? piece(0xB030, id) : "") + piece(0xB010, head) + (below(3) == 0 ? piece(0xB011, named("copy")) : "") +
                               piece(0xB013, pivot) + piece(0xB020, track(3, first)) + piece(0xB021, track(4, first)) + piece(0xB022, track(3, first));
            movement += piece(uint16_t(below(6) ? 0xB002 : 0xB003), node);
        }
        movement = piece(0xB000, movement);
    }
    return piece(0x4D4D, piece(0x3D3D, editor) + movement);
}

int main() {
    const struct { const char* path; std::string (*file)(); Loader load; } formats[] = {
        {"m/a.obj", obj, loadObj}, {"m/b.c.ply", ply, loadPly}, {"m/a.stl", stl, loadStl}, {"m/a.3ds", studio, load3ds}};
    for (const auto& f : formats) {
        Counts counts;
        for (int i = 0; i < 3000; ++i) {
            std::string file = f.file();
            if (i % 3 == 0) spoil(file);
            load(f.load, f.path, file, beside, counts);
        }
        std::printf("model_files: %s: %d read, %d refused, %08x %08x\n", f.path, counts.read, counts.refused, hash, loose);
    }
    return hash == 0xca0330e1u ? 0 : 1;
}
