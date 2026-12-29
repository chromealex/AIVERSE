#include "DeformationCollision.h"
#include "ProjectileEvents.h"
// Ordered projectile programs on flat maps and planetary surfaces. All structural ECS edits occur outside world.each.
#include "Internal.h"
#include "engine/mechanics/EcsOrderedImpactSystems.h"
#include "ProjectileWalls.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <optional>

namespace nemi::game {
using namespace detail;
namespace {


}

const ProjectileFlight* GameCore::projectileFlight(const Projectile& p) const {
    if (p.effList >= 0) {
        if (size_t(p.effList)>=rules_->payloads.size() || p.effIndex<0 || size_t(p.effIndex)>=rules_->payloads[size_t(p.effList)].size()) return nullptr;
        return &rules_->payloads[size_t(p.effList)][size_t(p.effIndex)].delivery.flight;
    }
    if (p.weapon <= -2) {   // bullet perks (rules "progression"): the weapon's program + the shooter's bullet modifiers
        const auto* pg = rules_->progression.get();
        const int v = -2 - p.weapon;
        if (!pg || size_t(v) >= pg->variants.size() || pg->variants[size_t(v)].type != p.sourceType) return nullptr;
        return &pg->variants[size_t(v)].flight;
    }
    if (p.sourceType>=rules_->types.size() || p.weapon<0 || size_t(p.weapon)>=rules_->types[p.sourceType].weapons.size()) return nullptr;
    return &rules_->types[p.sourceType].weapons[size_t(p.weapon)].flight;
}

}
