#pragma once
#include "engine/render/VirtualShadowLocalRaster.h"
#include <vector>
#include <cstdint>
struct Host { virtual void say(int64_t)=0; virtual bool draw(int64_t,bool)=0; virtual void rest(int)=0; virtual bool reserve(int64_t)=0; virtual void back(int64_t,int64_t)=0; };
using Reals=std::vector<double>;
void sceneNew(void*,Reals& setup,Reals& frames,Reals& balls,Host&);
void sunsNew(void*,Reals& setup,Reals& frames,Host&);
void lampsNew(void*,Reals& frames,std::vector<int64_t>& names,std::vector<nemi::render::LocalShadowProjection>& views,Host&);
