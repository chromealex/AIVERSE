#include "engine/view/game/GameSprites.cpp"
#include "engine/view/fledge/SpriteFile.cpp"
#undef kMost
#include "engine/view/fledge/SpriteLay.cpp"
static void setView(nemi::game::Rts2DView& v,const nemi::render::Camera& cam,nemi::render::float3 sun,nemi::render::ShadowQuality q,const nemi::game::MapGrid* m,float lh,bool tiles){v.grid_=m;v.levelHeight_=lh;v.view_=v.viewOf(cam,nemi::render::normalize(sun),q);v.view_.tiles=tiles;}
#define NAME new_run
#include "common.inc"
