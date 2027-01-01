/* nemi_build_fdg.h: the C interface of the Fledge library nemi_build_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_build_fdg_keep() keeps it until nemi_build_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_BUILD_FDG_H
#define FLEDGE_NEMI_BUILD_FDG_H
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
typedef struct Shown { int32_t parts; int32_t fx; int32_t fbx; int32_t legacy; int32_t obj; int32_t blp; int32_t fx_files; } Shown; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Shown) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Shown) == 4);
FL_STATIC_ASSERT(offsetof(Shown, parts) == 0);
FL_STATIC_ASSERT(offsetof(Shown, fx) == 4);
FL_STATIC_ASSERT(offsetof(Shown, fbx) == 8);
FL_STATIC_ASSERT(offsetof(Shown, legacy) == 12);
FL_STATIC_ASSERT(offsetof(Shown, obj) == 16);
FL_STATIC_ASSERT(offsetof(Shown, blp) == 20);
FL_STATIC_ASSERT(offsetof(Shown, fx_files) == 24);
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__int
#define FL_TYPE_fl_fn_str__int
typedef struct { int32_t (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__int
#define FL_TYPE_fl_fn_void__int
typedef struct { int32_t (*fn)(void *ctx); void *ctx; } fl_fn_void__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_str_str__str
#define FL_TYPE_fl_fn_str_str_str__str
typedef struct { fl_str (*fn)(void *ctx, fl_str, fl_str, fl_str); void *ctx; } fl_fn_str_str_str__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_str__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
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
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__str
#define FL_TYPE_fl_fn_void__str
typedef struct { fl_str (*fn)(void *ctx); void *ctx; } fl_fn_void__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__void
#define FL_TYPE_fl_fn_void__void
typedef struct { void (*fn)(void *ctx); void *ctx; } fl_fn_void__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str__str
#define FL_TYPE_fl_fn_str_str__str
typedef struct { fl_str (*fn)(void *ctx, fl_str, fl_str); void *ctx; } fl_fn_str_str__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str__str) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_build_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_BUILD_FDG_ABI_VERSION 1u
uint32_t nemi_build_fdg_abi_version(void); /* compare before calling the library */
void nemi_build_fdg_init(void);
void nemi_build_fdg_keep(void); /* what calls on this thread made so far stays until nemi_build_fdg_thread_end */
void nemi_build_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_build_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_build_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_build_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_build_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_build_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_build_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_tools_folder(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_tools_program(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_arr_str nemi_build_fdg_tools_check(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_str java, fl_str target);
int32_t nemi_build_fdg_tools_java(fl_str release);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_tools_install(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_str java, fl_str what, fl_fn_str__void say, fl_fn_str__int run, fl_fn_str__void start, fl_fn_void__int state);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_arr_str nemi_build_fdg_unpackers_find(fl_arr_str known, fl_arr_str folders, fl_str file, bool windows, fl_fn_str__void errors);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_arr_str nemi_build_fdg_unpackers_usual(fl_str engine, fl_str project, bool windows);
int32_t nemi_build_fdg_unpackers_detect(fl_arr_str known, fl_str file, fl_fn_str__void say, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_unpacker_probe(fl_arr_str row, fl_str file, fl_fn_str__void say, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_unpacker_check(fl_arr_str row, fl_fn_str__void say, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_unpacker_list(fl_arr_str row, fl_str file, fl_fn_str__void say, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_unpacker_extract(fl_arr_str row, fl_str file, fl_str folder, fl_fn_str__void say, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_unpacker_new(fl_str dir, fl_str name, fl_str engine, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_folder_files(fl_str root, fl_arr_str keep, fl_arr_str without, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_scratch(fl_str base, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_quoted(fl_str text);
int32_t nemi_build_fdg_modules_of_rules(fl_arr_u8 text);
int32_t nemi_build_fdg_modules_of_map(fl_arr_u8 text);
bool nemi_build_fdg_modules_fx(fl_arr_u8 text);
int32_t nemi_build_fdg_modules_asked(fl_str game, fl_str target, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_modules_options(fl_str game, fl_str target, Shown shown, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_arr_str nemi_build_fdg_modules_of_scene(void);
int32_t nemi_build_fdg_project_files(fl_str root, int32_t want);
int32_t nemi_build_fdg_project_parts(fl_str root, fl_str game, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_project_roads(fl_str root, fl_str game, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_project_options(fl_str root, fl_str game, fl_str target, int32_t files, int32_t parts, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_platform_build(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_arr_str facts, fl_str target, fl_fn_str__void say, fl_fn_str__int run, fl_fn_str_str_str__str ask); /* 0: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_command(fl_str host, fl_str home, fl_arr_str names, fl_arr_str values, int32_t flags, fl_arr_str system, fl_str mark, fl_arr_str facts, fl_arr_str args, fl_fn_str__void say, fl_fn_str__int run, fl_fn_str_str_str__str ask, int32_t *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_plugins_prepare(fl_str mark, fl_str engine, fl_str project, fl_str game, fl_str platform, fl_str only, fl_str dir, fl_fn_str__void say, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
int32_t nemi_build_fdg_brand_files(fl_str project, fl_str game, fl_str name, fl_str program, fl_str id, fl_str orientation, fl_str platform, fl_str dir, fl_fn_str_str_str__str ask, fl_arr_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_build_fdg_error(); 101: a runtime error */
int32_t nemi_build_fdg_assets(fl_str engine, fl_arr_str args, bool windows, fl_fn_str__void say, fl_fn_str__void note, fl_fn_str_str_str__str ask);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_arr_str nemi_build_fdg_mcp_options(fl_str engine, fl_arr_str args, int32_t port, fl_str here);
/* the result lives until the call after next on this thread: copy it, or call nemi_build_fdg_keep() to keep it until nemi_build_fdg_thread_end() */
fl_str nemi_build_fdg_mcp_answer(fl_str line, fl_arr_str args, int32_t port, fl_arr_str about, fl_arr_int facts, fl_fn_void__bool connected, fl_fn_int__bool connect, fl_fn_str__bool say, fl_fn_int__bool receive, fl_fn_void__str heard, fl_fn_void__void close, fl_fn_void__str token, fl_fn_str__bool start, fl_fn_int__void wait, fl_fn_str__void trouble, fl_fn_void__str tools, fl_fn_str_str__str call);

#ifdef __cplusplus
}
#endif
#endif
