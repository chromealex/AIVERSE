#include "engine/view/game/GameSprites.cpp"
#include "engine/view/game/GameSpriteShadow.cpp"
#include "engine/game/GameData.h"
#include "engine/view/game/DeformationProjection.h"
static void setView(oldn::game::Rts2DView& v,const oldn::render::Camera& cam,oldn::render::float3 sun,oldn::render::ShadowQuality q,const oldn::game::MapGrid* m,float lh,bool tiles){using namespace oldn::game; v.cam_=cam;Basis b=basisOf(cam);v.camRight_=b.right;v.camUp_=b.up;v.camFwd_=b.fwd;v.groundRight_=b.gRight;v.groundFront_=b.gFront;v.quality_=q;v.casterRight_=casterRight(b.gRight,b.gFront,oldn::render::normalize(sun));v.surface_={m,lh,tiles};}
#define NAME old_run
#include "common.inc"
