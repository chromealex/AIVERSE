#include "engine/render/Renderer3D.h"
#include "engine/render/NativeMeshBatch.h"
#include "engine/view/game/GamePlanet.h"
#include "engine/game/GameCore.h"
#include "iface.h"
#include <algorithm>
#include <chrono>
#include <random>
namespace nemi::game{using namespace render;
static Out*sink;static uint64_t folded;
static void take(const MeshVertex*p,size_t n,const uint32_t*c,size_t m){if(!sink){folded+=n+m;return;}std::vector<float>v;std::vector<uint32_t>q;for(size_t i=0;i<n;++i){v.insert(v.end(),{p[i].pos.x,p[i].pos.y,p[i].pos.z,p[i].nrm.x,p[i].nrm.y,p[i].nrm.z});q.push_back(p[i].rgba);}sink->v.push_back(v);sink->c.push_back(q);sink->i.push_back({c,c+m});}
static void triangle(float3 a,float3 b,float3 c,uint32_t rgba){MeshVertex v[3]={{a,{0,1,0},rgba},{b,{0,1,0},rgba},{c,{0,1,0},rgba}};uint32_t i[3]={0,1,2};take(v,3,i,3);}
template<class T>static void raw(const T&v){if(sink){sink->raw.append((const char*)v.data(),v.size()*sizeof(v[0]));sink->raw+='|';}else folded+=v.size();}
class GameView{public:std::vector<float>cell;int w=0;float heightAt(const MapGrid&,float x,float z)const{int i=int(x),j=int(z);if(i<0||j<0||i>=w||size_t(j*w+i)>=cell.size())return 0.25f*x-0.1f*z;return cell[size_t(j*w+i)]+0.07f*(x-i)+0.03f*(z-j);}
 static float4 playerColor(int p){return{0.1f+0.09f*(p%9),0.9f-0.07f*(p%11),0.05f*(p%17),1};}bool geometryGroundBenchmark()const{return false;}};
struct SceneObject{Entity entity;float3 pos;int garrison=-1;int body=-1;uint32_t type=0;};
struct GameScene{std::vector<SceneObject>objects;std::vector<std::pair<float3,float3>>roads;const std::vector<Lane>*lanes=nullptr;uint32_t laneSignature=0;uint8_t viewer=0;double seconds=0;};
class PlanetRenderer{public:PlanetWorld w;std::vector<std::unique_ptr<PlanetSurface>>s;const PlanetWorld&world()const{return w;}const PlanetSurface*surface(int b)const{return b>=0&&size_t(b)<s.size()?s[size_t(b)].get():nullptr;}};
}
namespace nemi::render{struct SphereViewFrame{mat4 matrix()const{return{};}};}
#include INC
namespace nemi::game{
struct Case{std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}float f(float a,float b){return a+(b-a)*float(r()%10007)/10006.f;}
 GameGroundFx G;GamePlanetGroundFx P;MapGrid g;GameView v;Rules rules;GameScene s;std::vector<Lane>lanes;std::vector<uint8_t>vision;PlanetRenderer pr;std::shared_ptr<Surface>S;int big;
 float3 c3(){float a=f(0,1.1f),b=f(0,1),c=f(0,1);return{a,b,c};}
 std::vector<uint8_t>blobs(size_t n,int row,int kinds,int rarity){std::vector<uint8_t>o(n);for(size_t i=0;i<n;++i){int q=k(0,9);if(i&&q<5)o[i]=o[i-1];else if(int(i)>=row&&q<8)o[i]=o[i-row];else o[i]=k(0,rarity)?0:uint8_t(k(1,kinds));}return o;}
 Case(int seed,int size):r(unsigned(seed)){big=size;
  int w=size?size:k(1,70),h=size?size:k(1,45);bool planet=false;
  G.rules_=&rules;G.dev_=nullptr;
  for(int i=0,n=k(1,4);i<n;++i){DiggableDef d;d.ch=char('A'+i);d.hardness=Real::fromInt(k(0,5)?k(1,9):0);rules.diggables.push_back(d);GameGroundFx::DigKind q;q.rock=c3();q.vein=c3();q.style=size?1+i%2:k(0,2);G.dig_.kinds.push_back(q);}
  for(int i=0,n=k(0,4);i<n;++i){RoomDef d;d.id="r"+std::to_string(i);rules.rooms.push_back(d);if(k(0,1))G.terr_.rooms[d.id]=c3();}
  for(int i=0,n=k(0,3);i<n;++i){float3 c=c3();if(k(0,3)==0)c.x=-1;G.terr_.colors.push_back(c);}
  for(int i=0;i<3;++i){UnitType t;t.footprintW=k(1,4);t.footprintH=k(1,4);rules.types.push_back(t);}
  rules.lanes.enabled=true;rules.lanes.left=k(0,3);rules.lanes.right=k(0,3);
  G.hi_=size||k(0,2);auto&t=G.terr_;if(!size){t.fill=k(0,5)?f(0,1):0;t.border=k(0,5)?f(0,.7f):0;t.roomFill=f(0,1);t.lift=f(0,.3f);t.transition=k(0,3)?f(0,1):0;}G.dig_.height=f(.2f,1.25f);G.dig_.mark=c3();
  G.lane_.color=c3();G.lane_.edge=c3();G.lane_.width=k(0,1)?0:f(.2f,3);G.lane_.sideLanes=k(0,1);G.lane_.all=size||k(0,1);G.road_.color=c3();G.road_.edge=c3();G.road_.width=f(.2f,1);G.road_.alpha=f(.2f,1);G.conc_.color=c3();G.conc_.seam=c3();
  s.viewer=uint8_t(k(0,3)?k(1,8):0);
  fill(w,h);
  if(!size&&k(0,2)==0)vision.clear();
 }
 void fill(int w,int h){g=MapGrid{};g.w=w;g.h=h;size_t n=size_t(w)*size_t(h);auto kk=blobs(n,w,3,6);g.flags.assign(n,1);for(size_t i=0;i<n;++i)if(kk[i]==1)g.flags[i]|=kCellRoad;
  int nd=int(rules.diggables.size());g.dig=blobs(n,w,nd,3);g.level.assign(n,0);for(auto&l:g.level)l=int8_t(k(0,3));g.territory=blobs(n,w,5,3);auto rm=blobs(n,w,6,5);g.room.assign(n,-1);for(size_t i=0;i<n;++i)g.room[i]=int16_t(rm[i])-1;g.digMark.assign(n,0);for(auto&m:g.digMark)m=k(0,3)?0:uint8_t(k(0,255));g.wall=blobs(n,w,4,4);g.foundation=blobs(n,w,1,3);g.digHp.assign(n,Real{});for(size_t i=0;i<n;++i)g.digHp[i]=Real::fromRatio(k(0,900),100);
  v.w=w;v.cell.resize(n);for(auto&c:v.cell)c=k(0,3)*1.5f;vision.assign(n,0);auto vv=blobs(n,w,2,1);vision=vv;}
 void known(){G.gridW_=G.gridH_=0;G.resetGrid(g);G.memT_=g.territory;G.memD_=g.dig;G.memW_=g.wall;G.memC_=g.foundation;for(size_t i=0;i<g.flags.size();++i){G.memRoom_[i]=g.room[i];G.memM_[i]=g.dig[i]&&k(0,1);G.memR_[i]=(g.flags[i]&kCellRoad)?1:0;if(G.memM_[i])G.marked_.push_back(decltype(G.marked_)::value_type(i));}}
 void shares(){for(int o=1;o<=3;++o){auto&q=G.territoryBlend_[o];q.assign(g.flags.size(),0);auto z=blobs(q.size(),g.w,2,2);for(size_t i=0;i<q.size();++i)q[i]=z[i]==1?1.f:z[i]==2?f(0,1):0;}}
 void piece(int op,int c){int cx=c%G.chunksX_,cy=c/G.chunksX_;auto&C=G.chunks_[size_t(c)];(void)cx;(void)cy;(void)C;
#ifdef OLD
  if(op<2)G.buildTerritory(C,cx,cy,g,v);if(op==2)G.buildDig(C,cx,cy,g,v);if(op==3)G.buildMarks(C,cx,cy,g,v);if(op==4)G.buildRoads(C,cx,cy,g,v);if(op==5)G.buildConcrete(C,cx,cy,g,v);
#else
  G.useT_=G.useD_=G.useR_=G.useC_=true;static const uint8_t b[]={1,1,2,4,8,16};G.again_[size_t(c)]=b[op];G.buildPiece(size_t(c),g,v);
#endif
 }
 void scene(bool round){for(int i=0,n=k(1,9);i<n;++i){SceneObject o;o.entity=Entity{uint32_t(i),1};o.garrison=k(0,4)?0:-1;o.type=uint32_t(k(0,2));o.body=k(0,1);o.pos={f(0,60),0,f(0,60)};if(round){float3 d=normalize(float3{f(-1,1),f(-1,1),f(-1,1)});o.pos=pr.s[size_t(o.body)]->surfacePoint(d);}s.objects.push_back(o);}
  for(int pass=0;pass<2;++pass)for(int i=0,n=k(0,6);i<n;++i){Lane l;int a=k(0,int(s.objects.size())-1),b=k(0,int(s.objects.size())-1);l.a=s.objects[a].entity;l.b=s.objects[b].entity;l.offset=pass?(k(0,1)?1:-1):0;int m=big?60:k(0,12);float3 pa=s.objects[a].pos,pb=s.objects[b].pos;int body=s.objects[a].body;for(int q=0;q<m;++q){float3 p=lerp(pa,pb,float(q)/float(std::max(1,m-1)));if(round){p=pr.s[size_t(body)]->surfacePoint(normalize(p+float3{f(-1,1),f(-1,1),f(-1,1)}));}else p=p+float3{f(-1,1),0,f(-1,1)};Vec3 z{Real::fromRatio(int(p.x*1000),1000),Real::fromRatio(int(p.y*1000),1000),Real::fromRatio(int(p.z*1000),1000)};if(round)z=z+Surface::anchor(body);l.points.push_back(z);}lanes.push_back(l);}
  s.lanes=&lanes;for(int i=0,n=k(0,4);i<n;++i){float3 a{f(0,60),f(0,2),f(0,60)},b{f(0,60),f(0,2),f(0,60)};if(round){int q=k(0,1);a=anchorF(q)+pr.s[size_t(q)]->surfacePoint(normalize(a-float3{30,1,30}));b=anchorF(k(0,5)?q:1-q)+pr.s[size_t(q)]->surfacePoint(normalize(b-float3{30,1,30}));}s.roads.push_back({a,b});}}
 void planets(){S=std::make_shared<Surface>();for(int q=0;q<2;++q){BodyDef d;d.id="b"+std::to_string(q);d.radius=Real::fromInt(big?80:k(6,30));d.faceSize=big?64:k(2,40);S->bodies.push_back(d);}S->build();
  for(int q=0;q<2;++q){PlanetBody b;b.faceSize=S->bodies[size_t(q)].faceSize;b.radius=float(S->bodies[size_t(q)].radius.toDouble());int n=b.faceSize;b.corners.resize(size_t(6*(n+1)*(n+1)));for(auto&c:b.corners)c=int16_t(k(-8,16));b.flags.assign(size_t(6*n*n),1);auto ps=std::make_unique<PlanetSurface>();ps->init(b);if(k(0,1)){PlanetDetailParams p;p.k=2;ps->initDetail(b,p);}pr.s.push_back(std::move(ps));pr.w.bodies.push_back(b);}
  pr.w.sim=S;fill(S->W,S->H);g.surf=S;P.S_=S.get();P.hi_=G.hi_;size_t n=g.flags.size();
#ifdef OLD
  P.bodies_.assign(2,{});for(size_t bi=0;bi<2;++bi){auto&B=P.bodies_[bi];B.n=pr.s[bi]->faceSize();B.tn=(B.n+31)/32;B.tiles.assign(size_t(6*B.tn*B.tn),{});}
  P.memT_.assign(n,0);P.memR_.assign(n,0);P.memM_.assign(n,0);P.memP_.assign(n,0);P.memD_=g.dig;
#else
  P.setUp(pr,g);
#endif
 }
 void knownP(){P.memT_=g.territory;P.memD_=g.dig;for(size_t i=0;i<g.flags.size();++i){P.memM_[i]=g.dig[i]&&k(0,1);P.memR_[i]=(g.flags[i]&kCellRoad)?1:0;P.memP_[i]=P.memM_[i]?uint8_t(k(0,16)):0;}}
 void tile(gfx::Device&dev,int op,int bi,int f,int tx,int ty){auto&B=P.bodies_[size_t(bi)];int t=(f*B.tn+ty)*B.tn+tx;
#ifdef OLD
  auto&T=B.tiles[size_t(t)];if(op==13)P.buildTerritory(dev,T,bi,f,tx,ty,pr,G);if(op==14)P.buildDig(dev,T,bi,f,tx,ty,pr,G,P.hi_);if(op==15)P.buildMarks(dev,T,bi,f,tx,ty,pr,g,G,rules);if(op==16)P.buildRoads(dev,T,bi,f,tx,ty,pr,G);
#else
  static const uint8_t b[]={1,2,4,8};P.buildTile(dev,size_t(B.first+t),b[op-13],bi,f,tx,ty,pr,G);
#endif
 }
 void bits(){std::vector<uint8_t>o;
#ifdef OLD
  for(auto&c:G.chunks_)o.push_back(uint8_t(c.dT|c.dD<<1|c.dM<<2|c.dR<<3|c.dC<<4));
#else
  o=G.again_;
#endif
  raw(o);}
 void clean(){
#ifdef OLD
  for(auto&c:G.chunks_)c.dT=c.dD=c.dM=c.dR=c.dC=false;for(auto&b:P.bodies_)for(auto&t:b.tiles)t.dT=t.dD=t.dM=t.dR=false;
#else
  std::fill(G.again_.begin(),G.again_.end(),0);std::fill(P.again_.begin(),P.again_.end(),0);
#endif
 }
 void change(){for(int q=0,n=k(1,30);q<n;++q){size_t i=r()%g.flags.size();switch(k(0,6)){case 0:g.territory[i]=uint8_t(k(0,5));break;case 1:g.dig[i]=uint8_t(k(0,int(rules.diggables.size())));break;case 2:g.room[i]=int16_t(k(-1,5));break;case 3:g.flags[i]^=kCellRoad;break;case 4:g.wall[i]=uint8_t(k(0,3));break;case 5:g.foundation[i]^=1;break;default:g.digMark[i]=uint8_t(k(0,255));g.digHp[i]=Real::fromRatio(k(0,900),100);}if(!vision.empty())vision[i]=uint8_t(k(0,2));}}
};
struct Dev{alignas(16)char b[8192]={};gfx::Device&d(){return *reinterpret_cast<gfx::Device*>(b);}};static Dev dev;
static void work(Case&c,int op,int n){for(int q=0;q<n;++q){
 if(op<6){c.G.terr_.smooth=op==1;int m=c.big?1:c.k(0,int(c.G.chunks_.size())-1);c.piece(op,c.big?0:m);}
 else if(op==6||op==17){
#ifdef OLD
  if(op==6)c.G.buildLanes(c.s,c.g,c.v);else c.P.buildLanes(dev.d(),c.pr,c.s,c.G,c.rules,c.P.hi_);
#else
  if(op==6)c.G.buildLanes(c.s,c.v,c.g);else c.P.buildLanes(dev.d(),c.pr,c.s,c.G,c.rules);
#endif
 }else if(op==7)c.G.drawProgress(*reinterpret_cast<Renderer3D*>(dev.b),c.g,c.v,c.vision.empty()?nullptr:&c.vision);
 else if(op==8||op==9||op==12){if(op==12){c.G.resetGrid(c.g);c.bits();raw(c.G.memD_);raw(c.G.memR_);continue;}
  if(op==8){if(!c.big||q%2)c.change();c.G.useT_=true;c.G.useC_=true;c.G.scan(c.g,c.vision.empty()?nullptr:&c.vision,c.s.viewer);c.bits();raw(c.G.memT_);raw(c.G.memD_);raw(c.G.memR_);raw(c.G.memM_);raw(c.G.memC_);raw(c.G.memW_);raw(c.G.memRoom_);raw(c.G.marked_);}
  else{if(!c.big||q%8==0)for(int z=0;z<5;++z)c.G.memT_[c.r()%c.G.memT_.size()]=uint8_t(c.k(0,4));
#ifdef OLD
   c.G.animateTerritory(c.g,0.05*q);
#else
   c.G.animateTerritory(0.05*q);
#endif
   c.bits();if(sink)for(auto&[o,x]:c.G.territoryBlend_)raw(x);}
  c.clean();}
 else if(op==10){mat4 m=mat4::perspective(1.0f,1.5f,0.1f,200.0f,false)*mat4::lookAt({c.f(-20,80),c.f(1,40),c.f(-20,80)},{c.f(0,60),0,c.f(0,60)},{0,1,0});std::vector<int>o;
#ifdef OLD
  for(int cy=0;cy<c.G.chunksY_;++cy)for(int cx=0;cx<c.G.chunksX_;++cx){auto&C=c.G.chunks_[size_t(cy*c.G.chunksX_+cx)];if(boxVisible(m,{float(cx*32),C.yMin,float(cy*32)},{float(cx*32+32),C.yMax,float(cy*32+32)}))o.push_back(cy*c.G.chunksX_+cx);}
#else
  o=fledge::marksInView(c.G.gridW_,c.G.gridH_,std::span<const float,16>(&m.m[0],16),kLowest,c.G.top_);
#endif
  raw(o);}
 else if(op==11)for(int z=0;z<2;++z){
#ifdef OLD
  raw(makeNoise(z?32:64,!z));
#else
  raw(fledge::marksGrain(z?32:64,!z));
#endif
  }
 else if(op<17){int bi=c.big?0:c.k(0,1),tn=c.P.bodies_[size_t(bi)].tn;int f=c.k(0,5),tx=c.k(0,tn-1),ty=c.k(0,tn-1);c.tile(dev.d(),op,bi,f,tx,ty);}
 else if(op==18){if(!c.big||q%2)c.change();
  bool ch,T=c.k(0,5)>0||c.big,D=c.k(0,5)>0||c.big;
#ifdef OLD
  ch=c.P.scanNow(c.s,c.g,c.rules,c.vision.empty()?nullptr:&c.vision,T,D);std::vector<uint8_t>o;for(auto&b:c.P.bodies_)for(auto&t:b.tiles)o.push_back(uint8_t(t.dT|t.dD<<1|t.dM<<2|t.dR<<3));
#else
  std::vector<Real>hard;for(auto&d:c.rules.diggables)hard.push_back(d.hardness);const uint8_t bit=c.s.viewer>=1&&c.s.viewer<=8?uint8_t(1u<<(c.s.viewer-1)):0xff;
  ch=fledge::marksScan(c.S->W,c.P.rows_,c.S->tab->nb,{c.g.flags,c.g.territory,c.g.dig,c.g.digMark,{},{},{}},c.vision,c.P.seen(),{c.P.memP_,c.g.digHp,hard},bit,T,D,c.P.again_);auto o=c.P.again_;
#endif
  raw(o);raw(std::vector<uint8_t>{ch});raw(c.P.memT_);raw(c.P.memD_);raw(c.P.memM_);raw(c.P.memP_);raw(c.P.memR_);c.clean();}
}}
static Case*made(int seed,int op,int size){auto*c=new Case(seed,size);if(op>=13&&op<=18)c->planets();if(op==6||op==17)c->scene(op==17);if(op<13&&op!=12)c->known();if(op==1||op==9)c->shares();if(op==9){c->G.territoryTime_=c->k(0,1)?-1:0;c->G.terr_.smooth=true;}if(op>=13&&op<17)c->knownP();if(op==8||op==9||op==18)c->clean();return c;}
static Out run(int seed,int op){Out o;Case*c=made(seed*31+op,op,0);sink=&o;work(*c,op,op==8||op==9||op==18?6:1);sink=nullptr;return o;}
static double timed(int op,int reps){Case*c=made(77,op,op==10?256:64);sink=nullptr;work(*c,op,2);auto a=std::chrono::steady_clock::now();work(*c,op,reps);return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/reps;}
}
extern const SideFns SIDE;const SideFns SIDE{nemi::game::run,nemi::game::timed};
