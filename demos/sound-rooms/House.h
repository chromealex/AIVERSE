// The house of the sound propagation demo: four rooms, a corridor, a yard, three things that sound and somebody who listens.
// No device here, so tests use the same code as the page. What is reckoned is in demos/shared/fledge/house.fdg.
#pragma once
#include "engine/audio/Audio.h"
#include "engine/audio/propagation/SoundPropagation.h"
#include <array>
#include <memory>
#include <vector>

namespace nemi::roomsdemo {
using audio::SoundPoint;
inline constexpr float kEar = 1.6f;
// Rows of house.fdg.
struct Wall { float x, z, width, depth; };                                        // centre and size, metres
struct Door { float x, z, alongX, open, swing; };                                 // alongX, open: 0 or 1
struct Source { SoundPoint at; float beat = 0; };                                 // radio, anvil, water; beat: 1 at a sound, falls to 0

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
    std::vector<Source> sources() const;
    const audio::SoundField* field() const { return field_.get(); }          // null: straight lines
    audio::SoundPath path(int source) const;
    int material() const { return material_; }
    bool isStraight() const { return straight_; }
    SoundPoint ear() const { return {who_.x, kEar, who_.z}; }
    float x() const { return who_.x; }
    float z() const { return who_.z; }
    float yaw() const { return who_.yaw; }
    float stride() const { return who_.stride; }
    bool walking() const { return who_.walks != 0; }
    void finish();                            // the search at once: tests, first frame

private:
    void paint();
    void step(float seconds);
    void ring(int source, const char* sound, float volume, float pitch = 1);
    void listen();
    SoundPoint at(int source) const;
    audio::AudioEngine& audio_;
    std::unique_ptr<audio::SoundPropagation> travel_;
    std::shared_ptr<const audio::SoundField> field_;
    std::vector<Wall> walls_;
    std::vector<Door> doors_;
    std::vector<float> places_, beats_;
    int material_ = 0;
    bool straight_ = false;
    struct { float x = -4.4f, z = 2.6f, yaw = 0, stride = 0, goalX = 0, goalZ = 0, walks = 0; } who_;
    std::array<double, 3> clock_{};           // to the next note, to the next blow, notes until now
    audio::VoiceId water_ = audio::kNoVoice;
};

} // namespace nemi::roomsdemo
