// the same random work for both devices: a hash of all pictures and errors, then times
#include "engine/gfx/Gfx.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi::gfx; using C=std::chrono::steady_clock;
static uint64_t H=1469598103934665603ull; static void add(const void*p,size_t n){auto*b=(const uint8_t*)p;for(size_t i=0;i<n;++i){H^=b[i];H*=1099511628211ull;}}
struct V{float clip[4],color[4],uv[2];};
int main(){
 std::mt19937 r(5); auto U=[&](float a,float b){return a+(b-a)*(float)(r()/4294967296.0);}; auto N=[&](int n){return int(r()%n);};
 auto dev=createCpuDevice(); Device&d=*dev;
 ShaderHandle sh[2]; for(int i=0;i<2;++i){ShaderDesc s;s.cpu=i?CpuShader::ClipColorTexture:CpuShader::ClipColor;s.textureSlots=i;sh[i]=d.createShader(s);}
 auto pipe=[&](int tex,int blend,int cull,bool dt,bool dw,bool cw,int ix){PipelineDesc p;p.shader=sh[tex];p.stride=sizeof(V);p.attrCount=2+tex;p.attrs[0]={0,VertexFormat::Float4,0};p.attrs[1]={1,VertexFormat::Float4,16};p.attrs[2]={2,VertexFormat::Float2,32};
  p.blend=blend?BlendMode::Alpha:BlendMode::Opaque;p.cull=CullMode(cull);p.depthTest=dt;p.depthWrite=dw;p.colorWrite=cw;p.indexType=ix==0?IndexType::None:ix==1?IndexType::UInt16:IndexType::UInt32;return d.createPipeline(p);};
 auto see=[&](int w,int h,const std::vector<uint8_t>&c){add(&w,4);add(&h,4);add(c.data(),c.size());};
 for(int round=0;round<400;++round){
  int w=1+N(97),h=1+N(61); TextureDesc t;t.width=w;t.height=h;t.renderTarget=true;auto rt=d.createTexture(t);t.format=PixelFormat::Depth;auto z=d.createTexture(t);
  TextureDesc im;im.width=1+N(9);im.height=1+N(7);im.repeat=N(2);im.filter=N(2)?Filter::Linear:Filter::Nearest;std::vector<uint32_t> px(64);for(auto&x:px)x=r();im.data=px.data();auto tex=d.createTexture(im);
  if(im.width>1){uint32_t two[4]={(uint32_t)r(),(uint32_t)r(),(uint32_t)r(),(uint32_t)r()};d.updateTexture(tex,1,0,1,im.height>1?2:1,two,N(2)*8);}
  d.beginFrame(w,h);PassDesc p;for(float&c:p.clearColor)c=U(-.1f,1.1f);p.clearDepth=U(.3f,1);int where=N(3);if(where){p.colorTarget=rt;if(where==2)p.depthTarget=z;}p.clearColorEnabled=N(4)!=0;d.beginPass(p);
  for(int k=0;k<6;++k){
   int kind=N(4);std::vector<V> v(3*(1+N(6)));for(auto&x:v){float W=kind==0?1:U(kind==1?.1f:-.5f,2);if(kind==3){x.clip[0]=(N(9)-4)/4.f;x.clip[1]=(N(9)-4)/4.f;W=1;}else{x.clip[0]=U(-1.6f,1.6f)*W;x.clip[1]=U(-1.6f,1.6f)*W;}x.clip[2]=U(-1.1f,1.1f)*W;x.clip[3]=W;for(float&c:x.color)c=U(-.1f,1.1f);x.uv[0]=U(-2,2);x.uv[1]=U(-2,2);if(N(200)==0)x.clip[N(4)]=INFINITY;if(N(200)==0)x.uv[1]=NAN;}
   auto vb=d.createBuffer({BufferType::Vertex,Usage::Dynamic,v.size()*sizeof(V),v.data()});if(N(3)==0)d.updateBuffer(vb,v.data(),sizeof(V),sizeof(V)*v.size()-20*N(2));
   int ix=N(3);std::vector<uint8_t> ids;int n=(int)v.size();for(int i=0;i<n;++i){uint32_t q=N(n+(N(30)==0));ids.insert(ids.end(),(uint8_t*)&q,(uint8_t*)&q+(ix==1?2:4));}
   auto ib=d.createBuffer({BufferType::Index,Usage::Immutable,ids.size(),ids.data()});
   int te=N(2);auto pi=pipe(te,N(2),N(3),N(2),N(2),N(5)!=0,ix);d.setPipeline(pi);d.setVertexBuffer(vb,N(9)==0?4:0);d.setIndexBuffer(ib,0);d.setTexture(0,tex);
   if(N(3)==0)d.setScissor({N(w)-3,N(h)-2,N(w+5),1+N(h)});if(N(4)==0)d.setViewport({N(20)-10,N(9)-4,w+N(9)-4,h});
   if(ix)d.drawIndexed(n-N(2)*(N(5)==0),0,N(9)==0?1:0);else d.draw(n,N(20)==0);
   d.destroyBuffer(vb);d.destroyBuffer(ib);d.destroyPipeline(pi);add(d.lastError().data(),d.lastError().size());
  }
  d.endPass();if(where==0)d.captureNextFrame(see);else d.captureTexture(rt,see);d.endFrame();d.destroyTexture(rt);d.destroyTexture(z);d.destroyTexture(tex);
 }
 printf("hash %016llx\n",(unsigned long long)H);
 // times
 auto run=[&](const char*n,int W,int Hh,int tris,float size,int tex,int blend,bool cap){
  std::vector<V> v;for(int i=0;i<tris;++i){float cx=U(-1,1),cy=U(-1,1);for(int k=0;k<3;++k){V x;float w=U(.8f,1.2f);float q[4]={(cx+U(-size,size))*w,(cy+U(-size,size))*w,U(-1,1)*w,w};memcpy(x.clip,q,16);for(float&c:x.color)c=U(0,1);x.uv[0]=U(0,3);x.uv[1]=U(0,3);v.push_back(x);}}
  auto vb=d.createBuffer({BufferType::Vertex,Usage::Dynamic,v.size()*sizeof(V),v.data()});auto pi=pipe(tex,blend,0,!blend,!blend,true,0);
  TextureDesc im;im.width=im.height=64;std::vector<uint32_t> px(4096);for(auto&x:px)x=r();im.data=px.data();im.repeat=true;auto t=d.createTexture(im);
  double best=1e18;for(int k=0;k<7;++k){auto s=C::now();d.beginFrame(W,Hh);d.beginPass({});d.setPipeline(pi);d.setVertexBuffer(vb,0);d.setTexture(0,t);d.draw(3*tris,0);d.endPass();if(cap)d.captureNextFrame([](int,int,const std::vector<uint8_t>&){});d.endFrame();best=std::min(best,std::chrono::duration<double,std::micro>(C::now()-s).count());}
  printf("%-28s %9.1f us\n",n,best);};
 run("clear 1280x720",1280,720,1,1e-6f,0,0,false);run("clear, picture",1280,720,1,1e-6f,0,0,true);
 run("20000 small",1280,720,20000,.01f,0,0,false);run("300 large",1280,720,300,.5f,0,0,false);run("300 large, blend",1280,720,300,.5f,0,1,false);run("300 large, texture",1280,720,300,.5f,1,0,false);run("4000 tiny 256x256",256,256,4000,.02f,1,1,true);
 {auto s=C::now();for(int i=0;i<200000;++i){d.setViewport({0,0,i&7,3});}printf("%-28s %9.1f ns\n","setViewport",std::chrono::duration<double,std::nano>(C::now()-s).count()/2e5);}
}
