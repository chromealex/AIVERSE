#pragma once
// The MACRO part of a material as a page of Studio changes it: fields with names like "grain.seed", never a path or an index of a picture.
// The rules are Fledge (apps/editor/fledge/studio_forms.fdg); the whole block is checked by the engine at the end.
#include "apps/editor/fledge/EditorOps.h"
#include "engine/render/MacroMaterialAuthoring.h"
#include <stdexcept>

namespace nemi::studio {

// `resolveTexture` gives the path of the texture that the page names by its GUID.
template <class ResolveTexture>
Json mergeStudioMacroPatch(const Json& current, const Json& patch, ResolveTexture&& resolveTexture) {
    Json params = Json::object();
    const Json& height = patch["heightTexture"];
    if (height.isString() && !height.str().empty()) {
        Json path = resolveTexture(height);
        if (!path.isString() || !render::macro::validMacroLibraryTexturePath(path.str()))
            throw std::runtime_error("MACRO height texture not available");
        params.set("height", std::move(path));
    }
    params.set("now", current);
    params.set("patch", patch);
    Json next = fledge::editorStep("studio_forms", "macro", params)["result"];
    render::macro::MaterialProfile profile;
    std::string error;
    if (!render::macro::validateLibraryMacroProfile(next, profile, &error)) throw std::runtime_error(error);
    return next;
}

// The numbers of a page cannot hold every seed, so they go there as texts.
inline Json studioMacroLibraryForBrowser(const Json& library) {
    return fledge::editorStep("studio_forms", "macro_shown", library)["result"];
}

} // namespace nemi::studio
