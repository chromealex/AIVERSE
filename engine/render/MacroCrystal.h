#pragma once
// Crystals of snow: a plate with six sides, or a star of prisms. engine/render/shaders/crystal.fdg is both the shader and what the processor does.
// xy inside of a circle of radius 1, z from 0 to 1. The caller gives size, turn, random numbers and the part of the ray.
#include "MacroMaterialBlock.h"
#include "Math3D.h"

namespace nemi::render::macro {
constexpr unsigned crystalMaxPieces=19; // the hexagon in the middle, 6 arms with 2 branches each
struct CrystalVariation {float armLength=.87f,branchLength=.30f;};
CrystalVariation crystalVariation(float a,float b) noexcept; // from two random numbers
float2 crystalAxis(unsigned i) noexcept;
struct CrystalInterval {float lo=0.f,hi=0.f;float3 exitNormal{0,0,0};};
// The piece that the ray enters first, or leaves last. The chord of an edge is that of this piece, not of all.
bool intersectCrystalShape(uint8_t layout,float3 q,float3 d,float minRay,float maxRay,CrystalVariation v,bool last,CrystalInterval& out) noexcept;
} // namespace nemi::render::macro
