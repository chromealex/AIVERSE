// The house of the sound propagation demo: four rooms, a corridor, a yard, three things that sound and somebody who listens.
// No device here, so tests use the same code as the page.
#pragma once
#include "engine/audio/Audio.h"
#include "engine/audio/propagation/SoundPropagation.h"
#include <array>
#include <memory>
#include <vector>

namespace aiverse::roomsdemo {
using audio::SoundPoint;
inline constexpr float kWallHeight = 2.8f, kThick = .25f, kEar = 1.6f;
inline constexpr std::array<const char*, 4> kWalls{"concrete", "wood", "glass", "curtain"};
struct Wall { float x, z, width, depth; };                                        // centre and size, metres
struct Door { float x, z; bool alongX; bool open; float swing; };
struct Source { const char* name; SoundPoint at; float beat = 0; };               // beat: 1 at a sound, falls to 0
inline constexpr float kDoorWide = 1.3f;

class House {
public:
    explicit House(audio::AudioEngine& audio);
    ~House();
    void update(double seconds);
    void walkTo(float x, float z);
    void door(int i);                         // opens or shuts
    void walls(int material);
    void straight(bool on);                   // true: sound knows no walls, for comparison
    // The ray of a click: the door it meets, -1 for none.
    int doorAt(SoundPoint from, SoundPoint direction) const;

    const std::vector<Wall>& wallList() const { return walls_; }
    const std::vector<Door>& doors() const { return doors_; }
    const std::vector<Source>& sources() const { return sources_; }
    const audio::SoundField* field() const { return field_.get(); }          // null: straight lines
    audio::SoundPath path(int source) const;
    int material() const { return material_; }
    bool isStraight() const { return straight_; }
    SoundPoint ear() const { return {x_, kEar, z_}; }
    float x() const { return x_; }
    float z() const { return z_; }
    float yaw() const { return yaw_; }
    float stride() const { return stride_; }
    bool walking() const { return walking_; }
    void finish();                            // the search at once: tests, first frame

private:
    void paint();
    void step(float seconds);
    void ring(Source& s, const char* sound, float volume, float pitch = 1);
    audio::AudioEngine& audio_;
    std::unique_ptr<audio::SoundPropagation> travel_;
    std::shared_ptr<const audio::SoundField> field_;
    std::vector<Wall> walls_;
    std::vector<Door> doors_;
    std::vector<Source> sources_;
    int material_ = 0;
    bool straight_ = false, walking_ = false;
    float x_ = -4.4f, z_ = 2.6f, yaw_ = 0, stride_ = 0, goalX_ = 0, goalZ_ = 0;
    double song_ = 0, strike_ = 0;
    int note_ = 0;
    audio::VoiceId water_ = audio::kNoVoice;
};

} // namespace aiverse::roomsdemo
