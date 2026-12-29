#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <cstring>
using B=std::vector<uint8_t>;
struct C{std::vector<float> slots,lives;uint64_t frame;uint32_t seed,ord;bool seeded;std::vector<uint32_t> free,alive;std::vector<uint64_t> tokens;float birth[8];bool host,complete,owned;};
struct Side{bool(*owned)(const C&);bool(*enc)(const C&,uint64_t,size_t,B&);bool(*val)(const B&);bool(*rng)(const B&,uint32_t*);bool(*renc)(const C&,const std::string&,B&);bool(*rdec)(const B&,const std::string&,C&);bool(*tenc)(const B&,uint32_t,uint32_t,B&);bool(*tdec)(const B&,uint32_t&,uint32_t&,B&);bool(*insp)(const B&,std::vector<double>&,std::string*,B&,int);};
extern Side oldSide,newSide;
