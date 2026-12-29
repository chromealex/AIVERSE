#include "try_splash.h"
#include "tests/fledge/trace_device.h"
#include "engine/splash/SplashBoot.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/flat_quads.h"
#include "engine/atlas/AtlasFormat.h"
#include <random>
#include <bit>
#include <chrono>
using namespace nemi;using namespace nemi::splash;
struct Dev:TraceDevice{void beginFrame(int w,int h)override{fbW_=w;fbH_=h;}};
std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}bool one(int n){return k(1,n)==1;}double pick(std::initializer_list<double>l){return *(l.begin()+k(0,int(l.size())-1));}
std::string num(double x){char b[40];snprintf(b,40,"%g",x);return b;}
std::string pic(){if(one(12))return "gone.png";if(one(300))return "p"+std::to_string(k(2040,2100))+"_"+std::to_string(k(1,9))+"_"+std::to_string(k(1,9))+".png";return "p"+std::to_string(k(1,20))+"_"+std::to_string(k(1,20))+"_"+std::to_string(k(1,9))+".png";}
std::string str(std::string s){return "\""+s+"\"";}
std::string col(){static const char*c[]={"\"#f00\"","\"#12345678\"","\"#abcd\"","[0.1,0.5,1]","[0.1,0.5,1,0.3]"};return one(40)?"\"red\"":c[k(0,4)];}
std::string anim(){if(k(0,1)){std::string s="[";int n=k(0,4);for(int i=0;i<n;++i){s+=(i?",":"")+std::string("{\"t\":")+num(k(0,20)/10.);for(const char*p:{"opacity","scale","x","y","rotate"})if(k(0,1))s+=",\""+std::string(p)+"\":"+num(k(-3,20)/10.);if(k(0,1))s+=std::string(",\"ease\":")+(one(40)?"\"zip\"":k(0,1)?"\"in\"":k(0,1)?"\"out\"":"\"inOut\"");s+="}";}return s+"]";}
 return "{\"fadeIn\":"+num(k(0,9)/10.)+",\"fadeOut\":"+num(k(0,9)/10.)+",\"rotate\":"+num(k(-9,9))+",\"pulse\":"+(k(0,1)?"0.1":"{\"amount\":0.2,\"period\":0.7}")+(k(0,1)?",\"slide\":\"left\"":"")+(k(0,1)?",\"zoom\":0.5":"")+"}";}
std::string layer(bool own){std::string s;int w=k(0,9);if(w<6)s="\"image\":"+str(one(6)?"engine/branding/splash_engine.png":pic());else if(w<8){s="\"frames\":[";int n=k(1,5);for(int i=0;i<n;++i)s+=(i?",":"")+str(pic());s+="]";}else s="\"sheet\":"+str("p"+std::to_string(k(8,40))+"_"+std::to_string(k(8,40))+"_3.png")+",\"frame\":["+num(k(1,9))+","+num(k(1,9))+"],\"count\":"+num(k(1,9));
 if(!own){if(k(0,1))s+=",\"start\":"+num(k(0,20)/10.);if(k(0,1))s+=",\"duration\":"+num(k(0,30)/10.);if(k(0,1))s+=",\"animation\":"+anim();}if(k(0,1))s+=",\"scale\":"+num(k(1,20)/10.);if(k(0,1)){static const char*f[]={"contain","cover","center","stretch"};s+=",\"fit\":"+str(one(40)?"squash":f[k(0,3)]);}if(k(0,2)==0)s+=",\"fps\":"+num(k(1,30));if(!own&&one(3))s+=",\"loop\":false";return s;}
std::string block(int depth=0){if(one(12)){static const char*c[]={"null","true","false","\"default\"","\"none\"","\"engine\"","\"off\"","\"what\"","5","[]","{}"};return c[k(0,10)];}
 std::string s="{\"_\":0";if(one(3))s+=",\"base\":"+std::string(one(20)?"\"mine\"":k(0,1)?"\"engine\"":"\"default\"");if(one(20))s+=",\"enabled\":"+std::string(k(0,1)?"true":"false");if(k(0,1))s+=",\"background\":"+col();if(one(3))s+=","+layer(true);
 if(k(0,2)){s+=",\"logos\":[";int n=k(0,4);for(int i=0;i<n;++i)s+=(i?",{":"{")+layer(false)+"}";s+="]";}
 if(k(0,2))s+=",\"minSeconds\":"+num(k(-1,20)/10.);if(one(3))s+=",\"maxSeconds\":"+num(k(0,20)/10.);if(k(0,1))s+=",\"loop\":true";if(one(4))s+=",\"skippable\":false";if(k(0,1))s+=",\"fadeOut\":"+num(k(-1,6)/10.);
 if(one(8))s+=",\"progress\":"+std::string(one(9)?"3":k(0,1)?"true":"false");else if(k(0,1)){static const char*p[]={"bottom","top","center"};s+=",\"progress\":{\"color\":"+col()+",\"track\":"+col()+",\"position\":"+str(one(40)?"left":p[k(0,2)])+",\"width\":"+num(k(0,12)/10.)+",\"height\":"+num(k(0,70))+"}";}
 if(!depth&&one(3))s+=",\"mapLoading\":"+(k(0,1)?block(1):std::string("\"same\""));return s+"}";}
bool readp(const std::string&p,std::string&o){int w,h,s;if(sscanf(p.c_str(),"p%d_%d_%d.png",&w,&h,&s)!=3)return false;o="P7";o.append((char*)&w,4);o.append((char*)&h,4);for(int i=0;i<w*h*4;++i)o+=char(((i*37)>>3)+s*i&255);return true;}
namespace nemi::atlas{bool decodeImageFile(const std::string&b,Image&o){int w,h;memcpy(&w,&b[2],4);memcpy(&h,&b[6],4);o.width=w;o.height=h;o.rgba.assign(b.begin()+10,b.end());return true;}}
std::string lg;void put(const std::string&s){if(!lg.empty()||true)lg+=s+"\n";}long bits(float f){return std::bit_cast<uint32_t>(f);}
std::string oldRun(const Json&v0,bool maps,const std::vector<double>&K,const std::vector<double>&f,gfx::Device&d){lg.clear();std::vector<int>calls((size_t)K[1]);int more=0;Boot::Hooks h;h.steps=int(K[1]);
 h.stepUntil=[&](gfx::Device&,int i){++calls[i];put("s"+std::to_string(i));return calls[i]>=int(K[8+3*i]);};h.weight=[&](int i){return float(K[9+3*i]);};h.stepProgress=[&](int i){return float(calls[i])/float(K[10+3*i]);};
 h.frame=[&](gfx::Device&,double t){put("f"+std::to_string(bits(float(t))));};h.overlay=[&](gfx::Device&,double t,float p,int s){put("o"+std::to_string(bits(float(t)))+" "+std::to_string(bits(p))+" "+std::to_string(s));};h.overlayFades=K[5]!=0;
 if(K[3]!=0)h.moreProgress=[&]{return float(more)/7.f;};h.moreLoading=[&]{return ++more<int(K[2]);};h.afterLoad=[&]{put("loaded");};h.handOver=[&]{put("over?");return K[4]!=0;};h.pixelScale=[&]{return float(K[6]);};
 Json v=v0;if(maps&&v.isObject()&&v.has("mapLoading")&&v["mapLoading"].str()!="same")v=Json(v["mapLoading"]);
 Boot b;b.init(d,v,Boot::Mode(int(K[0])),readp,std::move(h));std::string first=b.error_.empty()?"":b.error_+"\n";if(!b.screen_.error().empty())first+="splash: "+b.screen_.error()+"\n";
 lg=first+lg;auto notes=[&]{};
 for(size_t i=0;i<f.size()/4;++i){d.beginFrame(int(f[4*i+2]),int(f[4*i+3]));if(f[4*i+1]!=0)b.skip();
  // warnings go to stderr in the old one
  auto before=lg.size();bool was=b.loading();b.frame(d,f[4*i]);if(was&&!b.loading()){auto at=lg.find("loaded",before);std::string n;for(auto&w:b.screen_.warnings_)n+=w+"\n";lg.insert(at,n);}
  put(std::to_string(int(b.phase_))+" "+std::to_string(b.step_)+" "+std::to_string(bits(b.opacity())));
  bool has=b.mode_!=Boot::Mode::Off&&!b.off_;if(has)put(std::to_string(bits(b.screen_.shown_))+" "+std::to_string(bits(b.screen_.timeline_))+" "+std::to_string(bits(b.screen_.elapsed_)));}
 b.shutdown();if(!lg.empty())lg.pop_back();return lg;}
int main(int c,char**a){int bad=0,off=0;std::map<std::string,int>seen;double to=0,tn=0;using C=std::chrono::steady_clock;
 for(int s=atoi(a[1]);s<atoi(a[2]);++s){r.seed(s);std::string text=block();bool maps=one(4);std::vector<double>K={double(one(9)?2:k(0,1)),double(k(0,5)),double(k(0,6)),double(k(0,1)),double(one(8)),double(k(0,1)),pick({1,2,1.5}),0};for(int i=0;i<int(K[1]);++i){double n=k(1,4);K.push_back(n);K.push_back(pick({1,2,.5,0}));K.push_back(n);}
  std::vector<double>f;int n=k(1,90);double w=k(0,20)*64,h=k(0,20)*48;for(int i=0;i<n;++i){if(one(30)){w=k(0,1300);h=k(0,900);}f.push_back(pick({1/60.,1/30.,.1,0.03,0}));f.push_back(one(40));f.push_back(w);f.push_back(h);}
  int fails=one(5)?k(1,300):0;Dev A,B;A.fails=B.fails=fails;A.dice=B.dice=s*77;
  Json v=Json::parse(text);auto t0=C::now();std::string x=oldRun(v,maps,K,f,A);auto t1=C::now();
  std::string y;{gfx::DeviceDoor door(B);const char*sh[]={render::flat_quads::splash::kVertex,render::flat_quads::splash::kFragment,render::flat_quads::splash::kMetal};fl_str t[3];for(int i=0;i<3;++i)t[i]={(char*)sh[i],(int64_t)strlen(sh[i])};fl_str out{};
   fl_fn_int_int__void bf{+[](void*e,int w,int h){((Dev*)e)->beginFrame(w,h);},(void*)&B};
   int rc=try_splash_run(door.door(),{(char*)text.data(),(int64_t)text.size()},maps,{t,3},{K.data(),(int64_t)K.size()},{f.data(),(int64_t)f.size()},bf,&out);y=rc?std::string("RC ")+try_splash_error():std::string(out.ptr,out.len);}
  auto t2=C::now();to+=(t1-t0).count();tn+=(t2-t1).count();for(size_t p=0;(p=x.find("splash",p))!=x.npos;){auto e=x.find('\n',p);++seen[x.substr(p,std::min(e-p,size_t(50)))];p=e==x.npos?e:e;}
  if(x!=y||A.hash!=B.hash){if(++bad<=3){size_t p=0;while(p<x.size()&&p<y.size()&&x[p]==y[p])++p;size_t q=x.rfind('\n',p?p-1:0);q=q==x.npos?0:q;printf("seed %d calls %llu %llu mode %g\n%s\nOLD %s\nNEW %s\n",s,(long long)A.calls,(long long)B.calls,K[0],text.c_str(),x.substr(q,200).c_str(),y.substr(q,200).c_str());}}else off+=int(A.calls);}
 printf("%d differ; %d device calls; old %.1f new %.1f ms\n",bad,off,to/1e6,tn/1e6);if(c>3)for(auto&[k,n]:seen)printf("%6d %s\n",n,k.c_str());}
