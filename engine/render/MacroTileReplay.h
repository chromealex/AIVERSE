#pragma once
// Renderer-side bounded raster producer. All scratch images/buffers are
// borrowed; the existing renderer/host owns allocation, fences and replay
// of the exact selected LOD/STRATA commands. No persistent points, no
// full-viewport metadata image and no readback.
#include "MacroGpuScreen.h"
#include "MacroScreenDemand.h"
#include "MacroSelectedCommands.h"

namespace aiverse::render::macro {

enum class TileReplayPhase : uint8_t { NativeCentre, Base, Candidate };

struct TileReplayContext {
    TileCaptureKey key{};
    ScreenTileRasterView raster{};
    TileReplayPhase phase=TileReplayPhase::Base;
    // Actual sample-pair color format, also supplied during native centre.
    gfx::PixelFormat sampleColorFormat=gfx::PixelFormat::RGBA16F;
};

// The native-centre pass has one RGBA32F output (metadata at slot 0).
// Base and candidate have scene-linear RGBA16F/32F colour at slot 0,
// RGBA32F metadata at slot 1, plus ordinary depth. Both use identical
// viewport, projection crop, geometry/owner IDs and shading inputs.
// Candidate draws the actual analytic MACRO depth/colour, with misses
// unpublished; ordinary occluders must still participate in depth tests.
// Native/base must render every opaque occluder, not just MACRO materials.
// Do not derive owner IDs from a screen site, draw ordinal or grain ID.
// Owner IDs must distinguish actual source surface instances, including
// instances sharing the same model or material, and remain stable across
// these three replays of this view.
struct TileReplayResources {
    gfx::TextureHandle nativeMetadata{},nativeDepth{};
    gfx::TextureHandle baseColor{},baseMetadata{},candidateColor{},candidateMetadata{},sampleDepth{};
    gfx::BufferHandle samples{},pixels{};
    bool sceneRowZeroTop=true,metadataRowZeroTop=true,sampleRowZeroTop=true;
    gfx::BufferHandle featheredPixels{}; // optional local spatial fade output
};

// Charge attempted raster sites (not triangles or GPU time), and every
// attempted pass independently of the compute budget. Caller additionally
// bounds geometry replay cost and retains scratch until actual completion
// or backend-proven ordered reuse, including on partial failure.
struct TileReplayBudget {
    uint64_t remainingRasterSites=64ull*1024*1024;
    uint32_t remainingPasses=2048;
};

inline bool tileReplayMetadata(uint32_t owner,float depth,TileReplayPhase phase,
        bool eligible,float4& out) noexcept {
    if(!validResolveDepth(depth)||!owner)return false;
    const float state=phase==TileReplayPhase::Candidate?1.f:(eligible?2.f:1.f);
    out={depth,float(owner&65535u),float(owner>>16u),state};
    return true;
}

inline bool validateTileReplayResources(gfx::Device& dev,const ScreenGrid& grid,
        const ScreenTile& tile,gfx::TextureHandle sceneColor,gfx::TextureHandle sceneDepth,
        const TileReplayResources& r) {
    if(!validScreenTile(grid,tile)||(tile.samplesPerAxis!=2&&tile.samplesPerAxis!=4)||
       !dev.supportsRenderTargetPasses()||!dev.gpuHealthy())return false;
    // Explicit no-alias contract, even between differently sized passes.
    const gfx::TextureHandle handles[]={sceneColor,sceneDepth,r.nativeMetadata,r.nativeDepth,
        r.baseColor,r.baseMetadata,r.candidateColor,r.candidateMetadata,r.sampleDepth};
    for(size_t i=0;i<sizeof(handles)/sizeof(handles[0]);++i){
        if(!handles[i].valid())return false;
        for(size_t j=0;j<i;++j)if(handles[i]==handles[j])return false;
    }
    const auto exact=[&](gfx::TextureHandle h,uint32_t w,uint32_t height,gfx::PixelFormat fmt,bool color=false){
        gfx::TextureInfo q{};
        return dev.textureInfo(h,q)&&q.width==int(w)&&q.height==int(height)&&
            (q.format==fmt||(color&&q.format==gfx::PixelFormat::RGBA32F));
    };
    const uint32_t w=tile.width,h=tile.height,sw=w*tile.samplesPerAxis,sh=h*tile.samplesPerAxis;
    if(!exact(sceneColor,grid.width,grid.height,gfx::PixelFormat::RGBA16F)||
       !exact(sceneDepth,grid.width,grid.height,gfx::PixelFormat::Depth)||
       !exact(r.nativeMetadata,w,h,gfx::PixelFormat::RGBA32F)||
       !exact(r.nativeDepth,w,h,gfx::PixelFormat::Depth)||
       !exact(r.baseColor,sw,sh,gfx::PixelFormat::RGBA16F,true)||
       !exact(r.candidateColor,sw,sh,gfx::PixelFormat::RGBA16F,true)||
       !exact(r.baseMetadata,sw,sh,gfx::PixelFormat::RGBA32F)||
       !exact(r.candidateMetadata,sw,sh,gfx::PixelFormat::RGBA32F)||
       !exact(r.sampleDepth,sw,sh,gfx::PixelFormat::Depth))return false;
    gfx::BufferInfo a{},b{};
    return r.samples.valid()&&r.pixels.valid()&&r.samples!=r.pixels&&
        dev.bufferInfo(r.samples,a)&&dev.bufferInfo(r.pixels,b)&&
        a.logicalBytes>=size_t(tile.sampleCount())*sizeof(ScreenResolveSample)&&
        b.logicalBytes>=size_t(tile.pixelCount())*sizeof(ScreenResolvedPixel);
}

// Real MRT raster passes followed by checked capture -> resolve -> HDR store.
// Draw callback submits to the OPEN pass only, binds its own pipelines and
// uses context.raster.scaleBias AFTER the original clip projection. Return
// true only when the complete opaque draw set has been encoded. No draw
// callback may open/close encoders, mutate the source scene or throw.
// All resources remain live through the real GPU fence, even on failure.
// A true return is encoded, NOT GPU completion or per-pixel coverage proof.
template<class Draw>
bool replayMacroTile(gfx::Device& dev,GpuScreenEvaluator& evaluator,const ScreenGrid& grid,
        const ScreenTile& tile,const TileCaptureKey& key,gfx::TextureHandle sceneColor,
        gfx::TextureHandle sceneDepth,const TileReplayResources& r,const float (&baseClear)[4],
        TileReplayBudget& rasterBudget,GpuScreenBudget& computeBudget,Draw&& draw,
        uint32_t featherPixels=0) {
    const uint64_t sites=2*tile.sampleCount()+tile.pixelCount();
    const uint32_t computeDispatches=featherPixels?4u:3u;
    const uint64_t computeSites=sites+(featherPixels?tile.pixelCount():0u);
    if(featherPixels>maxTileFeatherPixels)return false;
    if(featherPixels){
        gfx::BufferInfo info{};
        if(!r.featheredPixels.valid()||r.featheredPixels==r.samples||r.featheredPixels==r.pixels||
           !dev.bufferInfo(r.featheredPixels,info)||
           info.logicalBytes<tile.pixelCount()*sizeof(ScreenResolvedPixel))return false;
    }
    if(!matchesTileCapture(key,grid,tile)||key.fence!=dev.gpuSubmissionFence()||
       rasterBudget.remainingPasses<3||rasterBudget.remainingRasterSites<sites||
       computeBudget.remainingDispatches<computeDispatches||computeBudget.remainingSamples<computeSites||
       !validResolveColor(baseClear)||
       !validateTileReplayResources(dev,grid,tile,sceneColor,sceneDepth,r))return false;
    gfx::TextureInfo baseFormat{},candidateFormat{};
    if(!dev.textureInfo(r.baseColor,baseFormat)||!dev.textureInfo(r.candidateColor,candidateFormat)||
       baseFormat.format!=candidateFormat.format)return false;
    ScreenGrid nativeGrid;ScreenTile nativeTile;ScreenTileRasterView nativeView,sampleView;
    if(!makeTileScreenGrid(grid.width,grid.height,1,grid.clipDepthZeroToOne,nativeGrid)||
       !makeScreenTile(grid.width,grid.height,tile.id,1,nativeTile)||
       !makeScreenTileRasterView(nativeGrid,nativeTile,nativeView)||
       !makeScreenTileRasterView(grid,tile,sampleView))return false;
    const auto pass=[&](TileReplayPhase phase,const ScreenTileRasterView& view){
        gfx::RenderTargetPassDesc p;
        const bool centre=phase==TileReplayPhase::NativeCentre;
        const bool candidate=phase==TileReplayPhase::Candidate;
        p.colorCount=centre?1:2;
        p.depth.texture=centre?r.nativeDepth:r.sampleDepth;p.clearDepth=1.f;
        auto& meta=p.colors[centre?0:1];
        meta.texture=centre?r.nativeMetadata:candidate?r.candidateMetadata:r.baseMetadata;
        // A cleared background is explicitly complete and never eligible.
        // Candidate clear is missing. Do not mark an unexecuted pass ready.
        if(!candidate){meta.clearColor[0]=1.f;meta.clearColor[3]=1.f;}
        if(!centre){
            p.colors[0].texture=candidate?r.candidateColor:r.baseColor;
            if(!candidate)std::copy_n(baseClear,4,p.colors[0].clearColor);
        }
        --rasterBudget.remainingPasses;
        rasterBudget.remainingRasterSites-=uint64_t(view.rasterWidth)*view.rasterHeight;
        if(!dev.beginRenderTargets(p))return false;
        struct End {gfx::Device& dev;~End(){dev.endPass();}} end{dev};
        dev.setViewport({0,0,int(view.rasterWidth),int(view.rasterHeight)});
        return draw(dev,TileReplayContext{key,view,phase,baseFormat.format})&&dev.gpuHealthy();
    };
    if(!pass(TileReplayPhase::NativeCentre,nativeView)||
       !pass(TileReplayPhase::Base,sampleView)||
       !pass(TileReplayPhase::Candidate,sampleView))return false;
    GpuTileCaptureSubmission captured;
    GpuScreenResolveSubmission resolved;
    const GpuTileRasterCapture base{key,r.baseColor,r.baseMetadata,r.sampleRowZeroTop};
    const GpuTileRasterCapture candidate{key,r.candidateColor,r.candidateMetadata,r.sampleRowZeroTop};
    const GpuNativeTileTarget target{key,sceneColor,r.nativeMetadata,r.sceneRowZeroTop,true,r.metadataRowZeroTop,
        sceneDepth,featherPixels,featherPixels?r.featheredPixels:gfx::BufferHandle{}};
    return evaluator.dispatchTileCapture(dev,grid,tile,key,base,candidate,r.samples,computeBudget,captured)&&
        evaluator.dispatchCapturedTileResolve(dev,grid,tile,key,captured,r.pixels,computeBudget,resolved)&&
        evaluator.dispatchTileComposition(dev,grid,tile,target,resolved,computeBudget);
}

// Exact selected-geometry producer. The renderer's sealed inventory must
// include all opaque sources; the existing renderer callback supplies
// that span. Ordinary ICB members can use validated original GPU source
// arguments. Token-only or incompatible ICB commands still fail preflight.
// Bind selects the phase-specific PBR/metadata pipeline and single-source
// state; the helper submits the original selected geometry itself.
template<class Bind>
bool replaySelectedMacroTile(gfx::Device& dev,GpuScreenEvaluator& evaluator,
        const ScreenGrid& grid,const ScreenTile& tile,const TileCaptureKey& key,
        gfx::TextureHandle sceneColor,gfx::TextureHandle sceneDepth,
        const TileReplayResources& resources,const float (&baseClear)[4],
        TileReplayBudget& rasterBudget,GpuScreenBudget& computeBudget,
        SelectedOpaqueReplayBudget& drawBudget,
        std::span<const SelectedOpaqueCommand> commands,Bind&& bind,uint32_t featherPixels=0) {
    uint64_t cost=0;
    if(!selectedOpaqueReplayCost(dev,commands,cost)||cost>drawBudget.remainingDraws/3u)return false;
    return replayMacroTile(dev,evaluator,grid,tile,key,sceneColor,sceneDepth,resources,baseClear,
        rasterBudget,computeBudget,[&](gfx::Device& device,const TileReplayContext& ctx){
            return replaySelectedOpaqueCommands(device,commands,drawBudget,
                [&](gfx::Device& d,const SelectedOpaqueCommand& cmd){return bind(d,ctx,cmd);});
        },featherPixels);
}

} // namespace aiverse::render::macro
