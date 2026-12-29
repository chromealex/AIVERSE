#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <chrono>
#include <random>
#include <vector>
#include <algorithm>
#include <cstring>
#define D(n) extern "C"{void* n##_make(const float*,const float*,int,float);void n##_step(void*);void n##_inject(void*,const float*,float);const float* n##_cells(void*);int n##_march(void*,const float*,const float*,float*);void n##_stats(void*,double*);void n##_free(void*);}
D(old) D(new)
std::mt19937 r;float u(float a,float b){return a+(b-a)*(r()/4294967296.0f);}
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
void cfg(float* c,int n,int it){uint32_t w[2]={(uint32_t)n,(uint32_t)it};memcpy(c,w,8);float s=u(.05f,.5f);for(int i=0;i<3;++i)c[2+i]=u(-3,3);c[5]=s;for(int i=0;i<3;++i){c[6+i]=u(-10,10);c[9+i]=u(-3,3);}if(r()%4==0)c[6]=c[7]=c[8]=0;c[12]=u(0,3);c[13]=u(0,1);for(int i=14;i<18;++i)c[i]=u(0,2);c[18]=u(0,1);c[19]=u(0,20);c[20]=u(0,4);c[21]=u(0,2);c[22]=u(.5f,30);}
void src(float* s,const float* c,int n){float e=c[5]*n;for(int i=0;i<3;++i)s[i]=c[2+i]+u(0,1)*e;s[3]=u(.05f,.6f)*e;s[4]=u(0,10);s[5]=u(0,10);s[6]=u(0,10);s[7]=r()%2?u(-50,50):0;for(int i=8;i<11;++i)s[i]=u(-30,30);s[11]=r()%2?u(0,12):0;}
int main(int a,char**v){
 double worst=0,wm=0;long cells=0,diff=0,rays=0,rd=0;
 for(int k=0;k<300;++k){r.seed(k);int n=8+r()%12;float c[23];cfg(c,n,r()%13);float s[36];int m=r()%4;for(int i=0;i<m;++i)src(s+12*i,c,n);float wall=r()%2?u(-1,1):-1000;
  void*o=old_make(c,s,m,wall),*w=new_make(c,s,m,wall);if(!o||!w){if(!!o!=!!w)printf("make %d\n",k);continue;}
  float im[12];src(im,c,n);old_inject(o,im,.7f);new_inject(w,im,.7f);
  for(int t=0;t<12;++t){old_step(o);new_step(w);}
  auto*x=old_cells(o),*y=new_cells(w);for(int i=0;i<n*n*n*6;++i){++cells;double d=std::abs(x[i]-y[i]);if(!(d==0))++diff;if(!(d<=worst))worst=d;}
  double p[5],q[5];old_stats(o,p);new_stats(w,q);if(p[4]!=q[4])printf("walls\n");
  for(int j=0;j<30;++j){float ray[8];for(int i=0;i<3;++i){ray[i]=u(-6,6);ray[3+i]=u(-1,1);}if(j%5==0)ray[3]=ray[4]=0;ray[6]=u(0,20);ray[7]=1+r()%256;float mat[14];for(int i=0;i<3;++i){mat[i]=u(0,1);mat[3+i]=u(0,8);mat[11+i]=u(-1,1);}mat[6]=u(0,20);mat[7]=u(0,4);mat[8]=u(0,1);mat[9]=r()%2?u(0,1):0;mat[10]=r()%2?u(0,10):0;float A[5]{},B[5]{};int f=old_march(o,ray,mat,A),g=new_march(w,ray,mat,B);if(f!=g)printf("march %d\n",k);++rays;double d=0;for(int i=0;i<5;++i)d=std::max(d,(double)std::abs(A[i]-B[i])/(1+std::abs(A[i])));if(d>1e-5)++rd;wm=std::max(wm,d);}
  old_free(o);new_free(w);}
 printf("cells %ld differ %ld worst %g; rays %ld differ %ld worst %g\n",cells,diff,worst,rays,rd,wm);
 for(int n:{8,32,64})for(int kind=0;kind<3;++kind){r.seed(5);float c[23];cfg(c,n,12);float s[12];src(s,c,n);s[3]=.3f*c[5]*n;void*o=old_make(c,s,1,kind==1?0:-1000),*w=new_make(c,s,1,kind==1?0:-1000);if(!o||!w)continue;for(int i=0;i<5;++i)old_step(o),new_step(w);
  int reps=n==8?400:n==32?12:3;double bo=1e9,bn=1e9;float mat[14]={.5,.5,.5,4,1,.2,2,1,.5,kind==2?0.f:.8f,0,0,0,0};float A[5];float e=c[5]*n;float ray[8]={c[2]+e/2,c[3]+e/2,c[4]-1,0.01f,0.02f,1,100,128};
  for(int t=0;t<7;++t){double t0=now();for(int i=0;i<reps;++i)kind==2?(void)old_march(o,ray,mat,A):old_step(o);double t1=now();for(int i=0;i<reps;++i)kind==2?(void)new_march(w,ray,mat,A):new_step(w);double t2=now();bo=std::min(bo,(t1-t0)/reps);bn=std::min(bn,(t2-t1)/reps);}
  printf("n %d %s old %.4f ms new %.4f ms ratio %.2f\n",n,kind==0?"free":kind==1?"wall":"ray",bo*1e3,bn*1e3,bn/bo);old_free(o);new_free(w);}
}
