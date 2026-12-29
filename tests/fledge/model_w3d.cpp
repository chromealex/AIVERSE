// W3D files that Fledge reads (engine/render/ModelFiles.cpp), whole and spoiled, with trees and movements in files of their own. The
// recorded result is that of the C++ that the Fledge code took the place of.
#include "model_digest.h"
#include <map>
using namespace modeldigest;

static std::map<std::string, std::string> files; // next to the model
static bool beside(const std::string& path, std::string& out) {
    const auto it = files.find(path);
    if (it != files.end()) out = it->second;
    return it != files.end();
}

static std::string piece(uint32_t id, const std::string& content, bool parent = false) {
    std::string out;
    put(out, id);
    put(out, uint32_t(content.size()) | (parent ? 0x80000000u : 0));
    return out + content;
}
static std::string name(const std::string& s, size_t size = 16) {
    std::string out = s;
    out.resize(size, '\0');
    return out;
}
template <class T, class F> static std::string many(int count, F&& f) {
    std::string out;
    for (int i = 0; i < count; ++i) put(out, T(f()));
    return out;
}
static std::string turn() { return many<float>(4, unit); }
static uint32_t about(uint32_t wrong, int count) { return count > 0 && below(60) ? uint32_t(below(count)) : wrong; }

static std::string head(const std::string& own, const std::string& tree, int frames, bool packed) {
    std::string out;
    put(out, 0x00040001);
    out += name(own) + name(below(12) ? tree : below(2) ? "" : "Other");
    put(out, frames);
    if (!packed) put(out, below(9) ? 30 : 0);
    else {
        put(out, uint16_t(below(9) ? 30 : 0));
        put(out, uint16_t(0));
    }
    return out;
}

static std::string movement(const std::string& tree, int pivots) {
    const char* names[] = {"SKL.WALK", "Walk", "SKL.", "Walk_1"};
    const std::string own = names[below(4)];
    const int frames = below(20) ? 1 + below(40) : 0, flavour = below(3) - 1;
    std::string channels;
    for (int c = below(5); c > 0; --c) {
        const bool turns = below(2);
        const int size = turns ? 4 : 1, kind = below(20) ? (turns ? 6 : below(3)) + (below(2) ? 0 : turns ? 4 * (1 + below(2)) : 7) : 3;
        const uint16_t pivot = uint16_t(about(uint32_t(pivots) + 3, pivots));
        std::string s;
        if (flavour < 0) {
            const int first = below(3) ? 0 : below(5), last = below(3) ? std::max(first, frames - 1) : first + below(6) - 1;
            for (const int v : {first, last, size, kind, int(pivot), 0}) put(s, uint16_t(v));
            s += many<float>(std::max(0, last - first + 1) * size, unit);
            channels += piece(0x202, s);
        } else if (flavour == 0) {
            const int keys = below(9) ? 1 + below(6) : 0;
            put(s, keys);
            put(s, pivot);
            s += char(size);
            s += char(kind);
            uint32_t at = 0;
            for (int k = 0; k < keys; ++k) {
                put(s, at | (below(4) ? 0 : 0x80000000u));
                s += many<float>(size, unit);
                at += uint32_t(below(9));
            }
            channels += piece(0x282, s);
        } else {
            const int count = below(9) ? frames : 1 + below(20);
            put(s, count);
            put(s, pivot);
            s += char(size);
            s += char(kind);
            put(s, unit());
            s += many<float>(size, unit);
            for (int i = 0; i < (count + 14) / 16 * size; ++i) {
                s += char(below(3) ? below(256) : 6 + below(3));
                s += many<uint8_t>(8, next);
            }
            channels += piece(0x282, s);
        }
    }
    std::string top = head(own, tree, frames, flavour >= 0);
    if (flavour > 0) top[top.size() - 2] = char(below(12) ? 1 : 2);
    return flavour < 0 ? piece(0x200, piece(0x201, top) + channels, true) : piece(0x280, piece(0x281, top) + channels, true);
}

static std::string tree(const std::string& own, int pivots) {
    std::string top, list;
    put(top, 0x00040001);
    top += name(own);
    put(top, pivots);
    top += std::string(12, '\0');
    const char* names[] = {"Turret", "Barrel", "FireFX01", "ROOT"};
    for (int i = 0; i < pivots; ++i) {
        list += name(names[below(4)]);
        put(list, i == 0 || below(9) == 0 ? 0xffffffffu : uint32_t(below(200) ? below(i) : i));
        list += many<float>(6, unit) + turn();
    }
    return piece(0x100, piece(0x101, top) + piece(0x102, list), true);
}

static std::string mesh(const std::string& object, const std::string& own, int pivots) {
    const int vertices = below(15) ? 3 + below(pivots > 90 ? 200 : 9) : 0, triangles = vertices ? below(pivots > 90 ? 120 : 9) : 0;
    const bool bends = below(3) == 0;
    std::string top;
    put(top, 0x00040002);
    put(top, uint32_t((below(12) ? 0 : 0x1000) | (below(3) ? 0 : 0x2000) | (bends && below(5) ? 0x20000 : 0)));
    top += name(own) + name(below(9) ? object : "");
    top.resize(116, '\0');
    std::string s = below(150) ? piece(0x1f, top) : "";
    s += piece(0x2, many<float>(vertices * 3, unit));
    if (below(4)) s += piece(0x3, many<float>(vertices * 3, unit));
    if (below(2)) s += piece(0x5, many<float>(vertices * 2, unit));
    std::string corners;
    for (int t = 0; t < triangles; ++t) {
        for (int k = 0; k < 3; ++k) put(corners, about(uint32_t(vertices) - (below(5) ? 1 : 0), vertices));
        corners += std::string(20, '\1');
    }
    s += piece(0x20, corners);
    if (bends) {
        std::string list;
        const int count = below(60) ? vertices : below(vertices + 1);
        for (int i = 0; i < count; ++i) {
            const int part = below(3) ? 0 : below(101);
            for (const uint32_t v : {about(uint32_t(pivots) + 1, pivots), about(uint32_t(pivots) + 2, pivots), uint32_t(100 - part), uint32_t(part)}) put(list, uint16_t(v));
        }
        s += piece(0xe, list);
    }
    const int looks = below(4), shaders = below(4), pictures = below(4);
    std::string list;
    for (int i = 0; i < looks; ++i) {
        std::string look(32, '\0');
        for (int k = 4; k < 20; ++k) look[size_t(k)] = char(below(3) ? 255 : next());
        const float alpha = below(3) ? 1.f : unit() + .5f;
        std::memcpy(&look[24], &alpha, 4);
        list += piece(0x2b, piece(0x2c, "name\0") + (below(9) ? piece(0x2d, look) : ""), true);
    }
    s += piece(0x2a, list, true);
    list.clear();
    for (int i = 0; i < shaders; ++i) list += many<uint8_t>(16, [] { return below(3) ? below(3) : 0; });
    s += piece(0x29, list);
    list.clear();
    const char* names[] = {"Tank.tga", "ZHCATank.tga", "zhcdtank.tga", "gone.tga", "bad.tga", "plain"};
    for (int i = 0; i < pictures; ++i) list += piece(0x31, piece(0x32, names[below(6)] + std::string(1, '\0')), true);
    s += piece(0x30, list, true);
    for (int p = below(8) ? 1 : below(3); p > 0; --p) {
        const auto numbers = [](int items, int of) { return many<uint32_t>(below(3) ? 1 : below(5) ? items : below(items + 1), [&] { return about(uint32_t(of), of + 1); }); };
        std::string pass, stage;
        if (below(5)) pass += piece(0x39, numbers(vertices, looks));
        if (below(5)) pass += piece(0x3a, numbers(triangles, shaders));
        if (below(3) == 0) pass += piece(0x3b, many<uint32_t>(vertices, next));
        if (below(5)) stage += piece(0x49, numbers(triangles, pictures));
        if (below(5)) stage += piece(0x4a, many<float>((below(9) ? vertices : below(vertices + 1)) * 2, unit));
        pass += piece(0x48, stage, true);
        if (below(5) == 0) pass += piece(0x48, stage, true);
        s += piece(0x38, pass, true);
    }
    return piece(0x0, s, true);
}

static std::string w3d() {
    files.clear();
    const int pivots = below(25) ? 1 + below(6) : below(5) ? 100 : 0;
    const bool own = below(3), wants = below(9);
    const std::string object = "TANK", skeleton = "Tank_SKL";
    std::vector<std::string> pieces;
    const char* names[] = {"HULL", "Turret", "HOUSECOLOR01", "WHEEL"};
    for (int i = below(30) ? 1 + below(4) : 0; i > 0; --i) pieces.push_back(mesh(object, names[below(4)], pivots));
    if (own) pieces.push_back(tree(skeleton, pivots));
    for (int i = below(3); i > 0; --i) pieces.push_back(movement(skeleton, pivots));
    if (below(5)) {
        std::string top;
        put(top, 0x00010000);
        put(top, 1);
        top += name(object) + name(wants ? below(2) ? skeleton : "TANK_SKL" : "");
        const auto member = [&](const std::string& of) {
            std::string s;
            put(s, below(200) ? about(uint32_t(pivots) + 1, pivots + 1) : 0xffffffffu);
            return piece(0x704, s + name(of, 32));
        };
        std::string list = piece(0x701, top);
        for (int l = below(3); l >= 0; --l) {
            std::string array = piece(0x703, std::string(8, '\0'));
            for (int i = below(6); i > 0; --i) array += member((below(4) ? object + "." : "") + (below(9) ? names[below(4)] : "FIRE"));
            list += piece(l || below(3) ? 0x702 : 0x705, array, true);
        }
        pieces.push_back(piece(0x700, list, true));
    } else if (below(2)) {
        std::string top;
        put(top, 0x00040002);
        top += name(object) + name(wants ? skeleton : "") + std::string(2, '\0');
        std::string list = piece(0x301, top);
        for (int i = below(6); i > 0; --i) list += piece(below(2) ? 0x302 : 0x304, name(names[below(4)]) + many<uint16_t>(1, [&] { return below(pivots + 1); }));
        pieces.push_back(piece(0x300, list, true));
    }
    for (size_t i = pieces.size(); i > 1; --i) std::swap(pieces[i - 1], pieces[size_t(below(int(i)))]);
    std::string file;
    for (const auto& p : pieces) file += p;

    if (!own && below(4)) {
        std::string other = tree(below(5) ? skeleton : "Other", pivots) + movement(skeleton, pivots);
        if (below(20) == 0) spoil(other);
        const char* at[] = {"m/Tank_SKL.w3d", "m/tank_skl.w3d", "m/TANK_SKL.W3D"};
        files[at[below(3)]] = other;
    }
    if (below(3) == 0) {
        files["m/a.anims.txt"] = "Run.w3d # runs\r\n\t bad.w3d \n\n#no\nempty.w3d\nmissing.w3d";
        if (below(5)) files["m/Run.w3d"] = movement(skeleton, pivots);
        files["m/bad.w3d"] = movement(skeleton, pivots) + "x";
        files["m/empty.w3d"] = "";
    }
    const char* folders[] = {"m/", "m/../Textures/", "m/textures/", "m/Art/Textures/"};
    if (below(2)) files[folders[below(4)] + std::string(below(2) ? "Tank.tga" : "tank.dds")] = picture();
    if (below(2)) files[folders[below(4)] + std::string("zhcatank.tga")] = picture();
    files["m/bad.tga"] = "x";
    return file;
}

int main() {
    Counts counts;
    for (int i = 0; i < 6000; ++i) {
        std::string file = w3d();
        if (i % 3 == 0) spoil(file);
        load(loadW3d, "m/a.w3d", file, beside, counts);
    }
    std::printf("model_w3d: %d read, %d refused, %08x %08x\n", counts.read, counts.refused, hash, loose);
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want = 0xf2600968u;
#else
    const uint32_t want = 0x3c6721e2u;
#endif
    return hash == want ? 0 : 1;
}
