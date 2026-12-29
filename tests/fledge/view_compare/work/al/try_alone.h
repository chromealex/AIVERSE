/* try_alone.h: the C interface of the Fledge library try_alone, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless try_alone_keep() keeps it until try_alone_thread_end(). */
#ifndef FLEDGE_TRY_ALONE_H
#define FLEDGE_TRY_ALONE_H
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
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif

/* the library: try_alone_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_TRY_ALONE_ABI_VERSION 1u
uint32_t try_alone_abi_version(void); /* compare before calling the library */
void try_alone_init(void);
void try_alone_keep(void); /* what calls on this thread made so far stays until try_alone_thread_end */
void try_alone_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *try_alone_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t try_alone_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void try_alone_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *try_alone_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *try_alone_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t try_alone_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

int32_t nemi_fdg_alone_create(fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, fl_arr_f32 values);
bool nemi_fdg_alone_is_source(fl_arr_u32 sources, int64_t source, int64_t generation);
bool nemi_fdg_alone_retire(fl_arr_u32 sources, fl_arr_long changes, int64_t source, int64_t generation);
bool nemi_fdg_alone_set(fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, int64_t source, int64_t generation, int64_t first, fl_arr_f32 values, bool all_of_them);
bool nemi_fdg_alone_spawn(fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, int64_t i, int64_t source, int64_t generation);
bool nemi_fdg_alone_born(fl_arr_u32 particles, fl_arr_long changes, int64_t i);
bool nemi_fdg_alone_kill(fl_arr_u32 particles, fl_arr_long changes, int64_t i);
void nemi_fdg_alone_clear(fl_arr_u32 particles, fl_arr_long changes);
void nemi_fdg_alone_begin(fl_arr_u32 places, fl_arr_int free, fl_arr_int counts);
int32_t nemi_fdg_alone_acquire(fl_arr_u32 places, fl_arr_int free, fl_arr_int counts, fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, int64_t source, int64_t generation);
bool nemi_fdg_alone_is_alive(fl_arr_u32 places, int64_t i, int64_t generation, bool waits);
bool nemi_fdg_alone_told(fl_arr_u32 places, fl_arr_u32 particles, fl_arr_long changes, int64_t i, int64_t generation);
bool nemi_fdg_alone_release(fl_arr_u32 places, fl_arr_int free, fl_arr_int counts, fl_arr_u32 particles, fl_arr_long changes, int64_t i, int64_t generation);
/* the result lives until the call after next on this thread: copy it, or call try_alone_keep() to keep it until try_alone_thread_end() */
fl_str nemi_fdg_alone_open(void *door, fl_arr_int s, void *kernel, fl_arr_u32 code, int64_t most);
void nemi_fdg_alone_close(void *door, fl_arr_int s);
/* the result lives until the call after next on this thread: copy it, or call try_alone_keep() to keep it until try_alone_thread_end() */
fl_str nemi_fdg_alone_run(void *door, fl_arr_int s, int32_t states, int64_t count, int32_t stage, float dt, fl_arr_f32 values, bool has_own, fl_arr_u32 each, fl_arr_u32 told);
bool nemi_fdg_kept_reads(fl_arr_long row);
bool nemi_fdg_kept_same(fl_arr_long row, fl_arr_u8 bytes);
void nemi_fdg_kept_keep(fl_arr_long row, fl_arr_u8 bytes);
bool nemi_fdg_kept_stay(fl_arr_long row);
/* the result lives until the call after next on this thread: copy it, or call try_alone_keep() to keep it until try_alone_thread_end() */
fl_str nemi_fdg_library_merge(fl_str graph, fl_str library, bool replaces);

#ifdef __cplusplus
}
#endif
#endif
