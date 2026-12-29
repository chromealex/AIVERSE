/* nemi_wreck_fdg.h: the C interface of the Fledge library nemi_wreck_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_wreck_fdg_keep() keeps it until nemi_wreck_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_WRECK_FDG_H
#define FLEDGE_NEMI_WRECK_FDG_H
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
typedef struct WreckTower { double width; double depth; double high; double wall; double plinth; double x; double z; double ground_top; int32_t floors; } WreckTower; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WreckTower) == 72);
FL_STATIC_ASSERT(FL_ALIGNOF(WreckTower) == 8);
FL_STATIC_ASSERT(offsetof(WreckTower, width) == 0);
FL_STATIC_ASSERT(offsetof(WreckTower, depth) == 8);
FL_STATIC_ASSERT(offsetof(WreckTower, high) == 16);
FL_STATIC_ASSERT(offsetof(WreckTower, wall) == 24);
FL_STATIC_ASSERT(offsetof(WreckTower, plinth) == 32);
FL_STATIC_ASSERT(offsetof(WreckTower, x) == 40);
FL_STATIC_ASSERT(offsetof(WreckTower, z) == 48);
FL_STATIC_ASSERT(offsetof(WreckTower, ground_top) == 56);
FL_STATIC_ASSERT(offsetof(WreckTower, floors) == 64);
typedef struct WreckReserve { double slab_metre; double slab; double column; } WreckReserve; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WreckReserve) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WreckReserve) == 8);
FL_STATIC_ASSERT(offsetof(WreckReserve, slab_metre) == 0);
FL_STATIC_ASSERT(offsetof(WreckReserve, slab) == 8);
FL_STATIC_ASSERT(offsetof(WreckReserve, column) == 16);
typedef struct WreckCar { double x; double z; double length; double height; double width; } WreckCar; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WreckCar) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(WreckCar) == 8);
FL_STATIC_ASSERT(offsetof(WreckCar, x) == 0);
FL_STATIC_ASSERT(offsetof(WreckCar, z) == 8);
FL_STATIC_ASSERT(offsetof(WreckCar, length) == 16);
FL_STATIC_ASSERT(offsetof(WreckCar, height) == 24);
FL_STATIC_ASSERT(offsetof(WreckCar, width) == 32);
typedef struct WreckPlayer { float x; float y; float z; float yaw; float pitch; float kick; } WreckPlayer; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WreckPlayer) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WreckPlayer) == 4);
FL_STATIC_ASSERT(offsetof(WreckPlayer, x) == 0);
FL_STATIC_ASSERT(offsetof(WreckPlayer, y) == 4);
FL_STATIC_ASSERT(offsetof(WreckPlayer, z) == 8);
FL_STATIC_ASSERT(offsetof(WreckPlayer, yaw) == 12);
FL_STATIC_ASSERT(offsetof(WreckPlayer, pitch) == 16);
FL_STATIC_ASSERT(offsetof(WreckPlayer, kick) == 20);
#ifndef FLEDGE_vec4
#define FLEDGE_vec4
typedef struct vec4 { float x; float y; float z; float w; } vec4; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(vec4) == 4);
FL_STATIC_ASSERT(offsetof(vec4, x) == 0);
FL_STATIC_ASSERT(offsetof(vec4, y) == 4);
FL_STATIC_ASSERT(offsetof(vec4, z) == 8);
FL_STATIC_ASSERT(offsetof(vec4, w) == 12);
#ifndef FLEDGE_vec3
#define FLEDGE_vec3
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec4
#define FL_TYPE_fl_arr_vec4
typedef struct { vec4 *ptr; int64_t len; } fl_arr_vec4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec4) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_wreck_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_WRECK_FDG_ABI_VERSION 1u
uint32_t nemi_wreck_fdg_abi_version(void); /* compare before calling the library */
void nemi_wreck_fdg_init(void);
void nemi_wreck_fdg_keep(void); /* what calls on this thread made so far stays until nemi_wreck_fdg_thread_end */
void nemi_wreck_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_wreck_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_wreck_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_wreck_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_wreck_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_wreck_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_wreck_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

double nemi_wreck_floor_base(WreckTower t, int32_t f);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_floors(WreckTower t);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_shell(WreckTower t);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_str nemi_wreck_shell_names(WreckTower t);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_frame(WreckTower t, fl_arr_f64 posts, fl_arr_f64 cuts_x, fl_arr_f64 cuts_z, bool open_ground);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_str nemi_wreck_frame_names(WreckTower t, fl_arr_f64 posts, fl_arr_f64 cuts_x, fl_arr_f64 cuts_z, bool open_ground);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_touching(fl_arr_f64 parts);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_long nemi_wreck_strengths(fl_arr_f64 parts, fl_arr_f64 touch, fl_arr_f64 loads, bool shares, WreckReserve r);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_car_solids(double x, double z);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_car_cuts(double x);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_car_parts(double x, double z, double sx, double sy, double sz);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_str nemi_wreck_car_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_int nemi_wreck_car_bonds(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f32 nemi_wreck_aim_wall(WreckTower t, WreckCar c);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f32 nemi_wreck_aim_columns(WreckTower t, WreckCar c, fl_arr_f64 posts, int32_t burst, fl_arr_int chosen, bool choose);
WreckPlayer nemi_wreck_start(WreckTower t);
WreckPlayer nemi_wreck_turn(WreckPlayer p, WreckTower t, fl_arr_f32 targets, int32_t at, int32_t falling, fl_arr_f32 wanted);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_vec4 nemi_wreck_yard(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f32 nemi_wreck_blocks(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f32 nemi_wreck_gun(float back);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_vec4 nemi_wreck_flash(vec3 at);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_vec4 nemi_wreck_shot(vec3 muzzle, vec3 hit, vec3 eye, int32_t age);
void nemi_wreck_cross(fl_arr_u8 pixels, int32_t w, int32_t h);
void nemi_wreck_pull(fl_arr_f32 points, fl_arr_f64 centre, double by, double near, double rest);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_f64 nemi_wreck_gate_blocks(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_str nemi_wreck_gate_names(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_long nemi_wreck_gate_strengths(fl_arr_f64 areas, fl_arr_int lintel);
/* the result lives until the call after next on this thread: copy it, or call nemi_wreck_fdg_keep() to keep it until nemi_wreck_fdg_thread_end() */
fl_arr_long nemi_wreck_gate_seats(fl_arr_f64 boxes);
double nemi_wreck_gate_tint(int64_t number);

#ifdef __cplusplus
}
#endif
#endif
