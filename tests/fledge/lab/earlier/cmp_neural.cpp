#include <cstdio>
#include <vector>
#include <random>
#include <chrono>
#include <map>
#include "old/neural/NeuralOps.h"
#include "engine/fledge/Neural.h"
using namespace nemi::oldneural; namespace nw = nemi::fledge::neural;
using Clock=std::chrono::steady_clock;
std::mt19937 rng; int R(int a,int b){return a+int(rng()%uint32_t(b-a+1));}
long checks=0,bad=0; double tOld[24],tNew[24],tEl[24];
template<class T> struct Mem{std::vector<T> w,a;};
constexpr int NW=1<<16, NA=1<<17, OUTAT=1<<16;
template<class T> void fill(std::vector<T>&v,int mode){for(auto&x:v){ if(mode==0)x=T(R(-8,8)); else if(mode==1)x=T(R(-4000,4000)/1000.0); else x=T(R(-1,1));}}
template<class T> void strides(StepParams&p,int at,int rank,bool broadcast){int s=1;for(int d=rank-1;d>=0;--d){ if(broadcast&&R(0,3)==0)p.i[at+d]=0; else {p.i[at+d]=s; s*=p.i[8+d];}}}
void old_run(const StepParams&p,const StepMemory<float>&m){ // as runStepCpu, one thread
  Kernel k=Kernel(p.kernel);
  if(k==Kernel::Conv&&p.i[10]==1){uint32_t N=p.i[0],M=p.i[4],OH=p.i[5],G=p.i[15],Mg=M/G,bl=(Mg+3)/4,tasks=N*OH*G*bl;
    for(size_t t=0;t<tasks;++t){uint32_t blk=t%bl,g=t/bl%G,oh=t/(bl*G)%OH,n=t/(bl*G*OH),mo0=g*Mg+blk*4;convRowBlock(p,m,n,oh,mo0,std::min<uint32_t>(4,g*Mg+Mg-mo0));}return;}
  if(k==Kernel::Conv||k==Kernel::ConvTranspose){uint32_t ow=std::max(1,p.i[6]),rows=p.count/ow;std::vector<float>acc(ow);for(size_t r=0;r<rows;++r)convRow(p,m,uint32_t(r),acc.data(),k==Kernel::ConvTranspose);return;}
  if(k==Kernel::Pointwise&&p.i[1]>0&&p.i[8+p.i[1]-1]>=8){uint32_t len=p.i[8+p.i[1]-1],runs=p.count/len;for(uint32_t r=0;r<runs;++r)pointwiseRun(p,m,r*len,len);return;}
  if(k==Kernel::MatMul&&p.i[1]>=8){uint32_t n=p.i[1],rows=p.count/n;std::vector<float>acc(n);for(uint32_t r=0;r<rows;++r)matMulRow(p,m,r,acc.data());return;}
  runStep(p,m);
}
template<class T> bool one(int kernel,bool big){
  StepParams p; p.kernel=kernel; const bool dbl=sizeof(T)==8;
  static std::vector<T> w(NW),a0(NA+NW); fill(w,R(0,2)); fill(a0,R(0,2));
  auto slotc=[&](int k){p.slot[k]=(!dbl&&R(0,1))?kSlotConst|R(0,8):R(0,8);};
  for(int k=0;k<6;++k)slotc(k);
  p.slot[6]=OUTAT+(1<<15); p.slot[7]=OUTAT;
  for(auto&f:p.f)f=R(-20,20)/10.f;
  int g=big?6:1;
  switch(kernel){
  case 1:{int rank=big?R(2,3):R(0,5);p.i[0]=R(0,49);p.i[1]=rank;int c=1;for(int d=0;d<rank;++d){p.i[8+d]=R(1,big?24:5);c*=p.i[8+d];}
    p.i[2]=(p.i[0]>=20||p.i[0]==0)?1:(p.i[0]==18||p.i[0]==19)?3:2; for(int q:{16,24,32})strides<T>(p,q,rank,true);p.count=c;break;}
  case 2:{p.i[0]=R(1,5*g);p.i[1]=R(1,20*g);p.i[2]=R(1,12*g);p.i[3]=R(0,3);int b=1;for(int d=0;d<p.i[3];++d){p.i[8+d]=R(1,3);b*=p.i[8+d];}
    p.i[4]=R(0,1);p.i[5]=R(0,1);p.i[6]=R(0,1);p.i[7]=R(0,1)?0:20;{int s=p.i[0]*p.i[2],s2=p.i[1]*p.i[2];for(int d=p.i[3]-1;d>=0;--d){if(R(0,2)){p.i[16+d]=s;}if(R(0,2))p.i[24+d]=s2;}}
    p.i[30]=R(0,1)*p.i[1];p.i[31]=R(0,1);p.count=b*p.i[0]*p.i[1];break;}
  case 3:case 4:case 17:case 5:{int G=R(0,2)?1:R(1,3);int Cg=R(1,3*g),Mg=R(1,5*(big?3:1));p.i[0]=R(1,2);p.i[1]=Cg*G;p.i[2]=R(1,6*g);p.i[3]=R(1,24*(big?2:1));p.i[4]=Mg*G;
    p.i[7]=R(1,3);p.i[8]=R(1,4);p.i[9]=R(1,2);p.i[10]=R(0,1)?1:R(1,3);p.i[11]=R(0,2);p.i[12]=R(0,3);p.i[13]=R(1,2);p.i[14]=R(1,2);p.i[15]=G;p.i[16]=R(0,1);
    if(kernel!=4){int eh=p.i[2]+2*p.i[11]-(p.i[7]-1)*p.i[13]-1,ew=p.i[3]+2*p.i[12]-(p.i[8]-1)*p.i[14]-1;if(eh<0||ew<0)return one<T>(kernel,big);p.i[5]=eh/p.i[9]+1;p.i[6]=ew/p.i[10]+1;}
    else{p.i[5]=(p.i[2]-1)*p.i[9]+(p.i[7]-1)*p.i[13]+1-p.i[11];p.i[6]=(p.i[3]-1)*p.i[10]+(p.i[8]-1)*p.i[14]+1-p.i[12];if(p.i[5]<1||p.i[6]<1)return one<T>(kernel,big);}
    p.count=p.i[0]*p.i[4]*p.i[5]*p.i[6]; if(kernel<5)p.i[17]=R(0,1)?0:20;
    if(kernel==5){p.i[0]=p.i[0]*p.i[1];p.count=p.i[0]*p.i[5]*p.i[6];p.i[15]=R(0,3);p.i[16]=R(0,3);p.i[17]=R(0,3);p.f[0]=float(R(1,3));}
    if(kernel==17){p.i[17]=R(-5,5);p.i[18]=R(-5,5);p.i[19]=R(0,1);p.i[20]=R(0,1);}
    break;}
  case 6:p.i[0]=R(0,1);p.i[1]=R(1,20*g);p.i[2]=R(1,6);p.count=p.i[2]*R(1,8);p.f[0]=1e-5f;break;
  case 7:p.i[0]=R(0,3);p.i[1]=R(1,20*g);p.i[2]=R(1,6);p.i[3]=R(0,1);p.i[4]=R(1,5);p.count=p.i[2]*p.i[1]*R(1,8);break;
  case 8:{p.i[0]=R(0,10);int r=p.i[1]=R(1,4);int c=1,q=1;for(int d=0;d<r;++d){p.i[8+d]=R(1,6*(big?3:1));p.i[16+d]=R(0,1);(p.i[16+d]?q:c)*=p.i[8+d];}p.i[2]=q;p.i[3]=R(0,1);p.count=c;break;}
  case 9:{int r=p.i[0]=R(0,4);int c=1;p.i[1]=0;p.i[2]=R(0,3);for(int d=0;d<r;++d){p.i[8+d]=R(1,5*(big?3:1));c*=p.i[8+d];}strides<T>(p,24,r,false);strides<T>(p,16,r,true);
     if(r&&R(0,1)){int d=R(0,r-1);p.i[1]+=(p.i[8+d]-1)*p.i[16+d];p.i[16+d]=-p.i[16+d];}p.count=c;break;}
  case 10:p.i[0]=R(1,9);p.i[1]=R(1,9);p.i[2]=R(1,9);p.count=p.i[1]*p.i[2]*R(1,5);break;
  case 11:{int r=p.i[0]=R(1,4);p.i[1]=R(0,3);int c=1;for(int d=0;d<r;++d){p.i[16+d]=R(1,5);p.i[24+d]=R(-1,4);p.i[8+d]=std::max(1,p.i[16+d]+p.i[24+d]+R(0,3));c*=p.i[8+d];}
     if(p.i[1]==2||p.i[1]==0||1)p.count=c;break;}
  case 12:p.i[0]=R(0,1);p.i[1]=R(0,4);p.i[2]=R(0,3);p.i[4]=R(1,12);p.i[5]=R(1,12);p.i[6]=R(1,20);p.i[7]=R(1,20);p.f[0]=float(p.i[6])/p.i[4];p.f[1]=float(p.i[7])/p.i[5];p.count=R(1,4)*p.i[6]*p.i[7];break;
  case 13:case 14:{p.i[1]=R(1,3);p.i[2]=R(1,10*g);p.i[3]=R(1,10*g);p.i[5]=R(1,2);p.i[4]=R(0,p.i[5]-1);p.i[0]=R(0,3);p.i[6]=R(0,1);p.i[7]=R(0,1);p.f[0]=float(R(0,3));p.count=p.i[1]*p.i[3];
     if(kernel==14){p.i[8]=R(0,1);p.slot[5]=OUTAT+(1<<14)+(1<<15)+100;}break;}
  case 15:p.i[0]=R(0,1);p.i[1]=R(0,1)?1:R(2,6);p.i[2]=R(1,7);p.i[3]=R(0,1);p.count=p.i[1]*p.i[2]*R(1,6);break;
  case 16:{p.i[0]=R(1,8*g);p.i[1]=R(1,8*g);p.i[2]=R(1,20);p.i[3]=R(0,2);int b=1;for(int d=0;d<p.i[3];++d){p.i[8+d]=R(1,3);b*=p.i[8+d];p.i[16+d]=R(0,1)*p.i[0]*p.i[2];p.i[24+d]=R(0,1)*p.i[1]*p.i[2];}
     p.i[4]=R(-5,5);p.i[5]=R(-5,5);p.i[6]=R(0,1);p.i[7]=R(0,1);p.count=b*p.i[0]*p.i[1];break;}
  case 18:{int r=p.i[0]=R(1,4);p.i[1]=R(0,r-1);p.i[2]=R(1,6);int c=1;for(int d=0;d<r;++d){p.i[8+d]=R(1,5);c*=p.i[8+d];}strides<T>(p,16,r,false);p.count=c;break;}
  case 19:case 20:{int r=p.i[0]=R(1,3);p.i[1]=R(1,5);p.i[2]=R(1,8);int c=1;for(int d=0;d<r;++d){p.i[8+d]=R(1,5);c*=p.i[8+d];}strides<T>(p,16,r,false);
     if(kernel==19){for(int d=0;d<r;++d)p.i[16+d]*=p.i[1];p.i[3]=c*p.i[1];p.count=p.i[1]*p.i[2]*R(1,3);}else{p.i[3]=R(0,4);p.count=c*p.i[1];}break;}
  case 21:p.i[0]=R(1,12);p.i[1]=R(1,6);p.i[2]=R(0,1);p.i[3]=R(0,1);p.count=p.i[0]*p.i[1]*R(1,5);break;
  case 22:{int r=p.i[0]=R(1,4);int c=1;for(int d=0;d<r;++d){p.i[8+d]=R(1,5);c*=p.i[8+d];}p.i[1]=c;p.i[2]=R(0,c);p.count=r*std::max(1,p.i[2]);break;}
  case 23:p.i[0]=R(0,1);p.i[1]=int(rng());p.count=R(1,500);break;
  }
  if(p.count>30000||((kernel==3||kernel==4||kernel==17||kernel==5)&&p.i[0]*p.i[1]*p.i[2]*p.i[3]>19000))return true;
  if(kernel==15||kernel==16||kernel==17){ if(dbl)return true;
    for(int k:{2,3,4})p.slot[k]=kSlotConst|uint32_t(20000+k*500); 
    for(int j=0;j<400;++j){int m=(1<<30)+int(rng()%(1u<<30)),n=R(31,45);float f;memcpy(&f,&m,4);w[21500+j]=(T)f;memcpy(&w[21500+j],&m,4);memcpy(&w[22000+j],&n,4); if(kernel==17){int b=R(-100000,100000);memcpy(&w[21000+j],&b,4);} else w[21000+j]=T(R(-5,5));}
    if(kernel==15){p.slot[1]=kSlotConst|30000;for(int j=0;j<8;++j)w[30000+j]=T(R(1,300)/7.0);p.slot[2]=kSlotConst|21000;}
    for(auto&x:a0)x=T(R(-128,127)); for(int j=0;j<20000;++j)w[j]=T(R(-128,127));
  }
  std::vector<T> a1=a0,a2=a0;
  StepMemory<T> m{w.data(),a1.data()};
  auto t0=Clock::now(); if constexpr(sizeof(T)==4)old_run(p,m); else runStep(p,m);
  auto t1=Clock::now();
  nw::Step<T> s{dbl?std::span<const T>{}:std::span<const T>(w),a2,p.slot,p.i,p.f,p.kernel,p.count};
  if constexpr(sizeof(T)==4){ uint32_t P=nw::parts(s); if(big)nw::run(s); else {uint32_t c=P?rng()%(P+1):0,d=c+(P-c)/2;nw::run(s,d,P);nw::run(s,0,c);nw::run(s,c,d);} } else nw::run(s);
  auto t2=Clock::now(); tOld[kernel]+=std::chrono::duration<double,std::milli>(t1-t0).count();tNew[kernel]+=std::chrono::duration<double,std::milli>(t2-t1).count();
  checks+=p.count;
  for(size_t j=0;j<a1.size();++j) if(memcmp(&a1[j],&a2[j],sizeof(T))&&!(a1[j]!=a1[j]&&a2[j]!=a2[j])){ if(bad++<12)printf("DIFF k%d T%zu at %zd old %.9g new %.9g count %u i:%d %d %d %d\n",kernel,sizeof(T),(long)j-OUTAT,double(a1[j]),double(a2[j]),p.count,p.i[0],p.i[1],p.i[2],p.i[3]); return false;}
  return true;
}

#include "engine/fledge/generated/nemi_fdg.h"
int main(int c,char**v){ nemi_fdg_on_error([](void*,const char*j){static int n;if(n++<5)printf("ERR %s\n",j);},0); int seed=atoi(v[1]);int n=atoi(v[2]);rng.seed(seed);
 for(int big=0;big<2;++big){ for(auto&t:tOld)t=0;for(auto&t:tNew)t=0; for(int r=0;r<(big?n/4:n);++r)for(int k=1;k<24;++k){one<float>(k,big);if(!big)one<double>(k,false);}
 if(big)for(int k=1;k<24;++k)printf("k%d old %.2f new %.2f\n",k,tOld[k],tNew[k]);}
 printf("checks %ld bad %ld\n",checks,bad);}
