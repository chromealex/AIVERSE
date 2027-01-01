// The C++ side of engine/fledge/horizon_archive.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveHorizonArchive.h"
#include <stdexcept>
#include <utility>

namespace nemi::terraweave {
using fledge::detail::items;
using fledge::detail::ThreadMemory;

static_assert(sizeof(HorizonTerrainVertex) == sizeof(FarPoint) && offsetof(HorizonTerrainVertex, slopeXPermille) == offsetof(FarPoint, slope_x));
static_assert(sizeof(HorizonCluster) == sizeof(HorizonCard) && offsetof(HorizonCluster, coverage) == offsetof(HorizonCard, cover));
static_assert(sizeof(RectCm) == sizeof(FarBox) && offsetof(RectCm, maxX) == offsetof(FarBox, x1) && offsetof(RectCm, minZ) == offsetof(FarBox, z0));
static_assert(sizeof(HorizonBake::NearSeamSample) == sizeof(FarSeam) && offsetof(HorizonBake::NearSeamSample, nearNormalValid) == offsetof(FarSeam, sloped));

static void done(int32_t failed) {
    if (failed) throw std::invalid_argument(nemi_fdg_error());
}

uint64_t horizonArchiveFingerprint(const TerrainSettings& t, const BiomeSettings& b, const HorizonSettings& s, uint64_t content) {
    const uint32_t numbers[] = {uint32_t(t.baseHeightCm), uint32_t(t.reliefCm), uint32_t(t.basePeriodCm), uint32_t(t.octaves)};
    const uint32_t air[] = {uint32_t(b.seaLevelCm), uint32_t(b.baseTemperature), uint32_t(b.baseHumidity), uint32_t(b.climatePeriodCm),
        uint32_t(b.variation), uint32_t(b.lapsePer100m), uint32_t(s.middleTileCm), s.middleTilesPerSide, uint32_t(s.distantTileCm),
        s.distantTilesPerSide, uint32_t(s.closeForestEndCm), uint32_t(s.middleForestEndCm), uint32_t(s.terrainBeginCm), uint32_t(s.terrainSkirtDepthCm),
        s.terrainGridSnapSteps, uint32_t(s.innerTerrainLipCm), s.maxNearClipTriangles, s.maxNearWeldSlopePermille, s.nearSeamNormalBlendPercent,
        s.terrainResolution, s.atlasTilePixels, uint32_t(s.canopyHeightCm), s.crownDetail, s.orientationViews, uint32_t(s.nearBlendCm),
        uint32_t(s.tierBlendCm), s.distantTerrain ? 1u : 0u};
    std::vector<int64_t> words{int64_t(t.seed)};
    words.insert(words.end(), std::begin(numbers), std::end(numbers));
    words.push_back(int64_t(b.seed));
    words.insert(words.end(), std::begin(air), std::end(air));
    words.push_back(int64_t(content));
    const ThreadMemory memory;
    return nemi_fdg_horizon_name(items(std::span(words)));
}

std::vector<uint8_t> encodeHorizonArchive(const HorizonBake& b, uint64_t fingerprint) {
    if (b.atlasWidth != b.atlasHeight || b.atlasWidth > 2048) throw std::invalid_argument("TerraWeave Horizon archive bounds");
    const ThreadMemory memory;
    const ArchiveFacts facts{.x = b.originXcm, .z = b.originZcm, .eye_x = b.cameraXcm, .eye_z = b.cameraZcm, .side = b.sideCm,
        .begin = b.terrainBeginCm, .skirt = b.terrainSkirtDepthCm, .lip = b.innerTerrainLipCm, .quads = int32_t(b.terrainResolution),
        .most_cut = int32_t(b.maxNearClipTriangles), .most_slope = int32_t(b.maxNearWeldSlopePermille), .blend = int32_t(b.nearSeamNormalBlendPercent),
        .picture = int32_t(b.atlasWidth), .points = int32_t(b.terrainVertices.size()), .cards = int32_t(b.clusters.size()),
        .owned = int32_t(b.nearOwnedQuads.size()), .boxes = int32_t(b.nearClipRects.size()), .seams = int32_t(b.nearSeamSamples.size()),
        .flat = b.nearWeldSlopeFallback};
    const int64_t size = nemi_fdg_horizon_size(facts);
    std::vector<uint8_t> out(size <= 20 * 1024 * 1024 ? size_t(size) : 0);
    bool wrote = false;
    done(nemi_fdg_horizon_write(facts, fingerprint, items(std::span(b.atlasRgba)), items(std::span(b.terrainVertices)), items(std::span(b.clusters)),
        items(std::span(b.nearOwnedQuads)), items(std::span(b.nearClipRects)), items(std::span(b.nearSeamSamples)), items(std::span(out)), &wrote));
    return out;
}

HorizonBake decodeHorizonArchive(std::span<const uint8_t> bytes, uint64_t expected) {
    const ThreadMemory memory;
    ArchiveFacts f{};
    done(nemi_fdg_horizon_open(items(bytes), expected, &f));
    HorizonBake b;
    b.originXcm = f.x;
    b.originZcm = f.z;
    b.cameraXcm = f.eye_x;
    b.cameraZcm = f.eye_z;
    b.sideCm = f.side;
    b.terrainBeginCm = f.begin;
    b.terrainSkirtDepthCm = f.skirt;
    b.innerTerrainLipCm = f.lip;
    b.terrainResolution = uint32_t(f.quads);
    b.maxNearClipTriangles = uint32_t(f.most_cut);
    b.maxNearWeldSlopePermille = uint32_t(f.most_slope);
    b.nearSeamNormalBlendPercent = uint32_t(f.blend);
    b.nearWeldSlopeFallback = f.flat;
    b.atlasWidth = b.atlasHeight = uint32_t(f.picture);
    b.atlasRgba.resize(size_t(f.picture) * size_t(f.picture) * 4);
    b.terrainVertices.resize(size_t(f.points));
    b.clusters.resize(size_t(f.cards));
    b.nearOwnedQuads.resize(size_t(f.owned));
    b.nearClipRects.resize(size_t(f.boxes));
    b.nearSeamSamples.resize(size_t(f.seams));
    bool read = false;
    done(nemi_fdg_horizon_read(items(bytes), f, items(std::span(b.atlasRgba)), items(std::span(b.terrainVertices)), items(std::span(b.clusters)),
        items(std::span(b.nearOwnedQuads)), items(std::span(b.nearClipRects)), items(std::span(b.nearSeamSamples)), &read));
    return b;
}
} // namespace nemi::terraweave
