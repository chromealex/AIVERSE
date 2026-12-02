#pragma once
// Exact, frame-local inventory of already encoded opaque source commands.
// This is NOT a second visibility/LOD selector. GPU command buffers stay
// borrowed, never mapped on the CPU. Per-source tokens are distinct from
// command ordinals so a CPU STRATA split keeps the same surface owner.
#include "engine/gfx/Gfx.h"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace aiverse::render::macro {

struct SurfaceRayBinding;
struct SurfaceRayShaderSource;
constexpr uint32_t maxSelectedOpaqueCommands=65536;
constexpr uint64_t maxSelectedOpaqueReplayDraws=65536;
enum class SelectedOpaqueKind : uint8_t {
    Mesh, ModelDirect, ModelCanonical, CpuMdi, GpuIndirect, StrataIndirect, GpuIcb, CustomOpaque
};
enum class SelectedOpaqueBlocker : uint32_t {
    CustomOpaque=1u<<0, Mirror=1u<<1, Outline=1u<<2,
    SceneCapture=1u<<3, SurfaceMrt=1u<<4,
    InvalidCommand=1u<<5, Truncated=1u<<6
};
constexpr uint32_t selectedOpaqueOwner(bool mesh,uint32_t sourceSlot) noexcept {
    // Zero is background. Disjoint view-local model, custom, and mesh
    // namespaces. Source slots, not draw ordinals, identify a surface.
    return sourceSlot<0x3fffffffu?
        ((mesh?0x80000000u:0u)|(sourceSlot+1u)):0u;
}

constexpr uint32_t selectedCustomOpaqueOwner(uint32_t sourceSlot) noexcept {
    return sourceSlot<0x3fffffffu?(0x40000000u|(sourceSlot+1u)):0u;
}

struct SelectedOpaqueCommand {
    SelectedOpaqueKind kind=SelectedOpaqueKind::ModelDirect;
    uint32_t sourceSlot=0,owner=0;
    gfx::PipelineHandle pipeline{};
    gfx::BufferHandle vertex{},index{};
    // Exact CPU arguments for Mesh, ModelDirect/Canonical and CpuMdi.
    // For GPU-authored draws the command buffer, offset and count below
    // are authoritative; cpu fields must NOT be used as guessed geometry.
    gfx::DrawIndexedIndirectCommand cpu{};
    uint32_t instanceOrdinal=0; // source member within the CPU command
    gfx::BufferHandle gpuArguments{};
    size_t gpuOffset=0;
    uint32_t gpuDrawCount=0,gpuStride=0,icbToken=0;
    uint8_t macroMode=0; // actual bound colour/depth permutation (0..4)
    bool instancePalette=false;
    // ICB replay is allowed only after the renderer proves that the
    // original homogeneous material (including explicitly certified
    // fused MACRO with no LOD alternative) and GPU argument match the
    // actual ICB encoder contract. Token alone is
    // diagnostic; no attempt to replay the original ICB with a new PSO.
    bool icbSourceReplay=false;
    uint32_t customOrdinal=0; // binding record within ONE custom source
    // Only an actually encoded graph PSO can publish these pins. A baked
    // mode-3 draw has neither. GPU STRATA additionally needs the guarded
    // aggregate index bound from the exact selected command buffer.
    std::shared_ptr<const SurfaceRayBinding> surfaceRay;
    std::shared_ptr<const SurfaceRayShaderSource> surfaceRaySource;
    uint32_t surfaceRayIndexBound=0; // guarded GPU STRATA / fixed-range GPU ICB; CPU uses actual command count
    bool gpuSelected()const noexcept {
        return kind==SelectedOpaqueKind::GpuIndirect||
               kind==SelectedOpaqueKind::StrataIndirect||kind==SelectedOpaqueKind::GpuIcb;
    }
};

inline bool validSelectedOpaqueCommand(const SelectedOpaqueCommand& c) noexcept {
    const bool custom=c.kind==SelectedOpaqueKind::CustomOpaque;
    const auto owner=custom?selectedCustomOpaqueOwner(c.sourceSlot):
        selectedOpaqueOwner(c.kind==SelectedOpaqueKind::Mesh,c.sourceSlot);
    if(!c.owner||c.owner!=owner||!c.pipeline.valid()||!c.vertex.valid()||!c.index.valid()||
       c.macroMode>4||(c.icbSourceReplay&&c.kind!=SelectedOpaqueKind::GpuIcb)||(!custom&&c.customOrdinal))return false;
    if(custom&&(c.customOrdinal>=maxSelectedOpaqueCommands||c.cpu.instanceCount!=1||
       c.instanceOrdinal||c.cpu.firstInstance||c.instancePalette||c.macroMode))return false;
    if(bool(c.surfaceRay)!=bool(c.surfaceRaySource)||(!c.surfaceRay&&c.surfaceRayIndexBound))return false;
    if(c.surfaceRay){
        if(c.macroMode!=3||c.instancePalette)return false;
        if(c.kind==SelectedOpaqueKind::StrataIndirect){
            // GPU arguments are authoritative. cpu.instanceCount defaults
            // to one even for an unused CPU record; never interpret it.
            if(!c.surfaceRayIndexBound||c.surfaceRayIndexBound%3u||c.gpuOffset||c.cpu.indexCount)return false;
        }else if(c.kind==SelectedOpaqueKind::GpuIcb){
            // No token-only graph receipt; replay borrows the certified
            // original single-instance, fixed-range GPU argument.
            if(!c.icbSourceReplay||!c.surfaceRayIndexBound||c.surfaceRayIndexBound%3u||c.cpu.indexCount)return false;
        }else if(c.surfaceRayIndexBound||
                 (c.kind!=SelectedOpaqueKind::ModelDirect&&c.kind!=SelectedOpaqueKind::ModelCanonical&&
                  c.kind!=SelectedOpaqueKind::CpuMdi))return false;
    }
    switch(c.kind){
    case SelectedOpaqueKind::CustomOpaque:
    case SelectedOpaqueKind::Mesh:
    case SelectedOpaqueKind::ModelDirect:
    case SelectedOpaqueKind::ModelCanonical:
    case SelectedOpaqueKind::CpuMdi:
        return c.cpu.indexCount&&c.cpu.instanceCount&&c.instanceOrdinal<c.cpu.instanceCount&&
               !c.gpuArguments.valid()&&!c.gpuOffset&&!c.gpuDrawCount&&!c.gpuStride&&!c.icbToken;
    case SelectedOpaqueKind::GpuIndirect:
    case SelectedOpaqueKind::StrataIndirect:
        return c.gpuArguments.valid()&&c.gpuDrawCount&&!(c.gpuOffset%4u)&&
               c.gpuStride>=sizeof(gfx::DrawIndexedIndirectCommand)&&!(c.gpuStride%4u)&&
               !c.icbToken&&(c.kind!=SelectedOpaqueKind::GpuIndirect||c.gpuDrawCount==1);
    case SelectedOpaqueKind::GpuIcb:
        if(!c.icbToken)return false;
        if(!c.icbSourceReplay)
            return !c.gpuArguments.valid()&&!c.gpuOffset&&!c.gpuDrawCount&&!c.gpuStride;
        return !c.instancePalette&&c.gpuArguments.valid()&&
               !(c.gpuOffset%sizeof(gfx::DrawIndexedIndirectCommand))&&
               c.gpuDrawCount==1&&c.gpuStride==sizeof(gfx::DrawIndexedIndirectCommand);
    }
    return false;
}

// Exact packed CPU MDI work (including all instances) before choosing an
// optional graph PSO. Preserve output on malformed coverage or overflow.
inline bool surfaceRayMdiIndexCount(std::span<const gfx::DrawIndexedIndirectCommand> commands,
        uint32_t members,uint64_t& indices)noexcept{
    if(!members||commands.empty()||commands.size()>members)return false;
    uint32_t next=0;uint64_t total=0;
    for(const auto& c:commands){
        if(c.firstInstance!=next||!c.instanceCount||c.instanceCount>members-next||
           !c.indexCount||c.indexCount%3u||c.baseVertex<0)return false;
        const uint64_t n=uint64_t(c.indexCount)*c.instanceCount;
        if(n>UINT64_MAX-total)return false;
        total+=n;next+=c.instanceCount;
    }
    if(next!=members)return false;
    indices=total;return true;
}

// A short-lived request/receipt for a shared graph PSO. The actual source
// members are pinned individually, not inferred from the first material.
// A nonempty source is only a successful BIND; the caller must encode the
// exact original commands before publishing a selected receipt.
struct SurfaceRayBatchReceipt {
    uint64_t requestedIndices=0;
    uint32_t icbGroup=UINT32_MAX; // UINT32_MAX means CPU MDI
    std::shared_ptr<const SurfaceRayShaderSource> source;
    std::vector<std::shared_ptr<const SurfaceRayBinding>> members;
    void clearBound()noexcept{source.reset();members.clear();}
};

// Validate both possible authored near/far commands, before borrowing
// the actual GPU-selected argument. The GPU generator only switches
// these records and sets instanceCount to zero when culled. Stronger
// vertex-stride validation also satisfies Metal ICB's min-stride guard.
// No generated command is read back or reconstructed.
inline bool validIcbSourceCommand(const gfx::DrawIndexedIndirectCommand& a,
        size_t indexBytes,size_t vertexBytes,size_t vertexStride) noexcept {
    const size_t indexCapacity=indexBytes/sizeof(uint32_t);
    return vertexStride&&indexCapacity<=UINT32_MAX&&a.indexCount&&
           a.instanceCount==1&&!a.firstInstance&&a.baseVertex>=0&&
           size_t(a.firstIndex)<=indexCapacity&&a.indexCount<=indexCapacity-a.firstIndex&&
           size_t(a.baseVertex)<vertexBytes/vertexStride;
}
inline bool attachIcbSourceReplay(gfx::Device& dev,SelectedOpaqueCommand& cmd,
        gfx::BufferHandle arguments,uint32_t source,
        std::span<const gfx::DrawIndexedIndirectCommand> alternatives,size_t vertexStride,
        bool certifiedFusedMacro=false) {
    if(cmd.kind!=SelectedOpaqueKind::GpuIcb||cmd.icbSourceReplay||!cmd.icbToken||
       (cmd.macroMode&&(!certifiedFusedMacro||alternatives.size()!=1))||
       cmd.instancePalette||!validSelectedOpaqueCommand(cmd)||
       dev.info().backend!=gfx::Backend::Metal||!dev.supportsGpuAuthoredIndirectDraw()||
       alternatives.empty()||alternatives.size()>2||!arguments.valid()||
       arguments==cmd.vertex||arguments==cmd.index)return false;
    gfx::BufferInfo vb{},ib{},args{};
    if(!dev.bufferInfo(cmd.vertex,vb)||!dev.bufferInfo(cmd.index,ib)||
       !dev.bufferInfo(arguments,args))return false;
    const uint64_t offset=uint64_t(source)*sizeof(gfx::DrawIndexedIndirectCommand);
    if(offset>args.logicalBytes||sizeof(gfx::DrawIndexedIndirectCommand)>args.logicalBytes-offset)return false;
    for(const auto& a:alternatives)
        if(!validIcbSourceCommand(a,ib.logicalBytes,vb.logicalBytes,vertexStride))return false;
    auto next=cmd;
    next.gpuArguments=arguments;next.gpuOffset=size_t(offset);
    next.gpuDrawCount=1;next.gpuStride=sizeof(gfx::DrawIndexedIndirectCommand);
    next.icbSourceReplay=true;
    if(!validSelectedOpaqueCommand(next))return false;
    cmd=next;return true;
}

// Only an armed main opaque view can add commands. On any failure mark
// the entire inventory incomplete, never publish a partial draw set as
// the full opaque scene. Reuse CPU capacity across views, no GPU ownership.
class SelectedOpaqueCommands {
public:
    bool begin(uint32_t cap=maxSelectedOpaqueCommands){
        if(!cap||cap>maxSelectedOpaqueCommands)return false;
        clear();cap_=cap;return true;
    }
    void clear() noexcept {commands_.clear();cap_=blockers_=0;sealed_=false;}
    bool active()const noexcept{return cap_&&!sealed_;}
    void block(SelectedOpaqueBlocker b)noexcept{if(active())blockers_|=uint32_t(b);}
    bool append(const SelectedOpaqueCommand& c){
        if(!active())return false;
        if(!validSelectedOpaqueCommand(c)){block(SelectedOpaqueBlocker::InvalidCommand);return false;}
        if(commands_.size()>=cap_){block(SelectedOpaqueBlocker::Truncated);return false;}
        commands_.push_back(c);return true;
    }
    bool seal()noexcept {
        if(!active())return false;
        sealed_=true;return complete();
    }
    bool complete()const noexcept{return sealed_&&cap_&&!blockers_;}
    uint32_t blockers()const noexcept{return blockers_;}
    std::span<const SelectedOpaqueCommand> commands()const noexcept{return commands_;}
private:
    uint32_t cap_=0,blockers_=0;
    bool sealed_=false;
    std::vector<SelectedOpaqueCommand> commands_;
};

// A separate cap on actual replay draw attempts, including the worst-case
// command count of GPU-selected clusters. Raster-site budgets alone do not
// bound a scene with many overlapping primitives.
struct SelectedOpaqueReplayBudget {
    uint64_t remainingDraws=maxSelectedOpaqueReplayDraws;
    bool requireCheckedDraws=false; // production uses strict native RHI encode status
};

inline bool selectedOpaqueReplayCost(gfx::Device& dev,
        std::span<const SelectedOpaqueCommand> commands,uint64_t& out) {
    if(!dev.gpuHealthy()||commands.empty()||commands.size()>maxSelectedOpaqueCommands)return false;
    uint64_t cost=0;
    for(const auto& c:commands){
        if(!validSelectedOpaqueCommand(c)||(c.kind==SelectedOpaqueKind::GpuIcb&&!c.icbSourceReplay))return false;
        if(c.gpuSelected()){
            if((c.kind==SelectedOpaqueKind::GpuIndirect||c.kind==SelectedOpaqueKind::GpuIcb)&&
               !dev.supportsGpuAuthoredIndirectDraw())return false;
            if(c.kind==SelectedOpaqueKind::GpuIcb&&dev.info().backend!=gfx::Backend::Metal)return false;
            if(c.kind==SelectedOpaqueKind::StrataIndirect&&!dev.supportsMultiDrawIndirect())return false;
            gfx::BufferInfo info{};
            const uint64_t extent=uint64_t(c.gpuDrawCount-1u)*c.gpuStride+
                sizeof(gfx::DrawIndexedIndirectCommand);
            if(!dev.bufferInfo(c.gpuArguments,info)||c.gpuOffset>info.logicalBytes||
               extent>info.logicalBytes-c.gpuOffset)return false;
            cost+=c.gpuDrawCount;
        }else ++cost;
    }
    out=cost;return true;
}

// Submit only from inside the scratch tile pass. Bind must provide the
// compatible replay shader and all original per-source material/deformation
// data, selecting the recorded source member (CPU MDI firstInstance +
// instanceOrdinal). It binds a SINGLE source instance, never the original
// instanced array; the shader must ignore the indirect instance ordinal.
// This function owns geometry submission, so Bind must not draw, mutate
// selected buffers, open/close passes or reselect LOD. GPU-authored single
// and STRATA packets must be the same original 0/1-instance arguments,
// retained through the fence. Only validated ordinary ICB members can
// replay through their original GPU-authored single-draw arguments.
// An ICB token alone is deliberately rejected.
// False means the scratch pass is incomplete, not permission to composite.
template<class Bind>
bool replaySelectedOpaqueCommands(gfx::Device& dev,
        std::span<const SelectedOpaqueCommand> commands,
        SelectedOpaqueReplayBudget& budget,Bind&& bind) {
    uint64_t cost=0;
    if(!selectedOpaqueReplayCost(dev,commands,cost)||cost>budget.remainingDraws)return false;
    for(const auto& c:commands){
        const uint64_t charge=c.gpuSelected()?c.gpuDrawCount:1u;
        budget.remainingDraws-=charge;
        if(!bind(dev,c)||!dev.gpuHealthy())return false;
        dev.setVertexBuffer(c.vertex);dev.setIndexBuffer(c.index);
        bool encoded=true;
        switch(c.kind){
        case SelectedOpaqueKind::CustomOpaque:
        case SelectedOpaqueKind::Mesh:
        case SelectedOpaqueKind::ModelDirect:
            if(budget.requireCheckedDraws)encoded=dev.drawIndexedChecked(c.cpu.indexCount,c.cpu.firstIndex,c.cpu.baseVertex,1,false);
            else dev.drawIndexed(c.cpu.indexCount,c.cpu.firstIndex,c.cpu.baseVertex,1);
            break;
        case SelectedOpaqueKind::ModelCanonical:
        case SelectedOpaqueKind::CpuMdi:
            if(budget.requireCheckedDraws)encoded=dev.drawIndexedChecked(c.cpu.indexCount,c.cpu.firstIndex,c.cpu.baseVertex,1,true);
            else dev.drawIndexedCanonical(c.cpu.indexCount,c.cpu.firstIndex,c.cpu.baseVertex,1);
            break;
        case SelectedOpaqueKind::GpuIndirect:
        case SelectedOpaqueKind::GpuIcb:
            encoded=dev.drawIndexedGpuIndirect(c.gpuArguments,c.gpuOffset);break;
        case SelectedOpaqueKind::StrataIndirect:
            encoded=dev.drawIndexedIndirect(c.gpuArguments,c.gpuOffset,c.gpuDrawCount,c.gpuStride);break;
        }
        if(!encoded||!dev.gpuHealthy())return false;
    }
    return true;
}

} // namespace aiverse::render::macro
