#include "engine/render/GpuTwoPassOcclusion.h"
#include "engine/render/GpuLodRuns.h"
#include "engine/gfx/metal/MetalIndirectSlots.h"
#include "engine/gfx/metal/MetalOrderedRuns.h"
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::render;

// Headless, source-compiled fixture with no packaged shader archive.
namespace aiverse::platform {
bool readContentFile(const std::string&,std::string& out){out.clear();return false;}
}
int main() {
    @autoreleasepool {
        auto layer=[CAMetalLayer layer];
        layer.device=MTLCreateSystemDefaultDevice();
        if(!layer.device)return 2;
        layer.drawableSize=CGSizeMake(33,17);
        auto device=gfx::createMetalDevice((__bridge void*)layer);
        if(!device)return 2;
        auto& d=*device;
#define CHECK(x) do { if(!(x)){std::fprintf(stderr,"Hi-Z failure line %d: %s: %s\n",__LINE__,#x,d.lastError().c_str());return 1;} } while(0)
        CHECK(GpuDrawPolicy{}.available(d));
        CHECK(GpuDrawPolicy::enabled(nullptr)&&GpuDrawPolicy::enabled("auto"));
        CHECK(!GpuDrawPolicy::enabled("off")&&!GpuDrawPolicy::enabled("0"));
        // A failed fallback must be explicit even if one command succeeded.
        const GpuOcclusionSpan pair{0,0,3};
        auto partial=pair.submit({1},{2},[](auto,size_t offset){return offset==0;});
        CHECK(partial.issued==1 && partial.partitioned==1);
        GpuSceneDrawCommands commands;
        GpuTwoPassOcclusion hz;
        std::vector<GpuPrimitiveDrawRecord> records(5);
        for (auto& r:records) {
            mat4 m;
            std::memcpy(r.world,m.m,sizeof(m.m));
            r.boundsMin[0]=r.boundsMin[1]=-.3f;
            r.boundsMax[0]=r.boundsMax[1]=.3f;
            r.boundsMin[2]=.6f;r.boundsMax[2]=.8f;
            r.enabled=1;r.command={6,1,12,9,0};
        }
        records[1].boundsMin[2]=.2f; // in front
        records[2].boundsMin[2]=-.1f; // near plane crossing
        records[3].enabled=0;
        records[4].boundsMin[2]=.40001f; // bias
        GpuLodLevel levels[]={{12,6,50},{6,6,16.5f},{6,6,8}};
        records.insert(records.begin()+1,records.front());
        for (uint32_t i=0;i<2;++i) {
            auto& r=records[i];
            r.lodEnabled=1;r.lodPart=i+1;r.lodFadeWidth=.15f;
            r.lodMaxPixels=50.f;r.lodError=1.f;r.lodCount=3;
            r.lodAlternate={6,1,6,9,0};
        }
        // A separate, non-fading command selects the final range.
        records[2].lodEnabled=1;records[2].lodCount=3;
        records[2].lodMaxPixels=50;records[2].lodError=.25f;
        gfx::TextureDesc td{};
        td.width=33;td.height=17;td.renderTarget=true;td.format=gfx::PixelFormat::Depth;
        auto depth=d.createTexture(td);CHECK(depth.valid());
        td.format=gfx::PixelFormat::RGBA8;
        auto color=d.createTexture(td);CHECK(color.valid());
        const uint32_t indices[18]={0,0,0,0,0,0,0,1,2,2,1,3,0,1,2,2,1,3};
        gfx::BufferDesc ib{};
        ib.type=gfx::BufferType::Index;ib.size=sizeof indices;ib.data=indices;
        auto index=d.createBuffer(ib);CHECK(index.valid());
        gfx::ShaderDesc sd{};
        sd.msl=R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Out { float4 p [[position]]; uint tag [[flat]]; };
vertex Out vs_main(uint i [[vertex_id]],uint iid [[instance_id]],constant uint& wall [[buffer(1)]]){
    uint v=(wall&1)?i:i-9;
    float2 p=float2((v&1)?1:-1,(v&2)?1:-1);
    bool occluder=(wall&1)!=0;
    float2 xy=p*(occluder?1.f:.3f);
    if(wall==2)xy.y+=.65f;
    return {float4(xy,occluder?.4f:.6f,1.f),iid};
}
fragment float4 fs_main(Out in [[stage_in]],constant uint& wall [[buffer(1)]]){
    if((wall&1) && all(uint2(in.p.xy)==uint2(16,wall==3?3:8)))discard_fragment();
    if (wall&1) return float4(0,0,0,1);
    const bool nearPart=in.tag<18u;
    const uint coverage=in.tag-(nearPart?1u:18u);
    const uint2 lp=uint2(in.p.xy)&3u;
    const uint rank=((lp.x&1u)^(lp.y&1u))*8u+(lp.y&1u)*4u+((lp.x>>1u)^(lp.y>>1u))*2u+(lp.y>>1u);
    if (nearPart ? rank<coverage : rank>=coverage) discard_fragment();
    return nearPart ? float4(1,1,1,1) : float4(0,1,0,1);
}
)MSL";
        sd.uniformSlots=1;
        auto shader=d.createShader(sd);CHECK(shader.valid());
        gfx::PipelineDesc pd{};
        pd.shader=shader;pd.indexType=gfx::IndexType::UInt32;pd.cull=gfx::CullMode::None;
        auto pipe=d.createPipeline(pd);CHECK(pipe.valid());
        std::array<gfx::TextureReadbackResult,11> pixels;
        for(int frame=0;frame<int(pixels.size());++frame){
            // The fourth submission reuses the first frame slot. A change in
            // an inactive range must still invalidate only the shared table.
            if(frame==4)levels[0].maxPixels=51;
            if(frame==8)records[0].world[13]=records[1].world[13]=.65f;
            d.beginFrame(td.width,td.height);
            size_t submission=0;
            if (!frame) CHECK(!commands.prepare(d,records,mat4{},d.frameSerial(),&submission,
                                                 td.width,td.height,std::span(levels).first(2)));
            CHECK(commands.prepare(d,records,mat4{},d.frameSerial(),&submission,td.width,td.height,levels));
            const auto upload=commands.uploadStats(d.frameSerial(),submission);
            if(frame==3 || frame==7)CHECK(upload.bytes==0 && upload.ranges==0);
            if(frame==4)CHECK(upload.bytes==sizeof(levels) && upload.ranges==1);
            CHECK(hz.begin(d,commands,submission,records.size(),mat4{},td.width,td.height));
            // 33x17 -> 9x5 -> 3x2 -> 1x1, one float per cell.
            const auto owned=hz.memory(d);
            CHECK(owned.textures==3 && !owned.unknownTextures && owned.textureKnownBytes==52*4);
            auto early=hz.early();
            CHECK(!hz.begin(d,commands,submission,records.size(),mat4{},td.width,td.height));
            CHECK(hz.early()==early);
            gfx::PassDesc pass{};
            pass.colorTarget=color;pass.depthTarget=depth;
            pass.clearDepth=(frame==2||frame==4||frame==6||frame==8||frame==10)?1.f:.4f;
            const auto original=commands.output(d.frameSerial(),submission);
            auto draw=[&](GpuOcclusionSpan span,gfx::BufferHandle args,bool replay) {
                d.setViewport({0,0,td.width,td.height});
                d.setPipeline(pipe);d.setIndexBuffer(index);
                const uint32_t object=frame>=8?2:0;d.setUniforms(0,&object,sizeof object);
                if (frame==10 && replay) {
                    const uint32_t invalid[]={span.slot,UINT32_MAX};
                    const uint32_t slots[]={span.slot,span.slot+1};
                    if (span.mask!=3 || gfx::drawMetalIndirectSlots(d,args,invalid,2) ||
                        !gfx::drawMetalIndirectSlots(d,args,slots,2)) return GpuOcclusionSpan::Result{};
                    return GpuOcclusionSpan::Result{3,3};
                }
                return span.submit(args,original,[&](auto buffer,size_t offset) {
                    // Simulate a rejected second command in either pass.
                    // The retry must keep firstInstance and never replay
                    // the unpartitioned fallback a second time.
                    if ((frame==2 ? replay : frame==4 && !replay) && buffer==args && offset>0) return false;
                    return d.drawIndexedGpuIndirect(buffer,offset);
                });
            };
            d.beginPass(pass);
            if(frame==6||frame==8){
                // One uncovered sample must survive every min/max reduction.
                d.setViewport({0,0,td.width,td.height});d.setPipeline(pipe);d.setIndexBuffer(index);
                const uint32_t wall=frame==8?3:1;d.setUniforms(0,&wall,sizeof wall);
                d.drawIndexed(6,12);
            }
            const auto sent=draw(pair,early,false);
            CHECK(sent.issued==3 && sent.partitioned==(early.valid() ? (frame==4?1:3) : 0));
            d.endPass();
            auto late=hz.finish(d,frame==4 ? gfx::TextureHandle{} : depth);
            if(late.valid()){
                pass.clearColorEnabled=false;pass.clearDepthEnabled=false;
                d.beginPass(pass);
                const auto replayed=draw({0,0,sent.partitioned},late,true);
                CHECK(replayed.issued==sent.partitioned);
                CHECK(replayed.partitioned==(frame==2?1:sent.partitioned));
                d.endPass();
            }
            CHECK(d.readTextureAsync(color,{},[&pixels,frame](auto result){pixels[frame]=std::move(result);}));
            d.endFrame();CHECK(d.waitForResourceIdle());
            CHECK(d.gpuHealthy());
            if(frame==0||frame==5){CHECK(!early.valid()&&!late.valid());continue;}
            CHECK(early.valid()&&late.valid());
            gfx::DrawIndexedIndirectCommand a[6],b[6];
            CHECK(d.readBuffer(early,a,sizeof a));CHECK(d.readBuffer(late,b,sizeof b));
            CHECK(a[0].instanceCount==(frame==3||frame==7||frame==9));
            CHECK(b[0].instanceCount==(frame==2||frame==4||frame==6||frame==8||frame==10));
            CHECK(a[0].firstIndex==12&&b[0].baseVertex==9&&b[0].indexCount==6);
            CHECK(a[1].instanceCount==a[0].instanceCount && b[1].instanceCount==b[0].instanceCount);
            CHECK(a[1].firstIndex==6 && b[1].firstIndex==6 && b[1].baseVertex==9);
            CHECK(a[0].firstInstance==9 && b[0].firstInstance==9);
            CHECK(a[1].firstInstance==26 && b[1].firstInstance==26);
            CHECK(a[2].firstIndex==6 && a[2].firstInstance==0 && a[2].baseVertex==9);
            for(int i=2;i<6;++i){CHECK(a[i].instanceCount==(i!=4));CHECK(!b[i].instanceCount);}
        }
        d.beginFrame(td.width,td.height);d.endFrame();CHECK(d.waitForResourceIdle());
        for(int frame=0;frame<int(pixels.size());++frame){
            const auto& image=pixels[frame];
            CHECK(image.success()&&image.width==33&&image.height==17&&image.pixels.size()==33*17*4);
            size_t green=0,white=0;
            for(size_t i=1;i<image.pixels.size();i+=4) {
                green+=image.pixels[i]>240;
                white+=image.pixels[i]>240 && image.pixels[i-1]>240;
            }
            std::printf("frame %d: %zu covered, %zu near, %zu far\n",frame,green,white,green-white);
            if(frame==6||frame==8)CHECK(green==1);
            else if(frame==2||frame==4)CHECK(green==45 && white==22);
            else if(frame==10)CHECK(green==54 && white==27); // shifted quad covers six rows
            else CHECK(!green);
        }
        // Grow binding 3 and reject the table upload after the replacement
        // buffer is allocated. Recover on the same frame slot three frames
        // later using the exact pre-growth table. A stale cache would skip it.
        const GpuLodLevel larger[]={{12,6,51},{6,6,16.5f},{6,6,8},{12,6,4}};
        d.beginFrame(td.width,td.height);
        const auto failed=d.frameSerial();
        d.setGpuTransferBudget(1);
        CHECK(!commands.prepare(d,records,mat4{},failed,nullptr,td.width,td.height,larger));
        d.setGpuTransferBudget(0);
        d.endFrame();
        for(int i=0;i<2;++i){d.beginFrame(td.width,td.height);d.endFrame();}
        d.beginFrame(td.width,td.height);
        const auto recovered=d.frameSerial();
        CHECK(recovered==failed+3);
        CHECK(commands.prepare(d,records,mat4{},recovered,nullptr,td.width,td.height,levels));
        CHECK(commands.uploadStats(recovered).bytes==sizeof(levels));
        d.endFrame();CHECK(d.waitForResourceIdle());
        gfx::DrawIndexedIndirectCommand result[2]{};
        CHECK(d.readBuffer(commands.output(recovered),result,sizeof(result)));
        CHECK(result[0].firstIndex==12 && result[1].firstIndex==6);
        CHECK(result[0].firstInstance==9 && result[1].firstInstance==26);
        // Exercise a full workgroup, half a workgroup and a sparse tail.
        // Each block carries unique per-instance sentinels. Hidden odd rows
        // must survive a failed refresh, but disappear behind current depth.
        CHECK(!GpuTwoPassOcclusion::packable(31)&&!GpuTwoPassOcclusion::packable(65536));
        CHECK(GpuTwoPassOcclusion::packable(99)==96);
        // A copy: assign() may free the element it would read from.
        const auto last=records.back();
        records.assign(99,last);
        std::vector<float> inst(96*36);
        for(uint32_t i=0;i<99;++i){
            auto& r=records[i];
            r.boundsMin[2]=(i%2)?.6f:.2f;
            r.enabled=(i%32)!=31;
            if(i<96)for(uint32_t k=0;k<36;++k)inst[i*36+k]=float(i*36+k+1);
        }
        for(int frame=0;frame<6;++frame){
            d.beginFrame(td.width,td.height);
            size_t submission=0;
            CHECK(commands.prepare(d,records,mat4{},d.frameSerial(),&submission,td.width,td.height));
            auto rows=std::span<const float>(inst);
            if(!frame)rows=rows.first(36);
            CHECK(hz.begin(d,commands,submission,records.size(),mat4{},td.width,td.height,rows));
            const auto early=hz.early();
            gfx::PassDesc pass{};pass.colorTarget=color;pass.depthTarget=depth;
            pass.clearDepth=frame==5?1.f:.4f;
            d.beginPass(pass);d.endPass();
            auto late=hz.finish(d,frame==2?gfx::TextureHandle{}:depth);
            d.endFrame();CHECK(d.waitForResourceIdle()&&d.gpuHealthy());
            if(!frame||frame==3){CHECK(!early.valid()&&!late.valid());continue;}
            CHECK(hz.packed(0)&&hz.packed(64)&&!hz.packed(1)&&!hz.packed(96));
            for(bool replay:{false,true}){
                constexpr size_t start=(99*20+15)&~size_t(15),stride=32+32*144;
                std::vector<uint8_t> data(start+3*stride);
                CHECK(d.readBuffer(replay?late:early,data.data(),data.size()));
                for(size_t group=0;group<3;++group){
                    auto* base=data.data()+start+group*stride;
                    gfx::DrawIndexedIndirectCommand cmd{};
                    std::memcpy(&cmd,base,sizeof cmd);
                    CHECK(cmd.firstInstance==0&&cmd.firstIndex==12&&cmd.baseVertex==9);
                    CHECK(cmd.instanceCount==(replay?((frame==2||frame==5)?15:0):16));
                    for(uint32_t k=0;k<cmd.instanceCount;++k){
                        size_t row=group*32+k*2+uint32_t(replay);
                        CHECK(!std::memcmp(base+32+k*144,inst.data()+row*36,144));
                    }
                }
            }
        }
        std::puts("PASS compact streams, stable rows, failed refresh and current-depth disocclusion");
        // Inherited ICB bindings, nonzero firstInstance, zeroed entries and
        // frame-slot reuse. A stale command would overwrite the clear pixel.
        {
            gfx::ShaderDesc simple{};
            simple.msl=R"MSL(
#include <metal_stdlib>
using namespace metal;
#define GPU_INSTANCE_BUFFER 1
struct O { float4 p [[position]]; float4 color [[flat]]; };
vertex O vs_main(uint i [[vertex_id]],uint row [[instance_id]],device const float4* inst [[buffer(1)]]) {
    return {float4((i&1)?1.f:-1.f,(i&2)?1.f:-1.f,.5f,1.f),inst[9*row]};
}
fragment float4 fs_main(O in [[stage_in]]) {return in.color;}
)MSL";
            auto program=d.createShader(simple);CHECK(program.valid());
            auto desc=pd;desc.shader=program;
            auto pipeline=d.createPipeline(desc);CHECK(pipeline.valid());
            constexpr size_t off=64;
            struct Stream {
                gfx::DrawIndexedIndirectCommand commands[3];
                uint32_t padding;
                float rows[2][36];
            } data{};
            static_assert(offsetof(Stream,rows)==off);
            data.rows[0][0]=data.rows[0][3]=1;
            data.rows[1][1]=data.rows[1][3]=1;
            gfx::BufferDesc storage{};storage.type=gfx::BufferType::Storage;storage.size=sizeof data;
            auto args=d.createBuffer(storage);CHECK(args.valid());
            std::array<gfx::TextureReadbackResult,6> shots;
            uint32_t stale=0;
            for(size_t i=0;i<shots.size();++i){
                d.beginFrame(td.width,td.height);
                const bool compact=i%2!=0;
                data.commands[0]={6,uint32_t(!compact),6,0,0};
                data.commands[1]={6,uint32_t(i!=3),6,0,1};
                data.commands[2]={6,1,UINT32_MAX,0,0};
                CHECK(d.updateStorageBufferChecked(args,&data,sizeof data,0));
                CHECK(!gfx::prepareMetalOrderedRuns(d,args,index,0,4,off));
                const gfx::MetalOrderedRange pages[]={{0,1},{1,2}},bad[]={{0,2},{1,1}};
                CHECK(!gfx::prepareMetalOrderedRuns(d,args,index,0,3,off,bad));
                auto ticket=gfx::prepareMetalOrderedRuns(d,args,index,0,3,off,
                    compact ? std::span<const gfx::MetalOrderedRange>(pages) : std::span<const gfx::MetalOrderedRange>{});
                CHECK(ticket);
                gfx::PassDesc pass{};pass.colorTarget=color;pass.depthTarget=depth;
                pass.clearColor[0]=pass.clearColor[1]=pass.clearColor[2]=0;
                d.beginPass(pass);d.setViewport({0,0,td.width,td.height});
                d.setPipeline(pipeline);d.setIndexBuffer(index);
                CHECK(!gfx::drawMetalOrderedRuns(d,stale));
                CHECK(!gfx::drawMetalOrderedRuns(d,ticket,2,2));
                if(compact){
                    CHECK(!gfx::drawMetalOrderedRuns(d,ticket));
                    CHECK(gfx::drawMetalOrderedRuns(d,ticket,0,1));
                    CHECK(gfx::drawMetalOrderedRuns(d,ticket,1,2));
                }else CHECK(gfx::drawMetalOrderedRuns(d,ticket,1,2));
                stale=ticket;d.endPass();
                CHECK(d.readTextureAsync(color,{},[&,i](auto img){shots[i]=std::move(img);}));
                d.endFrame();CHECK(d.waitForResourceIdle()&&d.gpuHealthy());
            }
            d.beginFrame(td.width,td.height);d.endFrame();CHECK(d.waitForResourceIdle());
            for(size_t i=0;i<shots.size();++i){
                CHECK(shots[i].success() && shots[i].pixels.size()==33*17*4);
                CHECK(shots[i].pixels[0]==0 && shots[i].pixels[1]==(i==3?0:255));
            }
            d.destroyBuffer(args);d.destroyPipeline(pipeline);d.destroyShader(program);
            std::puts("PASS inherited ICB ranges, firstInstance, zero counts, stale tickets and frame reuse");
        }
        // Sorted near rows followed by far rows use noncontiguous source
        // slots. Two full 64-lane groups and one partial group contain
        // settled draws, complementary fades and changes of geometry.
        using Args=gfx::DrawIndexedIndirectCommand;
        for(uint32_t owners:{69u,269u}){
        const uint32_t width=owners==69 ? 1u : 4u;
        const uint32_t n=2*owners,sparse=n+3;
        // The sorted stream may contain alignment padding marked by sparse.
        CHECK(GpuLodRuns::fits(sparse,n)&&GpuLodRuns::fits(sparse,sparse+1));
        CHECK(!GpuLodRuns::fits(sparse,65536));
        CHECK(!GpuLodRuns::fits(65536,1)&&!GpuLodRuns::fits(1,0));
        std::vector<GpuPrimitiveDrawRecord> lod(sparse);
        std::vector<std::array<float,36>> rows(n);
        for(uint32_t i=0;i<n;++i){
            const uint32_t owner=i%owners,part=i/owners,slot=2*owner+part;
            auto& r=lod[slot];
            const mat4 world{};
            std::memcpy(r.world,world.m,sizeof(r.world));
            r.boundsMin[0]=r.boundsMin[1]=-.3f;r.boundsMax[0]=r.boundsMax[1]=.3f;
            r.boundsMin[2]=owner%3?.6f:.2f;r.boundsMax[2]=.8f;
            r.enabled=owner%13!=0;
            r.lodEnabled=1;r.lodPart=part+1;r.lodFadeWidth=.15f;
            r.lodMaxPixels=16.5f;r.lodError=owner%5==1?.5f:owner%5==2?1.5f:1.f;
            // Isolate every key field. Repeated A/B/A runs must stay separate.
            const uint32_t count=owner/8%2?3u:6u;
            const int32_t base=owner/14%2?-3:9;
            const uint32_t first=owner/19%2?24u:12u;
            r.command={count,1,first,base,256u+((owner%23)<<6)};
            r.lodAlternate={count,1,first+6,base,0};
            for(uint32_t k=0;k<36;++k)rows[i][k]=float(100*i+k+1);
            rows[i][32]=float(slot);
        }
        gfx::ComputeHandle pack{};
        for(uint32_t frame=0;frame<6;++frame){
            d.beginFrame(td.width,td.height);
            size_t submission=0;
            CHECK(commands.prepare(d,lod,mat4{},d.frameSerial(),&submission,td.width,td.height));
            CHECK(hz.begin(d,commands,submission,sparse,mat4{},td.width,td.height));
            auto early=hz.early();
            if(early.valid()){
                CHECK(d.updateStorageBufferChecked(early,rows.data(),n*144,GpuLodRuns::sourceOffset(n)));
                CHECK(GpuLodRuns::pack(d,pack,early,early,sparse,n,width));
            }
            gfx::PassDesc pass{};pass.colorTarget=color;pass.depthTarget=depth;
            pass.clearDepth=frame==5?1.f:.4f;
            d.beginPass(pass);d.endPass();
            auto late=hz.finish(d,frame==2?gfx::TextureHandle{}:depth);
            if(late.valid())CHECK(GpuLodRuns::pack(d,pack,late,early,sparse,n,width));
            d.endFrame();CHECK(d.waitForResourceIdle()&&d.gpuHealthy());
            if(frame==0||frame==3)continue;
            CHECK(early.valid()&&late.valid());
            for(bool replay:{false,true}){
                std::vector<uint8_t> buf(GpuLodRuns::instanceOffset(sparse,n)+n*144);
                CHECK(d.readBuffer(replay?late:early,buf.data(),buf.size()));
                auto read=[&](uint32_t index){
                    Args cmd{};std::memcpy(&cmd,buf.data()+index*sizeof(cmd),sizeof(cmd));return cmd;
                };
                uint32_t instances=0,runs=0;
                std::vector<Args> expected(n);
                for(auto& cmd:expected)cmd.instanceCount=0;
                for(uint32_t block=0;block<n;block+=64*width){
                    uint32_t dest=block,head=block;
                    for(uint32_t i=block;i<std::min(block+64*width,n);++i){
                        const uint32_t owner=i%owners,part=i/owners,slot=2*owner+part;
                        const bool hidden=owner%3!=0;
                        const uint32_t coverage=owner%5==1?16:owner%5==2?0:8;
                        const bool visible=owner%13!=0 && (part?coverage>0:coverage<16) &&
                            (replay?hidden&&(frame==2||frame==5):!hidden);
                        const auto src=read(slot);
                        CHECK(src.instanceCount==uint32_t(visible));
                        if(!visible)continue;
                        const auto& geom=part?lod[slot].lodAlternate:lod[slot].command;
                        CHECK(src.firstIndex==geom.firstIndex && src.indexCount==geom.indexCount &&
                              src.baseVertex==geom.baseVertex && (src.firstInstance&63u)==coverage+(part?18:1));
                        auto row=rows[i];row[32]=float(coverage)/16.f;row[33]=part?0.f:1.f;
                        CHECK(!std::memcmp(buf.data()+GpuLodRuns::instanceOffset(sparse,n)+dest*144,row.data(),144));
                        if(dest==block||expected[head].firstIndex!=src.firstIndex||
                           expected[head].indexCount!=src.indexCount||expected[head].baseVertex!=src.baseVertex){
                            head=dest;expected[head]=src;expected[head].firstInstance=dest;++runs;
                        }else ++expected[head].instanceCount;
                        ++dest;++instances;
                    }
                }
                for(uint32_t i=0;i<n;++i){
                    const auto cmd=read(GpuLodRuns::firstSlot(sparse)+i);
                    CHECK(cmd.instanceCount==expected[i].instanceCount);
                    if(cmd.instanceCount)CHECK(!std::memcmp(&cmd,&expected[i],sizeof cmd));
                }
                if(replay&&frame!=2&&frame!=5)CHECK(!instances&&!runs);
                else CHECK(runs>0&&runs<instances);
                std::printf("LOD compact frame=%u replay=%d instances=%u runs=%u\n",frame,replay,instances,runs);
            }
        }
        d.destroyCompute(pack);
        }
        // Queue seven frames without waiting. Interleave both storage upload
        // entry points, a partial patch and an overflow after filling a page.
        constexpr size_t chunk=192*1024,perFrame=7*chunk,frames=7;
        gfx::BufferDesc desc{};desc.type=gfx::BufferType::Storage;
        desc.usage=gfx::Usage::Immutable;desc.size=perFrame;
        const auto staging=d.createBuffer(desc);desc.size=frames*perFrame;
        const auto history=d.createBuffer(desc);
        CHECK(staging.valid()&&history.valid());
        std::vector<uint8_t> expected(frames*perFrame),actual(expected.size());
        std::vector<uint8_t> bytes(chunk);
        for(size_t frame=0;frame<frames;++frame){
            d.beginFrame(td.width,td.height);
            for(size_t j=0;j<7;++j){
                std::fill(bytes.begin(),bytes.end(),uint8_t(1+frame*7+j));
                std::memcpy(expected.data()+frame*perFrame+j*chunk,bytes.data(),chunk);
                if(j%2)CHECK(d.updateStorageBufferChecked(staging,bytes.data(),chunk,j*chunk));
                else CHECK(d.updateSharedBufferChecked(staging,bytes.data(),chunk,j*chunk));
                std::fill(bytes.begin(),bytes.end(),0xff);
            }
            const uint32_t marker=0xdead0000u+uint32_t(frame);
            std::memcpy(expected.data()+frame*perFrame+4,&marker,sizeof(marker));
            d.updateBuffer(staging,&marker,sizeof(marker),4);
            CHECK(d.copyStorageBufferChecked(staging,history,perFrame,0,frame*perFrame));
            d.endFrame();
        }
        CHECK(d.waitForResourceIdle()&&d.gpuHealthy());
        CHECK(d.readBuffer(history,actual.data(),actual.size())&&actual==expected);
        d.destroyBuffer(staging);d.destroyBuffer(history);
        std::puts("PASS frame-fenced storage snapshots, patches and overflow");
        hz.releaseAfterIdle(d);commands.release(d);d.destroyTexture(depth);
        d.destroyTexture(color);d.destroyBuffer(index);d.destroyPipeline(pipe);d.destroyShader(shader);
        std::puts("PASS Metal Hi-Z + GPU LOD pair: partial early/late fallback, odd extents, cold start, occlusion, disocclusion, depth failure, bias, clip, inactive");
        return 0;
    }
}
