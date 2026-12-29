// The window of MARKUP, set up by hand: NAME.ppm of its states.
#include <map>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <optional>
#include <deque>
#include <thread>
#include <condition_variable>
#include <random>
#include <sstream>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <filesystem>
#include "tests/fledge/trace_device.h"
#define private public
#include "apps/client/MarkupDebugHost.h"
#undef private
using namespace nemi;static float W=1280,H=720,D=1;static bool TOUCH=false;
namespace nemi::platform{float windowWidth(){return W;}float windowHeight(){return H;}float dpiScale(){return D;}bool isTouchDevice(){return TOUCH;}std::string clipboardText(){return "";}void setClipboardText(const std::string&){}
bool readContentFile(const std::string&,std::string&o){FILE*f=fopen("@REPO@/engine/assets/fonts/ui.ttf","rb");if(!f)return false;char b[65536];size_t n;o.clear();while((n=fread(b,1,65536,f)))o.append(b,n);fclose(f);return true;}}
#include <chrono>
struct Dev:TraceDevice{bool off=false;
 struct Tex{int w,h;bool one;std::vector<uint8_t>p;};std::map<uint32_t,Tex>tx;std::map<uint32_t,std::string>bf;std::map<uint32_t,bool>pipe16;
 uint32_t cp=0,vb=0,ib=0,ct=0;float u[20]{};gfx::Rect sc{};std::vector<float>im;int w,h;int draws=0,tris=0;
 void clear(){w=int(W*D);h=int(H*D);im.assign(size_t(w*h*3),0.3f);draws=tris=0;}
 gfx::TextureHandle createTexture(const gfx::TextureDesc&d)override{auto t=TraceDevice::createTexture(d);bool one=d.format==gfx::PixelFormat::R8;Tex x{d.width,d.height,one,std::vector<uint8_t>(size_t(d.width*d.height*(one?1:4)))};if(d.data)memcpy(x.p.data(),d.data,x.p.size());tx[t.id]=x;return t;}
 void updateTexture(gfx::TextureHandle t,int x,int y,int ww,int hh,const void*p,int pitch)override{auto&q=tx[t.id];int b=q.one?1:4;if(!pitch)pitch=ww*b;for(int j=0;j<hh;++j)memcpy(&q.p[size_t(((y+j)*q.w+x)*b)],(const char*)p+j*pitch,size_t(ww*b));}
 void updateBuffer(gfx::BufferHandle b,const void*p,size_t n,size_t at)override{if(off)return;auto&s=bf[b.id];if(s.size()<at+n)s.resize(at+n);memcpy(s.data()+at,p,n);}
 gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&d)override{auto p=TraceDevice::createPipeline(d);pipe16[p.id]=d.indexType==gfx::IndexType::UInt16;return p;}
 void setPipeline(gfx::PipelineHandle p)override{cp=p.id;} void setVertexBuffer(gfx::BufferHandle b,size_t)override{vb=b.id;} void setIndexBuffer(gfx::BufferHandle b,size_t)override{ib=b.id;}
 void setTexture(int,gfx::TextureHandle t)override{ct=t.id;} void setUniforms(int,const void*p,size_t n)override{memcpy(u,p,std::min(n,sizeof u));}
 void setScissor(const gfx::Rect&r)override{sc=r;}
 struct V{float x,y,u,v;uint32_t c;};
 float tex(const Tex&t,float a,float b,int k){a=a*t.w-.5f;b=b*t.h-.5f;int x=int(floorf(a)),y=int(floorf(b));float fx=a-x,fy=b-y;auto g=[&](int i,int j){i=std::clamp(i,0,t.w-1);j=std::clamp(j,0,t.h-1);return t.one?t.p[size_t(j*t.w+i)]/255.f:t.p[size_t((j*t.w+i)*4+k)]/255.f;};return (g(x,y)*(1-fx)+g(x+1,y)*fx)*(1-fy)+(g(x,y+1)*(1-fx)+g(x+1,y+1)*fx)*fy;}
 void drawIndexed(uint32_t n,uint32_t first,int32_t base,uint32_t)override{if(off)return;++draws;tris+=int(n/3);const Tex&t=tx.at(ct);const V*v=(const V*)bf[vb].data();const char*ix=bf[ib].data();bool s16=pipe16[cp];
  auto at=[&](uint32_t i){return v[int64_t(s16?((const uint16_t*)ix)[i]:((const uint32_t*)ix)[i])+base];};
  for(uint32_t i=first;i+2<first+n;i+=3){V a=at(i),b=at(i+1),c=at(i+2);auto pr=[&](V&p){float X=u[0]*p.x+u[12],Y=u[5]*p.y+u[13];p.x=(X*.5f+.5f)*w;p.y=(.5f-Y*.5f)*h;};pr(a);pr(b);pr(c);
   double A=double(b.x-a.x)*(c.y-a.y)-double(c.x-a.x)*(b.y-a.y);if(A==0)continue;if(A<0){std::swap(b,c);A=-A;}
   int x0=std::max(sc.w?sc.x:0,int(floorf(std::min({a.x,b.x,c.x})))),x1=std::min(sc.w?sc.x+sc.w:w,int(ceilf(std::max({a.x,b.x,c.x})))+1),y0=std::max(sc.h?sc.y:0,int(floorf(std::min({a.y,b.y,c.y})))),y1=std::min(sc.h?sc.y+sc.h:h,int(ceilf(std::max({a.y,b.y,c.y})))+1);
   auto top=[](const V&p,const V&q){return (p.y==q.y&&q.x>p.x)||q.y<p.y;};
   for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x){double X=x+.5,Y=y+.5;auto e=[&](const V&p,const V&q){return double(q.x-p.x)*(Y-p.y)-(X-p.x)*double(q.y-p.y);};double wa=e(b,c),wb=e(c,a),wc=e(a,b);
    if(wa<0||wb<0||wc<0||(wa==0&&!top(b,c))||(wb==0&&!top(c,a))||(wc==0&&!top(a,b)))continue;float p=float(wa/A),q=float(wb/A),r=float(wc/A);
    float U=a.u*p+b.u*q+c.u*r,T=a.v*p+b.v*q+c.v*r;float col[4];for(int k=0;k<4;++k)col[k]=((a.c>>8*k&255)*p+(b.c>>8*k&255)*q+(c.c>>8*k&255)*r)/255.f;
    if(u[16]>.5f)col[3]*=tex(t,U,T,0);else for(int k=0;k<4;++k)col[k]*=tex(t,U,T,k);
    for(int k=0;k<3;++k){float&o=im[size_t((y*w+x)*3+k)];o=o*(1-col[3])+col[k]*col[3];}}}
 }
};
static void ppm(const char*n,const std::vector<float>&a,int w,int h){FILE*f=fopen(n,"wb");fprintf(f,"P6 %d %d 255\n",w,h);for(float v:a)fputc(int(std::clamp(v,0.f,1.f)*255+.5f),f);fclose(f);}
template<class T>auto&layer(T&h){if constexpr(requires{h.ui;})return h.ui;else return h.layer_;}
template<class L>void start(L&l){if constexpr(requires{l.newFrame(.016);}&&!requires{l.width();})l.newFrame(.016);else l.newFrame();}
int main(int c,char**v){std::string out=v[1];int mode=c>2?atoi(v[2]):0;if(mode==1){W=390;H=844;TOUCH=true;}if(mode==2){W=844;H=390;TOUCH=true;}
 Dev d;client::MarkupDebugHost h;client::MarkupDebugHost::Authority a;a.controllable=[]{return true;};a.paused=[]{return true;};a.setPaused=[](bool){return true;};a.tick=[]{return std::optional<uint64_t>(1234);};a.clearInput=[]{};a.cameraAvailable=[]{return true;};a.cameraSnapshot=[]{return std::function<bool()>([]{return true;});};a.cameraNavigate=[](float,float,float,float,float){return true;};
 h.authority_=a;h.epoch_=1;h.gate_.enter(1,true,true);h.tick_=1234;h.key_={1,7,1280,720};h.gate_.frameReady(h.key_,true);h.session_.beginFrame(h.key_);
 std::vector<uint32_t>px(320*180);for(int y=0;y<180;++y)for(int x=0;x<320;++x)px[size_t(y*320+x)]=0xff000000|uint32_t(x*200/320)<<8|uint32_t(y)<<16|((x/20+y/20)&1?0x40:0x70);gfx::TextureDesc t;t.width=320;t.height=180;t.format=gfx::PixelFormat::RGBA8;t.data=px.data();h.texture_=d.createTexture(t);
 auto mark=[&](markup::Tool o,std::initializer_list<markup::Point>p){h.session_.beginStroke(h.key_,o,*p.begin());for(auto q:p)h.session_.appendPoint(h.key_,q);h.session_.finishStroke(h.key_);};
 mark(markup::Tool::Rectangle,{{.2f,.3f},{.4f,.55f}});mark(markup::Tool::Ellipse,{{.55f,.2f},{.7f,.5f}});mark(markup::Tool::Arrow,{{.5f,.8f},{.3f,.7f}});mark(markup::Tool::Pen,{{.75f,.6f},{.8f,.65f},{.78f,.7f},{.85f,.72f}});h.session_.setNote(h.key_,0,"Сделай синим");
 h.status_="Mark 3 deleted.";h.view_.zoom=1;if(!h.ensureLayer(d)){puts("no layer");return 1;}auto&l=layer(h);
 auto frame=[&]{d.clear();d.sc={};start(l);h.draw();l.render();};
 auto pic=[&](const char*n){frame();ppm((out+n+".ppm").c_str(),d.im,d.w,d.h);};
 auto ev=[&](platform::EventType y,float X,float Y,uint32_t cp=0){platform::Event e;e.type=y;e.x=X;e.y=Y;e.codepoint=cp;l.handleEvent(e);};using E=platform::EventType;
 auto click=[&](float X,float Y){ev(E::MouseMove,X,Y);frame();ev(E::MouseDown,X,Y);frame();ev(E::MouseUp,X,Y);frame();frame();};
 for(int i=0;i<4;++i)frame();pic("1");
 if(mode==0){float x=c>3?atof(v[3]):800,y=c>4?atof(v[4]):680;ev(E::MouseMove,60,20);frame();frame();pic("2");click(x,y);pic("3");click(c>5?atof(v[5]):400,c>6?atof(v[6]):680);for(char q:std::string("hello"))ev(E::Char,0,0,uint32_t(q));frame();pic("4");printf("comment '%s' tool %d more\n",h.comment_.data(),int(h.tool_));}
 fflush(stdout);_exit(0);}
