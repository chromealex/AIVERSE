#pragma once
#include <string>
#include <vector>
#define SIDES(N) std::string N(int,const std::vector<std::string>&);double N##T(int,const std::vector<std::string>&);std::string N##M(const std::string&,int,int);
SIDES(oldS) SIDES(newS)
