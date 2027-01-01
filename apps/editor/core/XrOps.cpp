// What the operations of apps/editor/fledge/xr_ops.fdg ask (engine/xr/XrTools.h), and the rows of XR components in the inspector.
#include "XrOps.h"

#include "DataOps.h"
#include "engine/xr/XrTools.h"
#include "WorldInspect.h"

#include <limits>

namespace nemi::editor {
namespace {
// Entity inspector rows for the XR components (X10c): fields from xr::xrInspectorFields, values from xr::xrInspect.
template <class T>
void registerXrInspector(const char* id, const char* title) {
    WorldInspectorExtension ext;
    ext.id = id;
    ext.title = title;
    for (const auto& f : xr::xrInspectorFields(id)) {
        const std::string kind = f.kind;
        const WorldFieldKind k = kind == "number" ? WorldFieldKind::Number : kind == "integer" ? WorldFieldKind::Integer
                               : kind == "boolean" ? WorldFieldKind::Boolean : kind == "vec3" ? WorldFieldKind::Vec3
                               : WorldFieldKind::Text;
        ext.fields.push_back({f.id, f.title, k});
    }
    ext.has = [](const World& w, Entity e) { return w.tryGetConst<T>(e) != nullptr; };
    ext.read = [](World& w, Entity e) { return xr::xrInspect(w.get<T>(e)); };
    registerWorldInspectorExtension(std::move(ext));   // false when already registered (second workspace)
}
} // namespace

void registerXrInspectors() {
    registerXrInspector<xr::XrRig>("XrRig", "XR rig");
    registerXrInspector<xr::XrGrabbable>("XrGrabbable", "XR grabbable");
    registerXrInspector<xr::XrHeld>("XrHeld", "XR held");
    registerXrInspector<xr::XrTeleporter>("XrTeleporter", "XR teleporter");
    registerXrInspector<xr::XrWorldPanel>("XrWorldPanel", "XR panel");
    registerXrInspector<xr::ArAttached>("ArAttached", "AR attachment");
}

std::optional<Json> xrAnswer(const Workspace& ws, const std::string& what, const Json& with) {
    if (what == "xr.bindings") return xr::xrReferenceBindings();
    if (what == "xr.info") return xr::arRecordingInfo(readProjectText(ws, with.getStr("path")));
    if (what != "xr.hit") return std::nullopt;
    const auto place = [&with](const char* key) {
        const Json& p = with[key];
        return xr::XrVec3{float(p[size_t(0)].toDouble()), float(p[size_t(1)].toDouble()), float(p[size_t(2)].toDouble())};
    };
    const double time = with.has("time") ? with["time"].toDouble() : 1e9; // the end
    return xr::arRecordingHit(readProjectText(ws, with.getStr("path")), time, place("origin"), place("direction"));
}

} // namespace nemi::editor
