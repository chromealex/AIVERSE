// The lamps and the sun of a map for Renderer3D. What the words of the map mean is in studio_lamps.fdg.
// The same adapter can be reused by Metal/Vulkan/GLES hosts; no ImGui or genre UI.
#pragma once
#include "apps/editor/core/MapDoc.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/studio-native/StudioTerrainGeometry.h"
#include "engine/render/Renderer3D.h"
#include "engine/view/game/GameLights.h"
#include "engine/render/VirtualShadowHostSettings.h"
#include <algorithm>
#include <vector>

namespace nemi::studio {
struct PreviewDayLighting { float sun=1,ambient=1,clouds=0,night=0; };
inline float lampNumber(const Json& at) { return float(at.toDouble()); }
inline render::float3 lampTriple(const Json& at) { return {lampNumber(at[0]),lampNumber(at[1]),lampNumber(at[2])}; }
inline Json lampStep(const char* name,const char* block,const Json& value) {
    Json asked=Json::object();
    asked.set(block,value);
    return fledge::editorStep("studio_lamps",name,asked)["result"];
}
inline PreviewDayLighting previewDocumentDay(const editor::MapDoc& doc) {
    const Json day=lampStep("day","lighting",doc.data.extra["lighting"]);
    return {lampNumber(day["sun"]),lampNumber(day["ambient"]),lampNumber(day["clouds"]),lampNumber(day["night"])};
}
inline render::Lighting studioMapEnvironment(const editor::MapDoc& doc,const PreviewDayLighting& day) {
    render::Lighting environment;
    const Json& block=doc.data.extra["lighting"];
    if(!block.isObject())return environment;
    if(block.has("sunDir"))
        if(const Json sun=lampStep("sun","lighting",block);sun.has("noon"))
            environment.sunDir=game::GameLights::sunDirection(lampTriple(sun["noon"]),lampNumber(sun["time"]));
    environment.sunIntensity=day.sun;
    environment.skyColor={.5f*day.ambient,.58f*day.ambient,.7f*day.ambient};
    return environment;
}
inline std::vector<render::PointLight> studioAuthoredLights(
    const editor::MapDoc& doc,float levelHeight=1.5f,size_t limit=render::LightSystem::kMaxLights,bool bakedActive=false) {
    const Json& list=doc.data.extra["lights"];
    std::vector<render::PointLight> lights;
    if(!list.isArray())return lights;
    Json asked=Json::object();
    asked.set("lights",list);
    asked.set("most",Json::number(int64_t(std::min(list.size(),limit))));
    asked.set("night",lampStep("day","lighting",doc.data.extra["lighting"])["night"]);
    asked.set("baked",Json::fromBool(bakedActive));
    const Json lamps=fledge::editorStep("studio_lamps","lamps",asked)["result"];
    lights.reserve(lamps.size());
    for(const Json& lamp:lamps.items()) {
        const float x=lampNumber(lamp["x"]),z=lampNumber(lamp["z"]);
        render::PointLight light;
        light.pos={x,lampNumber(lamp["height"])+(doc.data.worldSpace ? 0.f : terrainPreviewHeight(doc.data,x,z,levelHeight)),z};
        light.radius=lampNumber(lamp["radius"]);
        light.intensity=lampNumber(lamp["intensity"]);
        light.color=lampTriple(lamp["color"]);
        light.halo=lampNumber(lamp["halo"]);
        light.key=uint32_t(lamp.getInt("key")); // stable until authoring order changes
        light.shadowMode=render::parseShadowVisibilityMode(lamp.getStr("shadow"));
        if(lamp.has("sourceRadius"))light.sourceRadius=lampNumber(lamp["sourceRadius"]); // LumaWeave area sources
        if(lamp.has("halfLength")) {
            light.dir=lampTriple(lamp["dir"]);
            light.halfLength=lampNumber(lamp["halfLength"]);
        }
        if(lamp.has("angle"))light.makeSpot(lampTriple(lamp["dir"]),lampNumber(lamp["angle"]),lampNumber(lamp["softness"]));
        lights.push_back(light);
    }
    return lights;
}
} // namespace nemi::studio
