#pragma once
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace aiverse::terraweave {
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
            std::span<const VegetationOwnershipGroup> groups){
        if(!revision||!domain.valid()||groups.empty()||groups.size()>256)return {};
        std::vector<int64_t> xs{domain.minX,domain.maxX},zs{domain.minZ,domain.maxZ};
        uint64_t last=0;
        for(const auto& g:groups){
            if(g.id<=last||!domain.contains(g.area)||
               (g.owner!=VegetationOwner::Forest&&g.owner!=VegetationOwner::Horizon&&g.owner!=VegetationOwner::Empty))return {};
            last=g.id;
            xs.push_back(g.area.minX);xs.push_back(g.area.maxX);
            zs.push_back(g.area.minZ);zs.push_back(g.area.maxZ);
        }
        // Every pair must be disjoint, even if they have the same owner.
        for(size_t i=0;i<groups.size();++i)
            for(size_t j=0;j<i;++j)if(groups[i].area.overlaps(groups[j].area))return {};
        const auto unique=[](auto& v){std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());};
        unique(xs);unique(zs);
        // Mark compressed cells in O(groups + grid area) using a bounded
        // difference grid. Every elementary rectangle must be owned once.
        const size_t w=xs.size(),h=zs.size();
        std::vector<int> counts(w*h);
        for(const auto& g:groups){
            const auto x0=size_t(std::lower_bound(xs.begin(),xs.end(),g.area.minX)-xs.begin());
            const auto x1=size_t(std::lower_bound(xs.begin(),xs.end(),g.area.maxX)-xs.begin());
            const auto z0=size_t(std::lower_bound(zs.begin(),zs.end(),g.area.minZ)-zs.begin());
            const auto z1=size_t(std::lower_bound(zs.begin(),zs.end(),g.area.maxZ)-zs.begin());
            ++counts[z0*w+x0];--counts[z0*w+x1];--counts[z1*w+x0];++counts[z1*w+x1];
        }
        for(size_t z=0;z<h;++z)for(size_t x=0;x<w;++x){
            auto& count=counts[z*w+x];
            if(x)count+=counts[z*w+x-1];
            if(z)count+=counts[(z-1)*w+x];
            if(x&&z)count-=counts[(z-1)*w+x-1];
            if(x+1<w&&z+1<h&&count!=1)return {};
        }
        VegetationOwnershipCatalog out;
        out.revision_=revision;out.domain_=domain;out.groups_.assign(groups.begin(),groups.end());
        return out;
    }
    uint64_t revision()const noexcept{return revision_;}
    bool current(uint64_t revision)const noexcept{return revision&&revision_==revision;}
    std::span<const VegetationOwnershipGroup> groups()const noexcept{return groups_;}
    bool owns(VegetationOwner owner,int64_t x,int64_t z)const noexcept{
        const auto* group=find(x,z);return group&&group->owner==owner;
    }
    const VegetationOwnershipGroup* find(int64_t x,int64_t z)const noexcept{
        if(!domain_.contains(x,z))return nullptr;
        for(const auto& g:groups_)if(g.area.contains(x,z))return &g;
        return nullptr;
    }
private:
    uint64_t revision_=0;
    VegetationOwnershipRect domain_{};
    std::vector<VegetationOwnershipGroup> groups_;
};
} // namespace aiverse::terraweave
