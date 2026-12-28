// Calls engine/fledge/strata_cook.fdg.
#include "StrataCooked.h"
#include "engine/fledge/Call.h"
#include <array>
#include <bit>
#include <cstdio>
#include <filesystem>
#include <stdexcept>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {

static_assert(sizeof(CookKey) == sizeof(StrataKey));
constexpr size_t kHead = 14, kPart = 27; // numbers of HEAD and PART in strata_cook.fdg

bool fail(std::string* e, const char* why) { if (e) *e = why; return false; }

fl_arr_u8 file(const std::string& bytes) {
    return {reinterpret_cast<uint8_t*>(const_cast<char*>(bytes.data())), int64_t(bytes.size())};
}
fl_arr_long list(const std::vector<int64_t>& from) { return {const_cast<int64_t*>(from.data()), int64_t(from.size())}; }
template <class T> fl_arr_u8 bytes(const std::vector<T>& from) {
    static_assert(std::is_trivially_copyable_v<T>);
    return {reinterpret_cast<uint8_t*>(const_cast<T*>(from.data())), int64_t(from.size() * sizeof(T))};
}
template <class T> fl_arr_int words(const std::vector<T>& from) {
    return {reinterpret_cast<int32_t*>(const_cast<T*>(from.data())), int64_t(from.size() * sizeof(T) / 4)};
}
fl_arr_f32 numbers(const std::vector<ClusterNode>& from) {
    return {reinterpret_cast<float*>(const_cast<ClusterNode*>(from.data())), int64_t(from.size() * 7)};
}
void add(std::string& to, const fl_arr_u8& piece) { to.append(reinterpret_cast<const char*>(piece.ptr), size_t(piece.len)); }

CookFileInfo infoOf(const int64_t (&about)[kHead]) {
    CookFileInfo info;
    info.version = uint32_t(about[1]);
    info.hasKey = about[2] != 0;
    info.key = std::bit_cast<CookKey>(*reinterpret_cast<const std::array<int64_t, 9>*>(about + 3));
    info.buildMs = std::bit_cast<float>(uint32_t(about[12]));
    info.triangles = uint64_t(about[13]);
    return info;
}

} // namespace

CookKey cookKey(const Model& model, const BuildOptions& o, bool allowPreparedRootLods, bool tolerate) {
    const std::vector<int64_t> options{o.maxVertices, o.maxTriangles, o.childrenPerNode, o.maxLevels, std::bit_cast<uint32_t>(o.targetRatio),
                                       std::bit_cast<uint32_t>(o.relativeError), allowPreparedRootLods, tolerate};
    std::vector<int64_t> layout{int64_t(model.vertices.size()), int64_t(model.indices.size()), int64_t(model.meshes.size()), int64_t(model.nodes.size())};
    for (const auto& n : model.nodes) layout.push_back(n.mesh);
    for (const auto& m : model.meshes) {
        layout.push_back(int64_t(m.primitives.size()));
        for (const auto& p : m.primitives)
            layout.insert(layout.end(), {p.firstIndex, p.indexCount, p.firstVertex, p.vertexCount, p.material, p.morphTargets, int64_t(p.jointPalette.size())});
    }
    std::vector<int64_t> looks;
    for (const auto& m : model.materials) looks.push_back(int64_t(m.alpha));
    const ThreadMemory memory;
    return std::bit_cast<CookKey>(nemi_fdg_cook_key(list(options), list(layout), list(looks), items(std::span(model.indices)),
                                                    {reinterpret_cast<uint32_t*>(const_cast<ModelVertex*>(model.vertices.data())),
                                                     int64_t(model.vertices.size() * sizeof(ModelVertex) / 4)}));
}

std::string cookKeyDifference(const CookKey& expected, const CookKey& found) {
    const ThreadMemory memory;
    return text(nemi_fdg_cook_difference(std::bit_cast<StrataKey>(expected), std::bit_cast<StrataKey>(found)));
}

const char* cookRejectName(CookReject r) {
    switch (r) {
    case CookReject::None: return "ok";
    case CookReject::Format: return "not a cooked file";
    case CookReject::Version: return "unsupported format version";
    case CookReject::Stale: return "stale";
    case CookReject::Corrupt: return "corrupt";
    }
    return "?";
}

std::string cookedFilename(const std::string& sourceKey) {
    const ThreadMemory memory;
    return text(nemi_fdg_strata_file(given(sourceKey), given("stratack")));
}

std::string encodeCookedAsset(const ModelAsset& asset, const CookKey& key, float buildMs) {
    std::vector<uint32_t> left;
    std::vector<std::string> reasons;
    for (const auto& s : asset.skipped) {
        left.insert(left.end(), {s.mesh, s.primitive});
        reasons.push_back(s.reason);
    }
    std::string out;
    {
        const ThreadMemory memory;
        add(out, nemi_fdg_cook_head(std::bit_cast<StrataKey>(key), buildMs, asset.sourceSeamsCertified, int64_t(asset.sharedGeometricBoundarySegments),
                                    view(left), GivenTexts(reasons), int32_t(asset.primitives.size())));
    }
    for (const auto& p : asset.primitives) {
        const auto& g = p.geometry;
        const std::vector<int64_t> about{p.mesh, p.primitive, p.material, g.seamCertified, g.seamRejectedParents, g.archivedIndexCount};
        const ThreadMemory memory;
        add(out, nemi_fdg_cook_part(list(about), words(g.nodes), bytes(g.bounds), bytes(g.roots), bytes(g.indices), bytes(g.meshlets),
                                    bytes(g.meshletVertices), bytes(g.meshletTriangles)));
    }
    const size_t start = out.size();
    for (const auto& p : asset.primitives) {
        const auto& g = p.geometry;
        const ThreadMemory memory;
        fl_arr_u8 piece{};
        if (nemi_fdg_cook_groups(words(g.nodes), numbers(g.nodes), view(g.roots), view(g.indices), &piece)) throw std::invalid_argument(nemi_fdg_error());
        add(out, piece);
    }
    const ThreadMemory memory;
    add(out, nemi_fdg_cook_tail(int64_t(out.size() - start)));
    return out;
}

bool peekCookedAsset(const std::string& from, CookFileInfo& info, std::string* error) {
    int64_t about[kHead]{};
    const ThreadMemory memory;
    const bool bad = from.size() > kMost || nemi_fdg_cook_open(file(from), {about, int64_t(kHead)});
    info = infoOf(about);
    return !bad || fail(error, from.size() > kMost ? "STRATA cooked asset is too large" : nemi_fdg_error());
}

bool decodeCookedAsset(const std::string& from, const CookKey& key, ModelAsset& out, std::string* error, CookReject* reject, CookFileInfo* infoOut) {
    if (reject) *reject = CookReject::None;
    int64_t about[kHead]{};
    const auto no = [&](CookReject why, const char* text) {
        if (reject) *reject = why;
        return fail(error, text);
    };
    if (from.size() > kMost) return no(CookReject::Format, "STRATA cooked asset is too large");
    const ThreadMemory memory;
    fl_arr_long found{};
    const bool bad = nemi_fdg_cook_read(file(from), std::bit_cast<StrataKey>(key), {about, int64_t(kHead)}, &found);
    if (infoOut) *infoOut = infoOf(about);
    if (bad) return no(CookReject(about[0]), nemi_fdg_error());

    const auto table = copiedAs<int64_t>(found);
    const int64_t* at = table.data() + 7;
    ModelAsset next;
    next.sourceSeamsCertified = table[0] != 0;
    next.sharedGeometricBoundarySegments = uint64_t(table[1]);
    for (int64_t i = 0; i < table[5]; ++i, at += 4)
        next.skipped.push_back({uint32_t(at[0]), uint32_t(at[1]), from.substr(size_t(at[3]), size_t(at[2]))});
    const auto fill = [&](auto& list, const int64_t* place) {
        list.resize(size_t(place[0]));
        if (place[0]) std::memcpy(static_cast<void*>(list.data()), from.data() + place[1], list.size() * sizeof(list[0]));
    };
    for (int64_t i = 0; i < table[3]; ++i, at += kPart) {
        ModelPrimitiveAsset p;
        p.mesh = uint32_t(at[0]);
        p.primitive = uint32_t(at[1]);
        p.material = uint32_t(at[2]);
        auto& g = p.geometry;
        g.seamCertified = at[3] != 0;
        g.seamRejectedParents = uint32_t(at[4]);
        g.archivedIndexCount = uint32_t(at[5]);
        fill(g.nodes, at + 6);
        for (size_t k = 0; k < g.nodes.size(); ++k) { // whether a cluster is in memory has 4 bytes in the file, any of which may be set
            uint32_t resident;
            std::memcpy(&resident, from.data() + at[7] + int64_t(k * 28 + 24), 4);
            g.nodes[k].resident = resident != 0;
        }
        fill(g.bounds, at + 8);
        fill(g.roots, at + 10);
        fill(g.indices, at + 12);
        fill(g.meshlets, at + 14);
        fill(g.meshletVertices, at + 16);
        fill(g.meshletTriangles, at + 18);
        fill(p.meshGroups, at + 20);
        fill(p.meshWords, at + 22);
        if (g.bounds.size() != g.nodes.size() || !validate(g.nodes, g.roots)) return no(CookReject::Corrupt, "STRATA cooked hierarchy is invalid");
        next.primitives.push_back(std::move(p));
    }
    const char* ends[] = {nullptr, "invalid STRATA mesh table", "invalid STRATA mesh table length", "corrupt STRATA cooked asset"};
    if (table[2] == 1) return no(CookReject::Corrupt, ends[1]);
    if (table[4])
        for (const auto& p : next.primitives) {
            const auto& g = p.geometry;
            if (!nemi_fdg_cook_grouped(words(g.nodes), view(g.roots), view(g.indices), words(p.meshGroups), view(p.meshWords), int64_t(key.vertexCount)))
                return no(CookReject::Corrupt, ends[1]);
        }
    if (table[2]) return no(CookReject::Corrupt, ends[table[2]]);
    out = std::move(next);
    return true;
}

bool writeCookedAsset(const std::string& path, const ModelAsset& asset, const CookKey& key, float buildMs, std::string* error) {
    const std::string all = encodeCookedAsset(asset, key, buildMs);
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), ec);
    const std::string temp = path + ".tmp";
    FILE* f = std::fopen(temp.c_str(), "wb");
    if (!f) return fail(error, "cannot create STRATA cooked file");
    const bool wrote = std::fwrite(all.data(), 1, all.size(), f) == all.size();
    if (std::fclose(f) != 0 || !wrote) { std::filesystem::remove(temp, ec); return fail(error, "cannot write STRATA cooked file"); }
    std::filesystem::rename(temp, path, ec);
    if (ec) { std::filesystem::remove(temp, ec); return fail(error, "cannot publish STRATA cooked file"); }
    return true;
}

} // namespace nemi::render::strata
