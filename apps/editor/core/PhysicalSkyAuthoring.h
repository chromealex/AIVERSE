// The night controls share the renderer defaults and game/map overlay parser.
#pragma once
#include "engine/render/PhysicalSky.h"

namespace aiverse::editor {
struct SkyNightNumber {
    const char* name;
    float render::PhysicalSkySettings::*member;
    float minimum, maximum;
};
inline constexpr SkyNightNumber skyNightNumbers[]{
    {"starBrightness",&render::PhysicalSkySettings::starBrightness,0,20},
    {"starDensity",&render::PhysicalSkySettings::starDensity,0,4},
    {"twinkle",&render::PhysicalSkySettings::twinkle,0,4},
    {"milkyWay",&render::PhysicalSkySettings::milkyWay,0,8},
    {"nightGlow",&render::PhysicalSkySettings::nightGlow,0,10},
    {"latitude",&render::PhysicalSkySettings::latitude,-90,90},
    {"north",&render::PhysicalSkySettings::north,-360,360},
    {"starRotation",&render::PhysicalSkySettings::starRotation,-360,360},
    {"moonPhase",&render::PhysicalSkySettings::moonPhase,0,1},
    {"moonSize",&render::PhysicalSkySettings::moonSize,.2f,8},
    {"moonBrightness",&render::PhysicalSkySettings::moonBrightness,0,20},
    {"moonTilt",&render::PhysicalSkySettings::moonTilt,-30,30}
};

inline Json skyNightProperties() {
    Json properties=Json::object();
    for(const char* key:{"enabled","stars","moon"})
        properties.set(key, Json::parse(R"({"type":"boolean"})"));
    for(const auto& field:skyNightNumbers) {
        Json info=Json::object();
        info.set("type",Json::string("number"));
        info.set("minimum",Json::number(double(field.minimum),6));
        info.set("maximum",Json::number(double(field.maximum),6));
        properties.set(field.name,info);
    }
    return properties;
}

inline Json skyNightReport(const Json& game,const Json& map,bool mapScope) {
    const auto sky=render::parsePhysicalSky(game,mapScope?map:Json::object());
    Json values=Json::object(), report=Json::object();
    values.set("enabled",Json::fromBool(sky.enabled));
    values.set("stars",Json::fromBool(sky.stars));
    values.set("moon",Json::fromBool(sky.moon));
    for(const auto& field:skyNightNumbers)
        values.set(field.name,Json::number(double(sky.*field.member),6));
    report.set("values",values);
    report.set("fields",skyNightProperties());
    report.set("overrides",(mapScope?map:game)["physicalSky"]);
    return report;
}

// Remove one override to inherit it; the rest of the atmosphere and legacy effect arrays survive.
inline Json applySkyNightEdit(const Json& source,const Json& patch,const Json& inherit) {
    if(!patch.isObject()&&!patch.isNull()) throw std::runtime_error("settings must be an object");
    if(!inherit.isArray()&&!inherit.isNull()) throw std::runtime_error("inherit must be an array of field names");
    Json block=source.isObject()?source:Json::object();
    if(source.isArray()) block.set("effects",source);
    Json sky=block["physicalSky"];
    if(!sky.isNull()&&!sky.isObject()) throw std::runtime_error("physicalSky must be an object");
    if(sky.isNull()) sky=Json::object();
    const auto fields=skyNightProperties();
    for(const auto& [key,value]:patch.members()) {
        const auto& field=fields[key];
        if(!fields.has(key))throw std::runtime_error("unknown night sky field: "+key);
        if(field.getStr("type")=="boolean") {
            if(value.type()!=Json::Type::Bool)throw std::runtime_error(key+" must be boolean");
        } else if(!value.isNumber()||!std::isfinite(value.toDouble())||
                  value.toDouble()<field["minimum"].toDouble()||value.toDouble()>field["maximum"].toDouble())
            throw std::runtime_error(key+" is outside its numeric range");
        sky.set(key,value);
    }
    for(const auto& key:inherit.items()) {
        if(!key.isString()||!fields.has(key.str())||patch.has(key.str()))
            throw std::runtime_error("inherit must name an unmodified night sky field");
        sky.erase(key.str());
    }
    if(sky.size())block.set("physicalSky",sky);else block.erase("physicalSky");
    return block;
}
}
