/* nemi_scripts.h: the C interface of the Fledge library nemi_scripts, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_scripts_keep() keeps it until nemi_scripts_thread_end(). */
#ifndef FLEDGE_NEMI_SCRIPTS_H
#define FLEDGE_NEMI_SCRIPTS_H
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
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str__bool
#define FL_TYPE_fl_fn_str_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str, fl_str); void *ctx; } fl_fn_str_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str__bool) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_scripts_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_SCRIPTS_ABI_VERSION 1u
uint32_t nemi_scripts_abi_version(void); /* compare before calling the library */
void nemi_scripts_init(void);
void nemi_scripts_keep(void); /* what calls on this thread made so far stays until nemi_scripts_thread_end */
void nemi_scripts_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_scripts_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_scripts_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_scripts_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_scripts_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_scripts_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_scripts_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start0(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start1(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start2(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start3(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start4(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start5(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start6(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start7(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start8(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start9(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start10(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str__bool nemi_scripts_start11(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_scripts_keep() to keep it until nemi_scripts_thread_end() */
fl_fn_str_str__bool nemi_scripts_documents(void);

#ifdef __cplusplus
}
#endif
#endif
