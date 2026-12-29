#include "tests/fledge/fbx_files.h"
#include <fstream>
int main(int c,char**a){ using namespace fbxfiles; int n=atoi(a[2]); state=strtoull(a[3],0,10)*2654435761u+1; for(int i=0;i<20;++i)next(); int w=c>4?atoi(a[4]):0, kind=c>5?atoi(a[5]):0;
 for(int i=0;i<n;++i){ fbxfiles::wrong=w; std::string s=kind&2?fbxfiles::former():fbxfiles::modern(); if(kind&1&&!s.empty())spoil(s); char p[200]; snprintf(p,200,"%s/%05d.fbx",a[1],i); std::ofstream(p,std::ios::binary)<<s; } }
