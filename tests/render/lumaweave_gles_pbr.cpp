// Native EGL production RHI acceptance of the same-pass HDR AO sideband,
// checked imageStore, exact HDR blit, and opt-in AO-only host lifecycle.
// No replacement/mock renderer; the synthetic MRT draw isolates the ABI.
#include "engine/render/LumaHost.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::render;
using namespace aiverse::render::hybrid;
namespace {
constexpr int W=8,H=2,N=W*H;
void require(bool ok,const char* why,const gfx::Device* d=nullptr){
 if(!ok)throw std::runtime_error(std::string(why)+(d?": "+d->lastError():""));
}
struct Context {
 EGLDisplay display=EGL_NO_DISPLAY;
 EGLSurface surface=EGL_NO_SURFACE;
 EGLContext context=EGL_NO_CONTEXT;
 bool init(){
  display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
  if(display==EGL_NO_DISPLAY||!eglInitialize(display,nullptr,nullptr)||!eglBindAPI(EGL_OPENGL_ES_API))return false;
  const EGLint ca[]={EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,0x40,EGL_NONE};
  EGLConfig config=nullptr;EGLint count=0;
  if(!eglChooseConfig(display,ca,&config,1,&count)||count<1)return false;
  const EGLint sa[]={EGL_WIDTH,W,EGL_HEIGHT,H,EGL_NONE};
  surface=eglCreatePbufferSurface(display,config,sa);
  const EGLint attrs[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
  context=eglCreateContext(display,config,EGL_NO_CONTEXT,attrs);
  return surface!=EGL_NO_SURFACE&&context!=EGL_NO_CONTEXT&&eglMakeCurrent(display,surface,surface,context);
 }
 ~Context(){
  if(display==EGL_NO_DISPLAY)return;
  eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
  if(context!=EGL_NO_CONTEXT)eglDestroyContext(display,context);
  if(surface!=EGL_NO_SURFACE)eglDestroySurface(display,surface);
  eglTerminate(display);
 }
};
gfx::TextureHandle texture(gfx::Device& d,gfx::PixelFormat f,bool storage=false){
 gfx::TextureDesc t{};t.width=W;t.height=H;t.format=f;t.renderTarget=true;t.storage=storage;t.filter=gfx::Filter::Nearest;
 auto h=d.createTexture(t);require(h.valid(),"texture allocation",&d);return h;
}
gfx::BufferHandle buffer(gfx::Device& d,gfx::BufferType type,const void* data,size_t bytes){
 gfx::BufferDesc b{};b.type=type;b.data=data;b.size=bytes;
 auto h=d.createBuffer(b);require(h.valid(),"buffer allocation",&d);return h;
}
struct Downstream final : PostProcess {
 bool active()const override{return true;}
 bool linearScene()const override{return true;}
 gfx::PassDesc scenePass(const gfx::PassDesc& out,int,int)override{return out;}
 void resolve(gfx::Device&,const gfx::PassDesc&,const PostFrame&)override{}
};
constexpr char vs[]=R"S(
layout(location=0) in vec2 aPos;
void main(){gl_Position=vec4(aPos,0.0,1.0);}
)S";
constexpr char fs[]=R"S(
layout(location=0) out vec4 hdr;
layout(location=1) out vec4 surface;
layout(location=2) out vec4 lobe;
void main(){
 int x=int(gl_FragCoord.x);
 hdr=vec4(8.0,4.0,2.0,0.75);surface=vec4(0.0,0.0,0.5,0.0);
 lobe=vec4(4.0,2.0,1.0,1.0);
 if(x==1)lobe.a=-1.0;
 if(x==5)lobe.a=0.25;
 if(x==7)surface.z=0.0;
 gl_FragDepth=x==3?1.0:0.5;
}
)S";
void readExpected(gfx::Device& d,gfx::TextureHandle target,bool corrected){
 gfx::PassDesc p{};p.colorTarget=target;p.clearColorEnabled=p.clearDepthEnabled=false;
 d.beginPass(p);
 std::array<float,N*4> pixels{};
 glReadPixels(0,0,W,H,GL_RGBA,GL_FLOAT,pixels.data());
 const bool read=glGetError()==GL_NO_ERROR;d.endPass();require(read,"HDR float readback",&d);
 for(int i=0;i<N;++i){
  const int x=i%W;
  const float expected=corrected?(x==0||x==4?5.f:x==6?6.5f:8.f):8.f;
  const float v[]={expected,expected*.5f,expected*.25f,.75f};
  for(unsigned k=0;k<4;++k)require(std::abs(pixels[i*4+k]-v[k])<.002f,"HDR RGB/alpha parity");
 }
}
}
int main(){
 Context context;if(!context.init()){std::cout<<"SKIP EGL unavailable\n";return 77;}
 GLint major=0,minor=0;glGetIntegerv(GL_MAJOR_VERSION,&major);glGetIntegerv(GL_MINOR_VERSION,&minor);
 try{
  auto dev=gfx::createGLDevice(gfx::Backend::GLES3);require(bool(dev),"create GLDevice");
  auto& d=*dev;
  if(major<3||(major==3&&minor<1)){
   require(!d.supportsCompute()&&!hybridAoCompositeBackend(d),"ES3.0 must not advertise AO compute");
   std::cout<<"SKIP ES 3.1 unavailable\n";return 77;
  }
  if(!hybridAoCompositeBackend(d)){
   require(!createHybridAoComposite(d).valid(),"unsupported HDR must not create composite",&d);
   std::cout<<"SKIP GLES HDR/compute capability unavailable\n";return 77;
  }
  require(!d.supportsExactDepthReplay(),"GLES exact replay remains unadvertised");
  Downstream downstream;LightSystem legacy;LumaHost host;
  require(host.enableMobileSoftwareAoOnly(d,downstream,legacy)&&host.mobileAoAvailable()&&
   !host.enabled&&host.pipeline->softwareAoOnly()&&!host.pipeline->ready(),"AO-only host preserves legacy ownership",&d);
  auto scene=texture(d,gfx::PixelFormat::RGBA16F),surface=texture(d,gfx::PixelFormat::RGBA16F);
  auto lobe=texture(d,gfx::PixelFormat::RGBA16F),depth=texture(d,gfx::PixelFormat::Depth);
  auto output=texture(d,gfx::PixelFormat::RGBA16F,true);
  gfx::TextureDesc invalid{};invalid.width=W;invalid.height=H;invalid.format=gfx::PixelFormat::RGBA16F;
  invalid.storage=true;invalid.renderTarget=true;invalid.mipLevels=2;
  require(!d.createTexture(invalid).valid(),"storage image descriptor rejected");
  gfx::ShaderDesc sd{};sd.glslVertex=vs;sd.glslFragment=fs;sd.linearTarget=true;sd.label="GLES AO MRT acceptance";
  auto shader=d.createShader(sd);require(shader.valid(),"MRT shader",&d);
  gfx::PipelineDesc pd{};pd.shader=shader;pd.attrs[0]={0,gfx::VertexFormat::Float2,0};pd.attrCount=1;pd.stride=8;
  pd.indexType=gfx::IndexType::None;pd.cull=gfx::CullMode::None;pd.colorAttachmentCount=3;
  pd.colorFormat=pd.additionalColorFormats[0]=pd.additionalColorFormats[1]=gfx::PixelFormat::RGBA16F;
  auto raster=d.createPipeline(pd);require(raster.valid(),"MRT pipeline",&d);
  const float vertices[]={-1,-1,3,-1,-1,3};
  auto vb=buffer(d,gfx::BufferType::Vertex,vertices,sizeof vertices);
  std::array<HybridAoWeightedResult,N> records{};
  for(int i=0;i<N;++i){
   const int x=i%W;auto& a=records[i].visibility;
   a[0]=x==5?.75f:.25f;a[1]=x==2?0.f:x==6?.5f:1.f;a[2]=a[0]*a[1];a[3]=a[2]+1.f-a[1];
  }
  auto ao=buffer(d,gfx::BufferType::Storage,records.data(),sizeof records);
  auto composite=createHybridAoComposite(d);require(composite.valid(),"composite shader",&d);
  d.beginFrame(W,H);
  host.pipeline->beginView(1);
  HybridAoViewRequest request{};request.width=W;request.height=H;request.samples=1;
  request.memoryBudget=1u<<20;request.workBudget=1u<<20;request.certifiedMaterialRecords=request.completeCoverage=true;
  HybridAoPbrSettings settings{};settings.targetBudget=1u<<20;settings.workBudget=1u<<20;
  require(host.configureMobileRendererGpuAoPbr(request,settings,1u<<20,1u<<20)&&
   !host.pipeline->wantsRayTracingScene(),"AO-only deferred admission does not enable native RT");
  host.pipeline->cancelHybridNativeAo();
  gfx::RenderTargetPassDesc mrt{};mrt.colorCount=3;mrt.colors[0].texture=scene;
  mrt.colors[1].texture=surface;mrt.colors[2].texture=lobe;mrt.depth.texture=depth;
  require(d.beginRenderTargets(mrt),"same-pass HDR/surface/diffuse MRT",&d);
  d.setPipeline(raster);d.setVertexBuffer(vb);d.draw(3);d.endPass();
  readExpected(d,scene,false);
  HybridAoCompositeInput input{};input.indirectDiffuse=lobe;input.output=output;input.exactLobe=true;input.darkenOnly=true;
  input.sceneToken=1;input.workBudget=4*N;input.width=W;input.height=H;
  HybridAoCompositeUniforms u{};for(unsigned i=0;i<16;++i)u.inverseViewProjection[i]=i%5==0?1.f:0.f;
  u.extent[0]=u.extent[2]=W;u.extent[1]=u.extent[3]=H;
  u.settings[0]=input.strength;u.settings[1]=input.worldPlaneTolerance;
  u.settings[2]=input.worldDistanceTolerance;u.settings[3]=input.normalThreshold;
  u.flags[2]=1;u.depthSettings[0]=1;
  auto alias=input;alias.output=scene;
  require(!dispatchHybridAoComposite(d,composite,scene,depth,surface,{ao,sizeof records},alias,u),"output alias refused");
  auto nonStorage=input;nonStorage.output=texture(d,gfx::PixelFormat::RGBA16F);
  require(!dispatchHybridAoComposite(d,composite,scene,depth,surface,{ao,sizeof records},nonStorage,u),"non-storage output refused");
  d.destroyTexture(nonStorage.output);
  require(d.beginCompute(composite),"image alias test begin",&d);
  require(d.bindComputeStorageTexture(0,output),"bind storage image",&d);
  for(unsigned i=0;i<5;++i)d.setComputeTexture(int(i),i==0?output:surface);
  d.setComputeBuffer(0,ao);d.setComputeUniforms(&u,sizeof u);
  require(!d.dispatchChecked(W,H),"native sampled/write image alias refused");d.endCompute();
  require(!d.copyColor(scene,scene),"HDR self-copy rejected");
  require(dispatchHybridAoComposite(d,composite,scene,depth,surface,{ao,sizeof records},input,u),"guided AO dispatch",&d);
  readExpected(d,output,true);readExpected(d,scene,false);
  require(d.copyColor(output,scene),"exact HDR copy",&d);
  readExpected(d,scene,true);
  // A later normal raster pass must work after compute and HDR copy.
  require(d.beginRenderTargets(mrt),"MRT reopen",&d);
  d.setPipeline(raster);d.setVertexBuffer(vb);d.draw(3);d.endPass();
  readExpected(d,scene,false);
  d.endFrame();require(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"GPU completion",&d);
  require(host.shutdown(d)&&!host.softwareAoOnlyEnabled&&!host.enabled,"AO-only host shutdown",&d);
  d.destroyCompute(composite);d.destroyPipeline(raster);d.destroyShader(shader);
  for(auto b:{vb,ao})d.destroyBuffer(b);
  for(auto t:{scene,surface,lobe,depth,output})d.destroyTexture(t);
  std::cout<<"GLES LumaWeave HDR/PBR MRT, composite, copy, reopen and host lifecycle PASS\n";return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
}
