// Nemi LENS portable OpenEXR writer for linear HDR captures.
// Single-part scanline image, HALF channels A,B,G,R, no compression, so it
// needs no external library (TinyEXR/OpenEXR optional, not required). Input
// rows are top-down RGBA in half floats (the readback layout of RGBA16F) or
// 32-bit floats; output is readable by any OpenEXR 1.x+ reader.
#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::render {

// The code of all this is engine/fledge/radiance.fdg and exr.fdg.
// IEEE 754 binary32 -> binary16, round to nearest even, Inf/NaN preserved.
uint16_t cameraFloatToHalf(float value);
float cameraHalfToFloat(uint16_t h);

// rgbaHalf: width*height*4 halves, top-down rows, channel order R,G,B,A.
bool cameraEncodeExrHalf(int width,int height,std::span<const uint16_t> rgbaHalf,std::vector<uint8_t>& output);
bool cameraEncodeExrFloat(int width,int height,std::span<const float> rgba,std::vector<uint8_t>& output);
// RGBA16F readback bytes (8 per pixel, little-endian halves) -> EXR file.
bool cameraWriteExrRgba16F(const std::string& path,int width,int height,std::span<const uint8_t> bytes);
} // namespace nemi::render
