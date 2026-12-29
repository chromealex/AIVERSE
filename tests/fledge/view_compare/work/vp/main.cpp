#include <cstdio>
#include <cstdlib>
#include <string>
#include <map>
std::string oldS(unsigned,int),newS(unsigned,int);double oldT(int),newT(int);
int main(int c,char**v){if(c<3){for(int k=0;k<4;++k){double a=oldT(k),b=newT(k);printf("%d: %.2f %.2f us\n",k,a,b);}return 0;}
 int bad=0;size_t bytes=0;std::map<std::string,int>e;for(int i=atoi(v[1]);i<atoi(v[2]);++i){auto a=oldS(i,40),b=newS(i,40);bytes+=a.size();for(size_t p=0;(p=a.find("-> ",p))!=a.npos;++p){auto x=a.find('\'',p),y=a.find('\'',x+1);++e[a.substr(x,y-x)];}
  if(a!=b&&++bad<4){size_t p=0;while(p<a.size()&&a[p]==b[p])++p;size_t s=a.rfind('\n',p>1?p-1:0);s=s==a.npos?0:s;printf("seed %d\n old%s\n new%s\n",i,a.substr(s,300).c_str(),b.substr(s,300).c_str());}}
 printf("%d differ, %zu bytes\n",bad,bytes);if(c>3)for(auto&[k,n]:e)printf("%7d %s\n",n,k.c_str());}
