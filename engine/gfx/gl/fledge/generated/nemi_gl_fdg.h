/* nemi_gl_fdg.h: the C interface of the Fledge library nemi_gl_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_gl_fdg_keep() keeps it until nemi_gl_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_GL_FDG_H
#define FLEDGE_NEMI_GL_FDG_H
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
typedef uint8_t GlOp;
enum { GlOp_PLAY = 0, GlOp_DRAW_CHECKED = 1, GlOp_SET_PIPELINE = 2, GlOp_BIND_VIEW = 3, GlOp_BEGIN_PASS = 4, GlOp_BEGIN_TARGETS = 5, GlOp_END_PASS = 6, GlOp_UPDATE_BUFFER = 7, GlOp_BEGIN_COMPUTE = 8, GlOp_END_COMPUTE = 9, GlOp_COMPUTE_BUFFER = 10, GlOp_COMPUTE_TEXTURE = 11, GlOp_COMPUTE_IMAGE = 12, GlOp_COMPUTE_UNIFORMS = 13, GlOp_DISPATCH = 14, GlOp_BEGIN_FRAME = 15, GlOp_END_FRAME = 16, GlOp_CREATE_BUFFER = 17, GlOp_DESTROY_BUFFER = 18, GlOp_UPDATE_STORAGE = 19, GlOp_COPY_STORAGE = 20, GlOp_BUFFER_INFO = 21, GlOp_CREATE_TEXTURE = 22, GlOp_DESTROY_TEXTURE = 23, GlOp_UPDATE_TEXTURE = 24, GlOp_COPY_TO_TEXTURE = 25, GlOp_TEXTURE_INFO = 26, GlOp_TEXTURE_COUNT = 27, GlOp_CREATE_VIEW = 28, GlOp_DESTROY_VIEW = 29, GlOp_CREATE_SAMPLER = 30, GlOp_DESTROY_SAMPLER = 31, GlOp_COPY_COLOR = 32, GlOp_COPY_COLOR_DEPTH = 33, GlOp_BLIT_OUT = 34, GlOp_CREATE_SHADER = 35, GlOp_DESTROY_SHADER = 36, GlOp_CREATE_PIPELINE = 37, GlOp_DESTROY_PIPELINE = 38, GlOp_WARM_PIPELINE = 39, GlOp_SET_DEFERRED = 40, GlOp_SET_BUDGET = 41, GlOp_SET_THREADS = 42, GlOp_CREATE_COMPUTE = 43, GlOp_DESTROY_COMPUTE = 44, GlOp_COMPUTE_DONE = 45, GlOp_READ_TEXTURE = 46, GlOp_READ_PIXEL = 47, GlOp_READ_CAPTURE = 48, GlOp_READ_BUFFER = 49, GlOp_READ_NOW = 50, GlOp_WAIT_IDLE = 51, GlOp_WAIT_SUBMITTED = 52, GlOp_BEGIN_RETIREMENT = 53, GlOp_RETIREMENT = 54, GlOp_END_RETIREMENT = 55, GlOp_BEGIN_TIME = 56, GlOp_END_SCOPE = 57, GlOp_TAKE_TIME = 58, GlOp_SUPPORTS = 59, GlOp_SUPPORTS_COMPUTE = 60, GlOp_SUPPORTS_IMAGE = 61, GlOp_SUPPORTS_SLOTS = 62, GlOp_INFO = 63, GlOp_CLOSE = 64 };
#ifndef FL_TYPE_fl_fn_GlOp_long_long_ptr__long
#define FL_TYPE_fl_fn_GlOp_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, GlOp, int64_t, int64_t, void *); void *ctx; } fl_fn_GlOp_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_GlOp_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_long_long__ptr
#define FL_TYPE_fl_fn_long_long_long_long__ptr
typedef struct { void * (*fn)(void *ctx, int64_t, int64_t, int64_t, int64_t); void *ctx; } fl_fn_long_long_long_long__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_long_long__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__bool
#define FL_TYPE_fl_fn_void__bool
typedef struct { bool (*fn)(void *ctx); void *ctx; } fl_fn_void__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__f64
#define FL_TYPE_fl_fn_void__f64
typedef struct { double (*fn)(void *ctx); void *ctx; } fl_fn_void__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_long__long
#define FL_TYPE_fl_fn_str_str_long__long
typedef struct { int64_t (*fn)(void *ctx, fl_str, fl_str, int64_t); void *ctx; } fl_fn_str_str_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_long__long
#define FL_TYPE_fl_fn_int_long__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int64_t); void *ctx; } fl_fn_int_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_ptr__bool
#define FL_TYPE_fl_fn_long_long_ptr__bool
typedef struct { bool (*fn)(void *ctx, int64_t, int64_t, void *); void *ctx; } fl_fn_long_long_ptr__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_ptr__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int_ptr_long__bool
#define FL_TYPE_fl_fn_long_int_ptr_long__bool
typedef struct { bool (*fn)(void *ctx, int64_t, int32_t, void *, int64_t); void *ctx; } fl_fn_long_int_ptr_long__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int_ptr_long__bool) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_gl_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_GL_FDG_ABI_VERSION 1u
uint32_t nemi_gl_fdg_abi_version(void); /* compare before calling the library */
void nemi_gl_fdg_init(void);
void nemi_gl_fdg_keep(void); /* what calls on this thread made so far stays until nemi_gl_fdg_thread_end */
void nemi_gl_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_gl_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_gl_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_gl_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_gl_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_gl_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_gl_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_gl_fdg_keep() to keep it until nemi_gl_fdg_thread_end() */
fl_fn_GlOp_long_long_ptr__long nemi_gl_fdg_open(fl_fn_str__void say, fl_fn_str__void log, fl_fn_str__void fault, fl_fn_str__void text, fl_fn_long_long_long_long__ptr room, fl_fn_void__bool alive, fl_fn_int__bool usable, fl_fn_void__f64 now, fl_fn_str__bool enable, fl_fn_str_str_long__long build, fl_fn_int_long__long job, fl_fn_long_long_ptr__bool binary, fl_fn_long_int_ptr_long__bool keep, void *row, fl_str prelude, fl_str color_prelude, fl_str linear_prelude);

#ifdef __cplusplus
}
#endif
#endif
