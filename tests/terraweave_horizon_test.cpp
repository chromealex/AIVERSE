#include "engine/render/TerraWeaveHorizonModel.h"
#include "engine/world/VegetationOwnershipCatalog.h"
#include "engine/render/TerraWeaveHorizonScene.h"
#include "engine/world/TerraWeaveWorldHeightSource.h"
#include "engine/render/TerraWeaveHorizonClip.h"
#include <optional>
#include <utility>
#include <algorithm>
#include "AlwaysCheck.h"
#include <cstdint>
#include <stdexcept>
#include <set>
#include <vector>

using namespace nemi::terraweave;

int main() {
    {
        const VegetationOwnershipRect domain{-100,-100,100,100};
        std::vector<VegetationOwnershipGroup> groups{
            {1,{-100,-100,0,100},VegetationOwner::Forest},
            {2,{0,-100,100,100},VegetationOwner::Horizon}};
        const auto catalog=VegetationOwnershipCatalog::build(9,domain,groups);
        NEMI_TEST_CHECK(catalog&&catalog->current(9)&&!catalog->current(10));
        NEMI_TEST_CHECK(catalog->find(-1,0)&&catalog->find(-1,0)->owner==VegetationOwner::Forest);
        NEMI_TEST_CHECK(catalog->find(0,0)&&catalog->find(0,0)->owner==VegetationOwner::Horizon);
        NEMI_TEST_CHECK(!catalog->find(100,0));
        NEMI_TEST_CHECK(catalog->owns(VegetationOwner::Forest,-1,0));
        NEMI_TEST_CHECK(!catalog->owns(VegetationOwner::Forest,0,0));
        NEMI_TEST_CHECK(!catalog->owns(VegetationOwner::Forest,100,0));
        groups[1].area.minX=-1;
        NEMI_TEST_CHECK(!VegetationOwnershipCatalog::build(9,domain,groups));
        groups[1].area.minX=1;
        NEMI_TEST_CHECK(!VegetationOwnershipCatalog::build(9,domain,groups));
        groups[1].area.minX=0;groups[1].id=1;
        NEMI_TEST_CHECK(!VegetationOwnershipCatalog::build(9,domain,groups));
    }
    {
        const VegetationOwnershipRect domain{-200,-200,300,300};
        const std::vector<std::pair<int64_t,int64_t>> cells{{-1,-1},{0,-1},{-1,0}};
        auto partition=VegetationOwnershipCatalog::fromForestCells(2,domain,100,cells);
        NEMI_TEST_CHECK(partition&&partition->current(2));
        for(int64_t z=-200;z<300;z+=50)for(int64_t x=-200;x<300;x+=50){
            const bool near=(x>=-100&&x<100&&z>=-100&&z<0)||
                            (x>=-100&&x<0&&z>=0&&z<100);
            NEMI_TEST_CHECK(partition->owns(near?VegetationOwner::Forest:VegetationOwner::Horizon,x,z));
        }
        NEMI_TEST_CHECK(!partition->find(300,0));
        NEMI_TEST_CHECK(!VegetationOwnershipCatalog::fromForestCells(2,{0,0,300,300},100,cells));
        auto duplicate=cells;duplicate.push_back(cells.front());
        NEMI_TEST_CHECK(!VegetationOwnershipCatalog::fromForestCells(2,domain,100,duplicate));
    }
    TerrainSettings terrain;
    terrain.seed=1537;
    terrain.baseHeightCm=450;
    terrain.reliefCm=0;
    BiomeSettings climate;
    climate.baseHumidity=900;
    climate.variation=0;
    HorizonSettings settings;
    settings.middleTileCm=8000;
    settings.middleTilesPerSide=12;
    settings.distantTileCm=32000;
    settings.distantTilesPerSide=12;
    settings.closeForestEndCm=8000;
    settings.middleForestEndCm=30000;
    settings.terrainBeginCm=25000;
    settings.terrainResolution=12;
    settings.atlasTilePixels=16;
    settings.canopyHeightCm=1000;

    // The conservative budget includes authored near-ground clipping,
    // its inner lip and the terrain skirt in addition to the two crossed
    // forest cards per cluster. The old terrain+forest-only bound omitted
    // these optional triangles and rejected otherwise valid configurations.
    const auto expectedMaximumTriangles=[](const HorizonSettings& s,
                                           size_t clusters)->size_t {
        const size_t terrain=s.distantTerrain ?
            size_t(s.terrainResolution)*s.terrainResolution*2u +
            (s.terrainSkirtDepthCm>0 ? size_t(8)*s.terrainResolution : 0u) +
            (s.innerTerrainLipCm>0 ? 1024u : 0u) +
            s.maxNearClipTriangles : 0u;
        return terrain+clusters*4u;
    };
    const auto budget=estimateHorizonBudget(settings);
    NEMI_TEST_CHECK(budget.atlasBytes<=16u*1024u*1024u);
    NEMI_TEST_CHECK(budget.maxTriangles==
           expectedMaximumTriangles(settings,budget.maxForestClusters));
    const HorizonSettings defaultSettings{};
    const auto defaults=estimateHorizonBudget(defaultSettings);
    NEMI_TEST_CHECK(defaults.atlasBytes<=8u*1024u*1024u);
    NEMI_TEST_CHECK(defaults.maxTriangles==
           expectedMaximumTriangles(defaultSettings,defaults.maxForestClusters));
    NEMI_TEST_CHECK(defaults.maxTriangles==11392u); // terrain + skirt + lip + clip + forest
    NEMI_TEST_CHECK(defaults.maxForestClusters==832);
    HorizonSettings dualDefault;
    dualDefault.orientationViews=2;
    const auto dualBudget=estimateHorizonBudget(dualDefault);
    NEMI_TEST_CHECK(dualBudget.atlasBytes<=16u*1024u*1024u);
    NEMI_TEST_CHECK(dualBudget.atlasBytes>defaults.atlasBytes);
    NEMI_TEST_CHECK(dualBudget.maxTriangles==defaults.maxTriangles);

    const auto bake=bakeHorizon(terrain,climate,settings,0,0);
    NEMI_TEST_CHECK(bake.atlasWidth==bake.atlasHeight);
    NEMI_TEST_CHECK(bake.atlasRgba.size()==size_t(bake.atlasWidth)*bake.atlasHeight*4);
    NEMI_TEST_CHECK(!bake.clusters.empty());
    {
        HorizonSurfaceSources owned;
        const VegetationOwnershipRect domain{-1000000,-1000000,1000000,1000000};
        const std::vector<VegetationOwnershipGroup> groups{{1,domain,VegetationOwner::Forest}};
        auto catalog=VegetationOwnershipCatalog::build(1,domain,groups);
        NEMI_TEST_CHECK(catalog);
        owned.vegetationOwnership=std::make_shared<const VegetationOwnershipCatalog>(*catalog);
        const auto filtered=bakeHorizon(terrain,climate,settings,0,0,&owned);
        NEMI_TEST_CHECK(filtered.clusters.empty());
        NEMI_TEST_CHECK(filtered.terrainVertices.size()==bake.terrainVertices.size());
        const std::vector<VegetationOwnershipGroup> far{{1,domain,VegetationOwner::Horizon}};
        auto farCatalog=VegetationOwnershipCatalog::build(2,domain,far);
        NEMI_TEST_CHECK(farCatalog);
        owned.vegetationOwnership=std::make_shared<const VegetationOwnershipCatalog>(*farCatalog);
        const auto restored=bakeHorizon(terrain,climate,settings,0,0,&owned);
        NEMI_TEST_CHECK(restored.atlasRgba==bake.atlasRgba);
    }
    NEMI_TEST_CHECK(bake.terrainVertices.size()==13*13);
    for(const auto& cluster:bake.clusters) {
        NEMI_TEST_CHECK(cluster.atlasX+cluster.atlasSize<=bake.atlasWidth);
        NEMI_TEST_CHECK(cluster.atlasY+cluster.atlasSize<=bake.atlasHeight);
        NEMI_TEST_CHECK(cluster.topCm>cluster.bottomCm);
        const int64_t dx=cluster.centerXcm, dz=cluster.centerZcm;
        const int64_t visibleStart=std::max<int32_t>(
            0,settings.closeForestEndCm-settings.nearBlendCm);
        NEMI_TEST_CHECK(dx*dx+dz*dz>=visibleStart*visibleStart);
    }
    uint32_t coverage=0;
    for(size_t i=3;i<bake.atlasRgba.size();i+=4)
        coverage+=bake.atlasRgba[i]>0;
    NEMI_TEST_CHECK(coverage>0);
    // Crowns must be shaped, not uniform solid columns/hedge stripes.
    std::set<uint32_t> leafColours;
    for(size_t i=0;i<bake.atlasRgba.size();i+=4) {
        if (bake.atlasRgba[i+3]>=128) {
            const uint32_t color=uint32_t(bake.atlasRgba[i]) |
                (uint32_t(bake.atlasRgba[i+1])<<8) |
                (uint32_t(bake.atlasRgba[i+2])<<16);
            leafColours.insert(color);
        }
    }
    NEMI_TEST_CHECK(leafColours.size()>25);
    NEMI_TEST_CHECK(horizon_detail::smoothCoverage(50,100,200)==0);
    NEMI_TEST_CHECK(horizon_detail::smoothCoverage(200,100,200)==255);
    NEMI_TEST_CHECK(horizon_detail::smoothCoverage(150,100,200)>110);
    NEMI_TEST_CHECK(horizon_detail::smoothCoverage(150,100,200)<145);
    const auto repeat=bakeHorizon(terrain,climate,settings,0,0);
    NEMI_TEST_CHECK(bake.atlasRgba==repeat.atlasRgba);
    NEMI_TEST_CHECK(bake.clusters.size()==repeat.clusters.size());
    for(size_t i=0;i<bake.clusters.size();++i) {
        const auto&a=bake.clusters[i],&b=repeat.clusters[i];
        NEMI_TEST_CHECK(a.centerXcm==b.centerXcm);
        NEMI_TEST_CHECK(a.centerZcm==b.centerZcm);
        NEMI_TEST_CHECK(a.atlasX==b.atlasX&&a.atlasY==b.atlasY);
        NEMI_TEST_CHECK(a.bottomCm==b.bottomCm&&a.topCm==b.topCm);
    }

    auto model=makeHorizonModel(bake);
    NEMI_TEST_CHECK(model);
    NEMI_TEST_CHECK(model->nodes.size()==1);
    NEMI_TEST_CHECK(model->meshes.size()==1);
    NEMI_TEST_CHECK(model->materials.size()==2);
    NEMI_TEST_CHECK(model->images.size()==1);
    NEMI_TEST_CHECK(model->images[0].rgba==bake.atlasRgba);
    NEMI_TEST_CHECK(!model->images[0].preserveAlphaCoverage); // dynamic patching needs automatic mips
    NEMI_TEST_CHECK(model->materials[1].alpha==nemi::render::AlphaMode::Mask);
    NEMI_TEST_CHECK(model->meshes[0].primitives.size()==2);
    // The terrain primitive may include an outer skirt, bounded inner
    // seam lip, or clipped near-ground triangles; the historical
    // (n+1)^2 + 8*clusters + 8 bound ignored those valid vertices.
    // Verify actual forest layout and the configured conservative
    // whole-model budget instead of assuming no terrain additions.
    const auto& groundPart=model->meshes[0].primitives.front();
    const auto& canopyPart=model->meshes[0].primitives.back();
    NEMI_TEST_CHECK(groundPart.material==0);
    NEMI_TEST_CHECK(canopyPart.material==1);
    NEMI_TEST_CHECK(groundPart.firstVertex==0);
    NEMI_TEST_CHECK(canopyPart.firstVertex==groundPart.vertexCount);
    NEMI_TEST_CHECK(canopyPart.vertexCount==bake.clusters.size()*8u);
    NEMI_TEST_CHECK(model->vertices.size()==
           size_t(canopyPart.firstVertex)+canopyPart.vertexCount);
    NEMI_TEST_CHECK(model->vertices.size()>=
           bake.terrainVertices.size()+bake.clusters.size()*8u);
    NEMI_TEST_CHECK(model->vertices.size()<=budget.maxVertices);
    for(const auto& p:model->meshes[0].primitives) {
        NEMI_TEST_CHECK(p.indexCount>0);
        NEMI_TEST_CHECK(p.indexCount%3==0);
        NEMI_TEST_CHECK(p.firstIndex+p.indexCount<=model->indices.size());
        for(uint32_t j=p.firstIndex;j<p.firstIndex+p.indexCount;++j)
            NEMI_TEST_CHECK(model->indices[j]<model->vertices.size());
    }
    NEMI_TEST_CHECK(model->meshes[0].primitives[1].indexCount ==
           bake.clusters.size()*12u); // two crossed cards per cluster
    NEMI_TEST_CHECK(!model->batching.autoLod);

    // Quality tier: two distinct 90-degree atlas captures, same mesh
    // and triangle counts, still one model / one atlas / two materials.
    HorizonSettings dualSettings=settings;
    dualSettings.orientationViews=2;
    const auto sideBake=bakeHorizon(terrain,climate,dualSettings,0,0);
    NEMI_TEST_CHECK(sideBake.clusters.size()==bake.clusters.size());
    NEMI_TEST_CHECK(sideBake.atlasWidth>bake.atlasWidth);
    NEMI_TEST_CHECK(sideBake.atlasRgba!=bake.atlasRgba);
    for (const auto& cluster:sideBake.clusters) {
        NEMI_TEST_CHECK(cluster.atlasX!=cluster.atlasSideX ||
               cluster.atlasY!=cluster.atlasSideY);
        NEMI_TEST_CHECK(cluster.atlasSideX+cluster.atlasSize<=sideBake.atlasWidth);
        NEMI_TEST_CHECK(cluster.atlasSideY+cluster.atlasSize<=sideBake.atlasHeight);
    }
    const auto sideModel=makeHorizonModel(sideBake);
    NEMI_TEST_CHECK(sideModel->meshes[0].primitives.size()==
           model->meshes[0].primitives.size());
    NEMI_TEST_CHECK(sideModel->vertices.size()==model->vertices.size());
    NEMI_TEST_CHECK(sideModel->indices==model->indices);
    NEMI_TEST_CHECK(sideModel->images.size()==1);
    NEMI_TEST_CHECK(sideModel->materials.size()==2);
    const auto& forestPart=sideModel->meshes[0].primitives.back();
    NEMI_TEST_CHECK(forestPart.vertexCount>=8);
    const auto& nearUv=sideModel->vertices[forestPart.firstVertex].uv;
    const auto& sideUv=sideModel->vertices[forestPart.firstVertex+4].uv;
    NEMI_TEST_CHECK(nearUv.x!=sideUv.x || nearUv.y!=sideUv.y);


    bool rejected=false;
    auto bad=settings;
    bad.atlasTilePixels=128;
    try {validateHorizonSettings(bad);}
    catch(const std::invalid_argument&){rejected=true;}
    NEMI_TEST_CHECK(rejected);
    rejected=false;
    bad=settings;
    bad.crownDetail=0;
    try {validateHorizonSettings(bad);}
    catch(const std::invalid_argument&){rejected=true;}
    NEMI_TEST_CHECK(rejected);
    rejected=false;
    bad=settings;
    bad.tierBlendCm=settings.middleForestEndCm;
    try {validateHorizonSettings(bad);}
    catch(const std::invalid_argument&){rejected=true;}
    NEMI_TEST_CHECK(rejected);
    rejected=false;
    bad=settings;
    bad.orientationViews=3;
    try {validateHorizonSettings(bad);}
    catch(const std::invalid_argument&){rejected=true;}
    NEMI_TEST_CHECK(rejected);
    rejected=false;
    try{(void)bakeHorizon(terrain,climate,settings,INT64_MAX,0);}
    catch(const std::out_of_range&){rejected=true;}
    NEMI_TEST_CHECK(rejected);

    // Stage 22 regression: signed authored Q16 sampling and normals spanning
    // two resident tiles must agree with the same two-triangle collision
    // surface. Heights increase by 100 cm per 1000 cm along world X.
    constexpr int64_t q16=65536;
    AuthoredWorldHeightSnapshot neighborHeights(10); // 1000 cm per tile
    neighborHeights.setTile({0,0,0},AuthoredHeightTileCm{
        2,{0,100,0,100}});
    neighborHeights.setTile({1,0,0},AuthoredHeightTileCm{
        2,{100,200,100,200}});
    const auto continuous=neighborHeights.continuousSlopeQ16(
        1000*q16,500*q16);
    NEMI_TEST_CHECK(continuous.has_value());
    NEMI_TEST_CHECK(continuous->first==-100 && continuous->second==0);
    NEMI_TEST_CHECK(neighborHeights.sampleQ16(1000*q16,500*q16)==100);
    NEMI_TEST_CHECK(!neighborHeights.continuousSlopeQ16(1000*q16,500*q16,0));
    NEMI_TEST_CHECK(!neighborHeights.continuousSlopeQ16(1000*q16,500*q16,4097));
    NEMI_TEST_CHECK(!neighborHeights.continuousSlopeQ16(1000*q16,500*q16,200,101));

    AuthoredWorldHeightSnapshot missingNeighbor(10);
    missingNeighbor.setTile({0,0,0},AuthoredHeightTileCm{
        2,{0,100,0,100}});
    NEMI_TEST_CHECK(!missingNeighbor.continuousSlopeQ16(999*q16,500*q16));

    AuthoredWorldHeightSnapshot cliff(10);
    cliff.setTile({0,0,0},AuthoredHeightTileCm{
        2,{0,100,0,100}});
    cliff.setTile({1,0,0},AuthoredHeightTileCm{
        2,{500,600,500,600}});
    NEMI_TEST_CHECK(!cliff.continuousSlopeQ16(1000*q16,500*q16));

    // A negative tile boundary is not special: floor-div and Q16
    // interpolation must preserve the signed world coordinate convention.
    AuthoredWorldHeightSnapshot negativeNeighbor(10);
    negativeNeighbor.setTile({-1,0,0},AuthoredHeightTileCm{
        2,{-100,0,-100,0}});
    negativeNeighbor.setTile({0,0,0},AuthoredHeightTileCm{
        2,{0,100,0,100}});
    const auto negativeSlope=negativeNeighbor.continuousSlopeQ16(
        0,500*q16);
    NEMI_TEST_CHECK(negativeSlope.has_value());
    NEMI_TEST_CHECK(negativeSlope->first==-100 && negativeSlope->second==0);
    NEMI_TEST_CHECK(negativeNeighbor.sampleQ16(-500*q16,500*q16)==-50);
    NEMI_TEST_CHECK(negativeNeighbor.sampleQ16(-500*q16,500*q16)==
           negativeNeighbor.sample(-500,500));

    // TWH8 intentionally stores the normal values but not whether they
    // came from the neighbor stencil or tile-local fallback. Archive hits
    // must report unknown provenance rather than an observed zero.
    auto provenanceBake=bake;
    provenanceBake.nearNormalProvenanceAvailable=true;
    provenanceBake.continuousNearNormalSamples=3;
    provenanceBake.localFallbackNearNormalSamples=2;
    const uint64_t fingerprint=horizonArchiveFingerprint(
        terrain,climate,settings);
    const auto archiveBytes=encodeHorizonArchive(
        provenanceBake,fingerprint);
    const auto archiveRestored=decodeHorizonArchive(
        archiveBytes,fingerprint);
    NEMI_TEST_CHECK(!archiveRestored.nearNormalProvenanceAvailable);
    NEMI_TEST_CHECK(archiveRestored.continuousNearNormalSamples==0);
    NEMI_TEST_CHECK(archiveRestored.localFallbackNearNormalSamples==0);

    // Stage 23: clipped seam provenance is all-or-none. CPU-only fixture
    // carved inside a distant terrain quad; no live GPU device is required.
    auto clipped=bake;
    clipped.nearOwnedQuads.clear();
    clipped.maxNearClipTriangles=4096;
    clipped.maxNearWeldSlopePermille=2500;
    const auto& tl=bake.terrainVertices[0];
    const auto& tr=bake.terrainVertices[1];
    const auto& bl=bake.terrainVertices[bake.terrainResolution+1];
    const int64_t width=int64_t(tr.xCm)-tl.xCm;
    const int64_t depth=int64_t(bl.zCm)-tl.zCm;
    NEMI_TEST_CHECK(width>0 && depth>0);
    clipped.nearClipRects={RectCm{
        tl.xCm+width/3,tl.zCm+depth/3,
        tl.xCm+width*2/3,tl.zCm+depth*2/3}};
    const auto clipPlan=planHorizonNearGroundClipping(clipped);
    NEMI_TEST_CHECK(clipPlan.has_value() && !clipPlan->triangles.empty());

    HorizonSurfaceSources clippedSource;
    clippedSource.nearGroundHeightAtQ16Cm=[](
            int64_t,int64_t)->std::optional<int32_t> {
        return 450; // identical to the source's flat distant terrain
    };
    clippedSource.nearGroundContinuousSlopeAtQ16Cm=[](
            int64_t,int64_t)
            ->std::optional<std::pair<int32_t,int32_t>> {
        return std::pair<int32_t,int32_t>{-100,0};
    };
    auto continuousSeam=clipped;
    populateHorizonNearSeamSamples(continuousSeam,&clippedSource);
    NEMI_TEST_CHECK(!continuousSeam.nearSeamSamples.empty());
    NEMI_TEST_CHECK(continuousSeam.nearNormalProvenanceAvailable);
    NEMI_TEST_CHECK(continuousSeam.continuousNearNormalSamples==
           continuousSeam.nearSeamSamples.size());
    NEMI_TEST_CHECK(continuousSeam.localFallbackNearNormalSamples==0);

    // TWH8 stores the actual near-seam normal slopes, but intentionally
    // omits CPU-only provenance counters. Encode the *populated* seam rather
    // than a bake with no authored near boundary samples.
    const auto seamBytes=encodeHorizonArchive(continuousSeam,fingerprint);
    const auto seamRestored=decodeHorizonArchive(seamBytes,fingerprint);
    NEMI_TEST_CHECK(seamRestored.nearSeamSamples.size()==
           continuousSeam.nearSeamSamples.size());
    for(size_t i=0;i<continuousSeam.nearSeamSamples.size();++i) {
        const auto& src=continuousSeam.nearSeamSamples[i];
        const auto& dst=seamRestored.nearSeamSamples[i];
        NEMI_TEST_CHECK(dst.xQ16cm==src.xQ16cm);
        NEMI_TEST_CHECK(dst.zQ16cm==src.zQ16cm);
        NEMI_TEST_CHECK(dst.nearHeightCm==src.nearHeightCm);
        NEMI_TEST_CHECK(dst.nearNormalValid==src.nearNormalValid);
        NEMI_TEST_CHECK(dst.nearSlopeXPermille==src.nearSlopeXPermille);
        NEMI_TEST_CHECK(dst.nearSlopeZPermille==src.nearSlopeZPermille);
    }
    NEMI_TEST_CHECK(!seamRestored.nearNormalProvenanceAvailable);
    NEMI_TEST_CHECK(seamRestored.continuousNearNormalSamples==0);
    NEMI_TEST_CHECK(seamRestored.localFallbackNearNormalSamples==0);
    auto corruptSeamBytes=seamBytes;
    corruptSeamBytes.back()^=0x80;
    bool badSeamRejected=false;
    try { (void)decodeHorizonArchive(corruptSeamBytes,fingerprint); }
    catch(const std::invalid_argument&) { badSeamRejected=true; }
    NEMI_TEST_CHECK(badSeamRejected);
    badSeamRejected=false;
    try { (void)decodeHorizonArchive(seamBytes,fingerprint^1ULL); }
    catch(const std::invalid_argument&) { badSeamRejected=true; }
    NEMI_TEST_CHECK(badSeamRejected);

    auto localOnly=clippedSource;
    localOnly.nearGroundContinuousSlopeAtQ16Cm={};
    auto localSeam=clipped;
    populateHorizonNearSeamSamples(localSeam,&localOnly);
    NEMI_TEST_CHECK(localSeam.nearNormalProvenanceAvailable);
    NEMI_TEST_CHECK(localSeam.continuousNearNormalSamples==0);
    NEMI_TEST_CHECK(localSeam.localFallbackNearNormalSamples==
           localSeam.nearSeamSamples.size());

    // A missing second height sample must discard the previous valid
    // sample's diagnostic counts rather than claiming a partial weld.
    auto incompleteSource=clippedSource;
    int heightCalls=0;
    incompleteSource.nearGroundHeightAtQ16Cm=[&heightCalls](
            int64_t,int64_t)->std::optional<int32_t> {
        ++heightCalls;
        if(heightCalls==2)return std::nullopt;
        return 450;
    };
    auto incompleteSeam=clipped;
    populateHorizonNearSeamSamples(incompleteSeam,&incompleteSource);
    NEMI_TEST_CHECK(heightCalls>=2);
    NEMI_TEST_CHECK(incompleteSeam.nearSeamSamples.empty());
    NEMI_TEST_CHECK(!incompleteSeam.nearNormalProvenanceAvailable);
    NEMI_TEST_CHECK(incompleteSeam.continuousNearNormalSamples==0);
    NEMI_TEST_CHECK(incompleteSeam.localFallbackNearNormalSamples==0);

    // Reject a steep newly-welded wedge atomically. Its calculated
    // normals must not be counted as actually applied.
    auto steepSource=clippedSource;
    steepSource.nearGroundHeightAtQ16Cm=[](
            int64_t,int64_t)->std::optional<int32_t> {return 500000;};
    auto steepSeam=clipped;
    populateHorizonNearSeamSamples(steepSeam,&steepSource);
    NEMI_TEST_CHECK(steepSeam.nearWeldSlopeFallback);
    NEMI_TEST_CHECK(steepSeam.nearSeamSamples.empty());
    NEMI_TEST_CHECK(steepSeam.continuousNearNormalSamples==0);
    NEMI_TEST_CHECK(steepSeam.localFallbackNearNormalSamples==0);

    // Slope-guarded fallback remains serializable with no half-welded seam.
    const auto guardedBytes=encodeHorizonArchive(steepSeam,fingerprint);
    const auto guardedRestored=decodeHorizonArchive(guardedBytes,fingerprint);
    NEMI_TEST_CHECK(guardedRestored.nearWeldSlopeFallback);
    NEMI_TEST_CHECK(guardedRestored.nearSeamSamples.empty());

    // Full evaluated tile evidence includes empty tiles; partially
    // evaluated owner groups and incompatible revisions cannot qualify.
    {
        const VegetationOwnershipRect domain{-2000,0,2000,1000};
        const std::vector<VegetationOwnershipGroup> groups{
            {1,{-2000,0,0,1000},VegetationOwner::Horizon},
            {2,{0,0,2000,1000},VegetationOwner::Horizon}};
        auto ownership=VegetationOwnershipCatalog::build(3,domain,groups);
        NEMI_TEST_CHECK(ownership);
        HorizonSettings s;s.middleTileCm=1000;s.distantTileCm=2000;
        HorizonBake proof;proof.ownershipRevision=3;
        proof.evaluatedOwnershipTiles={{-2000,0,1000,true},{-1000,0,1000,true},{0,0,1000,true}};
        auto represented=horizonVsmEvaluatedGroups(*ownership,proof,s);
        NEMI_TEST_CHECK(represented&&represented->size()==1&&represented->front()==1);
        proof.evaluatedOwnershipTiles.push_back({1000,0,1000,true});
        represented=horizonVsmEvaluatedGroups(*ownership,proof,s);
        NEMI_TEST_CHECK(represented&&represented->size()==2);
        proof.ownershipRevision=4;
        NEMI_TEST_CHECK(!horizonVsmEvaluatedGroups(*ownership,proof,s));
        proof.ownershipRevision=3;
        proof.evaluatedOwnershipTiles.push_back(proof.evaluatedOwnershipTiles.front());
        NEMI_TEST_CHECK(!horizonVsmEvaluatedGroups(*ownership,proof,s));
    }
    // Potential far bounds include complete card width and wind margin.
    {
        const VegetationOwnershipRect domain{-200,-200,200,200};
        const std::vector<VegetationOwnershipGroup> groups{
            {1,{-200,-200,0,200},VegetationOwner::Forest},
            {2,{0,-200,200,200},VegetationOwner::Horizon}};
        auto ownership=VegetationOwnershipCatalog::build(5,domain,groups);
        NEMI_TEST_CHECK(ownership);
        auto coverage=HorizonVsmCoverage::fromOwnership(*ownership,7,-100,300,1000,1800,65);
        NEMI_TEST_CHECK(coverage&&coverage->cells.size()==1&&!coverage->complete);
        NEMI_TEST_CHECK(coverage->matchesOwnership(*ownership));
        auto invalid=*coverage;invalid.cells[0].id=1;
        NEMI_TEST_CHECK(!invalid.matchesOwnership(*ownership));
        invalid=*coverage;invalid.ownershipRevision=6;
        NEMI_TEST_CHECK(!invalid.matchesOwnership(*ownership));
        const auto& cell=coverage->cells.front();
        NEMI_TEST_CHECK(cell.id==2&&cell.loCm[0]<=-1065&&cell.hiCm[0]>=1265);
        NEMI_TEST_CHECK(cell.loCm[1]<=-415&&cell.hiCm[1]>=2665);
        NEMI_TEST_CHECK(!HorizonVsmCoverage::fromOwnership(*ownership,7,300,-100,1000,1800,65));
    }
    // Absolute centimetre coordinates stay exact across large origin shifts.
    {
        HorizonVsmCoverage coverage;coverage.sourceRevision=7;
        coverage.complete=coverage.disjointNearForest=true;
        coverage.cells={{1,{100000000,0,100000000},{100000100,100,100000100}},
                        {2,{100000200,0,100000200},{100000300,100,100000300}}};
        const std::array<int64_t,3> origin{100000000,0,100000000};
        const std::array<uint64_t,1> present{1};
        nemi::render::SunVsmEnvelopeBuilder proof;
        std::vector<nemi::render::SunVsmWorldBounds> omitted;
        NEMI_TEST_CHECK(coverage.plan(7,origin,present,proof,omitted)&&omitted.size()==1);
        NEMI_TEST_CHECK(omitted[0].lo.x<=2.f&&omitted[0].hi.x>=3.f);
        nemi::render::SunVsmEnvelopeBuilder transition;
        std::vector<nemi::render::SunVsmWorldBounds> fading;
        NEMI_TEST_CHECK(coverage.plan(7,origin,std::span<const uint64_t>{},transition,fading)&&fading.size()==2);
        NEMI_TEST_CHECK(coverage.containsResident(1,origin,{{0,0,0},{1,1,1}}));
        NEMI_TEST_CHECK(!coverage.containsResident(1,origin,{{0,0,0},{2,1,1}}));
        NEMI_TEST_CHECK(!coverage.containsResident(3,origin,{{0,0,0},{1,1,1}}));
        nemi::render::SunVsmEnvelopeBuilder stale;
        NEMI_TEST_CHECK(!coverage.plan(8,origin,present,stale,omitted));
        nemi::render::SunVsmEnvelopeBuilder far;
        NEMI_TEST_CHECK(!coverage.plan(7,{0,0,0},present,far,omitted));
        nemi::render::SunVsmEnvelopeBuilder foreign;
        const std::array<uint64_t,1> unknown{3};
        NEMI_TEST_CHECK(!coverage.plan(7,origin,unknown,foreign,omitted));
    }
    // Constructor should prepare a *bounded* async scheduler without requiring
    // an initialized graphics device. Actual GPU upload has a separate test.
    TerraWeaveHorizonScene scene(terrain,climate,settings);
    NEMI_TEST_CHECK(!scene.ready());
    NEMI_TEST_CHECK(!scene.lumaForestCastersEnabled()&&!scene.lumaForestCasterReady());
    nemi::render::SunVsmWorldBounds vsmBounds;
    NEMI_TEST_CHECK(!scene.sunVsmResidentCasterBounds({},vsmBounds));
    const auto lumaRevision=scene.lumaPresentationRevision();
    scene.configureLumaForestCasters(true);
    NEMI_TEST_CHECK(scene.lumaForestCastersEnabled()&&!scene.lumaForestCasterReady()&&scene.lumaPresentationRevision()!=lumaRevision);
    NEMI_TEST_CHECK(!scene.sunVsmResidentCasterBounds({},vsmBounds));
    const auto windRevision=scene.lumaPresentationRevision();
    scene.setPresentationTick(42);
    NEMI_TEST_CHECK(scene.lumaPresentationRevision()!=windRevision);
    NEMI_TEST_CHECK(scene.clusterCount()==0);
    const auto uninitialized=scene.runtimeStats();
    NEMI_TEST_CHECK(uninitialized.clusters==0);
    NEMI_TEST_CHECK(uninitialized.atlasBytes==0);
    NEMI_TEST_CHECK(uninitialized.triangles==0);
    NEMI_TEST_CHECK(uninitialized.cpuPrepareMs==0.0);
    NEMI_TEST_CHECK(uninitialized.gpuUploadMs==0.0);
    NEMI_TEST_CHECK(!uninitialized.requestedRegionPresent);
    NEMI_TEST_CHECK(!uninitialized.requestedRegionPending);
    NEMI_TEST_CHECK(!uninitialized.activeRegionPresent);
    NEMI_TEST_CHECK(!uninitialized.activeRegionResolved);
    NEMI_TEST_CHECK(!uninitialized.activeRegionEmpty);
    NEMI_TEST_CHECK(!uninitialized.staleProxy);
    NEMI_TEST_CHECK(!uninitialized.nearNormalProvenanceAvailable);
}
