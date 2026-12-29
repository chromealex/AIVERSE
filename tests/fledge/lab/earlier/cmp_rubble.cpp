#include "engine/destruction/Debris.h"
#include "engine/destruction/Load.h"
#include "engine/destruction/Split.h"
#include "old/destruction/Debris.h"
#include "old/destruction/Load.h"
#include "old/destruction/Split.h"
#include "old/destruction/Shards.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
namespace N=nemi::destruction; namespace O=nemi::olddes;
using clk=std::chrono::steady_clock; double ms(clk::time_point a){return std::chrono::duration<double,std::milli>(clk::now()-a).count();}
template<class T> std::vector<T> as(const auto& v){std::vector<T> o(v.size()); if(!v.empty())std::memcpy((void*)o.data(),v.data(),v.size()*sizeof(T)); return o;}
template<class A,class B> bool same(const A&a,const B&b){return a.size()==b.size()&&(a.empty()||!std::memcmp(a.data(),b.data(),a.size()*sizeof(a[0])));}
void need(bool ok,const char*w){ if(!ok){printf("DIFFERENT %s\n",w);exit(1);} }
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
int main(int c,char**v){ nemi_fdg_on_error([](void*,const char*j){puts(j);},nullptr); std::mt19937 r(c>1?atoi(v[1]):1); int rounds=c>2?atoi(v[2]):300; auto in=[&](int a,int b){return a+int(r()%unsigned(b-a+1));};
 double tn=0,to=0; long ticks=0,rest=0,touch=0;
 auto rubble=[&](int n,int m,int steps,int spread,bool wild){ std::vector<O::DebrisState> a(n); std::vector<O::DebrisSpin> s(n); std::vector<O::DebrisStatic> b(m);
  for(auto&x:a){ for(int k=0;k<3;k++){x.pos[k]=in(-spread,spread);x.sub[k]=in(0,255);x.vel[k]=wild?in(-4194304,4194304):in(-20000,20000);x.half[k]=wild&&!in(0,9)?in(0,1<<24):in(0,700);} if(wild&&!in(0,5))x.pos[in(0,2)]=in(0,1)?(1<<30):-(1<<30); x.pos[1]=std::abs(x.pos[1]); x.pos[3]=in(0,3)?0:in(0,7); x.sub[3]=in(0,40);}
  for(auto&x:s){ for(int k=0;k<20;k++)O::debrisRotate(x.rot,{in(-2048,2048),in(-2048,2048),in(-2048,2048),0}); for(int k=0;k<3;k++)x.spin[k]=in(0,2)?in(-2048,2048):0;}
  for(auto&x:b)for(int k=0;k<3;k++){x.centre[k]=in(-spread,spread);x.half[k]=in(0,900);}
  if(n>3&&!in(0,2)){a[1]=a[0];a[2].pos[1]=a[0].pos[1];}
  O::DebrisParams p; p.motion={in(0,400),in(-300,300),in(0,255),in(0,256)}; p.limits={in(0,3000),in(20,2000),n,m}; p.shape={in(0,2)?in(0,2048):0,0,0,0};
  N::DebrisParams q; std::memcpy(&q,&p,sizeof p); auto a2=as<N::DebrisState>(a); auto s2=as<N::DebrisSpin>(s); auto b2=as<N::DebrisStatic>(b);
  need(N::validDebrisParams(q)==O::validDebrisParams(p),"rules"); for(int i=0;i<n;i++){need(N::validDebrisState(a2[i])==O::validDebrisState(a[i]),"body");need(N::validDebrisSpin(s2[i])==O::validDebrisSpin(s[i]),"turn");}
  for(int t=0;t<steps;t++){ auto t0=clk::now(); O::debrisTickReference(a,s,b,p); to+=ms(t0); t0=clk::now(); N::debrisTickReference(a2,s2,b2,q); tn+=ms(t0); need(same(a,a2),"bodies"); need(same(s,s2),"spins"); ++ticks; }
  for(auto&x:a){rest+=x.pos[3]&1;touch+=(x.pos[3]&2)!=0;} };
 for(int k=0;k<rounds;k++)rubble(in(0,40),in(0,30),in(1,60),in(300,9000),!in(0,3));
 printf("rubble same: %ld ticks, resting %ld expired %ld\n",ticks,rest,touch);
 tn=to=0; rubble(2000,1000,20,60000,false); printf("2000 bodies 1000 boxes: old %.2f new %.2f ms a tick\n",to/20,tn/20);
 long hits=0;
 for(int k=0;k<rounds;k++){ std::vector<O::AreaChunk> a(in(0,30)); std::vector<O::AreaRequest> q(in(0,9)); bool far=!in(0,4);
  for(auto&x:a){for(int d=0;d<3;d++){x.lo[d]=far?in(-(1<<30),(1<<30)):in(-3000,3000);x.hi[d]=std::min(1<<30,x.lo[d]+in(0,900));} x.lo[3]=in(0,2)?0:in(0,1<<20); x.hi[3]=in(0,5)?1:0;}
  for(auto&x:q){for(int d=0;d<3;d++)x.centre[d]=far?in(-(1<<30),1<<30):in(-3000,3000); x.centre[3]=in(1,in(0,1)?32768:3000); x.amount[0]=in(1,1<<30);}
  auto o=O::areaDamageReference(a,q); auto n=N::areaDamageReference(as<N::AreaChunk>(a),as<N::AreaRequest>(q)); need(o==n,"hits"); for(auto h:o)hits+=h!=0; }
 long carried=0,bent=0; tn=to=0; 
 auto graph=[&](int n,double p){ O::LoadGraph g; std::vector<std::vector<uint32_t>> nb(n); int w=std::max(1,int(std::sqrt(n)));
  for(int i=0;i<n;i++)for(int j:{i+1,i+w,i+w+1,in(0,n-1)})if(j<n&&j!=i&&in(0,99)<p*100){nb[i].push_back(j);nb[j].push_back(i);}
  g.offsets.push_back(0); bool h=in(0,2),b=in(0,2); int rare=in(1,12);
  for(int i=0;i<n;i++){ g.mass.push_back(in(0,3)?in(0,3000):in(0,1<<19)); g.anchor.push_back(!in(0,rare)); if(h)g.height.push_back(in(0,1)?in(0,20):(i/w)*300+in(0,2)*100); if(b){std::array<int,6> q; for(int d=0;d<3;d++){q[d]=(d==0?i%w*500:d==1?i/w*300:0)+in(-200,200);q[d+3]=q[d]+in(0,900);} g.box.push_back(q);} auto&x=nb[i]; std::sort(x.begin(),x.end()); x.erase(std::unique(x.begin(),x.end()),x.end()); g.adjacency.insert(g.adjacency.end(),x.begin(),x.end()); g.offsets.push_back(g.adjacency.size()); }
  if(!in(0,9)&&g.adjacency.size())g.adjacency[in(0,g.adjacency.size()-1)]=in(0,n+1);
  N::LoadGraph g2{g.mass,g.anchor,g.offsets,g.adjacency,g.height,g.box}; bool ok=O::validLoadGraph(g); bool mutual=true; if(ok)for(int i=0;i<n;i++)for(uint32_t e=g.offsets[i];e<g.offsets[i+1];e++){int j=g.adjacency[e]; auto*q=&g.adjacency[0]; mutual&=std::binary_search(q+g.offsets[j],q+g.offsets[j+1],uint32_t(i));} ok=ok&&mutual; need(ok==N::validLoadGraph(g2),"graph"); if(!ok)return;
  for(bool shared:{false,true}){ auto t0=clk::now(); auto o=O::loadPathsReference(g,shared); auto be=O::bendingStress(g,o); to+=ms(t0); t0=clk::now(); auto m=N::loadPathsReference(g2,shared); auto bn=N::bendingStress(g2,m); tn+=ms(t0); if(o.level!=m.level||o.parent!=m.parent||o.load!=m.load||o.depth!=m.depth){printf("n%d sh%d h%d lv%d pa%d lo%d d%d %d\n",n,shared,h,o.level==m.level,o.parent==m.parent,o.load==m.load,o.depth,m.depth);for(int i=0;i<std::min(n,40);i++)printf("%d:a%d l%d,%d p%d,%d w%u,%u m%u\n",i,g.anchor[i],o.level[i],m.level[i],o.parent[i],m.parent[i],o.load[i],m.load[i],g.mass[i]);} need(o.level==m.level&&o.parent==m.parent&&o.load==m.load&&o.depth==m.depth,"loads"); need(be==bn,"bending"); for(auto x:be)bent+=x!=0;
   auto s=N::loadShares(g2,m); if(n<200)for(int i=0;i<n;i++)for(uint32_t e=g.offsets[i];e<g.offsets[i+1];e++){ uint32_t j=g.adjacency[e]; need(O::supports(g,o,j,i)==N::supports(g2,s,j,i),"supports"); need(O::loadShare(g,o,i,j)==N::loadShare(g2,s,i,j),"share"); carried+=s.carries[e]; } } };
 for(int k=0;k<rounds;k++)graph(in(1,70),in(3,10)*.1); printf("loads same: hits %ld carried %ld bent %ld\n",hits,carried,bent);
 tn=to=0; for(int k=0;k<6;k++)graph(4000,.9); printf("4000 chunks: old %.2f new %.2f ms\n",to/12,tn/12);
 tn=to=0; int big=0;
 for(int k=0;k<rounds;k++){ bool b=k%20==0; O::SplitInput a; a.grid=b?32:in(2,14); for(auto&w:a.weight)w=in(0,1)?256:in(1,256); std::array<int,3> f{in(0,a.grid*32-1),in(0,a.grid*32-1),in(0,a.grid*32-1)}; int many=b?32:in(2,32),rad=in(0,100); uint64_t key=uint64_t(r())<<32|r(); bool foc=in(0,1); a.sites=O::splitSites(key,a.grid,many,foc?&f:nullptr,rad); if(!in(0,9))a.sites[1]=a.sites[0]; if(!in(0,20))a.sites[0][in(0,3)]=in(-1,a.grid*32);
  auto s=N::splitSites(key,a.grid,many,foc?&f:nullptr,rad); auto e=O::splitSites(key,a.grid,many,foc?&f:nullptr,rad); need(s==e,"sites"); N::SplitInput q{a.grid,a.weight,a.sites}; bool ok=O::validSplitInput(a); need(ok==N::validSplitInput(q),"split input"); if(!ok)continue;
  auto t0=clk::now(); auto o=O::splitReference(a); double x=ms(t0); t0=clk::now(); auto n=N::splitReference(q); double y=ms(t0); if(b)to+=x,tn+=y,big++; need(o.labels==n.labels&&o.cells==n.cells&&o.contacts==n.contacts,"split"); }
 printf("split same; 32^3 samples 32 sites: old %.3f new %.3f ms\n",to/big,tn/big);
 // solids
 auto pk=[](const O::ConvexShape&s){std::vector<double> o{double(s.faces.size())};for(auto&f:s.faces){o.insert(o.end(),{double(f.loop.size()),f.interior?1.:0.,f.normal[0],f.normal[1],f.normal[2]});for(auto&p:f.loop)o.insert(o.end(),p.begin(),p.end());}return o;};
 auto u=[&](double a,double b){return a+(b-a)*double(r())/4294967295.;}; long faces=0;
 for(int k=0;k<rounds;k++){ O::ShardVec lo{u(-50,50),u(-5,5),u(-50,50)},hi{lo[0]+u(.1,4),lo[1]+u(.1,4),lo[2]+u(.1,4)}; auto b=O::boxShape(lo,hi); need(pk(b)==nemi::fledge::solidBox(lo,hi),"box"); std::vector<O::ShardVec> at; for(int i=in(2,16);i--;)at.push_back(in(0,8)||at.empty()?O::ShardVec{u(lo[0],hi[0]),u(lo[1],hi[1]),u(lo[2],hi[2])}:at[0]);
  auto cells=O::voronoiShards(b,at); std::vector<double> all; for(auto&x:cells){auto q=pk(x);all.insert(all.end(),q.begin(),q.end());faces+=x.faces.size();} need(all==nemi::fledge::solidCells(pk(b),{&at[0][0],at.size()*3}),"cells");
  for(auto&x:cells){ auto n=std::array<double,3>{u(-1,1),u(-1,1),u(-1,1)}; double d=u(-20,20); if(x.faces.size()){auto&p=x.faces[0].loop[0]; d=n[0]*p[0]+n[1]*p[1]+n[2]*p[2]+(in(0,3)?u(-.5,.5):0);} auto y=x; O::clipShape(y,n,d,k&1); auto packed=nemi::fledge::clipSolid(pk(x),n,d,k&1); need(pk(y)==packed,"clip"); need(O::shapeVolume(y)==nemi::fledge::solidVolume(packed),"volume");
   auto z=y; O::markCutFaces(z,b); need(pk(z)==nemi::fledge::markSolidCuts(packed,pk(b),1e-4),"marks"); auto m=O::shardMesh(z,.7); std::vector<float> P(m.positions.size()),Q(m.normals.size()),U(m.uvs.size()); std::vector<uint32_t> E(m.exterior.size()),I(m.interior.size()); nemi::fledge::solidMesh(pk(z),.7,P,Q,U,E,I); need(P==m.positions&&Q==m.normals&&U==m.uvs&&E==m.exterior&&I==m.interior,"mesh");
   std::vector<uint32_t> tri=m.exterior; tri.insert(tri.end(),m.interior.begin(),m.interior.end()); need(pk(O::shapeFromMesh(m.positions,tri))==nemi::fledge::solidFromMesh(m.positions,tri),"from mesh"); } }
 printf("solids same: %ld faces\n",faces); }
