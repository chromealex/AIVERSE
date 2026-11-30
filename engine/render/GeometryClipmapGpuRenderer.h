// Opt-in RHI clipmap geometry and bounded, fence-safe atlas owner.
// No backend-specific API calls, no ownership of terrain or the graphics device.
#pragma once
#include "engine/render/GeometryClipmapMaskedCoverage.h"
#include "engine/render/GeometryClipmapGpuShaders.h"
#include "engine/render/GeometryClipmapHeightRhi.h"
#include <cassert>
#include <memory>
#include <string>

namespace aiverse::render {

enum class GeometryClipmapGpuPass { Colour, DepthOnly };
struct GeometryClipmapGpuStats {
    uint64_t immutableBufferBytes=0, atlasBytes=0, uploadBytes=0;
    uint64_t uploadRectangles=0, drawCalls=0, triangles=0, deferred=0;
    uint32_t residentAtlases=0;
    uint64_t blockTests=0,blocksOmitted=0;
};

// A capture can retain this immutable token but cannot edit the backing atlas.
// The same owner must execute every draw that uses the token, so every read
// is associated with the actual current GPU submission fence.
struct GeometryClipmapGpuView {
    GeometryClipmapHeightWindow window;
    uint64_t observerId=0;
};
using GeometryClipmapGpuLease=std::shared_ptr<const GeometryClipmapGpuView>;

class GeometryClipmapGpuRenderer final {
    struct Slot {
        gfx::TextureHandle texture{};
        std::optional<GeometryClipmapHeightWindow> window;
        GeometryClipmapGpuLease view;
        uint64_t fence=0,observerId=0;
        size_t bytes=0;
    };
public:
    explicit GeometryClipmapGpuRenderer(GeometryClipmapSettings settings={},uint32_t capacity=6)
        : settings_(settings) {
        validateGeometryClipmapSettings(settings_);
        if(!capacity||capacity>32)
            throw std::invalid_argument("GeometryClipmap GPU atlas capacity");
        slots_.resize(capacity);
    }
    GeometryClipmapGpuRenderer(const GeometryClipmapGpuRenderer&)=delete;
    GeometryClipmapGpuRenderer& operator=(const GeometryClipmapGpuRenderer&)=delete;
    // GPU handles never implicitly outlive their Device or a capture callback.
    // The host must successfully shut down on the graphics owner thread.
    ~GeometryClipmapGpuRenderer() {assert(!device_ && "GeometryClipmap explicit shutdown required");}

    const GeometryClipmapSettings& settings() const noexcept {return settings_;}
    const GeometryClipmapGpuStats& stats() const noexcept {return stats_;}
    bool initialized() const noexcept {return ready_;}
    gfx::PixelFormat colourFormat() const noexcept {return colourFormat_;}
    const void* sourceIdentity()const noexcept{return sourceIdentity_;}
    const GeometryClipmapBlockTemplates* blockTemplates()const noexcept{return ready_?blockTemplates_.get():nullptr;}
    bool owns(const GeometryClipmapGpuLease& view) const noexcept {
        if(!view||!ready_)return false;
        return std::any_of(slots_.begin(),slots_.end(),[&](const auto& slot){
            return slot.view==view&&slot.window&&*slot.window==view->window&&slot.texture.valid();
        });
    }

    // Inside a recording frame but before any render pass. Failed partial
    // initialization retains its allocations until safe explicit shutdown.
    // No implicit retry, GPU idle wait or backend-specific resource escape.
    bool initialize(gfx::Device& d,gfx::PixelFormat format=gfx::PixelFormat::RGBA8) {
        if(device_)return device_==&d && ready_ && colourFormat_==format;
        const auto fence=d.gpuSubmissionFence();
        if(!fence||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||
           !d.supports(gfx::PixelFormat::R32F)||
           !d.supportsTextureDimension(gfx::TextureDimension::Texture2DArray)||
           (format!=gfx::PixelFormat::RGBA8&&format!=gfx::PixelFormat::RGBA8_sRGB&&
            format!=gfx::PixelFormat::RGBA16F)||!d.supports(format))
            return false;
        auto topology=std::make_unique<GeometryClipmapBlockTemplates>(settings_.quarterCells);
        std::vector<std::array<float,2>> verts;
        const uint32_t side=4*settings_.quarterCells+1;
        verts.reserve(size_t(side)*side);
        for(uint32_t i=0;i<side*side;++i) {
            const auto v=topology->vertex(i);
            verts.push_back({float(v.x),float(v.z)});
        }
        size_t bytes=verts.size()*sizeof(verts[0]);
        for(uint32_t i=0;i<5;++i)
            bytes+=topology->indices(static_cast<GeometryClipmapTopology>(i)).size_bytes();
        auto budget=d.acquireGpuAllocationBudget();
        if(!budget||!budget->reserve(bytes))return false;
        budget_=std::move(budget);meshCharge_=bytes;device_=&d;
        colourFormat_=format;lastFence_=fence;
        gfx::BufferDesc bd{};
        bd.type=gfx::BufferType::Vertex;
        bd.usage=gfx::Usage::Immutable;
        bd.size=verts.size()*sizeof(verts[0]);bd.data=verts.data();
        bd.label="GeometryClipmap immutable lattice";
        vertex_=d.createBuffer(bd);
        if(!vertex_.valid())return false;
        bd.type=gfx::BufferType::Index;bd.label="GeometryClipmap immutable topology";
        for(uint32_t i=0;i<5;++i) {
            const auto idx=topology->indices(static_cast<GeometryClipmapTopology>(i));
            bd.size=idx.size_bytes();bd.data=idx.data();
            index_[i]=d.createBuffer(bd);
            counts_[i]=uint32_t(idx.size());
            if(!index_[i].valid())return false;
        }
        blockTemplates_=std::move(topology);
        stats_.immutableBufferBytes=bytes;
        gfx::ShaderDesc sd{};
        sd.glslVertex=shaders::kGeometryClipmapVS;
        sd.glslFragment=shaders::kGeometryClipmapFS;
        sd.msl=shaders::kGeometryClipmapMSL;
        sd.textureSlots=1;sd.uniformSlots=1;sd.label="GeometryClipmap surface";
        sd.linearTarget=format==gfx::PixelFormat::RGBA16F;
        colourShader_=d.createShader(sd);
        if(!colourShader_.valid())return false;
        depthSource_=std::string("#define AIVERSE_CLIPMAP_DEPTH_ONLY 1\n")+shaders::kGeometryClipmapMSL;
        sd.glslFragment=shaders::kGeometryClipmapDepthFS;
        sd.msl=depthSource_.c_str();sd.label="GeometryClipmap depth";
        sd.linearTarget=false;
        depthShader_=d.createShader(sd);
        if(!depthShader_.valid())return false;
        gfx::PipelineDesc pd{};
        pd.shader=colourShader_;pd.attrCount=1;
        pd.attrs[0]={0,gfx::VertexFormat::Float2,0};
        pd.stride=sizeof(std::array<float,2>);
        pd.indexType=gfx::IndexType::UInt32;
        // Diagnostic geometry uses both sides, independent of backend winding.
        // Production raster policy can tighten culling after parity testing.
        pd.cull=gfx::CullMode::None;
        pd.colorFormat=format;pd.label="GeometryClipmap surface";
        colourPipeline_=d.createPipeline(pd);
        if(!colourPipeline_.valid())return false;
        pd.shader=depthShader_;pd.colorWrite=false;pd.depthOnly=true;
        pd.colorFormat=gfx::PixelFormat::RGBA8;pd.label="GeometryClipmap depth";
        depthPipeline_=d.createPipeline(pd);
        ready_=depthPipeline_.valid();
        return ready_;
    }

    // One world cache per renderer/config; pass the same world source on all
    // calls. A new source or rollback must change its presentation epoch.
    // Exact already-published snapshots may be shared even while in flight.
    // Dirty uploads only mutate slots with no capture leases AND completed GPU
    // use. At capacity, return no lease rather than stall or reuse live memory.
    GeometryClipmapGpuLease prepare(gfx::Device& d,GeometryClipmapHeightPages& pages,
            uint64_t observerId,const GeometryClipmapPlan& plan,
            size_t maxTexels=kGeometryClipmapMaxHeightTexels) {
        if(!usable(d)||!observerId||!d.canUpdateSharedBuffers())return defer();
        if(plan.count!=settings_.levels||plan.quarterCells!=settings_.quarterCells||
           plan.levels[0].spacingCm!=settings_.baseSpacingCm)
            throw std::invalid_argument("GeometryClipmap GPU plan/config mismatch");
        validateGeometryClipmapHeightPlan(plan,pages.worldLimitCm());
        if(source_ && source_!=&pages)
            throw std::invalid_argument("GeometryClipmap GPU renderer belongs to another world cache");
        source_=&pages;sourceIdentity_=pages.sourceIdentity();
        const auto stamp=pages.stamp();
        if(d.warmPipelineColorStatus(colourPipeline_,colourFormat_)!=
           gfx::Device::PipelineColorWarmStatus::Ready)return defer();
        for(auto& slot:slots_)
            if(slot.view && slot.view->observerId==observerId &&
               slot.window && slot.window->plan==plan && slot.window->stamp==stamp)
                return slot.view;
        const auto completed=d.gpuCompletedFence();
        Slot* chosen=nullptr;
        int best=-1;
        for(auto& slot:slots_) {
            if(slot.view&&slot.view.use_count()>1)continue;
            if(slot.fence&&slot.fence>completed)continue;
            // Keep scrolling history where possible. A fresh slot may need
            // a full initial fill; don't allocate it if the texel budget fails.
            const int score=slot.window&&slot.observerId==observerId&&
                pages.canReuse(slot.window->stamp)?3:slot.texture.valid()?2:1;
            if(score>best){best=score;chosen=&slot;}
        }
        if(!chosen)return defer();
        auto& slot=*chosen;
        auto batch=prepareGeometryClipmapHeights(pages,plan,slot.window,maxTexels);
        if(!batch)return defer();
        auto next=std::make_shared<const GeometryClipmapGpuView>(
            GeometryClipmapGpuView{batch->after,observerId});
        const auto fence=d.gpuSubmissionFence();
        if(!slot.texture.valid()) {
            const auto desc=geometryClipmapHeightTextureDesc(settings_);
            const size_t bytes=size_t(desc.width)*desc.height*desc.arrayLayers*sizeof(float);
            if(!budget_->reserve(bytes))return defer();
            try {slot.texture=d.createTexture(desc);}
            catch(...) {budget_->retire(bytes,0);throw;}
            if(!slot.texture.valid()){budget_->retire(bytes,0);return defer();}
            slot.bytes=bytes;stats_.atlasBytes+=bytes;++stats_.residentAtlases;
            slot.fence=fence;lastFence_=std::max(lastFence_,fence);
        }
        slot.view.reset();
        // Track transfers even on partial failure; successful submission
        // does not imply completion. Do not retain an invalid publication.
        slot.fence=fence;lastFence_=std::max(lastFence_,fence);
        bool ok=false;
        try {
            ok=publishGeometryClipmapHeightTexture(d,slot.texture,settings_,pages,
                                                   *batch,slot.window,true);
        } catch(...) {slot.window.reset();throw;}
        if(!ok||!d.gpuHealthy()){slot.window.reset();return defer();}
        slot.observerId=observerId;slot.view=std::move(next);
        stats_.uploadBytes+=batch->metres.size()*sizeof(float);
        stats_.uploadRectangles+=batch->uploads.size();
        return slot.view;
    }

    // Borrowed lease pins the atlas and its immutable window across captures.
    // The caller supplies the pass-specific matrix in the same rebased
    // coordinate system and matching target format/sample count (currently 1).
    // No allocations, uploads or GPU waits inside the draw callback.
    bool draw(gfx::Device& d,const GeometryClipmapGpuLease& view,
            const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,
            GeometryClipmapGpuPass pass=GeometryClipmapGpuPass::Colour,
            float morphCells=2.f,std::array<float,3> colour={0.28f,0.36f,0.19f}) {
        if(!usable(d)||!view)return false;
        Slot* slot=nullptr;
        for(auto& candidate:slots_)
            if(candidate.view==view){slot=&candidate;break;}
        if(!slot||!slot->texture.valid()||!slot->window||*slot->window!=view->window)
            return false;
        if(pass!=GeometryClipmapGpuPass::Colour&&pass!=GeometryClipmapGpuPass::DepthOnly)return false;
        const auto& p=view->window.plan;
        // Validate ALL uniforms/topologies before encoding the first draw.
        std::array<GeometryClipmapDrawUniforms,kGeometryClipmapMaxLevels> uniforms{};
        for(uint32_t i=0;i<p.count;++i) {
            const auto variant=static_cast<uint32_t>(p.levels[i].topology);
            if(variant>=index_.size()||!index_[variant].valid())return false;
            uniforms[i]=makeGeometryClipmapDrawUniforms(p,i,vp,origin,morphCells,colour);
        }
        const auto fence=d.gpuSubmissionFence();
        slot->fence=std::max(slot->fence,fence);lastFence_=std::max(lastFence_,fence);
        d.setPipeline(pass==GeometryClipmapGpuPass::Colour?colourPipeline_:depthPipeline_);
        d.setVertexBuffer(vertex_);
        d.setTexture(0,slot->texture);
        for(uint32_t i=0;i<p.count;++i) {
            const auto variant=static_cast<uint32_t>(p.levels[i].topology);
            d.setIndexBuffer(index_[variant]);
            d.setUniforms(0,&uniforms[i],sizeof uniforms[i]);
            d.drawIndexed(counts_[variant]);
            ++stats_.drawCalls;stats_.triangles+=counts_[variant]/3;
        }
        return d.gpuHealthy(); // encode status, not GPU execution proof
    }

    // Validate the immutable range selection before scene submission. The
    // planner/host is responsible for matching this mask to its suppressed
    // terrain cells and the canonical sample snapshot. Not a public wire ABI.
    bool ownsMasked(const GeometryClipmapGpuLease& view,
                    const GeometryClipmapMaskedPlan& mask)const {
        if(!owns(view)||!blockTemplates_||!mask.selected()||mask.window!=view->window||
           mask.blocks.empty()||mask.suppressed.empty()||!mask.coverageVersion)return false;
        const auto& p=view->window.plan;
        std::optional<std::pair<uint32_t,uint32_t>> previous;
        for(const auto& draw:mask.blocks) {
            if(draw.level>=p.count||draw.minHeightCm>draw.maxHeightCm||
               !clipmap_coverage_detail::validHeight(draw.minHeightCm)||
               !clipmap_coverage_detail::validHeight(draw.maxHeightCm)||
               draw.block>=blockTemplates_->blocks(p.levels[draw.level].topology).size())
                return false;
            const auto key=std::pair{draw.level,draw.block};
            if(previous&&*previous>=key)return false;
            previous=key;
        }
        return true;
    }

    // Same immutable VB/IB and atlas as the full path, no new uploads.
    // Masked seams are certified without spatial morph. Coalesce each
    // contiguous run; trim invisible leading/trailing blocks independently
    // for the active view/light matrix. Interior invisible blocks may remain
    // in the run deliberately to avoid increasing the draw-call count.
    bool drawMasked(gfx::Device& d,const GeometryClipmapGpuLease& view,
            const GeometryClipmapMaskedPlan& mask,
            const std::array<float,16>& vp,GeometryClipmapRenderOriginCm origin,
            GeometryClipmapGpuPass pass=GeometryClipmapGpuPass::Colour,
            std::array<float,3> colour={0.28f,0.36f,0.19f}) {
        if(!usable(d)||!ownsMasked(view,mask)||
           (pass!=GeometryClipmapGpuPass::Colour&&pass!=GeometryClipmapGpuPass::DepthOnly))
            return false;
        Slot* slot=nullptr;
        for(auto& candidate:slots_)if(candidate.view==view){slot=&candidate;break;}
        if(!slot)return false;
        const auto& p=view->window.plan;
        std::array<GeometryClipmapDrawUniforms,kGeometryClipmapMaxLevels> uniforms{};
        for(uint32_t i=0;i<p.count;++i)
            uniforms[i]=makeGeometryClipmapDrawUniforms(p,i,vp,origin,0,colour);
        const auto fence=d.gpuSubmissionFence();
        slot->fence=std::max(slot->fence,fence);lastFence_=std::max(lastFence_,fence);
        d.setPipeline(pass==GeometryClipmapGpuPass::Colour?colourPipeline_:depthPipeline_);
        d.setVertexBuffer(vertex_);d.setTexture(0,slot->texture);
        uint32_t boundLevel=std::numeric_limits<uint32_t>::max();
        for(size_t begin=0;begin<mask.blocks.size();) {
            size_t end=begin+1;
            const uint32_t level=mask.blocks[begin].level;
            while(end<mask.blocks.size()&&mask.blocks[end].level==level&&
                  mask.blocks[end].block==mask.blocks[end-1].block+1)++end;
            const auto& l=p.levels[level];
            const auto blocks=blockTemplates_->blocks(l.topology);
            size_t firstVisible=end,lastVisible=end;
            for(size_t i=begin;i<end;++i) {
                ++stats_.blockTests;
                const auto& item=mask.blocks[i];
                if(geometryClipmapBlockVisible(l,blocks[item.block],item,vp,origin,d.info().clipDepthZeroToOne)) {
                    if(firstVisible==end)firstVisible=i;
                    lastVisible=i;
                }
            }
            if(firstVisible==end)stats_.blocksOmitted+=end-begin;
            else {
                stats_.blocksOmitted+=(firstVisible-begin)+(end-1-lastVisible);
                const auto& first=blocks[mask.blocks[firstVisible].block];
                const auto& last=blocks[mask.blocks[lastVisible].block];
                const uint32_t count=last.firstIndex+last.indexCount-first.firstIndex;
                if(boundLevel!=level) {
                    const auto variant=static_cast<uint32_t>(l.topology);
                    d.setIndexBuffer(index_[variant]);
                    d.setUniforms(0,&uniforms[level],sizeof uniforms[level]);
                    boundLevel=level;
                }
                d.drawIndexed(count,first.firstIndex);
                ++stats_.drawCalls;stats_.triangles+=count/3;
            }
            begin=end;
        }
        return d.gpuHealthy();
    }

    // Between frames. A nonblocking release is possible once all recorded
    // use is completed. Explicit allowIdle is for host shutdown only.
    // A surviving capture lease always blocks destruction, even after idle.
    bool shutdown(gfx::Device& d,bool allowIdle=false) {
        if(!device_)return true;
        if(device_!=&d||d.gpuSubmissionFence())return false;
        for(const auto& slot:slots_)if(slot.view&&slot.view.use_count()>1)return false;
        if(lastFence_>d.gpuCompletedFence()&&(!allowIdle||!d.waitForResourceIdle()))return false;
        for(auto& slot:slots_) {
            if(slot.texture.valid())d.destroyTexture(slot.texture);
            if(slot.bytes)budget_->retire(slot.bytes,0);
            slot={};
        }
        if(colourPipeline_.valid())d.destroyPipeline(colourPipeline_);
        if(depthPipeline_.valid())d.destroyPipeline(depthPipeline_);
        if(colourShader_.valid())d.destroyShader(colourShader_);
        if(depthShader_.valid())d.destroyShader(depthShader_);
        if(vertex_.valid())d.destroyBuffer(vertex_);
        for(auto& handle:index_)if(handle.valid())d.destroyBuffer(handle);
        if(meshCharge_)budget_->retire(meshCharge_,0);
        budget_.reset();meshCharge_=0;lastFence_=0;
        colourPipeline_={};depthPipeline_={};colourShader_={};depthShader_={};
        vertex_={};index_={};counts_={};source_=nullptr;sourceIdentity_=nullptr;device_=nullptr;ready_=false;
        stats_={};depthSource_.clear();blockTemplates_.reset();
        return true;
    }
private:
    bool usable(gfx::Device& d)const {
        return ready_&&device_==&d&&d.gpuHealthy()&&d.gpuSubmissionFence()!=0;
    }
    GeometryClipmapGpuLease defer(){++stats_.deferred;return {};}
    GeometryClipmapSettings settings_;
    std::unique_ptr<GeometryClipmapBlockTemplates> blockTemplates_;
    gfx::Device* device_=nullptr;
    GeometryClipmapHeightPages* source_=nullptr;
    const void* sourceIdentity_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    gfx::PixelFormat colourFormat_=gfx::PixelFormat::RGBA8;
    gfx::BufferHandle vertex_{};
    std::array<gfx::BufferHandle,5> index_{};
    std::array<uint32_t,5> counts_{};
    gfx::ShaderHandle colourShader_{},depthShader_{};
    gfx::PipelineHandle colourPipeline_{},depthPipeline_{};
    std::string depthSource_;
    std::vector<Slot> slots_;
    size_t meshCharge_=0;
    uint64_t lastFence_=0;
    bool ready_=false;
    GeometryClipmapGpuStats stats_{};
};

} // namespace aiverse::render
