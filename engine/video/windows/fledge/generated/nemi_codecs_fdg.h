/* nemi_codecs_fdg.h: the C interface of the Fledge library nemi_codecs_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_codecs_fdg_keep() keeps it until nemi_codecs_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_CODECS_FDG_H
#define FLEDGE_NEMI_CODECS_FDG_H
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
#ifndef FL_TYPE_fl_fn_ptr_ptr_int_int_int_int_long_long__void
#define FL_TYPE_fl_fn_ptr_ptr_int_int_int_int_long_long__void
typedef struct { void (*fn)(void *ctx, void *, void *, int32_t, int32_t, int32_t, int32_t, int64_t, int64_t); void *ctx; } fl_fn_ptr_ptr_int_int_int_int_long_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr_int_int_int_int_long_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_int_int_long__void
#define FL_TYPE_fl_fn_ptr_int_int_int_long__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int32_t, int32_t, int64_t); void *ctx; } fl_fn_ptr_int_int_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_int_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int__void
#define FL_TYPE_fl_fn_ptr_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t); void *ctx; } fl_fn_ptr_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_long_long_long_bool__void
#define FL_TYPE_fl_fn_ptr_int_long_long_long_bool__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int64_t, int64_t, int64_t, bool); void *ctx; } fl_fn_ptr_int_long_long_long_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_long_long_long_bool__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_codecs_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_CODECS_FDG_ABI_VERSION 1u
uint32_t nemi_codecs_fdg_abi_version(void); /* compare before calling the library */
void nemi_codecs_fdg_init(void);
void nemi_codecs_fdg_keep(void); /* what calls on this thread made so far stays until nemi_codecs_fdg_thread_end */
void nemi_codecs_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_codecs_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_codecs_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_codecs_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_codecs_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_codecs_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_codecs_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

int32_t nemi_codecs_fdg_close(void *state);
int32_t nemi_codecs_fdg_reset(void *state, bool pictures);
int32_t nemi_codecs_fdg_flush(void *state);
bool nemi_codecs_fdg_open_pictures(void *state, bool hevc, int32_t width, int32_t height);
bool nemi_codecs_fdg_open_sound(void *state, int32_t rate, int32_t channels, void *config, int32_t size);
int32_t nemi_codecs_fdg_put(void *state, void *data, int32_t size, int64_t time, int64_t length, bool key);
int32_t nemi_codecs_fdg_put_picture(void *state, void *light, void *color, int32_t stride, int32_t color_stride, int32_t width, int32_t height, int64_t time, int64_t length);
bool nemi_codecs_fdg_pictures(void *state, fl_fn_ptr_ptr_int_int_int_int_long_long__void frame);
bool nemi_codecs_fdg_sound(void *state, int64_t time, fl_fn_ptr_int_int_int_long__void block);
bool nemi_codecs_fdg_start_pictures(void *state, int32_t width, int32_t height, int32_t frames, int32_t per, int32_t kilobits, int32_t keys, fl_fn_ptr_int__void header);
bool nemi_codecs_fdg_start_sound(void *state, int32_t rate, int32_t channels);
bool nemi_codecs_fdg_encoded(void *state, fl_fn_ptr_int_long_long_long_bool__void sample);

#ifdef __cplusplus
}
#endif
#endif
