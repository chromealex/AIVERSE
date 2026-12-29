#include "old/UiInternal.h"
#include "old/UiLinear.h"
#define UiInternal_new
#include "engine/ui/UiInternal.h"
#include "engine/ui/UiLinear.h"
#include "tests/fledge/trace_device.h"
#include "third_party/rmlui/Source/Core/FontEffectOutline.h"
#include "third_party/rmlui/Source/Core/FontEffectShadow.h"
#include "third_party/rmlui/Source/Core/FontEffectGlow.h"
#include "third_party/rmlui/Source/Core/FontEffectBlur.h"
#include <RmlUi/Core.h>
#include <RmlUi/Core/RenderManager.h>
#include <fstream>
#include <random>
#include <chrono>
using namespace nemi;
std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}bool one(int n){return k(1,n)==1;}
struct Dev:TraceDevice{uint64_t gone=0;void destroyTexture(gfx::TextureHandle h)override{++gone;gone+=h.id*2654435761u;}void beginFrame(int w,int h)override{fbW_=w;fbH_=h;}};
std::string slurp(std::string p){std::ifstream f(p,std::ios::binary);return{std::istreambuf_iterator<char>(f),{}};}
std::map<std::string,std::string>files;std::string lg;
struct Files:Rml::FileInterface{Rml::FileHandle Open(const Rml::String&)override{return 0;}void Close(Rml::FileHandle)override{}size_t Read(void*,size_t,Rml::FileHandle)override{return 0;}bool Seek(Rml::FileHandle,long,int)override{return false;}size_t Tell(Rml::FileHandle)override{return 0;}
 bool LoadFile(const Rml::String&p,Rml::String&o)override{auto i=files.find(p);if(i==files.end())return false;o=i->second;return true;}};
struct Sys:Rml::SystemInterface{double GetElapsedTime()override{return 0;}bool LogMessage(Rml::Log::Type,const Rml::String&m)override{lg+="! "+m+"\n";return true;}};
template<class T>void put(const T&x){lg+=std::to_string(x)+" ";}
float fl(int a,int b){return k(a*8,b*8)/8.f;}
template<class R,class F,class L>void run(int seed,Dev&d,int n){r.seed(seed);lg.clear();R p;F fonts;L lin;
 put(p.init(d));
 p.setImageSource([&](const std::string&n,int&w,int&h,std::vector<unsigned char>&o){lg+="? "+n+"\n";if(n.find("at")==n.npos)return false;w=k(1,9);h=k(1,9);o.resize(size_t(w*h*4)-(one(20)?1:0));for(auto&c:o)c=(unsigned char)(r());return true;});
 {Rml::RenderManager rm(&p);
 std::vector<Rml::CompiledGeometryHandle>g;std::vector<Rml::TextureHandle>t{0};std::vector<Rml::FontFaceHandle>faces;std::vector<std::pair<int,Rml::FontEffectsHandle>>sets;
 std::vector<Rml::SharedPtr<const Rml::FontEffect>>fx;for(int i=0;i<4;++i){auto o=std::make_shared<Rml::FontEffectOutline>();o->Initialise(k(1,4));o->SetFingerprint(size_t(10+i));o->SetColour({(unsigned char)k(0,255),20,30,(unsigned char)k(0,255)});if(k(0,1))o->SetLayer(Rml::FontEffect::Layer::Front);fx.push_back(o);auto s=std::make_shared<Rml::FontEffectShadow>();s->Initialise({k(-3,3),k(-3,3)});s->SetFingerprint(size_t(20+i));s->SetColour({9,(unsigned char)k(0,255),30,(unsigned char)k(0,255)});if(k(0,1))s->SetLayer(Rml::FontEffect::Layer::Front);fx.push_back(s);auto b=std::make_shared<Rml::FontEffectBlur>();b->Initialise(k(1,3));b->SetFingerprint(size_t(30+i));fx.push_back(b);}
 static const char*names[]={"a","bb","#x","model:c","map"};static const char*srcs[]={"#a","#bb","#new","ui/p.png","ui/bad.png","ui/none.png","engine/ui/at1","ui/at2","at3","ui/no","engine/ui/no","empty"};
 static const std::string texts[]={"Hello","Привет, мир 12","","שלום abc","مرحبا بالعالم","漢字 ok","\xff\xd0 x","1234567890 АБВ — «x»","Ωμέγα","  a  "};
 static const std::string fd[]={slurp("@REPO@/third_party/fonts/inter/Inter-Regular.ttf"),"junk"};
 static const auto help=[]{std::vector<std::pair<std::string,std::string>>v;for(auto p:{"@REPO@/third_party/fonts/lucide/lucide.ttf","@REPO@/third_party/fonts/noto-symbols2/NotoSansSymbols2-editor.ttf"}){v.push_back({p,slurp(p)});}return v;}();
 for(int i=0;i<n;++i)switch(k(0,27)){
 case 0:{int w=k(1,1900),h=k(1,1100);d.beginFrame(w,h);p.beginFrame(w,h);break;}
 case 1:case 2:case 3:{std::vector<Rml::Vertex>v(size_t(one(20)?0:k(1,60)*(one(10)?20:1)));for(auto&x:v){x.position={fl(-50,2000),fl(-50,1200)};uint32_t c=r();memcpy(&x.colour,&c,4);x.tex_coord={fl(0,1),fl(0,1)};}std::vector<int>q(size_t(one(20)?0:k(1,90)));for(auto&x:q)x=k(0,59);auto h=p.CompileGeometry(v,q);put(h);if(h)g.push_back(h);break;}
 case 4:case 5:case 6:case 7:case 8:if(!g.empty()){p.RenderGeometry(one(50)?999:g[size_t(k(0,int(g.size())-1))],{fl(-9,99),fl(-9,99)},one(50)?777:t[size_t(k(0,int(t.size())-1))]);}break;
 case 9:case 10:if(!g.empty()){size_t j=size_t(k(0,int(g.size())-1));p.ReleaseGeometry(g[j]);g.erase(g.begin()+long(j));}break;
 case 11:{Rml::Vector2i dm{0,0};auto h=p.LoadTexture(dm,srcs[k(0,11)]);put(h!=0);if(h){put(dm.x);put(dm.y);t.push_back(h);}break;}
 case 12:{Rml::Vector2i dm{k(1,20),k(1,20)};std::vector<Rml::byte>b(size_t(dm.x*dm.y*4));for(auto&c:b)c=Rml::byte(r());auto h=p.GenerateTexture(b,dm);put(h!=0);if(h)t.push_back(h);break;}
 case 13:if(t.size()>1){size_t j=size_t(k(1,int(t.size())-1));p.ReleaseTexture(t[j]);t.erase(t.begin()+long(j));}break;
 case 14:p.EnableScissorRegion(k(0,1));break;
 case 15:{int x=k(-9,500),y=k(-9,500);p.SetScissorRegion(Rml::Rectanglei::FromPositionSize({x,y},{k(0,600),k(0,600)}));break;}
 case 16:p.EnableClipMask(k(0,1));break;
 case 17:if(!g.empty())p.RenderToClipMask(Rml::ClipMaskOperation(k(0,2)),g[size_t(k(0,int(g.size())-1))],{fl(-9,99),fl(-9,99)});break;
 case 18:{if(k(0,1)){p.SetTransform(nullptr);break;}float m[16];for(auto&x:m)x=fl(-2,2);if(k(0,1)){m[3]=m[7]=0;m[15]=1;}Rml::Matrix4f q;memcpy(q.data(),m,64);p.SetTransform(&q);break;}
 case 19:p.setDynamicTexture(names[k(0,4)],{uint32_t(k(0,9))},k(1,300),k(1,300),k(0,1));break;
 case 20:put(p.usesDynamicTexture(names[k(0,4)]));put(p.draws());put(p.linear());if(one(4))put(p.setLinear(k(0,1)));break;
 case 21:{int o=k(0,3);if(o==0){if(!lin.ready())put(lin.init(d));}else if(o==1){int w=k(0,9)*64,h=k(0,9)*64;put(lin.beginLayer(w,h));}else if(o==2){if(lin.ready())lin.composite({uint32_t(k(0,3))},{uint32_t(k(0,3))},k(1,99),k(1,99),k(0,1));}else if(one(5))lin.shutdown();break;}
 case 22:{int o=k(0,5);if(o<2)put(fonts.addFont(fd[one(9)],one(3)?"":"Ui"+std::to_string(k(0,2)),Rml::Style::FontStyle(k(0,1)),Rml::Style::FontWeight(k(0,3)*300)));else if(o==2&&one(3)){auto&h=help[size_t(k(0,1))];put(fonts.addFallbackFont(h.second,h.first));}else if(o==3&&one(3)){auto&h=help[size_t(k(0,1))];bool bad=one(4);fonts.addLazyFallbackFont(h.first+(bad?"x":""),[&h,bad](std::string&o){if(bad)return false;o=h.second;return true;});}else put(fonts.hasFallbackFont(help[size_t(k(0,1))].first));break;}
 case 23:{auto f=fonts.GetFontFaceHandle("uI"+std::to_string(k(0,3)),Rml::Style::FontStyle(k(0,1)),Rml::Style::FontWeight(k(0,9)*100),k(0,9)*k(1,5));put(f!=0);if(f){size_t j=std::find(faces.begin(),faces.end(),f)-faces.begin();put(j);if(j==faces.size())faces.push_back(f);auto&m=fonts.GetFontMetrics(f);for(float x:{float(m.size),m.ascent,m.descent,m.line_spacing,m.x_height,m.underline_position,m.underline_thickness})put(x);}break;}
 case 24:if(!faces.empty()){int f=k(0,int(faces.size())-1);Rml::FontEffectList l;int c=k(0,3);for(int q=0;q<c;++q)l.push_back(fx[size_t(k(0,int(fx.size())-1))]);auto e=fonts.PrepareFontEffects(faces[size_t(f)],l);std::pair<int,Rml::FontEffectsHandle>x{f,e};size_t j=std::find(sets.begin(),sets.end(),x)-sets.begin();put(j);if(j==sets.size())sets.push_back(x);}break;
 case 25:if(!faces.empty()){Rml::String en="en";Rml::TextShapingContext c{en};c.letter_spacing=fl(0,3);int f=k(0,int(faces.size())-1),w=k(0,9),b=k(0,1)?0:k(32,100);put(fonts.GetStringWidth(faces[size_t(f)],texts[w],c,Rml::Character(b)));put(fonts.GetVersion(faces[size_t(f)]));}break;
 default:if(!faces.empty()){Rml::String en="en";Rml::TextShapingContext c{en};c.letter_spacing=fl(0,3);int f=k(0,int(faces.size())-1);Rml::FontEffectsHandle e=0;if(!sets.empty()&&k(0,1)){auto&s=sets[size_t(k(0,int(sets.size())-1))];f=s.first;e=s.second;}Rml::TexturedMeshList l;float x=fl(-9,300),y=fl(-9,300);uint32_t q=r();Rml::ColourbPremultiplied col;memcpy(&col,&q,4);float o=k(0,8)/8.f;int w=k(0,9);
   put(fonts.GenerateString(rm,faces[size_t(f)],e,texts[w],{x,y},col,o,c,l));put(fonts.GetVersion(faces[size_t(f)]));for(auto&m:l){auto dm=m.texture.GetDimensions();put(dm.x);put(dm.y);uint64_t h=7;for(auto&v:m.mesh.vertices){uint32_t z[5];memcpy(z,&v,20);for(auto y:z)h=h*1099511628211u^y;}for(int y:m.mesh.indices)h=h*1099511628211u^unsigned(y);put(h);}}
 }
 for(auto h:g)p.ReleaseGeometry(h);fonts.ReleaseFontResources();}
 lin.shutdown();p.shutdown();}
int main(int c,char**a){Files fi;Sys sy;Rml::SetFileInterface(&fi);Rml::SetSystemInterface(&sy);files["ui/p.png"]=slurp("@REPO@/engine/assets/materials/terrain/textures/checkerboard_basecolor_repeat.png");files["ui/bad.png"]="nope";files["empty"]="";
 int bad=0;double to=0,tn=0;using C=std::chrono::steady_clock;long len=0,calls=0;int n=c>3?atoi(a[3]):150;
 for(int s=atoi(a[1]);s<atoi(a[2]);++s){r.seed(s*7+1);Dev A,B;gfx::Backend bs[]={gfx::Backend::GLES3,gfx::Backend::GL33,gfx::Backend::Metal,gfx::Backend::Vulkan};A.about.backend=B.about.backend=bs[k(0,3)];A.about.renderTargetFlipY=B.about.renderTargetFlipY=k(0,1);A.about.clipDepthZeroToOne=B.about.clipDepthZeroToOne=k(0,1);A.fails=B.fails=one(5)?k(1,100):0;A.dice=B.dice=s*77;
  auto t0=C::now();run<uiold::UiRenderer,uiold::UiFontEngine,uiold::UiLinearComposite>(s,A,n);auto x=lg;auto t1=C::now();if(getenv("NEMI_TRACE"))fprintf(stderr,"=====\n");run<ui::UiRenderer,ui::UiFontEngine,ui::UiLinearComposite>(s,B,n);auto t2=C::now();to+=(t1-t0).count();tn+=(t2-t1).count();len+=long(x.size());calls+=long(A.calls);
  if(x!=lg||A.hash!=B.hash||A.gone!=B.gone){if(++bad<=3){size_t p=0;while(p<x.size()&&p<lg.size()&&x[p]==lg[p])++p;size_t q=p>60?p-60:0;printf("seed %d calls %llu %llu at %zu\nOLD %s\nNEW %s\n",s,(long long)A.calls,(long long)B.calls,p,x.substr(q,160).c_str(),lg.substr(q,160).c_str());}}}
 printf("%d differ, %ld bytes, %ld calls, old %.1f new %.1f ms\n",bad,len,calls,to/1e6,tn/1e6);fflush(stdout);_exit(0);}
