#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
struct Out{std::vector<float>f;std::vector<uint32_t>i;std::string raw;std::vector<size_t>marks;};
struct SideFns{Out(*run)(int seed,int op);double(*timed)(int op,int reps);};
extern const SideFns oldSide,newSide;
