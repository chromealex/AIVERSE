// Interior volumes: where the uniform hemisphere ambient (Lighting sky / ground colours, or the model
// environment IBL band) is the open sky seen through walls and roofs, an interior volume says how much sky
// that room really sees. Rooms are boxes turned about +Y; a doorway (portal) lets the outside ambient in again near it,
// on surfaces that face it. GPU-free data, JSON and the CPU twin of the shader function; LightSystem packs
// up to kMaxInteriorVolumes into the light block (lamp_light.fdg interiorSky, GLSL and MSL).
//
// Visibility of the hemisphere ambient at p (normal n): the minimum over volumes of
//   mix(1, inside', w),  w = 1 inside the box (centre, half size, local X axis = (cos yaw, 0, sin yaw)), falling to 0 at `blend` metres outside it (author the box to
//   enclose the room's walls: walls seen from outside are then untouched past the blend),
//   inside' = mix(skyVisibility, 1, near^2 * facing),  near = 1 - smoothstep(0, portalRadius, |portal - p|),
//   facing = 0.5 + 0.5 dot(n, toward portal).
// Static per frame (no noise, no history). Indirect light of the dynamic GI / baked grid is not changed.
// Recipe / map key "interiorVolumes": [{"center": [x,y,z], "halfSize": [x,y,z], "yawDegrees": 0,
//   "skyVisibility": 0.03, "blend": 0.3, "portal": {"point": [x,y,z], "radius": 4}}]; "yawDegrees" turns the box's
//   local X axis from world +X toward world +Z.
// Optional "fill" (0..16): a floor under the ambient visibility inside the box (fading over `blend`), for sky
//   light the baked grid misses, such as soil under grass in a sunlit planter. Above 1 it scales the scene's
//   hemisphere ambient up there (a sky weaker than the sun shines into this box). Use skyVisibility 1 with it.
#pragma once
#include "Math3D.h"
#include "../data/Json.h"
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::render {

struct InteriorVolume {
    float3 center{}, halfSize{1, 1, 1};
    float yawRadians = 0;          // local X axis = (cos, 0, sin)
    float skyVisibility = 0.05f;   // share of the hemisphere ambient deep inside (0 = closed room)
    float blend = 0.3f;            // metres outside the box over which the volume fades out
    float3 portal{};               // doorway centre (with portalRadius > 0)
    float portalRadius = 0;        // reach of the outside ambient through the doorway, 0 = none
    float fill = 0;                // floor under the ambient visibility in the box (sky light the baked grid misses), 0 = none
};

constexpr int kMaxInteriorVolumes = 12;

namespace interior_volume {

// The rest is in Fledge: engine/fledge/lamp_frame.fdg, called by engine/render/fledge/InteriorVolumes.cpp.
std::string validate(const InteriorVolume& v);

inline std::vector<InteriorVolume> parse(const Json& list) {
    std::vector<InteriorVolume> out;
    if(list.isNull()) return out;
    if(!list.isArray()) throw std::runtime_error("interiorVolumes must be an array");
    if(list.size() > size_t(kMaxInteriorVolumes)) throw std::runtime_error("interiorVolumes: at most " + std::to_string(kMaxInteriorVolumes));
    auto v3 = [](const Json& j, const char* what) {
        if(!j.isArray() || j.size() != 3) throw std::runtime_error(std::string("interior volume: ") + what + " needs [x, y, z]");
        return float3{float(j[0].toDouble()), float(j[1].toDouble()), float(j[2].toDouble())};
    };
    for(const auto& j : list.items()) {
        InteriorVolume v;
        v.center = v3(j["center"], "center");
        v.halfSize = v3(j["halfSize"], "halfSize");
        v.yawRadians = float(j["yawDegrees"].toDouble(0) * 0.017453292519943295);
        v.skyVisibility = float(j["skyVisibility"].toDouble(v.skyVisibility));
        v.blend = float(j["blend"].toDouble(v.blend));
        v.fill = float(j["fill"].toDouble(v.fill));
        if(j.has("portal")) {
            v.portal = v3(j["portal"]["point"], "portal.point");
            v.portalRadius = float(j["portal"]["radius"].toDouble(4));
        }
        if(const auto error = validate(v); !error.empty()) throw std::runtime_error(error);
        out.push_back(v);
    }
    return out;
}

// CPU twin of the shader's interiorSky (tests, tools).
float skyVisibility(const std::vector<InteriorVolume>& volumes, float3 p, float3 n);

// Light block layout: info (x = count) + 4 vec4 per volume
// (centre.xyz, skyVisibility | halfSize.xyz, blend | portal.xyz, radius | cos yaw, sin yaw, fill, 0).
void pack(const std::vector<InteriorVolume>& volumes, float info[4], float (*out)[4]);

} // namespace interior_volume
} // namespace nemi::render
