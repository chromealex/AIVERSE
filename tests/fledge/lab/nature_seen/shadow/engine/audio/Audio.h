#pragma once
#include "../../lab_log.h"
#include <cmath>
#include <string_view>
#define AudioEngine AudioEngineLab
namespace nemi::audio {
using VoiceId = uint32_t; constexpr VoiceId kNoVoice = 0;
struct PlayParams { float volume = 1, pitch = 1; bool positional = false; float x = 0, y = 0, z = 0; float pan = 0; int variant = -1; float startAt = 0; int loop = -1; };
struct VoiceParams { float volume = NAN, pan = NAN, pitch = NAN; };
class AudioEngine {
public:
    VoiceId play(std::string_view n, const PlayParams& p) { lab::tag(6); lab::text(std::string(n)); lab::tag(p.positional); for (float v : {p.volume, p.pitch, p.x, p.y, p.z}) lab::f(v); return lab::handle(); }
    void setVoice(VoiceId v, const VoiceParams& p) { lab::tag(7); lab::whole(v); lab::f(p.volume); lab::f(p.pitch); }
    void setVoicePosition(VoiceId v, float x, float y, float z) { lab::tag(8); lab::whole(v); for (float q : {x, y, z}) lab::f(q); }
    void stop(VoiceId v, float s) { lab::tag(9); lab::whole(v); lab::f(s); }
};
}
