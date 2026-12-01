// Recording RHI exercises source admission and pose -> indexed expansion
// encoding. It deliberately does not pretend to execute Metal kernels.
#include "engine/render/RtDeformCasterSource.h"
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
    gfx::TextureHandle createTexture(const gfx::TextureDesc& d)override{
        const auto h=FakeDevice::createTexture(d);textureSpecs[h.id]={d.width,d.height,d.format};return h;
    }
    void destroyTexture(gfx::TextureHandle h)override{
        textureSpecs.erase(h.id);FakeDevice::destroyTexture(h);
    }
    bool refuse=false;
    bool updateStorageBufferChecked(gfx::BufferHandle h,const void* p,size_t bytes,size_t off)override{
        if(refuse)return false;updateBuffer(h,p,bytes,off);return true;
    }
};
int main(){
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
    draw.vertexOverride=override;draw.vertexOverrideCount=3;
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,casters,16));
    AIVERSE_TEST_CHECK(casters.size()==2&&casters[1].mode()==kRtDeformSkin);
    draw.vertexOverride={};draw.vertexOverrideCount=0;
    tex.width=3;tex.height=2;
    m.baked.tex=dev.createTexture(tex);m.baked.rows=2;m.baked.joints=1;m.baked.skin=0;
    m.baked.fps=30.f;BakedSample baked;draw.baked=&baked;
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
    AIVERSE_TEST_CHECK(!deform.visibilityReleaseReady(dev));
    const auto resident=dev.buffers.size();
    deform.releaseAll(dev); // not a real fence yet
    AIVERSE_TEST_CHECK(dev.buffers.size()==resident);
    ++dev.serial;AIVERSE_TEST_CHECK(!casters[0].current(dev,42,7));
    AIVERSE_TEST_CHECK(deform.visibilityReleaseReady(dev));
    dev.endFrame();
    const std::string_view shader=rtDeformVisibilityKernelMsl();
    AIVERSE_TEST_CHECK(shader.find("#define RTD_CHECKED_VISIBILITY 1")!=std::string_view::npos&&
        shader.find("ji[q]>=u.e.y")<shader.find("r0 += P[u.b.y + slot * 3u]"));
    AIVERSE_TEST_CHECK(shader.find("!all(isfinite(p.xyz))")!=std::string_view::npos);
    deform.releaseAll(dev);dev.destroyCompute(expand);
    for(auto h:{m.vb,m.ib,override,tris,status})dev.destroyBuffer(h);
    dev.destroyTexture(m.morphTex);dev.destroyTexture(m.baked.tex);
    AIVERSE_TEST_CHECK(dev.buffers.empty()&&dev.textures.empty());
}
