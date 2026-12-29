// Pictures of ImGui's lists and of FlatDraw, made by the same small rasterizer.
#include <random>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include "tests/fledge/trace_device.h"
#include "engine/platform/Platform.h"
#include "engine/render/ImGuiLayer.h"
#include "engine/render/FlatDraw.h"
#include "third_party/imgui/imgui.h"
#include "third_party/imgui/imgui_internal.h"
using namespace nemi;
static float W=480,H=300,D=1;
#include "stubs.h"
struct Dev:TraceDevice{
 struct Tex{int w,h;bool one;std::vector<uint8_t>p;};std::map<uint32_t,Tex>tx;std::map<uint32_t,std::string>bf;std::map<uint32_t,bool>pipe16;
 uint32_t cp=0,vb=0,ib=0,ct=0;float u[20]{};gfx::Rect sc{};std::vector<float>im;int w,h;int draws=0,tris=0;
 void clear(){w=int(W*D);h=int(H*D);im.assign(size_t(w*h*3),0.3f);draws=tris=0;}
 gfx::TextureHandle createTexture(const gfx::TextureDesc&d)override{auto t=TraceDevice::createTexture(d);bool one=d.format==gfx::PixelFormat::R8;Tex x{d.width,d.height,one,std::vector<uint8_t>(size_t(d.width*d.height*(one?1:4)))};if(d.data)memcpy(x.p.data(),d.data,x.p.size());tx[t.id]=x;return t;}
 void updateTexture(gfx::TextureHandle t,int x,int y,int ww,int hh,const void*p,int pitch)override{auto&q=tx[t.id];int b=q.one?1:4;if(!pitch)pitch=ww*b;for(int j=0;j<hh;++j)memcpy(&q.p[size_t(((y+j)*q.w+x)*b)],(const char*)p+j*pitch,size_t(ww*b));}
 void updateBuffer(gfx::BufferHandle b,const void*p,size_t n,size_t at)override{auto&s=bf[b.id];if(s.size()<at+n)s.resize(at+n);memcpy(s.data()+at,p,n);}
 gfx::PipelineHandle createPipeline(const gfx::PipelineDesc&d)override{auto p=TraceDevice::createPipeline(d);pipe16[p.id]=d.indexType==gfx::IndexType::UInt16;return p;}
 void setPipeline(gfx::PipelineHandle p)override{cp=p.id;} void setVertexBuffer(gfx::BufferHandle b,size_t)override{vb=b.id;} void setIndexBuffer(gfx::BufferHandle b,size_t)override{ib=b.id;}
 void setTexture(int,gfx::TextureHandle t)override{ct=t.id;} void setUniforms(int,const void*p,size_t n)override{memcpy(u,p,std::min(n,sizeof u));}
 void setScissor(const gfx::Rect&r)override{sc=r;}
 struct V{float x,y,u,v;uint32_t c;};
 float tex(const Tex&t,float a,float b,int k){a=a*t.w-.5f;b=b*t.h-.5f;int x=int(floorf(a)),y=int(floorf(b));float fx=a-x,fy=b-y;auto g=[&](int i,int j){i=std::clamp(i,0,t.w-1);j=std::clamp(j,0,t.h-1);return t.one?t.p[size_t(j*t.w+i)]/255.f:t.p[size_t((j*t.w+i)*4+k)]/255.f;};return (g(x,y)*(1-fx)+g(x+1,y)*fx)*(1-fy)+(g(x,y+1)*(1-fx)+g(x+1,y+1)*fx)*fy;}
 void drawIndexed(uint32_t n,uint32_t first,int32_t base,uint32_t)override{++draws;tris+=int(n/3);const Tex&t=tx.at(ct);const V*v=(const V*)bf[vb].data();const char*ix=bf[ib].data();bool s16=pipe16[cp];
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
static const char*T[]={"1240","Рыцарь","-35","Guard 3/5","Wave 12: 30 s","ЖДУ ПРИКАЗА","W","two\nlines"};
int main(int c,char**v){
 int from=atoi(v[1]),to=atoi(v[2]);D=c>3?atof(v[3]):1;Dev a,b;render::ImGuiLayer g;g.init(a,"fonts/ui.ttf",17);render::FlatDraw f;printf("init %d\n",f.init(b,"fonts/ui.ttf",17));
 std::vector<uint32_t>px(64*64);{std::mt19937 q(5);for(int i=0;i<4096;++i)px[size_t(i)]=((i/8+i/64/8)%2?0xff3060c0:0xa0ffe080);}gfx::TextureDesc td;td.width=td.height=64;td.format=gfx::PixelFormat::RGBA8;td.data=px.data();auto ta=a.createTexture(td),tb=b.createTexture(td);
 double worst=0,all=0,tt=0;const char*only=getenv("ONLY");
 for(int s=from;s<to;++s){std::mt19937 r(static_cast<unsigned>(s));auto R=[&](float x,float y){return x+(y-x)*float(r()%10000)/10000;};
  a.clear();b.clear();for(int warm=0;warm<2;++warm){r.seed(unsigned(s));g.newFrame(.016);f.newFrame();auto*l=ImGui::GetForegroundDrawList();
  for(int i=0;i<(c>4?atoi(v[4]):8);++i){int k=only?atoi(only):int(r()%11);float x=R(0,W),y=R(0,H),w=R(1,150),h=R(1,60);uint32_t col=(uint32_t(r())&0xffffff)|(120+r()%136)<<24;if(r()%2){x=floorf(x);y=floorf(y);w=ceilf(w);h=ceilf(h);}
   float ro=r()%2?0:R(1,10),th=r()%2?1:R(.5,6);int sd=r()%2?0:12+int(r()%36);float ra=R(.3,40);
   if(k==0){l->AddRectFilled({x,y},{x+w,y+h},col,ro);f.rect(x,y,x+w,y+h,col,ro);}
   if(k==1){l->AddRect({x,y},{x+w,y+h},col,ro,th);f.frame(x,y,x+w,y+h,col,ro,th);}
   if(k==2){l->AddCircleFilled({x,y},ra,col,sd);f.disc(x,y,ra,col,sd);}
   if(k==3){l->AddCircle({x,y},ra,col,sd,th);f.circle(x,y,ra,col,sd,th);}
   if(k==4){l->AddLine({x,y},{x+w,y+h},col,th);f.line(x,y,x+w,y+h,col,th);}
   if(k==5||k==6){const char*t=T[r()%8];float z=r()%2?17:R(9,40);l->AddText(ImGui::GetFont(),z,{x,y},col,t);f.text(z,x,y,col,t);auto e=ImGui::GetFont()->CalcTextSizeA(z,1e9f,0,t);auto q=f.textSize(z,t);tt=std::max(tt,double(std::max(fabsf(e.x-q.x),fabsf(e.y-q.y))));}
   if(k==8){float q[8]={x,y,x+w,y+R(0,h/2),x+w*R(.5,1),y+h,x+R(0,w*.3),y+h*R(.7,1)};bool four=r()%2;if(four)l->AddQuadFilled({q[0],q[1]},{q[2],q[3]},{q[4],q[5]},{q[6],q[7]},col);else l->AddTriangleFilled({q[0],q[1]},{q[2],q[3]},{q[4],q[5]},col);if(r()%2)f.polygon({q,size_t(four?8:6)},col);else{float t[8];int n=four?4:3;for(int i=0;i<n;++i){t[2*i]=q[2*(n-1-i)];t[2*i+1]=q[2*(n-1-i)+1];}f.polygon({t,size_t(2*n)},col);}}
   if(k==9){float u=R(0,.5),v0=R(0,.5),u1=R(.5,1),v1=R(.5,1);l->AddImage(ImTextureID(ta.id),{x,y},{x+w,y+h},{u,v0},{u1,v1},col);f.image(tb.id,x,y,x+w,y+h,u,v0,u1,v1,col);}
   if(k==10){const char*t="The quick brown fox jumps over a lazy dog.\nПервая строка и вторая";float z=r()%2?17:R(9,30),m=R(60,300);l->AddText(ImGui::GetFont(),z,{x,y},col,t,nullptr,m);f.text(z,x,y,col,t,m);auto e=ImGui::GetFont()->CalcTextSizeA(z,1e9f,m,t);auto q=f.textSize(z,t,m);tt=std::max(tt,double(std::max(fabsf(e.x-q.x),fabsf(e.y-q.y))));}
   if(k==11){float al=.55f;const char*rows[3]={"GPU 4.2 ms","Рыцарь идёт","fps 60"};int n=1+int(r()%3);x=floorf(x/2);y=floorf(y/2);ImGui::SetNextWindowPos({x,y},ImGuiCond_Always);ImGui::SetNextWindowBgAlpha(al);char id[9];snprintf(id,9,"##w%d",i);ImGui::Begin(id,nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoInputs|ImGuiWindowFlags_NoFocusOnAppearing);for(int j=0;j<n;++j)ImGui::TextUnformatted(rows[j]);ImGui::End();f.openPanel(x,y,al);for(int j=0;j<n;++j)f.row(rows[j]);f.closePanel();}
   if(k==7){l->PushClipRect({x,y},{x+w,y+h},true);l->AddRectFilled({x-9,y-9},{x+30,y+30},col);l->PopClipRect();f.pushClip(x,y,x+w,y+h);f.rect(x-9,y-9,x+30,y+30,col);f.popClip();}
  }
  if(!warm){g.render();f.render();a.clear();b.clear();a.sc=b.sc={};} }
  g.render();f.render();double sum=0,mx=0;for(size_t i=0;i<a.im.size();++i){double d=fabs(a.im[i]-b.im[i]);sum+=d;mx=std::max(mx,d);}sum/=a.im.size();all+=sum;if(sum>worst){worst=sum;ppm("/tmp/a.ppm",a.im,a.w,a.h);ppm("/tmp/b.ppm",b.im,b.w,b.h);printf("seed %d mean %.5f max %.3f draws %d %d triangles %d %d\n",s,sum,mx,a.draws,b.draws,a.tris,b.tris);}}
 printf("mean of all %.6f, text size off by %.3f\n",all/(to-from),tt);fflush(stdout);_exit(0);}
