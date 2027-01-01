// The looks of people (engine/fledge/look_fields.fdg, look_graph.fdg, people_look.fdg, people_surfaces.fdg, body_shape.fdg behind
// engine/character/vivid/HumanAppearance.cpp and HumanMaterials.cpp). The digests are those of the C++ before. The nodes of a graph may
// come in another order, so its digest is that of what each output is made of. Prints times with an argument.
#include "engine/character/vivid/HumanAppearance.h"
#include "engine/character/vivid/HumanMaterials.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <map>
#include <sstream>

using namespace nemi;
using namespace nemi::vivid;
namespace {
int failed = 0;
void check(bool good, const char* what) {
    if (!good) { std::printf("FAILED %s\n", what); ++failed; }
}
uint64_t hash(const std::string& s) { return fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), kFnv64Offset); }

// What an output is made of: each node by the text that makes it, with the hashes of its inputs instead of their numbers.
uint64_t meaning(const render::graph::Program& p) {
    std::map<std::string, std::string> nodes; // sg_n12 -> the hash
    std::string open, statements;
    const auto told = [&](const std::string& line) {
        std::string out;
        for (size_t i = 0; i < line.size();) {
            if (line.compare(i, 4, "sg_n") != 0 || i + 4 >= line.size() || !std::isdigit(static_cast<unsigned char>(line[i + 4]))) {
                out += line[i++];
                continue;
            }
            size_t end = i + 4;
            while (end < line.size() && std::isdigit(static_cast<unsigned char>(line[end]))) ++end;
            const auto name = line.substr(i, end - i);
            const auto it = nodes.find(name);
            out += it == nodes.end() ? "own" : it->second;
            i = end;
        }
        return out;
    };
    std::istringstream lines(p.glsl);
    for (std::string line; std::getline(lines, line);) {
        statements += told(line);
        const auto at = line.find("vec4 sg_n");
        if (at != 0) continue;
        const auto name = line.substr(5, line.find(' ', 5) - 5);
        nodes[name] = "<" + std::to_string(hash(statements)) + ">";
        statements.clear();
    }
    uint64_t all = kFnv64Offset;
    for (const auto& [key, code] : p.outputs) all = fnv1a64Le(all, hash(key + "=" + told(code)));
    return fnv1a64Le(all, uint64_t(p.minQuality));
}

struct Digest {
    uint64_t h = kFnv64Offset;
    void add(const void* data, size_t bytes) { h = fnv1a64(static_cast<const uint8_t*>(data), bytes, h); }
    void add(float x) { x += 0.0f; add(&x, sizeof x); }
    void add(const std::string& s) { h = fnv1a64Le(h, hash(s)); }
    void add(const render::Material& m) {
        for (float x : {m.baseColor.x, m.baseColor.y, m.baseColor.z, m.baseColor.w, m.roughness, m.metallic, m.normalScale, m.occlusionStrength, m.alphaCutoff,
                        m.humanProfile.x, m.humanProfile.y, m.eyeOptics.x, m.eyeOptics.y, m.eyeOptics.z, m.eyeOptics.w, m.subsurface.mfp.x, m.subsurface.mfp.y,
                        m.subsurface.mfp.z, m.subsurface.strength, m.subsurface.thickness})
            add(x);
        add(m.name);
        for (int x : {int(m.shading), int(m.alpha), int(m.castShadow), int(m.doubleSided), int(m.subsurface.mode), m.baseTex, m.mrTex}) h = fnv1a64Le(h, uint64_t(x));
        h = fnv1a64Le(h, m.shaderGraph ? meaning(*m.shaderGraph) : 0);
    }
};
float number(Random& r, float most) { return (float(r.below(200001)) / 100000.0f - 1.0f) * most; }

struct Range { std::string key; float low, high; };
std::vector<Range> ranges() {
    std::vector<Range> out;
    const auto all = HumanAppearance::schema();
    for (const auto& f : all.items()) out.push_back({f.getStr("key"), float(f["min"].toDouble()), float(f["max"].toDouble())});
    return out;
}
HumanAppearance look(Random& r, const std::vector<Range>& all, uint32_t part) {
    HumanAppearance a;
    for (const auto& f : all) {
        const uint32_t which = r.below(100), step = r.below(1001);
        if (which >= part) continue;
        const float x = which % 7 == 0 ? f.low : which % 7 == 1 ? f.high : f.low + (f.high - f.low) * float(step) / 1000.0f;
        a.values[f.key] = f.key == "skinGen.seed" ? std::floor(x) : std::min(std::max(x, f.low), f.high);
    }
    a.materials = {{"Skin", "skin"}, {"Body", "skin"}, {"Eyes", "eyes"}, {"Eye_Right", "eyes"}, {"Teeth", "teeth"}, {"Gums", "teeth"}, {"Mouth", "oral"},
                   {"Brows", "brows"}, {"Beard", "beard"}, {"Hair", "hair"}, {"Lashes", "lashes"}, {"Shirt", "cloth"}};
    return a;
}
render::Model person(Random& r, bool library, int size) {
    render::Model m;
    m.meshes.resize(2);
    m.meshes[0].name = library ? "VividHead" : "Head";
    m.meshes[1].boundsMin = {-0.1f, 0.2f, 0}, m.meshes[1].boundsMax = {0.3f, 0.4f, 0.1f};
    for (const char* name : {"Skin", "Body", "Eyes", "Eye_Right", "Teeth", "Gums", "Mouth", "Brows", "Beard", "Hair", "Lashes", "Shirt"}) {
        render::Material one;
        one.name = name;
        one.baseColor = {0.9f, 0.8f, 0.7f, 0.95f};
        const uint32_t kind = r.below(4);
        if (kind) {
            render::Image image;
            image.width = size, image.height = kind == 2 ? size / 2 : size;
            for (int i = 0; i < image.width * image.height * 4; ++i) image.rgba.push_back(uint8_t(r.below(256)));
            one.baseTex = int(m.images.size());
            m.images.push_back(std::move(image));
        }
        if (r.below(2)) one.alpha = render::AlphaMode::Mask;
        if (r.below(2)) one.normalTex = 0;
        if (r.below(2)) one.mrTex = 0;
        m.materials.push_back(one);
    }
    m.nodes.resize(24);
    m.nodes[0].mesh = 0, m.nodes[0].skin = 0, m.nodes[5].mesh = 1;
    m.skins.resize(1);
    for (int i = 6; i < 24; ++i) m.skins[0].joints.push_back(i);
    m.boundsMin = {-0.6f, 0, -0.3f}, m.boundsMax = {0.6f, 1.8f, 0.3f};
    return m;
}
std::vector<render::mat4> pose(Random& r) {
    std::vector<render::mat4> out;
    for (int i = 0; i < 24; ++i) {
        const float x = number(r, 0.5f), y = 0.9f + number(r, 1.0f), z = number(r, 0.2f), turn = number(r, 1.0f);
        out.push_back(render::mat4::translate({x, y, z}) * render::mat4::rotateY(turn));
    }
    return out;
}

uint64_t surfaces() {
    Digest d;
    Random r(3);
    for (int k = 0; k < 40; ++k) {
        auto dna = HumanDNA::preset(k % 4 == 0 ? "neutral" : k % 4 == 1 ? "warm" : k % 4 == 2 ? "cool" : "stylized");
        for (float* x : {&dna.skin.melanin, &dna.skin.hemoglobin, &dna.skin.oiliness, &dna.skin.poreScale, &dna.skin.wrinkleStrength, &dna.skin.wetness, &dna.eyes.pupil,
                         &dna.eyes.limbus, &dna.eyes.scleraRedness, &dna.eyes.tearFilm, &dna.groom.clump, &dna.groom.melanin})
            if (r.below(2)) *x = float(r.below(1001)) / 1000.0f;
        for (int s = 0; s < 7; ++s)
            for (int q = 0; q < 3; ++q) {
                try {
                    const auto m = humanMaterial(HumanSurface(s), dna, HumanMaterialQuality(q));
                    d.add(m);
                   
                } catch (const std::exception&) { d.add("refused"); }
            }
    }
    return d.h;
}
uint64_t looks(bool baked) {
    Digest d;
    Random r(baked ? 11 : 7);
    const auto all = ranges();
    for (int k = 0; k < (baked ? 14 : 60); ++k) {
        const auto one = look(r, all, uint32_t(k % 5 * 20));
        auto model = person(r, k % 2 == 0, baked ? 48 : 8);
        try {
            if (baked) bakeHumanAppearance(model, one, k % 3 ? 64 : 24);
            else applyHumanAppearance(model, one);
        } catch (const std::exception& e) { d.add(e.what()); }
        for (const auto& m : model.materials) { d.add(m); }
        for (const auto& i : model.images) d.add(i.rgba.data(), i.rgba.size());
    }
    return d.h;
}
uint64_t bodies() {
    Digest d;
    Random r(5);
    const auto all = ranges();
    d.add(HumanAppearance::schema().dump());
    for (int k = 0; k < 60; ++k) {
        const auto one = look(r, all, uint32_t(k % 6 * 20));
        d.add(one.toJson().dump());
        d.add(HumanAppearance::fromJson(one.toJson()).toJson().dump());
        const auto model = person(r, true, 2);
        auto world = pose(r);
        applyHumanBody(model, one, world);
        for (const auto& m : world)
            for (float x : m.m) { d.add(x); }
        const auto h = measureHumanBody(one, 170.0f + float(k));
        for (float x : {h.sourceCm, h.heightCm, h.kneeCm, h.hipCm}) d.add(x);
        auto fitted = one;
        try {
            fitHumanBody(fitted, {170.0f, 150.0f + float(k), 40.0f + float(k) * 0.3f, 80.0f + float(k) * 0.4f});
        } catch (const std::exception& e) { d.add(e.what()); }
       
        d.add(fitted.toJson().dump());
    }
    for (const char* name : {"EyeBrow_L", "Goatee", "SIDEBURNS", "Ponytail", ""}) d.add(strandRole(name));
    return d.h;
}

template <class F> void time(const char* what, int rounds, F&& run) {
    double best = 1e30;
    for (int i = 0; i < rounds; ++i) {
        const auto start = std::chrono::steady_clock::now();
        run();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count());
    }
    std::printf("%-26s %9.0f us\n", what, best);
}
} // namespace

int main(int argc, char**) {
    const uint64_t a = surfaces(), b = looks(false), c = looks(true), e = bodies();
    std::printf("surfaces 0x%016llx looks 0x%016llx pictures 0x%016llx bodies 0x%016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)c,
                (unsigned long long)e);
    check(a == 0x49e8be3ff36fdf0dull && b == 0x7344df1155ca8888ull && c == 0xaaba2db8784cfd19ull && e == 0x2c4fadbdd9ee5db8ull, "the digests");
    if (argc > 1) {
        Random r(9);
        const auto one = look(r, ranges(), 70);
        const auto model = person(r, true, 512), small = person(r, true, 8);
        const auto dna = HumanDNA::preset("warm");
        time("7 surfaces", 9, [&] { check(!humanMaterials(dna).skin.name.empty(), "surfaces"); });
        time("look of 12 materials", 9, [&] { auto copy = small; applyHumanAppearance(copy, one); });
        time("12 pictures of 512", 2, [&] { auto copy = model; bakeHumanAppearance(copy, one, 512); });
        const auto world = pose(r);
        time("100 bodies", 9, [&] { for (int i = 0; i < 100; ++i) { auto copy = world; applyHumanBody(model, one, copy); } });
        time("100 heights", 9, [&] { for (int i = 0; i < 100; ++i) check(measureHumanBody(one, 170).heightCm > 0, "heights"); });
        time("100 looks as text", 5, [&] { for (int i = 0; i < 100; ++i) check(one.toJson().size() > 0, "text"); });
    }
    return failed ? 1 : 0;
}
