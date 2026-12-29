#include "apps/studio-native/StudioDocumentVisuals.h"
#include "apps/studio-native/StudioHumanPackage.h"
#include "apps/studio-native/StudioOverlayImages.h"
#include "apps/studio-native/StudioPlanetForestTextures.h"
#include "apps/studio-native/StudioMarkupNativeIdentity.h"
#include "apps/studio-native/StudioWebAsset.h"
#include "apps/studio-native/StudioPreviewPackagePage.h"
#include "apps/studio-native/StudioNatureLayers.h"
#include "apps/studio-native/StudioWorldProcessLiveOptions.h"
#include "shadow/apps/studio-native/StudioPulseMap.h"
#include "try40.h"
#include <iostream>
#include <random>
#include <functional>
using namespace nemi;using namespace nemi::studio;using S=std::string;namespace fs=std::filesystem;
namespace nemi::vivid{
static void require(bool ok,const char* why){if(!ok)throw std::invalid_argument(why);}
HumanAppearance HumanAppearance::fromJson(const Json& d){if(!d.isObject()||!d["bad"].isNull())throw std::runtime_error("bad look");return {};}
HumanFaceShape HumanFaceShape::fromJson(const Json& d){if(!d.isObject())throw std::runtime_error("bad face");return {};}
#include "preset.inc"
}
namespace nemi::render{
static bool toy(const S&b,int&w,int&h,std::vector<uint8_t>&out){if(b.size()<2||!b[0]||!b[1]||b.size()!=2+4*size_t(uint8_t(b[0]))*uint8_t(b[1]))return false;w=uint8_t(b[0]);h=uint8_t(b[1]);out.assign(b.begin()+2,b.end());return true;}
bool decodeImage(const S&b,int&w,int&h,std::vector<uint8_t>&out){return toy(b,w,h,out);}
}
namespace nemi::atlas{ImageSource::ImageSource(ReadFn r,DecodeFn d):read_(r),decodePng_(d){}bool ImageSource::load(const S&p,Image&o){if(!p.starts_with("packed"))return false;o.width=o.height=1;o.rgba={1,2,3,200};return true;}}
namespace nemi::editor{
Json exactNumber(double v) {
    char text[40];
    std::snprintf(text, sizeof text, "%.17g", std::isfinite(v) ? v : 0.0);
    return Json::numberText(text);
}
std::string base64Encode(const std::string& b){return data::base64Encode(b);}
}
std::string nemi::editor::MapDoc::newHistoryEpoch(){return "e";}
// StudioHumanCharacterBuild.h, the reader alone
static bool humanRead(const fs::path& content,const S& key,S& out){const fs::path root=fs::weakly_canonical(content);
  out.clear();const fs::path relative(key);if(relative.empty()||relative.is_absolute())return false;
  fs::path path=root;for(const auto& part:relative){if(part==".."||part=="."||part.empty())return false;path/=part;std::error_code ec;auto s=fs::symlink_status(path,ec);if(ec||fs::is_symlink(s))return false;}
  std::error_code ec;if(!fs::is_regular_file(path,ec)||ec||fs::file_size(path,ec)>128u*1024u*1024u||ec)return false;
  std::ifstream in(path,std::ios::binary);if(!in)return false;out.assign(std::istreambuf_iterator<char>(in),{});return bool(in)||in.eof();}
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::vector<S> l){return l[size_t(n(int(l.size())))];}
static std::map<S,long> kinds;static long differ=0;static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}static S N(auto v){return std::to_string(v);}
static S b(float v){v+=0.f;return N(std::bit_cast<uint32_t>(v));}static S B(bool v){return v?"true":"false";}
static S num(double lo,double hi){char s[40];snprintf(s,40,n(3)?"%.3f":"%.0f",lo+(hi-lo)*n(10001)/10000.);return s;}
static bool wild=false;static S odd(const S&x){return wild&&!n(25)?one({"null","\"a\"","1e2","-1","1.5","99999999999999999999","[]","{}","0","true"}):x;}
static const int NF=
#if NEMI_NUMERIC_FLOAT
1;
#else
0;
#endif
static S pt(double lo,double hi,int k=3){S s="[";for(int i=0;i<k;++i)s+=(i?",":"")+odd(num(lo,hi));return s+"]";}
static void same(const S&k,const S&a,const S&o,const S&with){bool bad=!a.empty()&&a[0]=='!';kinds[k+(bad?" !":a.starts_with("(none)")?" -":"")]++;if(a==o)return;if(a.starts_with("!filesystem error")&&!o.empty()&&o[0]=='!'){kinds["file system says so"]++;return;}if(++differ>6)return;size_t i=0;while(i<a.size()&&i<o.size()&&a[i]==o[i])++i;i=i>60?i-60:0;std::cout<<"differ "<<k<<"\n A "<<a.substr(i,500)<<"\n B "<<o.substr(std::min(i,o.size()),500)<<"\n with "<<with.substr(0,700)<<"\n";}
static S str(fl_str o){return S(o.ptr,size_t(o.len));}

static void boxes(){
 S map="{\"name\":\"m\"";bool scene=!n(3);int w=1+n(5),h=1+n(5);auto lights=[&]{S s=",\"lights\":[";int k=n(5);for(int i=0;i<k;++i){if(wild&&!n(12)){s+=(i?",":"")+S("5");continue;}s+=(i?",{":"{")+S("\"a\":1");if(n(5))s+=",\"x\":"+odd(num(-3,8))+",\"z\":"+odd(num(-3,8));if(!n(3))s+=",\"pos\":"+(n(3)?pt(-3,8,2):pt(-3,8,1));if(n(2))s+=",\"height\":"+odd(num(-3,8));if(n(2))s+=",\"entityId\":\""+one({"a","","b c"})+"\"";s+="}";}return s+"]";};
 if(scene){map+=",\"world\":\"3d\",\"space\":\"world\",\"colliders\":[";int k=n(5);for(int i=0;i<k;++i){map+=(i?",{":"{")+S("\"q\":1");if(n(2)){map+=",\"yaw\":"+odd(num(-2,2))+",\"center\":"+pt(-9,9)+",\"half\":"+(n(8)?pt(0.01,9):pt(-1,200000));}else map+=",\"min\":"+pt(-9,0)+",\"max\":"+pt(0,n(9)?9:400000);map+="}";}map+="],\"spawns\":[";k=n(4);for(int i=0;i<k;++i)map+=(i?",":"")+(n(7)?pt(-9,9):S("[1,2]"));map+="]"+lights();}
 else{map+=",\"terrain\":{\"rows\":[";for(int y=0;y<h;++y){map+=y?",\"":"\"";for(int x=0;x<w;++x)map+=one({".","~","#",",","=","/","R"});map+="\"";}map+="]";if(n(2)){map+=",\"levels\":[";for(int y=0;y<h;++y){map+=y?",\"":"\"";for(int x=0;x<w;++x)map+=char('0'+n(4));map+="\"";}map+="]";}if(n(2)){map+=",\"corners\":[";for(int i=0;i<(w+1)*(h+1);++i)map+=(i?",":"")+N(n(90)-30);map+="]";}map+="}"+(n(9)?lights():S(",\"lights\":5"))+",\"entities\":[";int k=n(6);for(int i=0;i<k;++i){S e="{\"id\":\""+(n(6)?"t"+N(i):S(""))+"\",\"type\":\"x\",\"pos\":["+num(-2,7)+","+num(-2,7)+"],\"owner\":"+N(n(5)-1);if(n(2))e+=",\"facing\":"+odd(num(-400,400));if(n(2)){e+=",\"components\":{";if(n(6)){e+="\"Transform\":{\"y\":"+odd(num(-3,3));if(n(2))e+=",\"yaw\":"+odd(num(-200,200));if(n(2))e+=",\"rotation\":"+odd(pt(-200,200));if(!n(3))e+=",\"scale\":"+odd(num(0,3));e+="}";}e+="}";}map+=(i?",":"")+e+"}";}map+="]";}
 map+="}";editor::MapDoc doc;S err;if(!doc.loadJson(Json::parse(map),&err)){kinds["no map"]++;return;}bool fps=n(2);float level=n(2)?1.5f:2.25f;S a,ids;
 for(int i=0;i<6;++i){S id=one({"entity:@t"+N(n(6)),"entity:"+N(n(7)),"entity:","","entity:x","entity:2147483648","light:a","entity:@","entity:0003"});ids+=(i?" ":"")+id;}
 for(auto&p:studioDocumentProxies(doc,fps,level))a+=(a.empty()?"":"\n")+p.id+" "+b(p.center.x)+","+b(p.center.y)+","+b(p.center.z)+","+b(p.half.x)+","+b(p.half.y)+","+b(p.half.z)+","+b(p.color.x)+","+b(p.color.y)+","+b(p.color.z)+","+b(p.yaw)+" "+B(p.light)+" "+B(p.orientedCollider)+" "+b(p.boundsMin.x)+","+b(p.boundsMin.y)+","+b(p.boundsMin.z)+","+b(p.boundsMax.x)+","+b(p.boundsMax.y)+","+b(p.boundsMax.z);
 {std::istringstream in(ids+" .");S id;size_t at=0;for(int i=0;i<6;++i){size_t e=ids.find(' ',at);id=ids.substr(at,e==S::npos?S::npos:e-at);at=e+1;a+=(a.empty()?"":"\n")+studioMapPickResult(id,doc).dump(-1);}}
 fl_str o{};S c;if(try40_boxes(g(map),fps,level,g(ids),NF,&o))c=S("!")+(try40_error()?try40_error():"");else c=str(o);same(scene?"boxes of a scene":"boxes of a map",a,c,map+" "+ids);}

struct File{S path,text;int kind;};// 0 file 1 folder 2 link
static std::vector<File> spec;
static void put(const fs::path& root){fs::remove_all(root);fs::create_directories(root);for(auto&f:spec){std::error_code ec;fs::create_directories((root/f.path).parent_path(),ec);if(fs::exists(fs::symlink_status(root/f.path,ec)))continue;if(f.kind==1)fs::create_directories(root/f.path,ec);else if(f.kind==2)fs::create_symlink(f.text,root/f.path,ec);else std::ofstream(root/f.path,std::ios::binary)<<f.text;}}
static S tree(const fs::path& root){std::vector<S> all;for(auto it=fs::recursive_directory_iterator(root);it!=fs::recursive_directory_iterator();++it){auto&e=*it;S s=fs::relative(e.path(),root).string();std::error_code q;if(e.is_symlink())s+=" -> "+fs::read_symlink(e.path()).string();else if(e.is_regular_file(q)){std::ifstream in(e.path(),std::ios::binary);s+=" = "+S(std::istreambuf_iterator<char>(in),{});}all.push_back(s);}std::sort(all.begin(),all.end());S o;for(auto&s:all)o+=s+"\n";return o;}
static S name(){if(n(3))return one({"a","b","ann"});return one({"a","b","A-1","ann","ann_2","ann","a","b","a b","","../a",".x","aaaaaaaaaabbbbbbbbbbccccccccccddddddddddeeeeeeeeeeffffffffffgggg","x/y"});}
static S rig(){return n(4)?one({"{\"version\":1,\"morphs\":[],\"rig\":[]}","{\"version\":2}","5","{\"version\":1,\"morphs\":[{\"name\":\"a\"}]}","{\"version\":1,\"morphs\":[1],\"rig\":5}"}):S("{\"version\":1,\"morphs\":[{\"parameter\":\"smile\",\"node\":\"face\",\"target\":\"t\",\"gain\":2}],\"rig\":[]}");}
static S look(){S l=n(6)?"{\"skin\":"+N(n(9))+"}":one({"{\"bad\":1}","5","[]"});if(n(2))return l;return "{\"version\":2,\"look\":"+l+",\"modelGuid\":"+(n(6)?"\"0123456789abcdefABCDEF0123456789\"":one({"\"0\"","5"}))+(n(6)?",\"face\":"+one({"null","{\"x\":1}","5"}):S(""))+(n(9)?"":",\"more\":1")+"}";}
static S b64(const S&s){return data::base64Encode(s);}
static S pic(int w,int h){S s{char(w),char(h)};for(int i=0;i<4*w*h;++i)s+=char(n(256));return s;}
static S png(){S s="\x89PNG\r\n\x1a\n";s+=S("\0\0\0\rIHDR",8);auto be=[&](uint32_t v){for(int i=3;i>=0;--i)s+=char(v>>(8*i));};be(n(9)?uint32_t(1+n(2100)):0u);be(uint32_t(1+n(2048)));if(!n(8))s.resize(size_t(n(24)));if(!n(8)&&s.size()>3)s[size_t(n(int(s.size())))]^=1;for(int i=n(9);i>0;--i)s+=char(n(256));return s;}
static S packed_(){S s="{\"format\":\""+one({"aiverse-character","aiverse-character","aiverse-character","aiverse-character","aiverse-character","x"})+"\",\"version\":"+one({"1","1","1.0","1","2","\"1\""})+",\"look\":\""+one({"ann","ann","b","../b","A-1","aaaaaaaaaabbbbbbbbbbccccccccccddddddddddeeeeeeeeeeffffffffffgggg"})+"\",\"lookJson\":"+look();if(n(2))s+=",\"thumbnail\":"+one({"\""+b64("12345678")+"\"","\"***\"","5"});if(n(3)){s+=",\"character\":\""+one({"Ann","Bob","a/b","Ann"})+"\"";if(n(9))s+=",\"files\":{\"model.glb\":\""+b64("glb\0x")+"\",\"other\":\"AA\",\"source.json\":"+one({"\"e30=\"","5","\"e30\""})+"}";}return s+"}";}
static void files(int seed){
 static const fs::path A="/tmp/cmp40a"+N(getpid()),D="/tmp/cmp40b"+N(getpid());spec.clear();
 auto add=[&](S p,S t){spec.push_back({p,t,n(14)?0:1+n(2)});if(spec.back().kind==2)spec.back().text=p.ends_with("b.json")?S("../out"):one({"b.json","../out","nothing","/etc","web/index.html"});};
 if(!n(9))spec.push_back({one({"facial-rigs","human-looks","packages","content","maps"}),one({"web","gone"}),n(2)?2:0});
 add("out","outside");for(int i=n(4);i>0;--i)add("facial-rigs/"+name()+one({".json",".json",".json.pending",".txt",""}),rig());
 for(int i=n(5);i>0;--i){S x=name();add("human-looks/"+x+".json",n(9)?look():"{");if(n(2))add("human-looks/"+x+".png",one({"12345678","123","1234567\xff\0""9"}));if(!n(9))add("human-looks/"+x+one({".json.pending",".png.pending"}),"z");}
 for(S c:{"Ann","Bob","Ann_2"})if(n(2))for(S f:{"model.glb","source.json","appearance.json"})if(n(5))add("content/Characters/"+c+"/"+f,c+f);
 for(int i=n(3);i>0;--i)add("packages/"+name()+".aivchar",packed_());
 for(S f:{"web/index.html","web/a.js","web/b/c.CSS","web/b/d.txt","web/.js","web/e.tar.png","web/no"})if(n(4))add(f,"w");
 for(S t:{"oak_bark","oak_leaves","spruce_bark"})for(S p:{"basecolor","normal","orm"})if(n(3))add("content/tex/"+t+"_"+p+".png",png());
 for(S f:{"i.png","dir/j.png"})if(n(4))add(f,n(6)?pic(1+n(3),1+n(3)):"zz");
 for(S f:{"maps/m.json","maps/m.bin","maps/sub/n.json","maps/sub/n.bin","maps/q.txt","o.json"})if(n(5))add(f,S(size_t(n(500)),'m'));
 if(n(5))add("game.json",n(9)?"{\"x\":"+N(n(9))+"}":"");
 std::vector<std::function<S(const fs::path&)>> old;std::vector<std::array<S,4>> ops;std::vector<S> save;save.reserve(40);
 auto op=[&](S o,S a,S b_,S c,std::function<S(const S&)> f){ops.push_back({o,a,b_,c});old.push_back([f](const fs::path&p){try{return f(p.string());}catch(const std::exception&e){return S("!")+e.what();}});};
 for(int q=0;q<9;++q){S x=name(),y=one({"","Ann","Bob","a b"}),r=rig(),l=look();switch(n(20)){
 case 0:op("rigs","","","",[](const S&p){return listStudioFacialRigs(p).dump(-1);});break;
 case 1:op("rig",x,"","",[=](const S&p){return readStudioFacialRig(p,x).dump(-1);});break;
 case 2:op("save rig",x,r,"",[=](const S&p){return saveStudioFacialRig(p,x,Json::parse(r)).dump(-1);});break;
 case 3:op("looks","","","",[](const S&p){return listStudioHumanLooks(p).dump(-1);});break;
 case 4:op("look",x,"","",[=](const S&p){return readStudioHumanLook(p,x).dump(-1);});break;
 case 5:op("save look",x,l,"",[=](const S&p){return saveStudioHumanLook(p,x,Json::parse(l)).dump(-1);});break;
 case 6:op("pictures","","","",[](const S&p){return readStudioHumanLookThumbnails(p).dump(-1);});break;
 case 7:op("packages","","","",[](const S&p){return listStudioHumanPackages(p).dump(-1);});break;
 case 8:case 9:op("pack",x,y,"",[=](const S&p){return exportStudioHumanPackage(p,x,y).dump(-1);});break;
 case 10:case 11:case 19:op("unpack",x,"","",[=](const S&p){return importStudioHumanPackage(p,x).dump(-1);});break;
 case 12:{S w=one({"/","/a.js","/b/c.CSS","/b/d.txt","/.js","/e.tar.png","/no","/b","//a.js","/b/../a.js","/./a.js","a.js","","/b//c.CSS","/a.js/","/x\\y","/out"});op("web",w,"","",[=](const S&p){auto r=studioWebAsset(p,w);return r?r->file.filename().string()+" "+r->mime:S("(none)");});auto&z=ops.back();(void)z;break;}
 case 13:{S f=one({"Characters/Ann/model.glb","Characters//Ann/model.glb","Characters","Characters/Ann/model.glb/","../out","/out","./x",""});op("content",f,"","",[=](const S&p){S o;return humanRead(fs::path(p)/"content",f,o)?o:S("(none)");});break;}
 case 14:{S f=one({"i.png","dir/j.png","out","dir","../x","a..b","/etc/passwd","dir/../i.png","c:x",""});op("overlay",f,"","",[=](const S&p){S o;return readStudioOverlayAsset(p,f,o)?o:S("(none)");});break;}
 case 15:{S f="tex/"+one({"oak_bark","oak_leaves","spruce_bark"})+"_"+one({"basecolor","normal","orm"})+one({".png",".png",".png",".png","","/"});for(int i=0;i<2;++i){op("texture",f,"","",[=](const S&p){S o;return studioForestTextureReader(p)(f,o)?o:S("(none)");});}break;}
 case 16:{S c="{\"botanicalTextures\":\""+one({"tex","tex","","../tex","none","tex/"})+"\",\"species\":["+one({"","{\"preset\":\"oak\"}","{\"preset\":\"oak\"},{\"preset\":\"fir\"}","{\"preset\":\"zz\"},5"})+"]}";op("stamps",c,"","",[=](const S&p){S o;for(auto&[k,v]:studioForestTextureStamp(p,Json::parse(c)))o+=(o.empty()?"":"\n")+k+" "+N(v.first);return o;});break;}
 case 17:{S m=one({"maps/m.json","maps/m.json","maps/sub/n.json","maps/q.txt","o.json","maps","maps/../o.json","/maps/m.json","maps//m.json","maps/gone.json",""}),z=one({"m.bin","maps/m.bin","n.bin","sub/n.bin","maps/sub/n.bin","../out","","maps/"});op("map",m,z,"",[=](const S&p){editor::PreviewMapReadScope s(p,900);auto path=s.mapPath(m);S o=s.read(path);auto t=s.sidecarPath(path,z);o+="|"+s.read(t);return o+"|"+s.read(t);});break;}
 case 18:{S i="[";for(int k=n(7),j=0;j<k;++j)i+=(j?",":"")+S("{\"shape\":\"")+one({"icon","icon","icon","ring"})+"\",\"image\":\""+one({"i.png","dir/j.png","packed/x","gone.png","../q"})+"\",\"color\":"+one({"4278255615","0","-1","305419896","4294967295","\"a\""})+(n(3)?"":",\"before\":2")+"}";i+="]";op("icons",i,"","",[=](const S&p){Json o=Json::object();studioOverlayImages(p,Json::parse(i),o,[](const std::vector<uint8_t>&v,int,int){return S(v.begin(),v.end());});return o.dump(-1);});break;}
 }}
 op("digest","","","",[](const S&p){auto r=markupProjectHash(p);return r?*r:S();});
 put(A);put(D);
 for(size_t i=0;i<ops.size();++i){auto&[o,x,y,z]=ops[i];S root=o=="web"?"/web":"";S a=old[i]((A.string()+root));S c=str(try40_run(g(o),g(D.string()+root),g(x),g(y),g(z)));auto clean=[](S s,const S&d){for(size_t k;(k=s.find(d))!=S::npos;)s.replace(k,d.size(),"$");return s;};a=clean(a,A.string());c=clean(c,D.string());same(o,a,c,N(seed)+" "+x+" | "+y);}
 same("files afterwards",tree(A),tree(D),[&]{S s;for(auto&o:ops)s+=o[0]+"("+o[1]+","+o[2].substr(0,60)+") ";return s;}());
 fs::remove_all(A);fs::remove_all(D);}

struct Open{struct{S dir;Json manifest;bool manifestDirty,rulesDirty;std::optional<S> savedManifestText;}project;editor::MapDoc map;S was;bool saved(const S&b_)const{return b_==was;}};
static void pulse_(){fs::path P="/tmp/cmp40p"+N(getpid());fs::remove_all(P);fs::create_directories(P/"maps");int w=1+n(n(9)?8:300),h=1+n(n(9)?8:200);S map="{\"name\":\"m\",\"terrain\":{\"rows\":[";for(int y=0;y<h;++y){map+=y?",\"":"\"";for(int x=0;x<w;++x)map+=one({".","~","#",",","=","/","R","."});map+="\"";}map+="]},\"entities\":[";int k=n(20)?n(6):530;for(int i=0;i<k;++i)map+=(i?",":"")+S("{\"id\":\"t"+N(i)+"\",\"type\":\"x\",\"pos\":["+num(-2,7)+","+num(-2,7)+"]}");map+="],\"roads\":[";int m=k?n(5):0;for(int i=0;i<m;++i)map+=(i?",":"")+S("[\"t"+N(n(k))+"\",\"t"+N(n(k))+"\"]");map+="]}";
 Open o;S err;if(!o.map.loadJson(Json::parse(map),&err)){kinds["no map"]++;fs::remove_all(P);return;}S man="{\"maps\":["+one({"\"maps/a.json\"","{\"file\":\"maps/a.json\"}","\"maps/b.json\"","\"a.json\"","5"})+",\"maps/a.json\"]}";std::ofstream(P/"maps/a.json")<<map;if(n(2))std::ofstream(P/"maps/b.json")<<"{}";if(n(20))std::ofstream(P/"game.json")<<man<<(n(12)?"":" ");
 o.project={P.string(),Json::parse(man),!n(20),!n(20),n(20)?std::optional<S>(man):std::nullopt};o.map.path=n(20)?(P/"maps/a.json").string():"";o.map.revision=4;o.map.dirty=!n(20);o.was=n(20)?map:"";
 S rep="{\"captureSha256\":\"q\",\"mapRegion\":\""+one({"map.0","map.1","map.1","map.1","map.1","map.2","map.01","map.","x","map.-1","map.99999999999"})+"\",\"mapIdentity\":\""+one({pulse::identity(map),pulse::identity(map),pulse::identity(map),pulse::identity(map),"","0"})+"\",\"projectIdentity\":\""+one({pulse::identity(man),pulse::identity(man),pulse::identity(man),pulse::identity(man),"","0"})+"\"}";
 S a=studioPulseMap(o,Json::parse(rep),13).dump(-1);fl_str r{};S c;if(try40_pulse(g(P.string()),g(map),g(man),g(o.project.savedManifestText.value_or("")),g(o.map.path),g(o.was),g(rep),o.project.manifestDirty||o.project.rulesDirty||o.map.dirty,&r))c=S("!")+(try40_error()?try40_error():"");else c=str(r);
 same(a.starts_with("{\"status\":\"ready")?"map of a report":"no map of a report "+a,a,c,rep+man);fs::remove_all(P);S t;for(int i=n(40);i>0;--i)t+=char(n(256));same("identity",pulse::identity(t),str(try40_mark(g(t))),t);}

static void rest(){auto run=[&](S o,S a,S b_,S c){return str(try40_run(g(o),g(""),g(a),g(b_),g(c)));};
 auto hex=[&](int k){S s;for(int i=n(12)?k:k-1;i>0;--i)s+=n(200)?"0123456789abcdef"[n(16)]:'A';return n(20)?s:S(size_t(k),'0');};S x=hex(40),y=hex(64),z=n(4)?y:hex(64);same("scope",markupNativeScope(x,y,z,"00000000000000000000000000000001",1)?"yes":"no",run("scope",x,y,z),x+y);
 StudioPreviewPackageScopes::Grant gr;S names;for(S m:{"maps/a.json","maps/b\\\"é.json","maps/c.json"})if(n(2)||names.empty()){gr.maps.insert(m);names+=(names.empty()?"":" ")+m;}gr.picking=n(2);same("grant",previewPackageGrantScript(gr),run("grant",names,B(gr.picking),""),names);same("page",previewPackagePage(previewPackageFixtureBody()),run("page","","",""),"");
 StudioNatureLayers l;StudioWorldProcessLiveOptions v;S pa,pl,out;for(int i=0;i<5;++i){bool ag=n(2);S p="{\"q\":1";for(auto&f:StudioNatureLayers::flags)if(!n(9)){S key=f.key;if(!ag&&key=="physisWind")key="natureWind";if(!ag&&key=="physisFire")key="natureFire";p+=",\""+key+"\":"+odd(B(n(2)));}for(S k:{"modelDebugMode","physisRadius","physisStride","physisLayer","strataColor"})if(!n(4))p+=",\""+k+"\":"+odd(n(5)?N(n(8)):"7.0");for(S k:{"radius","spacing","natureRadius","natureSpacing"})if(!n(4))p+=",\""+k+"\":"+odd(num(0,40));p+="}";pa+=(i?"\n":"")+S(ag?"a":"p")+p;S e;try{l=l.patched(Json::parse(p),ag);}catch(std::exception&x){e=x.what();}out+=(i?"\n":"")+e;}
 for(int i=0;i<4;++i){S p="{\"q\":1";for(auto&f:StudioWorldProcessLiveOptions::flags)if(!n(9))p+=S(",\"")+f.key+"\":"+odd(B(n(2)));if(n(2))p+=",\"layer\":\""+one({"off","off","combined","x"})+"\"";if(!n(3))p+=",\"aetherLayer\":\""+one({"off","smoke"})+"\"";if(!n(3))p+=",\"granularCellCm\":"+odd(N(n(12)*5));p+="}";pl+=(i?"\n":"")+p;S e;try{v=v.patched(Json::parse(p));}catch(std::exception&x){e=x.what();}out+="\n"+e;}
 out+="\n"+l.json(true).dump(-1)+l.json(false).dump(-1)+v.json().dump(-1)+B(v.anyPlanetLayer());same("layers",out,run("layers",pa,pl,""),pa+pl);}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));for(int i=0;i<atoi(v[1]);++i){wild=!n(3);boxes();boxes();files(i);if(i%4==0)pulse_();rest();}for(auto&[a,c]:kinds)std::cout<<c<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}
