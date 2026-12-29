#include "engine/neural/NeuralSession.h"
#include "engine/neural/OnnxReader.h"
#include "engine/compute/ComputeProfile.h"
#include "dev.h"
using namespace nemi::neural;
uint64_t rnd;
int pick(int many){uint64_t x=rnd;x^=x<<13;x^=x>>7;x^=x<<17;rnd=x;return int((x>>20)%uint64_t(many));}
void one(int64_t v){add(uint64_t(v));}
void words(const std::string&e){for(char c:e)one(uint8_t(c));}
int main(){
 for(int n=0;n<17;n++)for(int k=0;k<4;k++)for(int round=0;round<5;round++){
  Machine d;
  d.step=[&](const uint32_t*w,std::vector<uint32_t>&W,std::vector<uint32_t>&A){
   StepParams p;std::memcpy(&p,w,sizeof p);
   runStep(p,StepMemory<float>{{reinterpret_cast<const float*>(W.data()),W.size()},{reinterpret_cast<float*>(A.data()),A.size()}});};
  prepare(d,n,k,round);rnd=88172645463325252ull;
  NeuralModel m;std::string error;
  if(!loadOnnxFile(std::string("tests/neural/fixtures/")+FILES[n]+".onnx",m,error))return 1;
  nemi::compute::ComputeProfiler prof;if(k==2)prof.start(100);
  {SessionOptions o;const int other[]={1,3,8,2};o.backend=k%2?Backend::Gpu:Backend::Auto;o.defaultDim=other[k];o.fuseActivations=k!=1;o.deterministic=k==3;o.seed=k;o.maxPlans=1+k;o.device=&d;
  if(k==2)o.profiler=&prof;
  NeuralSession s;
  if(!s.create(m,o,error))words(error);
  else{
  for(int r=0;r<5;r++){
   const int most=1+pick(6);
   for(auto&i:m.inputs)for(float&x:s.input(i.name)){const int v=pick(4096);x=isIntegerType(i.type)?float(v%most):float(v-2048)/512.f;}
   const int way=pick(4);bool good=false;
   if(!s.dataDependent()&&s.onGpu()&&way==0){d.beginFrame(8,8);good=s.encodeGpu();if(!good)words(s.lastError());d.endFrame();if(good&&!s.fetchGpu()){good=false;words(s.lastError());}}
   else if(!s.dataDependent()&&way==1){good=s.runCpu();if(!good)words(s.lastError());}
   else{good=s.run();if(!good)words(s.lastError());}
   if(good)for(auto&p:m.outputs){auto*sh=s.outputShape(p.name);if(sh)for(auto q:*sh)one(q);for(float x:s.output(p.name))one(x==x?std::bit_cast<uint32_t>(x):1);}
   one(s.plansMade());
  }}
  }
  prof.endFrame(1);
  std::vector<nemi::compute::TwinFrameStats> all(prof.frames().empty()?342:prof.frames()[0].twins.size());
  for(auto&f:prof.frames())for(size_t i=0;i<all.size();i++){all[i].cpuCalls+=f.twins[i].cpuCalls;all[i].gpuCalls+=f.twins[i].gpuCalls;all[i].uploadBytes+=f.twins[i].uploadBytes;all[i].readbackBytes+=f.twins[i].readbackBytes;}
  for(auto&t:all){one(t.cpuCalls);one(t.gpuCalls);one(t.uploadBytes);one(t.readbackBytes);}
  printf("%s %d %d %u\n",FILES[n],k,round,digest);
 }}
