// Real Metal RHI acceptance of the HDR diffuse replacement contract.
// Synthetic MRT isolates composite arithmetic from scene/geometry sampling.
// No production shader changes or mock readback.
#pragma once
#include "engine/render/LumaWeaveHybridAoComposite.h"
#include <algorithm>
#include <array>
#include <limits>
#include <chrono>
#include <cmath>
#include <cstring>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

namespace aiverse::tests {
inline void verifyMetalAoComposite(gfx::Device& d) {
 using namespace render::hybrid;
 constexpr int W=12,H=2,N=W*H;
 auto require=[&](bool ok,const std::string& what){
  if(!ok)throw std::runtime_error("Hybrid AO HDR acceptance: "+what+"; "+d.lastError());
 };
 require(d.info().backend==gfx::Backend::Metal&&d.supportsOffscreenFrames(),"Metal offscreen device");
 auto texture=[&](gfx::PixelFormat f,bool storage=false){
  gfx::TextureDesc t{};t.width=W;t.height=H;t.format=f;t.renderTarget=true;
  t.storage=storage;t.filter=gfx::Filter::Nearest;t.label="Hybrid AO HDR contract";
  auto h=d.createTexture(t);require(h.valid(),"texture creation");return h;
 };
 auto buffer=[&](gfx::BufferType type,const void* bytes,size_t size){
  gfx::BufferDesc b{};b.type=type;b.data=bytes;b.size=size;b.label="Hybrid AO HDR contract";
  auto h=d.createBuffer(b);require(h.valid(),"buffer creation");return h;
 };
 auto scene=texture(gfx::PixelFormat::RGBA16F),surface=texture(gfx::PixelFormat::RGBA16F);
 auto lobe=texture(gfx::PixelFormat::RGBA16F),depth=texture(gfx::PixelFormat::Depth);
 auto reference=texture(gfx::PixelFormat::RGBA16F),output=texture(gfx::PixelFormat::RGBA16F,true);
 const char* msl=R"S(#include <metal_stdlib>
using namespace metal;
struct In { float2 p [[attribute(0)]]; };
vertex float4 vs_main(In v [[stage_in]]) { return float4(v.p,0.5f,1.0f); }
struct Out {
 float4 hdr [[color(0)]];
 float4 surface [[color(1)]];
 float4 lobe [[color(2)]];
 float depth [[depth(any)]];
};
fragment Out fs_main(float4 p [[position]]) {
 uint x=uint(p.x);
 float oldAo=x==5u?0.25f:x==10u?0.5f:1.0f;
 float3 diffuse=x==8u?float3(0.0f):float3(4.0f,2.0f,1.0f);
 Out o;
 o.hdr=float4(float3(4.0f,3.0f,2.0f)+diffuse*oldAo,0.75f);
 o.surface=float4(0.0f,0.0f,x==7u?0.0f:0.5f,0.0f);
 o.lobe=float4(diffuse,x==1u?-1.0f:oldAo);
 o.depth=x==3u?1.0f:0.5f;
 return o;
}
)S";
 gfx::ShaderDesc sd{};sd.msl=msl;sd.linearTarget=true;sd.label="Hybrid AO reference MRT";
 const auto shader=d.createShader(sd);require(shader.valid(),"reference shader");
 gfx::PipelineDesc pd{};pd.shader=shader;pd.attrs[0]={0,gfx::VertexFormat::Float2,0};
 pd.attrCount=1;pd.stride=8;pd.indexType=gfx::IndexType::None;pd.cull=gfx::CullMode::None;
 pd.depthTest=false;pd.depthWrite=true;pd.colorAttachmentCount=3;
 pd.colorFormat=pd.additionalColorFormats[0]=pd.additionalColorFormats[1]=gfx::PixelFormat::RGBA16F;
 const auto raster=d.createPipeline(pd);require(raster.valid(),"reference MRT pipeline");
 const float vertices[]={-1,-1,3,-1,-1,3};
 const auto vb=buffer(gfx::BufferType::Vertex,vertices,sizeof vertices);
 std::array<HybridAoWeightedResult,N> records{};
 std::array<HybridAoHistoryPixel,N> history{};
 for(int i=0;i<N;++i){
  const int x=i%W;auto& a=records[i].visibility;
  a[0]=x==5?.75f:x==11?0.f:.25f;
  a[1]=x==2?0.f:x==6?.5f:1.f;
  a[2]=a[0]*a[1];a[3]=a[2]+1.f-a[1];
  if(x==9){a[2]=.75f;a[3]=.25f;} // invalid evidence interval
  history[i].ao=records[i];
  history[i].positionAge[0]=7.f; // deliberately not an AO record
 }
 const auto ao=buffer(gfx::BufferType::Storage,records.data(),sizeof records);
 const auto temporal=buffer(gfx::BufferType::Storage,history.data(),sizeof history);
 const auto composite=createHybridAoComposite(d);require(composite.valid(),"production composite");
 struct Frame {
  gfx::Device& d;bool active{};
  explicit Frame(gfx::Device& dev):d(dev),active(d.beginOffscreenFrame()){}
  ~Frame(){if(active)d.endFrame();}
  void end(){if(active){d.endFrame();active=false;}}
 };
 // Callback owns its mailbox, even on an exception before GPU completion.
 struct Read {std::string name;bool corrected{},ready{};gfx::TextureReadbackResult image;};
 std::vector<std::shared_ptr<Read>> reads;
 auto read=[&](gfx::TextureHandle t,const char* name,bool corrected){
  auto r=std::make_shared<Read>();r->name=name;r->corrected=corrected;reads.push_back(r);
  require(d.readTextureAsync(t,{},[r](gfx::TextureReadbackResult image){
   r->image=std::move(image);r->ready=true;
  }),std::string("native half-float readback ")+name);
 };
 Frame frame(d);require(frame.active,"begin reference frame");
 const uint64_t fence=d.gpuSubmissionFence();require(fence>0,"submission fence");
 gfx::RenderTargetPassDesc mrt{};mrt.colorCount=3;mrt.colors[0].texture=scene;
 mrt.colors[1].texture=surface;mrt.colors[2].texture=lobe;mrt.depth.texture=depth;
 auto draw=[&]{
  require(d.beginRenderTargets(mrt),"reference MRT pass");
  d.setViewport({0,0,W,H});d.setPipeline(raster);d.setVertexBuffer(vb);d.draw(3);d.endPass();
 };
 draw();read(scene,"original",false);
 // A different original surface must reject every otherwise eligible pixel.
 gfx::RenderTargetPassDesc mismatch{};mismatch.colorCount=1;mismatch.colors[0].texture=reference;
 mismatch.colors[0].clearColor[2]=1.f;
 require(d.beginRenderTargets(mismatch),"mismatching reference surface");d.endPass();
 HybridAoCompositeInput in{};in.indirectDiffuse=lobe;in.output=output;
 in.sceneToken=1;in.workBudget=4*N;in.width=W;in.height=H;in.exactLobe=true;in.darkenOnly=true;
 HybridAoCompositeUniforms u{};
 for(unsigned i=0;i<16;++i)u.inverseViewProjection[i]=i%5==0?1.f:0.f;
 u.extent[0]=u.extent[2]=W;u.extent[1]=u.extent[3]=H;
 u.flags[1]=d.info().clipDepthZeroToOne?1u:0u;u.flags[2]=1;u.depthSettings[0]=1;
 u.settings[0]=in.strength;u.settings[1]=in.worldPlaneTolerance;
 u.settings[2]=in.worldDistanceTolerance;u.settings[3]=in.normalThreshold;
 auto alias=in;alias.output=scene;
 require(!dispatchHybridAoComposite(d,composite,scene,depth,surface,{ao,sizeof records},alias,u),"output alias must fail");
 auto dispatch=[&](HybridLightingBuffer values,const char* name,bool corrected){
  require(dispatchHybridAoComposite(d,composite,scene,depth,surface,values,in,u),name);
  read(output,name,corrected);
 };
 dispatch({ao,sizeof records},"corrected",true);
 read(scene,"source unchanged",false);
 in.strength=u.settings[0]=0.f;
 dispatch({ao,sizeof records},"zero strength",false);
 in.strength=u.settings[0]=1.f;
 in.referenceSurface=reference;u.depthSettings[1]=1.f;
 dispatch({ao,sizeof records},"replay mismatch",false);
 in.referenceSurface={};u.depthSettings[1]=0.f;
 u.flags[3]=1;
 dispatch({temporal,sizeof history},"history layout",true);
 require(d.copyColor(output,scene),"exact HDR copy");
 read(scene,"copied HDR",true);
 draw();read(scene,"MRT reopened",false);
 frame.end();
 require(d.waitForSubmittedGpuWork()&&d.gpuHealthy()&&d.gpuCompletedFence()>=fence,"GPU completion");
 for(unsigned attempt=0;attempt<120;++attempt){
  bool complete=true;for(const auto& r:reads)complete&=r->ready;
  if(complete)break;
  Frame pump(d);require(pump.active,"readback delivery frame");pump.end();
  std::this_thread::sleep_for(std::chrono::milliseconds(1));
 }
 // Decode the raw IEEE binary16 values, never convert through display RGBA8.
 auto half=[](const uint8_t* p){
  uint16_t bits{};std::memcpy(&bits,p,sizeof bits);
  const unsigned exponent=(bits>>10)&31u,mantissa=bits&1023u;
  if(exponent==31u)return std::numeric_limits<float>::quiet_NaN();
  const float value=exponent?std::ldexp(1.f+float(mantissa)/1024.f,int(exponent)-15):
                            std::ldexp(float(mantissa),-24);
  return bits&0x8000u?-value:value;
 };
 unsigned checked=0;float maxError=0;
 for(const auto& r:reads){
  require(r->ready&&r->image.success()&&r->image.format==gfx::PixelFormat::RGBA16F&&
          r->image.width==W&&r->image.height==H&&r->image.pixels.size()==N*8u,
          "raw HDR image "+r->name);
  for(int i=0;i<N;++i){
   const int x=i%W;float oldAo=x==5?.25f:x==10?.5f:1.f;
   float targetAo=oldAo;
   if(r->corrected){
    if(x==0||x==4||x==10)targetAo=.25f;
    if(x==6)targetAo=.625f;
    if(x==11)targetAo=0.f;
   }
   const float k=x==8?0.f:targetAo;
   const float expected[]={4.f+4.f*k,3.f+2.f*k,2.f+k,.75f};
   for(unsigned c=0;c<4;++c){
    const float actual=half(r->image.pixels.data()+i*8+c*2);
    const float err=std::abs(actual-expected[c]);
    require(std::isfinite(actual)&&err<=.002f,r->name+" pixel="+std::to_string(i)+
       " channel="+std::to_string(c)+" expected="+std::to_string(expected[c])+" actual="+std::to_string(actual));
    maxError=std::max(maxError,err);++checked;
   }
  }
 }
 require(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"safe retirement");
 d.destroyCompute(composite);d.destroyPipeline(raster);d.destroyShader(shader);
 for(auto b:{vb,ao,temporal})d.destroyBuffer(b);
 for(auto t:{scene,surface,lobe,depth,reference,output})d.destroyTexture(t);
 std::cout<<"[hybrid-ao-metal-hdr] "<<reads.size()<<" images "<<checked
          <<" channels max_error="<<maxError<<" direct/indirect and refusal PASS\n";
}
}
