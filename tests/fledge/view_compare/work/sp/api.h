#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
struct Op { std::string what, name; int track=0; bool loop=false; float x=0; };
struct Out { std::string error; std::vector<std::string> text; std::vector<std::pair<std::string,std::vector<uint32_t>>> steps; };
struct Bits { std::vector<uint32_t> v; void f(float x){uint32_t b;std::memcpy(&b,&x,4); if(b==0x80000000u)b=0; if(x!=x)b=0x7fc00000; v.push_back(b);} void i(int64_t x){v.push_back(uint32_t(x));} };
Out runOld(const std::string&,const std::string&,float,const std::vector<Op>&); Out runNew(const std::string&,const std::string&,float,const std::vector<Op>&);
double speedOld(const std::string&,const std::string&,int); double speedNew(const std::string&,const std::string&,int);
