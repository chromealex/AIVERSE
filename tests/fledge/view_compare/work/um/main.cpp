#include "iface.h"
#include <cstdio>
#include <cstdlib>
#include <sstream>
int main(int a,char**v){int f=atoi(v[1]),t=atoi(v[2]),bad=0;for(int i=f;i<t;++i){std::string x=oldS(i,200),y=newS(i,200);if(x!=y&&bad++<4){std::istringstream p(x),q(y);std::string l,m;int k=0;while(std::getline(p,l)&&std::getline(q,m)){if(l!=m){printf("%d frame %d\n- %s\n+ %s\n",i,k,l.c_str(),m.c_str());break;}++k;}}}if(t>f)printf("%d objects, %d differ\n",t-f,bad);
 if(a>3){const char*n[]={"no clips","walks","walks, events"};for(int k=0;k<3;++k){double x=oldT(k),y=newT(k);printf("%-14s %8.3f %8.3f %.2f\n",n[k],x,y,y/x);}}}
