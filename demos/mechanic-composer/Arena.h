// The page without its pictures: a sentence becomes a plan (engine/playtest/MechanicComposer.h), and the chosen part of it is
// played in two matches side by side, without it and with it (engine/game/MechanicTrial.h).
#pragma once
#include "demos/shared/Shapes.h"
#include "engine/game/MechanicTrial.h"
#include <array>
#include <memory>

namespace aiverse::composerdemo {
struct Body {                              // a unit between two ticks, metres from the centre of the field
    std::string type;
    demo::float3 at{};
    float yaw = 0, stride = 0, health = 1, shield = 0;
    int player = 1;
    bool hidden = false;                   // invisible to its foes
    std::vector<std::string> effects;      // of the mechanic, running on it now
};
struct Match {
    std::vector<Body> bodies;
    std::vector<demo::float3> shots;
    float burst = -1, burstRadius = 0;     // seconds since the last pulse, ability or death; -1: none
    demo::float3 burstAt{};
    double value = 0;                      // of the measure so far
};

class Arena {
public:
    Arena();
    // Reads and plays the text. False: `status()` holds the reason, the matches stay.
    bool compose(const std::string& text);
    void show(int part);                   // which part of the plan the matches are about
    void update(double seconds);
    const std::array<Match, 2>& matches() const { return matches_; }      // without, with
    const playtest::MechanicPart& part() const { return plan_.parts[size_t(shown_)]; }
    int shown() const { return shown_; }
    // {ok, error, parts: [{effect, trigger, type, systems, components, measure, with, without, pass}], changes, unknown}
    const Json& status() const { return status_; }
    static const Json& rules();

private:
    struct Track { Vec3 before{}, now{}; float yaw = 0, stride = 0; };
    struct Side { std::unique_ptr<game::MechanicStage> stage; std::map<uint64_t, Track> tracks; };
    void restart();
    void tick(int side);
    void picture(int side, float part);
    playtest::MechanicPlan plan_;
    Json others_;                          // the rules with every part but the shown one
    std::array<Side, 2> sides_;
    std::array<Match, 2> matches_;
    Json status_;
    int shown_ = 0;
    double clock_ = 0, rest_ = 0;
};
} // namespace aiverse::composerdemo
