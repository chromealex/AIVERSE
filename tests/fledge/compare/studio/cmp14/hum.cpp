#include "apps/editor/fledge/EditorOps.h"
#include <iostream>
#include <random>
#include <filesystem>
#include <optional>
#include <map>
#include <cmath>
#include <limits>
using namespace nemi;namespace fs=std::filesystem;
static std::mt19937 g(4);static int r(int n){return int(g()%unsigned(n));}
static std::string any(std::initializer_list<const char*> l){return l.begin()[r(int(l.size()))];}
static std::string val(){return any({"0","1","0.05","0.01","-1","0.25","0.3","1.5","true","false","null","\"push\"","\"pull\"","\"\"","\"x\"","[1,2,3]","[1,2]","[1,2,\"a\"]","\"face\"","7","4294967295"});}
struct Entry{std::string guid,importer;};
struct Cat{std::map<std::string,Entry> all;std::optional<Entry> byPath(const std::string& p)const{auto i=all.find(p);if(i==all.end())return {};return i->second;}} catalog;
static Json rule(const char* w,const Json& p){return fledge::editorStep("human_requests",w,p)["result"];}
struct Sculpt{bool armed=false,pull=false,symmetry=true;float radius=.1f,strength=.05f;};
static long bad=0,right=0,wrong=0;
template<class A,class B>static void both(const std::string& w,A a,B b){auto run=[](auto& f){try{return f();}catch(const std::exception& e){return std::string("!")+e.what();}};auto x=run(a),y=run(b);(x[0]=='!'?wrong:right)++;if(x!=y&&bad++<8)std::cout<<w<<"\n old "<<x<<"\n new "<<y<<"\n";}
int main(){catalog.all={{"a.glb",{"g1","model"}},{"b.png",{"g2","texture"}},{"d.txt",{"g3","data"}}};
 for(int i=0;i<40000;++i){
  Json params=Json::parse("{\"type\":"+any({"\"hero\"","\"1a\"","\"\"","\"a b\"","\"A_9\"","\"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\"","\"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\"","3"})+",\"path\":"+any({"\"a.glb\"","\"x/a.gltf\"","\"/a.glb\"","\"../a.glb\"","\"\"","\"x/.glb\"","\"a.png\"","\"a.glb/\""})+",\"name\":"+any({"\"\"","\"Bob\"","1"})+"}");
  both("type "+params.dump(-1),[&]{
#include "type.inc"
   return std::string("ok");},[&]{rule("type",params);return std::string("ok");});
  const bool known=r(2);const std::string viewPath="content/a.glb";both("record "+params.dump(-1),[&]{const std::string type=params.getStr("type");struct{struct{struct{int k;int findType(const std::string&)const{return k;}}rules;}project;}ws_{{{known?1:-1}}};
#include "record.inc"
   return args.dump(-1);},[&]{auto args=Json::object();args.set("type",params["type"]);if(!params["type"].isString())args.set("type",Json::string(""));args.set("name",Json::string(params.getStr("name")));args.set("model",Json::string(viewPath));args.set("known",Json::fromBool(known));return rule("record",args).dump(-1);});
  std::string ds="{";if(r(4))ds+="\"format\":\"q\",";ds+="\"clips\":[";int m=r(40)?r(4):64;for(int k=0;k<m;++k){if(k)ds+=",";ds+="{\"name\":"+any({"\"a\"","\"b\"","\"c\""})+(r(2)?",\"file\":\"f.glb\"":"")+"}";}ds+="]}";
  Json p2=Json::parse("{\"name\":"+any({"\"a\"","\"b\"","\"n\"","\"\"","\"aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\""})+",\"clip\":"+any({"\"\"","\"Run\""})+",\"beside\":\"../f.glb\"}");
  auto put=[&](Json doc){Json a=Json::object();a.set("doc",doc);a.set("name",Json::string(p2.getStr("name")));a.set("clip",p2["clip"]);a.set("beside",p2["beside"]);a.set("file",Json::string("f"));a.set("there",Json::fromBool(true));return a;};
  {const auto& params=p2;both("add "+ds+p2.dump(-1),[&]{Json doc=Json::parse(ds);const std::string name=params.getStr("name");
#include "clip0.inc"
#include "add.inc"
   return doc.dump(-1);},[&]{return rule("clip_add",put(Json::parse(ds))).dump(-1);});
  both("rem "+ds+p2.dump(-1),[&]{Json doc=Json::parse(ds);
#include "clip0.inc"
#include "rem.inc"
   return doc.dump(-1);},[&]{return rule("clip_remove",put(Json::parse(ds))).dump(-1);});
  both("list "+ds,[&]{Json doc=Json::parse(ds);
#include "clip0.inc"
#include "list.inc"
   return result.dump(-1);},[&]{return rule("clip_list",put(Json::parse(ds))).dump(-1);});}
  {std::string s="{";for(const char* k:{"enabled","radius","strength","mode","symmetry"})if(r(2))s+=(s.size()>1?",\"":"\"")+std::string(k)+"\":"+val();const Json params=Json::parse(s+"}");const bool face=r(2);Sculpt sculpt_;sculpt_.armed=r(4)==0;auto show=[](const Sculpt& q){return std::to_string(q.armed)+std::to_string(q.pull)+std::to_string(q.symmetry)+" "+std::to_string(q.radius)+" "+std::to_string(q.strength);};
  both("brush "+s,[&]{
#include "brush.inc"
   return show(next);},[&]{auto next=sculpt_;Json a=Json::object();a.set("params",params);a.set("armed",Json::fromBool(sculpt_.armed));a.set("face",Json::fromBool(face));const auto change=rule("brush",a);
    next.armed=change.getBool("armed",next.armed);next.pull=change.getBool("pull",next.pull);next.symmetry=change.getBool("symmetry",next.symmetry);if(change.has("radius"))next.radius=float(change["radius"].toDouble());if(change.has("strength"))next.strength=float(change["strength"].toDouble());return show(next);});}
  {std::string v=val();const Json params=Json::parse("{\"key\":"+v+"}");double lo=r(2)?0:.05,hi=r(2)?1:double(std::numeric_limits<uint32_t>::max());both("bounded "+v,[&]{const auto& q=params["key"];if(!q.isNumber()||!std::isfinite(q.toDouble())||q.toDouble()<lo||q.toDouble()>hi)throw std::invalid_argument("Human Creator: invalid key");return std::string("ok");},[&]{Json a=Json::object();a.set("params",params);a.set("key",Json::string("key"));a.set("low",Json::number(lo));a.set("high",Json::number(hi));rule("bounded",a);return std::string("ok");});
   both("revision "+v,[&]{const auto& rev=params["key"];if(!rev.isNumber()||rev.toDouble()<0||rev.toDouble()!=double(rev.integer()))throw std::invalid_argument("Invalid appearance revision");return std::to_string(rev.integer());},[&]{Json a=Json::object();a.set("revision",params["key"]);return std::to_string(rule("revision",a).integer());});
   both("shift "+v,[&]{const auto& t=params["key"];if(!t.isArray()||t.size()!=3||!t[0].isNumber()||!t[1].isNumber()||!t[2].isNumber())throw std::invalid_argument("Human Creator: translation must be [x,y,z]");return std::string("ok");},[&]{Json a=Json::object();a.set("translation",params["key"]);rule("shift",a);return std::string("ok");});}
  {std::string s="{";if(r(2))s+="\"sockets\":[{\"scale\":[1,1,2]},{}],";s+="\"items\":[";for(int k=r(3);k-->0;){s+="{\"id\":\"i\",\"asset\":"+any({"\"a.glb\"","\"a.glb\"","\"a.glb\"","\"a.glb\"","\"b.png\"","\"no\""})+(r(2)?",\"scale\":[2,2,2]":"")+(r(2)?",\"finish\":\"m\"":"")+",\"masks\":["+(r(2)?"{\"texture\":"+any({"\"b.png\"","\"b.png\"","\"d.txt\"","\"no\""})+"}":"")+"]}"+(k?",":"");}s+="]}";
  both("recipe "+s,[&]{Json recipe=Json::parse(s);
#include "recipe.inc"
   return recipe.dump(-1);},[&]{Json a=Json::object(),as=Json::object();for(auto&[k,e]:catalog.all){Json row=Json::object();row.set("guid",Json::string(e.guid));row.set("importer",Json::string(e.importer));as.set(k,row);}a.set("assets",as);a.set("recipe",Json::parse(s));return rule("recipe",a).dump(-1);});}
 }
 std::cout<<right<<" right "<<wrong<<" refused, differ "<<bad<<"\n";return bad!=0;}
