#include <string>
#include <cstdio>
#include <cstdlib>
void old_run(unsigned,std::string&,double*);void new_run(unsigned,std::string&,double*);
int main(int c,char**v){int a=atoi(v[1]),b=atoi(v[2]),bad=0;size_t all=0;for(int s=a;s<b;++s){std::string x,y;old_run(s,x,nullptr);new_run(s,y,nullptr);all+=x.size();if(x!=y&&bad++<6){size_t i=0;while(i<x.size()&&i<y.size()&&x[i]==y[i])++i;printf("seed %d differs at %zu of %zu/%zu\n",s,i,x.size(),y.size());}}printf("%d cases, %zu bytes, %d differ\n",b-a,all,bad);
 if(c>3){double q[2]={0,0};for(int s=0;s<300;++s){std::string x;old_run(s,x,&q[0]);new_run(s,x,&q[1]);}printf("a sprite %.2f -> %.2f us, %.2f\n",q[0]/1800,q[1]/1800,q[1]/q[0]);}}
