// Strata GPU compute dispatch plumbing: recording-RHI only, NOT GPU parity.
#include "engine/render/StrataGpuCulling.h"
#include "engine/render/StrataGpuCasterFrontier.h"
#include "engine/render/GiGpuCasterRefitMetal.h"
#include "engine/render/LumaWeaveScreenMetal.h"
#include "../AlwaysCheck.h"
#include <cmath>
#include <cstring>
#include <map>
#include <utility>
#include <string>
#include <vector>
using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::strata;

class RecordingComputeDevice final : public gfx::Device {
public:
    gfx::DeviceInfo deviceInfo{gfx::Backend::Metal, true, false, "Strata test"};
    std::map<uint32_t, std::vector<uint8_t>> buffers;
    std::map<uint32_t,gfx::BufferType> bufferTypes;
    gfx::BufferHandle bound[8]{};
    GpuSelectionUniforms lastUniforms{};
    std::string shaderText, error;
    std::vector<std::string> shaderSources;
    uint32_t next = 1, computeCalls = 0, dispatchCount = 0;
    uint32_t drawCalls = 0;
    bool supported = true, active = false;
    uint64_t completed = 100, currentFrame = 101;
    struct PendingRead {
        BufferReadFn callback;
        std::vector<uint8_t> data;
    };
    std::vector<PendingRead> reads;
    uint64_t frameSerial() const override { return currentFrame; }
    bool bufferInfo(gfx::BufferHandle h,gfx::BufferInfo& out)const override{
        auto i=buffers.find(h.id);if(i==buffers.end())return false;
        out={i->second.size(),1};return true;
    }
    bool supports(gfx::PixelFormat f)const override{
        return f==gfx::PixelFormat::RGBA16F||gfx::Device::supports(f);
    }
    bool supportsMultiDrawIndirect()const override{return true;}
    bool casterVk=false,refuseCopy=false;
    size_t statusCopies=0;
    bool supportsBufferPushConstantCompute(uint32_t n)const override{return casterVk&&n<=6;}
    bool supportsStorageBufferCopy()const override{return casterVk;}
    bool supportsComputeGeometryRead()const override{return casterVk;}
    bool computeGeometryReadable(gfx::BufferHandle h)const override{return casterVk&&buffers.count(h.id);}
    bool computeVertexStreamReadable(gfx::BufferHandle h)const override{
        return computeGeometryReadable(h)&&bufferTypes.at(h.id)==gfx::BufferType::Storage;
    }
    bool computeIndexStreamReadable(gfx::BufferHandle h)const override{
        return computeGeometryReadable(h)&&(bufferTypes.at(h.id)==gfx::BufferType::Index||bufferTypes.at(h.id)==gfx::BufferType::Storage);
    }
    bool bindComputeGeometryRead(int slot,gfx::BufferHandle h)override{
        if(!computeGeometryReadable(h))return false;setComputeBuffer(slot,h);return true;
    }
    bool copyStorageBufferChecked(gfx::BufferHandle src,gfx::BufferHandle dst,size_t bytes,size_t so,size_t to)override{
        if(!casterVk||refuseCopy)return false;
        auto a=buffers.find(src.id),b=buffers.find(dst.id);
        if(a==buffers.end()||b==buffers.end()||src==dst||so>a->second.size()||bytes>a->second.size()-so||
           to>b->second.size()||bytes>b->second.size()-to)return false;
        std::memcpy(b->second.data()+to,a->second.data()+so,bytes);++statusCopies;return true;
    }
    uint64_t gpuSubmissionFence()const override{return currentFrame;}
    uint64_t casterCompleted=UINT64_MAX; // test may separate frame and GPU completion
    uint64_t gpuCompletedFence()const override{return casterCompleted==UINT64_MAX?completed:casterCompleted;}
    int failCheckedAfter=-1;
    bool updateStorageBufferChecked(gfx::BufferHandle h,const void* p,size_t bytes,size_t offset)override{
        if(failCheckedAfter==0)return false;
        if(failCheckedAfter>0)--failCheckedAfter;
        updateBuffer(h,p,bytes,offset);return true;
    }
    bool readBufferAsync(gfx::BufferHandle handle, size_t size,
                         BufferReadFn callback) override {
        auto it = buffers.find(handle.id);
        if (it == buffers.end() || !size || size > 65536 ||
            size > it->second.size() || !callback) return false;
        PendingRead pending;
        pending.callback = std::move(callback);
        pending.data.assign(it->second.begin(),
                            it->second.begin() + size);
        reads.push_back(std::move(pending));
        return true;
    }
    void flushReads() {
        auto pending = std::move(reads);
        reads.clear();
        for (auto& read : pending)
            read.callback(std::move(read.data));
    }
    const gfx::DeviceInfo& info() const override { return deviceInfo; }
    const std::string& lastError() const override { return error; }
    bool supportsCompute() const override { return supported; }
    uint64_t completedFrameSerial() const override { return completed; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc& d) override {
        if (!d.size || d.size > 4 * 1024 * 1024) return {};
        const auto id = next++;
        bufferTypes[id]=d.type;
        auto& dest = buffers[id];
        dest.assign(d.size, uint8_t(0));
        if (d.data) std::memcpy(dest.data(), d.data, d.size);
        return {id};
    }
    void updateBuffer(gfx::BufferHandle h, const void* data, size_t size,
                      size_t offset = 0) override {
        auto& b = buffers.at(h.id);
        AIVERSE_TEST_CHECK(data && offset <= b.size() && size <= b.size() - offset);
        std::memcpy(b.data() + offset, data, size);
    }
    void destroyBuffer(gfx::BufferHandle h) override { buffers.erase(h.id);bufferTypes.erase(h.id); }
    gfx::ComputeHandle createCompute(const gfx::ComputeDesc& d) override {
        if (deviceInfo.backend==gfx::Backend::Metal) {
            if (!d.msl || !std::strstr(d.msl, "kernel void cs_main")) return {};
            shaderText=d.msl;
        } else if (deviceInfo.backend==gfx::Backend::Vulkan) {
            // TextureResources compiler injects its local-size/version header.
            if (!d.glsl || !std::strstr(d.glsl, "void main()") ||
                (d.vulkanLayout==gfx::VulkanComputeLayout::BufferPushConstants&&
                 !std::strstr(d.glsl, "layout(local_size_x=64")))return {};
            shaderText=d.glsl;
        } else return {};
        shaderSources.push_back(shaderText);
        ++computeCalls;
        return {next++};
    }
    void destroyCompute(gfx::ComputeHandle) override {}
    bool beginCompute(gfx::ComputeHandle h) override {
        if (!supported || !h.valid() || active) return false;
        active = true; return true;
    }
    void setComputeBuffer(int index, gfx::BufferHandle h) override {
        AIVERSE_TEST_CHECK(active && index >= 0 && index < 8 && h.valid());
        bound[index] = h;
    }
    void setComputeUniforms(const void* data, size_t size) override {
        AIVERSE_TEST_CHECK(active && data && size>0 && size<=128);
        // Clear and safety kernels have their own 4/8/28-byte uniforms.
        // Only selection fills GpuSelectionUniforms (112 bytes).
        if(size==sizeof(GpuSelectionUniforms))
            std::memcpy(&lastUniforms,data,size);
    }
    void dispatch(uint32_t threads, uint32_t = 1) override {
        AIVERSE_TEST_CHECK(active && threads > 0);
        dispatchCount += threads;
    }
    void endCompute() override { AIVERSE_TEST_CHECK(active); active = false; }
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {}; }
    void updateTexture(gfx::TextureHandle,int,int,int,int,const void*,int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    void beginFrame(int,int) override {}
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle) override {}
    void setVertexBuffer(gfx::BufferHandle,size_t=0) override {}
    void setIndexBuffer(gfx::BufferHandle,size_t=0) override {}
    void setTexture(int,gfx::TextureHandle) override {}
    void setUniforms(int,const void*,size_t) override {}
    void draw(uint32_t,uint32_t=0) override { ++drawCalls; }
    void drawIndexed(uint32_t,uint32_t=0,int32_t=0,uint32_t=1) override {
        ++drawCalls;
    }
};

static void testCompleteCasterFrontier(){
    RecordingComputeDevice dev;
    GpuClusterCulling selector;
    auto instance=makeGpuSceneInstance(mat4::translate({10000,0,0}),0,11,true);
    GpuPassConfig view;view.viewProjection=mat4::identity();view.width=640;view.height=480;
    view.frustumCull=true;view.hysteresisFraction=.2f;view.maxOutputClusters=8;
    GpuSelectionSubmission first{},second{};
    AIVERSE_TEST_CHECK(selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,first));
    AIVERSE_TEST_CHECK(selector.ownsCompleteCasterFrontier(dev,first)&&first.casterOffsets.valid());
    AIVERSE_TEST_CHECK(dev.lastUniforms.frustumCull==0&&dev.lastUniforms.hysteresisFraction==0.f);
    AIVERSE_TEST_CHECK(dev.buffers.at(first.casterOffsets.id).size()==9*sizeof(uint32_t));
    dev.failCheckedAfter=1; // instance upload encoded, counter initialization refused
    AIVERSE_TEST_CHECK(!selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second)&&!second.valid());
    dev.failCheckedAfter=-1;
    AIVERSE_TEST_CHECK(selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second));
    AIVERSE_TEST_CHECK(second.submission==first.submission+2&&second.ranges!=first.ranges);
    auto forged=second;forged.casterOffsets=first.casterOffsets;
    AIVERSE_TEST_CHECK(!selector.ownsCompleteCasterFrontier(dev,forged));
    AIVERSE_TEST_CHECK(selector.ownsCompleteCasterFrontier(dev,first));
    GpuSelectionSubmission ordinary;
    view.hysteresisFraction=0.f;
    AIVERSE_TEST_CHECK(selector.dispatch(dev,{99},{instance},view,dev.currentFrame,ordinary));
    AIVERSE_TEST_CHECK(!selector.ownsCompleteCasterFrontier(dev,ordinary)&&dev.lastUniforms.frustumCull==1);
    ++dev.currentFrame;
    AIVERSE_TEST_CHECK(!selector.ownsCompleteCasterFrontier(dev,first));
    instance.enabled=0;
    AIVERSE_TEST_CHECK(!selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second));
    instance.enabled=1;view.maxOutputClusters=2049;
    AIVERSE_TEST_CHECK(!selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second));
    view.maxOutputClusters=8;dev.deviceInfo.backend=gfx::Backend::Vulkan;
    AIVERSE_TEST_CHECK(!selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second));
    dev.deviceInfo.backend=gfx::Backend::Metal;
    dev.currentFrame=104;dev.completed=103;dev.casterCompleted=100;
    AIVERSE_TEST_CHECK(!selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second));
    dev.casterCompleted=101;
    AIVERSE_TEST_CHECK(selector.dispatchCompleteCasterFrontier(dev,{99},instance,view,second));
    AIVERSE_TEST_CHECK(second.frameSerial==104&&selector.ownsCompleteCasterFrontier(dev,second));
    AIVERSE_TEST_CHECK(std::strstr(kGpuCasterFrontierScanMsl,"counters[1]!=0u||counters[3]!=0u")&&
           std::strstr(kGpuCasterFrontierScanMsl,"s.count/3u>p.range.z-sum")&&
           std::strstr(kGpuCasterFrontierExpandMsl,"pool[first+k]")&&
           std::strstr(kGpuCasterFrontierExpandMsl,"(p.indices.z+index)*15u"));
    dev.casterCompleted=dev.currentFrame;selector.shutdown(dev);AIVERSE_TEST_CHECK(dev.buffers.empty());
}

static void testMixedCasterPublication(bool vulkan=false){
    RecordingComputeDevice dev;
    if(vulkan){dev.deviceInfo.backend=gfx::Backend::Vulkan;dev.casterVk=true;}
    GpuClusterCulling selector;GpuMetadataScene metadata;
    Model model;model.vertices.resize(3);model.indices={0,1,2};
    model.nodes.resize(1);model.nodes[0].mesh=0;model.bindWorld={mat4::identity()};
    model.order={0};model.meshes.resize(1);model.materials.resize(1);
    Primitive p;p.firstVertex=0;p.vertexCount=3;p.indexCount=3;p.material=0;
    model.meshes[0].primitives.push_back(p);
    AIVERSE_TEST_CHECK(uploadModelToGeometryPool(dev,model));
    ModelAsset asset;asset.sourceSeamsCertified=true;asset.primitives.resize(1);
    auto& a=asset.primitives[0];a.geometry.seamCertified=true;a.geometry.indices={0,1,2};
    a.geometry.roots={0};a.geometry.nodes.resize(1);a.geometry.bounds.resize(1);
    a.geometry.nodes[0].indexCount=3;a.geometry.nodes[0].resident=true;
    a.geometry.bounds[0]={{0,0,0},{1,1,1}};
    AIVERSE_TEST_CHECK(metadata.stage(dev,"caster",model,asset));
    GpuPassConfig view;view.viewProjection=mat4::identity();view.width=640;view.height=480;view.maxOutputClusters=8;
    GpuCasterFrontier frontier;
    AIVERSE_TEST_CHECK(prepareGpuCasterFrontier(dev,selector,metadata,"caster",model,asset,0,
        mat4::translate({20,0,0}),view,1,5,42,7,frontier));
    const std::array<GiGpuClusterCasterBatch,1> clusters{frontier.clusterCasterBatch()};
    AIVERSE_TEST_CHECK(clusters[0].current(dev,42,7)&&clusters[0].reservedTriangles()==5);
    AIVERSE_TEST_CHECK(!clusters[0].current(dev,42,8));
    size_t total=0;
    const std::array<GiGpuClusterCasterBatch,2> duplicated{clusters[0],clusters[0]};
    AIVERSE_TEST_CHECK(!giGpuCasterTriangleCount(1,{},duplicated,16,total));
    AIVERSE_TEST_CHECK(!giGpuCasterTriangleCount(1,{},clusters,5,total));
    AIVERSE_TEST_CHECK(giGpuCasterTriangleCount(1,{},clusters,6,total)&&total==6);
    // Add a disjoint dedicated GPU override caster to the same packet.
    const auto buffer=[&](size_t bytes,gfx::BufferType type=gfx::BufferType::Storage){
        gfx::BufferDesc d{};d.type=type;d.size=bytes;return dev.createBuffer(d);
    };
    Model other;other.vb=buffer(3*sizeof(ModelVertex),gfx::BufferType::Vertex);
    other.ib=buffer(3*sizeof(uint32_t),gfx::BufferType::Index);
    other.nodes.resize(1);other.nodes[0].mesh=0;other.bindWorld={mat4::identity()};
    other.meshes.resize(1);other.materials.resize(1);other.meshes[0].primitives.push_back(p);
    ModelDraw draw;draw.model=&other;draw.vertexOverride=buffer(3*sizeof(ModelVertex));
    draw.vertexOverrideCount=3;draw.world=mat4::translate({-20,0,0});
    std::vector<GiGpuVertexCasterRange> ranges;
    AIVERSE_TEST_CHECK(appendGiGpuVertexOverrideCasters(dev,draw,1,42,ranges,8)&&ranges.size()==1);
    if(vulkan){
        auto bad=draw;bad.vertexOverride=other.vb;
        AIVERSE_TEST_CHECK(!appendGiGpuVertexOverrideCasters(dev,bad,1,42,ranges,8)&&ranges.size()==1);
        bad=draw;bad.vertexOverride=other.ib;
        AIVERSE_TEST_CHECK(!appendGiGpuVertexOverrideCasters(dev,bad,1,42,ranges,8)&&ranges.size()==1);
    }
    const size_t count=7;
    AIVERSE_TEST_CHECK(giGpuCasterTriangleCount(1,ranges,clusters,count,total)&&total==count);
    // Recording RHI exercises all three source types in the actual producer.
    // It does NOT run the MSL kernels or certify ray hits.
    LumaWeaveScreenMetal producer;
    AIVERSE_TEST_CHECK(producer.initialize(dev));
    AIVERSE_TEST_CHECK(producer.gpuCasterSourcesSupported(false,false));
    AIVERSE_TEST_CHECK(producer.gpuCasterSourcesSupported(true,false));
    AIVERSE_TEST_CHECK(producer.gpuCasterSourcesSupported(false,true));
    const std::array<GiGpuBvhTri,1> prefix{{{{0,0,1,0},{1,0,1,0},{0,1,1,0},{}}}};
    const auto before=dev.dispatchCount;
    AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,ranges,7,42,count-1,clusters)&&dev.dispatchCount==before);
    AIVERSE_TEST_CHECK(producer.setGpuCasterGeometry(prefix,ranges,7,42,count,clusters));
    AIVERSE_TEST_CHECK(producer.gpuCasterGeometryActive()&&producer.geometryCurrentForScene(42)&&
           !producer.geometryCurrentForScene(43)&&producer.pagedGeometryUploadStats().gpuRefit);
    GiGpuCasterRefitTopology topology;
    AIVERSE_TEST_CHECK(makeGiGpuCasterRefitTopology(count,topology));
    // Recording dispatchCount sums threads, not completed GPU operations:
    // one override triangle + one scan + five reserved cluster triangles +
    // exactly one refit spanning each topology node.
    AIVERSE_TEST_CHECK(dev.dispatchCount-before==1+1+5+topology.nodes.size());
    AIVERSE_TEST_CHECK(dev.statusCopies==size_t(vulkan));
    if(vulkan){
        AIVERSE_TEST_CHECK(dev.lastUniforms.frustumCull==0);
        auto next=frontier;
        AIVERSE_TEST_CHECK(prepareGpuCasterFrontier(dev,selector,metadata,"caster",model,asset,0,
            mat4::translate({20,0,0}),view,1,5,42,8,next));
        const std::array<GiGpuClusterCasterBatch,1> later{next.clusterCasterBatch()};
        dev.refuseCopy=true;
        AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,{},8,42,6,later));
        AIVERSE_TEST_CHECK(producer.geometryRevision()==7&&dev.statusCopies==1);
        dev.refuseCopy=false;
        AIVERSE_TEST_CHECK(!producer.setGpuCasterGeometry(prefix,{},8,42,6,later)); // failed slot still fenced
    }
    // Same-frame CPU publication cannot reuse a checked GPU revision.
    AIVERSE_TEST_CHECK(!producer.setGeometry(GiGpuBvh{},7));
    AIVERSE_TEST_CHECK(!producer.shutdown());
    dev.completed=dev.currentFrame;dev.casterCompleted=dev.currentFrame;
    AIVERSE_TEST_CHECK(producer.shutdown());
    selector.shutdown(dev);metadata.shutdown(dev);releaseModelGeometryPool(dev,model);
    for(auto h:{other.vb,other.ib,draw.vertexOverride})dev.destroyBuffer(h);
    AIVERSE_TEST_CHECK(dev.buffers.empty());
}

static void testGpuTemporalHistory(gfx::Backend backend) {
    RecordingComputeDevice dev;
    dev.deviceInfo.backend=backend;
    dev.currentFrame=301;
    dev.completed=300;
    GpuClusterCulling compute;
    const auto instance=makeGpuSceneInstance(
        mat4::identity(),0,19,true);
    GpuPassConfig camera{};
    camera.viewProjection=mat4::identity();
    camera.width=800;camera.height=600;
    camera.maxOutputClusters=16;
    camera.hysteresisFraction=.2f;
    camera.temporalNodeCount=3;
    camera.temporalPassId=1;
    camera.temporalRevision=41;
    GpuSelectionSubmission first{},second{};
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},camera,301,first));
    AIVERSE_TEST_CHECK(first.temporalApplied && first.temporalState.valid());
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalNodeCount==3);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==0);
    AIVERSE_TEST_CHECK(dev.lastUniforms.hysteresisFraction==.2f);
    AIVERSE_TEST_CHECK(compute.temporalStats().retainedBytes==3*sizeof(uint32_t));
    AIVERSE_TEST_CHECK(compute.temporalStats().histories==1);
    // No two writes to one key in the SAME RHI frame may alias its
    // previous/output resources. This second attempt is transactional.
    GpuSelectionSubmission unchanged=first;
    AIVERSE_TEST_CHECK(!compute.dispatch(dev,{99},{instance},camera,301,unchanged));
    AIVERSE_TEST_CHECK(unchanged.temporalState==first.temporalState);

    dev.currentFrame=302;dev.completed=301;
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},camera,302,second));
    AIVERSE_TEST_CHECK(second.temporalApplied && second.temporalState!=first.temporalState);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==1);
    AIVERSE_TEST_CHECK(compute.temporalStats().retainedBytes==6*sizeof(uint32_t));

    // Separate camera/pass uses its OWN temporal state and cold start;
    // both can be recorded in the same frame with different GPU slots.
    auto sun=camera;sun.temporalPassId=2;
    GpuSelectionSubmission shadow{};
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},sun,302,shadow));
    AIVERSE_TEST_CHECK(shadow.temporalApplied);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==0);
    AIVERSE_TEST_CHECK(shadow.temporalState!=second.temporalState);
    AIVERSE_TEST_CHECK(compute.temporalStats().histories==2);

    // A changed scene/source/policy revision must cold-start rather than
    // trusting refinement decisions from a different asset generation.
    auto revised=camera;revised.temporalRevision=42;
    GpuSelectionSubmission fresh{};
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},revised,302,fresh));
    AIVERSE_TEST_CHECK(fresh.temporalApplied);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==0);
    AIVERSE_TEST_CHECK(compute.temporalStats().histories==3);

    dev.currentFrame=303;dev.completed=302;
    GpuSelectionSubmission third{};
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},camera,303,third));
    AIVERSE_TEST_CHECK(third.temporalState!=first.temporalState &&
           third.temporalState!=second.temporalState);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==1);
    dev.currentFrame=304;dev.completed=302; // frame301 slot completed
    GpuSelectionSubmission fourth{};
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},camera,304,fourth));
    AIVERSE_TEST_CHECK(fourth.temporalState==first.temporalState);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==1);

    // A frame-307 attempt would overwrite frame304's history output.
    // Decline until the actual RHI completion serial confirms safety.
    dev.currentFrame=307;dev.completed=303;
    GpuSelectionSubmission blocked=fourth;
    AIVERSE_TEST_CHECK(!compute.dispatch(dev,{99},{instance},camera,307,blocked));
    AIVERSE_TEST_CHECK(blocked.temporalState==fourth.temporalState);
    dev.completed=304;
    AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},camera,307,blocked));
    AIVERSE_TEST_CHECK(blocked.temporalApplied);
    AIVERSE_TEST_CHECK(dev.lastUniforms.temporalHasPrevious==0); // 3 idle frames
    AIVERSE_TEST_CHECK(compute.temporalStats().coldStarts>=3);
    AIVERSE_TEST_CHECK(compute.temporalStats().submitted>=7);
    compute.shutdown(dev);
    AIVERSE_TEST_CHECK(dev.buffers.empty());
}

static void testGpuTemporalMemoryBound() {
    RecordingComputeDevice dev;
    dev.deviceInfo.backend=gfx::Backend::Metal;
    dev.currentFrame=400;dev.completed=399;
    GpuClusterCulling compute;
    GpuPassConfig config{};
    config.width=320;config.height=240;
    config.maxOutputClusters=16;
    config.hysteresisFraction=.2f;
    config.temporalPassId=1;
    config.temporalNodeCount=262144; // 1 MiB per ring slot
    config.temporalRevision=1;
    for(uint32_t i=1;i<=32;++i){
        const auto instance=makeGpuSceneInstance(
            mat4::identity(),0,i,true);
        GpuSelectionSubmission result{};
        AIVERSE_TEST_CHECK(compute.dispatch(dev,{99},{instance},config,400,result));
        AIVERSE_TEST_CHECK(result.temporalApplied);
    }
    AIVERSE_TEST_CHECK(compute.temporalStats().retainedBytes==
           32u*1024u*1024u);
    const auto extra=makeGpuSceneInstance(
        mat4::identity(),0,33,true);
    GpuSelectionSubmission refused{};
    AIVERSE_TEST_CHECK(!compute.dispatch(dev,{99},{extra},config,400,refused));
    AIVERSE_TEST_CHECK(!refused.valid());
    AIVERSE_TEST_CHECK(compute.temporalStats().histories==32);
    AIVERSE_TEST_CHECK(compute.temporalStats().refused>=1);
    compute.shutdown(dev);
    AIVERSE_TEST_CHECK(dev.buffers.empty());
}

int main() {
    testCompleteCasterFrontier();
    testMixedCasterPublication();
    testMixedCasterPublication(true);
    testGpuTemporalHistory(gfx::Backend::Metal);
    testGpuTemporalHistory(gfx::Backend::Vulkan);
    testGpuTemporalMemoryBound();
    RecordingComputeDevice dev;
    GpuClusterCulling compute;
    auto one = makeGpuSceneInstance(mat4::translate({2, 3, 4}), 3, 101);
    AIVERSE_TEST_CHECK(one.primitiveIndex == 3 && one.instanceToken == 101);
    AIVERSE_TEST_CHECK(one.enabled == 1 && one.objectToWorld[12] == 2 &&
           one.objectToWorld[13] == 3 && one.objectToWorld[14] == 4);
    auto two = makeGpuSceneInstance(mat4::identity(), 0, 102, false);
    AIVERSE_TEST_CHECK(two.enabled == 0);
    GpuPassConfig pass;
    pass.viewProjection = mat4::scale({.5f, .25f, 1.f});
    pass.width = 1920; pass.height = 1080;
    pass.errorThresholdPixels = 1.5f;
    pass.maxOutputClusters = 64;
    const ViewConfig oracle = cpuReferenceView(pass, one);
    const mat4 expected = pass.viewProjection *
                          mat4::translate({2, 3, 4});
    for (int i=0;i<16;++i)
        AIVERSE_TEST_CHECK(std::fabs(oracle.objectToClip.m[i] - expected.m[i]) < 1e-5f);
    AIVERSE_TEST_CHECK(oracle.maxSelectedNodes == 64 && oracle.width == 1920);

    GpuSelectionSubmission result;
    // Unsupported backend/capability must decline without creating resources.
    dev.deviceInfo.backend = gfx::Backend::GLES3;
    AIVERSE_TEST_CHECK(!compute.dispatch(dev, {99}, {one}, pass, 101, result));
    AIVERSE_TEST_CHECK(!result.valid() && dev.buffers.empty());
    dev.deviceInfo.backend = gfx::Backend::Metal;
    dev.supported = false;
    AIVERSE_TEST_CHECK(!compute.dispatch(dev, {99}, {one}, pass, 101, result));
    dev.supported = true;

    AIVERSE_TEST_CHECK(compute.dispatch(dev, {99}, {one,two}, pass, 101, result));
    AIVERSE_TEST_CHECK(result.valid() && result.capacity == 64);
    AIVERSE_TEST_CHECK(result.frameSerial == 101 && result.submission == 0);
    AIVERSE_TEST_CHECK(result.submittedInstances == 2);
    AIVERSE_TEST_CHECK(dev.computeCalls == 1 && dev.dispatchCount == 2);
    AIVERSE_TEST_CHECK(dev.shaderText.find("projectError") != std::string::npos);
    AIVERSE_TEST_CHECK(dev.lastUniforms.width == 1920 &&
           dev.lastUniforms.height == 1080);
    AIVERSE_TEST_CHECK(dev.lastUniforms.instanceCount == 2);
    AIVERSE_TEST_CHECK(dev.lastUniforms.outputCapacity == 64);
    AIVERSE_TEST_CHECK(dev.lastUniforms.thresholdPixels == 1.5f);
    AIVERSE_TEST_CHECK(dev.lastUniforms.viewProjection[0] == .5f);
    AIVERSE_TEST_CHECK(dev.buffers.count(result.ranges.id));
    AIVERSE_TEST_CHECK(dev.buffers.at(result.ranges.id).size() >= 64*sizeof(GpuSelectedCluster));
    AIVERSE_TEST_CHECK(dev.buffers.count(result.counters.id));
    auto nextResult = result;
    AIVERSE_TEST_CHECK(compute.dispatch(dev, {99}, {one}, pass, 101, nextResult));
    AIVERSE_TEST_CHECK(nextResult.valid() && nextResult.submission == 1);
    AIVERSE_TEST_CHECK(nextResult.ranges != result.ranges); // two views same GPU frame
    AIVERSE_TEST_CHECK(nextResult.counters != result.counters);
    AIVERSE_TEST_CHECK(dev.drawCalls == 0); // no raster or indirect commands

    GpuPassConfig invalid = pass;
    invalid.width = 0;
    AIVERSE_TEST_CHECK(!compute.dispatch(dev, {99}, {one}, invalid, 101, nextResult));
    AIVERSE_TEST_CHECK(nextResult.submission == 1); // transactional failure
    AIVERSE_TEST_CHECK(dev.computeCalls == 1);
    // Frame 104 would reuse the same triple-buffer slot while frame 101
    // remains GPU-in-flight. Reject until completion is reported.
    AIVERSE_TEST_CHECK(!compute.dispatch(dev, {99}, {one}, pass, 104, nextResult));
    dev.completed = 101;
    dev.currentFrame = 104;
    AIVERSE_TEST_CHECK(compute.dispatch(dev, {99}, {one}, pass, 104, nextResult));
    AIVERSE_TEST_CHECK(nextResult.frameSerial == 104 && nextResult.submission == 0);
    AIVERSE_TEST_CHECK(dev.drawCalls == 0);

    // Diagnostic async readback and CPU oracle comparison. The recording
    // device does NOT execute Metal shader: synthesize two result records,
    // deliberately unordered to verify key-based, not atomic-order parity.
    ModelAsset reference;
    ModelPrimitiveAsset part;
    part.mesh = 0;
    part.primitive = 0;
    part.material = 7;
    part.geometry.indices = {0, 1, 2};
    part.geometry.roots = {0};
    ClusterNode root;
    root.firstIndex = 0; root.indexCount = 3; root.materialGroup = 7;
    root.resident = true;
    part.geometry.nodes.push_back(root);
    part.geometry.bounds.push_back({{-0.2f,-0.2f,0.2f},
                                     {0.2f,0.2f,0.8f}});
    reference.primitives.push_back(part);
    auto ia = makeGpuSceneInstance(mat4::identity(), 0, 333);
    auto ib = makeGpuSceneInstance(mat4::identity(), 0, 444);
    GpuPassConfig referencePass;
    referencePass.width = 800;
    referencePass.height = 600;
    referencePass.maxOutputClusters = 16;
    GpuSelectionSubmission selection;
    AIVERSE_TEST_CHECK(compute.dispatch(dev, {99}, {ia,ib},
                            referencePass, 104, selection));
    GpuSelectionCounters counts;
    counts.produced = 2;
    std::memcpy(dev.buffers.at(selection.counters.id).data(),
                &counts, sizeof(counts));
    GpuSelectedCluster recordA{};
    recordA.instanceToken = 333;
    recordA.gpuFirstIndex = 400;
    recordA.indexCount = 3;
    recordA.materialGroup = 7;
    recordA.nodeIndex = 0;
    recordA.primitiveIndex = 0;
    GpuSelectedCluster recordB = recordA;
    recordB.instanceToken = 444;
    std::memcpy(dev.buffers.at(selection.ranges.id).data(),
                &recordB, sizeof(recordB));
    std::memcpy(dev.buffers.at(selection.ranges.id).data()+sizeof(recordB),
                &recordA, sizeof(recordA));
    GpuSelectionReadback decoded;
    int callbacks = 0;
    AIVERSE_TEST_CHECK(compute.requestReadback(dev, selection, [&](GpuSelectionReadback r) {
        ++callbacks;
        decoded = std::move(r);
    }));
    AIVERSE_TEST_CHECK(callbacks == 0 && dev.reads.size() == 2);
    dev.flushReads();
    AIVERSE_TEST_CHECK(callbacks == 1 && decoded.valid());
    AIVERSE_TEST_CHECK(decoded.counters.produced == 2 && decoded.ranges.size() == 2);
    std::string error;
    AIVERSE_TEST_CHECK(compareGpuSelection(reference, {ia,ib}, referencePass, 400,
                               decoded, &error));
    auto wrong = decoded;
    wrong.ranges[0].materialGroup = 123;
    AIVERSE_TEST_CHECK(!compareGpuSelection(reference, {ia,ib}, referencePass, 400,
                                wrong, &error));
    AIVERSE_TEST_CHECK(!error.empty());
    // A GPU-reported overflow must never pass parity or return drawable
    // ranges, even if the output prefix appears plausible.
    counts.overflow = 1;
    std::memcpy(dev.buffers.at(selection.counters.id).data(),
                &counts, sizeof(counts));
    AIVERSE_TEST_CHECK(compute.requestReadback(dev, selection, [&](GpuSelectionReadback r) {
        ++callbacks;
        decoded = std::move(r);
    }));
    dev.flushReads();
    AIVERSE_TEST_CHECK(callbacks == 2);
    AIVERSE_TEST_CHECK(decoded.status == GpuSelectionReadback::Status::Overflow);
    AIVERSE_TEST_CHECK(decoded.ranges.empty());
    AIVERSE_TEST_CHECK(!compareGpuSelection(reference, {ia,ib}, referencePass, 400,
                                decoded, &error));

    // Any malformed traversal is also non-drawable, even with a seemingly
    // complete prefix and without an overflow.
    counts.overflow = 0;
    counts.invalid = 1;
    std::memcpy(dev.buffers.at(selection.counters.id).data(),
                &counts, sizeof(counts));
    AIVERSE_TEST_CHECK(compute.requestReadback(dev, selection, [&](GpuSelectionReadback r) {
        ++callbacks;
        decoded = std::move(r);
    }));
    dev.flushReads();
    AIVERSE_TEST_CHECK(callbacks == 3);
    AIVERSE_TEST_CHECK(decoded.status == GpuSelectionReadback::Status::Invalid);
    AIVERSE_TEST_CHECK(decoded.ranges.empty());
    AIVERSE_TEST_CHECK(!compareGpuSelection(reference, {ia,ib}, referencePass, 400,
                                decoded, &error));

    // The 64 KiB RHI read limit means oversized requests are not a
    // partially accepted oracle (2048 selected records maximum).
    GpuPassConfig oversized = referencePass;
    oversized.maxOutputClusters = 2049;
    GpuSelectionSubmission big;
    AIVERSE_TEST_CHECK(compute.dispatch(dev, {99}, {ia}, oversized, 104, big));
    AIVERSE_TEST_CHECK(!compute.requestReadback(dev, big, [&](GpuSelectionReadback r) {
        ++callbacks;
        decoded = std::move(r);
    }));
    AIVERSE_TEST_CHECK(callbacks == 4);
    AIVERSE_TEST_CHECK(decoded.status == GpuSelectionReadback::Status::ReadbackFailed);
    AIVERSE_TEST_CHECK(dev.drawCalls == 0);
    // Stage18: cumulative CPU/RHI instrumentation counts only accepted
    // dispatches; it does not report GPU execution time or physical VRAM.
    const auto computeTelemetry = compute.temporalStats();
    AIVERSE_TEST_CHECK(computeTelemetry.successfulDispatches >= 2);
    AIVERSE_TEST_CHECK(computeTelemetry.peakSubmissionsPerFrameSlot >= 2);
    AIVERSE_TEST_CHECK(computeTelemetry.peakRetainedBytes >= computeTelemetry.retainedBytes);
    AIVERSE_TEST_CHECK(computeTelemetry.peakHistories >= computeTelemetry.histories);
    AIVERSE_TEST_CHECK(computeTelemetry.computeBeginAttempts >=
           computeTelemetry.computeEncodersOpened);
    AIVERSE_TEST_CHECK(computeTelemetry.computeBeginAttempts ==
           computeTelemetry.computeEncodersOpened+
           computeTelemetry.computeBeginFailures);
    AIVERSE_TEST_CHECK(computeTelemetry.computeDispatchAttempts ==
           computeTelemetry.computeDispatchAccepted+
           computeTelemetry.computeDispatchFailures);
    AIVERSE_TEST_CHECK(computeTelemetry.computeDispatchAttempts <=
           computeTelemetry.computeEncodersOpened);
    AIVERSE_TEST_CHECK(computeTelemetry.selectionDispatches >=
           computeTelemetry.successfulDispatches);
    compute.shutdown(dev);
    AIVERSE_TEST_CHECK(dev.buffers.empty());

    // Stage 16.1 Vulkan uses the SAME metadata/instance/range/counter
    // contract and asynchronous parity callbacks as Metal, but supplies
    // a native GLSL450 compute shader instead of an MSL kernel.
    RecordingComputeDevice vk;
    vk.deviceInfo.backend=gfx::Backend::Vulkan;
    vk.currentFrame=201;
    vk.completed=200;
    GpuClusterCulling gpuVk;
    GpuSelectionSubmission vkResult;
    AIVERSE_TEST_CHECK(gpuVk.dispatch(vk,{99},{ia,ib},referencePass,201,vkResult));
    AIVERSE_TEST_CHECK(vkResult.valid() && vkResult.gpuIndirectPrepared());
    AIVERSE_TEST_CHECK(vk.dispatchCount==2+16+16); // clear/select/safety GPU jobs
    AIVERSE_TEST_CHECK(vk.computeCalls==3);
    AIVERSE_TEST_CHECK(vk.buffers.at(vkResult.indirect.id).size()==
           16*sizeof(gfx::DrawIndexedIndirectCommand));
    AIVERSE_TEST_CHECK(vk.shaderSources[0].find("gpuFirstIndex+node.firstIndex") !=
           std::string::npos);
    AIVERSE_TEST_CHECK(vk.shaderSources[1].find("commands[id].indexCount=0u") !=
           std::string::npos);
    AIVERSE_TEST_CHECK(vk.shaderSources[2].find("counters.overflow") !=
           std::string::npos);
    GpuSelectionCounters vkCounters{};
    vkCounters.produced=2;
    std::memcpy(vk.buffers.at(vkResult.counters.id).data(),
                &vkCounters,sizeof(vkCounters));
    std::memcpy(vk.buffers.at(vkResult.ranges.id).data(),
                &recordB,sizeof(recordB));
    std::memcpy(vk.buffers.at(vkResult.ranges.id).data()+sizeof(recordB),
                &recordA,sizeof(recordA));
    GpuSelectionReadback vulkanRead;
    bool delivered=false;
    AIVERSE_TEST_CHECK(gpuVk.requestReadback(vk,vkResult,[&](GpuSelectionReadback r){
        vulkanRead=std::move(r);
        delivered=true;
    }));
    AIVERSE_TEST_CHECK(!delivered);
    vk.flushReads();
    AIVERSE_TEST_CHECK(delivered && vulkanRead.valid());
    AIVERSE_TEST_CHECK(compareGpuSelection(reference,{ia,ib},referencePass,400,
                               vulkanRead,&error));
    // Stage16.4c: dispatch different pass cameras before their respective
    // graphics encoders. GPU pools must not reuse another camera's slot
    // in the SAME RHI frame; each dispatch retains its own projection.
    GpuPassConfig sun=referencePass;
    sun.viewProjection=mat4::scale({.5f,.6f,1.f});
    sun.width=sun.height=1024;
    GpuPassConfig reflected=referencePass;
    reflected.viewProjection=mat4::scale({-1.f,1.f,1.f});
    GpuSelectionSubmission sunOutput{},reflectionOutput{};
    AIVERSE_TEST_CHECK(gpuVk.dispatch(vk,{99},{ia},sun,201,sunOutput));
    AIVERSE_TEST_CHECK(sunOutput.gpuIndirectPrepared());
    AIVERSE_TEST_CHECK(vk.lastUniforms.viewProjection[0]==.5f);
    AIVERSE_TEST_CHECK(gpuVk.dispatch(vk,{99},{ia},reflected,201,reflectionOutput));
    AIVERSE_TEST_CHECK(reflectionOutput.gpuIndirectPrepared());
    AIVERSE_TEST_CHECK(vk.lastUniforms.viewProjection[0]==-1.f);
    AIVERSE_TEST_CHECK(sunOutput.indirect!=reflectionOutput.indirect);
    AIVERSE_TEST_CHECK(sunOutput.indirect!=vkResult.indirect);
    AIVERSE_TEST_CHECK(reflectionOutput.indirect!=vkResult.indirect);
    AIVERSE_TEST_CHECK(sunOutput.frameSerial==reflectionOutput.frameSerial);
    // Fail-closed if the checked RHI rejects compute encoding.
    vk.supported=false;
    GpuSelectionSubmission unchanged=vkResult;
    AIVERSE_TEST_CHECK(!gpuVk.dispatch(vk,{99},{ia},referencePass,201,vkResult));
    AIVERSE_TEST_CHECK(vkResult.ranges==unchanged.ranges);
    const auto vkTelemetry=gpuVk.temporalStats();
    AIVERSE_TEST_CHECK(vkTelemetry.successfulDispatches==3); // rejected 4th is excluded
    AIVERSE_TEST_CHECK(vkTelemetry.peakSubmissionsPerFrameSlot==3);
    // Three accepted Vulkan views, each clear/select/safety (3 encoders).
    // vk.computeCalls counts shader CREATION, not beginCompute calls.
    AIVERSE_TEST_CHECK(vkTelemetry.computeBeginAttempts==9);
    AIVERSE_TEST_CHECK(vkTelemetry.computeEncodersOpened==9);
    AIVERSE_TEST_CHECK(vkTelemetry.computeDispatchAttempts==
           vkTelemetry.computeDispatchAccepted);
    AIVERSE_TEST_CHECK(vkTelemetry.computeDispatchAttempts==9);
    AIVERSE_TEST_CHECK(vkTelemetry.indirectClearDispatches==3);
    AIVERSE_TEST_CHECK(vkTelemetry.selectionDispatches==3);
    AIVERSE_TEST_CHECK(vkTelemetry.safetyDispatches==3);
    AIVERSE_TEST_CHECK(vkTelemetry.computeGroupsRequested==
           uint64_t(vk.dispatchCount));
    gpuVk.shutdown(vk);
    AIVERSE_TEST_CHECK(vk.buffers.empty());
    return 0;
}
