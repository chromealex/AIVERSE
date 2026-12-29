#pragma once
// Idle of VIVID presentation hosts (galleries, crowds, previews): the face (FaceIdle.h) and a looping head-turn / breathing clip for
// procedural busts that the shared Animator / sampleClip evaluate like any other clip. Presentation only.
#include "FaceIdle.h"
#include "HumanPreviewAnimation.h"
#include <cstdint>

namespace nemi::vivid {

// Looping idle for a procedural bust (generateHumanPreview): slow head turns
// with holds, a small nod, and breathing (chest/shoulder rise) on the named
// reference parts. Channels are emitted only for nodes that exist. `seed`
// varies phases. 24 s loop, 10 Hz keys.
render::AnimClip humanBustIdleClip(const render::Model& model,int headNode,std::uint32_t seed);

} // namespace nemi::vivid
