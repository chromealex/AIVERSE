// Trees of STRATA clusters, files of models that are ready to use and archives of pages (engine/fledge/strata_tree.fdg, strata_cook.fdg,
// strata_pages.fdg): random ones, with and without faults, and one number for all that comes out of them. The number was recorded with the C++
// that was there before. `strata_files CASES SEED` runs others, and then prints a line for every hundred.
#include "engine/render/StrataCooked.h"
#include "engine/render/StrataDiskPages.h"
#include "model_digest.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>

using namespace nemi::render;
using namespace nemi::render::strata;
using modeldigest::add;
using modeldigest::below;
using modeldigest::hash;
using modeldigest::state;
using modeldigest::unit;
namespace fs = std::filesystem;

static int refused = 0, taken = 0;
static uint32_t packed = 2166136261u; // bytes that zstd made: another version may give others

static void addText(const std::string& s) { add(int64_t(s.size())); add(s.data(), s.size()); }
template <class T> static void addAll(const std::vector<T>& list) {
    add(int64_t(list.size()));
    if (!list.empty()) add(list.data(), list.size() * sizeof(T));
}

static ModelVertex vertex() {
    ModelVertex v;
    const float size = below(8) ? 1.f : 1000.f;
    v.pos.x = unit() * size, v.pos.y = unit() * 0.1f, v.pos.z = unit() * size;
    v.nrm.x = below(4) ? unit() : 0.f, v.nrm.y = below(4) ? unit() : 0.f, v.nrm.z = below(4) ? unit() : 0.f;
    v.uv.x = unit(), v.uv.y = unit() * 3;
    v.tangent.x = below(4) ? unit() : 0.f, v.tangent.y = below(4) ? unit() : 0.f, v.tangent.z = below(4) ? unit() : -0.f;
    v.tangent.w = below(2) ? 1.f : -1.f;
    v.color = uint32_t(modeldigest::next());
    for (int k = 0; k < 4; ++k) v.joints[k] = uint8_t(below(256)), v.weights[k] = uint8_t(below(256));
    return v;
}

// A tree of clusters; the triangles of a parent are some of those of its children.
static Asset tree(int points, int levels) {
    Asset g;
    const int roots = 1 + below(3);
    for (int r = 0; r < roots; ++r) g.nodes.emplace_back(), g.roots.push_back(uint32_t(r));
    size_t from = 0;
    for (int l = 0; l < levels; ++l) {
        const size_t to = g.nodes.size();
        for (size_t i = from; i < to; ++i) {
            if (!below(3) || g.nodes.size() > 200) continue;
            const uint32_t children = 1 + uint32_t(below(5));
            g.nodes[i].firstChild = uint32_t(g.nodes.size());
            g.nodes[i].childCount = children;
            g.nodes.resize(g.nodes.size() + children);
        }
        from = to;
    }
    for (auto& n : g.nodes) {
        const int triangles = 1 + below(below(5) ? 20 : 300), near = below(points), width = 1 + below(below(2) ? 30 : 400);
        n.firstIndex = uint32_t(g.indices.size());
        n.indexCount = uint32_t(triangles * 3);
        n.materialGroup = uint32_t(below(3));
        n.geometricError = float(below(1000)) * 0.001f;
        n.resident = true;
        for (int k = 0; k < triangles * 3; ++k) g.indices.push_back(uint32_t((near + below(width)) % points));
        ClusterBounds b;
        for (int k = 0; k < 3; ++k) b.min[k] = unit(), b.max[k] = b.min[k] + float(below(100)) * 0.01f;
        g.bounds.push_back(b);
        if (!n.childCount) {
            Meshlet m;
            m.vertexOffset = uint32_t(g.meshletVertices.size()), m.vertexCount = uint32_t(below(5)), m.node = uint32_t(&n - g.nodes.data());
            m.triangleOffset = uint32_t(g.meshletTriangles.size()), m.triangleCount = uint32_t(below(5));
            for (uint32_t k = 0; k < m.vertexCount; ++k) g.meshletVertices.push_back(uint32_t(below(points)));
            for (uint32_t k = 0; k < m.triangleCount * 3; ++k) g.meshletTriangles.push_back(uint8_t(below(5)));
            g.meshlets.push_back(m);
        }
    }
    g.seamCertified = below(4) > 0;
    g.seamRejectedParents = uint32_t(below(4));
    if (!below(5)) g.archivedIndexCount = uint32_t(below(1000));
    return g;
}

static void spoil(Asset& g) {
    auto& n = g.nodes[size_t(below(int(g.nodes.size())))];
    const uint32_t strange = uint32_t(below(int(g.nodes.size()) + 2)) - 1u;
    switch (below(10)) {
    case 0: n.firstChild = strange; break;
    case 1: n.childCount = strange; break;
    case 2: n.indexCount = strange * 3 + uint32_t(!below(3)); break;
    case 3: n.geometricError = below(2) ? -1.f : INFINITY; break;
    case 4: g.roots.push_back(uint32_t(below(int(g.nodes.size()) + 1))); break;
    case 5: g.roots.pop_back(); break;
    case 6: n.resident = false; break;
    case 7: n.firstIndex = uint32_t(g.indices.size()) - uint32_t(below(4)); break;
    case 8: g.bounds[size_t(below(int(g.bounds.size())))].min[below(3)] = below(2) ? NAN : 5.f; break;
    default: g.nodes.emplace_back();
    }
}

static void cuts(const Asset& from) {
    Asset g = from;
    if (!below(3)) spoil(g);
    const bool good = validate(g.nodes, g.roots);
    add(int64_t(good));
    for (auto& n : g.nodes)
        if (!below(12)) n.resident = false;
    for (const uint32_t root : g.roots)
        if (below(20) && root < g.nodes.size()) g.nodes[root].resident = true;
    std::vector<float> errors;
    for (size_t i = 0; i < g.nodes.size(); ++i) errors.push_back(float(below(1000)) * 0.004f);
    if (!below(20)) errors[size_t(below(int(errors.size())))] = below(2) ? NAN : -1.f;
    SelectionInput in;
    in.errorPixels = errors.data();
    in.errorCount = uint32_t(errors.size()) + uint32_t(!below(30));
    in.thresholdPixels = float(below(200)) * 0.01f;
    if (!below(2)) in.maxVisibleNodes = uint32_t(below(60));
    in.topologyValidated = good && below(2);
    in.hysteresisFraction = below(2) ? 0.f : float(below(50)) * 0.01f;
    SelectionOutput out;
    std::vector<uint8_t> before;
    for (int again = 0; again < 2; ++again) {
        const bool done = select(g.nodes, g.roots, in, out);
        add(int64_t(done));
        if (!done) return;
        addAll(out.nodes);
        add(int64_t(out.missingRefinements));
        add(int64_t(out.budgetExceeded));
        addAll(out.refinedNodes);
        before = out.refinedNodes;
        in.previousRefined = before.empty() ? nullptr : before.data();
        in.previousRefinedCount = uint32_t(before.size());
        for (float& e : errors) e *= 0.8f + float(below(100)) * 0.004f;
    }
}

static Model model(int points) {
    Model m;
    for (int i = 0; i < points; ++i) m.vertices.push_back(vertex());
    const int corners = below(4) ? below(500) : 0;
    for (int i = 0; i < corners; ++i) m.indices.push_back(uint32_t(below(points)));
    m.materials.resize(size_t(below(4)));
    for (auto& mat : m.materials) mat.alpha = AlphaMode(below(3));
    m.meshes.resize(size_t(below(3)));
    for (auto& mesh : m.meshes) {
        mesh.primitives.resize(size_t(below(3)));
        for (auto& p : mesh.primitives) {
            p.firstIndex = uint32_t(below(100)), p.indexCount = uint32_t(below(100)), p.firstVertex = uint32_t(below(100)), p.vertexCount = uint32_t(below(100));
            p.material = below(4) - 1, p.morphTargets = below(3);
            p.jointPalette.resize(size_t(below(3)));
        }
    }
    m.nodes.resize(size_t(below(4)));
    for (auto& n : m.nodes) n.mesh = below(4) - 1;
    return m;
}

static void addKey(const CookKey& k) {
    for (const uint64_t v : {k.signature, k.builder, k.options, k.layout, k.materials, k.indices, k.vertices, k.vertexCount, k.indexCount}) add(int64_t(v));
}

static void addAsset(const ModelAsset& a) {
    add(int64_t(a.sourceSeamsCertified));
    add(int64_t(a.sharedGeometricBoundarySegments));
    for (const auto& s : a.skipped) add(int64_t(s.mesh)), add(int64_t(s.primitive)), addText(s.reason);
    for (const auto& p : a.primitives) {
        for (const uint32_t v : {p.mesh, p.primitive, p.material}) add(int64_t(v));
        const auto& g = p.geometry;
        for (const auto& n : g.nodes) {
            for (const uint32_t v : {n.firstChild, n.childCount, n.firstIndex, n.indexCount, n.materialGroup, uint32_t(n.resident)}) add(int64_t(v));
            add(n.geometricError);
        }
        addAll(g.bounds), addAll(g.roots), addAll(g.indices), addAll(g.meshlets), addAll(g.meshletVertices), addAll(g.meshletTriangles);
        for (const uint32_t v : {uint32_t(g.seamCertified), g.seamRejectedParents, g.archivedIndexCount}) add(int64_t(v));
        addAll(p.meshGroups), addAll(p.meshWords);
    }
}

static void decode(const std::string& bytes, const CookKey& key) {
    CookFileInfo seen, info;
    std::string error;
    const bool open = peekCookedAsset(bytes, seen, &error);
    add(int64_t(open));
    addText(open ? "" : error);
    ModelAsset out;
    CookReject reject;
    error.clear();
    const bool done = decodeCookedAsset(bytes, key, out, &error, &reject, &info);
    for (const CookFileInfo& i : {seen, info}) {
        add(int64_t(i.version)), add(int64_t(i.hasKey)), add(i.buildMs), add(int64_t(i.triangles));
        addKey(i.key);
    }
    add(int64_t(done));
    add(int64_t(reject));
    if (error == "STRATA cooked hierarchy is invalid") error = "invalid STRATA mesh table"; // which is found first for a cluster of over 2^31 indices is not checked
    if (done) addAsset(out), ++taken;
    else addText(error), ++refused;
}

static std::vector<Asset> parts;

static void cook(const Model& m, int points) {
    BuildOptions o;
    if (!below(3)) o.maxVertices = 32, o.targetRatio = 0.4f;
    const bool prepared = below(2), tolerant = below(2);
    const CookKey key = cookKey(m, o, prepared, tolerant);
    addKey(key);
    CookKey other = key;
    for (uint64_t* v : {&other.signature, &other.builder, &other.options, &other.layout, &other.materials, &other.indices, &other.vertices, &other.vertexCount, &other.indexCount})
        if (!below(4)) *v += 1 + uint64_t(below(3));
    addText(cookKeyDifference(key, other));
    addText(cookedFilename("model " + std::to_string(below(1000))));

    ModelAsset a;
    a.sourceSeamsCertified = below(2);
    a.sharedGeometricBoundarySegments = uint64_t(below(1000));
    const int left = below(3);
    for (int i = 0; i < left; ++i) {
        const uint32_t mesh = uint32_t(below(9)), place = uint32_t(below(9));
        a.skipped.push_back({mesh, place, std::string(size_t(below(12)), 'x')});
    }
    for (const Asset& g : parts) {
        ModelPrimitiveAsset p;
        p.mesh = uint32_t(below(9)), p.primitive = uint32_t(below(9)), p.material = uint32_t(below(9));
        p.geometry = g;
        a.primitives.push_back(std::move(p));
    }
    if (!below(8) && !a.primitives.empty()) spoil(a.primitives[size_t(below(int(a.primitives.size())))].geometry);
    std::string bytes;
    try {
        bytes = encodeCookedAsset(a, key, float(below(1000)));
    } catch (const std::exception& e) {
        addText(e.what());
        return;
    }
    addText(bytes);
    CookKey wanted = key;
    wanted.vertexCount = uint64_t(points); // the trees are not of this model
    decode(bytes, wanted);
    decode(bytes, other);
    for (int i = 0; i < 12; ++i) {
        std::string bad = bytes;
        const auto place = [&] { return size_t(below(int(bad.size()))); };
        switch (below(6)) {
        case 0: bad.resize(place()); break;
        case 1: { const size_t at = place(); bad.erase(at, size_t(1 + below(8))); break; }
        case 2: { const size_t at = place(), many = size_t(1 + below(8)); bad.insert(at, many, char(below(256))); break; }
        case 3: bad[size_t(below(int(std::min<size_t>(bad.size(), 180))))] = char(below(256)); break;
        case 4: { const size_t at = place(); bad[at] = char(uint8_t(bad[at]) ^ 1u << below(8)); break; }
        default: bad[8] = char(below(3)); // an older file
        }
        if (bad.size() >= 8 && below(3)) bad.replace(bad.size() - 8, 8, "STRATACK");
        decode(bad, wanted);
    }
}

static std::string fileBytes(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

static void open(const fs::path& path, const ModelAsset& a, bool same) {
    DiskIndexPages pages;
    std::string error;
    const size_t room = below(8) ? 4u << 20 : size_t(1 + below(30000));
    const bool good = pages.open(path.string(), a, room, 16, &error);
    if (same) add(int64_t(good));
    if (!good) {
        if (same) addText(error);
        ++refused;
        return;
    }
    ++taken;
    add(int64_t(pages.meshPages()));
    for (uint32_t p = 0; p < a.primitives.size(); ++p)
        for (uint32_t n = 0; n < a.primitives[p].geometry.nodes.size(); ++n) {
            MeshPage page;
            std::string why;
            const bool there = pages.readRoot(p, n, page, &why);
            if (same) add(int64_t(there)), addText(why);
            if (!there) continue;
            add(int64_t(pages.pageVertices(p, n)));
            if (same) addAll(page.vertices), addAll(page.indices);
        }
}

static void archives(const Model& m) {
    ModelAsset a;
    for (const Asset& g : parts) {
        ModelPrimitiveAsset p;
        p.mesh = uint32_t(below(9));
        p.geometry = g;
        a.primitives.push_back(std::move(p));
    }
    if (!below(10) && !a.primitives.empty()) spoil(a.primitives[0].geometry);
    addText(DiskIndexPages::archiveFilename("model " + std::to_string(below(1000))));
    MeshPage page;
    if (!a.primitives.empty()) {
        const auto& indices = a.primitives[0].geometry.indices;
        const bool good = buildMeshPage({indices.data(), std::min<size_t>(indices.size(), 300)}, {m.vertices.data(), m.vertices.size() / (below(9) ? 1 : 2)}, page);
        add(int64_t(good));
        if (good) addAll(page.vertices), addAll(page.indices);
    }
    const fs::path path = fs::temp_directory_path() / ("nemi_strata_files_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    for (int kind = 0; kind < 3; ++kind) {
        std::string error;
        Model bad;
        const Model* from = &m;
        if (!below(12)) {
            bad.vertices = m.vertices;
            if (below(2)) bad.vertices.resize(bad.vertices.size() / 2 + 1);
            else bad.vertices[size_t(below(int(bad.vertices.size())))].pos.y = NAN;
            from = &bad;
        }
        const std::span<const ModelVertex> vertices = kind ? std::span<const ModelVertex>(from->vertices) : std::span<const ModelVertex>();
        const bool written = DiskIndexPages::writeArchive(path.string(), a, &error, vertices, kind == 2 ? MeshPageCodec::Compact : MeshPageCodec::Raw);
        add(int64_t(written));
        if (!written) {
            addText(error);
            continue;
        }
        const std::string bytes = fileBytes(path);
        if (kind < 2) addText(bytes);
        else modeldigest::add(bytes.data(), bytes.size(), packed);
        open(path, a, true);
        for (int i = 0; i < 3; ++i) {
            std::string spoiled = bytes;
            const size_t at = size_t(below(int(below(2) ? spoiled.size() : std::min<size_t>(spoiled.size(), 300))));
            if (below(6)) spoiled[at] = char(uint8_t(spoiled[at]) ^ 1u << below(8));
            else if (below(2)) spoiled.resize(at);
            else spoiled += 'x';
            { std::ofstream(path, std::ios::binary).write(spoiled.data(), std::streamsize(spoiled.size())); }
            // where the bytes of zstd are decides what a fault does
            const uint32_t before = hash;
            open(path, a, kind < 2);
            if (kind == 2) hash = before;
        }
    }
    std::error_code ec;
    fs::remove(path, ec);
}

static double since(std::chrono::steady_clock::time_point from) {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
}

template <class F> static void timed(const char* name, F&& work) {
    double best = 1e9;
    for (int i = 0; i < 7; ++i) {
        const auto from = std::chrono::steady_clock::now();
        work();
        best = std::min(best, since(from));
    }
    std::printf("%-18s %8.3f ms\n", name, best);
}

// A tree as of a real model: 128 triangles for a cluster, each near the one before.
static void speed() {
    Model m;
    const int side = 700;
    for (int i = 0; i < side * side; ++i) {
        ModelVertex v = vertex();
        v.pos.x = float(i % side) * 0.1f, v.pos.z = float(i / side) * 0.1f, v.pos.y = std::sin(float(i % side) * 0.05f);
        v.nrm.x = v.pos.y * 0.1f, v.nrm.y = 1.f, v.nrm.z = 0.f, v.tangent.x = 1.f, v.tangent.y = -v.nrm.x, v.tangent.z = 0.f, v.color = 0xffffffffu;
        std::memset(v.joints, 0, 8);
        m.vertices.push_back(v);
    }
    ModelAsset a;
    a.primitives.resize(1);
    auto& g = a.primitives[0].geometry;
    const int leaves = (side - 1) / 8 * ((side - 1) / 8);
    for (int count = 1; count < leaves; count *= 4) {
        const uint32_t first = uint32_t(g.nodes.size());
        for (int i = 0; i < count; ++i) {
            ClusterNode n;
            n.firstChild = first + uint32_t(count + i * 4), n.childCount = 4;
            g.nodes.push_back(n);
        }
    }
    const uint32_t need = g.nodes.back().firstChild + 4;
    g.nodes.resize(need);
    g.roots = {0};
    for (size_t k = 0; k < g.nodes.size(); ++k) {
        auto& n = g.nodes[k];
        const int cell = int(k) % leaves, x = cell % ((side - 1) / 8) * 8, z = cell / ((side - 1) / 8) * 8;
        n.firstIndex = uint32_t(g.indices.size()), n.indexCount = 128 * 3, n.resident = true, n.geometricError = 0.1f;
        for (int t = 0; t < 64; ++t) {
            const uint32_t c = uint32_t((z + t / 8) * side + x + t % 8);
            for (const uint32_t v : {c, c + 1, c + side, c + 1, c + side + 1, c + side}) g.indices.push_back(v);
        }
        g.bounds.push_back({{0, 0, 0}, {1, 1, 1}});
    }
    m.indices = g.indices;
    std::printf("%zu clusters, %zu triangles, %zu vertices\n", g.nodes.size(), g.indices.size() / 3, m.vertices.size());
    CookKey key;
    timed("validate", [&] { add(int64_t(validate(g.nodes, g.roots))); });
    std::vector<float> errors(g.nodes.size());
    for (size_t i = 0; i < errors.size(); ++i) errors[i] = i * 4 < errors.size() ? 5.f : float(i % 100) * 0.02f;
    SelectionInput in;
    in.errorPixels = errors.data(), in.errorCount = uint32_t(errors.size()), in.topologyValidated = true;
    SelectionOutput out;
    timed("select", [&] { add(int64_t(select(g.nodes, g.roots, in, out))); });
    std::vector<uint8_t> before(errors.size(), 1);
    in.hysteresisFraction = 0.2f, in.previousRefined = before.data(), in.previousRefinedCount = uint32_t(before.size());
    timed("select, steady", [&] { add(int64_t(select(g.nodes, g.roots, in, out))); });
    std::printf("%zu shown\n", out.nodes.size());
    timed("cook key", [&] { key = cookKey(m, {}, true, false); });
    std::string bytes;
    timed("cook write", [&] { bytes = encodeCookedAsset(a, key, 1); });
    ModelAsset back;
    timed("cook read", [&] { add(int64_t(decodeCookedAsset(bytes, key, back))); });
    const std::string path = (fs::temp_directory_path() / "nemi_strata_files_speed").string();
    for (const MeshPageCodec codec : {MeshPageCodec::Raw, MeshPageCodec::Compact}) {
        const bool raw = codec == MeshPageCodec::Raw;
        const auto from = std::chrono::steady_clock::now();
        add(int64_t(DiskIndexPages::writeArchive(path, a, nullptr, m.vertices, codec)));
        std::printf("%-18s %8.3f ms\n", raw ? "archive, raw" : "archive, packed", since(from));
        timed(raw ? "open, raw" : "open, packed", [&] { DiskIndexPages p; add(int64_t(p.open(path, a))); });
        DiskIndexPages p;
        p.open(path, a);
        timed(raw ? "1000 pages, raw" : "1000 pages, packed", [&] {
            MeshPage page;
            for (uint32_t n = 0; n < 1000; ++n) add(int64_t(p.readRoot(0, n * 7 % uint32_t(g.nodes.size()), page)));
        });
    }
    std::error_code ec;
    fs::remove(path, ec);
}

int main(int argc, char** argv) {
    if (std::getenv("NEMI_TIME")) {
        speed();
        return 0;
    }
    const int cases = argc > 1 ? std::atoi(argv[1]) : 120;
    state = argc > 2 ? std::strtoull(argv[2], nullptr, 10) * 0x9e3779b97f4a7c15ull + 1 : 0x9e3779b97f4a7c15ull;
    for (int i = 0; i < cases; ++i) {
        const int points = 1 + below(below(3) ? 60 : 900);
        const Model m = model(points);
        parts.clear();
        const int count = below(12) ? 1 + below(3) : 0;
        for (int k = 0; k < count; ++k) { const int levels = below(5); parts.push_back(tree(points, levels)); }
        for (const Asset& g : parts) cuts(g);
        cook(m, points);
        archives(m);
        if (argc > 1 && i % (std::getenv("NEMI_LINES") ? 1 : 100) == 0) std::printf("%d %08x %08x\n", i + 1, hash, packed);
    }
    std::printf("%08x %d refused, %d taken\n", hash, refused, taken);
    if (argc > 1) return 0;
    return hash == 0x2ed1b271u ? 0 : 1;
}
