/* nemi_editor_fdg.h: the C interface of the Fledge library nemi_editor_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_editor_fdg_keep() keeps it until nemi_editor_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_EDITOR_FDG_H
#define FLEDGE_NEMI_EDITOR_FDG_H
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
typedef struct Slot { int32_t line; int32_t key; int32_t key_end; int32_t from; int32_t to; } Slot; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Slot) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Slot) == 4);
FL_STATIC_ASSERT(offsetof(Slot, line) == 0);
FL_STATIC_ASSERT(offsetof(Slot, key) == 4);
FL_STATIC_ASSERT(offsetof(Slot, key_end) == 8);
FL_STATIC_ASSERT(offsetof(Slot, from) == 12);
FL_STATIC_ASSERT(offsetof(Slot, to) == 16);
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Slot
#define FL_TYPE_fl_arr_Slot
typedef struct { Slot *ptr; int64_t len; } fl_arr_Slot;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Slot) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_editor_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_EDITOR_FDG_ABI_VERSION 1u
uint32_t nemi_editor_fdg_abi_version(void); /* compare before calling the library */
void nemi_editor_fdg_init(void);
void nemi_editor_fdg_keep(void); /* what calls on this thread made so far stays until nemi_editor_fdg_thread_end */
void nemi_editor_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_editor_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_editor_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_editor_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

int32_t nemi_editor_fdg_glb_json(fl_str bytes, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
bool nemi_editor_fdg_glb_prefix_fits(fl_str prefix, int64_t tail);
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_u8 nemi_editor_fdg_glb_prefix(fl_str json, int64_t tail);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_hex(fl_str bytes, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_unhex(fl_str text, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_arr_Slot nemi_editor_fdg_wavefront(fl_str text, bool obj);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_patched(fl_str text, fl_arr_str names, fl_arr_int from, fl_arr_int to, fl_arr_str keys, fl_arr_str values, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
int32_t nemi_editor_fdg_utf16_order(fl_str text);
/* *out lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
int32_t nemi_editor_fdg_utf16(fl_str text, int32_t order, fl_arr_u8 *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_editor_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_editor_fdg_keep() to keep it until nemi_editor_fdg_thread_end() */
fl_str nemi_editor_fdg_xml_escaped(fl_str text);

#ifdef __cplusplus
}
#endif
#endif
