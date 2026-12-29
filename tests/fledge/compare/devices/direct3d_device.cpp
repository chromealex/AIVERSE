// fuzz VERSION ROUNDS: random work, a hash of pictures, errors and answers; fuzz VERSION bench
#include "engine/gfx/Gfx.h"
#include "engine/gfx/d3d/Direct3D.h"
#include <windows.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <chrono>
using namespace nemi::gfx;
uint64_t s=12345; uint32_t R(){s=s*6364136223846793005ull+1442695040888963407ull;return uint32_t(s>>33);} int I(int a,int b){return a+int(R()%uint32_t(b-a+1));}
float F(){return (R()%1000)/999.f;}
uint64_t h=1469598103934665603ull; void H(const void*p,size_t n){auto b=(const uint8_t*)p;while(n--){h^=*b++;h*=1099511628211ull;}}
const char* sm4=R"(cbuffer U:register(b0){float4 tint;float4 move;};
struct Input {float4 pos:TEXCOORD0;float4 rgba:TEXCOORD1;};struct Out {float4 pos:SV_Position;float4 rgba:COLOR0;float2 uv:TEXCOORD0;};
Out vs_main(Input i){Out o;o.pos=i.pos+move;o.rgba=i.rgba*tint;o.uv=i.pos.xy;return o;}
Texture2D image:register(t0);SamplerState samp:register(s0);
float4 ps_main(Out i):SV_Target{return i.rgba*image.Sample(samp,i.uv);})";
const char* sm3=R"(float4 tint:register(c0);float4 move:register(c1);
struct Input {float4 pos:TEXCOORD0;float4 rgba:TEXCOORD1;};struct Out {float4 pos:POSITION;float4 rgba:COLOR0;float2 uv:TEXCOORD0;};
Out vs_main(Input i){Out o;o.pos=i.pos+move;o.rgba=i.rgba*tint;o.uv=i.pos.xy;return o;}
sampler2D image:register(s0);
float4 ps_main(float4 rgba:COLOR0,float2 uv:TEXCOORD0):COLOR0{return rgba*tex2D(image,uv);})";
int main(int argc,char**argv){
  bool m=!strcmp(argv[1],"11"); std::string e; auto d=createDirect3DDevice(m?Direct3DVersion::D3D11:Direct3DVersion::D3D9,40,30,nullptr,m,e); if(!d){puts(e.c_str());return 1;}
  ShaderDesc sd;sd.textureSlots=1;sd.hlsl11=sm4;sd.hlsl9=sm3;auto sh=d->createShader(sd);if(!sh.valid()){puts(d->lastError().c_str());return 1;}
  ShaderDesc bad=sd;bad.hlsl11=bad.hlsl9="float4 vs_main(";
  std::vector<PipelineHandle> pipes; std::vector<BufferHandle> vb,ib; std::vector<TextureHandle> tx;
  auto pipe=[&](bool wild){PipelineDesc p;p.shader=sh;p.stride=32;p.attrCount=2;p.attrs[0]={0,VertexFormat::Float4,0};p.attrs[1]={1,VertexFormat::Float4,16};
    p.cull=CullMode(I(0,2));p.primitive=Primitive(I(0,3)==0);p.indexType=IndexType(I(1,2));p.blend=BlendMode(I(0,1));p.depthTest=I(0,1);p.depthWrite=I(0,1);p.colorWrite=I(0,7)>0;
    if(wild)switch(I(0,6)){case 0:p.stride=I(0,3000);break;case 1:p.attrs[1].offset=I(0,40);break;case 2:p.attrs[1].location=I(1,20);break;case 3:p.blend=BlendMode(I(0,5));break;case 4:p.sampleCount=4;break;case 5:p.shader={99999};break;case 6:p.attrCount=I(0,3)==1?1:0;}
    if(p.attrCount==1||p.attrs[1].location!=1||p.attrs[1].offset!=16||p.stride<32)p.shader={0}; // a shader without its input
    return d->createPipeline(p);};
  auto verts=[&](int n){std::vector<float> v;for(int i=0;i<n;i++){v.insert(v.end(),{F()*2.4f-1.2f,F()*2.4f-1.2f,F(),1,F(),F(),F(),F()});}return v;};
  auto tex=[&]{TextureDesc t;t.width=I(1,20);t.height=I(1,20);t.filter=Filter(I(0,1));t.repeat=I(0,1);std::vector<uint32_t> px(t.width*t.height);for(auto&x:px)x=R()*2u+R()%2;t.data=px.data();if(I(0,20)==0)t.width=I(0,1)?0:9000;return d->createTexture(t);};
  if(argc>2&&!strcmp(argv[2],"bench")){
    auto now=[]{return std::chrono::steady_clock::now();};auto v=verts(300);uint16_t ix[300];for(int i=0;i<300;i++)ix[i]=i;
    auto b=d->createBuffer({BufferType::Vertex,Usage::Dynamic,v.size()*4,v.data()});auto i=d->createBuffer({BufferType::Index,Usage::Immutable,600,ix});
    PipelineDesc p;p.shader=sh;p.stride=32;p.attrCount=2;p.attrs[0]={0,VertexFormat::Float4,0};p.attrs[1]={1,VertexFormat::Float4,16};p.indexType=IndexType::UInt16;auto a=d->createPipeline(p);p.cull=CullMode::None;p.blend=BlendMode::Alpha;auto a2=d->createPipeline(p);
    auto t1=tex(),t2=tex();while(!t1.valid())t1=tex();while(!t2.valid())t2=tex();float u[8]={1,1,1,1,0,0,0,0};
    auto run=[&](const char*name,int n,auto fn){double best=1e30;for(int r=0;r<9;r++){d->beginFrame(40,30);PassDesc q;d->beginPass(q);d->setPipeline(a);d->setTexture(0,t1);d->setUniforms(0,u,32);d->setVertexBuffer(b);d->setIndexBuffer(i);auto t=now();for(int k=0;k<n;k++)fn(k);double x=std::chrono::duration<double,std::nano>(now()-t).count()/n;d->endPass();d->endFrame();best=std::min(best,x);}printf("%-22s %8.0f ns\n",name,best);};
    d->beginFrame(40,30);d->endFrame();
    run("draw 3",1500,[&](int){d->drawIndexed(3);});
    run("same texture",20000,[&](int){d->setTexture(0,t1);});
    run("texture",5000,[&](int k){d->setTexture(0,k&1?t1:t2);});
    run("uniforms 32",1500,[&](int){d->setUniforms(0,u,32);});
    run("uniforms 20",1500,[&](int){d->setUniforms(0,u,20);});
    run("pipeline",5000,[&](int k){d->setPipeline(k&1?a:a2);});
    run("same pipeline",5000,[&](int k){d->setPipeline(a);});
    run("vertex buffer",20000,[&](int){d->setVertexBuffer(b);});
    run("viewport",5000,[&](int){d->setViewport({0,0,30,30});});
    run("scissor",5000,[&](int){d->setScissor({1,1,20,20});});
    run("update buffer 32",5000,[&](int){d->updateBuffer(b,v.data(),32,0);});
    run("update + draw",800,[&](int){d->updateBuffer(b,v.data(),32,0);d->drawIndexed(3);});
    run("object",1000,[&](int k){d->setPipeline(k&1?a:a2);d->setTexture(0,k&1?t1:t2);d->setUniforms(0,u,32);d->drawIndexed(3);});
    {double best=1e30;for(int r=0;r<200;r++){auto t=now();d->beginFrame(40,30);PassDesc q;d->beginPass(q);d->endPass();d->endFrame();best=std::min(best,std::chrono::duration<double,std::nano>(now()-t).count());}printf("%-22s %8.0f ns\n","empty frame",best);}
    {double best=1e30;for(int r=0;r<30;r++){d->beginFrame(1024,1024);PassDesc q;d->beginPass(q);d->endPass();d->captureNextFrame([](int,int,std::vector<uint8_t>){});auto t=now();d->endFrame();best=std::min(best,std::chrono::duration<double,std::nano>(now()-t).count());}printf("%-22s %8.0f ns\n","read 1024x1024",best);}
    {std::vector<uint32_t> px(512*512,0x11223344);TextureDesc t;t.width=t.height=512;t.data=px.data();auto x=d->createTexture(t);double best=1e30;for(int r=0;r<30;r++){auto t0=now();d->updateTexture(x,0,0,512,512,px.data(),0);best=std::min(best,std::chrono::duration<double,std::nano>(now()-t0).count());}printf("%-22s %8.0f ns\n","update texture 512",best);}
    return 0;}
  int rounds=argc>2?atoi(argv[2]):100; bool say=argc>3; std::string last;
  auto note=[&](const char*w){if(d->lastError()!=last){last=d->lastError();if(say)printf("  %s: %s\n",w,last.c_str());H(last.data(),last.size());}};
  for(int i=0;i<4;i++){pipes.push_back(pipe(false));auto v=verts(30);vb.push_back(d->createBuffer({BufferType::Vertex,Usage(I(0,1)),v.size()*4,v.data()}));tx.push_back(tex());}
  auto idx=[&]{std::vector<uint16_t> x(I(3,60));for(auto&q:x)q=R()%30;if(x.size()&1)x.pop_back();return d->createBuffer({BufferType::Index,Usage(I(0,1)),x.size()*2,x.data()});};
  for(int i=0;i<4;i++)ib.push_back(idx());
  auto any=[&](auto&v){return I(0,30)==0?std::remove_reference_t<decltype(v[0])>{uint32_t(I(0,1)*77777)}:v[R()%v.size()];};
  for(int r=0;r<rounds;r++){
    int w=I(0,3)?40:I(1,64),hh=I(0,3)?30:I(1,64); if(I(0,40)==0)w=0;
    d->beginFrame(w,hh);note("beginFrame");if(w==0){d->endFrame();note("endFrame bad");continue;}
    for(int q=0,n=I(1,2);q<n;q++){PassDesc p;for(float&c:p.clearColor)c=F();if(I(0,20)==0)p.clearColor[1]=2;p.clearColorEnabled=I(0,3)>0;p.clearDepthEnabled=I(0,3)>0;p.clearDepth=F();
      d->beginPass(p);note("beginPass");
      float u0[8]={1,1,1,1,0,0,0,0};d->setUniforms(0,u0,32);
      for(int k=0,c=I(0,12);k<c;k++){
        switch(I(0,9)){case 0:d->setViewport({I(-1,20),I(0,20),I(0,30),I(1,30)});break;case 1:d->setScissor({I(-5,20),I(-5,20),I(0,40),I(-1,40)});break;
         case 2:{float u[8]={F(),F(),F(),F(),F()-.5f,F()-.5f,0,0};d->setUniforms(I(0,20)?0:I(-1,15),u,I(0,3)?32:I(0,32));break;}
         case 3:{float v[16];for(float&x:v)x=F();d->updateBuffer(any(vb),v,I(0,16)*4,I(0,12)*32);break;}
         case 4:{std::vector<uint32_t> px(400);for(auto&x:px)x=R()*2u+R()%2;d->updateTexture(any(tx),I(-1,10),I(0,10),I(1,10),I(1,10),px.data(),I(0,1)?0:I(9,20)*4);break;}
         case 5:{int z=I(0,3);d->destroyTexture(tx[z]);tx[z]=tex();TextureInfo ti{};bool ok=d->textureInfo(tx[z],ti);H(&ok,1);H(&ti.width,4);H(&ti.height,4);break;}
         case 6:{int z=I(0,3);d->destroyBuffer(ib[z]);ib[z]=idx();break;}
         case 7:{int z=I(0,3);auto x=pipe(true);bool ok=x.valid();H(&ok,1);if(ok){d->destroyPipeline(pipes[z]);pipes[z]=x;}break;}
         case 8:{if(I(0,8)==0){bool ok=d->createShader(bad).valid();H(&ok,1);if(!ok&&d->lastError().find(':')!=std::string::npos){auto q=d->lastError();q.resize(q.find(':'));last=d->lastError();H(q.data(),q.size());}}break;}
         case 9:{int z=I(0,3);d->destroyBuffer(vb[z]);auto v=verts(I(0,20)?30:3);vb[z]=d->createBuffer({BufferType::Vertex,Usage(I(0,1)),v.size()*4,v.data()});break;}}
        note("change");
        d->setPipeline(any(pipes));note("setPipeline");d->setTexture(I(0,20)?0:I(-1,17),any(tx));note("setTexture");
        d->setVertexBuffer(any(vb),I(0,6)?0:I(0,40)*32);d->setIndexBuffer(any(ib),I(0,4)?0:I(0,8));
        if(I(0,1))d->draw(I(0,10)*3,I(0,15));else d->drawIndexed(I(0,10)*3,I(0,6),I(0,4)?0:I(-3,3),I(0,20)?1:I(0,2));note("draw");}
      if(I(0,30))d->endPass();else{d->endPass();d->endPass();}note("endPass");}
    if(I(0,2)==0)d->captureNextFrame([&](int w,int hh,std::vector<uint8_t> p){H(&w,4);H(&hh,4);H(p.data(),p.size());});
    d->endFrame();note("endFrame"); if(say)printf("%d %llx\n",r,(unsigned long long)h);
  }
  printf("%d rounds: %016llx\n",rounds,(unsigned long long)h);
}
