// Bounded portable density animation: cubic R8 frames, x-fastest, frame-major.
#pragma once
#include "SpectraSdfBinary.h"
#include <memory>
namespace nemi::spectra {
struct ParticleVolumeTexture {
    uint32_t dimension=0,frames=0;
    std::vector<uint8_t> density;
    bool valid()const;
};
// Sparse GPU representation of existing SPVT data. Four logical texels per
// brick axis, with a one-texel halo on both sides for seamless filtering.
struct SparseParticleVolume {
    uint32_t grid=0,atlasX=0,atlasY=0,atlasZ=0,occupied=0;
    std::vector<uint8_t> map,atlas;
    size_t bytes()const{return map.size()+atlas.size();}
};
// False if that would not be smaller. The code is engine/fledge/volume_files.fdg.
bool buildSparseParticleVolume(const ParticleVolumeTexture& input,SparseParticleVolume& out);
inline constexpr size_t kParticleVolumeTextureMaxBytes=64u*64u*256u+24u;
// SPVT, version, dimension, frames, size; the density; trailing CRC32. What is not valid leaves the output as it was.
bool encodeParticleVolumeTexture(const ParticleVolumeTexture& a,std::string& out);
bool decodeParticleVolumeTexture(std::string_view bytes,ParticleVolumeTexture& out,std::string& error);
}
