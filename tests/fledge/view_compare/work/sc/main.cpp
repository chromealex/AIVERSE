#include <algorithm>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <unistd.h>
void run_old(unsigned,std::string&);void run_new(unsigned,std::string&);void run_old_time(double*);void run_new_time(double*);
long rss(){std::ifstream f("/proc/self/statm");long a,b;f>>a>>b;return b*4;}
int main(int c,char** v){unsigned a=atoi(v[1]),n=atoi(v[2]);
 if(n==0){double o[3],w[3],bo[3]={1e9,1e9,1e9},bw[3]={1e9,1e9,1e9};for(int k=0;k<7;++k){run_old_time(o);run_new_time(w);for(int i=0;i<3;++i){bo[i]=std::min(bo[i],o[i]);bw[i]=std::min(bw[i],w[i]);}if(k%3==0||1)printf("rss %ld\n",rss());}for(int i=0;i<3;++i)printf("%d old %.0f new %.0f\n",i,bo[i],bw[i]);return 0;}
 long lines=0;int bad=0;for(unsigned s=a;s<a+n;++s){std::string x,y;run_old(s,x);run_new(s,y);for(char q:x)lines+=q=='\n';if(x!=y&&bad++<3){size_t i=0;while(x[i]==y[i])++i;size_t b=x.rfind('\n',i);b=b==std::string::npos?0:b;printf("seed %u at %zu\nold %s\nnew %s\n",s,i,x.substr(b,300).c_str(),y.substr(b,300).c_str());}}
 printf("%u seeds %ld lines %d bad rss %ld\n",n,lines,bad,rss());}
