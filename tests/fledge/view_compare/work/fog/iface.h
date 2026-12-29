#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <functional>
using B=std::vector<uint8_t>;
struct TSide{std::vector<float>(*look)(const std::string&,const std::string&,double,bool,std::string&);std::vector<float>(*preset)(const std::string&);int(*step)(const B&,B&,B&,B&,float,float,int,int,int,int);void(*mesh)(int,int,const std::function<float(float,float)>&,float,std::vector<float>&,std::vector<uint32_t>&);bool(*same)(const B&,const B&);};
extern TSide oldSide,newSide;
