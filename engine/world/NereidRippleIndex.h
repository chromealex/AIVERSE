// Boxes of ripples by water body, to ask which may touch a tile. In Fledge: engine/fledge/key_spans.fdg, Ripples.cpp.
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::world {
struct NereidRippleIndexEntry {
    uint64_t body=0;
    double minX=0,maxX=0,minZ=0,maxZ=0; // inclusive
    double prefixMaxX=0; // written by rebuild
    int32_t index=0,unused=0;
};
class NereidRippleIndex {
public:
    // Bounds that are not finite or upside down make the whole index invalid.
    void rebuild(std::vector<NereidRippleIndexEntry> entries);
    // The entries that touch the box to `out`, and adds how many were looked at. False means the caller must use the exhaustive path.
    // Only a broad phase; exact annulus filtering follows.
    bool query(uint64_t body,double minX,double maxX,double minZ,double maxZ,std::vector<size_t>& out,size_t& inspected)const;
    // For a caller that writes the entries itself, in order.
    std::vector<NereidRippleIndexEntry>& entries(){return entries_;}
    std::span<const NereidRippleIndexEntry> entries()const{return entries_;}
    void setValid(bool valid){valid_=valid;}
    bool valid()const{return valid_;}
private:
    std::vector<NereidRippleIndexEntry> entries_;
    bool valid_=true;
};
}
