#include "apps/studio-native/StudioBuildingDependencies.h"
#include "engine/fledge/Call.h"
#include <iostream>
#include <random>
#include <regex>
typedef struct{void(*fn)(void*,int32_t);void*ctx;}Step36;
extern "C"{int32_t try36_run(fl_str,fl_arr_str,Step36,fl_str*);const char*try36_error(void);}
namespace nemi::editor{void applyProjectFileEdits(const std::filesystem::path&,const std::vector<ProjectFileEdit>& es){for(auto&e:es){if(readProjectFileBytes(e.path)!=e.before)throw std::runtime_error("changed");std::ofstream(e.path,std::ios::binary)<<e.after;}}}
using namespace nemi;using namespace nemi::studio;using S=std::string;namespace fs=std::filesystem;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::vector<S> l){return l[size_t(n(int(l.size())))];}
static std::map<S,long> kinds;static long differ=0,words=0;static S root,sideA,sideB;static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
static S slurp(const S&p){std::error_code e;if(fs::is_directory(p,e))return "";std::ifstream f(p,std::ios::binary);return S(std::istreambuf_iterator<char>(f),{});}
static void put(const S&p,const S&s){std::error_code e;if(fs::is_directory(p,e))return;std::ofstream(p,std::ios::binary)<<s;}
static std::vector<S> pool;static std::map<S,S> newA,newB; // guid -> its place
static S pathA(int){return "";}
static S norm(S s,const S&side){size_t p;while((p=s.find(side))!=S::npos)s.replace(p,side.size(),"@");static const std::regex hex("[0-9a-f]{32}");S o;std::sregex_iterator i(s.begin(),s.end(),hex),e;size_t at=0;for(;i!=e;++i){o+=s.substr(at,size_t(i->position())-at);S h=i->str();o+=std::find(pool.begin(),pool.end(),h)!=pool.end()?h:S("NEW");at=size_t(i->position()+i->length());}return o+s.substr(at);}
static const std::vector<S> files{"a.png","b.glb","c.wav","d.txt","sub/a.png","sub/deep/x.PNG","textures/set/base.png","textures/set/normal.png","GeneratedBuildingMaterials/lost.png","GeneratedBuildingMaterials/other.png",".meta","x.aiverse-tmp","sub","textures","none.png"};
static const std::vector<S> dirs{"sub","sub/deep","textures","textures/set","GeneratedBuildings","GeneratedBuildingMaterials"};
template<class F>S run(F f){try{return f();}catch(std::exception&x){return S("!")+x.what();}}
static S guidOf(const S&side,const S&path){return run([&]{return Json::parseFile(side+"/content/"+path+".meta").getStr("guid");});}
static uint64_t seedOp;
static void change(const S&side){rng.seed(seedOp);S c=side+"/content/";std::error_code e;int k=n(22);S f=one(files),d=one(dirs);
 if(k<4)put(c+f,S(size_t(n(6)),char('a'+n(3))));
 else if(k==4)fs::remove_all(c+f,e);
 else if(k==5)fs::remove(c+f+".meta",e);
 else if(k==6){S t=one(files);fs::rename(c+f,c+t,e);fs::rename(c+f+".meta",c+t+".meta",e);}
 else if(k==7){auto m=run([&]{return Json::parseFile(c+f+".meta").dump(2);});if(m[0]!='!'){Json j=Json::parse(m);int q=n(5);if(q==0)j.set("guid",Json::string(one({"x",pool[0],pool[1]})));if(q==1)j.set("importer",Json::string(one({"model","texture"})));if(q==2)j.set("settings",Json::number(int64_t(1)));if(q==3){Json s=j["settings"];s.set("maxSize",Json::number(int64_t(64)));j.set("settings",s);}if(q==4)j.set("more",Json::string("x"));if(q>2||!n(3))put(c+f+".meta",j.dump(2)+"\n");}}
 else if(k==8&&!n(4))put(c+f+".meta",one({"{","[]",""}));
 else if(k==9&&!n(2)){fs::remove(c+f,e);if(!fs::exists(c+f))fs::create_symlink(side+"/content/b.glb",c+f,e);}
 else if(k==10&&!n(4)){fs::rename(c+d,c+"moved",e);fs::create_directory_symlink(side+"/content/moved",c+d,e);}
 else if(k<15){fs::create_directories(c+"GeneratedBuildings",e);Json r=Json::object();Json t=Json::array();int m=n(3);while(m--){S p=one({files[0],files[4],files[6],files[1]});Json x=Json::object();S gd=guidOf(side,p);x.set("guid",Json::string(gd[0]=='!'?S("bad"):gd));Json st=run([&]{return Json::parseFile(c+p+".meta").dump();})[0]=='!'?Json():Json::parseFile(c+p+".meta")["settings"];x.set("settings",st);S b=slurp(c+p);x.set("sourceBytes",Json::number(int64_t(b.size())));x.set("contentFingerprint",Json::string(studioBuildingFingerprint(b)));t.push(x);}r.set("textureDependencies",t);
  if(!n(3)){Json ms=Json::array(),x=Json::object(),mat=Json::object();mat.set("a",Json::number(int64_t(n(2))));x.set("name",Json::string("wall"));x.set("fingerprint",Json::string(studioBuildingMaterialFingerprint(mat)));ms.push(x);r.set("materialDependencies",ms);}
  put(c+"GeneratedBuildings/"+one({"h.glb.recipe.json","i.glb.recipe.json","j.glb.recipe.json.json","k.json"}),r.dump(2));}
 else if(k==15)put(side+"/materials.json",one({"{\"materials\":{\"wall\":{\"a\":1}}}","{\"materials\":{}}","{\"materials\":{\"wall\":{\"a\":0}}}"}));
 else if(k<18){fs::create_directories(c+"textures/set",e);S p=one({"base","normal"});put(c+"textures/set/"+p+".png","px");put(c+"textures/set/texture-set.json","{\"version\":"+one({"1","1","1","2"})+",\"graph\":{\"n\":1},\"files\":[{\"path\":\"content/textures/set/"+p+".png\",\"output\":\""+one({p,p,"q"})+"\"}],\"overrides\":{\"k\":2}}");}
 else if(k==18)fs::create_directories(c+d,e);
}
static std::vector<S> cmds;static std::vector<S> outs;static std::vector<uint64_t> seeds;static StudioAssetCatalog* cat;static std::vector<editor::ProjectFileEdit> last;
static S show(const StudioAssetEntry&e){return e.guid+" "+e.path+" "+e.importer+" "+(e.directory?"true":"false")+" "+std::to_string(e.bytes)+" "+e.settings.dump(-1);}
static S op(const S*c){const S&o=c[0];
 if(o=="rebuild"){cat->rebuild(c[1]=="new");S r;for(auto&e:cat->all())r+=(r.empty()?"":"\n")+show(e);return r;}
 auto at=cat->byPath(c[1]);S gd=at?at->guid:c[1];
 if(o=="find")return at?show(*cat->byGuid(at->guid)):"";
 if(o=="patch"||o=="staged"){editor::ProjectHistory h;std::vector<editor::ProjectFileEdit> st;auto r=cat->patchSettings(gd,c[2],Json::parse(c[3]),nullptr,&st);if(o=="patch"){r=cat->applyMetadataEdit(st[0]);last=st;}S p=fs::path(st[0].path).lexically_relative(fs::canonical(sideA)).generic_string();return (o=="patch"?show(r):r.path)+"\nAsset: "+r.path+" / "+c[2]+"\n"+p+"\n"+st[0].after;}
 if(o=="undo"){if(last.empty())return "";last=editor::reverseProjectFileEdits(last);return show(cat->applyMetadataEdit(last[0]));}
 if(o=="stale"){cat->all();auto j=studioBuildingStaleMaterials(sideA);std::vector<std::pair<S,S>> v;for(auto&x:j["stale"].items())v.push_back({x.getStr("recipe"),x.dump(-1)});std::sort(v.begin(),v.end());S r="{\"stale\":[";for(size_t i=0;i<v.size();++i)r+=(i?",":"")+v[i].second;return r+"]}";}
 if(o=="from"){Json p=Json::object();p.set("guid",Json::string(gd));return studioBuildingTextureProvenance(sideA,p).dump(-1);}
 return "";}
static void step(void*,int32_t i){seedOp=seeds[size_t(i)];int k=int(seedOp%4);for(int j=0;j<k;++j){seedOp+=77;change(sideA);change(sideB);}outs.push_back(run([&]{return op(&cmds[size_t(i)*4]);}));}
static void tree(const S&side,std::map<S,S>&out){for(auto&e:fs::recursive_directory_iterator(side)){S p=e.path().lexically_relative(side).generic_string();if(p.starts_with(".aiverse-cache"))continue;out[p]=e.is_symlink()?"link":e.is_directory()?"dir":norm(slurp(e.path().string()),side);}}
static void round_(){uint64_t s0=rng();fs::remove_all(root);for(auto&s:{sideA,sideB}){fs::create_directories(s+"/content/sub/deep");rng.seed(s0);int k=n(8);while(k--){S f=one(files);std::error_code e;fs::create_directories(fs::path(s+"/content/"+f).parent_path(),e);if(f.find('.')!=S::npos){put(s+"/content/"+f,"zz");if(n(2)&&f[0]!='.'){S gd=pool[size_t(n(int(pool.size())))];S im=studioImporterForPath(f,false);put(s+"/content/"+f+".meta","{\"schemaVersion\":1,\"guid\":\""+gd+"\",\"importer\":\""+im+"\",\"settings\":"+studioDefaultSettings(im).dump()+"}");}}}}
 rng.seed(s0+1);cmds.clear();seeds.clear();outs.clear();last.clear();int k=14;for(S x:{"rebuild","new","",""})cmds.push_back(x);seeds.push_back(rng()/4*4);while(k--){S o=one({"rebuild","rebuild","find","patch","patch","staged","undo","stale","stale","from"});S a=o=="rebuild"?one({"new","new","old"}):one(files);S q=one({"maxSize","mipmaps","vulkanFormat","generateLODs","quality","sRGB","maxSize","mipmaps"});S v=one({"512","1024","true","false","\"bc7\"","0.5","\"auto\"","3"});if(n(3))v=q=="maxSize"?one({"512","64","4096"}):q=="vulkanFormat"?one({"\"bc7\"","\"auto\""}):q=="quality"?"0.5":one({"true","false"});if(n(2)&&(o=="patch"||o=="from"))a=one({files[0],files[4],files[6]});for(auto&x:{o,a,q,v})cmds.push_back(x);seeds.push_back(rng());}
 uint64_t after=rng();StudioAssetCatalog c(sideA);cat=&c;std::vector<fl_str> t;for(auto&x:cmds)t.push_back(g(x));fl_str out{};if(try36_run(g(sideB),{t.data(),int64_t(t.size())},{step,nullptr},&out)){std::cout<<"failed "<<try36_error()<<"\n";++differ;rng.seed(after);return;}
 S b(out.ptr,size_t(out.len));std::vector<S> r{""};for(char ch:b)if(ch==1)r.push_back("");else r.back()+=ch;
 for(size_t i=0;i<outs.size();++i){S x=norm(outs[i],sideA),y=norm(i<r.size()?r[i]:"?",sideB);kinds[cmds[i*4]+" "+(x.empty()?"nothing":x[0]=='!'?x.substr(0,46):"fine"+S(x.find("reason")!=S::npos?" with changes":x.find("Found\":true")!=S::npos?" from a set":""))]++;if(x!=y){if(!x.empty()&&!y.empty()&&x[0]=='!'&&y[0]=='!'){++words;if(words<4)std::cout<<"words\n A "<<x<<"\n B "<<y<<"\n";break;}if(++differ<5)std::cout<<"differ "<<i<<" "<<cmds[i*4]<<" "<<cmds[i*4+1]<<"\n A "<<x.substr(0,900)<<"\n B "<<y.substr(0,900)<<"\n";break;}
  if(!x.empty()&&x[0]=='!'&&!x.starts_with("!Unknown texture asset")&&!x.starts_with("!Invalid texture prov")&&(cmds[i*4]=="rebuild"||cmds[i*4]=="stale"||cmds[i*4]=="from"))break;
  if(i+1==outs.size()){std::map<S,S> ta,tb;tree(sideA,ta);tree(sideB,tb);if(ta!=tb&&++differ<5){std::cout<<"differ tree\n";for(auto&[p,s]:ta)if(!tb.count(p)||tb[p]!=s)std::cout<<" A "<<p<<" "<<s<<"\n";for(auto&[p,s]:tb)if(!ta.count(p)||ta[p]!=s)std::cout<<" B "<<p<<" "<<s<<"\n";}}}
 rng.seed(after);}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));root=(fs::temp_directory_path()/("cmp36_"+S(v[2]))).string();sideA=root+"/A";sideB=root+"/B";for(char c:S("0123456789"))pool.push_back(S(32,c));for(int i=0;i<atoi(v[1]);++i)round_();fs::remove_all(root);for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<words<<" other words, "<<differ<<" differ\n";}
