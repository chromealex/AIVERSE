#pragma once
// The sounds of a game in a build, for tools/audiopack: the codec of each file that audio.json names, the names of the new files, the
// bank with them and the report. Written in Fledge (audio_bank.fdg). A bank is JSON text; what is wrong in it throws
// std::runtime_error.
#include <cstdint>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

struct AudioChoice {
    int32_t sounds, music; // codecs: keep, pcm, adpcm, vorbis
    float soundQuality, musicQuality;
    int32_t maxRate, mono;
    float longSound; // seconds
    int32_t lossy;
};

struct AudioFile {
    int32_t codec, longCodec;
    float quality, longQuality;
    int32_t mono, music, forced, repeats;
};

struct AudioPlan {
    std::vector<std::string> paths; // sorted
    std::vector<AudioFile> files;
    std::vector<std::string> warnings;
};

AudioChoice audioChoice(const std::string& bank, std::string_view profile);
AudioPlan audioPlan(const std::string& bank, const AudioChoice& choice);
int audioCodec(std::string_view name); // -1: there is none
bool isLossyAudio(std::string_view path, std::string_view bytes);
std::string audioFileName(std::string_view path, int codec, bool codecToo);
std::string bankWithNames(const std::string& bank, const std::map<std::string, std::string>& names);

std::string audioLabel(int codec, float quality, bool mono, int rate);
struct AudioReport {
    std::vector<std::string> from, to, labels;
    std::vector<int64_t> sizes; // before and after, for each file
    std::vector<std::string> warnings;
};
std::string audioReport(const AudioReport& report);

} // namespace nemi::fledge
