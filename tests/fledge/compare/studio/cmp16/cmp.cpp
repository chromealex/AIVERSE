#include "engine/data/Json.h"
#include "engine/fledge/PatchPayloads.h"
#include "engine/fledge/ObjectEdits.h"
#include "engine/sim/LiveEdit.h"
#include "engine/sim/PersistentEcs.h"
#include <charconv>
#include <cstdio>
#include <functional>
#include <map>
#include <optional>
#include <random>
using namespace nemi;
std::mt19937_64 rng(5);int64_t R(int64_t n){return int64_t(rng()%uint64_t(n));}
struct Fake{
 struct W{bool alive(Entity e)const{return e.index<5;}}w;std::vector<LiveEditField> f;std::vector<int> pl;bool rem=true,sp=true;
 struct P{std::map<std::string,PersistentEcsRegistry::ComponentValue> now,def;std::map<std::string,int> st;
  EntityComponent componentValue(const W&,const std::string& id,Entity,PersistentEcsRegistry::ComponentValue& o)const{auto i=st.find(id);if(i==st.end())return EntityComponent::Failed;if(i->second){o=now.at(id);return EntityComponent::Present;}o={};return EntityComponent::Absent;}
  bool componentDefault(const std::string& id,PersistentEcsRegistry::ComponentValue& o)const{auto i=def.find(id);if(i==def.end())return false;o=i->second;return true;}}p;
 const W& world()const{return w;}const P& persistentEcs()const{return p;}const std::vector<int>& players()const{return pl;}bool liveEditCanRemove()const{return rem;}bool liveEditCanSpawn()const{return sp;}
 const LiveEditField* liveEditField(const std::string& c,const std::string& n)const{for(auto& x:f)if(x.component==c&&x.field==n)return &x;return nullptr;}};
namespace old_{using Simulation=Fake;
#include "old.inc"
}
namespace new_{using Simulation=Fake;
#include "new.inc"
}
std::string pick(std::initializer_list<const char*> l){return *(l.begin()+R(int64_t(l.size())));}
std::string number(){switch(R(9)){case 0:return "0";case 1:return std::to_string(R(300));case 2:return "-"+std::to_string(R(70000));case 3:return pick({"1.5","-0.00001","3.14159265358979","0.000007629394531","1e3","140737488355327","140737488355327.99999","140737488355328","-140737488355327.5","1.0","2.000","-0","-0.0"});case 4:return std::to_string(int64_t(rng()));case 5:return std::to_string(rng());case 6:return pick({"9223372036854775807","-9223372036854775808","-9223372036854775809","18446744073709551615","18446744073709551616","255","256","-128","-129","65535","65536","-32768","4294967295","4294967296"});case 7:return std::to_string(double(R(2000000)-1000000)/1000);default:return std::to_string(R(4));}}
std::string any(){switch(R(12)){case 0:return "null";case 1:return "true";case 2:return "\"x\"";case 3:return "[]";case 4:return "{}";default:return number();}}
std::string list(int n){std::string s="[";for(int i=0;i<n;++i)s+=(i?",":"")+(R(25)?number():any());return s+"]";}
std::string str(std::string s){return "\""+s+"\"";}
std::string hexs(){std::string s;for(int i=0,n=int(R(12));i<n;++i)s+=pick({"0","a","f","9","3","7","c"});if(R(3))s.resize(s.size()/2*2);if(R(15)==0)s+=pick({"A0","g1","0"});return s;}
std::string comp(){return pick({"glow","glow","dust","dust","opaque","bare","wide","none","bad id",""});}
std::string op(bool world){std::vector<std::pair<std::string,std::string>> m;std::string k=R(30)==0?pick({"","sett","SET"}):world?(R(5)?"spawn":"set"):pick({"set","set","remove","spawn","add-component","set-component","set-component","remove-component","add-component"});if(k=="remove"&&R(3))k="set";
 if(R(50))m.push_back({"op",str(k)});
 if(k=="set"){m.push_back({"component",str(pick({"Transform","Health","Speed","No","Bad Name"}))});m.push_back({"field",str(pick({"v","v","v","w"}))});const int c=int(R(3));m.push_back({"value",c==0?list(R(8)?3:int(R(5))):number()});if(m[size_t(m.size()-3)].second=="\"Transform\""&&R(5))m.back().second=list(3);}
 else if(k=="spawn"){m.push_back({"type",str(pick({"wolf","wolf","bad name",""}))});m.push_back({"owner",R(5)?std::to_string(R(4)):any()});m.push_back({"point",list(R(12)?3:2)});}
 else if(k!="remove"&&k!=""){const auto c=comp();m.push_back({"component",str(c)});if(k!="remove-component"||R(9)==0)switch(R(9)){case 0:break;case 1:case 2:m.push_back({"hex",R(12)?str(hexs()):any()});break;case 3:case 4:case 5:m.push_back({"value",R(12)?list(c=="glow"||c=="dust"?(R(9)?4:3):c=="wide"?2:int(R(3))):any()});break;case 6:case 7:{std::string s="{";for(int i=0,n=int(R(4));i<n;++i)s+=(i?",":"")+str(std::to_string(i*2-(R(9)==0))+(R(30)?"":"x"))+":"+(R(9)?number():any());m.push_back({"slots",R(12)?s+"}":any()});break;}default:m.push_back({"hex",str("00")});m.push_back({"value",list(4)});}}
 if(R(40)==0)m.push_back({"extra","1"});if(R(60)==0&&!m.empty())m.pop_back();std::string s="{";for(size_t i=0;i<m.size();++i)s+=(i?",":"")+str(m[i].first)+":"+m[i].second;return s+"}";}
int main(int c,char** v){const long n=std::atol(v[1]);long bad=0,good=0;std::map<std::string,long> why;
 for(long i=0;i<n;++i){Fake s;s.f.resize(4);s.f[0].component="Transform";s.f[0].field="v";s.f[0].kind=LiveEditValue::Vec3;s.f[1].component="Health";s.f[1].field="v";s.f[1].kind=LiveEditValue::Integer;s.f[2].component="Speed";s.f[2].field="v";s.f[3].component="Bad Name";s.f[3].field="v";
  s.pl.resize(size_t(R(3)));s.rem=R(6);s.sp=R(6);auto value=[&](std::vector<uint8_t> w,bool t){PersistentEcsRegistry::ComponentValue x;x.widths=w;x.traced=t;size_t k=0;for(auto y:w)k+=y;if(!t)k=5;for(size_t z=0;z<k;++z)x.bytes.push_back(char(rng()));return x;};
  s.p.st={{"glow",R(6)!=0},{"dust",R(6)==0},{"opaque",R(2)},{"bare",R(2)},{"wide",R(2)}};for(auto& [id,x]:s.p.st){auto y=id=="opaque"?value({},false):id=="wide"?value({9,1},true):id=="bare"?value({},true):value({1,2,4,8},true);s.p.now[id]=y;if(id!="bare")s.p.def[id]=id=="opaque"?y:value(y.widths,true);}
  const bool world=R(4)==0;std::string t=world?"world":pick({"entity:3:1","entity:3:1","entity:3:1","entity:3:1","entity:3:1","entity:3:1","entity:3:1","entity:9:1","entity:x","world"});
  std::string j="{\"ops\":[";for(int k=0,m=R(60)?int(R(4))+(R(9)!=0):18;k<m;++k)j+=(k?",":"")+(R(60)?op(t=="world"):any());j+="]"+std::string(R(60)?"":",\"x\":1")+"}";if(R(200)==0)j=any();if(R(200)==0)j=j.substr(0,j.size()/2);if(R(500)==0)j.append(size_t(17000),' ');
  std::span<const uint8_t> b{reinterpret_cast<const uint8_t*>(j.data()),j.size()};std::string w1="-",w2="-";auto a=old_::parseObjectPatch(s,t,b,&w1);auto d=new_::parseObjectPatch(s,t,b,&w2);
  ++why[w1];good+=bool(a);if(w1!=w2||a.has_value()!=d.has_value()||(a&&*a!=*d)){if(++bad<=8)std::printf("DIFF %s | %s | %s %s\n",w1.c_str(),w2.c_str(),t.c_str(),j.substr(0,500).c_str());}
  const auto g=value({1,2,4,8,3},true);const auto o1=old_::componentSlots(g),o2=new_::componentSlots(g);std::string p1,p2;std::vector<int64_t> z;for(auto q:g.widths)z.push_back(R(3)?int64_t(rng())>>(64-8*q-(R(9)==0)):R(300)-130);if(R(9)==0)z.pop_back();const bool r1=old_::packComponentSlots(g.widths,z,p1),r2=new_::packComponentSlots(g.widths,z,p2);
  if(o1!=o2||r1!=r2||(r1&&p1!=p2)||old_::componentHex(g.bytes)!=new_::componentHex(g.bytes)){if(++bad<=8)std::printf("DIFF slots %d %d\n",r1,r2);}}
 for(auto& [k,x]:why)std::printf("%8ld %s\n",x,k.c_str());std::printf("requests %ld good %ld diff %ld\n",n,good,bad);}
