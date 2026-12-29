#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
struct Out{std::vector<std::vector<float>>v;std::vector<std::vector<uint32_t>>c,i;std::string raw;};
struct SideFns{Out(*run)(int seed,int op);double(*timed)(int op,int reps);};
extern const SideFns oldSide,newSide;
constexpr int kOps=20;
