#pragma once
// Exact, frame-local inventory of already encoded opaque source commands.
// This is NOT a second visibility/LOD selector. GPU command buffers stay
// borrowed, never mapped on the CPU. Per-source tokens are distinct from
// command ordinals so a CPU STRATA split keeps the same surface owner.
#include "engine/gfx/Gfx.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace aiverse::render::macro {

constexpr uint32_t maxSelectedOpaqueCommands=65536;
enum class SelectedOpaqueKind : uint8_t {
    Mesh, ModelDirect, ModelCanonical, CpuMdi, GpuIndirect, StrataIndirect, GpuIcb
};
enum class SelectedOpaqueBlocker : uint32_t {
    CustomOpaque=1u<<0, Mirror=1u<<1, Outline=1u<<2,
    SceneCapture=1u<<3, SurfaceMrt=1u<<4,
    InvalidCommand=1u<<5, Truncated=1u<<6
};
constexpr uint32_t selectedOpaqueOwner(bool mesh,uint32_t sourceSlot) noexcept {
    // Zero is background. Distinct mesh/model source slots; no wrapping.
    return sourceSlot<0x7fffffffu?
        ((mesh?0x80000000u:0u)|(sourceSlot+1u)):0u;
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
    bool gpuSelected()const noexcept {
        return kind==SelectedOpaqueKind::GpuIndirect||
               kind==SelectedOpaqueKind::StrataIndirect||kind==SelectedOpaqueKind::GpuIcb;
    }
};

inline bool validSelectedOpaqueCommand(const SelectedOpaqueCommand& c) noexcept {
    if(!c.owner||c.owner!=selectedOpaqueOwner(c.kind==SelectedOpaqueKind::Mesh,c.sourceSlot)||
       !c.pipeline.valid()||!c.vertex.valid()||!c.index.valid()||c.macroMode>4)return false;
    switch(c.kind){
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
        return c.icbToken!=0;
    }
    return false;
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

} // namespace aiverse::render::macro
