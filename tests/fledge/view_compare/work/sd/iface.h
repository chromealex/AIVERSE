#pragma once
#include <vector>
#include <string>
#include <string_view>
#include <cstdint>
struct Vol{float o[3];float spacing;uint32_t n;std::vector<float> s;};
struct Cl{uint32_t n,f;std::vector<uint8_t> d;};
struct Side{
 bool(*valid)(const Vol&);bool(*sample)(const Vol&,const float*,float*);void(*walls)(const Vol&,const float*,uint32_t,std::vector<uint8_t>&);
 bool(*enc)(const Vol&,std::string&);bool(*dec)(std::string_view,Vol&,std::string&);std::string(*json)(const Vol&);
 bool(*cenc)(const Cl&,std::string&);bool(*cdec)(std::string_view,Cl&,std::string&);
 bool(*bricks)(const Cl&,std::vector<uint32_t>&,std::vector<uint8_t>&,std::vector<uint8_t>&);
};
extern Side oldSide,newSide;
