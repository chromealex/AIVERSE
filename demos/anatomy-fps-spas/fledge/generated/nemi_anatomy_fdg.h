/* nemi_anatomy_fdg.h: the C interface of the Fledge library nemi_anatomy_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_anatomy_fdg_keep() keeps it until nemi_anatomy_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_ANATOMY_FDG_H
#define FLEDGE_NEMI_ANATOMY_FDG_H
#include <stdint.h>
#include <stddef.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif
#ifdef __cplusplus
extern "C" {
#endif

#ifndef FL_STATIC_ASSERT
#ifdef __cplusplus
#define FL_STATIC_ASSERT(x) static_assert(x, #x)
#else
#define FL_STATIC_ASSERT(x) _Static_assert(x, #x)
#endif
#endif

#ifndef FL_ALIGNOF
#ifdef __cplusplus
#define FL_ALIGNOF(T) alignof(T)
#else
#define FL_ALIGNOF(T) _Alignof(T)
#endif
#endif
#ifndef FL_TYPE_fl_str
#define FL_TYPE_fl_str
/* a text: len bytes at ptr, then a zero byte. Given to Fledge, len -1 means up to the zero byte. */
typedef struct { const char *ptr; int64_t len; } fl_str;
static inline fl_str fl_cstr(const char *s) { fl_str r; r.ptr = s; r.len = -1; return r; }
#endif
FL_STATIC_ASSERT(FL_ALIGNOF(fl_str) == FL_ALIGNOF(int64_t));
typedef struct AnatomyCorner { float x; float y; float z; float nx; float ny; float nz; float u; float v; float tx; float ty; float tz; float tw; int32_t colour; int32_t joints; int32_t weights; } AnatomyCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyCorner) == 60);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyCorner) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, nx) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, ny) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, nz) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, u) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, v) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, tx) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, ty) == 36);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, tz) == 40);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, tw) == 44);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, colour) == 48);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, joints) == 52);
FL_STATIC_ASSERT(offsetof(AnatomyCorner, weights) == 56);
typedef struct AnatomyPart { int32_t mesh; int32_t look; int32_t first_corner; int32_t corners; int32_t first_index; int32_t indices; } AnatomyPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyPart) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyPart) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyPart, mesh) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyPart, look) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyPart, first_corner) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyPart, corners) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyPart, first_index) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyPart, indices) == 20);
typedef struct AnatomyNode { int32_t parent; int32_t zone; int32_t cover; float x; float y; float z; } AnatomyNode; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyNode) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyNode) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyNode, parent) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyNode, zone) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyNode, cover) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyNode, x) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyNode, y) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyNode, z) == 20);
typedef struct AnatomyLook { float r; float g; float b; float metal; float rough; float glow_r; float glow_g; float glow_b; float glow; int32_t picture; } AnatomyLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyLook) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyLook) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyLook, r) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyLook, g) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyLook, b) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyLook, metal) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyLook, rough) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyLook, glow_r) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyLook, glow_g) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyLook, glow_b) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyLook, glow) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyLook, picture) == 36);
typedef struct AnatomySolid { float x; float y; float z; float to_x; float to_y; float to_z; int32_t metal; } AnatomySolid; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomySolid) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomySolid) == 4);
FL_STATIC_ASSERT(offsetof(AnatomySolid, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomySolid, y) == 4);
FL_STATIC_ASSERT(offsetof(AnatomySolid, z) == 8);
FL_STATIC_ASSERT(offsetof(AnatomySolid, to_x) == 12);
FL_STATIC_ASSERT(offsetof(AnatomySolid, to_y) == 16);
FL_STATIC_ASSERT(offsetof(AnatomySolid, to_z) == 20);
FL_STATIC_ASSERT(offsetof(AnatomySolid, metal) == 24);
typedef struct AnatomyMark { int32_t kind; int32_t colour; float x; float y; float z; float wide; float high; float deep; float turn; } AnatomyMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyMark) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyMark) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMark, kind) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyMark, colour) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMark, x) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyMark, y) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyMark, z) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyMark, wide) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyMark, high) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyMark, deep) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyMark, turn) == 32);
typedef struct AnatomyFit { float yaw; float scale; float x; float y; float z; float muzzle; } AnatomyFit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyFit) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyFit) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyFit, yaw) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyFit, scale) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyFit, x) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyFit, y) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyFit, z) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyFit, muzzle) == 20);
typedef struct AnatomyMove { int32_t joint; int32_t kind; float x; float y; float z; float angle; } AnatomyMove; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyMove) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyMove) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMove, joint) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyMove, kind) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMove, x) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyMove, y) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyMove, z) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyMove, angle) == 20);
typedef struct AnatomyWalk { float x; float z; float yaw; float phase; int32_t going; } AnatomyWalk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyWalk) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyWalk) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyWalk, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyWalk, z) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyWalk, yaw) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyWalk, phase) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyWalk, going) == 16);
typedef struct AnatomySpot { float x; float z; } AnatomySpot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomySpot) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomySpot) == 4);
FL_STATIC_ASSERT(offsetof(AnatomySpot, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomySpot, z) == 4);
typedef struct AnatomySag { float high; float pitch; float roll; float x; float z; } AnatomySag; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomySag) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomySag) == 4);
FL_STATIC_ASSERT(offsetof(AnatomySag, high) == 0);
FL_STATIC_ASSERT(offsetof(AnatomySag, pitch) == 4);
FL_STATIC_ASSERT(offsetof(AnatomySag, roll) == 8);
FL_STATIC_ASSERT(offsetof(AnatomySag, x) == 12);
FL_STATIC_ASSERT(offsetof(AnatomySag, z) == 16);
typedef struct AnatomyEnd { float way; float x; float y; float z; int32_t solid; } AnatomyEnd; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyEnd) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyEnd) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyEnd, way) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyEnd, x) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyEnd, y) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyEnd, z) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyEnd, solid) == 16);
typedef struct AnatomyLanding { int32_t events; float fall; } AnatomyLanding; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyLanding) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyLanding) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyLanding, events) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyLanding, fall) == 4);
typedef struct AnatomyShot { int32_t pellets; int32_t power; int32_t calibre; int32_t push; float spread; } AnatomyShot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyShot) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyShot) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyShot, pellets) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyShot, power) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyShot, calibre) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyShot, push) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyShot, spread) == 16);
typedef struct AnatomyGun { int32_t weapon; int32_t carbine; int32_t shells; int32_t grenades; float pause; float equip; float load; float load_all; float load_sound; float kick; float bolt; float flash; float cut_flash; float pin; float pump_wait; float pump; int32_t case_kind; float aim; float roll; float step; float sway; int32_t events; bool aims; } AnatomyGun; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyGun) == 92);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyGun) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyGun, weapon) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyGun, carbine) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyGun, shells) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyGun, grenades) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyGun, pause) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyGun, equip) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyGun, load) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyGun, load_all) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyGun, load_sound) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyGun, kick) == 36);
FL_STATIC_ASSERT(offsetof(AnatomyGun, bolt) == 40);
FL_STATIC_ASSERT(offsetof(AnatomyGun, flash) == 44);
FL_STATIC_ASSERT(offsetof(AnatomyGun, cut_flash) == 48);
FL_STATIC_ASSERT(offsetof(AnatomyGun, pin) == 52);
FL_STATIC_ASSERT(offsetof(AnatomyGun, pump_wait) == 56);
FL_STATIC_ASSERT(offsetof(AnatomyGun, pump) == 60);
FL_STATIC_ASSERT(offsetof(AnatomyGun, case_kind) == 64);
FL_STATIC_ASSERT(offsetof(AnatomyGun, aim) == 68);
FL_STATIC_ASSERT(offsetof(AnatomyGun, roll) == 72);
FL_STATIC_ASSERT(offsetof(AnatomyGun, step) == 76);
FL_STATIC_ASSERT(offsetof(AnatomyGun, sway) == 80);
FL_STATIC_ASSERT(offsetof(AnatomyGun, events) == 84);
FL_STATIC_ASSERT(offsetof(AnatomyGun, aims) == 88);
typedef struct AnatomyHold { float x; float y; float z; float pitch; float yaw; float pump; float drop; float pull; float light; } AnatomyHold; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyHold) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyHold) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyHold, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyHold, y) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyHold, z) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyHold, pitch) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyHold, yaw) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyHold, pump) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyHold, drop) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyHold, pull) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyHold, light) == 32);
typedef struct AnatomyAir { float to_x; float to_y; float to_z; float sun_r; float sun_g; float sun_b; float sun; float sky_r; float sky_g; float sky_b; float ground_r; float ground_g; float ground_b; float fog_r; float fog_g; float fog_b; float fog; float cover; float base; float thick; float scale; float blue; float dust; float shine; float haze; float phase; float wide; float moon; float stars; float glow; } AnatomyAir; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyAir) == 120);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyAir) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyAir, to_x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyAir, to_y) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyAir, to_z) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sun_r) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sun_g) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sun_b) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sun) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sky_r) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sky_g) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyAir, sky_b) == 36);
FL_STATIC_ASSERT(offsetof(AnatomyAir, ground_r) == 40);
FL_STATIC_ASSERT(offsetof(AnatomyAir, ground_g) == 44);
FL_STATIC_ASSERT(offsetof(AnatomyAir, ground_b) == 48);
FL_STATIC_ASSERT(offsetof(AnatomyAir, fog_r) == 52);
FL_STATIC_ASSERT(offsetof(AnatomyAir, fog_g) == 56);
FL_STATIC_ASSERT(offsetof(AnatomyAir, fog_b) == 60);
FL_STATIC_ASSERT(offsetof(AnatomyAir, fog) == 64);
FL_STATIC_ASSERT(offsetof(AnatomyAir, cover) == 68);
FL_STATIC_ASSERT(offsetof(AnatomyAir, base) == 72);
FL_STATIC_ASSERT(offsetof(AnatomyAir, thick) == 76);
FL_STATIC_ASSERT(offsetof(AnatomyAir, scale) == 80);
FL_STATIC_ASSERT(offsetof(AnatomyAir, blue) == 84);
FL_STATIC_ASSERT(offsetof(AnatomyAir, dust) == 88);
FL_STATIC_ASSERT(offsetof(AnatomyAir, shine) == 92);
FL_STATIC_ASSERT(offsetof(AnatomyAir, haze) == 96);
FL_STATIC_ASSERT(offsetof(AnatomyAir, phase) == 100);
FL_STATIC_ASSERT(offsetof(AnatomyAir, wide) == 104);
FL_STATIC_ASSERT(offsetof(AnatomyAir, moon) == 108);
FL_STATIC_ASSERT(offsetof(AnatomyAir, stars) == 112);
FL_STATIC_ASSERT(offsetof(AnatomyAir, glow) == 116);
typedef struct AnatomyMeet { float way; float nx; float ny; float nz; } AnatomyMeet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyMeet) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyMeet) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMeet, way) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyMeet, nx) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMeet, ny) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyMeet, nz) == 12);
typedef struct AnatomyBreakCorner { float x; float y; float z; float nx; float ny; float nz; float u; float v; float tx; float ty; float tz; float tw; int32_t colour; int32_t seam; int32_t joints; int32_t weights; } AnatomyBreakCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyBreakCorner) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyBreakCorner) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, nx) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, ny) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, nz) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, u) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, v) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, tx) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, ty) == 36);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, tz) == 40);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, tw) == 44);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, colour) == 48);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, seam) == 52);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, joints) == 56);
FL_STATIC_ASSERT(offsetof(AnatomyBreakCorner, weights) == 60);
typedef struct AnatomyBreakTriangle { int32_t a; int32_t b; int32_t c; int32_t inside; } AnatomyBreakTriangle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyBreakTriangle) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyBreakTriangle) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBreakTriangle, a) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyBreakTriangle, b) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBreakTriangle, c) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyBreakTriangle, inside) == 12);
typedef struct AnatomyHurt { float limp; float side; float x; float y; float z; float force; float lift; } AnatomyHurt; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyHurt) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyHurt) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, limp) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, side) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, x) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, y) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, z) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, force) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyHurt, lift) == 24);
typedef struct AnatomyMess { int32_t drops; int32_t lumps; int32_t skins; float pool; } AnatomyMess; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyMess) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyMess) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMess, drops) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyMess, lumps) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyMess, skins) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyMess, pool) == 12);
typedef struct AnatomyLegs { int32_t hold; int32_t swing; } AnatomyLegs; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyLegs) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyLegs) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyLegs, hold) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyLegs, swing) == 4);
typedef struct AnatomyPreset { int32_t sever; int32_t burst; int32_t wound; int32_t pieces; float rich; bool bursts; } AnatomyPreset; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyPreset) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyPreset) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyPreset, sever) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyPreset, burst) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyPreset, wound) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyPreset, pieces) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyPreset, rich) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyPreset, bursts) == 20);
typedef struct AnatomyKnock { float loud; float high; } AnatomyKnock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyKnock) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyKnock) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyKnock, loud) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyKnock, high) == 4);
typedef struct AnatomyBreak { int32_t count; int32_t rings; int32_t spokes; float jitter; float share; float reach; float rim; } AnatomyBreak; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyBreak) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyBreak) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, count) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, rings) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, spokes) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, jitter) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, share) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, reach) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyBreak, rim) == 24);
typedef struct AnatomyBar { int32_t preset; int32_t reaction; int32_t weapon; int32_t ammo; int32_t room; int32_t targets; int32_t props; int32_t pieces; int32_t pools; int32_t wounds; float roll; bool slow; bool endless; bool loads; } AnatomyBar; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyBar) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyBar) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBar, preset) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyBar, reaction) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyBar, weapon) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyBar, ammo) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyBar, room) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyBar, targets) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyBar, props) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyBar, pieces) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyBar, pools) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyBar, wounds) == 36);
FL_STATIC_ASSERT(offsetof(AnatomyBar, roll) == 40);
FL_STATIC_ASSERT(offsetof(AnatomyBar, slow) == 44);
FL_STATIC_ASSERT(offsetof(AnatomyBar, endless) == 45);
FL_STATIC_ASSERT(offsetof(AnatomyBar, loads) == 46);
typedef struct AnatomyStroke { float x; float y; float to_x; float to_y; float wide; int32_t kind; int32_t r; int32_t g; int32_t b; int32_t a; int32_t sides; } AnatomyStroke; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AnatomyStroke) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(AnatomyStroke) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, x) == 0);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, y) == 4);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, to_x) == 8);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, to_y) == 12);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, wide) == 16);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, kind) == 20);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, r) == 24);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, g) == 28);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, b) == 32);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, a) == 36);
FL_STATIC_ASSERT(offsetof(AnatomyStroke, sides) == 40);
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyCorner
#define FL_TYPE_fl_arr_AnatomyCorner
typedef struct { AnatomyCorner *ptr; int64_t len; } fl_arr_AnatomyCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyPart
#define FL_TYPE_fl_arr_AnatomyPart
typedef struct { AnatomyPart *ptr; int64_t len; } fl_arr_AnatomyPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyNode
#define FL_TYPE_fl_arr_AnatomyNode
typedef struct { AnatomyNode *ptr; int64_t len; } fl_arr_AnatomyNode;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyNode) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyLook
#define FL_TYPE_fl_arr_AnatomyLook
typedef struct { AnatomyLook *ptr; int64_t len; } fl_arr_AnatomyLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomySolid
#define FL_TYPE_fl_arr_AnatomySolid
typedef struct { AnatomySolid *ptr; int64_t len; } fl_arr_AnatomySolid;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomySolid) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyMark
#define FL_TYPE_fl_arr_AnatomyMark
typedef struct { AnatomyMark *ptr; int64_t len; } fl_arr_AnatomyMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyMove
#define FL_TYPE_fl_arr_AnatomyMove
typedef struct { AnatomyMove *ptr; int64_t len; } fl_arr_AnatomyMove;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyMove) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyBreakCorner
#define FL_TYPE_fl_arr_AnatomyBreakCorner
typedef struct { AnatomyBreakCorner *ptr; int64_t len; } fl_arr_AnatomyBreakCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyBreakCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyBreakTriangle
#define FL_TYPE_fl_arr_AnatomyBreakTriangle
typedef struct { AnatomyBreakTriangle *ptr; int64_t len; } fl_arr_AnatomyBreakTriangle;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyBreakTriangle) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AnatomyStroke
#define FL_TYPE_fl_arr_AnatomyStroke
typedef struct { AnatomyStroke *ptr; int64_t len; } fl_arr_AnatomyStroke;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AnatomyStroke) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_anatomy_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_ANATOMY_FDG_ABI_VERSION 1u
uint32_t nemi_anatomy_fdg_abi_version(void); /* compare before calling the library */
void nemi_anatomy_fdg_init(void);
void nemi_anatomy_fdg_keep(void); /* what calls on this thread made so far stays until nemi_anatomy_fdg_thread_end */
void nemi_anatomy_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_anatomy_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_anatomy_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_anatomy_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_anatomy_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_anatomy_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_anatomy_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_u8 nemi_anatomy_picture(fl_str name, int32_t size, int32_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_i16 nemi_anatomy_sound(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyCorner nemi_anatomy_corners(fl_str name, int32_t look);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_indices(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyPart nemi_anatomy_parts(fl_str name, int32_t look);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyNode nemi_anatomy_nodes(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyLook nemi_anatomy_looks(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_names(fl_str name, bool of_looks);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomySolid nemi_anatomy_solids(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyMark nemi_anatomy_marks(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_surfaces(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_surface_names(void);
AnatomyFit nemi_anatomy_fit(fl_arr_f32 corners, int32_t stride, float lx, float ly, float lz, float tx, float ty, float tz);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_joints(fl_str who);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyMove nemi_anatomy_standing(float limp, float side, float walked, float walk, float shake, int32_t zone, float dx, float dz, float unit);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyMove nemi_anatomy_falling(float done, float high, float shift, float dz, float seconds, float head, bool dead, int32_t lost, float unit);
float nemi_anatomy_stride(float dt, float limp, float speed);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyMove nemi_anatomy_machine(float walked, float speed, float limp, float side, float seconds, float shake, int32_t zone, float dx, float dz, int32_t lost);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_doll(fl_str who);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_doll_joints(fl_str who);
AnatomyWalk nemi_anatomy_walk(fl_arr_AnatomySolid solids, int32_t who, int32_t what, AnatomyWalk at, AnatomySpot home, AnatomySpot player, float speed, float ease, float dt);
float nemi_anatomy_person_speed(float walk, float run, bool to_player, float legs, float limp);
float nemi_anatomy_ease(int32_t who, float legs, float limp);
AnatomySag nemi_anatomy_sag(float limp, float sx, float sz);
AnatomySpot nemi_anatomy_stand(fl_arr_AnatomySolid solids, float x, float z, float radius);
AnatomyEnd nemi_anatomy_ray(fl_arr_AnatomySolid solids, float x, float y, float z, float dx, float dy, float dz, float reach);
float nemi_anatomy_stain(fl_arr_AnatomySolid solids, float x, float y, float z, float nx, float ny, float nz, float radius);
void nemi_anatomy_drift(fl_arr_f32 rows, int32_t stride, int32_t age, float weight, float dt, bool lands);
void nemi_anatomy_cases(fl_arr_f32 rows, int32_t stride, float dt);
int32_t nemi_anatomy_grenade(fl_arr_AnatomySolid solids, fl_arr_f32 row, float dt);
AnatomyLanding nemi_anatomy_piece(fl_arr_AnatomySolid solids, fl_arr_f32 row, float dt);
bool nemi_anatomy_blown(fl_arr_f32 row, float x, float y, float z);
void nemi_anatomy_grow(fl_arr_f32 rows, int32_t stride, float dt);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_sparks(fl_arr_long dice, float x, float y, float z, float nx, float ny, float nz, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_drops(fl_arr_long dice, float x, float y, float z, float dx, float dy, float dz, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_pool(fl_arr_long dice, float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_thrown(fl_arr_long dice, int32_t kind, float dx, float dy, float dz);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_lumps(fl_arr_long dice, float x, float y, float z, float dx, float dy, float dz, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_splinter(fl_arr_long dice);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_scrap(fl_arr_long dice);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_stains(fl_arr_long dice, fl_arr_AnatomySolid solids, float x, float y, float z, float dx, float dy, float dz, int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_kick(fl_arr_long dice, float dx, float dy, float dz, float force);
AnatomyShot nemi_anatomy_shot(int32_t weapon, int32_t preset);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_pellets(fl_arr_long dice, float ax, float ay, float az, float rx, float ry, float rz, float ux, float uy, float uz, int32_t count, float spread);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_joined(fl_arr_int hits, int32_t how, int32_t most);
int32_t nemi_anatomy_first(fl_arr_f32 balls, float x, float y, float z, float dx, float dy, float dz, float reach);
float nemi_anatomy_push(int32_t weapon, int32_t what);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_told(fl_str weapon, fl_str zones, fl_str layer, bool armour, int32_t hurts, int32_t fractures, int32_t severed, int32_t gibs);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_told_blast(int32_t severed, int32_t gibs, int32_t shards);
AnatomyGun nemi_anatomy_gun(void);
int32_t nemi_anatomy_gun_holds(int32_t weapon);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_gun_sound(int32_t weapon);
int32_t nemi_anatomy_gun_left(AnatomyGun g, int32_t weapon);
AnatomyGun nemi_anatomy_gun_take(AnatomyGun g, int32_t weapon);
AnatomyGun nemi_anatomy_gun_ready(AnatomyGun g, int32_t weapon);
AnatomyGun nemi_anatomy_gun_aim(AnatomyGun g, bool wish);
AnatomyGun nemi_anatomy_gun_turn(AnatomyGun g, float by);
AnatomyGun nemi_anatomy_gun_turn_on(AnatomyGun g);
bool nemi_anatomy_gun_can_shoot(AnatomyGun g, int32_t weapon, bool endless);
AnatomyGun nemi_anatomy_gun_shoot(AnatomyGun g, int32_t weapon, bool endless);
bool nemi_anatomy_gun_can_load(AnatomyGun g);
AnatomyGun nemi_anatomy_gun_load(AnatomyGun g);
AnatomyGun nemi_anatomy_gun_go(AnatomyGun g, float dt, float walk);
AnatomyGun nemi_anatomy_gun_step(AnatomyGun g, float dt);
AnatomyHold nemi_anatomy_gun_hold(AnatomyGun g);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_zones(fl_str names, fl_arr_int parents, fl_arr_int joints, int32_t other);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_nodes_zones(fl_str names, fl_arr_int parents, fl_str zone_names);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_cut(fl_arr_AnatomyCorner corners, fl_arr_int indices, fl_arr_int parts, fl_arr_int palette, fl_arr_int of, fl_arr_f32 middles);
void nemi_anatomy_shoes(fl_arr_f32 corners, fl_arr_u8 kinds);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_skin(fl_arr_AnatomyCorner corners, fl_arr_u8 can, fl_arr_int of);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_wound(fl_arr_AnatomyCorner before, fl_arr_f32 now, fl_arr_int colours, fl_arr_int of, int32_t zone, int32_t kind, int32_t radius, int32_t deep, bool carve, bool through, float scale, float px, float py, float pz, float nx, float ny, float nz, float qx, float qy, float qz);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_on_wound(float px, float py, float pz, float nx, float ny, float nz, float up_x, float up_y, float up_z, float to_x, float to_y, float to_z, float radius, int32_t what);
AnatomyAir nemi_anatomy_air(int32_t when);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_lamps(int32_t when, float x, float y, float z, float flash);
AnatomyMeet nemi_anatomy_meet(fl_arr_AnatomyBreakCorner corners, fl_arr_AnatomyBreakTriangle triangles, float x, float y, float z, float dx, float dy, float dz, float reach);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_spin(fl_arr_long s);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_shard(fl_arr_long s, bool glass, float x, float y, float z, float low, bool border, float hx, float hy, float hz, float dx, float dy, float dz, float speed);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_ball(float x, float y, float z, float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_rod(float x, float y, float z, float to_x, float to_y, float to_z, float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_box(fl_arr_f32 at);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_square(fl_arr_f32 at);
AnatomyHurt nemi_anatomy_after(int32_t who, int32_t limp, float lean, float dx, float dy, float dz, int32_t push);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_falls(int32_t who, float side, float ahead);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_off(int32_t kind, float x, float y, float z, float dx, float dy, float dz);
AnatomyMess nemi_anatomy_mess(bool burst, float rich);
float nemi_anatomy_stump(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_state(int32_t who, int32_t what);
AnatomyLegs nemi_anatomy_legs(int32_t count, int32_t hold, int32_t swing);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_int nemi_anatomy_nearest(fl_arr_f32 at, fl_arr_f32 to);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_blast(float dx, float dy, float dz, float reach, float power);
AnatomyPreset nemi_anatomy_preset(int32_t kind);
AnatomySpot nemi_anatomy_spot(int32_t next, fl_arr_f32 others);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_knock_sound(int32_t stuff);
AnatomyKnock nemi_anatomy_knock(int32_t stuff, float speed);
AnatomyBreak nemi_anatomy_breaks(bool glass, int32_t depth);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_zones_said(fl_str before, fl_str zone_names);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_laid(float x, float y, float z, float nx, float ny, float nz, float over, float wide, float deep);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_flying(fl_arr_f32 rows, int32_t stride, int32_t thick, float scale);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_slice(float rx, float ry, float rz, float ux, float uy, float uz, float roll);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_words(fl_str list);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_f32 nemi_anatomy_inks(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_bar(AnatomyBar b, fl_str last);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_strip(int32_t weapon);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_zone_lines(fl_str zone_names, fl_arr_int of);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_str nemi_anatomy_cut_told(float roll);
/* the result lives until the call after next on this thread: copy it, or call nemi_anatomy_fdg_keep() to keep it until nemi_anatomy_fdg_thread_end() */
fl_arr_AnatomyStroke nemi_anatomy_aim(int32_t weapon, bool plays, float x, float y, float roll);

#ifdef __cplusplus
}
#endif
#endif
