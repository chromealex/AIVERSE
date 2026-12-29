/* nemi_metal_fdg.h: the C interface of the Fledge library nemi_metal_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_metal_fdg_keep() keeps it until nemi_metal_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_METAL_FDG_H
#define FLEDGE_NEMI_METAL_FDG_H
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
typedef uint8_t MtlOp;
enum { MtlOp_PLAY = 0, MtlOp_DRAW_CHECKED = 1, MtlOp_SET_PIPELINE = 2, MtlOp_BIND_VIEW = 3, MtlOp_BEGIN_PASS = 4, MtlOp_BEGIN_TARGETS = 5, MtlOp_END_PASS = 6, MtlOp_UPDATE_BUFFER = 7, MtlOp_UPDATE_SHARED = 8, MtlOp_UPDATE_STORAGE = 9, MtlOp_DRAW_LIST = 10, MtlOp_DRAW_GPU = 11, MtlOp_DRAW_INSTANCES = 12, MtlOp_DRAW_SLOTS = 13, MtlOp_DRAW_MESH = 14, MtlOp_PUSH_GROUP = 15, MtlOp_POP_GROUP = 16, MtlOp_ICB_PREPARE = 17, MtlOp_ICB_END = 18, MtlOp_ICB_EXECUTE = 19, MtlOp_ICB_UNIFORMS = 20, MtlOp_ICB_BYTES = 21, MtlOp_ORDERED_PREPARE = 22, MtlOp_ORDERED_DRAW = 23, MtlOp_MESH_DRAWS = 24, MtlOp_CACHE_BINDINGS = 25, MtlOp_COMPILE_BEHIND = 26, MtlOp_BEGIN_COMPUTE = 27, MtlOp_END_COMPUTE = 28, MtlOp_COMPUTE_BUFFER = 29, MtlOp_COMPUTE_TEXTURE = 30, MtlOp_COMPUTE_IMAGE = 31, MtlOp_COMPUTE_UNIFORMS = 32, MtlOp_COMPUTE_TABLE = 33, MtlOp_COMPUTE_ACCEL = 34, MtlOp_COMPUTE_READS = 35, MtlOp_DISPATCH = 36, MtlOp_DISPATCH_GPU = 37, MtlOp_DELIVER = 38, MtlOp_BEGIN_FRAME = 39, MtlOp_BEGIN_OFFSCREEN = 40, MtlOp_END_FRAME = 41, MtlOp_CAPTURE = 42, MtlOp_READABLE = 43, MtlOp_CREATE_BUFFER = 44, MtlOp_DESTROY_BUFFER = 45, MtlOp_COPY_STORAGE = 46, MtlOp_BUFFER_STATS = 47, MtlOp_BUFFER_INFO = 48, MtlOp_CREATE_TEXTURE = 49, MtlOp_DESTROY_TEXTURE = 50, MtlOp_UPDATE_TEXTURE = 51, MtlOp_UPDATE_REGION = 52, MtlOp_COPY_TO_TEXTURE = 53, MtlOp_TEXTURE_INFO = 54, MtlOp_TEXTURE_COUNT = 55, MtlOp_CREATE_VIEW = 56, MtlOp_DESTROY_VIEW = 57, MtlOp_CREATE_SAMPLER = 58, MtlOp_DESTROY_SAMPLER = 59, MtlOp_COPY_COLOR = 60, MtlOp_CREATE_SHADER = 61, MtlOp_START_SHADER = 62, MtlOp_SHADER_DONE = 63, MtlOp_DESTROY_SHADER = 64, MtlOp_CREATE_PIPELINE = 65, MtlOp_START_PIPELINE = 66, MtlOp_PIPELINE_DONE = 67, MtlOp_DESTROY_PIPELINE = 68, MtlOp_WARM_PIPELINE = 69, MtlOp_CREATE_COMPUTE = 70, MtlOp_DESTROY_COMPUTE = 71, MtlOp_CREATE_TABLE = 72, MtlOp_DESTROY_TABLE = 73, MtlOp_WRITE_TABLE = 74, MtlOp_READ_TEXTURE = 75, MtlOp_READ_DEPTH = 76, MtlOp_READ_COLOR = 77, MtlOp_READ_PIXEL = 78, MtlOp_READ_CAPTURE = 79, MtlOp_READ_BUFFER = 80, MtlOp_READ_NOW = 81, MtlOp_READ_COLOR_NOW = 82, MtlOp_CREATE_BOTTOM = 83, MtlOp_CREATE_TOP = 84, MtlOp_BUILD_TOP = 85, MtlOp_REFIT_BOTTOM = 86, MtlOp_COMPACT_BOTTOM = 87, MtlOp_DESTROY_ACCEL = 88, MtlOp_ACCEL_INFO = 89, MtlOp_RAY_STATS = 90, MtlOp_BUFFER_ADDRESS = 91, MtlOp_FENCE = 92, MtlOp_FRAME_TIME = 93, MtlOp_WAIT_IDLE = 94, MtlOp_WAIT_RESOURCES = 95, MtlOp_WAIT_SUBMITTED = 96, MtlOp_BEGIN_RETIREMENT = 97, MtlOp_RETIREMENT = 98, MtlOp_END_RETIREMENT = 99, MtlOp_TIME_FRAME = 100, MtlOp_TAKE_FRAMES = 101, MtlOp_BEGIN_SCOPE = 102, MtlOp_END_SCOPE = 103, MtlOp_TAKE_SCOPES = 104, MtlOp_TIME_LINE = 105, MtlOp_TAKE_LINE = 106, MtlOp_TIME_MODELS = 107, MtlOp_MARK_MODEL = 108, MtlOp_TAKE_MODELS = 109, MtlOp_SUPPORTS = 110, MtlOp_SUPPORTS_STORAGE = 111, MtlOp_NO_TABLES = 112, MtlOp_INFO = 113, MtlOp_CLOSE = 114 };
#ifndef FL_TYPE_fl_fn_MtlOp_long_long_ptr__long
#define FL_TYPE_fl_fn_MtlOp_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, MtlOp, int64_t, int64_t, void *); void *ctx; } fl_fn_MtlOp_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_MtlOp_long_long_ptr__long) == FL_ALIGNOF(void *));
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
#ifndef FL_TYPE_fl_fn_str__ptr
#define FL_TYPE_fl_fn_str__ptr
typedef struct { void * (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__long
#define FL_TYPE_fl_fn_void__long
typedef struct { int64_t (*fn)(void *ctx); void *ctx; } fl_fn_void__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr__void
#define FL_TYPE_fl_fn_ptr__void
typedef struct { void (*fn)(void *ctx, void *); void *ctx; } fl_fn_ptr__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__void
#define FL_TYPE_fl_fn_bool__void
typedef struct { void (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_metal_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_METAL_FDG_ABI_VERSION 1u
uint32_t nemi_metal_fdg_abi_version(void); /* compare before calling the library */
void nemi_metal_fdg_init(void);
void nemi_metal_fdg_keep(void); /* what calls on this thread made so far stays until nemi_metal_fdg_thread_end */
void nemi_metal_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_metal_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_metal_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_metal_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_metal_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_metal_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_metal_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_metal_fdg_keep() to keep it until nemi_metal_fdg_thread_end() */
fl_fn_MtlOp_long_long_ptr__long nemi_metal_fdg_open(fl_fn_str__void say, fl_fn_str__void fault, fl_fn_str__void text, fl_fn_long_long_long_long__ptr room, fl_fn_str__ptr library, fl_fn_void__long options, fl_fn_ptr__void prepare, fl_fn_ptr__void remember, fl_fn_str__void failed, fl_fn_bool__void timed, void *row, fl_str prefix, fl_str linear_prefix);

#ifdef __cplusplus
}
#endif
#endif
