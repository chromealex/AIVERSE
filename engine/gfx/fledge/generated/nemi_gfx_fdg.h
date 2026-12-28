/* nemi_gfx_fdg.h: the C interface of the Fledge library nemi_gfx_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_gfx_fdg_keep() keeps it until nemi_gfx_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_GFX_FDG_H
#define FLEDGE_NEMI_GFX_FDG_H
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
typedef uint8_t GfxOp;
enum { GfxOp_DRAW = 0, GfxOp_DRAW_INDEXED = 1, GfxOp_SET_UNIFORMS = 2, GfxOp_SET_TEXTURE = 3, GfxOp_SET_PIPELINE = 4, GfxOp_BIND_VIEW = 5, GfxOp_VIEWPORT = 6, GfxOp_SCISSOR = 7, GfxOp_BEGIN_PASS = 8, GfxOp_BEGIN_TARGETS = 9, GfxOp_END_PASS = 10, GfxOp_UPDATE_BUFFER = 11, GfxOp_UPDATE_SHARED = 12, GfxOp_DRAW_INDIRECT = 13, GfxOp_DRAW_GPU_INDIRECT = 14, GfxOp_BEGIN_COMPUTE = 15, GfxOp_END_COMPUTE = 16, GfxOp_COMPUTE_BUFFER = 17, GfxOp_COMPUTE_GEOMETRY = 18, GfxOp_COMPUTE_TEXTURE = 19, GfxOp_COMPUTE_IMAGE = 20, GfxOp_COMPUTE_UNIFORMS = 21, GfxOp_COMPUTE_TABLE = 22, GfxOp_COMPUTE_ACCEL = 23, GfxOp_DISPATCH = 24, GfxOp_DISPATCH_INDIRECT = 25, GfxOp_DELIVER = 26, GfxOp_BEGIN_FRAME = 27, GfxOp_BEGIN_OFFSCREEN = 28, GfxOp_END_FRAME = 29, GfxOp_CREATE_BUFFER = 30, GfxOp_DESTROY_BUFFER = 31, GfxOp_UPDATE_STORAGE = 32, GfxOp_COPY_STORAGE = 33, GfxOp_BUFFER_STATS = 34, GfxOp_BUFFER_INFO = 35, GfxOp_CREATE_TEXTURE = 36, GfxOp_DESTROY_TEXTURE = 37, GfxOp_UPDATE_TEXTURE = 38, GfxOp_COPY_TO_TEXTURE = 39, GfxOp_TEXTURE_INFO = 40, GfxOp_TEXTURE_COUNT = 41, GfxOp_CREATE_VIEW = 42, GfxOp_DESTROY_VIEW = 43, GfxOp_CREATE_SAMPLER = 44, GfxOp_DESTROY_SAMPLER = 45, GfxOp_COPY_COLOR = 46, GfxOp_CREATE_SHADER = 47, GfxOp_DESTROY_SHADER = 48, GfxOp_CREATE_PIPELINE = 49, GfxOp_DESTROY_PIPELINE = 50, GfxOp_WARM_PIPELINE = 51, GfxOp_CREATE_COMPUTE = 52, GfxOp_DESTROY_COMPUTE = 53, GfxOp_CREATE_TABLE = 54, GfxOp_DESTROY_TABLE = 55, GfxOp_WRITE_TABLE = 56, GfxOp_READ_TEXTURE = 57, GfxOp_READ_DEPTH = 58, GfxOp_READ_PIXEL = 59, GfxOp_READ_CAPTURE = 60, GfxOp_READ_BUFFER = 61, GfxOp_READ_NOW = 62, GfxOp_CREATE_BOTTOM = 63, GfxOp_CREATE_TOP = 64, GfxOp_BUILD_TOP = 65, GfxOp_REFIT_BOTTOM = 66, GfxOp_COMPACT_BOTTOM = 67, GfxOp_DESTROY_ACCEL = 68, GfxOp_ACCEL_INFO = 69, GfxOp_RAY_STATS = 70, GfxOp_BUFFER_ADDRESS = 71, GfxOp_WAIT_IDLE = 72, GfxOp_WAIT_RESOURCES = 73, GfxOp_WAIT_SUBMITTED = 74, GfxOp_BEGIN_RETIREMENT = 75, GfxOp_RETIREMENT = 76, GfxOp_END_RETIREMENT = 77, GfxOp_TIME_FRAME = 78, GfxOp_BEGIN_SCOPE = 79, GfxOp_END_SCOPE = 80, GfxOp_TAKE_TIMES = 81, GfxOp_SUPPORTS = 82, GfxOp_SUPPORTS_STORAGE = 83, GfxOp_SUPPORTS_HDR_MIPS = 84, GfxOp_SUPPORTS_SLOTS = 85, GfxOp_SUPPORTS_GEOMETRY = 86, GfxOp_GEOMETRY_READABLE = 87, GfxOp_NO_TABLES = 88, GfxOp_INFO = 89, GfxOp_NATIVE = 90, GfxOp_NATIVE_IMAGE = 91, GfxOp_NATIVE_BARRIER = 92, GfxOp_SET_WINDOW = 93, GfxOp_SET_TURN = 94, GfxOp_CLOSE = 95 };
#ifndef FL_TYPE_fl_fn_GfxOp_long_long_ptr__long
#define FL_TYPE_fl_fn_GfxOp_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, GfxOp, int64_t, int64_t, void *); void *ctx; } fl_fn_GfxOp_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_GfxOp_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_bool__void
#define FL_TYPE_fl_fn_int_bool__void
typedef struct { void (*fn)(void *ctx, int32_t, bool); void *ctx; } fl_fn_int_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_bool__ptr
#define FL_TYPE_fl_fn_long_long_bool__ptr
typedef struct { void * (*fn)(void *ctx, int64_t, int64_t, bool); void *ctx; } fl_fn_long_long_bool__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_bool__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_long_long_long__ptr
#define FL_TYPE_fl_fn_long_long_long_long__ptr
typedef struct { void * (*fn)(void *ctx, int64_t, int64_t, int64_t, int64_t); void *ctx; } fl_fn_long_long_long_long__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_long_long_long__ptr) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_gfx_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_GFX_FDG_ABI_VERSION 1u
uint32_t nemi_gfx_fdg_abi_version(void); /* compare before calling the library */
void nemi_gfx_fdg_init(void);
void nemi_gfx_fdg_keep(void); /* what calls on this thread made so far stays until nemi_gfx_fdg_thread_end */
void nemi_gfx_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_gfx_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_gfx_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_gfx_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

/* the result lives until the call after next on this thread: copy it, or call nemi_gfx_fdg_keep() to keep it until nemi_gfx_fdg_thread_end() */
fl_fn_GfxOp_long_long_ptr__long nemi_gfx_fdg_vulkan(fl_fn_str__void say, fl_fn_str__void fault, fl_fn_str__void text, fl_fn_int_bool__void phase, fl_fn_int_bool__void built, fl_fn_long_long_bool__ptr variant, fl_fn_long_long_long_long__ptr room, void *row, fl_str folder, fl_str asked, fl_str asked_device);

#ifdef __cplusplus
}
#endif
#endif
