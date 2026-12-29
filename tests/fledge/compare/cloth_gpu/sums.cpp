#include "old.h"
int main(){auto d=trial::dice(500);for(int i=0;i<60;i++)trial::play(d,nullptr);printf("SUM_CLOTH %llu\n",(unsigned long long)d.sum);d=trial::dice(501);for(int i=0;i<30;i++)trial::press(d,nullptr);printf("SUM_PRESS %llu\n",(unsigned long long)d.sum);}
