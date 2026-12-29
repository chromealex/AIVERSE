// Models and their pictures on the way to the graphics card, settings beside a model, heads of KTX2 files and places of pictures that come
// later: every call to the device and all that is kept, as with the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/AlphaCoverageMips.h"
#include "engine/render/Ktx2Transcode.h"
#include "engine/render/Model.h"
#include "engine/render/ModelImageUploadTransaction.h"
#include "engine/render/WindRigShader.h"
#include "tests/fledge/trace_device.h"
#include <chrono>

namespace nemi::render { void uploadImage(gfx::Device& dev, Image& img); }
namespace nemi::platform { bool readContentFile(const std::string&, std::string&) { return false; } }
using namespace nemi;
using namespace nemi::render;
static uint32_t gState = 1;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool rare(int n) { return upTo(n) == 0; }

struct Card : TraceDevice {
    uint64_t knows = ~0ull;
    bool supports(gfx::PixelFormat f) const override { return knows >> (int(f) % 64) & 1; }
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d) override {
        const auto t = TraceDevice::createTexture(d);
        for (int i = 0; i < d.levelCount; ++i) bytes(d.levelData[i], d.levelSize[i]);
        const int pixel = d.format == gfx::PixelFormat::RGBA8 ? 4 : d.format == gfx::PixelFormat::R8 ? 1 : d.format == gfx::PixelFormat::RGBA16F ? 8 : 16;
        if (d.data) bytes(d.data, size_t(d.width) * size_t(d.height) * size_t(pixel));
        return t;
    }
};
static void expect(const char* what, uint64_t got, uint64_t want) {
    if (std::getenv("NEMI_SHOW")) std::printf("%s 0x%016llxull\n", what, (unsigned long long)got);
    if (got != want) ++gFailed, std::printf("FAIL %s: %016llx, want %016llx\n", what, (unsigned long long)got, (unsigned long long)want);
}

static std::vector<uint8_t> noise(size_t n) {
    std::vector<uint8_t> out(n);
    const int kind = upTo(4);
    const uint8_t same = uint8_t(next());
    for (auto& b : out) b = kind == 0 ? same : kind == 1 || rare(4) ? uint8_t(next()) : upTo(2) ? 255 : 0;
    return out;
}
static std::shared_ptr<CompressedImage> blocks(int w, int h) {
    auto c = std::make_shared<CompressedImage>();
    c->format = BlockFormat(upTo(13)), c->width = w, c->height = h, c->vkFormat = uint32_t(upTo(200));
    if (rare(8)) c->faces = 6;
    int most = 1;
    while ((std::max(w, h) >> most) > 0) ++most;
    const int n = rare(12) ? 0 : 1 + upTo(most);
    for (int i = 0; i < n; ++i) {
        const size_t size = levelByteSize(c->format, levelWidth(*c, i), levelHeight(*c, i)) * size_t(c->faces);
        c->levels.push_back(noise(size));
        if (rare(20) && size) c->levels.back().pop_back();   // too short a level goes to the card as if it were whole
    }
    return c;
}
static Image picture(int most) {
    Image img;
    img.name = rare(5) ? "wall_normal_bc5.dds" : "picture " + std::to_string(upTo(9));
    if (rare(9)) img.textureKey = "a_normal_bc5.dds";
    img.width = rare(40) ? 0 : 1 + upTo(most), img.height = rare(3) ? img.width : 1 + upTo(most);
    auto pixels = noise(size_t(img.width) * size_t(img.height) * 4);
    if (rare(30) && !pixels.empty()) pixels.resize(pixels.size() - 4);   // too few go to the card as if they were all
    const size_t size = pixels.size();
    if (upTo(2)) img.sharedRgba = std::make_shared<const std::vector<uint8_t>>(std::move(pixels));
    else img.rgba = std::move(pixels);
    img.repeat = !rare(3), img.nearest = rare(3);
    if (rare(4)) img.compressed = blocks(img.width, img.height);
    if (rare(8)) {
        img.importedLinearRadiance = true;
        std::vector<uint16_t> half(size);
        for (auto& v : half) v = uint16_t(next());
        if (upTo(5)) img.sharedRadiance16f = std::make_shared<const std::vector<uint16_t>>(std::move(half));
    }
    if (rare(4)) img.virtualFallbackMaxDimension = 1 + upTo(40);
    img.virtualFallbackPreserveAlpha = upTo(2), img.virtualAlphaExplicitMips = upTo(2);
    img.preserveAlphaCoverage = !rare(4);
    img.alphaCoverageThreshold = upTo(2) ? uint8_t(next()) : 0;
    img.retainAlphaVisibility = upTo(2), img.retainMacroHeightVisibility = upTo(2);
    img.gpuNormalXY = rare(3), img.gpuCompressed = rare(5);
    if (rare(12)) img.proceduralGraphImage = true;
    if (rare(6)) img.macroNormalRelief = std::make_shared<const MacroNormalReliefSource>();
    return img;
}
static void put(Card& d, const Image& i) {
    d.note("image", {double(i.tex.id), double(i.gpuCompressed), double(i.gpuNormalXY), double(i.virtualAlphaMask.id), double(i.alphaCoverageThreshold), double(i.alphaCoverageMipmaps),
                     double(i.rayAlphaTexture.id), double(i.rgba.size()), double(bool(i.sharedRgba)), double(bool(i.compressed)), double(i.sourcePixelGeneration.expired()),
                     double(i.retainMacroHeightVisibility), double(i.retainAlphaVisibility)});
    if (const auto a = i.rayAlphaCoverage) {
        d.note("alpha", {double(a->width), double(a->height), double(a->nearest), double(a->repeat), double(a->hasMips), double(a->mipLo), double(a->mipHi), double(a->baseRedMax),
                         double(a->spatial.width), double(a->spatial.height)});
        d.bytes(a->alpha.data(), a->alpha.size()), d.bytes(a->spatial.cells.data(), a->spatial.cells.size() * 2);
    }
    if (const auto a = i.uploadedAlphaVisibility) {
        d.note("levels", {double(a->texture.id), double(a->image.filter), double(a->image.repeatU), double(a->image.repeatV)});
        for (const auto& l : a->image.levels) d.note("level", {double(l.width), double(l.height)}), d.bytes(l.alpha.data(), l.alpha.size());
    }
    if (const auto h = i.uploadedMacroHeightVisibility) {
        d.note("heights", {double(h->device == &d), double(h->texture.id), double(h->width), double(h->height), double(h->encoding), double(h->repeat), double(h->nearest), double(bool(h->derivation))});
        d.bytes(h->channels.data(), h->channels.size());
    }
}
static void setUp(Card& d) {
    d.knows = rare(3) ? ~0ull : (uint64_t(next()) << 40 ^ uint64_t(next()) << 20 ^ next()) | uint64_t(upTo(4) ? 1 : 0) << int(gfx::PixelFormat::RGBA8);
    d.fails = upTo(3) ? 0 : 300;
    d.healthy = !rare(9);
}

static uint64_t pictures() {
    gState = 11;
    Card d;
    for (int i = 0; i < 6000; ++i) {
        setUp(d);
        Image img = picture(rare(20) ? 150 : 24);
        uploadImage(d, img);
        put(d, img);
        if (rare(4)) uploadImage(d, img), put(d, img);
    }
    return d.hash;
}

static Model model() {
    Model m;
    m.path = "a model";
    const int vertices = 3 + upTo(30);
    if (upTo(4)) m.vertices.resize(size_t(vertices));
    for (auto& v : m.vertices) v.pos = {float(upTo(9)), float(upTo(9)), float(upTo(9))}, v.nrm = {0, 1, 0};
    for (int i = 0; i < vertices && !m.vertices.empty(); ++i) m.indices.push_back(uint32_t(i));
    while (m.indices.size() % 3) m.indices.pop_back();
    const int images = upTo(7);
    for (int i = 0; i < images; ++i) {
        m.images.push_back(picture(20));
        Image& img = m.images.back();
        img.name += std::to_string(i);
        if (upTo(3)) img.compressed = {}, img.importedLinearRadiance = false, img.virtualFallbackMaxDimension = 0, img.proceduralGraphImage = false;
    }
    const auto which = [&] { return rare(3) ? -1 : upTo(images + 1) - rare(9); };
    const int materials = 1 + upTo(4);
    for (int i = 0; i < materials; ++i) {
        Material a;
        a.name = "m" + std::to_string(i);
        for (int* t : {&a.baseTex, &a.mrTex, &a.normalTex, &a.occlusionTex, &a.emissiveTex, &a.teamTex, &a.macro.heightTex, &a.macroDerivedHeightTex}) *t = which();
        for (int& t : a.graphTextures) t = rare(3) ? which() : -1;
        a.alpha = AlphaMode(upTo(int(AlphaMode::AdditiveUnweighted) + 1));
        a.alphaCutoff = float(upTo(23) - 1) / 20.f, a.baseColor.w = upTo(2) ? 1.f : float(upTo(23)) / 20.f;
        if (rare(20)) a.alphaCutoff = NAN;
        if (rare(4)) a.shaderGraph = wind::windRigGraph();
        a.macro.mode = macro::MaterialMode(upTo(4)), a.macro.maxDetail = uint8_t(upTo(4)), a.transparent = rare(6);
        if (rare(6)) a.shading = ShadingModel(1);
        m.materials.push_back(std::move(a));
    }
    const int meshes = 1 + upTo(3);
    for (int i = 0; i < meshes; ++i) {
        MeshDef mesh;
        const int parts = 1 + upTo(3);
        for (int k = 0; k < parts; ++k) {
            Primitive p;
            p.material = upTo(materials), p.indexCount = uint32_t(m.indices.size());
            p.vertexCount = uint32_t(rare(20) ? 0 : 1 + upTo(vertices)), p.firstVertex = uint32_t(rare(4) ? upTo(3) : 0);
            if (rare(3)) {
                p.morphTargets = rare(20) ? -1 : upTo(4);
                p.morphDeltas.resize(size_t(std::max(0, p.morphTargets)) * p.vertexCount * 6 - (rare(20) && p.morphTargets > 0 && p.vertexCount ? 1 : 0));
                for (float& v : p.morphDeltas) v = float(upTo(1000)) / 7.f;
            }
            mesh.primitives.push_back(std::move(p));
        }
        if (rare(6)) mesh.morphTargetNames = {"smile"};
        m.meshes.push_back(std::move(mesh));
    }
    if (rare(3)) {   // a part that borrows the faces of another, well or badly
        const size_t mesh = size_t(upTo(meshes)), part = size_t(upTo(int(m.meshes[mesh].primitives.size())));
        Primitive p = m.meshes[mesh].primitives[part];
        p.morphDeltas.clear(), p.morphAliasMesh = int(mesh) + (rare(20) ? 9 : 0), p.morphAliasPrimitive = int(part) - (rare(20) ? 9 : 0);
        if (rare(12)) ++p.firstVertex;
        m.meshes[size_t(upTo(meshes))].primitives.push_back(std::move(p));
    }
    return m;
}
static void put(Card& d, const Model& m, bool good) {
    d.note("model", {double(good), double(m.vb.id), double(m.ib.id), double(m.morphTex.id), double(m.morphTexWidth), double(m.vertices.size()), double(m.indices.size())});
    for (const auto& mesh : m.meshes)
        for (const auto& p : mesh.primitives) d.note("part", {double(p.morphTexel), double(p.morphDeltas.size()), double(p.morphTargets), double(p.morphAliasMesh)});
    for (const auto& img : m.images) put(d, img);
}
static uint64_t models() {
    gState = 22;
    Card d;
    for (int i = 0; i < 5000; ++i) {
        setUp(d);
        static const char* const room[] = {"1", "256", "0", "x", "5000", "0.0001"};
        if (i % 50 == 0) setenv("NEMI_MORPH_TEXTURE_MIB", room[i / 50 % 6], 1);
        if (i % 400 == 0) setenv("NEMI_ALPHA_COVERAGE_MIPS", i % 800 ? "0" : "1", 1);
        Model m = model();
        const bool cpu = upTo(2), shared = upTo(2), clicks = upTo(2), fetch = rare(4);
        put(d, m, uploadModel(d, m, cpu, shared, clicks, fetch));
        if (rare(4)) put(d, m, uploadModel(d, m, cpu, shared, clicks, fetch));
    }
    unsetenv("NEMI_MORPH_TEXTURE_MIB"), unsetenv("NEMI_ALPHA_COVERAGE_MIPS");
    return d.hash;
}

static uint64_t settings() {
    gState = 33;
    Card d;
    const std::string obj = "mtllib a.mtl\nv 0 0 0\nv 1 0 0\nv 0 1 0\nv 1 1 1\nusemtl one\nf 1 2 3\nusemtl two\nf 2 4 3\nusemtl three\nf 1 2 4\n";
    const std::string mtl = "newmtl one\nKd 1 0 0\nnewmtl two\nKd 0 1 0\nnewmtl three\nKd 0 0 1\n";
    static const char* const keys[] = {"mergeRigid", "autoLod", "independentShadowLod", "cullPixels", "maxExtent", "geometryPool", "preserveNodes", "mutableNodes", "materialTechniques", "impostor", "other"};
    // Mostly values that fit the key, sometimes one of another.
    static const std::vector<const char*> values[] = {
        {"true", "false", "null", "1"}, {"true", "false", "0"}, {"true", "false", "\"x\""}, {"0", "3.5", "-1", "4096", "5000", "\"3\""}, {"0", "2.5", "1e6", "1e9", "null"},
        {"\"inherit\"", "\"dedicated\"", "\"rigidLod\"", "\"x\"", "3"}, {"[]", "[\"a\",\"b\"]", "[\"a\",3]", "\"a\""}, {"[]", "[\"a\"]", "[\"model\"]", "[\"\"]"},
        {"[]", "[{\"source\":\"one\",\"use\":\"two\"}]", "[{\"source\":\"one\",\"use\":\"two\",\"minDistance\":3,\"maxDistance\":9,\"scheme\":\"night\"},{\"source\":\"two\",\"use\":\"three\"}]",
         "[{\"source\":\"one\",\"use\":\"nobody\"}]", "[{\"source\":\"one\"}]", "[{\"source\":\"one\",\"use\":\"two\",\"minDistance\":9,\"maxDistance\":3}]",
         "[{\"source\":\"one\",\"use\":\"two\",\"minDistance\":-1}]", "[{\"source\":\"one\",\"use\":\"two\",\"requires\":[\"compute\",\"texture2dArray\",\"rgba16f\"]}]",
         "[{\"source\":\"three\",\"use\":\"two\",\"requires\":[\"skinning\"]}]", "[{\"source\":\"one\",\"use\":\"two\",\"required\":3}]", "[{\"source\":\"one\",\"use\":\"two\",\"scheme\":3}]", "[3]", "{}"},
        {"{}", "{\"maxPixels\":40,\"tile\":32}", "{\"maxPixels\":40.5,\"tile\":64,\"fit\":\"full\"}", "{\"tile\":32,\"fit\":\"trim\"}", "{\"maxPixels\":-1}", "{\"tile\":3}", "{\"fit\":\"x\"}", "{\"fit\":1}", "[]"},
        {"1", "null"}};
    int read = 0;
    for (int i = 0; i < 4000; ++i) {
        std::string json = "{";
        const int n = upTo(4);
        for (int k = 0; k < n; ++k) {
            const int key = upTo(11);
            if (json.find(std::string("\"") + keys[key] + "\":") != json.npos) continue;   // of two the last counts now, the first did before
            const auto& from = values[rare(15) ? upTo(11) : key];
            json += std::string(json.size() > 1 ? "," : "") + "\"" + keys[key] + "\":" + from[size_t(rare(2) ? 0 : upTo(int(from.size())))];
        }
        json += "}";
        if (rare(20)) json.resize(size_t(upTo(int(json.size()))));
        if (std::getenv("NEMI_TRACE")) std::fprintf(stderr, "%s\n", json.c_str());
        std::string why = "no";
        try {
            const auto m = loadModel("a.obj", [&](const std::string& path, std::string& out) {
                if (path == "a.obj") out = obj;
                else if (path == "a.mtl") out = mtl;
                else if (path == "a.obj.batching.json") out = json;
                else return false;
                return true;
            });
            if (!m) { d.word("none"); continue; }
            ++read;
            const auto& b = m->batching;
            d.note("batching", {double(b.mergeRigid), double(b.autoLod), double(b.independentShadowLod), b.cullPixels, b.maxExtent, double(b.geometryPoolPolicy), double(m->meshes.size()), double(m->images.size()),
                                double(m->vertices.size()), double(m->materialTechniques.bySource.size())});
            for (const auto& s : b.preserveNodes) d.word(s.c_str());
            for (const auto& node : m->nodes) d.note("node", {double(node.runtimeMutable)});
            for (const auto& mesh : m->meshes) for (const auto& l : mesh.lods) d.note("lod", {double(l.mesh), l.maxPixels});
            for (const auto& rules : m->materialTechniques.bySource)
                for (const auto& r : rules) d.note("rule", {double(r.material), r.minDistance, r.maxDistance, double(r.required)}), d.word(r.scheme.c_str());
            for (const auto& image : m->images) d.bytes(image.rgba.data(), image.rgba.size());
        } catch (const std::exception& e) {
            const std::string text = e.what();   // of texts that are not JSON, and which wrong name is told first, may differ
            d.word(text.starts_with("JSON error") || text.starts_with("json: ") ? "not json" : text.find("mutable") != text.npos ? "nodes" : text.c_str());
            if (std::getenv("NEMI_TRACE")) std::fprintf(stderr, "%s\n", text.c_str());
        }
    }
    if (!read) ++gFailed, std::puts("FAIL no settings read");
    return d.hash;
}

static uint64_t heads() {
    gState = 44;
    Card d;
    int good = 0;
    const auto number = [](std::string& s, size_t at, uint64_t v, int n) { for (int k = 0; k < n && at + size_t(k) < s.size(); ++k) s[at + size_t(k)] = char(v >> (8 * k)); };
    for (int i = 0; i < 40000; ++i) {
        const int mips = 1 + upTo(3), w = 1 + upTo(16), h = rare(9) ? 0 : 1 + upTo(16), depth = rare(5) ? 1 + upTo(4) : 0, faces = rare(5) ? 6 : 1, layers = rare(4) ? 1 + upTo(3) : 0, scheme = upTo(3);
        const size_t head = 80 + size_t(mips) * 24;
        std::string s(head + size_t(mips) * 16, 0);
        std::memcpy(s.data(), "\xabKTX 20\xbb\r\n\x1a\n", 12);
        const int fields[] = {scheme == 1 || rare(3) ? 0 : 37, 1, w, h, depth, layers, faces, mips, scheme};
        for (int k = 0; k < 9; ++k) number(s, 12 + size_t(k) * 4, uint64_t(fields[k]), 4);
        for (int k = 0; k < mips; ++k) number(s, 80 + size_t(k) * 24, head + size_t(k) * 16, 8), number(s, 88 + size_t(k) * 24, 16, 8), number(s, 96 + size_t(k) * 24, 16, 8);
        for (int k = upTo(3); k > 0; --k) {
            if (upTo(2)) number(s, size_t(12 + 4 * upTo(17)), rare(3) ? uint64_t(next()) << 8 : uint64_t(upTo(9)), 4);
            else number(s, 80 + size_t(8 * upTo(mips * 3)), rare(3) ? ~0ull : uint64_t(upTo(300)), 8);
        }
        if (rare(12)) s.resize(size_t(upTo(int(s.size()))));
        CompressedImage out;
        std::string why = "before";
        const bool spoil = rare(4);
        const bool ok = parseKtx2WithTranscoder(s, [&](std::string_view, CompressedImage& to, std::string&) {
            to.width = w, to.height = std::max(1, h), to.depth = std::max(1, depth), to.arrayLayers = std::max(1, layers), to.faces = faces, to.oneDimensional = h == 0, to.threeDimensional = depth > 0;
            to.format = BlockFormat(rare(30) ? 13 + upTo(9) : upTo(13)), to.vkFormat = 37;
            for (int k = 0; k < mips; ++k) {
                const size_t slices = to.format <= BlockFormat::BC6H_SFloat ? levelByteSize(to.format, levelWidth(to, k), levelHeight(to, k)) : 1;
                to.levels.push_back(std::vector<uint8_t>(slices * size_t(levelDepth(to, k) * to.arrayLayers * faces), uint8_t(k)));
            }
            if (spoil) switch (upTo(6)) {
                case 0: to.levels.pop_back(); break;
                case 1: to.levels.back().push_back(1); break;
                case 2: ++to.width; break;
                case 3: to.faces = upTo(8); break;
                case 4: to.arrayLayers = upTo(3) - 1; break;
                default: to.threeDimensional = !to.threeDimensional;
            }
            return true;
        }, out, why);
        good += ok;
        d.note("head", {double(ok), double(out.levels.size()), double(out.width)}), d.word(why.c_str());
        if (std::getenv("NEMI_TRACE")) std::fprintf(stderr, "%s\n", why.c_str());
    }
    if (good < 1000) ++gFailed, std::printf("FAIL only %d heads are good\n", good);
    return d.hash;
}

static uint64_t copies() {
    gState = 55;
    Card d;
    for (int i = 0; i < 1500; ++i) {
        const int w = upTo(rare(20) ? 200 : 30), h = upTo(30);
        auto from = noise(size_t(w) * size_t(h) * 4);
        if (rare(20)) from.push_back(1);
        std::vector<AlphaCoverageMip> out(3);
        const uint8_t least = rare(9) ? 0 : uint8_t(next());
        d.note("copies", {double(buildAlphaCoverageMips(w, h, from, least, out)), alphaTestCoverage(from, least)});
        for (const auto& c : out) d.note("copy", {double(c.width), double(c.height)}), d.bytes(c.rgba.data(), c.rgba.size());
    }
    return d.hash;
}

static uint64_t places() {
    gState = 66;
    Card d;
    for (int i = 0; i < 2000; ++i) {
        d.fails = rare(4) ? 200 : 0;
        ModelImageRollbackPool rollback;
        Model m[2];
        for (Model& a : m)
            for (int k = upTo(5); k > 0; --k) a.images.emplace_back(), a.images.back().name = "old " + std::to_string(k);
        std::string said;
        try {
            ModelImageUploadTransaction t(d, rollback);
            for (int k = upTo(7); k > 0; --k) {
                Image img;
                img.name = rare(4) ? "" : (rare(4) ? "old " : "new ") + std::to_string(upTo(6));
                img.width = img.height = 2, img.rgba = noise(16), img.alphaCoverageThreshold = 9;
                d.note("staged", {double(t.stage(m[upTo(2)], std::move(img)))});
            }
            if (upTo(4)) d.note("done", {double(t.commit())});
        } catch (const std::exception& e) { d.word(e.what()); }
        for (const Model& a : m)
            for (const auto& img : a.images) d.word(img.name.c_str()), put(d, img);
        d.note("left", {double(rollback.pendingImages()), double(rollback.collect(d))});
    }
    return d.hash;
}

template <class F> static void timed(const char* what, int n, F f) {
    double best = 1e30;
    for (int k = 0; k < 9; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}
struct Quiet : Card {
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {++made}; }
};
static void speed() {
    Quiet d;
    gState = 5;
    Image plain;
    plain.name = "a", plain.width = plain.height = 1024, plain.sharedRgba = std::make_shared<const std::vector<uint8_t>>(noise(4u << 20)), plain.preserveAlphaCoverage = false;
    const auto run = [&](const char* what, int n, const Image& from) { timed(what, n, [&] { Image img = from; uploadImage(d, img); }); };
    run("picture 1024", 3, plain);
    Image small = plain;
    small.width = small.height = 4, small.sharedRgba = std::make_shared<const std::vector<uint8_t>>(noise(64));
    run("picture 4", 20000, small);
    Image holes = plain;
    holes.preserveAlphaCoverage = true, holes.alphaCoverageThreshold = 128;
    run("holes 1024", 1, holes);
    Image reduced = plain;
    reduced.virtualFallbackMaxDimension = 64;
    run("reduced 1024", 1, reduced);
    reduced.virtualFallbackPreserveAlpha = reduced.virtualAlphaExplicitMips = true;
    run("reduced with alpha 1024", 1, reduced);
    Image packed = plain;
    packed.compressed = std::make_shared<CompressedImage>();
    packed.compressed->format = BlockFormat::BC1, packed.compressed->width = packed.compressed->height = 1024;
    for (int i = 0; i < 11; ++i) packed.compressed->levels.push_back(std::vector<uint8_t>(levelByteSize(BlockFormat::BC1, 1024 >> i ? 1024 >> i : 1, 1024 >> i ? 1024 >> i : 1), 7));
    run("blocks 1024", 20000, packed);
    timed("models", 1, [&] { gState = 9; for (int i = 0; i < 300; ++i) { Model m = model(); uploadModel(d, m); } });
}

int main() {
    if (std::getenv("NEMI_TIME")) return speed(), 0;
    expect("pictures", pictures(), 0x495d753f815c09b1ull);
    expect("models", models(), 0x297313d8bcbf8904ull);
    expect("settings", settings(), 0xc27ae04786026361ull);
    expect("heads", heads(), 0x85cc00c50b40a163ull);
    expect("copies", copies(), 0xd95b326fa020970eull);
    expect("places", places(), 0x264769f73c04cdd4ull);
    if (!gFailed) std::puts("model_upload: ok");
    return gFailed ? 1 : 0;
}
