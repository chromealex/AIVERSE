// TerraWeave Horizon HLOD: one coarse terrain mesh and a shared forest-cluster
// silhouette atlas covering several kilometres. CPU-only deterministic bake, drawn in engine/fledge/horizon.fdg.
// Forest cover is evaluated at coarse resolution, NOT one tree at a time.
#pragma once
#include "engine/world/fledge/Horizon.h"
#include "engine/world/TerraWeave.h"
#include "engine/world/TerraWeavePhenology.h"
#include "engine/world/VegetationOwnershipCatalog.h"
#include <memory>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <tuple>
#include <span>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct HorizonSettings {
    int32_t middleTileCm = 12800;       // one 128m forest cluster
    uint32_t middleTilesPerSide = 16;   // 2.0km across (ring 0.25..1km)
    int32_t distantTileCm = 51200;      // one 512m forest cluster
    uint32_t distantTilesPerSide = 24;  // 12.3km across (ring 1..6km)
    int32_t closeForestEndCm = 25000;  // individual tree renderer owns this
    int32_t middleForestEndCm = 100000;
    int32_t terrainBeginCm = 110000;   // no proxy terrain over near authored ground
    uint32_t terrainResolution = 48;   // 48x48 quads for all 12km
    uint32_t atlasTilePixels = 48;     // ~8MB with default region sizes
    int32_t canopyHeightCm = 1800;    // forest crown silhouette thickness
    uint32_t crownDetail = 2;         // 1..3 CPU-only crown silhouette quality
    uint32_t orientationViews = 1;    // 1 cheap shared, 2 orthogonal canopy projections
    uint32_t maxCachedRegions = 2;    // 0=disable, 1..4 recent CPU atlases
    uint32_t maxCachedGpuRegions = 1; // 0=disable, 1..3 additional GPU-resident regions
    uint32_t gpuCacheBudgetMiB = 32;  // hard LRU allowance for cached models, not active/staging
    uint32_t regionTransitionMs = 240; // crossfade between neighboring HLOD regions; 0=off
    int32_t regionHysteresisCm = 3200; // camera must pass cell edge by this margin
    int32_t nearBlendCm = 6000;       // masked silhouette fade-in before near trees end
    int32_t tierBlendCm = 16000;      // stochastic mid-to-far overlap around 1 km
    bool distantTerrain = true;       // opt-in manifest, disabled unless requested
    // Trailing to preserve older aggregate HorizonSettings initializers.
    int32_t terrainSkirtDepthCm = 1200; // 0=off, lower outer edge by 12m
    uint32_t terrainGridSnapSteps = 4; // 1..16 grid steps; stabilize distant mountain silhouettes
    int32_t innerTerrainLipCm = 40; // 0..200cm, modest seam lip around owned near-ground quads
    uint32_t maxNearClipTriangles = 2048; // 0=off, bounded extra triangles for partial near overlap
    uint32_t maxNearWeldSlopePermille = 2500; // 0=off; reject new wedge >2.5m/m rather than distort seam
    uint32_t nearSeamNormalBlendPercent = 65; // 0=original normals, 100=area-weighted welded normals
};

struct HorizonCluster {
    int64_t centerXcm = 0, centerZcm = 0;
    int32_t tileSizeCm = 0;
    int32_t bottomCm = 0, topCm = 0;
    uint32_t atlasX = 0, atlasY = 0; // first directional silhouette
    uint32_t atlasSideX = 0, atlasSideY = 0; // 90-degree silhouette if enabled
    uint32_t atlasSize = 0;
    uint8_t coverage = 0;             // 0..255, rasterized forest mask
};

struct HorizonTerrainVertex {
    int64_t xCm = 0, zCm = 0;
    int32_t heightCm = 0;
    uint32_t colorRgba = 0xffffffffu;
    // Slope sampled on the globally anchored vertex lattice. Identical
    // world coordinates have identical normals even at region borders.
    int32_t slopeXPermille = 0, slopeZPermille = 0;
};

// Optional immutable host-supplied landscape data. Passed as a borrowed pointer
// only for the duration of bakeHorizon; the async host owns a shared snapshot.
struct HorizonSurfaceSources {
    std::function<int32_t(int64_t, int64_t)> heightAtCm;
    std::function<Biome(int64_t, int64_t)> biomeAt;
    // Road, water, and building masks suppress individual crown samples.
    std::function<bool(int64_t, int64_t)> allowsCanopyAt;
    // Exact half-open world-centimetre rectangle, covered in its entirety
    // by already resident authored near-terrain geometry. If unset, the
    // backwards-compatible radial cutout is used instead.
    std::function<bool(int64_t, int64_t, int64_t, int64_t)> ownsNearTerrainRect;
    // Optional complete list of non-overlapping near-ground rectangles
    // intersecting the requested distant terrain footprint. Return false
    // for overflow to disable fine clipping for this bake safely.
    std::function<bool(RectCm,std::vector<RectCm>&)> collectNearTerrainRects;
    // Exact authored near-surface height in world centimetres; nullopt
    // means the point is not resident. Called on CPU during baking only.
    std::function<std::optional<int32_t>(int64_t,int64_t)>
        nearGroundHeightAtCm;
    // Optional high-precision immutable near surface query. Coordinates
    // carry 16 fractional bits per centimetre, preserving the true source
    // height and light gradient at the exact triangle clipping position.
    // Legacy native providers can omit this and retain whole-cm sampling.
    std::function<std::optional<int32_t>(int64_t,int64_t)>
        nearGroundHeightAtQ16Cm;
    // Optional neighbor-aware signed X/Z slopes in permille. Returns nullopt
    // when a tile is absent or a boundary is discontinuous. CPU bake only.
    std::function<std::optional<std::pair<int32_t,int32_t>>(int64_t,int64_t)>
        nearGroundContinuousSlopeAtQ16Cm;
    // Optional immutable seasonal appearance. CPU canopy sampling only;
    // ground height, authored biomes, near ownership and physics unchanged.
    CanopyPhenology phenology{};
    // Optional fixed world ownership, captured by the same immutable worker snapshot.
    std::shared_ptr<const VegetationOwnershipCatalog> vegetationOwnership;
};

// Exact CPU evaluation receipt for an ownership-aware bake. A fully
// visible tile is recorded even if deterministic scatter yields no canopy.
struct HorizonEvaluatedTile {
    int64_t x=0,z=0;
    int32_t sideCm=0;
    bool middle=false;
};
struct HorizonBake {
    uint64_t ownershipRevision=0;
    std::vector<HorizonEvaluatedTile> evaluatedOwnershipTiles;
    int64_t originXcm = 0, originZcm = 0; // subtract before casting to float
    int32_t sideCm = 0;
    uint32_t terrainResolution = 0;
    int32_t terrainBeginCm = 0;
    int64_t cameraXcm = 0, cameraZcm = 0;
    uint32_t atlasWidth = 0, atlasHeight = 0;
    std::vector<uint8_t> atlasRgba; // one atlas, shared by all forest cluster cards
    std::vector<HorizonTerrainVertex> terrainVertices;
    std::vector<HorizonCluster> clusters;
    // Trailing to preserve existing aggregate HorizonBake initializers.
    int32_t terrainSkirtDepthCm = 0;
    // One byte per coarse terrain cell; 1 means near terrain owns the
    // FULL quad and its two triangles must be omitted from distant ground.
    // Empty = legacy radial cutout mode, for procedural worlds.
    std::vector<uint8_t> nearOwnedQuads;
    int32_t innerTerrainLipCm = 0;
    // World-centimetre half-open near-ground rectangles; a shared immutable
    // snapshot of the exact resident tiles used by this bake (at most 1024).
    std::vector<RectCm> nearClipRects;
    uint32_t maxNearClipTriangles = 0; // 0=coarse legacy; cap on additional partial triangles
    // CPU-baked render-only seam samples. Q16 centimetres retain fractional
    // polygon intersection coordinates across archive roundtrips.
    struct NearSeamSample {
        int64_t xQ16cm=0,zQ16cm=0;
        int32_t nearHeightCm=0;
        // Render-only authored surface normal, sampled inside the same
        // immutable tile. Defaults keep legacy aggregate initializers valid.
        int32_t nearSlopeXPermille=0, nearSlopeZPermille=0;
        bool nearNormalValid=false;
    };
    std::vector<NearSeamSample> nearSeamSamples; // capped at 4096 unique points
    // CPU-only provenance; intentionally excluded from TWH8 serialization.
    size_t continuousNearNormalSamples=0;
    size_t localFallbackNearNormalSamples=0;
    bool nearNormalProvenanceAvailable=false; // CPU-only; absent from TWH8 archive
    uint32_t maxNearWeldSlopePermille = 0; // 0=disable steepness guard
    uint32_t nearSeamNormalBlendPercent = 0; // 0..100; render-only shading
    bool nearWeldSlopeFallback = false; // source heights not welded for excessive wedge
};

namespace horizon_detail {
inline uint32_t checkedSquareRootCeil(uint32_t count) {
    uint32_t x=1;
    while (uint64_t(x)*x<count) ++x;
    return x;
}
} // namespace horizon_detail

inline void validateHorizonSettings(const HorizonSettings& s) {
    if (s.middleTileCm<1000 || s.middleTileCm>200000 ||
        s.distantTileCm<s.middleTileCm || s.distantTileCm>400000 ||
        s.middleTilesPerSide<4 || s.middleTilesPerSide>32 ||
        s.distantTilesPerSide<4 || s.distantTilesPerSide>32 ||
        (s.middleTilesPerSide&1u) || (s.distantTilesPerSide&1u) ||
        s.closeForestEndCm<0 || s.middleForestEndCm<=s.closeForestEndCm ||
        s.terrainBeginCm<0 || s.terrainSkirtDepthCm<0 ||
        s.terrainSkirtDepthCm>5000 || s.atlasTilePixels<16 ||
        s.atlasTilePixels>64 || s.terrainResolution<8 ||
        s.terrainResolution>96 || s.canopyHeightCm<100 ||
        s.canopyHeightCm>10000 || s.crownDetail<1 || s.crownDetail>3 ||
        (s.orientationViews!=1 && s.orientationViews!=2) ||
        s.maxCachedRegions>4 || s.maxCachedGpuRegions>3 ||
        s.gpuCacheBudgetMiB<8 || s.gpuCacheBudgetMiB>96 ||
        s.regionTransitionMs>1000 ||
        s.terrainGridSnapSteps==0 || s.terrainGridSnapSteps>16 ||
        s.innerTerrainLipCm<0 || s.innerTerrainLipCm>200 ||
        s.maxNearClipTriangles>8192 ||
        s.maxNearWeldSlopePermille>8000 ||
        s.nearSeamNormalBlendPercent>100 ||
        s.regionHysteresisCm<0 ||
        s.regionHysteresisCm>=s.middleTileCm/2 ||
        s.nearBlendCm<0 || s.nearBlendCm>s.closeForestEndCm ||
        int64_t(s.nearBlendCm)>s.middleForestEndCm-s.closeForestEndCm ||
        s.tierBlendCm<0 ||
        int64_t(s.tierBlendCm)>s.middleForestEndCm-s.closeForestEndCm)
        throw std::invalid_argument("TerraWeave Horizon settings");
    const uint64_t tiles=(uint64_t(s.middleTilesPerSide)*s.middleTilesPerSide+
                          uint64_t(s.distantTilesPerSide)*s.distantTilesPerSide)*
                          s.orientationViews;
    const uint64_t side=uint64_t(horizon_detail::checkedSquareRootCeil(
        static_cast<uint32_t>(tiles)))*s.atlasTilePixels;
    if (side>2048 || side*side*4>16u*1024u*1024u)
        throw std::invalid_argument("TerraWeave Horizon atlas memory budget");
    if (int64_t(s.middleTileCm)*s.middleTilesPerSide/2 <
            s.middleForestEndCm-s.middleTileCm ||
        int64_t(s.distantTileCm)*s.distantTilesPerSide/2 <
            s.middleForestEndCm + s.distantTileCm)
        throw std::invalid_argument("TerraWeave Horizon rings do not cover ranges");
}

// Opt-in quality presets retain the same two-primitive render path,
// shared canopy atlas and game-independent generator. Callers may override
// individual settings after selecting a preset.
enum class HorizonQualityPreset : uint8_t {
    Minimal, Mobile, Balanced, High
};

inline HorizonSettings horizonSettingsForQuality(HorizonQualityPreset preset) {
    HorizonSettings settings;
    switch (preset) {
        case HorizonQualityPreset::Minimal:
            settings.atlasTilePixels=16;
            settings.terrainResolution=16;
            settings.terrainGridSnapSteps=1;
            settings.maxNearClipTriangles=0;
            settings.terrainSkirtDepthCm=0; // mobile-minimum eliminates outer skirt geometry
            settings.crownDetail=1;
            settings.maxCachedRegions=0;
            settings.maxCachedGpuRegions=0;
            settings.regionTransitionMs=0;
            settings.regionHysteresisCm=4800;
            break;
        case HorizonQualityPreset::Mobile:
            settings.atlasTilePixels=24;
            settings.terrainResolution=24;
            settings.terrainGridSnapSteps=2;
            settings.maxNearClipTriangles=512;
            settings.terrainSkirtDepthCm=600;
            settings.crownDetail=1;
            settings.maxCachedRegions=0;
            settings.maxCachedGpuRegions=0;
            settings.regionTransitionMs=0;
            settings.regionHysteresisCm=4000;
            break;
        case HorizonQualityPreset::Balanced:
            break;
        case HorizonQualityPreset::High:
            settings.atlasTilePixels=48;
            settings.terrainResolution=64;
            settings.crownDetail=3;
            settings.orientationViews=2;
            settings.maxNearClipTriangles=4096;
            settings.maxCachedRegions=2;
            settings.maxCachedGpuRegions=2;
            break;
        default:
            throw std::invalid_argument("TerraWeave Horizon quality preset");
    }
    validateHorizonSettings(settings);
    return settings;
}

// Worst-case resident atlas/mesh budget, independent of sampled biome and
// without claiming any particular GPU driver's measured draw-call count.
struct HorizonBudget {
    size_t atlasBytes = 0;
    size_t maxVertices = 0;
    size_t maxTriangles = 0;
    size_t maxForestClusters = 0;
};

inline HorizonBudget estimateHorizonBudget(const HorizonSettings& s) {
    validateHorizonSettings(s);
    const size_t clusters=size_t(s.middleTilesPerSide)*s.middleTilesPerSide+
                          size_t(s.distantTilesPerSide)*s.distantTilesPerSide;
    const size_t atlasSide=
        size_t(horizon_detail::checkedSquareRootCeil(
            static_cast<uint32_t>(clusters*s.orientationViews)))*
            s.atlasTilePixels;
    // Up to 512 near ownership seam segments, two new bottom vertices
    // and two triangles each. This is a conservative upper bound.
    const size_t innerEdges=s.innerTerrainLipCm>0 ? 512u:0u;
    const size_t clipTriangles=s.maxNearClipTriangles;
    const size_t terrainVertices=s.distantTerrain ?
        size_t(s.terrainResolution+1)*(s.terrainResolution+1) +
        (s.terrainSkirtDepthCm>0 ? size_t(4)*(s.terrainResolution+1):0) +
        innerEdges*2+clipTriangles*3 : 0;
    const size_t terrainTriangles=s.distantTerrain ?
        size_t(s.terrainResolution)*s.terrainResolution*2 +
        (s.terrainSkirtDepthCm>0 ? size_t(8)*s.terrainResolution:0) +
        innerEdges*2+clipTriangles : 0;
    // Two crossed cards per cluster, each with 4 vertices and 2 triangles.
    return {atlasSide*atlasSide*4,terrainVertices+clusters*8,
            terrainTriangles+clusters*4,clusters};
}

// Public, game-independent world-lattice coordinate contract. Other
// terrain producers and offline asset bakers can sample precisely the same
// far-grid coordinates without building a full HLOD forest atlas.
struct HorizonTerrainLattice {
    int64_t sideCm=0;
    int64_t startIndexX=0, startIndexZ=0;
    uint32_t resolution=0;
    void validate() const {
        if(sideCm<=0 || resolution==0 || resolution>96)
            throw std::invalid_argument("TerraWeave Horizon terrain lattice");
    }
    int64_t worldX(int64_t vertexIndex) const {
        validate();
        return detail::floorDiv(
            (startIndexX+vertexIndex)*sideCm,int64_t(resolution));
    }
    int64_t worldZ(int64_t vertexIndex) const {
        validate();
        return detail::floorDiv(
            (startIndexZ+vertexIndex)*sideCm,int64_t(resolution));
    }
    int64_t nominalStepCm() const {
        validate();
        return detail::floorDiv(sideCm,int64_t(resolution));
    }
};

inline HorizonTerrainLattice makeHorizonTerrainLattice(
        const HorizonSettings& s,int64_t cameraXcm,int64_t cameraZcm) {
    validateHorizonSettings(s);
    if(cameraXcm<-kWorldLimitCm || cameraXcm>kWorldLimitCm ||
       cameraZcm<-kWorldLimitCm || cameraZcm>kWorldLimitCm)
        throw std::out_of_range("TerraWeave Horizon lattice observer");
    const int64_t side=int64_t(s.distantTileCm)*s.distantTilesPerSide;
    const int64_t n=s.terrainResolution;
    const int64_t stride=s.terrainGridSnapSteps;
    const int64_t xStep=detail::floorDiv(cameraXcm*n,side);
    const int64_t zStep=detail::floorDiv(cameraZcm*n,side);
    // Round to the *nearest* world-grid anchor instead of always flooring.
    // This limits maximum camera-to-terrain-center offset to roughly half
    // the anchor interval, keeping adequate far-field coverage around view.
    return {side,
        detail::floorDiv(xStep+stride/2,stride)*stride-n/2,
        detail::floorDiv(zStep+stride/2,stride)*stride-n/2,
        s.terrainResolution};
}

// Each call is deterministic for a snapped camera region, with fixed memory
// bounds. Bake on a worker in production; upload prepared models via the RHI.
inline HorizonBake bakeHorizon(const TerrainSettings& terrain,
                              const BiomeSettings& biomes,
                              const HorizonSettings& s,
                              int64_t cameraXcm, int64_t cameraZcm,
                              const HorizonSurfaceSources* source = nullptr,
                              const HorizonBake* previous = nullptr,
                              std::span<const RectCm> edited = {}) {
    validateHorizonSettings(s);
    const CanopyPhenology phenology=source ? source->phenology : CanopyPhenology{};
    validateCanopyPhenology(phenology);
    if (cameraXcm < -kWorldLimitCm || cameraXcm > kWorldLimitCm ||
        cameraZcm < -kWorldLimitCm || cameraZcm > kWorldLimitCm)
        throw std::out_of_range("TerraWeave Horizon observer");
    HorizonBake out;
    if(source&&source->vegetationOwnership)out.ownershipRevision=source->vegetationOwnership->revision();
    out.cameraXcm=cameraXcm;out.cameraZcm=cameraZcm;
    out.terrainResolution=s.terrainResolution;
    out.terrainBeginCm=s.terrainBeginCm;
    // Every Horizon consumer shares the same signed world-lattice API.
    // Grid coordinates are absolute, independent of the chosen camera
    // region. Ghost neighbors use indices -1 and N+1.
    const auto lattice=makeHorizonTerrainLattice(s,cameraXcm,cameraZcm);
    const int64_t regionSide=lattice.sideCm;
    out.originXcm=lattice.worldX(0);
    out.originZcm=lattice.worldZ(0);
    out.sideCm=static_cast<int32_t>(regionSide);
    out.terrainSkirtDepthCm=s.terrainSkirtDepthCm;
    out.innerTerrainLipCm=s.innerTerrainLipCm;
    out.maxNearClipTriangles=s.maxNearClipTriangles;
    out.maxNearWeldSlopePermille=s.maxNearWeldSlopePermille;
    out.nearSeamNormalBlendPercent=s.nearSeamNormalBlendPercent;
    if (out.originXcm < -kWorldLimitCm+100 ||
        out.originZcm < -kWorldLimitCm+100 ||
        out.originXcm+out.sideCm>kWorldLimitCm-100 ||
        out.originZcm+out.sideCm>kWorldLimitCm-100)
        throw std::out_of_range("TerraWeave Horizon region extent");
    // One bounded query per CPU region. Exact authored coverage is kept
    // independently from the coarse full-quad mask, so partial resident
    // WorldScene tiles can clip rather than overlapping a full far quad.
    if(s.distantTerrain && s.maxNearClipTriangles && source &&
       source->ownsNearTerrainRect && source->collectNearTerrainRects) {
        const RectCm footprint{
            lattice.worldX(0),lattice.worldZ(0),
            lattice.worldX(s.terrainResolution),
            lattice.worldZ(s.terrainResolution)
        };
        std::vector<RectCm> rectangles;
        if(source->collectNearTerrainRects(footprint,rectangles) &&
           rectangles.size()<=1024) {
            bool valid=true;
            for(const RectCm& r:rectangles)
                if(r.minX>=r.maxX||r.minZ>=r.maxZ||
                   r.minX<footprint.minX||r.maxX>footprint.maxX||
                   r.minZ<footprint.minZ||r.maxZ>footprint.maxZ)
                    valid=false;
            if(!valid)throw std::invalid_argument(
                "TerraWeave Horizon near clip rectangle source");
            std::sort(rectangles.begin(),rectangles.end(),
                [](const RectCm& a,const RectCm& b) {
                    return std::tie(a.minZ,a.minX,a.maxZ,a.maxX) <
                           std::tie(b.minZ,b.minX,b.maxZ,b.maxX);
                });
            out.nearClipRects=std::move(rectangles);
        }
    }

    const uint32_t possible=s.middleTilesPerSide*s.middleTilesPerSide+
                            s.distantTilesPerSide*s.distantTilesPerSide;
    const uint32_t atlasSide=horizon_detail::checkedSquareRootCeil(
                                 possible*s.orientationViews)*s.atlasTilePixels;
    out.atlasWidth=atlasSide;out.atlasHeight=atlasSide;
    // Old bakes have no ownership provenance; conservatively rebuild all
    // canopy samples whenever an explicit partition is supplied.
    const bool compatible = previous && !edited.empty() &&
        (!source||!source->vegetationOwnership) &&
        previous->cameraXcm==cameraXcm && previous->cameraZcm==cameraZcm &&
        previous->originXcm==out.originXcm &&
        previous->originZcm==out.originZcm &&
        previous->sideCm==out.sideCm &&
        previous->atlasWidth==atlasSide &&
        previous->atlasHeight==atlasSide &&
        previous->atlasRgba.size()==size_t(atlasSide)*atlasSide*4 &&
        previous->terrainResolution==s.terrainResolution &&
        previous->terrainBeginCm==s.terrainBeginCm &&
        previous->terrainSkirtDepthCm==s.terrainSkirtDepthCm &&
        previous->innerTerrainLipCm==s.innerTerrainLipCm &&
        previous->maxNearClipTriangles==s.maxNearClipTriangles &&
        previous->maxNearWeldSlopePermille==s.maxNearWeldSlopePermille &&
        previous->nearSeamNormalBlendPercent==s.nearSeamNormalBlendPercent &&
        (source && source->ownsNearTerrainRect
            ? previous->nearOwnedQuads.size()==size_t(s.terrainResolution)*
                                              s.terrainResolution
            : previous->nearOwnedQuads.empty()) &&
        (!s.distantTerrain || previous->terrainVertices.size()==
          size_t(s.terrainResolution+1)*(s.terrainResolution+1));
    for (const RectCm& r : edited) {
        if (r.maxX<=r.minX || r.maxZ<=r.minZ ||
            r.minX<-kWorldLimitCm || r.maxX>kWorldLimitCm ||
            r.minZ<-kWorldLimitCm || r.maxZ>kWorldLimitCm)
            throw std::invalid_argument("TerraWeave Horizon edited region bounds");
    }
    if(compatible)out.atlasRgba=previous->atlasRgba;
    else out.atlasRgba.assign(size_t(atlasSide)*atlasSide*4,0);
    detail::checkTerrain(terrain);
    detail::checkBiomes(biomes);
    if(!(source&&source->heightAtCm)&&std::abs(int64_t(terrain.baseHeightCm))+terrain.reliefCm>kWorldLimitCm)
        throw std::out_of_range("TerraWeave Horizon sampled height extent");
    out.clusters.reserve(possible);
    fledge::bakeHorizonCards(out,terrain,biomes,s,source,compatible ? previous : nullptr,edited);
    if(s.distantTerrain) {
        const size_t n=s.terrainResolution;
        if(source && source->ownsNearTerrainRect) {
            if(compatible)out.nearOwnedQuads=previous->nearOwnedQuads;
            else out.nearOwnedQuads.resize(n*n,0);
        }
        if(compatible)out.terrainVertices=previous->terrainVertices;
        else out.terrainVertices.resize((n+1)*(n+1));
        fledge::bakeHorizonGround(out,terrain,biomes,s,source,compatible,edited);
    }
    return out;
}

} // namespace nemi::terraweave
