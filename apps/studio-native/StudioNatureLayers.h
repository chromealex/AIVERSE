#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "engine/data/Json.h"
#include <type_traits>

namespace nemi::studio {
// Toolbar preferences use natureWind/natureFire and metre-valued natureRadius/
// natureSpacing. Keep the original MCP argument names on the wire.
struct StudioNatureLayers {
    bool physisHeatmap=false,physisOutlines=false;
    bool physisWind=false,physisFire=false,nereidFlow=true,nereidAllWater=false;
    bool terraSlope=true,terraSlopeAtTarget=false,terraTreeWind=true,erosionZones=true;
    bool strataBounds=false,strataWire=false,strataFill=false,strataRoutes=false;
    bool mapRoutes=true,playerStarts=true,resourceFields=true,rampTiles=false,regionBorders=false,triggerAreas=true;
    unsigned char modelDebugMode=0;
    int strataColor=0;
    int physisLayer=0;
    int physisRadius=9,physisStride=1;
    float radius=48,spacing=6;
    bool operator==(const StudioNatureLayers&) const = default;

    struct Flag {const char* key;bool StudioNatureLayers::*member;};
    static constexpr Flag flags[]={
        {"strataBounds",&StudioNatureLayers::strataBounds}, {"strataWire",&StudioNatureLayers::strataWire},
        {"strataFill",&StudioNatureLayers::strataFill}, {"strataRoutes",&StudioNatureLayers::strataRoutes},
        {"physisOutlines",&StudioNatureLayers::physisOutlines}, {"physisHeatmap",&StudioNatureLayers::physisHeatmap},
        {"physisWind",&StudioNatureLayers::physisWind}, {"physisFire",&StudioNatureLayers::physisFire},
        {"nereidFlow",&StudioNatureLayers::nereidFlow}, {"nereidAllWater",&StudioNatureLayers::nereidAllWater},
        {"terraSlope",&StudioNatureLayers::terraSlope}, {"terraSlopeAtTarget",&StudioNatureLayers::terraSlopeAtTarget},
        {"terraTreeWind",&StudioNatureLayers::terraTreeWind}, {"mapRoutes",&StudioNatureLayers::mapRoutes},
        {"playerStarts",&StudioNatureLayers::playerStarts}, {"resourceFields",&StudioNatureLayers::resourceFields},
        {"rampTiles",&StudioNatureLayers::rampTiles}, {"regionBorders",&StudioNatureLayers::regionBorders},
        {"triggerAreas",&StudioNatureLayers::triggerAreas}, {"erosionZones",&StudioNatureLayers::erosionZones}
    };

    // Checks and the names of the page: apps/editor/fledge/studio_layers.fdg. Here everything has the names of agents.
    StudioNatureLayers patched(const Json& input,bool agent) const {
        Json asked=Json::object();
        asked.set("patch",input);asked.set("agent",Json::fromBool(agent));
        const auto changed=fledge::editorStep("studio_layers","nature",asked)["result"];
        auto next=*this;
        for(const auto& flag:flags)if(changed.has(flag.key))next.*flag.member=changed.getBool(flag.key);
        const auto whole=[&](const char* key,auto& to){if(changed.has(key))to=std::remove_reference_t<decltype(to)>(changed.getInt(key));};
        whole("modelDebugMode",next.modelDebugMode);
        whole("physisRadius",next.physisRadius);whole("physisStride",next.physisStride);
        whole("physisLayer",next.physisLayer);whole("strataColor",next.strataColor);
        if(changed.has("radius"))next.radius=float(changed["radius"].toDouble());
        if(changed.has("spacing"))next.spacing=float(changed["spacing"].toDouble());
        return next;
    }
    Json json(bool agent) const {
        Json out=Json::object();
        for(const auto& flag:flags)out.set(flag.key,Json::fromBool(this->*flag.member));
        out.set("modelDebugMode",Json::number(int64_t(modelDebugMode)));
        out.set("physisRadius",Json::number(int64_t(physisRadius)));
        out.set("physisStride",Json::number(int64_t(physisStride)));
        out.set("physisLayer",Json::number(int64_t(physisLayer)));
        out.set("strataColor",Json::number(int64_t(strataColor)));
        out.set("radius",Json::number(double(radius),6));
        out.set("spacing",Json::number(double(spacing),6));
        return agent?out:fledge::editorStep("studio_layers","nature_page",out)["result"];
    }
};
}
