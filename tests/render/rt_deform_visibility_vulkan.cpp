// Actual Vulkan checked software pose -> indexed BVH + status parity.
// Does not enable hardware RT, read back input geometry or claim raster parity.
#include "engine/render/RtDeformCasterSource.h"
#include "engine/render/GiGpuCasterVulkanShaders.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <cstring>
#include <array>
#include <string_view>

using namespace aiverse;
using namespace aiverse::render;

int main(int argc,char** argv){
    const bool compileOnly=argc==2&&std::string_view(argv[1])=="--compile-only";
    const bool requireDevice=argc==2&&std::string_view(argv[1])=="--require-device";
    if(argc>2||(argc==2&&!compileOnly&&!requireDevice))return 2;
    std::vector<uint32_t> spirv;std::string error;
    AIVERSE_TEST_CHECK(gfx::vk::compileComputeProgram(rtDeformVisibilityKernelGlsl(),spirv,error));
    AIVERSE_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    AIVERSE_TEST_CHECK(gfx::vk::compileComputeProgram(kGiGpuCasterExpandGlsl,spirv,&error));
    AIVERSE_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    std::cout<<"[rt-deform-visibility-vulkan] GLSL compile PASS\n";
    if(compileOnly)return 0;
    auto device=gfx::createVulkanDevice(gfx::VulkanWindow{},&error);
    if(!device||!device->supportsComputeGeometryRead()||!device->supportsBufferPushConstantCompute(6)||
       !device->supportsStorageBufferCopy()){
        std::cout<<"[rt-deform-visibility-vulkan] "<<(requireDevice?"FAIL":"SKIP")<<" caps/device: "<<error<<"\n";
        return requireDevice?1:77;
    }
    auto& dev=*device;
    const auto allocate=[&](size_t bytes,gfx::BufferType type,const void* data=nullptr){
        gfx::BufferDesc d{};d.type=type;d.usage=gfx::Usage::Immutable;d.size=bytes;d.data=data;
        return dev.createBuffer(d);
    };
    const auto expand=dev.createCompute({nullptr,kGiGpuCasterExpandGlsl,"checked pose indexed expansion",gfx::VulkanComputeLayout::BufferPushConstants});
    const auto refit=dev.createCompute({nullptr,kGiGpuCasterRefitGlsl,"checked pose refit",gfx::VulkanComputeLayout::BufferPushConstants});
    AIVERSE_TEST_CHECK(expand.valid()&&refit.valid());
    RtDeform owner(RtDeformPurpose::CheckedVisibility);
    AIVERSE_TEST_CHECK(owner.supported(dev));
    Model m;m.nodes.resize(2);m.nodes[0].mesh=0;m.nodes[0].skin=0;
    m.bindWorld.resize(2);m.bindWorld[1]=mat4::translate({2,0,0});
    m.meshes.resize(1);m.materials.resize(1);m.skins.resize(1);
    m.skins[0].joints={1};m.skins[0].inverseBind.resize(1);
    Primitive p;p.indexCount=p.vertexCount=3;p.jointPalette={0};p.morphTargets=1;
    m.meshes[0].primitives.push_back(p);m.nodes[0].weights[0]=.5f;
    std::array<ModelVertex,3> verts{};
    verts[0].pos={0,0,2};verts[1].pos={1,0,2};verts[2].pos={0,1,2};
    for(auto& v:verts){v.joints[0]=0;v.weights[0]=255;for(int k=1;k<4;++k)v.weights[k]=0;}
    const uint32_t indices[3]={0,1,2};
    std::array<float4,6> morph{};
    for(int k=0;k<3;++k)morph[k*2]={0,0,2,0};
    // Baked row 0: translate X by 4, row 1: translate X by 6.
    const std::array<float4,6> baked{{{1,0,0,4},{0,1,0,0},{0,0,1,0},
                                      {1,0,0,6},{0,1,0,0},{0,0,1,0}}};
    dev.beginFrame(64,64);
    m.vb=allocate(sizeof(verts),gfx::BufferType::Vertex,verts.data());
    m.ib=allocate(sizeof(indices),gfx::BufferType::Index,indices);
    AIVERSE_TEST_CHECK(dev.computeGeometryReadable(m.vb)&&dev.computeGeometryReadable(m.ib));
    gfx::TextureDesc td{};td.width=6;td.height=1;td.format=gfx::PixelFormat::RGBA32F;td.data=morph.data();
    m.morphTex=dev.createTexture(td);m.morphTexWidth=6;
    td.width=3;td.height=2;td.data=baked.data();
    m.baked.tex=dev.createTexture(td);m.baked.skin=0;m.baked.joints=1;m.baked.rows=2;m.baked.fps=1;
    m.baked.clips.push_back({0,2});
    AIVERSE_TEST_CHECK(m.morphTex.valid()&&m.baked.tex.valid());
    std::vector<RtDeformCasterPrimitive> poses;
    ModelDraw draw;draw.model=&m;draw.world=mat4::translate({10,0,0});
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    BakedSample sample;sample.clipA=sample.clipB=0;sample.timeA=0;sample.timeB=1;
    sample.loopA=sample.loopB=false;sample.mix=.5f;draw.baked=&sample;
    draw.world=mat4::translate({20,0,0});
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    AIVERSE_TEST_CHECK(poses.size()==2);
    const std::array<GiGpuDeformedCasterBatch,2> batches{poses[0].deformedCasterBatch(owner),poses[1].deformedCasterBatch(owner)};
    const std::array<GiGpuBvhTri,1> prefix{{{{1,0,1,0},{2,0,1,0},{1,1,1,0},{}}}};
    GiGpuCasterRefitTopology topology;AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(3,topology));
    GiGpuCasterStatusTail tail;AIVERSE_TEST_CHECK(giGpuCasterStatusTail(topology.nodes.size(),sizeof(GiGpuBvhNode),offsetof(GiGpuBvhNode,meta),tail));
    GiGpuCasterCandidateBuffers dst{allocate(3*sizeof(GiGpuBvhTri),gfx::BufferType::Storage),
        allocate(tail.physicalNodes*sizeof(GiGpuBvhNode),gfx::BufferType::Storage),allocate(4,gfx::BufferType::Storage)};
    GiGpuCasterCandidateReceipt receipt;
    // Dedicated buffer types remain rejected by the ordinary writable
    // storage API, even though their allocations have storage usage.
    AIVERSE_TEST_CHECK(dev.beginCompute(expand));
    dev.setComputeBuffer(0,dst.triangles);
    dev.setComputeBuffer(1,m.vb); // explicitly invalid binding
    AIVERSE_TEST_CHECK(dev.bindComputeGeometryRead(2,m.ib));
    dev.setComputeBuffer(3,dst.status);
    GiGpuCasterExpandUniforms probe;probe.world=mat4::identity();
    probe.range={0,1,0,3};probe.span={0,3,0,0};
    dev.setComputeUniforms(&probe,sizeof(probe));
    AIVERSE_TEST_CHECK(!dev.dispatchChecked(1));dev.endCompute();
    AIVERSE_TEST_CHECK(encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,{}, {},42,7,dst,receipt,3,batches));
    // Diagnostic readback of produced packet only; waits are test-only.
    std::vector<uint8_t> tris,nodes,status;
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.triangles,3*sizeof(GiGpuBvhTri),[&](auto v){tris=std::move(v);}));
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.nodes,tail.physicalNodes*sizeof(GiGpuBvhNode),[&](auto v){nodes=std::move(v);}));
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.status,4,[&](auto v){status=std::move(v);}));
    dev.endFrame();
    for(int i=0;i<12&&(tris.empty()||nodes.empty()||status.empty());++i){dev.beginFrame(64,64);dev.endFrame();}
    AIVERSE_TEST_CHECK(tris.size()==3*sizeof(GiGpuBvhTri)&&nodes.size()==tail.physicalNodes*sizeof(GiGpuBvhNode)&&status.size()==4);
    uint32_t word=0,mirror=0;std::memcpy(&word,status.data(),4);std::memcpy(&mirror,nodes.data()+tail.statusOffset,4);
    AIVERSE_TEST_CHECK(giGpuCasterStatusAccepted(word)&&mirror==word);
    GiGpuBvhTri skin{},bake{};std::memcpy(&skin,tris.data()+sizeof(GiGpuBvhTri),sizeof(skin));
    std::memcpy(&bake,tris.data()+2*sizeof(GiGpuBvhTri),sizeof(bake));
    AIVERSE_TEST_CHECK(skin.a.x==12.f&&skin.b.x==13.f&&skin.a.z==3.f);
    AIVERSE_TEST_CHECK(bake.a.x==25.f&&bake.b.x==26.f&&bake.a.z==3.f);
    GiGpuBvhNode root{};std::memcpy(&root,nodes.data(),sizeof(root));
    AIVERSE_TEST_CHECK(root.lo.x==1.f&&root.hi.x==26.f&&root.hi.z==3.f);
    AIVERSE_TEST_CHECK(owner.visibilityReleaseReady(dev));
    // Negative GPU-data case: nonzero weight with palette slot 255.
    // CPU packet metadata is valid; shader must detect the invalid slot.
    const auto oldVb=m.vb;
    verts[0].joints[0]=255;
    dev.beginFrame(64,64);
    m.vb=allocate(sizeof(verts),gfx::BufferType::Vertex,verts.data());m.markGeometryChanged();
    draw.baked=nullptr;poses.clear();
    AIVERSE_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,43,8,poses,16));
    const std::array<GiGpuDeformedCasterBatch,1> invalid{poses[0].deformedCasterBatch(owner)};
    status.clear();nodes.clear();
    AIVERSE_TEST_CHECK(encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},{},{},{},43,8,dst,receipt,3,invalid));
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.status,4,[&](auto v){status=std::move(v);}));
    AIVERSE_TEST_CHECK(dev.readBufferAsync(dst.nodes,tail.physicalNodes*sizeof(GiGpuBvhNode),[&](auto v){nodes=std::move(v);}));
    dev.endFrame();
    for(int i=0;i<12&&(status.empty()||nodes.empty());++i){dev.beginFrame(64,64);dev.endFrame();}
    AIVERSE_TEST_CHECK(status.size()==4&&nodes.size()==tail.physicalNodes*sizeof(GiGpuBvhNode));
    std::memcpy(&word,status.data(),4);std::memcpy(&mirror,nodes.data()+tail.statusOffset,4);
    AIVERSE_TEST_CHECK(word==(kGiGpuCasterStatusComplete|kGiGpuCasterStatusInvalid)&&mirror==word&&!giGpuCasterStatusAccepted(word));
    AIVERSE_TEST_CHECK(owner.visibilityReleaseReady(dev));owner.releaseAll(dev);
    for(auto h:{oldVb,m.vb,m.ib,dst.triangles,dst.nodes,dst.status})dev.destroyBuffer(h);
    dev.destroyTexture(m.morphTex);dev.destroyTexture(m.baked.tex);
    dev.destroyCompute(expand);dev.destroyCompute(refit);
    std::cout<<"[rt-deform-visibility-vulkan] actual posed positions / invalid joint / status PASS\n";
    return 0;
}
