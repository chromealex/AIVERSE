#include <cstdio>
#include <cstdlib>
#include <string>
#include <malloc.h>
std::string oldS(unsigned,int),newS(unsigned,int);
int main(int c,char**v){int k=atoi(v[1]);for(int r=0;r<5;++r){for(int i=0;i<40;++i)(v[2][0]=='o'?oldS:newS)(k+i*4,40);auto m=mallinfo2();printf("%zu ",m.uordblks+m.hblkhd);}puts("");}
