#include "apps/editor/core/DocumentLightIdentity.h"
// Actor-project lighting adapter: modify a COPY and commit it via actor_set.
// Do not use MapDoc.extra for actor-project lighting: MapDoc::toJson() serializes fps instead.
#pragma once
#include "apps/editor/core/LightOps.h"
#include "StudioActorLightingContract.h"
#include "apps/editor/fledge/EditorOps.h"
#include "engine/render/SunShadowCascadeSettings.h"
#include <stdexcept>
#include <string>

namespace nemi::studio {
inline Json actorLightingView(const Json& document) {
    Json result = Json::object();
    result.set("ok", Json::fromBool(true));
    result.set("lights", document["lights"].isArray() ? document["lights"] : Json::array());
    result.set("lighting", document["lighting"]);
    return result;
}
inline int64_t actorLightingIndex(const Json& params, const Json& items) {
    const Json& raw = params["index"];
    if (!raw.isNumber() || raw.toDouble() != double(raw.integer()))
        throw std::runtime_error("Light index must be an integer");
    const int64_t index=raw.integer(-1);
    if (index < 0 || !items.isArray() || uint64_t(index) >= items.size())
        throw std::runtime_error("Unknown light index");
    return index;
}
inline bool validStudioLightProperty(const std::string& key,const Json& value) {
    Json asked=Json::object();
    asked.set("key",Json::string(key));asked.set("value",value);
    return fledge::editorStep("studio_forms","light",asked)["result"].boolean();
}
// {"key", "value"}: what the light of the map gets.
inline Json studioMapLightingPatch(const Json& params) {
    const Json& value=params["value"];
    Json asked=Json::object();
    asked.set("key",Json::string(params.getStr("key")));asked.set("value",value);
    asked.set("mode",Json::fromBool(value.isString() && render::validSunVsmMode(value.str())));
    return fledge::editorStep("studio_forms","map_light",asked)["result"];
}
inline Json studioLightPosition(const Json& params,double defaultX,double defaultZ) {
    Json result=Json::object();
    for (const char* key:{"x","z"}) {
        const auto& coordinate=params[key];
        const double fallback=std::string_view(key)=="x"?defaultX:defaultZ;
        const double value=params.has(key)?coordinate.toDouble():fallback;
        if ((params.has(key) && !coordinate.isNumber()) || !validLightScalar(key,value))
            throw std::runtime_error("Map coordinates out of range");
        result.set(key,Json::number(value,3));
    }
    return result;
}
inline Json editActorLighting(Json document, const std::string& method, const Json& params) {
    if (!document.isObject()) throw std::runtime_error("actor project document unavailable");
    if (method=="studio.lightingSet") {
        editor::patchMapLighting(document,studioMapLightingPatch(params));
    } else if (method=="studio.lightAdd") {
        Json item=studioLightPosition(params,0,0);
        item.set("height",Json::number(int64_t(1)));
        item.set("radius",Json::number(int64_t(4)));
        item.set("intensity",Json::number(1.5,3));
        if (!document["lights"].isArray()) document.set("lights",Json::array());
        document.member("lights").push(std::move(item));
    } else if (method=="studio.lightUpdate" || method=="studio.lightDelete") {
        const int64_t index=actorLightingIndex(params,document["lights"]);
        if (method=="studio.lightDelete") document.member("lights").eraseAt(size_t(index));
        else {
            const std::string key=params.getStr("key");
            const Json& value=params["value"];
            if (!validStudioLightProperty(key,value))
                throw std::runtime_error("Invalid light property");
            Json patch=Json::object();
            patch.set(key,value);
            editor::applyLightParams(document.member("lights").at(size_t(index)),patch);
        }
    } else throw std::runtime_error("Unsupported lighting method");
    editor::ensureDocumentLightIds(document);
    return document;
}
} // namespace nemi::studio
