#pragma once
#include <string>
struct TSide{std::string(*spec)(const std::string&,float,int);std::string(*choice)(const std::string&);std::string(*colour)(const std::string&,const float*);void(*timed)(int,int,const std::string&);};
extern const TSide oldSide,newSide;
