#include "SculptGpuRendererView.h"
#include "SculptGpuVertexSource.h"
#include "engine/render/PoseCalls.h"
#include <algorithm>

namespace nemi::vivid {
using namespace fledge::detail;
using namespace render;
namespace {
constexpr std::size_t kTriangles=1000000u;

static_assert(sizeof(SculptGpuIdVertex)==sizeof(SculptCorner) && sizeof(SculptGpuMaskVertex)==sizeof(SculptHoleCorner) &&
              sizeof(SculptGpuSourceIndex)==sizeof(SculptIndex) && sizeof(SculptGpuSkinInfluence)==sizeof(SculptSkin) &&
              sizeof(SculptGpuSourceMaskInput)==sizeof(SculptHole) && sizeof(SculptGpuSkinRows)==12*sizeof(float));

int limited(std::size_t count) {return int(std::min<std::size_t>(count,kMost));}

bool usable(const Model& model,const SkinnedWeightSurface& surface) {
    return surface.ready && surface.mesh<model.meshes.size() && surface.world.size()==model.vertices.size() &&
        surface.included.size()==model.vertices.size();
}
const Material* materialOf(const Model& model,const Primitive& part) {
    return part.material>=0 && std::size_t(part.material)<model.materials.size()?&model.materials[std::size_t(part.material)]:nullptr;
}
bool solid(const Material& m) {return m.alpha==AlphaMode::Opaque && !m.transparent && m.baseColor.w>=.999f;}

::SculptPart ranged(const Primitive& part) {
    ::SculptPart out{};
    out.first=limited(part.firstIndex),out.count=limited(part.indexCount);
    return out;
}
int triangles(std::span<const ::SculptPart> parts,std::size_t indices,std::size_t before,std::size_t most) {
    return nemi_fdg_sculpt_triangles(items(parts),limited(indices),limited(before),limited(most));
}

// The corners of a mesh behind those that are there; nothing is added when something is wrong.
bool corners(const Model& model,const SkinnedWeightSurface& surface,std::span<const ::SculptPart> parts,std::span<const std::uint32_t> authorIds,
             std::size_t sources,bool choose,std::vector<SculptGpuIdVertex>& out,std::vector<SculptGpuMaskVertex>& holes) {
    std::size_t closed=0,open=0;
    for(const auto& p:parts)(p.holes?open:closed)+=std::size_t(p.count);
    const std::size_t start=out.size();
    out.resize(start+closed),holes.resize(open);
    const SmallMemory memory;
    if(nemi_fdg_sculpt_corners(items(std::span(surface.world)),items(std::span(surface.included)),items(std::span(model.vertices)),
                               items(std::span(model.indices)),items(parts),items(authorIds),limited(sources),choose,
                               items(std::span(out).subspan(start)),items(std::span(holes))))return true;
    out.resize(start);
    return false;
}

bool hiding(std::span<const float3> points,std::span<const ModelVertex> vertices,std::span<const std::uint32_t> indices,const mat4& world,
            std::vector<SculptGpuIdVertex>& destination,std::size_t most) {
    const std::size_t start=destination.size();
    if(indices.empty() || indices.size()%3u || indices.size()/3u>most || start/3u>most-indices.size()/3u ||
       !nemi_fdg_sculpt_sure(items(std::span(&world,1))))return false;
    destination.resize(start+indices.size());
    const int done=nemi_fdg_sculpt_hiding(items(points),items(vertices),items(indices),given(world),items(std::span(destination).subspan(start)));
    destination.resize(start+std::size_t(done));
    return std::size_t(done)==indices.size();
}
void describe(const Material& m,SculptGpuMaskUniform& out) {
    out.alpha[0]=m.baseColor.w,out.alpha[1]=m.alphaCutoff;
    out.uv0[0]=m.uvOffset.x,out.uv0[1]=m.uvOffset.y,out.uv0[2]=m.uvScale.x,out.uv0[3]=m.uvScale.y;
    out.uv1[0]=m.uvRotation;
}
} // namespace

bool buildSculptGpuIdVertices(const Model& model,const SkinnedWeightSurface& surface,std::size_t sourceVertexCount,
                              std::span<const std::uint32_t> authorIds,std::vector<SculptGpuIdVertex>& output) {
    if(!usable(model,surface) || !sourceVertexCount || sourceVertexCount>model.vertices.size() ||
       (!authorIds.empty() && authorIds.size()!=model.vertices.size()))return false;
    std::vector<::SculptPart> parts;
    for(const auto& primitive:model.meshes[surface.mesh].primitives) {
        const auto* material=materialOf(model,primitive);
        if(!material && !model.materials.empty())return false;
        parts.push_back(ranged(primitive));
        parts.back().solid=!material || solid(*material);
    }
    if(triangles(parts,model.indices.size(),0,kTriangles)<0)return false;
    std::vector<SculptGpuIdVertex> made;
    std::vector<SculptGpuMaskVertex> none;
    if(!corners(model,surface,parts,authorIds,sourceVertexCount,true,made,none))return false;
    output=std::move(made);
    return true;
}

bool appendSculptGpuMeshOccluder(const Model& model,const SkinnedWeightSurface& surface,std::vector<SculptGpuIdVertex>& destination,
                                 std::size_t maximumTriangles) {
    if(!usable(model,surface))return false;
    std::vector<::SculptPart> parts;
    for(const auto& primitive:model.meshes[surface.mesh].primitives)parts.push_back(ranged(primitive));
    std::vector<SculptGpuMaskVertex> none;
    return triangles(parts,model.indices.size(),destination.size()/3u,maximumTriangles)>=0 &&
        corners(model,surface,parts,{},0,false,destination,none);
}

bool appendSculptGpuWorldOccluder(std::span<const float3> local,std::span<const std::uint32_t> triangles,const mat4& world,
                                  std::vector<SculptGpuIdVertex>& destination,std::size_t maximumTriangles) {
    return hiding(local,{},triangles,world,destination,maximumTriangles);
}
bool appendSculptGpuWorldOccluder(std::span<const ModelVertex> vertices,std::span<const std::uint32_t> triangles,const mat4& world,
                                  std::vector<SculptGpuIdVertex>& destination,std::size_t maximumTriangles) {
    return hiding({},vertices,triangles,world,destination,maximumTriangles);
}

bool appendSculptGpuMaterialGeometry(const Model& model,const SkinnedWeightSurface& surface,std::size_t sourceVertexCount,
                                     std::span<const std::uint32_t> authorIds,bool selectable,std::vector<SculptGpuIdVertex>& opaque,
                                     std::vector<SculptGpuMaskBatch>& masks,std::size_t maxTriangles) {
    if(!usable(model,surface) || (!authorIds.empty() && authorIds.size()!=model.vertices.size()) ||
       (selectable && (!sourceVertexCount || sourceVertexCount>model.vertices.size())))return false;
    std::size_t before=opaque.size()/3u;
    for(const auto& batch:masks)before+=batch.vertices.size()/3u;
    const Material usual{};
    std::vector<::SculptPart> parts;
    std::vector<SculptGpuMaskBatch> added;
    for(const auto& primitive:model.meshes[surface.mesh].primitives) {
        const auto* own=materialOf(model,primitive);
        if(!own && !model.materials.empty())return false;
        const Material& material=own?*own:usual;
        auto part=ranged(primitive);
        part.holes=sculptGpuMaskEligible(model,material) && masks.size()+added.size()<256u;
        part.solid=solid(material) && std::isfinite(material.baseColor.w);
        part.colours=material.vertexColors;
        parts.push_back(part);
        if(!part.holes || !primitive.indexCount)continue;
        added.emplace_back();
        added.back().baseTexture=resolvedMaterialTexture(model,material,&Material::baseTex);
        describe(material,added.back().uniform);
    }
    std::vector<SculptGpuMaskVertex> holes;
    if(triangles(parts,model.indices.size(),before,maxTriangles)<0 ||
       !corners(model,surface,parts,authorIds,sourceVertexCount,selectable,opaque,holes))return false;
    auto from=holes.cbegin();
    auto batch=added.begin();
    for(const auto& part:parts) {
        if(!part.holes || !part.count)continue;
        batch->vertices.assign(from,from+part.count);
        from+=part.count;
        masks.push_back(std::move(*batch++));
    }
    return true;
}

std::vector<SculptGpuSkinRows> sculptGpuRendererSkinRows(std::span<const mat4> matrices) {
    std::vector<SculptGpuSkinRows> rows(matrices.size());
    nemi_fdg_sculpt_rows(items(matrices),{reinterpret_cast<float*>(rows.data()),std::int64_t(rows.size()*12)});
    return rows;
}

bool prepareSculptGpuVertexSource(const Model& model,std::size_t meshId,std::span<const mat4> nodeWorld,const mat4& selectedWorld,
                                  gfx::BufferHandle currentGpuVertexOverride,std::uint32_t overrideVertexCount,
                                  std::span<const std::uint32_t> authorIds,std::size_t authorSourceCount,SculptGpuVertexSource& output) {
    const std::size_t vertices=model.vertices.size();
    if(!currentGpuVertexOverride.valid() || overrideVertexCount!=vertices || !vertices || vertices>kTriangles || !authorSourceCount ||
       authorSourceCount>vertices || meshId>=model.meshes.size() || nodeWorld.size()!=model.nodes.size() ||
       (!authorIds.empty() && authorIds.size()!=vertices) || !nemi_fdg_sculpt_sure(items(std::span(&selectedWorld,1))) ||
       !nemi_fdg_sculpt_sure(items(nodeWorld)))return false;
    const auto ofMesh=[&](const Node& node){return node.mesh==int(meshId);};
    const auto owner=std::find_if(model.nodes.begin(),model.nodes.end(),ofMesh);
    if(owner==model.nodes.end() || std::find_if(owner+1,model.nodes.end(),ofMesh)!=model.nodes.end())return false; // one place in the scene
    const Skin* skin=nullptr;
    if(owner->skin>=0) {
        if(std::size_t(owner->skin)>=model.skins.size())return false;
        skin=&model.skins[std::size_t(owner->skin)];
        if(skin->joints.empty() || skin->joints.size()!=skin->inverseBind.size() || skin->joints.size()>1024u)return false;
    }
    // All parts are solid, or all have the same material with holes in its picture; others the shader would draw in another way.
    const Material* masked=nullptr;
    bool closed=false;
    std::vector<::SculptPart> parts;
    std::vector<int> palettes;
    for(const auto& primitive:model.meshes[meshId].primitives) {
        const auto* material=materialOf(model,primitive);
        if(!material && !model.materials.empty())return false;
        if(material && material->alpha==AlphaMode::Mask) {
            if(closed || !sculptGpuMaskEligible(model,*material) || (masked && masked!=material))return false;
            masked=material;
        }else{
            if(masked || (material && (!solid(*material) || !std::isfinite(material->baseColor.w) || material->shaderGraph)))return false;
            closed=true;
        }
        // The renderer has room for so many joints and cuts the others off.
        if(skin && (primitive.jointPalette.empty() || primitive.jointPalette.size()>std::size_t(kMaxPaletteJoints)))return false;
        auto part=ranged(primitive);
        part.palette=int(palettes.size()),part.joints=int(primitive.jointPalette.size());
        palettes.insert(palettes.end(),primitive.jointPalette.begin(),primitive.jointPalette.end());
        parts.push_back(part);
    }
    const int count=triangles(parts,model.indices.size(),0,kTriangles);
    if(count<=0)return false;
    SculptGpuVertexSource made;
    made.actualVertexOverride=currentGpuVertexOverride;
    made.sourceVertexCount=made.params.vertices=overrideVertexCount;
    made.params.count=std::uint32_t(count)*3u;
    made.params.rigidWorld=selectedWorld;
    made.indices.resize(std::size_t(count)*3u);
    const SmallMemory memory;
    if(!nemi_fdg_sculpt_numbered(items(std::span(model.indices)),items(std::span(parts)),int(vertices),items(authorIds),limited(authorSourceCount),
                                 items(std::span(made.indices))))return false;
    if(skin) {
        made.params.skinned=1;
        made.params.jointMatrices=std::uint32_t(skin->joints.size());
        made.jointMatrices.resize(skin->joints.size()),made.influences.resize(vertices);
        // As the renderer: the shader moves the skin in the space of the model, then the model.
        if(!nemi_fdg_sculpt_joints(items(nodeWorld),items(std::span(skin->inverseBind)),items(std::span(skin->joints)),
                                   items(std::span(made.jointMatrices))) ||
           !nemi_fdg_sculpt_skin(items(std::span(model.vertices)),items(std::span(model.indices)),items(std::span(parts)),items(std::span(palettes)),
                                 int(skin->joints.size()),items(std::span(made.influences))))return false;
    }
    if(masked) {
        made.maskedSelection=true;
        made.maskBaseTexture=resolvedMaterialTexture(model,*masked,&Material::baseTex);
        describe(*masked,made.maskUniform);
        made.maskInputs.resize(vertices);
        ::SculptPart part{};
        part.colours=masked->vertexColors;
        if(!made.maskBaseTexture.valid() || !nemi_fdg_sculpt_holes(items(std::span(model.vertices)),part,items(std::span(made.maskInputs))))return false;
    }
    output=std::move(made);
    return true;
}

bool sculptGpuMaskedOccluderInputsValid(const SculptGpuVertexSource& source,gfx::BufferHandle selectedGpuSource) noexcept {
    const auto& p=source.params;
    const auto part=[](float x){return x>=0.f && x<=1.f;};
    if(!selectedGpuSource.valid() || !source.maskedSelection || !source.actualVertexOverride.valid() ||
       source.actualVertexOverride==selectedGpuSource || !source.maskBaseTexture.valid() || !source.sourceVertexCount ||
       source.sourceVertexCount>kTriangles || p.vertices!=source.sourceVertexCount || p.count!=source.indices.size() || !p.count || p.count%3u ||
       p.count>kTriangles*3u || source.maskInputs.size()!=source.sourceVertexCount || p.jointMatrices!=source.jointMatrices.size() ||
       p.skinned!=(source.jointMatrices.empty()?0u:1u) || source.influences.size()!=(p.skinned?source.sourceVertexCount:0u) ||
       !part(source.maskUniform.alpha[0]) || !part(source.maskUniform.alpha[1]))return false;
    mat4 uniform{}; // its numbers at the places of a matrix
    static_assert(sizeof(SculptGpuMaskUniform)<=sizeof(mat4));
    std::memcpy(static_cast<void*>(&uniform),&source.maskUniform,sizeof source.maskUniform);
    return nemi_fdg_sculpt_sure(items(std::span(&p.rigidWorld,1))) && nemi_fdg_sculpt_sure(items(std::span(&uniform,1))) &&
        nemi_fdg_sculpt_usable(items(std::span(source.jointMatrices)),items(std::span(source.maskInputs)),items(std::span(source.indices)),
                               items(std::span(source.influences)),int(p.jointMatrices),int(source.sourceVertexCount));
}

SculptGpuRendererViewCheck validateSculptGpuRendererView(const Renderer3D::ModelViewProvenance& view,const Model& source,std::size_t selectedMesh,
                                                         std::uint64_t expectedFrame) {
    using Reason=SculptGpuRendererViewReason;
    SculptGpuRendererViewCheck result;
    const auto is=[&](Reason reason)->SculptGpuRendererViewCheck& {result.reason=reason;return result;};
    if(!expectedFrame || view.frameSerial!=expectedFrame)return is(Reason::WrongFrame);
    if(!view.hasModel || view.primitives.empty())return result;
    if(selectedMesh>=source.meshes.size())return is(Reason::InvalidMesh);
    if(!view.complete)return is(Reason::RendererUnsupportedView);
    const auto& primitives=source.meshes[selectedMesh].primitives;
    if(primitives.empty() || primitives.size()>kTriangles)return is(Reason::IncompleteSelectedMesh);
    std::vector<::SculptPart> parts;
    for(const auto& primitive:primitives)parts.push_back(ranged(primitive));
    std::vector<int> nodeMeshes,owners(source.meshes.size());
    for(const auto& node:source.nodes)nodeMeshes.push_back(node.mesh);
    std::vector<::SculptSeen> seen;
    for(const auto& p:view.primitives) {
        ::SculptSeen s{};
        s.draw=std::int64_t(p.drawInvocation);
        s.node=limited(p.nodeIndex),s.mesh=limited(p.meshIndex),s.part=limited(p.primitiveIndex);
        s.first=limited(p.firstIndex),s.count=limited(p.indexCount);
        s.ours=p.model==&source;
        s.plain=p.colourCandidate && p.visible && !p.batched && !p.gpuLodConditional && !p.lodFade && !p.alternativeMeshLod &&
            !p.shaderVertexOffset && !p.baked && !p.translucent;
        s.stream=p.customGpuStream,s.whole_stream=p.vertexOverride.valid() && p.vertexOverrideCount;
        seen.push_back(s);
    }
    std::int32_t found[2]={-1,0};
    const SmallMemory memory;
    const auto as=nemi_fdg_sculpt_seen(items(std::span(seen)),render::whole(nodeMeshes),items(std::span(parts)),int(selectedMesh),render::whole(owners),
                                       items(std::span(found)));
    result.gpuVertexOverridePresent=found[1]!=0;
    switch(as) {
        case SeenAs_Good: break;
        case SeenAs_WrongFrame: return is(Reason::WrongFrame);
        case SeenAs_NoModel: return is(Reason::MissingModel);
        case SeenAs_Unsupported: return is(Reason::RendererUnsupportedView);
        case SeenAs_NoMesh: return is(Reason::MissingSelectedMesh);
        case SeenAs_OtherIndices: return is(Reason::PrimitiveIndexMismatch);
        case SeenAs_ManyOwners: return is(Reason::MultipleMeshOwners);
        case SeenAs_NoSuchMesh: return is(Reason::InvalidMesh);
        case SeenAs_Incomplete: return is(Reason::IncompleteSelectedMesh);
    }
    result.selectedNode=std::uint32_t(found[0]);
    for(std::size_t i=0;i<owners.size();++i)if(i!=selectedMesh && owners[i]>=0)result.otherVisibleMeshes.push_back(std::uint32_t(i));
    result.canRenderDiagnostic=true;
    return is(Reason::EligibleCpuSnapshot);
}
} // namespace nemi::vivid
