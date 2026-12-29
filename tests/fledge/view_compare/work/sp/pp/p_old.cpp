#include "api.h"
#include "engine/spine/SpineSkeleton.h"
#include <chrono>
using namespace nemi::spine;

#include <cstdio>
void partsOld(const std::string&j,const std::string&a){ auto at=std::make_shared<Atlas>(parseAtlas(a)); auto dd=parseSkeleton(j,at,1); Skeleton sk(dd); AnimationState st(dd); DrawList l; st.setAnimation(0,dd->animations[0].name,true); double t[4]={1e18,1e18,1e18,1e18}; for(int r=0;r<15;r++){double s[4]={}; for(int i=0;i<1000;i++){auto c=[]{return std::chrono::steady_clock::now();}; auto t0=c(); st.update(1/60.f); auto t1=c(); st.apply(sk); auto t2=c(); sk.updateWorldTransform(); auto t3=c(); sk.buildDrawList(l); auto t4=c(); auto d=[](auto x,auto y){return std::chrono::duration<double,std::nano>(y-x).count();}; s[0]+=d(t0,t1);s[1]+=d(t1,t2);s[2]+=d(t2,t3);s[3]+=d(t3,t4);} for(int k=0;k<4;k++)t[k]=std::min(t[k],s[k]/1000);} printf("Old update %.0f apply %.0f world %.0f draw %.0f\n",t[0],t[1],t[2],t[3]);}
