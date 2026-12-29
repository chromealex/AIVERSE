#include <chrono>
#include <cstdio>
using namespace nemi; using namespace nemi::spectra;
template<class F> static double best(int n,F f){double b=1e9;for(int k=0;k<9;++k){auto t=std::chrono::steady_clock::now();for(int i=0;i<n;++i)f();b=std::min(b,std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count()/n);}return b;}
void RUN(const std::string& field,const std::string& gas){
 volatile bool z;volume::Config c;volume::Material m;volume::Source s;volume::AuthoredLight l;
 auto hide=[](void*p){asm volatile(""::"r"(p):"memory");};
 double a=best(20000,[&]{hide(&c);z=c.valid();}),b=best(20000,[&]{hide(&m);z=m.valid();}),d=best(20000,[&]{hide(&s);z=s.valid();});
 Json jf=Json::parse(field),jg=Json::parse(gas);functional::SceneFunctionalAsset fa;volume::Asset ga;std::string e;Json o;
 double r=best(30,[&]{functional::readFunctionalAsset(jf,fa,e);}),w=best(30,[&]{functional::writeFunctionalAsset(fa,o,e);}),g=best(100,[&]{volume::readAsset(jg,ga,e);});
 printf("%s: valid box %.0f look %.0f source %.0f ns; read field %.0f us, write %.0f us, read gas %.1f us\n",NAME,a,b,d,r/1e3,w/1e3,g/1e3);}
#include <fstream>
#include <sstream>
void RUN(){for(const char*n:{"moving_smoke_trail","fire_smoke_v2"}){std::ifstream f("@REPO@/examples/spectrafx/"+std::string(n)+".vfx.json");std::stringstream s;s<<f.rdbuf();Json j=Json::parse(s.str());volume::PresentationGraph g;std::vector<std::string> e;bool ok=false;double t=best(100,[&]{ok=volume::compilePresentationGraph(j,Json::object(),g,e);});printf("%s graph %s: %.1f us %d\n",NAME,n,t/1e3,ok);}}
