// PHYSIS weather from map data: the "physis.weather" object (2026-12-23).
// Shared by the runtime installer (PhysisProjectConfig.h) and the editor/MCP
// validator, so both accept exactly the same documents.
//
//   "weather": {
//     "air": "water",                 // water, methane, acid, dust, none
//     // optional, else the preset of that air (Earth, Titan, Venus, Mars):
//     "gravity": 9.81, "airDensity": 1.2, "viscosity": 18, "soundSpeed": 340,
//     "dropMillimetres": 2, "dropDensity": 1000, "dropSkin": 73,
//     "downpourMmPerHour": 40, "rainFloorMeters": -1000000, "dustWind": 14,
//     "naturalFog": true,
//     "banks": [{
//       "id": "front", "kind": "Thunderstorm",   // Fog, Dust, Thunderstorm, DustFront
//       "center": [400, 0, 300],                 // or [x, z]
//       "drift": [4, 0, 1],                      // m/s
//       "radiusMeters": 2500, "heightMeters": 9000, "strength": 1,
//       "startSeconds": 0, "durationSeconds": 900, "rampSeconds": 60,   // or *Tick(s)
//       "cloudBaseMeters": 900, "strikesPerMinute": 8, "igniteChance": 0.1
//     }]
//   }
#pragma once
#include "PhysisLightning.h"
#include "PhysisTornadoAssets.h"
#include <optional>

namespace aiverse::physis {

struct AuthoredWeather {
    WeatherAir air{};
    std::vector<std::pair<std::string, WeatherBank>> banks; // sorted by id
};

// Absent = nullopt. Throws std::invalid_argument on malformed data, before
// anything is installed.
inline std::optional<AuthoredWeather> parseWeather(const Json& physisBlock, std::uint32_t ticksPerSecond = 20) {
    using namespace tornado_asset_detail;
    if (!physisBlock.isObject()) return std::nullopt;
    const Json& w = physisBlock["weather"];
    if (w.isNull()) return std::nullopt;
    if (!w.isObject()) throw std::invalid_argument("PHYSIS weather must be an object");
    const auto known = [](const Json& o, std::initializer_list<const char*> keys, const std::string& where) {
        for (const auto& item : o.members())
            if (std::none_of(keys.begin(), keys.end(), [&](const char* k) { return item.first == k; }))
                throw std::invalid_argument("PHYSIS " + where + ": unknown field " + item.first);
    };
    known(w, {"air", "gravity", "airDensity", "viscosity", "soundSpeed", "dropMillimetres", "dropDensity", "dropSkin",
              "downpourMmPerHour", "rainFloorMeters", "dustWind", "naturalFog", "banks"}, "weather");
    if (!w["air"].isNull() && !w["air"].isString()) throw std::invalid_argument("PHYSIS weather.air must be a string");
    const std::string air = w.getStr("air", "water"), id0 = "weather";
    AuthoredWeather out;
    out.air = weatherAirPreset(air == "water" ? WeatherAirKind::Water : air == "methane" ? WeatherAirKind::Methane
        : air == "acid" ? WeatherAirKind::Acid : air == "dust" ? WeatherAirKind::Dust : air == "none" ? WeatherAirKind::None
        : throw std::invalid_argument("PHYSIS weather.air must be water, methane, acid, dust or none"));
    const Real small = Real::fromRatio(1, 1000);
    const auto set = [&](const char* key, Real& field, Real lo, Real hi) { field = number(w, key, field, lo, hi, id0); };
    set("gravity", out.air.gravity, Real::fromRatio(1, 100), Real::fromInt(300));
    set("airDensity", out.air.density, small, Real::fromInt(1000));
    set("viscosity", out.air.viscosity, Real::fromInt(1), Real::fromInt(1000));
    set("soundSpeed", out.air.soundSpeed, Real::fromInt(10), Real::fromInt(10000));
    set("dropMillimetres", out.air.dropMillimetres, Real::fromRatio(1, 100), Real::fromInt(20));
    set("dropDensity", out.air.dropDensity, Real::fromInt(1), Real::fromInt(20000));
    set("dropSkin", out.air.dropSkin, Real::fromInt(1), Real::fromInt(1000));
    set("downpourMmPerHour", out.air.downpourMmPerHour, Real{}, Real::fromInt(1000));
    set("rainFloorMeters", out.air.rainFloorMeters, Real::fromInt(-1000000), Real::fromInt(1000000));
    set("dustWind", out.air.dustWind, Real::fromInt(1), Real::fromInt(200));
    out.air.naturalFog = flag(w, "naturalFog", out.air.naturalFog, id0);
    out.air = prepareWeatherAir(out.air);

    const Json& banks = w["banks"];
    if (banks.isNull()) return out;
    if (!banks.isArray() || banks.size() > kMaxWeatherBanks)
        throw std::invalid_argument("PHYSIS weather.banks must be an array (<=64)");
    const std::uint32_t rate = std::max<std::uint32_t>(1, ticksPerSecond);
    for (const Json& o : banks.items()) {
        if (!o.isObject()) throw std::invalid_argument("PHYSIS weather bank must be an object");
        const std::string name = id(o);
        known(o, {"id", "kind", "center", "drift", "radiusMeters", "heightMeters", "strength", "startTick", "startSeconds",
                  "durationTicks", "durationSeconds", "rampTicks", "rampSeconds", "cloudBaseMeters", "strikesPerMinute",
                  "igniteChance", "enabled"}, "weather bank '" + name + "'");
        WeatherBank b;
        const std::string kind = o["kind"].isString() ? o["kind"].str() : "";
        if (kind == "Fog") b.kind = WeatherBankKind::Fog;
        else if (kind == "Dust") { b.kind = WeatherBankKind::Dust; b.heightMeters = Real::fromInt(1000); }
        else if (kind == "Thunderstorm") {
            b.kind = WeatherBankKind::Thunderstorm;
            b.radiusMeters = Real::fromInt(5000); b.heightMeters = Real::fromInt(10000);
        } else if (kind == "DustFront") {
            b.kind = WeatherBankKind::DustFront;
            b.radiusMeters = Real::fromInt(20000); b.heightMeters = Real::fromInt(1500);
        } else fail(name, "weather kind must be Fog, Dust, Thunderstorm or DustFront");
        b.center = point(o["center"], name, "center");
        if (const Json& d = o["drift"]; !d.isNull()) {
            const Vec3 v = point(d, name, "drift");
            const Real cap = Real::fromInt(100);
            if (fxAbs(v.x) > cap || fxAbs(v.y) > cap || fxAbs(v.z) > cap) fail(name, "drift must be within +-100 m/s");
            b.driftPerTick = {perTick(v.x, rate), perTick(v.y, rate), perTick(v.z, rate)};
        }
        const Real zero{}, one = Real::fromInt(1);
        b.radiusMeters = number(o, "radiusMeters", b.radiusMeters, one, Real::fromInt(1000000), name);
        b.heightMeters = number(o, "heightMeters", b.heightMeters, one, Real::fromInt(30000), name);
        b.strength = number(o, "strength", b.strength, zero, one, name);
        b.cloudBaseMeters = number(o, "cloudBaseMeters", b.cloudBaseMeters, one, Real::fromInt(20000), name);
        b.strikesPerMinute = number(o, "strikesPerMinute", b.strikesPerMinute, zero, Real::fromInt(600), name);
        b.igniteChance = number(o, "igniteChance", b.igniteChance, zero, one, name);
        const auto narrow = [](std::uint64_t t) { return std::uint32_t(std::min<std::uint64_t>(t, 2147483647u)); };
        b.startTick = ticks(o, "startTick", "startSeconds", 0, rate, name);
        b.durationTicks = narrow(ticks(o, "durationTicks", "durationSeconds", 0, rate, name));
        b.rampTicks = narrow(ticks(o, "rampTicks", "rampSeconds", rate * 3u, rate, name));
        b.enabled = flag(o, "enabled", true, name);
        if (!validWeatherBank(b)) fail(name, b.kind == WeatherBankKind::DustFront
            ? "a DustFront needs a drift along the ground and radiusMeters of at least four heights"
            : "cloudBaseMeters must lie under heightMeters");
        out.banks.emplace_back(name, b);
    }
    std::sort(out.banks.begin(), out.banks.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    for (std::size_t i = 1; i < out.banks.size(); ++i)
        if (out.banks[i - 1].first == out.banks[i].first)
            throw std::invalid_argument("PHYSIS duplicate weather bank id: " + out.banks[i].first);
    return out;
}

} // namespace aiverse::physis
