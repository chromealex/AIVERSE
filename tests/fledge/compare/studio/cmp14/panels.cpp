#include "apps/editor/fledge/EditorOps.h"
#include "apps/editor/fledge/Handles.h"
#include "apps/editor/fledge/Pictures.h"
#include "engine/gfx/Gfx.h"
#include <iostream>
#include <random>
#include <map>
#include <set>
#include <cmath>
#include <chrono>
#include <cfloat>
#include "old2_StudioOrientedCollider.h"
using namespace nemi;using namespace nemi::studio;
#include "p_fit.inc"
struct Tx{struct{int id;}handle;int format,dimension,width,height,depth,arrayLayers,mipLevels,sampleCount;bool renderTarget;size_t estimatedBytes;};struct Dev{std::vector<Tx> all;const std::vector<Tx>& textureResources()const{return all;}};
#include "p_tex.inc"
static std::mt19937 g(4);static int r(int n){return int(g()%unsigned(n));}
static std::string any(std::initializer_list<const char*> l){return l.begin()[r(int(l.size()))];}
static std::string num(){return any({"0","1","-1","2","-2","0.5","3.25","16","100","4096","1048576","16777216","134217728","2147483648","2147483652","7","-90","725.5","0.1234567","65536","65537","-0"});}
static std::string val(){return r(9)?num():any({"true","null","\"x\"","[1,2,3]","{}"});}
static Json rule(const char* w,const Json& p){return fledge::editorStep("panel_rules",w,p)["result"];}
static long bad=0,right=0,wrong=0;
template<class A,class B>static void both(const std::string& w,A a,B b){auto run=[](auto& f){try{return f();}catch(const std::exception& e){return std::string("!")+e.what();}};auto x=run(a),y=run(b);(x[0]=='!'?wrong:right)++;if(x!=y&&bad++<10)std::cout<<w<<"\n old "<<x<<"\n new "<<y<<"\n";}
static Json P(const std::string& s){return Json::parse(s);}
template<class M>static std::string show(const M& v){std::string s;for(auto&[k,x]:v){s+=k+"=";if constexpr(std::is_same_v<std::decay_t<decltype(x)>,float>)s+=std::to_string(x);else for(float q:x)s+=std::to_string(q)+",";s+=" ";}return s;}
int main(){for(int i=0;i<25000;++i){
 {std::string z=r(9)?"[{\"id\":\"a\"},{\"id\":3},{}]":"null";const Json zones=P(z),input=P(r(5)?"{\"index\":"+val()+"}":"{}");int hl=-9;both("eros "+z+input.dump(-1),[&]{struct{int d=0;}session;int document=0;int erosionHighlight_=-9;int erosionHighlightDocument_=0;
#include "p_eros.inc"
  hl=erosionHighlight_;return result["zones"].dump(-1)+std::to_string(hl);},[&]{Json a=Json::object();a.set("zones",zones);a.set("params",input);auto q=rule("erosion",a);return q["zones"].dump(-1)+std::to_string(q.getInt("index",-9));});}
 {std::string s="{";for(auto k:{"positions","amounts","removeDead","actorSpawn"})if(r(12))s+=std::string(s.size()>1?",":"")+"\""+k+"\":"+(r(20)?r(3)?"false":"true":"1");const Json params=P(s+"}"),states=P(r(2)?"{\"entities\":[{\"a\":1}],\"tick\":4}":"{\"spawn\":[1,2],\"tick\":3}");
  both("play "+params.dump(-1)+states.dump(-1),[&]{
#include "p_play.inc"
   return p.dump(-1);},[&]{Json a=Json::object();a.set("params",params);a.set("states",states);return rule("play_review",a).dump(-1);});}
 for(const std::string componentId:{"BoxCollider","OrientedBoxCollider"}){std::string s="{";for(int k=0;k<3;++k)if(r(3))s+=std::string(s.size()>1?",":"")+"\""+(componentId[0]=='B'?any({k==0?"ledge":k==1?"minX":"maxZ",k==0?"minY":k==1?"maxY":"maxX",k==2?"minW":"midX","max"}):any({k==0?"rotationY":k==1?"scaleX":"scaleY",k==0?"scaleZ":"scaleW"}))+"\":"+(componentId[0]=='B'&&r(3)==0?any({"true","false"}):val());
  const Json values=P(s+"}");std::string bx=componentId[0]=='B'?"{\"min\":["+num()+",0,-3.50],\"max\":["+num()+",5,9],\"ledge\":true"+(r(20)?"":",\"yaw\":0")+"}":"{\"half\":[1,2.500,3],\"yaw\":"+(r(20)?num():"null")+",\"z\":1}";
  both(componentId+bx+values.dump(-1),[&]{Json box=P(bx);for(int once=0;once<1;++once){
#include "p_box.inc"
   }return box.dump(-1);},[&]{Json a=Json::object();a.set("box",P(bx));a.set("values",values);return rule(componentId[0]=='O'?"turned_box":"box",a).dump(-1);});}
 {const Json params=P("{\"values\":"+any({"{}","{\"a\":1}","3","{\"a\":1,\"b\":2}"})+(r(2)?",\"entityIds\":"+any({"[]","[\"a\",\"b\"]","[1,\"c\"]","\"x\""}):"")+(r(2)?",\"entityId\":\"q\"":"")+"}");
  both("targets "+params.dump(-1),[&]{const Json& values=params["values"];
#include "p_targets.inc"
   std::string o;for(auto&t:targets)o+=t+",";return o;},[&]{Json a=Json::object();a.set("params",params);std::string o;const Json got=rule("targets",a);for(const auto& t:got.items())o+=t.str()+",";return o;});}
 {std::string s="{\"q\":1";for(auto k:{"depth","offset","limit"})if(r(2))s+=std::string(",\"")+k+"\":"+(r(3)?std::to_string(r(20)):val());if(r(4)==0)s+=",\"direction\":"+any({"\"all\"","3"});const Json params=P(s+"}");
  both("page "+params.dump(-1),[&]{
#include "p_page1.inc"
#include "p_page2.inc"
   return std::to_string(depth)+" "+std::to_string(offset)+" "+std::to_string(limit);},[&]{Json a=Json::object();a.set("params",params);auto q=rule("page",a);return q["depth"].dump()+" "+q["offset"].dump()+" "+q["limit"].dump();});}
 {gfx::TextureDimension ds[]={gfx::TextureDimension::Texture1D,gfx::TextureDimension::Texture2D,gfx::TextureDimension::Texture3D};struct{int mipLevels,arrayLayers,sampleCount,width,height,depth;gfx::TextureDimension dimension;}t{r(12)+1,r(3)+1,r(9)?1:4,1<<r(14),1+r(5000),1+r(9),ds[r(3)]};int px=std::vector<int>{0,1,4,4,8,16}[size_t(r(6))];const int64_t mip=r(8)-1,layer=r(4)-1;
  both("read",[&]{const size_t pixelBytes0=size_t(px);
#define texturePreviewPixelBytes(x) pixelBytes0
#include "p_read.inc"
#undef texturePreviewPixelBytes
   return std::string("ok");},[&]{Json a=Json::object();for(auto&[n,v]:std::initializer_list<std::pair<const char*,int64_t>>{{"mip",mip},{"layer",layer},{"mips",t.mipLevels},{"layers",t.arrayLayers},{"samples",t.sampleCount},{"width",t.width},{"height",t.height},{"depth",t.depth},{"pixel",px}})a.set(n,Json::number(v));a.set("volume",Json::fromBool(t.dimension==gfx::TextureDimension::Texture3D));a.set("line",Json::fromBool(t.dimension==gfx::TextureDimension::Texture1D));rule("texture_read",a);return std::string("ok");});}
 {const char* ks[]={"perSourceBytes","perShardBytes","deviceBytes","perSourceUploadBytes","perShardUploadBytes","deviceUploadBytes"};std::string s="{";int n=4;for(int k=0;k<6;++k){if(k==3)n=4;n+=4*r(1000);if(r(30))s+=std::string(s.size()>1?",":"")+"\""+ks[k]+"\":"+(r(12)?std::to_string(n):val());}const Json input=P("{\"budgets\":"+(r(30)?s+"}":"3")+"}");
  struct Bu{size_t perSourceBytes,perShardBytes,deviceBytes,perSourceUploadBytes,perShardUploadBytes,deviceUploadBytes;bool on;};auto sh=[](const Bu& b){return Json::number(int64_t(b.perSourceBytes)).dump()+" "+std::to_string(b.deviceBytes)+" "+std::to_string(b.perShardUploadBytes)+" "+std::to_string(b.deviceUploadBytes);};
  both("cave "+input.dump(-1),[&]{Bu budget{};
#include "p_cave.inc"
   return sh(budget);},[&]{Json a=Json::object();a.set("budgets",input["budgets"]);auto b=rule("cave_memory",a);auto of=[&](size_t k){return size_t(b[k].integer());};return sh({of(0),of(1),of(2),of(3),of(4),of(5),true});});}
 {auto nm=[]{return any({"\"a\"","\"b\"","\"c\"","\"d\"","\"\"","\"e\"","\"f\"","\"g\"","\"h\""});};std::string s="{\"morphs\":[";for(int k=r(4);k-->0;)s+="{\"parameter\":"+nm()+"}"+(k?",":"");s+="],\"rig\":[";for(int k=r(3);k-->0;)s+="{\"weightParameter\":"+nm()+",\"target\":"+(r(4)?"\"t1\"":nm())+",\"pole\":"+(r(4)?"\"t0\"":nm())+"}"+(k?",":"");const Json draft=P(s+"]}");
  std::map<std::string,float> V;std::map<std::string,std::array<float,3>> W;
  both("face "+draft.dump(-1),[&]{
#include "p_face1.inc"
   V=defaults;W=vectors;return show(defaults)+show(vectors);},[&]{Json a=Json::object();a.set("draft",draft);auto q=rule("face_inputs",a);std::map<std::string,float> d;std::map<std::string,std::array<float,3>> w;for(auto&[n,x]:q["values"].members())d.emplace(n,float(x.toDouble()));for(auto&[n,x]:q["vectors"].members())w.emplace(n,std::array<float,3>{});return show(d)+show(w);});
  std::string vs="{",ws="{";for(int k=0;k<2;++k){if(r(2)&&V.size())vs+=std::string(vs.size()>1?",":"")+"\""+(r(9)?std::next(V.begin(),r(int(V.size())))->first:"zz")+"\":"+any({"0.25","0.7","1","0","0.33333333",r(5)?"0.5":"2"});if(r(2)&&W.size())ws+=std::string(ws.size()>1?",":"")+"\""+(r(9)?std::next(W.begin(),r(int(W.size())))->first:"zz")+"\":["+num()+","+num()+(r(9)?","+num():"")+"]";}
  const Json values=P(r(20)?vs+"}":"4"),vectors=r(5)?P(ws+"}"):P(r(2)?"null":"[]");
  both("controls "+values.dump(-1)+vectors.dump(-1),[&]{auto values_=V;auto vectors_=W;
#include "p_face2.inc"
   return show(values_)+show(vectors_);},[&]{auto d=V;auto w=W;Json a=Json::object(),n=Json::object(),pl=Json::object();for(auto&[k,x]:V)n.set(k,Json());for(auto&[k,x]:W)pl.set(k,Json());a.set("values",values);a.set("vectors",vectors);a.set("inputs",n);a.set("places",pl);rule("face_controls",a);for(auto&[k,x]:values.members())d[k]=float(x.toDouble());for(auto&[k,x]:vectors.members())for(size_t e=0;e<3;++e)w[k][e]=float(x[e].toDouble());return show(d)+show(w);});}
 {float move=std::vector<float>{0,-1,.5f,NAN,INFINITY,1e-9f,5000,3}[size_t(r(8))],rotate=float(r(300))-20,scale=float(r(99))*.2f;float a=1,b=15,c=.1f;{float snapMove_=a,snapRotate_=b,snapScale_=c;
#include "p_snap.inc"
  if(snapMove_!=fledge::snapStep(a,move,.001f,1000)||snapRotate_!=fledge::snapStep(b,rotate,.1f,180)||snapScale_!=fledge::snapStep(c,scale,.001f,10))++bad;}}
 }
 Dev d;for(int i=0;i<500;++i)d.all.push_back({{i+1},r(34),r(7),r(4096),r(4096),1,r(6),r(12),1,r(2)==0,size_t(r(1<<30))*4});
 both("textures",[&]{return oldTextures(&d).dump(-1);},[&]{Json l=Json::array();for(auto&t:d.all){Json w=Json::object();auto put=[&](const char* n,auto v){w.set(n,Json::number(int64_t(v)));};put("dimension",t.dimension);put("id",t.handle.id);put("format",t.format);put("width",t.width);put("height",t.height);put("depth",t.depth);put("layers",t.arrayLayers);put("mips",t.mipLevels);put("samples",t.sampleCount);w.set("renderTarget",Json::fromBool(t.renderTarget));put("bytes",t.estimatedBytes);l.push(w);}Json a=Json::object();a.set("textures",l);auto t0=std::chrono::steady_clock::now();auto o=rule("textures",a).dump(-1);std::cout<<"500 textures ms "<<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count()<<"\n";return o;});
 std::vector<uint8_t> px(3000*2000*4);for(auto&x:px)x=uint8_t(g());int most=0;for(int side:{160,768,1024,2000}){int w,h;auto t0=std::chrono::steady_clock::now();auto a=fitImage(px,3000,2000,side,w,h);auto t1=std::chrono::steady_clock::now();auto b=fledge::averagedPicture({px,3000,2000},w,h,true);auto t2=std::chrono::steady_clock::now();for(size_t i=0;i<a.size();++i)most=std::max(most,std::abs(a[i]-b[i]));std::cout<<side<<" ms "<<std::chrono::duration<double,std::milli>(t1-t0).count()<<" -> "<<std::chrono::duration<double,std::milli>(t2-t1).count()<<"\n";}
 std::cout<<"picture differs by at most "<<most<<"\n"<<right<<" right "<<wrong<<" refused, differ "<<bad<<"\n";return bad!=0;}
