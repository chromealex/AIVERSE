#include "old.h"
#include "tests/fledge/recorder.h"
#include "run.h"
int main(int c,char**v){int one=c>1?atoi(v[1]):-1,N=c>2?atoi(v[2]):400;for(int k=0;k<N;k++){if(one>=0&&k!=one)continue;Dev d;prep(d,k);auto r=trial::dice(500+k);
#if !NEMI_NUMERIC_FLOAT
 if(k%4==3)trial::device(r,d);else
#endif
 if(k%4==0)trial::files(r);else if(k%4==1)trial::play(r);else if(k%4==2)trial::town(r);
 printf("%d %llu %u\n",k,(unsigned long long)r.sum,digest);}}
