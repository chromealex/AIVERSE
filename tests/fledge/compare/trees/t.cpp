#include <cstdint>
#include <map>
PROTO
#include "engine/render/TerraWeaveArborLifeModel.h"
#include "engine/render/TerraWeaveGrownTreeModel.h"
#include "engine/render/TerraWeaveImpostorAtlas.h"
#include "engine/world/TerraWeaveArborForms.h"
#include <random>
#include <cstring>
#include <cstdio>
#include <cmath>
using namespace nemi; using namespace nemi::render; using namespace nemi::terraweave;
struct Out { std::vector<uint32_t> v; std::string s;
 void f(float x){uint32_t u;if(x==0)x=0;if(x!=x)u=0x7fc00000;else memcpy(&u,&x,4);v.push_back(u);} void i(int x){v.push_back(uint32_t(x)^0x5a5a0000u);} void t(const std::string& x){s+=x+"\n";} };
static void sf(void* e,float x){static_cast<Out*>(e)->f(x);} static void si(void* e,int32_t x){static_cast<Out*>(e)->i(x);} static void ss(void* e,fl_str x){static_cast<Out*>(e)->t(std::string(x.ptr,size_t(x.len)));}
static void three(Out& o,float3 v){o.f(v.x);o.f(v.y);o.f(v.z);}
static void part(Out& o,const Primitive& p){o.i(int(p.firstIndex));o.i(int(p.indexCount));o.i(int(p.firstVertex));o.i(int(p.vertexCount));o.i(p.material);o.i(p.lightmapUv);o.i(p.shadowBatched);three(o,p.boundsMin);three(o,p.boundsMax);}
static void look(Out& o,const Material& a){auto& b=a.subsurface;for(float x:{a.baseColor.x,a.baseColor.y,a.baseColor.z,a.baseColor.w,a.roughness,a.metallic,a.alphaCutoff,a.uvOffset.x,a.uvOffset.y,a.uvScale.x,a.uvScale.y,a.thinTransmission,b.strength,b.color.x,b.color.y,b.color.z,b.wrap,b.thickness})o.f(x);
 for(int x:{a.baseTex,a.normalTex,a.mrTex,a.occlusionTex,a.emissiveTex})o.i(x);for(bool x:{a.doubleSided,a.castShadow,a.receiveShadow,a.vertexColors,a.alpha==AlphaMode::Mask,a.alpha==AlphaMode::Opaque})o.i(x);}
static void give(Out& o,const Model& m){o.t(m.path);o.i(m.batching.independentShadowLod);o.i(m.batching.autoLod);o.i(m.batching.allowGeometryPool);o.i(m.batching.mergeRigid);
  o.i(int(m.vertices.size()));for(auto& v:m.vertices){three(o,v.pos);three(o,v.nrm);o.f(v.uv.x);o.f(v.uv.y);o.f(v.tangent.x);o.f(v.tangent.y);o.f(v.tangent.z);o.f(v.tangent.w);o.i(int(v.color));int j;memcpy(&j,v.joints,4);o.i(j);memcpy(&j,v.weights,4);o.i(j);}
  o.i(int(m.indices.size()));for(auto i:m.indices)o.i(int(i));
  for(auto& d:m.meshes){o.t(d.name);o.i(d.deformable);three(o,d.boundsMin);three(o,d.boundsMax);part(o,d.shadowBatch);for(auto& q:d.primitives)part(o,q);for(auto& b:d.materialBatches){part(o,b.primitive);for(auto i:b.parts)o.i(int(i));}for(auto& l:d.lods){o.i(l.mesh);o.f(l.maxPixels);}}
  for(int i:m.order)o.i(i);for(size_t i=0;i<m.nodes.size();++i){o.t(m.nodes[i].name);o.i(m.nodes[i].parent);o.i(m.nodes[i].mesh);for(int q=0;q<16;++q)o.f(m.bindWorld[i].m[q]);}
  three(o,m.boundsMin);three(o,m.boundsMax);for(auto& a:m.materials){o.t(a.name);look(o,a);}
  for(auto& a:m.images){o.t(a.name);o.i(a.width);o.i(a.height);o.i(a.repeat);o.i(a.preserveAlphaCoverage);o.i(a.retainAlphaVisibility);int64_t s=0;for(auto b:a.rgba)s=(s*31+b)%1000000007;o.i(int(s));}
}
static long hits[10][2],total; static std::map<std::string,long> why;
static int game(int seed,int only){
 std::mt19937 g{unsigned(seed)*7919u+13}; auto u=[&](double a,double b){return float(a+(b-a)*double(g())/4294967296.0);}; auto n=[&](int k){return int(g()%unsigned(k));};
 std::vector<double> f; auto F=[&](float x){f.push_back(x);return x;}; auto I=[&](int x){f.push_back(x);return x;};
 const int op=only?only:1+n(8); int kind=op==8?n(6):0; const bool grown=op==4||op==5||kind==4||kind==5||!n(6); const bool bad=!n(25);
 TreeProfile p; p.speciesId=uint32_t(I(n(4)?n(40):int(g()>>1)));p.minHeightCm=I(bad&&!n(4)?n(200):300+n(1500));p.maxHeightCm=I(p.minHeightCm+n(1500));p.trunkRadiusCm=I(5+n(std::max(1,p.minHeightCm/8)));p.crownStartPermille=uint32_t(I(n(700)));
 p.primaryBranches=uint32_t(I(n(op==2||op==3||kind==2||kind==3?10:26)));p.branchLengthPermille=uint32_t(I(100+n(600)));p.branchRisePermille=uint32_t(I(n(700)));p.leafRadiusCm=uint32_t(I(n(12)?20+n(150):0));p.shape=CrownShape(I(n(3)));const bool con=p.shape==CrownShape::Conifer;
 p.whorlSize=uint32_t(I(con&&n(2)?2+n(7):bad?3:0));p.roundedConiferCrown=I(con&&n(2));p.secondaryBranches=uint32_t(I(n(4)));p.branchDroopPermille=uint32_t(I(n(2)?0:n(1000)));p.roundedBroadleafCrown=I(!con&&n(2));p.tertiaryBranches=uint32_t(I(n(3)?0:n(3)));
 p.canopyHabit=CanopyHabit(I(n(3)));p.crownRoundnessPermille=uint32_t(I(n(1001)));p.terminalDroopPermille=uint32_t(I(n(2)?0:n(1000)));const int kinds=int(arborSpecies().size());p.grownForm=uint32_t(I(grown?(bad&&!n(3)?kinds+1:1+n(kinds)):0));p.crownRadiusCm=I(n(2)?0:100+n(500));
 const uint64_t s=uint64_t(I(int(g()>>1)));
 ArborMeshSettings m; const bool nat=n(2);m.radialSegments=uint32_t(I(bad&&!n(4)?2:3+n(8)));m.leafPlanes=uint32_t(I(bad&&!n(4)?3:1+n(2)));m.longitudinalSegments=uint32_t(I(1+n(8)));m.curveSegments=uint32_t(I(2+n(7)));m.sprayPairs=uint32_t(I(2+n(8)));m.leafCoveragePermille=uint32_t(I(n(3)?1000:n(1001)));
 const bool curved=op==6?n(20)!=0:n(2);const bool needles=nat&&con,broad=op==6?curved:nat&&!con;
 m.limbCurvaturePermille=uint32_t(I(curved&&n(2)?n(1001):0));m.deadwoodPermille=uint32_t(I(op!=6&&!n(4)?n(1001):0));m.sprayDroop=F(u(0,.5));m.doubleSidedLeaves=I(n(2));m.naturalConifer=I(needles);m.compactConifer=I(needles&&n(2));m.naturalBroadleaf=I(broad);m.trunkFlare=I(n(3)!=0);m.includeLeader=I(n(4)!=0);m.organicRootFlare=I(n(3)==0);m.organicBranches=I(curved);
 I(kind);GrownTreeModelSettings gs;gs.sprigPixels=I(bad&&!n(4)?60:n(3)?64:128);gs.reducedPixels=F(u(100,500));gs.minimalPixels=F(bad&&!n(3)?gs.reducedPixels:u(10,99));gs.finest=TreeLOD(I(n(3)?0:1));gs.smallBark=I(n(2));
 const auto near=[&](int k,std::vector<int32_t>* w){BranchLodSettings b;b.mesh=m;b.reducedPixels=gs.reducedPixels;b.minimalPixels=gs.minimalPixels;TreeLodSettings t;t.mesh=m;t.reducedPixels=gs.reducedPixels;t.minimalPixels=gs.minimalPixels;
  return k==1?makeArborModel(p,s,m,w):k==2?makeArborBranchLodModel(p,s,b,w):k==3?makeArborTreeLodModel(p,s,t,w):k==4?makeGrownTreeModel(p,s,gs,w):makeBareGrownTreeModel(p,s,gs,w);};
 std::vector<float> at;std::vector<ArborLifeState> st;ArborImpostorAtlasSettings as;int cast=0,bands=0;
 if(op==6){const int k=I(2+n(3));float a=0;for(int i=0;i<k;++i){at.push_back(F(a+=bad&&!n(3)?0:u(1,100)));ArborLifeState q;q.maturityPermille=uint32_t(I(n(4)?n(1001):1000));q.leafCoveragePermille=uint32_t(I(n(1001)));q.agingPermille=uint32_t(I(n(2)?0:n(1001)));q.deadwoodPermille=uint32_t(I(n(2)?0:n(1001)));q.sizePermille=uint32_t(I(n(1200)));st.push_back(q);}}
 else{as.tile.width=uint32_t(I(bad&&!n(3)?20:32+4*n(op==7?60:20)));as.tile.height=uint32_t(I(32+4*n(op==7?60:30)));as.tile.margin=uint32_t(I(bad&&!n(3)?1:2+n(6)));as.azimuthViews=uint32_t(I(bad&&!n(3)?5:n(3)?4:8));as.relief=I(n(2));cast=I(n(2));bands=I(n(3)?(bad?2:n(2)?3:n(2)?1:8):0);}
 Out o,q; try{ if(op<=5){std::vector<int32_t> w;auto x=near(op,&w);give(o,*x);for(int i:w)o.i(i);}
  if(op==6){auto x=makeArborLifeKeys(planArborLife(p,s),m,at,st);give(o,*x.model);for(auto& k:x.keys)for(auto& v:k){for(float z:{v.px,v.py,v.pz,v.u,v.v})o.f(z);int j;memcpy(&j,v.n,4);o.i(j);memcpy(&j,v.t,4);o.i(j);o.i(int(v.color));}
   std::vector<ModelVertex> b;blendArborLifeKeys(x,at[0]*.3f+at[1]*.7f,b);for(auto& v:b)for(float z:{v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.tangent.y,v.uv.x})o.f(z);}
  if(op==7)give(o,*makeArborBillboardModel(p,s,as.tile));
  if(op==8){auto a=makeArborImpostorAtlas(p,s,as);if(cast)enableArborImpostorCasters(a);if(kind)bakeArborImpostorFromModel(a,*near(kind,nullptr),as);if(bands)trimArborImpostorCards(a,bands);give(o,*a.model);o.i(a.trimBakedLayers);for(auto& v:a.viewMaterials)for(auto& l:v)look(o,l);}
  ++hits[op][0];
 }catch(const std::exception& e){o=Out{};o.t(e.what());++why[e.what()];++hits[op][1];}
 total+=long(o.v.size()); gi_trial_tree({f.data(),int64_t(f.size())},op,{sf,&q},{si,&q},{ss,&q}); int bv=0; for(int i=0;i<50;++i){const int64_t L=1000000000;auto r=[&]{return n(30)?int64_t(n(2000000))-1000000:(n(2)?L:-L)+n(3)-1;};int64_t a=r(),b=r(),c=r(),d=r();const int vs=n(20)?4<<n(3):5;const uint32_t t=n(20)?uint32_t(n(360000)):360000;int w=-1;try{w=int(selectArborImpostorAzimuth(t,a,b,c,d,uint32_t(vs)));}catch(...){}if(w!=gi_trial_view(t,a,b,c,d,vs))++bv;}
 if(bv)printf("seed %d views %d\n",seed,bv);
 if(o.v==q.v&&o.s==q.s)return bv!=0; size_t k=0;while(k<o.v.size()&&k<q.v.size()&&o.v[k]==q.v[k])++k; float x=0,y=0;if(k<o.v.size())memcpy(&x,&o.v[k],4);if(k<q.v.size())memcpy(&y,&q.v[k],4);
 printf("seed %d op %d kind %d grown %d differs at %zu of %zu/%zu: %.9g %.9g / %d %d\n old: %.300s\n new: %.300s\n",seed,op,kind,int(p.grownForm),k,o.v.size(),q.v.size(),x,y,int(o.v.size()>k?o.v[k]^0x5a5a0000u:0),int(q.v.size()>k?q.v[k]^0x5a5a0000u:0),o.s.c_str(),q.s.c_str());return 1;}
int main(int c,char** a){int bad=0;const int only=c>3?atoi(a[3]):0;for(int s=atoi(a[1]);s<atoi(a[2])&&bad<4;++s)bad+=game(s,only);printf("bad %d; numbers %ld;",bad,total);for(int i=1;i<9;++i)printf(" %ld/%ld",hits[i][0],hits[i][1]);puts("");for(auto& w:why)printf("  %ld %s\n",w.second,w.first.c_str());}
