/* try_pictures.h: the C interface of the Fledge library try_pictures, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless try_pictures_keep() keeps it until try_pictures_thread_end(). */
#ifndef FLEDGE_TRY_PICTURES_H
#define FLEDGE_TRY_PICTURES_H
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
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_long_long__long
#define FL_TYPE_fl_fn_int_long_long__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int64_t, int64_t); void *ctx; } fl_fn_int_long_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_long_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long__f64
#define FL_TYPE_fl_fn_long__f64
typedef struct { double (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__ptr
#define FL_TYPE_fl_fn_int__ptr
typedef struct { void * (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__ptr) == FL_ALIGNOF(void *));
#endif

/* the library: try_pictures_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_TRY_PICTURES_ABI_VERSION 1u
uint32_t try_pictures_abi_version(void); /* compare before calling the library */
void try_pictures_init(void);
void try_pictures_keep(void); /* what calls on this thread made so far stays until try_pictures_thread_end */
void try_pictures_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *try_pictures_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t try_pictures_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void try_pictures_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *try_pictures_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *try_pictures_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t try_pictures_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

bool nemi_fdg_volume_lamp_fits(fl_arr_f32 lamp);
bool nemi_fdg_volume_wish_fits(fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps);
bool nemi_fdg_volume_can_draw(void *door);
void nemi_fdg_volume_tint(fl_arr_f32 look, fl_arr_f32 by, fl_arr_f32 to);
/* the result lives until the call after next on this thread: copy it, or call try_pictures_keep() to keep it until try_pictures_thread_end() */
fl_str nemi_fdg_volume_show_gas(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, fl_arr_f32 gas, int32_t cells, float seconds, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call try_pictures_keep() to keep it until try_pictures_thread_end() */
fl_str nemi_fdg_volume_show_shapes(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, fl_arr_f32 gas, int32_t cells, fl_arr_f32 rf, fl_arr_u32 rw, float seconds, float level, fl_arr_int to);
/* the result lives until the call after next on this thread: copy it, or call try_pictures_keep() to keep it until try_pictures_thread_end() */
fl_str nemi_fdg_volume_many_fault(void *door, fl_arr_long s, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, bool own_filters);
/* the result lives until the call after next on this thread: copy it, or call try_pictures_keep() to keep it until try_pictures_thread_end() */
fl_str nemi_fdg_volume_show_many(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, fl_arr_f32 f, fl_arr_u32 w, fl_arr_int i, int64_t key, double target, fl_arr_f32 lamps, fl_arr_f32 rows, fl_arr_f32 masks, fl_arr_u32 counts, fl_arr_f32 box, fl_arr_int to);
void nemi_fdg_volume_shut(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel);
void nemi_fdg_volume_release_times(void *door, fl_arr_long s, fl_arr_long views, fl_arr_f64 shares, fl_fn_int_long_long__long ask, fl_fn_long__f64 time, fl_fn_int__ptr kernel, int64_t key);
bool nemi_fdg_volume_undoes(fl_arr_f32 a, fl_arr_f32 b, float slack);

#ifdef __cplusplus
}
#endif
#endif
