// One signal of a game that an effect answers, for the presentation only. What becomes of signals: engine/fledge/fx_signals.fdg.
#pragma once
#include "engine/render/Math3D.h"
#include <cstdint>

namespace nemi::fx {
using render::float3;
using render::float4;

struct SpectraFxCue {
    enum class Action : uint8_t { Play, Move, Stop, Kill };
    uint32_t id = 0; // what it means, a number of the game
    Action action = Action::Play;
    uint64_t key = 0; // of a lasting effect, made from an entity and its generation; 0 plays once
    float3 position{};
    float3 direction{0, 1, 0};
    float scale = 1;
    float4 tint{1, 1, 1, 1};
};

} // namespace nemi::fx
