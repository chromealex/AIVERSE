#include "engine/neural/NeuralPolicy.h"
#include "engine/neural/NeuralImage.h"
#include "engine/neural/OnnxReader.h"
#include <bit>
#include <cstdio>
using namespace nemi; using namespace nemi::neural;
uint64_t state_,sum;
void add(int64_t v){sum=(sum^uint64_t(v&0xffffffff))*1099511628211ull;}
int pick(int many){uint64_t x=state_;x^=x<<13;x^=x>>7;x^=x<<17;state_=x;return int((x>>20)%uint64_t(many));}
#if NEMI_NUMERIC_FLOAT
Real steps(int64_t n){return Real::fromDouble(double(n)/65536.0);}
int64_t bits(Real r){return std::bit_cast<int64_t>(r.toDouble());}
#else
Real steps(int64_t n){return Real::fromRaw(n);}
int64_t bits(Real r){return r.raw;}
#endif
NeuralPolicy some(int i){
 const char*M[]={"seek_policy","seek_policy_q","quant_policy","mlp_policy","missing","cnn_pose","recurrent"};
 NeuralPolicy p;p.model=M[pick(7)];p.period=pick(4);p.phase=pick(5);p.record=pick(2)==0;p.episode=pick(9);p.reward=steps(pick(200000)-100000);
 p.mode=pick(9)%7==0?PolicyMode::Teacher:PolicyMode::Infer;const int wide=pick(8)==0?5:2;
 for(int k=0;k<wide;k++)p.observation.push_back(steps(pick(262144)-131072));
 if(p.mode==PolicyMode::Teacher)p.action={steps(i),steps(-i)};return p;}
uint64_t lived(bool exact,int batch){
 state_=88172645463325252ull;sum=1469598103934665603ull;
 NeuralPolicyConfig c;c.deterministic=exact;c.maxBatch=batch;c.resolve=[](const std::string&s){return "tests/neural/fixtures/"+s+".onnx";};
 c.recorder=std::make_shared<NeuralDataset>();auto x=c.recorder;NeuralPolicyRuntime r(c);
 World w;
 for(int i=0;i<90;i++){Entity e=w.create();if(i%5)w.add<NeuralPolicy>(e,some(i));}
 auto owners=[&]{std::vector<Entity>v;w.each<NeuralPolicy>([&](Entity e,NeuralPolicy&){v.push_back(e);});return v;};
 for(int tick=0;tick<12;tick++){
  if(tick%3==1){auto o=owners();Entity e=o[pick(int(o.size()))];w.destroy(e);Entity f=w.create();w.add<NeuralPolicy>(f,some(tick));}
  w.each<NeuralPolicy>([&](Entity,NeuralPolicy&p){for(Real&v:p.observation)v=steps(pick(262144)-131072);});
  r.step(w,tick);r.record(w,tick);
  w.each<NeuralPolicy>([&](Entity,NeuralPolicy&p){add(p.choice);for(Real v:p.action){add(bits(v));add(bits(v)>>32);}});
 }
 add(r.stats().runs);add(r.stats().rows);add(r.stats().recorded);
 for(auto&[n,e]:r.errors())for(char ch:n+e)add(uint8_t(ch));
 for(uint8_t b:x->bytes())add(b);
 return sum;}
int main(){
#if NEMI_NUMERIC_FLOAT
 printf("- - %llu\n",(unsigned long long)lived(false,5));
#else
 printf("%llu ",(unsigned long long)lived(false,64));printf("%llu -\n",(unsigned long long)lived(true,7));
 NeuralModel m;std::string error;loadOnnxFile("tests/neural/fixtures/upscale_x2.onnx",m,error);
 for(int tile:{16,25,64}){NeuralImageFilter f;ImageFilterOptions o;o.tile=tile;o.halo=tile/8;if(!f.load(m,o,error))puts(error.c_str());
  ImageRGBA8 p{45,38,{}},q;for(int i=0;i<45*38*4;i++)p.pixels.push_back(uint8_t((i*i*7+i/180*11)%256));
  if(!f.apply(p,q,error))puts(error.c_str());uint64_t h=1469598103934665603ull;for(uint8_t b:q.pixels)h=(h^b)*1099511628211ull;printf("%llu\n",(unsigned long long)h);}
#endif
}
