#include <string>
#include <cstdio>
#include <cstdlib>
double old_run(unsigned,std::string&,int);double new_run(unsigned,std::string&,int);
void old_run_mark(size_t);void new_run_mark(size_t);
int main(int c,char**v){int a=atoi(v[1]),b=atoi(v[2]),bad=0;size_t all=0;for(int s=a;s<b;++s){std::string x,y;old_run(s,x,0);new_run(s,y,0);all+=x.size();if(x!=y&&bad++<6){size_t i=0;while(i<x.size()&&i<y.size()&&x[i]==y[i])++i;printf("seed %d differs at %zu of %zu/%zu\n",s,i,x.size(),y.size());old_run_mark(i);new_run_mark(i);}}printf("%d cases, %zu bytes, %d differ\n",b-a,all,bad);
 if(c>3){const char* n[]={"frame, 200 objects","places and words of 12","on the screen"};for(int i=1;i<4;++i){double o=1e9,w=1e9;for(int k=0;k<5;++k){std::string x;o=std::min(o,old_run(4,x,i));w=std::min(w,new_run(4,x,i));}printf("%s %.2f -> %.2f us, %.2f\n",n[i-1],o,w,w/o);}}}
