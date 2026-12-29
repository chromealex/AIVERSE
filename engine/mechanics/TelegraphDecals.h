#pragma once
#include "engine/mechanics/Namespace.h"
// Presentation (float OK, never fed back into the sim): ground triangles for a TelegraphView, drawn as a background shape plus a fill that grows with the windup
// (circle and ring fill outward from the centre, cone from the apex, line from its start). Vertices are
// x, y, z, rgba (0xRRGGBBAA) in world units: one ViewGroundVertex each for GameGroundCanvas, or a Lua
// view.draw_ground() vertex list (docs/scripting.md). Own and enemy colours as TelegraphColorConfig.
#include "engine/mechanics/Telegraphs.h"
#include <cmath>
#include <cstdint>
#include <vector>
namespace nemi::lib::mechanics {
struct DecalVertex {float x=0,y=0,z=0;uint32_t rgba=0xffffffffu;};
struct TelegraphColors {uint32_t ownBack=0x3366ff40u,ownFill=0x3366ffa0u,enemyBack=0xff333340u,enemyFill=0xff3333b0u;};
// Two triangles of three points each for a part of the area, first all of it, then as far as its warning is over: area_marks.fdg.
std::vector<DecalVertex> telegraphDecal(const TelegraphView& v,float groundY,bool own,const TelegraphColors& colors={},int segments=48);
}
