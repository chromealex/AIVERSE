#include <random>
#include <chrono>
#include <cstring>
#include <cstdio>
using namespace nemi; using namespace nemi::game;
static int R(std::mt19937& g,int n){return int(g()%unsigned(n));}
static float U(std::mt19937& g,float a,float b){return a+(b-a)*float(g()%100000)/100000.f;}
static std::string num(std::mt19937& g,float a,float b){ if(R(g,14)==0)return R(g,2)?"null":"\"x\""; char t[40]; float v=U(g,a,b); snprintf(t,40,"%.*f",R(g,5),v); return t; }
static std::string file(std::mt19937& g){ std::string s="{\"q\":0"; auto k=[&](const char* n,std::string v,int odds=3){ if(R(g,odds))return; s+=std::string(",\"")+n+"\":"+v; }; auto pick=[&](std::initializer_list<const char*> l){return std::string("\"")+*(l.begin()+R(g,int(l.size())))+"\"";};
 k("preset",pick({"fire","lava","water","gas","creep","heat","zz"}),2);k("show","false",9);k("range","["+num(g,-5,20)+","+num(g,0,90)+(R(g,9)?"]":",1]"));k("threshold",num(g,-3,40));
 std::string c="["; for(int i=R(g,6);i>0;--i){if(c.size()>1)c+=",";c+=R(g,9)==0?num(g,0,9):"["+num(g,-5,90)+","+(R(g,2)?pick({"#ff8000","#12Ab9f","#12zz45","red","#1234567"}):"["+num(g,0,1)+","+num(g,0,255)+","+num(g,0,1)+"]")+(R(g,2)?","+num(g,0,1):"")+(R(g,12)?"]":",3]");} k("colors",c+"]",2);
 k("blend",pick({"add","alpha"}));k("animate",pick({"fire","water","pulse","drift","none"}));k("speed",num(g,0,4));k("height",num(g,0,1));k("cells","true");k("fog",pick({"none","visible","explored"}));k("particles",R(g,9)?"{\"effect\":"+pick({"a","b"})+",\"above\":"+num(g,0,60)+(R(g,2)?",\"max\":"+std::to_string(R(g,300)-10):"")+",\"every\":"+num(g,-1,3)+"}":"3",2);return s+"}";}
struct Out{ std::string& o; void f(float v){uint32_t u;std::memcpy(&u,&v,4);o.append((char*)&u,4);} void d(double v){o.append((char*)&v,8);} void i(int64_t v){o.append((char*)&v,8);} };
namespace nemi::game { float GameView::heightAt(const MapGrid&,float x,float z) const {return std::floor(x*.7f)*.31f+std::floor(z*.9f)*.17f;} }
alignas(64) static char room[sizeof(GameView)];
void NAME(unsigned seed,std::string& to,double* us){ std::mt19937 g(seed); Out o{to}; const GameView& view=*reinterpret_cast<const GameView*>(room);
 GridFieldDef d; d.fixed=R(g,2);d.perPlayer=R(g,4)==0;d.def=R(g,9)==0?R(g,200000):0; if(R(g,2)){d.min=R(g,3)?0:-R(g,1000);d.max=R(g,2)?100:R(g,6000000);} d.view=Json::parse(file(g));
 auto look=GameFieldView::parseLook(d); o.d(look.lo);o.d(look.hi);o.d(look.threshold);o.d(look.particleAbove);o.f(look.speed);o.f(look.height);o.f(look.particleEvery);o.i(look.animate);o.i(look.fog);o.i(look.particleMax);o.i(look.show);o.i(look.additive);o.i(look.cells);o.o+=look.particle;stops(o,look);
 MapGrid m; m.w=1+R(g,40);m.h=1+R(g,40); FieldSceneLayer L; L.res=1<<R(g,4);L.w=(m.w+L.res-1)/L.res;L.h=(m.h+L.res-1)/L.res;L.layers=R(g,2)?1:1+R(g,8); std::vector<int32_t> v(size_t(L.w*L.h*L.layers)); const int top=d.fixed?6000000:100; for(auto& x:v)x=R(g,3)?R(g,top):0; L.v=v.data(); std::vector<uint8_t> vis(size_t(m.w*m.h)); for(auto& x:vis)x=uint8_t(R(g,3)); const auto* sight=R(g,2)?&vis:nullptr;
 GameFieldView me; me.unitScale_=d.fixed?1.0/65536.0:1.0; GameFieldView::Tex t; const bool low=R(g,2); const int s=low?2:1; t.w=(L.w+s-1)/s;t.h=(L.h+s-1)/s;t.tex.id=3; t.px.assign(size_t(t.w*t.h*4),7); t.fxSeed=uint32_t(g());
 make(me,t,L,look,sight,m,low); o.o.append((char*)t.px.data(),t.px.size()); if(look.particleMax>0)hot(me,t,L,look,sight,m,view); o.i(t.fxSeed);o.i(me.effects_.size());for(auto& e:me.effects_){o.o+=e.name;o.f(e.pos.x);o.f(e.pos.y);o.f(e.pos.z);} me.effects_.clear();
 if(R(g,10)==0){m.w=1+R(g,900);m.h=1+R(g,300);} std::vector<float> p; std::vector<uint32_t> c; mesh(me,m,view,p,c); o.o.append((char*)p.data(),p.size()*4); o.i(c.size());
 if(us){ m.w=m.h=128;L.w=L.h=128;L.res=1;L.layers=1;v.resize(128*128);for(auto&x:v)x=R(g,top);L.v=v.data();vis.assign(128*128,2);t.w=t.h=128;t.px.assign(128*128*4,0); look=GameFieldView::Look{};look.lo=0;look.hi=100;look.threshold=20;look.particleAbove=50;look.particleMax=24;look.fog=1; double best[4]={1e9,1e9,1e9,1e9}; for(int z=0;z<15;++z){auto T=[&](int i,auto f){auto A=std::chrono::steady_clock::now();f();best[i]=std::min(best[i],std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-A).count());};T(0,[&]{make(me,t,L,look,&vis,m,false);});T(1,[&]{hot(me,t,L,look,&vis,m,view);});T(2,[&]{p.clear();c.clear();mesh(me,m,view,p,c);});T(3,[&]{for(int q=0;q<100;++q)GameFieldView::parseLook(d);});}for(int i=0;i<4;++i)us[i]=best[i]; } }
