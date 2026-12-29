#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
struct In{int n,k,ek;float radius,rough,craters,sea;uint32_t seed;bool moon;std::vector<int16_t>corners,corners2,detail,own;std::vector<uint8_t>flags;float col[32];int layer[8];int rect[24];
 std::vector<float>dirs;int face,x0,y0,size,r;int bn[3];};
struct TSide{std::string(*run)(const In&,int);void(*timed)(const In&,int,int);};
extern const TSide oldSide,newSide;
