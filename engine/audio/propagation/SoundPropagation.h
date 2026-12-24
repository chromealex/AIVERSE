// Keeps the sound field of an AudioEngine up to date while the listener walks and the level changes. One per level, main thread.
//
//   SoundPropagation travel(audio, {.corner = {-20, 0, -20}, .cell = .5f, .size = {80, 8, 80}});
//   travel.space().box(...);                 // walls; a door: space().open(...) and box(...) again
//   travel.update();                         // every frame, after setListener(): does a slice of the search when needed
#pragma once
#include "SoundSpace.h"
#include <array>
#include <string>

namespace aiverse { class Json; }
namespace aiverse::audio {
class AudioEngine;

struct SoundSpaceConfig {
    SoundPoint corner{-32, 0, -32};
    float cell = .5f;
    std::array<int, 3> size{128, 8, 128};
    float reach = 60;             // longest way in metres
    int slice = 3000;             // cells per update: one to two milliseconds
};

class SoundPropagation {
public:
    SoundPropagation(AudioEngine& audio, const SoundSpaceConfig& config);
    ~SoundPropagation();          // the engine goes back to straight lines
    SoundPropagation(const SoundPropagation&) = delete;
    SoundPropagation& operator=(const SoundPropagation&) = delete;

    SoundSpace& space() { return space_; }
    const SoundSpace& space() const { return space_; }
    bool update();                // true: a new field went to the engine
    void finish();                // everything at once: a level that just loaded, tests
    bool ready() const { return !solver_.running() && madeFor_ == space_.version(); }

private:
    AudioEngine& audio_;
    SoundSpaceConfig config_;
    SoundSpace space_;
    SoundFieldSolver solver_;
    uint64_t madeFor_ = 0, solving_ = 0;
    std::array<int, 3> madeAt_{-1, -1, -1};
};

// {"cell": 0.5, "corner": [x, y, z], "size": [w, h, d] metres, "reach": 60, "boxes": [{"at": [x, y, z], "size": [w, h, d], "yaw": 0,
// "surface": "brick"}], "openings": [{"at", "size", "yaw"}]}. Throws std::runtime_error with the path of a bad value.
SoundSpaceConfig soundSpaceConfig(const Json& j, const std::string& path);
void paintSoundSpace(SoundSpace& space, const Json& j, const std::string& path);

} // namespace aiverse::audio
