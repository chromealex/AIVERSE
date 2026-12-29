#include <cstdint>
#include <map>
PROTO
#include "engine/render/ModelMerge.h"
#include "engine/render/StaticImpostorLod.h"
#include <random>
#include <cstring>
#include <cstdio>
#include <cmath>
using namespace nemi; using namespace nemi::render;
struct Out { std::vector<uint32_t> v; std::string s;
 void f(float x){uint32_t u;if(x==0)x=0;if(x!=x)u=0x7fc00000;else memcpy(&u,&x,4);v.push_back(u);} void i(int x){v.push_back(uint32_t(x)^0x5a5a0000u);} void t(const std::string& x){s+=x+"\n";} };
static void sf(void* e,float x){static_cast<Out*>(e)->f(x);} static void si(void* e,int32_t x){static_cast<Out*>(e)->i(x);} static void ss(void* e,fl_str x){static_cast<Out*>(e)->t(std::string(x.ptr,size_t(x.len)));}
static void three(Out& o,float3 v){o.f(v.x);o.f(v.y);o.f(v.z);}
static void part(Out& o,const Primitive& p){o.i(int(p.firstIndex));o.i(int(p.indexCount));o.i(int(p.firstVertex));o.i(int(p.vertexCount));o.i(p.material);o.i(p.lightmapUv);o.i(p.shadowBatched);three(o,p.boundsMin);three(o,p.boundsMax);}
static long hits[8][3]; static std::map<std::string,long> why;
static int game(int seed){
 std::mt19937 g{unsigned(seed)*7919u+13}; auto u=[&](double a,double b){return float(a+(b-a)*double(g())/4294967296.0);}; auto n=[&](int k){return int(g()%unsigned(k));};
 std::vector<double> f; auto F=[&](float x){f.push_back(x);return x;}; auto I=[&](int x){f.push_back(x);return x;};
 auto V=[&](float s){float3 v;v.x=F(u(-s,s));v.y=F(u(-s,s));v.z=F(u(-s,s));return v;};
 Model m; m.path="trial"; const int op=1+n(5); const bool easy=n(4)!=0; const bool flat=n(12)==0; const int looks=1+n(op==1&&!easy&&!n(9)?70:5);
 const int nv=12+n(60); I(nv); for(int k=0;k<nv;++k){ModelVertex v;v.pos=V(2);if(flat){v.pos.z=0;f.back()=0;}v.nrm=V(1);v.uv.x=F(n(3)?u(0,1):0);v.uv.y=F(n(3)?u(0,1):0);if(n(op==5?40:2)){v.tangent={1,0,0,1};for(float x:{1.f,0.f,0.f,1.f})F(x);}else{v.tangent.x=F(u(-1,1));v.tangent.y=F(u(-1,1));v.tangent.z=F(u(-1,1));v.tangent.w=F(n(2)?1:-1);}
  v.color=uint32_t(I(int(g())));int j=I(int(g()));memcpy(v.joints,&j,4);j=I(int(g()));memcpy(v.weights,&j,4);m.vertices.push_back(v);}
 const int ni=3*(4+n(40)); I(ni); const bool bad=!n(60); for(int k=0;k<ni;++k)m.indices.push_back(uint32_t(I(bad&&!n(40)?nv+n(5):n(nv))));
 const int nm=I(op==4&&easy?1+n(2):1+n(4)), nn=op==4&&easy?1+n(2):1+n(7), skins=easy?0:n(3)==0; const bool lods=!n(easy?25:5), shapes=!easy&&!n(3);
 for(int k=0;k<nm;++k){MeshDef d;d.name="m"+std::to_string(k);const int np=I(n(20)?1+n(5):0);int next=3*n(ni/3);
  for(int q=0;q<np;++q){Primitive p; const int left=ni/3; int first,count; if(n(3)&&next<ni){first=next;count=3*(1+n(std::max(1,(ni-next)/3)));count=std::min(count,ni-next);}else{first=3*n(left);count=3*n((ni-first)/3+1);} next=first+count;
   p.firstIndex=uint32_t(I(first));p.indexCount=uint32_t(I(count));p.firstVertex=uint32_t(I(n(nv/2)));p.vertexCount=uint32_t(I(1+n(nv/2)));p.material=I(n(looks));
   const int nj=skins&&!n(2)?1+n(2):0;I(nj);for(int z=0;z<nj;++z)p.jointPalette.push_back(uint16_t(I(n(3))));
   const int nvv=!easy&&!n(12)?1:0;I(nvv);for(int z=0;z<nvv;++z)p.variantMaterial.push_back(I(n(looks)));
   p.lightmapUv=I(!n(6));p.morphTargets=I(shapes&&!n(3)?1+n(3):0);
   p.morphAliasMesh=-1;p.morphAliasPrimitive=-1; if(p.morphTargets&&k&&!n(4)&&!m.meshes[0].primitives.empty()){p.morphAliasMesh=0;p.morphAliasPrimitive=n(int(m.meshes[0].primitives.size()));}
   I(p.morphAliasMesh);I(p.morphAliasPrimitive); size_t md=p.morphTargets&&n(8)&&p.morphAliasMesh<0?size_t(p.morphTargets)*p.vertexCount*6:0; if(md&&!n(20))md-=1; I(int(md));for(size_t z=0;z<md;++z)p.morphDeltas.push_back(F(!n(3000)?INFINITY:u(-1,1)));
   d.primitives.push_back(p);}
  const int nl=I(lods?n(3):0);float px=80;for(int z=0;z<nl;++z){ModelLod l;l.mesh=I(n(nm));l.maxPixels=F(px*=.6f);d.lods.push_back(l);} m.meshes.push_back(d);}
 I(nn); const bool ring=!n(30); int withMesh=0; for(int k=0;k<nn;++k){Node d;d.name="n"+std::to_string(k);d.parent=I(ring?n(nn):n(3)?(k?n(k):-1):n(9)?-1:nn+3);d.mesh=I(op==4&&easy?(withMesh++?-1:0):n(5)?n(nm):-1);d.skin=I(skins&&n(2)?0:-1);d.runtimeMutable=I(!n(op==3?12:20));d.t=V(3);
   if(n(3)){float4 q{u(-1,1),u(-1,1),u(-1,1),u(-1,1)};float l=std::sqrt(q.x*q.x+q.y*q.y+q.z*q.z+q.w*q.w);d.r={F(q.x/l),F(q.y/l),F(q.z/l),F(q.w/l)};}else{F(0);F(0);F(0);F(1);} if(n(2)){d.s={F(1),F(1),F(1)};}else{d.s=V(2);if(!n(6)){d.s.x=0;f[f.size()-3]=0;}} m.nodes.push_back(d);}
 I(looks); const int ni2=n(4); for(int k=0;k<looks;++k){Material a;a.name="l"+std::to_string(k);a.shading=I(!n(8))?ShadingModel::Unlit:ShadingModel::Pbr;a.baseColor={F(u(0,1)),F(u(0,1)),F(u(0,1)),F(1)};a.metallic=F(u(0,1));a.roughness=F(u(0,1));a.emissive={F(!n(6)?.5f:0),F(0),F(0)};
   a.alpha=AlphaMode(I(n(5)?0:n(5)));a.alphaCutoff=F(.5f);a.doubleSided=I(!n(3));a.castShadow=I(n(8)!=0);a.transparent=I(!n(15));a.baseTex=I(op==4?n(ni2+2)-1:-1);a.occlusionTex=I(-1);a.uvOffset={F(op==4?u(-1,1):0),.25f};a.uvScale={F(op==4?u(-2,2):1),1};const int gr=I(!easy&&!n(20)?0:-1);if(gr>=0)a.macroParticleMix={0,1,.5f,.1f,false};m.materials.push_back(a);}
 I(skins); for(int k=0;k<skins;++k){Skin s;I(3);for(int z=0;z<3;++z)s.joints.push_back(I(n(nn)));for(int z=0;z<3;++z){mat4 b;for(int q=0;q<16;++q)b.m[q]=F(q%5==0?1:q==12+z?.3f:0);s.inverseBind.push_back(b);}m.skins.push_back(s);}
 const int clips=I(!easy&&!n(10));for(int k=0;k<clips;++k){AnimClip c;c.name="c";c.duration=1;m.clips.push_back(c);} const int vars=I(!easy&&!n(10));for(int k=0;k<vars;++k)m.variants.push_back("v");
 std::vector<uint8_t> px; I(ni2); for(int k=0;k<ni2;++k){Image a;a.name="i"+std::to_string(k);a.width=I(1+n(9));a.height=I(1+n(9));for(int z=0;z<a.width*a.height*4;++z)a.rgba.push_back(uint8_t(g()));px.insert(px.end(),a.rgba.begin(),a.rgba.end());m.images.push_back(a);}
 const float most=op==4?(n(15)?u(1,90):-1):n(8)?200.f:u(0,8); const int tile=op==4?(n(3)?n(90):n(200)):0;
 Out o,p; bool changed=false;
 try{ m.finalize(); ModelMergeOptions mo;mo.maxExtent=most;mo.keepNodes={"n1","n4"};
  try{ if(op==1){size_t r=prepareMaterialBatches(m);changed=r;o.i(int(r));} if(op==2){size_t r=prepareShadowBatches(m);changed=r;o.i(int(r));}
  if(op==3){auto r=mergeStaticPrimitives(m,mo);changed=r.merged;++why[r.reason];o.t(r.reason);o.i(int(r.primitivesBefore));o.i(int(r.primitivesAfter));o.i(int(r.shadowBatched));}
  if(op==4){std::string w;StaticImpostorSettings s;s.maxPixels=most;s.tile=tile;s.fit=ImpostorFit(tile%3);changed=appendStaticImpostorLod(m,s,&w);++why[w];o.t(changed?"good":w);}
  if(op==5){auto r=mergeStaticPrimitives(m,mo);changed=r.merged;o.t(r.reason);m.batching.mergeRigid=false;
    for(const auto& mesh:m.meshes)for(const auto& q:mesh.primitives){if(q.indexCount<3)continue;bool placed=false,own=false;for(uint32_t k=0;k<q.indexCount;++k){auto& v=m.vertices[m.indices[q.firstIndex+k]];if(v.tangent.x!=1||v.tangent.y!=0||v.tangent.z!=0||v.tangent.w!=1)own=true;placed|=v.uv.x!=0||v.uv.y!=0;}if(!own&&placed)generateTangents(m.vertices,m.indices,q.firstIndex,q.indexCount);}
    o.i(int(prepareShadowBatches(m)));o.i(int(prepareMaterialBatches(m)));} }catch(const std::exception& e){o.t(e.what());}
  o.i(int(m.vertices.size()));for(auto& v:m.vertices){three(o,v.pos);three(o,v.nrm);o.f(v.uv.x);o.f(v.uv.y);o.f(v.tangent.x);o.f(v.tangent.y);o.f(v.tangent.z);o.f(v.tangent.w);o.i(int(v.color));int j;memcpy(&j,v.joints,4);o.i(j);memcpy(&j,v.weights,4);o.i(j);}
  o.i(int(m.indices.size()));for(auto i:m.indices)o.i(int(i));
  for(auto& d:m.meshes){o.t(d.name);o.i(d.deformable);three(o,d.boundsMin);three(o,d.boundsMax);part(o,d.shadowBatch);for(auto& q:d.primitives)part(o,q);for(auto& b:d.materialBatches){part(o,b.primitive);for(auto i:b.parts)o.i(int(i));}for(auto& l:d.lods){o.i(l.mesh);o.f(l.maxPixels);}}
  for(int i:m.order)o.i(i);for(size_t i=0;i<m.nodes.size();++i){o.t(m.nodes[i].name);o.i(m.nodes[i].parent);o.i(m.nodes[i].mesh);for(int q=0;q<16;++q)o.f(m.bindWorld[i].m[q]);}
  three(o,m.boundsMin);three(o,m.boundsMax);for(auto& a:m.materials){o.t(a.name);o.i(a.baseTex);o.f(a.roughness);}
  for(auto& a:m.images){o.t(a.name);o.i(a.width);o.i(a.height);o.i(a.repeat);int64_t s=0;for(auto b:a.rgba)s=(s*31+b)%1000000007;o.i(int(s));}
 }catch(const std::exception& e){o=Out{};o.t(e.what());++why[e.what()];++hits[op][2];}
 ++hits[op][changed];
 gi_trial_model({f.data(),int64_t(f.size())},{px.data(),int64_t(px.size())},op,most,tile,{sf,&p},{si,&p},{ss,&p}); hits[0][0]+=long(o.v.size());
 if(o.v==p.v&&o.s==p.s)return 0; size_t k=0;while(k<o.v.size()&&k<p.v.size()&&o.v[k]==p.v[k])++k; float x=0,y=0;if(k<o.v.size())memcpy(&x,&o.v[k],4);if(k<p.v.size())memcpy(&y,&p.v[k],4);
 printf("seed %d op %d easy %d differs at %zu of %zu/%zu: %.9g %.9g / %d %d\n old: %s\n new: %s\n",seed,op,easy,k,o.v.size(),p.v.size(),x,y,int(o.v.size()>k?o.v[k]^0x5a5a0000u:0),int(p.v.size()>k?p.v[k]^0x5a5a0000u:0),o.s.substr(0,60).c_str(),p.s.substr(0,60).c_str());return 1;}
int main(int c,char** a){int bad=0;for(int s=atoi(a[1]);s<atoi(a[2])&&bad<4;++s)bad+=game(s);printf("bad %d; numbers %ld;",bad,hits[0][0]);for(int i=1;i<6;++i)printf(" %ld/%ld/%ld",hits[i][0],hits[i][1],hits[i][2]);puts("");if(c>3)for(auto& w:why)printf("%6ld %s\n",w.second,w.first.c_str());return bad!=0;}
