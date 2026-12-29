#pragma once
#include <bit>
#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>
struct V { int64_t i; V(void* p):i(int64_t(p)){} V(int64_t v):i(v){} V(bool b):i(b){} V(float f):V(double(f)){} V(double d):i(std::bit_cast<int64_t>(d)){} };
inline double D(int64_t v){return std::bit_cast<double>(v);}
int64_t dispatch(void* o,const char* sel,const char* types,std::initializer_list<V> args,const char* res);
// for tests
extern std::vector<std::string> mockLog; extern bool mockLogging; extern int mockErrors;
extern int mockLatency; extern bool mockFail;
long mockAlive(); void mockReport(); void* mockLayer(int w,int h);
