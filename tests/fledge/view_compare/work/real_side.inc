#include "engine/fx/ParticleSystem.h"
#include "engine/data/Json.h"
#include <chrono>
#include <fstream>
#include <sstream>
#include <cstring>
#include "sim.h"
using namespace nemi; using namespace nemi::fx; using render::float3;
bool SIDE(const char* path,int reps,Out&o,std::string&why){
 std::ifstream f(path);std::stringstream ss;ss<<f.rdbuf();EffectDef d;std::vector<std::string> er;
 try{if(!parseEffect(Json::parse(ss.str()),path,d,er)){why=er.empty()?"?":er[0];return false;}}catch(std::exception&e){why=e.what();return false;}
 for(int r=0;r<reps;++r){ParticleSystem s;s.init(nullptr);s.setQuality(FxQuality::High);s.resetDeterministicSeed(7);int id=s.define("a",d);s.setWind({1,0,0});
 double t=0;for(int i=0;i<240;++i){if(i%60==0)for(int k=0;k<8;++k)s.play(id,{float(k),0,0},{0,1,0},1,{1,1,1,1});
  auto t0=std::chrono::steady_clock::now();s.update(1/60.f);t+=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();o.count+=s.stats().particles;}
 if(r==0){std::vector<FxParticleInfo> info;s.snapshot(info);std::vector<float> row;for(auto&p:info){row.push_back(p.pos.x);row.push_back(p.pos.y);row.push_back(p.rotation);row.push_back(p.size);}o.rows.push_back(row);}
 if(r==0||t<o.seconds)o.seconds=t;}
 o.count/=reps;return true;}
