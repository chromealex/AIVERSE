#include "apps/editor/fledge/AreaEdit.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/core/SoundGenOps.h"
#include "apps/editor/core/MapDoc.h"
#include "engine/world/fledge/ProcessForms.h"
#include "engine/actor/ActorModule.h"
#include "apps/editor/core/TerraWeavePlanetCavernsDoc.h"
#include "engine/view/game/GameTerrainRender.h"
#include "engine/mechanics/TransmuteDocument.h"
#include "libraries/include/nemilib/world/WorldProcessesExtendedAuthoring.h"
#include <chrono>
#include <iostream>
#include <regex>
#include <random>
#include <functional>
#include <set>
using namespace nemi;
inline Json str(const std::string&s){return Json::string(s);} inline Json num(int64_t v){return Json::number(v);}
struct Rules{std::set<std::string> known;int findType(const std::string& t)const{return known.count(t)?1:-1;}};
struct Op{std::string name;};
static int merges=0;
struct Work{
    struct{Rules rules;Json rulesJson=Json::object(),manifest=Json::object();std::string dir="p";bool actors=false;bool actorSession()const{return actors;}} project;
    struct{editor::MapData data;std::string path="m";int edits=0;uint64_t revision=1;void beginEdit(){++edits;}void touched(){++revision;}} map;
    std::vector<Op> list;std::string calls;
    const std::vector<Op>& ops()const{return list;}
    std::string relative(const std::string& p)const{return p;}
    void log(const char*,const std::string& t){calls+=t+"\n";}
    Json call(const std::string& n,const Json& a,const char* who){merges+=n=="rules_merge";calls+=n+a.dump(-1)+who+"\n";return Json::object();}
};
template<class W> void runChange(W& ws,const Json& change){ws.call(change.getStr("op"),change["args"],"studio");}
struct Base{
#include "brush.inc"
    mutable Work ws_;SceneBrush brush_;std::set<std::string> lock,hide;std::string splineEdit_;
    const std::set<std::string>& lockedIds()const{return lock;}const std::set<std::string>& hiddenIds()const{return hide;}
    int indexFor(const std::string& id)const{for(size_t i=0;i<ws_.map.data.entities.size();++i)if("entity:@"+ws_.map.data.entities[i].id==id)return int(i);throw std::runtime_error("No such object");}
    void clearSelection(){ws_.calls+="clear;";}void dropOrdinalFlags(){ws_.calls+="drop;";}
    Json snapshot()const{return str("snapshot");}
    std::string state()const{std::string s=std::to_string(ws_.map.edits)+ws_.calls+ws_.project.rulesJson.dump(-1)+ws_.map.data.extra.dump(-1);
        for(const auto& e:ws_.map.data.entities){char b[90];snprintf(b,sizeof b,"%.9g %.9g %.9g ",e.x,e.z,e.amount);s+=b+e.id+e.type+e.extra.dump(-1)+"\n";}
        for(const auto& [a,b]:ws_.map.data.roads)s+=std::to_string(a)+"-"+std::to_string(b)+" ";return s;}
};
namespace nemi::was{
#include "old.inc"
}
namespace nemi::now{
#include "new.inc"
}
static std::mt19937 g(11);static int r(int n){return int(g()%unsigned(n));}
static std::string any(std::initializer_list<const char*> l){return l.begin()[r(int(l.size()))];}
static std::string q(const std::string& s){return "\""+s+"\"";}
static std::string val(){return any({"0","1","2","3","0.5","-1","6","24","13","14","4","0.25","0.8","0.1","60","61","-360","360","1.5","true","false","null","\"x\"","\"y z\"","[1]","1000","0.0004","-2.0005","4000000000","-0.4","16","2.7"});}
static int bad=0;static long wrong=0,fine=0;
template<class F>static void both(const std::string& what,was::S& a,now::S& b,F f){auto run=[&](auto& s){std::string o;try{o=f(s).dump(-1);}catch(const std::exception& e){o=std::string("!")+e.what();}return o;};
    std::string x=run(a),y=run(b);(x[0]=='!'?wrong:fine)++;x+="\n"+a.state();y+="\n"+b.state();if(x!=y&&bad++<6)std::cout<<what.substr(0,700)<<"\n  old "<<x.substr(0,900)<<"\n  new "<<y.substr(0,900)<<"\n";}
static void done(const char* n){std::cout<<n<<": "<<fine<<" right, "<<wrong<<" refused, differ "<<bad<<std::endl;bad=0;fine=wrong=0;}
static void setup(Base& a,Base& b,const std::function<void(Base&)>& f){auto k=g;f(a);g=k;f(b);}
static std::string area(){std::string s="{\"halfWidthCm\":"+std::to_string(r(20)?50+r(3000):r(60000))+",\"halfDepthCm\":"+std::to_string(50+r(9000));if(r(3))s+=",\"offsetXcm\":"+std::to_string(r(4000)-2000)+",\"offsetZcm\":"+std::to_string(r(15)?r(4000)-2000:99999000);if(r(30))s+=",\"enabled\":true";return s+"}";}
static void regions(Base& s){auto& d=s.ws_.map.data;for(int k=0,n=1+r(5);k<n;++k){editor::DocEntity e;e.id=std::string(1,char('a'+k));e.x=float(r(200000)-100000)/float(1+r(300));e.z=float(r(2000))/7.f;
    std::string c="{\"EvolveArea\":"+area();if(r(20))c+=",\"EvolveRegion\":{}";e.extra=Json::object();e.extra.set("components",Json::parse(c+"}"));if(!r(3))e.extra.set("worldProcessGizmo",Json::parse("{\"radiusMetres\":2.5,\"k\":1}"));if(!r(4))e.at=Json::parse("{\"body\":\"b\"}");d.entities.push_back(e);}
    if(!r(20))s.lock.insert("entity:@b");if(!r(20))s.hide.insert("entity:@a");}
static std::string whole(){return any({"1","2","3","1","5","1000000","0","1.0","7","\"2\"","1000001"});}
int main(int c,char** v){const int part=c>1?std::atoi(v[1]):0,F=c>2?std::atoi(v[2]):1;g.seed(unsigned(part*7+3));
  if(part==0){for(int i=0;i<3000*F;++i){was::S a;now::S b;setup(a,b,[](Base& s){auto& w=s.ws_;w.project.rules.known={"x","tree"};if(!r(9))w.project.dir="";if(!r(5))w.map.data.worldSpace=true;if(!r(5))w.map.data.bodies.push_back({});if(r(3))w.list={{"terraweave_caverns_paint"},{"terraweave_caverns_pick"}};
        w.map.data.detailScale=r(3);if(!r(3))w.map.data.extra.set("terraweaveSparse",Json::parse("{\"chunkMetres\":64,\"chunks\":[1,2]}"));});
      for(int n=0;n<6;++n){std::string p="{";std::set<std::string> used;for(int k=r(7);k-->0;){std::string key=any({"kind","kind","kind","armed","armed","op","op","sparseMode","chunkMetres","depthCm","terrainGrid","targetHeight","pickHeight","radius","strength","strength","layer","stamp","angle","hardness","seed","fixedTile","tile","field","regionBorders","regionLetter","fieldPlayer","fieldMode","value","type","owner","count","spread","roadType","width","scatterTypes","density","spacing","maxSlope","minHeight","maxHeight","scaleMin","scaleMax","randomYaw","scatterErase","caveMode","caveY","caveSurface","caveDepth","expectedProject"});
          if(!used.insert(key).second)continue;std::string x=val();
          if(key=="kind"&&r(20))x=q(any({"sparse","terrain","terrain","terrain","paint","tiles","region","field","objects","scatter","road","river","caverns","caverns"}));if(key=="op"&&r(20))x=q(any({"set","raise","lower","smooth","flatten","noise","erode","stamp"}));
          if(key=="armed"&&r(9))x="true";if(key=="sparseMode"&&r(5))x=q(any({"create","raise","lower"}));if(key=="terrainGrid"&&r(5))x=q(any({"auto","base","detail"}));if(key=="stamp"&&r(5))x=q(any({"crater","mesa"}));if(key=="caveMode"&&r(5))x=q(any({"carve","fill","shaft"}));
          if(key=="regionLetter"&&r(5))x=q(any({"A","Z",".","a","AB",""}));if(key=="fieldMode"&&r(5))x=q(any({"set","max"}));if(key=="scatterTypes"&&r(5))x=any({"[]","[\"x\"]","[\"tree\",\"x\"]","[\"tree\",\"no\",\"nn\"]","[1]","[\"\"]"});if(key=="expectedProject")x=q(r(4)?"p":"z")+",\"expectedMap\":\"m\"";
          if(p.size()>1)p+=",";p+=q(key)+":"+x;}
        const Json j=Json::parse(p+"}");both(p,a,b,[&](auto& s){s.brush(j);return s.sceneBrushJson();});
        both(p,a,b,[&](auto& s){return s.sceneBrushJson();});}}
    done("brush");}
  if(part==1){for(int i=0;i<12000*F;++i){was::S a;now::S b;setup(a,b,regions);
      std::string ids="[";for(int k=0,n=r(9)?2+r(2):r(5);k<n;++k){if(k)ids+=",";ids+=r(40)?q("entity:@"+std::string(1,char('a'+(r(9)?k:r(7))))):val();}ids+="]";if(!r(50))ids=val();
      std::string p="{\"entityIds\":"+ids+",\"pivot\":"+q(any({"individual","shared","shared","custom","custom",""}))+",\"axis\":"+q(any({"x","z","both","both"}));
      std::string w=p+",\"scaleNumerator\":"+(r(4)?std::to_string(1+r(20)):whole())+",\"scaleDenominator\":"+(r(4)?std::to_string(1+r(9)):whole());if(r(9))w+=",\"scaleNumeratorZ\":"+(r(4)?std::to_string(1+r(9)):whole())+",\"scaleDenominatorZ\":"+(r(4)?std::to_string(1+r(9)):whole());
      if(r(9))w+=",\"pivotXcm\":"+any({"0","-500","1200","100000000","100000001","1.5"})+",\"pivotZcm\":"+any({"0","77","-500"});
      const Json j=Json::parse(w+"}");both(w+a.state(),a,b,[&](auto& s){return s.resize(j);});
      p+=",\"deltaCm\":"+any({"0","1","-1","500","-20000","99999000","200000000","200000001","1.5","\"1\""});const Json m=Json::parse(p+"}");both(p+a.state(),a,b,[&](auto& s){return s.move(m);});
      std::string t="{\"entityId\":\"entity:@"+any({"a","a","a","b","c","z"})+"\",\"componentId\":"+q(any({"EvolveArea","EvolveArea","EvolveArea","EvolveRegion","X"}))+",\"key\":"+q(any({"bounds","halfWidthCm","halfDepthCm","offsetXcm","offsetZcm","radiusMetres"}));
      if(r(3))t+=",\"value\":"+(r(5)?std::to_string(r(9000)-4500):any({"2.5","2.50001","49","50","50000","50001","100000000","100000001","1.0","0.5","500","500.1","\"1\"","null","-100000000000"}));else t+=",\"value\":{\"offsetXcm\":"+any({"5","-7","1.5"})+",\"offsetZcm\":"+any({"0","99999990","5"})+",\"halfWidthCm\":"+any({"49","50","700"})+",\"halfDepthCm\":"+any({"300","400"})+(r(9)?"":",\"z\":1")+"}";
      if(!r(3))t+=",\"edgeSide\":"+q(any({"positive","negative","negative","x"}));if(!r(9))t+=",\"expectedRevision\":1";
      const Json o=Json::parse(t+"}");auto planet=[&](Base& s){if(i%3==0)s.ws_.map.data.bodies.push_back({});};planet(a);planet(b);
      both(t+a.state(),a,b,[&](auto& s){return s.areaSet(o);});}
    done("regions");}
  if(part==2){for(int i=0;i<20000*F;++i){was::S a;now::S b;
      setup(a,b,[](Base& s){s.ws_.project.actors=r(6);std::string j="{";for(const char* k:{"speed","types","resources","actor","techs","x","triggers"})if(r(2)){if(j.size()>1)j+=",";j+=q(k)+":"+(std::string(k)=="actor"?any({"{\"weapon\":{\"damage\":3,\"n\":\"g\"}}","{\"weapons\":[{\"damage\":3,\"n\":\"g\"},{\"magazine\":4}]}","{\"weapons\":[]}","{}","{\"tickRate\":30,\"maxPlayers\":8}"}):val());}
        s.ws_.project.rulesJson=Json::parse(j+"}");if(r(2))s.ws_.map.data.extra.set("players",Json::parse("[1,2,3,4]"));});
      const std::string sec=any({"global","document","actorSimulation","actorMovement","actorLoadout","actorLoadout","actorSimulation","other"});
      Json p=Json::object();p.set("section",str(sec));std::string orig;
      both(sec+a.state(),a,b,[&](auto& s){auto j=s.rulesDocument("studio.rulesDocument",p);orig=j.getStr("text");return j;});
      p.set("projectPath",str(r(30)?"p":"z"));p.set("original",str(orig));std::string e;
      if(sec=="actorLoadout"){e="{\"slots\":[";for(int k=0,n=r(9)?(a.ws_.project.rulesJson["actor"]["weapons"].isArray()?int(a.ws_.project.rulesJson["actor"]["weapons"].size()):1):r(4);k<n;++k){if(k)e+=",";e+=r(9)?"{"+q(any({"damage","damage","magazine","magazine","n"}))+":"+any({"3","4","5","4.0","1.5","\"x\""})+"}":any({"{}","1"});}e+="]}";}
      else if(sec.starts_with("actor")){e="{";for(const char* k:{"tickRate","maxPlayers","speed","snapshotRate","sprintSpeed"})if((sec=="actorMovement")==(std::string(k).find("peed")!=std::string::npos)&&r(2)){if(e.size()>1)e+=",";e+=q(k)+":"+any({"30","3","4","5","20","1.5","60","\"x\""});}if(!r(9))e+=std::string(e.size()>1?",":"")+"\"other\":1";e+="}";}
      else {e="{\"speed\":"+val();if(!r(4))e+=","+q(any({"types","techs","triggers","z"}))+":"+val();e+="}";}if(!r(30))e=val();
      p.set("value",Json::parse(e));both(e+a.state(),a,b,[&](auto& s){return s.rulesDocument("studio.rulesDocumentSave",p);});
      std::string path=any({"triggers","damageTable","damageTable","targeting.acquireOrder","types","types.","types.a","types.a"});for(int k=r(9);k-->0;)path+=any({".b",".b_1","[1]","[1234]","[12345]","[","]",".","-","..",".x","[0]",".y"});if(!r(200))path+=std::string(200,'a');
      std::string w=r(3)?val():any({"[1]","{\"a\":{\"b\":1}}","{\"a\":{\"b\":1,\"c\":\"x\"}}","{\"a\":1}","{}","null"});p=Json::object();p.set("path",str(path));if(r(9))p.set("value",Json::parse(w));
      both(path+w,a,b,[&](auto& s){return s.rulesSet(p);});
      if(i%4==0){was::S x;now::S y;setup(x,y,[](Base& s){for(int k=r(30);k-->0;){editor::DocEntity n;n.type=any({"a","b","c","d e","\xd1\x8f","zz"});n.owner=r(6)-1;s.ws_.map.data.entities.push_back(n);}});both("stats",x,y,[&](auto& s){return s.stats(p);});
        std::string f="{";if(r(9)){f+="\"files\":[";for(int k=0,n=r(40);k<n;++k)f+=(k?",":"")+("{\"p\":"+std::to_string(k)+",\"storedBytes\":"+std::to_string(r(20))+"}");f+="]";}const Json rep=Json::parse(f+"}");both(f,x,y,[&](auto& s){return s.estimate(rep);});}}
    std::cout<<"merges "<<merges<<"\n";done("rules");}
  if(part==3){for(int i=0;i<12000*F;++i){was::S a;now::S b;setup(a,b,[](Base& s){auto& d=s.ws_.map.data;s.ws_.project.actors=r(9);d.worldSpace=r(9);const int n=1+r(9);for(int k=0;k<n;++k){editor::DocEntity e;e.id=std::string(1,char('a'+k));e.type=any({"t","u"});e.x=float(r(3000))/7.f;e.z=float(r(5));e.amount=r(2)?-1.f:float(r(9));e.extra=Json::object();if(!r(3))e.extra.set("components",Json::parse("{\"Transform\":{\"x\":1,\"y\":2}}"));d.entities.push_back(e);}
        for(int k=r(9);k-->0;)d.roads.push_back({r(n+1)-1,r(n+2)});if(r(4))d.extra.set("spawns",Json::parse(any({"[[1,2,3],[4,5,6]]","[[1,2,3],[4,5,6]]","[[1,2]]","[[1,2,\"x\"]]"})));});
      std::string p="{\"entities\":[";const bool spawn=!r(5);if(!spawn||!r(9))for(int k=0,n=r(9);k<n;++k){if(k)p+=",";const int at=r(11)-1;p+="{\"index\":"+std::to_string(at);if(r(2))p+=",\"type\":"+q(any({"t","u"}));if(!r(4))p+=",\"removed\":true";
          if(r(4)){const auto& es=a.ws_.map.data.entities;const float bx=at>=0&&at<int(es.size())?es[size_t(at)].x:0;char t[40];snprintf(t,40,"%.7f",r(2)?bx+(r(40)-20)*.001f:r(9000)/7.);p+=std::string(",\"x\":")+t+",\"z\":"+std::to_string(r(5));}if(r(2))p+=",\"amount\":"+any({"0","1","2.005","7","-1","3"});if(r(2))p+=",\"defaultAmount\":"+any({"1","2","7"});p+="}";}
      p+="]";if(!r(60))p="{\"entities\":3";for(const char* k:{"removeDead","positions","amounts","dryRun"})if(r(2)||spawn)p+=","+q(k)+":"+(spawn&&r(9)?(std::string(k)=="dryRun"&&r(2)?"true":"false"):any({"true","false","true","1"}));
      if(spawn)p+=",\"actorSpawn\":{\"slot\":"+any({"1","2","1","3","0"})+",\"position\":"+any({"[1,2,3]","[7,8,9.5]","[1,2,3.000001]","[1,2]","[1,2,\"x\"]","[1,2,100001]","3"})+"}";
      const Json j=Json::parse(p+"}");both(p+a.state(),a,b,[&](auto& s){return s.keep(j);});}
    done("play");}
  if(part==4){auto ms=[](auto f){auto t=std::chrono::steady_clock::now();int n=0;do{f();++n;}while(std::chrono::steady_clock::now()-t<std::chrono::milliseconds(1200));return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/n;};
      was::S a;now::S b;for(Base* s:{(Base*)&a,(Base*)&b})for(int k=0;k<20000;++k){editor::DocEntity e;e.id=std::to_string(k);e.type="tree";e.x=float(k);s->ws_.map.data.entities.push_back(e);if(k)s->ws_.map.data.roads.push_back({k-1,k});}
      std::string p="{\"dryRun\":true,\"removeDead\":true,\"entities\":[";for(int k=0;k<20000;++k)p+=(k?",":"")+("{\"index\":"+std::to_string(k)+",\"type\":\"tree\",\"x\":"+std::to_string(k+k%2)+",\"z\":0"+(k%9?"":",\"removed\":true")+"}");const Json j=Json::parse(p+"]}");
      std::cout<<"keep 20000 ms "<<ms([&]{a.keep(j);})<<" -> "<<ms([&]{b.keep(j);})<<"\n";
      const Json one=Json::parse("{\"radius\":3,\"op\":\"raise\"}");std::cout<<"brush us "<<1000*ms([&]{a.brush(one);a.sceneBrushJson();})<<" -> "<<1000*ms([&]{b.brush(one);b.sceneBrushJson();})<<"\n";
      std::cout<<"stats ms "<<ms([&]{a.stats(one);})<<" -> "<<ms([&]{b.stats(one);})<<"\n";}
}
