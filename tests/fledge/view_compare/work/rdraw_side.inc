#include "engine/fx/ParticleSystem.h"
#include "engine/data/Json.h"
#include <chrono>
#include <fstream>
#include <sstream>
#include <cstring>
#include "sim.h"
#include "engine/gfx/Gfx.h"
using namespace nemi; using namespace nemi::fx; using render::float3;
namespace { class BatchRecordingDevice final : public gfx::Device {
public:
    gfx::DeviceInfo data{gfx::Backend::GL33,false,false,"SpectraFX batch mock"};
    std::string error;
    uint32_t next=1;
    int indexedDraws=0, otherDraws=0;
    uint32_t submittedIndices=0;
    bool inPass=false, invalidDraw=false;
    const gfx::DeviceInfo& info() const override { return data; }
    gfx::BufferHandle createBuffer(const gfx::BufferDesc&) override { return {next++}; }
    std::vector<float> data_; std::vector<float>* out=nullptr; uint32_t pipe=0,tex=0; bool textureInfo(gfx::TextureHandle h,gfx::TextureInfo& i) const override { i={}; i.width=64+int(h.id%3)*32; i.height=128; return true; }
    void take(uint32_t v){const float*f=data_.data()+size_t(v)*10;for(int k=0;k<10;++k)out->push_back(f[k]);}
    void updateBuffer(gfx::BufferHandle,const void*p,size_t n,size_t=0) override { if(!out)return; data_.resize(n/4); std::memcpy(data_.data(),p,n); }
    void destroyBuffer(gfx::BufferHandle) override {}
    gfx::TextureHandle createTexture(const gfx::TextureDesc&) override { return {next++}; }
    void updateTexture(gfx::TextureHandle,int,int,int,int,const void*,int) override {}
    void destroyTexture(gfx::TextureHandle) override {}
    gfx::ShaderHandle createShader(const gfx::ShaderDesc&) override { return {next++}; }
    void destroyShader(gfx::ShaderHandle) override {}
    gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&) override { return {next++}; }
    void destroyPipeline(gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return error; }
    void beginFrame(int w,int h) override { fbW_=w;fbH_=h; }
    void endFrame() override {}
    void beginPass(const gfx::PassDesc&) override { inPass=true; }
    void endPass() override { inPass=false; }
    void setViewport(const gfx::Rect&) override {}
    void setScissor(const gfx::Rect&) override {}
    void setPipeline(gfx::PipelineHandle p) override {pipe=p.id;}
    void setVertexBuffer(gfx::BufferHandle,size_t=0) override {}
    void setIndexBuffer(gfx::BufferHandle,size_t=0) override {}
    void setTexture(int s,gfx::TextureHandle t) override {if(!s)tex=t.id;}
    void setUniforms(int,const void*,size_t) override {}
    void draw(uint32_t n,uint32_t first=0) override {
 if(out){out->push_back(float(pipe));out->push_back(float(tex));for(uint32_t i=0;i<n;++i)take(first+i);}
        ++otherDraws;
        if(!inPass)invalidDraw=true;
    }
    void drawIndexed(uint32_t n,uint32_t=0,int32_t base=0,uint32_t=1) override {
 if(out){out->push_back(float(pipe));out->push_back(float(tex));for(uint32_t i=0;i<n/6*4;++i)take(uint32_t(base)+i);}
        ++indexedDraws;
        submittedIndices+=n;
        if(!inPass)invalidDraw=true;
    }
    void reset() { indexedDraws=otherDraws=0;submittedIndices=0;invalidDraw=false; }
};
}
bool SIDE(const char* path,int reps,Out&o,std::string&why){
 std::ifstream f(path);std::stringstream ss;ss<<f.rdbuf();EffectDef d;std::vector<std::string> er;
 try{if(!parseEffect(Json::parse(ss.str()),path,d,er)){why=er.empty()?"?":er[0];return false;}}catch(std::exception&e){why=e.what();return false;}
 for(int r=0;r<reps;++r){BatchRecordingDevice dev;dev.inPass=true;ParticleSystem s;s.init(&dev);s.setTextureLoader([](const std::string&,FxTexture&t){t.tex.id=1000;return true;});s.setQuality(FxQuality::High);s.resetDeterministicSeed(7);int id=s.define("a",d);s.setWind({1,0,0});
 double t=0;for(int i=0;i<240;++i){if(i%60==0)for(int k=0;k<8;++k)s.play(id,{float(k),0,0},{0,1,0},1,{1,1,1,1});
  s.update(1/60.f);render::Camera cam;SpectraFxView v;float3 eye{3.5f,4,12};float3 f=render::normalize(float3{3.5f,1,0}-eye);v.eye=eye;v.forward=f;v.right=render::normalize(render::cross(f,{0,1,0}));v.up=render::cross(v.right,f);
   render::mat4 view;float3 rr=v.right,uu=v.up;for(int c=0;c<3;++c){float a[3]={rr.x,rr.y,rr.z},b[3]={uu.x,uu.y,uu.z},d0[3]={f.x,f.y,f.z};view.at(0,c)=a[c];view.at(1,c)=b[c];view.at(2,c)=-d0[c];}
   view.at(0,3)=-render::dot(rr,eye);view.at(1,3)=-render::dot(uu,eye);view.at(2,3)=render::dot(f,eye);render::mat4 pr;pr=render::mat4{};pr.at(0,0)=1;pr.at(1,1)=1.7f;pr.at(2,2)=-1;pr.at(2,3)=-.1f;pr.at(3,2)=-1;pr.at(3,3)=0;
   v.viewProj=pr*view;v.projectionYScale=1.7f;v.width=1280;v.height=720;auto t0=std::chrono::steady_clock::now();s.setView(v);s.render({});t+=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();o.count+=s.stats().particles;}
 if(r==0){std::vector<FxParticleInfo> info;s.snapshot(info);std::vector<float> row;for(auto&p:info){row.push_back(p.pos.x);row.push_back(p.pos.y);row.push_back(p.rotation);row.push_back(p.size);}o.rows.push_back(row);}
 if(r==0||t<o.seconds)o.seconds=t;}
 o.count/=reps;return true;}
