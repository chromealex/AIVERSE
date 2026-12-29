#include "engine/livepatch/AssetPatch.h"
#include "engine/livepatch/EffectPatch.h"
#include "engine/livepatch/EntityEffectsPatch.h"
#include "engine/livepatch/LookPatch.h"
#include "engine/livepatch/MaterialPatch.h"
#include "engine/livepatch/PrismaPatch.h"
#include "engine/livepatch/ShaderGraphPatch.h"
#include "engine/livepatch/SoundGenPatch.h"
#include "engine/livepatch/TerrainPatch.h"
#include "engine/livepatch/TextureAuto.h"
#include "engine/livepatch/TypesPatch.h"
#include "engine/livepatch/UiPatch.h"
#include "engine/livepatch/LivePatchSettingsAdapter.h"
#include "engine/data/Checksums.h"
#include "live_try.h"
#include <iostream>
#include <random>
#include <bit>
#include <cstring>
#include <fstream>
#include <sstream>
#include <map>
using namespace nemi; using namespace nemi::livepatch; using S=std::string;
namespace nemi::audio{struct Clip{int id;};struct Playlist{int id;};}
static std::mt19937_64 rng(11);static int n(int k){return int(rng()%k);}
struct Thrown{};
static S bits(float f){return std::to_string(std::bit_cast<uint32_t>(f));}
static uint32_t crc(const void* p,size_t m){static uint32_t t[256];if(!t[1])for(uint32_t i=0;i<256;++i){uint32_t c=i;for(int k=0;k<8;++k)c=c&1?0xEDB88320u^(c>>1):c>>1;t[i]=c;}uint32_t c=~0u;auto*b=(const uint8_t*)p;while(m--)c=t[(c^*b++)&255]^(c>>8);return ~c;}
static S digest(const void*p,size_t m){return std::to_string(m)+"-"+std::to_string(int32_t(crc(p,m)));}
static S digest(const S& s){return digest(s.data(),s.size());}
struct T{std::vector<S> out;std::vector<int> script;size_t at=0;std::shared_ptr<const S> text,file;int number=5;
 int next(){return script[at++%script.size()];}
 void say(S s){out.push_back(std::move(s));}
 bool ask(S s){say(std::move(s));int v=next();if(v==2)throw Thrown{};return v!=0;}
};
static S st(const view::LiveAppearanceMaterialTarget& s){return std::to_string(s.publication)+":"+std::to_string(s.version)+":"+std::to_string(s.material);}
static S fl(std::initializer_list<float> v){S o;for(float f:v){if(!o.empty())o+=",";o+=bits(f);}return o;}
struct Nil final:PreparedPatch{Mutation publish()noexcept override{return Mutation::Done;}Mutation rollback()noexcept override{return Mutation::Done;}};
// a change that keeps its own flag, as real hosts do
struct Flag final:PreparedPatch{bool on=false;Mutation publish()noexcept override{if(on)return Mutation::Unchanged;on=true;return Mutation::Done;}Mutation rollback()noexcept override{if(!on)return Mutation::Unchanged;on=false;return Mutation::Done;}};
static std::unique_ptr<PreparedPatch> chg(T&t,S s){t.say(std::move(s));if(t.next()==0)return {};return std::make_unique<Flag>();}
static S thing(const std::optional<EntityLookValue>& v){if(!v)return "none";S m;for(auto&[k,x]:v->materials){if(!m.empty())m+=",";m+=k+"="+x;}return std::to_string(v->type)+" "+std::to_string(v->variant)+" "+fl({v->scale[0],v->scale[1],v->scale[2]})+" "+m;}
static S j(const Json& x){return x.dump(-1);}
static S eff(int what,uint64_t place,const EffectCandidate&c){return "effect "+std::to_string(what)+" "+std::to_string(place)+" "+std::to_string(c.publication)+" "+std::to_string(c.version)+" "+fl({c.appearance.tint[0],c.appearance.tint[1],c.appearance.tint[2],c.appearance.tint[3],c.appearance.size});}
static S ids(int what,uint64_t place,uint64_t p,uint64_t v){return "effect "+std::to_string(what)+" "+std::to_string(place)+" "+std::to_string(p)+" "+std::to_string(v)+" ";}
static S pid(int what,uint64_t p,uint64_t v){return "post "+std::to_string(what)+" "+std::to_string(p)+" "+std::to_string(v)+" ";}
static std::function<S()> last;
static std::unique_ptr<Adapter> owner(int which,T&t){
 switch(which){
 case 0:return std::make_unique<MaterialAdapter>([&t](MaterialAddress p)->std::optional<MaterialState>{t.say("read "+std::to_string(p.type)+" "+std::to_string(p.choice)+" "+std::to_string(p.material));int v=t.next();if(!v)return {};int w=t.next();return MaterialState{{5,v==2?8u:7u,p.material},{{.5f,.5f,0.f},w?.25f:1.5f,1.f}};},
   [&t](MaterialAddress,view::LiveAppearanceMaterialTarget s,const PbrValues&v){t.say("write "+st(s)+" "+fl({v.color[0],v.color[1],v.color[2],v.roughness,v.metallic}));int r=t.next();if(r==2)throw Thrown{};return r==1?Mutation::Done:t.next()==0?Mutation::Unchanged:Mutation::Indeterminate;});
 case 1:{LookPatchHost h;h.barrier=[&t]{return t.ask("still");};h.read=[&t](const S&m)->std::optional<Json>{t.say("read "+m);if(!t.next())return {};return Json::parse("{\"scale\":2,\"yaw\":1}");};h.write=[&t](const S&m,const Json&v){return t.ask("write "+m+" "+j(v));};h.ready=[&t](const S&m,const Json&v){t.say("ready "+m+" "+j(v));int r=t.next();if(r==2)throw Thrown{};return Preparation(r);};return std::make_unique<LookPatchAdapter>(h);}
 case 2:{EntityLookHost h;h.barrier=[&t]{return t.ask("still");};h.alive=[&t](EntityLookHost::Address a){return t.ask("alive "+std::to_string(a.first)+" "+std::to_string(a.second));};h.findType=[](const S&m){return m=="tank"?0:m=="car"?1:-1;};
   h.read=[&t](EntityLookHost::Address)->std::optional<EntityLookValue>{t.say("read");if(!t.next())return {};EntityLookValue v;v.type=1;v.variant=2;v.scale[1]=2;v.materials={{"a","b"},{"*","c"}};return v;};h.write=[&t](EntityLookHost::Address,const std::optional<EntityLookValue>&v){return t.ask("write "+thing(v));};return std::make_unique<EntityLookAdapter>(h);}
 case 3:return std::make_unique<ShaderGraphAdapter>([&t](MaterialAddress p,const ShaderCandidate&c){return chg(t,"shader "+std::to_string(p.type)+" "+std::to_string(p.choice)+" "+st(c.identity));});
 case 4:return std::make_unique<TextureGraphAdapter>([&t](MaterialAddress,const TextureCandidate&c){S s="textures "+st(c.identity)+" ";if(c.imported){bool f=true;for(auto&m:c.imported->maps){if(!f)s+=" ";f=false;s+=m.output+digest(m.encoded);}}else s+="true";return chg(t,s);});
 case 5:{UiPatchHost h;h.barrier=[&t]{return t.ask("still");};h.exists=[&t](const S&p){return t.ask("has "+p);};h.overlay=[&t](const S&){t.say("now");return t.text;};h.setOverlay=[&t](const S&p,UiPatchHost::Text x){t.say("put "+p+" "+(x?*x:"none"));t.text=x;if(t.next()==2)throw Thrown{};};h.reload=[&t]{return t.ask("reload");};return std::make_unique<UiPatchAdapter>(h);}
 case 6:{ModelPatchHost h;h.source=[&t](const ModelAddress&a)->std::optional<S>{t.say("source "+a.type+" "+std::to_string(a.index));int v=t.next();if(!v)return {};return v==1?"models/a.glb":"models.x/b.gltf";};h.validate=[&t](const S&p,const S&b){return t.ask("check "+p+" "+digest(b));};h.current=[&t](const S&){t.say("now");return t.file;};h.setOverride=[&t](const S&p,std::shared_ptr<const S> b){t.say("put "+p+" "+(b?digest(*b):"none"));int r=t.next();if(r==2)throw Thrown{};if(r)t.file=b;return r!=0;};h.reload=[&t](const S&)->size_t{t.say("reload");int r=t.next();if(r==2)throw Thrown{};return size_t(r);};return std::make_unique<ModelPatchAdapter>(h);}
 case 7:case 8:{
  static std::map<int,std::shared_ptr<const audio::Clip>> C;static std::map<int,std::shared_ptr<const audio::Playlist>> P;
  auto clip=[](int i){auto&c=C[i];if(!c)c=std::make_shared<audio::Clip>(audio::Clip{i});return c;};auto list=[](int i){auto&c=P[i];if(!c)c=std::make_shared<audio::Playlist>(audio::Playlist{i});return c;};
  auto has=[&t](const S&m){return t.ask("has "+m);};
  auto now=[&t](const S&m){t.say("now "+m);int v=t.next();if(v==2)t.number=77;return v==0&&t.next()==0?-1:t.number;};
  auto put=[&t](const S&m,int v){t.say("put "+m+" "+std::to_string(v));int r=t.next();if(r==2)throw Thrown{};if(r)t.number=v;return r!=0;};
  auto kept=std::make_shared<SoundClips>();auto nows=[now,clip,kept](const S&m)->SoundClips{int v=now(m);if(v<0)return {};if(v==1000)return *kept;return {clip(v)};};
  auto puts=[put,kept](const S&m,SoundClips c){if(c[0]->id==1000)*kept=c;return put(m,c[0]->id);};
  if(which==7){SoundPatchHost h;h.exists=has;h.current=nows;h.replace=puts;
   auto files=std::make_shared<std::vector<S>>();h.decode=[&t,clip,files](const S&f)->std::shared_ptr<const audio::Clip>{files->push_back(digest(f));return clip(1000);};
   struct One final:Adapter{T&t;std::shared_ptr<std::vector<S>> f;SoundPatchAdapter a;One(T&t,std::shared_ptr<std::vector<S>> f,SoundPatchHost h):t(t),f(f),a(h){}bool supports(Kind k,std::string_view s)const noexcept override{return a.supports(k,s);}
    std::unique_ptr<PreparedPatch> prepare(const Envelope&e,std::span<const uint8_t> b)override{auto p=a.prepare(e,b);if(!f->empty()){S s="decode ";for(size_t i=0;i<f->size();++i)s+=(i?" ":"")+(*f)[i];t.say(s);if(!t.next())return {};}return p;}};
   return std::make_unique<One>(t,files,h);}
  SoundGenHost h;h.soundExists=has;h.musicExists=has;h.currentSound=nows;h.replaceSound=puts;h.preview=[&t](const S&m){t.say("play "+m);};
  h.renderSound=[&t,clip](const S&m,const Json&x,S&)->SoundClips{t.say("sound "+m+" "+j(x));if(!t.next())return {};return {clip(1000)};};
  h.buildMusic=[&t,list](const S&m,const Json&x,S&)->MusicPlaylist{Json w;if(x.has("music"))w=x["music"];else{w=Json::object();w.set("generate",x["generate"]);}t.say("music "+m+" "+j(w));if(!t.next())return {};return list(2000);};
  h.currentMusic=[now,list](const S&m)->MusicPlaylist{int v=now(m);if(v<0)return {};return list(v);};h.replaceMusic=[put](const S&m,MusicPlaylist p){return put(m,p->id);};
  return std::make_unique<SoundGenAdapter>(h);}
 case 9:{int no=t.script[0];auto num=[&t](int w){return [&t,w](uint64_t p,const EffectCandidate&c){return chg(t,eff(w,p,c));};};
  EffectAdapter::Begin b;if(no!=0)b=[&t](int p,const EffectCandidate&c){return chg(t,eff(0,uint64_t(p),c));};
  EffectAdapter::BeginGpu g,v,q;if(no!=1)g=num(1);if(no!=2)v=num(2);q=num(3);
  return std::make_unique<EffectAdapter>(b,g,v,q,[&t](uint64_t p,const EmissionCandidate&c){return chg(t,ids(4,p,c.publication,c.version)+fl({c.value.burstsPerSecond,c.value.particleLifetime,c.value.particleSpeed,0,0}));},
   [&t](uint64_t p,const SpawnCandidate&c){return chg(t,ids(5,p,c.publication,c.version)+fl({c.value.particlesPerSecond,c.value.particlesPerMeter,c.value.particleLifetime,c.value.particleSpeed,c.value.spread}));},
   [&t](uint64_t p,const ProgramCandidate&c){return chg(t,ids(6,p,c.publication,c.version)+j(c.program));},[&t](uint64_t p,const GraphEffectCandidate&c){return chg(t,ids(7,p,c.publication,c.version)+j(c.graph)+"|"+j(c.overrides));});}
 case 10:{auto a=std::make_unique<EntityEffectsAdapter>([&t](const EntityEffectsCandidate&c){return chg(t,"carried "+std::to_string(c.version)+" "+j(c.block));});last=[p=a.get()]{return p->lastError();};return a;}
 case 11:{int no=t.script[0]*2;
  PrismaAdapter::Begin b;PrismaAdapter::BeginHdr h;PrismaAdapter::BeginStack s;
  if(no!=0)b=[&t](const PrismaCandidate&c){return chg(t,pid(0,c.publication,c.version)+std::to_string(int(c.type))+" "+j(c.values));};
  if(no!=2)h=[&t](const PrismaHdrCandidate&c){return chg(t,pid(2,c.publication,c.version)+render::prismaLiveHdrName(c.mode));};
  if(no!=4)s=[&t](const PrismaStackCandidate&c){S o;for(auto&[k,op]:c.edit){if(!o.empty())o+=" ";o+=std::to_string(int(k))+":"+std::to_string(op.mode==render::PrismaStackOp::Mode::Remove?0:op.mode==render::PrismaStackOp::Mode::Enable?1:op.mode==render::PrismaStackOp::Mode::Disable?2:3);if(op.mode==render::PrismaStackOp::Mode::Set){o+=S(":")+(op.effect.enabled?"1":"0")+":"+std::to_string(int(op.effect.minQuality))+":";for(size_t i=0;i<op.effect.values.size();++i)o+=(i?",":"")+bits(op.effect.values[i]);o+=":"+op.effect.text;}}return chg(t,pid(4,c.publication,c.version)+o);};
  return std::make_unique<PrismaAdapter>(b,[&t](const PrismaOutputCandidate&c){return chg(t,pid(1,c.publication,c.version)+j(c.values));},h,[&t](const PrismaGraphCandidate&c){return chg(t,pid(3,c.publication,c.version)+(c.shaderGraph?j(*c.shaderGraph):"compositor"));},s);}
 case 12:{TerrainPatchHost h;h.editable=[&t]{return t.ask("still");};
  h.current=[&t](TerrainState&s,S*w){t.say("now");if(!t.next()){*w="no ground here";return false;}s.w=9;s.h=6;s.k=2;s.heights.resize(19*13);for(int i=0;i<19*13;++i)s.heights[i]=int16_t((i*37)%50-20);if(!t.next()){s.splat.resize(19*13*4);for(int i=0;i<19*13*4;++i)s.splat[i]=uint8_t((i*13)%256);}return true;};
  h.install=[&t](const TerrainState&s){return t.ask("put "+digest(s.heights.data(),s.heights.size()*2)+" "+digest(s.splat.data(),s.splat.size()));};
  auto a=std::make_unique<TerrainPatchAdapter>(h);last=[p=a.get()]{return p->lastError();};return a;}
 default:{TypesPatchHost h;h.begin=[&t](const TypesCandidate&c,S*w){Json all;S o="types ";for(size_t i=0;i<c.add.size();++i)o+=(i?",":"")+c.add[i].first;o+=" "+(appendTypes(Json::parse("{\"types\":{\"tank\":{\"hp\":1},\"car\":{}}}"),c,all)?j(all):S("refused"))+" ";for(size_t i=0;i<c.spawn.size();++i)o+=(i?" ":"")+c.spawn[i].type+":"+std::to_string(c.spawn[i].owner)+":"+bits(float(c.spawn[i].x))+":"+bits(float(c.spawn[i].z));auto p=chg(t,o);if(!p)*w="host says no";return p;};
  auto a=std::make_unique<TypesPatchAdapter>(h);last=[p=a.get()]{return p->lastError();};return a;}
 }}
// ---------------- payloads
static S q(const S&s){return "\""+s+"\"";}
static S num(std::initializer_list<const char*> v){return *(v.begin()+n(int(v.size())));}
static S unit(){return num({"0","1","0.5","0.25","0.125","1.5","-1","1e999","\"x\""});}
static S okunit(){return n(30)?num({"0","1","0.5","0.25","0.75"}):unit();}
static S idp(int which=0){static const char* v[]={"7","8","5","0","18446744073709551613","18446744073709551615","07","x"};return q(n(12)?which?"7":"5":v[n(8)]);}
static S head(){return "{\"publication\":"+idp()+",\"version\":"+idp(1);}
static S packet(S magic,S h,S body){uint32_t m=uint32_t(h.size());if(n(40)==0)m+=n(3);S o=magic;for(int i=0;i<4;++i)o+=char(m>>(8*i)&255);return o+h+body;}
static std::vector<S> pngs,jpgs;
static S graphs[]={"{\"version\":1,\"domain\":\"postfx\",\"nodes\":[{\"id\":\"a\",\"op\":\"input\",\"inputs\":[]}],\"outputs\":{\"color\":\"a\"}}","{\"version\":1,\"domain\":\"postfx\",\"nodes\":[{\"id\":\"a\",\"op\":\"nosuch\",\"inputs\":[]}],\"outputs\":{\"color\":\"a\"}}","{\"version\":1,\"domain\":\"material\",\"nodes\":[{\"id\":\"a\",\"op\":\"input\",\"inputs\":[]}],\"outputs\":{\"color\":\"a\"}}","{\"version\":1,\"domain\":\"material\",\"nodes\":[{\"id\":\"a\",\"op\":\"nosuch\",\"inputs\":[]}],\"outputs\":{\"color\":\"a\"}}"};
static S word(){return num({"steel","Body","tank","car","*","a","mill","x_1"});}
static S texgraph(){S nodes;int m=1+n(6);std::vector<int> kind;static const char* ops[]={"constant","noise","fbm","voronoi","gradient","color","add","multiply","blend","colorize","invert","normal"};int out=0;
 for(int i=0;i<m;++i){int o=n(12);auto pick=[&](int k){for(int t=0;t<9;++t){if(!i)return -1;int x=n(i);if(kind[x]==k)return x;}return -1;};S in;int a=-1,b=-1,c=-1,gives=0;
  if(o>=6){if(o==8){a=pick(0);b=pick(0);c=pick(0);}else if(o<8){a=pick(0);b=pick(0);}else a=pick(0);if(a<0||(o<9&&b<0)||(o==8&&c<0))o=n(5);}
  if(o==5)gives=1;if(o==9)gives=1;if(o==11)gives=2;
  if(o>=6){in=q("n"+std::to_string(a));if(o<9)in+=","+q("n"+std::to_string(b));if(o==8)in+=","+q("n"+std::to_string(c));}
  S p="{}";if(o==5)p="{\"value\":["+num({"0","0.5","1"})+",0.25,0.75]}";if(o==1||o==2||o==3)p="{\"period\":"+num({"2","4","8"})+",\"seed\":"+std::to_string(n(99))+"}";if(o==9)p="{\"colorA\":[0,0,0],\"colorB\":[1,0.5,0]}";
  if(o==9&&n(2))p="{}";
  nodes+=(i?",":"")+S("{\"id\":\"n")+std::to_string(i)+"\",\"op\":\""+ops[o]+"\",\"inputs\":["+in+"],\"properties\":"+p+"}";kind.push_back(gives);out=i;}
 S outs;std::map<S,int> O;for(int t=0;t<3;++t){int i=n(m);S name=kind[i]==1?num({"color","emissive"}):kind[i]==2?"normal":"ao";if(n(20)==0)name="roughness";O[name]=i;}(void)out;std::vector<std::pair<S,int>> L(O.begin(),O.end());std::shuffle(L.begin(),L.end(),rng);
 for(auto&[k,i]:L)outs+=(outs.empty()?"":",")+q(k)+":"+q("n"+std::to_string(i));
 return "{\"version\":1,\"size\":"+num({"8","16","32","64"})+",\"nodes\":["+nodes+"],\"outputs\":{"+outs+"}}";}
static bool hurt=false;static S pictures(){hurt=false;std::vector<S> names={"ao","color","emissive","metallicRoughness","normal"};S h=head()+",\"maps\":[",b;int c=0;std::shuffle(names.begin(),names.end(),rng);int m=1+n(4);int side=n(int(pngs.size()));
 for(int i=0;i<m;++i){int s=n(12)?side:n(int(pngs.size()));S f=(names[i]=="color"||names[i]=="emissive")&&n(2)?jpgs[s]:pngs[s];if(n(25)==0){f[f.size()/2]^=char(1<<n(8));hurt=true;}if(n(40)==0){f.resize(f.size()/2);hurt=true;}h+=(c++?",":"")+S("{\"output\":")+q(names[i])+",\"bytes\":"+std::to_string(f.size())+"}";b+=f;}
 return packet("LPIMG1\n",h+"]}",b);}
static S mess(S s){if(n(25)==0&&!s.empty()){int i=n(int(s.size()));switch(n(3)){case 0:s.erase(i,1);break;case 1:s[i]=char(n(256));break;default:s.insert(i,1,"{}[],:\"0"[n(8)]);}}return s;}
static void gen(int w,S&target,int&kind,S&p){
 auto pub=[&]{return n(12)?S("5"):num({"0","6","18446744073709551615","18446744073709551616","","x"});};
 auto mat=[&]{return "material:"+num({"0","1","65535","65536"})+":"+num({"0","2"})+":"+num({"3","0"});};
 switch(w){
 case 0:kind=1;target=mat();p=head()+",\"baseColor\":["+okunit()+","+okunit()+","+okunit()+"],\"roughness\":"+okunit()+",\"metallic\":"+okunit()+"}";break;
 case 1:kind=1;target="look:"+num({"tank","a.b","","a/b","x-1"});p="{\"set\":{";for(int i=n(3),k=i;i>0;--i)p+=(i<k?",":"")+q(num({"scale","yaw","materials","variant","model"}))+":"+num({"3","{\"*\":\"steel\"}","null","[1,2]","\"a\""});p+="}"+S(n(2)?",\"remove\":["+q(num({"scale","yaw","fit","bad"}))+"]":"")+"}";break;
 case 2:{kind=1;target="entity-look:"+num({"0","7","4294967295","4294967296"})+(n(15)?":3":"");p="{";auto add=[&](S s){p+=(p.size()>1?",":"")+s;};if(n(2))add("\"type\":"+num({"\"tank\"","\"car\"","null","null","\"none\"","5"}));if(n(2))add("\"variant\":"+num({"0","3","null","null","256","1.5"}));if(n(2))add("\"scale\":"+num({"[1,1,1]","null","null","[2,0.5,1]","[0,1,1]","[1,2]"}));if(n(2))add("\"materials\":"+num({"null","{\"a\":null}","{\"a\":\"steel\",\"b\":\"c\"}","{\"*\":null,\"a\":null}","{}","{\"\":\"x\"}"}));p+="}";break;}
 case 3:kind=3;target=mat();p=head()+",\"graph\":"+graphs[n(20)?2+(n(5)==0):n(2)]+"}";break;
 case 4:kind=2;target=mat();p=n(2)?head()+",\"graph\":"+texgraph()+"}":pictures();break;
 case 5:kind=6;target="ui:"+num({"hud.rml","hud:score.rcss","main.lua","a.lua","..:x.rml","b.txt"});p=num({"<p>x</p>","body{}","\xd0\x96","\xd0","","a"});break;
 case 6:{kind=8;target="model:"+num({"tank","tank:3","tank:100",":1","car:x","car"});S f="glTF"+S(n(30)+8,'x');S fm=num({"glb","glb","glb","obj","gltf","stl"});if(n(20)==0)f[0]='x';p=packet(n(30)?"LPMDL1\n":"LPMDLX\n","{\"format\":"+q(fm)+",\"bytes\":"+std::to_string(f.size()+(n(20)==0))+"}",f);break;}
 case 7:{kind=9;target=num({"sound:shot","sound:","sound-gen:a","sound:a b"});S h="{\"clips\":[",b;for(int i=n(4),k=0;i>=0;--i){S f=num({"RIFF","OggS","fLaC","ID3x","\xff\xfb__","ABCD"})+S(8+n(20),'q');if(f[0]=='A'&&n(6))f[0]='R',f[1]=f[2]='I',f[2]='F',f[3]='F';h+=(k++?",":"")+std::to_string(f.size());b+=f;}p=packet("LPSND1\n",h+"]}",b);break;}
 case 8:kind=9;target=num({"sound-gen:shot","sound-gen:shot","music-gen:calm","music-gen:calm","music-gen:"});p=packet("LPSGEN1\n","{"+num({"\"generate\":\"boom\"","\"generate\":{\"text\":\"calm\",\"n\":3}","\"synth\":[1,2]","\"music\":{\"files\":[]}","\"generate\":1,\"synth\":2"})+num({"",",\"preview\":true",",\"preview\":false",",\"preview\":1",",\"other\":1"})+"}",n(30)?"":"x");break;
 case 9:{kind=5;int c=n(8);static const char*a[]={"effect:","gpu-effect:","volume-effect:","volume-particle-effect:","emission-effect:","spawn-effect:","program-effect:","graph-effect:"};target=a[c]+pub();if(n(30)==0)c=n(8);p=head()+",";
  if(c<4)p+="\"tint\":["+okunit()+",1,"+okunit()+",0.5],\"size\":"+num({"1","1","1","2","0.25","5"})+"}";else if(c==4)p+="\"burstsPerSecond\":"+num({"0","3","120","121"})+",\"particleLifetime\":"+num({"1","0.01","0.5","0.001"})+",\"particleSpeed\":"+num({"0","500","501"})+"}";
  else if(c==5)p+="\"particlesPerSecond\":"+num({"0","100","100000","1e6"})+",\"particlesPerMeter\":1,\"particleLifetime\":"+num({"1","0.5","0","3600"})+",\"particleSpeed\":"+num({"1","2"})+",\"spread\":"+okunit()+"}";
  else if(c==6)p+="\"program\":"+num({"{\"version\":1,\"update\":[{\"target\":\"size\",\"value\":2}]}","{\"version\":1,\"spawn\":[{\"target\":\"size\",\"value\":{\"op\":\"add\",\"a\":{\"var\":\"age\"},\"b\":1}}]}","{\"version\":1,\"update\":[{\"target\":\"size\",\"value\":{\"op\":\"divide\",\"a\":1,\"b\":2}}]}","{\"version\":2}","{}","{\"version\":1,\"collision\":[{\"target\":\"size\",\"value\":2}]}"})+"}";
  else p+="\"graph\":{\"version\":"+num({"1","2","3"})+",\"nodes\":[]},\"overrides\":"+num({"{}","{\"a\":1}","3"})+"}";break;}
 case 10:kind=5;target=n(20)?"fx-entities":"fx-entity";p="{\"version\":"+idp(1)+",\"spectraFx\":"+num({"null","{\"entities\":{\"*\":{\"attach\":[\"a\"]}}}","{\"entities\":{\"unit\":{\"on\":{\"hit\":\"spark\",\"died\":null}}}}","{\"things\":{}}","{\"entities\":{\"x\":{\"on\":{\"hit\":{\"effect\":\"a\",\"seconds\":61}}}}}","{\"entities\":{\"x\":{\"attach\":[{\"effect\":\"a\",\"when\":\"never\"}]}}}","[]"})+"}";break;
 case 11:{kind=0;int c=n(5);static const char*a[]={"prisma:","prisma-output:","prisma-hdr:","prisma-graph:","prisma-stack:"};target=a[c]+pub();p=head()+",";
  auto val=[&]{return num({"0","0.5","1","0.25","-1","2","40","[1,0.5,0]","[1,0.5]","true"});};static const char* E[]={"bloom","colorGrade","vignette","sharpen","fade","letterbox","chromaticAberration","ambientOcclusion","screenSpaceReflections","grain","fxaa","lut","dlss","shaderGraph","nosuch","rayTracedReflections","posterize","smaa","fsr"};
  static const char* K[]={"intensity","threshold","knee","radius","tint","exposure","contrast","saturation","temperature","lift","filter","softness","color","amount","power","bias","maxDistance","thickness","fresnel","edgeFade","roughness","roughCutoff","quality","enabled","minQuality"};
  if(c==0){int e=n(4)?n(9):n(19);static const std::vector<std::vector<const char*>> own={{"intensity","threshold","knee","radius","tint"},{"exposure","contrast","saturation","temperature","tint","lift","filter"},{"intensity","softness","color"},{"amount"},{"amount","color"},{"amount","color"},{"intensity"},{"intensity","radius","power","bias","color"},{"intensity","maxDistance","thickness","fresnel","edgeFade"}};p+=S("\"effect\":")+q(E[e])+",\"values\":{";int m=1+n(3);for(int i=0;i<m;++i){S k=e<9&&n(12)?own[e][n(int(own[e].size()))]:K[n(25)];p+=(i?",":"")+q(k)+":"+((k=="tint"&&e==0||k=="lift"||k=="filter"||k=="color")&&n(5)?S("[1,0.5,0]"):n(5)?num({"0","0.5","1","0.25"}):val());}p+="}}";}
  if(c==1)p+="\"values\":{"+num({"\"toneMapping\":true","\"manualEV\":3","\"manualEV\":13,\"toneMapping\":false","\"manualExposure\":1","","\"x\":1","\"manualExposure\":false,\"manualEV\":-12"})+"}}";
  if(c==2)p+="\"mode\":"+num({"\"on\"","\"off\"","\"auto\"","\"x\"","1"})+"}";
  if(c==3){if(n(2))p+="\"shaderGraph\":"+graphs[n(4)?0:n(4)]+"}";else{S g=graphs[n(4)?0:1];p+="\"compositor\":"+num({"{\"targets\":[{\"id\":\"half\",\"divisor\":2}],\"passes\":[{\"op\":\"downsample\",\"input\":\"scene\",\"output\":\"half\"}],\"output\":\"half\"}","{\"targets\":[],\"passes\":[]}"});if(n(3)==0){p.erase(p.rfind("\"passes\":"));p+="\"passes\":[{\"op\":\"shaderGraph\",\"input\":\"scene\",\"output\":\"half\",\"graph\":"+g+"}],\"output\":\"half\"}";}p+="}";}}
  if(c==4){p+="\"effects\":{";int m=1+n(4);for(int i=0;i<m;++i){S e=E[n(6)?n(12):n(19)];p+=(i?",":"")+q(e)+":";int k=n(4);if(k<3)p+=num({"null","true","false"});else{p+="{";int z=n(3);for(int y=0;y<z;++y)p+=(y?",":"")+q(K[n(25)])+":"+val();if(n(4)==0)p+=(z?",":"")+S("\"type\":")+q(n(3)?e:"grain");p+="}";}}p+="}}";}
  break;}
 case 12:{kind=10;target="terrain";p="{\"strokes\":[";int m=1+n(3);for(int i=0;i<m;++i){p+=i?",":"";bool paint=n(3)==0;p+=S("{\"tool\":")+(paint?"\"paint\",\"layer\":"+num({"0","1","2","3","4"}):"\"sculpt\",\"op\":"+q(num({"raise","lower","smooth","flatten","noise","set","erode","stamp"})))+",\"radius\":"+num({"1","2","0.5","3.25","0.05"})+",\"strength\":"+num({"0.5","1","0.25","2"})+",\"hardness\":"+num({"0","0.5","1"});if(!paint){if(n(2))p+=",\"seed\":"+num({"1","77","4294967295","3000000000"});if(n(2))p+=",\"angle\":"+num({"0.5","-1","3"});if(n(2))p+=",\"stamp\":"+q(num({"crater","mesa","dunes","rocks"}));}p+=",\"points\":[";bool far=n(8)==0;for(int k=n(3),z=0;k>=0;--k)p+=(z++?",":"")+S("[")+(far?"400":num({"0","3","4.5","9","-1"}))+","+num({"0","2","5.75","6"})+"]";p+="]}";}p+="]}";break;}
 default:kind=10;target="types";p="{\"add\":{"+q(num({"mill","tank","a b","x_1"}))+":{\"hp\":5,\"view\":{\"scale\":2}}"+(n(2)?",\"zz\":{\"id\":"+q(num({"zz","y"}))+"}":"")+"}"+(n(2)?",\"spawn\":[{\"type\":"+q(word())+",\"owner\":"+num({"0","3","256"})+",\"x\":1.5,\"z\":-2}]":"")+"}";
 }
 if(w!=3&&(w!=5||n(6)==0))p=mess(p);if(n(60)==0)kind=n(11);if(n(80)==0)target=mess(target);}
static S text(fl_str s){return S(s.ptr,size_t(s.len));}
int main(int c,char**v){
 (void)c;const int N=atoi(v[1]);
 for(int i=0;i<4;++i){for(auto[e,o]:{std::pair{".png",&pngs},{".jpg",&jpgs}}){std::ifstream f("pic"+std::to_string(i)+e,std::ios::binary);std::stringstream s;s<<f.rdbuf();o->push_back(s.str());}}
 long bad=0,total=0;
 for(int w=0;w<14;++w){long prepared=0,published=0,back=0,b=0;std::map<S,int> why;
  for(int k=0;k<N;++k){S target,p;int kind;gen(w,target,kind,p);T t;t.script.resize(17);int calm=n(3);for(auto&x:t.script)x=calm==0?n(3):calm==1?1:n(6)?1:n(3);t.script[0]=n(3);
   if(t.script[0]){t.text=std::make_shared<const S>("old");t.file=std::make_shared<const S>("\1\2\3");}t.at=0;
   std::vector<int32_t> ops={0};for(int i=n(7);i>0;--i)ops.push_back(n(6)?1+(ops.back()==1):n(3));
   last=nullptr;std::vector<int> scr=t.script;auto a=owner(w,t);bool y=a->supports(Kind(kind),target);t.say(y?"yes":"no");
   if(y){Envelope e;e.kind=Kind(kind);e.target=target;std::unique_ptr<PreparedPatch> P;S th;try{P=a->prepare(e,{(const uint8_t*)p.data(),p.size()});}catch(...){if(w==12)th="not at the paused barrier";}
    if(P){++prepared;t.say("prepared");for(int o:ops){int r=o==0?int(P->poll()):o==1?int(P->publish()):int(P->rollback());published+=o==1&&r==0;back+=o==2&&r==0;t.say((o==0?"poll=":o==1?"publish=":"rollback=")+std::to_string(r));}}
    else t.say("refused "+(!th.empty()?th:last?last():S()));}
   S want;for(auto&s:t.out)want+=(want.empty()?"":"\n")+s;
   std::vector<int32_t> s32(scr.begin(),scr.end());
   S got=text(live_try(w,kind,{(char*)target.data(),(int64_t)target.size()},{(uint8_t*)p.data(),(int64_t)p.size()},{s32.data(),(int64_t)s32.size()},{ops.data(),(int64_t)ops.size()}));
   ++total;if(want!=got){++b;if(b<=2)std::cout<<"--- "<<w<<" "<<target<<"\n"<<(p.size()<700?p:S("(long)"))<<"\nOLD\n"<<want<<"\nNEW\n"<<got<<"\n";}
  }
  bad+=b;std::cout<<"owner "<<w<<": prepared "<<prepared<<" published "<<published<<" back "<<back<<" differ "<<b<<"\n";}
 // pictures and graphs
 long done=0,b=0;for(int k=0;k<N/4;++k){hurt=false;S p=n(2)?head()+",\"graph\":"+texgraph()+"}":pictures();S want;std::span<const uint8_t> sp((const uint8_t*)p.data(),p.size());auto o=parseTextureCandidate(sp,0);if(!o)want="refused";else try{auto r=o->imported?decodeImportedTextureSet(*o->imported):evaluateCpuTextureSet(o->graph);want=std::to_string(r.program.size)+" ";size_t i=0;for(auto&[name,x]:r.program.outputs){want+=(i?" ":"")+name+digest(r.images[i].rgba.data(),r.images[i].rgba.size());++i;}++done;}catch(...){want="failed";}
  S got=text(live_try_pictures({(uint8_t*)p.data(),(int64_t)p.size()},false));if(want!=got&&hurt){static int h=0;std::cout<<"hurt picture "<<++h<<(got=="failed"?" refused":" other pixels")<<"\n";}else if(want!=got&&++b<=3)std::cout<<"PIC "<<(p.size()<900?p:S("long"))<<"\nOLD "<<want<<"\nNEW "<<got<<"\n";++total;}
 std::cout<<"pictures "<<done<<" differ "<<b<<"\n";bad+=b;b=0;
 for(int k=0;k<N;++k){bool h=n(9),r=n(2);size_t s=n(3)?size_t(1)<<n(11):size_t(n(600)),m=size_t(n(40));if(int(chooseTextureRoute(h,r,s,m))!=std::array{1,2,0}[size_t(0)]&&false)++b;int o=int(chooseTextureRoute(h,r,s,m));int want=o==0?1:o==1?2:0;b+=live_try_route(h,r,int(s),int(m))!=want;++total;
  render::graph::Program P;P.domain=n(9)?"material":"postfx";S outs;static const char*O[]={"color","roughness","metallic","occlusion","emission","normal","vertexOffset"};for(int i=0;i<7;++i)if(i==0?n(9):i==6?n(9)==0:n(2)){P.outputs[O[i]]="x";outs+=(outs.empty()?"":" ")+S(O[i]);}int32_t f[6]={n(9)==0,n(9)==0,n(9)?1+n(48):n(60),n(9)?n(5):n(9),n(9)==0,n(9)==0};if(f[0])P.textures={"t"};P.linearRadianceSlots=unsigned(f[1]);P.nodes=f[2];P.samples=f[3];P.minQuality=f[4];P.usesVirtualTexture=f[5];b+=compatibleLiveShader(P)!=live_try_shader({(char*)P.domain.data(),(int64_t)P.domain.size()},{(char*)outs.data(),(int64_t)outs.size()},{f,6});++total;}
 std::cout<<"routes and shaders differ "<<b<<"\n";bad+=b;b=0;
 // sessions
 long okays=0;std::map<int,long> cov;
 for(int k=0;k<N/4;++k){std::vector<uint64_t> R;std::vector<S> TT={"material:1:0:0","a/b","sound:x","..",""};S want;Session s;struct Toy{int poll=0,pub=0,roll=0,rel=0;}toy;bool sup=true;
  struct PP final:PreparedPatch{Toy&t;PP(Toy&t):t(t){}~PP()override{++t.rel;}Preparation poll()noexcept override{return Preparation(t.poll);}Mutation publish()noexcept override{return Mutation(t.pub);}Mutation rollback()noexcept override{return Mutation(t.roll);}};
  struct AA final:Adapter{Toy&t;bool&s;AA(Toy&t,bool&s):t(t),s(s){}bool supports(Kind,std::string_view)const noexcept override{return s;}std::unique_ptr<PreparedPatch> prepare(const Envelope&,std::span<const uint8_t>)override{if(t.poll==3)return {};return std::make_unique<PP>(t);}}ad(toy,sup);
  struct VV final:Verifier{bool ok=true;bool verify(const Envelope&,std::span<const uint8_t>)noexcept override{return ok;}}ve;
  auto scope=[](uint64_t e){return Scope{S(40,e==1?'b':'a'),S(e==2?63:64,'c'),S(32,e==3?'G':'d'),e==4?0u:e==5?9u:8u};};
  auto ident=[](uint64_t i){S o;for(int z=0;z<7;++z)o+="0123";char h[8];snprintf(h,8,"%02x%02x",int(i&255),int(i>>8&255));return o+h;};
  int steps=n(20)?60:900;bool many=steps>100;uint64_t id=1;
  for(int i=0;i<steps;++i){uint64_t r[12]{};bool wild=n(many?400:12)==0;int guess=s.phase()==Phase::Idle?(i==0?0:1):s.phase()==Phase::Staged?(n(4)?3:n(2)?2:6):s.phase()==Phase::Preview?(n(2)?4:5):8;r[0]=uint64_t(n(many?500:15)?guess:n(9));r[1]=wild?n(6):0;r[2]=wild?n(3):1;r[3]=wild?n(8):0;if(r[0]==1&&n(many?100:20))++id;r[4]=wild&&n(2)?n(4):id;r[5]=wild?s.revision()+n(2):s.revision();r[6]=wild&&n(3)==0?2:1;
   uint64_t x=n(many?300:6)?1:uint64_t(n(4));x|=uint64_t(n(many?300:8)?0:n(4))<<2|uint64_t(n(many?300:8)?0:n(4))<<4;for(int z=6;z<10;++z)if(n(many?900:25)==0)x|=1ull<<z;if((x&3)==3||(x>>2&3)==3||(x>>4&3)==3)x&=~(uint64_t)0x3c;r[7]=x;r[8]=wild?n(6):0;r[9]=n(many?900:30)?1:uint64_t(n(13));r[10]=n(many?900:30)?0:uint64_t(n(5));r[11]=n(many?900:30)?3:0;
   R.insert(R.end(),r,r+12);Barrier b{scope(r[1]),r[2],!(r[3]&1),!(r[3]&2),!(r[3]&4)};S me=ident(r[4]);int res=0;
   switch(r[0]){case 0:res=int(s.open(b));break;case 1:{toy.poll=int(x&3);toy.pub=int(x>>2&3);toy.roll=int(x>>4&3);sup=!(x>>6&1);ve.ok=!(x>>7&1);Envelope e{scope(r[8]),(x>>8&1)?me+"0":me,S((x>>9&1)?60:64,'f'),r[5],r[6],Kind(r[9]),TT[r[10]]};std::vector<uint8_t> d(r[11],1);res=int(s.stage(b,e,d,ve,ad));break;}case 2:res=int(s.poll(b));break;case 3:res=int(s.preview(b,me));break;case 4:res=int(s.accept(b,me));break;case 5:res=int(s.rollback(b,me));break;case 6:res=int(s.discard(b,me));break;case 7:res=int(s.close(b));break;default:s.ownerResetConfirmed();}
   okays+=res==0;++cov[res];want+=(want.empty()?"":" ")+std::to_string(res)+"/"+std::to_string(int(s.phase()))+"/"+std::to_string(s.revision())+"/"+std::to_string(toy.rel)+(s.resumeAllowed()?"+":"-");++total;}
  S tt;for(size_t i=0;i<TT.size();++i)tt+=(i?"\n":"")+TT[i];S got=text(live_try_session({R.data(),(int64_t)R.size()},{tt.data(),(int64_t)tt.size()}));if(want!=got&&++b<=1){size_t i=0;while(want[i]==got[i])++i;std::cout<<"SESSION at "<<i<<"\n"<<want.substr(i>60?i-60:0,120)<<"\n"<<got.substr(i>60?i-60:0,120)<<"\n";}}
 std::cout<<"sessions ok steps "<<okays<<" differ "<<b<<" results";for(auto[r,m]:cov)std::cout<<" "<<r<<":"<<m;std::cout<<"\n";bad+=b;
 std::cout<<"total "<<total<<" differ "<<bad<<"\n";return bad!=0;}
