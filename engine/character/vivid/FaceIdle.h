#pragma once
// What a face does by itself (engine/fledge/face_idle.fdg) and the faces to try a character with (engine/fledge/face_mix.fdg): blinks, eyes that
// jump and rest, small moves, moods. Functions of time and seed only, so frame-stepped captures reproduce. Presentation only.
#include "Face.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>

namespace nemi::vivid {

struct HumanIdleFaceSettings {
    std::uint32_t seed=1;
    bool saccades=true;
    bool expressions=false;          // cycle emotions and a short "talk" phrase
    float expressionPeriod=24.0f;    // seconds per full cycle, 12..120
    float expressionIntensity=0.85f; // 0..1
    // "Alive" idle (0 = the original fixed blink / saccade idle): natural blink timing (hashed intervals,
    // double and partial blinks, fast close / slow open), micro-saccades, lids that follow the gaze and a
    // relaxed upper-lid rest, plus slow small brow / mouth / cheek drift and breathing on the jaw.
    float microMotion=0.0f;          // 0..1 amplitude of the drift
    float lidRest=0.0f;              // 0..0.4 resting upper-lid lowering (0.1-0.15: relaxed, no stare)
    bool subtle=false;               // expression cycle only uses mild emotions (no surprise / anger / fear)
    bool valid() const noexcept {
        return std::isfinite(expressionPeriod)&&expressionPeriod>=12&&expressionPeriod<=120&&
               std::isfinite(expressionIntensity)&&expressionIntensity>=0&&expressionIntensity<=1&&
               std::isfinite(microMotion)&&microMotion>=0&&microMotion<=1&&
               std::isfinite(lidRest)&&lidRest>=0&&lidRest<=0.4f;
    }
};

float humanIdleHash(std::uint32_t seed,std::uint32_t index) noexcept;                    // 0..1
std::array<float,2> humanIdleGaze(float time,std::uint32_t seed) noexcept;               // to the side and up, -1..1
float humanIdleBlink(float time) noexcept;                                               // 0 open .. 1 closed, two in 6 s
float humanIdleNaturalBlink(float time,std::uint32_t seed) noexcept;
float humanIdleDrift(float time,std::uint32_t seed,std::uint32_t channel) noexcept;      // -1..1
std::array<float,2> humanIdleMildMood(float time,const HumanIdleFaceSettings& s) noexcept; // happy, sad
// Writes blink and gaze into the Tracking layer, the expression cycle into the Emotion and Speech layers. The caller then
// advances/snaps the controller and feeds frame() to the shape binding and HumanRigBinding.
bool humanIdleFace(FaceController& face,float time,const HumanIdleFaceSettings& s) noexcept;

// Test expressions for checking how a sculpted/blended face deforms: morph weights layered over the clip pose; "talk" cycles
// visemes. Models without those morph targets are left unchanged.
inline constexpr std::array<const char*,8> humanPreviewExpressions={"idle","smile","laugh","surprise","anger","sad","disgust","talk"};
bool humanPreviewExpressionKnown(std::string_view id);
FaceFrame humanPreviewExpressionFrame(std::string_view expression,float time);
// The way between two of them, `since` seconds after the change began.
FaceFrame humanExpressionBetween(const FaceFrame& from,const FaceFrame& to,float since) noexcept;

} // namespace nemi::vivid
