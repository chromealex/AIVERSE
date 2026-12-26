// The workshop of the contact sound demo: a physics scene whose objects are heard by what they are made of. No device here,
// so tests use the same code as the page.
#pragma once
#include "engine/audio/contact/PhysicsSound.h"
#include "engine/physics/Scene.h"
#include <array>
#include <memory>
#include <string>
#include <vector>

namespace aiverse::contactdemo {

inline constexpr std::array<const char*, 6> kMaterials{"steel", "glass", "wood", "stone", "plastic", "rubber"};
enum class Form : int { Bar, Plate, Ball, Crate, Count };
inline constexpr int kBars = 8, kMaxObjects = 28;
inline constexpr float kTable = .55f;                    // height of the bars of the instrument, m

class Workshop {
public:
    explicit Workshop(audio::AudioEngine& audio);
    struct Object { physics::BodyHandle body; int material; Form form; b3Vec3 size; float light = 0; };
    struct Ripple { b3Vec3 point; float age = 0, strength = 0; };

    void drop(int material, Form form, b3Vec3 above);    // falls from there
    bool hit(b3Vec3 from, b3Vec3 direction, float speed);        // a tap: the object under the ray is struck
    b3Vec3 ground(b3Vec3 from, b3Vec3 direction) const;  // where the ray meets the floor
    void play();                                         // balls fall on the bars one after another
    void tune(int material);                             // the bars are made of it
    void clear();
    void update(double seconds);

    int barMaterial() const { return barMaterial_; }
    float barLength(int i) const;                        // m: every bar is a note of the scale by its length alone
    const std::vector<Object>& objects() const { return objects_; }
    const std::array<Object, kBars>& bars() const { return bars_; }
    const std::vector<Ripple>& ripples() const { return ripples_; }
    const physics::Scene& scene() const { return *scene_; }
    const audio::contact::PhysicsSound& sound() const { return *sound_; }
    audio::contact::PhysicsSound::Played last() const { return last_; }     // the latest loud blow
    std::string lastMaterial() const;
    size_t blows() const { return blows_; }

private:
    void limit();
    std::unique_ptr<physics::Scene> scene_;
    std::unique_ptr<audio::contact::PhysicsSound> sound_;
    std::vector<Object> objects_;
    std::array<Object, kBars> bars_{};
    std::vector<Ripple> ripples_;
    audio::contact::PhysicsSound::Played last_;
    float lastAge_ = 10;
    double left_ = 0, song_ = -1;
    int next_ = 0, barMaterial_ = 0;
    uint32_t turn_ = 1;
    size_t blows_ = 0;
};

b3Vec3 barPlace(int i);

} // namespace aiverse::contactdemo
