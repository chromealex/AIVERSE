#pragma once
#include "engine/render/PrismaFrame.h"
namespace old {
using namespace nemi; using namespace nemi::render;
struct Case { std::vector<const PrismaEffect*> active; std::vector<PrismaShockwave> waves; PrismaUnderwaterState water; PrismaLensWaterState wet; bool lens = true;
 mat4 viewProj; float3 cameraPos; float shaftColor[3]; float seconds, seed, jitterX, jitterY, bloomNorm; bool manual = false; float manualEV = 0; int compW, compH, w, h, outW; PrismaQuality quality; int bits, table;
 bool flip, hdr, tone, orthographic, deep, depth; bool has(int b) const { return bits & b; } struct { float3 sunDir; float sunIntensity; } lighting; };
}
