// VIVID deterministic, bounded inter-guide strand collision (engine/fledge/hair_contacts.fdg): points of different strands push
// each other away. Roots stay. The pairs come in one order and share their push, so no strand is favoured.
#pragma once
#include "HumanGroom.h"
#include <span>

namespace nemi::vivid {
class GroomSelfCollision final {
public:
    static bool validate(const GroomSelfCollisionConfig& c) noexcept;
    // With a workspace its memory is used again. False for bad settings or places that are not finite.
    static bool resolve(std::span<GroomGuide> guides,const GroomSelfCollisionConfig& cfg,GroomSelfCollisionStats& stats,GroomPoints& workspace);
    static bool resolve(std::span<GroomGuide> guides,const GroomSelfCollisionConfig& cfg,GroomSelfCollisionStats& stats) {
        GroomPoints temporary;
        return resolve(guides,cfg,stats,temporary);
    }
};
} // namespace nemi::vivid
