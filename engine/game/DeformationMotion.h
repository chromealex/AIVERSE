#pragma once
#include "engine/core/Archive.h"
#include "engine/data/Json.h"

namespace aiverse::game {
// Transform carries the position. Native handles stay with the host.
struct DeformationMotion {
    Vec3 rotation{},linear{},angular{};
    Real scalar=Real::fromInt(1);
    bool asleep=false;
    friend void io(Archive& a,DeformationMotion& m){
        a(m.rotation,m.linear,m.angular,m.scalar,m.asleep);
    }
};
inline bool dynamicDeformationMesh(const Json& recipe){
    return recipe.getBool("box3dMesh")&&recipe.getBool("collision",true)&&recipe.getBool("box3dDynamic");
}
} // namespace aiverse::game
