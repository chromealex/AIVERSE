// The walls of a GameCore match for the sound: buildings (their "walls" or footprint) and the boxes of the map become the sound space, and
// a wall that falls or a gate that is gone changes what the player hears within a few frames.
// audio.json "propagation" (docs/sound-propagation.md). Presentation only: reads the simulation, never writes.
#pragma once
#include "engine/audio/propagation/SoundPropagation.h"
#include "engine/data/Json.h"
#include <memory>
#include <string>
#include <vector>

namespace aiverse {
class Simulation;
namespace audio { class AudioEngine; }
}

namespace aiverse::game {
struct Rules;

class GameAcoustics {
public:
    // Null without "propagation" in the bank. Throws std::runtime_error with the path of a bad value.
    static std::unique_ptr<GameAcoustics> make(const Json& bank, const Rules& rules);
    // A match begins: `map` is the file name without folders and extension, a key of "propagation.maps".
    void attach(audio::AudioEngine& audio, Simulation& sim, const std::string& map);
    void detach() { travel_.reset(); walls_.clear(); }
    void update(Simulation& sim, double dt);
    const audio::SoundPropagation* propagation() const { return travel_.get(); }

private:
    struct Kind { int surface = -1; float height = 3; };
    struct Wall { float x, z, width, depth, base, height; int surface; bool operator==(const Wall&) const = default; };
    std::vector<Wall> collect(Simulation& sim) const;
    void paint();
    std::vector<Kind> kinds_;               // by unit type
    float cell_ = 1, height_ = 6, reach_ = 60;
    std::string ground_ = "earth";
    Json config_, map_;
    std::vector<Wall> walls_;
    std::unique_ptr<audio::SoundPropagation> travel_;
    double wait_ = 0;
};

} // namespace aiverse::game
