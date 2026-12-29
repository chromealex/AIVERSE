// The C++ side of engine/fledge/sculpt_ids.fdg.
#include "SculptGpuIdPass.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/vivid.h"
#include "engine/render/PoseCalls.h"

namespace nemi::vivid {
using namespace fledge::detail;
using fledge::detail::given;
namespace {
constexpr std::size_t kCorners=3000000u;

using Row=std::array<std::int64_t,320>;
fl_arr_long own(const Row& row) {return {const_cast<std::int64_t*>(row.data()),std::int64_t(row.size())};}
std::int64_t address(const void* p) {return std::int64_t(reinterpret_cast<std::intptr_t>(p));}

fl_arr_f32 numbers(const SculptGpuMaskUniform& look) {
    static_assert(sizeof(SculptGpuMaskUniform)==12*sizeof(float));
    return {const_cast<float*>(look.alpha),12};
}

::SculptStream stream(const SculptGpuVertexSource& s) {
    ::SculptStream out{};
    const auto at=[](const auto& list){return list.empty()?0:address(list.data());};
    out.indices=at(s.indices),out.skins=at(s.influences),out.joints=at(s.jointMatrices),out.places=at(s.maskInputs);
    out.numbers=address(&s.params),out.look=address(&s.maskUniform);
    out.vertices=int(s.actualVertexOverride.id),out.picture=int(s.maskBaseTexture.id);
    out.corners=int(s.params.count),out.points=int(s.params.vertices),out.bones=int(s.jointMatrices.size());
    out.skinned=s.params.skinned!=0,out.holes=s.maskedSelection;
    return out;
}

// Whether the numbers for the card are about the mesh that `solid` and `holes` were made from.
bool follows(const SculptGpuVertexSource& s,const render::Model& model,std::size_t mesh,std::span<const SculptGpuIdVertex> solid,
             std::span<const SculptGpuMaskBatch> holes) {
    const std::size_t points=model.vertices.size();
    std::size_t count=solid.size();
    for(const auto& batch:holes)count+=batch.vertices.size();
    if(!s.actualVertexOverride.valid() || s.sourceVertexCount!=points || s.params.vertices!=points || !count || s.params.count!=count ||
       s.indices.size()!=count || s.params.skinned!=(s.jointMatrices.empty()?0u:1u) || s.params.jointMatrices!=s.jointMatrices.size() ||
       (s.params.skinned && s.influences.size()!=points) ||
       (s.maskedSelection?holes.empty() || !solid.empty() || !s.maskBaseTexture.valid() || s.maskInputs.size()!=points
                         :!holes.empty() || !s.maskInputs.empty()))return false;
    std::vector<::SculptPart> parts;
    for(const auto& primitive:model.meshes[mesh].primitives) {
        ::SculptPart part{};
        part.first=int(primitive.firstIndex),part.count=int(primitive.indexCount);
        parts.push_back(part);
    }
    if(!nemi_fdg_sculpt_ids_follows(items(std::span(s.indices)),items(std::span(model.indices)),items(std::span(parts)),items(solid),
                                    items(std::span(s.influences)),items(std::span(s.jointMatrices)),items(std::span(s.maskInputs)),int(points)))
        return false;
    int from=0;
    for(const auto& batch:holes) {
        if(batch.baseTexture!=s.maskBaseTexture ||
           !nemi_fdg_sculpt_ids_holes_follow(items(std::span(s.indices)),from,items(std::span(batch.vertices)),items(std::span(s.maskInputs)),
                                             numbers(batch.uniform),numbers(s.maskUniform)))return false;
        from+=int(batch.vertices.size());
    }
    return true;
}
} // namespace

SculptGpuIdPass::SculptGpuIdPass()=default;
SculptGpuIdPass::~SculptGpuIdPass()=default;

bool SculptGpuIdPass::initialize(gfx::Device& device) {
    if(door_)return false;
    auto door=std::make_unique<gfx::DeviceDoor>(device);
    const auto kernel=compute::vivid::sculptCorners(),holes=compute::vivid::sculptMaskedCorners();
    namespace solid=render::sculpt_id;
    namespace mask=render::sculpt_mask;
    const ThreadMemory memory;
    if(!nemi_fdg_sculpt_ids_open(door->door(),own(row_),given(solid::kVertex),given(solid::kFragment),given(solid::kMetal),given(mask::kVertex),
                                 given(mask::kFragment),given(mask::kMetal),const_cast<compute::Kernel*>(&kernel),
                                 const_cast<compute::Kernel*>(&holes)))return false;
    door_=std::move(door);
    return true;
}

bool SculptGpuIdPass::supported() const noexcept {return nemi_fdg_sculpt_ids_is_open(own(row_));}
bool SculptGpuIdPass::supportsActualGpuVertexStream() const noexcept {return nemi_fdg_sculpt_ids_kernel(own(row_),false);}
bool SculptGpuIdPass::supportsActualGpuMaskedStream() const noexcept {return nemi_fdg_sculpt_ids_kernel(own(row_),true);}
bool SculptGpuIdPass::pending() const noexcept {return nemi_fdg_sculpt_ids_waits(own(row_));}
bool SculptGpuIdPass::hasTargets() const noexcept {return nemi_fdg_sculpt_ids_targets(own(row_));}

bool SculptGpuIdPass::takeCompleted(Completed& out) {
    if(!door_)return false;
    std::uint8_t color[16]{};
    float depth[2]{};
    const ThreadMemory memory;
    const int bytes=nemi_fdg_sculpt_ids_take(door_->door(),own(row_),{color,16},{depth,2});
    if(bytes<0)return false;
    out.request=request_;
    out.actualOverride=fromGpu_;
    out.rgba.assign(color,color+bytes);
    out.depthValid=depth[1]!=0.f;
    out.depth01=depth[0];
    return true;
}

bool SculptGpuIdPass::record(const render::Model& model,const SkinnedWeightSurface& surface,std::size_t authorCount,
                             std::span<const std::uint32_t> authorIds,const render::mat4& viewProj,const SculptGpuPickRequest& request,
                             std::span<const SculptGpuIdVertex> occluders,std::span<const SculptGpuMaskBatch> maskedOccluders,
                             const SculptGpuVertexSource* actualGpuSource,bool captureDepth,const SculptGpuVertexSource* gpuMaskOccluder,
                             std::span<const SculptGpuVertexSource> gpuMaskOccluders) {
    if(!door_ || !supported() || pending() || !request.valid() || request.meshId!=surface.mesh || occluders.size()>kCorners ||
       maskedOccluders.size()>256u)return false;
    std::vector<const SculptGpuVertexSource*> others;
    if(gpuMaskOccluder)others.push_back(gpuMaskOccluder);
    if(gpuMaskOccluders.size()>kSculptGpuMaxMaskOccluders-others.size())return false;
    for(const auto& other:gpuMaskOccluders)others.push_back(&other);
    // Each has vertices of its own.
    if(!others.empty() && (!actualGpuSource || !sculptGpuMaskSourceSetValid(others,actualGpuSource->actualVertexOverride)))return false;

    const ThreadMemory memory;
    vertices_.clear();
    std::vector<SculptGpuMaskBatch> open;
    if(!appendSculptGpuMaterialGeometry(model,surface,authorCount,authorIds,true,vertices_,open))return false;
    std::vector<::SculptStream> streams;
    if(actualGpuSource) {
        if(!follows(*actualGpuSource,model,surface.mesh,vertices_,open))return false;
        vertices_.clear(),open.clear(); // the card has them
        streams.push_back(stream(*actualGpuSource));
        for(const auto* other:others)streams.push_back(stream(*other));
    }
    std::vector<::SculptHoleDraw> holes;
    const auto add=[&](const SculptGpuMaskBatch& batch) {
        ::SculptHoleDraw draw{};
        draw.corners=address(batch.vertices.data()),draw.look=address(&batch.uniform);
        draw.count=int(batch.vertices.size()),draw.picture=int(batch.baseTexture.id);
        holes.push_back(draw);
    };
    for(const auto& batch:open)add(batch);
    for(const auto& batch:maskedOccluders) {
        if(!batch.baseTexture.valid() || batch.vertices.size()>kCorners ||
           !nemi_fdg_sculpt_ids_holes_hide(items(std::span(batch.vertices)),numbers(batch.uniform)))return false;
        add(batch);
    }
    if(!nemi_fdg_sculpt_ids_hide(items(occluders)))return false;
    vertices_.insert(vertices_.end(),occluders.begin(),occluders.end());
    if(!nemi_fdg_sculpt_ids_look(door_->door(),own(row_),std::int64_t(request.frameSerial),{const_cast<float*>(viewProj.m),16},int(request.width),
                                 int(request.height),int(request.x),int(request.y),items(std::span(vertices_)),vertices_.data(),
                                 items(std::span(holes)),items(std::span(streams)),captureDepth))return false;
    request_=request;
    fromGpu_=actualGpuSource!=nullptr;
    return true;
}

bool SculptGpuIdPass::shutdownAfterIdle() {
    if(!door_)return true;
    if(!nemi_fdg_sculpt_ids_close(door_->door(),own(row_)))return false;
    door_.reset();
    return true;
}

} // namespace nemi::vivid
