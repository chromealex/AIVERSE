// Typed, deterministic, game-independent scene manifest (format v1).
// The rules are in Fledge: engine/fledge/scene_manifest.fdg.
// Parsing happens off the simulation thread; ECS entity instantiation does not.
#pragma once
#include "engine/data/Json.h"
#include <algorithm>
#include <charconv>
#include <limits>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace nemi::scene {

struct SceneObjectAsset {
    uint64_t id = 0;        // Scene-local stable ID, independent of Entity allocator.
    uint64_t parent = 0;    // Zero means root; parent must be in the same SceneAsset.
    std::string prefab;     // Passed to host's game-independent spawner.
    Json properties = Json::object();
};

struct SceneAsset {
    static constexpr size_t kMaxObjects = 10000;
    static constexpr size_t kMaxDependencies = 512;
    static constexpr size_t kMaxKeyLength = 512;
    static constexpr size_t kMaxManifestBytes = 4 * 1024 * 1024;
    uint32_t version = 1;
    std::string id;
    std::vector<std::string> dependencies;
    std::vector<SceneObjectAsset> objects;

    // Reject unsafe and ambiguous paths. Always use logical asset keys
    // relative to the project content root (no OS-dependent normalization).
    static bool validKey(const std::string& key);

    // IDs are encoded as canonical unsigned decimal integers, not Fixed
    // numbers (Json::integer would silently truncate fractional input).
    static bool decodeId(const Json& node, uint64_t& out, bool allowZero = false);

    // Strict schema validation. Sorting normalizes both dependency and object
    // order for deterministic canonical instantiation independent of JSON order.
    static bool decode(const Json& data, SceneAsset& out, std::string* error = nullptr);
};

} // namespace nemi::scene
