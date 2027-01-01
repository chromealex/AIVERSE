// TerraWeave Horizon static-world archive: portable little-endian, versioned,
// strictly bounded CPU bake bytes (engine/fledge/horizon_archive.fdg). The engine does not perform file I/O here.
// Native projects decide how to store and retrieve these blobs (pack/asset/CDN).
#pragma once
#include "engine/world/TerraWeaveHorizon.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::terraweave {

inline constexpr size_t kHorizonArchiveMaxBytes=20u*1024u*1024u;

// Deterministic configuration identity; authored terrain masks require an
// independently stable content hash (0 means purely procedural).
uint64_t horizonArchiveFingerprint(const TerrainSettings& terrain,const BiomeSettings& biomes,
        const HorizonSettings& settings,uint64_t authoredContentHash=0);

// Both throw std::invalid_argument.
std::vector<uint8_t> encodeHorizonArchive(const HorizonBake& bake,uint64_t fingerprint);
HorizonBake decodeHorizonArchive(std::span<const uint8_t> bytes,uint64_t expectedFingerprint);

} // namespace nemi::terraweave
