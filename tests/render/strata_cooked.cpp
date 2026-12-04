// CPU-only STRATA cooked-asset regression: the cook key is a pure function of
// the prepared geometry (same in every process, any cwd/env/path), and a scene
// staging that reads a cook it wrote rebuilds nothing. No GPU.
//   aiverse_strata_cooked_tests            run the checks
//   aiverse_strata_cooked_tests --key      print the key of the fixture (child process)
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "engine/render/StrataCooked.h"
#include "engine/render/ModelVertexPlanes.h"
#include "engine/render/StrataModelAdapter.h"
#include <bit>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

using namespace aiverse::render;
using namespace aiverse::render::strata;
namespace fs = std::filesystem;

namespace {
Model fixture() {
    Model model;
    model.materials.resize(1);
    constexpr uint32_t side = 33;
    for (uint32_t z = 0; z < side; ++z)
        for (uint32_t x = 0; x < side; ++x) {
            ModelVertex v;
            v.pos = {float(x) * 0.1f, 0.05f * float((x * 7 + z * 3) % 5), float(z) * 0.1f};
            v.nrm = {0, 1, 0};
            v.uv = {float(x) / (side - 1), float(z) / (side - 1)};
            model.vertices.push_back(v);
        }
    for (uint32_t z = 0; z + 1 < side; ++z)
        for (uint32_t x = 0; x + 1 < side; ++x) {
            const uint32_t a = z * side + x;
            model.indices.insert(model.indices.end(), {a, a + 1, a + side, a + 1, a + side + 1, a + side});
        }
    MeshDef mesh;
    Primitive p;
    p.indexCount = uint32_t(model.indices.size());
    p.vertexCount = uint32_t(model.vertices.size());
    mesh.primitives.push_back(p);
    model.meshes.push_back(mesh);
    Node node; node.mesh = 0;
    model.nodes.push_back(node);
    model.bindWorld.assign(1, mat4{});   // finalized node transforms (loadModel computes them)
    return model;
}
std::string hex(uint64_t v) { char b[20]; std::snprintf(b, sizeof b, "%016llx", (unsigned long long)v); return b; }
std::string keyLine(const CookKey& k) {
    return hex(k.signature) + " " + hex(k.builder) + " " + hex(k.options) + " " + hex(k.layout) + " " +
           hex(k.materials) + " " + hex(k.indices) + " " + hex(k.vertices);
}
std::string readFile(const fs::path& p) {
    std::ifstream in(p, std::ios::binary); std::stringstream s; s << in.rdbuf(); return s.str();
}
CookIo folderIo(const fs::path& dir, bool write) {
    CookIo io;
    io.read = [dir](const std::string& name, std::string& bytes) {
        std::ifstream in(dir / name, std::ios::binary);
        if (!in) return false;
        std::stringstream s; s << in.rdbuf(); bytes = s.str(); return true;
    };
    io.readLocation = "cooked/";
    if (write) io.writeDirectory = dir.string();
    return io;
}
} // namespace

static void vertexPlaneParity() {
    constexpr auto planes = modelVertexPlanes;
    constexpr size_t stride = sizeof(ModelVertex);
    constexpr size_t offsets[] = {0, 12, 24, 32, 48, 52, 56, 60};
    assert(!planes.valid(0) && !planes.valid(stride + 1));
    auto invalid = planes;
    invalid.offsets[2] = invalid.offsets[1];
    assert(!invalid.valid(stride));
    std::vector<unsigned char> source(stride * 1027), packed(source.size() + 2, 0xa5);
    for (size_t i = 0; i < source.size(); ++i) source[i] = (i * 71 + i / 251) & 255;
    assert(planes.valid(source.size()));
    planes.pack(packed.data() + 1, source.data(), source.size());
    assert(packed.front() == 0xa5 && packed.back() == 0xa5);
    for (size_t a = 0; a < 7; ++a) {
        const size_t width = offsets[a+1] - offsets[a];
        for (size_t base : {0u, 1u, 513u, 1026u}) {
            const size_t ptr = planes.address(source.size(), base * stride, offsets[a], width);
            for (size_t i = base; i < source.size() / stride; ++i)
                assert(!std::memcmp(packed.data() + 1 + ptr + (i-base)*width,
                                    source.data() + i*stride + offsets[a], width));
        }
    }
    Model model;
    assert(!canSplitStaticVertices(model));
    model.vertices.resize(18000);
    assert(canSplitStaticVertices(model));
    model.skins.resize(1);
    assert(!canSplitStaticVertices(model));
    model.skins.clear();
    model.meshes.resize(1);
    auto& prim = model.meshes.front().primitives.emplace_back();
    prim.morphTargets = 1;
    assert(!canSplitStaticVertices(model));
    prim.morphTargets = 0;
    prim.jointPalette.push_back(0);
    assert(!canSplitStaticVertices(model));
}

int main(int argc, char** argv) {
    vertexPlaneParity();
    // Same staging flags as GeometryScene's portable route.
    const auto key = cookKey(fixture(), {}, true, true);
    if (argc > 1 && !std::strcmp(argv[1], "--key")) { std::printf("%s\n", keyLine(key).c_str()); return 0; }

    // The supplied normal gives different rounded lengths when the importer
    // contracts the dot product. Exercise the loader, not just a hand-built Model.
    {
        const float data[] = {0,0,0, 1,0,0, 0,1,0,
                              .345f,.854f,.205f, 0,1,0, 0,1,0};
        const auto model = loadModel("rounding.gltf", [&](const std::string& path, std::string& out) {
            if (path == "rounding.bin") {
                out.assign(reinterpret_cast<const char*>(data), sizeof data);
                return true;
            }
            if (path != "rounding.gltf") return false;
            out = R"({"asset":{"version":"2.0"},
                "buffers":[{"byteLength":72,"uri":"rounding.bin"}],
                "bufferViews":[{"buffer":0,"byteLength":36},{"buffer":0,"byteOffset":36,"byteLength":36}],
                "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[0,0,0],"max":[1,1,0]},
                             {"bufferView":1,"componentType":5126,"count":3,"type":"VEC3"}],
                "meshes":[{"primitives":[{"attributes":{"POSITION":0,"NORMAL":1}}]}],
                "nodes":[{"mesh":0}],"scenes":[{"nodes":[0]}],"scene":0})";
            return true;
        });
        assert(model && model->vertices.size() == 3);
        const auto normal = model->vertices.front().nrm;
        assert(std::bit_cast<uint32_t>(normal.x) == 0x3ebb3315u);
        assert(std::bit_cast<uint32_t>(normal.y) == 0x3f67b17eu);
        assert(std::bit_cast<uint32_t>(normal.z) == 0x3e5e7811u);
        const auto original = cookKey(*model, {}, true, true);
        model->vertices.front().nrm.z = std::bit_cast<float>(0x3e5e7812u);
        assert(cookKey(*model, {}, true, true).vertices != original.vertices);
    }

    // 1. Pure function of the geometry: copies, other flags, other processes.
    assert(keyLine(cookKey(fixture(), {}, true, true)) == keyLine(key));
    assert(cookSignature(fixture(), {}, true, true) == key.signature);
    assert(cookKey(fixture(), {}, false, true).signature != key.signature);
    assert(cookKey(fixture(), {}, false, true).vertices == key.vertices);
    assert(cookKeyDifference(cookKey(fixture(), {}, false, true), key) == "build options/staging flags");
    {
        auto moved = fixture();
        moved.vertices[17].pos.y += 0.25f;
        const auto other = cookKey(moved, {}, true, true);
        assert(other.signature != key.signature && other.indices == key.indices && other.layout == key.layout);
        assert(cookKeyDifference(other, key) == "vertices (position/normal/uv)");
        // Tangents are generated and may differ in the last bit between compilers: not in the key.
        auto tangent = fixture();
        tangent.vertices[3].tangent = {0.3f, 0.1f, 0.9f, -1.f};
        assert(cookKey(tangent, {}, true, true).signature == key.signature);
    }
    // Another process with another working directory and unrelated / AIVERSE_* environment.
    {
        const fs::path self = fs::absolute(argv[0]);
        const fs::path tmp = fs::temp_directory_path() / "aiverse-strata-cooked-test";
        fs::remove_all(tmp);
        fs::create_directories(tmp / "cwd");
        const std::string out = (tmp / "child.txt").string();
#ifdef _WIN32
        // cmd.exe: no single quotes and no VAR=x prefix; the line starts with cd, so cmd /c keeps its quotes.
        const std::string cmd = "cd /d \"" + (tmp / "cwd").string() + "\" && set \"AIVERSE_STRATA_COOK_OUT=/nonexistent\" && "
            "set \"AIVERSE_AUTOLOD=off\" && set \"AIVERSE_STRATA=on\" && set \"LANG=C\" && set \"HOME=/tmp\" && \"" +
            self.string() + "\" --key > \"" + out + "\"";
#else
        const std::string cmd = "cd '" + (tmp / "cwd").string() + "' && AIVERSE_STRATA_COOK_OUT=/nonexistent "
            "AIVERSE_AUTOLOD=off AIVERSE_STRATA=on LANG=C HOME=/tmp '" + self.string() + "' --key > '" + out + "'";
#endif
        assert(std::system(cmd.c_str()) == 0);
        std::string child = readFile(out);
        while (!child.empty() && (child.back() == '\n' || child.back() == '\r')) child.pop_back();
        std::printf("key in this process:  %s\nkey in child process: %s\n", keyLine(key).c_str(), child.c_str());
        assert(child == keyLine(key));
    }
    // Same key on every machine (Linux x86-64 and macOS arm64 hash the same IEEE words). Changes only
    // with kBuilderEpoch or the key layout: then update this value in the same commit.
    assert(key.signature == 0xc313b936f77adbcaull);
    // The cooked file name depends on the scene's source key only (no path, no process).
    assert(cookedFilename("strata/shell.gltf") == "strata-58d34339bcc391c4.stratack");

    // 2. Cook, then load: 0 rebuilt, N loaded, identical hierarchy.
    const fs::path dir = fs::temp_directory_path() / "aiverse-strata-cooked-test" / "cooked";
    fs::remove_all(dir);
    const char* sources[] = {"strata/a.gltf", "strata/b.gltf", "lod/c.gltf"};
    std::map<std::string, Model> models;
    for (const char* s : sources) models[s] = fixture();
    models["strata/b.gltf"].vertices[40].pos.y += 0.5f;   // three different sources
    models["lod/c.gltf"].vertices[90].pos.x += 0.02f;
    std::map<std::string, std::vector<uint32_t>> builtIndices;
    {
        SceneStaging cook;
        cook.setAllowPreparedRootLods(true);
        cook.setTolerateSourceSeamDefects(true);
        cook.setCookIo(folderIo(dir, true));
        for (const auto& [name, model] : models)
            if (!cook.stage(name, model)) {
                for (const auto& w : cook.warnings()) std::fprintf(stderr, "warning: %s\n", w.c_str());
                for (const auto& r : cook.cookRecords()) std::fprintf(stderr, "record %s: %s\n", r.key.c_str(), r.reason.c_str());
                assert(false);
            }
        assert(cook.stats().cookedWrittenSources == 3 && cook.stats().cookedLoadedSources == 0);
        assert(cook.stats().cookedMissingSources == 3);   // first cook: nothing to read yet
        for (const auto& r : cook.cookRecords()) {
            assert(r.status == CookRecord::Status::Missing && r.written && r.buildMs > 0);
            assert(r.reason == "not found: cooked/" + cookedFilename(r.key));
        }
        for (const auto& [name, model] : models) builtIndices[name] = cook.find(name)->primitives.at(0).geometry.indices;
    }
    {
        SceneStaging load;
        load.setAllowPreparedRootLods(true);
        load.setTolerateSourceSeamDefects(true);
        std::vector<std::string> log;
        auto io = folderIo(dir, false);
        io.cookedOnly = true;
        io.log = [&](const std::string& line) { log.push_back(line); };
        load.setCookIo(io);
        for (const auto& [name, model] : models) assert(load.stage(name, model));
        assert(load.stats().cookedLoadedSources == 3);
        assert(load.stats().cookedStaleSources == 0 && load.stats().cookedMissingSources == 0);
        assert(load.stats().buildMs == 0);
        uint32_t rebuilt = 0;
        for (const auto& r : load.cookRecords()) rebuilt += r.status != CookRecord::Status::Loaded;
        assert(rebuilt == 0);
        for (const auto& [name, model] : models) assert(load.find(name)->primitives.at(0).geometry.indices == builtIndices[name]);
        assert(log.size() == 3 && log[0].find(": loaded cooked/") != std::string::npos);
    }
    // Runtime never repairs a missing, stale or corrupt archive, even if
    // the underlying filesystem is writable.
    for (int mode=0; mode<4; ++mode) {
        SceneStaging runtime;
        runtime.setAllowPreparedRootLods(true);
        runtime.setTolerateSourceSeamDefects(true);
        auto io=folderIo(dir,false);
        io.cookedOnly=true;
        auto model=models.at("strata/a.gltf");
        if (mode==0) io.read={};
        if (mode==1) io.read=[](const auto&,std::string&){return false;};
        if (mode==2) io.read=[](const auto&,std::string& s){s="bad";return true;};
        if (mode==3) model.vertices[5].nrm={0,0.8f,0.6f};
        runtime.setCookIo(io);
        assert(!runtime.stage("strata/a.gltf",model));
        assert(!runtime.find("strata/a.gltf"));
        assert(runtime.stats().buildMs==0 && runtime.stats().cookedWrittenSources==0);
        assert(runtime.cookRecords().size()==1);
        assert(runtime.cookRecords()[0].status==(mode==3 ? CookRecord::Status::Stale :
            mode==2 ? CookRecord::Status::Rejected : CookRecord::Status::Missing));
    }
    // 3. A changed source is stale with the reason and the last build time; a refresh rewrites it.
    {
        auto changed = models;
        changed["strata/a.gltf"].vertices[5].nrm = {0, 0.8f, 0.6f};
        SceneStaging load;
        load.setAllowPreparedRootLods(true);
        load.setTolerateSourceSeamDefects(true);
        std::vector<std::string> log;
        auto io = folderIo(dir, true);   // refresh: write what is built
        io.log = [&](const std::string& line) { log.push_back(line); };
        load.setCookIo(io);
        for (const auto& [name, model] : changed) assert(load.stage(name, model));
        assert(load.stats().cookedLoadedSources == 2 && load.stats().cookedStaleSources == 1);
        assert(load.stats().cookedWrittenSources == 1);
        const CookRecord* stale = nullptr;
        for (const auto& r : load.cookRecords()) if (r.key == "strata/a.gltf") stale = &r;
        assert(stale && stale->status == CookRecord::Status::Stale && stale->written);
        assert(stale->reason == "changed vertices (position/normal/uv)");
        assert(stale->previousBuildMs > 0);
        bool announced = false;
        for (const auto& line : log) announced |= line.find("stale: changed vertices") != std::string::npos &&
                                                  line.find("rebuilding (~") != std::string::npos;
        assert(announced);
        SceneStaging again;
        again.setAllowPreparedRootLods(true);
        again.setTolerateSourceSeamDefects(true);
        again.setCookIo(folderIo(dir, false));
        for (const auto& [name, model] : changed) assert(again.stage(name, model));
        assert(again.stats().cookedLoadedSources == 3 && again.stats().buildMs == 0);
    }
    // 4. Corrupt / foreign / old-version files are rejected with a reason, never used.
    {
        const auto path = dir / cookedFilename("strata/b.gltf");
        const std::string good = readFile(path);
        ModelAsset out;
        std::string why;
        CookReject reject = CookReject::None;
        const auto bkey = cookKey(models["strata/b.gltf"], {}, true, true);
        assert(decodeCookedAsset(good, bkey, out, &why, &reject) && reject == CookReject::None);
        assert(!decodeCookedAsset(good.substr(0, good.size() / 2), bkey, out, &why, &reject) && reject == CookReject::Corrupt);
        std::string other = good; other[8] = 9;   // format version 9
        assert(!decodeCookedAsset(other, bkey, out, &why, &reject) && reject == CookReject::Version);
        assert(why.find("version 9") != std::string::npos);
        assert(!decodeCookedAsset(std::string(64, 'x'), bkey, out, &why, &reject) && reject == CookReject::Format);
        // Format 1 (no key components): still loads when the signature matches.
        uint64_t tail=0;
        std::memcpy(&tail,good.data()+good.size()-16,8);
        const size_t start=good.size()-16-tail;
        std::string v1=good;
        v1.erase(start,tail+8);
        v1[8]=2;
        assert(decodeCookedAsset(v1,bkey,out,&why,&reject) && out.primitives[0].meshWords.empty());
        std::string bad=good;
        uint64_t spans=0;
        std::memcpy(&spans,bad.data()+start,8);
        const size_t words=start+16+8*spans;
        uint32_t triangles=0;
        std::memcpy(&triangles,bad.data()+words+4,4);
        bad.at(words+4*triangles)=char(255);
        assert(!decodeCookedAsset(bad,bkey,out,&why,&reject) && reject==CookReject::Corrupt);
        bad=good;
        bad.at(words+8)=65;
        assert(!decodeCookedAsset(bad,bkey,out,&why,&reject));
        bad=good;
        bad.at(words)^=1;
        assert(!decodeCookedAsset(bad,bkey,out,&why,&reject));
        const size_t header = 8 + 4 + 8, extra = 8 * 8 + 4 + 8;
        v1.erase(header, extra);
        const uint32_t one = 1; std::memcpy(&v1[8], &one, 4);
        CookFileInfo info;
        assert(decodeCookedAsset(v1, bkey, out, &why, &reject, &info) && info.version == 1 && !info.hasKey);
        assert(out.primitives.at(0).geometry.indices == builtIndices["strata/b.gltf"]);
        assert(!decodeCookedAsset(v1, key, out, &why, &reject) && reject == CookReject::Stale);
        assert(why.find("format 1") != std::string::npos);
        // Staging counts a rejected file and rebuilds.
        std::ofstream(path, std::ios::binary) << good.substr(0, 100);
        SceneStaging load;
        load.setAllowPreparedRootLods(true);
        load.setTolerateSourceSeamDefects(true);
        load.setCookIo(folderIo(dir, false));
        assert(load.stage("strata/b.gltf", models["strata/b.gltf"]));
        assert(load.stats().cookedRejectedSources == 1 && load.cookRecords().at(0).status == CookRecord::Status::Rejected);
    }
    // 5. The shared STRATA-only preparation: no generated LOD chain, prepared once.
    {
        auto m = fixture();
        prepareStrataOnlySource(m);
        assert(m.uploadPrepared && !m.batching.autoLod);
        assert(m.batching.geometryPoolPolicy == Model::Batching::GeometryPoolPolicy::AllowRigidLods);
    }
    fs::remove_all(fs::temp_directory_path() / "aiverse-strata-cooked-test");
    std::printf("strata_cooked: OK\n");
    return 0;
}
