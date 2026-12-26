// Sound of a physics scene: every body with a material is heard when it hits, scrapes or rolls (docs/contact-sound.md).
// Listens to physics::Scene after its step and never writes to it. Presentation state only: nothing here is saved or replayed.
#pragma once
#include "engine/audio/Audio.h"
#include "engine/audio/contact/ContactSound.h"
#include "engine/physics/Scene.h"
#include <memory>

namespace aiverse::audio::contact {

struct PhysicsSoundConfig {
    int impactsPerTick = 6;       // the loudest blows of a tick are played
    int streams = 5;              // bodies that scrape or roll and are heard at once
    int rate = 48000;
    float volume = 1;
    Bus bus = Bus::Sfx;
    DistanceDef distance{Rolloff::Inverse, 3, 60, 1, 1, 1};
    size_t cache = 512;           // sounds kept for blows that repeat
};

class PhysicsSound {
public:
    explicit PhysicsSound(AudioEngine& audio, const PhysicsSoundConfig& config = {});
    ~PhysicsSound();
    PhysicsSound(const PhysicsSound&) = delete;
    PhysicsSound& operator=(const PhysicsSound&) = delete;

    // The body sounds like `material`; its shape comes from the scene unless given. `wall` > 0: hollow. The body needs
    // BodyDesc::hitEvents for blows. A static body is as good as endless
    // and only takes the blow; with a shape of its own it rings too. False: no such body, or its shape is too fine.
    bool bind(const physics::Scene& scene, physics::BodyHandle body, const Material& material, float wall = 0);
    bool bind(const physics::Scene& scene, physics::BodyHandle body, const Material& material, const Shape& shape);
    // Every body of the JSON scene that has "sound": "steel" or {"material": ..., "wall": metres}. Throws on a bad value.
    int bind(const physics::Scene& scene, const Json& json);
    void unbind(physics::BodyHandle body);
    void ground(const Material& material);   // of bodies that were not bound

    // After every Scene::step(): plays the blows and feeds the scraping.
    void update(const physics::Scene& scene);
    void stop();

    struct Played { physics::BodyHandle body = physics::kNoBody, other = physics::kNoBody; float speed = 0, decibels = 0; std::shared_ptr<const Clip> clip; };
    struct Stats { size_t bodies = 0, impacts = 0, skipped = 0, computed = 0, cached = 0, streams = 0; };
    const std::vector<Played>& played() const;   // of the last update
    const Stats& stats() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace aiverse::audio::contact
