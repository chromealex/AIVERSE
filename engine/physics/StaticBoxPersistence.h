#pragma once
#include "engine/physics/StaticBoxReference.h"
#include "engine/sim/PersistentEcs.h"

namespace nemi::physics {
inline constexpr char kStaticBoxAssetSchema[]="aiverse.physics.static-box-asset-ref";
inline void io(nemi::Archive& archive,StaticBoxAssetRef& ref) {
    transferStaticBoxRef(archive,ref);
}
inline void registerStaticBoxAssetRefs(nemi::PersistentEcsRegistry& registry,nemi::World& world) {
    registry.registerComponent<StaticBoxAssetRef>(world,kStaticBoxAssetSchema,1);
}
} // namespace nemi::physics
