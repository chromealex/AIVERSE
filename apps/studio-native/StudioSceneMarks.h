// Marks over the scene and handles of World Processes. What they are is Fledge: the groups "scene_marks" and "process_drag" of
// apps/editor/fledge. Here objects of a map become their facts and the answers become shapes of StudioScene.
#pragma once
#include "apps/editor/core/MapDoc.h"
#include "apps/editor/core/SoundGenOps.h"
#include "apps/editor/fledge/EditorOps.h"
#include "apps/studio-native/StudioScene.h"
#include "engine/world/fledge/ProcessForms.h"
#include <initializer_list>
#include <set>
#include <string>
#include <vector>

namespace nemi::studio::marks {

inline Json point(const render::float3& at) {
    Json out = Json::array();
    for (const float v : {at.x, at.y, at.z}) out.push(editor::exactNumber(double(v)));
    return out;
}
inline render::float3 place(const Json& at) { return {float(at[0].toDouble()), float(at[1].toDouble()), float(at[2].toDouble())}; }

inline Json object(const editor::DocEntity& e) {
    Json out = Json::object();
    out.set("id", Json::string(e.id));
    out.set("x", editor::exactNumber(double(e.x)));
    out.set("z", editor::exactNumber(double(e.z)));
    out.set("components", e.extra["components"]);
    out.set("gizmo", e.extra["worldProcessGizmo"]);
    return out;
}
inline bool hasProcess(const editor::DocEntity& e) {
    for (const auto& [name, value] : e.extra["components"].members())
        if (value.isObject() && fledge::processGroup(name) != fledge::ProcessGroup::None) return true;
    return false;
}

// Adds what a step answered: {"marks", "texts"}, see _add in scene_marks.fdg.
inline void draw(const Json& answer, std::vector<StudioScene::OverlayShape>& shapes) {
    const auto& numbers = answer["marks"].items();
    shapes.reserve(shapes.size() + numbers.size() / 12);
    for (size_t i = 0; i + 12 <= numbers.size(); i += 12) {
        float v[12];
        for (size_t k = 0; k < 12; ++k) v[k] = float(numbers[i + k].toDouble());
        StudioScene::OverlayShape shape;
        shape.kind = int(v[0]);
        shape.a = {v[1], v[2], v[3]};
        shape.b = {v[4], v[5], v[6]};
        (shape.kind == 1 ? shape.thickness : shape.radius) = v[7];
        shape.r = uint8_t(v[8]);
        shape.g = uint8_t(v[9]);
        shape.bl = uint8_t(v[10]);
        if (v[11] >= 0) shape.text = answer["texts"][size_t(v[11])].str();
        shapes.push_back(std::move(shape));
    }
}

// The marks of a map. Studio's flat view alone has them: on a planet the numbers of a place are not metres.
inline Json ofMap(const editor::MapDoc& map, const std::string& layer) {
    if (map.data.planet() || map.data.entities.size() > 65536) return Json::object();
    Json facts = Json::object(), objects = Json::array();
    std::set<std::string> named; // an object at the end of a link may have no process of its own
    for (const auto& e : map.data.entities) {
        if (!hasProcess(e)) continue;
        for (const auto& [component, part] : e.extra["components"].members())
            for (const auto& [key, value] : part.members()) if (value.isString()) named.insert(value.str());
    }
    for (const auto& e : map.data.entities) if (hasProcess(e) || named.contains(e.id)) objects.push(object(e));
    if (!objects.size()) return Json::object();
    facts.set("objects", std::move(objects));
    facts.set("layer", Json::string(layer));
    return fledge::editorStep("scene_marks", "map", facts)["result"];
}

inline std::string mapId(const std::string& id) { return id.rfind("entity:@", 0) == 0 ? id.substr(8) : id; }

// What a step of process_drag.fdg wants to know: the chosen objects, those that they name and, for an edge that snaps, all areas.
inline Json dragFacts(const editor::MapDoc& map, const std::string& owner, const std::vector<std::string>& selection, const Json& pivot, const Json& drag = {}) {
    Json facts = Json::object(), objects = Json::array(), chosen = Json::array();
    std::set<int> known;
    const auto add = [&](const std::string& id) {
        const int index = id.empty() ? -1 : map.findEntity(id);
        if (index >= 0 && known.insert(index).second) objects.push(object(map.data.entities[size_t(index)]));
        return index;
    };
    if (!map.data.planet()) {
        for (const auto& id : selection) add(mapId(id));
        if (const int own = add(mapId(owner)); own >= 0)
            for (const auto& [name, part] : map.data.entities[size_t(own)].extra["components"].members())
                for (const auto& [key, value] : part.members())
                    if (value.isString() && !fledge::processTarget(name, key).empty()) add(value.str());
        if (drag.getBool("snap"))
            for (const auto& e : map.data.entities) if (e.extra["components"].has("EvolveArea")) add(e.id);
    }
    for (const auto& id : selection) chosen.push(Json::string(mapId(id)));
    facts.set("objects", std::move(objects));
    facts.set("owner", Json::string(mapId(owner)));
    facts.set("selection", std::move(chosen));
    facts.set("pivot", pivot);
    facts.set("drag", drag);
    return facts;
}
inline Json dragStep(const char* name, const Json& facts) { return fledge::editorStep("process_drag", name, facts)["result"]; }

} // namespace nemi::studio::marks
