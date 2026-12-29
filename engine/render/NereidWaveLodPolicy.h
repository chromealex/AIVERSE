// NEREID presentation-only wave LOD policy. A device is not automatically
// approved merely because it is weak or supports GLSL ES 300. The rules are engine/fledge/water_looks.fdg (fledge/WaterRules.cpp).
#pragma once
#include "engine/gfx/GpuTier.h"
#include <string>
#include <string_view>

namespace nemi::render {
enum class NereidWaveLodMode { Auto, ForceOn, ForceOff, Invalid };
enum class NereidWaveLodReason {
    UnsupportedBackend, DiagnosticShader, ForcedOff, InvalidOverride,
    FullQualityTier, AwaitingAcceptance, AutoAccepted, ForcedOn, CombinedAwaitingAcceptance
};
struct NereidWaveLodDecision {
    NereidWaveLodMode mode=NereidWaveLodMode::Auto;
    NereidWaveLodReason reason=NereidWaveLodReason::UnsupportedBackend;
    bool requestProgram=false;
};
NereidWaveLodMode parseNereidWaveLodMode(std::string_view value);
// Exact RHI device identities only, with recorded native final-image and
// performance acceptance of this wave shader revision. None are approved yet.
bool nereidWaveLodAccepted(std::string_view device);
NereidWaveLodDecision chooseNereidWaveLod(NereidWaveLodMode mode,
        bool gles,bool diagnostic,bool weakGpu,bool accepted);
NereidWaveLodDecision chooseNereidWaveLodForDevice(NereidWaveLodMode mode,
        bool gles,bool diagnostic,const std::string& device);
// Separate acceptance evidence: approving filtered waves is not approval
// of reduced optical detail, and promoting both requires combined A/B.
NereidWaveLodDecision chooseNereidOpticsLodForDevice(NereidWaveLodMode mode,
        bool gles,bool diagnostic,const std::string& device);
// Individual approval cannot authorize the combined program. Both explicit
// ForceOn controls can still request it for a diagnostic acceptance run.
bool nereidCombinedLodAccepted(std::string_view device);
// Prefers a diagnostic request over an automatic one. Of two Auto
// requests the waves stay, the established first-priority variant.
void gateNereidCombinedLod(NereidWaveLodDecision& wave,
        NereidWaveLodDecision& optics,bool combinedAccepted);
struct NereidMobileLodSelection { bool wave=false,optics=false; };
// At most one successful program is retained. If the combined candidate
// fails, preserve an independently requested feature when possible.
template<class TryProgram>
NereidMobileLodSelection selectNereidMobileLodProgram(bool wave,bool optics,TryProgram&& attempt) {
    if(wave&&optics&&attempt(true,true))return {true,true};
    if(wave&&attempt(true,false))return {true,false};
    if(optics&&attempt(false,true))return {false,true};
    (void)attempt(false,false);
    return {};
}
const char* nereidWaveLodModeName(NereidWaveLodMode mode);
const char* nereidWaveLodReasonName(NereidWaveLodReason reason);
// Distinguish the startup decision from actual per-view eligibility.
inline const char* nereidWaveLodStatus(const NereidWaveLodDecision& decision,
        bool programReady,bool eligible) {
    if(!decision.requestProgram)return nereidWaveLodReasonName(decision.reason);
    if(!programReady)return "program-fallback";
    if(!eligible)return "quality-ineligible";
    return "active";
}
} // namespace nemi::render
