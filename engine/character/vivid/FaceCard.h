// What the owners of faces on the graphics card keep: a row of numbers for engine/fledge/face_card.fdg.
#pragma once
#include "engine/gfx/Gfx.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

namespace nemi::vivid {

class FaceCard {
public:
    // The places in the row that C++ asks for, as face_card.fdg has them.
    enum Place : std::size_t { Morph=0, Pack=1, Vertices=6, Weights=7, Moved=8, Out=9, Count=10, Shapes=11, Tried=14, Done=15, Fence=16, Changed=17 };
    struct Shared { // what never changes; null and 0 for the parts that are not wanted
        const void* points=nullptr;
        const void* rows=nullptr;
        const void* offsets=nullptr;
        const void* links=nullptr;
        const void* vertices=nullptr;
        std::size_t vertexCount=0,shapes=0,rowCount=0,offsetCount=0,linkCount=0;
    };
    // Each gives true or puts the reason behind `who` into `error`.
    bool share(gfx::Device& device,const Shared& data,bool moves,bool packs,const char* who,std::string& error);
    bool own(gfx::Device& device,std::size_t vertices,std::size_t shapes,bool moves,bool packs,bool alone,const char* who,std::string& error);
    bool move(gfx::Device& device,std::span<const float> weights,bool normalized,const char* who,std::string& error);
    bool pack(gfx::Device& device,gfx::BufferHandle moved,std::size_t count,const char* who,std::string& error);
    bool turn(gfx::Device& device,const char* who,std::string& error) const;
    bool face(gfx::Device& device,const FaceCard& shared,std::span<const float> weights,std::span<float> last,bool normalized,const char* who,
              std::string& error);
    bool isNow(gfx::Device& device) const;
    bool isSure(gfx::Device& device) const;
    void drop(gfx::Device& device) noexcept;

    std::uint64_t at(Place place) const noexcept {return std::uint64_t(row_[place]);}
    gfx::BufferHandle buffer(Place place) const noexcept {return {std::uint32_t(row_[place])};}

private:
    std::array<std::int64_t,20> row_{};
};

} // namespace nemi::vivid
