// Calls of sprite_lay.fdg: how the sprites of Rts2DView stand in the world, and whether a point of the screen is on one.
#include "engine/view/game/DeformationProjection.h"
#include "engine/view/game/Game2DView.h"
#include "engine/view/game/GameView.h"
#include "engine/game/DeformationMotion.h"
#include "engine/render/SpriteDeformation.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <bit>
#include <cstddef>

namespace nemi::game {
using namespace fledge::detail;
using namespace render;

static_assert(sizeof(SpriteView) == sizeof(::SpriteEye) && offsetof(SpriteView, casterRight) == offsetof(::SpriteEye, caster) &&
              offsetof(SpriteView, levelHeight) == offsetof(::SpriteEye, raised) && offsetof(SpriteView, quality) == offsetof(::SpriteEye, quality));
static_assert(sizeof(SpriteVertex) == sizeof(::SpriteSpot) && offsetof(SpriteVertex, color) == offsetof(::SpriteSpot, colour) &&
              offsetof(SpriteVertex, rpos) == offsetof(::SpriteSpot, at_x));
static_assert(int(ShadowQuality::Off) == 0 && int(ShadowQuality::Low) == 1 && kSpriteLit == 1 && kSpriteDecal == 2);
static_assert(sizeof(SpriteDeformation::Point) == 16);

namespace {
const SpriteForm& form(const SpriteLook& look) { return look; }
fl_arr_f32 frameOf(const SpriteLook& look) { return look.meshFrame ? fl_arr_f32{const_cast<float*>(look.meshFrame->m), 16} : fl_arr_f32{}; }
fl_arr_f32 netOf(const SpriteDeformation* net) {
    return net ? fl_arr_f32{const_cast<float*>(&net->points.data()->uv.x), int64_t(net->points.size() * 4)} : fl_arr_f32{};
}

struct Pieces {
    std::vector<::SpriteSpot> spots = std::vector<::SpriteSpot>(256);
    std::vector<::SpritePiece> pieces = std::vector<::SpritePiece>(64);
};
} // namespace

SpriteView Rts2DView::viewOf(const Camera& cam, float3 sun, ShadowQuality quality) const {
    const SmallMemory memory;
    return std::bit_cast<SpriteView>(nemi_fdg_sprite_eye(value(cam.eye()), value(cam.target), value(sun), cam.yaw, levelHeight_, hasTiles(), int(quality)));
}

void Rts2DView::emit(const SpriteLook& L, float3 ground, float3 facing, int act, double t0, uint32_t team, uint32_t tint, bool corpse, float fade,
                     const SpriteLook* sourceLook, float hp) {
    if (!replayingPrepared_)
        preparedSprites_.push_back({sourceLook, L.width, L.height, ground, facing, act, t0, team, tint, corpse, fade, hp, L.deformation, L.meshFrame});
    static thread_local Pieces room;
    const ThreadMemory memory;
    const ::SpriteForm look = value(form(L));
    const ::SpriteEye eye = value(view_);
    const ::SpriteCell cell = nemi_fdg_sprite_cell(look, value(L.anims[act]), eye, value(facing), time_ - t0, L.tex.width, L.tex.height);
    const bool flip = cell.is_mirrored && !L.meshFrame; // the physical frame already rotates the control points
    const float4 uv = cell.is_mirrored && !flip ? float4{cell.u1, cell.v0, cell.u0, cell.v1} : float4{cell.u0, cell.v0, cell.u1, cell.v1};
    // the drawn shape: the whole frame, or an atlased frame's trimmed content / mesh
    SpriteShape shape;
    if (!spriteShape(L.tex, uv, shape)) shape.count = 0;
    const SpriteDeformation* net = L.deformation.get();
    const ::SpriteShow show{value(ground), value(facing), uv.x, uv.y, uv.z, uv.w, L.tex.u0, L.tex.v0, L.tex.u1, L.tex.v1, fade, net ? net->amount(hp) : 0.f,
                            int32_t(tint), int32_t(team), net ? net->columns : 0, net ? net->rows : 0, flip, corpse, L.tex.sprite != nullptr, L.meshFrame.has_value()};
    static const MapGrid empty;
    const MapGrid& g = grid_ ? *grid_ : empty;
    int64_t count = 0;
    for (;;) {
        count = nemi_fdg_sprite_lay(grid_ ? g.w : -1, g.h, items(std::span(g.flags)), items(std::span(g.level)), items(std::span(g.height)), items(std::span(g.corner)),
                                    eye, look, value(L.shadow), show, frameOf(L), netOf(net), items(std::span(shape.ab).first(size_t(shape.count))), {shape.m, 6},
                                    items(std::span(room.spots)), items(std::span(room.pieces)));
        const size_t spots = size_t(uint32_t(count)), pieces = size_t(count >> 32);
        if (spots <= room.spots.size() && pieces <= room.pieces.size()) break;
        room.spots.resize(std::max(spots, room.spots.size()));
        room.pieces.resize(std::max(pieces, room.pieces.size()));
    }
    for (const ::SpritePiece& p : std::span(room.pieces).first(size_t(count >> 32))) {
        const auto* points = reinterpret_cast<const SpriteVertex*>(room.spots.data() + p.first);
        const gfx::TextureHandle tex = p.kind == 2 ? shadowTex_.tex : shape.tex;
        if (p.kind == 1) {
            float3 at[kMaxSpriteShape];
            float2 st[kMaxSpriteShape];
            for (int i = 0; i < p.count; ++i) { at[i] = points[i].pos; st[i] = points[i].uv; }
            emittingBatch_->casterPolygon(tex, at, st, p.count);
        } else emittingBatch_->polygon(tex, points, p.count, p.layer, p.key, uint32_t(p.flags));
    }
}

float3 Rts2DView::barPoint(const SceneObject& o, float groundY) const {
    const SmallMemory memory;
    const auto p = nemi_fdg_sprite_top(value(form(looks_[o.modelType()])), value(view_), {o.pos.x, groundY, o.pos.z});
    return {p.x, p.y, p.z};
}

bool Rts2DView::hit(const Camera& cam, const SceneObject& o, float groundY, float sx, float sy, float w, float h) const {
    if (!hasSprite(o.modelType())) return false;
    SpriteLook L = looks_[o.modelType()];
    float3 at{o.pos.x, groundY, o.pos.z};
    std::shared_ptr<const SpriteDeformation> net;
    if (rules_) {
        const Json& recipe = rules_->types[o.modelType()].view["sprite"]["deformation"];
        if (o.parented && dynamicDeformationMesh(recipe)) {
            L.meshFrame = o.parentFrame;
            at = o.pos;
        }
        // A non-folding grid is fully described by its perimeter for point picking.
        if (L.mode != SpriteLook::Ground && recipe.getBool("collision", true)) net = o.deformation ? bakeSpriteOverride(*o.deformation) : L.deformation;
    }
    const mat4 view = cam.proj(w / h, false) * cam.view();
    const SpriteView eye = viewOf(cam, {0, 1, 0}, ShadowQuality::Off);
    const ThreadMemory memory;
    return nemi_fdg_sprite_hit(value(form(L)), value(eye), value(at), value(o.facing), frameOf(L), value(view), sx, sy, w, h, netOf(net.get()),
                               net ? net->columns : 0, net ? net->rows : 0, net ? net->amount(o.hp) : 0.f);
}

} // namespace nemi::game
