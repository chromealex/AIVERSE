#pragma once
// Which sound of a game belongs to what happened: the table of `audio.json`, answers to events, orders and clicks, music of a fight and the ear
// of a camera. Written in Fledge: game_sounds.fdg, its rows have the same fields. Used by engine/view/game/GameAudio.cpp.
#include "engine/audio/GameAudio.h"

#include <array>
#include <functional>
#include <string>
#include <vector>

namespace nemi::fledge {

struct SoundVoice {
    double window = 2;
    int32_t weaponsFrom = 0, weapons = 0, abilitiesFrom = 0, abilities = 0;
    int32_t structure = false, flies = false;
    int32_t loop = audio::kNoSound; // while it is built
    int32_t again = audio::kNoSound, count = 3;
    int32_t inTurn = false, cycle = false;
};

struct SoundWeapon { int32_t attack = audio::kNoSound, hit = audio::kNoSound, end = audio::kNoSound; };

struct SoundNews {
    int64_t value = 0;
    int32_t event = 0;                      // GameEvent
    int32_t kind = -1, source = -1;         // of the unit and of the one that did it to the unit
    int32_t last = -1;                      // the weapon that the source used last
    int32_t mine = false, viewer = 0, player = 0;
};

struct SoundAnswer {
    enum How : int32_t { Nowhere, InWorld, AtPlace, InEar }; // InWorld: for those who see the place
    int32_t sound = audio::kNoSound;
    How how = Nowhere;
    int32_t above = false; // the unit flies
};

class SoundTable {
public:
    std::vector<SoundVoice> voices; // of the kinds of units
    bool loops = false;             // a kind has a sound while it is built

    // Gives what makes the file useless, or "". `find` gives the number of a sound.
    std::string read(const game::Rules&, const Json& bank, const std::function<int(const std::string&)>& find, std::vector<std::string>& warnings);
    int cue(int kind, game::Cue) const;
    int plain(game::Cue) const; // of the interface
    int missing(int64_t resource) const;
    int order(int kind, int command) const;
    int alarm(int kind, float heard, double quiet) const; // a unit of the player is hit, `quiet` seconds after the last alarm
    SoundAnswer answer(const SoundNews&) const;

    // The clip of the special sound for a click on a unit of this kind, kAny: the engine takes one; -1: the usual sound. `clips`: how many it has.
    static constexpr int kAny = 1000;
    int click(int kind, double time, int clips);
    void forgetClicks() { clicks_ = {}; }

private:
    struct Clicks {
        double last = -1e9;
        int32_t count = 0, kept = 0;
    };
    std::vector<int32_t> cues_, abilities_, lacking_;
    std::vector<SoundWeapon> weapons_;
    Clicks clicks_;
    std::array<double, 65> times_{};
};

float fightCooled(float heat, double seconds);
float fightLevel(float heat);
int fightMusic(float heat, double calm, bool fights); // 0: as it is, 1: music of a fight, 2: of a calm match
audio::ListenerPose cameraEar(const float target[3], const float eye[3], float usualDistance);

} // namespace nemi::fledge
