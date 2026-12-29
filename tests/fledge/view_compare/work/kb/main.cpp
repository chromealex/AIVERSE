#include <string>
#include <cstdio>
#include <cstdlib>
std::string gFile; bool gHas; double gNow; void old_run(unsigned,std::string&); void new_run(unsigned,std::string&); double old_time(); double new_time();
int main(int c,char**v){ int a=atoi(v[1]),b=atoi(v[2]),bad=0; size_t all=0; for(int s=a;s<b;++s){ std::string x,y; old_run(s,x); new_run(s,y); all+=x.size(); if(x!=y&&bad++<3){ size_t i=0; while(i<x.size()&&i<y.size()&&x[i]==y[i])++i; printf("seed %d at %zu\n%s\nOLD %s\nNEW %s\n",s,i,gFile.c_str(),x.substr(i>60?i-60:0,160).c_str(),y.substr(i>60?i-60:0,160).c_str()); } }
 printf("%d cases, %zu bytes, %d differ\n",b-a,all,bad); if(c>3){double o=old_time(),n=new_time();printf("press %.2f -> %.2f us, %.2f\n",o,n,n/o);} }
