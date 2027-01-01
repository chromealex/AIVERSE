/* nemi_cpu_fdg.h: the C interface of the Fledge library nemi_cpu_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_cpu_fdg_keep() keeps it until nemi_cpu_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_CPU_FDG_H
#define FLEDGE_NEMI_CPU_FDG_H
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
typedef uint8_t CpuOp;
enum { CpuOp_BUFFER = 0, CpuOp_UPDATE_BUFFER = 1, CpuOp_DROP_BUFFER = 2, CpuOp_TEXTURE = 3, CpuOp_UPDATE_TEXTURE = 4, CpuOp_DROP_TEXTURE = 5, CpuOp_TEXTURE_INFO = 6, CpuOp_SHADER = 7, CpuOp_DROP_SHADER = 8, CpuOp_PIPELINE = 9, CpuOp_DROP_PIPELINE = 10, CpuOp_BEGIN_FRAME = 11, CpuOp_END_FRAME = 12, CpuOp_READ = 13, CpuOp_BEGIN_PASS = 14, CpuOp_END_PASS = 15, CpuOp_USE_TEXTURE = 16, CpuOp_DRAW = 17, CpuOp_CLOSE = 18 };
#ifndef FL_TYPE_fl_fn_CpuOp_long_long_ptr__long
#define FL_TYPE_fl_fn_CpuOp_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, CpuOp, int64_t, int64_t, void *); void *ctx; } fl_fn_CpuOp_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_CpuOp_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_cpu_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_CPU_FDG_ABI_VERSION 1u
uint32_t nemi_cpu_fdg_abi_version(void); /* compare before calling the library */
void nemi_cpu_fdg_init(void);
void nemi_cpu_fdg_keep(void); /* what calls on this thread made so far stays until nemi_cpu_fdg_thread_end */
void nemi_cpu_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_cpu_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_cpu_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_cpu_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_cpu_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_cpu_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_cpu_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_cpu_fdg_keep() to keep it until nemi_cpu_fdg_thread_end() */
fl_fn_CpuOp_long_long_ptr__long nemi_cpu_fdg_open(fl_fn_str__void fault);

#ifdef __cplusplus
}
#endif
#endif
