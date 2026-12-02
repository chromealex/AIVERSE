// Native EGL acceptance through production GLDevice and software AO owners.
// 77: no native ES3.1 context. A supported context failing compute is FAIL.
#include "engine/render/LumaWeaveHybridAoGpuGeometryOwner.h"
#include "engine/render/LumaWeaveHybridAoRegionalOwner.h"
#include "engine/render/LumaWeaveHybridAoWeighted.h"
#include "engine/render/LumaWeaveHybridAoReceivers.h"
#include "engine/render/LumaWeaveHybridAoTemporal.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <array>
#include <cmath>
#include <cstring>
#include <iostream>
#include <stdexcept>

using namespace aiverse;
using namespace aiverse::render::hybrid;
namespace {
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
  const EGLint sa[]={EGL_WIDTH,16,EGL_HEIGHT,16,EGL_NONE};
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
HybridLightingBuffer buffer(gfx::Device& d,size_t bytes,const void* data=nullptr,gfx::BufferType type=gfx::BufferType::Storage){
 gfx::BufferDesc b{};b.size=bytes;b.data=data;b.type=type;
 auto h=d.createBuffer(b);require(h.valid(),"buffer allocation",&d);return {h,bytes};
}
void finish(gfx::Device& d){
 d.endFrame();require(d.waitForSubmittedGpuWork()&&d.gpuHealthy(),"GPU completion",&d);
}
void certificate(HybridAoGpuGeometrySnapshot& v,gfx::Device& d,uint64_t token,uint64_t revision){
 v.submissionFence=d.gpuSubmissionFence();v.certificate.sceneToken=token;v.certificate.geometryRevision=revision;
 v.certificate.snapshotCertified=v.certificate.opaqueTwoSided=v.certificate.completeCoverage=v.certificate.numericsCertified=true;
 for(auto& s:v.sources)s.submissionFence=v.submissionFence;
 for(auto& c:v.chunks)for(auto& s:c.sources)s.submissionFence=v.submissionFence;
}
struct alignas(16) Ray {float originMax[4],directionEpsilon[4];};
static_assert(sizeof(Ray)==32);
const Ray rays[]={{{0,0,0,4},{0,0,1,.01f}},{{3,0,0,4},{0,0,1,.01f}},{{-1,-1,0,4},{0,0,1,.01f}}};
std::array<HybridAoEvidence,3> read(gfx::Device& d,HybridLightingBuffer evidence){
 std::array<HybridAoEvidence,3> e{};
 require(d.readBuffer(evidence.handle,e.data(),sizeof e),"evidence readback",&d);return e;
}
void encode(gfx::Device& d,gfx::ComputeHandle trace,const HybridAoSoftwareScene& s,
 HybridLightingBuffer rb,HybridLightingBuffer ev){
 require(dispatchHybridAoSoftwareTrace(d,trace,s,rb,ev,3,0,.01f,3*s.visitWork()*s.maxVisits),"software trace dispatch",&d);
}
void binaryCheck(const std::array<HybridAoEvidence,3>& e,float distance){
 require(e[0].validity[0]==1&&e[0].validity[1]==1&&std::abs(e[0].distance[0]-distance)<1e-4f,"certified binary hit");
 require(e[1].validity[0]==1&&e[1].validity[1]==0,"certified miss");
 require(e[2].validity[0]==0,"edge remains unknown");
}
void regional(gfx::Device& d,HybridAoGpuIndexedSource source,HybridLightingBuffer rb,
 HybridLightingBuffer ev,bool instanced,bool transmission){
 HybridAoRegionalOwner owner;
 HybridAoGpuGeometrySnapshot v{};v.sourceId=2;v.arenaTriangles=16;v.arenaNodes=32;
 v.ordering=HybridAoGpuOrdering::Morton;v.certificate.alphaCutoutCertified=true;
 v.certificate.transmissionCertified=transmission;
 auto atlas=std::make_shared<HybridAoAlphaAtlas>();atlas->revision=1;atlas->certified=true;
 atlas->texels={0,65535};v.alphaAtlas=atlas;
 source.indexCount=3;source.alpha.enabled=source.alpha.certified=true;
 source.alpha.width=source.alpha.height=1;
 source.alpha.offset=transmission?1u:0u;source.alpha.cutoff=transmission?0.f:.5f;
 source.alpha.flags=transmission?kHybridAoAlphaFractional:0u;source.alpha.factor=transmission?.25f:1.f;
 v.chunks={{10,1,1,1,{source},1}};
 if(instanced){
  v.arenaInstances=4;v.instances.resize(2);
  for(unsigned i=0;i<2;++i){v.instances[i].id=i+1;v.instances[i].geometryId=10;v.instances[i].world[14]=float(i);}
 }else{
  source.world[14]=1;source.alpha.offset=1;source.alpha.factor=transmission?.5f:1.f;
  v.chunks.push_back({20,1,2,1,{source},1});
 }
 auto trace=createHybridAoSoftwareTrace(d,instanced,true,transmission);
 require(trace.valid(),"regional trace compile",&d);
 d.beginFrame(16,16);certificate(v,d,1,1);
 auto scene=owner.publish(d,v,1,1u<<20,1u<<20);
 require(scene.has_value(),"regional publication",&d);encode(d,trace,*scene,rb,ev);
 finish(d);auto e=read(d,ev);
 if(transmission){
  const float expected=instanced?.5625f:.375f;
  require(e[0].validity[0]==1&&e[0].validity[1]==2&&std::abs(e[0].distance[3]-expected)<.001f,"layered scalar throughput");
  require(e[1].validity[0]==1&&e[1].validity[1]==2&&e[1].distance[0]>.999f,"fractional clear ray");
  require(e[2].validity[0]==0,"fractional edge unknown");
 }else binaryCheck(e,2);
 owner.shutdownAfterGpuIdle();d.destroyCompute(trace);
 std::cout<<"GLES regional "<<(instanced?"instanced ":"")<<(transmission?"transmission":"cutout")<<" PASS\n";
}
}
int main(){
 Context context;if(!context.init()){std::cout<<"SKIP EGL unavailable\n";return 77;}
 GLint major=0,minor=0;glGetIntegerv(GL_MAJOR_VERSION,&major);glGetIntegerv(GL_MINOR_VERSION,&minor);
 if(major<3||(major==3&&minor<1)){std::cout<<"SKIP ES 3.1 unavailable\n";return 77;}
 try{
  auto dev=gfx::createGLDevice(gfx::Backend::GLES3);require(bool(dev),"create GLDevice");
  auto& d=*dev;require(d.supportsCompute()&&d.supportsGlesComputeResources(4,2),"ES3.1 baseline capability",&d);
  std::cout<<d.info().name<<'\n';
  // Nine disjoint triangles force nontrivial Morton sorting and two leaves.
  std::array<float,9*3*15> vertices{};std::array<uint32_t,9*3> indices{};
  for(unsigned tri=0;tri<9;++tri){
   const float xy[3][2]={{-1,-1},{1,-1},{0,1}};
   for(unsigned k=0;k<3;++k){
    const unsigned i=3*tri+k;vertices[15*i]=xy[k][0]+5.f*tri;vertices[15*i+1]=xy[k][1];vertices[15*i+2]=1;
    vertices[15*i+6]=vertices[15*i+7]=.5f;indices[i]=i;
   }
  }
  auto vb=buffer(d,sizeof vertices,vertices.data(),gfx::BufferType::Vertex);
  auto ib=buffer(d,sizeof indices,indices.data(),gfx::BufferType::Index);
  auto rb=buffer(d,sizeof rays,rays),ev=buffer(d,3*sizeof(HybridAoEvidence));
  HybridAoGpuIndexedSource src{};src.vertices=vb;src.indices=ib;src.vertexCount=27;src.indexCount=27;src.storageBindable=true;
  HybridAoGpuGeometrySnapshot v{};v.sourceId=1;v.sources={src};v.topologyRevision=1;v.ordering=HybridAoGpuOrdering::Morton;
  HybridAoGpuGeometryOwner owner;
  auto trace=createHybridAoSoftwareTrace(d);require(trace.valid(),"opaque trace compile",&d);
  auto receiver=createHybridAoReceivers(d),raygen=createHybridAoRays(d),weighted=createHybridAoWeighted(d),quality=createHybridAoGpuQuality(d);
  for(auto p:{receiver,raygen,weighted,quality})require(p.valid(),"AO compute kernel compilation",&d);
  if(d.supportsGlesComputeResources(5,0)){
   auto temporal=createHybridAoTemporal(d);require(temporal.valid(),"temporal kernel compilation",&d);d.destroyCompute(temporal);
  }
  std::vector<uint8_t> async;
  d.beginFrame(16,16);certificate(v,d,1,1);
  auto first=owner.publish(d,v,1,1u<<20,1u<<20);require(first.has_value(),"Morton BLAS publication",&d);
  encode(d,trace,*first,rb,ev);
  bool delivered=false;
  require(d.readBufferAsync(ev.handle,size_t(ev.bytes),[&](std::vector<uint8_t> bytes){async=std::move(bytes);delivered=true;}),"async evidence admission",&d);
  require(!delivered,"callback not synchronous");
  finish(d);binaryCheck(read(d,ev),1);
  d.beginFrame(16,16);require(delivered&&async.size()==ev.bytes,"fenced async evidence delivered");
  std::array<HybridAoEvidence,3> asyncEvidence{};std::memcpy(asyncEvidence.data(),async.data(),async.size());binaryCheck(asyncEvidence,1);
  v.sources[0].world[14]=.5f;certificate(v,d,2,2);
  auto second=owner.publish(d,v,2,1u<<20,1u<<20);
  require(second&&owner.stats().operation==HybridAoGpuBuildOperation::MortonRefit,"completed BLAS refit",&d);
  encode(d,trace,*second,rb,ev);finish(d);binaryCheck(read(d,ev),1.5f);
  owner.shutdownAfterGpuIdle();
  for(auto p:{trace,receiver,raygen,weighted,quality})d.destroyCompute(p);
  std::cout<<"GLES opaque Morton/refit + async evidence PASS\n";
  if(d.supportsGlesComputeResources(6,2)){
   regional(d,src,rb,ev,false,false);regional(d,src,rb,ev,false,true);
  }else std::cout<<"OPTIONAL SKIP regional alpha (SSBO limits)\n";
  if(d.supportsGlesComputeResources(7,2))regional(d,src,rb,ev,true,true);
  else std::cout<<"OPTIONAL SKIP instanced alpha (SSBO limits)\n";
  for(auto b:{vb,ib,rb,ev})d.destroyBuffer(b.handle);
  require(d.gpuHealthy(),"device health");
  std::cout<<"GLES LumaWeave compute acceptance PASS\n";return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
}
