#pragma once
// Rigs of faces in <project>/facial-rigs: {"version": 1, "morphs": [...], "rig": [...]}. Here only the document is checked, no model.
// The rules are Fledge (apps/editor/fledge/studio_forms.fdg).
#include "apps/editor/fledge/EditorOps.h"
#include "apps/studio-native/StudioProjectFolder.h"

namespace nemi::studio {

inline const StudioProjectFolder& studioFacialRigs() {
    static const StudioProjectFolder folder{"facial-rigs", "facial rig", 128u * 1024u};
    return folder;
}

inline bool validStudioFacialRigName(std::string_view name) { return fledge::studioFormName(name); }

inline bool validStudioFacialRigDraft(const Json& doc, std::string* error = nullptr) {
    const std::string problem = fledge::editorStep("studio_forms", "rig", doc)["result"].str();
    if (error) *error = problem;
    return problem.empty();
}

inline Json studioFacialRigResult(const std::string& name, const Json& doc) {
    Json result = Json::object();
    result.set("name", Json::string(name));
    result.set("rig", doc);
    return result;
}

inline Json listStudioFacialRigs(const std::string& project) { return studioFacialRigs().list(project, "rigs"); }

inline Json readStudioFacialRig(const std::string& project, const std::string& name) {
    const Json doc = studioFacialRigs().read(project, name);
    std::string error;
    if (!validStudioFacialRigDraft(doc, &error)) throw std::runtime_error("Invalid saved facial rig: " + error);
    return studioFacialRigResult(name, doc);
}

inline Json saveStudioFacialRig(const std::string& project, const std::string& name, const Json& doc) {
    std::string error;
    if (!validStudioFacialRigDraft(doc, &error)) throw std::invalid_argument(error);
    studioFacialRigs().write(project, name, doc.dump(2) + "\n");
    return studioFacialRigResult(name, doc);
}

} // namespace nemi::studio
