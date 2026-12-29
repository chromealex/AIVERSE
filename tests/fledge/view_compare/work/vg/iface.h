#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
struct In{int w,h;float lh;bool corners,flat,smooth;std::vector<uint8_t>flags,dig,creep,vision,paint;std::vector<int8_t>level;std::vector<int16_t>height,corner,res;std::vector<int64_t>amt;
 float col[32];int layer[8],layers;int k,k2;float bevel,wobble,noise;uint32_t seed;int lod,waterMode;float offset,flood;int sub[4];
 std::vector<int32_t>f1,f2;int fw,fh,fres,fmax;bool ffixed,ph1,ph2;float range1,range2;int sw,sh;float sx,sz,side;std::vector<float>pack,ice;bool ownMix;float tex;};
struct TSide{std::string(*run)(const In&,int);void(*timed)(const In&,int,int);};
extern const TSide oldSide,newSide;
