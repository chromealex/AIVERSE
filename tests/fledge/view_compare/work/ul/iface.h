#pragma once
#include <string>
#include <vector>
struct In{std::string view,clips,nodes;double speed;bool structure,air,stages;};
std::string oldS(const In&); std::string newS(const In&);
double oldT(int k,const In&); double newT(int k,const In&);
