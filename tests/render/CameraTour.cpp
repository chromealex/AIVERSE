#include "apps/renderbench/CameraTour.h"
#include <cassert>
#include <iostream>
int main(int argc,char** argv){assert(argc==2);using namespace aiverse;using namespace aiverse::bench;
CameraTour t;t.load(Json::parseFile(argv[1]));int shot;
for(size_t i=0;i<t.shots.size();++i){double start=0;for(size_t j=0;j<i;++j)start+=t.shots[j].duration;
auto a=t.sample(start,shot);assert(shot==int(i));assert(render::length(a.eye()-t.shots[i].from.eye())<.0001f);
auto b=t.sample(start+t.shots[i].duration-1e-5,shot);assert(render::length(b.eye()-t.shots[i].to.eye())<.0001f);
for(int k=0;k<1000;++k){auto c=t.sample(start+t.shots[i].duration*k/1000,shot);assert(std::isfinite(c.eye().x));assert(c.distance>0);}}
auto e=t.sample(1e6,shot);assert(shot==2);assert(render::length(e.eye()-t.shots.back().to.eye())<.0001f);
bool rejected=false;try{t.load(Json::parse("{\"shots\":[]}"));}catch(...){rejected=true;}assert(rejected);
// Two legs with different speeds must share a nonzero velocity at their join.
CameraTour continuous;
continuous.load(Json::parse(R"({"continuousMotion":true,"shots":[
 {"from":{"eye":[0,1,2],"target":[0,1,0]},"to":{"eye":[1,1,2],"target":[1,1,0]},"duration":2},
 {"from":{"eye":[1,1,2],"target":[1,1,0]},"to":{"eye":[4,1,2],"target":[4,1,0]},"duration":1},
 {"from":{"eye":[9,1,2],"target":[9,1,0]},"to":{"eye":[10,1,2],"target":[10,1,0]},"duration":1}
]})"));
assert(continuous.joinsPrevious(1) && !continuous.joinsPrevious(2));
const double step=.001;
const float x=continuous.sample(2,shot).eye().x;
const float incoming=(x-continuous.sample(2-step,shot).eye().x)/step;
const float outgoing=(continuous.sample(2+step,shot).eye().x-x)/step;
assert(incoming>.5f && std::abs(incoming-outgoing)<.012f);
assert(continuous.sample(step,shot).eye().x>.0004f);
assert(continuous.sample(3,shot).eye().x==9.f);
std::cout<<"camera tour endpoints, cuts, finite poses and invalid track PASS\n";}
