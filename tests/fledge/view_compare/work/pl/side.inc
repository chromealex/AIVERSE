#include "engine/view/game/GamePlanet.h"
#include "engine/view/game/GameTerrainRender.h"
#include "engine/view/GridGeometry.h"
#include "engine/render/TriangleFacing.h"
#include "engine/render/MeshBuilder.h"
#include "engine/spatial/Surface.h"
#include "iface.h"
#include <algorithm>
#include <array>
#include <cstring>
namespace nemi::game { using namespace render;
#ifdef OLD
#ifndef KINDS
#define KINDS
int terrainCellKind(uint8_t f,bool dug){
    if (!(f & kCellGround) && (f & kCellWater)) return kKindLakebed;
    if (dug) return kKindDug;
    if (!(f & kCellGround)) return kKindBlocked;
    if (f & kCellRock) return kKindRock;
    if (f & kCellRamp) return kKindRamp;
    if (f & kCellWater) return kKindShallows;
    if (f & kCellNoBuild) return kKindSand;
    return kKindGrass;
}
#endif
#endif
constexpr int kGrid=16;
static std::string* sink;static uint64_t folded;
static void put(const void*p,size_t n){if(sink)sink->append((const char*)p,n);else if(n>=8){uint64_t v;std::memcpy(&v,(const char*)p+n-8,8);folded^=v;}}
struct FakeDev{int n=0;gfx::BufferHandle createBuffer(const gfx::BufferDesc&d){put(&d.size,4);put(d.data,d.size);return {};}void destroyBuffer(gfx::BufferHandle){}};
struct PR{struct Chunk{int face=0,x0=0,y0=0,size=0,level=0;float3 center,dir;float boundR=0,cosAngle=1,minR=0,maxR=0;bool hasSea=false;gfx::BufferHandle vb,ib;uint32_t indexCount=0;bool built=false;};
 struct Body{std::unique_ptr<PlanetSurface>surf;std::vector<uint8_t>detailPx;int atlasW=0,atlasH=0;};struct{int built=0;}stats_;TerrainLook&look_=*new TerrainLook;
 void computeBounds(Body&,Chunk&);void buildChunk(FakeDev&,const PlanetBody&,Body&,Chunk&);void fillAtlas(Body&,int,int,int,int,int);
#ifdef OLD
 struct PV{float3 pos,nrm;uint32_t rgba;float3 morph;float uv[2];uint32_t splat;float duv[2];};
 float3 cornerColor(const PlanetBody&,const PlanetSurface&,int,int,int,uint32_t&)const;float3 sampleColor(const PlanetBody&,const PlanetSurface&,int,int,int,uint32_t&)const;
#else
 fledge::OrbLook lookOf(const PlanetBody&,const PlanetSurface&)const;float3 colorAt(const PlanetBody&,const PlanetSurface&,int,int,int,uint32_t&)const;
#endif
};
#include INC
#undef COL
#ifdef OLD
#define COL (s.detailScale()?t.sampleColor(pb,s,in.face,i,j,sp):t.cornerColor(pb,s,in.face,i,j,sp))
#else
#define COL t.colorAt(pb,s,in.face,i,j,sp)
#endif
struct All{const In&in;PlanetBody pb;PR t;PR::Body b;FakeDev dev;std::shared_ptr<Surface>S;std::unique_ptr<PlanetFieldBlur>bl;std::vector<uint8_t>field;PlanetSurface::Rect rc[6];
 All(const In&i):in(i){pb.faceSize=i.n;pb.radius=i.radius;pb.corners=i.corners;pb.flags=i.flags;pb.kind=i.moon?PlanetBody::Kind::Moon:PlanetBody::Kind::Planet;pb.seaLevel=i.sea;if(i.ek){pb.detail=i.detail;pb.detailK=i.ek;}
  for(int q=0;q<8;++q){t.look_.hasColor[q]=i.col[q*4+3]!=0;t.look_.color[q]={i.col[q*4],i.col[q*4+1],i.col[q*4+2]};t.look_.cellLayer[q]=i.layer[q];}
  for(int f=0;f<6;++f)rc[f]={i.rect[f*4],i.rect[f*4+1],i.rect[f*4+2],i.rect[f*4+3]};b.surf=std::make_unique<PlanetSurface>();}
 PlanetDetailParams dp(){return {in.k,in.rough,in.craters,in.seed};}
 void state(PlanetSurface&s){if(!sink)return;int G=s.gridSize();for(int f=0;f<6;++f)for(int j=0;j<=G;++j)for(int i=0;i<=G;++i){float3 a=s.gridDir(f,i,j),c=s.gridNormal(f,i,j);float h=s.gridHeight(f,i,j);put(&a,12);put(&h,4);put(&c,12);}
  for(int f=0;f<6;++f)for(int j=0;j<=in.n;++j)for(int i=0;i<=in.n;++i){float3 c=s.cornerNormal(f,i,j);float h=s.cornerHeight(f,i,j);int q=s.canonical(f,i,j);put(&h,4);put(&c,12);put(&q,4);}}
 void prepare(int o){if(o==0)return;b.surf->init(pb);if(o==1)return;if(o==3||o==4){if(in.k)b.surf->initDetail(pb,dp());if(o==3)pb.corners=in.corners2;return;}if(o>=5&&in.k)b.surf->initDetail(pb,dp());
  int G=b.surf->gridSize();b.atlasW=3*(G+1);b.atlasH=2*(G+1);b.detailPx.assign(size_t(b.atlasW)*b.atlasH*4,0);
  if(o==9){S=std::make_shared<Surface>();for(int q=0;q<3;++q){BodyDef d;d.id="b"+std::to_string(q);d.radius=Real::fromInt(30);d.faceSize=in.bn[q];S->bodies.push_back(d);}S->build();bl=std::make_unique<PlanetFieldBlur>(S);field.resize(size_t(S->W)*S->H);for(size_t i=0;i<field.size();++i)field[i]=uint8_t(i*i*7+i/3);auto s=sink;sink=nullptr;auto f=field;(*bl)(f,in.r);sink=s;}}
 void op(int o){auto&s=*b.surf;switch(o){
  case 0:s.init(pb);state(s);{float m[2]={s.minHeight(),s.maxHeight()};put(m,8);}break;
  case 1:s.initDetail(pb,dp());state(s);{float m[2]={s.minHeight(),s.maxHeight()};put(m,8);}break;
  case 2:s.updateHeights(pb,rc);state(s);break;
  case 3:s.updateHeights(pb,rc);if(in.k&&!in.ek)s.resynthDetail(pb,rc);state(s);break;
  case 4:{PlanetSurface::Rect q[6];bool any=in.k&&s.updateDetail(in.own,q);put(&any,1);for(auto&r:q)put(&r,16);state(s);break;}
  case 5:for(size_t i=0;i+5<in.dirs.size();i+=3){float3 d{in.dirs[i],in.dirs[i+1],in.dirs[i+2]};float h=s.heightAt(d);float3 p=s.surfacePoint(d);put(&h,4);put(&p,12);int f;float a,c;s.faceFromDir(d,f,a,c);put(&f,4);put(&a,4);put(&c,4);p=s.dirFromFace(f,a+.3f,c-.2f);put(&p,12);}break;
  case 6:for(size_t i=0;i+5<in.dirs.size();i+=6){float3 d{in.dirs[i],in.dirs[i+1],in.dirs[i+2]};float3 n=s.normalAt(d);put(&n,12);float3 e{in.dirs[i+3],in.dirs[i+4],in.dirs[i+5]};float3 o=normalize(d)*(in.radius*2.5f);float3 to=normalize(normalize(e)*(in.radius*1.2f)-o);float3 hit{};bool ok=s.raycast(o,to,hit,in.sea);put(&ok,1);if(ok)put(&hit,12);}break;
  case 7:for(int l=0;l<(sink?3:1);++l){PR::Chunk c;c.face=in.face;c.x0=in.x0;c.y0=in.y0;c.size=sink?std::max(1,in.size>>l):in.size;t.computeBounds(b,c);float v[11]={c.center.x,c.center.y,c.center.z,c.dir.x,c.dir.y,c.dir.z,c.boundR,c.cosAngle,c.minR,c.maxR,0};put(v,40);t.buildChunk(dev,pb,b,c);put(&c.hasSea,1);put(&c.indexCount,4);if(sink&&!l)for(int j=0;j<=s.gridSize();++j)for(int i=0;i<=s.gridSize();++i){uint32_t sp=0;float3 q=COL;put(&q,12);put(&sp,4);}}break;
  case 8:for(int f=0;f<(sink?6:1);++f)t.fillAtlas(b,f,sink&&f==3?2:0,sink&&f==3?-2:0,s.gridSize()+1,s.gridSize());put(b.detailPx.data(),b.detailPx.size());break;
  case 9:{auto f=field;(*bl)(f,in.r);put(f.data(),f.size());break;}
 }}
};
static std::string run(const In&i,int o){auto&a=*new All(i);std::string s;sink=nullptr;a.prepare(o);sink=&s;a.op(o);sink=nullptr;return s;}
static All*cur;static int keptOp=-1;static const In*keptIn;
static void timed(const In&i,int o,int n){if(!cur||keptOp!=o||keptIn!=&i){cur=new All(i);keptOp=o;keptIn=&i;sink=nullptr;cur->prepare(o);}for(int k=0;k<n;++k)cur->op(o);}
}
const TSide SIDE{nemi::game::run,nemi::game::timed};
