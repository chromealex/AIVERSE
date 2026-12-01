#include "engine/render/GiGpuChunkBvhCache.h"
#include "engine/render/GiGpuSmallScene.h"
#include "engine/render/LumaWeavePagedGeometryUpload.h"
#include "engine/render/GiGpuCasterRefitMetal.h"
#include "engine/render/LumaWeavePbrMetalShader.h"
#include <string_view>
#include "tests/cloth/FakeDevice.h"
#include "tests/AlwaysCheck.h"
#include <cstddef>
#include <cstdint>
#include <vector>

using namespace aiverse::render;

struct UploadDevice : FakeDevice {
    struct Write {uint32_t buffer=0;size_t offset=0,bytes=0;};
    std::vector<Write> writes;
    bool supports(gfx::PixelFormat f) const override {
        return f==gfx::PixelFormat::RGBA16F || FakeDevice::supports(f);
    }
    void updateBuffer(gfx::BufferHandle h,const void* data,size_t size,size_t offset=0) override {
        FakeDevice::updateBuffer(h,data,size,offset);
        writes.push_back({h.id,offset,size});
    }
};
static std::vector<StaticShadowGeometry::Triangle> wall(float x,float height) {
    return {{{x-1,-1,height},{x+1,-1,height},{x+1,1,height},0},
            {{x-1,-1,height},{x+1,1,height},{x-1,1,height},0}};
}

struct LumaUploadDevice : UploadDevice {
    uint64_t submitted=1,completed=0;
    int failAfter=-1;
    uint64_t gpuSubmissionFence()const override{return submitted;}
    uint64_t gpuCompletedFence()const override{return completed;}
    bool updateStorageBufferChecked(gfx::BufferHandle h,const void* p,size_t bytes,size_t offset)override{
        if(failAfter==0)return false;
        if(failAfter>0)--failAfter;
        updateBuffer(h,p,bytes,offset);return true;
    }
};
static void lumaPagedPublication(){
    GiChunkedGeometryBuilder source;
    for(uint64_t i=0;i<64;++i)source.replace(i,wall(float(i)*12.f,2),{{.5f,.5f,.5f}});
    GiGpuChunkBvhCache cache;cache.refresh(source.publish());
    auto first=cache.pack(),second=first,third=first;
    second.triangles[4].albedo.x=.25f;
    third.triangles[4].albedo.x=.75f;
    LumaUploadDevice dev;dev.info_.backend=gfx::Backend::Metal;
    LumaWeavePagedGeometryUpload gpu;
    AIVERSE_TEST_CHECK(gpu.publish(dev,first)&&gpu.stats().full);
    const auto fullBytes=gpu.stats().bytes;
    const auto original=gpu.triangles();
    gpu.markRead(dev);
    dev.writes.clear();
    AIVERSE_TEST_CHECK(gpu.publish(dev,first)&&gpu.stats().reusedActive&&dev.writes.empty());
    ++dev.submitted;
    AIVERSE_TEST_CHECK(gpu.publish(dev,second)&&gpu.triangles()!=original);
    const auto secondHandle=gpu.triangles();
    gpu.markRead(dev);
    // The first slot is still in flight, despite having another free CPU view.
    dev.writes.clear();
    AIVERSE_TEST_CHECK(!gpu.publish(dev,third)&&dev.writes.empty()&&gpu.triangles()==secondHandle);
    dev.completed=1;++dev.submitted;
    // Force a failure on the second stream, after an actual triangle write.
    third.nodes[0].lo.x-=1.f;
    dev.failAfter=1;
    const auto acceptedBytes=dev.buffers.at(secondHandle.id);
    AIVERSE_TEST_CHECK(!gpu.publish(dev,third)&&dev.writes.size()==1);
    AIVERSE_TEST_CHECK(gpu.triangles()==secondHandle&&dev.buffers.at(secondHandle.id)==acceptedBytes);
    dev.failAfter=-1;dev.completed=3;++dev.submitted;dev.writes.clear();
    AIVERSE_TEST_CHECK(gpu.publish(dev,third)&&gpu.triangles()==original&&gpu.stats().full);
    // After both slots are warm, a one-record change is a genuine partial upload.
    auto fourth=second;fourth.triangles[5].albedo.y=.125f;
    dev.completed=4;++dev.submitted;dev.writes.clear();
    AIVERSE_TEST_CHECK(gpu.publish(dev,fourth)&&gpu.triangles()==secondHandle);
    AIVERSE_TEST_CHECK(!gpu.stats().full&&gpu.stats().bytes==sizeof(GiGpuBvhTri)&&gpu.stats().bytes<fullBytes);
    AIVERSE_TEST_CHECK(dev.writes.size()==1&&dev.buffers.size()==4);
    AIVERSE_TEST_CHECK(!gpu.shutdown());
    dev.completed=5;AIVERSE_TEST_CHECK(gpu.shutdown()&&dev.buffers.empty());
}
struct CasterEncodeDevice:LumaUploadDevice{
    uint64_t frameSerial()const override{return submitted;}
    bool bufferInfo(gfx::BufferHandle h,gfx::BufferInfo& out)const override{
        auto i=buffers.find(h.id);if(i==buffers.end())return false;
        out={i->second.size(),1};return true;
    }
};
static void gpuCasterRefitContract(){
    // CPU oracle: same non-spatial balanced topology, actual ray result
    // across the complete input order, including a partial final leaf.
    std::vector<GiGpuBvhTri> prefix;
    for(size_t i=0;i<17;++i){
        const float x=float(i)*3;
        prefix.push_back({{x-1,-1,2,0},{x+1,-1,2,0},{x,1,2,0},{}});
    }
    GiGpuBvh oracle;
    AIVERSE_TEST_CHECK(refitGiGpuCasterCpuReference(prefix,oracle));
    for(size_t i=0;i<17;++i)
        AIVERSE_TEST_CHECK(std::abs(oracle.trace({float(i)*3,0,0},{0,0,1},10).distance-2.f)<1e-5f);
    GiGpuCasterRefitTopology topology;
    AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(65536,topology)&&topology.levels.size()==15);
    AIVERSE_TEST_CHECK(!makeGiGpuCasterRefitTopology(65537,topology)&&topology.triangleCount==65536);

    CasterEncodeDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.computeEnabled=true;
    const auto buffer=[&](size_t bytes,gfx::BufferType type=gfx::BufferType::Storage){
        gfx::BufferDesc d{};d.type=type;d.size=bytes;return dev.createBuffer(d);
    };
    Model m;m.vb=buffer(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
    m.ib=buffer(3*sizeof(uint32_t),gfx::BufferType::Index);
    m.nodes.resize(1);m.nodes[0].mesh=0;m.bindWorld.resize(1);
    m.meshes.resize(1);m.materials.resize(1);
    Primitive p;p.indexCount=p.vertexCount=3;m.meshes[0].primitives.push_back(p);
    // Source CPU arrays deliberately absent: actual GPU stream and IB are used.
    ModelDraw draw;draw.model=&m;draw.vertexOverride=buffer(3*sizeof(ModelVertex));
    draw.vertexOverrideCount=3;draw.world=mat4::translate({4,0,0});
    std::vector<GiGpuVertexCasterRange> ranges;
    AIVERSE_TEST_CHECK(appendGiGpuVertexOverrideCasters(dev,draw,1,42,ranges,64)&&ranges.size()==1);
    AIVERSE_TEST_CHECK(ranges[0].vertices==draw.vertexOverride&&ranges[0].indices==m.ib);
    auto expand=dev.createCompute({kGiGpuCasterExpandMsl,nullptr,"caster expand"});
    auto refit=dev.createCompute({kGiGpuCasterRefitMsl,nullptr,"caster refit"});
    GiGpuCasterCandidateBuffers dst{buffer(18*sizeof(GiGpuBvhTri)),buffer(64*sizeof(GiGpuBvhNode)),buffer(4)};
    GiGpuCasterCandidateReceipt result;
    dev.beginFrame(1,1);
    AIVERSE_TEST_CHECK(encodeGiGpuCasterCandidateMetal(dev,expand,refit,prefix,ranges,42,1,dst,result));
    AIVERSE_TEST_CHECK(result.encoded&&result.triangles==18&&result.sceneToken==42&&result.fence==1);
    GiGpuCasterRefitTopology expected;AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(18,expected));
    AIVERSE_TEST_CHECK(result.nodes==expected.nodes.size()&&dev.dispatchCount==1+expected.levels.size());
    const auto count=dev.dispatchCount;
    AIVERSE_TEST_CHECK(!encodeGiGpuCasterCandidateMetal(dev,expand,refit,prefix,ranges,43,2,dst,result)&&!result.encoded&&dev.dispatchCount==count);
    ++dev.submitted;
    AIVERSE_TEST_CHECK(!encodeGiGpuCasterCandidateMetal(dev,expand,refit,prefix,ranges,42,2,dst,result)&&!result.encoded);
    ranges.clear();
    AIVERSE_TEST_CHECK(appendGiGpuVertexOverrideCasters(dev,draw,1,42,ranges,64));
    auto overlapping=dst;overlapping.triangles=draw.vertexOverride;
    AIVERSE_TEST_CHECK(!encodeGiGpuCasterCandidateMetal(dev,expand,refit,{},ranges,42,2,overlapping,result)&&!result.encoded);
    dev.failAfter=1;
    AIVERSE_TEST_CHECK(!encodeGiGpuCasterCandidateMetal(dev,expand,refit,prefix,ranges,42,2,dst,result)&&!result.encoded&&dev.dispatchCount==count);
    dev.endFrame();
    for(auto h:{m.vb,m.ib,draw.vertexOverride,dst.triangles,dst.nodes,dst.status})dev.destroyBuffer(h);
    dev.destroyCompute(expand);dev.destroyCompute(refit);
    AIVERSE_TEST_CHECK(dev.buffers.empty());
}
static void mixedCasterBudgetContract(){
    GiGpuCasterTriangleBudget budget(65536);
    AIVERSE_TEST_CHECK(budget.add(1)&&budget.addIndices(3)&&budget.add(65534));
    AIVERSE_TEST_CHECK(budget.used()==65536&&budget.remaining()==0&&!budget.add(1)&&
                       !budget.addIndices(4)&&!budget.addIndices(0));
    size_t total=123;
    GiGpuVertexCasterRange r;r.indexCount=9;
    const std::array<GiGpuVertexCasterRange,1> ranges{r};
    AIVERSE_TEST_CHECK(giGpuCasterTriangleCount(5,ranges,{},8,total)&&total==8);
    AIVERSE_TEST_CHECK(!giGpuCasterTriangleCount(5,ranges,{},7,total)&&total==8);
    const std::array<GiGpuClusterCasterBatch,1> invalid{};
    AIVERSE_TEST_CHECK(!giGpuCasterTriangleCount(0,ranges,invalid,65536,total)&&total==8);
    AIVERSE_TEST_CHECK(giGpuCasterTriangleCount(0,{},{},65536,total)&&total==0);
    const std::string_view refit=kGiGpuCasterRefitMsl;
    AIVERSE_TEST_CHECK(refit.find("float3 lo=float3(1e30f),hi=float3(-1e30f)")!=std::string_view::npos&&
                       refit.find("all(t.a.xyz==t.b.xyz)&&all(t.a.xyz==t.c.xyz)")!=std::string_view::npos);
    const std::string_view ray=AIVERSE_MSL_GI_BVH_RAYQUERY;
    AIVERSE_TEST_CHECK(ray.find("if(any(node.lo.xyz>node.hi.xyz))return false;")<
                       ray.find("float entry=0.0f, exit=radius;"));
    // The existing CPU ray oracle also proves that coincident reserved
    // triangles cannot create a hit. It deliberately keeps ordinary CPU
    // bounds (the GPU-only inverted box representation is not CPU validated).
    const GiGpuBvhTri real{{99,-1,2,0},{101,-1,2,0},{100,1,2,0},{}};
    std::vector<GiGpuBvhTri> padded(64);padded[0]=real;
    GiGpuBvh oracle;
    AIVERSE_TEST_CHECK(refitGiGpuCasterCpuReference(padded,oracle));
    AIVERSE_TEST_CHECK(std::abs(oracle.trace({100,0,0},{0,0,1},10).distance-2.f)<1e-5f);
    AIVERSE_TEST_CHECK(oracle.trace({0,0,-1},{0,0,1},10).distance==10.f);
}

static void gpuCasterPublicationContract(){
    AIVERSE_TEST_CHECK(!giGpuCasterStatusAccepted(0)&&
        !giGpuCasterStatusAccepted(kGiGpuCasterStatusInvalid)&&
        !giGpuCasterStatusAccepted(kGiGpuCasterStatusComplete|kGiGpuCasterStatusInvalid)&&
        giGpuCasterStatusAccepted(kGiGpuCasterStatusComplete));
    const GiGpuCasterFrameStamp stamp{1,2,3,4};
    AIVERSE_TEST_CHECK(stamp.matches(1,2,3,4)&&!stamp.matches(2,2,3,4)&&
        !stamp.matches(1,3,3,4)&&!stamp.matches(1,2,4,4)&&!stamp.matches(1,2,3,5));
    const std::string_view gated=AIVERSE_MSL_LUMAWEAVE_SCREEN_PBR_STATUS;
    AIVERSE_TEST_CHECK(gated.find("#define LUMAWEAVE_GPU_CASTER_STATUS 1")!=std::string_view::npos&&
        gated.find("casterStatus [[buffer(5)]]")!=std::string_view::npos&&
        gated.find("atomic_load_explicit(casterStatus")<gated.find("const float receiverZ="));
    const std::string_view refit=kGiGpuCasterRefitMsl;
    AIVERSE_TEST_CHECK(refit.find("status [[buffer(2)]]")!=std::string_view::npos&&
        refit.find("nodes[index]=node;")<refit.find("if(index==0u)atomic_fetch_or_explicit"));
    CasterEncodeDevice dev;dev.info_.backend=gfx::Backend::Metal;dev.computeEnabled=true;
    LumaWeavePagedGeometryUpload owner;
    std::vector<GiGpuBvhTri> tris{{{0,0,1,0},{1,0,1,0},{0,1,1,0},{}}};
    GiGpuBvh bvh;AIVERSE_TEST_CHECK(refitGiGpuCasterCpuReference(tris,bvh));
    AIVERSE_TEST_CHECK(owner.publish(dev,bvh));
    const auto cpu=owner.triangles();
    const auto write=[&](gfx::BufferHandle tri,gfx::BufferHandle nodes,gfx::BufferHandle status){
        AIVERSE_TEST_CHECK(tri!=cpu&&nodes.valid()&&status.valid()&&status!=tri&&status!=nodes);
        const uint32_t pending=0;
        return dev.updateStorageBufferChecked(status,&pending,sizeof(pending),0);
    };
    ++dev.submitted;
    AIVERSE_TEST_CHECK(!owner.publishGpuRefit(dev,1,1,[&](auto tri,auto nodes,auto status){
        AIVERSE_TEST_CHECK(write(tri,nodes,status));return false;
    })&&owner.triangles()==cpu&&!owner.gpuRefitActive());
    ++dev.submitted;dev.completed=1;
    AIVERSE_TEST_CHECK(!owner.publishGpuRefit(dev,1,1,write)); // failed candidate still in flight
    dev.completed=2;
    AIVERSE_TEST_CHECK(owner.publishGpuRefit(dev,1,1,write)&&owner.gpuRefitActive()&&
        owner.status().valid()&&owner.stats().gpuRefit);
    const auto gpu=owner.triangles();
    owner.markRead(dev);
    ++dev.submitted;dev.completed=3;
    AIVERSE_TEST_CHECK(owner.publish(dev,bvh)&&!owner.gpuRefitActive()&&owner.triangles()==cpu);
    ++dev.submitted;dev.completed=4;
    tris[0].a.z=.5f;AIVERSE_TEST_CHECK(refitGiGpuCasterCpuReference(tris,bvh));
    AIVERSE_TEST_CHECK(owner.publish(dev,bvh)&&owner.triangles()==gpu&&owner.stats().full&&
        !owner.status().valid()); // GPU-written slot has no valid CPU mirror
    AIVERSE_TEST_CHECK(!owner.shutdown());dev.completed=5;
    AIVERSE_TEST_CHECK(owner.shutdown()&&dev.buffers.empty());
}
int main() {
    mixedCasterBudgetContract();
    gpuCasterPublicationContract();
    lumaPagedPublication();
    gpuCasterRefitContract();
    GiChunkedGeometryBuilder source;
    for(uint64_t i=0;i<64;++i)
        source.replace(i,wall(float(i)*12.f,2),{{.5f,.5f,.5f}});
    GiGpuChunkBvhCache cache;
    auto first=source.publish();
    const auto cold=cache.refresh(first);
    AIVERSE_TEST_CHECK(cold.rebuilt==64);
    auto packet=cache.pack();
    UploadDevice device;
    device.info_.backend=gfx::Backend::Metal;
    device.computeEnabled=true;
    GiGpuSmallScene gpu;
    AIVERSE_TEST_CHECK(gpu.initialize(device,32));
    AIVERSE_TEST_CHECK(gpu.setPackedGeometry(packet,1));
    const auto baseline=gpu.lastGeometryUpload();
    AIVERSE_TEST_CHECK(baseline.full && baseline.bytes>0);
    const size_t originalHandles=device.buffers.size();
    // triangles, nodes, lights, jobs, probe clears + the two grown-out dummy buffers, which
    // main retires through GPU fences instead of freeing them immediately.
    AIVERSE_TEST_CHECK(originalHandles==7);

    source.replace(7,wall(84,4),{{1,0,0}});
    auto second=source.publish();
    const auto stats=cache.refresh(second);
    AIVERSE_TEST_CHECK(stats.rebuilt==1 && stats.reused==63);
    auto changed=cache.pack();
    device.writes.clear();
    AIVERSE_TEST_CHECK(gpu.setPackedGeometry(changed,2));
    const auto sparse=gpu.lastGeometryUpload();
    AIVERSE_TEST_CHECK(!sparse.full);
    AIVERSE_TEST_CHECK(sparse.regions>=1);
    AIVERSE_TEST_CHECK(sparse.bytes>0 && sparse.bytes<baseline.bytes/2);
    AIVERSE_TEST_CHECK(device.buffers.size()==originalHandles);
    size_t sum=0;
    for(const auto& write:device.writes) {
        AIVERSE_TEST_CHECK(write.bytes>0);
        AIVERSE_TEST_CHECK(write.offset+write.bytes<=device.buffers.at(write.buffer).size());
        sum+=write.bytes;
    }
    AIVERSE_TEST_CHECK(sum==sparse.bytes);

    // Same packet with a new scene revision must incur zero GPU geometry writes.
    device.writes.clear();
    AIVERSE_TEST_CHECK(gpu.setPackedGeometry(changed,3));
    AIVERSE_TEST_CHECK(gpu.lastGeometryUpload().bytes==0);
    AIVERSE_TEST_CHECK(gpu.lastGeometryUpload().regions==0);
    AIVERSE_TEST_CHECK(device.writes.empty());

    // Removing one chunk changes packet capacity: safe full-buffer fallback.
    source.remove(7);
    auto third=source.publish();
    cache.refresh(third);
    auto smaller=cache.pack();
    AIVERSE_TEST_CHECK(gpu.setPackedGeometry(smaller,4));
    AIVERSE_TEST_CHECK(gpu.lastGeometryUpload().full);
    AIVERSE_TEST_CHECK(gpu.triangleCount()==126);
    AIVERSE_TEST_CHECK(gpu.shutdownAfterGpuIdle());
    AIVERSE_TEST_CHECK(device.buffers.empty() && device.textures.empty());
}
