#pragma once
#include "Anatomy.h"
#include "engine/character/vivid/HumanDNA.h"

namespace aiverse::modeling::anatomy {
struct Posture {
    float armDegrees = 0, elbowDegrees = 0, kneeDegrees = 0;
    float breath = 0, headDegrees = 0, tremorDegrees = 0;
};
// The graph and clip are portable Modeling data. phase 0 is rest, 1 is the target.
Json rigDocument(const Catalog&,const View&,const vivid::HumanDNA&,const Posture&);
Pose evaluateRig(const Model&,const Json& graph,float phase);
Json inspectRig(const Json& doc,float phase = 1);
} // namespace aiverse::modeling::anatomy
