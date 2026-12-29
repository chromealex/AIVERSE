// old (oldn) against new (neural): files and plans
#include <map>
#include <cstring>
#include <algorithm>
#include <climits>
#include <cmath>
#include "engine/neural/NeuralSession.h"
#include "engine/neural/OnnxReader.h"
#include "engine/neural/NeuralRow.h"
#include "old/session/NeuralSession.h"
#include "old/session/OnnxReader.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <random>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
int*stage;
namespace N=nemi::neural; namespace O=nemi::oldn;
using Bytes=std::vector<uint8_t>;
long bad=0,checks=0; std::mt19937 rng;
int R(int a,int b){return a+int(rng()%unsigned(b-a+1));}
double now(){return std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();}
template<class T>bool eqb(const std::vector<T>&a,const std::vector<T>&b){return a.size()==b.size()&&(a.empty()||!memcmp(a.data(),b.data(),a.size()*sizeof(T)));}
template<class A,class B>void tensor(A&a,const B&b){a.name=b.name;a.type=decltype(a.type)(int(b.type));a.shape=b.shape;a.floats=b.floats;a.ints=b.ints;}
template<class A,class B>void ports(A&a,const B&b){a.resize(b.size());for(size_t i=0;i<b.size();++i){a[i].name=b[i].name;a[i].type=decltype(a[i].type)(int(b[i].type));a[i].shape=b[i].shape;a[i].dimNames=b[i].dimNames;}}
template<class A,class B>A conv(const B&b){A a;a.name=b.name;a.producer=b.producer;a.irVersion=b.irVersion;a.opset=b.opset;ports(a.inputs,b.inputs);ports(a.outputs,b.outputs);
 a.initializers.resize(b.initializers.size());for(size_t i=0;i<b.initializers.size();++i)tensor(a.initializers[i],b.initializers[i]);
 a.nodes.resize(b.nodes.size());for(size_t i=0;i<b.nodes.size();++i){auto&x=a.nodes[i];const auto&y=b.nodes[i];x.name=y.name;x.opType=y.opType;x.domain=y.domain;x.inputs=y.inputs;x.outputs=y.outputs;x.attributes.resize(y.attributes.size());
  for(size_t k=0;k<y.attributes.size();++k){auto&p=x.attributes[k];const auto&q=y.attributes[k];p.name=q.name;p.kind=decltype(p.kind)(int(q.kind));p.f=q.f;p.i=q.i;p.s=q.s;p.floats=q.floats;p.ints=q.ints;p.strings=q.strings;p.tensor.resize(q.tensor.size());for(size_t t=0;t<q.tensor.size();++t)tensor(p.tensor[t],q.tensor[t]);}}
 return a;}
bool sameF(const std::vector<float>&a,const std::vector<float>&b){if(a.size()!=b.size())return false;for(size_t i=0;i<a.size();++i)if(memcmp(&a[i],&b[i],4)&&!(a[i]!=a[i]&&b[i]!=b[i]))return false;return true;}
bool sameModel(const N::NeuralModel&a,const O::NeuralModel&b){return eqb(N::rowOf(a,true),N::rowOf(conv<N::NeuralModel>(b),true));}
#define CK(c,...) do{++checks;if(!(c)){if(++bad<=20){printf("DIFF ");printf(__VA_ARGS__);puts("");}}}while(0)
double told=0,tnew=0; long plans=0,good=0,dyn=0; std::map<std::string,int> errs;
template<class I>bool sameIo(const std::vector<N::PlanIo>&a,const I&b){if(a.size()!=b.size())return false;for(size_t i=0;i<a.size();++i)if(a[i].name!=b[i].name||a[i].shape!=b[i].shape||int(a[i].type)!=int(b[i].type)||a[i].slot!=b[i].slot)return false;return true;}
void same(const N::NeuralPlan&a,const O::NeuralPlan&b,const char*w){
 CK(a.steps.size()==b.steps.size(),"%s steps %zu %zu",w,a.steps.size(),b.steps.size());
 for(size_t i=0;i<std::min(a.steps.size(),b.steps.size());++i)if(memcmp(&a.steps[i],&b.steps[i],sizeof a.steps[i])){CK(false,"%s step %zu kernel %u %u count %u %u",w,i,a.steps[i].kernel,b.steps[i].kernel,a.steps[i].count,b.steps[i].count);
   for(int k=0;k<8;++k)if(a.steps[i].slot[k]!=b.steps[i].slot[k])printf(" slot%d %x %x",k,a.steps[i].slot[k],b.steps[i].slot[k]);for(int k=0;k<64;++k)if(a.steps[i].i[k]!=b.steps[i].i[k])printf(" i%d %d %d",k,a.steps[i].i[k],b.steps[i].i[k]);puts("");break;}else ++checks;
 for(size_t i=0;i<std::min(a.weights.size(),b.weights.size());++i)if(memcmp(&a.weights[i],&b.weights[i],4)){printf("w%zu %.9g %.9g ",i,a.weights[i],b.weights[i]);break;}CK(sameF(a.weights,b.weights),"%s weights %zu %zu",w,a.weights.size(),b.weights.size());
 CK(a.arenaSize==b.arenaSize&&a.foldedNodes==b.foldedNodes&&a.fusedActivations==b.fusedActivations&&a.multiplyAdds==b.multiplyAdds,"%s numbers %u %u, %u %u, %u %u, %lu %lu",w,a.arenaSize,b.arenaSize,a.foldedNodes,b.foldedNodes,a.fusedActivations,b.fusedActivations,a.multiplyAdds,b.multiplyAdds);
 CK(sameIo(a.inputs,b.inputs)&&sameIo(a.outputs,b.outputs),"%s io",w);
 CK(a.guards.size()==b.guards.size(),"%s guards",w);
 for(size_t i=0;i<std::min(a.guards.size(),b.guards.size());++i)CK(a.guards[i].step==b.guards[i].step&&a.guards[i].slot==b.guards[i].slot&&eqb(a.guards[i].values,b.guards[i].values),"%s guard %zu",w,i);}
void planBoth(const N::NeuralModel&n,const O::NeuralModel&o,const char*w){
 for(int v=0;v<4;++v){N::SessionOptions a;O::SessionOptions b;a.defaultDim=b.defaultDim=v==0?1:R(1,5);a.fuseActivations=b.fuseActivations=v!=1;a.deterministic=b.deterministic=v==2;a.seed=b.seed=rng();
  N::NeuralPlan p;O::NeuralPlan q;std::string e,f;bool x=false,y=false;
  *stage=1;double t0=now();bool r=N::planModel(n,a,p,e,&x);double t1=now();*stage=2;bool s=O::planModel(o,b,q,f,&y);double t2=now();tnew+=t1-t0;told+=t2-t1;++plans;good+=s;
  CK(r==s&&x==y&&e==f,"%s plan %d %d (%s) (%s)",w,r,s,e.c_str(),f.c_str());if(!s&&!y)errs[f.substr(0,60)]++;
  if(r&&s)same(p,q,w);
  if(x&&y){std::vector<std::vector<float>> in;for(auto&i:n.inputs){N::Shape sh=i.shape;for(auto&d:sh)if(d<0)d=a.defaultDim;std::vector<float>z(size_t(N::elementCount(sh)));for(float&c:z)c=N::isIntegerType(i.type)?float(R(0,4)):float(R(-3,3))*.5f;in.push_back(z);}
   e.clear();f.clear();*stage=3;t0=now();r=N::planModelFor(n,a,in,p,e);t1=now();*stage=4;s=O::planModelFor(o,b,in,q,f);t2=now();tnew+=t1-t0;told+=t2-t1;++dyn;
   CK(r==s&&e==f,"%s planFor %d %d (%s) (%s)",w,r,s,e.c_str(),f.c_str());if(r&&s)same(p,q,w);}}}
void file(const Bytes&b,const char*w,bool plan){N::NeuralModel n;O::NeuralModel o;std::string e,f;bool r=N::loadOnnx(b,n,e),s=O::loadOnnx(b,o,f);
 bool mem=f.find("vector")!=f.npos||f.find("alloc")!=f.npos;
 CK((r==s&&e==f)||(mem&&!r)||(!r&&(e.find("has a shape of")!=e.npos||(e.find("damaged")!=e.npos
||e.find("too large")!=e.npos))),"%s load %d %d (%s) (%s)",w,r,s,e.c_str(),f.c_str());if(r!=s||!r)return;{auto nan=[](auto&m){for(auto&i:m.initializers)for(float&x:i.floats)if(x!=x)x=NAN;for(auto&k:m.nodes)for(auto&a:k.attributes){if(a.f!=a.f)a.f=NAN;for(float&x:a.floats)if(x!=x)x=NAN;}};nan(n);nan(o);bool z=sameModel(n,o);if(!z){auto x=N::rowOf(n,true),y=N::rowOf(conv<N::NeuralModel>(o),true);size_t i=0;while(x[i]==y[i])++i;printf("%zu %zu at %zu: %lx %lx\n",x.size(),y.size(),i,x[i],y[i]);}CK(z,"%s model",w);}
 if(plan){auto x=N::saveOnnx(n),y=O::saveOnnx(o);CK(eqb(x,y),"%s save %zu %zu",w,x.size(),y.size());planBoth(n,o,w);}}
#include "gen_graph.inc"
int main(int c,char**v){setvbuf(stdout,0,_IOLBF,0);nemi_fdg_on_error([](void*,const char*e){static int k=0;if(++k<4)printf("FDG %.400s\n",e);},nullptr);int dummy;stage=&dummy;rng.seed(atoi(v[1]));std::vector<Bytes> files;
 for(int k=3;k<c;++k){if(std::filesystem::path(v[k]).extension()!=".onnx")continue;std::ifstream f(v[k],std::ios::binary);Bytes b((std::istreambuf_iterator<char>(f)),{});file(b,std::filesystem::path(v[k]).filename().c_str(),true);if(b.size()<200000)files.push_back(b);}
 printf("files: %ld checks %ld bad, plan %.1f ms new %.1f old\n",checks,bad,tnew,told);tnew=told=0;
 for(int i=0;i<atoi(v[2])*4;++i){auto b=files[size_t(R(0,int(files.size())-1))];for(int k=R(1,3);k--;){size_t at=rng()%b.size();if(R(0,3))b[at]=uint8_t(rng());else b.resize(at+1);}file(b,"mutated",false);}
 printf("mutated: %ld checks %ld bad\n",checks,bad);
 long*sh=(long*)mmap(0,4096,3,MAP_SHARED|MAP_ANONYMOUS,-1,0);stage=(int*)(sh+100);long crash[5]={};int total=atoi(v[2]);unsigned seed=rng();
 for(int at=0;at<total;){int pid=fork();if(!pid){for(;at<total;++at){sh[0]=at;rng.seed(seed+at);auto m=graph();char w[40];snprintf(w,40,"graph %d",at);auto o=conv<O::NeuralModel>(m);long b0=bad;planBoth(m,o,w);
   if(bad!=b0&&getenv("DUMP")){auto f=N::saveOnnx(m);std::ofstream("g"+std::to_string(at)+".onnx",std::ios::binary).write((char*)f.data(),long(f.size()));}
   sh[1]=checks;sh[2]=bad;sh[3]=plans;sh[4]=good;sh[5]=dyn;((double*)sh)[6]=tnew;((double*)sh)[7]=told;}for(auto&[e,n]:errs)printf("  %5d %s\n",n,e.c_str());fflush(stdout);_exit(0);}
  int st;waitpid(pid,&st,0);if(WIFSIGNALED(st)){++crash[*stage];if(*stage%2)printf("NEW CRASH graph %ld stage %d\n",sh[0],*stage);at=int(sh[0])+1;}else at=total;checks=sh[1];bad=sh[2];plans=sh[3];good=sh[4];dyn=sh[5];tnew=((double*)sh)[6];told=((double*)sh)[7];fflush(stdout);if(bad>20)break;}
 printf("crashes new %ld %ld old %ld %ld\n",crash[1],crash[3],crash[2],crash[4]);
 printf("graphs: %ld checks %ld bad, plans %ld good %ld dyn %ld, new %.1f old %.1f ms\n",checks,bad,plans,good,dyn,tnew,told);
return bad!=0;}
