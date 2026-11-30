// Frame-local adapter to the canonical MACRO selected-command ledger.
// Captures original encoded terrain ranges and U1; the canonical replay
// helper owns all scratch draws. No native scene depth modification.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/MacroTileReplay.h"

namespace aiverse::render {
struct GeometryClipmapMacroReplayCapture {
    std::shared_ptr<GeometryClipmapGpuRenderer> owner;
    GeometryClipmapGpuLease view;
    std::shared_ptr<const GeometryClipmapMaskedPlan> mask;
    TerrainControlPbrLease material;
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

    bool drawMain(gfx::Device& d,Renderer3D& renderer,
                  const Renderer3D::CustomOpaqueRecord& sink) {
        complete=false;records.clear();frameCount=0;fence=d.gpuSubmissionFence();
        if(!owner||!view||!material)return false;
        std::array<float,16> vp{};
        std::copy_n(renderer.viewProj().m,16,vp.begin());
        bool valid=bool(sink)&&fence;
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
                    colour,material,sun,nullptr,recorder):
            owner->draw(d,view,vp,origin,GeometryClipmapGpuPass::Colour,
                        morphCells,colour,material,sun,nullptr,recorder);
        complete=ok&&valid&&d.gpuHealthy();
        // An unarmed inventory receives the original main draw normally.
        // On capture failure Renderer3D blocks optional composition.
        return ok&&(!sink||complete);
    }

    bool bind(gfx::Device& d,Renderer3D& renderer,const macro::TileReplayContext& ctx,
              const macro::SelectedOpaqueCommand& command)const {
        if(!complete||!owner||!view||!material||!ctx.key.valid()||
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
            [&]{return renderer.rebindCustomSunFrame(frames[r.frame]);});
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
        float morphCells,std::array<float,3> colour) {
    if(!renderer.macroTileReplayRequested()||!owner||!material||
       !owner->prepareMacroReplay(view,material,origin,mask&&!mask->transition.empty()))return false;
    auto capture=std::make_shared<GeometryClipmapMacroReplayCapture>();
    capture->owner=owner;capture->view=view;capture->mask=mask;capture->material=material;
    capture->origin=origin;capture->morphCells=morphCells;capture->colour=colour;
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
