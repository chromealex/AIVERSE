#include "old.h"
#include "dev.h"
int main(int c,char**v){int one=c>1?atoi(v[1]):-1;for(int k=0;k<400;k++){if(one>=0&&k!=one)continue;Dev d;prep(d,k);auto r=trial::dice(500+k);gfx::Device*g=k%4==3?nullptr:&d;if(k%2==1&&k%4!=3)for(int i=0;i<6;i++)trial::press(r,g);else trial::play(r,g);add(d.gone);add(d.many);printf("%d %llu %u\n",k,(unsigned long long)r.sum,digest);}}
