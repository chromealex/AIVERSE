#include "engine/data/Json.h"
#include "apps/editor/fledge/EditorOps.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <random>
using namespace nemi;namespace fs=std::filesystem;
struct Entry{std::string guid,path,importer="texture";bool directory=false;Json settings;};
std::map<std::string,Entry> entries;
struct StudioAssetCatalog{explicit StudioAssetCatalog(const fs::path&){}void rebuild(){}std::optional<Entry> byGuid(const std::string& g)const{auto i=entries.find(g);if(i==entries.end())return {};return i->second;}};
bool studioValidGuid(const std::string& s){return s.size()==32&&std::all_of(s.begin(),s.end(),[](char c){return(c>='0'&&c<='9')||(c>='a'&&c<='f');});}
fs::path studioContentRoot(const fs::path& p){return p/"content";}
namespace old_{
#include "odep.inc"
#include "oreg.inc"
}
namespace new_{
#include "ndep.inc"
#include "nreg.inc"
}
std::mt19937_64 rng(9);int R(int n){return int(rng()%uint64_t(n));}
std::string pick(std::initializer_list<const char*> l){return *(l.begin()+R(int(l.size())));}
void write(const fs::path& p,const std::string& s){fs::create_directories(p.parent_path());std::ofstream(p,std::ios::binary)<<s;}
Json J(const std::string& s){return Json::parse(s);}
template<class F>std::string said(F f){try{return f();}catch(const std::exception& e){return std::string("! ")+e.what();}}
int main(int c,char** v){const fs::path P="proj";fs::remove_all(P);std::vector<std::string> guids;long bad=0,n=0;std::map<std::string,long> why;
 for(int i=0;i<9;++i){std::string g(32,char('0'+i));guids.push_back(g);Entry e;e.guid=g;e.path="textures/s"+std::to_string(i%3)+"/t"+std::to_string(i)+".png";e.settings=J(pick({"{}","{\"sRGB\":true,\"n\":1.50,\"q\":\"a\\u00e9\\n\\\"\"}"}));if(i==5)e.importer="model";if(i==6)e.directory=true;if(i==7)e.path="../x.png";if(i==8)e.path="/abs.png";if(i!=4&&i<7)write(P/"content"/e.path,std::string(size_t(R(3000)),char(i))+"\xff\x01");entries[g]=e;}
 {Entry e;e.guid=std::string(32,'a');e.path="textures/s1/link.png";e.settings=J("{}");fs::create_symlink("t1.png",P/"content/textures/s1/link.png");entries[e.guid]=e;guids.push_back(e.guid);e.guid=std::string(32,'b');e.path="other/t.png";entries[e.guid]=e;guids.push_back(e.guid);e.guid=std::string(32,'c');e.path="textures/s1/.png";write(P/"content"/e.path,"x");entries[e.guid]=e;guids.push_back(e.guid);}
 const auto mat=[&]{return pick({"{\"color\":[1,0.50,1e2],\"t\":\"\\u0001x\\/\"}","{\"b\":true,\"c\":null,\"d\":{}}","{}","3"});};
 for(int i=0;i<std::atoi(v[1]);++i){if(i%50==0){if(R(4))write(P/"materials.json","{\"materials\":"+(R(9)?"{\"m0\":"+mat()+",\"m1\":"+mat()+"}":std::string("[]"))+"}");else fs::remove(P/"materials.json");}
  Json lib;if(fs::exists(P/"materials.json"))lib=Json::parseFile((P/"materials.json").string())["materials"];
  Json r=Json::object();const auto odd=[&]{return J(pick({"3","null","[]","{}","\"x\""}));};
  if(R(4)){Json l=Json::array();for(int k=0,m=R(60)?R(6):300;k<m;++k){Json d=Json::object();const auto g=R(12)?guids[size_t(R(int(guids.size())))]:pick({"","xyz","ABCDABCDABCDABCDABCDABCDABCDABCD","dddddddddddddddddddddddddddddddd"});d.set("guid",Json::string(g));auto e=entries.find(g);if(e!=entries.end()){d.set("settings",R(6)?e->second.settings:odd());std::ifstream in(P/"content"/e->second.path,std::ios::binary);std::vector<uint8_t> b(std::istreambuf_iterator<char>{in},std::istreambuf_iterator<char>{});d.set("sourceBytes",R(9)?Json::number(int64_t(b.size())):odd());d.set("contentFingerprint",R(9)?Json::string(old_::studioBuildingFingerprint(b)):odd());}l.push(R(30)?d:odd());}r.set("textureDependencies",R(30)?l:odd());}
  if(R(3)){Json l=Json::array();for(int k=0,m=R(60)?R(4):70;k<m;++k){Json d=Json::object();const auto g=pick({"m0","m1","gone"});d.set("name",R(20)?Json::string(g):odd());d.set("fingerprint",R(5)?Json::string(old_::studioBuildingMaterialFingerprint(lib[g])):Json::string("7"));l.push(R(30)?d:odd());}r.set("materialDependencies",R(30)?l:odd());}
  if(R(200)==0)r=odd();StudioAssetCatalog cat(P);
  const auto show=[&](auto f){return said([&]{std::string s;const auto x=f(P,r,cat);for(auto& y:x.stale){s+=y.guid+"|"+y.reason+"\n";++why[y.reason];}return s+(x.current?"current":"");});};
  const auto a=show(old_::studioCheckBuildingDependencies),b=show(new_::studioCheckBuildingDependencies);++n;why["current"]+=a=="current";if(a!=b&&++bad<6)std::printf("DIFF\n%s\n---\n%s\n%s\n",a.c_str(),b.c_str(),r.dump(-1).substr(0,900).c_str());}
 for(int i=0;i<std::atoi(v[1])/4;++i){const auto g=guids[size_t(R(int(guids.size())))];const auto& p=entries[g].path;for(int k=0;k<3;++k){Json s=Json::object();s.set("version",R(9)?Json::number(int64_t(1)):J(pick({"1.0","2","1.5","\"1\"","null"})));s.set("graph",R(9)?J("{\"nodes\":[1,2.50]}"):J("[]"));Json f=Json::array();for(int q=0,m=R(9)?1+R(3):33;q<m;++q){Json w=Json::object();w.set("path",Json::string("content/"+(R(3)?p:std::string("textures/s0/z.png"))));w.set("output",Json::string(R(4)?fs::path(p).stem().string():pick({"","zz"})));f.push(w);}s.set("files",f);if(R(2))s.set("overrides",R(5)?J("{\"a\":1}"):J("3"));if(R(9))write(P/"content/textures"/("s"+std::to_string(k))/"texture-set.json",s.dump(R(2)?2:-1));else fs::remove(P/"content/textures"/("s"+std::to_string(k))/"texture-set.json");}
  Json q=Json::object();q.set("guid",Json::string(R(20)?g:"zz"));const auto a=said([&]{return old_::studioBuildingTextureProvenance(P,q).dump(-1);}),b=said([&]{return new_::studioBuildingTextureProvenance(P,q).dump(-1);});++n;why[a.find("found\":true")==a.npos&&a.find("Found\":true")==a.npos?"no origin":"origin"]++;if(a!=b&&++bad<9)std::printf("DIFF\n%s\n%s\n",a.c_str(),b.c_str());}
 write(P/"content/GeneratedBuildings/a.glb.recipe.json","{}");fs::create_symlink("a.glb.recipe.json",P/"content/GeneratedBuildings/l.glb.recipe.json");
 for(int i=0;i<std::atoi(v[1]);++i){std::string s=R(3)?"GeneratedBuildings/":"";for(int k=0,m=1+R(3);k<m;++k)s+=pick({"a.glb.recipe.json","/","..",".","GeneratedBuildings","x","l.glb.recipe.json",".glb.recipe.json","a.glb"});if(R(90)==0)s+=std::string(250,'x');const auto a=said([&]{return old_::studioBuildingRecipeFile(P,s).string();}),b=said([&]{return new_::studioBuildingRecipeFile(P,s).string();});++n;++why[a.substr(0,40)];if(a!=b&&++bad<14)std::printf("DIFF %s\n%s\n%s\n",s.c_str(),a.c_str(),b.c_str());}
 for(auto&[k,x]:why)std::printf("%8ld %s\n",x,k.c_str());std::printf("%ld diff %ld\n",n,bad);fs::remove_all(P);}
