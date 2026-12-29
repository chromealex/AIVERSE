// Frames brought together: engine/fledge/post_together.fdg. This file gives it the state of the view and the receivers, makes the programs that look
// with rays and keeps the pictures of their triangles.
#include "PrismaCall.h"
#include "engine/render/MacroHistoryProgram.h"
#include "engine/render/MacroSurfaceRayCalls.h"
#include "engine/render/MacroSurfaceRayTriangleLargeResolve.h"
#include "engine/render/MacroSurfaceRayVirtualPage.h"
#include <bit>
#include <cstdlib>

namespace nemi::render {
namespace {
bool asked(const char* name) {
    const char* v = std::getenv(name);
    return v && std::strcmp(v, "1") == 0;
}
vec2 two(float2 v) { return {v.x, v.y}; }
} // namespace

gfx::TextureHandle Prisma::macroVirtualTrianglePage(const std::shared_ptr<const macro::SurfaceRayTrianglePatch>& proof,
        float4& info,bool& reused){
    info={};reused=false;
    if(!dev_||!proof||!dev_->gpuHealthy()||!dev_->supports(gfx::PixelFormat::RGBA32F)||
       !dev_->gpuSubmissionFence()||dev_->maxFragmentTextureSlots()<8)return {};
    const uint64_t fence=dev_->gpuSubmissionFence(),completed=dev_->gpuCompletedFence();
    MacroVirtualTrianglePage* slot=nullptr;
    for(auto& entry:macroVirtualTrianglePages_){
        if(entry.texture.valid()){
            const auto held=entry.proof.lock();
            if(held==proof&&!held.owner_before(proof)&&!proof.owner_before(held)){
                gfx::TextureInfo ti{};
                if(!dev_->textureInfo(entry.texture,ti)||ti.format!=gfx::PixelFormat::RGBA32F||
                   ti.width!=int(entry.info.z)||ti.height!=int(entry.info.w))return {};
                entry.lastUseFence=fence;info=entry.info;reused=true;return entry.texture;
            }
        }
        if(!entry.texture.valid()){
            if(!slot||slot->texture.valid())slot=&entry;
        }else if(entry.lastUseFence&&completed>=entry.lastUseFence&&
                 (!slot||(slot->texture.valid()&&entry.lastUseFence<slot->lastUseFence)))slot=&entry;
    }
    if(!slot)return {};
    macro::SurfaceRayVirtualPage packed;
    if(!macro::packSurfaceRayVirtualPage(*proof,packed))return {};
    release(slot->texture);*slot={};
    gfx::TextureDesc td;td.width=int(packed.info.z);td.height=int(packed.info.w);
    td.format=gfx::PixelFormat::RGBA32F;td.filter=gfx::Filter::Nearest;td.data=packed.texels.data();
    td.label="MACRO immutable triangle BVH page";
    slot->texture=dev_->createTexture(td);slot->lastUseFence=fence;
    gfx::TextureInfo ti{};
    if(!slot->texture.valid()||!dev_->gpuHealthy()||!dev_->textureInfo(slot->texture,ti)||ti.format!=td.format||
       ti.width!=td.width||ti.height!=td.height)return {};
    slot->proof=proof;slot->info=packed.info;info=slot->info;return slot->texture;
}

gfx::PipelineHandle Prisma::macroPlanarReceiverProgram(const macro::SurfaceRayProgram& p,
        const macro::SurfaceRayProgram* second,bool triangle,bool largeTriangle,bool virtualTriangle){
    if((second&&triangle)||((largeTriangle||virtualTriangle)&&!triangle)||(largeTriangle&&virtualTriangle))return {};
    constexpr size_t plan=sizeof(macro::SurfaceRayPlanarResolveUniforms),one=kPrismaReceiverBytes+plan; // as post_together.fdg packs them
    const size_t bytesNeeded=virtualTriangle?one+sizeof(float4):
        largeTriangle?kPrismaTogetherBytes+sizeof(macro::SurfaceRayTriangleLargeMappings)+plan+sizeof(macro::SurfaceRayTriangleLargeExtra):
        triangle?one+sizeof(macro::SurfaceRayTriangleResolveExtra):second?one+plan:one;
    if(!dev_||dev_->maxUniformBytes()<bytesNeeded||dev_->maxFragmentTextureSlots()<(virtualTriangle?8:7)||!dev_->gpuHealthy())return {};
    auto key=p.specializationKey();
    if(triangle)key=std::string(virtualTriangle?"MACRO_VIRTUAL128_V1":largeTriangle?"MACRO_TRIANGLE16_V1":"MACRO_TRIANGLE2_V1")+key;
    if(second){
        // Binary length prefix makes the tuple exact, not a hash or a
        // concatenation with ambiguous boundaries. Distinct from v2 single.
        std::string dual="MACRO_PAIR2_V1";
        const uint32_t bytes=uint32_t(key.size());
        for(uint32_t i=0;i<4;++i)dual.push_back(char((bytes>>(8*i))&255u));
        dual+=key;dual+=second->specializationKey();key=std::move(dual);
    }
    if(const auto found=macroPlanarReceiverPrograms_.find(key);found!=macroPlanarReceiverPrograms_.end())
        return found->second.second;
    size_t variants=0;
    for(const auto& [name,ignored]:macroPlanarReceiverPrograms_){
        (void)ignored;variants+=name.starts_with("MACRO_VIRTUAL128_V1")==virtualTriangle;
    }
    if(variants>=(virtualTriangle?macro::maxSurfaceRayVirtualPrograms:macro::maxSurfaceRayPlanarResolvePrograms))return {};
    // Memoize failures as well: no unbounded per-frame compilation retry.
    auto& result=macroPlanarReceiverPrograms_[key];
    try{
        const auto texts=macro_history::texts({bytesNeeded,&p,second,virtualTriangle?128:largeTriangle?16:triangle?2:0});
        if(texts.fragment.size()+texts.metal.size()>macro::maxSurfaceRayPlanarResolveSourceBytes)return {};
        gfx::ShaderDesc sd;
        sd.glslVertex=texts.vertex.c_str();sd.glslFragment=texts.fragment.c_str();sd.msl=texts.metal.c_str();
        sd.textureSlots=virtualTriangle?8:7;sd.uniformSlots=1;sd.linearTarget=true;
        sd.label=virtualTriangle?"PRISMA paired virtual triangle graph history":largeTriangle?"PRISMA paired large triangle graph history":
            triangle?"PRISMA paired triangle graph history":"PRISMA paired planar graph history";
        const auto shader=dev_->createShader(sd);
        if(!shader.valid())return {};
        gfx::PipelineDesc pd;
        pd.shader=shader;pd.attrs[0]={0,gfx::VertexFormat::Float2,0};
        pd.attrCount=1;pd.stride=8;pd.indexType=gfx::IndexType::None;pd.cull=gfx::CullMode::None;
        pd.depthTest=false;pd.depthWrite=false;pd.colorFormat=gfx::PixelFormat::RGBA16F;pd.label=sd.label;
        const auto pipe=dev_->createPipeline(pd);
        if(!pipe.valid()){dev_->destroyShader(shader);return {};}
        result={shader,pipe};return pipe;
    }catch(...){return {};}
}

gfx::TextureHandle Prisma::bringTogether(const PrismaDrawing& passes, const PrismaEffect& effect, const PrismaPassView& s, const PostFrame& f, const PrismaTogetherAsk& ask) {
    TemporalView& history = temporalViews_[viewId_];
    const auto& motion = motionViews_[viewId_];
    ::TogetherAsk a{};
    a.projection = macro::same<::mat4>(f.viewProj), a.before = macro::same<::mat4>(motion.previousViewProj);
    if (const auto t = scopedGpuTimings_.find(viewId_); t != scopedGpuTimings_.end())
        a.number = t->second.sampleSequence, a.read = t->second.gpuFenceAtRead, a.ms = t->second.lastGpuMs;
    a.done = dev_->gpuCompletedFence(), a.wish = effect.get("targetGpuMs"), a.uniforms = int64_t(dev_->maxUniformBytes());
    a.turn = two(history.currentJitterUv), a.turn_before = two(history.previousJitterUv), a.turned = history.jitterActive;
    a.settled = f.resolvedJitter.x == 0.f && f.resolvedJitter.y == 0.f;
    a.width = ask.width, a.height = ask.height, a.picture = id(ask.picture), a.depth = id(ask.depth), a.own_depth = id(ask.ownDepth);
    a.movement = id(ask.movement), a.covered = id(ask.covered), a.black = id(black_), a.written = id(f.macroReceivers.targets.metadata);
    a.previous = ask.previous, a.mapped = ask.mapped, a.fits = macro::permitTemporalHistory(history.macroStamp, f.macroTemporal), a.involved = f.macroTemporal.involved();
    a.receivers = ask.receivers, a.can = ask.receivers && canPrepareMacroReceiverHistory(s.width, s.height);
    a.replayed = stats_.macroReceiverReplayEncoded, a.drawn = stats_.macroReceiverMrtEncoded;
    a.points = asked("NEMI_MACRO_SURFACE_RAY_POINT_HISTORY"), a.shifted_points = asked("NEMI_MACRO_SURFACE_RAY_JITTER_HISTORY");
    a.pairs = macro::surfaceRayPlanarOptIn() && asked("NEMI_MACRO_SURFACE_RAY_REINTERSECTION_RESOLVE");
    a.adaptive = a.pairs && asked("NEMI_MACRO_SURFACE_RAY_REINTERSECTION_ADAPTIVE"), a.several = a.pairs && asked("NEMI_MACRO_SURFACE_RAY_REINTERSECTION_MULTI");
    a.faces = a.pairs && asked("NEMI_MACRO_SURFACE_RAY_TRIANGLE_RESOLVE"), a.faces_once = macro::surfaceRayTriangleReplayOptIn();
    a.many = a.faces && asked("NEMI_MACRO_SURFACE_RAY_TRIANGLE_LARGE_RESOLVE") && a.uniforms >= 3856;
    a.paged = a.faces && macro::surfaceRayTriangleVirtualOptIn() && asked("NEMI_MACRO_SURFACE_RAY_TRIANGLE_VIRTUAL_RESOLVE") && a.uniforms >= 3216 &&
        dev_->maxFragmentTextureSlots() >= 8 && dev_->supports(gfx::PixelFormat::RGBA32F);

    TogetherEye eye{};
    eye.cap = std::bit_cast<SiteCap>(history.planarBudget), eye.first = id(history.history[0]), eye.second = id(history.history[1]), eye.receivers = id(history.receiverHistory);
    eye.width = history.width, eye.height = history.height, eye.from_width = history.inputWidth, eye.from_height = history.inputHeight, eye.now = history.current;
    eye.valid = history.valid, eye.receivers_valid = history.receiverValid, eye.phases = history.receiverNativeJitterGrid;

    static const macro::FlatReceivers none;
    const macro::FlatReceivers* list = &none;
    std::vector<ReliefPiece> pieces;
    std::vector<ReliefPatch> patches;
    std::vector<macro::SurfaceRayTriangleFacet> faces;
    std::vector<ReliefScale> scales;
    const auto sources = f.macroReceivers.sources;
    if (a.can) {
        auto& flat = macro::receivers();
        flat.add(sources), a.split = int32_t(flat.all.size()), flat.add(history.receiverSources);
        for (const auto* p : flat.charts) pieces.push_back(value(*p->planarChart));
        for (const auto* p : flat.programs) scales.push_back(macro::flatScale(*p->planarProgram));
        if (a.faces)
            for (const auto* p : flat.patches) {
                patches.push_back(macro::flatPatch(*p->trianglePatch)), patches.back().from = int32_t(faces.size());
                faces.insert(faces.end(), p->trianglePatch->faces.begin(), p->trianglePatch->faces.end());
            }
        list = &flat;
    }
    float page[5] = {};
    struct Making {
        Prisma& p;
        std::span<const macro::TemporalReceiverSource> sources;
        float* page;
        const macro::SurfaceRayProgram* of(int32_t i) const { return i < 0 ? nullptr : sources[size_t(i)].graphHistory.planarProgram.get(); }
    } making{*this, sources, page};
    PrismaDrawingCall c(passes);
    const TogetherDrawn n = nemi_fdg_together(
        c.door.door(), c.rows(), c.pipelines(), c.with(), Numbers(&effect), given(s), a, eye, Seeing(s), numbers(ask.before), items(std::span(list->all)), items(std::span(pieces)),
        items(std::span(patches)), macro::flatFaces(faces), items(std::span(scales)), {page, 5}, c.out(),
        {+[](void* m, int32_t which) { return static_cast<Making*>(m)->p.program(Prog(which)).valid(); }, &making},
        {+[](void* m, int32_t first, int32_t second, int32_t kind) {
             const Making& x = *static_cast<Making*>(m);
             return id(x.p.macroPlanarReceiverProgram(*x.of(first), x.of(second), kind != 0, kind == 2, kind == 3));
         }, &making},
        {+[](void* m, int32_t one, int32_t other) {
             const Making& x = *static_cast<Making*>(m);
             return x.of(one)->specializationKey() < x.of(other)->specializationKey();
         }, &making},
        {+[](void* m, int32_t which) {
             const Making& x = *static_cast<Making*>(m);
             float4 info{};
             bool again = false;
             const auto t = x.p.macroVirtualTrianglePage(x.sources[size_t(which)].graphHistory.trianglePatch, info, again);
             x.page[0] = info.x, x.page[1] = info.y, x.page[2] = info.z, x.page[3] = info.w, x.page[4] = again;
             return id(t);
         }, &making});
    c.picture();

    const TogetherEye& e = n.eye;
    history.planarBudget = std::bit_cast<macro::SurfaceRayPlanarBudgetGovernor>(e.cap), history.history[0] = {uint32_t(e.first)}, history.history[1] = {uint32_t(e.second)};
    history.receiverHistory = {uint32_t(e.receivers)}, history.width = e.width, history.height = e.height, history.inputWidth = e.from_width, history.inputHeight = e.from_height;
    history.current = e.now, history.valid = e.valid, history.receiverValid = e.receivers_valid, history.receiverNativeJitterGrid = e.phases;
    if (n.stored) history.receiverSources.assign(sources.begin(), sources.end());
    else history.receiverSources.clear();
    if (!n.picture) return {};
    history.macroStamp = f.macroTemporal, history.macroRigid = f.macroRigidMotion, history.previousJitterUv = history.currentJitterUv;

    const bool found = n.local && n.history;
    stats_.macroTemporalHistoryEligible = n.history && a.involved, stats_.macroTemporalHistoryRejected = n.could && !n.history;
    stats_.macroRigidMotionUsed = n.history && ask.mapped && !n.local, stats_.macroReceiverHistoryUsed = found, stats_.macroReceiverHistoryStored = n.stored;
    stats_.macroReceiverMatchedSources = uint32_t(n.rows), stats_.macroSurfaceRayHistoryMappedSources = uint32_t(n.graphs);
    stats_.macroSurfaceRayPointHistoryMappedSources = uint32_t(n.points), stats_.macroSurfaceRayJitterHistoryMappedSources = n.both_phases ? uint32_t(n.points) : 0u;
    stats_.macroSurfaceRayReintersectionMappedSources = uint32_t(n.looks), stats_.macroSurfaceRayReintersectionSites = uint32_t(n.sites);
    if (n.looks) {
        stats_.macroSurfaceRayReintersectionCap = uint32_t(n.cap), stats_.macroSurfaceRayReintersectionStride = uint32_t(n.stride);
        stats_.macroSurfaceRayReintersectionPhaseCode = uint32_t(n.phase), stats_.macroSurfaceRayReintersectionAdaptive = n.adapts;
        stats_.macroSurfaceRayReintersectionMulti = n.looks > 1, stats_.macroSurfaceRayReintersectionTriangleFaces = uint32_t(n.triangles);
        stats_.macroSurfaceRayReintersectionTriangleTestLimit = uint32_t(n.tests), stats_.macroSurfaceRayReintersectionVirtualNodeLimit = uint32_t(n.nodes);
        stats_.macroSurfaceRayReintersectionVirtualPageBytes = uint32_t(n.page_bytes), stats_.macroSurfaceRayReintersectionVirtualPageReused = n.page_again;
        stats_.macroSurfaceRayReintersectionOwners = {uint32_t(n.owner_a), uint32_t(n.owner_b)};
        stats_.macroSurfaceRayReintersectionProjectedPixels = {uint32_t(n.covers_a), uint32_t(n.covers_b)};
        stats_.macroSurfaceRayReintersectionTimingUsed = n.adapts && n.timed, stats_.macroSurfaceRayReintersectionGpuMs = n.ms;
    }
    stats_.temporalResolved = true, stats_.temporalUpscaled = ask.width > s.width || ask.height > s.height, stats_.temporalJittered = history.jitterActive;
    stats_.jitterPixelX = history.currentJitterUv.x * float(s.width), stats_.jitterPixelY = history.currentJitterUv.y * float(s.height);
    return {uint32_t(n.picture)};
}
} // namespace nemi::render
