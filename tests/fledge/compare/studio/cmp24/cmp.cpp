#include "engine/atlas/TextureLibrary.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/mods/Mods.h"
#include "tests/fledge/trace_device.h"
#include "lib_try.h"
#include <bit>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
using namespace nemi; using S=std::string; namespace fs=std::filesystem;
static std::mt19937_64 rng(5); static int n(int k){return int(rng()%uint64_t(k));}
struct Dev:TraceDevice{uint64_t gone=0;void destroyTexture(gfx::TextureHandle t)override{gone+=(t.id*0x9E3779B97F4A7C15ull)^(uint64_t(t.id)<<7);textures.erase(t.id);}};
static long steps=0,differ=0,rounds=0; static std::map<S,long> kinds;
static S bits(const float*v,size_t c){S o;for(size_t i=0;i<c;++i)o+=(i?",":"")+std::to_string(std::bit_cast<uint32_t>(v[i]));return o;}
static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
struct Given{std::vector<fl_str> names;std::vector<int> sizes;S blob;std::vector<S> keep;
 explicit Given(const std::map<S,S>&f){for(auto&[k,v]:f){names.push_back(g(k));sizes.push_back(int(v.size()));blob+=v;}}
 fl_arr_str n(){return {names.data(),int64_t(names.size())};}fl_arr_int s(){return {sizes.data(),int64_t(sizes.size())};}fl_arr_u8 b(){return {(uint8_t*)blob.data(),int64_t(blob.size())};}};
static S coded(const atlas::Image&i,const char*kind){fl_arr_u8 out{};S k=kind;if(try_encoded({(uint8_t*)i.rgba.data(),int64_t(i.rgba.size())},i.width,i.height,g(k),&out)){std::cout<<"cannot encode "<<lib_try_error()<<"\n";return "";}return S((char*)out.ptr,size_t(out.len));}
static atlas::Image pic(int w,int h,bool opaque){atlas::Image i{w,h,{}};for(int k=0;k<w*h;++k){for(int c=0;c<3;++c)i.rgba.push_back(uint8_t(n(256)));i.rgba.push_back(opaque?255:uint8_t(n(3)?n(256):0));}return i;}
static S file(const atlas::Image&i){int k=n(8);if(k<3)return atlas::encodeRtex(i,true,n(2),n(2));return coded(i,k<6?"png":k==6?"tga":"jpg");}
static void hurt(S&s){if(s.empty())return;for(int k=1+n(3);k--;)s[size_t(n(int(s.size())))]=char(n(256));}
static void differs(const S&what,const S&a,const S&b){size_t i=0;while(i<a.size()&&i<b.size()&&a[i]==b[i])++i;i=i>60?i-60:0;if(++differ<8)std::cout<<"differ "<<what<<"\n A "<<a.substr(i,260)<<"\n B "<<b.substr(i,260)<<"\n";}
static void atlasRound(){
 atlas::Manifest m;std::map<S,S> files;std::vector<S> paths;
 int pages=1+n(3);bool broken=n(12)==0;
 for(int p=0;p<pages;++p){int w=8+n(50),h=8+n(50);bool op=n(4)==0;auto i=pic(w,h,op);atlas::Page pg;pg.file="_atlas/g-"+std::to_string(p)+".x";pg.group="g";pg.width=w;pg.height=h;pg.alpha=!op;pg.mips=n(2);
  if(n(12)==0)i=pic(1+n(w),1+n(h),op);
  if(n(10)){auto f=file(i);if(n(25)==0&&atlas::isRtex(f)){f[size_t(n(24))]=char(n(256));}files[pg.file]=f;}
  m.pagesMut().push_back(pg);}
 auto region=[&](int sw,int sh){atlas::Region r;r.page=n(pages);auto&pg=m.pages()[size_t(r.page)];r.rotated=n(2);int mw=std::min(r.rotated?pg.height:pg.width,sw),mh=std::min(r.rotated?pg.width:pg.height,sh);r.w=1+n(mw);r.h=1+n(mh);r.x=n(pg.width-(r.rotated?r.h:r.w)+1);r.y=n(pg.height-(r.rotated?r.w:r.h)+1);r.sourceW=sw;r.sourceH=sh;r.offsetX=n(sw-r.w+1);r.offsetY=n(sh-r.h+1);if(n(15)==0)r.offsetX+=n(3);
  if(n(3)==0){float a=float(n(r.w*16+1))/16,b=float(n(r.h*16+1))/16;r.mesh={a,0,float(r.w),b,a,float(r.h),0,b};}return r;};
 for(int k=n(6);k>=0;--k){S p="ui/a"+std::to_string(n(20))+".png";m.add(p,region(1+n(40),1+n(40)));paths.push_back(p);}
 for(int k=n(3);k--;){S p="ui/s"+std::to_string(k)+".png";int c=1+n(4),r=1+n(3),fw=1+n(12),fh=1+n(12);m.addSheet(p,{c,r,c*fw,r*fh});for(int i=0;i<c*r;++i)m.add(atlas::sheetFramePath(p,i),region(fw,fh));paths.push_back(p);paths.push_back(atlas::sheetFramePath(p,n(c*r)));}
 S list=m.serialize();if(broken)hurt(list);if(n(20))files[atlas::kManifestPath]=list;
 for(int k=n(4);k--;){S p="loose"+std::to_string(k);auto f=file(pic(1+n(30),1+n(30),n(2)));if(n(10)==0&&atlas::isRtex(f))f.resize(size_t(n(int(f.size()))));if(n(12)==0)f="not a picture";files[p]=f;paths.push_back(p);}
 paths.push_back("gone");
 std::vector<int> ops;std::vector<S> at;std::vector<float> spots;for(int k=25;k--;){int o=n(16);ops.push_back(o<9?0:o<13?1:o==13?2:3);at.push_back(paths[size_t(n(int(paths.size())))]);spots.push_back(float(n(640))/16);spots.push_back(float(n(640))/7);}
 Dev A,B;int fails=n(5)?0:200;A.fails=B.fails=fails;S a;
 auto read=[&](const S&p,S&o){auto i=files.find(p);if(i==files.end())return false;o=i->second;return true;};
 const bool linear=n(2);
 {atlas::TextureLibrary l(A,read,linear?gfx::Filter::Linear:gfx::Filter::Nearest);
  for(size_t i=0;i<ops.size();++i){S s;if(ops[i]==0){auto*t=l.get(at[i]);if(!t)s="none";else{float uv[2];atlas::mapUV(*t,spots[2*i],spots[2*i+1],uv[0],uv[1]);
    s=std::to_string(t->texture.id)+" "+bits(t->uv,8)+" "+std::to_string(t->w)+" "+std::to_string(t->h)+" "+std::to_string(t->offsetX)+" "+std::to_string(t->offsetY)+" "+std::to_string(t->sourceW)+" "+std::to_string(t->sourceH)+" "+(t->rotated?"1":"0")+(t->opaque?"1":"0")+" "+std::to_string(t->page)+" "+(t->mesh?bits(t->mesh->data(),t->mesh->size()):S())+" "+bits(uv,2);}}
   else if(ops[i]==1){atlas::Image o;if(l.loadImage(at[i],o)){int64_t h=7;for(size_t k=0;k<o.rgba.size();k+=4){uint32_t t;std::memcpy(&t,&o.rgba[k],4);h=(h*1000003^int64_t(t))&0xffffffffffLL;}s=std::to_string(o.width)+" "+std::to_string(o.height)+" "+std::to_string(h);}else s="no picture";}
   else if(ops[i]==2){l.clear();s="clear";}else s=std::to_string(l.residentPages())+" "+(l.atlased(at[i])?"1":"0")+" "+std::to_string(l.manifest().pages().size());
   kinds[s=="none"||s=="no picture"?s:"op"+std::to_string(ops[i])]++;a+=(i?"\n":"")+s;}
 }
 Given f(files);std::vector<fl_str> ps;for(auto&p:at)ps.push_back(g(p));
 S b;{gfx::DeviceDoor door(B);fl_str o=try_atlas(door.door(),linear?1:0,f.n(),f.s(),f.b(),{ops.data(),int64_t(ops.size())},{ps.data(),int64_t(ps.size())},{spots.data(),int64_t(spots.size())});b=S(o.ptr,size_t(o.len));if(const char*e=lib_try_error())b+=S("!!")+e;}
 steps+=long(ops.size());if(a!=b)differs("atlas",a,b);else if(A.hash!=B.hash||A.calls!=B.calls||A.gone!=B.gone)differs("device",std::to_string(A.calls),std::to_string(B.calls));
}
static S sha(const S&s);
static void put(const fs::path&p,const S&s){fs::create_directories(p.parent_path());std::ofstream(p,std::ios::binary)<<s;}
static void modsRound(){
 static const fs::path root=fs::temp_directory_path()/"nemi-cmp24";fs::remove_all(root);
 static const std::vector<S> targets{"game.json","rules/units.json","ui/a.txt","Ui/B.JSON","rules/x.json","maps/m.json"};
 static const std::vector<S> bodies{R"({"a":1,"b":{"c":2}})",R"({"a":null,"n":[1,2]})",R"({"nativeModules":[{"id":"m1"},{"id":"m2","modTwin":"x"},3]})","text","",R"({"nativeModules":"no"})"};
 for(int k=n(4);k--;){S id="mod"+std::to_string(k);fs::path d=root/id;S files;
  for(int j=n(5);j--;){int t=n(3);S p=t==0?"files/"+targets[size_t(n(20)?1+n(5):0)]:t==1?"patches/"+targets[size_t(n(20)?1+n(5):0)]:"logic/m"+std::to_string(1+n(3))+".twin.lua";if(fs::exists(d/p)||(t==1&&p.ends_with("a.txt")))continue;put(d/p,t==2?"return "+std::to_string(n(9)):bodies[size_t(n(6))]);}
  put(d/"mod.json",R"({"abi":"aiverse-game-mod-1","id":")"+id+R"(","version":"1.0.0","title":"t","game":{"id":"demo","version":">=1.0.0 <2.0.0"},"permissions":[],"files":{}})");
  try{mods::listFiles(d.string());}catch(const std::exception&){}
 }
 fs::create_directories(root);
 S game=R"({"id":"demo","version":")"+S(n(2)?"1.2.0":"1.0.0")+R"(","mods":{"enabled":)"+(n(9)?"true":"false")+R"(,"allowUnsigned":true,"allow":["assets","data","ui","logic"],"sandbox":["assets","data","ui","logic"]}})";
 if(n(6)==0)game=R"({"id":7,"mods":{"enabled":true,"allowUnsigned":true}})";
 S order=n(3)?S(R"({"schema":1,"order":["mod2","mod0"],"disabled":["mod)")+std::to_string(n(5))+"\"]}":n(2)?"":"my-mod";bool always=n(2);
 std::map<S,S> own;for(auto&t:targets)if(n(3))own[t]=bodies[size_t(n(6))];
 std::vector<S> paths;for(int k=12;k--;){S t=n(8)?targets[size_t(n(6))]:"other.json";paths.push_back(n(4)?t:n(2)?"./"+t:"x\\..//"+t);}
 mods::Policy p{Json::parse(game),"",always};auto set=mods::resolve(p,{root.string()},order);
 S a=std::to_string(set.activeCount())+"\n"+set.report().dump(-1);if(set.activeCount())kinds["sets of mods"]++;
 for(auto&q:paths){S o;bool y=set.read(q,[&](const S&x,S&out){auto i=own.find(x);if(i==own.end())return false;out=i->second;return true;},o);a+=y?"\n="+o:"\n-";kinds[y?"mod reads":"mod leaves"]++;}
 try{a+="\n"+mods::newManifest(order,"T","A",p.game);}catch(const std::exception&e){a+=S("\n! ")+e.what();}
 Given f(own);std::vector<fl_str> ps;for(auto&q:paths)ps.push_back(g(q));S r=root.string();fl_str folder=g(r),out{};S none;
 S b=try_mods(g(game),g(none),always,{&folder,1},g(order),f.n(),f.s(),f.b(),{ps.data(),int64_t(ps.size())},&out)?S("failed ")+lib_try_error():S(out.ptr,size_t(out.len));
 // the report as C++ writes it
 size_t x=b.find('\n'),y=b.find('\n',x+1);if(y!=S::npos)b=b.substr(0,x+1)+Json::parse(b.substr(x+1,y-x-1)).dump(-1)+b.substr(y);
 steps+=long(paths.size())+2;if(a!=b)differs("mods",a,b);
}
int main(int c,char**v){int many=c>1?atoi(v[1]):100;if(!std::freopen("/dev/null","w",stderr))return 1;for(int i=0;i<many;++i){atlasRound();++rounds;if(i%4==0)modsRound();}
 for(auto&[k,x]:kinds)std::cout<<k<<": "<<x<<"\n";std::cout<<rounds<<" rounds, steps "<<steps<<" differ "<<differ<<"\n";return differ!=0;}
