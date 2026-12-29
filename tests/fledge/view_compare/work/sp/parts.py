o=open('old.cpp').read(); n=open('new.cpp').read()
h='''
#include <cstdio>
void partsX(const std::string&j,const std::string&a){ %s double t[4]={1e18,1e18,1e18,1e18}; for(int r=0;r<15;r++){double s[4]={}; for(int i=0;i<1000;i++){auto c=[]{return std::chrono::steady_clock::now();}; auto t0=c(); st.update(1/60.f); auto t1=c(); st.apply(sk); auto t2=c(); sk.updateWorldTransform(); auto t3=c(); sk.buildDrawList(l); auto t4=c(); auto d=[](auto x,auto y){return std::chrono::duration<double,std::nano>(y-x).count();}; s[0]+=d(t0,t1);s[1]+=d(t1,t2);s[2]+=d(t2,t3);s[3]+=d(t3,t4);} for(int k=0;k<4;k++)t[k]=std::min(t[k],s[k]/1000);} printf("X update %%.0f apply %%.0f world %%.0f draw %%.0f\\n",t[0],t[1],t[2],t[3]);}
'''
open('p_old.cpp','w').write(o.split('static void dump')[0]+(h%'auto at=std::make_shared<Atlas>(parseAtlas(a)); auto dd=parseSkeleton(j,at,1); Skeleton sk(dd); AnimationState st(dd); DrawList l; st.setAnimation(0,dd->animations[0].name,true);').replace('X','Old'))
open('p_new.cpp','w').write(n.split('static void dump')[0]+(h%'auto dd=readSkeleton(j,a,1); Skeleton sk(dd); AnimationState st(dd); DrawList l; st.setAnimation(0,dd->animations[0],true);').replace('X','New'))
open('p_main.cc','w').write('''#include "api.h"
#include <fstream>
#include <sstream>
#include <cstdio>
void partsOld(const std::string&,const std::string&);void partsNew(const std::string&,const std::string&);
static std::string rd(const std::string&p){std::ifstream f(p,std::ios::binary);std::stringstream s;s<<f.rdbuf();return s.str();}
int main(int c,char**v){for(int i=1;i<c;i++){std::string b=v[i];puts(v[i]);partsOld(rd(b+".json"),rd(b+".atlas"));partsNew(rd(b+".json"),rd(b+".atlas"));}}''')
