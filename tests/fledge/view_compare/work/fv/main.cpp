#include <string>
#include <cstdio>
#include <cstdlib>
void old_run(unsigned,std::string&,double*);void new_run(unsigned,std::string&,double*);
int main(int c,char**v){int a=atoi(v[1]),b=atoi(v[2]),bad=0;size_t all=0;for(int s=a;s<b;++s){std::string x,y;old_run(s,x,nullptr);new_run(s,y,nullptr);all+=x.size();if(x!=y&&bad++<6){size_t i=0;while(i<x.size()&&i<y.size()&&x[i]==y[i])++i;printf("seed %d differs at %zu of %zu/%zu\n",s,i,x.size(),y.size());}}printf("%d cases, %zu bytes, %d differ\n",b-a,all,bad);
 if(c>3){double q[4]={},r[4]={};std::string x;old_run(4,x,q);new_run(4,x,r);const char* n[]={"picture 128x128","particles","sheet 128x128","100 looks"};for(int i=0;i<4;++i)printf("%s %.1f -> %.1f us, %.2f\n",n[i],q[i],r[i],r[i]/q[i]);}}
