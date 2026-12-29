// In Fledge: engine/fledge/owned_ground.fdg, engine/world/fledge/ForestView.cpp.
#pragma once
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
#include <map>
#include <set>
#include <tuple>
#include <utility>

namespace nemi::terraweave {
// Fixed world-centimetre half-open ownership rectangles. Membership is
// independent of presentation residency and of the camera. Geometry bounds
// (including crown overhang) are a separate renderer certificate.
struct VegetationOwnershipRect {
    int64_t minX=0,minZ=0,maxX=0,maxZ=0;
    bool valid()const noexcept{
        constexpr int64_t limit=1000000000000LL;
        return minX>=-limit&&minZ>=-limit&&maxX<=limit&&maxZ<=limit&&
            minX<maxX&&minZ<maxZ;
    }
    bool contains(int64_t x,int64_t z)const noexcept{
        return x>=minX&&x<maxX&&z>=minZ&&z<maxZ;
    }
    bool contains(const VegetationOwnershipRect& b)const noexcept{
        return b.valid()&&minX<=b.minX&&minZ<=b.minZ&&maxX>=b.maxX&&maxZ>=b.maxZ;
    }
    bool overlaps(const VegetationOwnershipRect& b)const noexcept{
        return minX<b.maxX&&b.minX<maxX&&minZ<b.maxZ&&b.minZ<maxZ;
    }
};
enum class VegetationOwner:uint8_t { Forest, Horizon, Empty };
struct VegetationOwnershipGroup {
    uint64_t id=0;
    VegetationOwnershipRect area{};
    VegetationOwner owner=VegetationOwner::Empty;
};
class VegetationOwnershipCatalog {
public:
    // Bounded exact rectangular partition, including explicitly empty
    // areas. Coordinate compression avoids overflowing area multiplication.
    static std::optional<VegetationOwnershipCatalog> build(
            uint64_t revision,VegetationOwnershipRect domain,
            std::span<const VegetationOwnershipGroup> groups);
    // Derive a deterministic partition from authored finite scatter cells.
    // The complement inside the explicitly authored domain belongs to
    // Horizon. Outside that domain neither generator owns vegetation.
    static std::optional<VegetationOwnershipCatalog> fromForestCells(
            uint64_t revision,VegetationOwnershipRect domain,int64_t side,
            std::span<const std::pair<int64_t,int64_t>> cells);
    // Whole Forest-owned rectangles must lie in these scatter cells, which
    // are in order. Rejects groups that do not lie on their lattice.
    bool coveredBy(int64_t side,std::span<const std::pair<int64_t,int64_t>> cells)const;
    uint64_t revision()const noexcept{return revision_;}
    bool current(uint64_t revision)const noexcept{return revision&&revision_==revision;}
    std::span<const VegetationOwnershipGroup> groups()const noexcept{return groups_;}
    bool owns(VegetationOwner owner,int64_t x,int64_t z)const noexcept{
        const auto* group=find(x,z);return group&&group->owner==owner;
    }
    const VegetationOwnershipGroup* find(int64_t x,int64_t z)const noexcept;
private:
    uint64_t revision_=0;
    VegetationOwnershipRect domain_{};
    std::vector<VegetationOwnershipGroup> groups_;
};
} // namespace nemi::terraweave
