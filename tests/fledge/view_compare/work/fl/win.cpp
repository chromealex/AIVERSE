// Pictures of ImGui's lists and of FlatDraw, made by the same small rasterizer.
#include <random>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include "tests/fledge/trace_device.h"
#include "engine/platform/Platform.h"
#include "engine/render/ImGuiLayer.h"
#include "engine/render/FlatWindow.h"
#include "third_party/imgui/imgui.h"
#include "third_party/imgui/imgui_internal.h"
using namespace nemi;
static float W=480,H=300,D=1;
#include "stubs.h"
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
static const char*T[]={"1240","Рыцарь","-35","Guard 3/5","Wave 12: 30 s","ЖДУ ПРИКАЗА","W","two\nlines"};

int main(int c,char**v){W=700;H=520;D=c>1?atof(v[1]):1;Dev a,b;render::ImGuiLayer g;g.init(a,"f",17);render::FlatWindow f;f.init(b,"f",17);
 std::vector<uint32_t>px(64*64,0xff3060c0);gfx::TextureDesc td;td.width=td.height=64;td.format=gfx::PixelFormat::RGBA8;td.data=px.data();auto ta=a.createTexture(td),tb=b.createTexture(td);
 struct S{bool on=true,off=false;float x=.3f,y=2;int n=3,sel=1;std::string s="Рыцарь";char buf[64]="Рыцарь";int hits=0,fires=0;bool open=true;}p,q;
 auto ig=[&](S&s){ImGui::SetNextWindowPos({16,16},ImGuiCond_Once);ImGui::Begin("Панель##1",nullptr,ImGuiWindowFlags_AlwaysAutoResize);ImGui::TextUnformatted("Первая строка");ImGui::TextDisabled("dim text");
  if(ImGui::Button("Нажать"))++s.hits;ImGui::SameLine();if(ImGui::Button("Reset"))++s.fires;ImGui::SameLine();ImGui::BeginDisabled(true);ImGui::Button("Off");ImGui::EndDisabled();
  ImGui::Checkbox("Включено",&s.on);ImGui::SameLine();ImGui::Checkbox("off",&s.off);ImGui::SliderFloat("orbit",&s.x,-1,1,"%.2f");ImGui::SliderInt("steps",&s.n,0,9);ImGui::DragFloat("drag",&s.y,.01f);ImGui::Separator();
  if(ImGui::SmallButton("small"))++s.hits;ImGui::SameLine();ImGui::Text("hits %d",s.hits);if(ImGui::CollapsingHeader("Раздел"))ImGui::TextUnformatted("inside");if(ImGui::TreeNode("дерево")){ImGui::TextUnformatted("leaf");ImGui::TreePop();}
  ImGui::Combo("list",&s.sel,"one\0two\0three\0\0");ImGui::InputText("name",s.buf,64);ImGui::End();
  ImGui::SetNextWindowPos({380,16},ImGuiCond_Once);ImGui::SetNextWindowSize({290,200},ImGuiCond_Once);if(ImGui::Begin("Second",&s.open)){ImGui::TextWrapped("A long line that has to be broken because the window is narrow, строка.");ImGui::Image(ImTextureID(ta.id),{64,64});ImGui::Button("wide",{-1,30});for(int i=0;i<12;++i)ImGui::Selectable(("row "+std::to_string(i)).c_str(),i==2);}ImGui::End();
  ImGui::SetNextWindowPos({350,510},ImGuiCond_Always,{.5f,1});ImGui::SetNextWindowBgAlpha(.6f);ImGui::Begin("##bar",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoMove);ImGui::AlignTextToFramePadding();ImGui::TextUnformatted("Качество");ImGui::SameLine();ImGui::Button("low");ImGui::SameLine();ImGui::Button("high  [2]");ImGui::SameLine();ImGui::TextDisabled("|");ImGui::SameLine();ImGui::SetNextItemWidth(120);ImGui::SliderFloat("##t",&s.x,-1,1,"%.2f");ImGui::TextDisabled("help line");ImGui::End();};
 auto fl=[&](S&s){f.nextPlace(16,16,true);if(f.begin("Панель##1",f.Fits)){f.label("Первая строка");f.dim("dim text");
  if(f.button("Нажать"))++s.hits;f.sameLine();if(f.button("Reset"))++s.fires;f.sameLine();f.off(true);f.button("Off");f.off(false);
  f.check("Включено",&s.on);f.sameLine();f.check("off",&s.off);f.slider("orbit",&s.x,-1,1,"%.2f");f.slider("steps",&s.n,0,9);f.drag("drag",&s.y,.01f);f.separator();
  if(f.smallButton("small"))++s.hits;f.sameLine();f.format("hits %d",s.hits);if(f.header("Раздел"))f.label("inside");if(f.openTree("дерево")){f.label("leaf");f.closeTree();}
  static const std::string n[]{"one","two","three"};f.list("list",&s.sel,n);f.edit("name",s.s);}f.end();
  f.nextPlace(380,16,true);f.nextSize(290,200,true);if(s.open){if(f.begin("Second",f.Closes)){f.wrapped("A long line that has to be broken because the window is narrow, строка.");f.image(tb.id,64,64);f.button("wide",0,-1,30);for(int i=0;i<12;++i)f.choice("row "+std::to_string(i),i==2);}if(f.end())s.open=false;}
  f.nextPlace(350,510,false,.5f,1);f.nextAlpha(.6f);f.begin("##bar",f.Fits|f.Plain);f.beside("Качество");f.sameLine();f.button("low");f.sameLine();f.button("high  [2]");f.sameLine();f.dim("|");f.sameLine();f.nextWide(120);f.slider("##t",&s.x,-1,1,"%.2f");f.dim("help line");f.end();};
 auto frame=[&](bool draw){a.clear();b.clear();a.sc=b.sc={};g.newFrame(.016);ig(p);g.render();f.newFrame();fl(q);f.render();};
 auto ev=[&](platform::EventType t,float x,float y,platform::Key k=platform::Key::Unknown,uint32_t cp=0,uint8_t m=0){platform::Event e;e.type=t;e.x=x;e.y=y;e.key=k;e.codepoint=cp;e.mods=m;if(t==platform::EventType::MouseWheel)e.wheelY=y;g.handleEvent(e);f.handleEvent(e);};
 using E=platform::EventType;auto click=[&](float x,float y){ev(E::MouseMove,x,y);frame(0);ev(E::MouseDown,x,y);frame(0);ev(E::MouseUp,x,y);frame(0);frame(0);};
 auto say=[&](const char*n){printf("%-14s on %d/%d off %d/%d x %.3f/%.3f y %.2f/%.2f n %d/%d hits %d/%d fires %d/%d open %d/%d '%s'/'%s' wants %d%d/%d%d\n",n,p.on,q.on,p.off,q.off,p.x,q.x,p.y,q.y,p.n,q.n,p.hits,q.hits,p.fires,q.fires,p.open,q.open,p.buf,q.s.c_str(),g.wantsMouse(),g.wantsKeyboard(),f.wantsMouse(),f.wantsKeyboard());};
 auto pic=[&](const char*n){frame(1);std::vector<float>o;for(int y=0;y<a.h;++y){o.insert(o.end(),a.im.begin()+y*a.w*3,a.im.begin()+(y+1)*a.w*3);o.insert(o.end(),b.im.begin()+y*a.w*3,b.im.begin()+(y+1)*a.w*3);}ppm(n,o,a.w*2,a.h);};
 if(c>3){auto rss=[]{long x,y;FILE*q=fopen("/proc/self/statm","r");fscanf(q,"%ld %ld",&x,&y);fclose(q);return y*4;};using C=std::chrono::steady_clock;double t[2]{};a.sc=b.sc={};
  for(int i=0;i<30000;++i){a.off=b.off=true;auto x=C::now();g.newFrame(.016);ig(p);g.render();auto y=C::now();f.newFrame();fl(q);if(i%7==0){platform::Event e;e.type=platform::EventType::MouseMove;e.x=i%700;e.y=i%500;f.handleEvent(e);}f.render();t[0]+=std::chrono::duration<double>(y-x).count();t[1]+=std::chrono::duration<double>(C::now()-y).count();if(i%7000==1000)printf("%d rss %ld\n",i,rss());}
  printf("us imgui %.1f flat %.1f\n",t[0]/.03,t[1]/.03);fflush(stdout);_exit(0);}
 for(int i=0;i<4;++i)frame(0);pic("/tmp/w1.ppm");say("start");
 click(45,100);say("button");click(35,130);say("check");click(120,158);say("slider");ev(E::MouseMove,60,231);frame(0);ev(E::MouseDown,60,231);frame(0);ev(E::MouseMove,160,231);frame(0);ev(E::MouseUp,160,231);frame(0);say("drag");
 click(60,288);pic("/tmp/w2.ppm");say("header");
 pic("/tmp/w3.ppm");
 float ex=60,ey=c>2?atof(v[2]):393;click(ex,ey);for(char k:std::string("abc")){ev(E::Char,0,0,platform::Key::Unknown,uint32_t(k));}frame(0);ev(E::KeyDown,0,0,platform::Key::Backspace);frame(0);say("typed");pic("/tmp/w4.ppm");
 ev(E::MouseMove,500,150);frame(0);ev(E::MouseWheel,0,-1);frame(0);frame(0);pic("/tmp/w5.ppm");click(660,28);say("cross");
 fflush(stdout);_exit(0);}
