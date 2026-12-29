#include WATER
#include SHORE
#include "iface.h"
#include <chrono>
#include <random>
#ifdef OLD
#endif
void nemi::render::Model::finalizeNone(){}
namespace nemi::game{using namespace water;
struct W{ShoreTypes T;Network n;int w,h;float water;std::vector<float>g;std::vector<uint8_t>town;float height(float x,float z)const{int i=int(std::floor(x)),j=int(std::floor(z));if(i<0||j<0||i>=w||j>=h)return 0.3f+0.01f*x;return g[size_t(j*w+i)]+0.05f*(x-i);}};
static W make(int seed,int big=0){std::mt19937 r(seed*7919+13);auto u=[&](float a,float b){return a+(b-a)*float(r()%10007)/10006.f;};auto k=[&](int n){return int(r()%n);};W q;q.w=big?big:20+k(140);q.h=big?big:20+k(140);
 q.T=loadShoreTypes(Json());q.T.cellMeters=k(3)?4.f:u(1,6);
 for(auto&t:q.T.list){if(k(3)==0){t.wallHeight=u(-1,4);t.parapet=k(3)==0?"none":k(2)?"stone":"railing";t.parapetHeight=u(.3,2);t.postSpacing=u(.5,6);t.promenade=u(0,12);t.stairs=k(3)?u(20,150):0;t.heightMin=u(1,8);t.heightMax=t.heightMin+u(0,12);t.slopeMin=u(20,80);t.slopeMax=std::min(89.f,t.slopeMin+u(0,20));t.top=u(0,9);t.widthMin=u(2,20);t.widthMax=t.widthMin+u(0,20);t.rubble=k(3);t.foam=k(3);t.surf=k(3);}
  const char*m[]={"stone","rock","sand","paving","concrete","cobble","grass","soil","dirt","gravel","asphalt","wood","ice"};if(k(3)==0){t.wallSurface=m[k(13)];t.rockSurface=m[k(13)];t.topSurface=m[k(13)];t.sandSurface=m[k(13)];t.promenadeSurface=m[k(13)];}
  const char*s[]={"lamp","bench","bollard","umbrella","lounger","lifeguard","boulder","tree","bush","nothing"};if(k(2))for(int i=k(4);i>0;--i){ShoreProp p;p.shape=s[k(10)];if(k(6)==0)p.model="a/b.glb";p.spacing=u(1.5,40);p.phase=u(0,30);p.offset=k(2)?-1:u(0,9);p.scale=u(.5,2);t.props.push_back(p);}}
 const int nb=big?2:1+k(3);for(int b=0;b<nb;++b){Body B;B.id=1+b*3;B.kind=Kind(k(3));const char*sd[]={"north","south","east","west"};B.side=sd[k(4)];int n=2+k(5);bool ns=B.side=="north"||B.side=="south"||B.kind!=Kind::Sea;for(int i=0;i<n;++i){float a=u(-6,6)+float(i)*float((ns?q.w:q.h)+4)/float(n-1)-2,c=u(.15,.85)*float(ns?q.h:q.w);B.points.push_back(ns?std::array<float,3>{a,c,u(4,50)}:std::array<float,3>{c,a,u(4,50)});}
  B.autoShores=k(4)!=0;if(k(2))for(int i=k(4);i>0;--i){Segment s;s.side=k(2)?1:-1;s.from=u(0,250);s.to=s.from+u(5,200);s.type=q.T.list[k(q.T.list.size())].id;B.shores.push_back(s);}q.n.bodies.push_back(B);}
 q.water=u(-.5,.5);q.g.resize(size_t(q.w*q.h));for(auto&x:q.g)x=q.water+u(-.3,.8);q.town.resize(q.g.size());for(auto&x:q.town)x=k(60)==0&&k(2);return q;}
static void bank(Out&o,const Geometry&g){for(auto&b:g.banks){o.i.insert(o.i.end(),{uint32_t(b.body),uint32_t(b.side),uint32_t(b.pts.size()),b.openStart,b.openEnd});o.f.push_back(b.length);for(auto&p:b.pts){o.f.insert(o.f.end(),{p.x,p.z,p.nx,p.nz,p.s});o.i.push_back(p.open);}}for(auto&s:g.issues)o.raw+=s;}
struct All{W w;Geometry g;std::vector<uint8_t>wet;std::vector<render::Image>im;std::vector<render::Material>mt;};
static All all(int s,int big=0){All a;a.w=make(s,big);a.g=buildGeometry(a.w.n,a.w.w,a.w.h,a.w.T.cellMeters);a.wet=waterCells(a.w.n,a.g,a.w.w,a.w.h,a.w.T.cellMeters);markOpen(a.g,a.wet,a.w.w,a.w.h);classify(a.w.n,a.g,a.w.T,[&](int x,int z){return a.w.town[size_t(z*a.w.w+x)]!=0;},a.w.w,a.w.h);a.im.resize(3);a.mt.resize(GameShoreView::kShoreMatEnd);return a;}
struct Made{std::vector<std::unique_ptr<render::Model>>m;std::vector<std::pair<std::string,render::mat4>>things;};
static Made mesh(All&a){Made out;auto gr=std::function<float(float,float)>([&](float x,float z){return a.w.height(x,z);});
#ifdef OLD
 Mesher mesh(a.w.T,a.w.n,a.g,gr,a.w.water);mesh.build();std::map<std::string,std::vector<roads::roadkit::Tri>>shapes;
 for(auto&p:mesh.props){if(!p.model.empty()){out.things.push_back({p.model,p.xf});continue;}const float3 at=p.xf.transformPoint({0,0,0});const int64_t cx=int64_t(std::floor(at.x/float(kChunk))),cz=int64_t(std::floor(at.z/float(kChunk)));addShape(mesh.chunks[(cx<<32)^(cz&0xffffffff)],p.shape,p.xf,1.0f/a.w.T.cellMeters,shapes);}
 for(auto&[k,c]:mesh.chunks)if(!c.empty())if(auto m=toModel("shores",c,a.im,a.mt))out.m.push_back(std::move(m));if(!mesh.foam.empty())if(auto m=toModel("shore-foam",mesh.foam,a.im,a.mt))out.m.push_back(std::move(m));
#else
 auto s=shoresOf(a.w.T,a.w.n,a.g);s.ground=&gr;s.water=a.w.water;auto made=fledge::shoreMesh(s);for(auto&p:made.models)out.things.push_back({thingModel(a.w.T,p.thing),p.at});for(auto&p:made.pieces)out.m.push_back(toModel(p.foam?"shore-foam":"shores",p,a.im,a.mt));
#endif
 return out;}
static void put(Out&o,const Made&m){for(auto&x:m.m){o.raw+=x->path+";";o.marks.push_back(o.f.size());for(auto&v:x->vertices){o.f.insert(o.f.end(),{v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.nrm.y,v.nrm.z,v.uv.x,v.uv.y,v.tangent.x,v.tangent.y,v.tangent.z,v.tangent.w,float(v.color&255),float(v.color>>8&255),float(v.color>>16&255),float(v.color>>24)});}for(auto&p:x->meshes[0].primitives){o.raw+=std::to_string(p.material)+","+std::to_string(p.vertexCount)+","+std::to_string(p.indexCount)+","+std::to_string(p.firstVertex)+","+std::to_string(p.firstIndex)+" ";}o.i.insert(o.i.end(),x->indices.begin(),x->indices.end());}
 size_t n=o.f.size();o.marks.push_back(n);for(auto&x:m.m)for(auto&p:x->meshes[0].primitives)o.f.insert(o.f.end(),{p.boundsMin.x,p.boundsMin.y,p.boundsMin.z,p.boundsMax.x,p.boundsMax.y,p.boundsMax.z});for(auto&t:m.things){o.raw+=t.first;for(int r=0;r<4;++r)for(int c=0;c<4;++c)o.f.push_back(t.second.at(r,c));}}
static Out run(int seed,int op){Out o;if(op==5){int mats[]={100,101,102,103,102,101};int m=mats[seed%6];auto t=texture(m,seed%3?64:seed%2?128:256);o.raw.assign((const char*)t.rgba.data(),t.rgba.size());return o;}
 All a=all(seed);if(op==0)bank(o,a.g);if(op==1)o.raw.assign((const char*)a.wet.data(),a.wet.size());if(op==2){auto c=cliffCells(a.w.n,a.g,a.w.T,a.w.w,a.w.h);o.raw.assign((const char*)c.data(),c.size());}
 if(op==3)for(auto&B:a.w.n.bodies)for(auto&s:B.shores){o.raw+=s.type+(s.generated?"+":"-")+std::to_string(s.side)+";";o.f.push_back(s.from);o.f.push_back(s.to);}
 if(op==4)put(o,mesh(a));if(op==6)for(auto&t:a.w.T.list)for(int i=0;i<20;++i){float s=float(i)*13.7f;o.f.insert(o.f.end(),{cliffHeight(t,seed,i&1?1:-1,s,10,200,i&2,i&4),beachWidth(t,seed,1,s),footprintCells(t,4)});}return o;}
static double timed(int op,int reps){static All a=all(5,256);double best;auto t0=std::chrono::steady_clock::now();size_t sum=0;for(int i=0;i<reps;++i){if(op==0)sum+=buildGeometry(a.w.n,a.w.w,a.w.h,4).banks.size();if(op==1)sum+=waterCells(a.w.n,a.g,a.w.w,a.w.h,4)[0];if(op==2)sum+=cliffCells(a.w.n,a.g,a.w.T,a.w.w,a.w.h)[0];if(op==3){Network n=a.w.n;classify(n,a.g,a.w.T,[&](int x,int z){return a.w.town[size_t(z*a.w.w+x)]!=0;},a.w.w,a.w.h);sum+=n.bodies[0].shores.size();}if(op==4)sum+=mesh(a).m.size();if(op==5)sum+=texture(100+i%4,i%4==1?512:256).rgba[7];if(op==6)sum+=size_t(cliffHeight(a.w.T.list[2],3,1,float(i),0,500,true,true)*9);}static volatile size_t keep;keep=sum;return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t0).count()/reps;}
}
extern const SideFns SIDE{nemi::game::run,nemi::game::timed};
