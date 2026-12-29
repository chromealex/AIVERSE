// Model files of games that Fledge reads (engine/render/ModelFiles.cpp): VOX, VXL and 3DO, whole and spoiled. The recorded result is that
// of the C++ that the Fledge code took the place of.
#include "model_digest.h"
#include <map>
using namespace modeldigest;

static std::map<std::string, std::string> files; // next to the model
static bool beside(const std::string& path, std::string& out) {
    const auto it = files.find(path);
    if (it != files.end()) out = it->second;
    return it != files.end();
}

static std::string chunk(const char* name, const std::string& content) {
    std::string out = name;
    put(out, uint32_t(content.size()));
    put(out, uint32_t(0));
    return out + content;
}
static void words(std::string& to, std::initializer_list<int32_t> values) {
    for (const int32_t v : values) put(to, v);
}
static std::string counted(const std::string& s) {
    std::string out;
    put(out, int32_t(s.size()));
    return out + s;
}
using About = std::vector<std::pair<std::string, std::string>>;
static std::string about(const About& pairs) {
    std::string out;
    put(out, int32_t(pairs.size()));
    for (const auto& [key, value] : pairs) out += counted(key) + counted(value);
    return out;
}

static std::string vox() {
    std::string inside;
    const int boxes = 1 + below(4);
    for (int b = 0; b < boxes; ++b) {
        const int x = 1 + below(6), y = 1 + below(6), z = 1 + below(6), colours = 1 + below(4);
        std::string size, cells;
        words(size, {x, y, z});
        const int n = below(3) ? x * y * z : below(9);
        put(cells, int32_t(n));
        const int first = below(3) ? below(256) : 246;
        for (int i = 0; i < n; ++i)
            words(cells, {int32_t(uint32_t(below(20) ? below(x) : 7) | uint32_t(below(y)) << 8 | uint32_t(below(z)) << 16 | uint32_t((first + below(colours)) & 255) << 24)});
        inside += chunk("SIZE", size) + chunk("XYZI", cells);
    }
    const auto count = [](int n) { return std::to_string(n); };
    const auto place = [&] { return count(below(20) - 10) + " " + count(below(20) - 10) + (below(9) ? " " + count(below(20) - 10) : ""); };
    if (below(4)) {
        const auto transform = [&](int id, int child, int layer) {
            std::string node;
            put(node, int32_t(id));
            About own;
            if (below(2)) own.push_back({"_name", below(5) ? "part" + count(id) : ""});
            if (below(8) == 0) own.push_back({"_hidden", count(below(2))});
            node += about(own);
            const int frames = below(3) ? 1 : below(4);
            words(node, {child, -1, layer, frames});
            for (int f = 0; f < frames; ++f) {
                About frame;
                if (below(3)) frame.push_back({"_t", place()});
                if (below(2)) frame.push_back({"_r", count(below(128))});
                if (frames > 1 && below(3)) frame.push_back({"_f", count(below(12) - 1)});
                node += about(frame);
            }
            return chunk("nTRN", node);
        };
        const int shapes = 1 + below(4);
        std::string group;
        put(group, int32_t(1));
        group += about({});
        put(group, int32_t(shapes));
        for (int s = 0; s < shapes; ++s) put(group, int32_t(below(20) ? 2 + s * 2 : below(12)));
        inside += transform(0, 1, -1) + chunk("nGRP", group);
        for (int s = 0; s < shapes; ++s) {
            std::string shape;
            put(shape, int32_t(3 + s * 2));
            shape += about({});
            const int frames = below(3) ? 1 : below(4);
            put(shape, int32_t(frames));
            for (int f = 0; f < frames; ++f) {
                put(shape, int32_t(below(20) ? below(boxes) : 9));
                shape += about(below(2) ? About{{"_f", count(below(9))}} : About{});
            }
            inside += transform(2 + s * 2, 3 + s * 2, below(3)) + chunk("nSHP", shape);
        }
        if (below(3) == 0) {
            std::string layer;
            put(layer, int32_t(below(3)));
            inside += chunk("LAYR", layer + about({{"_name", "a"}, {"_hidden", "1"}}) + std::string(4, '\xff'));
        }
    }
    if (below(2)) {
        std::string colours;
        for (int i = 0; i < 256; ++i) put(colours, uint32_t(next()));
        inside += chunk("RGBA", colours);
    }
    for (int m = below(40); m > 0; --m) {
        std::string material;
        put(material, int32_t(1 + below(255)));
        const char* kinds[] = {"_emit", "_metal", "_glass", "_diffuse"};
        About own{{"_type", kinds[below(4)]}};
        for (const char* key : {"_weight", "_emit", "_flux", "_metal", "_rough"})
            if (below(2)) own.push_back({key, below(9) ? number(unit() * 2) : " nan"});
        inside += chunk("MATL", material + about(own));
    }
    std::string file = "VOX ";
    put(file, int32_t(150));
    file += "MAIN";
    put(file, uint32_t(0));
    put(file, uint32_t(inside.size()));
    return file + inside;
}

static std::string padded(std::string s) {
    s.resize(16, below(2) ? ' ' : '\0');
    return s;
}
static std::string palette(int most) {
    std::string out;
    for (int i = 0; i < 768; ++i) out += char(below(most));
    return out;
}

static std::string vxl() {
    files.clear();
    const int sections = 1 + below(4);
    const char* names[] = {"Body", "Turret", "BARREL", "barl2", "", "wheel"};
    std::string head = "Voxel Animation", heads, body, tails;
    head += '\0';
    std::string own;
    for (int s = 0; s < sections; ++s) {
        const std::string name = padded(names[below(6)]);
        own += below(9) ? name : padded("other");
        heads += name + std::string(12, '\0');
        const int x = 1 + below(6), y = 1 + below(6), z = below(12) ? 1 + below(9) : 0, first = below(3) ? below(250) : 14;
        std::string starts, cells;
        for (int c = 0; c < x * y; ++c) {
            if (below(5) == 0) {
                put(starts, uint32_t(0xffffffffu));
                continue;
            }
            put(starts, uint32_t(cells.size()));
            for (int at = 0; at < z;) {
                const int skip = below(3), run = std::min(below(4), std::max(0, z - at - skip));
                cells += char(skip);
                cells += char(run);
                for (int k = 0; k < run; ++k) {
                    cells += char(first + below(3));
                    cells += char(below(200));
                }
                cells += char(run);
                at += std::max(1, skip + run);
            }
        }
        const uint32_t at = uint32_t(body.size());
        for (const uint32_t v : {at, at, at + uint32_t(starts.size())}) put(tails, v);
        body += starts + cells;
        put(tails, below(6) ? 1.f / 12 : unit());
        for (int i = 0; i < 12; ++i) put(tails, below(2) ? float(i % 5 == 0) : unit());
        for (int i = 0; i < 3; ++i) put(tails, -1.f - float(below(5)));
        for (int i = 0; i < 3; ++i) put(tails, below(9) ? float(below(5)) : -1.f);
        for (const int v : {x, y, z, 2}) tails += char(v);
    }
    put(head, uint32_t(1));
    for (const uint32_t v : {uint32_t(sections), uint32_t(sections), uint32_t(body.size())}) put(head, v);
    head += below(3) ? '\x10' : char(below(20));
    head += below(3) ? '\x1f' : char(below(40));
    head += below(3) ? palette(256) : std::string(768, '\0');
    if (below(2)) files[below(2) ? "m/a.pal" : "unit.pal"] = palette(below(2) ? 64 : 256);
    if (below(3)) {
        const int frames = below(3) ? 1 + below(5) : 1;
        std::string movement = padded("a");
        words(movement, {frames, sections});
        movement += own;
        for (int i = frames * sections * 12; i > 0; --i) put(movement, below(3) ? unit() : 0.f);
        if (below(9) == 0) spoil(movement);
        files[below(4) ? "m/a.hva" : "m/a.HVA"] = movement;
    }
    return head + heads + body + tails;
}

static std::string gaf() {
    const int entries = 1 + below(3), frames = below(3) ? 1 : below(3) ? 10 : 0, w = 1 + below(5), h = 1 + below(5);
    std::string file, body;
    words(file, {below(12) ? 0x00010100 : 5, entries, 0});
    const uint32_t start = 12 + uint32_t(entries) * 4;
    const auto frame = [&](int width, int height, bool packed, int parts, uint32_t data) {
        std::string out;
        for (const int v : {width, height, below(3), below(3)}) put(out, uint16_t(v));
        out += char(below(4));
        out += char(packed);
        put(out, uint16_t(parts));
        put(out, 0);
        put(out, data);
        put(out, 0);
        return out;
    };
    const auto pixels = [&](int width, int height, bool packed) {
        std::string out;
        for (int y = 0; y < height; ++y) {
            if (!packed) {
                for (int x = 0; x < width; ++x) out += char(below(9));
                continue;
            }
            std::string row;
            for (int runs = below(5); runs > 0; --runs) {
                const int kind = below(3), count = below(3);
                if (kind == 0) row += char(count << 1 | 1);
                else row += char(count << 2 | (kind == 1 ? 2 : 0));
                for (int i = kind == 0 ? 0 : kind == 1 ? 1 : count + 1; i > 0; --i) row += char(below(9));
            }
            put(out, uint16_t(row.size()));
            out += row;
        }
        return out;
    };
    for (int e = 0; e < entries; ++e) {
        put(file, uint32_t(start + body.size()));
        const char* names[] = {"Metal", "metal", "Other"};
        std::string entry;
        put(entry, uint16_t(frames));
        entry += std::string(6, '\0') + names[below(3)];
        entry.resize(40, '\0');
        std::string data;
        const uint32_t at = uint32_t(start + body.size() + 40 + size_t(frames) * 8);
        for (int f = 0; f < frames; ++f) {
            const bool packed = below(2);
            put(entry, uint32_t(at + data.size()));
            put(entry, 0);
            const uint32_t next = uint32_t(at + data.size() + 24);
            if (below(4) == 0) {
                data += frame(w, h, false, 2, next);
                put(data, next + 8);
                const std::string pixel = pixels(2, 2, packed);
                put(data, uint32_t(next + 8 + 24 + pixel.size()));
                data += frame(2, 2, packed, 0, next + 8 + 24) + pixel;
                data += frame(2, 2, packed, 0, next + 8 + 24);
            } else data += frame(w, h, packed, 0, next) + pixels(w, h, packed);
        }
        body += entry + data;
    }
    return file + body;
}

static std::string magenta() {
    std::string t = picture();
    if (below(2)) t.replace(18, 4, "\x80\0\x80\xff", 4);
    return t;
}

static std::string pieces() {
    files.clear();
    if (below(2)) files[below(2) ? "m/a.pal" : "m/../palettes/PALETTE.PAL"] = below(6) ? palette(256) + (below(2) ? palette(256).substr(512) : "") : "x";
    if (below(2)) files[below(2) ? "m/metal.gaf" : "m/textures/Metal.GAF"] = gaf();
    if (below(2)) files[below(2) ? "m/WALL.tga" : "m/../textures/wall.png"] = below(6) ? magenta() : "x";
    if (below(2)) files["m/textures/teamtex.txt"] = "none\r\n \tWall \nx";
    std::string file;
    const int count = 1 + below(5);
    std::string texts = std::string("\0", 1) + std::string("base\0turret\0Metal\0Wall\0gone\0", 28);
    const uint32_t head = uint32_t(count * 52), names[] = {head + 1, head + 6, head}, pictures[] = {0, head + 13, head + 19, head + 24, head};
    std::string body = texts;
    for (int p = 0; p < count; ++p) {
        const int vertices = below(9) ? 3 + below(8) : 0, faces = vertices ? below(9) : 0;
        const uint32_t places = uint32_t(head + body.size());
        for (int i = 0; i < vertices * 3; ++i) put(body, int32_t(unit() * 200000));
        std::vector<uint32_t> lists;
        std::vector<int> sizes;
        for (int f = 0; f < faces; ++f) {
            lists.push_back(uint32_t(head + body.size()));
            sizes.push_back(below(5) ? 3 + below(2) : below(8));
            const int first = below(vertices);
            for (int k = 0; k < sizes.back(); ++k) put(body, uint16_t(below(30) ? (below(4) ? (first + k) % vertices : below(vertices)) : below(vertices + 1)));
        }
        const uint32_t list = uint32_t(head + body.size());
        for (int f = 0; f < faces; ++f)
            words(body, {below(300), sizes[size_t(f)], 0, int32_t(lists[size_t(f)]), int32_t(pictures[below(2) ? 0 : below(5)]), 0, 0, 0});
        words(file, {1, vertices, faces, below(3) - 1, int32_t(unit() * 100000), int32_t(unit() * 100000), int32_t(unit() * 100000),
                     int32_t(names[below(3)]), 0, int32_t(places), int32_t(list)});
        // The next piece is beside this one or below it, sometimes a wrong one.
        const int next = p + 1 < count ? (p + 1) * 52 : 0, wrong = below(30) ? 0 : below(count) * 52;
        const bool inside = below(2);
        words(file, {inside ? wrong : next, inside ? next : wrong});
    }
    return file + body;
}

int main() {
    const struct { const char* path; std::string (*file)(); Loader load; } formats[] = {{"m/a.vox", vox, loadVox}, {"m/a.vxl", vxl, loadVxl}, {"m/a.3do", pieces, load3do}};
    for (const auto& f : formats) {
        Counts counts;
        for (int i = 0; i < 3000; ++i) {
            std::string file = f.file();
            if (i % 3 == 0) spoil(file);
            load(f.load, f.path, file, beside, counts);
        }
        std::printf("model_games: %s: %d read, %d refused, %08x %08x\n", f.path, counts.read, counts.refused, hash, loose);
    }
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want = 0x78e656a0u;
#else
    const uint32_t want = 0xdc1bb0a8u;
#endif
    return hash == want ? 0 : 1;
}
