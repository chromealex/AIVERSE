#include "engine/services/Telemetry.h"
#include "engine/platform/Plugins.h"
#include <filesystem>
#include <fstream>
#include <random>
#include <iostream>
using namespace nemi; using namespace std; namespace fs=std::filesystem;
static mt19937_64 g; static int R(int n){return int(g()%uint64_t(n));}
int main(int c,char**v){ int from=atoi(v[1]),to=atoi(v[2]); string dir=string(v[3])+"/t"; 
 for(int s=from;s<to;s++){ g.seed(s); fs::remove_all(dir); telemetry::resetForTests(); telemetry::setStorageDir(dir);
  static const char* iv[]={"5","\"40\"","\" 31.5\"","null","true","1e9","{}","30.25","\"\"","-1"}; static const char*ep[]={"https://e/r","http://localhost:1/","http://a/","","ftp://x"};
  string conf=string("{\"endpoint\":\"")+ep[R(5)]+"\",\"key\":"+(R(2)?"\"k\"":"12")+",\"intervalSec\":"+iv[R(10)]+"}"; auto cf=telemetry::Config::parse(conf); cout<<conf<<" "<<cf.endpoint<<" "<<cf.key<<" "<<cf.intervalSec<<"\n";
  if(cf.endpoint.empty())cf.endpoint="https://e/r"; cf.maxQueueFiles=size_t(1+R(6)); 
  if(R(3)==0){fs::create_directories(dir);ofstream(dir+"/consent.json")<<(R(2)?"{\"asked\":1,\"optIn\":\"true\"}":R(2)?"{\"asked\":false,\"optIn\":true}":"{bad");} else telemetry::setOptIn(R(9));
  cout<<telemetry::optedIn()<<telemetry::asked(); {ifstream f(dir+"/consent.json");string t;getline(f,t);cout<<t<<"\n";}
  if(R(2)){fs::create_directories(dir+"/queue");for(auto n:{"0000000012-crash.json","0000000007-interval.json","x.txt","abc.json"})ofstream(dir+"/queue/"+n)<<"old "<<n;}
  vector<function<void(int)>> waiting; string id; auto mask=[&](string t){for(size_t p;(p=t.find(id))!=string::npos;)t.replace(p,id.size(),"ID");return t;}; bool can=R(12);
  telemetry::DeviceInfo d; d.platform="linux";d.model="m /a/b";d.cpuCores=4; vector<pair<string,string>> sent;
  telemetry::Session S(cf,{"g","1",R(2)?"":"e","b"},d,[&](const string&u,const vector<pair<string,string>>&h,const string&b,function<void(int)>done){ if(!can)return false; cout<<"send "<<u<<h.size()<<" "<<mask(b)<<"\n"; static const int st[]={200,204,400,429,408,500,0,302,-5,200}; if(R(3))done(st[R(10)]);else waiting.push_back(done); return true;}); id=S.id();
  double t=R(1000)/7.0; bool slow=false;
  for(int i=0;i<3000;i++){ if(R(700)==0)slow=!slow; double ms=R(50)==0?(double[]){0,-1,NAN,INFINITY,1500,999.9,33.4}[R(7)]:(slow?30:15)+R(100)/9.0; S.frame(ms); t+=ms>0&&ms<2000?ms/1000*(1+R(3)):0.01;
   if(R(400)==0)t+=R(700); S.update(t,R(300)?function<telemetry::VitalsSample()>([&]{telemetry::VitalsSample q; if(R(5)){q.rssMiB=100+R(1000)/3.0;} if(R(5))q.availMiB=R(9000)/7.0; q.thermal=telemetry::Thermal(R(3)?2:R(5)); return q;}):function<telemetry::VitalsSample()>());
   if(!waiting.empty()&&R(40)==0){waiting.front()(R(2)?200:503);waiting.erase(waiting.begin());}
   if(R(600)==0){telemetry::CrashRecord k;k.type="signal";k.name="S"+to_string(i);k.message="at /x/y";k.frames={"a+0x1 /u/b"};S.addCrash(k);}
   if(R(900)==0)S.flush(t); if(R(2500)==0)telemetry::setOptIn(R(4));
   if(R(60)==0){cout<<mask(S.statusJson())<<S.throttledNow()<<int(S.thermal());for(auto&n:S.queuedFiles())cout<<" "<<n;cout<<"\n"; auto z=S.status();cout<<z.active<<z.sentReports<<z.failedSends<<z.queued<<z.lastStatus<<"\n"; if(R(5)==0)cout<<mask(S.intervalPreview())<<"\n";}
  } } }
