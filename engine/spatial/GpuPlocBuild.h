#pragma once
#include "engine/compute/shaders/generated/ploc_tree.h"
#include "GpuPlocTypes.h"
#include "GpuRadixSort.h"
#include "GpuWideBvhQuery.h"

namespace nemi::spatial {

// SPATIUM stage 44: GPU PLOC build and refit (RHI compute: Metal, Vulkan,
// GLES 3.1). Morton keys (no division, see GpuPlocTypes.h) are sorted by the
// stable GpuRadixSort, then a fixed number of encoded PLOC iterations run
// over all clusters (threads beyond the live cluster count exit early):
//   Nearest  - best neighbour within kPlocRadius by integer merged-area cost
//              (ties: plocPairTie)
//   Flags    - keep flag per cluster (mutual pair: only the lower survives)
//   Scan     - exclusive prefix sum (GpuRadixSort's scan kernels)
//   Merge    - mutual pairs create node base+(j-scan[j]); order-preserving
//              compaction to the other cluster array
//   State    - one thread: live clusters, next node id, iteration id range
// A one-thread Finish pass merges any clusters left after the encoded
// iterations pairwise, so the result is always one root. Flatten converts
// the binary tree to the GpuWideNode forest ABI (GpuPlocWide). Everything
// is value-identical to buildPlocCpu / flattenPlocCpu / refitPlocCpu.
struct alignas(16) GpuPlocCounts {
    uint32_t clusters=0,allocated=0,wideNodes=0,roots=0;
};
static_assert(sizeof(GpuPlocCounts)==16);
struct GpuPlocPlan {
    uint32_t entries=0,nodes=0,iterations=0,directoryCapacity=0,wideCapacity=0;
    uint32_t scanLevels=0;
    std::array<uint32_t,kRadixMaxLevels> scanOffset{},scanLength{};
    // Work buffer (uint words): [0,region) scan levels / radix scratch,
    // nearest[n], clusters A[n], clusters B[n], state (GpuPlocCounts, then
    // one {first,end,0,0} id range per iteration and one for Finish).
    uint32_t nearestOffset=0,clusterA=0,clusterB=0,stateOffset=0,workWords=0;
    uint64_t workBytes=0,nodeBytes=0,wideBytes=0,entryBytes=0,keyBytes=0,sourceBytes=0;
    uint64_t buildWork=0,refitWork=0;
    size_t countsOffset()const{return size_t(stateOffset)*4;}
    bool valid=false;
};
inline GpuPlocPlan planGpuPloc(uint32_t count,uint32_t iterations=0){
    GpuPlocPlan p{};
    if(!count||count>kPlocMaxEntries)return p;
    if(!iterations)iterations=plocDefaultIterations(count);
    if(iterations>4096)return p;
    p.entries=count;p.nodes=2*count-1;p.iterations=iterations;
    p.directoryCapacity=plocDirectoryCapacity(count);
    p.wideCapacity=p.directoryCapacity+p.nodes;
    uint64_t length=count,offset=0;
    for(;;){
        if(p.scanLevels==kRadixMaxLevels)return GpuPlocPlan{};
        p.scanOffset[p.scanLevels]=uint32_t(offset);p.scanLength[p.scanLevels]=uint32_t(length);++p.scanLevels;
        offset+=length;
        if(length<=kRadixPairsPerGroup)break;
        length=(length+kRadixPairsPerGroup-1)/kRadixPairsPerGroup;
    }
    const uint64_t region=std::max<uint64_t>(offset,planGpuRadixSort(count).scratchWords);
    const uint64_t words=region+3ull*count+4ull+4ull*(iterations+1ull);
    if(words>UINT32_MAX/4)return GpuPlocPlan{};
    p.nearestOffset=uint32_t(region);p.clusterA=p.nearestOffset+count;p.clusterB=p.clusterA+count;
    p.stateOffset=p.clusterB+count;p.workWords=uint32_t(words);
    p.workBytes=words*4;p.nodeBytes=uint64_t(p.nodes)*sizeof(GpuPlocNode);
    p.wideBytes=uint64_t(p.wideCapacity)*sizeof(GpuWideNode);
    p.entryBytes=uint64_t(count)*sizeof(GpuGridEntry);
    p.keyBytes=uint64_t(count)*sizeof(MortonKey);p.sourceBytes=uint64_t(count)*sizeof(GpuBounds);
    // Logical estimate (not GPU cycles): radix 8 passes, per iteration
    // 2*radius cost evaluations plus flags/scan/merge, flatten walk-ups.
    p.refitWork=uint64_t(count)+uint64_t(iterations+1)*count+uint64_t(p.nodes)*24;
    p.buildWork=p.refitWork+uint64_t(count)*(2+8*3)+uint64_t(iterations)*count*(2*kPlocRadius+6);
    p.valid=true;
    return p;
}

namespace gpu_ploc_detail {
enum class Pass:uint32_t{Keys,Init,Nearest,Flags,Merge,State,Finish,Flatten,RefitLeaves,RefitRange,Count};
struct alignas(16) Params {
    std::array<float,4> lo{},keyScale{},costScale{};
    std::array<uint32_t,4> info{},off{};
};
static_assert(sizeof(Params)==80);
} // namespace gpu_ploc_detail

// Borrowed buffers; the owner pins them through completion. `work` is also
// the radix-sort scratch. wide/entries receive the flattened forest
// (plan.wideCapacity GpuWideNode, plan.entries GpuGridEntry). Counts
// (GpuPlocCounts) are at plan.countsOffset() in `work`: wideNodes and
// roots are the tree={nodes,roots} values for GpuRayQuery/GpuWideBvhQuery.
struct GpuPlocBuffers {
    gfx::BufferHandle source{},keysA{},keysB{},nodes{},work{},wide{},entries{};
};
// Refit token: topology lives in `nodes`, iteration id ranges in `work`.
struct GpuPlocTopology {
    const gfx::Device* device=nullptr;
    gfx::BufferHandle nodes{},work{};
    uint32_t count=0,iterations=0;
    uint64_t topologyRevision=0;
    bool valid()const{return device&&nodes.valid()&&work.valid()&&count&&iterations&&topologyRevision;}
};

class GpuPlocBuilder {
    using Pass=gpu_ploc_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Count)> kernels_{};
    gfx::ComputeHandle scan_{},add_{};
    gfx::Device* owner_=nullptr;
    GpuRadixSort radix_;
    bool encode(gfx::Device& d,Pass pass,std::initializer_list<gfx::BufferHandle> buffers,
                const gpu_ploc_detail::Params& p,uint32_t threads){
        if(!d.beginCompute(kernels_[size_t(pass)]))return false;
        uint32_t slot=0;for(auto h:buffers)d.setComputeBuffer(slot++,h);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
    bool encodeScan(gfx::Device& d,gfx::BufferHandle work,const GpuPlocPlan& plan){
        for(uint32_t l=0;l<plan.scanLevels;++l){
            gpu_radix_detail::Params r{};
            r.b={plan.scanOffset[l],plan.scanLength[l],l+1<plan.scanLevels?plan.scanOffset[l+1]:0xffffffffu,0};
            if(!d.beginCompute(scan_))return false;
            d.setComputeBuffer(0,work);d.setComputeUniforms(&r,sizeof r);
            const bool ok=d.dispatchChecked((plan.scanLength[l]+255u)/256u*64u);d.endCompute();
            if(!ok)return false;
        }
        for(uint32_t l=plan.scanLevels-1;l-->0;){
            gpu_radix_detail::Params r{};
            r.b={plan.scanOffset[l],plan.scanLength[l],plan.scanOffset[l+1],0};
            if(!d.beginCompute(add_))return false;
            d.setComputeBuffer(0,work);d.setComputeUniforms(&r,sizeof r);
            const bool ok=d.dispatchChecked(plan.scanLength[l]);d.endCompute();
            if(!ok)return false;
        }
        return true;
    }
    static gpu_ploc_detail::Params params(const GpuPlocPlan& plan){
        gpu_ploc_detail::Params p{};
        p.info={plan.entries,plan.directoryCapacity,0,0};
        p.off={plan.nearestOffset,plan.clusterA,plan.clusterB,plan.stateOffset};
        return p;
    }
    bool ready(const gfx::Device& d)const{
        if(owner_!=&d||!supported(d)||!d.frameSerial()||!scan_.valid()||!add_.valid())return false;
        for(auto k:kernels_)if(!k.valid())return false;
        return true;
    }
    static bool distinct(std::initializer_list<gfx::BufferHandle> list){
        for(auto a=list.begin();a!=list.end();++a)
            for(auto b=list.begin();b!=a;++b)if(*a==*b)return false;
        return true;
    }
    bool flatten(gfx::Device& d,const GpuPlocBuffers& b,const GpuPlocPlan& plan){
        return encode(d,Pass::Flatten,{b.nodes,b.wide,b.entries,b.work},params(plan),plan.nodes);
    }
public:
    GpuPlocBuilder()=default;
    GpuPlocBuilder(const GpuPlocBuilder&)=delete;
    GpuPlocBuilder& operator=(const GpuPlocBuilder&)=delete;
    // Init and Flatten bind four storage buffers.
    static bool supported(const gfx::Device& d){
        return GpuRadixSort::supported(d)&&
               (d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(4,0));
    }
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernels_.back().valid())return true;
        owner_=&d;
        const compute::Kernel kernels[]={compute::ploc_tree::keys(),
            compute::ploc_tree::begin(),
            compute::ploc_tree::findNearest(),
            compute::ploc_tree::flags(),
            compute::ploc_tree::join(),
            compute::ploc_tree::count(),
            compute::ploc_tree::finish(),
            compute::ploc_tree::flatten(),
            compute::ploc_tree::updateLeaves(),
            compute::ploc_tree::updateRound()};
        static_assert(std::size(kernels)==size_t(Pass::Count));
        for(size_t i=0;i<kernels_.size();++i){
            kernels_[i]=gpu_query_detail::createKernel(d,kernels[i],"SPATIUM GPU PLOC");
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        scan_=gpu_query_detail::createKernel(d,compute::radix_sort::scan(),"SPATIUM GPU PLOC scan");
        add_=gpu_query_detail::createKernel(d,compute::radix_sort::add(),"SPATIUM GPU PLOC scan add");
        if(!scan_.valid()||!add_.valid()||!radix_.initialize(d)){shutdown(d);return false;}
        return true;
    }
    // Encodes the whole build (no CPU sync). Domain affects ordering and
    // merge cost only; node bounds are exact. False = no publication
    // (partial encoding may have happened). iterations=0 picks the default.
    bool build(gfx::Device& d,const GpuPlocBuffers& b,uint32_t count,const GpuBounds& domain,
               uint32_t iterations,uint64_t topologyRevision,uint64_t workBudget,GpuPlocTopology& out){
        out={};
        const auto plan=planGpuPloc(count,iterations);
        if(!plan.valid||!topologyRevision||plan.buildWork>workBudget||!validGpuBounds(domain)||!ready(d))return false;
        if(!distinct({b.source,b.keysA,b.keysB,b.nodes,b.work,b.wide,b.entries}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.source,plan.sourceBytes)||!bufferFits(d,b.keysA,plan.keyBytes)||
           !bufferFits(d,b.keysB,plan.keyBytes)||!bufferFits(d,b.nodes,plan.nodeBytes)||
           !bufferFits(d,b.work,plan.workBytes)||!bufferFits(d,b.wide,plan.wideBytes)||
           !bufferFits(d,b.entries,plan.entryBytes))return false;
        const auto frame=plocFrame(domain);
        auto p=params(plan);
        p.lo=frame.lo;p.keyScale=frame.keyScale;p.costScale=frame.costScale;
        if(!encode(d,Pass::Keys,{b.source,b.keysA},p,count))return false;
        gfx::BufferHandle sorted{};
        if(!radix_.sort(d,b.keysA,b.keysB,b.work,count,32,sorted))return false;
        if(!encode(d,Pass::Init,{b.source,sorted,b.nodes,b.work},p,count))return false;
        for(uint32_t k=0;k<plan.iterations;++k){
            p.info[2]=k;p.info[3]=k&1u;
            if(!encode(d,Pass::Nearest,{b.nodes,b.work},p,count)||
               !encode(d,Pass::Flags,{b.work},p,count)||
               !encodeScan(d,b.work,plan)||
               !encode(d,Pass::Merge,{b.nodes,b.work},p,count)||
               !encode(d,Pass::State,{b.work},p,1))return false;
        }
        p.info[2]=plan.iterations;p.info[3]=plan.iterations&1u;
        if(!encode(d,Pass::Finish,{b.nodes,b.work},p,1)||!flatten(d,b,plan))return false;
        out={&d,b.nodes,b.work,count,plan.iterations,topologyRevision};
        return true;
    }
    // Animated leaves: same topology, new source rows by original index.
    // Replays the build's per-iteration id ranges bottom-up (no atomics),
    // then re-flattens. Value-identical to refitPlocCpu + flattenPlocCpu.
    bool refit(gfx::Device& d,const GpuPlocBuffers& b,uint32_t count,const GpuPlocTopology& topo,
               uint64_t topologyRevision,uint64_t workBudget){
        const auto plan=planGpuPloc(count,topo.iterations);
        if(!plan.valid||!topo.valid()||topo.device!=&d||topo.count!=count||
           topo.topologyRevision!=topologyRevision||topo.nodes!=b.nodes||topo.work!=b.work||
           plan.refitWork>workBudget||!ready(d))return false;
        if(!distinct({b.source,b.nodes,b.work,b.wide,b.entries}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.source,plan.sourceBytes)||!bufferFits(d,b.nodes,plan.nodeBytes)||
           !bufferFits(d,b.work,plan.workBytes)||!bufferFits(d,b.wide,plan.wideBytes)||
           !bufferFits(d,b.entries,plan.entryBytes))return false;
        auto p=params(plan);
        if(!encode(d,Pass::RefitLeaves,{b.source,b.nodes},p,count))return false;
        for(uint32_t k=0;k<=plan.iterations;++k){
            p.info[2]=k;p.info[3]=k==plan.iterations?1u:0u;
            if(!encode(d,Pass::RefitRange,{b.nodes,b.work},p,k==plan.iterations?1u:count))return false;
        }
        return flatten(d,b,plan);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        if(scan_.valid())d.destroyCompute(scan_);
        if(add_.valid())d.destroyCompute(add_);
        scan_={};add_={};
        radix_.shutdown(d);
        owner_=nullptr;
    }
};

} // namespace nemi::spatial
