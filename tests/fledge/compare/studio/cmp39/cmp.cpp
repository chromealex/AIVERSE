#include "apps/studio-native/StudioPlanetProcessOverlays.h"
#include "apps/studio-native/StudioPlanetGravityEditing.h"
#include "apps/studio-native/StudioPlanetRegionEditing.h"
#include "try39.h"
#include <iostream>
#include <random>
using namespace nemi;using namespace nemi::studio;using S=std::string;using render::float3;
static std::mt19937_64 rng;static int n(int k){return int(rng()%uint64_t(k));}static S one(std::vector<S> l){return l[size_t(n(int(l.size())))];}
static std::map<S,long> kinds;static long differ=0;static fl_str g(const S&s){return {s.data(),int64_t(s.size())};}
static S N(auto v){return std::to_string(v);}
static S b(float v){v+=0.f;return N(std::bit_cast<uint32_t>(v));}static S sp(float3 p){return b(p.x)+","+b(p.y)+","+b(p.z);}
template<class T>struct Hash{uint64_t h=14695981039346656037ull;void add(T v){v=T(v+T(0));h=(h^uint64_t(std::bit_cast<uint32_t>(v)))*1099511628211ull;}S s(){return N(h);}};
static float f(float a){return (float(n(20001))/10000.f-1.f)*a;}
static S num(double lo,double hi){char s[40];snprintf(s,40,n(3)?"%.3f":"%.0f",lo+(hi-lo)*n(10001)/10000.);return s;}
static S whole(int lo,int hi){return N(lo+n(hi-lo+1));}
static bool wild=false;static S odd(const S&x){return wild&&!n(25)?one({"null","\"a\"","1e2","-1","1.5","99999999999999999999","[]","{}","0","true"}):x;}
static const int NF=
#if NEMI_NUMERIC_FLOAT
1;
#else
0;
#endif
static S zone(int i,int size,double r){S id=n(30)?"z"+N(i):one({"z0","","a b"});S c="["+num(8192+4096*(n(3)?0:1)-r*1.4,8192+r*1.4)+","+num(-r*1.4,r*1.4)+","+num(-r,r)+"]";S s="{\"id\":\""+id+"\",\"mode\":\""+one({"Uniform","Attract","Repel"})+"\",\"center\":"+odd(c)+",\"radiusMeters\":"+odd(n(6)?num(1,r*3):"0");if(n(2))s+=",\"acceleration\":["+num(-20,20)+","+num(-20,20)+",0]";if(n(2))s+=",\"radialMagnitude\":"+odd(num(0,200));if(!n(5))s+=",\"enabled\":"+one({"true","false"});if(!n(5))s+=",\"priority\":"+N(n(9))+",\"overrideBaseline\":true";return s+"}";}
static S climate(int size,double r){if(!n(6))return n(3)?"":",\"physis\":"+one({"5","null","{}"});S s=",\"physis\":{\"grid\":{\"originX\":0,\"originZ\":0,\"width\":8,\"height\":8,\"cellSizeMeters\":4,\"seed\":1},\"climate\":{\"baseTemperature\":"+odd("10")+",\"baseHumidity\":0.5}";if(n(12))s+=",\"enableGravityFields\":"+odd("true");if(!n(8))s+=",\"enabled\":"+one({"true","false"});
 if(!n(3))s+=S(",\"enableWindZones\":true,\"windZones\":[{\"id\":\"w\",\"center\":[1,2,3],\"velocity\":[1,0,0]}]");if(!n(3))s+=S(",\"enableStorms\":true,\"storms\":[{\"id\":\"s\",\"kind\":\"Tornado\",\"center\":[1,2,3]}]");if(!n(6))s+=",\"weather\":{\"air\":"+one({"\"water\"","\"x\""})+"}";if(!n(6))s+=",\"tornadoes\":"+one({"[]","[{\"id\":\"q\"}]"});
 s+=",\"gravityFields\":[";int k=n(4);for(int i=0;i<k;++i)s+=(i?",":"")+zone(i,size,r);return s+"]}";}
static S body(int i,int size,double r){S s="{\"id\":\"b"+N(i)+"\",\"faceSize\":"+N(size)+",\"radius\":"+odd(num(r,r))+",\"terrain\":{\"faces\":[";for(int q=0;q<6;++q){s+=(q?",":"")+S("{\"rows\":[");for(int y=0;y<size;++y){s+=y?",\"":"\"";for(int x=0;x<size;++x)s+=one({".",".","~","#",",","=","/","R","+"});s+="\"";}s+="]";if(n(2)){s+=",\"material\":[";for(int y=0;y<size;++y){s+=y?",":"";if(!n(9)){s+="5";continue;}s+="\"";for(int x=0;x<size-n(2);++x)s+=char('/'+n(6));s+="\"";}s+="]";}s+="}";}s+="],\"corners\":[";int m=6*(size+1)*(size+1);bool flat=!n(3);for(int q=0;q<m;++q)s+=(q?",":"")+N(flat?0:n(64)-16);return s+"]}}";}
static S thing(int i,int size){S s="{\"id\":\""+(n(20)?"t"+N(i):S(n(2)?"t0":""))+"\",\"type\":\"x\",\"owner\":"+N(n(4)-1);s+=",\"at\":{\"body\":\""+one({"b0","b0","b0","b0","b1"})+"\",\"face\":"+odd(N(n(6)))+",\"x\":"+odd(num(0,size))+",\"y\":"+odd(num(0,size))+"}";if(n(2))s+=",\"facing\":"+odd(num(-400,400));
 if(n(6)){s+=",\"components\":{\"q\":1";if(n(5)){s+=",\"Transform\":{\"y\":"+odd(num(-3,3));if(n(2))s+=",\"yaw\":"+odd(num(-200,200));if(n(2))s+=",\"rotation\":"+odd("["+num(-200,200)+","+num(-200,200)+","+num(-200,200)+"]");if(n(2))s+=",\"scale\":"+odd(n(2)?num(0,3):"["+num(.1,3)+",1,"+num(.1,2)+"]");s+="}";}
  if(n(3)){s+=",\"EvolveRegion\":"+odd("{}")+",\"EvolveArea\":{\"offsetXcm\":"+odd(whole(-2000,2000));if(n(2))s+=",\"offsetZcm\":"+odd(whole(-900,900));if(n(5))s+=",\"halfWidthCm\":"+odd(n(9)?whole(40,1500):whole(40,60000));if(n(5))s+=",\"halfDepthCm\":"+odd(whole(40,3000));if(!n(9))s+=",\"enabled\":"+one({"true","false"});s+="}";}
  for(auto [k,x,y]:std::vector<std::array<const char*,3>>{{"CircuitWire","from","to"},{"AetherDuct","from","to"},{"FractureBond","first","second"},{"EchoPortal","from","to"},{"MorphSpring","a","b"},{"ImprintLink","a","b"},{"SocietyContact","source","target"}})if(!n(7))s+=S(",\"")+k+"\":{\""+x+"\":\"t"+N(n(6))+"\",\""+y+"\":\"t"+N(n(6))+"\""+(n(5)?"":",\"enabled\":false")+"}";s+="}";}
 return s+"}";}
static void same(const S&k,const S&a,const S&o,const S&map){kinds[k]++;if(a==o)return;if(++differ>4)return;size_t i=0;while(i<a.size()&&i<o.size()&&a[i]==o[i])++i;i=a.rfind('\n',i);if(i==S::npos)i=0;std::cout<<"differ "<<k<<"\n A "<<a.substr(i+1,a.find('\n',i+1)-i).substr(0,700)<<"\n B "<<o.substr(std::min(i+1,o.size()),o.find('\n',i+1)-i).substr(0,700)<<"\n";}
static void round(){wild=!n(3);int size=1+n(6);double r=n(5)?4+n(40):n(2)?300:3000;S map="{\"name\":\"m\",\"entities\":[";int k=n(9);for(int i=0;i<k;++i)map+=(i?",":"")+thing(i,size);map+="],\"world\":{\"bodies\":["+body(0,size,r)+","+body(1,2,20)+"]}"+climate(size,r)+"}";
 editor::MapDoc doc;S err;if(!doc.loadJson(Json::parse(map),&err)){kinds["no map"]++;return;}
 int bi=n(12)?0:n(4)-1;std::vector<int16_t> detail;int scale=1+n(3);if(!n(3)&&bi==0){size_t w=size_t(size*scale)+1;detail.resize(6*w*w+(n(9)?0:1));for(auto&x:detail)x=int16_t(n(900)-300);doc.data.bodies[0].detail=detail;doc.data.bodies[0].detailScale=scale;}
 bool coarse=!n(4);std::vector<float> kd,ld;game::TerrainLook look;const game::TerrainLook* use=nullptr;if(n(2)){use=&look;int m=n(5);for(int i=0;i<m;++i){game::TerrainLook::Layer l;l.tint={std::abs(f(1.2f)),std::abs(f(1)),std::abs(f(1))};look.layers.push_back(l);ld.insert(ld.end(),{l.tint.x,l.tint.y,l.tint.z});}for(int i=0;i<8;++i){look.cellLayer[i]=n(6)-1;look.hasColor[i]=n(2);look.color[i]={std::abs(f(1)),std::abs(f(1)),std::abs(f(1))};kd.insert(kd.end(),{float(look.cellLayer[i]),look.hasColor[i]?1.f:0.f,look.color[i].x,look.color[i].y,look.color[i].z});}}
 std::vector<float> rays;for(int i=0;i<6;++i){float3 o=render::normalize(float3{f(1),f(1),f(1)})*float(r*2),t=float3{f(1),f(1),f(1)}*float(r*.8),d=render::normalize(t-o);rays.insert(rays.end(),{o.x,o.y,o.z,d.x,d.y,d.z});}
 S a;try{auto p=StudioPlanetPreview::build(doc,bi,coarse,use);if(!p)a="!";else{std::vector<float> fl;Hash<float> hf,hl;Hash<uint32_t> hc,ho,ht;for(auto&v:p->mesh.vertices()){for(float x:{v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.nrm.y,v.nrm.z})hf.add(x);hc.add(v.rgba);}for(auto i:p->mesh.indices())ho.add(uint32_t(i));for(auto x:p->reversed)ht.add(x);for(auto&u:p->bakeSurface().uv2){hl.add(u.x);hl.add(u.y);}
  a=N(p->bakeSegments)+" "+b(p->extent)+" "+N(p->mesh.vertexCount())+"\n"+hf.s()+" "+hc.s()+" "+ho.s()+" "+ht.s()+" "+hl.s();
  std::set<S> seen;for(auto&m:p->markers){a+="\n"+m.id+" "+p->placements.at(m.id).dump(-1)+" "+sp(m.center)+" "+b(m.half.x)+" "+(m.color.x>.9f?"true":"false")+" ";auto q=p->modelFrames.find(m.id);if(q!=p->modelFrames.end())for(int i=0;i<16;++i)a+=(i?",":"")+b(q->second.m[i]);if(!seen.insert(m.id).second)kinds["twin"]++,a+="?";}
  for(auto&l:p->links)a+="\nlink "+l.from+" "+l.to+" "+N(int32_t(l.color));
  std::set<S> skip;for(auto&m:p->markers)if(m.id.ends_with("2"))skip.insert(m.id);
  for(int i=0;i<6;++i){float3 o{rays[i*6],rays[i*6+1],rays[i*6+2]},d{rays[i*6+3],rays[i*6+4],rays[i*6+5]};auto w=p->groundPlacement(o,d);float t=p->terrainHit(o,d);auto q=*p;S id;if(i%3==0){std::erase_if(q.markers,[](auto&m){return m.id=="entity:@t1";});id=q.pick(o,d,skip,{});float best=t;for(auto&m:q.markers)if(!skip.count(m.id))best=std::min(best,studioRayProxyBox(m,o,d));if(3.f<t&&!(best<3.f))id="entity:@t1";}else id=q.pick(o,d,skip,{});a+="\nray "+b(t)+" "+(w?w->dump(-1):"none")+" "+id;}
 }}catch(std::exception&e){a="!";}
 fl_str o{};S c;if(try39_view(g(map),bi,coarse,{kd.data(),int64_t(kd.size())},{ld.data(),int64_t(ld.size())},{detail.data(),int64_t(detail.size())},scale,{rays.data(),int64_t(rays.size())},NF,&o))c="!";else c=S(o.ptr,size_t(o.len));if(a.find('?')==S::npos)same(a=="!"?"no planet":"planet",a,c,map);
 // marks
 if(detail.size()){doc.data.bodies[0].detail.clear();doc.data.bodies[0].detailScale=4;}doc.revision=0;int rev=n(3);std::vector<float> to;for(int i=0;i<23;++i)to.push_back(i>7?f(1):i>2?std::abs(f(float(r)*2))*(n(20)?1:0):f(n(9)?float(r):3000.f));std::vector<int> st;for(int i=0;i<10;++i)st.push_back((n(5)?n(4001)-2000:n(200001)-100000));
 a="";try{auto p=StudioPlanetPreview::build(doc,bi);if(!p)a="!";else{try{auto m=buildPlanetProcessOverlays(doc,bi,*p);auto B=[](bool x){return S(x?"true":"false");};a+=N(m.lines.size())+" "+B(m.truncated)+" "+B(m.invalidPhysis)+" "+B(m.regionChartClipped);if(m.invalidPhysis)kinds["wrong climate"]++;for(auto&l:m.lines)a+="\n"+sp(l.a)+" "+sp(l.b)+" "+N(int32_t(l.color))+" "+l.owner;}catch(std::exception&){a+="!";}
  for(auto&h:planetGravityHandles(doc,*p)){a+="\n"+h.id+" "+N(h.bodyIndex)+" "+sp(h.center)+" "+b(h.radius);float3 near{h.center.x+to[0],h.center.y+to[1],h.center.z};for(int c=0;c<5;++c){auto q=planetGravityEditPayload(doc,h,c%2==0?near:h.center,c<2?h.radius:to[2+c],uint64_t(c==4?rev:0));kinds[q?"gravity moved":"gravity refused"]++;a+="\n"+(q?q->dump(-1):"nothing");}}
  for(auto&m:p->markers){std::optional<PlanetRegionChart> ch;try{ch=planetRegionChart(doc,*p,m.id);}catch(std::exception&){a+="\nchart!";continue;}if(!ch){a+="\nno chart";continue;}kinds["chart"]++;auto R=[](Real v){v=v+Real{};return N(std::bit_cast<int64_t>(v));};a+="\nchart "+ch->owner+" "+ch->body+" ";int z=0;for(Vec3 v:{ch->up,ch->east,ch->south})for(Real x:{v.x,v.y,v.z})a+=(z++?",":"")+R(x);auto&A=ch->area;a+=" "+R(ch->radius)+" "+N(A.centerXcm)+" "+N(A.centerZcm)+" "+N(A.halfWidthCm)+" "+N(A.halfDepthCm);
   for(int i=0;i<5;++i){auto side=PlanetRegionHandle(i);auto [x,y]=planetRegionHandleCoordinates(A,side);auto w=planetRegionHandlePosition(doc.data.bodies[size_t(bi)],*ch,x,y,.5f);a+="\n"+N(x)+" "+N(y)+" "+(w?sp(*w):"");auto F=StudioPlanetPreview::fixed;auto on=planetRegionCoordinates(*ch,{F(to[8+3*i]),F(to[9+3*i]),F(to[10+3*i])});a+="\non "+(on?R(on->x)+","+R(on->y):"");Vec2 at=on&&i%2==0?*on:Vec2{Real::fromRatio(st[2*i],100),Real::fromRatio(st[2*i+1],100)};
    for(int k=0;k<4;++k){auto q=planetRegionDragArea(*ch,side,at,k%2==1,k>1);kinds[q?"area dragged":"area refused"]++;a+="\n"+(q?planetRegionEditPayload(*ch,*q,uint64_t(rev)).dump(-1):"refused");}}}
 }}catch(std::exception&){a="!";}
 o={};if(try39_marks(g(map),bi,rev,{to.data(),23},{st.data(),10},NF,&o))c="!";else c=S(o.ptr,size_t(o.len));same("marks",a,c,map);}
int main(int,char**v){rng.seed(uint64_t(atoi(v[2])));for(int i=0;i<atoi(v[1]);++i)round();for(auto&[a,c]:kinds)std::cout<<c<<"  "<<a<<"\n";std::cout<<v[1]<<" rounds, "<<differ<<" differ\n";}
