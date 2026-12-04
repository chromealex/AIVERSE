// NEREID presentation-only wave LOD policy. A device is not automatically
// approved merely because it is weak or supports GLSL ES 300.
#pragma once
#include "engine/gfx/GpuTier.h"
#include <array>
#include <string>
#include <string_view>

namespace aiverse::render {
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
inline NereidWaveLodMode parseNereidWaveLodMode(std::string_view value) {
    if(value.empty()||value=="auto")return NereidWaveLodMode::Auto;
    if(value=="1"||value=="on")return NereidWaveLodMode::ForceOn;
    if(value=="0"||value=="off")return NereidWaveLodMode::ForceOff;
    return NereidWaveLodMode::Invalid;
}
// Exact RHI device identities only. Populate after recorded native final-image
// and performance acceptance of this wave shader revision. The old Adreno
// result predates wave filtering, so no devices are approved yet.
struct NereidWaveLodApproval { std::string_view device; std::string_view evidence; };
inline constexpr std::array<NereidWaveLodApproval,0> kNereidWaveLodApprovals{};
inline bool nereidWaveLodAccepted(std::string_view device) {
    for(const auto& item:kNereidWaveLodApprovals)
        if(!item.device.empty()&&!item.evidence.empty()&&item.device==device)return true;
    return false;
}
inline NereidWaveLodDecision chooseNereidWaveLod(NereidWaveLodMode mode,
        bool gles,bool diagnostic,bool weakGpu,bool accepted) {
    using M=NereidWaveLodMode;using R=NereidWaveLodReason;
    if(!gles)return {mode,R::UnsupportedBackend,false};
    if(diagnostic)return {mode,R::DiagnosticShader,false};
    if(mode==M::ForceOff)return {mode,R::ForcedOff,false};
    if(mode==M::Invalid)return {mode,R::InvalidOverride,false};
    if(mode==M::ForceOn)return {mode,R::ForcedOn,true};
    if(!weakGpu)return {mode,R::FullQualityTier,false};
    if(!accepted)return {mode,R::AwaitingAcceptance,false};
    return {mode,R::AutoAccepted,true};
}
inline NereidWaveLodDecision chooseNereidWaveLodForDevice(NereidWaveLodMode mode,
        bool gles,bool diagnostic,const std::string& device) {
    return chooseNereidWaveLod(mode,gles,diagnostic,gfx::isWeakMobileGpu(device),
                              nereidWaveLodAccepted(device));
}
// Separate acceptance evidence: approving filtered waves is not approval
// of reduced optical detail, and promoting both requires combined A/B.
inline constexpr std::array<NereidWaveLodApproval,0> kNereidOpticsLodApprovals{};
inline NereidWaveLodDecision chooseNereidOpticsLodForDevice(NereidWaveLodMode mode,
        bool gles,bool diagnostic,const std::string& device) {
    bool accepted=false;
    for(const auto& item:kNereidOpticsLodApprovals)
        if(!item.device.empty()&&!item.evidence.empty()&&item.device==device)accepted=true;
    return chooseNereidWaveLod(mode,gles,diagnostic,gfx::isWeakMobileGpu(device),accepted);
}
// Individual approval cannot authorize the combined program. Both explicit
// ForceOn controls can still request it for a diagnostic acceptance run.
inline constexpr std::array<NereidWaveLodApproval,0> kNereidCombinedLodApprovals{};
inline bool nereidCombinedLodAccepted(std::string_view device) {
    for(const auto& item:kNereidCombinedLodApprovals)
        if(!item.device.empty()&&!item.evidence.empty()&&item.device==device)return true;
    return false;
}
inline void gateNereidCombinedLod(NereidWaveLodDecision& wave,
        NereidWaveLodDecision& optics,bool combinedAccepted) {
    using M=NereidWaveLodMode;using R=NereidWaveLodReason;
    if(!wave.requestProgram||!optics.requestProgram||combinedAccepted||
       (wave.mode==M::ForceOn&&optics.mode==M::ForceOn))return;
    // Prefer a diagnostic request over an automatic one. For two Auto
    // requests retain wave LOD, the established first-priority variant.
    auto& blocked=optics.mode==M::ForceOn?wave:optics;
    blocked.requestProgram=false;
    blocked.reason=R::CombinedAwaitingAcceptance;
}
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
inline const char* nereidWaveLodModeName(NereidWaveLodMode mode) {
    switch(mode){
        case NereidWaveLodMode::Auto:return "auto";
        case NereidWaveLodMode::ForceOn:return "force-on";
        case NereidWaveLodMode::ForceOff:return "force-off";
        default:return "invalid";
    }
}
inline const char* nereidWaveLodReasonName(NereidWaveLodReason reason) {
    using R=NereidWaveLodReason;
    switch(reason){
        case R::UnsupportedBackend:return "unsupported-backend";
        case R::DiagnosticShader:return "diagnostic-shader";
        case R::ForcedOff:return "forced-off";
        case R::InvalidOverride:return "invalid-override";
        case R::FullQualityTier:return "full-quality-tier";
        case R::AwaitingAcceptance:return "awaiting-native-acceptance";
        case R::AutoAccepted:return "auto-accepted";
        case R::ForcedOn:return "forced-on";
        case R::CombinedAwaitingAcceptance:return "awaiting-combined-acceptance";
    }
    return "unknown";
}
// Distinguish the startup decision from actual per-view eligibility.
inline const char* nereidWaveLodStatus(const NereidWaveLodDecision& decision,
        bool programReady,bool eligible) {
    if(!decision.requestProgram)return nereidWaveLodReasonName(decision.reason);
    if(!programReady)return "program-fallback";
    if(!eligible)return "quality-ineligible";
    return "active";
}
} // namespace aiverse::render
