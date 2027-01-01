// Chest-mounted body camera motion for renderbench --walk (presentation only, no simulation state).
// Recipe: "walk": {"bodyCam": {...}} (all keys optional; absent block = the plain first-person look).
// Upstreamed from the external walk demo (#485, #486). Off for --capture stills, --still / ?still and the
// autopilot, so fixed-pose captures stay pixel-identical. NEMI_BODYCAM=0 turns it off too.
// It turns the steady first-person eye into a worn camera: the view follows the mouse through a short
// critically damped lag (the torso turns, not a gimbal), the gait drives a vertical dip on every footfall,
// a lateral sway once per stride and a matching roll, footfalls add a short pitch jolt, landings compress,
// breathing and small hand-held tremor keep it alive while standing still. Everything is a pure function of
// the walk state and presentation time, sampled once per rendered frame.
// The rules are in engine/fledge/bench_body.fdg.
#pragma once
#include "engine/render/CameraBehavior.h"
#include "engine/data/Json.h"
#include "engine/render/fledge/BenchWalk.h"
#include <cstdlib>

namespace nemi::bench {
struct WalkBodyCam : fledge::BenchBodyWay {
    bool enabled = false;
    fledge::BenchBodyState state;

    void configure(const Json& j, float walk) {
        const auto text = j.dump(-1);
        enabled = fledge::benchBodyWanted(text);
        state.seeded = false;
        if (const char* e = std::getenv("NEMI_BODYCAM"); e && *e == '0') enabled = false;
        if (enabled) fledge::benchBodyLoad(text, walk, *this);
    }

    // look: mouse look (turns); eye: interpolated eye position; velocity: character velocity (m/s);
    // moveX: strafe input [-1,1]; grounded: on the floor; flying: free fly (motion damped).
    render::Camera apply(const render::CameraLook& look, render::float3 eye, double dt,
                         render::float3 velocity, float moveX, bool grounded, bool flying) {
        const auto pose = fledge::benchBodyStep(state, *this, {dt, eye, velocity, look.yaw, look.pitch, moveX, grounded, flying});
        render::Camera cam = look.camera(pose.place);
        cam.setPose(pose.place, pose.turn);
        return cam;
    }
};
}  // namespace nemi::bench
