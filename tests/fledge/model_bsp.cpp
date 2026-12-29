// Maps of Quake III that Fledge reads (engine/render/ModelFiles.cpp), whole and spoiled, with scripts and pictures beside them. The
// recorded result is that of the C++ that the Fledge code took the place of.
#include "model_digest.h"
#include "engine/render/BspVisibility.h"
#include <map>
using namespace modeldigest;

static std::map<std::string, std::string> files; // next to the model
static bool beside(const std::string& path, std::string& out) {
    const auto it = files.find(path);
    if (it != files.end()) out = it->second;
    return it != files.end();
}

template <class... T> static void words(std::string& to, T... v) { (put(to, int32_t(v)), ...); }
static int wrong(int right) { return below(150) ? right : below(2) ? right + 1 : below(6) - 3; }

static void script() {
    const char* tokens[] = {"{", "}", "{\n", "}\n", "textures/base/wall", "Textures/base/Floor", "sky", "map", "clampMap", "qer_editorimage", "$lightmap",
                            "base/a.tga", "base/b.tga", "../x", "//", "\n", "\n", "blendFunc"};
    std::string s;
    if (below(2)) s = "textures/base/wall\n{\n qer_editorimage base/b.tga // x\n {\n map $lightmap\n }\n {\n map base/a.tga\n }\n}\nsky { qer_editorimage base/b.tga }\n";
    for (int i = below(30); i > 0; --i) s += std::string(tokens[below(18)]) + (below(5) ? " " : "\n");
    files["g/scripts/base.shader"] = s;
    if (below(2)) files["g/scripts/shaderlist.txt"] = below(2) ? "base // more\nother\n" : "other a/b //base";
}

static std::string bsp() {
    files.clear();
    if (below(3)) script();
    for (const char* at : {"g/base/a.tga", "g/base/b.jpg", "g/textures/base/floor.png", "g/textures/base/wall.tga"})
        if (below(2)) files[at] = below(8) ? picture() : "x";
    std::string lumps[17];
    const int vertices = 9 + below(30), pages = below(3), materials = 1 + below(4), surfaces = below(20) ? 1 + below(5) : 0;
    for (int i = 0; i < vertices; ++i) {
        for (int k = 0; k < 10; ++k) put(lumps[10], k > 4 && k < 7 ? unit() + .5f : unit() * 100);
        put(lumps[10], uint32_t(next()));
    }
    const char* names[] = {"textures/base/wall", "textures/base/Floor", "textures/base/floor.x", "sky", "../up", "base/a.tga", "noshader"};
    for (int i = 0; i < materials; ++i) {
        std::string name = names[below(7)];
        name.resize(72, '\0');
        lumps[1] += name;
    }
    if (pages) for (int i = 0; i < pages; ++i) lumps[14] += std::string(size_t(128 * 128 * 3), char(below(256)));
    int parts = 0;
    for (int s = 0; s < surfaces; ++s) {
        const int kind = below(8) ? 1 + below(3) : below(6), first = below(vertices - 8), count = 9 + below(vertices - first - 8), triangles = below(9) ? 1 + below(5) : 0;
        const int from = int(lumps[11].size() / 4), width = below(12) ? 3 : 5, height = kind == 2 && below(12) ? 3 : below(6);
        for (int i = 0; i < triangles * 3; ++i) words(lumps[11], below(400) ? below(count) : count);
        std::string out;
        words(out, wrong(below(materials)), 0, kind, first, kind == 2 ? wrong(width * height) : count, from, wrong(triangles * 3), below(3) - 1 < pages ? below(pages + 1) - 1 : wrong(-1));
        out.resize(96, '\1');
        words(out, width, height);
        lumps[13] += out;
        ++parts;
    }
    if (below(3)) {
        const int planes = 1 + below(3), branches = 1 + below(4), leaves = 1 + below(4), clusters = 1 + below(12), row = (clusters + 7) / 8 + below(2);
        for (int i = 0; i < planes * 4; ++i) put(lumps[2], unit());
        for (int i = 0; i < branches; ++i) {
            words(lumps[3], wrong(below(planes)));
            for (int k = 0; k < 2; ++k) words(lumps[3], wrong(below(2) ? below(branches) : -1 - below(leaves)));
            lumps[3] += std::string(24, '\2');
        }
        for (int i = 0; i < leaves; ++i) {
            const int count = below(4), from = int(lumps[5].size() / 4);
            for (int k = 0; k < count; ++k) words(lumps[5], wrong(below(std::max(1, parts))));
            words(lumps[4], wrong(below(clusters + 1) - 1));
            lumps[4] += std::string(28, '\3');
            words(lumps[4], from, count, 0, 0);
        }
        words(lumps[16], clusters, wrong(row));
        for (int i = 0; i < clusters * row; ++i) lumps[16] += char(next() >> 9u);
    }
    std::string file = "IBSP", body;
    words(file, 46);
    for (const auto& l : lumps) {
        words(file, l.empty() ? 0 : int(144 + body.size()), wrong(int(l.size())));
        body += l;
    }
    return file + body;
}

static std::unique_ptr<Model> loadAndLook(const std::string& path, const std::string& bytes, const FileReader& read, std::vector<std::string>* warnings) {
    auto model = loadBsp(path, bytes, read, warnings);
    const auto& s = *model->bspVisibility;
    add(s.planes.data(), s.planes.size() * 16);
    add(s.branches.data(), s.branches.size() * 12);
    add(s.leafClusters.data(), s.leafClusters.size() * 4);
    for (const auto& c : s.primitiveClusters) {
        add(int64_t(c.size()));
        add(c.data(), c.size() * 4);
    }
    add(s.rows.data(), s.rows.size());
    add(s.lightmapImages.data(), s.lightmapImages.size() * 4);
    add(int64_t(s.rowBytes));
    return model;
}

int main() {
    Counts counts;
    for (int i = 0; i < 4000; ++i) {
        std::string file = bsp();
        if (i % 5 == 0) spoil(file);
        const char* paths[] = {"g/maps/a.bsp", "g/Maps/a.bsp", "g/a.bsp"};
        load(loadAndLook, paths[below(12) ? 0 : below(3)], file, beside, counts);
    }
    std::printf("model_bsp: %d read, %d refused, %08x %08x\n", counts.read, counts.refused, hash, loose);
#ifdef __clang__   // it makes the arguments of a call, and with them the random files, in another order
    const uint32_t want = 0x9ef61af1u;
#else
    const uint32_t want = 0x6874828fu;
#endif
    return hash == want ? 0 : 1;
}
