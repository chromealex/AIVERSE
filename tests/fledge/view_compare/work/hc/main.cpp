#include <string>
#include <cstdio>
#include <cstdlib>
void old_run(unsigned,std::string&); void new_run(unsigned,std::string&); double old_time(int,int); double new_time(int,int);
int main(int c,char**v){ int a=atoi(v[1]),b=atoi(v[2]),bad=0; size_t all=0; for(int s=a;s<b;++s){ std::string x,y; old_run(s,x); new_run(s,y); all+=x.size(); if(x!=y&&bad++<5){ size_t i=0; while(i<x.size()&&i<y.size()&&x[i]==y[i])++i; printf("seed %d differs at %zu of %zu %zu\n",s,i,x.size(),y.size()); } }
 printf("%d cases, %zu bytes, %d differ\n",b-a,all,bad); if(c>3){const char* n[]={"read","finger","frame","picture"};int k[]={500,100000,30000,500};for(int i=0;i<4;++i){double o=old_time(i,k[i]),w=new_time(i,k[i]);printf("%s %.3f -> %.3f us, %.2f\n",n[i],o,w,w/o);}} }
