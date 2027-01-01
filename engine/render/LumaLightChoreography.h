// Deterministic moving light sets for LumaWeave (presentation only, no ECS
// authority): every light is a pure function of (description, seconds), so a
// fixed-step offline render (renderbench --video) is reproducible frame by
// frame and a live view never accumulates drift. Keys are
// (namespace << 32) | index: stable for the whole run, always >= 2^32 as
// LumaHost::setDynamicLights requires.
//
// JSON (renderbench recipe "movingLights", any host may parse the same block):
// { "namespace": 7, "switch": "corridor", "cell": "hall-corridor", "region": {"min":[..],"max":[..]},
//   "groups": [
//     {"type":"lane",  "from":[x,y,z], "to":[x,y,z], "count":120, "speed":2.5,
//      "wobble":[side, up], "wobbleHz":0.3, "side":[x,y,z], "fade":1.5, ...},
//     {"type":"orbit", "center":[x,y,z], "radius":1.2, "count":12,
//      "angularSpeed":0.8, "bob":0.3, "bobHz":0.25, ...},
//     {"type":"pulse", "from":[..], "to":[..], "count":60, "wavelength":8,
//      "waveSpeed":6, "sharpness":4, ...}],
//   common per group: "radius" (m), "intensity", "colors": [[r,g,b] linear..],
//   "sourceRadius" (m, sphere source), "shadows": false, "halo" (glow size m)}
// lane: `count` lights evenly spaced along from->to, all moving at `speed`
//   (m/s, negative = backwards) and wrapping; they fade in/out over `fade`
//   metres at both ends, so a wrap never pops. Optional sinusoidal wobble.
// orbit: `count` lights on a horizontal circle, rotating at angularSpeed rad/s.
// pulse: fixed lights along a segment whose brightness follows a travelling
//   wave (cos^sharpness), a pulse running along a ceiling or floor line.
// All motion is C-infinity in time: no step changes, hence no strobing.
// The code is Fledge: engine/fledge/moving_lamps.fdg.
#pragma once
#include "engine/data/Json.h"
#include "LumaWeaveLights.h"
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::render {

struct LumaLightChoreography {
    // MovingGroup of engine/fledge/moving_lamps.fdg.
    struct Group {
        float3 from,to,side,center;
        float speed,fade,wobbleSide,wobbleUp,wobbleHz,orbitRadius,angularSpeed,bob,bobHz,wavelength,waveSpeed,sharpness,floor;
        float radius,intensity,sourceRadius,halo;
        int32_t kind,count,firstColor,colors;
        bool shadows;
    };
    struct Halo { float3 position,color; float size,alpha; };

    std::vector<Group> groups;
    std::vector<float3> colors;
    uint32_t sourceNamespace=1;
    std::string switchId,cellId;   // host hooks: light switch id, streaming cell id
    bool hasRegion=false;
    float3 regionMin{},regionMax{};

    size_t count() const {size_t n=0;for(const auto& g:groups)n+=size_t(g.count);return n;}

    static LumaLightChoreography parse(const Json& j);

    // Appends every light at time `seconds` (scaled by `level`, e.g. a light
    // switch fade); a light whose intensity is zero is still published (stable
    // set), it just adds nothing. `halos` (optional) gets one glow per light.
    void evaluate(double seconds,float level,std::vector<LumaLight>& out,std::vector<Halo>* halos=nullptr) const;
};

} // namespace nemi::render
