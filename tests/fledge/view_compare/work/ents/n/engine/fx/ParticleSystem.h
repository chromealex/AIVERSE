#pragma once
#include <cstdarg>
#include "engine/spatial/FloatVector.h"
#include "engine/data/Json.h"
#include <string>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstring>
namespace nemi::fx {
using render::float3; using render::float4;
struct FxHandle { uint32_t id = 0; bool valid() const { return id != 0; } bool operator==(const FxHandle&) const = default; };
extern std::string* LOG;
inline void say(const char* f, ...) { char b[600]; va_list a; va_start(a, f); vsnprintf(b, 600, f, a); va_end(a); *LOG += b; }
inline unsigned bit(float x) { unsigned u; memcpy(&u, &x, 4); return (u & 0x7fffffff) > 0x7f800000 ? 0x7fc00000 : u; }
#define V3(v) bit((v).x), bit((v).y), bit((v).z)
struct ParticleSystem {
    uint32_t next = 0;
    int effect(const std::string& n) const { say("effect %s\n", n.c_str()); return n.size() % 3 ? 1 : -1; }
    FxHandle play(const std::string& n, float3 p, float3 d = {0,1,0}, float s = 1, float4 = {}) { ++next; say("play %s %x %x %x %x %x %x %x\n", n.c_str(), V3(p), V3(d), bit(s)); return {next % 7 ? next : 0}; }
    void move(FxHandle h, float3 p, float3 d) { say("move %u %x %x %x %x %x %x\n", h.id, V3(p), V3(d)); }
    void move(FxHandle h, float3 p) { }
    void stop(FxHandle h) { say("stop %u\n", h.id); }
    void kill(FxHandle h) { say("kill %u\n", h.id); }
};
}
