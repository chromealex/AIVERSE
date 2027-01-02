// compiled twice
#include "engine/render/MeshBuilder.h"
#include "engine/view/game/GameTerrainRender.h"
#include "engine/view/game/GameTerrainDetail.h"
#include "engine/view/game/GameTerrainSurface.h"
#include "engine/view/game/SeasonSurface.h"
#include "engine/view/GridGeometry.h"
#include "iface.h"
#include <chrono>
#include <cstring>
#include <stdexcept>
#include <functional>
namespace nemi::game { using namespace render;
static std::string* sink;static uint64_t folded;
static void put(const void*p,size_t n){if(sink)sink->append((const char*)p,n);else if(n>=8){uint64_t v;std::memcpy(&v,(const char*)p+n-8,8);folded^=v;}}
struct FakeDev{template<class H>void updateTexture(H,int x,int y,int w,int h,const void*d,int stride){int a[5]={x,y,w,h,stride};put(a,20);put(d,size_t(h)*size_t(stride));}void destroyTexture(gfx::TextureHandle){}};
struct Retire{void retireTexture(FakeDev&,gfx::TextureHandle&t){t={};}};
static int maxSide=4096; static int maxTexSide(){return maxSide;}
constexpr int kChunk=32,kApron=12,kMaxLod=5;constexpr float kApronY=-0.05f;
#ifndef OLD
struct Hasher{uint64_t h=1469598103934665603ull;void add(uint64_t v){for(int i=0;i<8;++i){h^=(v>>(i*8))&0xff;h*=1099511628211ull;}}};
#endif
struct TR{struct Lod{uint32_t indexCount=0,vertexCount=0;};
 struct TV0{float3 pos,nrm;uint32_t rgba;float morph[2];};using TV=TV0;
#ifdef OLD

 void upload(FakeDev&,const std::vector<TV>&v,const std::vector<uint32_t>&i,Lod&l);
 int kindOf(const MapGrid&,size_t,bool)const;float3 cellColor(const MapGrid&,int,int,bool)const;
#else
 void upload(FakeDev&,const fledge::GroundMesh&m,Lod&l);
 fledge::GroundCells cells(const MapGrid&,bool)const;fledge::GroundKinds kindColours()const;
#endif

 struct Chunk{int x0,y0,x1,y1;std::vector<Lod>lods;float3 bmin,bmax;uint64_t hash=0,geoHash=0;bool valid=false;std::vector<uint32_t>lastUse;};
 TerrainLook&look_=*new TerrainLook;
 float lh_=1.5f;bool heightfield_=false,visionInit_=false,detailOn_=false,hasFileDetail_=false,fileDetailChanged_=false,heightDirty_=true,fogFieldChanged_=false;int lodLevels_=1,texW_=0,texH_=0,dynRow_=0,nrmW_=0,nrmH_=0,dsplatW_=0,dsplatH_=0,heightW_=0,heightH_=0;
 double heightBuiltAt_=-1e9;uint64_t publicationRevision_=0;int dirtyI0_=1<<30,dirtyJ0_=1<<30,dirtyI1_=-1,dirtyJ1_=-1;
 gfx::TextureHandle cellTex_,dynTex_,splatTex_,visionTex_,detailNrmTex_,detailSplatTex_;Retire retiredMeshes_;Lod apron_;size_t geoBytes_=0;render::HeightField heightField_;
 std::vector<uint8_t>cellPx_,dynPx_,splatPx_,visionPx_,materialLayer_,cellLayerOf_,nrmPx_,dsplatPx_,fileSplat_;std::vector<float3>cellCol_;terrain::DetailSurface detail_,fileDetail_;std::unique_ptr<MapGrid>publishedSurfaceGrid_;
 gfx::TextureHandle createTerrainTexture(FakeDev&,const gfx::TextureDesc&td){int a[2]={td.width,td.height};put(a,8);if(td.data&&std::strcmp(td.label,"terrain height field")==0)put(td.data,size_t(td.width)*td.height*4);gfx::TextureHandle h;h.id=1;return h;}
 uint64_t chunkHash(const MapGrid&,const Chunk&,bool)const;void buildLevelsChunk(FakeDev&,const MapGrid&,Chunk&,bool);void buildHeightChunk(FakeDev&,const MapGrid&,Chunk&);void buildApron(FakeDev&,const MapGrid&);
 void updateCellTextures(FakeDev&,const MapGrid&,bool);void updateDynamic(FakeDev&,const MapGrid&,bool,const std::vector<uint8_t>&);void updateVision(FakeDev&,const std::vector<uint8_t>&);void updateHeightField(FakeDev&,const MapGrid&);
 void updateDetailTextures(FakeDev&,int,int,int,int);void buildDetailLod(FakeDev&,const MapGrid&,Chunk&,int,size_t*s=nullptr);void setDetail(const terrain::DetailSurface*,const std::vector<uint8_t>*);float surfaceAt(const MapGrid&,float,float)const;uint64_t detailHash(const Chunk&)const;
 void water(const LegacyWaterLayout&,const MapGrid&);
};
#ifdef OLD
void TR::upload(FakeDev&,const std::vector<TV>&v,const std::vector<uint32_t>&i,TR::Lod&l){put(v.data(),v.size()*36);put(i.data(),i.size()*4);l.vertexCount=v.size();l.indexCount=i.size();}
#else
void TR::upload(FakeDev&,const fledge::GroundMesh&m,TR::Lod&l){put(m.points.data(),m.points.size()*36);put(m.corners.data(),m.corners.size()*4);l.vertexCount=m.points.size();l.indexCount=m.corners.size();}
#endif
#ifdef OLD
#include "old_extra.inc"
#endif
#include INC
struct All{In in;MapGrid&g=*new MapGrid;TR&t=*new TR;FakeDev dev;SeasonSurface ss;std::vector<GridFieldDef>&defs=*new std::vector<GridFieldDef>(2);std::vector<FieldSceneLayer>fs;terrain::DetailSurface d;std::vector<uint8_t>mix;
 All(const In&i):in(i){g.w=i.w;g.h=i.h;g.flags=i.flags;g.level=i.level;g.height=i.height;g.dig=i.dig;if(i.corners)g.corner=i.corner;g.creep=i.creep;g.fieldRes=i.res;for(auto a:i.amt)g.fieldAmt.push_back(realFromDouble(a/65536.0));
  t.lh_=i.lh;t.heightfield_=i.corners;auto&L=t.look_;for(int k=0;k<8;++k){L.cellLayer[k]=i.layer[k];L.hasColor[k]=i.col[k*4+3]!=0;L.color[k]={i.col[k*4],i.col[k*4+1],i.col[k*4+2]};}L.layers.resize(i.layers);L.water=TerrainLook::Water(i.waterMode);L.waterOffset=i.offset;L.waterLevelMax=i.flood;
  t.materialLayer_=i.paint;t.lodLevels_=i.lod;
  L.cover.field="a";L.cover.iceField="b";L.cover.physis=i.ph1;L.cover.icePhysis=i.ph2;L.cover.range=i.range1;L.cover.iceRange=i.range2;defs[0].id="a";defs[1].id="b";for(auto&f:defs){f.max=i.fmax;f.fixed=i.ffixed;}
  if(!in.f1.empty())fs.push_back({0,i.fw,i.fh,i.fres,1,in.f1.data(),1});if(!in.f2.empty())fs.push_back({1,i.fw,i.fh,i.fres,1,in.f2.data(),1});
  ss.x0=i.sx;ss.z0=i.sz;ss.cellSize=i.side;ss.width=i.sw;ss.height=i.sh;ss.snowpack=i.pack;ss.ice=i.ice;}
 terrain::DetailParams dp(){terrain::DetailParams p;p.bevel=in.bevel;p.wobble=in.wobble;p.noise=in.noise;p.seed=in.seed;return p;}
 void synth(bool part){d.init(in.w,in.h,in.k);int*s=in.sub;if(in.corners)part?terrain::synthCorners(g,dp(),d,s[0],s[1],s[2],s[3]):terrain::synthCorners(g,dp(),d);else part?terrain::synthLevels(g,in.lh,in.flat,dp(),d,s[0],s[1],s[2],s[3]):terrain::synthLevels(g,in.lh,in.flat,dp(),d);}
 TR::Chunk chunk(){TR::Chunk c{};c.x0=in.w>32?32:0;c.y0=0;c.x1=std::min(in.w,c.x0+32);c.y1=std::min(in.h,32);return c;}
 void fine(){synth(false);t.detail_=d;t.cellCol_.resize(size_t(in.w*in.h));
#ifdef OLD
  for(int y=0;y<in.h;++y)for(int x=0;x<in.w;++x)t.cellCol_[size_t(y*in.w+x)]=t.cellColor(g,x,y,in.flat);
#else
  fledge::groundColours(t.cells(g,in.flat),t.kindColours(),t.cellCol_);
#endif
 }
 void op(int o){auto c=chunk();switch(o){
  case 0:if(in.corners)t.buildHeightChunk(dev,g,c);else t.buildLevelsChunk(dev,g,c,in.flat);put(&c.bmin,24);if(sink)t.buildApron(dev,g);break;
  case 1:t.updateCellTextures(dev,g,in.flat);put(t.cellLayerOf_.data(),t.cellLayerOf_.size());break;
  case 2:t.updateDynamic(dev,g,true,in.vision);if(sink){t.updateDynamic(dev,g,false,{});put(&t.dynRow_,4);}break;
  case 3:t.updateVision(dev,in.vision);break;
  case 4:t.heightBuiltAt_=-1e9;t.updateHeightField(dev,g);put(&t.heightField_.heightMin,4);put(&t.heightField_.heightRange,4);break;
  case 5:{auto l=mapWaterLayout(g,t.look_,in.corners,in.smooth,[&](float x,float z){return in.smooth?t.detail_.sample(x,z):terrain::heightAt(g,in.lh,x,z);},[&](int x,int z){return terrain::gridCorner(g,in.lh,x,z,in.flat);});int a[5]={l.sheet,l.any,l.width,l.height,int(l.bodies.size())};put(a,20);for(auto&b:l.bodies){put(&b.level,4);put(b.water.data(),b.water.size()*4);put(b.cells.data(),b.cells.size()*4);}lay=l;break;}
  case 6:t.water(lay,g);break;
  case 7:{auto v=composeSeasonCover(t.look_.cover,g,defs,fs,ss);put(v.data(),v.size());float f[4]={ss.meanSnow(),ss.meanIce(),ss.snowAt(1.3f,2.2f),ss.iceAt(-3,99)};if(sink)put(f,16);break;}
  case 8:synth(false);put(d.hgt.data(),d.hgt.size()*4);break;
  case 9:synth(true);put(d.hgt.data(),d.hgt.size()*4);{int m=terrain::synthMargin(dp(),in.k);put(&m,4);}break;
  case 10:{auto r=terrain::resampleDetail(d,in.k2);put(r.hgt.data(),r.hgt.size()*4);break;}
  case 11:{auto e=terrain::encodeDetail(d);put(e.data(),e.size());auto v=terrain::detailToInt16(d);put(v.data(),v.size()*2);terrain::DetailSurface q;terrain::detailFromInt16(in.w,in.h,in.k,v,q);put(q.hgt.data(),q.hgt.size()*4);break;}
  case 12:t.nrmW_=0;t.updateDetailTextures(dev,0,0,d.sw(),d.sh());if(sink){put(t.nrmPx_.data(),t.nrmPx_.size());t.updateDetailTextures(dev,in.sub[0],in.sub[1],in.sub[2],in.sub[3]);}break;
  case 13:{int lv=1;while((1<<lv)<=32*in.k/4)++lv;t.lodLevels_=lv;c.lods.resize(lv);if(sink)for(int l=0;l<lv;++l)t.buildDetailLod(dev,g,c,l);else t.buildDetailLod(dev,g,c,1);break;}
  case 14:{t.hasFileDetail_=true;t.fileDetail_=d;auto e=d;for(size_t i=0;i<e.hgt.size();i+=97)e.hgt[i]+=float(i%3)*.1f;t.fileSplat_=mix;t.dirtyI0_=t.dirtyJ0_=1<<30;t.dirtyI1_=t.dirtyJ1_=-1;t.setDetail(&e,mix.empty()?nullptr:&mix);int a[4]={t.dirtyI0_,t.dirtyJ0_,t.dirtyI1_,t.dirtyJ1_};put(a,16);break;}
 }}
 LegacyWaterLayout lay;
 void prepare(int o){maxSide=in.smooth&&in.tex<1?int(in.tex*4000)+5:4096;if(o>=10||(o==5&&in.smooth)||(o==4&&in.smooth)||o==6){fine();if(o==4)t.detailOn_=true;}if(o==1||o==12||o==2||o==3){auto*s=sink;sink=nullptr;t.updateCellTextures(dev,g,in.flat);sink=s;}if(o==6){auto*s=sink;sink=nullptr;op(5);sink=s;}if(o==12&&in.ownMix){t.fileSplat_.resize(d.hgt.size()*4);for(size_t i=0;i<t.fileSplat_.size();++i)t.fileSplat_[i]=uint8_t(i*31);}if(o==14&&in.ownMix)mix.assign(d.hgt.size()*4,7);}
};
static std::string run(const In&i,int o){auto&a=*new All(i);std::string s;sink=nullptr;a.prepare(o);sink=&s;a.op(o);sink=nullptr;return s;}
static const All*kept;static int keptOp=-1;static const In*keptIn;static All*cur;
static void timed(const In&i,int o,int n){if(!cur||keptOp!=o||keptIn!=&i){cur=new All(i);keptOp=o;keptIn=&i;sink=nullptr;cur->prepare(o);}for(int k=0;k<n;++k)cur->op(o);}
}
const TSide SIDE{nemi::game::run,nemi::game::timed};
