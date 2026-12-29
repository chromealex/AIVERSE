/* nemi_editor_fdg.h: the C interface of the Fledge library nemi_editor_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_editor_fdg_keep() keeps it until nemi_editor_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_EDITOR_FDG_H
#define FLEDGE_NEMI_EDITOR_FDG_H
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
typedef struct Slot { int32_t line; int32_t key; int32_t key_end; int32_t from; int32_t to; } Slot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Slot) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Slot) == 4);
FL_STATIC_ASSERT(offsetof(Slot, line) == 0);
FL_STATIC_ASSERT(offsetof(Slot, key) == 4);
FL_STATIC_ASSERT(offsetof(Slot, key_end) == 8);
FL_STATIC_ASSERT(offsetof(Slot, from) == 12);
FL_STATIC_ASSERT(offsetof(Slot, to) == 16);
typedef struct Sprite { int32_t w; int32_t h; int32_t rotate; int32_t first; int32_t last; } Sprite; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Sprite) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Sprite) == 4);
FL_STATIC_ASSERT(offsetof(Sprite, w) == 0);
FL_STATIC_ASSERT(offsetof(Sprite, h) == 4);
FL_STATIC_ASSERT(offsetof(Sprite, rotate) == 8);
FL_STATIC_ASSERT(offsetof(Sprite, first) == 12);
FL_STATIC_ASSERT(offsetof(Sprite, last) == 16);
typedef struct Settings { int32_t most_page; int32_t padding; int32_t extrude; int32_t align; int32_t least_page; int32_t pow2; int32_t tight; } Settings; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Settings) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Settings) == 4);
FL_STATIC_ASSERT(offsetof(Settings, most_page) == 0);
FL_STATIC_ASSERT(offsetof(Settings, padding) == 4);
FL_STATIC_ASSERT(offsetof(Settings, extrude) == 8);
FL_STATIC_ASSERT(offsetof(Settings, align) == 12);
FL_STATIC_ASSERT(offsetof(Settings, least_page) == 16);
FL_STATIC_ASSERT(offsetof(Settings, pow2) == 20);
FL_STATIC_ASSERT(offsetof(Settings, tight) == 24);
typedef struct Color { float r; float g; float b; float a; } Color; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Color) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Color) == 4);
FL_STATIC_ASSERT(offsetof(Color, r) == 0);
FL_STATIC_ASSERT(offsetof(Color, g) == 4);
FL_STATIC_ASSERT(offsetof(Color, b) == 8);
FL_STATIC_ASSERT(offsetof(Color, a) == 12);
typedef struct Quad { float cx; float cy; float w; float h; float turn; float opacity; float u0; float v0; float u1; float v1; } Quad; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Quad) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Quad) == 4);
FL_STATIC_ASSERT(offsetof(Quad, cx) == 0);
FL_STATIC_ASSERT(offsetof(Quad, cy) == 4);
FL_STATIC_ASSERT(offsetof(Quad, w) == 8);
FL_STATIC_ASSERT(offsetof(Quad, h) == 12);
FL_STATIC_ASSERT(offsetof(Quad, turn) == 16);
FL_STATIC_ASSERT(offsetof(Quad, opacity) == 20);
FL_STATIC_ASSERT(offsetof(Quad, u0) == 24);
FL_STATIC_ASSERT(offsetof(Quad, v0) == 28);
FL_STATIC_ASSERT(offsetof(Quad, u1) == 32);
FL_STATIC_ASSERT(offsetof(Quad, v1) == 36);
typedef struct Palette { Color accent; Color trim; Color base; Color rim; int32_t finish; int32_t contour; int32_t surface; int32_t ornament; int32_t radius; int32_t stroke; int32_t lift; int32_t relief; int32_t rays; int32_t crown; int32_t pixel; } Palette; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Palette) == 108);
FL_STATIC_ASSERT(FL_ALIGNOF(Palette) == 4);
FL_STATIC_ASSERT(offsetof(Palette, accent) == 0);
FL_STATIC_ASSERT(offsetof(Palette, trim) == 16);
FL_STATIC_ASSERT(offsetof(Palette, base) == 32);
FL_STATIC_ASSERT(offsetof(Palette, rim) == 48);
FL_STATIC_ASSERT(offsetof(Palette, finish) == 64);
FL_STATIC_ASSERT(offsetof(Palette, contour) == 68);
FL_STATIC_ASSERT(offsetof(Palette, surface) == 72);
FL_STATIC_ASSERT(offsetof(Palette, ornament) == 76);
FL_STATIC_ASSERT(offsetof(Palette, radius) == 80);
FL_STATIC_ASSERT(offsetof(Palette, stroke) == 84);
FL_STATIC_ASSERT(offsetof(Palette, lift) == 88);
FL_STATIC_ASSERT(offsetof(Palette, relief) == 92);
FL_STATIC_ASSERT(offsetof(Palette, rays) == 96);
FL_STATIC_ASSERT(offsetof(Palette, crown) == 100);
FL_STATIC_ASSERT(offsetof(Palette, pixel) == 104);
typedef struct Dyes { Color border; Color surface; Color ornament; int32_t has_border; int32_t has_surface; int32_t has_ornament; int32_t panel; int32_t painted; int32_t flat; } Dyes; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Dyes) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(Dyes) == 4);
FL_STATIC_ASSERT(offsetof(Dyes, border) == 0);
FL_STATIC_ASSERT(offsetof(Dyes, surface) == 16);
FL_STATIC_ASSERT(offsetof(Dyes, ornament) == 32);
FL_STATIC_ASSERT(offsetof(Dyes, has_border) == 48);
FL_STATIC_ASSERT(offsetof(Dyes, has_surface) == 52);
FL_STATIC_ASSERT(offsetof(Dyes, has_ornament) == 56);
FL_STATIC_ASSERT(offsetof(Dyes, panel) == 60);
FL_STATIC_ASSERT(offsetof(Dyes, painted) == 64);
FL_STATIC_ASSERT(offsetof(Dyes, flat) == 68);
typedef struct GroundSpan { float low; float high; } GroundSpan; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundSpan) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundSpan) == 4);
FL_STATIC_ASSERT(offsetof(GroundSpan, low) == 0);
FL_STATIC_ASSERT(offsetof(GroundSpan, high) == 4);
typedef struct Border { float x0; float y0; float z0; float x1; float y1; float z1; int32_t who; } Border; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Border) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Border) == 4);
FL_STATIC_ASSERT(offsetof(Border, x0) == 0);
FL_STATIC_ASSERT(offsetof(Border, y0) == 4);
FL_STATIC_ASSERT(offsetof(Border, z0) == 8);
FL_STATIC_ASSERT(offsetof(Border, x1) == 12);
FL_STATIC_ASSERT(offsetof(Border, y1) == 16);
FL_STATIC_ASSERT(offsetof(Border, z1) == 20);
FL_STATIC_ASSERT(offsetof(Border, who) == 24);
typedef struct GroundArea { int32_t x0; int32_t z0; int32_t x1; int32_t z1; } GroundArea; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundArea) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundArea) == 4);
FL_STATIC_ASSERT(offsetof(GroundArea, x0) == 0);
FL_STATIC_ASSERT(offsetof(GroundArea, z0) == 4);
FL_STATIC_ASSERT(offsetof(GroundArea, x1) == 8);
FL_STATIC_ASSERT(offsetof(GroundArea, z1) == 12);
typedef struct MeshCorner { float x; float y; float z; float nx; float ny; float nz; int32_t colour; } MeshCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MeshCorner) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(MeshCorner) == 4);
FL_STATIC_ASSERT(offsetof(MeshCorner, x) == 0);
FL_STATIC_ASSERT(offsetof(MeshCorner, y) == 4);
FL_STATIC_ASSERT(offsetof(MeshCorner, z) == 8);
FL_STATIC_ASSERT(offsetof(MeshCorner, nx) == 12);
FL_STATIC_ASSERT(offsetof(MeshCorner, ny) == 16);
FL_STATIC_ASSERT(offsetof(MeshCorner, nz) == 20);
FL_STATIC_ASSERT(offsetof(MeshCorner, colour) == 24);
typedef struct Clump { int32_t w; int32_t h; float root; float height; float lean; } Clump; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Clump) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Clump) == 4);
FL_STATIC_ASSERT(offsetof(Clump, w) == 0);
FL_STATIC_ASSERT(offsetof(Clump, h) == 4);
FL_STATIC_ASSERT(offsetof(Clump, root) == 8);
FL_STATIC_ASSERT(offsetof(Clump, height) == 12);
FL_STATIC_ASSERT(offsetof(Clump, lean) == 16);
typedef struct Touched { int32_t x0; int32_t y0; int32_t x1; int32_t y1; } Touched; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Touched) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Touched) == 4);
FL_STATIC_ASSERT(offsetof(Touched, x0) == 0);
FL_STATIC_ASSERT(offsetof(Touched, y0) == 4);
FL_STATIC_ASSERT(offsetof(Touched, x1) == 8);
FL_STATIC_ASSERT(offsetof(Touched, y1) == 12);
typedef struct Dab { float x; float z; float radius; float strength; int32_t seed; } Dab; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Dab) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Dab) == 4);
FL_STATIC_ASSERT(offsetof(Dab, x) == 0);
FL_STATIC_ASSERT(offsetof(Dab, z) == 4);
FL_STATIC_ASSERT(offsetof(Dab, radius) == 8);
FL_STATIC_ASSERT(offsetof(Dab, strength) == 12);
FL_STATIC_ASSERT(offsetof(Dab, seed) == 16);
typedef struct Daub { float x; float y; float z; float radius; float strength; float hardness; int32_t seed; } Daub; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Daub) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Daub) == 4);
FL_STATIC_ASSERT(offsetof(Daub, x) == 0);
FL_STATIC_ASSERT(offsetof(Daub, y) == 4);
FL_STATIC_ASSERT(offsetof(Daub, z) == 8);
FL_STATIC_ASSERT(offsetof(Daub, radius) == 12);
FL_STATIC_ASSERT(offsetof(Daub, strength) == 16);
FL_STATIC_ASSERT(offsetof(Daub, hardness) == 20);
FL_STATIC_ASSERT(offsetof(Daub, seed) == 24);
typedef struct ProxyLook { float r; float g; float b; float a; float metallic; float roughness; float normal_scale; float occlusion; float cutoff; float turn; float move_x; float move_y; float scale_x; float scale_y; int32_t base; int32_t metal; int32_t normal; int32_t shade; int32_t masked; int32_t two_sided; int32_t colored; } ProxyLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ProxyLook) == 84);
FL_STATIC_ASSERT(FL_ALIGNOF(ProxyLook) == 4);
FL_STATIC_ASSERT(offsetof(ProxyLook, r) == 0);
FL_STATIC_ASSERT(offsetof(ProxyLook, g) == 4);
FL_STATIC_ASSERT(offsetof(ProxyLook, b) == 8);
FL_STATIC_ASSERT(offsetof(ProxyLook, a) == 12);
FL_STATIC_ASSERT(offsetof(ProxyLook, metallic) == 16);
FL_STATIC_ASSERT(offsetof(ProxyLook, roughness) == 20);
FL_STATIC_ASSERT(offsetof(ProxyLook, normal_scale) == 24);
FL_STATIC_ASSERT(offsetof(ProxyLook, occlusion) == 28);
FL_STATIC_ASSERT(offsetof(ProxyLook, cutoff) == 32);
FL_STATIC_ASSERT(offsetof(ProxyLook, turn) == 36);
FL_STATIC_ASSERT(offsetof(ProxyLook, move_x) == 40);
FL_STATIC_ASSERT(offsetof(ProxyLook, move_y) == 44);
FL_STATIC_ASSERT(offsetof(ProxyLook, scale_x) == 48);
FL_STATIC_ASSERT(offsetof(ProxyLook, scale_y) == 52);
FL_STATIC_ASSERT(offsetof(ProxyLook, base) == 56);
FL_STATIC_ASSERT(offsetof(ProxyLook, metal) == 60);
FL_STATIC_ASSERT(offsetof(ProxyLook, normal) == 64);
FL_STATIC_ASSERT(offsetof(ProxyLook, shade) == 68);
FL_STATIC_ASSERT(offsetof(ProxyLook, masked) == 72);
FL_STATIC_ASSERT(offsetof(ProxyLook, two_sided) == 76);
FL_STATIC_ASSERT(offsetof(ProxyLook, colored) == 80);
typedef struct ProxyPicture { int64_t start; int32_t w; int32_t h; int32_t repeat; int32_t nearest; } ProxyPicture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ProxyPicture) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(ProxyPicture) == 8);
FL_STATIC_ASSERT(offsetof(ProxyPicture, start) == 0);
FL_STATIC_ASSERT(offsetof(ProxyPicture, w) == 8);
FL_STATIC_ASSERT(offsetof(ProxyPicture, h) == 12);
FL_STATIC_ASSERT(offsetof(ProxyPicture, repeat) == 16);
FL_STATIC_ASSERT(offsetof(ProxyPicture, nearest) == 20);
typedef struct ProxySide { float ux; float uy; float uz; float vx; float vy; float vz; float nx; float ny; float nz; float low_u; float high_u; float low_v; float high_v; } ProxySide; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ProxySide) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(ProxySide) == 4);
FL_STATIC_ASSERT(offsetof(ProxySide, ux) == 0);
FL_STATIC_ASSERT(offsetof(ProxySide, uy) == 4);
FL_STATIC_ASSERT(offsetof(ProxySide, uz) == 8);
FL_STATIC_ASSERT(offsetof(ProxySide, vx) == 12);
FL_STATIC_ASSERT(offsetof(ProxySide, vy) == 16);
FL_STATIC_ASSERT(offsetof(ProxySide, vz) == 20);
FL_STATIC_ASSERT(offsetof(ProxySide, nx) == 24);
FL_STATIC_ASSERT(offsetof(ProxySide, ny) == 28);
FL_STATIC_ASSERT(offsetof(ProxySide, nz) == 32);
FL_STATIC_ASSERT(offsetof(ProxySide, low_u) == 36);
FL_STATIC_ASSERT(offsetof(ProxySide, high_u) == 40);
FL_STATIC_ASSERT(offsetof(ProxySide, low_v) == 44);
FL_STATIC_ASSERT(offsetof(ProxySide, high_v) == 48);
typedef struct Ray { float x; float y; float z; float to_x; float to_y; float to_z; } Ray; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Ray) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Ray) == 4);
FL_STATIC_ASSERT(offsetof(Ray, x) == 0);
FL_STATIC_ASSERT(offsetof(Ray, y) == 4);
FL_STATIC_ASSERT(offsetof(Ray, z) == 8);
FL_STATIC_ASSERT(offsetof(Ray, to_x) == 12);
FL_STATIC_ASSERT(offsetof(Ray, to_y) == 16);
FL_STATIC_ASSERT(offsetof(Ray, to_z) == 20);
typedef struct PickBox { float x; float y; float z; float half_x; float half_y; float half_z; float yaw; } PickBox; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PickBox) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(PickBox) == 4);
FL_STATIC_ASSERT(offsetof(PickBox, x) == 0);
FL_STATIC_ASSERT(offsetof(PickBox, y) == 4);
FL_STATIC_ASSERT(offsetof(PickBox, z) == 8);
FL_STATIC_ASSERT(offsetof(PickBox, half_x) == 12);
FL_STATIC_ASSERT(offsetof(PickBox, half_y) == 16);
FL_STATIC_ASSERT(offsetof(PickBox, half_z) == 20);
FL_STATIC_ASSERT(offsetof(PickBox, yaw) == 24);
typedef struct PickHit { int32_t number; float distance; } PickHit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PickHit) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(PickHit) == 4);
FL_STATIC_ASSERT(offsetof(PickHit, number) == 0);
FL_STATIC_ASSERT(offsetof(PickHit, distance) == 4);
#ifndef FLEDGE_vec3
#define FLEDGE_vec3
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct HandleEye { vec3 at; vec3 ahead; float w; float h; float half; float slope; int32_t flat; } HandleEye; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandleEye) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(HandleEye) == 4);
FL_STATIC_ASSERT(offsetof(HandleEye, at) == 0);
FL_STATIC_ASSERT(offsetof(HandleEye, ahead) == 12);
FL_STATIC_ASSERT(offsetof(HandleEye, w) == 24);
FL_STATIC_ASSERT(offsetof(HandleEye, h) == 28);
FL_STATIC_ASSERT(offsetof(HandleEye, half) == 32);
FL_STATIC_ASSERT(offsetof(HandleEye, slope) == 36);
FL_STATIC_ASSERT(offsetof(HandleEye, flat) == 40);
typedef struct HandleAxes { vec3 x; vec3 y; vec3 z; } HandleAxes; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandleAxes) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(HandleAxes) == 4);
FL_STATIC_ASSERT(offsetof(HandleAxes, x) == 0);
FL_STATIC_ASSERT(offsetof(HandleAxes, y) == 12);
FL_STATIC_ASSERT(offsetof(HandleAxes, z) == 24);
typedef struct HandleSet { vec3 pivot; HandleAxes axes; int32_t tool; int32_t upright; } HandleSet; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandleSet) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(HandleSet) == 4);
FL_STATIC_ASSERT(offsetof(HandleSet, pivot) == 0);
FL_STATIC_ASSERT(offsetof(HandleSet, axes) == 12);
FL_STATIC_ASSERT(offsetof(HandleSet, tool) == 48);
FL_STATIC_ASSERT(offsetof(HandleSet, upright) == 52);
typedef struct HandleDrag { vec3 pivot; vec3 dir; HandleAxes axes; vec3 normal; vec3 start_hit; vec3 start_dir; vec3 move; float start_t; float start_x; float length_px; float reach; float last_angle; float turned; float center_x; float center_y; float value; int32_t axis; int32_t tool; int32_t facing; int32_t snapping; } HandleDrag; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandleDrag) == 160);
FL_STATIC_ASSERT(FL_ALIGNOF(HandleDrag) == 4);
FL_STATIC_ASSERT(offsetof(HandleDrag, pivot) == 0);
FL_STATIC_ASSERT(offsetof(HandleDrag, dir) == 12);
FL_STATIC_ASSERT(offsetof(HandleDrag, axes) == 24);
FL_STATIC_ASSERT(offsetof(HandleDrag, normal) == 60);
FL_STATIC_ASSERT(offsetof(HandleDrag, start_hit) == 72);
FL_STATIC_ASSERT(offsetof(HandleDrag, start_dir) == 84);
FL_STATIC_ASSERT(offsetof(HandleDrag, move) == 96);
FL_STATIC_ASSERT(offsetof(HandleDrag, start_t) == 108);
FL_STATIC_ASSERT(offsetof(HandleDrag, start_x) == 112);
FL_STATIC_ASSERT(offsetof(HandleDrag, length_px) == 116);
FL_STATIC_ASSERT(offsetof(HandleDrag, reach) == 120);
FL_STATIC_ASSERT(offsetof(HandleDrag, last_angle) == 124);
FL_STATIC_ASSERT(offsetof(HandleDrag, turned) == 128);
FL_STATIC_ASSERT(offsetof(HandleDrag, center_x) == 132);
FL_STATIC_ASSERT(offsetof(HandleDrag, center_y) == 136);
FL_STATIC_ASSERT(offsetof(HandleDrag, value) == 140);
FL_STATIC_ASSERT(offsetof(HandleDrag, axis) == 144);
FL_STATIC_ASSERT(offsetof(HandleDrag, tool) == 148);
FL_STATIC_ASSERT(offsetof(HandleDrag, facing) == 152);
FL_STATIC_ASSERT(offsetof(HandleDrag, snapping) == 156);
typedef struct HandleSteps { float move; float turn; float scale; int32_t on; } HandleSteps; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(HandleSteps) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(HandleSteps) == 4);
FL_STATIC_ASSERT(offsetof(HandleSteps, move) == 0);
FL_STATIC_ASSERT(offsetof(HandleSteps, turn) == 4);
FL_STATIC_ASSERT(offsetof(HandleSteps, scale) == 8);
FL_STATIC_ASSERT(offsetof(HandleSteps, on) == 12);
typedef struct FlatTriangle { float ax; float ay; float bx; float by; float cx; float cy; uint32_t color; } FlatTriangle; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FlatTriangle) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(FlatTriangle) == 4);
FL_STATIC_ASSERT(offsetof(FlatTriangle, ax) == 0);
FL_STATIC_ASSERT(offsetof(FlatTriangle, ay) == 4);
FL_STATIC_ASSERT(offsetof(FlatTriangle, bx) == 8);
FL_STATIC_ASSERT(offsetof(FlatTriangle, by) == 12);
FL_STATIC_ASSERT(offsetof(FlatTriangle, cx) == 16);
FL_STATIC_ASSERT(offsetof(FlatTriangle, cy) == 20);
FL_STATIC_ASSERT(offsetof(FlatTriangle, color) == 24);
typedef struct Knob { vec3 at; float radius; } Knob; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Knob) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Knob) == 4);
FL_STATIC_ASSERT(offsetof(Knob, at) == 0);
FL_STATIC_ASSERT(offsetof(Knob, radius) == 12);
typedef struct PullDrag { Knob from; Knob now; vec3 normal; vec3 start; int32_t number; int32_t sizes; int32_t good; } PullDrag; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PullDrag) == 68);
FL_STATIC_ASSERT(FL_ALIGNOF(PullDrag) == 4);
FL_STATIC_ASSERT(offsetof(PullDrag, from) == 0);
FL_STATIC_ASSERT(offsetof(PullDrag, now) == 16);
FL_STATIC_ASSERT(offsetof(PullDrag, normal) == 32);
FL_STATIC_ASSERT(offsetof(PullDrag, start) == 44);
FL_STATIC_ASSERT(offsetof(PullDrag, number) == 56);
FL_STATIC_ASSERT(offsetof(PullDrag, sizes) == 60);
FL_STATIC_ASSERT(offsetof(PullDrag, good) == 64);
typedef struct FlatMark { vec3 a; vec3 b; float width; float size; uint32_t color; int32_t kind; int32_t parts; } FlatMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FlatMark) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(FlatMark) == 4);
FL_STATIC_ASSERT(offsetof(FlatMark, a) == 0);
FL_STATIC_ASSERT(offsetof(FlatMark, b) == 12);
FL_STATIC_ASSERT(offsetof(FlatMark, width) == 24);
FL_STATIC_ASSERT(offsetof(FlatMark, size) == 28);
FL_STATIC_ASSERT(offsetof(FlatMark, color) == 32);
FL_STATIC_ASSERT(offsetof(FlatMark, kind) == 36);
FL_STATIC_ASSERT(offsetof(FlatMark, parts) == 40);
typedef struct BrushRing { vec3 center; float radius; int32_t ball; int32_t fills; } BrushRing; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BrushRing) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(BrushRing) == 4);
FL_STATIC_ASSERT(offsetof(BrushRing, center) == 0);
FL_STATIC_ASSERT(offsetof(BrushRing, radius) == 12);
FL_STATIC_ASSERT(offsetof(BrushRing, ball) == 16);
FL_STATIC_ASSERT(offsetof(BrushRing, fills) == 20);
typedef struct SceneLine { vec3 a; vec3 b; uint32_t color; } SceneLine; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SceneLine) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(SceneLine) == 4);
FL_STATIC_ASSERT(offsetof(SceneLine, a) == 0);
FL_STATIC_ASSERT(offsetof(SceneLine, b) == 12);
FL_STATIC_ASSERT(offsetof(SceneLine, color) == 24);
typedef struct NatureArrow { vec3 at; float dx; float dz; float strength; int32_t fire; } NatureArrow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(NatureArrow) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(NatureArrow) == 4);
FL_STATIC_ASSERT(offsetof(NatureArrow, at) == 0);
FL_STATIC_ASSERT(offsetof(NatureArrow, dx) == 12);
FL_STATIC_ASSERT(offsetof(NatureArrow, dz) == 16);
FL_STATIC_ASSERT(offsetof(NatureArrow, strength) == 20);
FL_STATIC_ASSERT(offsetof(NatureArrow, fire) == 24);
typedef struct MapFlash { float lift; uint32_t fill; uint32_t edge; } MapFlash; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(MapFlash) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(MapFlash) == 4);
FL_STATIC_ASSERT(offsetof(MapFlash, lift) == 0);
FL_STATIC_ASSERT(offsetof(MapFlash, fill) == 4);
FL_STATIC_ASSERT(offsetof(MapFlash, edge) == 8);
typedef struct LivingShape { vec3 right; vec3 up; vec3 ahead; float h; float w; int32_t seen; int32_t leafy; } LivingShape; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingShape) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingShape) == 4);
FL_STATIC_ASSERT(offsetof(LivingShape, right) == 0);
FL_STATIC_ASSERT(offsetof(LivingShape, up) == 12);
FL_STATIC_ASSERT(offsetof(LivingShape, ahead) == 24);
FL_STATIC_ASSERT(offsetof(LivingShape, h) == 36);
FL_STATIC_ASSERT(offsetof(LivingShape, w) == 40);
FL_STATIC_ASSERT(offsetof(LivingShape, seen) == 44);
FL_STATIC_ASSERT(offsetof(LivingShape, leafy) == 48);
typedef struct LivingPlant { vec3 at; vec3 up; vec3 east; int32_t size; int32_t foliage; int32_t shrub; int32_t known; } LivingPlant; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingPlant) == 52);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingPlant) == 4);
FL_STATIC_ASSERT(offsetof(LivingPlant, at) == 0);
FL_STATIC_ASSERT(offsetof(LivingPlant, up) == 12);
FL_STATIC_ASSERT(offsetof(LivingPlant, east) == 24);
FL_STATIC_ASSERT(offsetof(LivingPlant, size) == 36);
FL_STATIC_ASSERT(offsetof(LivingPlant, foliage) == 40);
FL_STATIC_ASSERT(offsetof(LivingPlant, shrub) == 44);
FL_STATIC_ASSERT(offsetof(LivingPlant, known) == 48);
typedef struct LivingCorner { vec3 at; vec3 facing; int32_t leafy; } LivingCorner; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingCorner) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingCorner) == 4);
FL_STATIC_ASSERT(offsetof(LivingCorner, at) == 0);
FL_STATIC_ASSERT(offsetof(LivingCorner, facing) == 12);
FL_STATIC_ASSERT(offsetof(LivingCorner, leafy) == 24);
typedef struct LivingPick { float distance; int32_t chunk; int32_t bytes; int32_t state; } LivingPick; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingPick) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingPick) == 4);
FL_STATIC_ASSERT(offsetof(LivingPick, distance) == 0);
FL_STATIC_ASSERT(offsetof(LivingPick, chunk) == 4);
FL_STATIC_ASSERT(offsetof(LivingPick, bytes) == 8);
FL_STATIC_ASSERT(offsetof(LivingPick, state) == 12);
typedef struct LivingCamera { vec3 eye; vec3 target; vec3 ahead; float inner; float distance; int32_t flat; } LivingCamera; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingCamera) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingCamera) == 4);
FL_STATIC_ASSERT(offsetof(LivingCamera, eye) == 0);
FL_STATIC_ASSERT(offsetof(LivingCamera, target) == 12);
FL_STATIC_ASSERT(offsetof(LivingCamera, ahead) == 24);
FL_STATIC_ASSERT(offsetof(LivingCamera, inner) == 36);
FL_STATIC_ASSERT(offsetof(LivingCamera, distance) == 40);
FL_STATIC_ASSERT(offsetof(LivingCamera, flat) == 44);
typedef struct LivingChunk { int32_t first; int32_t count; int32_t there; } LivingChunk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingChunk) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingChunk) == 4);
FL_STATIC_ASSERT(offsetof(LivingChunk, first) == 0);
FL_STATIC_ASSERT(offsetof(LivingChunk, count) == 4);
FL_STATIC_ASSERT(offsetof(LivingChunk, there) == 8);
typedef struct LivingFade { float before; int32_t far; int32_t known; } LivingFade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingFade) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingFade) == 4);
FL_STATIC_ASSERT(offsetof(LivingFade, before) == 0);
FL_STATIC_ASSERT(offsetof(LivingFade, far) == 4);
FL_STATIC_ASSERT(offsetof(LivingFade, known) == 8);
typedef struct LivingSeason { int32_t season; int32_t cover; } LivingSeason; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingSeason) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingSeason) == 4);
FL_STATIC_ASSERT(offsetof(LivingSeason, season) == 0);
FL_STATIC_ASSERT(offsetof(LivingSeason, cover) == 4);
typedef struct LivingTint { float r; float g; float b; float a; } LivingTint; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingTint) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingTint) == 4);
FL_STATIC_ASSERT(offsetof(LivingTint, r) == 0);
FL_STATIC_ASSERT(offsetof(LivingTint, g) == 4);
FL_STATIC_ASSERT(offsetof(LivingTint, b) == 8);
FL_STATIC_ASSERT(offsetof(LivingTint, a) == 12);
typedef struct LivingSway { float x; float z; float phase; } LivingSway; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingSway) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingSway) == 4);
FL_STATIC_ASSERT(offsetof(LivingSway, x) == 0);
FL_STATIC_ASSERT(offsetof(LivingSway, z) == 4);
FL_STATIC_ASSERT(offsetof(LivingSway, phase) == 8);
typedef struct LivingTrunk { vec3 center; vec3 axis; vec3 right; float radius; float half; int32_t turned; int32_t trunk_radius; int32_t trunk_height; } LivingTrunk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LivingTrunk) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(LivingTrunk) == 4);
FL_STATIC_ASSERT(offsetof(LivingTrunk, center) == 0);
FL_STATIC_ASSERT(offsetof(LivingTrunk, axis) == 12);
FL_STATIC_ASSERT(offsetof(LivingTrunk, right) == 24);
FL_STATIC_ASSERT(offsetof(LivingTrunk, radius) == 36);
FL_STATIC_ASSERT(offsetof(LivingTrunk, half) == 40);
FL_STATIC_ASSERT(offsetof(LivingTrunk, turned) == 44);
FL_STATIC_ASSERT(offsetof(LivingTrunk, trunk_radius) == 48);
FL_STATIC_ASSERT(offsetof(LivingTrunk, trunk_height) == 52);
typedef struct FlatEvent { double x; double y; double dx; double dy; double amount; int32_t kind; } FlatEvent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FlatEvent) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(FlatEvent) == 8);
FL_STATIC_ASSERT(offsetof(FlatEvent, x) == 0);
FL_STATIC_ASSERT(offsetof(FlatEvent, y) == 8);
FL_STATIC_ASSERT(offsetof(FlatEvent, dx) == 16);
FL_STATIC_ASSERT(offsetof(FlatEvent, dy) == 24);
FL_STATIC_ASSERT(offsetof(FlatEvent, amount) == 32);
FL_STATIC_ASSERT(offsetof(FlatEvent, kind) == 40);
typedef struct FlatHand { double press_x; double press_y; double travel; double pressure; int32_t held; int32_t dragging; int32_t aborted; } FlatHand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FlatHand) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(FlatHand) == 8);
FL_STATIC_ASSERT(offsetof(FlatHand, press_x) == 0);
FL_STATIC_ASSERT(offsetof(FlatHand, press_y) == 8);
FL_STATIC_ASSERT(offsetof(FlatHand, travel) == 16);
FL_STATIC_ASSERT(offsetof(FlatHand, pressure) == 24);
FL_STATIC_ASSERT(offsetof(FlatHand, held) == 32);
FL_STATIC_ASSERT(offsetof(FlatHand, dragging) == 36);
FL_STATIC_ASSERT(offsetof(FlatHand, aborted) == 40);
typedef struct FlatSample { double x; double y; float motion_x; float motion_y; float pan_x; float pan_y; float zoom; float pressure; int32_t left; int32_t middle; int32_t right; int32_t pointer; int32_t moved; int32_t pen; int32_t draws; int32_t lists; int32_t rotates; int32_t deletes; int32_t cancels; int32_t right_ends; int32_t undoes; int32_t redoes; int32_t command; } FlatSample; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(FlatSample) == 104);
FL_STATIC_ASSERT(FL_ALIGNOF(FlatSample) == 8);
FL_STATIC_ASSERT(offsetof(FlatSample, x) == 0);
FL_STATIC_ASSERT(offsetof(FlatSample, y) == 8);
FL_STATIC_ASSERT(offsetof(FlatSample, motion_x) == 16);
FL_STATIC_ASSERT(offsetof(FlatSample, motion_y) == 20);
FL_STATIC_ASSERT(offsetof(FlatSample, pan_x) == 24);
FL_STATIC_ASSERT(offsetof(FlatSample, pan_y) == 28);
FL_STATIC_ASSERT(offsetof(FlatSample, zoom) == 32);
FL_STATIC_ASSERT(offsetof(FlatSample, pressure) == 36);
FL_STATIC_ASSERT(offsetof(FlatSample, left) == 40);
FL_STATIC_ASSERT(offsetof(FlatSample, middle) == 44);
FL_STATIC_ASSERT(offsetof(FlatSample, right) == 48);
FL_STATIC_ASSERT(offsetof(FlatSample, pointer) == 52);
FL_STATIC_ASSERT(offsetof(FlatSample, moved) == 56);
FL_STATIC_ASSERT(offsetof(FlatSample, pen) == 60);
FL_STATIC_ASSERT(offsetof(FlatSample, draws) == 64);
FL_STATIC_ASSERT(offsetof(FlatSample, lists) == 68);
FL_STATIC_ASSERT(offsetof(FlatSample, rotates) == 72);
FL_STATIC_ASSERT(offsetof(FlatSample, deletes) == 76);
FL_STATIC_ASSERT(offsetof(FlatSample, cancels) == 80);
FL_STATIC_ASSERT(offsetof(FlatSample, right_ends) == 84);
FL_STATIC_ASSERT(offsetof(FlatSample, undoes) == 88);
FL_STATIC_ASSERT(offsetof(FlatSample, redoes) == 92);
FL_STATIC_ASSERT(offsetof(FlatSample, command) == 96);
typedef struct PreviewHand { double travel; double touch_travel; int32_t held; int32_t armed; int32_t touched; int32_t several; int32_t touch_armed; } PreviewHand; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PreviewHand) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(PreviewHand) == 8);
FL_STATIC_ASSERT(offsetof(PreviewHand, travel) == 0);
FL_STATIC_ASSERT(offsetof(PreviewHand, touch_travel) == 8);
FL_STATIC_ASSERT(offsetof(PreviewHand, held) == 16);
FL_STATIC_ASSERT(offsetof(PreviewHand, armed) == 20);
FL_STATIC_ASSERT(offsetof(PreviewHand, touched) == 24);
FL_STATIC_ASSERT(offsetof(PreviewHand, several) == 28);
FL_STATIC_ASSERT(offsetof(PreviewHand, touch_armed) == 32);
typedef struct PreviewAct { PreviewHand hand; int32_t picks; int32_t drags; int32_t touch_drags; } PreviewAct; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PreviewAct) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(PreviewAct) == 8);
FL_STATIC_ASSERT(offsetof(PreviewAct, hand) == 0);
FL_STATIC_ASSERT(offsetof(PreviewAct, picks) == 40);
FL_STATIC_ASSERT(offsetof(PreviewAct, drags) == 44);
FL_STATIC_ASSERT(offsetof(PreviewAct, touch_drags) == 48);
#ifndef FLEDGE_vec2
#define FLEDGE_vec2
typedef struct vec2 { float x; float y; } vec2; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec2) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(vec2) == 4);
FL_STATIC_ASSERT(offsetof(vec2, x) == 0);
FL_STATIC_ASSERT(offsetof(vec2, y) == 4);
typedef struct PreviewPress { vec2 motion; vec2 touch_motion; int32_t left; int32_t middle; int32_t right; int32_t shift; int32_t starts; int32_t ends; int32_t finger0; int32_t finger1; int32_t touch_starts; int32_t touch_ends; } PreviewPress; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PreviewPress) == 56);
FL_STATIC_ASSERT(FL_ALIGNOF(PreviewPress) == 4);
FL_STATIC_ASSERT(offsetof(PreviewPress, motion) == 0);
FL_STATIC_ASSERT(offsetof(PreviewPress, touch_motion) == 8);
FL_STATIC_ASSERT(offsetof(PreviewPress, left) == 16);
FL_STATIC_ASSERT(offsetof(PreviewPress, middle) == 20);
FL_STATIC_ASSERT(offsetof(PreviewPress, right) == 24);
FL_STATIC_ASSERT(offsetof(PreviewPress, shift) == 28);
FL_STATIC_ASSERT(offsetof(PreviewPress, starts) == 32);
FL_STATIC_ASSERT(offsetof(PreviewPress, ends) == 36);
FL_STATIC_ASSERT(offsetof(PreviewPress, finger0) == 40);
FL_STATIC_ASSERT(offsetof(PreviewPress, finger1) == 44);
FL_STATIC_ASSERT(offsetof(PreviewPress, touch_starts) == 48);
FL_STATIC_ASSERT(offsetof(PreviewPress, touch_ends) == 52);
typedef struct PreviewView { double x; double y; double z; double distance; double yaw; double pitch; } PreviewView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PreviewView) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(PreviewView) == 8);
FL_STATIC_ASSERT(offsetof(PreviewView, x) == 0);
FL_STATIC_ASSERT(offsetof(PreviewView, y) == 8);
FL_STATIC_ASSERT(offsetof(PreviewView, z) == 16);
FL_STATIC_ASSERT(offsetof(PreviewView, distance) == 24);
FL_STATIC_ASSERT(offsetof(PreviewView, yaw) == 32);
FL_STATIC_ASSERT(offsetof(PreviewView, pitch) == 40);
typedef struct PreviewWay { double seconds; double height; vec2 look; vec2 orbit; vec2 pan; vec3 move; float zoom; int32_t quick; } PreviewWay; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PreviewWay) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(PreviewWay) == 8);
FL_STATIC_ASSERT(offsetof(PreviewWay, seconds) == 0);
FL_STATIC_ASSERT(offsetof(PreviewWay, height) == 8);
FL_STATIC_ASSERT(offsetof(PreviewWay, look) == 16);
FL_STATIC_ASSERT(offsetof(PreviewWay, orbit) == 24);
FL_STATIC_ASSERT(offsetof(PreviewWay, pan) == 32);
FL_STATIC_ASSERT(offsetof(PreviewWay, move) == 40);
FL_STATIC_ASSERT(offsetof(PreviewWay, zoom) == 52);
FL_STATIC_ASSERT(offsetof(PreviewWay, quick) == 56);
typedef struct OrbitView { vec3 target; float distance; float yaw; float pitch; } OrbitView; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OrbitView) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(OrbitView) == 4);
FL_STATIC_ASSERT(offsetof(OrbitView, target) == 0);
FL_STATIC_ASSERT(offsetof(OrbitView, distance) == 12);
FL_STATIC_ASSERT(offsetof(OrbitView, yaw) == 16);
FL_STATIC_ASSERT(offsetof(OrbitView, pitch) == 20);
typedef struct PeerLine { vec3 from; vec3 to; int32_t faint; } PeerLine; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PeerLine) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(PeerLine) == 4);
FL_STATIC_ASSERT(offsetof(PeerLine, from) == 0);
FL_STATIC_ASSERT(offsetof(PeerLine, to) == 12);
FL_STATIC_ASSERT(offsetof(PeerLine, faint) == 24);
typedef struct AudioChoice { int32_t sounds; int32_t music; float sound_quality; float music_quality; int32_t max_rate; int32_t mono; float long_sound; int32_t lossy; } AudioChoice; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AudioChoice) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(AudioChoice) == 4);
FL_STATIC_ASSERT(offsetof(AudioChoice, sounds) == 0);
FL_STATIC_ASSERT(offsetof(AudioChoice, music) == 4);
FL_STATIC_ASSERT(offsetof(AudioChoice, sound_quality) == 8);
FL_STATIC_ASSERT(offsetof(AudioChoice, music_quality) == 12);
FL_STATIC_ASSERT(offsetof(AudioChoice, max_rate) == 16);
FL_STATIC_ASSERT(offsetof(AudioChoice, mono) == 20);
FL_STATIC_ASSERT(offsetof(AudioChoice, long_sound) == 24);
FL_STATIC_ASSERT(offsetof(AudioChoice, lossy) == 28);
typedef struct AudioFile { int32_t codec; int32_t long_codec; float quality; float long_quality; int32_t mono; int32_t music; int32_t forced; int32_t repeats; } AudioFile; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AudioFile) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(AudioFile) == 4);
FL_STATIC_ASSERT(offsetof(AudioFile, codec) == 0);
FL_STATIC_ASSERT(offsetof(AudioFile, long_codec) == 4);
FL_STATIC_ASSERT(offsetof(AudioFile, quality) == 8);
FL_STATIC_ASSERT(offsetof(AudioFile, long_quality) == 12);
FL_STATIC_ASSERT(offsetof(AudioFile, mono) == 16);
FL_STATIC_ASSERT(offsetof(AudioFile, music) == 20);
FL_STATIC_ASSERT(offsetof(AudioFile, forced) == 24);
FL_STATIC_ASSERT(offsetof(AudioFile, repeats) == 28);
typedef struct Order { double scale; int32_t excluded; int32_t level; int32_t resize; int32_t most; int32_t block; int32_t srgb; int32_t mipmaps; int32_t alpha; int32_t fixed; } Order; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Order) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(Order) == 8);
FL_STATIC_ASSERT(offsetof(Order, scale) == 0);
FL_STATIC_ASSERT(offsetof(Order, excluded) == 8);
FL_STATIC_ASSERT(offsetof(Order, level) == 12);
FL_STATIC_ASSERT(offsetof(Order, resize) == 16);
FL_STATIC_ASSERT(offsetof(Order, most) == 20);
FL_STATIC_ASSERT(offsetof(Order, block) == 24);
FL_STATIC_ASSERT(offsetof(Order, srgb) == 28);
FL_STATIC_ASSERT(offsetof(Order, mipmaps) == 32);
FL_STATIC_ASSERT(offsetof(Order, alpha) == 36);
FL_STATIC_ASSERT(offsetof(Order, fixed) == 40);
typedef struct Extent { int32_t w; int32_t h; } Extent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Extent) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Extent) == 4);
FL_STATIC_ASSERT(offsetof(Extent, w) == 0);
FL_STATIC_ASSERT(offsetof(Extent, h) == 4);
typedef struct AtlasGroupRow { int64_t used; int64_t area; int32_t textures; int32_t unique; int32_t pages; } AtlasGroupRow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(AtlasGroupRow) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(AtlasGroupRow) == 8);
FL_STATIC_ASSERT(offsetof(AtlasGroupRow, used) == 0);
FL_STATIC_ASSERT(offsetof(AtlasGroupRow, area) == 8);
FL_STATIC_ASSERT(offsetof(AtlasGroupRow, textures) == 16);
FL_STATIC_ASSERT(offsetof(AtlasGroupRow, unique) == 20);
FL_STATIC_ASSERT(offsetof(AtlasGroupRow, pages) == 24);
typedef struct SplitPart { int64_t size; int64_t files; } SplitPart; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SplitPart) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SplitPart) == 8);
FL_STATIC_ASSERT(offsetof(SplitPart, size) == 0);
FL_STATIC_ASSERT(offsetof(SplitPart, files) == 8);
typedef struct PackedFile { int64_t raw; int64_t stored; bool packed; bool copy; } PackedFile; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PackedFile) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PackedFile) == 8);
FL_STATIC_ASSERT(offsetof(PackedFile, raw) == 0);
FL_STATIC_ASSERT(offsetof(PackedFile, stored) == 8);
FL_STATIC_ASSERT(offsetof(PackedFile, packed) == 16);
FL_STATIC_ASSERT(offsetof(PackedFile, copy) == 17);
typedef struct ChangedFile { int64_t before; int64_t after; } ChangedFile; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ChangedFile) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ChangedFile) == 8);
FL_STATIC_ASSERT(offsetof(ChangedFile, before) == 0);
FL_STATIC_ASSERT(offsetof(ChangedFile, after) == 8);
typedef struct IconLook { float padding; float margin; float corner; Color colour; bool has_colour; bool opaque; bool circle; } IconLook; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(IconLook) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(IconLook) == 4);
FL_STATIC_ASSERT(offsetof(IconLook, padding) == 0);
FL_STATIC_ASSERT(offsetof(IconLook, margin) == 4);
FL_STATIC_ASSERT(offsetof(IconLook, corner) == 8);
FL_STATIC_ASSERT(offsetof(IconLook, colour) == 12);
FL_STATIC_ASSERT(offsetof(IconLook, has_colour) == 28);
FL_STATIC_ASSERT(offsetof(IconLook, opaque) == 29);
FL_STATIC_ASSERT(offsetof(IconLook, circle) == 30);
typedef struct Span { int64_t center; int64_t half; } Span; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Span) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Span) == 8);
FL_STATIC_ASSERT(offsetof(Span, center) == 0);
FL_STATIC_ASSERT(offsetof(Span, half) == 8);
typedef struct Parts { int32_t game; int32_t at; int32_t text; int32_t picture; int32_t second; } Parts; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Parts) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Parts) == 4);
FL_STATIC_ASSERT(offsetof(Parts, game) == 0);
FL_STATIC_ASSERT(offsetof(Parts, at) == 4);
FL_STATIC_ASSERT(offsetof(Parts, text) == 8);
FL_STATIC_ASSERT(offsetof(Parts, picture) == 12);
FL_STATIC_ASSERT(offsetof(Parts, second) == 16);
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Slot
#define FL_TYPE_fl_arr_Slot
typedef struct { Slot *ptr; int64_t len; } fl_arr_Slot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Slot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Sprite
#define FL_TYPE_fl_arr_Sprite
typedef struct { Sprite *ptr; int64_t len; } fl_arr_Sprite;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Sprite) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__long
#define FL_TYPE_fl_fn_int__long
typedef struct { int64_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__ptr
#define FL_TYPE_fl_fn_void__ptr
typedef struct { void * (*fn)(void *ctx); void *ctx; } fl_fn_void__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__ptr
#define FL_TYPE_fl_fn_int_int__ptr
typedef struct { void * (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i16
#define FL_TYPE_fl_arr_i16
typedef struct { int16_t *ptr; int64_t len; } fl_arr_i16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_i8
#define FL_TYPE_fl_arr_i8
typedef struct { int8_t *ptr; int64_t len; } fl_arr_i8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_i8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Border
#define FL_TYPE_fl_arr_Border
typedef struct { Border *ptr; int64_t len; } fl_arr_Border;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Border) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_MeshCorner
#define FL_TYPE_fl_arr_MeshCorner
typedef struct { MeshCorner *ptr; int64_t len; } fl_arr_MeshCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_MeshCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u16
#define FL_TYPE_fl_arr_u16
typedef struct { uint16_t *ptr; int64_t len; } fl_arr_u16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ProxyLook
#define FL_TYPE_fl_arr_ProxyLook
typedef struct { ProxyLook *ptr; int64_t len; } fl_arr_ProxyLook;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ProxyLook) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ProxyPicture
#define FL_TYPE_fl_arr_ProxyPicture
typedef struct { ProxyPicture *ptr; int64_t len; } fl_arr_ProxyPicture;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ProxyPicture) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PickBox
#define FL_TYPE_fl_arr_PickBox
typedef struct { PickBox *ptr; int64_t len; } fl_arr_PickBox;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PickBox) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FlatTriangle
#define FL_TYPE_fl_arr_FlatTriangle
typedef struct { FlatTriangle *ptr; int64_t len; } fl_arr_FlatTriangle;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FlatTriangle) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Knob
#define FL_TYPE_fl_arr_Knob
typedef struct { Knob *ptr; int64_t len; } fl_arr_Knob;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Knob) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FlatMark
#define FL_TYPE_fl_arr_FlatMark
typedef struct { FlatMark *ptr; int64_t len; } fl_arr_FlatMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FlatMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SceneLine
#define FL_TYPE_fl_arr_SceneLine
typedef struct { SceneLine *ptr; int64_t len; } fl_arr_SceneLine;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SceneLine) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_NatureArrow
#define FL_TYPE_fl_arr_NatureArrow
typedef struct { NatureArrow *ptr; int64_t len; } fl_arr_NatureArrow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_NatureArrow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LivingShape
#define FL_TYPE_fl_arr_LivingShape
typedef struct { LivingShape *ptr; int64_t len; } fl_arr_LivingShape;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LivingShape) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LivingPlant
#define FL_TYPE_fl_arr_LivingPlant
typedef struct { LivingPlant *ptr; int64_t len; } fl_arr_LivingPlant;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LivingPlant) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LivingCorner
#define FL_TYPE_fl_arr_LivingCorner
typedef struct { LivingCorner *ptr; int64_t len; } fl_arr_LivingCorner;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LivingCorner) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LivingPick
#define FL_TYPE_fl_arr_LivingPick
typedef struct { LivingPick *ptr; int64_t len; } fl_arr_LivingPick;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LivingPick) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LivingChunk
#define FL_TYPE_fl_arr_LivingChunk
typedef struct { LivingChunk *ptr; int64_t len; } fl_arr_LivingChunk;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LivingChunk) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LivingFade
#define FL_TYPE_fl_arr_LivingFade
typedef struct { LivingFade *ptr; int64_t len; } fl_arr_LivingFade;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LivingFade) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_FlatEvent
#define FL_TYPE_fl_arr_FlatEvent
typedef struct { FlatEvent *ptr; int64_t len; } fl_arr_FlatEvent;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_FlatEvent) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PeerLine
#define FL_TYPE_fl_arr_PeerLine
typedef struct { PeerLine *ptr; int64_t len; } fl_arr_PeerLine;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PeerLine) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str__int
#define FL_TYPE_fl_fn_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__str
#define FL_TYPE_fl_fn_void__str
typedef struct { fl_str (*fn)(void *ctx); void *ctx; } fl_fn_void__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__long
#define FL_TYPE_fl_fn_str__long
typedef struct { int64_t (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__str
#define FL_TYPE_fl_fn_int_str__str
typedef struct { fl_str (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_AudioFile
#define FL_TYPE_fl_arr_AudioFile
typedef struct { AudioFile *ptr; int64_t len; } fl_arr_AudioFile;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AudioFile) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__str
#define FL_TYPE_fl_fn_int_int__str
typedef struct { fl_str (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_f32__long
#define FL_TYPE_fl_fn_str_f32__long
typedef struct { int64_t (*fn)(void *ctx, fl_str, float); void *ctx; } fl_fn_str_f32__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_f32__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long__void
#define FL_TYPE_fl_fn_long_long__void
typedef struct { void (*fn)(void *ctx, int64_t, int64_t); void *ctx; } fl_fn_long_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_Order
#define FL_TYPE_fl_arr_Order
typedef struct { Order *ptr; int64_t len; } fl_arr_Order;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Order) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_AtlasGroupRow
#define FL_TYPE_fl_arr_AtlasGroupRow
typedef struct { AtlasGroupRow *ptr; int64_t len; } fl_arr_AtlasGroupRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_AtlasGroupRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SplitPart
#define FL_TYPE_fl_arr_SplitPart
typedef struct { SplitPart *ptr; int64_t len; } fl_arr_SplitPart;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SplitPart) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_PackedFile
#define FL_TYPE_fl_arr_PackedFile
typedef struct { PackedFile *ptr; int64_t len; } fl_arr_PackedFile;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_PackedFile) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_ChangedFile
#define FL_TYPE_fl_arr_ChangedFile
typedef struct { ChangedFile *ptr; int64_t len; } fl_arr_ChangedFile;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ChangedFile) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_editor_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_EDITOR_FDG_ABI_VERSION 1u
uint32_t nemi_editor_fdg_abi_version(void); /* compare before calling the library */
void nemi_editor_fdg_init(void);
void nemi_editor_fdg_keep(void); /* what calls on this thread made so far stays until nemi_editor_fdg_thread_end */
void nemi_editor_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_editor_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_editor_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_editor_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_editor_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_editor_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_editor_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

int32_t nemi_editor_fdg_glb_json(fl_str bytes, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
bool nemi_editor_fdg_glb_prefix_fits(fl_str prefix, int64_t tail);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_glb_prefix(fl_str json, int64_t tail);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_hex(fl_str bytes, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_layer_hex(fl_str bytes);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_layer_bytes(fl_str text, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_unhex(fl_str text, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_Slot nemi_editor_fdg_wavefront(fl_str text, bool obj);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_patched(fl_str text, fl_arr_str names, fl_arr_int from, fl_arr_int to, fl_arr_str keys, fl_arr_str values, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_utf16_order(fl_str text);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_utf16(fl_str text, int32_t order, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_xml_escaped(fl_str text);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_atlas_pack(fl_arr_Sprite items, fl_arr_int rows, fl_arr_str clusters, fl_arr_str keys, Settings s, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_atlas_shape(int32_t w, int32_t h, fl_arr_int rows, int32_t extrude, bool turned);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_atlas_config(fl_arr_u8 texts, fl_arr_int spots, fl_str profile, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_atlas_props(fl_arr_u8 texts, fl_arr_int spots, fl_arr_str paths, fl_arr_u8 grids, bool trim, fl_arr_int numbers);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_atlas_sheets(fl_arr_u8 texts, fl_arr_int spots);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_atlas_sheets_of(fl_arr_u8 text);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_atlas_build(fl_arr_u8 texts, fl_arr_int spots, fl_arr_str paths, fl_arr_int sheets, Settings s, bool trim, int32_t most_texture, int32_t mip_levels, fl_fn_int__long size, fl_fn_void__ptr pixels, fl_fn_int_int__ptr page, fl_fn_str__void tell, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_atlas_outline(fl_arr_u8 alpha, int32_t w, int32_t h, int32_t corners, double saving, int32_t units);
double nemi_editor_fdg_atlas_area(fl_arr_f32 polygon);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_long nemi_editor_fdg_cave_ground(fl_arr_long ray, fl_arr_f64 corners);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_picture_resized(fl_arr_u8 px, int32_t w, int32_t h, int32_t to_w, int32_t to_h);
Color nemi_editor_fdg_picture_edge(fl_arr_u8 px, int32_t w, int32_t h);
void nemi_editor_fdg_picture_flatten(fl_arr_u8 px, Color on);
void nemi_editor_fdg_picture_blit(fl_arr_u8 to, int32_t w, int32_t h, fl_arr_u8 from, int32_t from_w, int32_t from_h, int32_t x, int32_t y, float opacity);
void nemi_editor_fdg_picture_fill(fl_arr_u8 px, int32_t w, int32_t h, int32_t x, int32_t y, int32_t fill_w, int32_t fill_h, Color c);
void nemi_editor_fdg_picture_mask(fl_arr_u8 px, int32_t w, int32_t h, int32_t shape, float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_icon_mark(int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_icon_page(int32_t size);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_icon_halo(fl_arr_u8 art, int32_t size, int32_t step);
void nemi_editor_fdg_picture_quad(fl_arr_u8 to, int32_t w, int32_t h, fl_arr_u8 from, int32_t from_w, int32_t from_h, Quad q);
void nemi_editor_fdg_picture_letters(fl_arr_u8 px, int32_t w, int32_t h, int32_t x, int32_t y, fl_str text, Color c, int32_t scale);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_icon_bitmap(fl_arr_u8 px, int32_t w, int32_t h);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_icon_runs(fl_arr_u8 px);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_ico(fl_arr_int sizes, fl_arr_int lengths, fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_icns(fl_str names, fl_arr_int lengths, fl_arr_u8 bytes);
int32_t nemi_editor_fdg_ui_palette(fl_str style, Palette *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
Palette nemi_editor_fdg_ui_design(int64_t seed);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_ui_control(Palette p, fl_str name, int32_t w, int32_t h, int32_t scale);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_ui_design_words(Palette p);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_ui_sheet_words(bool expanded, int32_t scale);
bool nemi_editor_fdg_ui_sheet_draw(fl_arr_u8 px, Palette p, bool expanded, int32_t scale, int32_t i);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_ui_painted(fl_arr_u8 art, int32_t art_w, int32_t art_h, fl_str name, bool resource, int32_t w, int32_t h, int32_t scale, bool cool, Color accent);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_ui_sign(fl_str name, Color c, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_ui_cut(fl_arr_u8 sheet, int32_t w, int32_t h, int32_t rows, int32_t columns, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
void nemi_editor_fdg_ui_state(fl_arr_u8 px, fl_str name);
void nemi_editor_fdg_ui_dye(fl_arr_u8 px, int32_t w, int32_t h, Dyes dyes);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_ui_plate(int32_t w, int32_t h, int32_t scale, bool flat, Color c, Color rim);
float nemi_editor_fdg_ground_corner(int32_t w, int32_t h, fl_arr_i16 corners, fl_arr_i16 fine, fl_arr_i8 levels, float level, int32_t x, int32_t z);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_ground_corners(int32_t w, int32_t h, fl_arr_i16 corners, fl_arr_i16 fine, fl_arr_i8 levels, float level, int32_t step);
float nemi_editor_fdg_ground_height(int32_t w, int32_t h, fl_arr_i16 corners, fl_arr_i16 fine, fl_arr_i8 levels, float level, int32_t scale, fl_arr_i16 detail, float x, float z);
float nemi_editor_fdg_ground_drawn(int32_t w, int32_t h, fl_arr_i16 corners, fl_arr_i16 fine, fl_arr_i8 levels, float level, int32_t scale, fl_arr_i16 detail, float x, float z);
GroundSpan nemi_editor_fdg_ground_span(int32_t w, int32_t h, fl_arr_i16 corners, fl_arr_i16 fine, fl_arr_i8 levels, float level);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_Border nemi_editor_fdg_ground_borders(int32_t w, int32_t h, fl_arr_i16 corners, fl_arr_i16 fine, fl_arr_i8 levels, float level, fl_arr_u8 regions, GroundArea area, bool on_ground, int32_t chosen);
void nemi_editor_fdg_ground_cover(int32_t w, int32_t h, fl_arr_f32 at, fl_arr_f32 triangles);
float nemi_editor_fdg_ground_top(int32_t w, int32_t h, fl_arr_f32 at, float x, float z, float other);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_ground_colours(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_ground_holes(int32_t w, int32_t h, int32_t scale, int32_t step, fl_arr_f32 heights, fl_arr_long shafts, fl_arr_long filled);
void nemi_editor_fdg_ground_mesh(int32_t w, int32_t h, int32_t scale, int32_t step, fl_arr_f32 heights, fl_arr_u8 cells, fl_arr_int squares, fl_arr_int counts, fl_arr_f32 tris, int32_t base, fl_arr_MeshCorner corners, fl_arr_int numbers);
void nemi_editor_fdg_ground_triangles(fl_arr_f32 tris, fl_arr_MeshCorner corners);
float nemi_editor_fdg_globe_height(int32_t cells, int32_t scale, fl_arr_i16 heights, float unit, int32_t face, float a, float b);
float nemi_editor_fdg_globe_authored(int32_t cells, int32_t scale, fl_arr_i16 heights, float unit, int32_t side, float radius, fl_arr_f32 ways, fl_arr_int colours, bool bent, fl_arr_u8 turned, fl_arr_MeshCorner corners, fl_arr_int numbers);
bool nemi_editor_fdg_globe_live(int32_t cells, int32_t step, int32_t side, float radius, fl_arr_i16 heights, fl_arr_f32 ways, fl_arr_int patches, fl_arr_i16 fine, fl_arr_f32 fine_ways, fl_arr_u8 letters, int32_t only, fl_arr_MeshCorner corners, fl_arr_int numbers);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_plant_cutout(fl_arr_u8 px, int32_t w, fl_arr_u8 mask, int32_t x, int32_t y, int32_t to_w, int32_t to_h);
void nemi_editor_fdg_plant_hide(fl_arr_u8 px, fl_arr_u8 mask);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_plant_normals(fl_arr_u8 px, int32_t w, int32_t h);
void nemi_editor_fdg_plant_spread(fl_arr_u8 px, int32_t w, int32_t h, int32_t rows);
int32_t nemi_editor_fdg_plant_root(fl_arr_u8 px, int32_t w, int32_t h, float *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_plant_cards(Clump s, fl_arr_f32 outline, int32_t planes, bool fan);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_plant_card_triangles(int32_t n, int32_t planes, bool fan);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_plant_bloom(Clump s, fl_arr_u8 px, int32_t split, int32_t rows, int32_t sides, fl_arr_f32 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_plant_bloom_triangles(int32_t rows, int32_t sides);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_map_strewn(int32_t w, int32_t h, int32_t fine, fl_arr_i16 detail, fl_arr_i16 corners, fl_arr_i8 levels, float level, fl_arr_f32 rules, int32_t seed, bool turned, fl_arr_f32 there);
void nemi_editor_fdg_map_follow(fl_arr_i16 corners, int32_t w, int32_t h, int32_t fine, fl_arr_i16 detail, int32_t x0, int32_t z0, int32_t x1, int32_t z1);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_map_weights(fl_arr_u8 cells, fl_arr_u8 painted, int32_t w, int32_t h, int32_t fine, fl_arr_int kinds);
Touched nemi_editor_fdg_relief_sculpt(fl_arr_i16 corners, int32_t w, int32_t h, int32_t brush, Dab dab);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_relief_rows(fl_arr_i16 at, int32_t w, int32_t h, float scale, float low);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_i16 nemi_editor_fdg_relief_heights(fl_arr_u16 px, int32_t from_w, int32_t from_h, int32_t w, int32_t h, float scale, float low);
void nemi_editor_fdg_globe_follow(int32_t cells, int32_t scale, fl_arr_i16 fine, fl_arr_i16 corners, fl_arr_i16 before);
int32_t nemi_editor_fdg_globe_sculpt(int32_t cells, int32_t scale, fl_arr_i16 fine, fl_arr_i16 corners, fl_arr_f32 way, fl_arr_int first, int32_t brush, Daub spot);
int32_t nemi_editor_fdg_side_draw(fl_arr_f32 at, fl_arr_int look, fl_arr_ProxyLook looks, fl_arr_ProxyPicture images, fl_arr_u8 px, ProxySide side, int32_t w, fl_arr_u8 color, fl_arr_u8 normal, fl_arr_u8 packed, int32_t left, int32_t top, int32_t size, fl_arr_f32 depth, int64_t work, int64_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
void nemi_editor_fdg_side_grow(int32_t w, fl_arr_u8 color, fl_arr_u8 normal, fl_arr_u8 packed, int32_t left, int32_t top, int32_t size, int32_t steps);
void nemi_editor_fdg_cells_disc(int32_t w, int32_t h, fl_arr_u8 at, int32_t x, int32_t y, int32_t radius, int32_t item);
void nemi_editor_fdg_cells_rect(int32_t w, int32_t h, fl_arr_u8 at, int32_t x0, int32_t y0, int32_t x1, int32_t y1, int32_t item);
void nemi_editor_fdg_cells_raise(int32_t w, int32_t h, fl_arr_i16 at, int32_t x, int32_t y, int32_t radius, int32_t by);
void nemi_editor_fdg_cells_ramps(int32_t w, int32_t h, fl_arr_u8 at, fl_arr_i8 levels, fl_arr_u8 a4);
void nemi_editor_fdg_cells_mirror_8(fl_arr_u8 at, int32_t w, int32_t h, int32_t first, bool turned);
void nemi_editor_fdg_cells_mirror_16(fl_arr_i16 at, int32_t w, int32_t h, int32_t first, bool turned);
void nemi_editor_fdg_cells_mirror_32(fl_arr_int at, int32_t w, int32_t h, int32_t first, bool turned);
void nemi_editor_fdg_cells_resized_8(fl_arr_u8 at, int32_t old_w, int32_t old_h, fl_arr_u8 a3, int32_t w, int32_t h, bool edge);
void nemi_editor_fdg_cells_resized_16(fl_arr_i16 at, int32_t old_w, int32_t old_h, fl_arr_i16 a3, int32_t w, int32_t h, bool edge);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_cells_letters(int32_t w, int32_t h, fl_arr_u8 at, fl_arr_i8 levels, fl_arr_i8 fields, fl_arr_u8 amounts, int32_t step, fl_arr_int things, fl_arr_u8 names);
void nemi_editor_fdg_rows_read(fl_arr_u8 letters, fl_arr_int ends, int32_t w, int32_t h, fl_arr_u8 at, int32_t kind);
void nemi_editor_fdg_rows_read_field(fl_arr_u8 letters, fl_arr_int ends, int32_t w, int32_t h, fl_arr_i8 kinds, fl_arr_u8 amounts, int32_t number);
void nemi_editor_fdg_rows_round_field(int32_t w, int32_t h, fl_arr_i8 kinds, fl_arr_u8 amounts, int32_t number, int32_t cx, int32_t cy, int32_t radius);
void nemi_editor_fdg_rows_old_rect(int32_t w, int32_t h, fl_arr_u8 at, fl_str kind, int32_t x, int32_t y, int32_t wide, int32_t high);
bool nemi_editor_fdg_rows_matter(fl_arr_u8 at, int32_t usual);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_rows_digits(fl_arr_i8 levels);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_rows_field(fl_arr_i8 kinds, fl_arr_u8 amounts, int32_t number);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_names_changed(fl_str what, fl_str s, fl_str old, fl_str now, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_project_format(fl_str folder, int32_t oldest);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_project_migrate(fl_str folder, fl_str engine, int32_t format, int32_t oldest, int32_t what);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_project_report(bool json, int32_t from_format, int32_t format, fl_str api, int32_t state, fl_arr_str changes, fl_arr_str notes, fl_arr_str errors);
float nemi_editor_fdg_ray_triangles(Ray ray, fl_arr_f32 corners, int32_t size, fl_arr_u32 order, float edge, float flat);
float nemi_editor_fdg_ray_box(Ray ray, PickBox box);
PickHit nemi_editor_fdg_ray_boxes(Ray ray, fl_arr_PickBox all);
int32_t nemi_editor_fdg_handles_hit(fl_arr_f32 m, HandleEye eye, HandleSet of, float x, float y);
HandleDrag nemi_editor_fdg_handles_begin(fl_arr_f32 m, HandleEye eye, HandleSet of, float x, float y);
HandleDrag nemi_editor_fdg_handles_drag(fl_arr_f32 m, HandleEye eye, HandleDrag from, float x, float y, HandleSteps steps, fl_arr_f32 pivots);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_handles_preview(HandleDrag d);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_handles_draw(fl_arr_f32 m, HandleEye eye, HandleSet of, HandleDrag d, float turn_step);
int32_t nemi_editor_fdg_corner_hit(float w, float h, float yaw, float pitch, float x, float y);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_corner_draw(float w, float h, float yaw, float pitch, bool flat);
PullDrag nemi_editor_fdg_pull_begin(fl_arr_f32 m, HandleEye eye, fl_arr_Knob all, bool sizes, float x, float y);
PullDrag nemi_editor_fdg_pull_drag(fl_arr_f32 m, HandleEye eye, PullDrag drag, float x, float y, bool snap);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_pull_draw(fl_arr_f32 m, HandleEye eye, fl_arr_Knob all, bool sizes, int32_t hot);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_marks_draw(fl_arr_f32 m, HandleEye eye, fl_arr_FlatMark all);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_box_draw(fl_arr_f32 m, HandleEye eye, fl_arr_f32 corners);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_brush_draw(fl_arr_f32 m, HandleEye eye, BrushRing of);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatTriangle nemi_editor_fdg_marquee_draw(float w, float h, float ax, float ay, float bx, float by);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_SceneLine nemi_editor_fdg_light_lines(fl_arr_f32 all);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_SceneLine nemi_editor_fdg_nature_lines(fl_arr_NatureArrow all);
MapFlash nemi_editor_fdg_flash(float left);
int64_t nemi_editor_fdg_field_color(int32_t kind, int32_t amount);
int64_t nemi_editor_fdg_border_color(int32_t letter, bool picked);
float nemi_editor_fdg_shell_inside(fl_arr_f32 corners, int32_t size, fl_arr_u32 order);
bool nemi_editor_fdg_shell_hides(vec3 eye, vec3 ahead, bool flat, vec3 center, float bound, float inner);
float nemi_editor_fdg_snap_step(float was, float asked, float least, float most);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_LivingShape nemi_editor_fdg_forest_shapes(fl_arr_LivingPlant plants, float flora);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_LivingCorner nemi_editor_fdg_forest_corners(fl_arr_LivingPlant plants, float flora);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_LivingPick nemi_editor_fdg_forest_plan(fl_arr_f32 m, LivingCamera view, fl_arr_LivingPlant plants, fl_arr_LivingChunk chunks, float flora, int32_t plant_bytes, int32_t chunk_bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_forest_fades(fl_arr_LivingFade all, float step, bool jumps, int32_t most);
LivingSeason nemi_editor_fdg_forest_season(int32_t foliage, int32_t season, bool told, bool evergreen);
LivingTint nemi_editor_fdg_forest_leaves(LivingTint from, LivingSeason of, bool evergreen);
LivingSway nemi_editor_fdg_forest_sway(double x, double z, int32_t tick, int32_t key);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f32 nemi_editor_fdg_forest_trunk(LivingTrunk t);
int32_t nemi_editor_fdg_forest_roots(int64_t depth, int64_t exposed);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_FlatEvent nemi_editor_fdg_flat_events(FlatHand before, FlatSample s);
FlatHand nemi_editor_fdg_flat_next(FlatHand before, FlatSample s);
bool nemi_editor_fdg_own_sidecar(fl_str name);
PreviewAct nemi_editor_fdg_preview_press(PreviewHand before, PreviewPress p);
PreviewView nemi_editor_fdg_preview_go(PreviewView view, PreviewWay way);
OrbitView nemi_editor_fdg_view_nearest(OrbitView from, OrbitView to);
OrbitView nemi_editor_fdg_view_glide(OrbitView from, OrbitView to, float seconds);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_PeerLine nemi_editor_fdg_peer_lines(vec3 eye, vec3 at);
bool nemi_editor_fdg_box_beside(fl_arr_f32 m, vec3 center, vec3 half, float margin, float distance);
OrbitView nemi_editor_fdg_view_orbit(OrbitView v, float dx, float dy);
OrbitView nemi_editor_fdg_view_look(OrbitView v, float eye_x, float eye_y, float eye_z, float dx, float dy);
OrbitView nemi_editor_fdg_view_zoom(OrbitView v, float wheel, float least, float most, bool pushes);
OrbitView nemi_editor_fdg_view_pan(OrbitView v, float dx, float dy);
OrbitView nemi_editor_fdg_view_walk(OrbitView v, float right, float up, float ahead);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_file_adpcm(fl_arr_i16 pcm, int32_t channels, int32_t rate, bool loop);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_file_tga(fl_arr_u8 px, int32_t w, int32_t h, bool alpha);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_file_halved(fl_arr_u8 px, int32_t w, int32_t h);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_astc_encoder(fl_str said, fl_str home, fl_str path, bool windows);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_astc_file(fl_str encoder, fl_fn_str__int run, fl_arr_u8 rgba, int32_t w, int32_t h, int32_t block, fl_arr_int yes, fl_str quality, fl_str dir, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_bc_file(fl_str encoder, fl_fn_str__int run, fl_str source, fl_str extension, int32_t w, int32_t h, fl_str format, bool mipmaps, fl_str dir, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_files(fl_str game, fl_str target, fl_arr_str paths, fl_arr_str fixed, fl_arr_str about, fl_fn_str__int run, fl_fn_int__long size, fl_fn_void__str bytes, fl_fn_str__long open, fl_fn_void__ptr pixels, fl_fn_int_int__ptr room, fl_fn_void__str png, fl_fn_int_str__str put, fl_fn_str__void note, fl_fn_str__void tell, fl_arr_long *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_file_astc(fl_arr_u8 bytes);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_file_astc_ktx2(int32_t block, bool srgb, int32_t w, int32_t h, fl_arr_long sizes);
int32_t nemi_editor_fdg_planet_sculpt(fl_arr_i16 at, int32_t cells, fl_arr_f32 way, fl_arr_int first, int32_t brush, Daub spot);
vec3 nemi_editor_fdg_planet_way(int32_t face, float a, float b, int32_t cells);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_planet_covered(int32_t cells, float x, float y, float z, float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_picture_averaged(fl_arr_u8 px, int32_t w, int32_t h, int32_t to_w, int32_t to_h, bool mean);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_picture_shrunk(fl_arr_u8 px, int32_t w, int32_t h, int32_t to_w, int32_t to_h);
void nemi_editor_fdg_picture_green_down(fl_arr_u8 px, int32_t w, int32_t h);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_wizard(fl_str part, fl_arr_u8 texts, fl_arr_int spots, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_wizard_skin(fl_arr_u8 px, fl_str key_art, fl_str menu);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_link_path(int32_t kind, fl_str source, fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_link_to(int32_t kind, fl_str owner, fl_str target);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_links_stay(fl_arr_int kind, fl_arr_str document, fl_arr_str path, fl_arr_str link, fl_arr_str from, fl_arr_str to, fl_arr_int folder);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_links_broken(fl_arr_int kind, fl_arr_str document, fl_arr_str path, fl_arr_str link, fl_arr_str from, fl_arr_str to, fl_arr_int folder, fl_arr_int free, fl_arr_str usual_from, fl_arr_str usual_to, fl_arr_int usual_folder, bool alone);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_links_gltf(fl_str source, fl_str label, fl_arr_u8 text, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_links_wavefront(fl_str text, bool obj, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_links_named(fl_arr_u8 texts, fl_arr_int ends, fl_arr_str labels, fl_arr_str paths, fl_arr_int folder, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_links_candidates(fl_arr_u8 texts, fl_arr_int ends, fl_arr_str labels, fl_arr_str files, int32_t room, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_links_reached(fl_arr_str document, fl_arr_str path, fl_str start, bool folder, bool back, int32_t most);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_links_repairs(fl_arr_int kind, fl_arr_str document, fl_arr_str path, fl_arr_str link, fl_arr_str held, fl_arr_str slot, fl_arr_str from, fl_arr_str to, fl_arr_int folder, fl_arr_str retained, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_links_materials(fl_arr_u8 texts, fl_arr_int spots);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_links_relinked(fl_arr_u8 texts, fl_arr_int spots, fl_arr_str from, fl_arr_str to, fl_arr_int folder);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_links_page(fl_arr_str document, fl_arr_str path, fl_arr_str link, fl_arr_str owner, fl_arr_str field, fl_arr_str guid, fl_arr_int writable, fl_str start, bool folder, int32_t depth, fl_str direction, int32_t from, int32_t count, fl_str seen, fl_str coverage, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_replay_files(int32_t kind, fl_str owner, fl_arr_u8 text, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_replay_with_names(fl_str document, fl_arr_str from, fl_arr_str to, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
uint64_t nemi_editor_fdg_replay_mixed(uint64_t h, fl_arr_u8 bytes);
int32_t nemi_editor_fdg_replay_glb(fl_arr_u8 head, int64_t size, int64_t room, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_replay_path(fl_str path); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
bool nemi_editor_fdg_replay_guid(fl_str s);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_agent_entry(fl_str command, fl_arr_str args, fl_str indent);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_agent_json(fl_arr_u8 text, fl_str name, fl_str entry, fl_arr_int place, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_agent_command(fl_arr_u8 text, fl_str name);
int32_t nemi_editor_fdg_agent_section(fl_arr_u8 text, fl_str name, fl_str command);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_agent_toml(fl_arr_u8 text, fl_str name, fl_str command, fl_arr_str args, bool remove, fl_arr_int place);
bool nemi_editor_fdg_form_name(fl_str s);
bool nemi_editor_fdg_form_number(int32_t form, fl_str key, double value);
bool nemi_editor_fdg_form_text(int32_t form, fl_str key, fl_str value);
bool nemi_editor_fdg_form_flag(int32_t form, fl_str key);
bool nemi_editor_fdg_form_picture(fl_str key);
double nemi_editor_fdg_facing_to_yaw(double facing);
bool nemi_editor_fdg_name_fits(int32_t kind, fl_arr_u8 s);
int32_t nemi_editor_fdg_name_version(fl_str version, fl_str range, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_name_title(fl_arr_u8 id, fl_arr_u8 a1);
int32_t nemi_editor_fdg_name_material(fl_arr_u8 name, fl_arr_u8 a1);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_heard_lint(fl_arr_u8 texts, fl_arr_int spots, fl_arr_str names, fl_arr_int asked, fl_arr_int walked);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_heard_blocks(fl_arr_u8 texts, fl_arr_int spots, fl_arr_str names, fl_arr_int asked, fl_arr_int walked, fl_arr_int count);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_heard_page(fl_arr_str pairs, fl_arr_str ids, fl_str prefix, fl_arr_u8 text, fl_arr_int count);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_heard_prune(fl_arr_u8 texts, fl_arr_int spots, fl_arr_str names, fl_arr_int asked, fl_arr_int walked, fl_arr_int usual, fl_arr_u8 raw_texts, fl_arr_int raw_spots, bool designs, fl_arr_int a9);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_world_values(fl_arr_u8 bytes);
int32_t nemi_editor_fdg_world_needs(fl_arr_u8 query);
bool nemi_editor_fdg_world_found(fl_arr_u8 query, fl_arr_u8 texts, fl_arr_int ends, int32_t components);
int32_t nemi_editor_fdg_audio_choice(fl_str bank, fl_str profile, AudioChoice *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_audio_plan(fl_str bank, AudioChoice c, fl_arr_AudioFile files, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
bool nemi_editor_fdg_audio_is_lossy(fl_str path, fl_arr_u8 head);
int32_t nemi_editor_fdg_audio_codec(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_audio_new_name(fl_str path, int32_t codec, bool codec_too);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_audio_with_names(fl_str bank, fl_arr_str from, fl_arr_str to, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_audio_label(int32_t codec, float quality, bool mono, int32_t rate);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_audio_report(fl_arr_str from, fl_arr_str to, fl_arr_str labels, fl_arr_long sizes, fl_arr_str warnings);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_audio_encode(fl_str bank, AudioChoice c, fl_fn_str__long read, fl_fn_void__str head, fl_fn_int_int__str decode, fl_fn_int__int clip, fl_fn_void__ptr pcm, fl_fn_str_f32__long vorbis, fl_fn_str__void put, fl_fn_void__str wrong, fl_fn_str__void keep, fl_fn_long_long__void sizes, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_build_small(fl_str game, fl_str target, fl_str config, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_abis(fl_str game, fl_str config, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_exceptions(fl_str game, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_warmup(fl_str game, fl_str asked, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_web_graphics(fl_str game, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_with_web_graphics(fl_str game, fl_str mode, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
bool nemi_editor_fdg_build_uses_webgpu(fl_str mode, bool pack);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_build_web_graphics_note(fl_str mode, bool pack, fl_str path);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_build_bridge_network(bool release);
int32_t nemi_editor_fdg_build_splits(fl_str game, fl_str target, int32_t asked, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_split(fl_str game, fl_str target, fl_str chunk, fl_str base, fl_str total, int32_t fill, fl_arr_str splash, fl_arr_str needed, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_build_orders(fl_str game, fl_str target, fl_arr_str paths, fl_arr_str fixed, fl_arr_Order *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
Extent nemi_editor_fdg_build_shrunk(int32_t w, int32_t h, Order o);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_build_named(fl_arr_u8 text, int32_t what);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_build_style_sheets(fl_str css, fl_str path);
bool nemi_editor_fdg_build_notice(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_tiles_of(fl_arr_u8 at, int32_t w, int32_t h, int32_t size, fl_arr_u8 before, int32_t usual);
bool nemi_editor_fdg_tiles_fit(int64_t w, int64_t h, int64_t size, int64_t usual);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_tiles_put(fl_arr_u8 at, int32_t w, int32_t h, int32_t size, fl_arr_str names, fl_arr_str texts);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_agent_task(fl_str title, fl_str dir, fl_str base, fl_str idea, fl_str wishes, fl_arr_str languages);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_agent_said(fl_str client, fl_arr_u8 line);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_report_atlas(fl_arr_str texts, bool enabled, fl_arr_long numbers, fl_arr_AtlasGroupRow groups, fl_arr_int largest, bool people);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_report_split(fl_arr_long numbers, fl_arr_str parts, fl_arr_SplitPart sizes, fl_arr_str sources, fl_str content);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_report_pack(fl_arr_str names, fl_arr_PackedFile files, fl_arr_str changed, fl_arr_ChangedFile changes, fl_str target, fl_str sheets, fl_arr_long numbers, fl_arr_str parts, fl_arr_SplitPart sizes, fl_arr_str sources, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_app_icon_drawn(fl_arr_u8 px, int32_t w, int32_t h, int32_t size, IconLook look);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_icon_wanted(fl_arr_u8 texts, fl_arr_int spots, fl_str usual, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_icon_check(fl_arr_u8 texts, fl_arr_int spots, fl_str usual, fl_arr_int sizes, fl_arr_u8 px, fl_arr_str faults, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_icon_preview(fl_arr_u8 texts, fl_arr_int spots, fl_str usual, fl_arr_int sizes, fl_arr_u8 px, fl_arr_str faults, fl_str platform, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_launch_look(fl_arr_u8 texts, fl_arr_int spots);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_first_pictures(fl_arr_u8 texts, fl_arr_int spots);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_launch_strip(fl_arr_f32 times, int32_t w, int32_t h, fl_arr_int size);
int32_t nemi_editor_fdg_move_name(fl_str name); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_move_content(fl_str path, bool meta); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_move_ends(fl_str from, fl_str to, bool trash); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_move_replacements(fl_arr_str from, fl_arr_str to, fl_arr_str digest); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_move_destination(fl_str path, fl_arr_str from, fl_arr_str to, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_move_followed(fl_arr_str paths, fl_arr_str from, fl_arr_str to, fl_arr_int folder);
bool nemi_editor_fdg_move_crossing(fl_arr_str paths, fl_arr_str more, bool two);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_move_timeline(fl_arr_str from, fl_arr_str to, fl_arr_str digest, fl_arr_str parent, fl_arr_str before, fl_arr_str after, fl_arr_int folder, fl_arr_int rows, fl_arr_int count, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_import_kind(fl_str path);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_import_usual(fl_str importer);
int32_t nemi_editor_fdg_import_check(fl_str importer, fl_str key, fl_arr_u8 texts, fl_arr_int spots); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_type_command(fl_str program);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_type_text(fl_str what, fl_arr_str names, fl_str of);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_type_state(fl_arr_str names, fl_str program, fl_str entry, fl_str described, fl_str known, fl_str list, fl_str place, bool exists);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_markup_words(fl_arr_u8 text);
bool nemi_editor_fdg_agent_word(fl_str what, fl_str of, fl_str to);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_agent_link(fl_str url);
bool nemi_editor_fdg_agent_good(fl_arr_str head, fl_arr_str references, fl_arr_str captures, fl_arr_str checks);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_agent_encode(fl_arr_str head, fl_arr_str references, fl_arr_str captures, fl_arr_str checks, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_agent_decode(fl_str record, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_agent_check(fl_str feedback, fl_str what, fl_str id, fl_str value, fl_str fresh); /* 0: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_agent_add(fl_arr_str head, fl_arr_str references, fl_arr_str captures, fl_arr_str checks, fl_str feedback, fl_str what, fl_str id, fl_str value, fl_str fresh, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_agent_without(fl_arr_str head, fl_arr_str references, fl_arr_str captures, fl_arr_str checks, fl_str what, fl_str id, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_place_status(fl_str network, fl_str first, fl_str second, fl_arr_str profiles);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_map_objects(fl_arr_f32 x, fl_arr_f32 z, fl_arr_int owner, fl_arr_int kind, fl_arr_str ids, fl_arr_str types, fl_arr_u8 cells, int32_t wide, int32_t tall, bool planet, bool roads, int32_t players);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_map_players(fl_arr_str names, fl_arr_str factions, fl_arr_int flags, fl_arr_int owner, bool scripted);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_map_overlaps(fl_arr_f32 x, fl_arr_f32 z, fl_arr_int kind, fl_arr_str types, fl_arr_int wide, fl_arr_int tall);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_water_roads(fl_arr_f32 roads, int32_t wide, int32_t tall, int32_t around);
void nemi_editor_fdg_water_restore(fl_arr_u8 cells, fl_arr_u8 tiles, fl_arr_int changed);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_water_write(fl_arr_u8 cells, fl_arr_u8 tiles, fl_arr_u8 wet, fl_arr_u8 stone, int32_t water, int32_t cliff);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_water_land(fl_arr_u8 cells, fl_arr_u8 roads, int32_t wide);
int64_t nemi_editor_fdg_area_middle(fl_arr_long of);
Span nemi_editor_fdg_area_scaled(int64_t center, int64_t half, int64_t pivot, int64_t n, int64_t d, bool alone);
bool nemi_editor_fdg_area_inside(int64_t center, int64_t half);
Span nemi_editor_fdg_area_dragged(int64_t center, int64_t half, int32_t side, int64_t to, bool both);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_long nemi_editor_fdg_area_group(fl_arr_long rows, int64_t pivot_x, int64_t nx, int64_t dx, int64_t pivot_z, int64_t nz, int64_t dz, bool alone);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_f64 nemi_editor_fdg_area_snap(double own_center, double own_half, double zero, fl_arr_f64 rows, fl_arr_str names, double to, double reach);
float nemi_editor_fdg_area_pulled(int32_t kind, float size, float x, float z, float owner_x, float owner_z);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_points_near(fl_arr_f32 points, double x, double y, double reach);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_ui_component_size(fl_arr_u8 texts, fl_arr_int spots, Color accent, int32_t scale, fl_arr_int *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_ui_component(fl_arr_u8 texts, fl_arr_int spots, fl_arr_u8 frame, fl_arr_u8 button, Color accent, Color base, Color trim, bool painted, bool flat, int32_t scale, fl_arr_u8 image, int32_t w, int32_t h, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_time_series_preview(fl_str recording, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_op_table(fl_str group);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_op_step(fl_str group, fl_str name, fl_arr_u8 texts, fl_arr_int spots, int32_t second, fl_arr_u8 file, fl_arr_int rows, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_building_step(fl_str name, fl_arr_u8 texts, fl_arr_int spots, int32_t second, fl_arr_int rows, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_rooms_step(fl_str name, fl_arr_u8 texts, fl_arr_int spots, fl_arr_int rows, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_markup_record(fl_str surface, fl_arr_u8 text, fl_arr_u8 picture, fl_arr_u8 second, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_markup_parts(fl_arr_u8 record, Parts *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
bool nemi_editor_fdg_markup_is_id(fl_str id);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_markup_summary(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_panel_ops(fl_str panel);
bool nemi_editor_fdg_panel_op_allowed(fl_str op);
bool nemi_editor_fdg_panel_op_reads(fl_str op);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_rows_that_fit(fl_arr_int sizes, fl_arr_int counts, int64_t used, int64_t most);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_asset_names(fl_arr_u8 text);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_asset_names_beside(fl_arr_u8 text);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_asset_mentions(fl_arr_u8 text, fl_arr_u8 name, int32_t most);
int32_t nemi_editor_fdg_preview_key(fl_str code);
bool nemi_editor_fdg_request_changes(fl_str method);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_panel_op_label(fl_str op);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_str nemi_editor_fdg_quoted_files(fl_str text);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_int nemi_editor_fdg_bake_picture_size(int32_t w, int32_t h);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_bake_picture(fl_arr_u8 rgba, int32_t w, int32_t h, float range, bool mask);

#ifdef __cplusplus
}
#endif
#endif
