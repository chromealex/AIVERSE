/* quick.h: the C interface of the Fledge library quick, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless quick_keep() keeps it until quick_thread_end(). */
#ifndef FLEDGE_QUICK_H
#define FLEDGE_QUICK_H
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

/* the library: quick_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_QUICK_ABI_VERSION 1u
uint32_t quick_abi_version(void); /* compare before calling the library */
void quick_init(void);
void quick_keep(void); /* what calls on this thread made so far stays until quick_thread_end */
void quick_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *quick_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t quick_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void quick_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

float one(float x);
void six(fl_arr_f32 a, fl_arr_f32 b, fl_arr_f32 c, fl_arr_f32 d, fl_arr_f32 e, fl_arr_f32 f, float dt);
/* the result lives until the call after next on this thread: copy it, or call quick_keep() to keep it until quick_thread_end() */
fl_arr_f32 row(int32_t n);
/* the result lives until the call after next on this thread: copy it, or call quick_keep() to keep it until quick_thread_end() */
fl_arr_f32 lit(float n);

#ifdef __cplusplus
}
#endif
#endif
