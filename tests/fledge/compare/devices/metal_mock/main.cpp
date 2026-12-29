#include "mock.h"
#include <cstdio>
#include <cstdlib>
int runMetalDevice(void*,bool); int more(void*);
int main(int n,char**a){ mockLogging=n>1; int e=runMetalDevice(getenv("NOLAYER")?nullptr:mockLayer(8,8),true); if(mockLogging)for(auto&l:mockLog)puts(l.c_str()); mockReport(); mockLogging=false; fflush(stdout); int f=more(mockLayer(8,8)); mockReport(); printf("errors %d+%d, mock errors %d\n",e,f,mockErrors); return e+f+mockErrors!=0; }
