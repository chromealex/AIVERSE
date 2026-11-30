#include "MacroRenderModel.h"
#include "MacroMaterial.h"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <utility>

namespace aiverse::render::macro {
namespace {

bool finite(float3 v) {
    return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);
}
bool identity(const mat4& m) {
    const auto id=mat4::identity();
    for(unsigned i=0;i<16;++i)if(m.m[i]!=id.m[i])return false;
    return true;
}
float3 direction(const mat4& m,float3 v){
    return {m.at(0,0)*v.x+m.at(0,1)*v.y+m.at(0,2)*v.z,
            m.at(1,0)*v.x+m.at(1,1)*v.y+m.at(1,2)*v.z,
            m.at(2,0)*v.x+m.at(2,1)*v.y+m.at(2,2)*v.z};
}
bool rigid(const mat4& m) {
    for(float x:m.m)if(!std::isfinite(x))return false;
    if(m.at(3,0)!=0||m.at(3,1)!=0||m.at(3,2)!=0||m.at(3,3)!=1)return false;
    const auto x=direction(m,{1,0,0}),y=direction(m,{0,1,0}),z=direction(m,{0,0,1});
    return std::abs(dot(x,x)-1)<1e-4f&&std::abs(dot(y,y)-1)<1e-4f&&
           std::abs(dot(z,z)-1)<1e-4f&&std::abs(dot(x,y))<1e-4f&&
           std::abs(dot(x,z))<1e-4f&&std::abs(dot(y,z))<1e-4f&&dot(cross(x,y),z)>.999f;
}
bool plainMaterial(const Material& m) {
    return (m.macro.mode==MaterialMode::Normal||m.macro.mode==MaterialMode::NormalHeight)&&
           validMaterialProfile(m.macro)&&m.macro.maxDetail==3&&
           m.shading==ShadingModel::Pbr&&m.alpha==AlphaMode::Opaque&&!m.transparent&&
           m.normalTex>=0&&!m.shaderGraph&&!m.proceduralGraphPins&&m.team==TeamMode::None&&
           !m.vertexOcclusion&&!m.backOcclusion&&!m.coverageFringe&&
           m.subsurface.mode==SubsurfaceMode::None&&m.thinTransmission==0&&m.sssStrength==0&&
           m.uvOffset.x==0&&m.uvOffset.y==0&&m.uvScale.x==1&&m.uvScale.y==1&&m.uvRotation==0;
}
bool sourceShape(const Model& m) {
    if(!m.vb.valid()||!m.ib.valid()||m.vertices.size()!=4||m.indices.size()!=6||
       m.nodes.size()!=1||m.meshes.size()!=1||m.materials.size()!=1||
       m.bindWorld.size()!=1||!identity(m.bindWorld[0])||m.nodes[0].mesh!=0||
       m.nodes[0].parent!=-1||m.nodes[0].skin!=-1||m.nodes[0].light!=-1||
       m.nodes[0].runtimeMutable||!m.skins.empty()||!m.clips.empty()||
       !m.variants.empty()||!m.materialTechniques.bySource.empty()||m.bspVisibility||
       m.geometry||m.images.size()>256||m.baked.tex.valid()||m.morphTex.valid())return false;
    const auto& mesh=m.meshes[0];
    if(mesh.deformable||mesh.primitives.size()!=1||!mesh.lods.empty()||
       !mesh.materialBatches.empty())return false;
    const auto& p=mesh.primitives[0];
    return p.firstIndex==0&&p.indexCount==6&&p.firstVertex==0&&p.vertexCount==4&&
           p.material==0&&p.jointPalette.empty()&&p.variantMaterial.empty()&&
           p.morphTargets==0&&p.morphAliasMesh<0&&p.morphAliasPrimitive<0&&!p.lightmapUv;
}
constexpr std::array<int Material::*,5> retainedSlots{
    &Material::baseTex,&Material::mrTex,&Material::occlusionTex,&Material::emissiveTex,&Material::teamTex};

bool textureSlotsReady(const Model& source,const Material& m) {
    const auto* normal=resolveMaterialImage(source,m,&Material::normalTex);
    if(!normal||!normal->tex.valid()||runtimeGraphImage(*normal)||normal->virtualFallbackMaxDimension>0)return false;
    for(const auto slot:retainedSlots){
        const int index=m.*slot;
        if(index==-1)continue;
        if(index<0||size_t(index)>=source.images.size())return false;
        const auto* image=resolveMaterialImage(source,m,slot);
        if(!image||!image->tex.valid()||runtimeGraphImage(*image)||
           image->virtualFallbackMaxDimension>0||image->virtualAlphaMask.valid()||image->gpuNormalXY)
            return false;
    }
    return true;
}

bool extractQuad(const Model& source,const NormalHeightTile& tile,Patch& patch,SurfaceUv& map){
    const auto& profile=source.materials[0].macro;
    if(tile.width!=tile.height||tile.width<2||(tile.width&(tile.width-1)))return false;
    std::array<int,4> corner{-1,-1,-1,-1};
    std::array<unsigned,4> inverse{};
    for(unsigned i=0;i<4;++i){
        const auto& v=source.vertices[i];
        if(!finite(v.pos)||!finite(v.nrm)||!std::isfinite(v.uv.x)||!std::isfinite(v.uv.y)||
           v.color!=source.vertices[0].color)return false;
        const auto component=[](float x){return std::abs(x)<1e-6f?0:std::abs(x-1)<1e-6f?1:-1;};
        const int u=component(v.uv.x),vv=component(v.uv.y);
        if(u<0||vv<0||corner[u+2*vv]>=0)return false;
        const unsigned c=unsigned(u+2*vv);corner[c]=int(i);inverse[i]=c;
    }
    const auto a=source.vertices[size_t(corner[0])].pos;
    const auto u=source.vertices[size_t(corner[1])].pos-a;
    const auto v=source.vertices[size_t(corner[2])].pos-a;
    const float lu=length(u),lv=length(v);
    if(!(lu>0&&lv>0)||!std::isfinite(lu)||!std::isfinite(lv)||
       std::abs(lu-profile.tileMetresU)>lu*1e-4f||
       std::abs(lv-profile.tileMetresV)>lv*1e-4f||
       std::abs(lu-lv)>std::max(lu,lv)*1e-4f)return false;
    const auto axisU=u*(1.f/lu),axisV=v*(1.f/lv);
    if(std::abs(dot(axisU,axisV))>=1e-4f||
       length(source.vertices[size_t(corner[3])].pos-(a+u+v))>lu*1e-4f)return false;
    const auto n=cross(axisU,axisV);
    for(const auto& vert:source.vertices)
        if(std::abs(dot(vert.nrm,vert.nrm)-1)>1e-3f||dot(vert.nrm,n)<.999f)return false;
    std::array<unsigned,4> refs{};
    for(unsigned t=0;t<6;t+=3){
        const auto i=source.indices[t],j=source.indices[t+1],k=source.indices[t+2];
        if(i>=4||j>=4||k>=4||i==j||j==k||i==k)return false;
        if(dot(cross(source.vertices[j].pos-source.vertices[i].pos,
                     source.vertices[k].pos-source.vertices[i].pos),n)<=0)return false;
        ++refs[inverse[i]];++refs[inverse[j]];++refs[inverse[k]];
    }
    unsigned diagonal=0;
    for(unsigned c=0;c<4;++c){if(refs[c]<1||refs[c]>2)return false;if(refs[c]==2)diagonal|=1u<<c;}
    if(diagonal!=0x9&&diagonal!=0x6)return false;
    Patch next;next.surfaceId=1;next.sideCells=tile.width;
    next.origin=a;next.axisU=axisU;next.axisV=axisV;
    if(!configureReliefPatch(profile,tile,next))return false;
    map.uPerU=1.0/lu;map.vPerV=1.0/lv;
    if(!validateSurfaceUv(profile,map)||
       std::abs(double(next.profile.cellMetres)*next.sideCells-lu)>lu*1e-4)return false;
    patch=next;return true;
}
} // namespace

ReliefRenderModel::~ReliefRenderModel(){
    // Resource destruction is explicit and requires a real device barrier.
    assert(!derived_||(!derived_->vb.valid()&&!derived_->ib.valid()));
}
bool ReliefRenderModel::sourceCurrent(const Model& source)const noexcept{
    return source_==&source&&source.geometryRevision==geometryRevision_&&
        source.materialRevision==materialRevision_&&source.materials.size()==1&&
        source.vb==sourceVb_&&source.ib==sourceIb_&&
        source.vb.valid()&&source.ib.valid();
}

bool ReliefRenderModel::prepare(const Model& source,const NormalHeightTile& tile,
                               const SurfaceBudget& budget,std::string* error){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(derived_)return fail("release the previous MACRO render model first");
    if(!sourceShape(source)||!plainMaterial(source.materials[0])||
       !textureSlotsReady(source,source.materials[0]))
        return fail("MACRO render reference requires a retained rigid square quad and resident ordinary PBR textures");
    Patch patch;SurfaceUv mapping;
    if(!extractQuad(source,tile,patch,mapping))
        return fail("MACRO render reference cannot certify the full source quad chart");
    ReliefMesh relief;
    Region full{0,0,patch.sideCells,Representation::Mesh};
    if(!buildReliefMesh(patch,source.materials[0].macro,tile,mapping,full,budget,relief,error))return false;
    auto model=std::make_unique<Model>();
    model->path=source.path+"#macro3";
    model->batching.autoLod=false;
    model->batching.allowGeometryPool=false;
    model->batching.geometryPoolPolicy=Model::Batching::GeometryPoolPolicy::Dedicated;
    // The full outer edge must coincide with the original plane. Fade the
    // displacement over two cells, then recompute geometry normals.
    const uint32_t side=patch.sideCells,row=side+1;
    const float pitch=patch.profile.cellMetres;
    for(uint32_t y=0;y<=side;++y)for(uint32_t x=0;x<=side;++x){
        const uint32_t edge=std::min({x,y,side-x,side-y});
        const float t=std::min(1.f,float(edge)*.5f);
        relief.vertices[size_t(y)*row+x].localPosition.y*=t*t*(3-2*t);
    }
    model->vertices.reserve(relief.vertices.size());
    std::array<float3,4> corners{};
    for(const auto& v:source.vertices)corners[unsigned(v.uv.x>.5f)+2*unsigned(v.uv.y>.5f)]=v.pos;
    const auto n=cross(patch.axisU,patch.axisV);
    const auto height=[&](uint32_t x,uint32_t y){return relief.vertices[size_t(y)*row+x].localPosition.y;};
    for(uint32_t y=0;y<=side;++y)for(uint32_t x=0;x<=side;++x){
        const uint32_t l=x?x-1:x,r=x<side?x+1:x,d=y?y-1:y,u=y<side?y+1:y;
        const float du=(height(r,y)-height(l,y))/(float(r-l)*pitch);
        const float dv=(height(x,u)-height(x,d))/(float(u-d)*pitch);
        ModelVertex vertex;
        const float uCoord=float(x)/side,vCoord=float(y)/side;
        // Exact outer-edge interpolation of the certified source corners,
        // even when authored metric and measured extent differ by tolerance.
        vertex.pos=lerp(lerp(corners[0],corners[1],uCoord),
                        lerp(corners[2],corners[3],uCoord),vCoord)+n*height(x,y);
        vertex.nrm=normalize(n-patch.axisU*du-patch.axisV*dv);
        vertex.uv={uCoord,vCoord};
        vertex.color=source.vertices[0].color;
        model->vertices.push_back(vertex);
    }
    model->indices=std::move(relief.indices);
    generateTangents(model->vertices,model->indices,0,uint32_t(model->indices.size()));
    Material material=source.materials[0];
    // Geometry normals replace the original relief contribution. Do NOT
    // reapply the same normal map on the displaced mesh. Residual normals
    // and energy/BRDF matching are a later production acceptance gate.
    material.normalTex=-1;material.normalScale=0;material.macro={};
    model->materials.push_back(std::move(material));
    model->images.resize(source.images.size());
    for(const auto slot:retainedSlots){
        const int index=model->materials[0].*slot;
        if(index<0)continue;
        const auto& src=source.images[size_t(index)];auto& dst=model->images[size_t(index)];
        // Copy metadata only, not CPU pixels, compressed data or GPU ownership.
        dst.name=src.name;dst.width=src.width;dst.height=src.height;dst.tex=src.tex;
        dst.repeat=src.repeat;dst.nearest=src.nearest;dst.borrowedTexture=true;
        dst.importedLinearRadiance=src.importedLinearRadiance;
        dst.gpuCompressed=src.gpuCompressed;dst.textureLease=src.textureLease;
    }
    Primitive primitive;primitive.material=0;primitive.indexCount=uint32_t(model->indices.size());
    primitive.vertexCount=uint32_t(model->vertices.size());
    model->meshes.resize(1);model->meshes[0].primitives.push_back(primitive);
    model->nodes.resize(1);model->nodes[0].mesh=0;model->finalize();
    model->uploadPrepared=true; // no AutoLOD, merge or derived batch generation
    cost_={primitive.vertexCount,primitive.indexCount,0,0,uint64_t(side)*side};
    patch_=patch;source_=&source;geometryRevision_=source.geometryRevision;
    materialRevision_=source.materialRevision;sourceVb_=source.vb;sourceIb_=source.ib;
    derived_=std::move(model);if(error)error->clear();return true;
}

bool ReliefRenderModel::stage(gfx::Device& device,RenderDeviceLifetime::Lease lease,
                              std::string* error){
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    if(!lease.validFor(device)||!derived_||!source_||!sourceCurrent(*source_))
        return fail("MACRO render model source/device generation is stale");
    if(resident()){
        if(!lease_.validFor(device))return fail("MACRO render model belongs to another device");
        if(error)error->clear();return true;
    }
    if(!textureSlotsReady(*source_,source_->materials[0]))return fail("MACRO source texture unavailable");
    // Refresh borrowed descriptors after a previous unpublished upload failure.
    for(const auto slot:retainedSlots){
        const int index=derived_->materials[0].*slot;if(index<0)continue;
        const auto& src=source_->images[size_t(index)];auto& dst=derived_->images[size_t(index)];
        dst.tex=src.tex;dst.borrowedTexture=true;dst.textureLease=src.textureLease;
    }
    // Source image handles are already resident and borrowed. Use ordinary
    // Model upload, which owns VB/IB creation and transactional failure.
    if(!uploadModel(device,*derived_,false,false)){
        releaseModel(device,*derived_);return fail("MACRO geometry upload failed");
    }
    if(!resident()){
        releaseModel(device,*derived_);return fail("MACRO geometry upload produced no buffers");
    }
    lease_=std::move(lease);if(error)error->clear();return true;
}

const Model* ReliefRenderModel::select(const Model& source,const mat4& world,
        const ViewConfig& view,const RenderBudget& budget,const gfx::Device& device,RenderCost& cost)const{
    if(!resident()||!lease_.validFor(device)||!sourceCurrent(source)||
       !plainMaterial(source.materials[0])||!textureSlotsReady(source,source.materials[0])||
       !rigid(world)||!budget.remainingDraws||!budget.remainingNodes||!budget.remainingRegions||
       budget.remainingVertices<cost_.vertices||budget.remainingIndices<cost_.indices||
       budget.remainingCells<cost_.cells)return nullptr;
    for(size_t i=0;i<derived_->images.size();++i)
        if(derived_->images[i].tex.valid()&&(i>=source.images.size()||
           !(derived_->images[i].tex==source.images[i].tex)))return nullptr;
    Patch transformed=patch_;
    transformed.origin=world.transformPoint(patch_.origin);
    transformed.axisU=direction(world,patch_.axisU);transformed.axisV=direction(world,patch_.axisV);
    ViewConfig local=view;
    // This replacement covers an entire quad or nothing. No need to
    // traverse a quadtree on rejected draws; a mixed root falls back.
    local.maxVisitedNodes=std::min(local.maxVisitedNodes,1u);
    local.maxRegions=std::min(local.maxRegions,1u);
    local.maxExplicitGrains=std::min(local.maxExplicitGrains,budget.remainingCells);
    ViewPlan plan;
    if(!planView(transformed,local,plan)||plan.budgetLimited||
       plan.explicitGrains!=cost_.cells||plan.culledGrains||plan.regions.empty())return nullptr;
    for(const auto& region:plan.regions)if(region.detailLevel()!=DetailLevel::Macro3)return nullptr;
    cost=cost_;cost.visitedNodes=plan.visitedNodes;cost.regions=uint32_t(plan.regions.size());
    return derived_.get();
}
void ReliefRenderModel::consume(RenderBudget& b,const RenderCost& c){
    if(b.remainingDraws)--b.remainingDraws;
    b.remainingVertices-=std::min(b.remainingVertices,c.vertices);
    b.remainingIndices-=std::min(b.remainingIndices,c.indices);
    b.remainingNodes-=std::min(b.remainingNodes,c.visitedNodes);
    b.remainingRegions-=std::min(b.remainingRegions,c.regions);
    b.remainingCells-=std::min(b.remainingCells,c.cells);
}
bool ReliefRenderModel::release(gfx::Device& device){
    if(derived_&&(derived_->vb.valid()||derived_->ib.valid())){
        if(!lease_.validFor(device)||!device.waitForResourceIdle())return false;
        releaseModel(device,*derived_);
    }
    derived_.reset();source_=nullptr;lease_={};sourceVb_={};sourceIb_={};
    geometryRevision_=materialRevision_=0;patch_={};cost_={};return true;
}
} // namespace aiverse::render::macro
