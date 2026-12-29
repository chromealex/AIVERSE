/* nemi_webgpu_fdg.h: the C interface of the Fledge library nemi_webgpu_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_webgpu_fdg_keep() keeps it until nemi_webgpu_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_WEBGPU_FDG_H
#define FLEDGE_NEMI_WEBGPU_FDG_H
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
typedef uint8_t WebGpuOp;
enum { WebGpuOp_PLAY = 0, WebGpuOp_DRAW_CHECKED = 1, WebGpuOp_DRAW_INDIRECT = 2, WebGpuOp_SET_PIPELINE = 3, WebGpuOp_BIND_VIEW = 4, WebGpuOp_BEGIN_PASS = 5, WebGpuOp_BEGIN_TARGETS = 6, WebGpuOp_END_PASS = 7, WebGpuOp_UPDATE_BUFFER = 8, WebGpuOp_BEGIN_COMPUTE = 9, WebGpuOp_END_COMPUTE = 10, WebGpuOp_COMPUTE_BUFFER = 11, WebGpuOp_COMPUTE_TEXTURE = 12, WebGpuOp_COMPUTE_IMAGE = 13, WebGpuOp_COMPUTE_UNIFORMS = 14, WebGpuOp_DISPATCH = 15, WebGpuOp_COMPUTE_DONE = 16, WebGpuOp_BEGIN_FRAME = 17, WebGpuOp_END_FRAME = 18, WebGpuOp_CAPTURE = 19, WebGpuOp_CREATE_BUFFER = 20, WebGpuOp_DESTROY_BUFFER = 21, WebGpuOp_UPDATE_STORAGE = 22, WebGpuOp_COPY_STORAGE = 23, WebGpuOp_BUFFER_SIZE = 24, WebGpuOp_BUFFER_KIND = 25, WebGpuOp_CREATE_TEXTURE = 26, WebGpuOp_DESTROY_TEXTURE = 27, WebGpuOp_UPDATE_TEXTURE = 28, WebGpuOp_UPDATE_REGION = 29, WebGpuOp_TEXTURE_INFO = 30, WebGpuOp_CREATE_VIEW = 31, WebGpuOp_DESTROY_VIEW = 32, WebGpuOp_CREATE_SAMPLER = 33, WebGpuOp_DESTROY_SAMPLER = 34, WebGpuOp_CREATE_SHADER = 35, WebGpuOp_USABLE_SHADER = 36, WebGpuOp_DESTROY_SHADER = 37, WebGpuOp_CREATE_PIPELINE = 38, WebGpuOp_DESTROY_PIPELINE = 39, WebGpuOp_CREATE_COMPUTE = 40, WebGpuOp_DESTROY_COMPUTE = 41, WebGpuOp_READ_BUFFER = 42, WebGpuOp_READ_TEXTURE = 43, WebGpuOp_DELIVER = 44, WebGpuOp_ASK_IDLE = 45, WebGpuOp_TIME_PASSES = 46, WebGpuOp_NAME_PASSES = 47, WebGpuOp_TAKE_TIMES = 48, WebGpuOp_SUPPORTS = 49, WebGpuOp_INFO = 50, WebGpuOp_CLOSE = 51 };
#ifndef FL_TYPE_fl_fn_WebGpuOp_long_long_ptr__long
#define FL_TYPE_fl_fn_WebGpuOp_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, WebGpuOp, int64_t, int64_t, void *); void *ctx; } fl_fn_WebGpuOp_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_WebGpuOp_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_str__bool
#define FL_TYPE_fl_fn_str_str_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str, fl_str, fl_str); void *ctx; } fl_fn_str_str_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool_str__void
#define FL_TYPE_fl_fn_bool_str__void
typedef struct { void (*fn)(void *ctx, bool, fl_str); void *ctx; } fl_fn_bool_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_bool_ptr__void
#define FL_TYPE_fl_fn_int_int_bool_ptr__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, bool, void *); void *ctx; } fl_fn_int_int_bool_ptr__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_bool_ptr__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_ptr_ptr__void
#define FL_TYPE_fl_fn_str_str_ptr_ptr__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, void *, void *); void *ctx; } fl_fn_str_str_ptr_ptr__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_ptr_ptr__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_long_long__ptr
#define FL_TYPE_fl_fn_long_long_long_long__ptr
typedef struct { void * (*fn)(void *ctx, int64_t, int64_t, int64_t, int64_t); void *ctx; } fl_fn_long_long_long_long__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_long_long__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__void
#define FL_TYPE_fl_fn_void__void
typedef struct { void (*fn)(void *ctx); void *ctx; } fl_fn_void__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_webgpu_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_WEBGPU_FDG_ABI_VERSION 1u
uint32_t nemi_webgpu_fdg_abi_version(void); /* compare before calling the library */
void nemi_webgpu_fdg_init(void);
void nemi_webgpu_fdg_keep(void); /* what calls on this thread made so far stays until nemi_webgpu_fdg_thread_end */
void nemi_webgpu_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_webgpu_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_webgpu_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_webgpu_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_webgpu_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_webgpu_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_webgpu_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_webgpu_fdg_keep() to keep it until nemi_webgpu_fdg_thread_end() */
fl_fn_WebGpuOp_long_long_ptr__long nemi_webgpu_fdg_open(fl_fn_str__void say, fl_fn_str__void log, fl_fn_str__void fault, fl_fn_str__void name, fl_fn_str_str_str__bool allow, fl_fn_bool_str__void ready, fl_fn_int_int_bool_ptr__void final, fl_fn_str_str_ptr_ptr__void miss, fl_fn_long_long_long_long__ptr room, fl_fn_void__void tell, void *seen, fl_str selector, fl_str power, fl_str url, fl_str text);
bool nemi_webgpu_fdg_available(void);

#ifdef __cplusplus
}
#endif
#endif
