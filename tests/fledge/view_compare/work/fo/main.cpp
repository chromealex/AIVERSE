#include "try_uifont.h"
#include "engine/ui/UiFont.cpp"
#include <RmlUi/Core/RenderManager.h>
#include <RmlUi/Core/SystemInterface.h>
#include <random>
#include <bit>
#include <chrono>
#include <fstream>
#include <sstream>
using namespace nemi::ui;std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}bool one(int n){return k(1,n)==1;}
std::string lg;void put(const std::string&s){lg+=s+"\n";}std::string S(long long x){return std::to_string(x);}long bits(float f){return std::bit_cast<uint32_t>(f);}
struct Sys:Rml::SystemInterface{bool LogMessage(Rml::Log::Type,const Rml::String&m)override{put(m);return true;}double GetElapsedTime()override{return 0;}};
struct Ren:Rml::RenderInterface{Rml::CompiledGeometryHandle CompileGeometry(Rml::Span<const Rml::Vertex>,Rml::Span<const int>)override{return 1;}void RenderGeometry(Rml::CompiledGeometryHandle,Rml::Vector2f,Rml::TextureHandle)override{}void ReleaseGeometry(Rml::CompiledGeometryHandle)override{}Rml::TextureHandle LoadTexture(Rml::Vector2i&,const Rml::String&)override{return 0;}Rml::TextureHandle GenerateTexture(Rml::Span<const Rml::byte>,Rml::Vector2i)override{return 1;}void ReleaseTexture(Rml::TextureHandle)override{}void EnableScissorRegion(bool)override{}void SetScissorRegion(Rml::Rectanglei)override{}};
long hash(const std::vector<uint8_t>&b){long h=7;for(int x:b)h=(h*31+x)%1000000007;return h;}
struct Out:Rml::FontEffect{int w;Out(int w):w(w){}bool HasUniqueTexture()const override{return true;}bool GetGlyphMetrics(Rml::Vector2i&o,Rml::Vector2i&d,const Rml::FontGlyph&)const override{if(d.x==w+3)return false;o.x-=w;o.y-=w;d.x+=2*w;d.y+=2*w;return true;}
 void GenerateGlyphTexture(Rml::byte*p,Rml::Vector2i d,int stride,const Rml::FontGlyph&g)const override{for(int y=0;y<d.y;++y)for(int x=0;x<d.x;++x){int m=0;for(int j:{y-2*w,y})for(int i:{x-2*w,x})if(i>=0&&j>=0&&i<g.bitmap_dimensions.x&&j<g.bitmap_dimensions.y)m=std::max(m,int(g.bitmap_data[j*g.bitmap_dimensions.x+i]));p[y*stride+x*4+3]=m;}}};
struct Sha:Rml::FontEffect{int x,y;Sha(int x,int y):x(x),y(y){}bool HasUniqueTexture()const override{return false;}bool GetGlyphMetrics(Rml::Vector2i&o,Rml::Vector2i&,const Rml::FontGlyph&)const override{o.x+=x;o.y+=y;return true;}};
std::vector<std::string>files,names{"Inter","inter","help a","help b","icons",""},texts;Ren ren;Rml::RenderManager*rm;
Rml::Colourb col(long c){return Rml::Colourb(c&255,c>>8&255,c>>16&255,c>>24&255);}
std::string oldRun(const std::vector<double>&c){lg.clear();UiFontEngine all;using FS=Rml::Style::FontStyle;using W=Rml::Style::FontWeight;Rml::String lang="en";
 for(size_t i=0;i<c.size()/8;++i){const double*v=&c[8*i];int op=int(v[0]),a=int(v[1]),b=int(v[2]),d=int(v[3]);float x=float(v[4]),y=float(v[5]),s=float(v[7]);long k=long(v[6]);auto st=d&1?FS::Italic:FS::Normal;
  if(op==0){bool ok=all.addFont(files[a],names[b],st,W(d>>1));put(std::string("add ")+(ok?"true":"false"));}else if(op==1){bool ok=all.addFallbackFont(files[a],names[b]);put(std::string("help ")+(ok?"true":"false"));}
  else if(op==2)all.addLazyFallbackFont(names[b],[a](std::string&o){if(a>=int(files.size()))return false;o=files[a];return true;});
  else if(op==3){auto h=all.GetFontFaceHandle(names[b],st,W(d>>1),a);if(!h){put("no face");continue;}auto*t=(UiFontEngine::Face*)h;int f=0;while(all.faces_[f].get()!=t)++f;auto&m=t->metrics;put("face "+S(f)+" "+S(bits(m.ascent))+" "+S(bits(m.descent))+" "+S(bits(m.line_spacing))+" "+S(bits(m.x_height))+" "+S(bits(m.underline_position))+" "+S(bits(m.underline_thickness))+" "+S(t->aw)+" "+S(t->ah)+" "+S(hash(t->atlas)));}
  else if(!all.faces_.empty()){auto*f=all.faces_[a%all.faces_.size()].get();auto h=Rml::FontFaceHandle(f);Rml::TextShapingContext ctx{lang};ctx.letter_spacing=s;auto&t=texts[b];
   if(op==4)put("w "+S(all.GetStringWidth(h,t,ctx,Rml::Character(d))));else if(op==5)put("v "+S(all.GetVersion(h)));
   else{Rml::FontEffectList set;if(d&1){auto o=std::make_shared<Out>(1+(d>>4&1));o->SetFingerprint(5+(d>>4&1));o->SetColour(col(0xff2a1300+(d&48)));o->SetLayer(d&2?Rml::FontEffect::Layer::Front:Rml::FontEffect::Layer::Back);set.push_back(o);}if(d&4){auto o=std::make_shared<Sha>(2,3-(d>>5&1));o->SetFingerprint(9);o->SetColour(col(0x80102030));o->SetLayer(d&8?Rml::FontEffect::Layer::Front:Rml::FontEffect::Layer::Back);set.push_back(o);}
    auto e=all.PrepareFontEffects(h,set);int ei=-1;for(size_t q=0;q<f->effects.size();++q)if(Rml::FontEffectsHandle(f->effects[q].get())==e)ei=int(q);Rml::TexturedMeshList ml;auto cc=col(k);Rml::ColourbPremultiplied pc(cc.red,cc.green,cc.blue,cc.alpha);
    int w=all.GenerateString(*rm,h,e,t,{x,y},pc,float(int(k)&15)/15.f,ctx,ml);put("line "+S(ei)+" "+S(w)+" "+S(all.GetVersion(h)));
    for(auto&m:ml){auto*sheet=f;if(e)for(auto&l:((UiFontEngine::Face::Effects*)e)->layers)if(l.atlas&&l.atlas->texture&&l.atlas->texture->GetTexture(*rm)==m.texture)sheet=l.atlas.get();auto C=m.mesh.vertices[0].colour;std::string o="m "+S((long)C.red|(long)C.green<<8|(long)C.blue<<16|(long)C.alpha<<24)+" "+S(sheet->aw)+" "+S(sheet->ah)+" "+S(hash(sheet->atlas))+" ";
     for(size_t q=0;q<m.mesh.vertices.size();q+=4){auto&A=m.mesh.vertices[q],&B=m.mesh.vertices[q+2];for(float z:{A.position.x,A.position.y,B.position.x,B.position.y,A.tex_coord.x,A.tex_coord.y,B.tex_coord.x,B.tex_coord.y})o+=(o.back()==' '?"":" ")+S(bits(z));}put(o);}}}}
 all.Shutdown();if(!lg.empty())lg.pop_back();return lg;}
std::string rd(const char*n){std::ifstream f(std::string("@REPO@/third_party/fonts/")+n,std::ios::binary);std::stringstream s;s<<f.rdbuf();return s.str();}
void u8(std::string&s,uint32_t c){if(c<128)s+=char(c);else if(c<0x800){s+=char(0xC0|c>>6);s+=char(0x80|c&63);}else{s+=char(0xE0|c>>12);s+=char(0x80|c>>6&63);s+=char(0x80|c&63);}}
std::string text(){std::string s;int n=k(0,30),m=k(0,6);for(int i=0;i<n;++i){int w=one(5)?k(0,8):m;if(w<2)u8(s,k(32,126));else if(w<4)u8(s,k(0x400,0x45f));else if(w==4)u8(s,k(0x621,0x64a));else if(w==5)u8(s,k(0xe000,0xe200));else if(w==6)u8(s,k(0x2190,0x27bf));else if(w==7)u8(s,k(0x5d0,0x5ea));else if(one(6))s+=char(k(128,255));}return s;}
int main(int c,char**a){Sys sys;Rml::SetSystemInterface(&sys);Rml::RenderManager R(&ren);rm=&R;files={rd("inter/Inter-Regular.ttf"),rd("inter/Inter-SemiBold.ttf"),rd("lucide/lucide.ttf"),rd("noto-symbols2/NotoSansSymbols2-editor.ttf"),"not a font",""};int bad=0;double to=0,tn=0;size_t bytes=0;using C=std::chrono::steady_clock;
 for(int s=atoi(a[1]);s<atoi(a[2]);++s){r.seed(s);texts.clear();for(int i=0;i<6;++i)texts.push_back(text());std::vector<double>q;auto P=[&](double o,double a,double b,double d,double x=0,double y=0,double kk=0,double sp=0){for(double z:{o,a,b,d,x,y,kk,sp})q.push_back(z);};int W[]={0,400,700,900,9000,600};
  if(!one(10))P(0,k(0,1),k(0,1),W[k(0,3)]*2);int n=k(1,20);for(int i=0;i<n;++i){int o=one(2)?6:k(0,6);if(o==0&&one(2))P(0,k(0,5),k(0,5),W[k(0,3)]*2+one(4));else if(o==1&&one(3))P(1,k(0,4),k(2,4),0);else if(o==2&&one(2))P(2,k(1,7),k(2,4),0);else if(o==3)P(3,one(20)?k(-1,0):one(30)?k(80,140):k(8,40),k(0,5),W[k(0,5)]*2+one(4));else if(o==4)P(4,k(0,9),k(0,5),one(3)?k(0,1200):0,0,0,0,one(2)?0:k(-20,20)/8.);else if(o==5)P(5,k(0,9),0,0);else P(6,k(0,9),k(0,5),one(2)?0:k(0,63),k(-50,2000)/4.,k(0,900)/7.,double(uint32_t(r())),one(2)?0:k(-20,20)/8.);}
  if(getenv("V"))for(size_t i=0;i<q.size();i+=8)printf("%g %g %g %g %g %g %.0f %g\n",q[i],q[i+1],q[i+2],q[i+3],q[i+4],q[i+5],q[i+6],q[i+7]);
  auto t0=C::now();auto x=oldRun(q);auto t1=C::now();auto L=[](const std::vector<std::string>&v,std::vector<fl_str>&o){for(auto&s:v)o.push_back({s.data(),(int64_t)s.size()});return fl_arr_str{o.data(),(int64_t)o.size()};};std::vector<fl_str>f1,f2,f3;
  auto o=try_uifont_run(L(files,f1),L(names,f2),L(texts,f3),{q.data(),(int64_t)q.size()});std::string y(o.ptr,o.len);auto t2=C::now();to+=(t1-t0).count();tn+=(t2-t1).count();bytes+=x.size();
  if(x!=y&&++bad<=3){size_t p=0;while(p<x.size()&&p<y.size()&&x[p]==y[p])++p;size_t e=x.rfind('\n',p?p-1:0);e=e==x.npos?0:e;printf("seed %d at %zu %s\nOLD %s\nNEW %s\n",s,p,y.empty()?try_uifont_error():"",x.substr(e,250).c_str(),y.substr(std::min(e,y.size()),250).c_str());}}
 printf("%d differ, %zu bytes, old %.1f new %.1f ms\n",bad,bytes,to/1e6,tn/1e6);fflush(stdout);_exit(0);}
