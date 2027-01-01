#include "engine/animation/capture/GpuCapture.h"
#include "engine/animation/capture/GpuPoseImage.h"
#include "dev2.h"
using namespace nemi::animation::capture;struct Dice{uint64_t s;};int pick(Dice&d,int m){uint64_t x=d.s;x^=x<<13;x^=x>>7;x^=x<<17;d.s=x;return int((x>>20)%uint64_t(m));}float part(Dice&d){return float(pick(d,4097))/4096.f;}
int main(){for(int k=0;k<300;k++){Dev d;prep(d,k);Dice r{88172645463325252ull+uint64_t(100+k)*7919};GpuCapture m;GpuPoseImage p;add(uint64_t(m.initialize(d)));add(uint64_t(p.initialize(d)));
 std::vector<gfx::BufferHandle>b;for(int i=0;i<7;i++){gfx::BufferDesc e;e.type=gfx::BufferType::Storage;e.size=64;e.label="b";b.push_back(d.createBuffer(e));}
 for(int i=0;i<40;i++){if(i%7==0)d.beginFrame(4,4);int w=pick(r,11);const int F[]={0,1,300,170000,5000000};int n=F[pick(r,5)];const int N[]={0,40,256,257};int nodes=N[pick(r,4)];float one=part(r);float two=part(r)-0.125f;auto b2=b[pick(r,9)==0?0:2];
  PoseSolveSettings s;s.rootMotion=RootMotion(i%3);s.minConfidence=one;TensorSpec t{192+nodes,n==0?0:256,{one,2,3},{4,5,two},i%2==0};ContactSettings c;c.minConfidence=one;c.ankleHeight=two;bool ok=false;
  if(w==0)ok=m.loess(d,b[0],b[1],b2,n,two,one);else if(w==1)ok=m.normalizeBones(d,b[0],b[1],b2,n,one);else if(w==2)ok=m.frameScale(d,b[0],b[1],b2,n,one,two);else if(w==3)ok=m.solvePoses(d,b[0],b[1],b2,b[3],b[4],b[5],n,nodes,two,{1,one,3},s);
  else if(w==4)ok=m.solveFingers(d,b[0],b[1],b2,b[3],n,nodes,one);else if(w==5)ok=m.faceChannels(d,b[0],b2,n,{one,two,3,4,5});else if(w==6)ok=m.smoothFace(d,b[0],b[1],b2,n,two);else if(w==7)ok=m.lockFeet(d,b[0],b2,n,c);
  else if(w==8)ok=p.cropToTensor(d,b[0],b2,n,100,90,{one,2,two,4},t);else if(w==9)ok=p.decodeHeatmaps(d,b[0],b2,n,64,nodes,t);else ok=p.decodeSimcc(d,b[0],b[1],b2,n,nodes,9,two);
  add(uint64_t(ok));if(i%7==5)d.endFrame();}
 printf("%d %u\n",k,digest);}}
