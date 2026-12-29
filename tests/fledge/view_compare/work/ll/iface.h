#pragma once
#include <string>
#include <vector>
using VS=std::vector<std::string>;
#define SIDES(N) std::string N(int,const VS&,unsigned);double N##T(int,const VS&,int);
SIDES(oldS) SIDES(newS)
