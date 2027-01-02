#pragma once
#include "engine/render/PhysicalSky.h"
#include "engine/render/WeatherVolumes.h"
#include "../../lab_log.h"
#define Prisma PrismaLab
namespace lab {
inline void sky(const nemi::render::PhysicalSkySettings& s) {
    for (float v : {s.metersPerUnit, s.seaLevel, s.rayleigh, s.mie, s.sunRadiance, s.cloudBase, s.cloudThickness, s.cloudScale, s.coverage, s.extinction, s.anisotropy, s.windX, s.windZ, s.haze, s.rayDistance, s.starBrightness, s.starDensity, s.twinkle, s.milkyWay, s.nightGlow, s.latitude, s.north, s.starRotation, s.moonPhase, s.moonSize, s.moonBrightness, s.moonTilt, s.planetRadius, s.atmosphereHeight, s.rayleighHeight, s.mieHeight, s.mieTint[0], s.mieTint[1], s.mieTint[2], s.groundAlbedo[0], s.groundAlbedo[1], s.groundAlbedo[2]}) f(v);
    for (bool v : {s.enabled, s.clouds, s.godRays, s.stars, s.moon}) tag(v);
}
inline void three(nemi::render::float3 p) { f(p.x); f(p.y); f(p.z); }
inline void weather(const nemi::render::WeatherView& w) {
    tag(w.enabled); d(w.seconds); f(w.flash); f(w.daylight);
    const auto& a = w.fall; d(a.fallen); for (double v : a.carried) d(v); three(a.wind); three(a.color); for (float v : {a.amount, a.snow, a.speed, a.extinction, a.grains}) f(v);
    const auto& h = w.hurricane; d(h.turned); three(h.center); for (float v : {h.eyeRadius, h.outerRadius, h.height, h.strength}) f(v); tag(h.enabled); tag(h.clockwise);
    const auto& q = w.front; d(q.rolled); three(q.center); three(q.way); three(q.color); for (float v : {q.halfWidth, q.height, q.grown, q.strength}) f(v); tag(q.enabled);
    for (const auto& u : w.funnels) { d(u.turned); three(u.foot); three(u.dust); for (float v : {u.ceiling, u.radius, u.grown, u.fire}) f(v); whole(u.id); tag(u.clockwise); tag(u.waterspout); }
    whole(w.bolts.size()); for (const auto& b : w.bolts) { whole(b.points.size()); f(b.light); for (auto& p : b.points) { three(p.position); f(p.bright); } }
}
}
namespace nemi::render {
class Prisma {
public:
    PhysicalSkySettings authored; bool hdr = false;
    const PhysicalSkySettings& physicalSky() const { return authored; }
    void setPhysicalSky(const PhysicalSkySettings& s) { lab::tag(13); lab::sky(s); }
    void setPhysicalSkyAdvection(float2 p) { lab::tag(14); lab::f(p.x); lab::f(p.y); }
    void clearPhysicalSkyAdvection() { lab::tag(15); }
    void setWeather(WeatherView v) { lab::tag(16); lab::weather(v); }
    void clearWeather() { lab::tag(17); }
    bool hdrRequested() const { return hdr; }
};
}
