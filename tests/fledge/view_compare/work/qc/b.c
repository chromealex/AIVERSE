#include "quick.h"
#include <stdio.h>
#include <time.h>
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e9+t.tv_nsec;}
#define T(n,x) {double b=1e9;for(int k=0;k<15;k++){double a=now();for(int i=0;i<200000;i++){x;}double d=(now()-a)/200000;if(d<b)b=d;}printf("%s %.1f  ",n,b);}
volatile float s;
int main(){float v[8][4]={0};
T("one",s=one(i))
#define A(k) (fl_arr_f32){v[k],4}
T("six",six(A(0),A(1),A(2),A(3),A(4),A(5),1.f))
T("row4",s=row(4).ptr[1])
T("lit",s=lit(1.f).ptr[1])
puts("");}
