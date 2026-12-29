/* nemi_d3d_fdg.h: the C interface of the Fledge library nemi_d3d_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_d3d_fdg_keep() keeps it until nemi_d3d_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_D3D_FDG_H
#define FLEDGE_NEMI_D3D_FDG_H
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
typedef uint8_t D3dOp;
enum { D3dOp_PLAY = 0, D3dOp_BEGIN_FRAME = 1, D3dOp_END_FRAME = 2, D3dOp_UPDATE_BUFFER = 3, D3dOp_CREATE_BUFFER = 4, D3dOp_DESTROY_BUFFER = 5, D3dOp_CREATE_TEXTURE = 6, D3dOp_DESTROY_TEXTURE = 7, D3dOp_UPDATE_TEXTURE = 8, D3dOp_TEXTURE_INFO = 9, D3dOp_CREATE_SHADER = 10, D3dOp_DESTROY_SHADER = 11, D3dOp_CREATE_PIPELINE = 12, D3dOp_DESTROY_PIPELINE = 13, D3dOp_START = 14, D3dOp_SIZE = 15, D3dOp_DEVICE = 16, D3dOp_CONTEXT = 17, D3dOp_TARGET_BEGIN = 18, D3dOp_TARGET_LOAD = 19, D3dOp_TARGET_END = 20, D3dOp_TARGET_RESIZE = 21, D3dOp_TARGET_ATTACH = 22, D3dOp_TARGET_PRESENT = 23, D3dOp_TARGET_READ = 24, D3dOp_CLOSE = 25 };
#ifndef FL_TYPE_fl_fn_D3dOp_long_long_ptr__long
#define FL_TYPE_fl_fn_D3dOp_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, D3dOp, int64_t, int64_t, void *); void *ctx; } fl_fn_D3dOp_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_D3dOp_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_d3d_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_D3D_FDG_ABI_VERSION 1u
uint32_t nemi_d3d_fdg_abi_version(void); /* compare before calling the library */
void nemi_d3d_fdg_init(void);
void nemi_d3d_fdg_keep(void); /* what calls on this thread made so far stays until nemi_d3d_fdg_thread_end */
void nemi_d3d_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_d3d_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_d3d_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_d3d_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_d3d_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_d3d_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_d3d_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_d3d_fdg_keep() to keep it until nemi_d3d_fdg_thread_end() */
fl_fn_D3dOp_long_long_ptr__long nemi_d3d_fdg_open(fl_fn_str__void fault, bool modern, int32_t width, int32_t height, void *window, bool warp, int32_t preference);

#ifdef __cplusplus
}
#endif
#endif
