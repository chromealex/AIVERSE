#pragma once
#include "engine/fx/FxEffect.h"
#include "../../lab_log.h"
#define ParticleSystem ParticleSystemLab
#define parseEffectText parseEffectTextLab
namespace nemi::fx { inline bool parseEffectText(const std::string&, const std::string&, EffectDef&, std::vector<std::string>&) { return true; } }
namespace nemi::fx {
using FileReader = std::function<bool(const std::string&, std::string&)>;
struct FxHandle { uint32_t id = 0; bool valid() const { return id != 0; } bool operator==(const FxHandle&) const = default; };
class ParticleSystem {
public:
    int effect(const std::string& name) { for (int i = 0; i < 8; ++i) if (name == lab::effects[i]) return lab::own >> i & 1 ? 100 + i : -1; return -1; }
    int define(const std::string& name, const EffectDef&) { for (int i = 0; i < 8; ++i) if (name == lab::effects[i]) return lab::lost >> i & 1 ? -1 : i; return -1; }
    FxHandle play(int id, float3 p, float3 up, float scale, float4 t) {
        lab::tag(1); lab::whole(id); for (float v : {p.x, p.y, p.z, scale, t.x, t.y, t.z, t.w}) lab::f(v); (void)up;
        return {lab::handle()};
    }
    void move(FxHandle h, float3 p) { lab::tag(2); lab::whole(h.id); for (float v : {p.x, p.y, p.z}) lab::f(v); }
    void stop(FxHandle h) { lab::tag(3); lab::whole(h.id); }
    void kill(FxHandle h) { lab::tag(4); lab::whole(h.id); }
    void setWind(float3 p) { lab::tag(5); for (float v : {p.x, p.y, p.z}) lab::f(v); }
};
}
