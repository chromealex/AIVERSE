#include "engine/render/TerrainControlVirtualFeedback.h"
#include "engine/render/TerrainControlMacroSampling.h"
#include "engine/render/TerrainControlMacroRayVisibility.h"
#include "engine/render/LumaGpuTerrainReliefPacket.h"
#include <type_traits>
#include "engine/render/GeometryClipmapImportedView.h"
#include "engine/render/GeometryClipmapTemporalHistory.h"
#include "engine/render/LumaRigidModelCasterSource.h"
#include "engine/render/LumaModelDrawCasterSource.h"
#include "engine/render/GeometryClipmapLumaOccluders.h"
#include "engine/render/CheckedSurfaceReceiverFrame.h"
#include "engine/render/GeometryClipmapMacroGrainDetailShaders.h"
#include "engine/render/MacroResidualReliefRay.h"
#include "engine/render/MacroCombinedReliefRay.h"
#include "engine/render/MacroSelectedCommands.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <thread>
#include <cstring>
#include <iostream>
#include <map>
#include <limits>
#include <set>

using namespace aiverse::render;
using namespace aiverse::gfx;

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}

void posedDrawCasterSource(){
    Model model;model.vb.id=1;model.ib.id=2;model.morphTex.id=3;model.morphTexWidth=16;
    model.vertices.resize(3);model.vertices[0].pos={0,0,0};
    model.vertices[1].pos={1,0,0};model.vertices[2].pos={0,1,0};
    model.indices={0,1,2};
    model.materials.resize(1);model.nodes.resize(3);model.nodes[0].mesh=0;model.nodes[0].skin=0;
    model.bindWorld.resize(3);model.meshes.resize(1);model.meshes[0].deformable=true;
    aiverse::render::Primitive p;p.indexCount=p.vertexCount=3;p.material=0;p.jointPalette={0,1};
    p.morphTargets=1;p.morphDeltas.resize(18);
    for(size_t i=0;i<3;++i)p.morphDeltas[i*6+2]=2.f;
    model.meshes[0].primitives.push_back(p);
    model.skins.resize(1);model.skins[0].joints={1,2};
    model.skins[0].inverseBind={mat4::translate({0,0,-1}),mat4::identity()};
    for(auto& v:model.vertices){v.joints[0]=0;v.joints[1]=1;v.weights[0]=64;v.weights[1]=192;}
    std::vector<mat4> nodes{mat4::translate({100,0,0}),
        mat4::translate({0,0,5})*mat4::scale({1,1,2}),
        mat4::translate({0,0,8})};
    Pose pose(3);pose[0].w[0]=.5f;
    ModelDraw d;d.model=&model;d.world=mat4::translate({10,20,30});
    d.nodeWorld=&nodes;d.pose=&pose;
    std::vector<GeometryClipmapLumaSceneCaster> out;
    require(!appendLumaRigidDrawCasters(d,false,1,out,8)&&out.empty(),"strict rigid API retained");
    require(appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==1,
            "actual current CPU pose admitted");
    // Morph local z=1. Joint 0: 5+2*(1-1)=5. Joint 1: 8+1=9.
    // 1:3 normalized blend=8. Instance z=30 -> 38. Mesh node x=100 ignored.
    require(std::abs(out[0].triangle.a.z-38.f)<1e-5f&&
            std::abs(out[0].triangle.a.x-10.f)<1e-5f,"morph before skin and instance transform");
    nodes[2]=mat4::translate({0,0,12});
    require(appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==2&&
            std::abs(out.back().triangle.a.z-41.f)<1e-5f&&
            std::abs(out.front().triangle.a.z-38.f)<1e-5f,"captured pose immutable");
    auto& prim=model.meshes[0].primitives[0];
    const auto deltas=prim.morphDeltas;prim.morphDeltas.clear();
    require(!appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==2,"missing active morph refused");
    prim.morphDeltas=deltas;
    pose[0].w[0]=std::numeric_limits<float>::quiet_NaN();
    require(!appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==2,"invalid morph weight refused");
    pose[0].w[0]=.5f;model.vertices[2].joints[1]=99;
    require(!appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==2,"invalid last skin joint atomic refusal");
    model.vertices[2].joints[1]=1;
    model.morphTex={};
    require(!appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==2,"no uploaded active morph");
    model.morphTex.id=3;pose[0].w[0]=0;
    prim.morphDeltas.clear();
    require(appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==3,"zero morph weight needs no deltas");
    pose[0].w[0]=.5f;
    // An index-only alias uses the exact original morph payload.
    model.meshes.resize(2);model.meshes[1].primitives.push_back(p);
    auto& alias=model.meshes[0].primitives[0];alias.morphAliasMesh=1;alias.morphAliasPrimitive=0;
    require(appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==4&&
            std::abs(out.back().triangle.a.z-41.f)<1e-5f,"retained exact morph alias");
    alias.morphTexel=1;
    require(!appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==4,"wrong morph texture range");
    alias.morphTexel=0;d.vertexOverride.id=4;
    require(!appendLumaModelDrawCasters(d,true,1,out,8)&&out.size()==4,"GPU-only pose must not use CPU base");
}

void rigidDrawCasterSource(){
    aiverse::render::Model model;
    model.vb.id=1;model.ib.id=2;
    model.vertices.resize(3);model.vertices[0].pos={0,0,0};
    model.vertices[1].pos={0,0,1};model.vertices[2].pos={1,0,0};
    model.indices={0,1,2};
    model.materials.resize(1);model.nodes.resize(1);model.nodes[0].mesh=0;
    model.nodes[0].runtimeMutable=true;
    model.bindWorld.push_back(aiverse::render::mat4::identity());
    model.meshes.resize(1);aiverse::render::Primitive prim;prim.material=0;prim.indexCount=3;
    model.meshes[0].primitives.push_back(prim);
    aiverse::render::ModelDraw draw;
    draw.model=&model;draw.world=aiverse::render::mat4::translate({10,20,30});
    std::vector<aiverse::render::mat4> nodes{aiverse::render::mat4::translate({1,2,3})};
    draw.nodeWorld=&nodes;
    std::vector<GeometryClipmapLumaSceneCaster> out;
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==1&&
            out.back().triangle.a.x==11.f&&out.back().triangle.a.y==22.f&&out.back().triangle.a.z==33.f,
            "moving rigid draw uses current node and instance matrices");
    nodes[0]=aiverse::render::mat4::translate({4,5,6});
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2&&
            out.back().triangle.a.x==14.f&&out[0].triangle.a.x==11.f,
            "previous captured geometry remains immutable");
    std::vector<aiverse::render::Material> materials=model.materials;
    materials.push_back(materials.front());materials[1].castShadow=false;
    std::vector<int> nodeMaterial{1};draw.materials=&materials;draw.nodeMaterial=&nodeMaterial;
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "live per-node material overrides shadow ownership");
    materials[1].castShadow=true;
    std::vector<uint8_t> nodeMask{0};draw.nodeMask=&nodeMask;
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "actual node mask excludes hidden nodes");
    nodeMask[0]=1;draw.primitiveMaterialFilter=1;
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "primitive material filter matches Renderer3D");
    draw.primitiveMaterialFilter=-1;draw.flags=aiverse::render::kDrawNoCastShadow;
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "noncasting ECS draw ignored");
    draw.flags=0;draw.layers=2;
    require(appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "view layer exclusion preserved");
    draw.layers=1;draw.vertexOverride.id=12;
    require(!appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "GPU vertex override never substituted with retained base vertices");
    draw.vertexOverride={};draw.dissolve=.5f;
    require(!appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "unrepresented dissolve caster refused");
    draw.dissolve=0;draw.nodeMask=nullptr;
    model.meshes[0].lods.emplace_back();
    require(!appendLumaRigidDrawCasters(draw,true,1,out,4)&&out.size()==2,
            "automatic LOD requires selected range publication");
    require(appendLumaRigidDrawCasters(draw,false,1,out,4)&&out.size()==3,
            "base draw with disabled ordinary LOD remains eligible");
}
void rigidModelCasterSource(){
    // Retained source vertices with fake valid buffer identities. This
    // exercises the CPU source contract, not GPU rendering.
    aiverse::render::Model model;
    model.vb.id=1;model.ib.id=2;
    model.vertices.resize(3);model.vertices[0].pos={0,0,0};
    model.vertices[1].pos={0,0,1};model.vertices[2].pos={1,0,0};
    model.indices={0,1,2};
    model.materials.resize(1);model.nodes.resize(1);model.nodes[0].mesh=0;
    model.bindWorld.push_back(aiverse::render::mat4::translate({1,2,3}));
    model.meshes.resize(1);aiverse::render::Primitive prim;prim.material=0;prim.indexCount=3;
    model.meshes[0].primitives.push_back(prim);
    std::vector<GeometryClipmapLumaSceneCaster> out;
    const auto world=aiverse::render::mat4::translate({10,20,30});
    require(appendLumaRigidModelCasters(model,world,out,1)&&out.size()==1&&
            out[0].triangle.a.x==11.f&&out[0].triangle.a.y==22.f&&out[0].triangle.a.z==33.f,
            "actual rigid caster uses the selected model transform");
    require(!appendLumaRigidModelCasters(model,world,out,1)&&out.size()==1,
            "rigid caster budget refuses without prefix");
    model.meshes[0].primitives.push_back(prim);model.indices[2]=99;
    require(!appendLumaRigidModelCasters(model,world,out,4)&&out.size()==1,
            "invalid retained index leaves output unchanged");
    model.indices[2]=2;model.materials[0].alpha=aiverse::render::AlphaMode::Mask;
    require(!appendLumaRigidModelCasters(model,world,out,4)&&out.size()==1,
            "unsupported cutout shadow source refused");
    model.materials[0].alpha=aiverse::render::AlphaMode::Opaque;
    model.materials[0].castShadow=false;
    require(appendLumaRigidModelCasters(model,world,out,4)&&out.size()==1,
            "non-casting material excluded");
    model.vertices.clear();
    require(!appendLumaRigidModelCasters(model,world,out,4)&&out.size()==1,
            "missing CPU source is not approximated by collision");
}

class MockDevice final:public Device {
public:
    DeviceInfo info_{};
    std::string error_;
    uint32_t next=1;
    uint64_t fence=0,completed=0;
    bool pass=false,failNext=false,healthy=true,refuseCheckedPipeline=false,refuseCheckedDraw=false;
    std::map<uint32_t,TextureDesc> textures;
    std::map<uint32_t,std::vector<float>> heightPayloads;
    std::set<uint32_t> buffers,shaders,pipelines;
    std::vector<GeometryClipmapDrawUniforms> draws;
    std::vector<std::pair<uint32_t,uint32_t>> drawRanges;
    GeometryClipmapDrawUniforms current{};
    TerrainControlPbrUniforms materialUniforms{};
    std::array<TextureHandle,15> boundTextures{};
    TerrainControlFarUniforms farUniforms{};
    TerrainControlMacroGpuUniforms macroUniforms{};
    TerrainControlMacroGrainGpuUniforms grainUniforms{};
    LightUniforms localLightUniforms{};
    uint64_t localLightUniformWrites=0;
    PipelineHandle boundPipeline{};
    uint64_t grainUniformWrites=0;
    size_t uniformLimit=4096;
    bool pendingGrainWarm=false,pendingReceiverWarm=false,pendingMacroReceiverWarm=false;
    std::set<uint32_t> macroReceiverShaderIds,macroReceiverPipelineIds;
    std::set<uint32_t> receiverShaderIds,receiverPipelineIds;
    std::set<uint32_t> grainShaderIds,grainPipelineIds;
    macro::TileModelUniforms tileUniforms{};
    uint64_t macroUniformWrites=0;
    int textureSlotLimit=16;
    TerrainControlVirtualUniforms virtualUniforms{};
    TextureReadFn pendingFeedback;
    uint64_t feedbackTargets=0;
    uint64_t materialUniformWrites=0;
    uint64_t writes=0,drawsCount=0,idleWaits=0,bufferCreates=0;
    uint64_t failBufferAt=0;
    const DeviceInfo& info()const override{return info_;}
    const std::string& lastError()const override{return error_;}
    bool gpuHealthy()const override{return healthy;}
    uint64_t gpuSubmissionFence()const override{return fence;}
    uint64_t gpuCompletedFence()const override{return completed;}
    uint64_t frameOffset=0;
    uint64_t frameSerial()const override{return fence?fence+frameOffset:0;}
    bool waitForResourceIdle()override{++idleWaits;return false;}
    bool canUpdateSharedBuffers()const override{return fence&&!pass;}
    bool supports(PixelFormat)const override{return true;}
    int maxFragmentTextureSlots()const override{return textureSlotLimit;}
    size_t maxUniformBytes()const override{return uniformLimit;}
    bool supportsTextureDimension(TextureDimension)const override{return true;}
    BufferHandle createBuffer(const BufferDesc& d)override{
        require(!pass&&d.data&&d.size&&d.usage==Usage::Immutable,"immutable buffer creation");
        ++bufferCreates;if(bufferCreates==failBufferAt)return {};
        buffers.insert(next);return {next++};
    }
    void updateBuffer(BufferHandle,const void*,size_t,size_t)override{throw std::runtime_error("unexpected mesh update");}
    void destroyBuffer(BufferHandle h)override{buffers.erase(h.id);}
    TextureHandle createTexture(const TextureDesc& d)override{
        require(!pass&&validateTextureDesc(d)==TextureDescError::None,"valid texture format");
        textures.emplace(next,d);return {next++};
    }
    bool textureInfo(TextureHandle h,TextureInfo& out)const override{
        auto it=textures.find(h.id);if(it==textures.end())return false;
        out={it->second.width,it->second.height,it->second.format};return true;
    }
    std::vector<TextureResourceInfo> textureResources()const override{
        std::vector<TextureResourceInfo> out;
        for(const auto& [id,desc]:textures){
            TextureResourceInfo info{};info.handle={id};info.dimension=desc.dimension;info.format=desc.format;
            info.width=desc.width;info.height=desc.height;info.depth=desc.depth;
            info.arrayLayers=desc.arrayLayers;info.mipLevels=desc.mipLevels;info.sampleCount=desc.sampleCount;
            info.renderTarget=desc.renderTarget;info.storage=desc.storage;out.push_back(info);
        }
        return out;
    }
    void updateTexture(TextureHandle,int,int,int,int,const void*,int)override{throw std::runtime_error("unchecked upload");}
    bool updateTextureRegion(TextureHandle h,const TextureUploadDesc& u)override{
        auto it=textures.find(h.id);
        require(!pass&&it!=textures.end()&&u.data&&u.arrayLayer>=0&&u.arrayLayer<it->second.arrayLayers&&
            u.x>=0&&u.y>=0&&u.width>0&&u.height>0&&u.x+u.width<=it->second.width&&
            u.y+u.height<=it->second.height&&u.rowPitchBytes==u.width*int(uncompressedTexturePixelBytes(it->second.format)),"checked texture transfer");
        ++writes;
        if(failNext){failNext=false;return false;}
        if(it->second.format==PixelFormat::R32F&&it->second.dimension==TextureDimension::Texture2DArray){
            const auto& desc=it->second;
            auto& data=heightPayloads[h.id];data.resize(size_t(desc.width)*desc.height*desc.arrayLayers);
            const auto* src=static_cast<const float*>(u.data);
            for(int y=0;y<u.height;++y)
                std::copy_n(src+size_t(y)*u.width,u.width,
                    data.data()+(size_t(u.arrayLayer)*desc.height+u.y+y)*desc.width+u.x);
        }
        return true;
    }
    void destroyTexture(TextureHandle h)override{textures.erase(h.id);heightPayloads.erase(h.id);}
    ShaderHandle createShader(const ShaderDesc& d)override{
        require(d.glslVertex&&d.glslFragment&&d.msl&&(d.textureSlots==0||d.textureSlots==1||d.textureSlots==7||d.textureSlots==8||
                 d.textureSlots==9||d.textureSlots==13||d.textureSlots==14||d.textureSlots==15),"shader sources");
        if(d.label&&(std::string_view(d.label)=="Clipmap MACRO canonical grain"||
                     std::string_view(d.label)=="Clipmap MACRO canonical relief"||
                     std::string_view(d.label)=="Clipmap MACRO displaced residual"))grainShaderIds.insert(next);
        if(d.label&&(std::string_view(d.label)=="GeometryClipmap surface receiver"||
                     std::string_view(d.label)=="GeometryClipmap material receiver"))receiverShaderIds.insert(next);
        if(d.label&&(std::string_view(d.label)=="GeometryClipmap MACRO surface receiver"||
                     std::string_view(d.label)=="GeometryClipmap MACRO material receiver"))macroReceiverShaderIds.insert(next);
        shaders.insert(next);return {next++};
    }
    void destroyShader(ShaderHandle h)override{shaders.erase(h.id);grainShaderIds.erase(h.id);receiverShaderIds.erase(h.id);macroReceiverShaderIds.erase(h.id);}
    PipelineHandle createPipeline(const PipelineDesc& d)override{
        require(shaders.contains(d.shader.id)&&d.indexType==IndexType::UInt32&&
                ((d.stride==8&&d.attrCount==1)||(d.stride==24&&d.attrCount==2))&&
                d.depthTest&&d.depthWrite,"pipeline layout");
        if(grainShaderIds.contains(d.shader.id))grainPipelineIds.insert(next);
        if(receiverShaderIds.contains(d.shader.id)){require(d.colorFormat==PixelFormat::RGBA16F,"linear receiver format");receiverPipelineIds.insert(next);}
        if(macroReceiverShaderIds.contains(d.shader.id)){require(d.colorFormat==PixelFormat::RGBA16F,"linear displaced receiver format");macroReceiverPipelineIds.insert(next);}
        pipelines.insert(next);return {next++};
    }
    void destroyPipeline(PipelineHandle h)override{pipelines.erase(h.id);grainPipelineIds.erase(h.id);receiverPipelineIds.erase(h.id);macroReceiverPipelineIds.erase(h.id);}
    PipelineColorWarmStatus warmPipelineColorStatus(PipelineHandle h,PixelFormat format)override{
        if((pendingGrainWarm&&grainPipelineIds.contains(h.id))||(pendingReceiverWarm&&receiverPipelineIds.contains(h.id))||
           (pendingMacroReceiverWarm&&macroReceiverPipelineIds.contains(h.id)))return PipelineColorWarmStatus::Pending;
        return Device::warmPipelineColorStatus(h,format);
    }
    void beginFrame(int,int)override{}
    void endFrame()override{fence=0;}
    void beginPass(const PassDesc&)override{pass=true;}
    bool supportsRenderTargetPasses()const override{return true;}
    bool beginRenderTargets(const RenderTargetPassDesc& desc)override{
        if(pass||!validateRenderTargetPassDesc(desc)||desc.colorCount!=1||!desc.depth.texture.valid()||
           !textures.contains(desc.colors[0].texture.id)||!textures.contains(desc.depth.texture.id))return false;
        const auto& color=textures.at(desc.colors[0].texture.id);
        const auto& depth=textures.at(desc.depth.texture.id);
        require(color.format==PixelFormat::RGBA8&&depth.format==PixelFormat::Depth&&
                color.sampleCount==1&&depth.sampleCount==1,"linear depth-tested feedback target");
        pass=true;++feedbackTargets;return true;
    }
    bool readTextureAsync(TextureHandle h,TextureReadbackDesc,TextureReadFn cb)override{
        if(pass||pendingFeedback||!textures.contains(h.id)||!cb)return false;
        pendingFeedback=std::move(cb);return true;
    }
    void completeFeedback(VirtualPageKey key){
        require(bool(pendingFeedback),"accepted async feedback");
        TextureReadbackResult image;image.width=image.height=8;image.format=PixelFormat::RGBA8;
        const uint32_t word=encodeVirtualTextureFeedback(key);
        for(int p=0;p<64;++p)for(int b=0;b<4;++b)image.pixels.push_back(uint8_t(word>>(8*b)));
        auto cb=std::move(pendingFeedback);pendingFeedback={};cb(std::move(image));
    }
    void endPass()override{pass=false;}
    void setViewport(const Rect&)override{}
    void setScissor(const Rect&)override{}
    void setPipeline(PipelineHandle h)override{require(pass&&pipelines.contains(h.id),"live pipeline");boundPipeline=h;}
    bool setPipelineChecked(PipelineHandle h)override{
        if(refuseCheckedPipeline||!pass||!pipelines.contains(h.id))return false;
        setPipeline(h);return true;
    }
    void setVertexBuffer(BufferHandle h,size_t)override{require(pass&&buffers.contains(h.id),"live vertex buffer");}
    void setIndexBuffer(BufferHandle h,size_t)override{require(pass&&buffers.contains(h.id),"live index buffer");}
    void setTexture(int slot,TextureHandle h)override{
        require(pass&&slot>=0&&slot<int(boundTextures.size())&&textures.contains(h.id),"live draw texture");
        boundTextures[size_t(slot)]=h;
    }
    void setUniforms(int slot,const void* bytes,size_t size)override{
        require(pass,"uniform in pass");
        if(slot==2){require(size==sizeof materialUniforms,"material U2 ABI");std::memcpy(&materialUniforms,bytes,size);++materialUniformWrites;}
        else if(slot==3){require(size==sizeof virtualUniforms,"VT U3 ABI");std::memcpy(&virtualUniforms,bytes,size);}
        else if(slot==4){require(size==sizeof farUniforms,"far control U4 ABI");std::memcpy(&farUniforms,bytes,size);}
        else if(slot==5){require(size==sizeof macroUniforms,"terrain MACRO U5 ABI");std::memcpy(&macroUniforms,bytes,size);++macroUniformWrites;}
        else if(slot==6&&size==sizeof localLightUniforms){std::memcpy(&localLightUniforms,bytes,size);++localLightUniformWrites;}
        else if(slot==6){require(size==sizeof grainUniforms,"terrain MACRO grain U6 ABI");std::memcpy(&grainUniforms,bytes,size);++grainUniformWrites;}
        else if(slot==7){require(size==sizeof tileUniforms,"terrain MACRO replay U7 ABI");std::memcpy(&tileUniforms,bytes,size);}
        else {require(slot==0&&size==sizeof current,"uniform ABI");std::memcpy(&current,bytes,size);}
    }
    void draw(uint32_t,uint32_t)override{throw std::runtime_error("unexpected nonindexed draw");}
    void drawIndexed(uint32_t count,uint32_t first,int32_t base,uint32_t instances)override{
        require(pass&&count&&count%3==0&&first%3==0&&!base&&instances==1,"indexed draw");
        draws.push_back(current);drawRanges.emplace_back(first,count);++drawsCount;
    }
    bool drawIndexedChecked(uint32_t count,uint32_t first,int32_t base,uint32_t instances,bool canonical)override{
        if(refuseCheckedDraw||!pass||canonical||!boundPipeline.valid()||!pipelines.contains(boundPipeline.id))return false;
        drawIndexed(count,first,base,instances);return true;
    }
};
struct Fixture {
    MockDevice d;
    GeometryClipmapGpuRenderer owner{{4,3,50},2};
    ~Fixture(){d.pass=false;d.fence=0;d.completed=UINT64_MAX;(void)owner.shutdown(d);}
};

std::array<float,16> identity(){return {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};}

void testDrawUniforms(){
    const GeometryClipmapSettings s{4,5,73};
    const auto p=planGeometryClipmap(s,-93001,12663);
    const GeometryClipmapRenderOriginCm origin{-93000,100,12600};
    for(uint32_t i=0;i<p.count;++i){
        auto u=makeGeometryClipmapDrawUniforms(p,i,identity(),origin);
        require(u.level[0]==p.levels[i].originXcm-origin.x&&u.level[1]==p.levels[i].originZcm-origin.z&&
                u.level[2]==p.levels[i].spacingCm&&u.level[3]==int32_t(i),"integer rebasing");
        require(u.atlas[3]==(i+1<p.count?2.f:0.f),"morph parent presence");
        if(i+1<p.count){
            const auto v=makeGeometryClipmapDrawUniforms(p,i+1,identity(),origin);
            require(u.level[0]==v.level[0]+int32_t(u.parent[0])*u.level[2]&&
                    u.level[1]==v.level[1]+int32_t(u.parent[1])*u.level[2],"shared integer world point");
        }
    }
    require(geometryClipmapCoarseHeight(0,10,40,20,0.5f,0.5f)==20.f,"triangular diagonal interpolation");
    require(geometryClipmapCoarseHeight(0,10,40,20,0.5f,0)==5.f,"coarse edge interpolation");
    require(geometryClipmapMorphWeight(0,8,17,2)==1.f&&
            geometryClipmapMorphWeight(1,8,17,2)==0.5f&&
            geometryClipmapMorphWeight(2,8,17,2)==0.f&&
            geometryClipmapMorphWeight(3,8,17,2)==0.f,"spatial morph and inner ring protection");
}

void testGpuOwner(){
    Fixture f;
    auto& d=f.d;auto& r=f.owner;
    GeometryClipmapHeightPages pages([](int64_t x,int64_t z){return int32_t(x/10+z/10);},64);
    pages.advance({1,1});
    auto aPlan=planGeometryClipmap(r.settings(),0,0);
    auto bPlan=planGeometryClipmap(r.settings(),100,0);
    auto cPlan=planGeometryClipmap(r.settings(),200,0);
    require(!r.initialize(d),"no frame fence");
    d.fence=1;
    require(r.initialize(d)&&d.bufferCreates==6,"one immutable lattice and five index buffers");
    auto a=r.prepare(d,pages,1,aPlan);
    require(a&&r.owns(a)&&d.writes==3&&d.textures.size()==1,"initial atlas");
    auto repeated=r.prepare(d,pages,1,aPlan,0);
    require(repeated==a&&d.writes==3,"unchanged observer shares existing lease");
    d.beginPass({});
    require(r.draw(d,a,identity(),{},GeometryClipmapGpuPass::Colour),"main draw");
    require(r.draw(d,a,identity(),{},GeometryClipmapGpuPass::DepthOnly),"depth draw");
    d.endPass();
    require(d.draws.size()==6&&r.stats().drawCalls==6,"one draw per ring per pass");
    for(size_t i=0;i<3;++i)
        require(std::memcmp(&d.draws[i],&d.draws[i+3],sizeof(GeometryClipmapDrawUniforms))==0,"identical main and depth uniforms");
    require(r.blockTemplates()!=nullptr,"immutable block metadata");
    GeometryClipmapMaskedPlan mask;
    mask.window=a->window;mask.coverageVersion=1;mask.tileSpanCm=400;
    mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed.push_back({0,0});
    mask.blocks={{0,1,0,0},{0,2,0,0},{0,4,0,0}};
    mask.morphCells=2.f;
    auto broad=identity();broad[0]=broad[5]=0.01f;broad[10]=0;broad[14]=0.5f;
    const auto& mesh=*r.blockTemplates();
    const auto blocks=mesh.blocks(aPlan.levels[0].topology);
    const auto first=blocks[1].firstIndex;
    const auto count=blocks[2].firstIndex+blocks[2].indexCount-first;
    const auto oldDraws=d.drawRanges.size();
    d.beginPass({});
    require(r.drawMasked(d,a,mask,broad,{}),"masked opaque draw");
    require(r.drawMasked(d,a,mask,broad,{},GeometryClipmapGpuPass::DepthOnly),"masked depth draw");
    require(d.drawRanges.size()==oldDraws+4&&
            d.drawRanges[oldDraws]==std::pair{first,count}&&
            d.drawRanges[oldDraws+1]==std::pair{blocks[4].firstIndex,blocks[4].indexCount}&&
            d.drawRanges[oldDraws+2]==d.drawRanges[oldDraws]&&
            d.drawRanges[oldDraws+3]==d.drawRanges[oldDraws+1],"matching immutable masked ranges");
    require(d.draws[oldDraws].atlas[3]==2.f&&d.draws[oldDraws].mask[0]==400,
            "masked morph uses pinned tile phase");
    const auto previousDraws=d.drawRanges.size();
    broad[12]=5;
    require(r.drawMasked(d,a,mask,broad,{})&&d.drawRanges.size()==previousDraws,
            "offscreen masked blocks omitted");
    require(r.stats().blocksOmitted>=3&&d.bufferCreates==6&&d.writes==3,
            "mask and culling do not update geometry or atlas");
    auto duplicate=mask;duplicate.blocks.insert(duplicate.blocks.begin(),duplicate.blocks.front());
    require(!r.drawMasked(d,a,duplicate,broad,{}),"duplicate block rejected");
    d.endPass();
    auto b=r.prepare(d,pages,2,bPlan);
    require(b&&d.textures.size()==2,"independent camera atlas");
    require(!r.prepare(d,pages,3,cPlan),"bounded pool defers rather than overwrite");
    a.reset();repeated.reset();
    d.fence=2;d.completed=0;
    require(!r.prepare(d,pages,1,cPlan),"GPU in flight protects released lease");
    d.completed=1;
    auto c=r.prepare(d,pages,1,cPlan);
    require(c&&r.owns(c)&&r.owns(b)&&d.bufferCreates==6,"safe scrolling atlas reuse");
    require(d.idleWaits==0,"no implicit idle waits");
    c.reset();d.completed=2;d.fence=3;
    d.failNext=true;
    auto failed=r.prepare(d,pages,1,aPlan);
    require(!failed&&r.owns(b),"failed partial transfer cannot publish or affect other camera");
    d.completed=3;d.fence=4;
    auto recovered=r.prepare(d,pages,1,aPlan);
    require(recovered&&r.owns(recovered),"full recovery after failed upload");
    recovered.reset();d.fence=0;d.completed=4;
    require(!r.shutdown(d),"captured view blocks shutdown even after GPU completion");
    b.reset();
    require(r.shutdown(d)&&d.buffers.empty()&&d.textures.empty()&&d.pipelines.empty()&&d.shaders.empty(),"complete explicit release");
    require(d.acquireGpuAllocationBudget()->stats().charged()==0&&d.idleWaits==0,"allocation budget released");
}

void testTransitionGpuOwner(){
    Fixture f;
    auto& d=f.d;auto& r=f.owner;
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 25;},64);
    pages.advance({1,1});
    d.fence=1;
    require(r.initialize(d),"transition fixture initialize");
    auto view=r.prepare(d,pages,1,planGeometryClipmap(r.settings(),0,0));
    require(bool(view),"transition fixture view");
    auto makeMask=[&](float height) {
        GeometryClipmapMaskedPlan mask;
        mask.window=view->window;mask.coverageVersion=1;mask.tileSpanCm=400;
        mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed.push_back({0,0});
        mask.transition.vertices={geometryClipmapTransitionVertex({0,0,height}),
            geometryClipmapTransitionVertex({0,100,height}),
            geometryClipmapTransitionVertex({100,0,height})};
        mask.transition.indices={0,1,2};
        mask.transitionBlocks=1;mask.clipmapTriangles=1;mask.clipmapDrawCalls=1;
        return std::make_shared<const GeometryClipmapMaskedPlan>(std::move(mask));
    };
    auto a=makeMask(0.25f);
    d.beginPass({});
    require(!r.drawMasked(d,view,*a,identity(),{})&&d.draws.empty(),"no draw before complete transition upload");
    require(!r.prepareMasked(view,a),"no transition allocation inside pass");
    d.endPass();
    require(r.prepareMasked(view,a)&&d.bufferCreates==8&&r.stats().transitionUploads==1,
            "immutable seam VB/IB publication");
    require(r.prepareMasked(view,a)&&d.bufferCreates==8,"same transition lease reuses buffers");
    d.beginPass({});
    require(r.drawMasked(d,view,*a,identity(),{-100,0,100}),"transition color draw");
    require(r.drawMasked(d,view,*a,identity(),{-100,0,100},GeometryClipmapGpuPass::DepthOnly),
            "transition depth draw");
    d.endPass();
    require(d.drawRanges.size()==2&&d.drawRanges[0]==std::pair{0u,3u}&&d.drawRanges[1]==d.drawRanges[0]&&
            d.draws[0].level[0]==-100&&d.draws[0].level[1]==100&&
            std::memcmp(&d.draws[0],&d.draws[1],sizeof(GeometryClipmapDrawUniforms))==0,
            "same transition geometry and integer origin in both passes");
    auto b=makeMask(0.5f),c=makeMask(0.75f);
    require(r.prepareMasked(view,b)&&d.bufferCreates==10,"second immutable transition slot");
    require(!r.prepareMasked(view,c),"CPU leases protect bounded transition slots");
    a.reset();d.fence=2;d.completed=0;
    require(!r.prepareMasked(view,c),"in-flight GPU fence protects released transition slot");
    d.completed=1;
    require(r.prepareMasked(view,c)&&d.bufferCreates==12,"completed slot may be replaced");
    c.reset();d.fence=3;d.completed=2;
    auto failed=makeMask(1.f);d.failBufferAt=d.bufferCreates+2;
    require(!r.prepareMasked(view,failed),"partial transition buffer allocation rejected");
    d.beginPass({});
    const auto count=d.draws.size();
    require(!r.drawMasked(d,view,*failed,identity(),{})&&d.draws.size()==count,
            "failed allocation cannot expose partial terrain");
    d.endPass();
    d.fence=4;d.completed=3;
    require(r.prepareMasked(view,failed),"partial allocation safely reclaimed after fence");
    failed.reset();view.reset();
    d.fence=0;d.completed=4;
    require(!r.shutdown(d),"transition capture lease blocks shutdown");
    b.reset();
    require(r.shutdown(d)&&d.buffers.empty()&&d.textures.empty()&&d.pipelines.empty()&&d.shaders.empty(),
            "all transition allocations released after fence and lease");
    require(d.acquireGpuAllocationBudget()->stats().charged()==0&&d.idleWaits==0,
            "transition budget released without idle waits");
}

struct PbrFixture {
    Fixture geometry;
    std::shared_ptr<TerrainControlAtlasPool> atlas=std::make_shared<TerrainControlAtlasPool>(8,2);
    std::shared_ptr<TerrainControlPhasePool> phase=std::make_shared<TerrainControlPhasePool>(2);
    std::shared_ptr<TerrainControlFarPool> far=std::make_shared<TerrainControlFarPool>(3,2);
    ~PbrFixture(){
        auto& d=geometry.d;d.pass=false;d.fence=0;d.completed=UINT64_MAX;
        (void)atlas->shutdown(d);(void)phase->shutdown(d);(void)far->shutdown(d);
    }
};
void testStableHeightFeedbackSchedule(){
    // Every nonempty domain subset retains every active original
    // overlay / detile / mip selection exactly once per cycle.
    for(uint32_t mask=0;mask<8;++mask){
        TerrainControlVirtualUniforms u;
        for(auto& row:u.layers)row={-1,-1,-1,0};
        for(uint32_t c=0;c<3;++c)if(mask&(1u<<c))u.layers[31][c]=15;
        require(terrainControlVirtualActiveChannels(u)==mask,"active channel mask uses all 32 slots");
        for(uint32_t start=0;start<48;++start){
            const auto next=terrainControlFeedbackNextActiveSequence(start,mask);
            if(!mask){require(!next,"no capture when all channels direct");continue;}
            uint32_t expected=start;
            while(!(mask&(1u<<(expected%3))))expected=(expected+1)%48;
            require(next&&*next==expected,"nearest active feedback selection");
        }
        if(!mask)continue;
        std::set<uint32_t> seen;
        uint32_t cursor=0,count=0;
        for(uint32_t c=0;c<3;++c)if(mask&(1u<<c))count+=16;
        for(uint32_t i=0;i<count;++i){
            const auto next=terrainControlFeedbackNextActiveSequence(cursor,mask);
            require(next&&seen.insert(*next).second,"active feedback selection exactly once");
            cursor=(*next+1)%48;
        }
        require(seen.size()==count&&terrainControlFeedbackNextActiveSequence(cursor,mask)==
                terrainControlFeedbackNextActiveSequence(0,mask),"canonical active cycle wraps");
    }
}
void testStaticSurfaceHistory(){
    auto a=std::make_shared<int>(1),b=std::make_shared<int>(2),c=std::make_shared<int>(3);
    StaticSurfaceHistoryKey key;key.generations={a,b,c};key.words={1,2,3};
    StaticSurfaceHistoryFrame frame;StaticSurfaceHistoryState first,other;
    require(frame.complete()&&!first.accept(frame.keys(),true),"empty scene no reset");
    require(frame.add(key)==0&&!frame.add(key)&&!frame.complete(),"registered but not encoded");
    frame.encoded(0,true);
    require(frame.complete()&&first.accept(frame.keys(),true)&&
            !first.accept(frame.keys(),true)&&other.accept(frame.keys(),true),"first/view-specific seed and reuse");
    require(a.use_count()==1&&b.use_count()==1&&c.use_count()==1,"history retains only weak generations");
    frame.encoded(0,true);
    require(!frame.complete()&&first.accept(frame.keys(),false),"duplicate actual encoding poisons history");
    frame.clear();
    auto changed=key;changed.words[1]^=1;
    require(frame.add(changed)==0,"changed exact key");frame.encoded(0,true);
    require(first.accept(frame.keys(),frame.complete())&&!first.accept(frame.keys(),true)&&
            other.accept(frame.keys(),true),"independent prior generations");
    frame.clear();
    require(first.accept(frame.keys(),true)&&!first.accept(frame.keys(),true),"departure invalidates exactly once");
    auto tooLarge=key;tooLarge.words.resize(kStaticSurfaceHistoryMaxWords+1);
    require(!frame.add(std::move(tooLarge)),"CPU history budget");
    a.reset();require(!frame.add(key)&&other.accept({},true),"expired source refuses admission");
}
void testCheckedSurfaceReceiverFrame(){
    const CheckedSurfaceReceiverPlan plan{101,42};
    for(uint32_t order=0;order<27;++order)for(uint32_t ok=0;ok<8;++ok){
        CheckedSurfaceReceiverFrame f;
        require(f.begin(plan)&&!f.begin(plan),"one checked receiver group per scene");
        uint32_t sequence=order,seen=0;bool valid=true;
        for(uint32_t i=0;i<3;++i){
            const auto bit=uint8_t(1u<<(sequence%3));sequence/=3;
            const bool success=bool(ok&(1u<<i));
            valid=valid&&success&&!(seen&bit);seen|=bit;
            f.encoded(static_cast<CheckedSurfacePass>(bit),success);
        }
        require(f.complete()==(valid&&seen==7),"exact actual complete receiver group");
        f.clear();require(!f.complete()&&!f.plan().valid()&&!f.failed(),"receiver scene reset");
    }
    CheckedSurfaceReceiverFrame f;
    require(!f.begin({0,42})&&!f.begin({101,0})&&f.begin(plan),"explicit scene and revision");
    f.encoded(CheckedSurfacePass::Colour,true);
    require(!f.complete(),"missing receiver pass");
    f.encoded(static_cast<CheckedSurfacePass>(8),true);
    require(f.failed(),"invalid pass refuses");
    f.clear();
    require(f.begin({101,43}),"new view admits checked group");
    f.encoded(CheckedSurfacePass::Colour,true);
    f.invalidate(); // Additional ModelDraw member refused independently.
    f.encoded(CheckedSurfacePass::Material,true);
    f.encoded(CheckedSurfacePass::Surface,true);
    require(f.failed()&&!f.complete(),"terrain success cannot hide failed model member");
    f.clear();
    require(f.begin({102,44}),"new view clears model refusal");
    f.encoded(CheckedSurfacePass::Colour,true);
    f.encoded(CheckedSurfacePass::Material,true);
    f.encoded(CheckedSurfacePass::Surface,true);
    require(f.complete(),"all three passes complete");
    f.invalidate();
    require(f.failed()&&!f.complete(),"late model refusal invalidates completed terrain callbacks");
}
void testCheckedOccluderPublication(){
    CheckedSurfaceOccluderPublication guard;
    require(!guard.requiresChecked()&&guard.allowsOrdinaryPublication(1),"ordinary route unchanged");
    require(!guard.checkedPublished({0,1})&&guard.checkedPublished({101,42}),"explicit checked publication");
    require(guard.requiresChecked()&&guard.allowsChecked({101,42})&&
            !guard.allowsChecked({102,42})&&!guard.allowsChecked({101,43})&&
            !guard.allowsOrdinaryPublication(42)&&!guard.allowsOrdinaryPublication(41)&&
            guard.allowsOrdinaryPublication(43),"restricted exact view/revision");
    guard.leaveView();
    require(guard.requiresChecked()&&!guard.allowsChecked({101,42})&&
            !guard.checkedPublished({101,42}),"abandoned packet stays restricted");
    require(guard.checkedPublished({102,43})&&guard.allowsChecked({102,43}),"fresh checked publication");
    guard.leaveView();guard.ordinaryPublished();
    require(!guard.requiresChecked()&&guard.allowsOrdinaryPublication(43),"ordinary replacement restores route");
}

void testLumaOccluderPacket(){
    Fixture f;auto& d=f.d;auto& r=f.owner;
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 25;},64);
    pages.advance({1,1});d.fence=1;
    require(r.initialize(d),"Luma occluder owner");
    auto view=r.prepare(d,pages,1,planGeometryClipmap(r.settings(),0,0));
    require(bool(view),"Luma occluder view");
    GeometryClipmapMaskedPlan mask;
    mask.window=view->window;mask.coverageVersion=1;mask.tileSpanCm=400;
    mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed={{0,0}};
    mask.clipmapTriangles=2;
    for(const auto& v:std::array<GeometryClipmapSeamPoint,4>{{{0,0,0.25f},{400,0,0.25f},
            {400,400,0.25f},{0,400,0.25f}}})
        mask.transition.vertices.push_back(geometryClipmapTransitionVertex(v));
    mask.transition.indices={0,2,1,0,3,2};
    const GiGpuBvhTri oldGround{{0,2,0,0},{0,2,4,0},{4,2,0,0},{1,1,1,0}};
    const GiGpuBvhTri outside{{5,1,0,0},{5,1,1,0},{6,1,0,0},{1,1,1,0}};
    const GiGpuBvhTri object{{3,1,3,0},{3,1,4,0},{4,1,3,0},{1,1,1,0}};
    const std::array<GeometryClipmapLumaSceneCaster,3> casters{{
        {oldGround,GeometryClipmapTileKey{0,0}},
        {outside,GeometryClipmapTileKey{1,0}},{object,{}}}};
    GeometryClipmapLumaSceneCasters scene{casters,{},true};
    auto bvh=buildGeometryClipmapLumaOccluders(r,view,mask,pages,{},scene,4);
    require(bvh&&bvh->triangles.size()==4&&giValidateGpuBvh(*bvh).valid,
            "two seam triangles and both non-replaced casters");
    require(std::none_of(bvh->triangles.begin(),bvh->triangles.end(),
            [](const auto& t){return t.a.y==2.f;}),"old suppressed fallback caster removed");
    require(!buildGeometryClipmapLumaOccluders(r,view,mask,pages,{},scene,3),
            "whole scene budget refusal");
    scene.complete=false;
    require(!buildGeometryClipmapLumaOccluders(r,view,mask,pages,{},scene),"uncertified scene refused");
    scene.complete=true;scene.origin.x=1;
    require(!buildGeometryClipmapLumaOccluders(r,view,mask,pages,{},scene),"different scene rebase refused");
    scene.origin={};
    GeometryClipmapHeightPages other([](int64_t,int64_t){return 25;});
    other.advance({1,1});
    require(!buildGeometryClipmapLumaOccluders(r,view,mask,other,{},scene),"different source owner refused");
    pages.advance({1,2});
    require(!buildGeometryClipmapLumaOccluders(r,view,mask,pages,{},scene),"stale atlas refused");
    view.reset();d.fence=0;d.completed=1;
    require(r.shutdown(d),"Luma extraction did not retain GPU ownership");
}

void testBakedMorphOwner(){
    Fixture f;auto& d=f.d;auto& r=f.owner;
    GeometryClipmapHeightPages pages([](int64_t x,int64_t z){return int32_t((x*x+2*z*z)/500);},64);
    pages.advance({1,1});d.fence=1;
    require(r.initialize(d),"baked morph owner");
    const auto p=planGeometryClipmap(r.settings(),0,0);
    const GeometryClipmapBakedMorphSettings settings{2.f,400};
    auto plain=r.prepare(d,pages,1,p);
    require(bool(plain),"ordinary canonical view");
    GeometryClipmapMaskedPlan mask;
    mask.window=plain->window;mask.coverageVersion=1;mask.tileSpanCm=400;mask.morphCells=2.f;
    mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed={{0,0}};
    const auto& mesh=*r.blockTemplates();
    const auto& lev=p.levels[0];
    const auto blocks=mesh.blocks(lev.topology);
    for(uint32_t i=0;i<blocks.size();++i){
        const auto& b=blocks[i];
        if(lev.originXcm+b.minX*lev.spacingCm<0||lev.originXcm+b.maxX*lev.spacingCm>400||
           lev.originZcm+b.minZ*lev.spacingCm<0||lev.originZcm+b.maxZ*lev.spacingCm>400)continue;
        mask.blocks.push_back({0,i,0,10000});
        mask.clipmapTriangles+=b.indexCount/3;
    }
    require(mask.clipmapTriangles&&r.ownsMasked(plain,mask),"matching selected tile mask");
    auto zero=mask;zero.morphCells=0.f;
    require(r.prepareSelectedBakedMorph(plain,zero,0)==plain&&r.stats().bakedMorphUploads==0,
            "zero selected morph keeps canonical atlas");
    auto parentless=mask;
    parentless.blocks={{p.count-1,0,0,0}};
    require(r.prepareSelectedBakedMorph(plain,parentless,0)==plain,
            "last-level selected blocks have no parent morph");
    require(!r.prepareSelectedBakedMorph(plain,mask,kGeometryClipmapMaxHeightTexels+1),
            "invalid host upload cap refused");
    const auto canonicalWrites=d.writes;
    require(!r.prepareSelectedBakedMorph(plain,mask,1)&&d.writes==canonicalWrites&&r.owns(plain),
            "host full bake respects budget without touching ordinary atlas");
    d.beginPass({});
    require(!r.prepareSelectedBakedMorph(plain,mask),"host bake cannot run in an active pass");
    d.endPass();
    auto baked=r.prepareSelectedBakedMorph(plain,mask);
    require(baked&&baked->bakedMorph&&baked!=plain&&r.stats().bakedMorphUploads==1,
            "actual selected mask upgrades to distinct baked publication");
    const auto& atlas=*baked->bakedMorph;
    require(d.heightPayloads.size()==2&&std::any_of(d.heightPayloads.begin(),d.heightPayloads.end(),
        [&](const auto& a){return a.second==atlas.metres;}),"exact retained uploaded R32F payload");
    require(std::any_of(d.heightPayloads.begin(),d.heightPayloads.end(),
        [&](const auto& a){return a.second!=atlas.metres;}),"nonconstant morph changes actual atlas");
    const auto writes=d.writes;
    require(r.prepare(d,pages,1,p,0,{},settings)==baked&&d.writes==writes,"same bake reuses upload");
    require(r.prepareSelectedBakedMorph(plain,mask,0)==baked&&
            r.prepareSelectedBakedMorph(baked,mask,0)==baked&&d.writes==writes&&
            r.stats().bakedMorphUploads==1,"host cache-only reuses exact bake");
    auto wrong=mask;wrong.morphCells=1.f;
    require(!r.ownsMasked(baked,wrong)&&!r.prepareSelectedBakedMorph(baked,wrong),
            "wrong morph width refused, no implicit rebake from mismatched receipt");
    wrong=mask;wrong.tileSpanCm=800;
    require(!r.ownsMasked(baked,wrong),"wrong pin span refused");
    const auto shared=std::make_shared<const GeometryClipmapMaskedPlan>(mask);
    require(r.prepareMasked(baked,shared),"actual masked preflight");
    const auto broad=std::array<float,16>{.01f,0,0,0,0,.001f,0,0,0,0,0,0,0,0,.5f,1};
    d.beginPass({});
    require(!r.draw(d,baked,broad,{}),"unmasked baked draw refused");
    require(r.drawMasked(d,baked,mask,broad,{})&&
        r.drawMasked(d,baked,mask,broad,{},GeometryClipmapGpuPass::DepthOnly),"both actual masked passes");
    d.endPass();
    require(!d.draws.empty()&&std::all_of(d.draws.begin(),d.draws.end(),
        [](const auto& u){return u.atlas[3]==0.f;})&&r.stats().bakedMorphDraws==d.draws.size(),
            "GPU never morphs baked height a second time; count only encoded draws");
    const GeometryClipmapLumaSceneCasters scene{{},{},true};
    const auto packed=collectGeometryClipmapLumaOccluders(r,baked,mask,pages,{},scene);
    require(packed&&packed->size()==mask.clipmapTriangles,"nonconstant baked terrain admitted to checked caster collector");
    size_t cursor=0;
    const auto stats=visitGeometryClipmapSurfaceTriangles(r,pages,baked,shared,2.f,{262144},
        [&](const GeometryClipmapSurfaceTriangle& tri){
            require(cursor<packed->size(),"one caster per selected triangle");
            const auto& bvhTri=(*packed)[cursor++];
            const std::array<float,3> y{bvhTri.a.y,bvhTri.b.y,bvhTri.c.y};
            for(size_t k=0;k<3;++k){
                const auto& v=tri.vertices[k];
                require(y[k]==geometryClipmapBakedMorphHeight(atlas,tri.level,v.worldXcm,v.worldZcm)&&
                    y[k]==v.heightMetres,"Luma and surface visitor read same atlas heights");
            }
            return true;
        });
    require(stats.complete&&!stats.heightReferenceOnly&&cursor==packed->size(),"exact height source without reference opt-in");
    pages.advance({1,2});
    require(!collectGeometryClipmapLumaOccluders(r,baked,mask,pages,{},scene)&&
            !r.prepareSelectedBakedMorph(plain,mask)&&!r.prepareSelectedBakedMorph(baked,mask),
            "stale bake and stale host input refused");
    // Keep the other slot leased: force a mode switch in the same slot,
    // never scroll canonical heights over a previously morphed atlas.
    const auto bakedBytes=atlas.metres;
    baked.reset();d.completed=1;d.fence=2;
    const auto canonical=prepareGeometryClipmapHeights(pages,p);
    require(bool(canonical),"new canonical reference");
    const auto oldWrites=d.writes;
    d.failNext=true;
    require(!r.prepare(d,pages,2,p)&&r.owns(plain),"failed bake-to-canonical transfer isolated");
    d.completed=2;d.fence=3;
    auto restored=r.prepare(d,pages,2,p);
    require(restored&&!restored->bakedMorph&&d.writes==oldWrites+1+p.count,
            "mode switch and failed transfer require full refresh");
    require(std::none_of(d.heightPayloads.begin(),d.heightPayloads.end(),
        [&](const auto& a){return a.second==bakedBytes;})&&
        std::all_of(d.heightPayloads.begin(),d.heightPayloads.end(),
        [&](const auto& a){return a.second==canonical->metres;}),
        "no baked texels survive ordinary refresh");
    restored.reset();plain.reset();d.fence=0;d.completed=3;
    require(r.shutdown(d),"baked atlas lifetime released");
}

void testLocalLightingSources(){
    std::set<size_t> keys;
    for(bool seam:{false,true})for(bool vt:{false,true})for(bool far:{false,true})for(bool appearance:{false,true}){
        const auto key=geometryClipmapLocalLightKey(seam,vt,far,appearance);
        const auto slot=geometryClipmapLocalLightTextureSlot(vt,far);
        require(key<16&&keys.insert(key).second&&slot==(vt?13:7)+(far?1:0),"unique local lighting key and slot");
        auto ordinary=appearance?shaders::geometryClipmapMacroShaderSource(seam,vt,far):
            far?shaders::geometryClipmapFarControlShaderSource(seam,vt,false):
            vt?shaders::geometryClipmapVirtualShaderSource(seam,false):shaders::geometryClipmapPbrShaderSource(seam);
        auto lit=shaders::geometryClipmapLocalLightShaderSource(seam,vt,far,appearance);
        const auto gl=lit.fragment.find("dynLight(v_position,normal,V,localRough");
        const auto metal=lit.metal.find("dynLight(terrainLights,terrainLightMap,terrainLightSampler,in.world");
        require(lit.vertex==ordinary.vertex&&lit.fragment.find("uniform U6 { vec4 l_map")!=std::string::npos&&
                lit.fragment.find("sampler2D tex"+std::to_string(slot)+";")!=std::string::npos&&
                lit.metal.find("terrainLights [[buffer(7)]]")!=std::string::npos&&
                lit.metal.find("terrainLightMap [[texture("+std::to_string(slot)+")]]")!=std::string::npos&&
                gl!=std::string::npos&&metal!=std::string::npos&&
                gl<lit.fragment.find("vec3 col=terrainDielectricPbr(")&&
                metal<lit.metal.find("float3 col=terrainDielectricPbr(")&&
                lit.fragment.find("col+=max(s.base,vec3(0.0))*localDiffuse")<lit.fragment.find("col=mix(col,rtsDecodeScene(u_fog.rgb)")&&
                lit.metal.find("col+=max(s.base,float3(0.0))*localDiffuse")<lit.metal.find("col=mix(col,rtsDecodeScene(f.fog.rgb)"),
                "canonical local lights before fog, unchanged vertex route");
        require(lit.fragment.find("gl_FragDepth")==std::string::npos&&lit.metal.find("[[depth(any)]]")==std::string::npos,
                "local lights do not advertise analytical depth");
    }
    require(keys.size()==16,"all local shader routes");
}
void testReceiverSources(){
    std::set<size_t> keys;
    for(bool surface:{false,true})for(bool seam:{false,true})for(bool vt:{false,true})
        for(bool far:{false,true})for(bool appearance:{false,true}){
            const auto key=geometryClipmapReceiverIndex(surface,seam,vt,far,appearance);
            require(key<32&&keys.insert(key).second,"receiver pipeline key unique");
            const auto ordinary=appearance?shaders::geometryClipmapMacroShaderSource(seam,vt,far):
                far?shaders::geometryClipmapFarControlShaderSource(seam,vt,false):
                vt?shaders::geometryClipmapVirtualShaderSource(seam,false):shaders::geometryClipmapPbrShaderSource(seam);
            const auto src=shaders::geometryClipmapReceiverShaderSource(surface,seam,vt,far,appearance);
            const auto g=ordinary.fragment.find("    vec3 L=terrainControlSafeNormal(u_sunDir.xyz)");
            const auto m=ordinary.metal.find("    float3 L=terrainControlSafeNormal(f.sunDir.xyz)");
            require(g!=std::string::npos&&m!=std::string::npos&&src.vertex==ordinary.vertex&&
                src.fragment.substr(0,g)==ordinary.fragment.substr(0,g)&&src.metal.substr(0,m)==ordinary.metal.substr(0,m),
                "receiver retains exact vertex and material/normal prefix");
            require(src.fragment.find(surface?"o_colour=vec4(normal,clamp(s.roughness,0.045,1.0));":
                "o_colour=vec4(max(s.base,vec3(0.0)),0.0);")!=std::string::npos&&
                src.metal.find(surface?"return float4(normal,clamp(s.roughness,0.045,1.0));":
                "return float4(max(s.base,float3(0.0)),0.0);")!=std::string::npos,
                "receiver ABI uses signed normal or dielectric linear base");
        }
    require(keys.size()==32&&!validGeometryClipmapReceivers(0)&&!validGeometryClipmapReceivers(4)&&
        validGeometryClipmapReceivers(1)&&validGeometryClipmapReceivers(2)&&validGeometryClipmapReceivers(3),"receiver mask");
}
void testMacroReceiverSources(){
    std::set<size_t> keys;
    for(bool surface:{false,true})for(bool seam:{false,true})for(bool relief:{false,true}){
        const auto key=geometryClipmapMacroReceiverIndex(surface,seam,relief);
        require(key<8&&keys.insert(key).second,"displaced receiver pipeline key unique");
        const auto main=shaders::geometryClipmapMacroDetailShaderSource(seam,false,false,
            macro::TileModelPass::None,relief,false);
        auto receiver=shaders::geometryClipmapMacroReceiverShaderSource(surface,seam,relief);
        require(receiver.vertex==main.vertex&&
                receiver.fragment.find("gl_FragDepth=macroTerrainDepth;")!=std::string::npos&&
                receiver.metal.find("float depth [[depth(any)]]")!=std::string::npos&&
                receiver.metal.find("o.depth=macroTerrainDepth; return o;")!=std::string::npos,
                "same displaced fragment depth and geometry as main");
        // Undo ONLY the output substitution. Everything else, including
        // pigment and the sampled normal, must match exactly.
        shaders::terrainVirtualReplace(receiver.fragment,
            surface?"o_colour=vec4(normal,clamp(s.roughness,0.045,1.0));":
                    "o_colour=vec4(max(s.base,vec3(0.0)),0.0);",
            "o_colour=vec4(rtsEncodeScene(rtsToneScene(col,u_skyColor.w>0.5)),1.0);");
        shaders::terrainVirtualReplace(receiver.metal,
            surface?"o.color=float4(normal,clamp(s.roughness,0.045,1.0));":
                    "o.color=float4(max(s.base,float3(0.0)),0.0);",
            "o.color=float4(rtsEncodeScene(rtsToneScene(col,f.skyColor.w>0.5)),1.0);");
        require(receiver.fragment==main.fragment&&receiver.metal==main.metal,
                "displaced receiver must be byte-identical outside final output");
    }
    require(keys.size()==8,"all displaced receiver permutations");
}
void testTerrainAppearanceChartTransport(){
    using namespace aiverse::render;
    for(unsigned pattern=0;pattern<=6;++pattern){
        macro::AppearanceGpuParams profile{};
        profile.keys[1]=24u|(pattern<<8u);
        profile.metric[2]=.03125f;profile.metric[3]=.0000001f;
        const int64_t x=-987654321,z=678123456;
        const auto first=terrainAppearanceOrigins(x,z,profile);
        const auto second=terrainAppearanceOrigins(x+37,z-16,profile);
        const auto axes=macro::appearanceAxisScale(macro::AppearancePattern(pattern));
        for(unsigned root=0;root<4;++root){
            double du=.37*axes.u,dv=-.16*axes.v;
            float scale=profile.metric[2];
            if(pattern>=5&&root==3)scale=std::max(std::ldexp(scale,-23),profile.metric[3]*32.f);
            if(pattern>=5&&(root==1||root==2)){
                const double a=root==1?.8:.28,b=root==1?.6:-.96;
                const double rotated=a*du+b*dv;dv=-b*du+a*dv;du=rotated;
            }
            for(unsigned axis=0;axis<2;++axis){
                const auto& a=first[root];const auto& b=second[root];
                const uint32_t whole=b[axis]-a[axis];
                const double fraction=(double(b[axis+2])-double(a[axis+2]))/4294967296.;
                const double offset=double(std::bit_cast<int32_t>(whole))+fraction;
                require(std::abs(offset-(axis?dv:du)/scale)<1.e-8,
                        "large-world pigment cell and fraction persist across centimetre origin shifts");
                require(std::ldexp(std::abs(offset-(axis?dv:du)/scale),23)<.004,
                        "finest displayed octave stays within a fraction of a pigment cell");
            }
        }
    }
}

void testPbrOwner(){
    using namespace aiverse::terrain;
    TerrainMaterialPalette palette;
    palette[0]=TerrainMaterialSlot{"terrain-pbr/soil",100};
    palette[17]=TerrainMaterialSlot{"terrain-pbr/rock",37};
    const auto word=packTerrainControl({0,17,100,7,5,false});
    TerrainControlMap control(100,palette,word);
    PbrFixture f;auto& d=f.geometry.d;auto& r=f.geometry.owner;
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 25;},64);
    pages.advance({1,1});
    d.fence=1;
    require(r.initialize(d),"PBR geometry initialization");
    auto view=r.prepare(d,pages,1,planGeometryClipmap(r.settings(),-1,-1));
    auto atlas=f.atlas->prepare(d,control,1,-1,-1);
    require(view&&atlas,"height and control atlases");
    auto assets=std::make_shared<TerrainControlPbrAssets>();
    TextureDesc desc{};desc.width=desc.height=8;desc.dimension=TextureDimension::Texture2DArray;
    desc.arrayLayers=2;desc.mipLevels=4;desc.repeat=true;desc.format=PixelFormat::RGBA8_sRGB;
    assets->arrays.baseAo=d.createTexture(desc);
    desc.format=PixelFormat::RGBA8;assets->arrays.normalRoughness=d.createTexture(desc);
    desc.format=PixelFormat::R8;assets->arrays.height=d.createTexture(desc);
    assets->resolved={{"terrain-pbr/soil",{0,0,0}},{"terrain-pbr/rock",{1,1,1}}};
    assets->retain=std::make_shared<int>(1);
    bool allowPin=true;uint64_t lastAssetFence=0;
    assets->markUsed=[&](Device& device,uint64_t fence){
        if(!allowPin||&device!=&d||fence!=d.gpuSubmissionFence())return false;
        lastAssetFence=std::max(lastAssetFence,fence);return true;
    };
    const GeometryClipmapRenderOriginCm origin{-51,0,-103};
    require(!prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,origin),"sampler ownership certificate required");
    assets->repeatSamplingCertified=true;
    auto material=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,origin);
    require(material&&material->uniforms.origin==std::array<int32_t,4>{-1,-2,49,97}&&
            material->uniforms.flags[0]==word&&material->uniforms.palette[17][0]==1.f,
            "exact negative-origin phase and stable material binding");
    auto second=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,origin);
    require(second&&second->phase==material->phase,"unchanged phase atlas reused");
    allowPin=false;
    require(!r.preparePbr(view,material,origin),"asset fence preflight rejects");
    allowPin=true;
    require(!r.preparePbr(view,material,{0,0,0}),"foreign render origin rejected");
    require(r.preparePbr(view,material,origin,true)&&lastAssetFence==1,"both PBR variants preflight");

    GeometryClipmapMaskedPlan mask;mask.window=view->window;mask.coverageVersion=1;mask.tileSpanCm=400;
    mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed.push_back({0,0});
    mask.blocks={{0,0,25,25}};
    mask.transition.vertices={geometryClipmapTransitionVertex({0,0,0.25f}),
        geometryClipmapTransitionVertex({0,100,0.25f}),geometryClipmapTransitionVertex({100,0,0.25f})};
    mask.transition.indices={0,1,2};
    auto sharedMask=std::make_shared<const GeometryClipmapMaskedPlan>(std::move(mask));
    require(r.prepareMasked(view,sharedMask),"seam geometry preflight");
    TextureDesc shadowDesc{};shadowDesc.width=shadowDesc.height=16;
    shadowDesc.format=PixelFormat::Depth;shadowDesc.renderTarget=true;shadowDesc.mipLevels=1;
    const auto shadow=d.createTexture(shadowDesc);
    const auto bindSun=[&]{d.setTexture(0,shadow);};
    auto broad=identity();broad[0]=broad[5]=0.01f;broad[10]=0;broad[14]=0.5f;
    const auto green=std::array<float,3>{0.28f,0.36f,0.19f};
    d.beginPass({});
    require(r.draw(d,view,broad,origin,GeometryClipmapGpuPass::Colour,0,green,material,bindSun),
            "full PBR draw");
    require(d.boundTextures[0]==shadow&&d.boundTextures[1].valid()&&
            d.boundTextures[2].valid()&&d.boundTextures[3]==assets->arrays.baseAo&&
            d.boundTextures[4]==assets->arrays.normalRoughness&&d.boundTextures[5]==assets->arrays.height&&
            d.boundTextures[6].valid()&&d.materialUniformWrites==1,"PBR resource slots do not collide");
    const auto before=r.stats().pbrDraws;
    require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::Colour,green,material,bindSun)&&
            r.stats().pbrDraws==before+2,"same material on masked lattice and seam");
    require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::DepthOnly)&&
            r.stats().pbrDraws==before+2,"depth retains original geometry path");
    d.endPass();
    require(!r.prepareReceivers(view,material,origin,0,true)&&
            !r.prepareReceivers(view,material,origin,4,true),"invalid receiver request");
    d.pendingReceiverWarm=true;
    require(!r.prepareReceivers(view,material,origin,kGeometryClipmapReceivers,true),"pending receiver warm prevents registration");
    d.pendingReceiverWarm=false;
    require(r.prepareReceivers(view,material,origin,kGeometryClipmapReceivers,true),"both receiver pipelines prepared");
    d.beginPass({});
    const auto beforeReceiver=d.drawRanges.size();
    require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::MaterialReceiver,green,material,bindSun)&&
            r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::SurfaceReceiver,green,material,bindSun),
            "masked material and surface receiver draws");
    require(d.drawRanges.size()==beforeReceiver+4&&
            d.drawRanges[beforeReceiver]==d.drawRanges[beforeReceiver+2]&&
            d.drawRanges[beforeReceiver+1]==d.drawRanges[beforeReceiver+3]&&
            d.drawRanges[beforeReceiver]==d.drawRanges[beforeReceiver-4]&&
            d.drawRanges[beforeReceiver+1]==d.drawRanges[beforeReceiver-3]&&
            r.stats().materialReceiverDraws==2&&r.stats().surfaceReceiverDraws==2&&r.stats().pbrDraws==before+2,
            "receiver lattice and seam ranges match colour, independent statistics");
    d.endPass();
    // Explicit spot and mirror routes are checked, reuse the selected
    // geometry, and never enter ordinary PBR or MACRO replay statistics.
    const auto oldBackend=d.info_.backend;
    d.info_.backend=Backend::Metal;
    const GeometryClipmapAuxiliaryPasses both{true,true};
    require(!r.prepareAuxiliary(view,material,origin,{},true)&&
            !r.prepareAuxiliary(view,{},origin,both,true)&&
            r.prepareAuxiliary(view,material,origin,both,true),
            "auxiliary preflight requires exact ordinary material for mirror");
    d.beginPass({});
    auto spotProjection=broad;spotProjection[12]=0.1f;
    const auto auxStart=d.drawRanges.size();
    require(r.drawMasked(d,view,*sharedMask,spotProjection,origin,GeometryClipmapGpuPass::SpotShadow,green)&&
            r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::MirrorColour,green,material,bindSun),
            "masked spot caster and planar mirror draw");
    require(d.drawRanges.size()==auxStart+4&&
            d.drawRanges[auxStart]==d.drawRanges[auxStart+2]&&
            d.drawRanges[auxStart+1]==d.drawRanges[auxStart+3]&&
            d.draws[auxStart].viewProjection==spotProjection&&d.draws[auxStart+2].viewProjection==broad&&
            r.stats().spotShadowDraws==2&&r.stats().mirrorDraws==2,
            "auxiliary uses pass-specific projection and same lattice/seam range");
    const auto auxEnd=d.drawRanges.size();
    d.refuseCheckedPipeline=true;
    require(!r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::SpotShadow,green),
            "spot checked pipeline refusal");
    d.refuseCheckedPipeline=false;d.refuseCheckedDraw=true;
    require(!r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::MirrorColour,green,material,bindSun),
            "mirror checked draw refusal");
    d.refuseCheckedDraw=false;
    require(d.drawRanges.size()==auxEnd,"refused checked pass emits no range");
    d.endPass();
    TextureDesc lightDesc{};lightDesc.width=lightDesc.height=16;
    lightDesc.format=PixelFormat::RGBA8;
    const auto lightMap=d.createTexture(lightDesc);
    GeometryClipmapLocalLighting local;
    local.device=&d;local.fence=d.gpuSubmissionFence();local.texture=lightMap;
    local.uniforms.info[0]=1.f;local.uniforms.info[1]=LightSystem::kMapRange;
    local.uniforms.map[3]=1.f;local.uniforms.pos[0][3]=10.f;
    d.textureSlotLimit=7;
    require(!r.prepareLocalLighting(view,material,origin,true),"local light needs an extra texture slot");
    d.textureSlotLimit=16;
    require(r.prepareLocalLighting(view,material,origin,true)&&validGeometryClipmapLocalLighting(d,local),
            "local regular and seam PBR preflight");
    d.beginPass({});
    const auto localStart=d.drawRanges.size();
    require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::LocalLightsColour,
                green,material,bindSun,nullptr,{},{},&local)&&
            r.stats().localLightDraws==2&&d.localLightUniformWrites==2&&
            d.boundTextures[7]==lightMap&&d.localLightUniforms.pos[0][3]==10.f&&
            d.drawRanges.size()==localStart+2,"masked lighting binds one canonical packet on lattice and seam");
    auto stale=local;stale.fence++;
    require(!r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::LocalLightsColour,
                green,material,bindSun,nullptr,{},{},&stale)&&
            !r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::LocalLightsColour,
                green,material,bindSun)&&d.drawRanges.size()==localStart+2,
            "stale or absent light publication refuses before drawing");
    d.endPass();
    d.info_.backend=oldBackend;
    auto far=f.far->prepare(d,control,1,-1,-1);
    require(far&&far->window.stamp==atlas->window.stamp,"current far/near control publication");
    auto foreignFar=f.far->prepare(d,control,2,-1,-1);
    require(foreignFar&&!prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,origin,2.f,f.far,foreignFar),
            "foreign observer far control rejected");
    foreignFar.reset();
    auto farMaterial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,origin,2.f,f.far,far);
    require(farMaterial&&farMaterial->farControl==far&&r.preparePbr(view,farMaterial,origin,true),
            "direct PBR far variants prepared");
    d.beginPass({});
    const auto farBefore=r.stats().farControlDraws;
    require(r.draw(d,view,broad,origin,GeometryClipmapGpuPass::Colour,0,green,farMaterial,bindSun)&&
            r.stats().farControlDraws==farBefore+view->window.plan.count,"full far control color route");
    require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::Colour,green,farMaterial,bindSun)&&
            r.stats().farControlDraws==farBefore+view->window.plan.count+2,
            "far controls retained in masked lattice and seam");
    require(d.boundTextures[7].valid()&&d.farUniforms.range[0]==3&&
            d.farUniforms.windows[0]==far->uniforms.windows[0],"direct far texture and U4");
    d.endPass();
    // Real canonical streamers and disk worker, with only GPU execution
    // and the async page-ID image supplied by this mock Device.
    {
        struct Files {
            std::filesystem::path root=std::filesystem::temp_directory_path()/
                ("aiverse_terrain_vt_"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
            ~Files(){std::error_code ec;std::filesystem::remove_all(root,ec);}
            void page(size_t channel,VirtualPageKey key){
                const auto p=root/std::to_string(channel)/VirtualTextureDiskQueue::relativePath(key);
                std::filesystem::create_directories(p.parent_path());
                std::ofstream out(p,std::ios::binary);
                const std::array<char,64> bytes{};
                out.write(bytes.data(),std::streamsize(bytes.size()));
                require(bool(out),"write canonical terrain VT page");
            }
        } files;
        auto va=std::make_shared<TerrainControlVirtualAssets>();
        va->retain=std::make_shared<int>(1);
        uint64_t virtualReadFence=0;bool permitPump=true;
        va->markUsed=[&](Device& dev,uint64_t fence){
            if(&dev!=&d||fence!=dev.gpuSubmissionFence())return false;
            virtualReadFence=std::max(virtualReadFence,fence);return true;
        };
        va->canPump=[&](Device& dev){return permitPump&&&dev==&d&&dev.gpuCompletedFence()>=virtualReadFence;};
        VirtualTextureStreamConfig cfg;
        cfg.tilesX=cfg.tilesY=2;cfg.mipLevels=2;cfg.virtualLayers=2;
        cfg.physicalPages=10;cfg.physicalPageSize=4;cfg.indexedMipTable=true;
        for(size_t channel=0;channel<3;++channel){
            for(int layer=0;layer<2;++layer){
                files.page(channel,{1,0,0,layer});
                for(int z=0;z<2;++z)for(int x=0;x<2;++x)files.page(channel,{0,x,z,layer});
            }
            VirtualDiskPageConfig disk;disk.assetRoot=files.root/std::to_string(channel);
            disk.tilesX=disk.tilesY=2;disk.mipLevels=2;disk.virtualLayers=2;disk.pageSize=4;
            auto& domain=va->domains[channel];
            domain.stream=std::make_shared<VirtualTextureFileStreamer>(d);
            domain.gutterPixels=1;domain.linearRepeatPagesCertified=true;
            require(domain.stream->initialize(cfg,disk),"canonical terrain domain initialize");
        }
        va->resolved={{"terrain-pbr/soil",{0,0,0}},{"terrain-pbr/rock",{1,-1,1}}};
        auto vtAssets=std::make_shared<TerrainControlPbrAssets>(*assets);
        vtAssets->textureMode=TerrainControlTextureMode::Auto;vtAssets->virtualAssets=va;
        d.textureSlotLimit=13;
        auto limited=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,vtAssets,origin,2.f,f.far,far);
        require(limited&&limited->farControl&&!limited->virtualTexture&&geometryClipmapReceiverRouteStable(limited),
                "Auto preserves far controls under slot pressure; immutable direct receiver route");
        auto forced=std::make_shared<TerrainControlPbrAssets>(*vtAssets);
        forced->textureMode=TerrainControlTextureMode::Virtual;
        require(!prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,forced,origin,2.f,f.far,far),
                "explicit VT requires 14 slots with far control");
        limited.reset();forced.reset();d.textureSlotLimit=16;
        auto vtMaterial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,vtAssets,origin,2.f,f.far,far);
        require(vtMaterial&&vtMaterial->virtualTexture&&
                vtMaterial->virtualTexture->uniforms.layers[17]==std::array<int32_t,4>{1,-1,1,0},
                "stable slot resolves independent virtual and direct layers");
        // Stable height policy is immutable per material publication.
        // Existing virtual color/normal bindings remain active while both
        // height blend slots resolve to the already resident direct array.
        auto stableAssets=std::make_shared<TerrainControlPbrAssets>(*vtAssets);
        stableAssets->macroHeightBlendLinearCertified=true;
        const uint32_t stableMask=1u|(1u<<17);
        stableAssets->macroStableDirectHeightMask=stableMask;
        require(terrainControlMacroBlendExtent(*stableAssets,d.textureResources())==8.f,
                "same live normalized height extent used by routing and analytical slope");
        auto stable=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,stableAssets,origin,2.f,f.far,far);
        require(stable&&stable->virtualTexture&&stable->virtualTexture->stableDirectHeightMask==stableMask&&
                stable->virtualTexture->uniforms.layers[0]==std::array<int32_t,4>{0,0,-1,0}&&
                stable->virtualTexture->uniforms.layers[17]==std::array<int32_t,4>{1,-1,-1,0}&&
                terrainControlVirtualHeightDirect(stable->virtualTexture->uniforms,0,17)&&
                !terrainControlVirtualSameRouting(vtMaterial->virtualTexture,stable->virtualTexture),
                "only certified height changes; same VT color and normal route");
        require(vtMaterial->virtualTexture->uniforms.layers[0][2]==0&&
                vtMaterial->virtualTexture->uniforms.layers[17][2]==1&&
                va->resolved[0].layers[2]==0&&va->resolved[1].layers[2]==1,
                "legacy publication and original VT asset are not mutated");
        {
            TerrainControlStreamedHeight::Layer layer0;
            for(uint32_t side:{8u,4u,2u,1u})layer0.mips.push_back({side,side,
                std::make_shared<const std::vector<uint8_t>>(side*side,42)});
            auto layer1=layer0;layer1.directLayer=1;
            const auto proof=TerrainControlStreamedHeight::create(stableAssets->retain,
                stableAssets->arrays.height,6,1,{layer0,layer1});
            require(bool(proof),"create verified mip publication");
            auto validated=std::make_shared<TerrainControlVirtualAssets>(*va);
            validated->verifiedHeight=proof;
            auto& channel=validated->domains[2];
            channel.stream=std::make_shared<VirtualTextureFileStreamer>(d);
            VirtualDiskPageConfig disk;disk.assetRoot=files.root/"2";
            disk.tilesX=disk.tilesY=2;disk.mipLevels=2;disk.virtualLayers=2;disk.pageSize=6;
            auto heightConfig=cfg;heightConfig.physicalPageSize=6;
            require(channel.stream->initialize(heightConfig,disk,8,proof),"verified physical height stream initialized");
            auto pbr=std::make_shared<TerrainControlPbrAssets>(*stableAssets);
            pbr->virtualAssets=validated;
            const auto selected=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,pbr,origin,2.f,f.far,far);
            require(selected&&selected->virtualTexture&&selected->virtualTexture->uniforms.layers[0][2]==0&&
                selected->virtualTexture->uniforms.layers[0][3]==1&&selected->virtualTexture->uniforms.layers[17][2]==1&&
                selected->virtualTexture->uniforms.layers[17][3]==1,"both exact height layers admitted through the production PBR owner");
            auto foreign=std::make_shared<TerrainControlPbrAssets>(*pbr);foreign->retain=std::make_shared<int>(17);
            const auto refused=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,foreign,origin,2.f,f.far,far);
            require(refused&&refused->virtualTexture&&refused->virtualTexture->uniforms.layers[0][2]==-1&&
                refused->virtualTexture->uniforms.layers[0][3]==0,"foreign direct upload owner falls back");
            channel.stream->shutdown();
        }
        auto uncertified=std::make_shared<TerrainControlPbrAssets>(*stableAssets);
        uncertified->macroHeightBlendLinearCertified=false;
        auto refusedPolicy=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,uncertified,origin,2.f,f.far,far);
        require(refusedPolicy&&refusedPolicy->virtualTexture&&
                refusedPolicy->virtualTexture->stableDirectHeightMask==0&&
                terrainControlVirtualSameRouting(vtMaterial->virtualTexture,refusedPolicy->virtualTexture),
                "uncertified policy cannot replace an authored virtual height source");
        auto partialAssets=std::make_shared<TerrainControlPbrAssets>(*stableAssets);
        partialAssets->macroStableDirectHeightMask=1u;
        auto partial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,partialAssets,origin,2.f,f.far,far);
        require(partial&&partial->virtualTexture&&partial->virtualTexture->uniforms.layers[0][2]==-1&&
                partial->virtualTexture->uniforms.layers[17][2]==1&&
                !terrainControlVirtualHeightDirect(partial->virtualTexture->uniforms,0,17),
                "a single stable slot cannot certify a two-slot blend");
        auto noMacro=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,stableAssets,origin,2.f,f.far,far,0);
        require(noMacro&&terrainControlVirtualSameRouting(stable->virtualTexture,noMacro->virtualTexture),
                "stable material height route independent of per-view MACRO cap");
        auto feedbackHeight=terrainControlFeedbackUniforms(stable->virtualTexture,
            {TerrainControlVirtualChannel::Height,1,2,1,1.f,1.f});
        require(feedbackHeight&&feedbackHeight->layers[0][2]==-1&&feedbackHeight->layers[17][2]==-1&&
                terrainControlVirtualActiveChannels(stable->virtualTexture->uniforms)==3u&&
                terrainControlFeedbackNextActiveSequence(2,3u)==3u&&
                terrainControlFeedbackNextActiveSequence(47,3u)==0u,
                "feedback skips inactive height and retains active overlay/tap/mip cycle");
        auto heightOnly=std::make_shared<TerrainControlVirtualAssets>(*va);
        for(auto& resolved:heightOnly->resolved){resolved.layers[0]=-1;resolved.layers[1]=-1;}
        auto noVirtualRequests=prepareTerrainControlVirtual(d,control.palette(),heightOnly,
            d.textureResources(),stableMask);
        require(noVirtualRequests&&terrainControlVirtualActiveChannels(noVirtualRequests->uniforms)==0u&&
                !terrainControlFeedbackNextActiveSequence(0,0u),
                "validated originally virtual domain may intentionally route all height layers to direct");
        auto natural=std::make_shared<TerrainControlVirtualAssets>(*va);
        for(auto& resolved:natural->resolved)resolved.layers[2]=-1;
        auto naturalDirect=prepareTerrainControlVirtual(d,control.palette(),natural,d.textureResources());
        require(naturalDirect&&naturalDirect->stableDirectHeightMask==0&&
                terrainControlVirtualHeightDirect(naturalDirect->uniforms,0,17),
                "naturally direct height channels also admit certified combined ray");
        // Receiver depth/appearance cannot independently switch an Auto VT
        // material to direct between passes; forced VT pins the exact route.
        require(!geometryClipmapReceiverRouteStable(stable)&&
                !r.prepareReceivers(view,stable,origin,kGeometryClipmapReceivers,true),
                "Auto with resident VT is not a stable receiver route");
        auto receiverAssets=std::make_shared<TerrainControlPbrAssets>(*stableAssets);
        receiverAssets->textureMode=TerrainControlTextureMode::Virtual;
        auto receiverMaterial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,receiverAssets,origin,2.f,f.far,far);
        require(receiverMaterial&&geometryClipmapReceiverRouteStable(receiverMaterial)&&
                r.prepareReceivers(view,receiverMaterial,origin,kGeometryClipmapReceivers,true),
                "forced VT receiver variants preflight");
        const auto auxBackend=d.info_.backend;d.info_.backend=Backend::Metal;
        require(!r.prepareAuxiliary(view,stable,origin,{false,true},true)&&
                r.prepareAuxiliary(view,receiverMaterial,origin,{false,true},true),
                "mirror refuses unstable Auto VT and admits forced stable VT");
        d.textureSlotLimit=14;
        require(!r.prepareLocalLighting(view,receiverMaterial,origin,true),"VT far local light requires fifteenth texture slot");
        d.textureSlotLimit=16;
        require(!r.prepareLocalLighting(view,stable,origin,true)&&
                r.prepareLocalLighting(view,receiverMaterial,origin,true),"exact forced VT local route; Auto VT refused");
        d.beginPass({});
        require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::LocalLightsColour,
                    green,receiverMaterial,bindSun,nullptr,{},{},&local)&&
                d.boundTextures[14]==lightMap&&d.boundTextures[13].valid()&&
                d.virtualUniforms.layers[0][2]==-1&&d.virtualUniforms.layers[17][2]==-1,
                "VT far controls and stable direct height retain independent local map slot");
        d.endPass();d.info_.backend=auxBackend;
        d.beginPass({});
        const auto receiverStart=d.drawRanges.size();
        require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::Colour,
                    green,receiverMaterial,bindSun)&&
                r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::MaterialReceiver,
                    green,receiverMaterial,bindSun)&&
                r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::SurfaceReceiver,
                    green,receiverMaterial,bindSun),"forced VT color and receiver passes");
        require(d.drawRanges.size()==receiverStart+6&&
                d.drawRanges[receiverStart]==d.drawRanges[receiverStart+2]&&
                d.drawRanges[receiverStart]==d.drawRanges[receiverStart+4]&&
                d.drawRanges[receiverStart+1]==d.drawRanges[receiverStart+3]&&
                d.drawRanges[receiverStart+1]==d.drawRanges[receiverStart+5]&&
                d.virtualUniforms.layers[0][2]==-1&&d.virtualUniforms.layers[17][2]==-1&&
                d.boundTextures[5]==receiverAssets->arrays.height&&d.boundTextures[13].valid(),
                "all passes share exact selected ranges, stable height U3 and far slot");
        d.endPass();
        require(r.preparePbr(view,stable,origin,true),"stable height VT PBR preflight");
        d.beginPass({});
        require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::Colour,
                    green,stable,bindSun)&&d.virtualUniforms.layers[0][2]==-1&&
                    d.virtualUniforms.layers[17][2]==-1&&d.boundTextures[5]==stableAssets->arrays.height,
                "actual VT masked and seam draws bind stable height source");
        d.endPass();
        require(r.preparePbr(view,vtMaterial,origin,true),"both VT variants preflight");
        d.beginPass({});
        const auto beforeVirtual=r.stats().virtualDraws;
        require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::Colour,
                    green,vtMaterial,bindSun)&&r.stats().virtualDraws==beforeVirtual+2,
                "same virtual PBR on masked lattice and transition");
        require(d.boundTextures[13].valid()&&d.farUniforms.range[0]==3,"VT far control slot 13");
        for(size_t c=0;c<3;++c){
            require(d.boundTextures[7+c*2]==va->domains[c].stream->physicalAtlas()&&
                    d.boundTextures[8+c*2]==va->domains[c].stream->indexedMipPageTableTexture(),
                    "canonical physical atlas and indexed table slots");
        }
        d.endPass();
        struct SessionGuard {
            MockDevice& d;TerrainControlVirtualFeedbackSession session;
            ~SessionGuard(){d.pass=false;d.fence=0;d.completed=UINT64_MAX;(void)session.shutdown(d);}
        } guard{d,{}};
        TerrainControlFeedbackSettings settings;settings.width=settings.height=8;
        require(guard.session.initialize(d,vtMaterial->virtualTexture,1,settings),"canonical feedback session");
        require(!guard.session.matches(stable->virtualTexture,1)&&
                !guard.session.captureNext(r,view,stable,broad,origin,16,16,sharedMask)&&
                guard.session.nextCapture()==0,"old feedback session refuses changed logical height route");
        require(guard.session.captureNext(r,view,vtMaterial,broad,origin,16,16,sharedMask)&&
                guard.session.nextCapture()==1&&r.stats().feedbackDraws==2&&d.feedbackTargets==1,
                "exact masked and seam draws submitted to feedback target");
        require(d.virtualUniforms.feedback==std::array<int32_t,4>{0,0,0,0}&&
                d.virtualUniforms.feedbackScale[0]==0.5f&&d.virtualUniforms.feedbackScale[1]==0.5f,
                "feedback domain and derivative scale");
        require(d.boundTextures[7]==d.boundTextures[13]&&d.farUniforms.range[0]==3,
                "feedback reads the same far control publication");
        d.completeFeedback({0,1,0,0}); // synthetic GPU completion, real decoder
        require(!guard.session.updateStreaming(),"owner fence protects live VT atlas");
        d.completed=1;d.fence=2;
        permitPump=false;require(!guard.session.updateStreaming(),"host can refuse mutation barrier");
        permitPump=true;
        require(guard.session.updateStreaming()&&guard.session.stats().submittedRequests>0,
                "decoded GPU feedback dispatches through existing prefetch planner");
        auto& stream=*va->domains[0].stream;
        for(int attempt=0;attempt<500&&!stream.exactResidentPage({0,1,0,0});++attempt){
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
            require(guard.session.updateStreaming(),"canonical disk-to-GPU pump");
        }
        require(stream.exactResidentPage({0,1,0,0})&&stream.exactResidentPage({1,0,0,0}),
                "requested detail and pinned coarse page resident through canonical streamer");
        d.fence=0;d.completed=2;
        require(guard.session.shutdown(d),"feedback target fence and budget release");
        const auto epoch=stream.resourceEpoch();stream.shutdown();
        require(stream.resourceEpoch()!=epoch&&!terrainControlVirtualCurrent(vtMaterial->virtualTexture),
                "old capture rejected after stream reinitialization boundary");
        d.fence=3;
        require(!r.prepareReceivers(view,receiverMaterial,origin,kGeometryClipmapReceivers,true),
                "forced VT receiver rejects stale streamer rather than switching material route");
        receiverMaterial.reset();receiverAssets.reset();
        require(r.preparePbr(view,vtMaterial,origin,true),"Auto permits direct fallback");
        d.beginPass({});
        const auto count=r.stats().virtualDraws;
        require(r.drawMasked(d,view,*sharedMask,broad,origin,GeometryClipmapGpuPass::Colour,
                    green,vtMaterial,bindSun)&&r.stats().virtualDraws==count,
                "invalid VT domain keeps complete direct-array color path");
        require(d.boundTextures[7]==d.boundTextures[13],"Auto fallback keeps far control lookup");
        d.endPass();
        d.fence=0;d.completed=3;
        naturalDirect.reset();natural.reset();noVirtualRequests.reset();heightOnly.reset();
        noMacro.reset();partial.reset();partialAssets.reset();refusedPolicy.reset();uncertified.reset();
        stable.reset();stableAssets.reset();vtMaterial.reset();vtAssets.reset();va.reset();
    }
    d.fence=4;
    const TerrainControlEdit edit{{-1,-1},word,packTerrainControl({0,0,0,0,3,false})};
    control.apply(std::span<const TerrainControlEdit>(&edit,1),control.stamp());
    require(!r.preparePbr(view,material,origin)&&!r.preparePbr(view,farMaterial,origin),
            "stale near/far material publication rejected");
    second.reset();material.reset();farMaterial.reset();far.reset();atlas.reset();sharedMask.reset();view.reset();
    d.fence=0;d.completed=4;
    require(r.shutdown(d)&&f.atlas->shutdown(d)&&f.phase->shutdown(d)&&f.far->shutdown(d),
            "explicit PBR/phase/near/far atlas shutdown");
    d.destroyTexture(lightMap);d.destroyTexture(shadow);d.destroyTexture(assets->arrays.baseAo);
    d.destroyTexture(assets->arrays.normalRoughness);d.destroyTexture(assets->arrays.height);
    require(d.textures.empty()&&d.acquireGpuAllocationBudget()->stats().charged()==0,"no owned GPU budget leak");
}

void testDisplacementOwner(){
    using namespace aiverse::terrain;
    TerrainMaterialPalette palette;
    palette[0]=TerrainMaterialSlot{"terrain-pbr/soil",800};
    palette[17]=TerrainMaterialSlot{"terrain-pbr/rock",1600};
    const auto word=packTerrainControl({0,0,0,0,3,true});
    TerrainControlMap control(100,palette,word);
    PbrFixture f;auto& d=f.geometry.d;auto& r=f.geometry.owner;
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 100;},64);
    pages.advance({1,1});
    d.fence=1;
    require(r.initialize(d),"displacement geometry initialization");
    const auto plan=planGeometryClipmap(r.settings(),0,0);
    auto atlas=f.atlas->prepare(d,control,1,0,0);
    auto assets=std::make_shared<TerrainControlPbrAssets>();
    TextureDesc desc{};desc.width=desc.height=4;desc.dimension=TextureDimension::Texture2DArray;
    desc.arrayLayers=2;desc.mipLevels=3;desc.repeat=true;desc.format=PixelFormat::RGBA8_sRGB;
    assets->arrays.baseAo=d.createTexture(desc);
    desc.format=PixelFormat::RGBA8;assets->arrays.normalRoughness=d.createTexture(desc);
    desc.format=PixelFormat::R8;assets->arrays.height=d.createTexture(desc);
    assets->resolved={{"terrain-pbr/soil",{0,0,0}},{"terrain-pbr/rock",{1,1,1}}};
    assets->retain=std::make_shared<int>(1);
    assets->markUsed=[&](Device& dev,uint64_t fence){return &dev==&d&&fence==d.gpuSubmissionFence();};
    assets->repeatSamplingCertified=true;
    auto material=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,{});
    require(bool(material),"displacement material publication");
    auto heights=std::make_shared<TerrainDisplacementAssets>();
    heights->materialAssets=assets;heights->linearHeightSourceCertified=true;
    for(uint32_t slot:{0u,17u}){
        auto& m=heights->slots[slot];m.amplitudeMetres=slot==0?0.25f:0.1f;
        for(uint32_t n:{4u,2u,1u})
            m.mips.push_back({n,n,std::make_shared<const std::vector<uint8_t>>(size_t(n)*n,uint8_t(slot==0?255:0))});
    }
    TerrainDisplacementSettings settings;settings.terrainTileSpanCm=400;settings.seamFadeCells=1;
    auto limited=settings;limited.maxVertices=1;
    require(!prepareGeometryClipmapDisplacement(plan,1,material,heights,limited),"vertex work budget");
    auto displaced=prepareGeometryClipmapDisplacement(plan,1,material,heights,settings);
    require(displaced&&displaced->maxOffsetMetres>0&&displaced->maxOffsetMetres<=0.25f,
            "nonzero bounded material displacement");
    // A forged displacement at an ownership seam must fail before
    // changing even one canonical height or GPU texel.
    auto invalid=*displaced;
    const auto& l0=plan.levels[0];const uint32_t n=4*plan.quarterCells+1;
    const auto tx0=geometryClipmapHeightTexel(l0.originXcm,l0.spacingCm,n);
    const auto tz0=geometryClipmapHeightTexel(l0.originZcm,l0.spacingCm,n);
    invalid.metres[size_t(tz0)*n+tx0]=invalid.maxOffsetMetres;
    auto canonicalBatch=prepareGeometryClipmapHeights(pages,plan);
    require(bool(canonicalBatch),"canonical full batch");
    const auto originalHeights=canonicalBatch->metres;
    require(!combineGeometryClipmapDisplacement(*canonicalBatch,invalid)&&canonicalBatch->metres==originalHeights,
            "nonzero seam displacement rejected atomically");
    auto plain=r.prepare(d,pages,1,plan);
    require(bool(plain),"canonical atlas lease");
    const auto before=d.writes;
    auto view=r.prepare(d,pages,1,plan,kGeometryClipmapMaxHeightTexels,displaced);
    require(view&&view!=plain&&view->displacement==displaced&&d.writes==before+plan.count&&
            r.stats().displacementUploads==1,"displaced publication does not alias canonical atlas");
    auto repeat=r.prepare(d,pages,1,plan,0,displaced);
    require(repeat==view&&d.writes==before+plan.count,"same immutable displaced snapshot reused");
    require(r.preparePbr(view,material,{}),"matching material preflight");
    require(!r.preparePbr(view,material,{},true),"corrected seam material route remains fallback");
    const auto oldAuxBackend=d.info_.backend;d.info_.backend=Backend::Metal;
    require(r.prepareAuxiliary(view,material,{},{true,true}),
            "full-ring displaced auxiliary routes preflight");
    auto broad=identity();broad[0]=broad[5]=0.01f;broad[10]=0;broad[14]=0.5f;
    const auto green=std::array<float,3>{0.28f,0.36f,0.19f};
    TextureDesc sd{};sd.width=sd.height=16;sd.format=PixelFormat::Depth;sd.renderTarget=true;sd.mipLevels=1;
    const auto shadow=d.createTexture(sd);
    const auto bindSun=[&]{d.setTexture(0,shadow);};
    d.beginPass({});
    require(!r.draw(d,view,broad,{}),"cannot draw displaced color without matched material");
    require(r.draw(d,view,broad,{},GeometryClipmapGpuPass::Colour,2.f,green,material,bindSun),
            "displaced color draw");
    const auto combined=d.boundTextures[1];
    const auto& payload=d.heightPayloads.at(combined.id);
    require(payload.size()==displaced->metres.size(),"actual combined GPU upload");
    bool changed=false;
    for(size_t i=0;i<payload.size();++i){
        require(payload[i]==1.f+displaced->metres[i],"same canonical plus material height");
        changed|=payload[i]!=1.f;
    }
    require(changed,"displacement affects actual geometry payload");
    require(r.draw(d,view,broad,{},GeometryClipmapGpuPass::DepthOnly,2.f)&&
            d.boundTextures[0]==combined,"shadow uses identical displaced atlas");
    const auto previousAuxDraws=d.drawRanges.size();
    require(r.draw(d,view,broad,{},GeometryClipmapGpuPass::SpotShadow,2.f)&&
            d.boundTextures[0]==combined,"spot caster uses identical displaced atlas");
    require(r.draw(d,view,broad,{},GeometryClipmapGpuPass::MirrorColour,2.f,green,material,bindSun)&&
            d.boundTextures[1]==combined,"planar mirror uses identical displaced atlas");
    require(d.drawRanges.size()==previousAuxDraws+2*plan.count&&
            r.stats().spotShadowDraws==plan.count&&r.stats().mirrorDraws==plan.count,
            "full-ring auxiliary draw accounting");
    for(const auto& u:d.draws)require(u.atlas[3]==0,"spatial morph disabled on displaced path");
    d.endPass();d.info_.backend=oldAuxBackend;
    struct MacroCompatibleVertex {
        std::array<float,3> position{},normal{};
        std::array<float,4> tangent{},clip{};
        std::array<float,2> uv{};
    };
    size_t visited=0;bool elevated=false,projected=false;
    auto stats=visitGeometryClipmapSurfaceTriangles(r,pages,view,{},0.f,{262144},
        [&](const GeometryClipmapSurfaceTriangle& t){
            ++visited;const auto n=geometryClipmapSurfaceNormal(t);
            require(n[1]>0&&std::abs(n[0]*n[0]+n[1]*n[1]+n[2]*n[2]-1.0)<1e-10,"surface source normal");
            for(const auto& v:t.vertices)elevated|=v.heightMetres>1.f;
            if(!projected){
                const std::array<std::array<float,2>,3> uv{{{0,0},{0,1},{1,0}}};
                MacroCompatibleVertex vertices[3]{};
                require(geometryClipmapProjectedTriangle(t,{},broad,uv,vertices)&&
                        vertices[0].tangent[3]==-1.f&&vertices[0].normal[1]>0&&vertices[0].clip[3]==1.f,
                        "existing MACRO screen vertex-compatible projection");
                require(vertices[1].uv==uv[1],"caller-owned actual UV chart");
                auto behind=broad;behind[15]=-1.f;
                require(!geometryClipmapProjectedTriangle(t,{},behind,uv,vertices),"eye-plane clipping required");
                projected=true;
            }
            return true;
        });
    require(stats.complete&&stats.triangles==visited&&visited==geometryClipmapTriangleCount(plan)&&elevated&&projected,
            "meshless source traverses actual displaced triangle set");
    auto refused=visitGeometryClipmapSurfaceTriangles(r,pages,view,{},0.f,{1},
        [](const auto&){throw std::runtime_error("budget must refuse before callbacks");return true;});
    require(!refused.complete&&!refused.triangles,"atomic surface traversal budget refusal");
    const uint32_t side=4*plan.quarterCells+1;
    for(uint32_t level=0;level<plan.count;++level){
        const auto& l=plan.levels[level];
        for(uint32_t z=0;z<side;++z)for(uint32_t x=0;x<side;++x){
            const auto wx=l.originXcm+x*l.spacingCm,wz=l.originZcm+z*l.spacingCm;
            const auto tx=geometryClipmapHeightTexel(wx,l.spacingCm,side),tz=geometryClipmapHeightTexel(wz,l.spacingCm,side);
            const auto h=displaced->metres[(size_t(level)*side+tz)*side+tx];
            if(!terrain_displacement_detail::latticeSeamDistance(plan,level,x,z)||
               wx%settings.terrainTileSpanCm==0||wz%settings.terrainTileSpanCm==0)
                require(h==0.f,"all ring and tile boundary samples pinned");
        }
    }
    GeometryClipmapMaskedPlan mask;
    mask.window=view->window;mask.coverageVersion=1;mask.tileSpanCm=400;
    mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed.push_back({0,0});
    mask.blocks={{0,0,100,100}};
    auto sharedMask=std::make_shared<const GeometryClipmapMaskedPlan>(mask);
    require(r.ownsMasked(view,*sharedMask),"compatible lattice-only mask");
    auto maskStats=visitGeometryClipmapSurfaceTriangles(r,pages,view,sharedMask,0.f,{262144},
        [](const auto&){return true;});
    require(maskStats.complete&&maskStats.triangles==r.blockTemplates()->blocks(plan.levels[0].topology)[0].indexCount/3,
            "only actual selected block triangles visited");
    mask.tileSpanCm=800;
    require(!r.ownsMasked(view,mask),"different tile pinning span refused");
    mask.tileSpanCm=400;
    mask.transition.vertices={geometryClipmapTransitionVertex({0,0,1}),geometryClipmapTransitionVertex({0,100,1}),
                              geometryClipmapTransitionVertex({100,0,1})};
    mask.transition.indices={0,1,2};
    require(!r.ownsMasked(view,mask),"displacement plus CPU seam replacement not admitted");
    repeat.reset();view.reset();sharedMask.reset();
    d.fence=2;d.completed=0;
    require(!r.prepare(d,pages,2,plan),"in-flight displaced slot cannot be overwritten");
    d.completed=1;
    auto restored=r.prepare(d,pages,2,plan);
    require(restored&&!restored->displacement,"restore canonical height path in reused displaced slot");
    d.beginPass({});
    require(r.draw(d,restored,broad,{},GeometryClipmapGpuPass::DepthOnly,0.f),"restored canonical depth draw");
    const auto& restoredData=d.heightPayloads.at(d.boundTextures[0].id);
    require(std::all_of(restoredData.begin(),restoredData.end(),[](float h){return h==1.f;}),
            "full refresh removes previous displacement");
    d.endPass();
    plain.reset();restored.reset();displaced.reset();material.reset();atlas.reset();
    d.fence=0;d.completed=2;
    require(r.shutdown(d)&&f.atlas->shutdown(d)&&f.phase->shutdown(d)&&f.far->shutdown(d),"release displacement resources");
    d.destroyTexture(shadow);d.destroyTexture(assets->arrays.baseAo);
    d.destroyTexture(assets->arrays.normalRoughness);d.destroyTexture(assets->arrays.height);
    require(d.textures.empty()&&d.acquireGpuAllocationBudget()->stats().charged()==0,"no displaced GPU budget leak");
}

void testTerrainMacroAssetPublication(){
    using namespace aiverse::terrain;
    TerrainMaterialPalette palette;
    palette[0]=TerrainMaterialSlot{"terrain-pbr/import-soil",800};
    palette[17]=TerrainMaterialSlot{"terrain-pbr/import-rock",1600};
    palette[31]=TerrainMaterialSlot{"terrain-pbr/import-grain",800};
    TerrainControlMap control(100,palette,packTerrainControl({0,17,127,5,4,false}));
    PbrFixture f;auto& d=f.geometry.d;auto& gpu=f.geometry.owner;
    d.info_.backend=Backend::Metal;d.info_.clipDepthZeroToOne=true;d.fence=1;
    auto base=std::make_shared<TerrainControlPbrAssets>();
    TextureDesc desc{};desc.width=desc.height=4;desc.dimension=TextureDimension::Texture2DArray;
    desc.arrayLayers=3;desc.mipLevels=3;desc.repeat=true;desc.format=PixelFormat::RGBA8_sRGB;
    base->arrays.baseAo=d.createTexture(desc);
    desc.format=PixelFormat::RGBA8;base->arrays.normalRoughness=d.createTexture(desc);
    desc.format=PixelFormat::R8;base->arrays.height=d.createTexture(desc);
    base->resolved={{"terrain-pbr/import-soil",{0,0,0}},{"terrain-pbr/import-rock",{1,1,1}},
                    {"terrain-pbr/import-grain",{2,2,2}}};
    base->retain=std::make_shared<int>(1);base->repeatSamplingCertified=true;
    base->macroHeightBlendLinearCertified=true;
    uint64_t baseFence=0;bool pinBase=true;
    base->markUsed=[&](Device& dev,uint64_t fence){
        if(!pinBase||&dev!=&d||fence!=d.gpuSubmissionFence())return false;
        baseFence=std::max(baseFence,fence);return true;
    };
    std::vector<uint8_t> normals(64,255);
    for(size_t i=0;i<16;++i){normals[i*4]=128;normals[i*4+1]=128;}
    auto normal=std::make_shared<const std::vector<uint8_t>>(normals);
    std::array<TerrainMacroImportSource,3> sources;
    for(uint32_t i=0;i<3;++i){
        auto& s=sources[i];s.materialPublication=base;s.material=base->resolved[i];s.domainKey=7+i;
        s.normalWidth=s.normalHeight=4;s.normalRgba=normal;s.normalSourceCertified=true;
        s.heightSourceCertified=true;s.explicitHeightMatchesTerrain=true;
        s.profile.mode=i==2?macro::MaterialMode::Granular:macro::MaterialMode::NormalHeight;
        s.profile.tileMetresU=s.profile.tileMetresV=i==1?16.f:8.f;
        s.profile.maxDisplacementMetres=i==1?.18f:i==2?.002f:.25f;
        s.displacementMetres=i==2?0.f:s.profile.maxDisplacementMetres;
        std::vector<uint8_t> red(16);
        for(size_t j=0;j<red.size();++j)red[j]=uint8_t(176+(j%4)*20+i*4);
        s.heightMips={{4,4,std::make_shared<const std::vector<uint8_t>>(red)},
            {2,2,std::make_shared<const std::vector<uint8_t>>(4,206)},
            {1,1,std::make_shared<const std::vector<uint8_t>>(1,206)}};
    }
    const auto writes=d.writes;
    auto plan=buildTerrainMacroImport(base,palette,sources,0,0,256,true,true);
    const uint32_t mask=1u|(1u<<17)|(1u<<31);
    require(plan&&plan->upload&&plan->reliefMask==mask&&plan->displacement&&
            plan->macroPalette->slots[0]->profile.heightTex==0&&
            plan->macroPalette->slots[17]->profile.heightTex==1&&
            !plan->macroPalette->slots[31]->relief->explicitHeight&&d.writes==writes,
            "CPU import resolves actual layers, bakes explicit/derived charts without GPU work");
    auto badSources=sources;badSources[1].material.layers.height=0;
    auto partial=buildTerrainMacroImport(base,palette,badSources);
    require(partial&&partial->status[17]==TerrainMacroImportSlotStatus::InvalidSource&&
            partial->reliefMask==(mask&~(1u<<17))&&!partial->displacement,
            "one bad source preserves other relief, refuses incomplete displacement");
    badSources=sources;badSources[0].materialPublication=std::make_shared<const TerrainControlPbrAssets>(*base);
    auto staleGeneration=buildTerrainMacroImport(base,palette,badSources);
    require(staleGeneration&&staleGeneration->status[0]==TerrainMacroImportSlotStatus::InvalidSource&&
            !(staleGeneration->reliefMask&1u)&&!staleGeneration->displacement,
            "same layer numbers from another immutable generation are not source proof");
    badSources=sources;badSources[0].explicitHeightMatchesTerrain=false;
    auto wrongHeight=buildTerrainMacroImport(base,palette,badSources);
    require(wrongHeight&&wrongHeight->status[0]==TerrainMacroImportSlotStatus::InvalidSource&&
            !(wrongHeight->reliefMask&1u),"unrelated explicit height source refused");
    badSources=sources;badSources[2].normalWidth=badSources[2].normalHeight=2;
    badSources[2].normalRgba=std::make_shared<const std::vector<uint8_t>>(normals.begin(),normals.begin()+16);
    auto wrongSize=buildTerrainMacroImport(base,palette,badSources);
    require(wrongSize&&wrongSize->status[31]==TerrainMacroImportSlotStatus::ReliefReady,
            "valid CPU chart may still disagree with actual bound GPU array");
    auto pool=std::make_shared<TerrainMacroReliefPool>(1);
    auto mismatch=publishTerrainMacroAssets(d,wrongSize,pool);
    require(mismatch&&mismatch->status==TerrainMacroAssetStatus::SourceMismatch&&
            mismatch->material==base&&!mismatch->displacement&&d.writes==writes,
            "actual array dimension mismatch falls back to original material");
    auto forged=std::make_shared<TerrainMacroImportPlan>(*plan);
    forged->evidence[17].layers.height=0;
    auto wrongLayer=publishTerrainMacroAssets(d,forged,pool);
    require(wrongLayer&&wrongLayer->status==TerrainMacroAssetStatus::SourceMismatch&&
            wrongLayer->material==base&&d.writes==writes,"commit rechecks exact layer evidence");
    auto published=publishTerrainMacroAssets(d,plan,pool,true);
    require(published&&published->status==TerrainMacroAssetStatus::Ready&&published->material!=base&&
            published->material->macroRelief&&published->material->macroRelief->rayHeight&&
            published->material->macroRelief->rayHeight->bytes==3u*4u*4u*2u&&
            published->rayBlend==published->displacement&&published->displacement&&published->residual&&
            published->material->macroStableDirectHeightMask==mask&&
            published->residual->slots()==(1u|(1u<<17))&&
            published->displacement->materialAssets==published->material&&
            pool->stats().residentBytes==plan->upload->bytes.size()&&
            pool->stats().uploads==1&&d.writes==writes+3,
            "one immutable publication binds exact relief, displacement and independent red proofs");
    auto preserveVirtual=buildTerrainMacroImport(base,palette,sources,0,0,256,false);
    auto preserved=publishTerrainMacroAssets(d,preserveVirtual,{});
    require(preserved&&preserved->status==TerrainMacroAssetStatus::ReliefDeferred&&
            preserved->material->macroStableDirectHeightMask==0&&base->macroStableDirectHeightMask==0,
            "importer opt-out preserves authored height routing");
    auto again=publishTerrainMacroAssets(d,plan,pool,true);
    require(again&&again->material->macroRelief==published->material->macroRelief&&
            d.writes==writes+3&&pool->stats().reused==1,"same immutable palette reuses resident relief");
    require(published->material->markUsed(d,1)&&baseFence==1,"composed asset and relief fence");
    pinBase=false;require(!published->material->markUsed(d,1),"original owner refusal preserved");pinBase=true;
    require(gpu.initialize(d,PixelFormat::RGBA16F),"imported geometry initialization");
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 100;},64);pages.advance({1,1});
    auto lattice=planGeometryClipmap(gpu.settings(),0,0);
    auto atlas=f.atlas->prepare(d,control,1,0,0);
    GeometryClipmapImportedViewSettings settings;
    TerrainDisplacementSettings displacementSettings;displacementSettings.terrainTileSpanCm=800;
    displacementSettings.seamFadeCells=1;displacementSettings.strength=.6f;
    settings.displacement=displacementSettings;
    auto frame=prepareGeometryClipmapImportedView(d,gpu,pages,lattice,1,control,f.atlas,atlas,f.phase,published,{},settings);
    require(frame&&frame->displacementApplied&&frame->geometry->displacement->residual==published->residual&&
            frame->geometry->residualReference&&gpu.preparePbr(frame->geometry,frame->material,{}),
            "actual frame preparation automatically consumes imported residual proof");
    const auto beforeReuse=d.writes;
    auto reused=prepareGeometryClipmapImportedView(d,gpu,pages,lattice,1,control,f.atlas,atlas,f.phase,
        published,{},settings,{},{},&*frame);
    require(reused&&reused->material==frame->material&&reused->geometry==frame->geometry&&
            d.writes==beforeReuse,"stationary observer reuses exact frame and displacement without uploads");
    auto nextPlan=buildTerrainMacroImport(base,palette,sources,1,0);
    auto deferred=publishTerrainMacroAssets(d,nextPlan,pool);
    require(deferred&&deferred->status==TerrainMacroAssetStatus::ReliefDeferred&&
            !deferred->material->macroRelief&&deferred->displacement&&!deferred->residual&&
            deferred->material->macroStableDirectHeightMask==mask,
            "pinned generation cannot be overwritten; ordinary displacement retained");
    frame.reset();reused.reset();atlas.reset();again.reset();published.reset();
    d.fence=0;d.completed=1;
    require(gpu.shutdown(d)&&f.atlas->shutdown(d)&&f.phase->shutdown(d)&&f.far->shutdown(d),
            "release frame owner before retiring material generation");
    d.fence=2;d.failNext=true;
    auto failed=publishTerrainMacroAssets(d,nextPlan,pool);
    require(failed&&failed->status==TerrainMacroAssetStatus::ReliefDeferred&&
            !failed->material->macroRelief&&pool->stats().failed==1,"failed upload never publishes a relief lease");
    d.fence=3;d.completed=1;
    auto inFlight=publishTerrainMacroAssets(d,nextPlan,pool);
    require(inFlight&&inFlight->status==TerrainMacroAssetStatus::ReliefDeferred&&
            pool->stats().uploads==1,"failed partial array remains protected by its submission fence");
    d.completed=2;
    auto recovered=publishTerrainMacroAssets(d,nextPlan,pool);
    require(recovered&&recovered->status==TerrainMacroAssetStatus::Ready&&recovered->residual&&
            pool->stats().uploads==2,"completed failed generation can be replaced");
    const auto writesBeforeLateOptIn=d.writes;
    auto late=publishTerrainMacroAssets(d,nextPlan,pool,true);
    require(late&&late->status==TerrainMacroAssetStatus::ReliefDeferred&&!late->material->macroRelief&&
            d.writes==writesBeforeLateOptIn,"already resident legacy height cannot gain an invented ray receipt");
    late.reset();
    d.fence=0;
    require(!pool->shutdown(d),"retained/in-flight asset cannot be shut down");
    recovered.reset();failed.reset();deferred.reset();inFlight.reset();mismatch.reset();
    d.completed=3;
    require(pool->shutdown(d),"completed unretained array retired through shared ledger");
    d.destroyTexture(base->arrays.baseAo);d.destroyTexture(base->arrays.normalRoughness);d.destroyTexture(base->arrays.height);
    require(d.textures.empty()&&d.acquireGpuAllocationBudget()->stats().charged()==0,
            "no imported terrain allocation budget leak");
}

void testDisplacementResidualOwner(bool mixed=false){
    using namespace aiverse::terrain;
    TerrainMaterialPalette palette;
    palette[0]=TerrainMaterialSlot{"terrain-pbr/residual",800};
    if(mixed)palette[17]=TerrainMaterialSlot{"terrain-pbr/residual-overlay",1600};
    TerrainControlMap control(100,palette,mixed?packTerrainControl({0,17,127,5,4,false}):
        packTerrainControl({0,0,0,0,3,true}));
    PbrFixture f;auto& d=f.geometry.d;auto& r=f.geometry.owner;
    d.info_.backend=Backend::Metal;d.info_.clipDepthZeroToOne=true;d.fence=1;
    require(r.initialize(d,PixelFormat::RGBA16F),"residual HDR clipmap init");
    GeometryClipmapHeightPages pages([](int64_t x,int64_t z){return int32_t(100+(x-z)/100);},64);
    pages.advance({1,1});
    const auto plan=planGeometryClipmap(r.settings(),0,0);
    const auto base=prepareGeometryClipmapHeights(pages,plan);
    require(bool(base),"canonical source before displacement");
    auto atlas=f.atlas->prepare(d,control,1,0,0);
    auto assets=std::make_shared<TerrainControlPbrAssets>();
    TextureDesc desc{};desc.width=desc.height=4;desc.dimension=TextureDimension::Texture2DArray;
    desc.arrayLayers=mixed?2:1;desc.mipLevels=3;desc.repeat=true;desc.format=PixelFormat::RGBA8_sRGB;
    assets->arrays.baseAo=d.createTexture(desc);
    desc.format=PixelFormat::RGBA8;assets->arrays.normalRoughness=d.createTexture(desc);
    desc.format=PixelFormat::R8;assets->arrays.height=d.createTexture(desc);
    assets->resolved={{"terrain-pbr/residual",{0,0,0}}};
    if(mixed)assets->resolved.push_back({"terrain-pbr/residual-overlay",{1,1,1}});
    assets->retain=std::make_shared<int>(1);
    assets->markUsed=[&](Device& dev,uint64_t fence){return &dev==&d&&fence==d.gpuSubmissionFence();};
    assets->repeatSamplingCertified=true;
    auto profiles=std::make_shared<TerrainControlMacroPalette>();
    macro::MaterialProfile profile;profile.mode=macro::MaterialMode::NormalHeight;
    profile.heightTex=0;profile.tileMetresU=profile.tileMetresV=8.f;
    profile.maxDisplacementMetres=.25f;profile.appearance.strength=0.f;
    auto tile=std::make_shared<macro::NormalHeightTile>();
    tile->width=tile->height=4;tile->explicitHeight=true;tile->normals.resize(16,float3{0,0,1});
    std::vector<uint8_t> red(16);
    for(size_t i=0;i<red.size();++i){
        red[i]=uint8_t(180+(i%4)*20);
        tile->heights.push_back((float(red[i])*(2.f/255.f)-1.f)*profile.maxDisplacementMetres);
    }
    profiles->slots[0]=TerrainControlMacroSlot{"terrain-pbr/residual",7,profile,tile};
    std::vector<uint8_t> overlayRed(16);
    if(mixed){
        auto overlayProfile=profile;
        overlayProfile.tileMetresU=overlayProfile.tileMetresV=16.f;
        overlayProfile.maxDisplacementMetres=.18f;
        auto overlay=std::make_shared<macro::NormalHeightTile>();
        overlay->width=overlay->height=4;overlay->explicitHeight=true;overlay->normals.resize(16,float3{0,0,1});
        for(size_t i=0;i<overlayRed.size();++i){
            overlayRed[i]=uint8_t(170+(i/4)*24);
            overlay->heights.push_back((float(overlayRed[i])*(2.f/255.f)-1.f)*overlayProfile.maxDisplacementMetres);
        }
        profiles->slots[17]=TerrainControlMacroSlot{"terrain-pbr/residual-overlay",19,overlayProfile,overlay};
    }
    assets->macroPalette=profiles;
    TerrainMacroReliefUpload upload;
    require(buildTerrainMacroReliefUpload(profiles,upload),"explicit canonical signed relief");
    const auto reliefTexture=d.createTexture(terrainMacroReliefTextureDesc(upload.layout));
    assets->macroRelief=uploadTerrainMacroRelief(d,reliefTexture,upload);
    require(bool(assets->macroRelief),"complete signed relief upload");
    auto material=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,{});
    require(material&&material->macroAppearance,"geometry chart available with zero albedo strength");
    auto heights=std::make_shared<TerrainDisplacementAssets>();
    heights->materialAssets=assets;heights->linearHeightSourceCertified=true;
    heights->slots[0].amplitudeMetres=.25f;
    heights->slots[0].mips={{4,4,std::make_shared<const std::vector<uint8_t>>(red)},
        {2,2,std::make_shared<const std::vector<uint8_t>>(4,210)},
        {1,1,std::make_shared<const std::vector<uint8_t>>(1,210)}};
    if(mixed){
        heights->slots[17].amplitudeMetres=.18f;
        heights->slots[17].mips={{4,4,std::make_shared<const std::vector<uint8_t>>(overlayRed)},
            {2,2,std::make_shared<const std::vector<uint8_t>>(4,206)},
            {1,1,std::make_shared<const std::vector<uint8_t>>(1,206)}};
    }
    const uint32_t expectedSlots=1u|(mixed?(1u<<17):0u);
    auto proof=certifyTerrainDisplacementResidual(heights);
    require(proof&&proof->slots()==expectedSlots&&proof->relief()==assets->macroRelief,
            "asset-time exact source and amplitude proof for each participating slot");
    auto foreign=std::make_shared<TerrainDisplacementAssets>(*heights);
    foreign->slots[0].amplitudeMetres=.5f;
    auto partial=certifyTerrainDisplacementResidual(foreign);
    require((mixed?bool(partial)&&partial->slots()==(1u<<17):!partial)&&
            !terrainDisplacementResidualMatches(proof,foreign,material),"foreign amplitude/source refused per slot");
    foreign->slots[0].amplitudeMetres=.25f;auto changed=red;changed[0]^=1;
    foreign->slots[0].mips[0].red=std::make_shared<const std::vector<uint8_t>>(changed);
    partial=certifyTerrainDisplacementResidual(foreign);
    require(mixed?bool(partial)&&partial->slots()==(1u<<17):!partial,
            "different actual red source refused per slot");
    TerrainDisplacementSettings settings;settings.terrainTileSpanCm=800;settings.seamFadeCells=1;settings.strength=.6f;
    auto unproven=prepareGeometryClipmapDisplacement(plan,1,material,heights,settings);
    auto displaced=prepareGeometryClipmapDisplacement(plan,1,material,heights,settings,proof);
    require(unproven&&displaced&&displaced->residual==proof&&displaced->strength==.6f,
            "exact displacement publication retains proof and strength");
    auto ordinary=r.prepare(d,pages,1,plan,kGeometryClipmapMaxHeightTexels,unproven);
    require(ordinary&&!ordinary->residualReference&&r.preparePbr(ordinary,material,{}),
            "uncertified displacement unchanged");
    auto broad=identity();broad[0]=broad[5]=.01f;broad[10]=0;broad[14]=.5f;
    require(!r.prepareMacroGrains(ordinary,material,{},broad,{0,1,0},false),
            "no full-height trace on uncertified displaced geometry");
    const auto writes=d.writes;
    auto view=r.prepare(d,pages,1,plan,kGeometryClipmapMaxHeightTexels,displaced);
    require(view&&view->residualReference&&d.writes==writes+plan.count+1&&
            r.stats().residualReferenceUploads==1,"one additional budgeted original-height slice");
    require(r.preparePbr(view,material,{})&&r.prepareMacroReplay(view,material,{}),
            "residual ordinary fallback and scratch preflight");
    require(!r.prepareMacroGrains(view,material,{},broad,{0,1,0},false,true),
            "transition residual refused");
    auto residual=r.prepareMacroGrains(view,material,{},broad,{0,1,0},false);
    require(residual&&residual->residual==proof&&residual->uniforms.slots[0].pigment[2]==2.f&&
            residual->uniforms.slots[0].pigment[3]==.6f&&residual->uniforms.slots[0].shape[3]==1.f,
            "exact residual U6 uses proof/strength/pin width");
    if(mixed)require(residual->uniforms.slots[17].pigment[2]==2.f&&
            residual->uniforms.slots[17].pigment[3]==.6f&&
            residual->uniforms.slots[17].appearance.keys[3]!=residual->uniforms.slots[0].appearance.keys[3],
            "two certified residual sources retain distinct exact layers and shared strength");
    TextureDesc sd{};sd.width=sd.height=16;sd.format=PixelFormat::Depth;sd.renderTarget=true;sd.mipLevels=1;
    auto shadow=d.createTexture(sd);auto sun=[&]{d.setTexture(0,shadow);};
    std::vector<GeometryClipmapReplayDraw> records;
    const auto oldBuffers=d.bufferCreates,oldWrites=d.writes;
    d.beginPass({});
    require(r.draw(d,view,broad,{},GeometryClipmapGpuPass::Colour,0.f,{.28f,.36f,.19f},
        material,sun,nullptr,[&](const auto& item){records.push_back(item);},residual),"record exact residual native route");
    const auto height=d.boundTextures[1];const auto& payload=d.heightPayloads.at(height.id);
    const size_t count=size_t(4*plan.quarterCells+1)*(4*plan.quarterCells+1);
    require(payload.size()==count*(plan.count+1)&&d.textures.at(height.id).arrayLayers==int(plan.count+1),
            "same R32F atlas with extra finest reference layer");
    for(size_t i=0;i<base->metres.size();++i)
        require(payload[i]==base->metres[i]+displaced->metres[i],"actual selected combined heights unchanged");
    for(size_t i=0;i<count;++i)
        require(payload[count*plan.count+i]==base->metres[i],"exact pre-displacement finest heights");
    require(records.size()==plan.count&&records.front().grains&&records.front().uniforms.mask[3]==int(plan.count),
            "only actual finest draw publishes reference layer index");
    for(size_t i=1;i<records.size();++i)require(records[i].uniforms.mask[3]==0,"coarser rings remain ordinary");
    d.endPass();
    for(int phase=0;phase<3;++phase){
        const bool native=phase==0;macro::TileModelUniforms tileUniform{};
        tileUniform.owner[3]=phase==2?0.f:1.f;
        d.beginPass({});
        for(const auto& item:records)
            require(r.bindMacroReplay(d,view,{},material,item,tileUniform,native,[&]{sun();return true;},residual)&&
                    d.boundTextures[1]==height&&d.boundTextures[14]==reliefTexture,
                    "exact residual scratch uses original paired atlas and same source");
        auto invalid=records.front();invalid.uniforms.mask[3]=0;
        require(!r.bindMacroReplay(d,view,{},material,invalid,tileUniform,native,[&]{sun();return true;},residual),
                "forged residual layer provenance refused");
        d.endPass();
    }
    require(d.bufferCreates==oldBuffers&&d.writes==oldWrites,"residual draw/replay allocate no mesh or upload");
    residual.reset();view.reset();ordinary.reset();displaced.reset();unproven.reset();material.reset();atlas.reset();
    d.fence=0;d.completed=1;
    require(r.shutdown(d)&&f.atlas->shutdown(d)&&f.phase->shutdown(d)&&f.far->shutdown(d),"residual fenced shutdown");
    d.destroyTexture(shadow);d.destroyTexture(reliefTexture);
    d.destroyTexture(assets->arrays.baseAo);d.destroyTexture(assets->arrays.normalRoughness);d.destroyTexture(assets->arrays.height);
    require(d.textures.empty()&&d.acquireGpuAllocationBudget()->stats().charged()==0,"no residual atlas budget leak");
}

void testResidualReliefRay(){
    using namespace macro;
    CombinedReliefIntersection hit{11.,12.};
    ResidualReliefRay ray{.02,.1,.5,1.,.004,.01,.8,.6,1.,0.,.1};
    const auto h=[](double t){return .012+.04*t;};
    const double root=(.5*.012-.004)/(.8+.01-.5*.04);
    require(intersectResidualRelief(ray,h,hit)==CombinedReliefStatus::Hit&&
            hit.distance<=root&&hit.upper>=root,"actual interpolated displacement is subtracted along ray");
    ray.applied=.006;ray.appliedRate=0.;hit={11.,12.};
    require(intersectResidualRelief(ray,[](double){return .012;},hit)==CombinedReliefStatus::Miss&&
            hit.distance==11.&&hit.upper==12.,"fully represented height adds no second relief");
    ray.applied=0.;ray.appliedRate=-2.;
    require(intersectResidualRelief(ray,h,hit)==CombinedReliefStatus::Unsupported,
            "uncertified nonmonotone displaced ray refused");
    // A negative residual at t=0 does not exclude a closer positive lobe.
    ResidualReliefRay nonmonotone{.02,8.,.5,1.,.004,0.,.8,.6,1.,0.,.1};
    const auto lobe=[](double t){return std::max(-.01,.018-6.*std::abs(t-.006));};
    const double closest=.006+.0002/3.8;
    hit={11.,12.};
    require(intersectBoundedResidualRelief(nonmonotone,lobe,hit)==CombinedReliefStatus::Hit&&
            hit.distance<=closest&&hit.upper>=closest,
            "bounded residual finds a positive lobe after a negative starting sample");
    nonmonotone.clearance=.0001;hit={11.,12.};
    require(intersectBoundedResidualRelief(nonmonotone,lobe,hit)==CombinedReliefStatus::Unsupported&&
            hit.distance==11.&&hit.upper==12.,"clipped nonmonotone residual refused");
    using Phase=macro::TileModelPass;
    for(bool vt:{false,true})for(bool far:{false,true})
        for(Phase phase:{Phase::None,Phase::NativeCentre,Phase::Base,Phase::Candidate}){
            const auto shader=shaders::geometryClipmapMacroResidualShaderSource(false,vt,far,phase);
            const bool trace=phase!=Phase::Base;
            require(shader.vertex.find("sampleHeight(grid,ivec2(u_atlas.xy),u_mask.w,side)")!=std::string::npos&&
                    shader.fragment.find("value=r.scaleHeight*h-r.applied-r.rise*t;")!=std::string::npos&&
                    shader.metal.find("value=r.scaleHeight*h-r.applied-r.rise*t;")!=std::string::npos&&
                    shader.fragment.find("terrainMacroResidualSourceHeight(tex14")!=std::string::npos&&
                    shader.metal.find("terrainMacroResidualSourceHeight(tex14")!=std::string::npos&&
                    shader.fragment.find("terrainControlHeightBlend(r.weight,a,b,r.blendStrength)")!=std::string::npos&&
                    shader.metal.find("terrainControlHeightBlend(r.weight,a,b,r.blendStrength)")!=std::string::npos&&
                    shader.fragment.find("macroStepBoundedRelief(search,mid,witness)")!=std::string::npos&&
                    shader.metal.find("macroStepBoundedRelief(search,mid,witness)")!=std::string::npos&&
                    (shader.fragment.find("hit=terrainMacroTraceResidual")!=std::string::npos)==trace&&
                    (shader.metal.find("hit=terrainMacroTraceResidual")!=std::string::npos)==trace&&
                    (shader.fragment.find("gl_FragDepth=macroTerrainDepth")!=std::string::npos)==trace&&
                    (shader.metal.find("[[depth(any)]]")!=std::string::npos)==trace,
                    "residual phase source and immutable reference ABI");
        }
}

void testTerrainMacroSplitChart(){
    // Independent exact rational reference cases for binary32 cell
    // widths; negative coordinates use mathematical floor modulo 2^32.
    struct Case {int64_t cm;float width;uint32_t id;float phase;};
    const Case cases[]={
        {-2000000000,1e-6f,1662646976u,.8540300726890564f},
        {2000000000,1e-6f,2632320319u,.1459699273109436f},
        {-1,1e-6f,4294957295u,.9999747276306152f},
        {1,1e-6f,10000u,.000025247572921216488f},
        {-2000000000,.0005f,2949674859u,.8979619741439819f},
        {2000000000,.0005f,1345292436u,.10203802585601807f},
        {-1,.0005f,4294967276u,9.499489692643692e-7f},
        {1,.0005f,19u,.9999990463256836f},
        {-2000000000,.0009765625f,994836480u,0.f},
        {2000000000,.0009765625f,3300130816u,0.f},
        {-1,.0009765625f,4294967285u,.7599999904632568f},
        {1,.0009765625f,10u,.23999999463558197f},
        {-1,1000.f,4294967295u,.9999899864196777f}
    };
    for(const auto& item:cases){
        uint32_t id=0;float phase=0;
        require(splitTerrainMacroGrainAxis(item.cm,item.width,id,phase)&&
                id==item.id&&std::abs(phase-item.phase)<=6e-8f,
                "exact large-world floor and fractional phase");
    }
    uint32_t id=17;float phase=.25f;
    require(!splitTerrainMacroGrainAxis(INT64_MIN,.0005f,id,phase)&&id==17&&phase==.25f,
            "invalid coordinate preserves split output");
    TerrainControlMacroPalette palette;
    palette.chartXcm=-1000000000;palette.chartZcm=1000000000;
    macro::MaterialProfile p;p.mode=macro::MaterialMode::Granular;
    p.grain.cellMetres=.0005f;
    palette.slots[2]=TerrainControlMacroSlot{"terrain-pbr/grain",21,p,{}};
    const auto packed=packTerrainControlMacroGrains(palette,3,false,{0,1,0},false,true,
        {1000000000,0,-1000000000});
    require(packed&&packed->charts[2].cell[0]==1345292436u&&
            packed->charts[2].cell[1]==2949674859u&&
            packed->charts[1].cell[0]==0u&&packed->charts[1].phase[0]==0.f,
            "exact per-slot split chart and inert absent slot");
    auto rebased=*packed;
    require(packTerrainMacroGrainCharts(rebased,palette,{999999999,0,-999999999}),
            "same authored chart across render origin change");
    // Same physical site sufficiently far from a grain boundary. GPU
    // reconstructs only local float cell coordinates and uint32 identity.
    const auto site=[](const TerrainMacroGrainChart& chart,float local){
        const float q=local/.0005f+chart.phase[0];
        return std::pair{chart.cell[0]+uint32_t(int32_t(std::floor(q))),q-std::floor(q)};
    };
    const auto a=site(packed->charts[2],.0001f),b=site(rebased.charts[2],.0101f);
    require(a.first==b.first&&std::abs(a.second-b.second)<1e-5f,
            "grain hash identity and local phase survive rebase");
    using Phase=macro::TileModelPass;
    for(bool seam:{false,true})for(bool vt:{false,true})for(bool far:{false,true})
        for(bool relief:{false,true})for(bool residual:{false,true}){
            if(residual&&(!relief||seam))continue;
            for(Phase pass:{Phase::None,Phase::NativeCentre,Phase::Base,Phase::Candidate}){
                const auto shader=shaders::geometryClipmapMacroDetailShaderSource(seam,vt,far,pass,relief,residual);
                const auto original=residual?shaders::geometryClipmapMacroResidualShaderSource(seam,vt,far,pass):
                    relief?shaders::geometryClipmapMacroReliefShaderSource(seam,vt,far,pass):
                           shaders::geometryClipmapMacroGrainShaderSource(seam,vt,far,pass);
                require(shader.vertex==original.vertex&&
                    shader.fragment.find("TerrainMacroGrainChart u_grainCharts[32]")!=std::string::npos&&
                    shader.metal.find("TerrainMacroGrainChart charts[32]")!=std::string::npos,
                    "exact final analytical terrain chart ABI, unchanged vertex");
                if(!residual)require(
                    shader.fragment.find("ivec2 c=ivec2(originCell+uvec2(origin+ivec2(x,y)))")!=std::string::npos&&
                    shader.metal.find("as_type<int2>(originCell+as_type<uint2>(origin+int2(x,y)))")!=std::string::npos,
                    "stable unsigned grain lattice identity");
                const bool colour=!residual&&(pass==Phase::None||pass==Phase::Candidate);
                require((shader.fragment.find("s.base=terrainMacroGrainAlbedo(s.base,macroRawBase,terrainPigmentHit,")!=std::string::npos)==colour&&
                    (shader.metal.find("s.base=terrainMacroGrainAlbedo(s.base,macroRawBase,terrainPigmentHit,")!=std::string::npos)==colour,
                    "grain pigment only for visible colour phases");
                if(colour)require(shader.fragment.find("terrainPigmentValid=hit.grainHit")!=std::string::npos&&
                    shader.fragment.find("pigmentKeys.x=mg.keys.x")!=std::string::npos&&
                    shader.fragment.find("macroRawBase=s.base;")!=std::string::npos,
                    "actual hit identity, original albedo, no second chart refinement");
            }
        }
}

void testTerrainMacroGrainSource(){
    TerrainControlMacroPalette palette;
    macro::MaterialProfile p;
    p.mode=macro::MaterialMode::Granular;p.grain.seed=1234567;
    p.appearance.strength=.6f;
    palette.slots[2]=TerrainControlMacroSlot{"terrain-pbr/grain",21,p,{}};
    palette.slots[3]=TerrainControlMacroSlot{"terrain-pbr/with-relief",22,p,
        std::make_shared<const macro::NormalHeightTile>()};
    p.maxDetail=2;
    palette.slots[4]=TerrainControlMacroSlot{"terrain-pbr/capped",23,p,{}};
    const auto u=packTerrainControlMacroGrains(palette,3,false,{0,1,0},false,true);
    require(u&&u->slots[2].grain[0]==palette.slots[2]->profile.grain.cellMetres&&
            u->slots[2].appearance.metric[0]==1.f&&u->slots[2].appearance.metric[1]==1.f&&
            u->slots[2].appearance.keys[0]==macro::appearanceSeed(1234567,0)&&
            u->slots[2].shape[2]==1.f&&u->slots[2].view[3]==0.f&&
            u->slots[0].grain[0]==0&&u->slots[3].grain[0]==0&&u->slots[4].grain[0]==0,
            "canonical grain ABI; absent, baked relief and capped slots remain ordinary");
    require(!packTerrainControlMacroGrains(palette,2,false,{0,1,0},false,true)&&
            !packTerrainControlMacroGrains(palette,3,true,{0,1,0},false,true)&&
            !packTerrainControlMacroGrains(palette,3,false,{0,0,0},false,true),
            "grain view admission refuses capped/displaced/invalid ray");
    using Phase=macro::TileModelPass;
    for(bool seam:{false,true})for(bool vt:{false,true})for(bool far:{false,true}){
        const auto ordinary=shaders::geometryClipmapMacroShaderSource(seam,vt,far);
        for(Phase phase:{Phase::None,Phase::NativeCentre,Phase::Base,Phase::Candidate}){
            const auto shader=shaders::geometryClipmapMacroGrainShaderSource(seam,vt,far,phase);
            const bool main=phase==Phase::None,base=phase==Phase::Base,native=phase==Phase::NativeCentre;
            const auto expected=main?ordinary:
                shaders::geometryClipmapMacroReplayShaderSource(seam,vt,far,true,native);
            require(shader.vertex==expected.vertex&&
                shader.fragment.find("uniform U6 { TerrainMacroGrainSlot")!=std::string::npos&&
                shader.metal.find("macroGrains [[buffer(7)]]")!=std::string::npos&&
                shader.fragment.find("macroControlValid&&terrainMacroGrainEligible")!=std::string::npos&&
                shader.metal.find("macroControlValid&&terrainMacroGrainEligible")!=std::string::npos,
                "same selected vertex, U6 and actual per-fragment controls");
            require((shader.fragment.find("MacroRayHit hit=macroTraceGrains")!=std::string::npos)==!base&&
                (shader.metal.find("MacroRayHit hit=macroTraceGrains")!=std::string::npos)==!base&&
                (shader.fragment.find("gl_FragDepth=macroTerrainDepth")!=std::string::npos)==!base&&
                (shader.metal.find("[[depth(any)]]")!=std::string::npos)==!base,
                "same ray in native/main/candidate, ordinary base depth");
            if(phase==Phase::Candidate)require(
                shader.fragment.find("macroTerrainHit=hit.hit&&hit.grainHit&&hit.traceComplete")!=std::string::npos&&
                shader.fragment.find("macroTerrainHit?1.0:0.0")!=std::string::npos&&
                shader.metal.find("macroTerrainHit?1.0f:0.0f")!=std::string::npos,
                "only completed analytic hits certify candidates");
            if(native||base)require(
                shader.fragment.find("macroTerrainEligible?2.0:1.0")!=std::string::npos&&
                shader.metal.find("macroTerrainEligible?2.0f:1.0f")!=std::string::npos,
                "eligibility is per-fragment, not per-command");
        }
    }
}

void testCombinedReliefRay(){
    using namespace macro;
    CombinedReliefIntersection hit{11.,12.};
    const CombinedReliefRay ray{.02,.1,.8,.6,1.};
    const auto linear=[](double t){return .004+.05*t;};
    require(intersectCombinedRelief(ray,linear,hit)==CombinedReliefStatus::Hit&&
            hit.distance<=.004/.75&&hit.upper>=.004/.75&&hit.upper-hit.distance<1e-6,
            "unique positive root in bounded combined field");
    hit={11.,12.};
    require(intersectCombinedRelief(ray,[](double){return -.001;},hit)==CombinedReliefStatus::Miss&&
            hit.distance==11.&&hit.upper==12.,"negative field preserves ordinary depth");
    require(intersectCombinedRelief({.02,3.,.8,.6,1.},linear,hit)==CombinedReliefStatus::Unsupported,
            "nonmonotone grazing ray refused");
    require(intersectCombinedRelief({.02,0.,.8,.6,.001},[](double){return .01;},hit)==CombinedReliefStatus::Incomplete,
            "clipped ray never publishes a partial nearest hit");
    require(intersectCombinedRelief(ray,[](double){return std::numeric_limits<double>::quiet_NaN();},hit)==CombinedReliefStatus::Incomplete&&
            hit.distance==11.&&hit.upper==12.,"nonfinite field preserves result");
}

void testBoundedReliefSearch(){
    using namespace macro;
    CombinedReliefIntersection hit{11.,12.};
    const BoundedReliefSearchParams p{.9,1.0001,0.,.00009};
    const auto twoLobes=[](double t){return std::max(.08-std::abs(t-.18),.1-std::abs(t-.5));};
    require(searchBoundedRelief(p,twoLobes,hit)==CombinedReliefStatus::Hit&&
            hit.distance<=.6&&hit.upper>=.6&&hit.upper-hit.distance<=p.tolerance,
            "rightmost bounded root even when initial sample is negative");
    hit={11.,12.};
    require(searchBoundedRelief(p,[](double){return -1.;},hit)==CombinedReliefStatus::Miss&&
            hit.distance==11.&&hit.upper==12.,"certified empty envelope preserves ordinary surface");
    require(searchBoundedRelief({1.,1e12,0.,.0001},[](double t){return -.001-t;},hit)==
            CombinedReliefStatus::Incomplete&&hit.distance==11.&&hit.upper==12.,
            "exhausted interval budget cannot publish a partial candidate");
    require(searchBoundedRelief(p,[](double t){return t>.89?-.1:
            std::numeric_limits<double>::quiet_NaN();},hit)==CombinedReliefStatus::Incomplete&&
            hit.distance==11.&&hit.upper==12.,"nonfinite sample cannot publish");
    BoundedReliefSearchParams refused;
    require(!prepareBoundedReliefSearch({.02,4.,.8,.6,.001},0.,refused),
            "complete nonmonotone envelope cannot be clipped");
}

void testTerrainMacroReliefSource(){
    auto palette=std::make_shared<TerrainControlMacroPalette>();
    auto a=std::make_shared<macro::NormalHeightTile>();
    a->width=3;a->height=2;
    a->heights={-.002f,-.001f,0.f,.001f,.002f,.0003f};
    a->normals.resize(a->heights.size(),float3{0,0,1});
    auto b=std::make_shared<macro::NormalHeightTile>();
    b->width=2;b->height=4;b->explicitHeight=true;
    b->heights={0.f,.001f,.002f,-.002f,-.001f,0.f,.0002f,-.0002f};
    b->normals.resize(b->heights.size(),float3{0,0,1});
    macro::MaterialProfile p;
    p.mode=macro::MaterialMode::Normal;
    p.appearance.strength=0.f;
    palette->slots[2]=TerrainControlMacroSlot{"terrain-pbr/derived",12,p,a};
    p.mode=macro::MaterialMode::NormalHeight;p.heightTex=0;
    palette->slots[19]=TerrainControlMacroSlot{"terrain-pbr/authored",19,p,b};
    TerrainMacroReliefUpload upload;
    require(buildTerrainMacroReliefUpload(palette,upload)&&validTerrainMacroReliefUpload(upload)&&
            upload.layout.width==3&&upload.layout.height==4&&upload.layout.layers==2&&
            upload.layout.layer[2]==1&&upload.layout.layer[19]==2&&upload.bytes.size()==96,
            "heterogeneous native height charts retain exact logical dimensions");
    const auto at=[&](uint32_t layer,uint32_t x,uint32_t y){
        const auto i=((size_t(layer)*upload.layout.height+y)*upload.layout.width+x)*4;
        return macro::decodeDerivedRelief(upload.bytes[i],upload.bytes[i+1],p.maxDisplacementMetres);
    };
    for(uint32_t y=0;y<a->height;++y)for(uint32_t x=0;x<a->width;++x)
        require(std::abs(at(0,x,y)-a->heights[y*a->width+x])<=p.maxDisplacementMetres/32767.f,
                "derived height quantization bound");
    for(uint32_t y=0;y<b->height;++y)for(uint32_t x=0;x<b->width;++x)
        require(std::abs(at(1,x,y)-b->heights[y*b->width+x])<=p.maxDisplacementMetres/32767.f,
                "explicit height quantization bound");
    require(at(0,0,3)==0.f&&at(1,2,0)==0.f,"padding is zero, not resampled chart");
    std::array<std::array<float,2>,32> slope{};
    require(terrainMacroReliefSlopeBounds(upload,slope)&&slope[0][0]==0&&slope[0][1]==0,
            "signed array publishes only authored logical chart bounds");
    const auto checkSlopes=[&](uint32_t slot,uint32_t layer,uint32_t width,uint32_t height){
        for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){
            require(std::abs(at(layer,(x+1)%width,y)-at(layer,x,y))*float(width)<=slope[slot][0]&&
                    std::abs(at(layer,x,(y+1)%height)-at(layer,x,y))*float(height)<=slope[slot][1],
                    "quantized periodic neighbor difference including wrap");
        }
    };
    checkSlopes(2,0,a->width,a->height);checkSlopes(19,1,b->width,b->height);
    auto tampered=upload;tampered.bytes[1]^=1;
    require(!validTerrainMacroReliefUpload(tampered)&&
            !terrainMacroReliefSlopeBounds(tampered,slope),"altered encoded relief bytes rejected");
    auto alias=upload.layout;alias.layer[19]=1;
    require(!validTerrainMacroReliefLayout(alias),"duplicate physical layer rejected");
    macro::AnalyticGpuParams q;
    require(packTerrainMacroReliefSlot(upload.layout,19,2,{0,1,0},false,true,q)&&
            q.appearance.keys[2]==2&&q.appearance.keys[3]==2&&q.shape[0]==2&&q.shape[1]==4&&
            q.grain[0]==1.f&&q.grain[3]==p.maxDisplacementMetres,
            "canonical height U6 with exact original extent and signed encoding");
    TerrainControlMacroGrainGpuUniforms demand{};
    require(terrainControlMacroTileRate(demand)==0,"empty publication has no demand");
    demand.slots[19]=q;
    require(terrainControlMacroTileRate(demand)==2,"continuous relief requests 2x2 samples");
    macro::MaterialProfile granular;granular.mode=macro::MaterialMode::Granular;
    require(macro::packAnalyticGpu(granular,{0,1,0},false,true,demand.slots[3])&&
            terrainControlMacroTileRate(demand)==4,"grain and relief demand uses max rate");
    require(!packTerrainMacroReliefSlot(upload.layout,19,1,{0,1,0},false,true,q)&&
            !packTerrainMacroReliefSlot(upload.layout,0,3,{0,1,0},false,true,q),
            "absent and capped relief rejected");
    // Composite promotion must keep the original logical dimensions,
    // height slopes and blend certificate while preserving canonical
    // grain geometry. Macro2 and ordinary height profiles stay substrate.
    auto compositePalette=std::make_shared<TerrainControlMacroPalette>(*palette);
    auto& cs=*compositePalette->slots[2];
    cs.profile.mode=macro::MaterialMode::Granular;
    cs.profile.grain.seed=817;
    auto compositeLayout=upload.layout;compositeLayout.palette=compositePalette;
    macro::AnalyticGpuParams substrate{};
    require(packTerrainMacroReliefSlot(compositeLayout,2,3,{0,1,0},false,true,substrate),
            "composite substrate record");
    substrate.grain[1]=.012f;substrate.grain[2]=.023f;substrate.shape[3]=16.f;
    auto cap2=substrate;
    require(!promoteTerrainMacroCompositeSlot(compositeLayout,2,2,{0,1,0},false,true,cap2)&&
            std::memcmp(&cap2,&substrate,sizeof substrate)==0,"Macro2 keeps continuous substrate");
    auto composite=substrate;
    require(promoteTerrainMacroCompositeSlot(compositeLayout,2,3,{0,1,0},false,true,composite)&&
            composite.appearance.keys[3]==1u&&composite.pigment[2]==1.f&&composite.pigment[3]==16.f&&
            composite.appearance.detail[0]==3.f&&composite.appearance.detail[1]==2.f&&
            composite.appearance.detail[2]==.012f&&composite.appearance.detail[3]==.023f&&
            composite.grain[0]==cs.profile.grain.cellMetres&&composite.shape[3]==cs.profile.maxDisplacementMetres,
            "canonical grain and original substrate share one terrain U6 slot");
    TerrainControlMacroGrainGpuUniforms compositeDemand{};
    compositeDemand.slots[2]=composite;
    require(terrainControlMacroTileRate(compositeDemand)==4,"composite requests Macro3 rate");
    const auto chart=packTerrainControlMacroAppearance(*palette,{},2);
    require(chart&&chart->slots[2].detail[0]==0.f&&chart->slots[19].detail[0]==0.f,
            "height geometry does not require procedural albedo");
    using Phase=macro::TileModelPass;
    for(bool seam:{false,true})for(bool vt:{false,true})for(bool far:{false,true})
        for(Phase phase:{Phase::None,Phase::NativeCentre,Phase::Base,Phase::Candidate}){
            const auto shader=shaders::geometryClipmapMacroReliefShaderSource(seam,vt,far,phase);
            const auto grain=shaders::geometryClipmapMacroGrainShaderSource(seam,vt,far,phase);
            const bool trace=phase!=Phase::Base;
            require(shader.vertex==grain.vertex&&
                    shader.fragment.find("sampler2DArray tex14")!=std::string::npos&&
                    shader.fragment.find("ivec2 size=ivec2(shape.xy)")!=std::string::npos&&
                    shader.fragment.find("texelFetch(heightTex,ivec3(p,layer),0)")!=std::string::npos&&
                    shader.metal.find("tex14 [[texture(14)]]")!=std::string::npos&&
                    shader.metal.find("heightTex.read(uint2(p),layer,0)")!=std::string::npos,
                    "canonical bilinear traversal uses logical chart extent inside padded array");
            require((shader.fragment.find("hit=macroTraceHeight")!=std::string::npos)==trace&&
                    (shader.metal.find("hit=macroTraceHeight")!=std::string::npos)==trace&&
                    (shader.fragment.find("gl_FragDepth=macroTerrainDepth")!=std::string::npos)==trace&&
                    (shader.metal.find("[[depth(any)]]")!=std::string::npos)==trace&&
                    shader.fragment.find("if(macroTerrainGrainHit)normal=macroRotateNormal")!=std::string::npos,
                    "continuous relief same-ray phases preserve authored shading and base depth");
            require(shader.fragment.find("terrainControlHeightBlend(r.weight,a.y,b.y,r.strength)")!=std::string::npos&&
                    shader.metal.find("terrainControlHeightBlend(r.weight,a.y,b.y,r.strength)")!=std::string::npos&&
                    shader.fragment.find("macroCombinedRequested?macroCombinedEligible")!=std::string::npos&&
                    shader.metal.find("macroCombinedRequested?macroCombinedEligible")!=std::string::npos&&
                    shader.fragment.find("!blendHeightDirect||r.a.blendSlope<0.0")!=std::string::npos&&
                    shader.metal.find("!blendHeightDirect||r.a.blendSlope<0.0f")!=std::string::npos&&
                    shader.fragment.find(vt?"(u_virtualLayers[int(macroSlot)].z==-1||u_virtualLayers[int(macroSlot)].w==1)&&(u_virtualLayers[int(c.overlaySlot)].z==-1||u_virtualLayers[int(c.overlaySlot)].w==1)":
                                            "bool macroBlendHeightDirect=true;")!=std::string::npos&&
                    shader.metal.find(vt?"(v.virtualLayers[macroSlot].z==-1||v.virtualLayers[macroSlot].w==1)&&(v.virtualLayers[c.overlaySlot].z==-1||v.virtualLayers[c.overlaySlot].w==1)":
                                         "bool macroBlendHeightDirect=true;")!=std::string::npos&&
                    shader.fragment.find("macroBlendHeightDirect,ms,")!=std::string::npos&&
                    shader.metal.find("macroBlendHeightDirect,ms,")!=std::string::npos,
                    "combined field uses canonical blend and actual two-slot height route");
            require((shader.fragment.find("u_virtualLayers[int(macroSlot)].z==-1")!=std::string::npos)==vt&&
                    (shader.metal.find("v.virtualLayers[macroSlot].z==-1")!=std::string::npos)==vt,
                    "direct variants do not reference an absent VT uniform block");
            require((shader.fragment.find("hit=terrainMacroTraceCombined")!=std::string::npos)==trace&&
                    (shader.metal.find("hit=terrainMacroTraceCombined")!=std::string::npos)==trace&&
                    (shader.fragment.find("if(!macroCombinedRequested){dx*=stretch;dy*=stretch;}")!=std::string::npos)==trace&&
                    (shader.metal.find("if(!macroCombinedRequested){dx*=stretch;dy*=stretch;}")!=std::string::npos)==trace,
                    "combined ray only in trace phases and fixed gradients at final PBR hit");
            require((shader.fragment.find("hit=terrainMacroTraceAnchoredGrains")!=std::string::npos)==trace&&
                    (shader.metal.find("hit=terrainMacroTraceAnchoredGrains")!=std::string::npos)==trace&&
                    shader.fragment.find("centreWorld=(U*centre.x+V*centre.y).xz*grain.x")!=std::string::npos&&
                    shader.metal.find("centreWorld=(U*centre.x+V*centre.y).xz*grain.x")!=std::string::npos&&
                    shader.fragment.find("terrainMacroSubstrateSlot(u_terrainGrains[int(c.overlaySlot)])")!=std::string::npos&&
                    shader.metal.find("terrainMacroSubstrateSlot(macroGrains.slots[c.overlaySlot])")!=std::string::npos,
                    "stable anchored grain union and same mixed substrate fallback");
        }
}

void testTerrainMacroRayVisibility(){
    using namespace aiverse::terrain;
    PbrFixture f;auto& d=f.geometry.d;auto& r=f.geometry.owner;
    d.info_.backend=Backend::Metal;d.info_.clipDepthZeroToOne=true;d.fence=1;
    require(r.initialize(d,PixelFormat::RGBA16F),"terrain ray owner");
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 25;},64);pages.advance({1,1});
    auto view=r.prepare(d,pages,1,planGeometryClipmap(r.settings(),0,0));
    require(bool(view),"ray base lattice");
    auto mask=std::make_shared<GeometryClipmapMaskedPlan>();
    mask->window=view->window;mask->coverageVersion=1;mask->tileSpanCm=400;
    mask->reason=GeometryClipmapRouteReason::Selected;mask->suppressed={{0,0}};
    mask->clipmapTriangles=2;
    for(const auto& v:std::array<GeometryClipmapSeamPoint,4>{{{0,0,.25f},{400,0,.25f},
            {400,400,.25f},{0,400,.25f}}})mask->transition.vertices.push_back(geometryClipmapTransitionVertex(v));
    mask->transition.indices={0,2,1,0,3,2};
    require(r.prepareMasked(view,mask),"ray selected seam");
    TerrainMaterialPalette palette;
    palette[0]=TerrainMaterialSlot{"soil",100};palette[1]=TerrainMaterialSlot{"rock",100};
    palette[2]=TerrainMaterialSlot{"grain",100};
    TerrainControlMap control(400,palette,packTerrainControl({0,0,0,0,3,true}));
    auto assets=std::make_shared<TerrainControlPbrAssets>();
    TextureDesc td{};td.width=td.height=2;td.dimension=TextureDimension::Texture2DArray;
    td.arrayLayers=3;td.mipLevels=2;td.repeat=true;td.format=PixelFormat::RGBA8_sRGB;
    assets->arrays.baseAo=d.createTexture(td);
    td.format=PixelFormat::RGBA8;assets->arrays.normalRoughness=d.createTexture(td);
    td.format=PixelFormat::R8;assets->arrays.height=d.createTexture(td);
    assets->resolved={{"soil",{0,0,0}},{"rock",{1,1,1}},{"grain",{2,2,2}}};
    assets->retain=std::make_shared<int>(1);assets->repeatSamplingCertified=true;
    assets->macroHeightBlendLinearCertified=true;
    assets->markUsed=[&](Device& dev,uint64_t fence){return &dev==&d&&fence==d.fence;};
    auto profiles=std::make_shared<TerrainControlMacroPalette>();assets->macroPalette=profiles;
    macro::MaterialProfile p;p.mode=macro::MaterialMode::Granular;
    p.maxDisplacementMetres=.05f;p.grain={71,.1f,.08f,.08f,.04f,1.f};
    auto tile=std::make_shared<macro::NormalHeightTile>();tile->width=tile->height=2;
    tile->heights.assign(4,.02f);tile->normals.assign(4,float3{0,0,1});
    profiles->slots[0]=TerrainControlMacroSlot{"soil",1,p,tile};
    auto rock=p;rock.mode=macro::MaterialMode::NormalHeight;rock.heightTex=1;rock.maxDisplacementMetres=.04f;
    auto rt=std::make_shared<macro::NormalHeightTile>(*tile);rt->explicitHeight=true;rt->heights.assign(4,.04f);
    profiles->slots[1]=TerrainControlMacroSlot{"rock",2,rock,rt};
    profiles->slots[2]=TerrainControlMacroSlot{"grain",3,p,{}};
    TerrainMacroReliefUpload upload;require(buildTerrainMacroReliefUpload(profiles,upload),"ray exact signed upload");
    const auto texture=d.createTexture(terrainMacroReliefTextureDesc(upload.layout));
    const auto legacyUpload=uploadTerrainMacroRelief(d,texture,upload);
    require(legacyUpload&&!legacyUpload->rayHeight,"ordinary signed upload does not retain ray bytes");
    const auto retained=d.createTexture(terrainMacroReliefTextureDesc(upload.layout));
    assets->macroRelief=uploadTerrainMacroRelief(d,retained,upload,true);
    require(assets->macroRelief&&assets->macroRelief->rayHeight&&assets->macroRelief->rayHeight->bytes==16,
            "logical RG bytes, no padded copy");
    auto contrast=std::make_shared<TerrainDisplacementAssets>();contrast->materialAssets=assets;
    contrast->linearHeightSourceCertified=true;
    for(uint32_t i=0;i<3;++i){
        const uint8_t red=i==1?255:0;
        contrast->slots[i].mips={{2,2,std::make_shared<const std::vector<uint8_t>>(4,red)},
            {1,1,std::make_shared<const std::vector<uint8_t>>(1,red)}};
    }
    require(!validTerrainDisplacementAssets(*contrast,palette)&&validTerrainDisplacementAssets(*contrast,palette,false),
            "height contrast need not physically displace the base lattice");
    const auto broad=identity();
    const GiGpuBvhTri replaced{{0,2,0,0},{0,2,4,0},{4,2,0,0},{}};
    const GiGpuBvhTri ordinary{{1,0.28f,1,0},{1,0.28f,3,0},{3,0.28f,1,0},{}};
    const std::array<GeometryClipmapLumaSceneCaster,2> casters{{
        {replaced,GeometryClipmapTileKey{0,0}},{ordinary,{}}}};
    GeometryClipmapLumaSceneCasters scene{casters,{},true};
    const auto seed=macro::appearanceSeed(p.grain.seed,0);
    const int cell=15;
    const float x=(cell+.35f+.3f*macro::analyticRandom(seed,cell,cell,1))*.1f;
    const float z=(cell+.35f+.3f*macro::analyticRandom(seed,cell,cell,2))*.1f;
    const auto trace=[&](uint8_t cap,float strength,bool retainContrast,float px,float pz,float cone=0.f){
        auto atlas=f.atlas->prepare(d,control,1,0,0);require(bool(atlas),"ray current control");
        auto material=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,{},strength,{},{},cap);
        require(material&&r.preparePbr(view,material,{},true)&&r.prepareMacroReplay(view,material,{},true),"ray material preflight");
        auto grain=r.prepareMacroGrains(view,material,{},broad,{0,1,0},false,true);
        require(bool(grain),"ray actual U6");
        auto ray=TerrainControlMacroRayVisibility::build(d,r,pages,view,mask,material,grain,scene,
                                                        retainContrast?contrast:nullptr,16);
        require(ray&&ray->triangleCount()==3&&ray->decodedBytes()==8*(sizeof(float)+sizeof(float3)),
                "actual suppressed fallback excluded, ordinary and exact selected terrain retained");
        using Packet=LumaGpuTerrainReliefPacket;
        static_assert(!std::is_convertible_v<Packet,LumaGpuReliefPacket>);
        static_assert(!std::is_convertible_v<Packet,LumaGpuReliefFixedTail>);
        const auto writes=d.writes,creates=d.bufferCreates;
        const std::array<GiGpuBvhTri,1> prefix{ordinary};
        const std::array<GiCpuAlphaTriangle,1> coverage{};
        const auto sorted=Packet::build(d,*ray,prefix,coverage);
        const auto fixed=Packet::buildFixed(d,*ray,5,prefix,coverage);
        require(sorted&&fixed&&!sorted->fixed()&&fixed->fixed()&&sorted->logicalNodes()>0&&
                fixed->logicalNodes()==0&&sorted->terrainTriangleCount()==2&&
                fixed->prefixCount()==3&&fixed->triangleCount()==5&&
                sorted->nodes()[0].meta[0]==Packet::kMagic&&fixed->nodes()[0].meta[0]==Packet::kMagic&&
                sorted->terrainHeightBytes()==16&&sorted->contrastBytes()==(retainContrast&&strength>0?10u:0u)&&
                sorted->nodes()[0].lo.x==ray->maxPadding(),"both staged packet modes retain exact selected terrain");
        const auto H=sorted->terrainDescriptor();
        const auto word=[&](size_t i){return sorted->payloadWord(i);};
        require(word(H+Packet::Version)==Packet::kSchema&&word(H+Packet::ControlSide)==8&&
                word(H+Packet::ControlCount)==64&&word(H+Packet::SpacingCm)==400&&
                word(H+Packet::DetailCap)==cap&&word(H+Packet::UsedMask)==7&&
                word(H+Packet::SlotsCount)==32&&word(H+Packet::PhasesCount)==4096&&
                word(H+Packet::HeaderFlags)==(retainContrast&&strength>0?1u:0u),"terrain header relative layout");
        const size_t controlIndex=size_t(-material->uniforms.control[1])*8u+
                                  size_t(-material->uniforms.control[0]);
        require(word(word(H+Packet::ControlOffset)+controlIndex)==control.wordAt({0,0}),
                "logical control words preserve rotation scale and categorical blend");
        const size_t S=word(H+Packet::SlotsOffset),A=S+Packet::kSlotWords,B=S+2u*Packet::kSlotWords;
        require(word(S+Packet::SlotFlags)==(Packet::HasHeight|(cap==3?Packet::HasGrain|Packet::Composite:0u)|
                    (retainContrast&&strength>0?Packet::HasContrast:0u))&&
                word(A+Packet::SlotFlags)==(Packet::HasHeight|Packet::AuthoredHeight|
                    (retainContrast&&strength>0?Packet::HasContrast:0u))&&
                word(B+Packet::SlotFlags)==(cap==3?Packet::HasGrain:0u)&&
                word(S+Packet::SlotHeightBytes)==8&&word(A+Packet::SlotHeightBytes)==8,
                "MACRO2 height / MACRO3 composite / standalone modes are distinct");
        const auto& rg=assets->macroRelief->rayHeight->rg[0];
        const auto data=word(S+Packet::SlotHeightOffset);
        for(size_t i=0;i<rg.size();++i)
            require(((word(data+i/4u)>>(8u*(i%4u)))&255u)==rg[i],"exact signed terrain byte lanes");
        if(cap==3){
            const auto& chart=grain->uniforms.charts[0];
            require(word(S+Packet::SlotSeed)==seed&&word(S+Packet::SlotCellX)==chart.cell[0]&&
                    word(S+Packet::SlotCellZ)==chart.cell[1]&&
                    word(S+Packet::SlotPhaseX)==std::bit_cast<uint32_t>(chart.phase[0]),
                    "world split MACRO3 hash identity");
        }
        const auto P=word(H+Packet::PhasesOffset);
        const auto fields=unpackTerrainControl(control.wordAt({0,0}));
        const auto phase=buildTerrainControlPhaseTable(material->phase->key);
        const size_t phaseIndex=size_t(fields.rotation)*8u+fields.scale;
        require(word(P+phaseIndex*Packet::kPhaseWords+Packet::RowXX)==std::bit_cast<uint32_t>(phase[phaseIndex*3u][0])&&
                word(P+phaseIndex*Packet::kPhaseWords+Packet::PhaseX)==std::bit_cast<uint32_t>(phase[phaseIndex*3u+1u][0]),
                "exact existing binary32 phase rows");
        if(retainContrast&&strength>0){
            const auto mt=word(A+Packet::SlotMipOffset);
            require(word(A+Packet::SlotMipCount)==2&&word(mt+Packet::MipWidth)==2&&
                    word(mt+Packet::MipByteCount)==4&&word(word(mt+Packet::MipDataOffset))==0xffffffffu&&
                    word(word(mt+Packet::kMipWords+Packet::MipDataOffset))==0xffu,
                    "normalized contrast mip offsets and zero-padded byte lanes");
        }
        size_t terrainRows=0;
        for(size_t i=0;i<sorted->triangleCount();++i){
            const auto tag=word(i*Packet::kTriangleWords);
            if(tag==Packet::kTerrainTag){
                require(sorted->triangles()[i].a.y==.25f&&word(i*Packet::kTriangleWords+7)==H,
                        "sorted terrain row retains original geometry");
                ++terrainRows;
            }else require(tag==GiCpuAlphaTriangle::Opaque&&sorted->triangles()[i].a.y==.28f,
                          "ordinary scene row must not inherit terrain");
        }
        require(terrainRows==2&&fixed->payloadWord(0)==GiCpuAlphaTriangle::Opaque&&
                fixed->payloadWord(12)==Packet::kTerrainTag&&fixed->payloadWord(24)==Packet::kTerrainTag&&
                fixed->payloadWord(36)==GiCpuAlphaTriangle::Opaque&&fixed->payloadWord(48)==GiCpuAlphaTriangle::Opaque&&
                fixed->matchesPrefix(fixed->triangles()),"fixed collector order and opaque reserved suffix");
        auto changed=std::vector<GiGpuBvhTri>(fixed->triangles().begin(),fixed->triangles().end());
        changed[0].a.x+=.1f;
        const std::span<const GiGpuBvhTri> changedScene(changed.data(),1);
        require(!fixed->matchesPrefix(changed)&&!Packet::build(d,*ray,changedScene,coverage)&&
                !Packet::buildFixed(d,*ray,2,prefix,coverage)&&!Packet::build(d,*ray,{},coverage),
                "refuse mismatched scene prefix, count or capacity");
        auto invalid=coverage;invalid[0].image=Packet::kTerrainTag;
        require(!Packet::build(d,*ray,prefix,invalid),"external caller cannot mint terrain tags");
        MockDevice foreign;
        require(!Packet::build(foreign,*ray,prefix,coverage),"foreign device cannot mint terrain packet");
        if(cap==3&&strength==0&&!retainContrast){
            // Reuse ordinary alpha and grain sidecar serializers rather
            // than rebuilding a second scene geometry/alpha packet.
            GiCpuAlphaImage alpha;alpha.filter=GiCpuAlphaFilter::Nearest;
            alpha.levels.push_back({2,2,{0,255,255,0}});
            const std::array<std::shared_ptr<const GiCpuAlphaImage>,1> images{
                std::make_shared<const GiCpuAlphaImage>(std::move(alpha))};
            auto cutout=coverage;cutout[0].image=0;
            cutout[0].uv={float2{0,0},float2{0,1},float2{1,0}};
            const auto mixedAlpha=Packet::buildFixed(d,*ray,5,prefix,cutout,images);
            require(mixedAlpha&&mixedAlpha->alphaBytes()==4&&mixedAlpha->payloadWord(0)==0&&
                    mixedAlpha->payloadWord(12)==Packet::kTerrainTag,"native legacy alpha row survives ALR3");
            const auto level=mixedAlpha->payloadWord(5u*12u);
            require(mixedAlpha->payloadWord(mixedAlpha->payloadWord(level+2u))==0x00ffff00u,
                    "legacy alpha relative mip offsets unchanged");
            auto granular=coverage;granular[0].image=GiCpuAlphaTriangle::Grain;
            granular[0].uv={float2{0,0},float2{0,2},float2{2,0}};
            granular[0].grain=macro::rayGrainProfile(p);
            const auto mixedGrain=Packet::build(d,*ray,prefix,granular);
            require(mixedGrain&&mixedGrain->terrainTriangleCount()==2,"standalone model grain and terrain coexist");
            if(control.wordAt({0,0})==control.defaultWord()&&cone==0.f){
                // Recording fixture for a Model upload receipt. The real
                // Model upload path is independently covered in the
                // rt_deform_visibility_caster acceptance suite.
                Model model;model.images.resize(2);model.materials.resize(1);
                auto& mt=model.materials[0];mt.normalTex=0;mt.macro.heightTex=1;
                mt.macro.mode=macro::MaterialMode::NormalHeight;
                mt.macro.maxDisplacementMetres=.04f;
                const std::array<uint8_t,16> pixels{255,255,255,255,128,255,255,255,
                    0,255,255,255,64,255,255,255};
                TextureDesc desc{};desc.width=desc.height=2;desc.format=PixelFormat::RGBA8;
                desc.repeat=true;desc.mipLevels=1;desc.data=pixels.data();
                for(auto& image:model.images){image.width=image.height=2;image.tex=d.createTexture(desc);}
                auto generation=std::make_shared<UploadedMacroHeightGeneration>();
                generation->device=&d;generation->texture=model.images[1].tex;
                generation->width=generation->height=2;generation->repeat=true;
                generation->channels={255,128,0,64};
                model.images[1].uploadedMacroHeightVisibility=generation;
                const auto receipt=macro::captureUploadedMacroRelief(d,model,mt);
                require(bool(receipt),"mock Model exact authored height receipt");
                const std::array<LumaGpuReliefBinding,1> bindings{{{&model,&mt,&*receipt}}};
                auto reliefRow=granular[0];reliefRow.image=GiCpuAlphaTriangle::Relief;reliefRow.reliefSource=0;
                // The same exact selected terrain with a disjoint scene
                // containing alpha, standalone grain and Model ALR2.
                std::array<GiGpuBvhTri,3> combinedPrefix{ordinary,ordinary,ordinary};
                for(size_t i=0;i<combinedPrefix.size();++i){
                    auto& tri=combinedPrefix[i];const float y=.28f+float(i)*.1f;
                    tri.a.y=tri.b.y=tri.c.y=y;
                }
                const std::array<GeometryClipmapLumaSceneCaster,4> combinedCasters{{
                    {replaced,GeometryClipmapTileKey{0,0}},
                    {combinedPrefix[0],{}},{combinedPrefix[1],{}},{combinedPrefix[2],{}}}};
                const GeometryClipmapLumaSceneCasters combinedScene{combinedCasters,{},true};
                const auto combinedSource=TerrainControlMacroRayVisibility::build(
                    d,r,pages,view,mask,material,grain,combinedScene,{},16);
                require(combinedSource&&combinedSource->sceneTriangleCount()==3,"exact mixed scene prefix");
                const std::array<GiCpuAlphaTriangle,3> combinedCoverage{cutout[0],granular[0],reliefRow};
                const auto combined=Packet::buildFixed(d,*combinedSource,7,combinedPrefix,combinedCoverage,images,bindings);
                require(combined&&combined->alphaBytes()==4&&combined->modelHeightBytes()==4&&
                    combined->terrainHeightBytes()==16&&combined->payloadWord(0)==0&&
                    combined->payloadWord(12)==GiCpuAlphaTriangle::Grain&&
                    combined->payloadWord(24)==GiCpuAlphaTriangle::Relief&&
                    combined->payloadWord(36)==Packet::kTerrainTag&&
                    combined->payloadWord(48)==Packet::kTerrainTag&&
                    combined->payloadWord(60)==GiCpuAlphaTriangle::Opaque,
                    "single ALR3 fixed packet contains alpha, grain, Model relief and terrain");
                const auto modelDesc=combined->payloadWord(31);
                require(combined->payloadWord(modelDesc+LumaGpuReliefPacket::Encoding)==0&&
                    combined->payloadWord(modelDesc+LumaGpuReliefPacket::ByteCount)==4&&
                    combined->payloadWord(combined->payloadWord(modelDesc+LumaGpuReliefPacket::DataOffset))==0x400080ffu&&
                    modelDesc<combined->terrainDescriptor(),"Model ALR2 descriptor remains byte exact");
                const auto combinedSorted=Packet::build(d,*combinedSource,combinedPrefix,combinedCoverage,images,bindings);
                require(combinedSorted&&combinedSorted->modelHeightBytes()==4&&combinedSorted->terrainTriangleCount()==2,
                    "sorted packet preserves all mixed source kinds");
                model.markMaterialChanged();
                require(!Packet::build(d,*combinedSource,combinedPrefix,combinedCoverage,images,bindings),
                    "stale Model material receipt cannot mint ALR3");
                for(auto& image:model.images)d.destroyTexture(image.tex);
            }
        }
        require(d.writes==writes&&d.bufferCreates==creates,"staged wire packing issues no GPU writes or mesh allocations");
        const auto hit=ray->trace({px,1,pz},{0,-1,0},2,{cone,cone});
        require(bool(hit),"valid terrain ray");
        return hit->distance;
    };
    require(std::abs(trace(2,0,false,.5f,.5f)-.73f)<.00001f,"Macro2 exact quantized substrate");
    require(std::abs(trace(3,0,false,x,z)-.70f)<.00001f,"Macro3 anchored union beats nearer ordinary base");
    require(std::abs(trace(3,0,false,x,z,1.f)-.72f)<.00001f,"unresolved grain and height retain ordinary occlusion");
    const auto old=control.defaultWord();
    TerrainControlEdit edit{{0,0},old,packTerrainControl({0,1,128,5,4,false})};
    control.apply(std::span<const TerrainControlEdit>(&edit,1),control.stamp());
    d.completed=1;d.fence=2;
    const double scale=std::exp2(-.5);
    const double expected=scale*(.02*(127./255)+.04*(128./255));
    require(std::abs(trace(3,0,false,.5f,.5f)-(.75-expected))<.00002,"rotated scaled detiled two-slot paint blend");
    const float w=terrainControlHeightBlend(128.f/255.f,0.f,1.f,2.f);
    require(std::abs(trace(3,2,true,.5f,.5f)-(.75-scale*(.02*(1-w)+.04*w)))<.00002,
            "exact direct height-contrast blend reference");
    require(std::abs(trace(3,2,false,.5f,.5f)-.75f)<.00001f,"missing contrast receipt retains base");
    edit.before=edit.after;edit.after=packTerrainControl({2,2,0,0,3,true});
    control.apply(std::span<const TerrainControlEdit>(&edit,1),control.stamp());
    d.completed=2;d.fence=3;
    require(std::abs(trace(3,0,false,x,z)-.71f)<.00001f,"Macro3 standalone grain on fixed world chart");
    // Split chart key transport is modulo 2^32, not a huge float lattice.
    macro::AnalyticSample split;split.originCell={0xffffffffu,0x80000000u};
    split.lattice={.35f+.3f*macro::analyticRandom(seed,-1,INT32_MIN,1),
                   .35f+.3f*macro::analyticRandom(seed,-1,INT32_MIN,2)};
    const auto hit=macro::intersectAnalyticGrains(p,split);
    require(hit.hit&&hit.cellU==-1&&hit.cellV==INT32_MIN,"split world grain hash wraps exactly");
    // The original control/phase and mask lease remain bound only in
    // this frame. A stale map or a later submission cannot reuse a ray source.
    {
        auto atlas=f.atlas->prepare(d,control,1,0,0);
        auto material=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,{},0.f);
        require(material&&r.preparePbr(view,material,{},true)&&r.prepareMacroReplay(view,material,{},true),"ray stale source preflight");
        auto grain=r.prepareMacroGrains(view,material,{},broad,{0,1,0},false,true);
        require(bool(grain),"ray stale U6");
        auto source=TerrainControlMacroRayVisibility::build(d,r,pages,view,mask,material,grain,scene);
        require(source&&source->current(),"current source before edit");
        using Packet=LumaGpuTerrainReliefPacket;
        using Native=LumaGpuTerrainReliefNativePacket;
        static_assert(!std::is_convertible_v<Packet,Native>);
        static_assert(!std::is_default_constructible_v<Native>);
        const auto retainedSource=std::make_shared<const TerrainControlMacroRayVisibility>(std::move(*source));
        const std::array<GiGpuBvhTri,1> prefix{ordinary};
        const std::array<GiCpuAlphaTriangle,1> coverage{};
        bool hostCurrent=true;const auto proof=[&]{return hostCurrent;};
        const auto sorted=Packet::buildNative(d,retainedSource,prefix,coverage,{},{},3,false,42,7,proof);
        const auto fixed=Packet::buildNative(d,retainedSource,prefix,coverage,{},{},5,true,42,7,proof);
        require(sorted&&fixed&&sorted->current(d,42,7)&&fixed->current(d,42,7)&&
                !sorted->fixed()&&fixed->fixed()&&sorted->logicalNodes()>0&&fixed->logicalNodes()==0&&
                fixed->matchesPrefix(fixed->triangles())&&fixed->triangleCount()==5&&
                !fixed->current(d,43,7)&&!sorted->current(d,42,8)&&
                !Packet::buildNative(d,retainedSource,prefix,coverage,{},{},3,false,0,7,proof)&&
                !Packet::buildNative(d,retainedSource,prefix,coverage,{},{},3,false,42,7,{}),
                "native sorted/fixed require the exact scene/frame/fence/revision and host proof");
        hostCurrent=false;
        require(!sorted->current(d,42,7)&&!fixed->current(d,42,7)&&
                !Packet::buildNative(d,retainedSource,prefix,coverage,{},{},5,true,42,7,proof),
                "late roster refusal invalidates a prepared native candidate");
        hostCurrent=true;
        ++d.frameOffset;
        require(!sorted->current(d,42,7)&&!fixed->current(d,42,7)&&
                !Packet::buildNative(d,retainedSource,prefix,coverage,{},{},3,false,42,7,proof),
                "different frame cannot restamp an earlier reference, even on same fence");
        --d.frameOffset;
        const auto fence=d.fence;++d.fence;
        require(!sorted->current(d,42,7)&&!fixed->current(d,42,7),"later submission cannot reuse a native candidate");
        d.fence=fence;
        edit.before=edit.after;edit.after=old;control.apply(std::span<const TerrainControlEdit>(&edit,1),control.stamp());
        require(!retainedSource->current()&&!retainedSource->trace({x,1,z},{0,-1,0},2)&&
                !sorted->current(d,42,7)&&!fixed->current(d,42,7),"edited control invalidates exact ray source");
        require(!Packet::build(d,*retainedSource,prefix,coverage)&&
                !Packet::buildFixed(d,*retainedSource,5,prefix,coverage)&&
                !Packet::buildNative(d,retainedSource,prefix,coverage,{},{},5,true,42,7,proof),
                "stale atlas cannot mint a native candidate");
    }
    const auto arrays=assets->arrays;
    mask.reset();view.reset();contrast.reset();assets.reset();
    d.fence=0;d.completed=UINT64_MAX;
    require(r.shutdown(d)&&f.atlas->shutdown(d)&&f.phase->shutdown(d)&&f.far->shutdown(d),"ray leases released");
    d.destroyTexture(texture);d.destroyTexture(retained);
    for(auto handle:{arrays.baseAo,arrays.normalRoughness,arrays.height})d.destroyTexture(handle);
    require(d.textures.empty()&&d.acquireGpuAllocationBudget()->stats().charged()==0,"terrain ray reference releases all resources");
}

void testTerrainMacroOwner(){
    using namespace aiverse::terrain;
    TerrainMaterialPalette palette;
    palette[0]=TerrainMaterialSlot{"terrain-pbr/soil",100};
    palette[17]=TerrainMaterialSlot{"terrain-pbr/rock",100};
    const auto word=packTerrainControl({0,17,128,3,3,false});
    TerrainControlMap control(100,palette,word);
    PbrFixture f;auto& d=f.geometry.d;auto& r=f.geometry.owner;
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 100;},64);
    pages.advance({1,1});d.fence=1;
    d.info_.backend=Backend::Metal;d.info_.clipDepthZeroToOne=true;
    require(r.initialize(d,PixelFormat::RGBA16F),"MACRO HDR geometry initialization");
    const auto plan=planGeometryClipmap(r.settings(),0,0);
    auto view=r.prepare(d,pages,1,plan);
    auto atlas=f.atlas->prepare(d,control,1,0,0);
    auto assets=std::make_shared<TerrainControlPbrAssets>();
    TextureDesc desc{};desc.width=desc.height=4;desc.dimension=TextureDimension::Texture2DArray;
    desc.arrayLayers=2;desc.mipLevels=3;desc.repeat=true;desc.format=PixelFormat::RGBA8_sRGB;
    assets->arrays.baseAo=d.createTexture(desc);
    desc.format=PixelFormat::RGBA8;assets->arrays.normalRoughness=d.createTexture(desc);
    desc.format=PixelFormat::R8;assets->arrays.height=d.createTexture(desc);
    assets->resolved={{"terrain-pbr/soil",{0,0,0}},{"terrain-pbr/rock",{1,1,1}}};
    assets->retain=std::make_shared<int>(1);
    assets->markUsed=[&](Device& dev,uint64_t fence){return &dev==&d&&fence==d.gpuSubmissionFence();};
    assets->repeatSamplingCertified=true;

    auto profiles=std::make_shared<TerrainControlMacroPalette>();
    macro::MaterialProfile profile;profile.mode=macro::MaterialMode::Normal;
    profile.maxDisplacementMetres=.02f;profile.appearance.strength=.8f;
    profile.appearance.firstScaleMetres=.02f;profile.appearance.minScaleMetres=.0001f;
    std::array<uint8_t,64> normals{};
    for(uint32_t y=0;y<4;++y)for(uint32_t x=0;x<4;++x){
        const auto i=(y*4+x)*4;
        normals[i]=std::array<uint8_t,4>{128,145,128,110}[x];
        normals[i+1]=128;normals[i+2]=255;normals[i+3]=255;
    }
    macro::NormalTileInput input;input.width=input.height=4;input.normalRgba=normals;
    auto relief=bakeTerrainMacroRelief(profile,100,input);
    require(relief&&relief->heights.size()==16&&!relief->explicitHeight,
            "canonical normal-derived bake");
    require(!bakeTerrainMacroRelief(profile,200,input),"metric mismatch rejects duplicate chart");
    profiles->slots[0]=TerrainControlMacroSlot{"terrain-pbr/soil",1,profile,relief};
    profile.maxDetail=2;
    profiles->slots[17]=TerrainControlMacroSlot{"terrain-pbr/rock",17,profile,relief};
    assets->macroPalette=profiles;
    require(validTerrainControlMacroPalette(*profiles,palette),"stable MACRO palette mapping");
    auto bad=*profiles;bad.slots[0]->materialAsset="wrong";
    require(!validTerrainControlMacroPalette(bad,palette),"foreign asset rejected");
    auto packed=packTerrainControlMacroAppearance(*profiles,{-200,0,100},3);
    require(packed&&packed->slots[0].keys[2]==3&&packed->slots[17].keys[2]==2&&
            packed->slots[1].keys[2]==0&&packed->chartOffset[0]==-2.f&&packed->chartOffset[1]==1.f,
            "shared canonical appearance keys and rebased chart");
    auto capped=packTerrainControlMacroAppearance(*profiles,{},1);
    require(capped&&capped->slots[0].keys[2]==1&&capped->slots[17].keys[2]==1&&
            capped->slots[0].keys[0]==packed->slots[0].keys[0],"tier cap does not change stable seed");

    for(bool seam:{false,true})for(bool vt:{false,true})for(bool far:{false,true}){
        auto base=far?shaders::geometryClipmapFarControlShaderSource(seam,vt,false):
            vt?shaders::geometryClipmapVirtualShaderSource(seam,false):shaders::geometryClipmapPbrShaderSource(seam);
        auto macroSource=shaders::geometryClipmapMacroShaderSource(seam,vt,far);
        require(base.vertex==macroSource.vertex&&macroSource.fragment.find("uniform U5")!=std::string::npos&&
                macroSource.fragment.find("macroRefineAlbedo(s.base")!=std::string::npos&&
                macroSource.metal.find("macroTerrain [[buffer(6)]]")!=std::string::npos&&
                macroSource.metal.find("macroRefineAlbedo(s.base")!=std::string::npos,
                "MACRO composition keeps selected vertex geometry for every material permutation");
    }
    auto material=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,{});
    require(view&&material&&material->macroAppearance&&r.preparePbr(view,material,{}),
            "MACRO PBR warm publication");
    auto off=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,assets,{},2.f,{},{},0);
    require(off&&!off->macroAppearance&&off->macroDetailCap==0,"explicit zero detail retains ordinary color");
    {
        // Alias only for this fixture's stack owner. The history must not
        // prolong the real atlas or material lease in either case.
        auto owner=std::shared_ptr<GeometryClipmapGpuRenderer>(&r,[](GeometryClipmapGpuRenderer*){});
        const std::array<float,3> green{.28f,.36f,.19f};
        auto full=makeGeometryClipmapTemporalKey(owner,view,material,{},0.f,green,true,1,400);
        auto identical=makeGeometryClipmapTemporalKey(owner,view,material,{},0.f,green,true,1,400);
        auto changed=makeGeometryClipmapTemporalKey(owner,view,off,{},0.f,green,true,1,400);
        require(full&&identical&&changed&&*full==*identical&&!(*full==*changed)&&
                full->words.size()==20&&r.prepareStaticTemporal(view,material,{}),
                "exact generation static temporal key and direct HDR preflight");
        require(!makeGeometryClipmapTemporalKey(owner,view,material,{1,0,0},0.f,green,true,1,400)&&
                !makeGeometryClipmapTemporalKey(owner,view,material,{},0.f,green,true,0,400),
                "origin and coverage certificate required");
        auto mask=std::make_shared<GeometryClipmapMaskedPlan>();
        mask->window=view->window;mask->coverageVersion=1;mask->tileSpanCm=400;
        mask->reason=GeometryClipmapRouteReason::Selected;mask->suppressed.push_back({0,0});
        mask->blocks={{0,0,100,100}};
        auto masked=makeGeometryClipmapTemporalKey(owner,view,material,{},0.f,green,true,1,400,mask);
        auto rebuilt=std::make_shared<GeometryClipmapMaskedPlan>(*mask);
        auto repeated=makeGeometryClipmapTemporalKey(owner,view,material,{},0.f,green,true,1,400,rebuilt);
        require(masked&&repeated&&*masked==*repeated&&!(*masked==*full),"recreated exact mask remains stable");
        rebuilt->blocks[0].maxHeightCm=101;
        auto bounds=makeGeometryClipmapTemporalKey(owner,view,material,{},0.f,green,true,1,400,rebuilt);
        require(bounds&&!(*bounds==*masked),"actual block bounds are part of the key");
    }

    macro::ScreenConfig config;config.width=config.height=64;config.sampleBudget=16384;
    macro::ScreenGrid grid;
    require(makeTerrainMacroScreenGrid(material,config,grid)&&grid.samplesPerAxis==2&&grid.sampleCount==16384,
            "canonical Macro3 sample density from viewport");
    config.detail=macro::DetailLevel::Macro1;
    macro::ScreenGrid points;require(makeTerrainMacroScreenGrid(material,config,points)&&
            points.stridePixels==2&&points.sampleCount==1024,"Macro1 coarse point density");
    config.detail=macro::DetailLevel::Macro2;
    macro::ScreenGrid surfels;require(makeTerrainMacroScreenGrid(material,config,surfels)&&
            surfels.sampleCount==4096,"Macro2 native point density");
    // Top-down close-up: screen sites come from the original triangles,
    // not from a new point cloud or new terrain mesh.
    const std::array<float,16> vp{100,0,0,0, 0,0,0,0, 0,100,0,0, 0,0,.5f,1};
    const uint64_t site=uint64_t(grid.rows/2)*grid.columns+grid.columns/2;
    TerrainMacroCandidate candidate;
    uint32_t samples=0;bool found=false;
    const auto sampler=[&](const TerrainMacroTextureTap& tap,TerrainMacroTextureSample& out){
        ++samples;
        require(tap.slot==0||tap.slot==17,"actual stable painted slots");
        out.baseLinear=tap.slot==0?float3{.25f,.3f,.4f}:float3{.6f,.5f,.4f};
        out.normal={0,0,1};out.height01=tap.slot==0?.25f:.75f;return true;
    };
    (void)visitGeometryClipmapSurfaceTriangles(r,pages,view,{},0.f,{262144},
        [&](const GeometryClipmapSurfaceTriangle& triangle){
            if(sampleTerrainMacroCandidate(material,view,triangle,vp,grid,site,sampler,candidate)){
                found=true;return false;
            }
            return true;
        });
    require(found&&samples>0&&samples<=8&&candidate.controlWord==word&&
            candidate.point.detail==macro::DetailLevel::Macro3&&!candidate.singleMaterialUv&&
            candidate.baseLinear.x>=0&&candidate.baseLinear.x<=1,
            "mixed/detiled selected-triangle screen candidate");
    TextureDesc sd{};sd.width=sd.height=16;sd.format=PixelFormat::Depth;sd.renderTarget=true;sd.mipLevels=1;
    const auto shadow=d.createTexture(sd);
    const auto green=std::array<float,3>{.28f,.36f,.19f};
    d.beginPass({});
    require(r.draw(d,view,vp,{},GeometryClipmapGpuPass::Colour,0.f,green,material,
                   [&]{d.setTexture(0,shadow);}),"actual MACRO PBR color draw");
    require(d.macroUniformWrites==1&&d.macroUniforms.slots[0].keys[2]==3&&
            r.stats().macroAppearanceDraws==plan.count,"canonical U5 bound to selected color geometry");
    const auto combined=d.boundTextures[1];const auto writes=d.macroUniformWrites;
    require(r.draw(d,view,vp,{},GeometryClipmapGpuPass::DepthOnly,0.f)&&
            d.boundTextures[0]==combined&&d.macroUniformWrites==writes,
            "appearance does not modify depth geometry");
    d.endPass();
    // Checked static colour must emit ordinary PBR geometry without any
    // native analytical fragment depth or replay ledger record.
    d.beginPass({});
    require(r.draw(d,view,vp,{},GeometryClipmapGpuPass::StaticColour,0.f,green,material,
                   [&]{d.setTexture(0,shadow);})&&d.boundTextures[1]==combined&&
            r.stats().staticColourDraws==plan.count,"checked static HDR terrain draw");
    const auto staticCount=d.drawRanges.size();d.refuseCheckedDraw=true;
    require(!r.draw(d,view,vp,{},GeometryClipmapGpuPass::StaticColour,0.f,green,material,
                    [&]{d.setTexture(0,shadow);})&&d.drawRanges.size()==staticCount,
            "checked static colour refuses incomplete encoding");
    d.refuseCheckedDraw=false;d.endPass();

    // The strict HDR Luma group must prewarm and encode the exact same
    // selected geometry, with no native grain or legacy light packet.
    require(r.prepareCheckedReceivers(view,material,{}),"strict HDR receiver group preflight");
    d.beginPass({});
    const auto checkedStart=d.drawRanges.size();
    const auto bindCheckedSun=[&]{d.setTexture(0,shadow);};
    for(auto pass:{GeometryClipmapGpuPass::ReceiverColour,GeometryClipmapGpuPass::MaterialReceiver,
                   GeometryClipmapGpuPass::SurfaceReceiver})
        require(r.draw(d,view,vp,{},pass,0.f,green,material,bindCheckedSun),"checked Luma group pass");
    require(d.drawRanges.size()==checkedStart+3*plan.count&&
            r.stats().receiverColourDraws==plan.count&&r.stats().materialReceiverDraws==plan.count&&
            r.stats().surfaceReceiverDraws==plan.count,"checked receiver draws have independent accounting");
    for(uint32_t i=0;i<plan.count;++i)
        require(d.drawRanges[checkedStart+i]==d.drawRanges[checkedStart+plan.count+i]&&
                d.drawRanges[checkedStart+i]==d.drawRanges[checkedStart+2*plan.count+i],
                "Luma colour and receiver ranges identical");
    d.refuseCheckedDraw=true;
    require(!r.draw(d,view,vp,{},GeometryClipmapGpuPass::ReceiverColour,0.f,green,material,bindCheckedSun),
            "strict Luma main colour refuses failed encoding");
    d.refuseCheckedDraw=false;d.endPass();

    // All source permutations retain exact vertex projection/depth and
    // use the ordinary occluder metadata state, never an analytic hit.
    for(bool seam:{false,true})for(bool vt:{false,true})for(bool far:{false,true})
        for(bool appearance:{false,true})for(bool native:{false,true}){
            const auto shader=shaders::geometryClipmapMacroReplayShaderSource(seam,vt,far,appearance,native);
            require(shader.vertex.find("gl_Position.xy=gl_Position.xy*macroTileCrop.xy")!=std::string::npos&&
                    shader.metal.find("o.position.xy=o.position.xy*macroTile.crop.xy")!=std::string::npos&&
                    shader.fragment.find("gl_FragCoord.z,macroTileOwner.xy,macroTileOwner.w")!=std::string::npos&&
                    shader.metal.find("in.position.z,macroTile.owner.xy,macroTile.owner.w")!=std::string::npos&&
                    shader.fragment.find("gl_FragDepth")==std::string::npos&&
                    shader.metal.find("[[depth(any)]]")==std::string::npos,
                    "exact crop, ordinary depth and owner metadata");
            require((shader.fragment.find("layout(location=1) out vec4 macroTileMetadata")!=std::string::npos)==!native&&
                    (shader.metal.find("metadata [[color(1)]]")!=std::string::npos)==!native,
                    "native single metadata or PBR MRT output");
        }
    GeometryClipmapMaskedPlan mask;mask.window=view->window;mask.coverageVersion=1;mask.tileSpanCm=400;
    mask.reason=GeometryClipmapRouteReason::Selected;mask.suppressed.push_back({0,0});
    mask.blocks={{0,0,100,100},{0,1,100,100},{0,3,100,100}};
    mask.transition.vertices={geometryClipmapTransitionVertex({0,0,1.f}),
        geometryClipmapTransitionVertex({0,100,1.f}),geometryClipmapTransitionVertex({100,0,1.f})};
    mask.transition.indices={0,1,2};
    auto sharedMask=std::make_shared<const GeometryClipmapMaskedPlan>(std::move(mask));
    require(r.prepareMasked(view,sharedMask)&&r.preparePbr(view,material,{},true)&&
            r.prepareMacroReplay(view,material,{},true),"prewarm regular and seam replay pipelines");
    const auto oldBuffers=d.bufferCreates,oldWrites=d.writes;
    std::vector<GeometryClipmapReplayDraw> records;
    macro::SelectedOpaqueCommands ledger;
    require(ledger.begin(),"arm exact selected command inventory");
    auto recorder=[&](const GeometryClipmapReplayDraw& item){
        macro::SelectedOpaqueCommand cmd;
        cmd.kind=macro::SelectedOpaqueKind::CustomOpaque;cmd.sourceSlot=2;
        cmd.owner=macro::selectedCustomOpaqueOwner(2);cmd.customOrdinal=uint32_t(records.size());
        cmd.pipeline=item.pipeline;cmd.vertex=item.vertex;cmd.index=item.index;
        cmd.cpu={item.indexCount,1,item.firstIndex,0,0};
        require(ledger.append(cmd),"record exact actual terrain command");
        records.push_back(item);
    };
    auto broad=identity();broad[0]=broad[5]=.01f;broad[10]=0;broad[14]=.5f;
    const auto bindSun=[&]{d.setTexture(0,shadow);};
    const auto first=d.drawRanges.size();
    d.beginPass({});
    require(r.drawMasked(d,view,*sharedMask,broad,{},GeometryClipmapGpuPass::Colour,
                         green,material,bindSun,nullptr,recorder),"actual recorded masked color draw");
    d.endPass();
    require(ledger.seal()&&records.size()==3&&records.back().transition&&
            d.drawRanges.size()==first+records.size(),"actual coalesced runs and transition recorded once");
    for(size_t i=0;i<records.size();++i)
        require(d.drawRanges[first+i]==std::pair{records[i].firstIndex,records[i].indexCount},
                "recorded range equals encoded range");
    uint64_t cost=0;
    require(macro::selectedOpaqueReplayCost(d,ledger.commands(),cost)&&cost==records.size(),"custom command cost");
    for(int phase=0;phase<3;++phase){
        const bool native=phase==0;
        macro::TileModelUniforms tile;
        tile.crop[0]=tile.crop[1]=2.f;tile.screen[2]=native?1.f:.5f;
        const auto ownerId=macro::selectedCustomOpaqueOwner(2);
        tile.owner[0]=float(ownerId&65535u);tile.owner[1]=float(ownerId>>16);
        tile.owner[2]=0.f;tile.owner[3]=phase==2?0.f:1.f;
        const auto start=d.drawRanges.size();
        d.beginPass({});
        macro::SelectedOpaqueReplayBudget budget{cost};
        require(macro::replaySelectedOpaqueCommands(d,ledger.commands(),budget,[&](Device& dev,const auto& cmd){
            const auto& item=records.at(cmd.customOrdinal);
            const auto count=d.drawRanges.size();
            require(r.bindMacroReplay(dev,view,sharedMask,material,item,tile,native,
                        [&]{bindSun();return true;}),"bind original terrain state in scratch pass");
            require(d.drawRanges.size()==count&&
                    std::memcmp(&d.current,&item.uniforms,sizeof d.current)==0&&
                    d.tileUniforms.owner[2]==0.f&&d.tileUniforms.owner[3]==tile.owner[3],
                    "binder owns no draw and preserves U0/ordinary provenance");
            return true;
        })&&budget.remainingDraws==0,"canonical replay owns all actual indexed calls");
        d.endPass();
        for(size_t i=0;i<records.size();++i)
            require(d.drawRanges[start+i]==d.drawRanges[first+i],"replay exact original range");
    }
    require(r.stats().macroReplayBinds==3*records.size()&&d.bufferCreates==oldBuffers&&d.writes==oldWrites,
            "no mesh or height upload in replay");
    auto invalid=records.front();invalid.indexCount=UINT32_MAX;
    macro::TileModelUniforms badTile;badTile.owner[3]=1.f;
    d.beginPass({});
    require(!r.bindMacroReplay(d,view,sharedMask,material,invalid,badTile,true,
                [&]{bindSun();return true;}),"invalid replay range refused");
    d.endPass();
    // Real RHI command recording for the optional native grain route.
    // The control fixture is still mixed/detiled: this verifies binding,
    // not any per-fragment hit or actual native shader execution.
    auto grainAssets=std::make_shared<TerrainControlPbrAssets>(*assets);
    auto grainProfiles=std::make_shared<TerrainControlMacroPalette>(*profiles);
    auto grainProfile=grainProfiles->slots[0]->profile;
    grainProfile.mode=macro::MaterialMode::Granular;grainProfile.maxDetail=3;
    grainProfiles->slots[0]->profile=grainProfile;grainProfiles->slots[0]->relief.reset();
    grainAssets->macroPalette=grainProfiles;
    auto grainMaterial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,grainAssets,{});
    require(grainMaterial&&r.preparePbr(view,grainMaterial,{},true)&&
            r.prepareMacroReplay(view,grainMaterial,{},true),"grain ordinary fallback warm");
    require(!r.prepareMacroGrains(view,material,{},broad,{0,1,0},false,true),
            "baked normal substrate is not grain-only");
    d.uniformLimit=2000;
    require(!r.prepareMacroGrains(view,grainMaterial,{},broad,{0,1,0},false,true),
            "U6 limit refuses optional grain route");
    d.uniformLimit=4096;
    d.pendingGrainWarm=true;
    require(!r.prepareMacroGrains(view,grainMaterial,{},broad,{0,1,0},false,true),
            "pending native pipeline keeps ordinary route until every phase warms");
    d.pendingGrainWarm=false;
    auto grain=r.prepareMacroGrains(view,grainMaterial,{},broad,{0,1,0},false,true);
    require(bool(grain),"all main/native/base/candidate variants prepared");
    std::vector<GeometryClipmapReplayDraw> grainRecords;
    auto recordGrain=[&](const GeometryClipmapReplayDraw& item){grainRecords.push_back(item);};
    const auto grainWrites=d.grainUniformWrites;
    const auto grainStart=d.drawRanges.size();
    d.beginPass({});
    require(r.drawMasked(d,view,*sharedMask,broad,{},GeometryClipmapGpuPass::Colour,
                         green,grainMaterial,bindSun,nullptr,recordGrain,grain),
            "actual native grain main draw");
    d.endPass();
    require(grainRecords.size()==records.size()&&d.grainUniformWrites==grainWrites+2&&
            r.stats().macroGrainDraws==grainRecords.size()&&
            std::memcmp(&d.grainUniforms,&grain->uniforms,sizeof d.grainUniforms)==0,
            "main regular and seam use immutable U6");
    for(size_t i=0;i<grainRecords.size();++i)
        require(grainRecords[i].grains&&grainRecords[i].pipeline!=records[i].pipeline&&
                d.drawRanges[grainStart+i]==std::pair{records[i].firstIndex,records[i].indexCount},
                "grain route records actual pipeline and unchanged range");
    std::array<PipelineHandle,3> phases{};
    for(int phase=0;phase<3;++phase){
        const bool native=phase==0;
        macro::TileModelUniforms tile{};
        tile.crop[0]=tile.crop[1]=2.f;tile.screen[2]=native?1.f:.5f;
        tile.owner[3]=phase==2?0.f:1.f;
        d.beginPass({});
        for(size_t i=0;i<grainRecords.size();++i){
            const auto& item=grainRecords[i];
            const auto count=d.drawRanges.size();
            require(!r.bindMacroReplay(d,view,sharedMask,grainMaterial,item,tile,native,
                        [&]{bindSun();return true;}),"grain draw cannot replay without original lease");
            require(r.bindMacroReplay(d,view,sharedMask,grainMaterial,item,tile,native,
                        [&]{bindSun();return true;},grain),"grain scratch binds actual phase");
            require(d.boundPipeline!=item.pipeline&&d.drawRanges.size()==count&&
                    std::memcmp(&d.grainUniforms,&grain->uniforms,sizeof d.grainUniforms)==0&&
                    std::memcmp(&d.current,&item.uniforms,sizeof d.current)==0,
                    "phase binder does not draw and preserves exact U0/U6");
            if(i==0)phases[phase]=d.boundPipeline;
        }
        d.endPass();
    }
    require(phases[0]!=phases[1]&&phases[0]!=phases[2]&&phases[1]!=phases[2]&&
            r.stats().macroGrainReplayBinds==3*grainRecords.size(),
            "three distinct native/base/candidate phase pipelines");
    auto changed=broad;changed[12]+=.001f;
    std::vector<GeometryClipmapReplayDraw> fallbackRecords;
    const auto fallbackWrites=d.grainUniformWrites;
    d.beginPass({});
    require(r.draw(d,view,changed,{},GeometryClipmapGpuPass::Colour,0.f,green,grainMaterial,
                   bindSun,nullptr,[&](const auto& item){fallbackRecords.push_back(item);},grain),
            "changed projection keeps ordinary main draw");
    d.endPass();
    require(fallbackRecords.size()==plan.count&&d.grainUniformWrites==fallbackWrites&&
            std::none_of(fallbackRecords.begin(),fallbackRecords.end(),[](const auto& x){return x.grains;}),
            "projection mismatch never records an analytic route");
    // A stale frame-local publication cannot bind scratch state even if
    // the same geometry/material resources remain alive.
    d.fence=2;d.beginPass({});
    require(!r.bindMacroReplay(d,view,sharedMask,grainMaterial,grainRecords.front(),badTile,true,
                [&]{bindSun();return true;},grain),"stale grain fence refused");
    d.endPass();
    require(d.bufferCreates==oldBuffers&&d.writes==oldWrites,
            "grain main and replay create no geometry or height uploads");
    // Prepare a signed relief texture through the same retained asset owner.
    // Upload happens before any draw; subsequent phases only bind this handle.
    auto reliefAssets=std::make_shared<TerrainControlPbrAssets>(*assets);
    reliefAssets->macroHeightBlendLinearCertified=true;
    TerrainMacroReliefUpload reliefUpload;
    require(buildTerrainMacroReliefUpload(profiles,reliefUpload),"bake publication uses retained palette");
    const auto reliefTexture=d.createTexture(terrainMacroReliefTextureDesc(reliefUpload.layout));
    auto edited=reliefUpload;edited.bytes[1]^=1;
    const auto preUploadWrites=d.writes;
    require(!uploadTerrainMacroRelief(d,reliefTexture,edited)&&d.writes==preUploadWrites,
            "reject edited signed relief before any transfer");
    reliefAssets->macroRelief=uploadTerrainMacroRelief(d,reliefTexture,reliefUpload);
    require(reliefAssets->macroRelief&&d.writes==preUploadWrites+reliefUpload.layout.layers,
            "complete asset-time signed array upload");
    d.uniformLimit=1000;
    auto lowUniformMaterial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,reliefAssets,{},2.f,{},{},2);
    require(lowUniformMaterial&&!lowUniformMaterial->macroAppearance&&
            r.preparePbr(view,lowUniformMaterial,{},true)&&
            !r.prepareMacroGrains(view,lowUniformMaterial,{},broad,{0,1,0},false,true),
            "small optional U5 limit retains ordinary terrain PBR");
    lowUniformMaterial.reset();d.uniformLimit=4096;
    auto reliefMaterial=prepareTerrainControlPbr(d,control,f.atlas,atlas,f.phase,reliefAssets,{},2.f,{},{},2);
    require(reliefMaterial&&r.preparePbr(view,reliefMaterial,{},true)&&
            r.prepareMacroReplay(view,reliefMaterial,{},true),"ordinary relief fallback warm");
    d.textureSlotLimit=14;
    require(!r.prepareMacroGrains(view,reliefMaterial,{},broad,{0,1,0},false,true),
            "relief texture slot capability refuses optional route");
    d.textureSlotLimit=16;d.pendingGrainWarm=true;
    require(!r.prepareMacroGrains(view,reliefMaterial,{},broad,{0,1,0},false,true),
            "pending relief phase keeps ordinary terrain");
    d.pendingGrainWarm=false;
    auto reliefView=r.prepareMacroGrains(view,reliefMaterial,{},broad,{0,1,0},false,true);
    require(reliefView&&reliefView->relief==reliefAssets->macroRelief&&
            reliefView->uniforms.slots[0].appearance.keys[3]==1&&
            reliefView->uniforms.slots[17].appearance.keys[3]==2&&
            reliefView->uniforms.slots[0].grain[1]==reliefAssets->macroRelief->slopeUv[0][0]&&
            reliefView->uniforms.slots[17].grain[2]==reliefAssets->macroRelief->slopeUv[17][1]&&
            reliefView->uniforms.slots[0].shape[3]==4.f&&
            terrainControlMacroTileRate(reliefView->uniforms)==2,
            "actual signed height chart publication at Macro2");
    // Strict masked group uses the actual same immutable chart for all
    // three passes, including transition seam. A pending receiver shader
    // must not fall through to the ordinary receiver depth.
    const auto checkedBuffers=d.bufferCreates,checkedWrites=d.writes;
    d.pendingMacroReceiverWarm=true;
    require(!r.prepareCheckedMacroReceivers(view,reliefMaterial,{},reliefView,true),
            "pending displaced receiver preflight refuses");
    d.pendingMacroReceiverWarm=false;
    const auto checkedGroup=[&](const TerrainControlPbrLease& material,const GeometryClipmapMacroGrainLease& lease){
        require(r.prepareCheckedMacroReceivers(view,material,{},lease,true),"displaced receiver group preflight");
        const auto start=d.drawRanges.size();
        const auto writes=d.grainUniformWrites;
        const auto colourBefore=r.stats().macroReceiverColourDraws;
        const auto materialBefore=r.stats().macroMaterialReceiverDraws;
        const auto surfaceBefore=r.stats().macroSurfaceReceiverDraws;
        std::array<PipelineHandle,3> pipelines{};
        size_t passIndex=0,drawCount=0;
        for(auto pass:{GeometryClipmapGpuPass::ReceiverColour,GeometryClipmapGpuPass::MaterialReceiver,
                       GeometryClipmapGpuPass::SurfaceReceiver}){
            const auto before=d.drawRanges.size();
            d.beginPass({});
            require(r.drawMasked(d,view,*sharedMask,broad,{},pass,green,material,bindSun,nullptr,{},lease),
                    "checked displaced colour/material/normal pass");
            pipelines[passIndex]=d.boundPipeline;
            require(std::memcmp(&d.grainUniforms,&lease->uniforms,sizeof d.grainUniforms)==0&&
                    (!lease->relief||d.boundTextures[14]==lease->relief->texture),
                    "all checked passes bind the same immutable U6 and height texture");
            d.endPass();
            if(!passIndex)drawCount=d.drawRanges.size()-before;
            else require(d.drawRanges.size()-before==drawCount,"same selected draw count");
            for(size_t i=0;i<drawCount;++i)
                require(d.drawRanges[before+i]==d.drawRanges[start+i],"same selected ranges including seam");
            ++passIndex;
        }
        require(drawCount==records.size()&&pipelines[0]!=pipelines[1]&&pipelines[0]!=pipelines[2]&&
                pipelines[1]!=pipelines[2]&&d.grainUniformWrites==writes+6&&
                r.stats().macroReceiverColourDraws==colourBefore+drawCount&&
                r.stats().macroMaterialReceiverDraws==materialBefore+drawCount&&
                r.stats().macroSurfaceReceiverDraws==surfaceBefore+drawCount,
                "checked group selects three distinct depth-writing pipelines");
        auto different=broad;different[12]+=.001f;
        const auto refusalStart=d.drawRanges.size();
        d.beginPass({});
        require(!r.drawMasked(d,view,*sharedMask,different,{},GeometryClipmapGpuPass::MaterialReceiver,
                    green,material,bindSun,nullptr,{},lease),"changed camera projection refused without base fallback");
        d.refuseCheckedPipeline=true;
        require(!r.drawMasked(d,view,*sharedMask,broad,{},GeometryClipmapGpuPass::ReceiverColour,
                    green,material,bindSun,nullptr,{},lease),"late pipeline refusal is fail closed");
        d.refuseCheckedPipeline=false;d.refuseCheckedDraw=true;
        require(!r.drawMasked(d,view,*sharedMask,broad,{},GeometryClipmapGpuPass::SurfaceReceiver,
                    green,material,bindSun,nullptr,{},lease),"late checked draw refusal is fail closed");
        d.refuseCheckedDraw=false;d.endPass();
        require(d.drawRanges.size()==refusalStart,"no ordinary draws on displaced receiver refusal");
    };
    checkedGroup(reliefMaterial,reliefView);
    auto currentGrain=r.prepareMacroGrains(view,grainMaterial,{},broad,{0,1,0},false,true);
    require(bool(currentGrain),"fresh standalone grain receiver chart");
    checkedGroup(grainMaterial,currentGrain);currentGrain.reset();
    require(d.bufferCreates==checkedBuffers&&d.writes==checkedWrites,"checked receivers allocate no meshes or textures");
    const auto reliefDrawWrites=d.writes;
    std::vector<GeometryClipmapReplayDraw> reliefRecords;
    d.beginPass({});
    require(r.drawMasked(d,view,*sharedMask,broad,{},GeometryClipmapGpuPass::Colour,
                         green,reliefMaterial,bindSun,nullptr,
                         [&](const auto& item){reliefRecords.push_back(item);},reliefView),
            "native relief main encoder route");
    require(d.boundTextures[14]==reliefTexture&&
            std::memcmp(&d.grainUniforms,&reliefView->uniforms,sizeof d.grainUniforms)==0,
            "exact U6 and signed height array bound in main");
    d.endPass();
    require(reliefRecords.size()==records.size(),"relief retains selected draw ranges");
    for(int phase=0;phase<3;++phase){
        const bool native=phase==0;
        macro::TileModelUniforms tile{};
        tile.owner[3]=phase==2?0.f:1.f;
        d.beginPass({});
        for(size_t i=0;i<reliefRecords.size();++i){
            const auto& item=reliefRecords[i];
            require(item.grains&&item.pipeline!=grainRecords[i].pipeline&&
                    item.indexCount==records[i].indexCount&&item.firstIndex==records[i].firstIndex,
                    "relief and grain-only pipeline identity are distinct");
            require(r.bindMacroReplay(d,view,sharedMask,reliefMaterial,item,tile,native,
                        [&]{bindSun();return true;},reliefView)&&
                    d.boundTextures[14]==reliefTexture&&
                    std::memcmp(&d.grainUniforms,&reliefView->uniforms,sizeof d.grainUniforms)==0,
                    "all scratch phases bind the actual signed chart lease");
        }
        d.endPass();
    }
    require(r.prepareMacroReplay(view,reliefMaterial,{},true,PixelFormat::RGBA32F),
            "FP32 ordinary custom scratch prewarm");
    auto fp32Relief=r.prepareMacroGrains(view,reliefMaterial,{},broad,{0,1,0},false,true,PixelFormat::RGBA32F);
    require(fp32Relief&&fp32Relief->sampleColorFormat==PixelFormat::RGBA32F,
            "FP32 automatic scratch shares native relief publication");
    macro::TileModelUniforms fp32Tile{};fp32Tile.owner[3]=0.f;
    d.beginPass({});
    require(!r.bindMacroReplay(d,view,sharedMask,reliefMaterial,reliefRecords.front(),fp32Tile,false,
                [&]{bindSun();return true;},reliefView,PixelFormat::RGBA32F),
            "FP16 publication cannot bind FP32 sample pass");
    require(r.bindMacroReplay(d,view,sharedMask,reliefMaterial,reliefRecords.front(),fp32Tile,false,
                [&]{bindSun();return true;},fp32Relief,PixelFormat::RGBA32F),
            "FP32 compatible actual main source");
    d.endPass();fp32Relief.reset();
    require(d.bufferCreates==oldBuffers&&d.writes==reliefDrawWrites,
            "relief main and replay create no geometry or texture uploads");
    reliefView.reset();reliefMaterial.reset();reliefAssets.reset();
    grain.reset();grainMaterial.reset();sharedMask.reset();
    off.reset();material.reset();atlas.reset();view.reset();
    d.fence=0;d.completed=2;
    d.destroyTexture(reliefTexture);
    require(r.shutdown(d)&&f.atlas->shutdown(d)&&f.phase->shutdown(d)&&f.far->shutdown(d),
            "MACRO resource shutdown");
    require(d.grainShaderIds.empty()&&d.grainPipelineIds.empty(),"all grain pipeline resources retired");
    d.destroyTexture(shadow);d.destroyTexture(assets->arrays.baseAo);
    d.destroyTexture(assets->arrays.normalRoughness);d.destroyTexture(assets->arrays.height);
    require(d.textures.empty()&&d.acquireGpuAllocationBudget()->stats().charged()==0,"no additional MACRO mesh/GPU budget");
}
}

int main(){
    rigidModelCasterSource();
    rigidDrawCasterSource();
    posedDrawCasterSource();
    try{testDrawUniforms();testGpuOwner();testTransitionGpuOwner();testStableHeightFeedbackSchedule();testStaticSurfaceHistory();testCheckedSurfaceReceiverFrame();testCheckedOccluderPublication();testLumaOccluderPacket();testBakedMorphOwner();testLocalLightingSources();testReceiverSources();testMacroReceiverSources();testTerrainAppearanceChartTransport();testPbrOwner();testTerrainMacroAssetPublication();testDisplacementOwner();testDisplacementResidualOwner();testDisplacementResidualOwner(true);testResidualReliefRay();testBoundedReliefSearch();testTerrainMacroSplitChart();testTerrainMacroGrainSource();testCombinedReliefRay();testTerrainMacroReliefSource();testTerrainMacroRayVisibility();testTerrainMacroOwner();std::cout<<"GeometryClipmap GPU contract (mock RHI) PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"GeometryClipmap GPU contract FAIL: "<<e.what()<<'\n';return 1;}
}
