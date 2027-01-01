// Actual Vulkan checked software pose -> indexed BVH + status parity.
// Does not enable hardware RT, read back input geometry or claim raster parity.
#include "engine/render/RtDeformCasterSource.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ray_casters.h"
#include "engine/compute/shaders/generated/rt_deform.h"
#include "engine/compute/shaders/generated/luma_direct.h"
#include "engine/compute/shaders/generated/luma_rays.h"
#include "engine/render/LumaGpuReliefPacket.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "engine/gfx/vulkan/VkShaderCompiler.h"
#include "tests/AlwaysCheck.h"
#include <iostream>
#include <cstring>
#include <array>
#include <string_view>

using namespace nemi;
using namespace nemi::render;

int nemiMain(int argc,char** argv){
    const bool compileOnly=argc==2&&std::string_view(argv[1])=="--compile-only";
    const bool requireDevice=argc==2&&std::string_view(argv[1])=="--require-device";
    if(argc>2||(argc==2&&!compileOnly&&!requireDevice))return 2;
    std::vector<uint32_t> spirv;std::string error;
    NEMI_TEST_CHECK(gfx::vk::compileComputeProgram(compute::rt_deform::bendChecked().glsl,spirv,&error));
    NEMI_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    NEMI_TEST_CHECK(gfx::vk::compileComputeProgram(compute::ray_casters::fromVertices().glsl,spirv,&error));
    NEMI_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    NEMI_TEST_CHECK(gfx::vk::compileComputeProgram(compute::luma_direct::directReliefStatus().glsl,spirv,&error));
    NEMI_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    for(const auto& kernel:{compute::luma_direct::directTerrain(),compute::luma_direct::directTerrainStatus()}){
        NEMI_TEST_CHECK(gfx::vk::compileComputeProgram(kernel.glsl,spirv,&error));
        NEMI_TEST_CHECK(spirv.size()>20&&spirv.front()==0x07230203u);
    }
    std::cout<<"[rt-deform-visibility-vulkan] GLSL compile PASS\n";
    if(compileOnly)return 0;
    auto device=gfx::createVulkanDevice(gfx::VulkanWindow{},&error);
    if(!device||!device->supportsComputeGeometryRead()||!device->supportsStorageUniformCompute(9)||
       !device->supportsStorageBufferCopy()){
        std::cout<<"[rt-deform-visibility-vulkan] "<<(requireDevice?"FAIL":"SKIP")<<" caps/device: "<<error<<"\n";
        return requireDevice?1:77;
    }
    auto& dev=*device;
    const auto allocate=[&](size_t bytes,gfx::BufferType type,const void* data=nullptr){
        gfx::BufferDesc d{};d.type=type;d.usage=gfx::Usage::Immutable;d.size=bytes;d.data=data;
        return dev.createBuffer(d);
    };
    const auto expand=compute::createPipeline(dev,compute::ray_casters::fromVertices(),"checked pose indexed expansion");
    const auto refit=compute::createPipeline(dev,compute::ray_casters::refit(),"checked pose refit");
    NEMI_TEST_CHECK(expand.valid()&&refit.valid());
    RtDeform owner(RtDeformPurpose::CheckedVisibility);
    NEMI_TEST_CHECK(owner.supported(dev));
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
    NEMI_TEST_CHECK(dev.computeGeometryReadable(m.vb)&&dev.computeGeometryReadable(m.ib));
    gfx::TextureDesc td{};td.width=6;td.height=1;td.format=gfx::PixelFormat::RGBA32F;td.data=morph.data();
    m.morphTex=dev.createTexture(td);m.morphTexWidth=6;
    td.width=3;td.height=2;td.data=baked.data();
    m.baked.tex=dev.createTexture(td);m.baked.skin=0;m.baked.joints=1;m.baked.rows=2;m.baked.fps=1;
    m.baked.clips.push_back({0,2});
    NEMI_TEST_CHECK(m.morphTex.valid()&&m.baked.tex.valid());
    std::vector<RtDeformCasterPrimitive> poses;
    ModelDraw draw;draw.model=&m;draw.world=mat4::translate({10,0,0});
    NEMI_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    BakedSample sample;sample.clipA=sample.clipB=0;sample.timeA=0;sample.timeB=1;
    sample.loopA=sample.loopB=false;sample.mix=.5f;draw.baked=&sample;
    draw.world=mat4::translate({20,0,0});
    NEMI_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,42,7,poses,16));
    NEMI_TEST_CHECK(poses.size()==2);
    const std::array<GiGpuDeformedCasterBatch,2> batches{poses[0].deformedCasterBatch(owner),poses[1].deformedCasterBatch(owner)};
    const std::array<GiGpuBvhTri,1> prefix{{{{1,0,1,0},{2,0,1,0},{1,1,1,0},{}}}};
    GiGpuCasterRefitTopology topology;NEMI_TEST_CHECK(makeGiGpuCasterRefitTopology(3,topology));
    GiGpuCasterStatusTail tail;NEMI_TEST_CHECK(giGpuCasterStatusTail(topology.nodes.size(),sizeof(GiGpuBvhNode),offsetof(GiGpuBvhNode,meta),tail));
    // CPU relief prefix shares the actual dynamic pose expansion/refit.
    // Retain original level-zero bytes from the real uploaded model.
    Model reliefModel;reliefModel.images.resize(2);reliefModel.materials.resize(1);
    auto& reliefMat=reliefModel.materials[0];reliefMat.normalTex=0;
    reliefMat.macro.mode=macro::MaterialMode::NormalHeight;reliefMat.macro.heightTex=1;
    reliefMat.macro.maxDisplacementMetres=.04f;
    for(auto& image:reliefModel.images){image.width=image.height=2;image.rgba.assign(16,255);}
    reliefModel.images[1].retainMacroHeightVisibility=true;
    NEMI_TEST_CHECK(uploadStandaloneImage(dev,reliefModel.images[0])&&uploadStandaloneImage(dev,reliefModel.images[1]));
    const auto material=macro::captureUploadedMacroRelief(dev,reliefModel,reliefMat);
    NEMI_TEST_CHECK(material);
    const std::array<LumaGpuReliefBinding,1> bindings{{{&reliefModel,&reliefMat,&*material}}};
    std::array<GiCpuAlphaTriangle,1> coverage{};
    coverage[0].image=GiCpuAlphaTriangle::Relief;coverage[0].reliefSource=0;
    coverage[0].uv={float2{0,0},float2{1,0},float2{0,1}};
    const auto fixed=LumaGpuReliefPacket::buildFixed(dev,coverage,{},3,prefix,bindings,42,7);
    NEMI_TEST_CHECK(fixed);
    const size_t physical=tail.physicalNodes+fixed->nodes().size();
    GiGpuCasterCandidateBuffers dst{allocate(3*sizeof(GiGpuBvhTri),gfx::BufferType::Storage),
        allocate(physical*sizeof(GiGpuBvhNode),gfx::BufferType::Storage),allocate(4,gfx::BufferType::Storage)};
    const auto ray=compute::createPipeline(dev,compute::luma_rays::distancesReliefStatus(),"ALR2 refit status + ray");
    const std::array<float4,2> query{{{1.2f,.2f,2,.98f},{0,0,-1,0}}};
    const auto rayInput=allocate(sizeof(query),gfx::BufferType::Storage,query.data());
    const auto rayOutput=allocate(sizeof(float),gfx::BufferType::Storage);
    NEMI_TEST_CHECK(ray.valid()&&rayInput.valid()&&rayOutput.valid());
    GiGpuCasterCandidateReceipt receipt;
    // Dedicated buffer types remain rejected by the ordinary writable
    // storage API, even though their allocations have storage usage.
    for(int invalidSlot:{1,2}) {
        NEMI_TEST_CHECK(dev.beginCompute(expand));
        dev.setComputeBuffer(0,dst.triangles);
        const auto geometry=invalidSlot==1?m.vb:m.ib;
        dev.setComputeBuffer(invalidSlot,geometry);
        NEMI_TEST_CHECK(dev.bindComputeGeometryRead(3-invalidSlot,invalidSlot==1?m.ib:m.vb));
        dev.setComputeBuffer(3,dst.status);
        GiGpuCasterExpandUniforms probe;probe.world=mat4::identity();
        probe.range={0,1,0,3};probe.span={0,3,0,0};
        dev.setComputeUniforms(&probe,sizeof(probe));
        NEMI_TEST_CHECK(!dev.dispatchChecked(1));dev.endCompute();
    }
    // A fresh encoder must recover. The real pose and expansion below
    // read both dedicated inputs and publish to ordinary Storage buffers.
    NEMI_TEST_CHECK(encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,{}, {},42,7,dst,receipt,3,batches,
                                                      nullptr,&*fixed));
    const auto dispatchRay=[&](uint32_t count){
        NEMI_TEST_CHECK(dev.beginCompute(ray));
        dev.setComputeBuffer(0,dst.triangles);dev.setComputeBuffer(1,dst.nodes);
        dev.setComputeBuffer(2,rayInput);dev.setComputeBuffer(3,rayOutput);
        const std::array<uint32_t,4> params{count,1,uint32_t(tail.physicalNodes+fixed->nodes().size()),3};
        dev.setComputeUniforms(params.data(),sizeof params);
        NEMI_TEST_CHECK(dev.dispatchChecked(1));dev.endCompute();
    };
    dispatchRay(receipt.nodes);
    // Diagnostic readback of produced packet only; waits are test-only.
    std::vector<uint8_t> tris,nodes,status,rayBytes;
    NEMI_TEST_CHECK(dev.readBufferAsync(rayOutput,sizeof(float),[&](auto v){rayBytes=std::move(v);}));
    NEMI_TEST_CHECK(dev.readBufferAsync(dst.triangles,3*sizeof(GiGpuBvhTri),[&](auto v){tris=std::move(v);}));
    NEMI_TEST_CHECK(dev.readBufferAsync(dst.nodes,physical*sizeof(GiGpuBvhNode),[&](auto v){nodes=std::move(v);}));
    NEMI_TEST_CHECK(dev.readBufferAsync(dst.status,4,[&](auto v){status=std::move(v);}));
    dev.endFrame();
    for(int i=0;i<12&&(tris.empty()||nodes.empty()||status.empty()||rayBytes.empty());++i){dev.beginFrame(64,64);dev.endFrame();}
    NEMI_TEST_CHECK(tris.size()==3*sizeof(GiGpuBvhTri)&&nodes.size()==physical*sizeof(GiGpuBvhNode)&&status.size()==4&&
        rayBytes.size()==sizeof(float));
    float distance=0;std::memcpy(&distance,rayBytes.data(),sizeof distance);
    NEMI_TEST_CHECK(std::abs(distance-.96f)<1e-5f&&
        std::memcmp(nodes.data()+tail.physicalNodes*sizeof(GiGpuBvhNode),fixed->nodes().data(),fixed->nodes().size_bytes())==0);
    uint32_t word=0,mirror=0;std::memcpy(&word,status.data(),4);std::memcpy(&mirror,nodes.data()+tail.statusOffset,4);
    NEMI_TEST_CHECK(giGpuCasterStatusAccepted(word)&&mirror==word);
    GiGpuBvhTri skin{},bake{};std::memcpy(&skin,tris.data()+sizeof(GiGpuBvhTri),sizeof(skin));
    std::memcpy(&bake,tris.data()+2*sizeof(GiGpuBvhTri),sizeof(bake));
    NEMI_TEST_CHECK(skin.a.x==12.f&&skin.b.x==13.f&&skin.a.z==3.f);
    NEMI_TEST_CHECK(bake.a.x==25.f&&bake.b.x==26.f&&bake.a.z==3.f);
    GiGpuBvhNode root{};std::memcpy(&root,nodes.data(),sizeof(root));
    NEMI_TEST_CHECK(root.lo.x==1.f&&root.hi.x==26.f&&root.hi.z==3.f);
    NEMI_TEST_CHECK(owner.visibilityReleaseReady(dev));
    // Negative GPU-data case: nonzero weight with palette slot 255.
    // CPU packet metadata is valid; shader must detect the invalid slot.
    const auto oldVb=m.vb;
    verts[0].joints[0]=255;
    dev.beginFrame(64,64);
    m.vb=allocate(sizeof(verts),gfx::BufferType::Vertex,verts.data());m.markGeometryChanged();
    draw.baked=nullptr;poses.clear();
    NEMI_TEST_CHECK(appendRtDeformCasterPrimitives(dev,draw,false,1,43,8,poses,16));
    const std::array<GiGpuDeformedCasterBatch,1> invalid{poses[0].deformedCasterBatch(owner)};
    status.clear();nodes.clear();rayBytes.clear();
    const auto invalidTail=LumaGpuReliefPacket::buildFixed(dev,coverage,{},2,prefix,bindings,43,8);
    NEMI_TEST_CHECK(invalidTail);
    NEMI_TEST_CHECK(encodeGiGpuMixedCasterCandidate(dev,{expand,refit,{},{}},prefix,{},{},43,8,dst,receipt,3,invalid,
                                                      nullptr,&*invalidTail));
    dispatchRay(receipt.nodes);
    NEMI_TEST_CHECK(dev.readBufferAsync(rayOutput,sizeof(float),[&](auto v){rayBytes=std::move(v);}));
    NEMI_TEST_CHECK(dev.readBufferAsync(dst.status,4,[&](auto v){status=std::move(v);}));
    NEMI_TEST_CHECK(dev.readBufferAsync(dst.nodes,tail.physicalNodes*sizeof(GiGpuBvhNode),[&](auto v){nodes=std::move(v);}));
    dev.endFrame();
    for(int i=0;i<12&&(status.empty()||nodes.empty()||rayBytes.empty());++i){dev.beginFrame(64,64);dev.endFrame();}
    NEMI_TEST_CHECK(status.size()==4&&nodes.size()==tail.physicalNodes*sizeof(GiGpuBvhNode)&&
        rayBytes.size()==sizeof(float));
    std::memcpy(&distance,rayBytes.data(),sizeof distance);
    NEMI_TEST_CHECK(distance==query[0].w); // invalid GPU status: the ray meets nothing, though the triangle is there
    std::memcpy(&word,status.data(),4);std::memcpy(&mirror,nodes.data()+tail.statusOffset,4);
    NEMI_TEST_CHECK(word==(kGiGpuCasterStatusComplete|kGiGpuCasterStatusInvalid)&&mirror==word&&!giGpuCasterStatusAccepted(word));
    NEMI_TEST_CHECK(owner.visibilityReleaseReady(dev));owner.releaseAll(dev);
    for(auto h:{oldVb,m.vb,m.ib,dst.triangles,dst.nodes,dst.status})dev.destroyBuffer(h);
    dev.destroyTexture(m.morphTex);dev.destroyTexture(m.baked.tex);
    // A box that is turned inside out is what the refit writes for triangles that are not there: no ray enters it.
    const auto plain=compute::createPipeline(dev,compute::luma_rays::distances(),"rays and an empty box");
    NEMI_TEST_CHECK(plain.valid());
    for(bool empty:{false,true}) {
        const std::array<GiGpuBvhTri,1> one{{{{0,0,1,0},{1,0,1,0},{0,1,1,0},{}}}};
        std::array<GiGpuBvhNode,1> box{};
        box[0].lo={0,0,1,0};box[0].hi={1,1,1,0};box[0].meta={0,0,0,1};
        if(empty)std::swap(box[0].lo,box[0].hi);
        const std::array<float4,2> down{{{.2f,.2f,2,5},{0,0,-1,0}}};
        const auto triangle=allocate(sizeof(one),gfx::BufferType::Storage,one.data()),node=allocate(sizeof(box),gfx::BufferType::Storage,box.data()),
            input=allocate(sizeof(down),gfx::BufferType::Storage,down.data()),output=allocate(sizeof(float),gfx::BufferType::Storage);
        std::vector<uint8_t> bytes;
        dev.beginFrame(64,64);
        NEMI_TEST_CHECK(dev.beginCompute(plain));
        int slot=0;for(auto h:{triangle,node,input,output})dev.setComputeBuffer(slot++,h);
        const std::array<uint32_t,4> params{1,1,1,1};
        dev.setComputeUniforms(params.data(),sizeof params);
        NEMI_TEST_CHECK(dev.dispatchChecked(1));dev.endCompute();
        NEMI_TEST_CHECK(dev.readBufferAsync(output,sizeof(float),[&](auto v){bytes=std::move(v);}));
        dev.endFrame();
        for(int k=0;k<8&&bytes.empty();++k){dev.beginFrame(64,64);dev.endFrame();}
        float distance=0;NEMI_TEST_CHECK(bytes.size()==sizeof(float));std::memcpy(&distance,bytes.data(),sizeof(float));
        NEMI_TEST_CHECK(std::abs(distance-(empty?5.f:1.f))<1e-5f);
        for(auto h:{triangle,node,input,output})dev.destroyBuffer(h);
    }
    dev.destroyCompute(plain);
    dev.destroyCompute(expand);dev.destroyCompute(refit);dev.destroyCompute(ray);
    dev.destroyBuffer(rayInput);dev.destroyBuffer(rayOutput);releaseModel(dev,reliefModel);
    std::cout<<"[rt-deform-visibility-vulkan] actual posed positions / ALR2 ray / invalid joint / status PASS\n";
    return 0;
}
