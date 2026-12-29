#pragma once
#include "engine/render/Math3D.h"
#include <string>
namespace nemi::studio{struct StudioScene{struct OverlayShape { int kind = 0; render::float3 a{}, b{}; float radius = 8, thickness = 2; uint8_t r = 90, g = 180, bl = 255; std::string text; };};}
