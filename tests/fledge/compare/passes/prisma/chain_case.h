#pragma once
#include <vector>
namespace oldchain {
using namespace nemi; using namespace nemi::render;
struct Rec { int v[6]; float n[20] = {}; };
struct ChainCase { std::vector<const PrismaEffect*> active; PrismaQuality quality; bool flip; int w, h; mat4 viewProj; float3 cameraPos; struct { float3 sunDir; float sunIntensity; } lighting; };
struct Picture { std::vector<Rec> steps; int results[6]; float share; float shafts[3]; };
Picture picture(const ChainCase&);
std::vector<Rec> meter(const PrismaEffect&, int, int, bool, const Prisma::ExposureMeterRegion&, bool, int& last);
}
