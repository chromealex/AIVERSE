#pragma once
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <vector>

namespace aiverse::spatial {

// Coarse cluster culling: items are grouped by the uniform cell that holds
// the centre of their AABB, and each cluster keeps the union of its members'
// bounds (a loose grid). A caller tests a cluster first and only then its
// members. Cells come in lexicographic key order, members in insertion
// order, so results do not depend on hash iteration. insert() refuses
// non-finite bounds or a centre whose cell index does not fit in int32
// instead of converting an out-of-range float.
template<std::size_t N,class Scalar=float>
class CenterCellClusters {
public:
    using Vec=std::array<Scalar,N>;
    using Key=std::array<int32_t,N>;
    struct Cluster {Vec lo{},hi{};std::vector<std::size_t> members;};

    explicit CenterCellClusters(double cellSize=32.):cellSize_(cellSize){}
    void clear(){cells_.clear();}
    bool insert(const Vec& lo,const Vec& hi,std::size_t member){
        if(!(cellSize_>0)||!std::isfinite(cellSize_))return false;
        Key key{};
        for(std::size_t a=0;a<N;++a){
            if(!std::isfinite(double(lo[a]))||!std::isfinite(double(hi[a])))return false;
            // Centre and floor computed in Scalar precision, as callers did.
            const Scalar centre=(lo[a]+hi[a])*Scalar(.5);
            const double cell=std::floor(double(centre/Scalar(cellSize_)));
            if(!(cell>=double(std::numeric_limits<int32_t>::min())&&cell<=double(std::numeric_limits<int32_t>::max())))return false;
            key[a]=int32_t(cell);
        }
        auto& c=cells_[key];
        if(c.members.empty()){c.lo=lo;c.hi=hi;}
        else for(std::size_t a=0;a<N;++a){c.lo[a]=std::min(c.lo[a],lo[a]);c.hi[a]=std::max(c.hi[a],hi[a]);}
        c.members.push_back(member);
        return true;
    }
    std::size_t size()const noexcept{return cells_.size();}
    const std::map<Key,Cluster>& clusters()const noexcept{return cells_;}
    double cellSize()const noexcept{return cellSize_;}
private:
    double cellSize_;
    std::map<Key,Cluster> cells_;
};

} // namespace aiverse::spatial
