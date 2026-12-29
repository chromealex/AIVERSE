// SHATTER D2: destruction assets. A destruction asset is data (JSON, format "aiverse.destruction" v1): levels of
// chunks (parents before children), bonds between chunks, per-chunk bounds, health and the model node that draws
// the chunk. The modeling library exports it (libraries/modeling/Destruction.cpp); the engine only parses and
// instantiates it, so engine/ never includes libraries/.
//
// {"format":"aiverse.destruction","version":1,"id":"crate","model":"models/crate.glb","material":0,
//  "interiorMaterial":"stone","chunks":[{"id":"crate","node":"crate","parent":-1,"anchored":true,"health":200,
//  "armor":0,"mass":12,"box":[x0,y0,z0,x1,y1,z1]}, ...],"bonds":[{"a":1,"b":2,"strength":120}, ...],
//  "runtimeFracture":{"pieces":8,"grid":12,"maxLevel":2,"minSize":0.25,"bondPerFace":4}}   (last key optional, D8)
//
// Numbers: chunk boxes are read through the deterministic decimal parser in the deterministic numeric mode (Json::fx)
// and as doubles in the float mode, so the same file gives the same simulation state on every machine of a mode.
//
// GPU-TWIN: exempt — I/O: parsing and instantiation run once per placed object.
#pragma once
#include "engine/data/Json.h"
#include "engine/data/fledge/RuleRows.h"
#include "engine/destruction/Destruction.h"
#include <optional>
#include <string>
#include <vector>

namespace nemi::destruction {

inline constexpr std::size_t kMaxAssetChunks = 4096;
inline constexpr std::size_t kMaxAssetBonds = 16384;

struct AssetChunk {
    std::string id, node;
    int parent = -1;  // index of an earlier chunk, -1 for a top-level chunk
    bool anchored = false;
    std::int64_t health = 100, armor = 0;
    world::Bounds box{};
    std::uint32_t mass = 1;  // load units (D3), 1..2^19
};
struct AssetBond {
    int a = 0, b = 0;
    std::int64_t strength = 1;
};
struct Asset {
    std::string id, model, interiorMaterial;
    std::uint32_t material = 0;
    std::vector<AssetChunk> chunks;
    std::vector<AssetBond> bonds;
    std::optional<RuntimeFracture> runtime;  // D5/D8: optional "runtimeFracture" object (split leaf chunks at runtime)
};

inline std::uint64_t assetKey(const std::string& id) {
    Hasher h;
    h.u64(0x4153534554534854ull);  // "ASSETSHT"
    for (unsigned char c : id) h.u32(c);
    const std::uint64_t k = h.value();
    return k ? k : 1;
}

// Validates everything (wreck_file.fdg); on failure returns false, writes a reason and leaves `out` untouched.
inline bool parseAsset(const Json& j, Asset& out, std::string* error = nullptr) {
    try {
        fledge::RuleRows in(j, fledge::RuleFile::Destruction);
        Asset a;
        in(a.id, a.model, a.interiorMaterial, a.material);
        in.list(a.chunks, [&](AssetChunk& c) { in(c.id, c.node, c.parent, c.anchored, c.health, c.armor, c.mass), in.real(c.box.min, c.box.max); });
        in.list(a.bonds, [&](AssetBond& b) { in(b.a, b.b, b.strength); });
        if (in.next()) {
            auto& f = a.runtime.emplace();
            in(f.pieces, f.grid, f.maxLevel, f.bondPerFace), in.real(f.minSize);
        }
        out = std::move(a);
        return true;
    } catch (const JsonError& e) {
        if (error) *error = e.what();
        return false;
    }
}

inline Json assetJson(const Asset& a) {
    fledge::RuleRow to;
    to(a.id)(a.model)(a.interiorMaterial)(a.material)(int64_t(a.chunks.size()));
    for (const auto& c : a.chunks) to(c.id)(c.node)(c.parent)(c.anchored)(c.health)(c.armor)(c.mass).real(c.box.min, c.box.max);
    to(int64_t(a.bonds.size()));
    for (const auto& b : a.bonds) to(b.a)(b.b)(b.strength);
    to(a.runtime.has_value());
    if (a.runtime) to(a.runtime->pieces)(a.runtime->grid)(a.runtime->maxLevel).real(a.runtime->minSize)(a.runtime->bondPerFace);
    return to.written(fledge::RuleFile::Destruction);
}

// Place one asset at `offset` (translation; chunk boxes are asset-local). Returns the Destructible entity and, when
// asked, the chunk entities in asset order. All or nothing: on any failure everything created is destroyed.
inline Entity instantiate(World& world, const Asset& asset, Vec3 offset, DebrisMode debris = DebrisMode::Gameplay,
                          std::vector<Entity>* chunksOut = nullptr) {
    const World& read = world;
    const Entity r = ensureRoot(world);
    const std::size_t budget = read.tryGetConst<Settings>(r)->maxChunks;
    if (asset.chunks.empty() || read.countExisting<Chunk>() + asset.chunks.size() > budget ||
        read.countExisting<fracture::Bond>() + asset.bonds.size() > fracture::kMaxBonds)
        return kNullEntity;
    std::vector<Entity> created;
    const Entity owner = createDestructible(world, {assetKey(asset.id), asset.material, debris});
    if (!owner.valid()) return kNullEntity;
    created.push_back(owner);
    if (asset.runtime) world.add<RuntimeFracture>(owner, *asset.runtime);
    std::vector<Entity> chunks;
    auto rollback = [&]() {
        for (auto it = created.rbegin(); it != created.rend(); ++it) world.destroy(*it);
        return kNullEntity;
    };
    for (const auto& c : asset.chunks) {
        if (c.parent >= static_cast<int>(chunks.size())) return rollback();
        const world::Bounds box{c.box.min + offset, c.box.max + offset};
        const Entity e = addChunk(world, owner, {c.parent < 0 ? kNullEntity : chunks[static_cast<std::size_t>(c.parent)],
                                                 c.health, c.armor, c.anchored, box, c.mass});
        if (!e.valid()) return rollback();
        chunks.push_back(e);
        created.push_back(e);
    }
    for (const auto& b : asset.bonds) {
        if (b.a < 0 || b.b < 0 || b.a >= static_cast<int>(chunks.size()) || b.b >= static_cast<int>(chunks.size()))
            return rollback();
        const Entity e = addBond(world, chunks[static_cast<std::size_t>(b.a)], chunks[static_cast<std::size_t>(b.b)],
                                 b.strength);
        if (!e.valid()) return rollback();
        created.push_back(e);
    }
    if (chunksOut) *chunksOut = std::move(chunks);
    return owner;
}

// World-wide SHATTER settings as JSON (MCP destruction_preview "settings", demos, tools):
// {"loadPaths", "sharedLoad", "bendingLoad", "debris": {"brittle", "scatter" m/s, "tumble" Q8, "topple" Q14, "splitOnDetach",
// "splitOnImpact" m/s, "maxBodies", "lifetime" ticks}}. Unknown keys are refused; values are range-checked.
inline bool applySettingsJson(World& world, const Json& j, std::string* error = nullptr) {
    const Entity r = ensureRoot(world);
    Settings s = *world.tryGetConst<Settings>(r);
    DebrisSettings d = *world.tryGetConst<DebrisSettings>(r);
    try {
        fledge::RuleRows in(j, fledge::RuleFile::DestructionSettings);
        in(s.loadPaths, s.sharedLoad, s.bendingLoad, d.brittle, d.splitOnDetach);
        in.part(256, d.scatter), in.part(256, d.splitOnImpact);
        in(d.tumble, d.topple, d.maxBodies, d.lifetime);
    } catch (const JsonError& e) {
        if (error) *error = e.what();
        return false;
    }
    world.get<Settings>(r) = s;
    world.get<DebrisSettings>(r) = d;
    world.get<Settings>(r).loadPending = true;
    return true;
}

}  // namespace nemi::destruction
