#include "AnatomyAtlasOps.h"
#include "tools/medical-sdk/Motion.h"
#include "tools/medical-sdk/Rehab.h"
#include "tools/medical-sdk/SoftBody.h"
#include "tools/medical-sdk/Patient.h"
#include "tools/medical-sdk/Hospital.h"
#include "BrandingOps.h"
#include "tools/modeling/AnatomyAtlas.h"

namespace aiverse::editor {
Workspace::Op anatomyAtlasOp(const std::string& project) {
    return {"anatomy_atlas_preview",
        "Explore the BodyParts3D reference atlas. Pass the returned version 1 document to resume. "
        "query filters the bilingual index, submit records a structure id for a lesson or exam. "
        "render=false skips geometry, compact=true returns measurements without triangles, "
        "model=true exports a Modeling document with the Posture graph. Pass motion:{} for a recorded movement example or motion:{session,settings} for analysis. Use hospital:{} for facility routes and planning (docs/medical-hospital.md). Use patient:{} for case rehearsal, delayed signals and assessment (docs/medical-patient.md). Use softBody:{} for Soft Body Lab, see docs/medical-soft-body.md. Use rehab:{} for paired sessions or rehab:{workbook} for bounded exercise replay. See docs/medical-rehab.md, docs/medical-motion.md and docs/anatomy-atlas.md.",
        Json::parse(R"({"type":"object","properties":{"hospital":{"type":"object"},"patient":{"type":"object"},"softBody":{"type":"object"},"rehab":{"type":"object"},"motion":{"type":"object"},"surfaces":{"type":"boolean"},"document":{"type":"object"},"query":{"type":"string"},
        "submit":{"type":"string"},"render":{"type":"boolean"},"compact":{"type":"boolean"},"model":{"type":"boolean"}}})"),
        [&project](const Json& p){
            modeling::require(!project.empty(),"Open a project first");
            if (p.has("hospital")) return medical::hospital(p["hospital"]);
            if (p.has("patient")) return medical::patient(p["patient"]);
            if (p.has("softBody")) return medical::softBody(p["softBody"]);
            if (p.has("rehab")) return medical::rehabilitation(p["rehab"]);
            if (p.has("motion")) return medical::analyze(p["motion"]);
            if (p.getBool("surfaces")) {
                auto data=Json::object();
                data.set("binary",Json::string(base64Encode(modeling::anatomy::referenceSurfaces())));
                return data;
            }
            return modeling::anatomy::atlasPreview(p);
        }};
}
} // namespace aiverse::editor
