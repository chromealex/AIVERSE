// Kinetic touch scrolling for UI boxes (RmlUi overflow: auto / scroll): the gesture part.
//
// A finger that moves less than `slop` stays a tap (the press goes to the widget under it). Past the slop the
// gesture becomes a pan: the box follows the finger 1:1 and the press is cancelled, so a swipe over a button
// never clicks it. On release the recent finger velocity becomes a fling that slows down with exponential
// friction, as on iOS / Android. A new touch during a fast fling stops it and is not a tap.
//
// Input arrives as InputFlow action values (UiLayer's "UI.TouchScroll" context); this class keeps no device
// state and never reads platform events. Presentation only: nothing here reaches simulation.
//
// The calculation is engine/fledge/ui_touch.fdg; this class keeps its numbers.
#pragma once

#include <array>
#include <cstdint>

namespace nemi::ui {

struct TouchScrollConfig {
    float slop = 8;                // logical px a finger may move before a tap turns into a pan
    float friction = 2.6f;         // fling velocity decays as exp(-friction * t); 2.6 ≈ a 1.5 s glide to rest
    float minFlingSpeed = 120;     // px/s: slower releases just stop
    float maxFlingSpeed = 7000;    // px/s: one wild flick doesn't throw the list into orbit
    float stopSpeed = 12;          // px/s: a fling below this ends
    float velocityWindow = 0.1f;   // s: release velocity is measured over the last 100 ms of motion
    float releasePause = 0.08f;    // s: a finger that rested this long before lifting doesn't fling (covers a 15 fps frame)
    float catchSpeed = 220;        // px/s: a touch during a fling faster than this only catches the list
};

class TouchScroll {
public:
    enum class Phase { Idle, Pending, Panning, Flinging };
    struct Vec { float x = 0, y = 0; };

    explicit TouchScroll(TouchScrollConfig cfg = {}) : cfg_(cfg) {}

    const TouchScrollConfig& config() const { return cfg_; }
    Phase phase() const { return Phase(words_[0]); }
    bool panning() const { return phase() == Phase::Panning; }
    bool flinging() const { return phase() == Phase::Flinging; }
    Vec velocity() const { return {now_[2], now_[3]}; }

    // Finger down at time t (seconds). Returns true when the touch only caught a running fling: the caller
    // must not deliver it as a tap.
    bool begin(double t);
    bool caughtFling() const { return words_[3] != 0; }

    // Finger motion since the previous call. While pending, returns {} until the slop is crossed; the call that
    // crosses it switches to Panning and returns the whole accumulated motion so the content doesn't lag behind
    // the finger. While panning, returns the motion itself. The caller applies it (content moves with -delta).
    Vec move(float dx, float dy, double t);
    // The accumulated motion since begin(), in logical px.
    Vec total() const { return {now_[0], now_[1]}; }

    // Finger up. A pan turns into a fling when the finger was still moving; returns true if it did.
    bool end(double t);
    // Touch cancelled by the system or a capture change: no fling, no tap.
    void cancel() { words_[0] = 0; now_[2] = now_[3] = 0; }

    // Advances a fling by dt seconds and returns the finger-equivalent motion for this frame (exact integral of the
    // decaying velocity, so frame rate doesn't change how far a fling goes). Returns {} when not flinging.
    Vec step(float dt);
    // The content hit its edge (or was taken over): end the fling.
    void stop() { if (flinging()) words_[0] = 0; now_[2] = now_[3] = 0; }

    // Total distance a fling with this initial speed travels: v / friction.
    float flingDistance(float speed) const { return speed / cfg_.friction; }

private:
    TouchScrollConfig cfg_;
    std::array<int32_t, 4> words_{};    // phase, samples kept, the next one, caught a fling
    std::array<float, 4> now_{};        // the motion since begin(), the velocity
    std::array<double, 17> times_{};    // of the last motion, then of the samples
    std::array<float, 32> spots_{};     // the samples
};

} // namespace nemi::ui
