#include "engine/fledge/generated/nemi_fdg.h"
#include <chrono>
#include <cstdio>
#include <string>
#include <iostream>
template<class F> static double best(int n,F f){double b=1e9;for(int k=0;k<9;++k){auto t=std::chrono::steady_clock::now();for(int i=0;i<n;++i)f();b=std::min(b,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t).count()/n);}return b;}
int main(){for(int k:{0,1,2,5})printf("table+limits %d %.1f us\n",k,best(200,[&]{nemi_fdg_volume_limits(k);}));
 std::string g;std::getline(std::cin,g,char(0));std::string bad="{\"a\":"+g+"}";float f[300];
 printf("parse only %.1f us, all %.1f\n",best(200,[&]{nemi_fdg_volume_read(false,{(char*)bad.data(),(int64_t)bad.size()},{f,279},{(uint32_t*)f,279});}),best(200,[&]{nemi_fdg_volume_read(false,{(char*)g.data(),(int64_t)g.size()},{f,279},{(uint32_t*)f,279});}));}
