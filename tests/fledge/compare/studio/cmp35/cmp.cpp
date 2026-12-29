#include "apps/studio-native/StudioTextResourceRepair.h"
#include "apps/studio-native/StudioHistoryCoordinator.h"
#include "engine/fledge/Call.h"
#include <iostream>
#include <random>
extern "C"{fl_str try35_edit(fl_arr_str,fl_str,bool);int32_t try35_row(fl_str,bool,fl_str*);int32_t try35_slots(fl_str,fl_str,fl_arr_str,fl_arr_str,fl_str*);int32_t try35_model(fl_str,fl_str,fl_str*);int32_t try35_start(fl_str,fl_str*);int32_t try35_batch(fl_str,fl_arr_str,int32_t,fl_str*);const char*try35_error(void);}
using namespace nemi;using namespace nemi::studio;using S=std::string;namespace fs=std::filesystem;using E=editor::ProjectFileEdit;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::vector<S> l){return l[size_t(n(int(l.size())))];}
static std::map<S,long> kinds;static long differ=0;static S root;
static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
struct Many{std::vector<fl_str> v;Many(const std::vector<S>&a){for(auto&x:a)v.push_back(g(x));}fl_arr_str c(){return {v.data(),int64_t(v.size())};}};
static S got(fl_str o){return try35_error()?S("!")+try35_error():S(o.ptr,size_t(o.len));}
template<class F,class...A>S call(F f,A...a){fl_str o{};if(f(a...,&o))return S("!")+try35_error();return S(o.ptr,size_t(o.len));}
template<class F>S run(F f){try{return f();}catch(std::exception&x){return S("!")+x.what();}}
static S vis(S s){for(auto&c:s)if(uint8_t(c)<32&&c!='\n')c='~';return s;}
static void same(const S&what,S a,const S&b){if(what=="row"&&(a.starts_with("!number")||a.starts_with("!integer")))a="!Invalid compact GLB snapshot metadata";S k=a.empty()||a[0]!='!'?S("fine"):a.substr(0,60);auto p=k.find(root);if(p!=S::npos)k=k.substr(0,p);kinds[what+" "+k]++;
 if(a!=b&&++differ<7){size_t i=0;while(i<a.size()&&i<b.size()&&a[i]==b[i])++i;size_t z=i>100?i-100:0;std::cout<<"differ "<<what<<"\n A "<<vis(a.substr(z,300))<<"\n B "<<vis(b.substr(z,300))<<"\n";}}
static S u32(uint32_t x){S s(4,0);for(int i=0;i<4;++i)s[size_t(i)]=char(x>>(8*i));return s;}
static S json(){return one({"{}","{\"a\":1}","{\"images\":[{\"uri\":\"a.png\"},{\"uri\":\"\\u00e9.png\"}],\"n\":1.50}","{ \"b\" : [1,2,3], \"c\":{\"d\":null} }","[1]","{bad","{\"x\":\"\xd0\xb6\"}","{\"a\":1e3,\"b\":true}"});}
static S tail(){S t;int k=n(3);while(k--){int q=4*n(5);t+=u32(uint32_t(n(15)?q:q+1))+(n(15)?S("BIN\0",4):S("JSON"));for(int i=0;i<q;++i)t+=char(n(256));}if(!n(12))t+="abc";return t;}
static S glb(const S&j,const S&t){auto s=fledge::glbPrefix(j,t.size());s+=t;if(!n(12)&&s.size())s[size_t(n(int(s.size())))]^=char(1<<n(8));if(!n(20))s.resize(size_t(n(int(s.size())+1)));return s;}
static S dae(){S s=one({"<?xml version=\"1.0\"?>\n",""})+"<"+(n(15)?"":"x")+"COLLADA><library_images>";int k=n(4);while(k--)s+=one({"<image id='a'><init_from>a.png</init_from></image>","<image><init_from> ./b &amp; c.png\n</init_from></image>","<image><init_from><ref>r.png</ref></init_from></image>","<image/>","<image><init_from></init_from></image>","<image><init_from>  </init_from></image>","<image><init_from>a<!-- c -->b</init_from></image>","<image><init_from><![CDATA[x.png]]></init_from></image>","<image><init_from>\xd0\xb6.png</init_from></image>","<image><init_from>\xf0\x9f\x98\x80</init_from></image>","</library_images><library_images>","<image><init_from><hex>00</hex></init_from></image>"});s+="</library_images></";s+=(s.find("<xCOLLADA")==S::npos?"":"x");s+="COLLADA>";if(!n(12))s=s.substr(0,size_t(n(int(s.size()))));int o=n(6);if(o==1||o==2)s=fledge::toUtf16(s,o);if(!n(30)&&o==1)s+="\0";if(!n(20)&&o==2)s+="x";return s;}
static S wave(){S s;int k=n(8);while(k--)s+=one({"mtllib a.mtl\n"," mtllib a b.mtl \r\n","newmtl m\n","map_Kd -s 1 1 1 t.png\n","\tbump b.png\n","# c\n","v 1 2 3\n","norm n.png","\n","map_Ke\n"});return s;}
static S bytes(const S&p){auto e=fs::path(p).extension();if(e==".dae")return n(12)?dae():wave();if(e==".glb"||e==".gltf")return n(3)==(e==".glb"?0:1)?json():glb(json(),tail());return n(3)?wave():glb(json(),tail());}
static S path(){return one({"a.glb","d/b.glb","m.gltf","x.obj","x.mtl","x.dae","x.dae","content/a.material.json","content/../a.material.json","content//a.material.json","a.material.json",".glb","q.png","a.GLB","..","x.","d.glb/e"});}
static S show(const E&e){return e.path.generic_string()+"|"+e.before+"|"+e.after+"|"+e.tailDigest+"|"+std::to_string(e.tailBytes);}
static std::vector<S> flat(const E&e){return {e.path.generic_string(),e.before,e.after,e.tailDigest,std::to_string(e.tailBytes)};}
static E make(const S&p){E e;e.path=p;S j=json(),k=n(4)?json():j,t=tail();int q=n(4);if(q==0){e.before=bytes(p);e.after=bytes(p);}else if(q==1){e.before=glb(j,t);e.after=glb(k,n(10)?t:tail());}else if(q==2){e.before=fledge::glbPrefix(j,t.size());e.after=fledge::glbPrefix(k,t.size());pack::Sha256 h;h.update(t.data(),t.size());auto d=h.finish();e.tailDigest=pack::toHex(d.data(),d.size());e.tailBytes=t.size();if(!n(10))e.tailBytes++;if(!n(15))e.tailDigest=one({"abc",S(64,'A'),S(64,'0')});if(!n(20))e.tailDigest="";}else{e.before=json();e.after=json();}return e;}
static void edits(){E e=make(path());bool bin=n(4);
 S a=run([&]{studioValidateModelRepairBytes(e);return S("ok");});kinds["check "+a.substr(0,50)]++;a+="\n"+run([&]{auto r=studioEncodeResourceEdit(e);return r.dump(-1)+"\n"+run([&]{return show(studioDecodeResourceEdit(r,bin));});});a+="\n"+S(studioRepairModelExtension(e.path)?"true":"false")+std::to_string(studioResourceProjectedSize(e));
 auto f=flat(e);same("edit",a,got(try35_edit(Many(f).c(),g(root),bin)));}
static void rows(){S r="{\"path\":"+one({"\"a.glb\"","\"a.obj\"","1","\"m.gltf\"","\"content/a.material.json\""})+",\"before\":"+one({"\"{}\"","\"7b7d\"","\"7B7D\"","\"7b7\"","\"glTFxx\"","null","\"\""})+",\"after\":"+one({"\"{}\"","\"7b7d\"","\"\"","\"[]\""});if(n(2))r+=",\"encoding\":"+one({"\"hex\"","\"hex\"","\"b64\"","1"});if(n(2))r+=",\"tailBytes\":"+one({"12","0","-1","1.0","1e2","4294967295","4294967296","\"12\"","99999999999999999999","null"});if(n(2))r+=",\"tailDigest\":"+one({"\"\"","\"ab\"","\""+S(64,'a')+"\"","5"});r+="}";bool bin=n(4);
 same("row",run([&]{return show(studioDecodeResourceEdit(Json::parse(r),bin));}),call(try35_row,g(r),bin));}
static void texts(){S p=one({"x.dae","x.dae","x.obj","x.mtl"}),b=n(20)?bytes(p):S("\xff\xfe<");std::map<S,S> now;std::vector<S> k,v;
 S a=run([&]{auto s=studioTextSlots(p,b);S o;for(auto&x:s){o+=x.key+"|"+x.value+"|"+std::to_string(x.begin)+"|"+std::to_string(x.end)+"\n";if(n(2))now[x.key]=one({"new.png","\xd0\xb6\xd0\xb6","","a &amp; b"});}if(!n(12))now["9/none"]="x";for(auto&[x,y]:now){k.push_back(x);v.push_back(y);}return o+run([&]{return studioPatchResourceText(p,b,s,now);});});
 same("text",a,call(try35_slots,g(p),g(b),Many(k).c(),Many(v).c()));
 S q=one({"a.glb","a.glb","a.gltf","a.obj"}),m=bytes(n(2)?S("a.glb"):S("a.gltf"));same("model",run([&]{auto d=studioDecodeModelRepair(q,m);d.json.set("z",Json::string("new"));return studioEncodeModelRepair(d);}),call(try35_model,g(q),g(m)));}
static void put(const S&p,const S&s){std::ofstream(p,std::ios::binary)<<s;}
static void files(){fs::remove_all(root);fs::create_directories(root);std::vector<E> all;std::map<S,S> at;std::vector<S> f;int k=1+n(4);S fixed=tail();
 for(int i=0;i<k;++i){S p=root+"/"+one({"a.glb","b.glb","c.obj"});E e;auto o=at.find(p);if(o==at.end()||!n(8)){do e=make(p);while(!n(1)&&e.before.empty());e.path=p;if(o==at.end()){S w=e.before;if(!e.tailDigest.empty()){w+=fixed;pack::Sha256 h;h.update(fixed.data(),fixed.size());auto d=h.finish();e.tailDigest=pack::toHex(d.data(),d.size());e.tailBytes=fixed.size();S j=json(),j2=json();e.before=fledge::glbPrefix(j,fixed.size());e.after=fledge::glbPrefix(j2,fixed.size());w=e.before+fixed;}if(!n(12))w+="x";put(p,w);}}
  else{e=all.back();for(auto&x:all)if(x.path==p)e=x;std::swap(e.before,e.after);}
  at[p]="";all.push_back(e);for(auto&x:flat(e))f.push_back(x);}
 int first=n(k+1);S a=run([&]{HistoryFileBatch b;b.append({all.begin(),all.begin()+first});b.append({all.begin()+first,all.end()});S o;for(auto&e:b.plan())o+=show(e)+"\n";
  for(auto&e:all){o+=run([&]{return S(studioResourceMatches(e.path,e,true)?"true":"false");})+"\n";o+=run([&]{S w;studioStreamProjectedResource(e.path,e,[&](const char*d,size_t c){w.append(d,c);});return w;})+"\n";}o.pop_back();return o;});
 same("batch",a,call(try35_batch,g(root),Many(f).c(),first));
 S p=root+"/big.glb";S t=fixed;if(!n(30)){t=u32(3000000)+S("BIN\0",4)+S(3000000,'q')+t;}put(p,n(10)?glb(json(),t):json());if(!n(20)){fs::remove(p);fs::create_symlink(root+"/a.glb",p);}
 same("start",run([&]{S w;auto s=studioReadGlbPrefix(p,[&](const char*d,size_t c){w.append(d,c);});return s.prefix+"|"+s.digest+"|"+std::to_string(s.tailBytes)+"|"+w;}),call(try35_start,g(p)));}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));root=(fs::temp_directory_path()/("cmp35_"+S(v[2]))).string();for(int i=0;i<atoi(v[1]);++i){edits();rows();texts();if(i%4==0)files();}fs::remove_all(root);for(auto&[a,b]:kinds)std::cout<<b<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}
