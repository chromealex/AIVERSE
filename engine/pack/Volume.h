#pragma once
#include "Pack.h"
#include "engine/core/CoordinateFrames.h"
#include <compare>
#include <list>
#include <map>
#include <span>

namespace aiverse::volume {

// Little-endian interleaved samples. X varies fastest, then Y, Z and frame.
// Image indices are voxel centres. Landmarks map indices to world millimetres.
enum class Scalar : uint8_t { U8, I8, U16, I16, U32, I32, F32 };
struct Size {
    uint32_t x=1, y=1, z=1;
    uint64_t count() const { return uint64_t(x)*y*z; }
    bool operator==(const Size&) const = default;
};
struct Layout {
    Size size;
    uint32_t channels=1, frames=1;
    Scalar scalar=Scalar::U8;
    frames::Landmarks axes{{},{1_fx,{},{}},{{},1_fx,{}},{{},{},1_fx}};
    double scale=1, offset=0;
    void validate() const;
    uint32_t sampleBytes() const;
    uint32_t stride() const { return channels*sampleBytes(); }
    uint32_t levels() const;
    Size dimensions(uint32_t level) const;
    uint64_t frameBytes() const { return size.count()*stride(); }
    frames::Frame coordinates() const;
    double decode(std::span<const uint8_t> voxel, uint32_t channel) const;
};

struct Field {
    Layout layout;
    std::vector<uint8_t> bytes;
    void validate() const;
    double sample(uint32_t x,uint32_t y,uint32_t z,uint32_t channel=0,uint32_t frame=0) const;
};

// Each entry is an independently verifiable RPAK blob. Levels are origin-aligned
// decimations with step 2^level, so labels and integer data stay exact.
inline constexpr uint32_t blockEdge=16;
struct Block {
    uint32_t frame=0, level=0, x=0, y=0, z=0;
    auto operator<=>(const Block&) const = default;
    Size extent(const Layout& layout) const;
    std::string path() const;
};
struct Statistics {
    uint64_t loads=0, hits=0, evictions=0, residentBytes=0;
};

// One reader per consumer. Pack can be shared. A span expires on the next
// read from the same reader. A missing split-pack chunk can be attached and retried.
class Reader {
public:
    explicit Reader(std::shared_ptr<pack::Pack> source, size_t cacheBytes=8u<<20);
    Reader(const Reader&)=delete;
    Reader& operator=(const Reader&)=delete;
    const Layout& layout() const { return layout_; }
    const Statistics& stats() const { return stats_; }
    std::span<const uint8_t> read(Block key);
    double sample(uint32_t x,uint32_t y,uint32_t z,uint32_t channel=0,uint32_t frame=0,uint32_t level=0);
    Field frame(uint32_t index,uint32_t level=0,size_t maxBytes=256u<<20);
private:
    std::shared_ptr<pack::Pack> source_;
    Layout layout_;
    size_t budget_;
    Statistics stats_;
    std::list<Block> order_;
    struct Cached { std::string bytes; std::list<Block>::iterator pos; };
    std::map<Block,Cached> cache_;
};
} // namespace aiverse::volume
