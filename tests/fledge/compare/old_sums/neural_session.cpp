#include "engine/neural/NeuralSession.h"
#include "engine/neural/OnnxReader.h"
#include <cstdio>
#include <bit>
using namespace nemi::neural;
uint64_t state=88172645463325252ull,sum=1469598103934665603ull;
void add(int64_t v){sum=(sum^uint64_t(v&0xffffffff))*1099511628211ull;}
int pick(int many){uint64_t x=state;x^=x<<13;x^=x>>7;x^=x<<17;state=x;return int((x>>20)%uint64_t(many));}
void words(const std::string&e){for(char c:e)add(uint8_t(c));}
struct Spy: NeuralSession{};
int main(){
 for(const char*name:{"attention_block","cnn_pose","conv1d_vocoder","dyn_len_a","dyn_len_b","humanoid_locomotion","image_ops","legacy_fp16","mlp_policy","quant_policy","recurrent","reduce_pointwise","scatter_scan","seek_policy","seek_policy_q","stft_atan","upscale_x2"}){
  NeuralModel m;std::string error;
  if(!loadOnnxFile(std::string("tests/neural/fixtures/")+name+".onnx",m,error)){puts(error.c_str());return 1;}
  for(int k=0;k<4;k++){
   SessionOptions o;const int other[]={1,3,8,2};o.defaultDim=other[k];o.fuseActivations=k!=1;o.deterministic=k==3;o.seed=k;o.maxPlans=1+k;
   NeuralSession s;
   if(!s.create(m,o,error)){words(error);continue;}
   for(int r=0;r<5;r++){
    const int most=1+pick(6);
    for(auto&i:m.inputs){auto in=s.input(i.name);for(float&x:in){const int v=pick(4096);x=isIntegerType(i.type)?float(v%most):float(v-2048)/512.f;}}
    if(s.run()){for(auto&p:m.outputs){auto*sh=s.outputShape(p.name);if(sh)for(auto n:*sh)add(n);for(float x:s.output(p.name))add(x==x?std::bit_cast<uint32_t>(x):1);}}
    else words(s.lastError());
    add(s.plansMade());add(s.dataDependent()&&s.plansMade()?std::min<int>(s.plansMade(),o.maxPlans)-1:0);
   }
  }
  printf("%s %llu\n",name,(unsigned long long)sum);
 }
}
