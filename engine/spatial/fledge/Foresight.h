#pragma once
// What a player's machine foresees in the world of the server, over foresight.fdg. The numbers are those of Box3D on every machine,
// except sines of a yaw and the fading, which only guess or show.
#include "engine/spatial/FloatVector.h"
#include <cstdint>

namespace nemi::fledge {
struct Turned {
    float x = 0, y = 0, z = 0, w = 1; // a rotation, as b3Quat
};
struct Stand {
    render::float3 at;
    Turned turn;
};

Turned unitTurn(const Turned& turn);
// The speed of turning that gets from one rotation to the other.
render::float3 turnSpeed(const Turned& from, const Turned& to, float seconds);
// The next moment of a body that nothing stops.
Stand onward(const Stand& now, render::float3 speed, render::float3 turning, float seconds);

struct Bulk {
    float mass, extent;
};
Bulk bodyBulk(int shape, render::float3 size, float density); // 0 a box (sides), 1 a ball (radius), 2 a capsule (radius, half height)

// Somebody else keeps walking and turning as now: what they would press, and the turn in one tick.
struct Steps {
    float right, ahead;
    int32_t run;
};
Steps guessedSteps(render::float3 speed, float yaw, float walk, float run);
float guessedTurn(float yaw, float before, int ticks);

// A wrong guess: the picture of a body stays where it was and slips to the body later.
struct Slip {
    Stand off;
    int32_t wrong; // by more than a centimetre
};
Slip slipped(const Stand& off, const Stand& before, const Stand& now);
Stand slipFaded(const Stand& off, float ms);
struct Sight {
    Stand stand;
    int32_t seen; // closer to the centre than `reach`
};
Sight bodySight(const Stand& told, const Stand& body, const Stand& off, render::float3 centre, float reach);

// Where a push in front of somebody goes.
struct Shove {
    render::float3 centre, ahead, way;
};
Shove shoveFrom(render::float3 at, float yaw, float reach, float height);
// A lift goes from `start` by `way` and back in `period` seconds.
render::float3 liftAt(render::float3 start, render::float3 way, float period, uint64_t tick, float dt);
} // namespace nemi::fledge
