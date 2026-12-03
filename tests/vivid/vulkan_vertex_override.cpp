// Actual Vulkan VIVID morph -> packed storage VB -> Renderer3D and mixed BVH.
// Native acceptance must run on a driver; compile-only is not raster evidence.
#include "engine/character/vivid/GpuActorStream.h"
#include "engine/character/vivid/VividComputePipeline.h"
#include "engine/character/vivid/VividComputeShaders.h"
#include "engine/character/vivid/GpuMorphMeshShaders.h"
#include "engine/render/RtDeformCasterSource.h"
#include "engine/render/LumaMixedCasterRoster.h"
#include "engine/render/GeometryClipmapLumaPublication.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "tests/AlwaysCheck.h"
#include <array>
#include <cstring>
#include <iostream>
#include <string_view>

using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::vivid;

static void makeModel(Model& m,gfx::Device& dev,const std::array<ModelVertex,3>& v,bool skin){
    const uint32_t indices[3]={0,1,2};
    gfx::BufferDesc bd{};bd.type=gfx::BufferType::Vertex;bd.size=sizeof(v);bd.data=v.data();
    m.vb=dev.createBuffer(bd);
    bd.type=gfx::BufferType::Index;bd.size=sizeof(indices);bd.data=indices;m.ib=dev.createBuffer(bd);
    AIVERSE_TEST_CHECK(m.vb.valid()&&m.ib.valid());
    m.nodes.resize(skin?2:1);m.nodes[0].mesh=0;m.order={0};
    m.bindWorld.resize(m.nodes.size());m.meshes.resize(1);m.materials.resize(1);
    m.materials[0].shading=ShadingModel::Unlit;m.materials[0].baseColor={1,0,0,1};
    m.materials[0].doubleSided=true;
    m.boundsMin={10,-.5f,0};m.boundsMax={11,.5f,0};
    m.meshes[0].boundsMin=m.boundsMin;m.meshes[0].boundsMax=m.boundsMax;
    Primitive p;p.indexCount=p.vertexCount=3;p.boundsMin=m.boundsMin;p.boundsMax=m.boundsMax;
    if(skin){
        m.nodes[0].skin=0;m.order.push_back(1);
        m.bindWorld[1]=mat4::translate({.25f,0,0});
        m.skins.resize(1);m.skins[0].joints={1};m.skins[0].inverseBind.resize(1);
        p.jointPalette={0};m.meshes[0].deformable=true;
    }
    m.meshes[0].primitives.push_back(p);
}

int aiverseMain(int argc,char** argv){
    const bool compileOnly=argc==2&&std::string_view(argv[1])=="--compile-only";
    const bool requireDevice=argc==2&&std::string_view(argv[1])=="--require-device";
    if(argc>2||(argc==2&&!compileOnly&&!requireDevice))return 2;
    std::vector<uint32_t> spirv;std::string error;
    for(auto src:{kVividMorphGLSL,kVividMeshStreamGLSL}){
        const auto vk=vividVulkanPushSource(src);
        AIVERSE_TEST_CHECK(!vk.empty()&&gfx::vk::compileComputeProgram(vk,spirv,&error));
        AIVERSE_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    }
    std::cout<<"[vivid-vulkan-override] shader compile PASS\n";
    if(compileOnly)return 0;
    auto device=gfx::createVulkanDevice(gfx::VulkanWindow{},&error);
    if(!device||!device->supportsComputeGeometryRead()||
       !device->supportsBufferPushConstantCompute(6)||!device->supportsStorageBufferCopy()){
        std::cout<<"[vivid-vulkan-override] "<<(requireDevice?"FAIL":"SKIP")<<" caps/device: "<<error<<"\n";
        return requireDevice?1:77;
    }
    auto& dev=*device;
    Renderer3D renderer;AIVERSE_TEST_CHECK(renderer.init(dev));
    renderer.setRayTracingScene(false);renderer.setModelLodEnabled(false);
    renderer.setModelInstancingEnabled(false);renderer.setModelMultiDrawEnabled(false);
    renderer.setShadowQuality(ShadowQuality::Off);
    std::array<ModelVertex,3> original{};
    original[0].pos={10,-.5f,0};original[1].pos={11,-.5f,0};original[2].pos={10,.5f,0};
    MorphTargetInput target;target.name="jaw";
    for(uint32_t i=0;i<3;++i){
        original[i].nrm={0,0,1};original[i].joints[0]=0;original[i].weights[0]=255;
        MorphDelta d;d.vertex=i;d.position={-10,0,0};target.deltas.push_back(d);
    }
    const auto library=SparseMorphLibrary::compile(3,{target});
    const std::array<ShapeRoute,1> routes{{{Channel::JawOpen,"jaw",1.f}}};
    const auto mapping=FaceShapeBinding::compile(library,routes);
    Model rigid,skin;GpuActorStream a,b;
    RtDeform owner(RtDeformPurpose::CheckedVisibility);
    const auto allocate=[&](size_t bytes){gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.size=bytes;return dev.createBuffer(d);};
    const auto expand=dev.createCompute({nullptr,kGiGpuCasterExpandGlsl,"vivid indexed expansion",gfx::VulkanComputeLayout::BufferPushConstants});
    const auto refit=dev.createCompute({nullptr,kGiGpuCasterRefitGlsl,"vivid refit",gfx::VulkanComputeLayout::BufferPushConstants});
    AIVERSE_TEST_CHECK(expand.valid()&&refit.valid());
    dev.beginFrame(128,128);
    makeModel(rigid,dev,original,false);makeModel(skin,dev,original,true);
    auto shared=GpuMorphSharedAsset::create(dev,library,original,&error);
    AIVERSE_TEST_CHECK(shared&&a.initializeShared(dev,rigid,shared)&&b.initializeShared(dev,skin,shared));
    FaceFrame face{};face.values[static_cast<size_t>(Channel::JawOpen)]=1.f;
    ModelDraw da,db;da.model=&rigid;db.model=&skin;
    da.world=mat4::translate({-1,0,0});db.world=mat4::translate({1,0,0});
    AIVERSE_TEST_CHECK(!a.attach(da)&&a.dispatch(face,mapping)&&b.dispatch(face,mapping));
    AIVERSE_TEST_CHECK(a.attach(da)&&b.attach(db)&&da.vertexOverride!=db.vertexOverride);
    AIVERSE_TEST_CHECK(dev.computeVertexStreamReadable(da.vertexOverride)&&!dev.computeVertexStreamReadable(rigid.vb));
    Camera camera;camera.target={0,0,0};camera.distance=4;camera.pitch=0;camera.yaw=0;
    camera.zNear=.1f;camera.zFar=100;
    renderer.beginScene(camera,128,128);renderer.trackModelSubmissions(&rigid,&skin);
    LumaMixedCasterRoster roster(dev,{},42,7,renderer.visibilityMask(),renderer.modelLodEnabled(),2,&owner);
    // A specialized scene owner cannot claim the same geometry twice, or
    // claim a different presentation origin. A nested generic tap cannot
    // authorize a separate owner either.
    int ownerIdentity=0;
    LumaMixedCasterRoster duplicateOwner(dev,{},42,7,renderer.visibilityMask(),renderer.modelLodEnabled(),4,&owner);
    AIVERSE_TEST_CHECK(duplicateOwner.beginDisjointOwner(&ownerIdentity,renderer,{}));
    AIVERSE_TEST_CHECK(!duplicateOwner.beginDisjointOwner(&ownerIdentity,renderer,{})&&
                       !duplicateOwner.seal(true));
    LumaMixedCasterRoster nestedOwner(dev,{},42,7,renderer.visibilityMask(),renderer.modelLodEnabled(),4,&owner);
    AIVERSE_TEST_CHECK(!nestedOwner.captureModelDraws(renderer,[&]{
        AIVERSE_TEST_CHECK(!nestedOwner.beginDisjointOwner(&ownerIdentity,renderer,{}));
    })&&!nestedOwner.seal(true));
    LumaMixedCasterRoster wrongOwnerOrigin(dev,{},42,7,renderer.visibilityMask(),renderer.modelLodEnabled(),4,&owner);
    AIVERSE_TEST_CHECK(!wrongOwnerOrigin.beginDisjointOwner(&ownerIdentity,renderer,{1,0,0}));
    // A masked owner is sealed with its roster, not an arbitrary extra
    // callback on a publication request. Only residual budget is exposed.
    int maskedIdentity=0;bool maskCurrent=true;size_t maskCalls=0;
    GeometryClipmapMaskedPlan mask;
    const GeometryClipmapLumaSceneCaster late{{{0,0,2,0},{1,0,2,0},{0,1,2,0},{}},{}};
    LumaMixedCasterRoster masked(dev,{},42,7,renderer.visibilityMask(),renderer.modelLodEnabled(),2,&owner);
    AIVERSE_TEST_CHECK(masked.appendCpuOwner({std::span(&late,1),{},true}));
    AIVERSE_TEST_CHECK(masked.setMaskedCpuOwner(&maskedIdentity,renderer,{},
        [&](const GeometryClipmapMaskedPlan&,GeometryClipmapRenderOriginCm,
            std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit){
            ++maskCalls;if(limit!=1)return false;out.push_back(late);return true;
        },[&]{return maskCurrent;}));
    AIVERSE_TEST_CHECK(masked.seal(true)&&maskCalls==0&&masked.hasMaskedCpuOwner());
    std::vector<GeometryClipmapLumaSceneCaster> lateOut{late};
    AIVERSE_TEST_CHECK(masked.appendMaskedCpuOwner(mask,{},lateOut,2)&&lateOut.size()==2&&maskCalls==1);
    AIVERSE_TEST_CHECK(masked.cpu().triangles.size()==1&&masked.stats().triangles==1);
    AIVERSE_TEST_CHECK(!masked.appendMaskedCpuOwner(mask,{},lateOut,2)&&lateOut.size()==2);
    maskCurrent=false;
    AIVERSE_TEST_CHECK(!masked.maskedCpuOwnerCurrent()&&!masked.seal(true)&&
                       !masked.appendMaskedCpuOwner(mask,{},lateOut,3)&&lateOut.size()==2);
    size_t tapped=0,submitted=0;
    auto previous=renderer.exchangeModelPacketTap([&](const ModelDraw&){++tapped;});
    int actualDynamicOwner=0;
    AIVERSE_TEST_CHECK(roster.captureNamedModelDraws(&actualDynamicOwner,renderer,{},[&]{
        ++submitted;renderer.drawModel(da);renderer.drawModel(db);
    }));
    renderer.exchangeModelPacketTap(std::move(previous));
    AIVERSE_TEST_CHECK(submitted==1&&tapped==2&&roster.stats().modelDraws==2&&roster.seal(true));
    AIVERSE_TEST_CHECK(roster.cpu().triangles.empty()&&roster.overrides().size()==1&&roster.deformed().size()==1);
    AIVERSE_TEST_CHECK(roster.overrides()[0].vertices==da.vertexOverride&&
                       roster.deformed()[0].sourceUses(db.vertexOverride));
    GiGpuCasterRefitTopology topology;AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(2,topology));
    GiGpuCasterStatusTail tail;AIVERSE_TEST_CHECK(giGpuCasterStatusTail(topology.nodes.size(),sizeof(GiGpuBvhNode),offsetof(GiGpuBvhNode,meta),tail));
    GiGpuCasterCandidateBuffers dst{allocate(2*sizeof(GiGpuBvhTri)),allocate(tail.physicalNodes*sizeof(GiGpuBvhNode)),allocate(4)};
    GiGpuCasterCandidateReceipt receipt;
    AIVERSE_TEST_CHECK(encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},{},roster.overrides(),
                                                      roster.clusters(),42,7,dst,receipt,2,roster.deformed()));
    renderer.render(gfx::PassDesc{});
    const auto check=[&](const ModelDraw& draw,bool skinned){
        const auto info=renderer.modelSubmissionProvenance(*draw.model);
        AIVERSE_TEST_CHECK(info.mainPassEncoded&&!info.truncated);
        bool seen=false;
        for(const auto& cmd:info.commands)if(cmd.phase==1){
            AIVERSE_TEST_CHECK(cmd.source.customGpuStream&&cmd.source.vertexOverride==draw.vertexOverride&&
                               cmd.source.vertexOverrideCount==3&&cmd.source.skinning==skinned);
            seen=true;
        }
        AIVERSE_TEST_CHECK(seen);
    };
    check(da,false);check(db,true);
    dev.endPass();
    std::vector<uint8_t> tris,status;
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.triangles,2*sizeof(GiGpuBvhTri),[&](auto v){tris=std::move(v);}));
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.status,4,[&](auto v){status=std::move(v);}));
    dev.endFrame();
    // A second frame overwrites the same packed stream while the previous
    // vertex-input reader may still be in flight (Vulkan opt-in WAR barrier).
    dev.beginFrame(128,128);
    ModelDraw second;second.model=&rigid;
    AIVERSE_TEST_CHECK(!a.attach(second));
    face.values[static_cast<size_t>(Channel::JawOpen)]=.5f;
    AIVERSE_TEST_CHECK(a.dispatch(face,mapping)&&a.attach(second)&&second.vertexOverride==da.vertexOverride);
    dev.endFrame();
    for(int i=0;i<12&&(tris.empty()||status.empty());++i){dev.beginFrame(128,128);dev.endFrame();}
    AIVERSE_TEST_CHECK(tris.size()==2*sizeof(GiGpuBvhTri)&&status.size()==4);
    uint32_t word=0;std::memcpy(&word,status.data(),4);
    AIVERSE_TEST_CHECK(giGpuCasterStatusAccepted(word));
    GiGpuBvhTri r{},s{};std::memcpy(&r,tris.data(),sizeof(r));std::memcpy(&s,tris.data()+sizeof(r),sizeof(s));
    AIVERSE_TEST_CHECK(r.a.x==-1.f&&r.b.x==0.f&&r.c.y==.5f);
    AIVERSE_TEST_CHECK(s.a.x==1.25f&&s.b.x==2.25f&&s.c.y==.5f);
    AIVERSE_TEST_CHECK(a.shutdownAfterIdle()&&b.shutdownAfterIdle()&&owner.visibilityReleaseReady(dev));
    owner.releaseAll(dev);shared.reset();renderer.shutdown();
    for(auto h:{rigid.vb,rigid.ib,skin.vb,skin.ib,dst.triangles,dst.nodes,dst.status})dev.destroyBuffer(h);
    dev.destroyCompute(expand);dev.destroyCompute(refit);
    std::cout<<"[vivid-vulkan-override] raster submission / actual posed BVH PASS\n";
    return 0;
}
