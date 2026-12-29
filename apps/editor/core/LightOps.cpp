#include "SceneEntityOps.h"
#include "TransmuteOps.h"
#include "MechanicOps.h"
#include "FledgeOps.h"
#include "DocumentLightIdentity.h"
#include "LightOps.h"
#include "apps/editor/fledge/EditorOps.h"
#include <atomic>
#include <chrono>
#include <stdexcept>
#include <string>

namespace nemi::editor {

namespace {
Json rule(const char* name, const char* of, const Json& value, const Json& patch) {
    Json with = Json::object();
    with.set(of, value);
    with.set("patch", patch);
    return fledge::editorStep("light_rules", name, with);
}
} // namespace

Json newLightStamp() {
    static std::atomic<int64_t> number{0};
    Json out = Json::object();
    out.set("clock", Json::string(std::to_string(std::chrono::system_clock::now().time_since_epoch().count())));
    out.set("number", Json::number(++number));
    return out;
}

void ensureDocumentLightIds(Json& document, bool legacyLoad) {
    if (!document["lights"].isArray()) return;
    Json with = Json::object();
    with.set("lights", document["lights"]);
    if (!legacyLoad) with.set("stamp", newLightStamp());
    document.set("lights", fledge::editorStep("light_rules", "ids", with));
}

void applyLightParams(Json& light, const Json& params) { light = rule("apply", "light", light, params); }

void patchMapLighting(Json& document, const Json& patch) {
    Json block = rule("lighting", "block", document["lighting"], patch);
    if (block.isNull()) document.erase("lighting");
    else document.set("lighting", std::move(block));
}

void registerLightOps(Workspace& ws) {
    registerSceneEntityOps(ws);
    registerTransmuteOps(ws);
    registerMechanicOps(ws);
    registerFledgeOps(ws, "light");
    // Served by the linked HTML5 Studio (Scene weather preview, the same path as the Lighting panel).
    ws.registerOp({"view_lighting", "Studio Scene preview of time of day / clouds / storm (does not change the map): time 0..1, "
        "clouds 0..1, storm 0..1; off=true returns to the map's own lighting. Combine with view_screenshot to check night scenes.",
        Json::parse(R"({"properties": {"time": {"type": "number", "minimum": 0, "maximum": 1}, "clouds": {"type": "number", "minimum": 0, "maximum": 1}, "storm": {"type": "number", "minimum": 0, "maximum": 1}, "off": {"type": "boolean"}}})"),
        [](const Json&) -> Json { throw std::runtime_error("Requires an authenticated HTML5 Studio agent link"); }, false, true});
}

} // namespace nemi::editor
