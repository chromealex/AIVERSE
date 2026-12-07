#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace aiverse::spatial {

// Positive span is a caller invariant. Signed floor, not truncation.
inline constexpr int64_t integerCellFloor(int64_t value,int64_t span) noexcept {
    return value/span-(value%span<0?1:0);
}
template<size_t N>
size_t boundedCellRange(const std::array<int64_t,N>& min,
                        const std::array<int64_t,N>& max,int64_t span,
                        size_t cap,std::array<int64_t,N>& lo,std::array<int64_t,N>& hi){
    static_assert(N>0);
    if(span<=0)throw std::invalid_argument("invalid cell span");
    for(size_t a=0;a<N;++a)if(min[a]>max[a])throw std::invalid_argument("invalid cell bounds");
    if(!cap)return 0;
    size_t count=1;
    for(size_t a=0;a<N;++a){
        lo[a]=integerCellFloor(min[a],span);
        hi[a]=integerCellFloor(max[a],span);
        const uint64_t distance=uint64_t(hi[a])-uint64_t(lo[a]);
        if(distance>=cap||count>cap/(distance+1))return 0;
        count*=size_t(distance+1);
    }
    return count;
}
// Call only with a successfully bounded range. First axis advances fastest;
// no increment past INT64_MAX and no multiplication of cell coordinates.
template<size_t N,class Fn>
void visitCellRange(std::array<int64_t,N> lo,const std::array<int64_t,N>& hi,Fn&& fn){
    auto p=lo;
    for(;;){
        fn(p);
        size_t a=0;
        for(;a<N;++a){
            if(p[a]<hi[a]){++p[a];break;}
            p[a]=lo[a];
        }
        if(a==N)break;
    }
}

} // namespace aiverse::spatial
