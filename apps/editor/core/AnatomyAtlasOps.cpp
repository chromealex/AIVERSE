#include "AnatomyAtlasOps.h"
#include "BrandingOps.h"
#include "tools/modeling/AnatomyAtlas.h"

namespace aiverse::editor {
void registerAnatomyAtlasOps(Workspace& ws) {
    ws.registerOp({"anatomy_atlas_preview",
        "Explore the BodyParts3D reference atlas. Pass the returned version 1 document to resume. "
        "query filters the bilingual index, submit records a structure id for a lesson or exam. "
        "render=false skips geometry, compact=true returns measurements without triangles, "
        "model=true exports a Modeling document with the Posture graph. See docs/anatomy-atlas.md.",
        Json::parse(R"({"type":"object","properties":{"surfaces":{"type":"boolean"},"document":{"type":"object"},"query":{"type":"string"},
        "submit":{"type":"string"},"render":{"type":"boolean"},"compact":{"type":"boolean"},"model":{"type":"boolean"}}})"),
        [&ws](const Json& p){
            modeling::require(!ws.project.dir.empty(),"Open a project first");
            if (p.getBool("surfaces")) {
                auto data=Json::object();
                data.set("binary",Json::string(base64Encode(modeling::anatomy::referenceSurfaces())));
                return data;
            }
            return modeling::anatomy::atlasPreview(p);
        }});
}
} // namespace aiverse::editor
