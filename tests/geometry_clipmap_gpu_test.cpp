#include "engine/render/GeometryClipmapGpuRenderer.h"
#include <cstring>
#include <iostream>
#include <map>
#include <set>

using namespace aiverse::render;
using namespace aiverse::gfx;

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}

class MockDevice final:public Device {
public:
    DeviceInfo info_{};
    std::string error_;
    uint32_t next=1;
    uint64_t fence=0,completed=0;
    bool pass=false,failNext=false,healthy=true;
    std::map<uint32_t,TextureDesc> textures;
    std::set<uint32_t> buffers,shaders,pipelines;
    std::vector<GeometryClipmapDrawUniforms> draws;
    std::vector<std::pair<uint32_t,uint32_t>> drawRanges;
    GeometryClipmapDrawUniforms current{};
    uint64_t writes=0,drawsCount=0,idleWaits=0,bufferCreates=0;
    const DeviceInfo& info()const override{return info_;}
    const std::string& lastError()const override{return error_;}
    bool gpuHealthy()const override{return healthy;}
    uint64_t gpuSubmissionFence()const override{return fence;}
    uint64_t gpuCompletedFence()const override{return completed;}
    bool waitForResourceIdle()override{++idleWaits;return false;}
    bool canUpdateSharedBuffers()const override{return fence&&!pass;}
    bool supports(PixelFormat)const override{return true;}
    bool supportsTextureDimension(TextureDimension)const override{return true;}
    BufferHandle createBuffer(const BufferDesc& d)override{
        require(!pass&&d.data&&d.size&&d.usage==Usage::Immutable,"immutable buffer creation");
        ++bufferCreates;buffers.insert(next);return {next++};
    }
    void updateBuffer(BufferHandle,const void*,size_t,size_t)override{throw std::runtime_error("unexpected mesh update");}
    void destroyBuffer(BufferHandle h)override{buffers.erase(h.id);}
    TextureHandle createTexture(const TextureDesc& d)override{
        require(!pass&&d.dimension==TextureDimension::Texture2DArray&&d.format==PixelFormat::R32F,"height atlas format");
        textures.emplace(next,d);return {next++};
    }
    bool textureInfo(TextureHandle h,TextureInfo& out)const override{
        auto it=textures.find(h.id);if(it==textures.end())return false;
        out={it->second.width,it->second.height,it->second.format};return true;
    }
    void updateTexture(TextureHandle,int,int,int,int,const void*,int)override{throw std::runtime_error("unchecked upload");}
    bool updateTextureRegion(TextureHandle h,const TextureUploadDesc& u)override{
        auto it=textures.find(h.id);
        require(!pass&&it!=textures.end()&&u.data&&u.arrayLayer>=0&&u.arrayLayer<it->second.arrayLayers&&
            u.x>=0&&u.y>=0&&u.width>0&&u.height>0&&u.x+u.width<=it->second.width&&
            u.y+u.height<=it->second.height&&u.rowPitchBytes==u.width*int(sizeof(float)),"checked texture transfer");
        ++writes;
        if(failNext){failNext=false;return false;}
        return true;
    }
    void destroyTexture(TextureHandle h)override{textures.erase(h.id);}
    ShaderHandle createShader(const ShaderDesc& d)override{
        require(d.glslVertex&&d.glslFragment&&d.msl&&d.textureSlots==1,"shader sources");
        shaders.insert(next);return {next++};
    }
    void destroyShader(ShaderHandle h)override{shaders.erase(h.id);}
    PipelineHandle createPipeline(const PipelineDesc& d)override{
        require(shaders.contains(d.shader.id)&&d.indexType==IndexType::UInt32&&
                d.stride==8&&d.attrCount==1&&d.depthTest&&d.depthWrite,"pipeline layout");
        pipelines.insert(next);return {next++};
    }
    void destroyPipeline(PipelineHandle h)override{pipelines.erase(h.id);}
    void beginFrame(int,int)override{}
    void endFrame()override{fence=0;}
    void beginPass(const PassDesc&)override{pass=true;}
    void endPass()override{pass=false;}
    void setViewport(const Rect&)override{}
    void setScissor(const Rect&)override{}
    void setPipeline(PipelineHandle h)override{require(pass&&pipelines.contains(h.id),"live pipeline");}
    void setVertexBuffer(BufferHandle h,size_t)override{require(pass&&buffers.contains(h.id),"live vertex buffer");}
    void setIndexBuffer(BufferHandle h,size_t)override{require(pass&&buffers.contains(h.id),"live index buffer");}
    void setTexture(int slot,TextureHandle h)override{require(pass&&slot==0&&textures.contains(h.id),"live height atlas");}
    void setUniforms(int slot,const void* bytes,size_t size)override{
        require(pass&&slot==0&&size==sizeof current,"uniform ABI");std::memcpy(&current,bytes,size);
    }
    void draw(uint32_t,uint32_t)override{throw std::runtime_error("unexpected nonindexed draw");}
    void drawIndexed(uint32_t count,uint32_t first,int32_t base,uint32_t instances)override{
        require(pass&&count&&count%3==0&&first%3==0&&!base&&instances==1,"indexed draw");
        draws.push_back(current);drawRanges.emplace_back(first,count);++drawsCount;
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
    require(d.draws[oldDraws].atlas[3]==0,"masked morph disabled for seam certificate");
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
}

int main(){
    try{testDrawUniforms();testGpuOwner();std::cout<<"GeometryClipmap GPU contract (mock RHI) PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"GeometryClipmap GPU contract FAIL: "<<e.what()<<'\n';return 1;}
}
