#pragma once
// A portable draw may relocate its physical index range, but ONLY an exact
// immutable selected-cluster certificate allows that exception. No hash or
// address without the matching shared ownership is sufficient.
#include <memory>

namespace aiverse::render::macro {
template<class T>
inline bool sameSurfaceRayImmutableOwner(const std::shared_ptr<const T>& a,
        const std::shared_ptr<const T>& b) noexcept {
    return a&&b&&a==b&&!a.owner_before(b)&&!b.owner_before(a);
}
template<class Proof>
inline bool sameSurfaceRayGeometryRange(const Proof& a,const Proof& b) noexcept {
    if(a.strataPairedOnly!=b.strataPairedOnly)return false;
    if(!a.strataPairedOnly)return a.index==b.index&&a.firstIndex==b.firstIndex;
    return sameSurfaceRayImmutableOwner(a.trianglePatch,b.trianglePatch);
}
} // namespace aiverse::render::macro
