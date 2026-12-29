/* nemi_apple_fdg.h: the C interface of the Fledge library nemi_apple_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_apple_fdg_keep() keeps it until nemi_apple_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_APPLE_FDG_H
#define FLEDGE_NEMI_APPLE_FDG_H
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
#ifndef FL_TYPE_fl_fn_void__void
#define FL_TYPE_fl_fn_void__void
typedef struct { void (*fn)(void *ctx); void *ctx; } fl_fn_void__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__f64
#define FL_TYPE_fl_fn_int__f64
typedef struct { double (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__f64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr__void
#define FL_TYPE_fl_fn_ptr_ptr__void
typedef struct { void (*fn)(void *ctx, void *, void *); void *ctx; } fl_fn_ptr_ptr__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f64_f64_f64__void
#define FL_TYPE_fl_fn_f64_f64_f64__void
typedef struct { void (*fn)(void *ctx, double, double, double); void *ctx; } fl_fn_f64_f64_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64_f64_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
#define FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
typedef struct { void (*fn)(void *ctx, int32_t, float, float, float, float, int64_t, int32_t); void *ctx; } fl_fn_int_f32_f32_f32_f32_long_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32_f32_f32_long_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f64_f64_f64_f64__void
#define FL_TYPE_fl_fn_f64_f64_f64_f64__void
typedef struct { void (*fn)(void *ctx, double, double, double, double); void *ctx; } fl_fn_f64_f64_f64_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64_f64_f64_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__void
#define FL_TYPE_fl_fn_bool__void
typedef struct { void (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__bool
#define FL_TYPE_fl_fn_void__bool
typedef struct { bool (*fn)(void *ctx); void *ctx; } fl_fn_void__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f64__void
#define FL_TYPE_fl_fn_f64__void
typedef struct { void (*fn)(void *ctx, double); void *ctx; } fl_fn_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int_f32_f32_f32__int
#define FL_TYPE_fl_fn_int_int_f32_f32_f32__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, int32_t, float, float, float); void *ctx; } fl_fn_int_int_f32_f32_f32__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_f32_f32_f32__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_str_str__void
#define FL_TYPE_fl_fn_str_str_str__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, fl_str); void *ctx; } fl_fn_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_int__void
#define FL_TYPE_fl_fn_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__void
#define FL_TYPE_fl_fn_f32_f32__void
typedef struct { void (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int_int__void
#define FL_TYPE_fl_fn_long_int_int__void
typedef struct { void (*fn)(void *ctx, int64_t, int32_t, int32_t); void *ctx; } fl_fn_long_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_bool__void
#define FL_TYPE_fl_fn_long_bool__void
typedef struct { void (*fn)(void *ctx, int64_t, bool); void *ctx; } fl_fn_long_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr_int_int_int_int__void
#define FL_TYPE_fl_fn_ptr_ptr_int_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, void *, int32_t, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_ptr_int_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr_int_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_int_int__void
#define FL_TYPE_fl_fn_ptr_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_int_int__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_apple_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_APPLE_FDG_ABI_VERSION 1u
uint32_t nemi_apple_fdg_abi_version(void); /* compare before calling the library */
void nemi_apple_fdg_init(void);
void nemi_apple_fdg_keep(void); /* what calls on this thread made so far stays until nemi_apple_fdg_thread_end */
void nemi_apple_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_apple_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_apple_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_apple_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_apple_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_apple_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_apple_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

void nemi_apple_fdg_mac_run(int32_t presence, fl_fn_void__void configure, fl_fn_int__f64 wish, fl_fn_ptr_ptr__void opened, fl_fn_f64_f64_f64__void sized, fl_fn_int_f32_f32_f32_f32_long_int__void happened, fl_fn_str__void file, fl_fn_f64_f64_f64_f64__void edges, fl_fn_bool__void filled, fl_fn_void__bool ended, fl_fn_void__void turn, fl_fn_void__void stop, fl_fn_void__void left, fl_fn_void__void closed);
void nemi_apple_fdg_mac_title(void *window, fl_str text);
void nemi_apple_fdg_mac_fill(void *window, bool on);
bool nemi_apple_fdg_mac_cursor(void *window, fl_arr_u8 pixels, int32_t width, int32_t height, int32_t x, int32_t y);
bool nemi_apple_fdg_mac_lock(bool on);
int32_t nemi_apple_fdg_phone_run(int32_t argc, void *argv, double factor, fl_fn_f64_f64_f64__void laid, fl_fn_f64_f64_f64_f64__void edges, fl_fn_int_f32_f32_f32_f32_long_int__void happened, fl_fn_str__void typed, fl_fn_void__void erased, fl_fn_void__bool typing, fl_fn_void__void hidden, fl_fn_f64__void keyboard, fl_fn_ptr_ptr__void made, fl_fn_void__void turn, fl_fn_void__void back, fl_fn_void__void closed);
void nemi_apple_fdg_phone_keyboard(void *view, bool show);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_clipboard(void);
void nemi_apple_fdg_copy_text(fl_str text);
bool nemi_apple_fdg_copy_png(void *bytes, int64_t size);
bool nemi_apple_fdg_open_link(fl_str address);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_content(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_folder(int64_t kind);
int32_t nemi_apple_fdg_allowed(bool sound);
void nemi_apple_fdg_ask(bool sound);
void *nemi_apple_fdg_new_speaker(void);
bool nemi_apple_fdg_say(void *speaker, fl_str text, fl_str language, bool interrupt);
void nemi_apple_fdg_hush(void *speaker);
bool nemi_apple_fdg_reads_screen(void);
void nemi_apple_fdg_read_pads(fl_arr_int buttons, fl_arr_f32 axes);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_str nemi_apple_fdg_vendor(int32_t slot);
/* the result lives until the call after next on this thread: copy it, or call nemi_apple_fdg_keep() to keep it until nemi_apple_fdg_thread_end() */
fl_fn_int_int_f32_f32_f32__int nemi_apple_fdg_haptics(void);
void *nemi_apple_fdg_http_start(void *host);
void *nemi_apple_fdg_http_common(void *listener);
void *nemi_apple_fdg_http_send(void *listener, void *common, int64_t call, fl_str address, fl_str method, fl_arr_str headers, void *body, int64_t size, double seconds, bool alone);
void nemi_apple_fdg_http_cancel(void *task);
void nemi_apple_fdg_http_release(void *task);
void *nemi_apple_fdg_plugin_start(void *host);
bool nemi_apple_fdg_plugin_available(fl_str name);
void nemi_apple_fdg_plugin_call(void *calls, fl_str name, fl_str method, void *args, int64_t size, int64_t number);
void nemi_apple_fdg_plugin_event(void *plugin, void *event, void *data, fl_fn_str_str_str__void tell);
void *nemi_apple_fdg_plugin_presenter(void);
bool nemi_apple_fdg_ar_supported(void);
void *nemi_apple_fdg_ar_start(bool horizontal, bool vertical, bool light, bool depth);
void nemi_apple_fdg_ar_stop(void *session);
double nemi_apple_fdg_ar_poll(void *session, fl_arr_long next, double last, int32_t width, int32_t height, fl_arr_f32 row, fl_fn_int_int__void head, fl_fn_f32_f32__void light, fl_fn_long_int_int__void plane, fl_fn_long_bool__void anchor);
int64_t nemi_apple_fdg_ar_add(void *session, fl_arr_long next, fl_arr_f32 place);
void nemi_apple_fdg_ar_remove(void *session, int64_t number);
void nemi_apple_fdg_ar_picture(void *session, int32_t width, int32_t height, fl_arr_f32 six, fl_fn_ptr_ptr_int_int_int_int__void take);
void nemi_apple_fdg_ar_depth(void *session, int32_t width, int32_t height, fl_arr_f32 six, fl_fn_ptr_int_int_int__void far, fl_fn_ptr_int_int_int__void sure);

#ifdef __cplusplus
}
#endif
#endif
