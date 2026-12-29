// VIVID bounded segment-to-segment groom collision (engine/fledge/hair_contacts.fdg): the lines between the points of different
// strands push each other away, also where their points are far from each other. When there are too many of them, nothing is moved.
#pragma once
#include "HumanGroom.h"
#include <span>

namespace nemi::vivid {
class GroomSegmentCollision final {
public:
    using Workspace=GroomPoints;
    static bool resolve(std::span<GroomGuide> guides,const GroomSelfCollisionConfig& cfg,GroomSelfCollisionStats& stats,Workspace& workspace);
    static bool resolve(std::span<GroomGuide> guides,const GroomSelfCollisionConfig& cfg,GroomSelfCollisionStats& stats) {
        Workspace temporary;
        return resolve(guides,cfg,stats,temporary);
    }
};
} // namespace nemi::vivid
