// Portable immutable signed-distance lattice interchange. No GPU or filesystem ownership.
#pragma once
#include "SpectraStaticSdfVolume.h"
#include <functional>
#include <string>
#include <string_view>

namespace nemi::fx {
using SdfResourceReader=std::function<bool(const std::string&,std::string&)>;
// Whether this is a file content/*.sdfbin that stays inside of the content.
bool validSdfResourcePath(std::string_view path);
inline constexpr size_t kSdfBinaryHeaderBytes=32;
inline constexpr size_t kSdfBinaryMaxBytes=kSdfBinaryHeaderBytes+4*kStaticSdfMaxSamples+4;
inline constexpr size_t kSdfEffectReadBudget=4*kSdfBinaryMaxBytes;
// SDFB, version, dimension, origin.xyz, spacing, sample count; floats x-fastest;
// trailing CRC32 of header + payload. Explicit little endian. What is not valid leaves the output as it was.
// The code is engine/fledge/volume_files.fdg.
bool encodeSdfBinary(const StaticSdfVolume& sdf,std::string& output);
bool decodeSdfBinary(std::string_view bytes,StaticSdfVolume& output,std::string* error=nullptr);
// Reader must enforce its own IO limit before allocation; codec enforces decoded bounds.
template<class Reader>
inline bool loadSdfBinary(const std::string& path,const Reader& reader,StaticSdfVolume& out,std::string& error){
    std::string bytes;
    if(!reader(path,bytes)){error="cannot read SDF binary";return false;}
    return decodeSdfBinary(bytes,out,&error);
}
}
