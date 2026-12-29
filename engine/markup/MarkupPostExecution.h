#pragma once
// Camera-local PRISMA execution diagnostics; no pixel ownership inference.
#include "MarkupFrameKey.h"
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::markup {
struct PostEffectExecution {
    std::string id;
    bool authored=false,requested=false,prepared=false,encoded=false,degraded=false;
};
bool postEffectId(std::string_view id) noexcept;
struct PostExecution {
    FrameKey frame{};
    std::uint64_t viewId=0,sequence=0;
    std::uint32_t sourceWidth=0,sourceHeight=0;
    unsigned quality=0,compositorPasses=0;
    bool sceneReady=false,hdr=false,compositeEncoded=false,toneMapping=false,manualExposure=false;
    bool graphFallback=false,reactiveAccepted=false,velocityAccepted=false,truncated=false;
    float manualEV=0;
    std::vector<PostEffectExecution> effects;
    static constexpr std::size_t MaxEffects=64;
    bool matches(FrameKey current)const noexcept;
    void add(PostEffectExecution e) {
        if(effects.size()>=MaxEffects||!postEffectId(e.id)){truncated=true;return;}
        effects.push_back(std::move(e));
    }
};
// Called after the owner's resolve; a previous report must not be relabelled.
inline bool postExecutionMatches(FrameKey capture,std::uint64_t expectedView,std::uint64_t priorSequence,
        std::uint64_t reportedView,std::uint64_t reportedSequence,std::uint64_t reportedSerial,
        int outputWidth,int outputHeight) noexcept {
    return capture.valid()&&expectedView&&reportedView==expectedView&&reportedSequence&&
        reportedSequence!=priorSequence&&reportedSerial==capture.serial&&outputWidth==int(capture.width)&&
        outputHeight==int(capture.height);
}
std::optional<std::string> postExecutionReport(FrameKey current,const PostExecution& p);
} // namespace nemi::markup
