#include <execinfo.h>
#include <map>
#include <vector>
#include <cstdio>
#include <algorithm>
static std::map<std::vector<void*>, std::pair<long,long>> all; static std::map<char*, std::vector<void*>> owner; static std::map<std::vector<void*>, long> lost; bool tracing=false;
extern "C" void srv_trace(long n, void* at){ if(!tracing) return; for (long o = 0; o < n; o += 8) { auto it = owner.find((char*)at + o); if (it != owner.end()) lost[it->second] += 8; } void* b[9]; int k=backtrace(b,9); std::vector<void*> v(b+2,b+k); auto& x=all[v]; x.first++; x.second+=n; for (long o = 0; o < n; o += 8) owner[(char*)at + o] = v; }
void show(int per){ for(auto&[v,x]:all){ x.second -= lost[v]; if(x.second < 100) continue; std::printf("%ld %ld",x.first,x.second); for(void*p:v) std::printf(" %p",(char*)p-1); std::puts(""); } all.clear(); }
