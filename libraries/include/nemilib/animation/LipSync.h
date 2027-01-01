#pragma once
// lip-sync: viseme tracks for talking faces (presentation only, float math). Two sources:
// - Audio: analyseSpeech splits mono PCM into frames, measures loudness (RMS), zero-crossing rate and a high/low band
//   energy ratio, and picks a viseme per frame: silence, closed lips (Mbp) on short dips between voiced frames,
//   fricatives (Fv) for noisy high-band frames, open vowels (Aa / Oh / Ee) by loudness and brightness.
// - Text: visemesFromText maps letters and digraphs to visemes and spreads them over the line's duration (dialogue
//   without recorded audio, or as a fallback).
// Both return keys (time, viseme, weight) smoothed with attack/release; sampleVisemes gives the weights at a time for
// the face rig. The Viseme order matches engine/character/vivid/Face.h (Silence, Aa, Ee, Oh, Fv, Mbp): pass
// `static_cast<vivid::Viseme>(key.viseme)` to Face::setViseme.
// The work is in engine/fledge/lipsync.fdg, in double precision.
#include "engine/animation/fledge/Figures.h"
#include <array>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>
namespace nemi::lib::animation {
enum class LipViseme:uint8_t {Silence,Aa,Ee,Oh,Fv,Mbp};
inline constexpr int kLipVisemes=6;
struct VisemeKey {double time=0,weight=0;LipViseme viseme=LipViseme::Silence;};
struct LipSyncConfig {float frameSeconds=0.02f,silenceRms=0.02f,loudRms=0.2f,fricativeZcr=0.25f,brightRatio=1.2f,darkRatio=0.6f,closeGapSeconds=0.06f,attack=0.04f,release=0.08f;};
inline bool valid(const LipSyncConfig& c){return c.frameSeconds>0.001f&&c.frameSeconds<0.5f&&c.silenceRms>=0&&c.loudRms>c.silenceRms&&c.fricativeZcr>0&&c.attack>0&&c.release>0;}

inline std::vector<VisemeKey> visemeKeys(const std::vector<fledge::LipKey>& from) {
    std::vector<VisemeKey> keys;
    keys.reserve(from.size());
    for(const auto& k:from)keys.push_back({k.time,k.weight,LipViseme(k.mouth)});
    return keys;
}
inline std::vector<VisemeKey> analyseSpeech(std::span<const float> pcm,int sampleRate,const LipSyncConfig& c={}) {
    if(!valid(c))return {};
    return visemeKeys(fledge::lipsFromSound(pcm,sampleRate,{c.frameSeconds,c.silenceRms,c.loudRms,c.fricativeZcr,c.brightRatio,c.darkRatio,c.closeGapSeconds,c.attack,c.release}));
}
// Latin text; letters are weighted (vowels longer), punctuation adds pauses. duration in seconds.
inline std::vector<VisemeKey> visemesFromText(std::string_view text,float duration) {
    return visemeKeys(fledge::lipsFromText(text,duration));
}
// Blend weights of every viseme at `time`: a key holds, then blends into the next one over its last 60 ms.
inline std::array<float,kLipVisemes> sampleVisemes(std::span<const VisemeKey> keys,double time) {
    std::vector<fledge::LipKey> list;
    list.reserve(keys.size());
    for(const auto& k:keys)list.push_back({k.time,k.weight,int32_t(k.viseme)});
    return fledge::lipsAt(list,time);
}
}
