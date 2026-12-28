#pragma once
// Models from a few numbers: houses, rooms, stairs, fences, trees, bushes and rocks. Written in Fledge (generators.fdg,
// buildings.fdg, plants.fdg). For building models, not for the render loop. Takes and gives JSON as docs/modeling.md
// describes it; numbers have five digits after the point at most.
#include "Curves.h"

namespace nemi::fledge {

// {"kinds":[{"id", "description", "styles", "parameters":[{"name", "default", "min", "max", ...}]}], ...}. A kind is known
// by its place in the list below, and so are its parameters.
std::string generatorKinds();

struct GeneratorSettings {
    std::vector<float> values;
    std::string failure; // empty: it worked
};

// The value of each parameter. `given` has one for each; for NaN the seed chooses, or it is the default if not `vary`.
GeneratorSettings generatorSettings(int kind, uint64_t seed, bool vary, std::span<const float> given);

// The seed of another of the same kind; the first, 0, has the seed itself.
uint64_t generatorVariant(uint64_t seed, int number);

// {"materials":[...],"nodes":[...]} for what generatorSettings gave. `way`: the path of a fence in x and z; empty for a
// straight one. Empty if the kind or the number of values is wrong.
std::string generateModel(int kind, uint64_t seed, std::span<const float> settings, std::span<const FlatPoint> way = {});

} // namespace nemi::fledge
