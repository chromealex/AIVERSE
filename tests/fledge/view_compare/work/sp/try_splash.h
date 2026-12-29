/* try_splash.h: the C interface of the Fledge library try_splash, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless try_splash_keep() keeps it until try_splash_thread_end(). */
#ifndef FLEDGE_TRY_SPLASH_H
#define FLEDGE_TRY_SPLASH_H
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
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__void
#define FL_TYPE_fl_fn_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__void) == FL_ALIGNOF(void *));
#endif

/* the library: try_splash_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_TRY_SPLASH_ABI_VERSION 1u
uint32_t try_splash_abi_version(void); /* compare before calling the library */
void try_splash_init(void);
void try_splash_keep(void); /* what calls on this thread made so far stays until try_splash_thread_end */
void try_splash_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *try_splash_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t try_splash_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void try_splash_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *try_splash_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *try_splash_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t try_splash_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* *out lives until the call after next on this thread: copy it, or call try_splash_keep() to keep it until try_splash_thread_end() */
int32_t try_splash_run(void *door, fl_str value, bool maps, fl_arr_str sh, fl_arr_f64 k, fl_arr_f64 f, fl_fn_int_int__void begin_frame, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see try_splash_error(); 101: a runtime error */

#ifdef __cplusplus
}
#endif
#endif
