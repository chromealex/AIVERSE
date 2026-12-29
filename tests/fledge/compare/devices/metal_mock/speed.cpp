#include "engine/gfx/Gfx.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>
using namespace nemi::gfx;
extern long nRetain,nRelease,nPush,nSend;
static double now(){return std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now().time_since_epoch()).count();}
int main(){
  auto dev=createMetalDevice(nullptr); Device& g=*dev;
  TextureDesc td; td.width=td.height=16; td.renderTarget=true; auto color=g.createTexture(td); td.format=PixelFormat::Depth; auto depth=g.createTexture(td);
  td={}; td.width=td.height=16; TextureHandle t[4]; for(auto&x:t)x=g.createTexture(td);
  std::vector<uint32_t> z(4096); auto vb=g.createBuffer({BufferType::Vertex,Usage::Immutable,16384,z.data()}),ib=g.createBuffer({BufferType::Index,Usage::Immutable,16384,z.data()}),dyn=g.createBuffer({BufferType::Vertex,Usage::Dynamic,16384,z.data()});
  ShaderDesc sd; sd.msl="vs_main fs_main"; PipelineDesc p; p.shader=g.createShader(sd); p.attrCount=1; p.stride=12; p.indexType=IndexType::UInt32; PipelineHandle pp[2]={g.createPipeline(p),g.createPipeline(p)};
  float u[64]={}; PassDesc pass; pass.colorTarget=color; pass.depthTarget=depth;
  auto run=[&](const char*name,int per,auto fn){ double best=1e30; long r=0,q=0,s=0; for(int k=0;k<40;++k){ g.beginOffscreenFrame(); g.beginPass(pass); g.setPipeline(pp[0]); g.setVertexBuffer(vb); g.setIndexBuffer(ib); long a=nRetain,b=nPush,c=nSend; double x=now(); for(int i=0;i<per;++i)fn(i); (void)g.lastError(); double y=now(); r=nRetain-a;q=nPush-b;s=nSend-c; g.endPass(); g.endFrame(); best=std::min(best,(y-x)/per);} printf("%-34s %7.1f ns  retains %.2f pools %.2f messages %.2f\n",name,best,double(r)/per,double(q)/per,double(s)/per); };
  run("draw",2000,[&](int){g.drawIndexed(3);});
  run("uniforms 256 + draw",2000,[&](int i){u[0]=float(i);g.setUniforms(0,u,256);g.drawIndexed(3);});
  run("pipeline, 2 textures, uniforms, draw",2000,[&](int i){u[0]=float(i);g.setPipeline(pp[i&1]);g.setTexture(0,t[i&3]);g.setTexture(1,t[(i+1)&3]);g.setUniforms(0,u,256);g.setUniforms(1,u,64);g.drawIndexed(3);});
  run("drawIndexedChecked",2000,[&](int){g.drawIndexedChecked(3,0,0,1,true);});
  run("updateBuffer 64",2000,[&](int i){g.updateBuffer(dyn,u,64,(i%200)*64);});
  run("setViewport",2000,[&](int i){g.setViewport({i&1,0,8,8});});
  double b=now(); for(int i=0;i<2000;++i){g.beginOffscreenFrame();g.endFrame();} printf("empty frame %.1f ns\n",(now()-b)/2000);
  g.beginOffscreenFrame(); b=now(); for(int i=0;i<2000;++i){g.beginPass(pass);g.endPass();} printf("empty pass %.1f ns\n",(now()-b)/2000); g.endFrame();
}
