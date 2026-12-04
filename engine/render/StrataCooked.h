#pragma once
// STRATA cooked assets: the complete ModelAsset (cluster hierarchy, bounds,
// indices, meshlets) built once at import/cook time and loaded at run time
// instead of running buildModelAsset() on every load. Like Nanite's cooked
// data: the expensive simplification never runs on the player's device.
//
// A cooked file is bound to the exact prepared source geometry by a key over
// the model's vertices, indices, primitive layout, the build options, the
// staging flags and the builder version. Nothing in the key depends on a
// path, a pointer, the process or the environment: the same geometry gives
// the same key in every process (tests/render/strata_cooked.cpp). A stale or
// foreign file is rejected and the caller builds as before, so cooking can
// only make loads faster, never wrong.
// Version 3 adds GPU meshlet tables for every LOD. Older files use indexed ranges.
// Format version 2 also stores the key's components and the build time, so
// a rejected file says WHICH input changed (vertices, indices, options,
// builder version...) and roughly how long the rebuild takes.
// Does NOT own GPU resources, Renderer3D or scene state.
#include "StrataModelAdapter.h"
#include <cstdint>
#include <string>

namespace aiverse::render::strata {

// Components of the cook key. `signature` covers all of them (and is the
// same value format version 1 stored), the others say which input differs.
struct CookKey {
    uint64_t signature = 0;
    uint64_t builder = 0;     // builder/algorithm epoch
    uint64_t options = 0;     // BuildOptions + staging flags
    uint64_t layout = 0;      // counts, nodes, meshes, primitives
    uint64_t materials = 0;   // material alpha modes
    uint64_t indices = 0;     // index stream
    uint64_t vertices = 0;    // positions, normals, uvs
    uint64_t vertexCount = 0, indexCount = 0;
};

// Key of the source exactly as SceneStaging would build it.
CookKey cookKey(const Model& model, const BuildOptions& options,
                bool allowPreparedRootLods, bool tolerateSourceSeamDefects);
inline uint64_t cookSignature(const Model& model, const BuildOptions& options,
                              bool allowPreparedRootLods, bool tolerateSourceSeamDefects) {
    return cookKey(model, options, allowPreparedRootLods, tolerateSourceSeamDefects).signature;
}
// "vertices, indices" etc.: the components that differ (empty when equal).
std::string cookKeyDifference(const CookKey& expected, const CookKey& file);

// Cooked file name for a staging key (hashed, never a path fragment).
std::string cookedFilename(const std::string& sourceKey);

// Why a cooked file was not used.
enum class CookReject : uint8_t { None, Format, Version, Stale, Corrupt };
const char* cookRejectName(CookReject reason);
struct CookFileInfo {
    uint32_t version = 0;
    bool hasKey = false;   // version >= 2: key components recorded
    CookKey key{};
    float buildMs = 0;     // version >= 2: time the cook spent building
    uint64_t triangles = 0;
};

// Serialize to bytes / parse from bytes (bytes come from any FileReader,
// so packaged content inside an APK or .rpak works the same as a folder).
std::string encodeCookedAsset(const ModelAsset& asset, const CookKey& key, float buildMs = 0);
// Reads the header only (no geometry): version, recorded key, build time.
bool peekCookedAsset(const std::string& bytes, CookFileInfo& info, std::string* error = nullptr);
bool decodeCookedAsset(const std::string& bytes, const CookKey& key, ModelAsset& out,
                       std::string* error = nullptr, CookReject* reject = nullptr,
                       CookFileInfo* info = nullptr);
inline bool decodeCookedAsset(const std::string& bytes, uint64_t signature, ModelAsset& out,
                              std::string* error = nullptr) {
    CookKey key; key.signature = signature;
    return decodeCookedAsset(bytes, key, out, error);
}

// Atomic write (temp file + rename).
bool writeCookedAsset(const std::string& path, const ModelAsset& asset,
                      const CookKey& key, float buildMs = 0, std::string* error = nullptr);

} // namespace aiverse::render::strata
