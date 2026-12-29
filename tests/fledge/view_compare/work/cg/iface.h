#pragma once
#include <string>
#include <vector>
#include <cstdint>
struct CueIn{uint32_t id;int action;uint64_t key;float v[8];};
struct Edit{int what;size_t place;int kind;uint32_t source,cue;float factor;std::string name;};
struct TSide{std::string(*graph)(const std::string&,const CueIn&,bool);std::string(*edits)(const std::vector<Edit>&);std::string(*emitter)(const std::string&);std::string(*gpu)(const std::string&);std::string(*order)(const std::vector<CueIn>&,size_t);void(*timed)(int,int,const std::string&,const std::vector<CueIn>&);};
extern const TSide oldSide,newSide;
