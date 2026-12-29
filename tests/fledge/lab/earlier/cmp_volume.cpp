#include <cstdio>
#include <cstring>
#include <chrono>
#include <random>
#include "old/cloth/Volume.h"
#include "engine/cloth/Volume.h"
#include "engine/fledge/generated/nemi_fdg.h"
using Vec=nemi::render::float3; std::mt19937 rng; float U(float a,float b){return a+(b-a)*float(rng()%100001)/100000.f;} int R(int a,int b){return a+int(rng()%(b-a+1));}
Vec contact(Vec p,nemi::oldvol::Probe s){Vec d=p-s.center;float len=nemi::render::length(d);Vec w=len>1e-12f?Vec{d.x/len,d.y/len,d.z/len}:Vec{0,1,0};return w*std::max(0.f,s.radius-len);}
template<class L>void layer(L&l,const float*v){l.density=v[0];l.youngPa=v[1];l.viscosity=v[2];l.recovery=v[3];l.fiberRatio=v[4];l.fiber={v[5],v[6],v[7]};}
int main(int c,char**v){ nemi_fdg_on_error([](void*,const char*j){static int n;if(n++<5)printf("ERR %s\n",j);},0);rng.seed(atoi(v[1]));long checks=0,bad=0,threw=0;double t0=0,t1=0;
 for(int r=0;r<atoi(v[2]);++r){nemi::oldvol::Lattice a;nemi::cloth::Lattice b;float k[2][8];for(auto&q:k){float w[8]={U(200,2500),U(1000,100000),U(0,60),U(0,200),U(1,8),U(-1,1),U(-1,1),U(.1f,1)};if(R(0,60)==0)w[1]=-5;memcpy(q,w,32);}
  a.cells=b.cells=R(0,40)==0?3:R(0,1)?2:4;a.side=b.side=U(.04f,.2f);a.bulkPa=b.bulkPa=U(10000,1e6f);a.pinBase=b.pinBase=R(0,3)!=0;a.selfContact=b.selfContact=R(0,3)!=0;layer(a.lower,k[0]);layer(b.lower,k[0]);layer(a.upper,k[1]);layer(b.upper,k[1]);
  std::vector<nemi::oldvol::Probe> pa;std::vector<nemi::cloth::Probe> pb;float y=a.side*1.6f,rad=U(0,a.side*.6f),x=U(-.02f,.02f);for(int i=0;i<R(1,60);++i){y-=a.side*U(0,.02f);pa.push_back({{x,y,.001f},rad});pb.push_back({{x,y,.001f},rad});}
  std::vector<Vec> init;if(R(0,2)==0){int m=a.cells+1;for(int z=0;z<m;++z)for(int yy=0;yy<m;++yy)for(int xx=0;xx<m;++xx){float d=a.side/a.cells;init.push_back({d*xx-a.side*.5f+U(-1,1)*d*.3f,d*yy,d*z-a.side*.5f+U(-1,1)*d*.3f});}}
  std::string ea,eb;nemi::oldvol::VolumeRun ra;nemi::cloth::VolumeRun rb;auto s=std::chrono::steady_clock::now();
  try{ra=nemi::oldvol::simulateVolume(a,pa,contact,nullptr,init);}catch(std::exception&e){ea=e.what();}auto m=std::chrono::steady_clock::now();
  try{rb=nemi::cloth::simulateVolume(b,pb,nullptr,init);}catch(std::exception&e){eb=e.what();}auto e=std::chrono::steady_clock::now();t0+=std::chrono::duration<double,std::milli>(m-s).count();t1+=std::chrono::duration<double,std::milli>(e-m).count();
  if(ea!=eb){printf("%d '%s' '%s'\n",r,ea.c_str(),eb.c_str());++bad;continue;}if(!ea.empty()){++threw;continue;}
  auto same=[&](const void*p,const void*q,size_t n){checks+=n/4;if(memcmp(p,q,n)){++bad;}};
  if(ra.rest.size()!=rb.rest.size()||ra.tetrahedra!=rb.tetrahedra||ra.frames.size()!=rb.frames.size()){++bad;continue;}same(ra.rest.data(),rb.rest.data(),ra.rest.size()*12);
  for(size_t i=0;i<ra.frames.size();++i){auto&f=ra.frames[i];auto&g=rb.frames[i];same(f.positions.data(),g.positions.data(),f.positions.size()*12);same(&f.reactionN,&g.reactionN,24);}}
 printf("checks %ld bad %ld threw %ld old %.1f new %.1f ms\n",checks,bad,threw,t0,t1);}
