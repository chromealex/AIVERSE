#include "Renderer3D.h"
#include "MacroTileModelShaders.h"
#include "engine/render/shaders/generated/lit.h"
#include <algorithm>
#include <span>
#include <atomic>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::render {

bool MacroSurfacePass::canBindMesh(const Renderer3D& r, const macro::SelectedOpaqueCommand& cmd)const {
    if(cmd.kind!=macro::SelectedOpaqueKind::Mesh||!macro::validSelectedOpaqueCommand(cmd)||
       cmd.sourceSlot>=r.items_.size()||cmd.macroMode||cmd.instancePalette||
       cmd.pipeline!=r.litPipe_||cmd.cpu.instanceCount!=1||cmd.cpu.firstInstance||cmd.cpu.baseVertex)return false;
    const auto& it=r.items_[cmd.sourceSlot];
    return it.mesh&&it.color.w>=.99f&&!(it.flags&kDrawWaterSurface)&&
        !it.waterFlow.available()&&it.waterFlow.validForReplay()&&
        cmd.vertex==it.mesh->vb&&cmd.index==it.mesh->ib&&
        cmd.cpu.firstIndex==it.waterFirstIndex&&
        cmd.cpu.indexCount==(it.waterIndexCount?it.waterIndexCount:it.mesh->indexCount);
}

bool MacroSurfacePass::initTileMeshPipelines(Renderer3D& r){
    if(macroTileMeshAttempted_)
        return std::all_of(macroTileMeshPipes_.begin(),macroTileMeshPipes_.end(),[](auto p){return p.valid();});
    macroTileMeshAttempted_=true;
    for(unsigned i=0;i<3;++i){
        // Native centre writes only the depth and the owner; the other two (base and candidate) are the same program.
        const std::string how=std::string("#define NEMI_TILE 1\n")+(i==0?"#define NEMI_TILE_NATIVE 1\n":"");
        const std::string vs=how+lit::whole::kVertex,fs=how+lit::whole::kFragment,msl=how+lit::whole::kMetal;
        gfx::ShaderDesc sd;
        sd.glslVertex=vs.c_str();sd.glslFragment=fs.c_str();sd.msl=msl.c_str();
        sd.uniformSlots=8;sd.textureSlots=7;sd.linearTarget=true;sd.label="MACRO tile lit mesh";
        const auto shader=r.dev_->createShader(sd);
        if(!shader.valid())return false;
        macroTileMeshShaders_[i]=shader;
        gfx::PipelineDesc pd;
        pd.shader=shader;pd.attrs[0]={0,gfx::VertexFormat::Float3,0};
        pd.attrs[1]={1,gfx::VertexFormat::Float3,12};
        pd.attrs[2]={2,gfx::VertexFormat::UByte4N,24};pd.attrCount=3;
        pd.stride=sizeof(MeshVertex);pd.indexType=gfx::IndexType::UInt32;
        pd.colorFormat=gfx::PixelFormat::RGBA32F;
        pd.colorAttachmentCount=i==0?1:2;pd.additionalColorFormats[0]=gfx::PixelFormat::RGBA32F;
        pd.label="MACRO tile lit mesh";
        const auto pipe=r.dev_->createPipeline(pd);
        if(!pipe.valid())return false;
        macroTileMeshPipes_[i]=pipe;
    }
    return true;
}

bool MacroSurfacePass::bindMesh(Renderer3D& r, const macro::TileReplayContext& ctx,
                                  const macro::SelectedOpaqueCommand& cmd){
    if(!r.dev_||!macroTileActiveViewEpoch_||ctx.key.viewEpoch!=macroTileActiveViewEpoch_||
       ctx.key.fence!=r.dev_->gpuSubmissionFence()||!ctx.key.valid()||
       ctx.key.viewportWidth!=uint32_t(r.sceneW_)||ctx.key.viewportHeight!=uint32_t(r.sceneH_)||
       !macroSelectedCommands_.complete()||!r.hdrFrame_||!r.dev_->gpuHealthy()||
       r.drawCallDebug_||r.studioDebugMode_!=0||!canBindMesh(r, cmd))return false;
    const bool native=ctx.phase==macro::TileReplayPhase::NativeCentre;
    const unsigned i=native?0u:ctx.phase==macro::TileReplayPhase::Base?1u:
        ctx.phase==macro::TileReplayPhase::Candidate?2u:3u;
    if(i>=3||(ctx.key.samplesPerAxis!=2&&ctx.key.samplesPerAxis!=4))return false;
    const uint32_t rate=native?1u:ctx.key.samplesPerAxis;
    macro::ScreenGrid grid;macro::ScreenTile tile;macro::ScreenTileRasterView raster;
    if(!macro::makeTileScreenGrid(ctx.key.viewportWidth,ctx.key.viewportHeight,rate,r.clipDepthZeroToOne(),grid)||
       !macro::makeScreenTile(grid.width,grid.height,ctx.key.tileId,rate,tile)||
       !macro::makeScreenTileRasterView(grid,tile,raster)||
       ctx.raster.tile.id!=tile.id||ctx.raster.tile.samplesPerAxis!=rate||
       ctx.raster.tile.x!=tile.x||ctx.raster.tile.y!=tile.y||
       ctx.raster.rasterWidth!=raster.rasterWidth||ctx.raster.rasterHeight!=raster.rasterHeight||
       !macroTileMeshPipes_[i].valid()||!r.dev_->setPipelineChecked(macroTileMeshPipes_[i]))return false;
    macro::TileModelUniforms u;
    u.crop[0]=raster.scaleBias.x;u.crop[1]=raster.scaleBias.y;
    u.crop[2]=raster.scaleBias.z;u.crop[3]=raster.scaleBias.w;
    u.screen[0]=float(tile.x);
    u.screen[1]=float(r.dev_->info().backend==gfx::Backend::Metal?tile.y:grid.height-tile.y-tile.height);
    u.screen[2]=1.f/float(rate);
    u.owner[0]=float(cmd.owner&65535u);u.owner[1]=float(cmd.owner>>16u);
    u.owner[2]=ctx.phase==macro::TileReplayPhase::Candidate?0.f:1.f;
    r.dev_->setUniforms(7,&u,sizeof u);
    const auto seed=r.sceneCapture_.ssrFrameSeed();
    r.uploadFrameUniforms(false);r.sceneCapture_.setSsrFrameSeed(seed);
    r.bindShadowMap(0);r.lights.bind(2,1,2);r.sceneCapture_.bindTraceTextures(r);
    const bool ok=r.bindMeshDrawState(r.items_[cmd.sourceSlot]);
    r.currentPipe_={};r.lastItem_=nullptr;
    return ok&&r.dev_->gpuHealthy();
}

bool MacroSurfacePass::enableLocalTiles(Renderer3D& r, uint64_t sampleBudget,uint32_t maxJobs){
    if(!r.dev_||!r.gpuDeviceLease_.validFor(*r.dev_)||macroOpaqueTilePass_||checkedModelMacroPlan_.valid()||
       !maxJobs||maxJobs>macro::maxTileScratchSlots||
       !r.dev_->supportsCompute()||!r.dev_->supportsRenderTargetPasses()||
       !r.dev_->supportsStorageTexture(gfx::PixelFormat::RGBA16F,gfx::TextureDimension::Texture2D))return false;
    const auto backend=r.dev_->info().backend;
    if(backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan)return false;
    macroLocalTilesRequested_=setOpaqueTilePass(r, sampleBudget,maxJobs,[this,&r](gfx::Device&,const MacroOpaqueTileContext& ctx){
        runLocalTiles(r, ctx);
    },macro::ScreenTileOrder::CentreFirst,gfx::PixelFormat::RGBA32F);
    return macroLocalTilesRequested_;
}

void MacroSurfacePass::runLocalTiles(Renderer3D& r, const MacroOpaqueTileContext& ctx){
    macroLocalTileStats_.planned=uint32_t(ctx.plan.tiles.size());
    macroLocalTileStats_.retainedTiles=ctx.plan.retainedTiles;
    macroLocalTileStats_.deferredPromotions=ctx.plan.deferredPromotions;
    uint64_t drawCost=0;
    if(!r.dev_||ctx.viewEpoch!=macroTileActiveViewEpoch_||
       r.dynamicGiAtlas_.valid()||r.modelEnvironment_.valid()||r.rayTracing_.rtReflectionsFrame()||
       !macro::selectedOpaqueReplayCost(*r.dev_,ctx.selectedCommands,drawCost)||
       !std::all_of(ctx.selectedCommands.begin(),ctx.selectedCommands.end(),
                    [this,&r](const auto& c){
                        if(c.kind==macro::SelectedOpaqueKind::CustomOpaque)return canBindCustom(r, c);
                        return c.kind==macro::SelectedOpaqueKind::Mesh?
                            canBindMesh(r, c):canBindModel(r, c);
                    })){
        macroLocalTileStats_.unsupportedScene=true;return;
    }
    if(std::any_of(ctx.selectedCommands.begin(),ctx.selectedCommands.end(),
          [](const auto& c){return c.kind==macro::SelectedOpaqueKind::Mesh;})&&
       !initTileMeshPipelines(r)){
        macroLocalTileStats_.unsupportedScene=true;return;
    }
    // Each graph-pinned inventory member consumes its own ray work in
    // native-centre and candidate. GPU sources contribute their certified
    // aggregate/fixed index bound, never guessed geometry. The base phase
    // is ordinary. Compute once, before allocating scratch for any tile.
    uint64_t graphIndices=0;uint32_t graphMembers=0;
    for(const auto& command:ctx.selectedCommands)if(command.surfaceRay){
        const uint32_t count=command.surfaceRayIndexBound?command.surfaceRayIndexBound:command.cpu.indexCount;
        if(!count||count%3u||graphIndices>UINT64_MAX-count||graphMembers==UINT32_MAX){
            macroLocalTileStats_.unsupportedScene=true;return;
        }
        graphIndices+=count;++graphMembers;
    }
    uint64_t sites=0,nativePixels=0;
    for(const auto& t:ctx.plan.tiles){sites+=2*t.sampleCount()+t.pixelCount();nativePixels+=t.pixelCount();}
    macro::TileReplayBudget raster{sites,3u*macroLocalTileStats_.planned};
    macro::GpuScreenBudget compute{sites+nativePixels,4u*macroLocalTileStats_.planned};
    macro::SelectedOpaqueReplayBudget draws{macro::maxSelectedOpaqueReplayDraws,true};
    bool scratchInitialized=false;
    for(const auto& tile:ctx.plan.tiles){
        if(drawCost>draws.remainingDraws/3u||!r.dev_->gpuHealthy())break;
        if(!macroSurfaceRayBudget_.admitReplay(tile.pixelCount(),tile.sampleCount(),graphIndices,graphMembers)){
            ++macroLocalTileStats_.surfaceRayBudgetSkipped;continue;
        }
        if(!scratchInitialized){
            if(!macroTileScratch_.init(*r.dev_,r.gpuDeviceLease_)){
                macroLocalTileStats_.scratchUnavailable=macroLocalTileStats_.planned-macroLocalTileStats_.surfaceRayBudgetSkipped;
                return;
            }
            scratchInitialized=true;
        }
        macro::ScreenGrid grid;
        if(!macro::makeTileScreenGrid(ctx.plan.width,ctx.plan.height,tile.samplesPerAxis,
                                     ctx.clipDepthZeroToOne,grid)){++macroLocalTileStats_.failed;break;}
        const auto* scratch=macroTileScratch_.acquire(*r.dev_,grid,tile,&macroLocalTileStats_.scratch);
        if(!scratch){++macroLocalTileStats_.scratchUnavailable;continue;}
        const macro::TileCaptureKey key{ctx.fence,ctx.viewEpoch,grid.width,grid.height,tile.id,tile.samplesPerAxis};
        const bool ok=macro::replaySelectedMacroTile(*r.dev_,macroTileScratch_.evaluator(),grid,tile,key,
            ctx.sceneColor,ctx.sceneDepth,*scratch,ctx.sceneClear,raster,compute,draws,ctx.selectedCommands,
            [this,&r](gfx::Device&,const macro::TileReplayContext& pass,const macro::SelectedOpaqueCommand& command){
                return command.kind==macro::SelectedOpaqueKind::Mesh?
                    bindMesh(r, pass,command):bindModel(r, pass,command);
            },macro::defaultTileFeatherPixels);
        if(!ok){++macroLocalTileStats_.failed;break;}
        ++macroLocalTileStats_.encoded;
        macroLocalTileStats_.encodedSamples+=tile.sampleCount();
        macroLocalTileStats_.encodedPixels+=tile.pixelCount();
        if(ctx.schedulingHistory)ctx.schedulingHistory->encoded(tile);
    }
    macroLocalTileStats_.drawAttempts=macro::maxSelectedOpaqueReplayDraws-draws.remainingDraws;
}

#if !defined(NDEBUG) || defined(NEMI_MARKUP_RELEASE)
void Renderer3D::captureMarkupOpaque(const gfx::PassDesc& mainPass,int w,int h) {
    const auto request=std::exchange(markupOpaqueRequest_,{});
    if(!dev_||!targetRetirement_||!request.epoch||!request.world||
       request.width!=w||request.height!=h||w<=0||h<=0||
       std::size_t(w)*h>markup::OpaqueMetadataReadback::MaxCapturePixels||
       !macro_.macroSelectedCommands_.complete())return;
    const auto serial=dev_->frameSerial();
    if(!serial||!dev_->gpuSubmissionFence())return;
    const auto commands=macro_.macroSelectedCommands_.commands();
    uint64_t cost=0;
    if(!macro::selectedOpaqueReplayCost(*dev_,commands,cost)||cost>8192)return;
    std::vector<markup::PixelOwner> owners;
    std::vector<std::uint32_t> draws;
    std::map<std::uint64_t,std::uint32_t> tokens;
    const auto identity=[&](const auto& item)->std::optional<std::uint64_t>{
        if(request.domain==markup::PixelOwnerDomain::AuthoredScene) {
            if(item.markupAuthoredToken&&*item.markupAuthoredToken)return std::uint64_t(*item.markupAuthoredToken);
            return {};
        }
        return item.markupEntity;
    };
    bool meshes=false;
    for(const auto& command:commands) {
        if(command.kind==macro::SelectedOpaqueKind::Mesh) {
            if(!macro_.canBindMesh(*this, command))return;
            meshes=true;continue;
        }
        // Every opaque occluder must have a certified binder. Do not
        // publish hidden model owners when a custom/deformed draw is absent.
        if(command.macroMode>=2||command.surfaceRay||!macro_.canBindModel(*this, command))return;
        const auto& item=modelItems_[command.sourceSlot];
        const auto id=identity(item);
        if(!id)continue;
        if(std::uint32_t(*id)==UINT32_MAX)return;
        if(auto t=tokens.find(*id);t!=tokens.end()){++draws[t->second-1];continue;}
        if(owners.size()>=markup::PixelOwnership::MaxOwners)return;
        owners.push_back({request.world,*id});draws.push_back(1);
        tokens.emplace(*id,std::uint32_t(owners.size()));
    }
    if(owners.empty())return;
    gfx::TextureInfo depth{};
    if(!dev_->textureInfo(mainPass.depthTarget,depth)||depth.width!=w||depth.height!=h||
       depth.format!=gfx::PixelFormat::Depth||depth.sampleCount!=1||!depth.depthReplay)return;

    // Pause the already encoded opaque pass only, then resume its actual
    // colour/depth targets without clearing. The optional pass has its own
    // depth and metadata; it never composites into gameplay.
    dev_->endPass();
    struct Resume {
        Renderer3D& r;gfx::PassDesc pass;int w,h;
        ~Resume(){
            r.currentPipe_={};r.lastItem_=nullptr;
            pass.clearColorEnabled=false;pass.clearDepthEnabled=false;
            r.dev_->beginPass(pass);r.dev_->setViewport({0,0,w,h});
        }
    } resume{*this,mainPass,w,h};
    if(meshes&&!macro_.initTileMeshPipelines(*this))return;
    gfx::TextureDesc desc;
    desc.width=w;desc.height=h;desc.format=gfx::PixelFormat::RGBA32F;
    desc.filter=gfx::Filter::Nearest;desc.renderTarget=true;desc.label="MARKUP opaque metadata";
    auto meta=dev_->createTexture(desc);
    desc.format=gfx::PixelFormat::Depth;desc.label="MARKUP opaque replay depth";
    auto replayDepth=dev_->createTexture(desc);
    struct Retire {
        Renderer3D& r;gfx::TextureHandle meta,depth;
        ~Retire(){r.retireRenderTargets(meta,depth);}
    } retire{*this,meta,replayDepth};
    if(!meta.valid()||!replayDepth.valid())return;
    gfx::RenderTargetPassDesc pass;
    pass.colorCount=1;pass.colors[0].texture=meta;
    pass.colors[0].clearColor[0]=1.f;pass.colors[0].clearColor[1]=65535.f;
    pass.colors[0].clearColor[2]=65535.f;pass.colors[0].clearColor[3]=1.f;
    pass.depth.texture=replayDepth;pass.clearDepth=1.f;
    if(!dev_->beginRenderTargets(pass))return;
    bool encoded=false;
    {
        struct End {gfx::Device& d;~End(){d.endPass();}} end{*dev_};
        dev_->setViewport({0,0,w,h});
        macro::SelectedOpaqueReplayBudget budget{8192,true};
        encoded=macro::replaySelectedOpaqueCommands(*dev_,commands,budget,
            [&](gfx::Device&,const macro::SelectedOpaqueCommand& command) {
                if(command.kind==macro::SelectedOpaqueKind::Mesh) {
                    if(!macro_.macroTileMeshPipes_[0].valid()||!dev_->setPipelineChecked(macro_.macroTileMeshPipes_[0]))return false;
                    macro::TileModelUniforms u;
                    u.crop[0]=u.crop[1]=1.f;u.screen[2]=1.f;
                    u.owner[0]=u.owner[1]=65535.f; // no certified ECS owner
                    dev_->setUniforms(7,&u,sizeof u);
                    const auto seed=sceneCapture_.ssrFrameSeed_;uploadFrameUniforms(false);sceneCapture_.ssrFrameSeed_=seed;
                    bindShadowMap(0);lights.bind(2,1,2);sceneCapture_.bindTraceTextures(*this);
                    const bool ok=bindMeshDrawState(items_[command.sourceSlot]);
                    currentPipe_={};lastItem_=nullptr;return ok&&dev_->gpuHealthy();
                }
                const auto& item=modelItems_[command.sourceSlot];
                const auto id=identity(item);
                const auto token=id?tokens.find(*id):tokens.end();
                return bindMarkupOpaqueModel(command,token==tokens.end()?UINT32_MAX:token->second);
            });
    }
    if(encoded)markupOpaqueResult_=markup::OpaqueMetadataReadback::schedule(*dev_,
        {request.epoch,serial,std::uint32_t(w),std::uint32_t(h)},std::move(owners),meta,mainPass.depthTarget,
        std::move(draws),request.domain);
}
#endif


// MACRO temporal proof after the main opaque pass: certify an exclusive rigid node from the sealed
// command inventory, otherwise replay the temporal receivers; an opted-in portable frontier never
// permits whole-view fallback. render() calls it in main.opaqueFinalize, after the inventory is sealed.
void MacroSurfacePass::finishTemporalOpaque(Renderer3D& r, const gfx::PassDesc& mainPass, int sw, int sh,
                                          bool rigidInventory, bool receiverInventory, bool macroCommandsComplete) {
    if(rigidInventory&&macroCommandsComplete&&!macroPortableReplaySeen_&&!macroTemporalStamp_.uncertain&&!macroTemporalStamp_.surfaceGraphMembers&&
       macroTemporalStamp_.count==r.modelItems_.size()&&
       macroTemporalStamp_.depthMembers==r.modelItems_.size()&&
       macroSelectedCommands_.commands().size()==r.modelItems_.size()){
        std::array<bool,macro::maxRigidTemporalMembers> seen{};
        bool exact=true;
        for(const auto& cmd:macroSelectedCommands_.commands()){
            if(!macro::validSelectedOpaqueCommand(cmd)||cmd.kind==macro::SelectedOpaqueKind::Mesh||
               cmd.gpuSelected()||cmd.instancePalette||cmd.macroMode<2||
               cmd.sourceSlot>=r.modelItems_.size()||seen[cmd.sourceSlot]||
               !r.modelItems_[cmd.sourceSlot].macroTemporalDepthEncoded){
                exact=false;break;
            }
            seen[cmd.sourceSlot]=true;
        }
        if(exact){
            macro::RigidTemporalFrame proof{macroTemporalIdentityStamp_,r.modelItems_.front().world,true};
            if(macro::validRigidTemporalFrame(proof))macroRigidMotion_=proof;
        }
    }
    // A certified exclusive rigid node already has actual-depth motion
    // without an additional raster pass or receiver history. Keep that
    // fast path even when the multi-source option is enabled.
    if(receiverInventory&&macroCommandsComplete&&macroTemporalStamp_.depthMembers&&
       !macroRigidMotion_.certified&&!macroReceiverFrame_.encoded)
        replayTemporalReceivers(r, *r.post_,mainPass,sw,sh);
    // The local native replay has independently checked every draw. Even
    // if it fails or is unavailable, never permit whole-view colour/motion
    // fallback for an opted-in portable frontier (including its neighbours).
    if(macroPortableReplaySeen_){
        macroTemporalStamp_.uncertain=true;macroTemporalIdentityStamp_.uncertain=true;
    }
}

// MACRO local tile replay into the final opaque HDR target (closes and resumes the open main pass).
// render() calls it right after finishMacroTemporalOpaque, before the translucent meshes.
void MacroSurfacePass::renderOpaqueTiles(Renderer3D& r, const gfx::PassDesc& mainPass, int sw, int sh, bool macroCommandsComplete) {
    // Close only the actual final opaque pass. Never touch a swapchain/LDR
    // target, a shadow/SSR capture, or the whole-view SSAA path. The post
    // owner must explicitly publish this same storage-capable scene texture.
    auto macroPass=std::move(macroOpaqueTilePass_);macroOpaqueTilePass_={};
    const uint64_t macroBudget=std::exchange(macroOpaqueTileSampleBudget_,0);
    const uint32_t macroJobs=std::exchange(macroOpaqueTileMaxJobs_,0);
    const auto macroOrder=std::exchange(macroOpaqueTileOrder_,macro::ScreenTileOrder::Scanline);
    const bool automaticMacro=std::exchange(macroLocalTilesRequested_,false);
    macroOpaqueTileSampleFormat_=gfx::PixelFormat::RGBA16F;
    if(macroCommandsComplete&&macroPass&&r.post_&&r.hdrFrame_&&!r.drawCallDebug_&&r.studioDebugMode_==0&&
       mainPass.colorTarget.valid()&&mainPass.depthTarget.valid()&&
       r.post_->macroTileCompositionTarget()==mainPass.colorTarget){
        macro::ScreenTilePlan plan;
        const uint64_t fence=r.dev_->gpuSubmissionFence();
        // The post owner supplies a separate history for each stable view.
        // Begin even for a zero-capacity plan: failed/absent work must not
        // seed the next frame. CPU serial only controls scheduling history.
        auto* history=automaticMacro?r.post_->macroTileHistory():nullptr;
        if(history)history->begin(r.dev_->frameSerial(),uint32_t(sw),uint32_t(sh));
        struct FinishMacroHistory {
            macro::ScreenTileHistory* history;
            ~FinishMacroHistory(){if(history)history->finish();}
        } finishMacroHistory{history};
        uint64_t effectiveBudget=macroBudget;
        uint32_t jobs=macroJobs;
        if(automaticMacro){
            const auto limits=history?history->replayGovernor().limits():macro::AdaptiveReplayLimits{};
            macroLocalTileStats_.adaptive=limits;
            const uint32_t stableJobs=macroTileScratch_.availableStableJobs(*r.dev_);
            const uint32_t submissionJobs=macroTileScratch_.availableStableJobs(*r.dev_,limits.submissionJobs);
            macroLocalTileStats_.submissionJobLimit=submissionJobs;
            // Record an eligible demand even when the previous camera
            // used all slots. Otherwise late views can never join rotation.
            jobs=std::min({macroJobs,limits.viewJobs,macroTileDemandCollector_.stats().uniqueTiles});
            if(macroBudget<4u||!fence||!r.dev_->gpuHealthy())jobs=0;
            if(jobs){
                uint64_t cost=0;
                if(r.dynamicGiAtlas_.valid()||r.modelEnvironment_.valid()||r.rayTracing_.rtReflectionsFrame()||
                   !macro::selectedOpaqueReplayCost(*r.dev_,macroSelectedCommands_.commands(),cost)||
                   !std::all_of(macroSelectedCommands_.commands().begin(),macroSelectedCommands_.commands().end(),
                       [this,&r](const auto& c){return c.kind==macro::SelectedOpaqueKind::Mesh?
                           canBindMesh(r, c):canBindModel(r, c);})){
                    macroLocalTileStats_.unsupportedScene=true;jobs=0;
                }else{
                    macroLocalTileStats_.replayDrawsPerPass=cost;
                    const uint32_t limited=macro::limitScreenTileReplayJobs(jobs,cost,macro::maxSelectedOpaqueReplayDraws);
                    macroLocalTileStats_.drawLimitedJobs=jobs-limited;jobs=limited;
                }
            }
            macroLocalTileStats_.fairness=macroReplayViewScheduler_.claim(fence,
                history?history->replayViewIdentity():0u,jobs,stableJobs,submissionJobs);
            jobs=macroLocalTileStats_.fairness.jobs;
            effectiveBudget=std::min(macroBudget,uint64_t(jobs)*macro::screenTileSide*
                macro::screenTileSide*limits.samplesPerPixel);
            macroLocalTileStats_.adaptiveSampleBudget=effectiveBudget;
            macroLocalTileStats_.replayJobLimit=jobs;
        }
        const auto preferences=history?history->preferences():std::span<const macro::ScreenTilePreference>{};
        const auto quality=automaticMacro?macro::ScreenTileQualityPolicy::CoverageFirst:
            macro::ScreenTileQualityPolicy::QualityFirst;
        const bool validPlan=fence&&r.dev_->gpuHealthy()&&r.planMacroTiles(effectiveBudget,jobs,plan,macroOrder,preferences,quality)&&
            plan.width==uint32_t(sw)&&plan.height==uint32_t(sh);
        if(automaticMacro&&validPlan){
            macroLocalTileStats_.uniqueDemands=plan.uniqueDemands;
            macroLocalTileStats_.skippedTiles=plan.skippedTiles;
            macroLocalTileStats_.downgradedTiles=plan.downgradedTiles;
            macroLocalTileStats_.plannedSamples=plan.sampleCount;
            for(const auto& tile:plan.tiles)macroLocalTileStats_.plannedPixels+=tile.pixelCount();
        }
        if(validPlan&&!plan.tiles.empty()){
            static std::atomic<uint64_t> nextMacroViewEpoch{1};
            const uint64_t epoch=nextMacroViewEpoch.fetch_add(1,std::memory_order_relaxed);
            if(epoch){
                const MacroOpaqueTileContext context{fence,epoch,mainPass.colorTarget,mainPass.depthTarget,
                    r.viewProj_,r.clipDepthZeroToOne(),plan,macroSelectedCommands_.commands(),
                    {mainPass.clearColor[0],mainPass.clearColor[1],mainPass.clearColor[2],mainPass.clearColor[3]},history};
                r.dev_->endPass();
                {
                    macroTileActiveViewEpoch_=epoch;
                    struct ResetMacroEpoch {
                        uint64_t& value;
                        ~ResetMacroEpoch(){value=0;}
                    } resetMacroEpoch{macroTileActiveViewEpoch_};
                    // Local HDR replay can change the sample pattern without
                    // a corresponding per-pixel identity/velocity attachment.
                    if(macroTemporalTracking_)macroTemporalStamp_.uncertain=true;
                    macroPass(*r.dev_,context); // producer must close its own encoders
                }
                r.currentPipe_={};r.lastItem_=nullptr;
                auto resume=mainPass;
                resume.clearColorEnabled=false;resume.clearDepthEnabled=false;
                r.dev_->beginPass(resume);r.dev_->setViewport({0,0,sw,sh});
            }
        }
    }
}

void MacroSurfacePass::shutdownTilePrograms(gfx::Device& dev) {
    for(auto p:macroTileMeshPipes_)if(p.valid())dev.destroyPipeline(p);
    for(auto s:macroTileMeshShaders_)if(s.valid())dev.destroyShader(s);
    macroTileMeshPipes_={};macroTileMeshShaders_={};macroTileMeshAttempted_=false;
}

void MacroSurfacePass::clearScene() noexcept {
    std::fill(macroInspectedTiers_.begin(),macroInspectedTiers_.end(),std::array<uint64_t,4>{});
    macroTileDemandCollector_.clear();macroAutoDetail_=false;macroRefusals_.clear();macroDetailDraws_={};macroThinDetailDraws_={};macroGranularDetailDraws_={};macroWindDetailDraws_={};
    macroTemporalStamp_={};macroTemporalIdentityStamp_={};macroRigidMotion_={};macroTemporalTracking_=false;macroPortableReplaySeen_=false;
    macroSurfaceRayMainPass_=false;macroSurfaceRayWidth_=macroSurfaceRayHeight_=0;
    macroReceiverFrame_={};macroReceiverSources_.clear();macroReceiverMrtPass_=nullptr;
    macroSelectedCommands_.clear();macroTileActiveViewEpoch_=0;macroLocalTileStats_={};
    macroOpaqueTilePass_={};macroOpaqueTileSampleBudget_=0;macroOpaqueTileMaxJobs_=0;
    macroLocalTilesRequested_=false;macroOpaqueTileOrder_=macro::ScreenTileOrder::Scanline;
    macroOpaqueTileSampleFormat_=gfx::PixelFormat::RGBA16F;
}

} // namespace nemi::render
