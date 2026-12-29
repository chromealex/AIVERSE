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

/* the library: nemi_anatomy_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_ANATOMY_FDG_ABI_VERSION 1u
uint32_t nemi_anatomy_fdg_abi_version(void); /* compare before calling the library */
void nemi_anatomy_fdg_init(void);
void nemi_anatomy_fdg_keep(void); /* what calls on this thread made so far stays until nemi_anatomy_fdg_thread_end */
void nemi_anatomy_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_anatomy_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_anatomy_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_anatomy_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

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

#ifdef __cplusplus
}
#endif
#endif
