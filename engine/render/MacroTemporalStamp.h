#pragma once
// Frame-local CPU fingerprint of actually encoded MACRO colour members.
// Not a pixel/object identity buffer, and not a GPU visibility result.
// PRISMA alone owns the persistent per-view HDR history.
#include <bit>
#include <cmath>
#include <cstdint>

namespace aiverse::render::macro {
inline uint64_t temporalMix(uint64_t x) noexcept {
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ull;
    x=(x^(x>>27))*0x94d049bb133111ebull;
    return x^(x>>31);
}
struct TemporalMemberHash {
    uint64_t value=0x6d6163726f74656dull;
    bool valid=true;
    void add(uint64_t v) noexcept {value=temporalMix(value^temporalMix(v));}
    void addFloat(float v) noexcept {
        if(!std::isfinite(v))valid=false;
        add(v==0.f?0u:std::bit_cast<uint32_t>(v));
    }
};
struct TemporalStamp {
    uint64_t sum=0,second=0,count=0,depthMembers=0;
    bool uncertain=false;
    void append(const TemporalMemberHash& member,bool depth,bool unknown=false) noexcept {
        ++count;depthMembers+=depth?1u:0u;
        sum+=temporalMix(member.value);
        second+=temporalMix(member.value^0x9e3779b97f4a7c15ull);
        uncertain|=unknown||!member.valid;
    }
    bool involved()const noexcept{return count!=0||uncertain;}
    bool operator==(const TemporalStamp&)const=default;
};
// Order-independent multiset fingerprint, not collision-free proof.
// Any uncertain GPU selection or local replay intentionally reseeds the
// whole canonical colour history. No extra per-grain or per-pixel state.
inline bool permitTemporalHistory(const TemporalStamp& previous,const TemporalStamp& current) noexcept {
    if(!previous.involved()&&!current.involved())return true;
    return !previous.uncertain&&!current.uncertain&&previous==current;
}
} // namespace aiverse::render::macro
