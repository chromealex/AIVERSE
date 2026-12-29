#include "sim.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
bool old_real(const char*,int,Out&,std::string&);bool new_real(const char*,int,Out&,std::string&);
int main(int c,char**v){double A=0,B=0;int reps=atoi(v[1]);for(int i=2;i<c;++i){Out a,b;std::string w,x;bool p=old_real(v[i],reps,a,w),q=new_real(v[i],reps,b,x);if(!p||!q){printf("%s: %s / %s\n",strrchr(v[i],'/'),w.c_str(),x.c_str());continue;}
 A+=a.seconds;B+=b.seconds;if(a.rows!=b.rows||a.count!=b.count)printf("DIFFERS ");printf("%-34s particles %6.0f old %6.1f new %6.1f ns, ratio %.2f\n",strrchr(v[i],'/'),a.count/240.,a.seconds*1e9/a.count,b.seconds*1e9/b.count,b.seconds/a.seconds);}
 printf("all: %.3f ms old, %.3f ms new, %.2f\n",A*1e3,B*1e3,B/A);}
