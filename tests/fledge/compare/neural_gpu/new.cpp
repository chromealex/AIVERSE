extern "C" {
#include "lab.h"
}
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/neural.h"
#include "dev.h"
int main(){
 using namespace nemi::compute::neural;
 std::vector<nemi::compute::Kernel> ks{pointwise(),matrices(),convolution(),convolutionBack(),pool(),measureRows(),scaleRows(),reduce(),copy(),gather(),pad(),resize(),longMemory(),gated(),quantize(),matricesOfBytes(),convolutionOfBytes(),gatherEach(),gatherRows(),scatterRows(),runningSum(),placesNotZero(),noise()};
 for(int n=0;n<17;n++)for(int k=0;k<4;k++)for(int round=0;round<5;round++){
  Machine d;
  d.step=[&](const uint32_t*w,std::vector<uint32_t>&W,std::vector<uint32_t>&A){
   auto*p=const_cast<uint32_t*>(w);auto*v=W.data();
   lab_step({(float*)v,(int64_t)W.size()},{(float*)A.data(),(int64_t)A.size()},{(int*)v,(int64_t)W.size()},{(int*)p+4,8},{(int*)p+12,64},{(float*)p+76,8},p[1],p[0]);};
  prepare(d,n,k,round);
  nemi::gfx::DeviceDoor door(d);
  std::string path=std::string("tests/neural/fixtures/")+FILES[n]+".onnx";
  lab_run({path.data(),(int64_t)path.size()},k,door.door(),{[](void*c,int32_t i)->void*{return &(*(std::vector<nemi::compute::Kernel>*)c)[i];},&ks},{[](void*,int64_t v){add(uint64_t(v));},nullptr},{[](void*){},nullptr});
  if(lab_error())printf("%s\n",lab_error());
  printf("%s %d %d %u\n",FILES[n],k,round,digest);
 }}
