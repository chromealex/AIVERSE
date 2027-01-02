// Reference for tests/fledge/modules/region_pending_test.fdg.
#include "engine/mechanics/world/RegionDirtyQueue.h"
#include "engine/mechanics/world/RegionMoveRequests.h"
#include <iostream>

using namespace nemi;
using namespace nemi::world;
template<class Q> std::string bytesOf(Q& q) {
    std::string b;
    Archive out(&b);
    io(out,q);
    if(!out.ok()) throw std::runtime_error("queue encoding");
    return b;
}
template<class Q> void check(Q& q, size_t width) {
    const auto bytes=bytesOf(q);
    std::cout << bytes.size() << ' ' << fnv1a64(bytes,kFnv64Offset) << '\n';
    Q other{};
    const auto before=bytesOf(other);
    for(size_t n=0;n<bytes.size();++n) {
        auto shortBytes=bytes.substr(0,n);
        Archive a(shortBytes);
        io(a,other);
        if(a.ok() || bytesOf(other)!=before) throw std::runtime_error("truncated");
    }
    auto duplicate=bytes;
    duplicate.replace(16+width,8,bytes,16,8);
    Archive bad(duplicate);
    io(bad,other);
    if(bad.ok() || bytesOf(other)!=before) throw std::runtime_error("duplicate");
    auto reversed=bytes;
    reversed.replace(16,width,bytes,16+width,width);
    reversed.replace(16+width,width,bytes,16,width);
    Archive in(reversed);
    io(in,other);
    if(!in.ok() || bytesOf(other)!=bytes) throw std::runtime_error("reordered");
}
int main() {
    RegionDirtyQueue q;
    q.acknowledged=42;
    Entity a{5,0},b{1,2},c{UINT32_MAX-1,UINT32_MAX};
    Entity group[]{b,c,b,a};
    using K=RegionDirtyKind;
    std::cout << q.mark(a,K::Spawn) << q.markMany(group,K::Move) << q.mark(c,K::Retire)
              << q.mark(b,K(3)) << q.marked(b) << q.marked(kNullEntity) << '\n';
    check(q,9);
    RegionMoveRequests moves;
    moves.applied=UINT64_MAX;
    moves.destinations[42]={Real::fromInt(-9),Real::fromRatio(3,2),Real::fromInt(7)};
    moves.destinations[UINT64_MAX]={Real::fromInt(2),Real{},Real::fromInt(-3)};
    check(moves,32);
    q.entries.clear();
    for(uint32_t n=0;n<65535;++n) q.mark({n,0},K::Spawn);
    Entity tooMany[]{a,b,c},fits[]{a,b,b};
    std::cout << q.markMany(tooMany,K::Move) << int(q.entries.at(6)) << q.markMany(fits,K::Move)
              << int(q.entries.at(6)) << q.markMany(fits,K::Retire) << int(q.entries.at(6))
              << q.mark(c,K::Spawn) << ' ' << q.entries.size() << '\n';
}
