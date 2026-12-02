// Recording RHI exercises source admission and pose -> indexed expansion
// encoding. It deliberately does not pretend to execute Metal kernels.
#include "engine/render/RtDeformCasterSource.h"
#include "engine/render/LumaWeaveScreenMetal.h"
#include "engine/render/LumaRtDeformCasterSource.h"
#include "engine/render/LumaMixedCasterRoster.h"
#include "engine/render/GeometryClipmapLumaPublication.h"
#include "engine/render/LumaMixedSceneOwners.h"
#include "engine/render/LumaCheckedViewDemand.h"
#include "engine/render/GiCpuAlphaVisibility.h"
#include "engine/render/MacroUploadedRelief.h"
#include "engine/render/LumaGpuReliefPacket.h"
#include <type_traits>
#include "engine/render/ModelTextureCache.h"
#include "engine/render/LumaCpuAlphaDrawCapture.h"
#include "engine/render/TerraWeaveCavernsShardGpuHost.h"
#include "engine/render/TerraWeaveHorizonModel.h"
#include "engine/render/TerraWeaveHorizonWindPatch.h"
#include "engine/render/TerraWeaveImpostorAtlas.h"
#include "tests/cloth/FakeDevice.h"
#include "tests/AlwaysCheck.h"
#include <string_view>

using namespace aiverse::render;
struct VisibilityDevice:FakeDevice {
    uint64_t serial=1;
    uint64_t frameSerial()const override{return serial;}
    uint64_t gpuSubmissionFence()const override{return serial;}
    uint64_t gpuCompletedFence()const override{return serial-1;}
    bool bufferInfo(gfx::BufferHandle h,gfx::BufferInfo& out)const override{
        auto i=buffers.find(h.id);if(i==buffers.end())return false;
        out={i->second.size(),1};return true;
    }
    bool textureInfo(gfx::TextureHandle h,gfx::TextureInfo& out)const override{
        auto i=textureSpecs.find(h.id);if(i==textureSpecs.end())return false;
        out=i->second;return true;
    }
    std::map<uint32_t,gfx::TextureInfo> textureSpecs;
    bool acceptExplicitAlphaMip=false,failTextureCreation=false,failReliefPipeline=false;
    size_t reliefPipelineCreates=0,reliefStatusPipelineCreates=0;
    std::vector<uint8_t> lastRgbaBase;
    std::vector<uint8_t> lastAlphaMip;
    bool updateTextureRegion(gfx::TextureHandle h,const gfx::TextureUploadDesc& d)override{
        if(!acceptExplicitAlphaMip||!textureSpecs.count(h.id)||!d.data||d.mipLevel<=0||
           d.width<=0||d.height<=0||d.rowPitchBytes<d.width*4)return false;
        lastAlphaMip.clear();
        const auto* p=static_cast<const uint8_t*>(d.data);
        for(int y=0;y<d.height;++y)for(int x=0;x<d.width;++x)
            lastAlphaMip.push_back(p[size_t(y)*d.rowPitchBytes+size_t(x)*4u+3u]);
        return true;
    }
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d)override{
        if(failTextureCreation)return {};
        if(d.data&&d.format==gfx::PixelFormat::RGBA8&&d.width>0&&d.height>0&&d.width<=512&&d.height<=512){
            const auto* p=static_cast<const uint8_t*>(d.data);
            lastRgbaBase.assign(p,p+size_t(d.width)*d.height*4u);
        }
        const auto h=FakeDevice::createTexture(d);textureSpecs[h.id]={d.width,d.height,d.format};return h;
    }
    void destroyTexture(gfx::TextureHandle h)override{
        textureSpecs.erase(h.id);FakeDevice::destroyTexture(h);
    }
    bool supports(gfx::PixelFormat f)const override{return f==gfx::PixelFormat::RGBA16F||FakeDevice::supports(f);}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&)override{return {next++};}
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d)override{
        const bool relief=d.msl&&std::string_view(d.msl).find("#define LUMAWEAVE_RELIEF_VISIBILITY 1")!=std::string_view::npos;
        if(relief){
            ++reliefPipelineCreates;
            const bool status=std::string_view(d.msl).find("#define LUMAWEAVE_GPU_CASTER_STATUS 1")!=std::string_view::npos;
            if(status)++reliefStatusPipelineCreates;
            if(failReliefPipeline)return {};
            if(info_.backend==gfx::Backend::Vulkan&&status&&(!d.glsl||
               std::string_view(d.glsl).find("#define LUMAWEAVE_GPU_CASTER_STATUS 1")==std::string_view::npos))return {};
            if(info_.backend==gfx::Backend::Vulkan&&(!d.glsl||
               std::string_view(d.glsl).find("#define LUMAWEAVE_RELIEF_VISIBILITY 1")==std::string_view::npos))
                return {};
        }
        return FakeDevice::createCompute(d);
    }
    bool vkPose=false,refuseGeometryRead=false;
    uint32_t geometryReads=0,statusCopies=0;
    bool supportsBufferPushConstantCompute(uint32_t n)const override{return vkPose&&n<=6;}
    bool supportsStorageBufferCopy()const override{return vkPose;}
    bool supportsComputeGeometryRead()const override{return vkPose;}
    std::map<uint32_t,gfx::BufferType> bufferTypes;
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d)override{
        const auto h=FakeDevice::createBuffer(d);if(h.valid())bufferTypes[h.id]=d.type;return h;
    }
    void destroyBuffer(gfx::BufferHandle h)override{bufferTypes.erase(h.id);FakeDevice::destroyBuffer(h);}
    bool computeGeometryReadable(gfx::BufferHandle h)const override{return vkPose&&buffers.count(h.id);}
    bool computeVertexStreamReadable(gfx::BufferHandle h)const override{
        return computeGeometryReadable(h)&&bufferTypes.at(h.id)==gfx::BufferType::Storage;
    }
    bool computeIndexStreamReadable(gfx::BufferHandle h)const override{
        return computeGeometryReadable(h)&&(bufferTypes.at(h.id)==gfx::BufferType::Index||
                                          bufferTypes.at(h.id)==gfx::BufferType::Storage);
    }
    bool bindComputeGeometryRead(int,gfx::BufferHandle h)override{
        if(!inCompute||refuseGeometryRead||!computeGeometryReadable(h))return false;
        ++geometryReads;return true;
    }
    bool copyStorageBufferChecked(gfx::BufferHandle src,gfx::BufferHandle dst,size_t n,size_t so,size_t to)override{
        if(!vkPose||!buffers.count(src.id)||!buffers.count(dst.id)||src==dst||
           so>buffers.at(src.id).size()||n>buffers.at(src.id).size()-so||
           to>buffers.at(dst.id).size()||n>buffers.at(dst.id).size()-to)return false;
        std::memcpy(buffers.at(dst.id).data()+to,buffers.at(src.id).data()+so,n);++statusCopies;return true;
    }
    int failSharedAfter=-1;
    bool updateSharedBufferChecked(gfx::BufferHandle h,const void* p,size_t bytes,size_t off)override{
        if(failSharedAfter==0||!h.valid()||!p||!bytes||!buffers.count(h.id)||
           off>buffers.at(h.id).size()||bytes>buffers.at(h.id).size()-off)return false;
        if(failSharedAfter>0)--failSharedAfter;
        updateBuffer(h,p,bytes,off);return true;
    }
    bool refuse=false;
    int failAfter=-1;
    size_t writes=0;
    bool updateStorageBufferChecked(gfx::BufferHandle h,const void* p,size_t bytes,size_t off)override{
        if(refuse||failAfter==0)return false;
        if(failAfter>0)--failAfter;
        ++writes;updateBuffer(h,p,bytes,off);return true;
    }
};
static void testVulkanPosePublication(){
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Vulkan;dev.computeEnabled=true;
    RtDeform owner(RtDeformPurpose::CheckedVisibility);
    AIVERSE_TEST_CHECK(!owner.supported(dev));
    dev.vkPose=true;AIVERSE_TEST_CHECK(owner.supported(dev));
    const auto allocate=[&](size_t bytes,gfx::BufferType type){
        gfx::BufferDesc d{};d.type=type;d.size=bytes;return dev.createBuffer(d);
    };
    Model m;m.vb=allocate(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
    m.ib=allocate(3*sizeof(uint32_t),gfx::BufferType::Index);
    m.nodes.resize(2);m.nodes[0].mesh=0;m.nodes[0].skin=0;
    m.bindWorld.resize(2);m.meshes.resize(1);m.materials.resize(1);
    m.skins.resize(1);m.skins[0].joints={1};m.skins[0].inverseBind.resize(1);
    Primitive p;p.indexCount=p.vertexCount=3;p.jointPalette={0};p.morphTargets=1;
    m.meshes[0].primitives.push_back(p);
    gfx::TextureDesc td{};td.width=6;td.height=1;td.format=gfx::PixelFormat::RGBA32F;
    m.morphTex=dev.createTexture(td);m.morphTexWidth=6;m.nodes[0].weights[0]=.5f;
    ModelDraw draw;draw.model=&m;
    std::vector<RtDeformCasterPrimitive> poses;
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    AIVERSE_TEST_CHECK(poses.size()==1&&poses[0].mode()==(kRtDeformSkin|kRtDeformMorph));
    td.width=3;td.height=2;
    m.baked.tex=dev.createTexture(td);m.baked.rows=2;m.baked.joints=1;m.baked.skin=0;
    BakedSample baked;draw.baked=&baked;draw.world=mat4::translate({2,0,0});
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    AIVERSE_TEST_CHECK(poses.size()==2&&poses[1].mode()==(kRtDeformBaked|kRtDeformMorph));
    draw.baked=nullptr;draw.vertexOverride=m.vb;draw.vertexOverrideCount=3;
    AIVERSE_TEST_CHECK(!appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16)&&poses.size()==2);
    const auto custom=allocate(3*sizeof(ModelVertex),gfx::BufferType::Storage);
    draw.vertexOverride=custom;draw.world=mat4::translate({4,0,0});
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    AIVERSE_TEST_CHECK(poses.size()==3&&poses[2].mode()==kRtDeformSkin);
    draw.vertexOverride={};draw.vertexOverrideCount=0;
    const std::array<GiGpuDeformedCasterBatch,3> batches{poses[0].deformedCasterBatch(owner),poses[1].deformedCasterBatch(owner),
                                                      poses[2].deformedCasterBatch(owner)};
    LumaWeaveScreenMetal producer;AIVERSE_TEST_CHECK(producer.initialize(dev));
    AIVERSE_TEST_CHECK(producer.gpuCasterSourcesSupported(false,true)&&producer.gpuCasterSourcesSupported(true,false));
    const std::array<GiGpuBvhTri,1> prefix{{{{0,0,1,0},{1,0,1,0},{0,1,1,0},{}}}};
    dev.beginFrame(1,1);
    AIVERSE_TEST_CHECK(producer.setGpuCasterGeometry(prefix,{},7,42,4,{},batches));
    AIVERSE_TEST_CHECK(dev.geometryReads==6&&owner.stats().dispatches==3&&dev.statusCopies==1);
    AIVERSE_TEST_CHECK(producer.geometryRevision()==7&&producer.geometryCurrentForScene(42));
    std::vector<RtDeformCasterPrimitive> next;
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,8,next,16));
    const std::array<GiGpuDeformedCasterBatch,1> later{next[0].deformedCasterBatch(owner)};
    dev.refuseGeometryRead=true;
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,{},8,42,2,{},later));
    AIVERSE_TEST_CHECK(producer.geometryRevision()==7&&dev.statusCopies==1);
    dev.refuseGeometryRead=false;
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,{},8,42,2,{},later)); // partial slot fenced
    dev.endFrame();++dev.serial;
    AIVERSE_TEST_CHECK(producer.shutdown()&&owner.visibilityReleaseReady(dev));
    owner.releaseAll(dev);dev.destroyBuffer(m.vb);dev.destroyBuffer(m.ib);dev.destroyBuffer(custom);
    dev.destroyTexture(m.morphTex);dev.destroyTexture(m.baked.tex);
    AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
    const std::string_view glsl=rtDeformVisibilityKernelGlsl();
    AIVERSE_TEST_CHECK(glsl.find("#define RTD_CHECKED_VISIBILITY 1")!=std::string_view::npos&&
                       glsl.find("ji[q]>=u.e.y")<glsl.find("r0 += P[u.b.y + slot * 3u]"));
}

static void testCheckedViewDemand(){
    LumaCheckedViewDemand demand;
    AIVERSE_TEST_CHECK(!demand.required()&&demand.admits(0)&&demand.admits(1));
    AIVERSE_TEST_CHECK(demand.require(7)&&demand.require(7)&&demand.required());
    AIVERSE_TEST_CHECK(demand.admits(7)&&!demand.admits(8)&&!demand.admits(0));
    AIVERSE_TEST_CHECK(!demand.require(8)&&!demand.require(7)&&!demand.admits(7));
    demand.reset();
    AIVERSE_TEST_CHECK(!demand.require(0)&&!demand.require(9)&&!demand.admits(9));
    demand.reset();
    AIVERSE_TEST_CHECK(demand.require(9)&&demand.admits(9)&&!demand.admits(7));
}
static void testAutomaticMixedRoster(bool vulkan){
    VisibilityDevice dev;dev.info_.backend=vulkan?gfx::Backend::Vulkan:gfx::Backend::Metal;
    dev.computeEnabled=true;dev.vkPose=vulkan;
    RtDeform owner(RtDeformPurpose::CheckedVisibility);
    const auto allocate=[&](size_t bytes,gfx::BufferType type){
        gfx::BufferDesc d{};d.type=type;d.size=bytes;return dev.createBuffer(d);
    };
    Model rigid,skin;
    for(auto* m:{&rigid,&skin}){
        m->vb=allocate(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
        m->ib=allocate(3*sizeof(uint32_t),gfx::BufferType::Index);
        m->nodes.resize(1);m->nodes[0].mesh=0;m->order={0};m->bindWorld={mat4::identity()};
        m->meshes.resize(1);m->materials.resize(1);
        Primitive p;p.indexCount=p.vertexCount=3;m->meshes[0].primitives.push_back(p);
    }
    rigid.vertices.resize(3);rigid.vertices[0].pos={0,0,1};rigid.vertices[1].pos={1,0,1};
    rigid.vertices[2].pos={0,1,1};rigid.indices={0,1,2};
    skin.nodes.resize(2);skin.order={0,1};skin.bindWorld={mat4::identity(),mat4::identity()};
    skin.nodes[0].skin=0;skin.skins.resize(1);skin.skins[0].joints={1};
    skin.skins[0].inverseBind={mat4::identity()};skin.meshes[0].primitives[0].jointPalette={0};
    const auto custom=allocate(3*sizeof(ModelVertex),gfx::BufferType::Storage);
    ModelDraw d;d.model=&rigid;d.world=mat4::translate({1000,0,0});
    ModelDraw o=d;o.vertexOverride=custom;o.vertexOverrideCount=3;
    ModelDraw p;p.model=&skin;p.world=mat4::translate({-1000,0,0});
    LumaMixedCasterRoster roster(dev,{},42,7,1,false,8,&owner);
    AIVERSE_TEST_CHECK(roster.appendDraw(d)&&roster.appendDraw(o)&&roster.appendDraw(p));
    // RT-only foliage classification must not change retained CPU visibility.
    LumaMixedCasterRoster foliage(dev,{},42,7,1,false,2,&owner);
    auto grassDraw=d;grassDraw.flags=kDrawStatic|kDrawRtFoliage;
    AIVERSE_TEST_CHECK(foliage.appendDraw(grassDraw)&&foliage.stats().triangles==1);
    grassDraw.flags|=kDrawNoCastShadow;grassDraw.useVertexParameters=true;
    AIVERSE_TEST_CHECK(foliage.appendDraw(grassDraw)&&foliage.stats().triangles==1&&foliage.seal(true));
    LumaMixedCasterRoster bentGrass(dev,{},42,7,1,false,2,&owner);
    grassDraw.flags=kDrawStatic|kDrawRtFoliage;
    AIVERSE_TEST_CHECK(!bentGrass.appendDraw(grassDraw)&&!bentGrass.seal(true));
    // Recording reference: the raw adapter refuses without an explicit
    // renderer graph certificate. Compare actual retained positions.
    {
        auto materials=rigid.materials;materials[0].shaderGraph=terraweave::canopyWindGraph();
        ModelDraw motion=d;motion.materials=&materials;motion.useVertexParameters=true;
        motion.vertexParameters={.2f,.1f,0.f,0.f};
        std::vector<GeometryClipmapLumaSceneCaster> moved;
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2));
        AIVERSE_TEST_CHECK(appendLumaModelDrawCasters(motion,false,1,moved,2,true,true));
        const float wave=.62f+.38f*std::sin(1000.f*.073f+.051f);
        AIVERSE_TEST_CHECK(moved.size()==1&&std::abs(moved[0].triangle.a.x-(1000.f+.2f*wave))<.0002f);
        AIVERSE_TEST_CHECK(std::abs(moved[0].triangle.a.z-(1.f+.1f*wave))<.0001f);
        auto root=rigid.vertices[0];root.color&=0x00ffffffu;float3 still;
        AIVERSE_TEST_CHECK(canonicalCanopyPosition(root,d.world,motion.vertexParameters,still)&&still.x==1000.f&&still.z==1.f);
        materials[0].shaderGraph=std::make_shared<graph::Program>(*terraweave::canopyWindGraph());
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2,true,true)&&moved.size()==1);
        materials[0].shaderGraph=terraweave::canopyWindGraph();
        rigid.meshes[0].primitives[0].lightmapUv=true;
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2,true,true)&&moved.size()==1);
        rigid.meshes[0].primitives[0].lightmapUv=false;
        motion.vertexParameters.w=2.f;
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2,true,true)&&moved.size()==1);
    }
    // Horizon metadata is the actual RGBA8 payload, not a CPU wind-field
    // resample. Check both programs, alpha zero and exact-field neutral.
    {
        auto materials=rigid.materials;ModelDraw motion=d;motion.materials=&materials;
        motion.useVertexParameters=true;motion.vertexParameters={.2f,.1f,0.f,0.f};
        motion.hostSelectedRigidLod=true;motion.lodLevel=0;
        const uint32_t saved=rigid.vertices[0].color;
        std::vector<GeometryClipmapLumaSceneCaster> moved;
        materials[0].shaderGraph=terraweave::horizonSpatialWindGraph();
        rigid.vertices[0].color=0xff00ffffu; // red=255 green=255 blue=0
        AIVERSE_TEST_CHECK(hostRigidLodDrawAdmitted(motion));
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2)&&moved.empty());
        AIVERSE_TEST_CHECK(appendLumaModelDrawCasters(motion,false,1,moved,2,true,true)&&moved.size()==1);
        const float angle=.5235987756f;
        const float x=(.2f*std::cos(angle)-.1f*std::sin(angle))*1.25f*.62f;
        const float z=(.2f*std::sin(angle)+.1f*std::cos(angle))*1.25f*.62f;
        AIVERSE_TEST_CHECK(std::abs(moved[0].triangle.a.x-(1000.f+x))<.0002f&&
                           std::abs(moved[0].triangle.a.z-(1.f+z))<.0001f);
        materials[0].shaderGraph=terraweave::horizonExactFieldWindGraph();
        rigid.vertices[0].color=0xff00ff00u; // signed local X=-1, Z=+1
        motion.vertexParameters={.2f,0.f,0.f,0.f};moved.clear();
        AIVERSE_TEST_CHECK(appendLumaModelDrawCasters(motion,false,1,moved,2,true,true)&&moved.size()==1);
        const float wave=.62f+.38f*std::sin(1000.f*.007f+.011f);
        AIVERSE_TEST_CHECK(std::abs(moved[0].triangle.a.x-(1000.f-.2f*wave))<.0002f&&
                           std::abs(moved[0].triangle.a.z-(1.f+.2f*wave))<.0001f);
        auto root=rigid.vertices[0];root.color&=0x00ffffffu;float3 still;
        AIVERSE_TEST_CHECK(canonicalVertexMotionPosition(CanonicalVertexMotionKind::ExactFieldWind,root,d.world,motion.vertexParameters,still)&&still.x==1000.f&&still.z==1.f);
        root.color=0xffff8080u; // neutral velocity, full alpha/gust
        AIVERSE_TEST_CHECK(canonicalVertexMotionPosition(CanonicalVertexMotionKind::ExactFieldWind,root,d.world,motion.vertexParameters,still)&&still.x==1000.f&&still.z==1.f);
        rigid.vertices[0].color=saved;
    }
    // Real retained rig upload generations (recording RHI), exact selected
    // material slots, hierarchy and flutter. No name-based recovery.
    {
        Model rigged;
        rigged.vertices=rigid.vertices;rigged.indices=rigid.indices;
        rigged.nodes=rigid.nodes;rigged.order=rigid.order;
        rigged.bindWorld=rigid.bindWorld;rigged.meshes=rigid.meshes;rigged.materials=rigid.materials;
        rigged.batching.autoLod=false;rigged.batching.mergeRigid=false;
        wind::WindMaskLibrary masks;wind::WindProfile profile;
        std::vector<wind::WindNodeDesc> parts(2);
        parts[0].tip={0,2,0};
        parts[1].parent=0;parts[1].pivot={0,1,0};parts[1].tip={1,2,0};
        const auto packed=wind::buildWindRig(parts,profile,masks,7);
        std::vector<uint8_t> table,atlas;int tw=0,th=0,aw=0,ah=0;
        wind::packWindRig(packed,table,tw,th);masks.packAtlas(atlas,aw,ah);
        for(const auto& v:rigged.vertices)(void)v;
        for(auto& v:rigged.vertices){v.color=wind::encodeWindVertex(1,1.f,0.f);v.nrm={0,1,0};}
        rigged.images.resize(2);
        const auto install=[&](size_t i,int width,int height,const std::vector<uint8_t>& bytes){
            auto& image=rigged.images[i];image.width=width;image.height=height;image.nearest=true;image.repeat=false;
            image.sharedRgba=std::make_shared<const std::vector<uint8_t>>(bytes);
            gfx::TextureDesc td{};td.width=width;td.height=height;td.format=gfx::PixelFormat::RGBA8;
            td.data=image.sharedRgba->data();td.filter=gfx::Filter::Nearest;td.repeat=false;
            image.tex=dev.createTexture(td);image.sourcePixelGeneration=image.sharedRgba;
        };
        install(0,tw,th,table);install(1,aw,ah,atlas);
        auto& mat=rigged.materials[0];mat.shaderGraph=wind::windRigGraph();mat.graphTextures[0]=0;mat.graphTextures[1]=1;
        rigged.vb=allocate(rigged.vertices.size()*sizeof(ModelVertex),gfx::BufferType::Vertex);
        rigged.ib=allocate(rigged.indices.size()*sizeof(uint32_t),gfx::BufferType::Index);
        ModelDraw motion;motion.model=&rigged;motion.useVertexParameters=true;motion.vertexParameters={.2f,.1f,1.f,.3f};
        motion.world=mat4::translate({20,0,0})*mat4::scale({-2,3,1});
        motion.hostSelectedRigidLod=true;motion.lodLevel=0;
        std::vector<GeometryClipmapLumaSceneCaster> moved;std::vector<CheckedPackedWindRig> receipts;
        AIVERSE_TEST_CHECK(hostRigidLodDrawAdmitted(motion));
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2,true,true)&&moved.empty());
        AIVERSE_TEST_CHECK(appendLumaModelDrawCasters(motion,false,1,moved,2,true,true,&dev,&receipts)&&moved.size()==1&&receipts.size()==1);
        const auto& v=rigged.vertices[0];
        const auto off=wind::PackedWindRig(table,tw,atlas,aw).offset({v.pos.x,v.pos.y,v.pos.z},{0,1,0},v.color,{.2f,.1f,1.f,.3f});
        const auto expected=motion.world.transformPoint(v.pos+float3{off.x,off.y,off.z});
        AIVERSE_TEST_CHECK(std::abs(moved[0].triangle.a.x-expected.x)<.0001f&&std::abs(moved[0].triangle.a.y-expected.y)<.0001f);
        AIVERSE_TEST_CHECK(receipts[0].current(dev));
        rigged.images[1].sourcePixelGeneration.reset();
        AIVERSE_TEST_CHECK(!receipts[0].current(dev));
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2,true,true,&dev,&receipts)&&moved.size()==1);
        rigged.images[1].sourcePixelGeneration=rigged.images[1].sharedRgba;
        rigged.vertices[0].color=wind::encodeWindVertex(99,1.f,0.f);
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(motion,false,1,moved,2,true,true,&dev,&receipts)&&moved.size()==1);
        for(auto& image:rigged.images)dev.destroyTexture(image.tex);
        AIVERSE_TEST_CHECK(!receipts[0].current(dev));
        dev.destroyBuffer(rigged.vb);dev.destroyBuffer(rigged.ib);
    }
    // Nearest cutout: a real ray through the transparent half must miss,
    // a ray through the opaque half must hit. No alpha-blind fallback.
    {
        Model mask;
        mask.vertices=rigid.vertices;mask.indices=rigid.indices;
        mask.nodes=rigid.nodes;mask.order=rigid.order;
        mask.bindWorld=rigid.bindWorld;mask.meshes=rigid.meshes;mask.materials=rigid.materials;
        mask.vb=allocate(mask.vertices.size()*sizeof(ModelVertex),gfx::BufferType::Vertex);
        mask.ib=allocate(mask.indices.size()*sizeof(uint32_t),gfx::BufferType::Index);
        mask.vertices[0].uv={0,0};mask.vertices[1].uv={1,0};mask.vertices[2].uv={0,1};
        auto& m=mask.materials[0];m.alpha=AlphaMode::Mask;m.baseTex=0;m.vertexColors=false;
        mask.images.resize(1);auto& img=mask.images[0];
        img.width=2;img.height=1;img.nearest=true;img.repeat=false;
        img.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::vector<uint8_t>{255,255,255,0,255,255,255,255});
        gfx::TextureDesc td{};td.width=2;td.height=1;td.format=gfx::PixelFormat::RGBA8;
        td.filter=gfx::Filter::Nearest;td.repeat=false;td.data=img.sharedRgba->data();
        img.tex=dev.createTexture(td);img.sourcePixelGeneration=img.sharedRgba;
        ModelDraw draw;draw.model=&mask;
        std::vector<GeometryClipmapLumaSceneCaster> triangles;
        std::vector<CheckedNearestCutout> receipts;LumaCasterInspectionBudget work;
        const auto collect=[&](size_t limit){return appendLumaModelDrawCasters(draw,false,1,triangles,limit,true,false,nullptr,nullptr,&dev,&receipts,&work);};
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(draw,false,1,triangles,8)&&triangles.empty());
        AIVERSE_TEST_CHECK(collect(8)&&triangles.size()==1&&receipts.size()==1&&receipts[0].current(dev));
        auto bvh=GiGpuBvh::fromPackedTriangles({triangles[0].triangle});
        AIVERSE_TEST_CHECK(bvh.trace({.25f,.1f,0},{0,0,1},10).distance==10.f);
        AIVERSE_TEST_CHECK(std::abs(bvh.trace({.75f,.1f,0},{0,0,1},10).distance-1.f)<.0001f);
        const size_t count=triangles.size();
        AIVERSE_TEST_CHECK(!collect(count)&&triangles.size()==count&&receipts.size()==1);
        img.nearest=false;AIVERSE_TEST_CHECK(!collect(8)&&!receipts[0].current(dev)&&triangles.size()==count);
        img.nearest=true;img.sourcePixelGeneration.reset();
        AIVERSE_TEST_CHECK(!collect(8)&&!receipts[0].current(dev));
        img.sourcePixelGeneration=img.sharedRgba;
        LumaCasterInspectionBudget tiny(1);
        AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(draw,false,1,triangles,8,true,false,nullptr,nullptr,&dev,&receipts,&tiny)&&triangles.size()==count);
        dev.destroyTexture(img.tex);AIVERSE_TEST_CHECK(!receipts[0].current(dev));
        dev.destroyBuffer(mask.vb);dev.destroyBuffer(mask.ib);
    }
    auto skipped=p;skipped.layers=2;
    AIVERSE_TEST_CHECK(roster.appendDraw(skipped));
    const GeometryClipmapLumaSceneCaster external{{{0,0,3,0},{1,0,3,0},{0,1,3,0},{}},{}};
    const std::array<GeometryClipmapLumaSceneCaster,1> extra{external};
    AIVERSE_TEST_CHECK(roster.appendCpuOwner({extra,{},true}));
    AIVERSE_TEST_CHECK(roster.stats().triangles==4&&roster.stats().cpuDraws==1&&
                       roster.stats().overrideDraws==1&&roster.stats().deformedDraws==1&&roster.stats().skipped==1);
    AIVERSE_TEST_CHECK(!roster.cpu().complete&&roster.seal(true));
    AIVERSE_TEST_CHECK(roster.cpu().complete&&roster.cpu().triangles[0].triangle.a.x==1000.f);
    AIVERSE_TEST_CHECK(!roster.appendDraw(d)&&roster.sealed());
    AIVERSE_TEST_CHECK(roster.stats().inspectionWork>roster.stats().modelDraws);
    // Pure route failure is sticky, even if a later draw is representable.
    LumaMixedCasterRoster refused(dev,{},42,8,1,false,8,&owner);
    auto invalid=o;invalid.vertexOverride=rigid.ib;
    AIVERSE_TEST_CHECK(refused.appendDraw(d)&&!refused.appendDraw(invalid));
    AIVERSE_TEST_CHECK(!refused.appendDraw(p)&&!refused.seal(true)&&!refused.cpu().complete);
    LumaMixedCasterRoster limited(dev,{},42,8,1,false,1,&owner);
    AIVERSE_TEST_CHECK(limited.appendDraw(d)&&!limited.appendDraw(o)&&!limited.seal(true));
    LumaMixedCasterRoster missing(dev,{},42,8,1,false,8,&owner);
    AIVERSE_TEST_CHECK(missing.appendDraw(d)&&!missing.seal(false)&&!missing.seal(true));
    LumaMixedCasterRoster wrongLod(dev,{},42,8,1,false,8,&owner);
    auto lod=d;lod.lodLevel=1;AIVERSE_TEST_CHECK(!wrongLod.appendDraw(lod));
    // Same forced authored index range, independent of automatic LOD policy.
    rigid.indices.insert(rigid.indices.end(),{2,1,0});
    rigid.meshes.push_back(rigid.meshes[0]);
    rigid.meshes[1].primitives[0].firstIndex=3;
    rigid.meshes[0].lods.push_back({1,20.f});
    lod.hostSelectedRigidLod=true;lod.lodLevel=99; // clamp to last authored tier
    std::vector<mat4> posedNodes{mat4::translate({0,5,0})};lod.nodeWorld=&posedNodes;
    for(bool autoLod:{false,true}){
        LumaMixedCasterRoster selected(dev,{},42,8,1,autoLod,4,&owner);
        AIVERSE_TEST_CHECK(hostRigidLodDrawAdmitted(lod)&&hostRigidLodMesh(rigid,rigid.nodes[0],99)==1);
        AIVERSE_TEST_CHECK(selected.appendDraw(lod)&&selected.seal(true));
        AIVERSE_TEST_CHECK(selected.cpu().triangles.size()==1&&selected.cpu().triangles[0].triangle.a.y==6.f);
    }
    rigid.meshes[0].lods[0].mesh=99;
    LumaMixedCasterRoster badSelected(dev,{},42,8,1,false,4,&owner);
    AIVERSE_TEST_CHECK(!hostRigidLodDrawAdmitted(lod)&&!badSelected.appendDraw(lod)&&!badSelected.seal(true));
    rigid.meshes[0].lods.clear();rigid.meshes.resize(1);rigid.indices.resize(3);
    LumaMixedCasterRoster wrongOrder(dev,{},42,8,1,false,8,&owner);
    rigid.order={};AIVERSE_TEST_CHECK(!wrongOrder.appendDraw(d));rigid.order={0};
    LumaMixedCasterRoster externalBudget(dev,{},42,8,1,false,2,&owner);
    AIVERSE_TEST_CHECK(externalBudget.remainingTriangles()==2);
    AIVERSE_TEST_CHECK(externalBudget.inspectRigidOwnerModel(rigid));
    AIVERSE_TEST_CHECK(externalBudget.appendCpuOwner({extra,{},true})&&externalBudget.remainingTriangles()==1);
    AIVERSE_TEST_CHECK(!externalBudget.rejectOwner()&&externalBudget.failed()&&
                       externalBudget.remainingTriangles()==0&&!externalBudget.seal(true));
    LumaMixedCasterRoster externalOrder(dev,{},42,8,1,false,8,&owner);
    rigid.order={};AIVERSE_TEST_CHECK(!externalOrder.inspectRigidOwnerModel(rigid));rigid.order={0};
    AIVERSE_TEST_CHECK(!externalOrder.seal(true));
    LumaMixedCasterRoster wrongOrigin(dev,{},42,8,1,false,8,&owner);
    AIVERSE_TEST_CHECK(!wrongOrigin.appendCpuOwner({extra,{1,0,0},true}));
    LumaMixedCasterRoster refusedCapture(dev,{},42,8,1,false,8,&owner);
    Renderer3D uninitialized;int submitted=0;
    AIVERSE_TEST_CHECK(!refusedCapture.captureModelDraws(uninitialized,[&]{++submitted;})&&submitted==1);
    // Owner plan and proof are independent of GPU capability. Invalid
    // ownership shape is rejected before any raster submission.
    int worldIdentity=0,terrainIdentity=0,geometryIdentity=0,dynamicIdentity=0;
    bool proofCurrent=true;
    LumaMixedSceneOwner named;
    named.identity=&dynamicIdentity;
    named.submit=[](Renderer3D&,GeometryClipmapRenderOriginCm){};
    named.current=[&]{return proofCurrent;};
    std::vector<LumaMixedSceneOwner> plan{named};
    const auto validPlan=[&]{return lumaMixedSceneOwnerPlanValid(&worldIdentity,&terrainIdentity,&geometryIdentity,plan);};
    AIVERSE_TEST_CHECK(validPlan()&&lumaMixedSceneOwnersCurrent(plan,[]{return true;}));
    plan.push_back(named);AIVERSE_TEST_CHECK(!validPlan());plan.pop_back();
    plan[0].identity=&terrainIdentity;AIVERSE_TEST_CHECK(!validPlan());plan[0]=named;
    plan[0].route=LumaMixedSceneOwnerRoute::Explicit;AIVERSE_TEST_CHECK(!validPlan());
    plan[0].append=[](LumaMixedCasterRoster&){return true;};AIVERSE_TEST_CHECK(validPlan());
    plan[0].route=LumaMixedSceneOwnerRoute::NonCaster;AIVERSE_TEST_CHECK(!validPlan());plan[0]=named;
    AIVERSE_TEST_CHECK(!lumaMixedSceneOwnersCurrent(plan,{}));
    AIVERSE_TEST_CHECK(lumaMixedSceneSurfaceGroupCurrent(plan,0,9)&&
                       !lumaMixedSceneSurfaceGroupCurrent(plan,7,9));
    plan[0].route=LumaMixedSceneOwnerRoute::CheckedGeometry;
    AIVERSE_TEST_CHECK(!validPlan());
    plan[0].submitChecked=[](Renderer3D&,GeometryClipmapRenderOriginCm,LumaMixedCasterRoster&){return false;};
    AIVERSE_TEST_CHECK(validPlan());
    plan[0].surfaceGroupCurrent=[](uint64_t epoch,uint64_t soil){return epoch==7&&soil==9;};
    AIVERSE_TEST_CHECK(validPlan()&&lumaMixedSceneSurfaceGroupCurrent(plan,7,9)&&
                       !lumaMixedSceneSurfaceGroupCurrent(plan,8,9)&&
                       !lumaMixedSceneSurfaceGroupCurrent(plan,7,10)&&
                       !lumaMixedSceneSurfaceGroupCurrent(plan,0,9));
    auto duplicateCohort=plan.front();duplicateCohort.identity=&geometryIdentity;
    auto cohorts=plan;cohorts.push_back(duplicateCohort);
    AIVERSE_TEST_CHECK(!lumaMixedSceneSurfaceGroupCurrent(cohorts,7,9));
    proofCurrent=false;AIVERSE_TEST_CHECK(!lumaMixedSceneSurfaceGroupCurrent(plan,7,9));proofCurrent=true;
    plan[0]=named;
    LumaMixedCasterRoster proofRoster(dev,{},42,8,1,false,8,&owner);
    AIVERSE_TEST_CHECK(proofRoster.setHostCurrent([&]{return lumaMixedSceneOwnersCurrent(plan,[]{return true;});}));
    AIVERSE_TEST_CHECK(proofRoster.appendDraw(d)&&proofRoster.seal(true));
    proofCurrent=false;
    AIVERSE_TEST_CHECK(!proofRoster.hostOwnersCurrent()&&!proofRoster.seal(true));
    proofCurrent=true;
    LumaMixedCasterRoster namedRefusal(dev,{},42,8,1,false,8,&owner);
    int namedDraws=0;
    AIVERSE_TEST_CHECK(!namedRefusal.captureNamedModelDraws(&dynamicIdentity,uninitialized,{},[&]{++namedDraws;})&&namedDraws==1);
    // Publication uses the same immutable spans; no extra GPU mesh or
    // vertex readback. The existing screen owns both BVH slots.
    // Luma borrows the downstream PostProcess and the existing LightSystem.
    // These binding tests do not negotiate a rendered HDR scene.
    struct BindingPost final:PostProcess {
        bool active()const override{return false;}
        gfx::PassDesc scenePass(const gfx::PassDesc& out,int,int)override{return out;}
        void resolve(gfx::Device&,const gfx::PassDesc&,const PostFrame&)override{}
    } downstream;
    LumaWeavePostProcess post(downstream,uninitialized.lights);
    AIVERSE_TEST_CHECK(post.initialize(dev));post.beginView(42);
    AIVERSE_TEST_CHECK(!post.checkedSurfaceViewRequired());
    AIVERSE_TEST_CHECK(post.requireCheckedSurfaceView(7)&&post.checkedSurfaceViewRequired());
    AIVERSE_TEST_CHECK(!post.requireCheckedSurfaceView(8)&&!post.requireCheckedSurfaceView(7));
    post.beginView(42);
    AIVERSE_TEST_CHECK(!post.checkedSurfaceViewRequired());
    GeometryClipmapLumaPublicationRequest request;request.post=&post;request.sceneToken=42;request.maxTriangles=8;
    AIVERSE_TEST_CHECK(request.bindMixedRoster(roster)&&request.mixedRosterCurrent(7));
    GeometryClipmapLumaPublicationRequest guarded;guarded.post=&post;guarded.sceneToken=42;guarded.maxTriangles=8;
    AIVERSE_TEST_CHECK(guarded.bindMixedRoster(proofRoster)&&guarded.mixedRosterCurrent(8));
    proofCurrent=false;
    AIVERSE_TEST_CHECK(!guarded.mixedRosterCurrent(8));
    proofCurrent=true;
    AIVERSE_TEST_CHECK(!request.bindMixedRoster(roster)&&!request.mixedRosterCurrent(8));
    LumaMixedCasterRoster alphaRequestRoster(dev,{},42,8,1,false,8,&owner);
    AIVERSE_TEST_CHECK(alphaRequestRoster.enableAlphaVisibility()&&
                       alphaRequestRoster.setHostCurrent([]{return true;})&&
                       alphaRequestRoster.appendDraw(d)&&alphaRequestRoster.seal(true));
    GeometryClipmapLumaPublicationRequest hidden;hidden.post=&post;hidden.sceneToken=42;hidden.maxTriangles=8;
    AIVERSE_TEST_CHECK(hidden.bindMixedRoster(alphaRequestRoster)&&hidden.mixedRosterCurrent(8)&&
                       hidden.casters.triangles.empty()&&!hidden.casters.complete);
    auto tamperedAlpha=hidden;tamperedAlpha.casters.complete=true;
    AIVERSE_TEST_CHECK(!tamperedAlpha.mixedRosterCurrent(8));
    auto tampered=request;tampered.gpuCasters={};AIVERSE_TEST_CHECK(!tampered.mixedRosterCurrent(7));
    tampered=request;tampered.casters.origin.x=1;AIVERSE_TEST_CHECK(!tampered.mixedRosterCurrent(7));
    LumaWeaveScreenMetal producer;AIVERSE_TEST_CHECK(producer.initialize(dev));
    std::vector<GiGpuBvhTri> prefix;for(const auto& c:roster.cpu().triangles)prefix.push_back(c.triangle);
    dev.beginFrame(1,1);
    // The same CPU prefix plus opaque GPU-only override/pose suffix. The
    // fixed tail must NOT undergo the sorted CPU builder permutation.
    std::vector<GiCpuAlphaTriangle> fixedCoverage(prefix.size());
    fixedCoverage[0].image=0;fixedCoverage[0].uv={float2{0,0},float2{1,0},float2{0,1}};
    GiCpuAlphaImage fixedImage;fixedImage.filter=GiCpuAlphaFilter::Nearest;fixedImage.levels={{1,1,{0}}};
    std::vector<std::shared_ptr<const GiCpuAlphaImage>> images{std::make_shared<const GiCpuAlphaImage>(fixedImage)};
    auto tail=LumaGpuAlphaPacket::buildFixed(fixedCoverage,images,roster.stats().triangles);
    AIVERSE_TEST_CHECK(tail&&tail->prefixCount()==prefix.size()&&tail->triangleCount()==4);
    AIVERSE_TEST_CHECK(tail->nodes()[1].meta[0]==0&&tail->nodes()[1+3*prefix.size()].meta[0]==0xffffffffu);
    auto wrongTail=LumaGpuAlphaPacket::buildFixed(fixedCoverage,images,5);
    AIVERSE_TEST_CHECK(wrongTail&&!producer.setGpuCasterGeometry(prefix,roster.overrides(),7,42,8,roster.clusters(),roster.deformed(),&*wrongTail));
    AIVERSE_TEST_CHECK(producer.setGpuCasterGeometry(prefix,roster.overrides(),7,42,8,roster.clusters(),roster.deformed(),&*tail));
    AIVERSE_TEST_CHECK(producer.geometryCurrentForScene(42)&&producer.geometryRevision()==7&&
                       producer.gpuCasterGeometryActive()&&producer.alphaGeometryActive());
    dev.endFrame();++dev.serial;
    AIVERSE_TEST_CHECK(!roster.current(42,7)&&!roster.cpu().complete&&!request.mixedRosterCurrent(7));
    AIVERSE_TEST_CHECK(post.shutdown()&&producer.shutdown()&&owner.visibilityReleaseReady(dev));owner.releaseAll(dev);
    for(auto h:{rigid.vb,rigid.ib,skin.vb,skin.ib,custom})dev.destroyBuffer(h);
    AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
}

static void testCpuFilteredAlphaVisibility(){
    const auto plane=[](float z)->GiGpuBvhTri{return {{0,0,z,0},{1,0,z,0},{0,1,z,0},{}};};
    // Force source reordering, with transparent front, opaque back and
    // unrelated deeper faces. Transparent hits must never prune farther hits.
    std::vector<GiGpuBvhTri> tris{plane(4),plane(1),plane(5),plane(2),plane(3),plane(6)};
    std::vector<GiCpuAlphaTriangle> cov(tris.size());
    cov[1].image=0;cov[1].uv={float2{0,0},float2{1,0},float2{0,1}};
    GiCpuAlphaImage image;image.filter=GiCpuAlphaFilter::Trilinear;
    image.levels={{2,1,{0,255}},{1,1,{255}}};
    const auto snapshot=GiCpuAlphaVisibility::build(tris,cov,{image});
    AIVERSE_TEST_CHECK(snapshot&&snapshot->triangleCount()==6&&snapshot->alphaBytes()==3);
    const auto hit=[&](float x,float lod){
        const auto r=snapshot->trace({x,.1f,0},{0,0,1},10,lod);
        AIVERSE_TEST_CHECK(r);return r->distance;
    };
    AIVERSE_TEST_CHECK(std::abs(hit(.25f,0)-2.f)<.0001f);
    AIVERSE_TEST_CHECK(std::abs(hit(.75f,0)-1.f)<.0001f);
    AIVERSE_TEST_CHECK(std::abs(hit(.25f,.75f)-1.f)<.0001f);
    AIVERSE_TEST_CHECK(std::abs(hit(.25f,20)-1.f)<.0001f);
    AIVERSE_TEST_CHECK(std::abs(hit(.25f,-2)-2.f)<.0001f);
    AIVERSE_TEST_CHECK(!snapshot->trace({0,0,0},{0,0,0},10,0));
    AIVERSE_TEST_CHECK(!snapshot->trace({0,0,0},{0,0,1},10,std::numeric_limits<float>::quiet_NaN()));
    // Negative/repeated UV and bilinear seam. Clamp and repeat must differ.
    auto single=cov[1];single.uv={float2{-.125f,0},float2{-.125f,0},float2{-.125f,0}};
    image.filter=GiCpuAlphaFilter::Linear;image.levels.resize(1);
    auto clamp=GiCpuAlphaVisibility::build({plane(1)},{single},{image});
    image.repeatU=true;
    auto repeat=GiCpuAlphaVisibility::build({plane(1)},{single},{image});
    AIVERSE_TEST_CHECK(clamp&&repeat);
    AIVERSE_TEST_CHECK(clamp->trace({.1f,.1f,0},{0,0,1},10,0)->distance==10.f);
    AIVERSE_TEST_CHECK(std::abs(repeat->trace({.1f,.1f,0},{0,0,1},10,0)->distance-1.f)<.0001f);
    // Exact repeat seam has half alpha; base/vertex alpha still participate.
    single.uv={float2{0,0},float2{0,0},float2{0,0}};
    repeat=GiCpuAlphaVisibility::build({plane(1)},{single},{image});
    AIVERSE_TEST_CHECK(repeat&&repeat->trace({.1f,.1f,0},{0,0,1},10,0)->distance==1.f);
    single.vertexAlpha={.5f,.5f,.5f};
    repeat=GiCpuAlphaVisibility::build({plane(1)},{single},{image});
    AIVERSE_TEST_CHECK(repeat&&repeat->trace({.1f,.1f,0},{0,0,1},10,0)->distance==10.f);
    image.filter=GiCpuAlphaFilter::Nearest;single.vertexAlpha={1,1,1};
    single.uv={float2{.75f,0},float2{.75f,0},float2{.75f,0}};
    auto nearest=GiCpuAlphaVisibility::build({plane(1)},{single},{image});
    AIVERSE_TEST_CHECK(nearest&&nearest->trace({.1f,.1f,0},{0,0,1},10,0)->distance==1.f);
    single.baseAlpha=.25f;
    nearest=GiCpuAlphaVisibility::build({plane(1)},{single},{image});
    AIVERSE_TEST_CHECK(nearest&&nearest->trace({.1f,.1f,0},{0,0,1},10,0)->distance==10.f);
    single.image=1;AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(1)},{single},{image}));
    single.image=0;image.levels[0].alpha.pop_back();
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(1)},{single},{image}));
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(1)},{},{}));
    // Legacy path retains its ordinary opaque behavior and cap.
    auto legacy=GiGpuBvh::fromPackedTriangles(tris);
    AIVERSE_TEST_CHECK(legacy.trace({.25f,.1f,0},{0,0,1},10).distance==1.f);
}

static void testRetainedFilteredAlphaDraw(){
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.acceptExplicitAlphaMip=true;
    Model mask;
    mask.vertices.resize(3);mask.indices={0,1,2};
    mask.vertices[0].pos={0,0,1};mask.vertices[1].pos={1,0,1};mask.vertices[2].pos={0,1,1};
    mask.vertices[0].uv={0,0};mask.vertices[1].uv={1,0};mask.vertices[2].uv={0,1};
    mask.nodes.resize(1);mask.nodes[0].mesh=0;mask.order={0};mask.bindWorld={mat4::identity()};
    mask.meshes.resize(1);Primitive p;p.indexCount=p.vertexCount=3;mask.meshes[0].primitives.push_back(p);
    mask.materials.resize(1);auto& m=mask.materials[0];m.alpha=AlphaMode::Mask;m.baseTex=0;m.vertexColors=false;
    mask.images.resize(1);auto& im=mask.images[0];im.width=2;im.height=1;im.repeat=false;im.nearest=false;
    im.rgba={255,255,255,0,255,255,255,255};im.retainAlphaVisibility=true;im.alphaCoverageThreshold=128;
    gfx::BufferDesc bd{};bd.type=gfx::BufferType::Vertex;bd.size=3*sizeof(ModelVertex);mask.vb=dev.createBuffer(bd);
    bd.type=gfx::BufferType::Index;bd.size=3*sizeof(uint32_t);mask.ib=dev.createBuffer(bd);
    // Actual Model.cpp explicit upload path (not a fabricated receipt).
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,im)&&im.alphaCoverageMipmaps&&im.uploadedAlphaVisibility);
    const auto gen=im.uploadedAlphaVisibility;
    AIVERSE_TEST_CHECK(gen->texture==im.tex&&gen->image.levels.size()==2&&
        gen->image.levels[0].alpha==std::vector<uint8_t>({0,255})&&
        gen->image.levels[1].alpha==dev.lastAlphaMip);
    ModelDraw d;d.model=&mask;
    std::vector<GeometryClipmapLumaSceneCaster> legacy;
    AIVERSE_TEST_CHECK(!appendLumaModelDrawCasters(d,false,1,legacy,8)&&legacy.empty());
    LumaCpuAlphaDrawCapture capture(dev,false,1,2);
    AIVERSE_TEST_CHECK(capture.appendDraw(d));
    auto far=d;far.world=mat4::translate({0,0,1});
    AIVERSE_TEST_CHECK(capture.appendDraw(far)&&capture.triangleCount()==2&&capture.alphaBytes()==3);
    const auto snapshot=capture.seal([]{return true;});
    AIVERSE_TEST_CHECK(snapshot&&snapshot->triangleCount()==2);
    AIVERSE_TEST_CHECK(snapshot->trace({.25f,.1f,0},{0,0,1},10,0)->distance==10.f);
    AIVERSE_TEST_CHECK(std::abs(snapshot->trace({.75f,.1f,0},{0,0,1},10,0)->distance-1.f)<.0001f);
    // The actual mixed roster keeps sidecars private and demands the host
    // proof. The public legacy CPU span may never expose the mask as opaque.
    LumaMixedCasterRoster alphaRoster(dev,{},42,17,1,false,4);
    AIVERSE_TEST_CHECK(alphaRoster.enableAlphaVisibility()&&alphaRoster.setHostCurrent([]{return true;}));
    AIVERSE_TEST_CHECK(alphaRoster.appendDraw(d)&&alphaRoster.appendDraw(far)&&alphaRoster.seal(true));
    AIVERSE_TEST_CHECK(alphaRoster.stats().triangles==2&&alphaRoster.alphaVisibilityEnabled()&&
                       !alphaRoster.cpu().complete&&alphaRoster.cpu().triangles.empty());
    LumaMixedCasterRoster noProof(dev,{},42,18,1,false,4);
    AIVERSE_TEST_CHECK(noProof.enableAlphaVisibility()&&noProof.appendDraw(d)&&!noProof.seal(true));
    // Actual submitted override transform and base/cutoff, not bind material.
    auto materials=mask.materials;materials[0].uvOffset={.5f,0};
    ModelDraw shifted=d;shifted.materials=&materials;
    LumaCpuAlphaDrawCapture overrideCapture(dev,false,1,1);
    AIVERSE_TEST_CHECK(overrideCapture.appendDraw(shifted));
    auto shiftedSnapshot=overrideCapture.seal([]{return true;});
    AIVERSE_TEST_CHECK(shiftedSnapshot&&shiftedSnapshot->trace({.25f,.1f,0},{0,0,1},10,0)->distance==1.f);
    LumaCpuAlphaDrawCapture stale(dev,false,1,1);
    AIVERSE_TEST_CHECK(stale.appendDraw(d));mask.markMaterialChanged();
    AIVERSE_TEST_CHECK(!alphaRoster.hostOwnersCurrent()&&!alphaRoster.seal(true));
    AIVERSE_TEST_CHECK(!stale.seal([]{return true;}));
    LumaCpuAlphaDrawCapture budget(dev,false,1,1);
    AIVERSE_TEST_CHECK(budget.appendDraw(d)&&!budget.appendDraw(far)&&budget.triangleCount()==1&&!budget.seal([]{return true;}));
    LumaCpuAlphaDrawCapture tiny(dev,false,1,1,1);
    AIVERSE_TEST_CHECK(!tiny.appendDraw(d)&&!tiny.seal([]{return true;}));
    LumaCpuAlphaDrawCapture hostRefusal(dev,false,1,1);
    AIVERSE_TEST_CHECK(hostRefusal.appendDraw(d)&&!hostRefusal.seal([]{return false;}));
    LumaCpuAlphaDrawCapture expired(dev,false,1,1);
    AIVERSE_TEST_CHECK(expired.appendDraw(d));++dev.serial;
    AIVERSE_TEST_CHECK(!expired.seal([]{return true;}));
    // Backend mip fallback must never inherit the failed explicit receipt.
    Image fallback;fallback.width=2;fallback.height=1;fallback.rgba=im.rgba;
    fallback.alphaCoverageThreshold=128;fallback.retainAlphaVisibility=true;
    dev.acceptExplicitAlphaMip=false;
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,fallback)&&!fallback.uploadedAlphaVisibility&&!fallback.alphaCoverageMipmaps);
    dev.destroyTexture(fallback.tex);
    releaseModel(dev,mask);
    AIVERSE_TEST_CHECK(!im.uploadedAlphaVisibility);
    // Snapshot owns the immutable bytes and no longer borrows Model.
    AIVERSE_TEST_CHECK(snapshot->trace({.75f,.1f,0},{0,0,1},10,0)->distance==1.f);
}

static void testGpuAlphaPacketPublication(bool vulkan){
    const auto plane=[](float z)->GiGpuBvhTri{return {{0,0,z,0},{1,0,z,0},{0,1,z,0},{}};};
    std::vector<GiGpuBvhTri> tris{plane(4),plane(1),plane(5),plane(2),plane(3),plane(6)};
    std::vector<GiCpuAlphaTriangle> cov(tris.size());
    cov[1].image=0;cov[1].uv={float2{0,0},float2{1,0},float2{0,1}};
    GiCpuAlphaImage im;im.filter=GiCpuAlphaFilter::Trilinear;im.repeatU=true;
    im.levels={{2,1,{0,255}},{1,1,{255}}};
    const auto snapshot=GiCpuAlphaVisibility::build(tris,cov,{im});
    AIVERSE_TEST_CHECK(snapshot);
    const auto packet=LumaGpuAlphaPacket::build(*snapshot);
    AIVERSE_TEST_CHECK(packet&&packet->triangleCount()==6&&packet->physicalNodes()>packet->logicalNodes());
    // Reordered front triangle becomes index 0. UV/image and texel words
    // remain paired with it; the other five sidecars are opaque.
    AIVERSE_TEST_CHECK(packet->payloadWord(0)==0&&packet->payloadWord(12)==0xffffffffu);
    const uint32_t desc=6u*12u,levels=packet->payloadWord(desc);
    AIVERSE_TEST_CHECK(packet->payloadWord(desc+1)==2&&packet->payloadWord(desc+2)==6);
    AIVERSE_TEST_CHECK(packet->payloadWord(packet->payloadWord(levels+2))==0xff00u);
    AIVERSE_TEST_CHECK(packet->payloadWord(packet->payloadWord(levels+6))==255u);
    VisibilityDevice dev;dev.info_.backend=vulkan?gfx::Backend::Vulkan:gfx::Backend::Metal;
    dev.computeEnabled=true;
    LumaWeaveScreenMetal producer;
    AIVERSE_TEST_CHECK(producer.initialize(dev));
    AIVERSE_TEST_CHECK(producer.setAlphaGeometry(*snapshot,7,42)&&producer.alphaGeometryActive()&&
                       producer.pagedGeometryActive()&&!producer.gpuCasterGeometryActive());
    AIVERSE_TEST_CHECK(producer.geometryCurrentForScene(42)&&!producer.geometryCurrentForScene(43));
    AIVERSE_TEST_CHECK(!producer.setGeometry(GiGpuBvh::fromPackedTriangles(tris),7));
    const auto writes=dev.writes;
    cov[1].cutoff=.75f;
    const auto changed=GiCpuAlphaVisibility::build(tris,cov,{im});
    AIVERSE_TEST_CHECK(changed);
    dev.failAfter=1;
    AIVERSE_TEST_CHECK(!producer.setAlphaGeometry(*changed,8,42));
    dev.failAfter=-1;
    AIVERSE_TEST_CHECK(dev.writes==writes+1&&producer.geometryRevision()==7&&producer.geometryCurrentForScene(42));
    ++dev.serial;AIVERSE_TEST_CHECK(!producer.geometryCurrentForScene(42));
    AIVERSE_TEST_CHECK(producer.setGeometry(GiGpuBvh::fromPackedTriangles(tris),9)&&!producer.alphaGeometryActive());
    AIVERSE_TEST_CHECK(producer.shutdown());
    AIVERSE_TEST_CHECK(dev.buffers.empty());
}

static void testHorizonAndArborCasterSources(){
    using namespace aiverse::terraweave;
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.computeEnabled=true;
    dev.acceptExplicitAlphaMip=true;
    HorizonBake bake;bake.atlasWidth=bake.atlasHeight=4;bake.atlasRgba.assign(4u*4u*4u,255);
    for(size_t y=0;y<4;++y)for(size_t x=0;x<2;++x)bake.atlasRgba[(y*4+x)*4+3]=0;
    for(int i=0;i<3;++i){
        HorizonCluster c;c.centerXcm=i*1000;c.tileSizeCm=200;c.topCm=200;
        c.atlasSize=4;c.coverage=128;bake.clusters.push_back(c);
    }
    auto ordinary=makeHorizonModel(bake);AIVERSE_TEST_CHECK(ordinary&&!ordinary->materials[1].castShadow&&
        !ordinary->images[0].preserveAlphaCoverage);
    auto retained=makeHorizonModel(bake,nullptr,true);
    AIVERSE_TEST_CHECK(retained&&!retained->materials[0].castShadow&&retained->materials[1].castShadow);
    // Force exactly two disjoint dirty clusters. The middle retains the
    // canonical procedural metadata; the other two start with field bytes.
    for(size_t i:{size_t(0),size_t(2)})
        for(size_t j=0;j<8;++j)retained->vertices[i*8+j].color=horizonFieldWindVertexColor({},j%4>=2);
    prepareModelUpload(*retained);
    auto overlay=captureHorizonForestWindOverlay(bake,*retained);overlay.appliedRevision=1;
    AIVERSE_TEST_CHECK(overlay.vertices.size()==24);
    AIVERSE_TEST_CHECK(uploadModel(dev,*retained,false,true,true)&&retained->images[0].uploadedAlphaVisibility);
    AIVERSE_TEST_CHECK(horizonRetainedWindMirrorMatches(*retained,overlay));
    const auto firstRev=retained->geometryRevision;
    dev.failSharedAfter=1;
    auto partial=applyHorizonForestWindOverlay(dev,*retained,overlay,nullptr,{},2,2u*1024u*1024u,{},true);
    AIVERSE_TEST_CHECK(!partial.ready&&partial.uploaded&&partial.ranges==1&&overlay.appliedRevision==1&&
        retained->geometryRevision!=firstRev&&horizonRetainedWindMirrorMatches(*retained,overlay));
    AIVERSE_TEST_CHECK(std::memcmp(retained->vertices.data(),dev.buffers.at(retained->vb.id).data(),
        retained->vertices.size()*sizeof(ModelVertex))==0);
    dev.failSharedAfter=-1;
    auto complete=applyHorizonForestWindOverlay(dev,*retained,overlay,nullptr,{},2,2u*1024u*1024u,{},true);
    AIVERSE_TEST_CHECK(complete.ready&&complete.ranges==1&&overlay.appliedRevision==2&&
        horizonRetainedWindMirrorMatches(*retained,overlay));
    AIVERSE_TEST_CHECK(std::memcmp(retained->vertices.data(),dev.buffers.at(retained->vb.id).data(),
        retained->vertices.size()*sizeof(ModelVertex))==0);
    ModelDraw d;d.model=retained.get();d.primitiveMaterialFilter=1;
    LumaCpuAlphaDrawCapture capture(dev,false,1,16);
    AIVERSE_TEST_CHECK(capture.appendDraw(d)&&capture.triangleCount()==12);
    auto snapshot=capture.seal([]{return true;});
    AIVERSE_TEST_CHECK(snapshot&&snapshot->trace({-.8f,1,-2},{0,0,1},10,0)->distance==10.f);
    AIVERSE_TEST_CHECK(snapshot->trace({.8f,1,-2},{0,0,1},10,0)->distance==2.f);
    AIVERSE_TEST_CHECK(LumaGpuAlphaPacket::build(*snapshot));
    releaseModel(dev,*retained);

    // Real generated two-layer, four-azimuth impostor atlas. Geometry is
    // trimmed once, actual draw overrides select the two different views.
    TreeProfile profile;profile.speciesId=77;profile.primaryBranches=5;
    ArborImpostorAtlasSettings settings;settings.tile={32,64,3};settings.azimuthViews=4;
    auto impostor=makeArborImpostorAtlas(profile,7,settings);
    AIVERSE_TEST_CHECK(!impostor.model->materials[0].castShadow&&!impostor.viewMaterials[1][1].castShadow);
    trimArborImpostorCards(impostor,1);
    enableArborImpostorCasters(impostor);
    for(const auto& materials:impostor.viewMaterials)
        AIVERSE_TEST_CHECK(materials[0].castShadow&&materials[1].castShadow);
    impostor.model->batching.allowGeometryPool=false;
    AIVERSE_TEST_CHECK(uploadModel(dev,*impostor.model,false,true,true)&&
        impostor.model->images[0].uploadedAlphaVisibility);
    size_t expected=0;
    for(const auto& p:impostor.model->meshes[0].primitives)expected+=p.indexCount/3u;
    LumaCpuAlphaDrawCapture views(dev,false,1,expected*2u);
    ModelDraw first;first.model=impostor.model.get();first.materials=&impostor.viewMaterials[0];
    auto second=first;second.materials=&impostor.viewMaterials[1];second.world=mat4::translate({20,0,0});
    AIVERSE_TEST_CHECK(views.appendDraw(first)&&views.appendDraw(second)&&views.triangleCount()==expected*2u);
    auto both=views.seal([]{return true;});
    AIVERSE_TEST_CHECK(both&&both->alphaBytes()==views.alphaBytes()&&LumaGpuAlphaPacket::build(*both));
    // Existing seasonal blended leaf policy excludes the actual non-caster.
    auto winter=impostor.viewMaterials[0];winter[1].alpha=AlphaMode::Blend;winter[1].castShadow=false;
    first.materials=&winter;
    LumaCpuAlphaDrawCapture bark(dev,false,1,expected);
    AIVERSE_TEST_CHECK(bark.appendDraw(first)&&bark.triangleCount()>0&&bark.triangleCount()<expected);
    AIVERSE_TEST_CHECK(bark.seal([]{return true;}));
    releaseModel(dev,*impostor.model);
}

static void testCaveCheckedOwnerRetention(){
    using namespace aiverse::terraweave::caverns;
    CaveShardGpuHost shards;
    AIVERSE_TEST_CHECK(!shards.lumaCasterGeometryRetained()&&!shards.lumaCasterSourcesCurrent());
    shards.configureLumaCasterGeometry(true);
    AIVERSE_TEST_CHECK(shards.lumaCasterGeometryRetained()&&shards.lumaCasterSourcesCurrent());
    const auto rev=shards.lumaPresentationRevision();
    CaveBatchChunk chunk;chunk.mesh.key={-1,0,2};
    // Catalog-only registration cannot certify an actual resident GPU owner.
    AIVERSE_TEST_CHECK(shards.registerCommittedSource(chunk)&&shards.lumaPresentationRevision()!=rev&&
                       !shards.lumaCasterSourcesCurrent());
    AIVERSE_TEST_CHECK(shards.forgetCommittedSource(chunk.mesh.key,chunk.revision)&&shards.lumaCasterSourcesCurrent());
    const auto translation=CaveShardGpuHost::lumaRebase({1600,-3200,4800});
    AIVERSE_TEST_CHECK(translation.x==-16.f&&translation.y==32.f&&translation.z==-48.f);
}

static void testStandaloneMacroVisibility(){
    using namespace aiverse::render::macro;
    // Large authored triangles for a calibrated chart. The grain itself
    // remains analytic: no tessellation, extra raster mesh or grain entity.
    const auto plane=[](float z)->GiGpuBvhTri{return {{0,0,z,0},{1,0,z,0},{0,1,z,0},{}};};
    GiCpuAlphaTriangle grain;grain.image=GiCpuAlphaTriangle::Grain;
    grain.uv={float2{0,0},float2{1,0},float2{0,1}};
    MaterialProfile profile;profile.mode=MaterialMode::Granular;
    profile.maxDisplacementMetres=.04f;profile.grain={71,.1f,.08f,.08f,.04f,1.f};
    profile.density=1.f;grain.grain=rayGrainProfile(profile);
    const auto seed=appearanceSeed(profile.grain.seed,0);
    const float x=(.35f+.3f*analyticRandom(seed,0,0,1))*.1f;
    const float y=(.35f+.3f*analyticRandom(seed,0,0,2))*.1f;
    const float3 eye{x,y,1},toward{0,0,-1};
    const auto snapshot=GiCpuAlphaVisibility::build({plane(0)},{grain},{});
    AIVERSE_TEST_CHECK(snapshot&&snapshot->grainTriangleCount()==1&&
        std::abs(snapshot->maxGrainRayPadding()-.08f)<1e-6f);
    // Base plane outside the ray segment; the positive ellipsoid must
    // still be visited through the bounded extra interval.
    const auto hit=snapshot->trace(eye,toward,.98f,0);
    AIVERSE_TEST_CHECK(hit&&std::abs(hit->distance-.96f)<1e-5f);
    const auto faded=snapshot->traceWithCone(eye,toward,.98f,0,{.1f,.1f});
    AIVERSE_TEST_CHECK(faded&&faded->distance==.98f);
    AIVERSE_TEST_CHECK(snapshot->trace({x,y,-1},{0,0,1},2,0)->distance==1.f);
    AIVERSE_TEST_CHECK(!snapshot->trace(eye,{0,0,-2},2,0));
    // Another opaque hit lies in front of base, but behind the grain.
    // Force multiple BVH leaves to cover both traversal order and padding.
    std::vector<GiGpuBvhTri> tris{plane(.03f),plane(0),plane(-2),plane(-3),plane(-4),plane(-5)};
    std::vector<GiCpuAlphaTriangle> coverage(tris.size());coverage[1]=grain;
    auto mixed=GiCpuAlphaVisibility::build(tris,coverage,{});
    AIVERSE_TEST_CHECK(mixed&&std::abs(mixed->trace(eye,toward,2,0)->distance-.96f)<1e-5f);
    auto wrong=grain;wrong.uv[1].x=2;
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{wrong},{}));
    wrong=grain;wrong.grain.grain.maxHeight=.09f;
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{wrong},{}));
    auto packet=LumaGpuAlphaPacket::build(*snapshot);
    AIVERSE_TEST_CHECK(packet&&packet->payloadWord(0)==GiCpuAlphaTriangle::Grain);
    const auto desc=packet->payloadWord(7);
    AIVERSE_TEST_CHECK(desc==12u&&packet->payloadWord(desc)==seed&&
                       packet->payloadWord(desc+1)==std::bit_cast<uint32_t>(.1f));
    const std::array<GiGpuBvhTri,1> prefix{plane(0)};
    const std::array<GiCpuAlphaTriangle,1> cov{grain};
    AIVERSE_TEST_CHECK(!LumaGpuAlphaPacket::buildFixed(cov,{},3));
    auto fixed=LumaGpuAlphaPacket::buildFixed(cov,{},3,prefix);
    AIVERSE_TEST_CHECK(fixed&&fixed->matchesPrefix(prefix)&&fixed->nodes()[0].lo.x>.079f);
    AIVERSE_TEST_CHECK(fixed->nodes()[1].meta[0]==GiCpuAlphaTriangle::Grain&&
        fixed->nodes()[4].meta[0]==GiCpuAlphaTriangle::Opaque&&
        fixed->nodes()[7].meta[0]==GiCpuAlphaTriangle::Opaque);
    auto changed=prefix;changed[0].a.z=.01f;
    AIVERSE_TEST_CHECK(!fixed->matchesPrefix(changed));
    for(bool vulkan:{false,true}){
        VisibilityDevice dev;dev.info_.backend=vulkan?gfx::Backend::Vulkan:gfx::Backend::Metal;
        dev.computeEnabled=true;
        LumaWeaveScreenMetal producer;AIVERSE_TEST_CHECK(producer.initialize(dev));
        AIVERSE_TEST_CHECK(producer.setAlphaGeometry(*snapshot,11,42)&&producer.alphaGeometryActive()&&
                           producer.geometryCurrentForScene(42));
        ++dev.serial;AIVERSE_TEST_CHECK(!producer.geometryCurrentForScene(42)&&producer.shutdown());
        AIVERSE_TEST_CHECK(dev.buffers.empty());
    }

    // Actual ModelDraw source adapter: retain the selected base geometry
    // and normal texture binding; never infer a height image from its name.
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.computeEnabled=true;
    Model model;model.vertices.resize(3);model.indices={0,1,2};
    for(size_t i=0;i<3;++i){
        model.vertices[i].uv=grain.uv[i];
        model.vertices[i].pos={grain.uv[i].x,grain.uv[i].y,0};
        model.vertices[i].nrm={0,0,1};
    }
    model.nodes.resize(1);model.nodes[0].mesh=0;model.order={0};model.bindWorld={mat4::identity()};
    model.meshes.resize(1);Primitive p;p.indexCount=p.vertexCount=3;model.meshes[0].primitives.push_back(p);
    model.materials.resize(1);auto& material=model.materials[0];material.macro=profile;material.normalTex=0;
    model.images.resize(1);auto& normal=model.images[0];normal.width=normal.height=1;
    normal.nearest=true;normal.rgba={128,128,255,255};
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,normal));
    gfx::BufferDesc bd{};bd.type=gfx::BufferType::Vertex;bd.size=3*sizeof(ModelVertex);bd.data=model.vertices.data();
    model.vb=dev.createBuffer(bd);
    bd.type=gfx::BufferType::Index;bd.size=3*sizeof(uint32_t);bd.data=model.indices.data();model.ib=dev.createBuffer(bd);
    ModelDraw draw;draw.model=&model;
    LumaCpuAlphaDrawCapture disabled(dev,false,1,4);
    AIVERSE_TEST_CHECK(!disabled.appendDraw(draw));
    LumaCpuAlphaDrawCapture admitted(dev,false,1,4);
    AIVERSE_TEST_CHECK(admitted.enableMacroVisibility()&&admitted.appendDraw(draw));
    const auto retained=admitted.seal([]{return true;});
    AIVERSE_TEST_CHECK(retained&&retained->grainTriangleCount()==1&&
        std::abs(retained->trace(eye,toward,.98f,0)->distance-.96f)<1e-5f);
    LumaMixedCasterRoster roster(dev,{},42,9,1,false,4);
    AIVERSE_TEST_CHECK(roster.enableAlphaVisibility()&&roster.enableMacroVisibility()&&roster.setHostCurrent([]{return true;}));
    AIVERSE_TEST_CHECK(roster.appendDraw(draw)&&roster.seal(true)&&roster.macroVisibilityEnabled()&&
                       !roster.cpu().complete&&roster.cpu().triangles.empty());
    model.markMaterialChanged();
    AIVERSE_TEST_CHECK(!roster.hostOwnersCurrent());
    auto scaled=draw;scaled.world=mat4::scale({2,1,1});
    LumaCpuAlphaDrawCapture unmetric(dev,false,1,4);
    AIVERSE_TEST_CHECK(unmetric.enableMacroVisibility()&&!unmetric.appendDraw(scaled));
    material.macroDerivedHeightTex=0;
    LumaCpuAlphaDrawCapture composite(dev,false,1,4);
    AIVERSE_TEST_CHECK(composite.enableMacroVisibility()&&!composite.appendDraw(draw));
    releaseModel(dev,model);
    AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
}

static void testContinuousCompositeMacroVisibility(){
    using namespace aiverse::render::macro;
    const auto plane=[](float z)->GiGpuBvhTri{return {{0,0,z,0},{1,0,z,0},{0,1,z,0},{}};};
    const auto makeTile=[](float h,bool explicitHeight){
        NormalHeightTile tile;tile.width=tile.height=2;
        tile.explicitHeight=explicitHeight;
        tile.heights.assign(4,h);tile.normals.assign(4,float3{0,0,1});
        return std::make_shared<const NormalHeightTile>(std::move(tile));
    };
    RayReliefSource continuous;continuous.material.mode=MaterialMode::NormalHeight;
    continuous.material.heightTex=0;continuous.material.maxDisplacementMetres=.08f;
    continuous.tile=makeTile(.04f,true);
    GiCpuAlphaTriangle relief;relief.image=GiCpuAlphaTriangle::Relief;relief.reliefSource=0;
    relief.uv={float2{0,0},float2{1,0},float2{0,1}};
    const float3 eye{.2f,.2f,1},dir{0,0,-1};
    const auto cpu=GiCpuAlphaVisibility::build({plane(0)},{relief},{},{continuous});
    AIVERSE_TEST_CHECK(cpu&&cpu->reliefTriangleCount()==1&&cpu->grainTriangleCount()==0&&
        cpu->reliefBytes()==4*(sizeof(float)+sizeof(float3))&&
        std::abs(cpu->maxRayPadding()-.16f)<1e-6f);
    AIVERSE_TEST_CHECK(std::abs(cpu->trace(eye,dir,.98f,0)->distance-.96f)<1e-5f);
    AIVERSE_TEST_CHECK(cpu->traceWithCone(eye,dir,.98f,0,{.3f,.3f})->distance==.98f);
    AIVERSE_TEST_CHECK(cpu->trace({.2f,.2f,-1},{0,0,1},2,0)->distance==1.f);
    AIVERSE_TEST_CHECK(!cpu->trace(eye,{0,0,-2},2,0));
    // An ordinary plane is nearer than the base, but behind the relief.
    std::vector<GiGpuBvhTri> tris{plane(.03f),plane(0),plane(-2),plane(-3),plane(-4),plane(-5)};
    std::vector<GiCpuAlphaTriangle> coverage(tris.size());coverage[1]=relief;
    const auto mixed=GiCpuAlphaVisibility::build(tris,coverage,{},{continuous});
    AIVERSE_TEST_CHECK(mixed&&std::abs(mixed->trace(eye,dir,2,0)->distance-.96f)<1e-5f);
    auto wrapped=relief;wrapped.uv={float2{-1,-1},float2{0,-1},float2{-1,0}};
    const auto periodic=GiCpuAlphaVisibility::build({plane(0)},{wrapped},{},{continuous});
    AIVERSE_TEST_CHECK(periodic&&std::abs(periodic->trace(eye,dir,2,0)->distance-.96f)<1e-5f);
    auto negative=continuous;negative.tile=makeTile(-.04f,true);
    const auto below=GiCpuAlphaVisibility::build({plane(0)},{relief},{},{negative});
    AIVERSE_TEST_CHECK(below&&below->trace(eye,dir,2,0)->distance==1.f);
    auto bad=relief;bad.reliefSource=1;
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{bad},{},{continuous}));
    bad=relief;bad.uv[1].x=2;
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{bad},{},{continuous}));
    auto malformed=continuous;malformed.tile=makeTile(.09f,true);
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{relief},{},{malformed}));
    malformed=continuous;malformed.tile=makeTile(.02f,false);
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{relief},{},{malformed}));
    malformed=continuous;malformed.mode=RayReliefMode::Composite;
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{relief},{},{malformed}));

    // The anchored grain is capped by the TOTAL height, not .02+.04.
    RayReliefSource composite;composite.mode=RayReliefMode::Composite;
    auto& p=composite.material;p.mode=MaterialMode::Granular;
    p.maxDisplacementMetres=.05f;p.grain={71,.1f,.08f,.08f,.04f,1.f};
    composite.tile=makeTile(.02f,false);
    const auto seed=appearanceSeed(p.grain.seed,0);
    const float x=(.35f+.3f*analyticRandom(seed,0,0,1))*.1f;
    const float y=(.35f+.3f*analyticRandom(seed,0,0,2))*.1f;
    const auto grains=GiCpuAlphaVisibility::build({plane(0)},{relief},{},{composite});
    AIVERSE_TEST_CHECK(grains&&std::abs(grains->maxRayPadding()-.1f)<1e-6f);
    AIVERSE_TEST_CHECK(std::abs(grains->trace({x,y,1},dir,.99f,0)->distance-.95f)<1e-5f);
    composite.mode=RayReliefMode::Continuous;
    const auto substrate=GiCpuAlphaVisibility::build({plane(0)},{relief},{},{composite});
    AIVERSE_TEST_CHECK(substrate&&std::abs(substrate->trace({x,y,1},dir,.99f,0)->distance-.98f)<1e-5f);

    // The nominal relief needs 213.33 texel crossings. The canonical height
    // fade bounds traversal to 60 crossings before intersecting the plateau.
    RayReliefSource dense=continuous;
    dense.material.tileMetresU=dense.material.tileMetresV=.01f;
    dense.material.maxDisplacementMetres=.1f;
    NormalHeightTile tile;tile.width=tile.height=16;tile.explicitHeight=true;
    tile.heights.assign(256,.01f);tile.normals.assign(256,float3{0,0,1});
    dense.tile=std::make_shared<const NormalHeightTile>(std::move(tile));
    const GiGpuBvhTri small{{0,0,0,0},{.01f,0,0,0},{0,.01f,0,0},{}};
    AIVERSE_TEST_CHECK(validRayReliefSource(dense)&&rayReliefChartValid(small,relief.uv,dense));
    AIVERSE_TEST_CHECK(std::abs(rayReliefDistance(small,relief.uv,dense,{-.8f,0,-.6f},.2f,.2f,1.f,2.f,{})-.9953125f)<1e-6f);

    // No implicit native ABI upgrade, even through the mixed refit route.
    AIVERSE_TEST_CHECK(!LumaGpuAlphaPacket::build(*cpu)&&!LumaGpuAlphaPacket::build(*grains));
    const std::array<GiCpuAlphaTriangle,1> cov{relief};
    const std::array<GiGpuBvhTri,1> prefix{plane(0)};
    AIVERSE_TEST_CHECK(!LumaGpuAlphaPacket::buildFixed(cov,{},3,prefix));
    AIVERSE_TEST_CHECK(!GiCpuAlphaVisibility::build({plane(0)},{relief},{}));
}

static void testUploadedMacroHeightGeneration(){
    using namespace aiverse::render::macro;
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Metal;
    Model model;model.images.resize(2);model.materials.resize(1);
    auto& mat=model.materials[0];mat.normalTex=0;mat.macro.mode=MaterialMode::NormalHeight;
    mat.macro.heightTex=1;mat.macro.maxDisplacementMetres=.08f;
    auto& normal=model.images[0];normal.width=normal.height=2;
    normal.sharedRgba=std::make_shared<const std::vector<uint8_t>>(
        std::vector<uint8_t>{128,128,255,255,128,128,255,255,128,128,255,255,128,128,255,255});
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,normal));
    auto& height=model.images[1];height.width=height.height=2;
    height.rgba={0,42,99,255,128,43,98,255,255,44,97,255,64,45,96,255};
    height.retainMacroHeightVisibility=true;
    dev.failTextureCreation=true;
    AIVERSE_TEST_CHECK(!uploadStandaloneImage(dev,height)&&!height.uploadedMacroHeightVisibility);
    dev.failTextureCreation=false;
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,height));
    const auto generation=height.uploadedMacroHeightVisibility;
    AIVERSE_TEST_CHECK(generation&&generation->texture==height.tex&&generation->device==&dev&&
        generation->channels==std::vector<uint8_t>({0,128,255,64})&&
        dev.lastRgbaBase==height.rgba);
    height.rgba.clear();height.sharedRgba.reset();
    const auto receipt=captureUploadedMacroRelief(dev,model,mat);
    AIVERSE_TEST_CHECK(receipt&&receipt->current(dev,model,mat)&&
        receipt->source.mode==RayReliefMode::Continuous&&receipt->source.tile->explicitHeight&&
        receipt->source.tile->heights[0]==-.08f&&receipt->source.tile->heights[2]==.08f&&
        std::abs(receipt->source.tile->heights[1]-(128.f/255.f*2.f-1.f)*.08f)<1e-8f);
    using Packet=LumaGpuReliefPacket;
    static_assert(!std::is_convertible_v<Packet,LumaGpuAlphaPacket>);
    static_assert(!std::is_convertible_v<LumaGpuReliefFixedTail,LumaGpuAlphaFixedTail>);
    const auto plane=[](float z)->GiGpuBvhTri{return {{0,0,z,0},{1,0,z,0},{0,1,z,0},{}};};
    GiCpuAlphaTriangle relief;relief.image=GiCpuAlphaTriangle::Relief;relief.reliefSource=0;
    relief.uv={float2{0,0},float2{1,0},float2{0,1}};
    GiCpuAlphaTriangle cutout;cutout.image=0;cutout.uv=relief.uv;
    GiCpuAlphaImage mask;mask.filter=GiCpuAlphaFilter::Nearest;mask.levels.push_back({2,2,{0,255,255,0}});
    auto maskImage=std::make_shared<const GiCpuAlphaImage>(std::move(mask));
    const std::vector<std::shared_ptr<const GiCpuAlphaImage>> images{maskImage};
    const std::vector<GiGpuBvhTri> tris{plane(0),plane(.5f),plane(2),plane(3),plane(4),plane(5)};
    std::vector<GiCpuAlphaTriangle> coverage(tris.size());
    coverage[0]=relief;coverage[1]=cutout;coverage[4]=relief;
    coverage[2].image=GiCpuAlphaTriangle::Grain;coverage[2].uv=relief.uv;
    MaterialProfile grainProfile;grainProfile.mode=MaterialMode::Granular;
    coverage[2].grain=rayGrainProfile(grainProfile);
    const auto snapshot=GiCpuAlphaVisibility::buildShared(tris,coverage,images,{receipt->source});
    const std::array<LumaGpuReliefBinding,1> bindings{{{&model,&mat,&*receipt}}};
    AIVERSE_TEST_CHECK(snapshot&&!LumaGpuAlphaPacket::build(*snapshot));
    auto packet=Packet::build(dev,*snapshot,bindings);
    AIVERSE_TEST_CHECK(packet&&packet->triangleCount()==tris.size()&&packet->heightBytes()==4&&
        packet->nodes()[0].meta[0]==Packet::kMagic&&packet->nodes()[0].meta[2]==1&&
        std::abs(packet->nodes()[0].lo.x-.16f)<1e-6f);
    // Real producer route with recording RHI: pipeline refusal and
    // checked transfer rollback. This is not shader execution.
    dev.computeEnabled=true;
    LumaWeaveScreenMetal producer;
    AIVERSE_TEST_CHECK(producer.initialize(dev)&&producer.setGeometry(GiGpuBvh::fromPackedTriangles(tris),1));
    dev.failReliefPipeline=true;
    AIVERSE_TEST_CHECK(!producer.setReliefGeometry(*snapshot,bindings,2,42)&&producer.geometryRevision()==1&&
        !producer.reliefGeometryActive());
    dev.failReliefPipeline=false;
    AIVERSE_TEST_CHECK(producer.setReliefGeometry(*snapshot,bindings,2,42)&&producer.reliefGeometryActive()&&
        producer.alphaGeometryActive()&&producer.pagedGeometryActive()&&!producer.gpuCasterGeometryActive()&&
        producer.geometryCurrentForScene(42)&&!producer.geometryCurrentForScene(43)&&dev.reliefPipelineCreates==2);
    const auto writes=dev.writes;
    auto modifiedCoverage=coverage;modifiedCoverage[1].cutoff=.75f;
    const auto modified=GiCpuAlphaVisibility::buildShared(tris,modifiedCoverage,images,{receipt->source});
    AIVERSE_TEST_CHECK(modified);
    dev.failAfter=1;
    AIVERSE_TEST_CHECK(!producer.setReliefGeometry(*modified,bindings,3,42)&&dev.writes==writes+1&&
        producer.geometryRevision()==2&&producer.reliefGeometryActive());
    dev.failAfter=-1;
    ++dev.serial;AIVERSE_TEST_CHECK(!producer.geometryCurrentForScene(42));
    const auto opaque=GiCpuAlphaVisibility::build(tris,std::vector<GiCpuAlphaTriangle>(tris.size()),{});
    AIVERSE_TEST_CHECK(opaque&&producer.setAlphaGeometry(*opaque,4,43)&&producer.alphaGeometryActive()&&
        !producer.reliefGeometryActive()&&producer.geometryCurrentForScene(43));
    AIVERSE_TEST_CHECK(producer.setGeometry(GiGpuBvh::fromPackedTriangles(tris),5)&&
        !producer.alphaGeometryActive()&&!producer.reliefGeometryActive());
    ++dev.serial; // Complete outstanding recording-device uploads before releasing the pages.
    AIVERSE_TEST_CHECK(producer.shutdown());
    VisibilityDevice vk;vk.info_.backend=gfx::Backend::Vulkan;vk.computeEnabled=true;
    LumaWeaveScreenMetal vkProducer;AIVERSE_TEST_CHECK(vkProducer.initialize(vk));
    // A foreign device receipt is never an upload certificate for Vulkan.
    AIVERSE_TEST_CHECK(!vkProducer.setReliefGeometry(*snapshot,bindings,1,42)&&
        !vkProducer.reliefGeometryActive());
    Model vkModel;vkModel.images.resize(2);vkModel.materials.push_back(mat);
    auto& vkMat=vkModel.materials[0];
    auto& vkNormal=vkModel.images[0];vkNormal.width=vkNormal.height=2;
    vkNormal.rgba.assign(16,128);
    AIVERSE_TEST_CHECK(uploadStandaloneImage(vk,vkNormal));
    auto& vkHeight=vkModel.images[1];vkHeight.width=vkHeight.height=2;
    vkHeight.rgba={0,42,99,255,128,43,98,255,255,44,97,255,64,45,96,255};
    vkHeight.retainMacroHeightVisibility=true;
    AIVERSE_TEST_CHECK(uploadStandaloneImage(vk,vkHeight));
    const auto vkReceipt=captureUploadedMacroRelief(vk,vkModel,vkMat);
    AIVERSE_TEST_CHECK(vkReceipt);
    const auto vkSnapshot=GiCpuAlphaVisibility::buildShared(tris,coverage,images,{vkReceipt->source});
    const std::array<LumaGpuReliefBinding,1> vkBindings{{{&vkModel,&vkMat,&*vkReceipt}}};
    AIVERSE_TEST_CHECK(vkSnapshot&&vkProducer.setReliefGeometry(*vkSnapshot,vkBindings,1,42)&&
        vkProducer.reliefGeometryActive()&&vkProducer.geometryCurrentForScene(42)&&
        vk.reliefPipelineCreates==1);
    // Vulkan reuses the already compiled variant and keeps active geometry
    // on a partial storage write failure, just like Metal.
    const auto vkModified=GiCpuAlphaVisibility::buildShared(tris,modifiedCoverage,images,{vkReceipt->source});
    AIVERSE_TEST_CHECK(vkModified);
    vk.failAfter=1;
    AIVERSE_TEST_CHECK(!vkProducer.setReliefGeometry(*vkModified,vkBindings,2,42)&&
        vkProducer.geometryRevision()==1&&vkProducer.geometryCurrentForScene(42));
    vk.failAfter=-1;++vk.serial;
    AIVERSE_TEST_CHECK(!vkProducer.geometryCurrentForScene(42)&&
        vkProducer.setAlphaGeometry(*opaque,3,43)&&!vkProducer.reliefGeometryActive());
    ++vk.serial;
    AIVERSE_TEST_CHECK(vkProducer.shutdown());releaseModel(vk,vkModel);
    uint32_t descriptor=0;size_t reliefRows=0,alphaRows=0,grainRows=0;
    for(size_t i=0;i<packet->triangleCount();++i){
        const auto tag=packet->payloadWord(i*12u);
        if(tag==GiCpuAlphaTriangle::Relief){
            const auto z=packet->triangles()[i].a.z;
            AIVERSE_TEST_CHECK(z==0.f||z==4.f);
            const auto next=packet->payloadWord(i*12u+7u);
            if(descriptor)AIVERSE_TEST_CHECK(descriptor==next);
            descriptor=next;++reliefRows;
            for(size_t j=8;j<12;++j)AIVERSE_TEST_CHECK(packet->payloadWord(i*12u+j)==0u);
        }else if(tag==0){
            AIVERSE_TEST_CHECK(packet->triangles()[i].a.z==.5f);++alphaRows;
        }else if(tag==GiCpuAlphaTriangle::Grain){
            AIVERSE_TEST_CHECK(packet->triangles()[i].a.z==2.f);++grainRows;
        }
    }
    AIVERSE_TEST_CHECK(reliefRows==2&&alphaRows==1&&grainRows==1&&descriptor>0&&
        packet->payloadWord(descriptor+Packet::Encoding)==0&&
        packet->payloadWord(descriptor+Packet::Width)==2&&
        packet->payloadWord(descriptor+Packet::Height)==2&&
        packet->payloadWord(descriptor+Packet::Mode)==0&&
        packet->payloadWord(descriptor+Packet::ByteCount)==4&&
        packet->payloadWord(packet->payloadWord(descriptor+Packet::DataOffset))==0x40ff8000u);
    const auto alphaLevels=packet->payloadWord(tris.size()*12u);
    AIVERSE_TEST_CHECK(packet->payloadWord(alphaLevels)==2&&
        packet->payloadWord(packet->payloadWord(alphaLevels+2u))==0x00ffff00u);
    auto fixed=Packet::buildFixed(dev,coverage,images,10,tris,bindings);
    AIVERSE_TEST_CHECK(fixed&&fixed->matchesPrefix(tris)&&fixed->triangleCount()==10&&
        fixed->nodes()[0].meta[0]==Packet::kMagic&&
        fixed->payloadWord(0)==GiCpuAlphaTriangle::Relief&&
        fixed->payloadWord(4u*12u+7u)==fixed->payloadWord(7u));
    for(size_t i=tris.size();i<10;++i)
        AIVERSE_TEST_CHECK(fixed->payloadWord(i*12u)==GiCpuAlphaTriangle::Opaque);
    auto changed=tris;changed[0].a.z=.01f;
    AIVERSE_TEST_CHECK(!fixed->matchesPrefix(changed));
    changed=tris;changed[2].a.z+=.01f;
    AIVERSE_TEST_CHECK(!fixed->matchesPrefix(changed));
    AIVERSE_TEST_CHECK(!Packet::buildFixed(dev,coverage,images,5,tris,bindings)&&
        !Packet::buildFixed(dev,coverage,images,10,{},bindings)&&
        !Packet::build(dev,*snapshot,{}));
    auto wrong=mat;wrong.macro.maxDisplacementMetres=.04f;
    AIVERSE_TEST_CHECK(!receipt->current(dev,model,wrong));
    const std::array<LumaGpuReliefBinding,1> wrongBinding{{{&model,&wrong,&*receipt}}};
    AIVERSE_TEST_CHECK(!Packet::build(dev,*snapshot,wrongBinding));
    // Public receipt/CPU source fields cannot substitute unrelated valid
    // heights for the native bytes, even if they share each other's tile.
    auto forged=*receipt;
    auto changedTile=std::make_shared<NormalHeightTile>(*forged.source.tile);
    changedTile->heights[0]=0.f;forged.source.tile=changedTile;
    const auto forgedSnapshot=GiCpuAlphaVisibility::buildShared(tris,coverage,images,{forged.source});
    const std::array<LumaGpuReliefBinding,1> forgedBinding{{{&model,&mat,&forged}}};
    AIVERSE_TEST_CHECK(forgedSnapshot&&!Packet::build(dev,*forgedSnapshot,forgedBinding));
    wrong=mat;wrong.uvOffset.x=.1f;
    AIVERSE_TEST_CHECK(!receipt->current(dev,model,wrong));
    VisibilityDevice other;
    AIVERSE_TEST_CHECK(!receipt->current(other,model,mat));
    height.uploadedMacroHeightVisibility.reset();
    AIVERSE_TEST_CHECK(!captureUploadedMacroRelief(dev,model,mat)&&
        !Packet::build(dev,*snapshot,bindings)&&!Packet::buildFixed(dev,coverage,images,10,tris,bindings));
    // Opting in after upload must not synthesize a receipt.
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,height)&&!height.uploadedMacroHeightVisibility);
    height.uploadedMacroHeightVisibility=generation;
    model.markMaterialChanged();
    AIVERSE_TEST_CHECK(!receipt->current(dev,model,mat));

    // Derived bytes use signed RG16, not the original unquantized normal
    // solution. Source generation and physical bake parameters must match.
    model.images.reserve(3);
    Image derived;derived.width=derived.height=2;derived.nearest=true;
    derived.preserveAlphaCoverage=false;derived.retainMacroHeightVisibility=true;
    mat.macro.mode=MaterialMode::Granular;mat.macro.heightTex=-1;mat.macroDerivedHeightTex=2;
    derived.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        model.images[0].sourcePixelGeneration,mat.normalScale,mat.macro.tileMetresU,
        mat.macro.tileMetresV,mat.macro.maxDisplacementMetres});
    derived.rgba={0,0,0,255,128,0,0,255,255,255,0,255,128,1,0,255};
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,derived));
    model.images.push_back(std::move(derived));
    model.markMaterialChanged();
    const auto dg=model.images[2].uploadedMacroHeightVisibility;
    AIVERSE_TEST_CHECK(dg&&dg->encoding==UploadedMacroHeightEncoding::SignedRG16&&
        dg->channels==std::vector<uint8_t>({0,0,128,0,255,255,128,1}));
    const auto dr=captureUploadedMacroRelief(dev,model,mat);
    AIVERSE_TEST_CHECK(dr&&dr->source.mode==RayReliefMode::Composite&&
        !dr->source.tile->explicitHeight&&dr->source.tile->heights[0]==-.08f&&
        dr->source.tile->heights[1]==0.f&&dr->source.tile->heights[2]==.08f&&
        std::abs(dr->source.tile->heights[3]-.08f/32767.f)<1e-10f);
    const auto compositeSnapshot=GiCpuAlphaVisibility::build({plane(0)},{relief},{},{dr->source});
    const std::array<LumaGpuReliefBinding,1> derivedBindings{{{&model,&mat,&*dr}}};
    AIVERSE_TEST_CHECK(compositeSnapshot);
    const auto compositePacket=Packet::build(dev,*compositeSnapshot,derivedBindings);
    AIVERSE_TEST_CHECK(compositePacket&&compositePacket->heightBytes()==8);
    const auto cd=compositePacket->payloadWord(7);
    const auto data=compositePacket->payloadWord(cd+Packet::DataOffset);
    AIVERSE_TEST_CHECK(compositePacket->payloadWord(cd+Packet::Encoding)==1&&
        compositePacket->payloadWord(cd+Packet::Mode)==1&&
        compositePacket->payloadWord(cd+Packet::Seed)==appearanceSeed(mat.macro.grain.seed,0)&&
        compositePacket->payloadWord(cd+Packet::Cell)==std::bit_cast<uint32_t>(mat.macro.grain.cellMetres)&&
        compositePacket->payloadWord(data)==0x00800000u&&
        compositePacket->payloadWord(data+1u)==0x0180ffffu);
    model.images[0].sharedRgba.reset(); // weak generation identity survives byte eviction
    AIVERSE_TEST_CHECK(dr->current(dev,model,mat)&&Packet::build(dev,*compositeSnapshot,derivedBindings));
    model.images[0].sourcePixelGeneration.reset();
    AIVERSE_TEST_CHECK(!dr->current(dev,model,mat)&&!captureUploadedMacroRelief(dev,model,mat)&&
        !Packet::build(dev,*compositeSnapshot,derivedBindings));
    releaseModel(dev,model);
    AIVERSE_TEST_CHECK(!model.images[1].uploadedMacroHeightVisibility&&
        !model.images[2].uploadedMacroHeightVisibility&&dev.textures.empty());

    // Borrow actual cached receipt, never reconstruct from a cache key.
    auto cache=std::make_shared<ModelTextureCache>();
    Model cached;cached.images.resize(2);
    auto& first=cached.images[0];first.width=first.height=2;first.textureKey="height.png";
    first.repeat=true;first.retainMacroHeightVisibility=true;first.rgba.assign(16,123);
    cache->upload(dev,first);
    auto& second=cached.images[1];second.width=second.height=2;second.textureKey=first.textureKey;
    AIVERSE_TEST_CHECK(first.uploadedMacroHeightVisibility&&cache->borrowResident(second)&&
        second.uploadedMacroHeightVisibility==first.uploadedMacroHeightVisibility&&second.tex==first.tex);
    releaseModel(dev,cached);cache->trim(dev);
    AIVERSE_TEST_CHECK(dev.textures.empty());

    Model late;late.images.resize(1);
    auto& legacy=late.images[0];legacy.width=legacy.height=2;legacy.textureKey="legacy-height.png";
    legacy.rgba.assign(16,222);cache->upload(dev,legacy);
    Image requested;requested.width=requested.height=2;requested.textureKey=legacy.textureKey;
    requested.retainMacroHeightVisibility=true;
    AIVERSE_TEST_CHECK(cache->borrowResident(requested)&&!requested.uploadedMacroHeightVisibility);
    requested.textureLease.reset();requested.tex={};releaseModel(dev,late);cache->trim(dev);
    AIVERSE_TEST_CHECK(dev.textures.empty());
}

static void testFixedMacroReliefRefit(bool vulkan){
    using namespace aiverse::render::macro;
    VisibilityDevice dev;dev.info_.backend=vulkan?gfx::Backend::Vulkan:gfx::Backend::Metal;
    dev.computeEnabled=true;dev.vkPose=vulkan;
    Model source;source.images.resize(2);source.materials.resize(1);
    auto& mat=source.materials[0];mat.normalTex=0;mat.macro.mode=MaterialMode::NormalHeight;
    mat.macro.heightTex=1;mat.macro.maxDisplacementMetres=.04f;
    for(auto& image:source.images){image.width=image.height=2;image.rgba.assign(16,255);}
    source.images[1].retainMacroHeightVisibility=true;
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,source.images[0])&&uploadStandaloneImage(dev,source.images[1]));
    auto material=captureUploadedMacroRelief(dev,source,mat);AIVERSE_TEST_CHECK(material);
    const std::array<LumaGpuReliefBinding,1> bindings{{{&source,&mat,&*material}}};
    const std::array<GiGpuBvhTri,2> prefix{{
        {{0,0,0,0},{1,0,0,0},{0,1,0,0},{}},
        {{0,0,.03f,0},{1,0,.03f,0},{0,1,.03f,0},{}}}};
    std::array<GiCpuAlphaTriangle,2> coverage{};
    coverage[0].image=GiCpuAlphaTriangle::Relief;coverage[0].reliefSource=0;
    coverage[0].uv={float2{0,0},float2{1,0},float2{0,1}};
    Model rigid;
    const auto alloc=[&](size_t n,gfx::BufferType type){
        gfx::BufferDesc d{};d.size=n;d.type=type;return dev.createBuffer(d);
    };
    rigid.vb=alloc(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
    rigid.ib=alloc(3*sizeof(uint32_t),gfx::BufferType::Index);
    rigid.nodes.resize(1);rigid.nodes[0].mesh=0;rigid.bindWorld={mat4::identity()};
    rigid.meshes.resize(1);rigid.materials.resize(1);
    Primitive p;p.indexCount=p.vertexCount=3;rigid.meshes[0].primitives.push_back(p);
    ModelDraw draw;draw.model=&rigid;draw.vertexOverride=alloc(3*sizeof(ModelVertex),gfx::BufferType::Storage);
    draw.vertexOverrideCount=3;
    dev.beginFrame(1,1);
    std::vector<GiGpuVertexCasterRange> ranges;
    AIVERSE_TEST_CHECK(appendGiGpuVertexOverrideCasters(dev,draw,1,42,ranges,4)&&ranges.size()==1);
    const auto diagnostic=LumaGpuReliefPacket::buildFixed(dev,coverage,{},3,prefix,bindings);
    const auto fixed=LumaGpuReliefPacket::buildFixed(dev,coverage,{},3,prefix,bindings,42,7);
    AIVERSE_TEST_CHECK(diagnostic&&fixed&&!diagnostic->current(dev,42,7)&&fixed->current(dev,42,7)&&
        !fixed->current(dev,43,7)&&!fixed->current(dev,42,8));
    auto changed=prefix;changed[1].a.x=.01f;
    AIVERSE_TEST_CHECK(!fixed->matchesPrefix(changed)); // including ordinary prefix rows
    GiGpuCasterRefitTopology topology;AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(3,topology));
    GiGpuCasterStatusTail service{topology.nodes.size(),0};
    if(vulkan)AIVERSE_TEST_CHECK(giGpuCasterStatusTail(topology.nodes.size(),sizeof(GiGpuBvhNode),
                                                     offsetof(GiGpuBvhNode,meta),service));
    const auto expand=dev.createCompute({kGiGpuCasterExpandMsl,kGiGpuCasterExpandGlsl,"ALR2 refit expand"});
    const auto refit=dev.createCompute({kGiGpuCasterRefitMsl,kGiGpuCasterRefitGlsl,"ALR2 refit bounds"});
    GiGpuCasterCandidateBuffers candidate{alloc(3*sizeof(GiGpuBvhTri),gfx::BufferType::Storage),
        alloc((service.physicalNodes+fixed->nodes().size())*sizeof(GiGpuBvhNode),gfx::BufferType::Storage),
        alloc(4,gfx::BufferType::Storage)};
    GiGpuCasterCandidateReceipt receipt;
    const auto before=dev.writes;
    const auto legacy=LumaGpuAlphaPacket::buildFixed(std::array<GiCpuAlphaTriangle,2>{},{},3);
    AIVERSE_TEST_CHECK(legacy&&!encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,ranges,{},42,7,
        candidate,receipt,3,{},&*legacy,&*fixed)&&dev.writes==before);
    AIVERSE_TEST_CHECK(!encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,ranges,{},42,8,
        candidate,receipt,3,{},nullptr,&*fixed)&&dev.writes==before);
    AIVERSE_TEST_CHECK(!encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,ranges,{},42,7,
        candidate,receipt,3,{},nullptr,&*diagnostic)&&dev.writes==before);
    AIVERSE_TEST_CHECK(!encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},changed,ranges,{},42,7,
        candidate,receipt,3,{},nullptr,&*fixed)&&dev.writes==before);
    AIVERSE_TEST_CHECK(encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,ranges,{},42,7,
        candidate,receipt,3,{},nullptr,&*fixed)&&receipt.encoded&&receipt.nodes==topology.nodes.size());
    const auto& bytes=dev.buffers.at(candidate.nodes.id);
    AIVERSE_TEST_CHECK(std::memcmp(bytes.data()+service.physicalNodes*sizeof(GiGpuBvhNode),
        fixed->nodes().data(),fixed->nodes().size_bytes())==0);
    // Recording encoder does not execute kernels, so do not claim status
    // accepted. It must leave the exact same tail on both buffer layouts.
    AIVERSE_TEST_CHECK(dev.statusCopies==size_t(vulkan));
    for(auto h:{candidate.triangles,candidate.nodes,candidate.status})dev.destroyBuffer(h);
    dev.destroyCompute(expand);dev.destroyCompute(refit);
    LumaWeaveScreenMetal producer;AIVERSE_TEST_CHECK(producer.initialize(dev));
    dev.failReliefPipeline=true;
    AIVERSE_TEST_CHECK(!producer.setGpuReliefCasterGeometry(prefix,coverage,{},bindings,ranges,7,42,3));
    dev.failReliefPipeline=false;
    AIVERSE_TEST_CHECK(producer.setGpuReliefCasterGeometry(prefix,coverage,{},bindings,ranges,7,42,3)&&
        producer.gpuCasterGeometryActive()&&producer.reliefGeometryActive()&&producer.alphaGeometryActive()&&
        producer.geometryRevision()==7&&producer.geometryCurrentForScene(42)&&
        producer.pagedGeometryUploadStats().gpuRefit&&dev.reliefStatusPipelineCreates==2);
    // Failure at sidecar write must not publish the inactive refit slot.
    dev.failAfter=3;
    AIVERSE_TEST_CHECK(!producer.setGpuReliefCasterGeometry(prefix,coverage,{},bindings,ranges,8,42,3)&&
        producer.geometryRevision()==7&&producer.geometryCurrentForScene(42));
    dev.failAfter=-1;
    AIVERSE_TEST_CHECK(!producer.setGpuReliefCasterGeometry(prefix,coverage,{},bindings,ranges,8,42,3));
    dev.endFrame();++dev.serial;
    AIVERSE_TEST_CHECK(!fixed->current(dev,42,7)&&!producer.geometryCurrentForScene(42));
    AIVERSE_TEST_CHECK(producer.setGeometry(GiGpuBvh::fromPackedTriangles({prefix[0]}),9)&&
        !producer.reliefGeometryActive()&&!producer.gpuCasterGeometryActive());
    ++dev.serial;
    AIVERSE_TEST_CHECK(producer.shutdown());
    dev.destroyBuffer(draw.vertexOverride);releaseModel(dev,rigid);releaseModel(dev,source);
    AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
}

static void testModelDrawMacroReliefCapture(){
    using namespace aiverse::render::macro;
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.computeEnabled=true;
    Model model;model.vertices.resize(3);model.indices={0,1,2};
    for(size_t i=0;i<3;++i){
        auto& v=model.vertices[i];v.uv={float(i==1),float(i==2)};
        v.pos={v.uv.x,v.uv.y,0};v.nrm={0,0,1};
    }
    model.nodes.resize(1);model.nodes[0].mesh=0;model.order={0};model.bindWorld={mat4::identity()};
    model.meshes.resize(1);Primitive p;p.indexCount=p.vertexCount=3;model.meshes[0].primitives.push_back(p);
    model.materials.resize(1);auto& mat=model.materials[0];mat.normalTex=0;
    mat.macro.mode=MaterialMode::NormalHeight;mat.macro.heightTex=1;mat.macro.maxDisplacementMetres=.04f;
    model.images.resize(2);
    for(auto& image:model.images){image.width=image.height=2;image.rgba.assign(16,255);}
    model.images[1].retainMacroHeightVisibility=true;
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,model.images[0])&&uploadStandaloneImage(dev,model.images[1]));
    gfx::BufferDesc bd{};bd.type=gfx::BufferType::Vertex;bd.size=3*sizeof(ModelVertex);bd.data=model.vertices.data();
    model.vb=dev.createBuffer(bd);bd.type=gfx::BufferType::Index;bd.size=3*sizeof(uint32_t);bd.data=model.indices.data();
    model.ib=dev.createBuffer(bd);
    ModelDraw draw;draw.model=&model;
    LumaCpuAlphaDrawCapture legacy(dev,false,1,8);
    AIVERSE_TEST_CHECK(legacy.enableMacroVisibility()&&!legacy.appendDraw(draw));
    // An empty primitive must not reserve a source descriptor.
    auto empty=p;empty.indexCount=0;model.meshes[0].primitives.insert(model.meshes[0].primitives.begin(),empty);
    LumaCpuAlphaDrawCapture cpu(dev,false,1,8);
    AIVERSE_TEST_CHECK(cpu.enableMacroReliefVisibility()&&cpu.appendDraw(draw)&&cpu.appendDraw(draw)&&
        cpu.reliefTriangleCount()==2);
    const auto snapshot=cpu.seal([]{return true;});
    AIVERSE_TEST_CHECK(snapshot&&snapshot->reliefTriangleCount()==2&&
        snapshot->reliefBytes()==4*(sizeof(float)+sizeof(float3))&&
        std::abs(snapshot->trace({.2f,.2f,1},{0,0,-1},.98f,0)->distance-.96f)<1e-5f);
    // Exact per-instance selected override. Copy it at the tap, never
    // borrow a pointer into this temporary material vector.
    LumaMixedCasterRoster roster(dev,{},42,7,1,false,8);
    AIVERSE_TEST_CHECK(roster.enableAlphaVisibility()&&roster.enableMacroReliefVisibility()&&
        roster.setHostCurrent([]{return true;}));
    AIVERSE_TEST_CHECK(roster.appendDraw(draw)&&roster.appendDraw(draw));
    {
        auto overrides=model.materials;overrides[0].uvOffset={-1.f,1.f};
        auto selected=draw;selected.materials=&overrides;
        AIVERSE_TEST_CHECK(roster.appendDraw(selected));
    }
    AIVERSE_TEST_CHECK(roster.seal(true)&&roster.macroReliefVisibilityEnabled()&&
        roster.stats().reliefTriangles==3&&roster.stats().reliefSources==2&&
        roster.stats().reliefHeightBytes==8&&!roster.cpu().complete&&roster.cpu().triangles.empty());
    const auto generation=model.images[1].uploadedMacroHeightVisibility;
    model.images[1].uploadedMacroHeightVisibility.reset();
    AIVERSE_TEST_CHECK(!roster.hostOwnersCurrent()&&!roster.seal(true));
    LumaCpuAlphaDrawCapture missing(dev,false,1,8);
    AIVERSE_TEST_CHECK(missing.enableMacroReliefVisibility()&&!missing.appendDraw(draw));
    model.images[1].uploadedMacroHeightVisibility=generation;
    auto scaled=draw;scaled.world=mat4::scale({2,1,1});
    LumaCpuAlphaDrawCapture unmetric(dev,false,1,8);
    AIVERSE_TEST_CHECK(unmetric.enableMacroReliefVisibility()&&!unmetric.appendDraw(scaled));
    model.vertices[0].nrm={0,1,0};
    LumaCpuAlphaDrawCapture curved(dev,false,1,8);
    AIVERSE_TEST_CHECK(curved.enableMacroReliefVisibility()&&!curved.appendDraw(draw));
    model.vertices[0].nrm={0,0,1};model.markGeometryChanged();
    AIVERSE_TEST_CHECK(!roster.hostOwnersCurrent());
    // Exercise derived composite via the same retained draw adapter.
    model.images.reserve(3);
    auto& normal=model.images[0];dev.destroyTexture(normal.tex);normal.tex={};
    normal.sharedRgba=std::make_shared<const std::vector<uint8_t>>(std::vector<uint8_t>(16,255));
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,normal));
    mat.macro.mode=MaterialMode::Granular;mat.macro.heightTex=-1;mat.macroDerivedHeightTex=2;
    mat.macro.maxDisplacementMetres=.05f;mat.macro.grain={71,.1f,.08f,.08f,.04f,1.f};
    Image derived;derived.width=derived.height=2;derived.nearest=true;derived.preserveAlphaCoverage=false;
    derived.retainMacroHeightVisibility=true;
    derived.macroNormalRelief=std::make_shared<const MacroNormalReliefSource>(MacroNormalReliefSource{
        normal.sourcePixelGeneration,mat.normalScale,mat.macro.tileMetresU,mat.macro.tileMetresV,
        mat.macro.maxDisplacementMetres});
    derived.rgba={179,51,0,255,179,51,0,255,179,51,0,255,179,51,0,255};
    AIVERSE_TEST_CHECK(uploadStandaloneImage(dev,derived));model.images.push_back(std::move(derived));
    model.markMaterialChanged();
    LumaCpuAlphaDrawCapture composite(dev,false,1,8);
    AIVERSE_TEST_CHECK(composite.enableMacroReliefVisibility()&&composite.appendDraw(draw));
    const auto cs=composite.seal([]{return true;});
    const auto seed=appearanceSeed(mat.macro.grain.seed,0);
    const float x=(.35f+.3f*analyticRandom(seed,0,0,1))*.1f;
    const float y=(.35f+.3f*analyticRandom(seed,0,0,2))*.1f;
    AIVERSE_TEST_CHECK(cs&&cs->reliefTriangleCount()==1&&
        std::abs(cs->trace({x,y,1},{0,0,-1},.99f,0)->distance-.95f)<1e-5f);
    releaseModel(dev,model);AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
}

int main(){
    testModelDrawMacroReliefCapture();
    testFixedMacroReliefRefit(false);
    testFixedMacroReliefRefit(true);
    testUploadedMacroHeightGeneration();
    testContinuousCompositeMacroVisibility();
    testStandaloneMacroVisibility();
    testCaveCheckedOwnerRetention();
    testHorizonAndArborCasterSources();
    testGpuAlphaPacketPublication(false);
    testGpuAlphaPacketPublication(true);
    testCpuFilteredAlphaVisibility();
    testRetainedFilteredAlphaDraw();
    testCheckedViewDemand();
    testAutomaticMixedRoster(false);
    testAutomaticMixedRoster(true);
    testVulkanPosePublication();
    VisibilityDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.computeEnabled=true;
    const auto buffer=[&](size_t bytes,gfx::BufferType type=gfx::BufferType::Storage){
        gfx::BufferDesc bd{};bd.type=type;bd.size=bytes;return dev.createBuffer(bd);
    };
    Model m;m.vb=buffer(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
    m.ib=buffer(3*sizeof(uint32_t),gfx::BufferType::Index);
    m.nodes.resize(2);m.nodes[0].mesh=0;m.nodes[0].skin=0;
    m.bindWorld.resize(2);m.meshes.resize(1);m.materials.resize(1);
    m.skins.resize(1);m.skins[0].joints={1};m.skins[0].inverseBind.resize(1);
    Primitive p;p.indexCount=p.vertexCount=3;p.jointPalette={0};p.morphTargets=1;
    m.meshes[0].primitives.push_back(p);
    gfx::TextureDesc tex{};tex.width=6;tex.height=1;tex.format=gfx::PixelFormat::RGBA32F;
    m.morphTex=dev.createTexture(tex);m.morphTexWidth=6;m.nodes[0].weights[0]=.5f;
    ModelDraw draw;draw.model=&m;
    std::vector<RtDeformCasterPrimitive> casters;
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,casters,16));
    AIVERSE_TEST_CHECK(casters.size()==1&&casters[0].mode()==(kRtDeformSkin|kRtDeformMorph));
    const auto override=buffer(3*sizeof(ModelVertex));
    draw.world=mat4::translate({2,0,0});
    draw.vertexOverride=override;draw.vertexOverrideCount=3;
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,casters,16));
    AIVERSE_TEST_CHECK(casters.size()==2&&casters[1].mode()==kRtDeformSkin);
    draw.vertexOverride={};draw.vertexOverrideCount=0;
    tex.width=3;tex.height=2;
    m.baked.tex=dev.createTexture(tex);m.baked.rows=2;m.baked.joints=1;m.baked.skin=0;
    m.baked.fps=30.f;BakedSample baked;draw.baked=&baked;
    draw.world=mat4::translate({4,0,0});
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,casters,16));
    AIVERSE_TEST_CHECK(casters.size()==3&&casters[2].mode()==(kRtDeformBaked|kRtDeformMorph));
    draw.baked=nullptr;
    auto bad=draw;m.meshes[0].primitives[0].jointPalette[0]=1;
    AIVERSE_TEST_CHECK(!appendRtDeformCasterPrimitives(dev,bad,false,1,42,7,casters,16)&&casters.size()==3);
    m.meshes[0].primitives[0].jointPalette[0]=0;
    RtDeform deform(RtDeformPurpose::CheckedVisibility);
    AIVERSE_TEST_CHECK(deform.supported(dev)); // no hardware RT needed
    const auto expand=dev.createCompute({kGiGpuCasterExpandMsl,nullptr,"caster expand"});
    const auto tris=buffer(3*sizeof(GiGpuBvhTri));const auto status=buffer(sizeof(uint32_t));
    const uint32_t zero=0;dev.beginFrame(1,1);
    AIVERSE_TEST_CHECK(dev.updateStorageBufferChecked(status,&zero,sizeof(zero),0));
    const auto before=dev.dispatchCount;
    for(uint32_t i=0;i<casters.size();++i)
        AIVERSE_TEST_CHECK(casters[i].encodeMetal(dev,deform,expand,42,7,tris,status,i,3));
    AIVERSE_TEST_CHECK(deform.stats().dispatches==3&&deform.stats().buffers==1);
    AIVERSE_TEST_CHECK(dev.dispatchCount==before+6);
    AIVERSE_TEST_CHECK(!casters[0].encodeMetal(dev,deform,expand,42,8,tris,status,0,3));
    AIVERSE_TEST_CHECK(!casters[0].encodeMetal(dev,deform,expand,42,7,m.vb,status,0,3));
    dev.refuse=true;
    AIVERSE_TEST_CHECK(!casters[0].encodeMetal(dev,deform,expand,42,7,tris,status,0,3));
    dev.refuse=false;
    // Three independently captured posed inputs, one borrowed owner. A
    // copied capture and two different owners cannot enter a single packet.
    std::vector<GiGpuDeformedCasterBatch> batches;
    for(const auto& c:casters)batches.push_back(c.deformedCasterBatch(deform));
    size_t total=0;
    AIVERSE_TEST_CHECK(giGpuCasterTriangleCount(1,{},{},4,total,batches)&&total==4);
    auto duplicate=batches;duplicate.push_back(batches[0]);
    AIVERSE_TEST_CHECK(!giGpuCasterTriangleCount(0,{},{},16,total,duplicate)&&total==4);
    RtDeform otherOwner(RtDeformPurpose::CheckedVisibility);
    auto different=batches;different[1]=casters[1].deformedCasterBatch(otherOwner);
    AIVERSE_TEST_CHECK(!giGpuCasterTriangleCount(0,{},{},16,total,different));
    RtDeform hardwareOwner;
    AIVERSE_TEST_CHECK(!casters[0].deformedCasterBatch(hardwareOwner).valid());
    VisibilityDevice foreign;foreign.info_.backend=gfx::Backend::Metal;foreign.computeEnabled=true;
    AIVERSE_TEST_CHECK(!batches[0].current(foreign,42,7));
    // Disjoint ordinary GPU override plus CPU prefix and all posed casters.
    Model rigid;rigid.vb=buffer(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
    rigid.ib=buffer(3*sizeof(uint32_t),gfx::BufferType::Index);
    rigid.nodes.resize(1);rigid.nodes[0].mesh=0;rigid.bindWorld.resize(1);
    rigid.meshes.resize(1);rigid.materials.resize(1);
    Primitive rp;rp.indexCount=rp.vertexCount=3;rigid.meshes[0].primitives.push_back(rp);
    ModelDraw rd;rd.model=&rigid;rd.vertexOverride=buffer(3*sizeof(ModelVertex));rd.vertexOverrideCount=3;
    std::vector<GiGpuVertexCasterRange> ranges;
    AIVERSE_TEST_CHECK(appendGiGpuVertexOverrideCasters(dev,rd,1,42,ranges,16)&&ranges.size()==1);
    const std::array<GiGpuBvhTri,1> prefix{{{{0,0,1,0},{1,0,1,0},{0,1,1,0},{}}}};
    LumaWeaveScreenMetal producer;
    AIVERSE_TEST_CHECK(producer.initialize(dev));
    const auto writes=dev.writes;
    const auto dispatches=dev.dispatchCount;
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,ranges,7,42,4,{},batches));
    AIVERSE_TEST_CHECK(dev.writes==writes&&dev.dispatchCount==dispatches);
    auto alias=ranges;
    // The preexisting pose scratch is large enough for an override stream,
    // but must never become another owner's source in this candidate.
    for(const auto& [id,data]:dev.buffers)
        if(deform.visibilityUsesBuffer(gfx::BufferHandle{id})&&data.size()==4*sizeof(ModelVertex)){
            alias[0].vertices={id};break;
        }
    AIVERSE_TEST_CHECK(alias[0].vertices!=ranges[0].vertices);
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,alias,7,42,5,{},batches));
    AIVERSE_TEST_CHECK(dev.writes==writes&&dev.dispatchCount==dispatches);
    AIVERSE_TEST_CHECK(producer.setGpuCasterGeometry(prefix,ranges,7,42,5,{},batches));
    GiGpuCasterRefitTopology topology;AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(5,topology));
    AIVERSE_TEST_CHECK(dev.dispatchCount-dispatches==1+2*3+topology.levels.size());
    AIVERSE_TEST_CHECK(producer.gpuCasterGeometryActive()&&producer.geometryCurrentForScene(42)&&
                       producer.geometryRevision()==7&&producer.pagedGeometryUploadStats().gpuRefit);
    // Later revision: fail at the first pose parameter upload after writing
    // the inactive candidate's status/prefix/topology and expanding override.
    std::vector<RtDeformCasterPrimitive> later;
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,8,later,16));
    const std::array<GiGpuDeformedCasterBatch,1> laterBatches{later[0].deformedCasterBatch(deform)};
    dev.failAfter=3;
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,ranges,8,42,3,{},laterBatches));
    dev.failAfter=-1;
    AIVERSE_TEST_CHECK(producer.geometryRevision()==7&&producer.geometryCurrentForScene(42));
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,ranges,8,42,3,{},laterBatches)); // quarantined slot
    AIVERSE_TEST_CHECK(!producer.shutdown());
    AIVERSE_TEST_CHECK(!deform.visibilityReleaseReady(dev));
    const auto resident=dev.buffers.size();
    deform.releaseAll(dev); // not a real fence yet
    AIVERSE_TEST_CHECK(dev.buffers.size()==resident);
    ++dev.serial;AIVERSE_TEST_CHECK(!casters[0].current(dev,42,7));
    AIVERSE_TEST_CHECK(deform.visibilityReleaseReady(dev));
    AIVERSE_TEST_CHECK(producer.shutdown());
    dev.endFrame();
    const std::string_view shader=rtDeformVisibilityKernelMsl();
    AIVERSE_TEST_CHECK(shader.find("#define RTD_CHECKED_VISIBILITY 1")!=std::string_view::npos&&
        shader.find("ji[q]>=u.e.y")<shader.find("r0 += P[u.b.y + slot * 3u]"));
    AIVERSE_TEST_CHECK(shader.find("!all(isfinite(p.xyz))")!=std::string_view::npos);
    deform.releaseAll(dev);dev.destroyCompute(expand);
    for(auto h:{m.vb,m.ib,override,tris,status,rigid.vb,rigid.ib,rd.vertexOverride})dev.destroyBuffer(h);
    dev.destroyTexture(m.morphTex);dev.destroyTexture(m.baked.tex);
    AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
}
