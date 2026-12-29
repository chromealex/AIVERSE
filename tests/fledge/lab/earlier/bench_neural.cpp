#include <cstdio>
#include <vector>
#include <chrono>
#include "old/neural/NeuralOps.h"
#include "engine/fledge/Neural.h"
using namespace nemi::oldneural; namespace nw = nemi::fledge::neural; using Clock=std::chrono::steady_clock;
#define main main2
#undef main
void old_run(const StepParams&p,const StepMemory<float>&m){Kernel k=Kernel(p.kernel);
  if(k==Kernel::Conv&&p.i[10]==1){uint32_t N=p.i[0],M=p.i[4],OH=p.i[5],G=p.i[15],Mg=M/G,bl=(Mg+3)/4,tasks=N*OH*G*bl;for(size_t t=0;t<tasks;++t){uint32_t blk=t%bl,g=t/bl%G,oh=t/(bl*G)%OH,n=t/(bl*G*OH),mo0=g*Mg+blk*4;convRowBlock(p,m,n,oh,mo0,std::min<uint32_t>(4,g*Mg+Mg-mo0));}return;}
  if(k==Kernel::Conv||k==Kernel::ConvTranspose){uint32_t ow=std::max(1,p.i[6]),rows=p.count/ow;std::vector<float>acc(ow);for(size_t r=0;r<rows;++r)convRow(p,m,uint32_t(r),acc.data(),k==Kernel::ConvTranspose);return;}
  if(k==Kernel::Pointwise){uint32_t len=p.i[8+p.i[1]-1],runs=p.count/len;for(uint32_t r=0;r<runs;++r)pointwiseRun(p,m,r*len,len);return;}
  if(k==Kernel::MatMul&&p.i[1]>=8){uint32_t n=p.i[1],rows=p.count/n;std::vector<float>acc(n);for(uint32_t r=0;r<rows;++r)matMulRow(p,m,r,acc.data());return;} runStep(p,m);}
void go(const char*n,StepParams p){std::vector<float> w(1<<22),a(1<<22);for(size_t i=0;i<w.size();++i){w[i]=float(int(i*7919%2001)-1000)/1000;a[i]=float(int(i*104729%2001)-1000)/1000;}
 p.slot[1]=kSlotConst;p.slot[2]=kSlotConst;p.slot[7]=1<<21; double best[2]={1e9,1e9};
 for(int r=0;r<9;++r){auto t=Clock::now();old_run(p,{w.data(),a.data()});auto u=Clock::now();nw::run(nw::Step<float>{w,a,p.slot,p.i,p.f,p.kernel,p.count});auto v=Clock::now();
  best[0]=std::min(best[0],std::chrono::duration<double,std::milli>(u-t).count());best[1]=std::min(best[1],std::chrono::duration<double,std::milli>(v-u).count());}
 printf("%-22s old %8.3f new %8.3f\n",n,best[0],best[1]);}
#include "engine/fledge/generated/nemi_fdg.h"
int main(){nemi_fdg_on_error([](void*,const char*j){static int n;if(n++<5)printf("ERR %s\n",j);},0);StepParams p;p.kernel=2;p.i[0]=256;p.i[1]=256;p.i[2]=256;p.f[0]=1;p.count=65536;go("matmul 256",p);p.i[5]=1;go("matmul 256 turned",p);
 auto conv=[&](int k,int c,int m,int hw,int kk,int s,int g){StepParams q;q.kernel=k;q.i={};q.i[0]=1;q.i[1]=c;q.i[2]=q.i[3]=hw;q.i[4]=m;q.i[7]=q.i[8]=kk;q.i[9]=q.i[10]=s;q.i[11]=q.i[12]=kk/2;q.i[13]=q.i[14]=1;q.i[15]=g;q.i[16]=1;q.i[17]=20;int o=k==3?(hw-1)/s+1:hw*s;q.i[5]=q.i[6]=o;q.count=m*o*o;return q;};
 go("conv 64x64 3x3",conv(3,64,64,64,3,1,1));go("conv 1x1",conv(3,128,128,64,1,1,1));go("conv stride 2",conv(3,64,64,64,3,2,1));go("depthwise",conv(3,64,64,64,3,1,64));go("transposed",conv(4,32,32,32,3,2,1));
 StepParams q;q.kernel=1;q.i[1]=2;q.i[8]=512;q.i[9]=512;q.i[16]=512;q.i[17]=1;q.i[24]=512;q.i[25]=1;q.count=1<<18;for(int op:{1,3,4}){q.i[0]=op;q.i[2]=2;go(("pointwise "+std::to_string(op)).c_str(),q);}for(int op:{20,22,23,24}){q.i[0]=op;q.i[2]=1;go(("pointwise "+std::to_string(op)).c_str(),q);}
 StepParams l;l.kernel=13;l.i[1]=4;l.i[2]=256;l.i[3]=256;l.i[5]=1;l.i[6]=1;l.slot[0]=0;l.slot[4]=5000;l.slot[5]=9000;l.slot[6]=20000;l.slot[3]=kSlotConst;l.count=1024;go("lstm 256",l);
 StepParams c;c.kernel=9;c.i[0]=2;c.i[8]=512;c.i[9]=512;c.i[16]=1;c.i[17]=512;c.i[24]=512;c.i[25]=1;c.count=1<<18;go("transpose",c);
 StepParams d;d.kernel=6;d.i[1]=256;d.i[2]=1;d.count=1024;go("softmax rows",d);
 for(int st:{1,64}){StepParams r;r.kernel=7;r.i[1]=st==1?256:64;r.i[2]=st;r.count=1<<18;for(int m:{0,1,2,3}){r.i[0]=m;r.i[3]=m>1;r.i[4]=64;r.slot[1]=1<<20;r.slot[3]=kSlotConst;r.slot[2]=kSlotConst;go(("row apply "+std::to_string(m)+" / "+std::to_string(st)).c_str(),r);}}
 {StepParams r;r.kernel=6;r.i[0]=1;r.i[1]=256;r.i[2]=1;r.count=1024;go("mean rows",r);r.i[1]=64;r.i[2]=64;r.count=4096;go("mean columns",r);}
 for(int m:{0,1,2}){StepParams r=conv(3,64,64,64,3,2,1);r.kernel=5;r.i[0]=64;r.i[15]=m;r.i[16]=r.i[17]=1;go(("pool "+std::to_string(m)).c_str(),r);}
 for(int m:{0,2,8}){StepParams r;r.kernel=8;r.i[0]=m;r.i[1]=3;r.i[2]=64;r.i[8]=64;r.i[9]=64;r.i[10]=64;r.i[17]=1;r.count=4096;go(("reduce "+std::to_string(m)).c_str(),r);}
 {StepParams r;r.kernel=10;r.i[0]=500;r.i[1]=64;r.i[2]=512;r.slot[1]=kSlotConst;r.count=1<<18;go("gather",r);}
 {StepParams r;r.kernel=11;r.i[0]=4;r.i[8]=1;r.i[9]=32;r.i[10]=66;r.i[11]=66;r.i[16]=1;r.i[17]=32;r.i[18]=64;r.i[19]=64;r.i[26]=1;r.i[27]=1;r.count=32*66*66;go("pad",r);r.i[1]=1;go("pad mirror",r);}
 for(int m:{0,1}){StepParams r;r.kernel=12;r.i[0]=m;r.i[1]=0;r.i[4]=64;r.i[5]=64;r.i[6]=128;r.i[7]=128;r.f[0]=r.f[1]=2;r.count=16*128*128;go(("resize "+std::to_string(m)).c_str(),r);}
 {StepParams l;l.kernel=14;l.i[1]=4;l.i[2]=256;l.i[3]=256;l.i[5]=1;l.i[6]=1;l.slot[4]=5000;l.slot[5]=9000;l.slot[6]=20000;l.slot[3]=kSlotConst;l.count=1024;go("gru 256",l);}
 {StepParams r;r.kernel=15;r.i[1]=1;r.i[2]=1<<18;r.count=1<<18;r.slot[2]=kSlotConst|5;go("quantize",r);r.i[0]=1;go("dequantize",r);}
 {StepParams r;r.kernel=16;r.i[0]=128;r.i[1]=128;r.i[2]=128;r.count=128*128;r.slot[2]=r.slot[3]=r.slot[4]=kSlotConst|7;go("whole matmul",r);}
 {StepParams r=conv(17,32,32,32,3,1,1);r.i[5]=r.i[6]=32;r.count=32*32*32;r.i[17]=r.i[18]=0;r.i[16]=0;r.slot[3]=r.slot[4]=r.slot[5]=kSlotConst|7;go("whole conv",r);r.i[15]=32;go("whole depthwise",r);}
}
