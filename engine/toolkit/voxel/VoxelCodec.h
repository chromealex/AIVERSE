#pragma once
// voxel-world: byte codec for chunks (palette + run lengths) and region files (several chunks + checksum).
// The same bytes are used for saves, region files on disk and network snapshots; encoding is canonical
// (sorted palette, fixed field order), so equal chunks give equal bytes on every platform.
#include "engine/toolkit/voxel/VoxelTypes.h"
#include <map>
namespace nemi::lib::systems {
struct VoxelBytes{
    std::vector<std::uint8_t> data;
    void byte(std::uint8_t b){data.push_back(b);}
    void varint(std::uint64_t v){while(v>=0x80){data.push_back(static_cast<std::uint8_t>(v|0x80));v>>=7;}data.push_back(static_cast<std::uint8_t>(v));}
    void svarint(std::int64_t v){varint((static_cast<std::uint64_t>(v)<<1)^static_cast<std::uint64_t>(v>>63));}
    void append(const std::vector<std::uint8_t>& b){data.insert(data.end(),b.begin(),b.end());}
};
struct VoxelReader{
    const std::uint8_t* p=nullptr;std::size_t n=0,i=0;bool ok=true;
    VoxelReader(const std::uint8_t* data,std::size_t size):p(data),n(size){}
    explicit VoxelReader(const std::vector<std::uint8_t>& v):p(v.data()),n(v.size()){}
    std::uint8_t byte(){if(i>=n){ok=false;return 0;}return p[i++];}
    std::uint64_t varint(){std::uint64_t v=0;for(int s=0;s<64;s+=7){auto b=byte();if(!ok)return 0;v|=static_cast<std::uint64_t>(b&0x7f)<<s;if(!(b&0x80))return v;}ok=false;return 0;}
    std::int64_t svarint(){auto u=varint();return static_cast<std::int64_t>(u>>1)^-static_cast<std::int64_t>(u&1);}
    bool done()const{return ok&&i==n;}
};
inline std::vector<std::uint8_t> encodeChunk(const VoxelChunk& c){return fledge::packVoxels(c.blocks,c.meta,c.revision);}
// Rejects malformed input and ids outside `blockTypes`; light is left zero (derived, recompute with voxel-light).
inline std::optional<VoxelChunk> decodeChunk(const std::uint8_t* data,std::size_t size,std::size_t blockTypes){
    VoxelChunk c;const auto version=fledge::unpackVoxels({data,size},blockTypes,c.blocks,c.meta);if(!version)return {};
    c.revision=*version;c.nonAir=countNonAir(c);return c;
}
inline std::optional<VoxelChunk> decodeChunk(const std::vector<std::uint8_t>& b,std::size_t blockTypes){return decodeChunk(b.data(),b.size(),blockTypes);}

// Regions group whole chunk columns: kVoxelRegionChunks x kVoxelRegionChunks columns, every height.
inline constexpr std::int32_t kVoxelRegionChunks=32;
struct RegionPos{std::int32_t x=0,z=0;auto operator<=>(const RegionPos&)const=default;};
inline constexpr RegionPos regionOf(ChunkPos c){return {c.x>>5,c.z>>5};}
inline std::vector<std::uint8_t> encodeRegion(const std::map<ChunkPos,std::vector<std::uint8_t>>& chunks){
    std::vector<std::int32_t> places,ends;std::vector<std::uint8_t> all;
    for(const auto& [pos,bytes]:chunks){places.insert(places.end(),{pos.x,pos.y,pos.z});all.insert(all.end(),bytes.begin(),bytes.end());ends.push_back(static_cast<std::int32_t>(all.size()));}
    return fledge::packVoxelRegion(places,ends,all);
}
// Returns encoded chunks (still compressed); every chunk is validated as decodeChunk does.
inline std::optional<std::map<ChunkPos,std::vector<std::uint8_t>>> decodeRegion(const std::vector<std::uint8_t>& data,std::size_t blockTypes,std::size_t maxChunks=1<<16){
    const auto found=fledge::unpackVoxelRegion(data,blockTypes,maxChunks);if(!found)return {};
    std::map<ChunkPos,std::vector<std::uint8_t>> out;
    for(std::size_t i=0;i<found->size();i+=5){const auto* n=found->data()+i;out[{n[0],n[1],n[2]}].assign(data.begin()+n[3],data.begin()+n[3]+n[4]);}
    return out;
}
}
