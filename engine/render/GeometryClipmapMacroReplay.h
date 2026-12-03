// Frame-local adapter to the canonical MACRO selected-command ledger.
// Captures original encoded terrain ranges and U1; the canonical replay
// helper owns all scratch draws. Optional native grain depth uses the same
// immutable publication in the actual main draw and all scratch phases.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/MacroTileReplay.h"
#include <cstdlib>
#include <cstring>

namespace aiverse::render {
struct GeometryClipmapMacroReplayCapture {
    std::shared_ptr<GeometryClipmapGpuRenderer> owner;
    GeometryClipmapGpuLease view;
    std::shared_ptr<const GeometryClipmapMaskedPlan> mask;
    TerrainControlPbrLease material;
    GeometryClipmapMacroGrainLease grain;
    gfx::PixelFormat sampleFormat=gfx::PixelFormat::RGBA16F;
    float3 grainToward{};
    bool grainOrthographic=false,grainDemandReady=false;
    uint32_t grainDemandRate=0;
    float3 grainDemandLo{},grainDemandHi{};
    GeometryClipmapRenderOriginCm origin{};
    float morphCells=0;
    std::array<float,3> colour{0.28f,0.36f,0.19f};

    struct Record {
        GeometryClipmapReplayDraw draw;
        uint32_t frame=0;
    };
    std::vector<Record> records;
    std::array<Renderer3D::CustomSunFrame,2> frames{};
    uint32_t frameCount=0;
    uint64_t fence=0;
    bool complete=false;

    // Prepare conservative bounds outside the main encoder. The near
    // control atlas is the XZ extent of all eligible fragments; mask
    // height metadata bounds the selected morphed blocks and seams.
    // Full-ring heights are not retained on the CPU, so use the complete
    // signed cm source domain. Broad demand may be budget-limited.
    void prepareGrainDemand() {
        grainDemandReady=false;grainDemandRate=0;
        if(!grain||!material)return;
        grainDemandRate=terrainControlMacroTileRate(grain->uniforms);
        if(!grainDemandRate)return;
        const auto& u=material->uniforms.control;
        if(u[2]<=0||u[3]<=0)return;
        const auto rebased=[](int64_t cm,int64_t o){return float(double(cm-o)*.01);};
        const int64_t x0=int64_t(u[0])*u[3],z0=int64_t(u[1])*u[3];
        const int64_t span=int64_t(u[2])*u[3];
        double loY=double(std::numeric_limits<int32_t>::min())*.01;
        double hiY=double(std::numeric_limits<int32_t>::max())*.01;
        if(mask){
            double lo=std::numeric_limits<double>::infinity(),hi=-lo;
            for(const auto& block:mask->blocks){
                lo=std::min(lo,double(block.minHeightCm)*.01);
                hi=std::max(hi,double(block.maxHeightCm)*.01);
            }
            for(const auto& v:mask->transition.vertices){
                lo=std::min(lo,double(v.heightMetres));hi=std::max(hi,double(v.heightMetres));
            }
            if(std::isfinite(lo)&&std::isfinite(hi)&&lo<=hi){
                const double expand=view&&view->displacement?double(view->displacement->maxOffsetMetres):0.;
                loY=lo-expand;hiY=hi+expand;
            }
            if(view&&view->bakedMorph){
                loY=std::min(loY,double(view->bakedMorph->minHeightCm)*.01);
                hiY=std::max(hiY,double(view->bakedMorph->maxHeightCm)*.01);
            }
        }
        // Padding covers conversion rounding; demand itself is never proof
        // of visibility. The shader still checks the exact near cell.
        grainDemandLo={rebased(x0,origin.x)-2.f,float(loY-double(origin.y)*.01)-8.f,
                        rebased(z0,origin.z)-2.f};
        grainDemandHi={rebased(x0+span,origin.x)+2.f,float(hiY-double(origin.y)*.01)+8.f,
                        rebased(z0+span,origin.z)+2.f};
        grainDemandReady=true;
    }

    bool drawMain(gfx::Device& d,Renderer3D& renderer,
                  const Renderer3D::CustomOpaqueRecord& sink) {
        complete=false;records.clear();frameCount=0;fence=d.gpuSubmissionFence();
        if(!owner||!view||!material)return false;
        std::array<float,16> vp{};
        std::copy_n(renderer.viewProj().m,16,vp.begin());
        bool valid=bool(sink)&&fence,grainEncoded=false;
        const auto cameraView=renderer.camera().view();
        const auto toward=normalize(float3{cameraView.at(2,0),cameraView.at(2,1),cameraView.at(2,2)});
        const bool sameCamera=toward.x==grainToward.x&&toward.y==grainToward.y&&
            toward.z==grainToward.z&&renderer.camera().ortho==grainOrthographic;
        const auto activeGrain=valid&&sameCamera&&renderer.macroCustomNativeDepthAllowed()&&
            renderer.macroTileReplaySampleFormat()==sampleFormat?grain:
            GeometryClipmapMacroGrainLease{};
        GeometryClipmapDrawRecorder recorder;
        if(sink)recorder=[&](const GeometryClipmapReplayDraw& draw){
            if(!valid)return;
            if(!frameCount||frameCount>frames.size()||records.size()>=macro::maxSelectedOpaqueCommands){
                valid=false;return;
            }
            macro::SelectedOpaqueCommand command;
            command.kind=macro::SelectedOpaqueKind::CustomOpaque;
            command.pipeline=draw.pipeline;command.vertex=draw.vertex;command.index=draw.index;
            command.cpu={draw.indexCount,1,draw.firstIndex,0,0};
            command.customOrdinal=uint32_t(records.size());
            if(!sink(command)){valid=false;return;}
            records.push_back({draw,frameCount-1});
            grainEncoded|=draw.grains;
        };
        // One original U1 per regular/seam pipeline bind. Do not synthesize
        // lighting later; temporal shadow/SSR fields can change between draws.
        const auto sun=[&]{
            if(sink&&valid&&frameCount<frames.size()){
                renderer.bindCustomSunFrame(&frames[frameCount]);
                ++frameCount;
            }else{
                if(sink)valid=false;
                renderer.bindCustomSunFrame();
            }
        };
        const bool ok=mask?owner->drawMasked(d,view,*mask,vp,origin,GeometryClipmapGpuPass::Colour,
                    colour,material,sun,nullptr,recorder,activeGrain):
            owner->draw(d,view,vp,origin,GeometryClipmapGpuPass::Colour,
                        morphCells,colour,material,sun,nullptr,recorder,activeGrain);
        complete=ok&&valid&&d.gpuHealthy();
        if(complete&&activeGrain&&grainEncoded&&grainDemandReady)
            (void)renderer.noteCustomMacroTileDemand(grainDemandLo,grainDemandHi,2u,grainDemandRate);
        // An unarmed inventory receives the original main draw normally.
        // On capture failure Renderer3D blocks optional composition.
        return ok&&(!sink||complete);
    }

    bool bind(gfx::Device& d,Renderer3D& renderer,const macro::TileReplayContext& ctx,
              const macro::SelectedOpaqueCommand& command)const {
        if(!complete||!owner||!view||!material||!ctx.key.valid()||ctx.sampleColorFormat!=sampleFormat||
           ctx.key.fence!=fence||d.gpuSubmissionFence()!=fence||
           command.kind!=macro::SelectedOpaqueKind::CustomOpaque||
           !macro::validSelectedOpaqueCommand(command)||command.customOrdinal>=records.size())
            return false;
        const auto& r=records[command.customOrdinal];
        const auto& draw=r.draw;
        if(r.frame>=frameCount||command.pipeline!=draw.pipeline||command.vertex!=draw.vertex||
           command.index!=draw.index||command.cpu.firstIndex!=draw.firstIndex||
           command.cpu.indexCount!=draw.indexCount||command.cpu.baseVertex!=0)return false;
        const bool native=ctx.phase==macro::TileReplayPhase::NativeCentre;
        const bool candidate=ctx.phase==macro::TileReplayPhase::Candidate;
        if(!native&&!candidate&&ctx.phase!=macro::TileReplayPhase::Base)return false;
        if(ctx.key.samplesPerAxis!=2&&ctx.key.samplesPerAxis!=4)return false;
        const uint32_t rate=native?1u:ctx.key.samplesPerAxis;
        macro::ScreenGrid grid;
        macro::ScreenTile tile;
        macro::ScreenTileRasterView raster;
        if(!macro::makeTileScreenGrid(ctx.key.viewportWidth,ctx.key.viewportHeight,rate,
                                     d.info().clipDepthZeroToOne,grid)||
           !macro::makeScreenTile(grid.width,grid.height,ctx.key.tileId,rate,tile)||
           !macro::makeScreenTileRasterView(grid,tile,raster)||
           ctx.raster.tile.id!=tile.id||ctx.raster.tile.samplesPerAxis!=rate||
           ctx.raster.tile.x!=tile.x||ctx.raster.tile.y!=tile.y||
           ctx.raster.tile.width!=tile.width||ctx.raster.tile.height!=tile.height||
           ctx.raster.rasterWidth!=raster.rasterWidth||ctx.raster.rasterHeight!=raster.rasterHeight)
            return false;
        const auto backend=d.info().backend;
        if(backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan)return false;
        macro::TileModelUniforms u;
        u.crop[0]=raster.scaleBias.x;u.crop[1]=raster.scaleBias.y;
        u.crop[2]=raster.scaleBias.z;u.crop[3]=raster.scaleBias.w;
        u.screen[0]=float(tile.x);
        u.screen[1]=float(backend==gfx::Backend::Metal?tile.y:grid.height-tile.y-tile.height);
        u.screen[2]=1.f/float(rate);
        u.owner[0]=float(command.owner&65535u);u.owner[1]=float(command.owner>>16u);
        u.owner[2]=0.f;u.owner[3]=candidate?0.f:1.f;
        return owner->bindMacroReplay(d,view,mask,material,draw,u,native,
            [&]{return renderer.rebindCustomSunFrame(frames[r.frame]);},grain,sampleFormat);
    }
};

// Optional integration, independent of terrain ownership/preflight. If
// replay preparation is refused, caller registers the existing ordinary
// custom opaque callback; the canonical inventory retains its blocker.
inline bool registerGeometryClipmapMacroReplay(Renderer3D& renderer,
        const std::shared_ptr<GeometryClipmapGpuRenderer>& owner,
        const GeometryClipmapGpuLease& view,
        const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask,
        const TerrainControlPbrLease& material,GeometryClipmapRenderOriginCm origin,
        float morphCells,std::array<float,3> colour,bool allowNativeGrain=true) {
    if(view&&view->bakedMorph&&(!mask||!owner||!owner->ownsMasked(view,*mask)))return false;
    if(!owner||!material)return false;
    // The automatic MACRO hook was previously armed inside render(),
    // after custom terrain registration. Arm the same opt-in earlier for
    // terrain so it can prewarm the actual FP32 scratch permutations.
    if(!renderer.macroTileReplayRequested()){
        const char* enabled=std::getenv("AIVERSE_MACRO_LOCAL_TILES");
        if(enabled&&std::strcmp(enabled,"1")==0)renderer.enableMacroLocalTiles();
    }
    if(!renderer.macroTileReplayRequested())return false;
    const auto sampleFormat=renderer.macroTileReplaySampleFormat();
    if(!owner->prepareMacroReplay(view,material,origin,mask&&!mask->transition.empty(),sampleFormat))return false;
    auto capture=std::make_shared<GeometryClipmapMacroReplayCapture>();
    capture->owner=owner;capture->view=view;capture->mask=mask;capture->material=material;
    capture->sampleFormat=sampleFormat;
    capture->origin=origin;capture->morphCells=morphCells;capture->colour=colour;
    std::array<float,16> vp{};std::copy_n(renderer.viewProj().m,16,vp.begin());
    const auto cameraView=renderer.camera().view();
    capture->grainToward=normalize(float3{cameraView.at(2,0),cameraView.at(2,1),cameraView.at(2,2)});
    capture->grainOrthographic=renderer.camera().ortho;
    // The existing explicitly armed HDR tile hook opts into this native
    // experiment. Failure leaves the already prepared ordinary replay.
    if(allowNativeGrain)capture->grain=owner->prepareMacroGrains(view,material,origin,vp,capture->grainToward,
        capture->grainOrthographic,mask&&!mask->transition.empty(),sampleFormat);
    capture->prepareGrainDemand();
    return renderer.drawCustomOpaqueReplayable(
        [capture,&renderer](gfx::Device& d,const Renderer3D::CustomOpaqueRecord& sink){
            return capture->drawMain(d,renderer,sink);
        },
        [capture,&renderer](gfx::Device& d,const macro::TileReplayContext& ctx,
                            const macro::SelectedOpaqueCommand& cmd){
            return capture->bind(d,renderer,ctx,cmd);
        });
}
} // namespace aiverse::render
