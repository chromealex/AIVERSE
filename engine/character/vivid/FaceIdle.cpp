#include "FaceIdle.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
IdleFace given(const HumanIdleFaceSettings& s) {
    IdleFace out{};
    out.period=s.expressionPeriod;
    out.strength=s.expressionIntensity;
    out.motion=s.microMotion;
    out.lids=s.lidRest;
    out.seed=std::int32_t(s.seed);
    out.glances=s.saccades;
    out.moods=s.expressions;
    out.mild=s.subtle;
    return out;
}
}
float humanIdleHash(std::uint32_t seed,std::uint32_t index) noexcept {
    return nemi_fdg_idle_hash(seed,std::int64_t(index));
}
std::array<float,2> humanIdleGaze(float time,std::uint32_t seed) noexcept {
    const auto g=nemi_fdg_idle_glance(time,seed);
    return {g.side,g.up};
}
float humanIdleBlink(float time) noexcept {return nemi_fdg_idle_blink(time);}
float humanIdleNaturalBlink(float time,std::uint32_t seed) noexcept {return nemi_fdg_idle_natural_blink(time,seed);}
float humanIdleDrift(float time,std::uint32_t seed,std::uint32_t channel) noexcept {
    return nemi_fdg_idle_drift(time,seed,std::int32_t(channel));
}
std::array<float,2> humanIdleMildMood(float time,const HumanIdleFaceSettings& s) noexcept {
    const auto g=nemi_fdg_idle_mild_mood(time,given(s));
    return {g.side,g.up};
}
bool humanIdleFace(FaceController& face,float time,const HumanIdleFaceSettings& s) noexcept {
    if(!s.valid()||!std::isfinite(time))return false;
    const SmallMemory memory;
    nemi_fdg_face_idle(items(face.wishes()),items(face.wished()),time,given(s));
    return true;
}
bool humanPreviewExpressionKnown(std::string_view id) {
    return std::find(humanPreviewExpressions.begin(),humanPreviewExpressions.end(),id)!=humanPreviewExpressions.end();
}
FaceFrame humanPreviewExpressionFrame(std::string_view expression,float time) {
    FaceFrame out;
    const SmallMemory memory;
    nemi_fdg_face_try(fledge::detail::given(expression),time,items(std::span(out.values)));
    return out;
}
FaceFrame humanExpressionBetween(const FaceFrame& from,const FaceFrame& to,float since) noexcept {
    FaceFrame out;
    const SmallMemory memory;
    nemi_fdg_face_cross(items(std::span(from.values)),items(std::span(to.values)),since,items(std::span(out.values)));
    return out;
}
}
