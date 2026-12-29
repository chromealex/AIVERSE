#define fluid oldfluid
#include "old/fluid/LiquaMesh.h"
#undef fluid
#include "engine/fluid/LiquaMesh.h"
#include <random>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace nemi; namespace A=nemi::oldfluid; namespace B=nemi::fluid;
int main(int c,char**v){std::mt19937 r(c>1?atoi(v[1]):1);auto f=[&](float a,float b){return a+(b-a)*float(r()%10000)/10000;};
 if(std::memcmp(&A::liquaMeshCases(),&B::liquaMeshCases(),256*44))return puts("DIFF cases"),1; int ok=0,no=0;long zero=0;
 for(int k=0;k<400;++k){A::LiquaMeshGrid g{1+r()%20,2+r()%20,2+r()%20,{f(-1,1),f(-1,1),f(-1,1)},f(.02,.2),f(.01,.9)};if(r()%20==0)g.step=NAN;if(r()%20==0)g.origin.y=INFINITY;if(r()%30==0)g.iso=0;
  std::vector<A::LiquaMeshParticle> p(r()%60);for(auto&q:p)q={{f(-1,3),f(-1,3),f(-1,3)},f(.02,.6),{f(-3,3),f(-3,3),f(-3,3)},r()%2?0:f(0,1)};if(p.size()&&r()%20==0)p[0].radius=0;if(p.size()&&r()%20==0)p[0].velocity.x=1e7;
  B::LiquaMeshGrid h{g.nx,g.ny,g.nz,g.origin,g.step,g.iso};std::span<const B::LiquaMeshParticle> P(reinterpret_cast<const B::LiquaMeshParticle*>(p.data()),p.size());A::LiquaMesh x;B::LiquaMesh y;
  bool a=A::buildLiquaMesh(g,p,x),b=B::buildLiquaMesh(h,P,y);if(a!=b)return printf("DIFF ok %d %d %d\n",k,a,b),1;if(!a){++no;continue;}++ok;
  if(x.cells!=y.cells)return printf("DIFF cells %d\n",k),1; for(size_t i=0;i<x.vertices.size();++i){auto*s=&x.vertices[i].position.x,*t=&y.vertices[i].position.x;for(int j=0;j<8;++j)if(!(s[j]==t[j]))return printf("DIFF vertex %d %zu %d %.9g %.9g\n",k,i,j,s[j],t[j]),1;}}
 printf("same %d, refused %d\n",ok,no);
 A::LiquaMeshGrid g{33,33,29,{0,0,0},.05f,.3f};B::LiquaMeshGrid h{33,33,29,{0,0,0},.05f,.3f};std::vector<A::LiquaMeshParticle>p(1000);for(auto&q:p)q={{f(.2,1.4),f(.2,.8),f(.2,1.2)},.12f,{f(-1,1),f(-1,1),f(-1,1)},.1f};A::LiquaMesh x;B::LiquaMesh y;std::span<const B::LiquaMeshParticle> P(reinterpret_cast<const B::LiquaMeshParticle*>(p.data()),p.size());
 auto T=[&](const char*w,auto F){auto t=std::chrono::steady_clock::now();for(int i=0;i<4;++i)F();printf("%s %.2f ms\n",w,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/4);};T("old",[&]{A::buildLiquaMesh(g,p,x);});T("new",[&]{B::buildLiquaMesh(h,P,y);});}
