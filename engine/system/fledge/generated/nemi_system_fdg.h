/* nemi_system_fdg.h: the C interface of the Fledge library nemi_system_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_system_fdg_keep() keeps it until nemi_system_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_SYSTEM_FDG_H
#define FLEDGE_NEMI_SYSTEM_FDG_H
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
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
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
#ifndef FL_TYPE_fl_fn_ptr_int__void
#define FL_TYPE_fl_fn_ptr_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t); void *ctx; } fl_fn_ptr_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str__void
#define FL_TYPE_fl_fn_str_str__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str); void *ctx; } fl_fn_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int_str__void
#define FL_TYPE_fl_fn_int_int_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, int32_t, fl_str); void *ctx; } fl_fn_int_int_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_long__void
#define FL_TYPE_fl_fn_ptr_int_long__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int64_t); void *ctx; } fl_fn_ptr_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
#define FL_TYPE_fl_fn_int_f32_f32_f32_f32_long_int__void
typedef struct { void (*fn)(void *ctx, int32_t, float, float, float, float, int64_t, int32_t); void *ctx; } fl_fn_int_f32_f32_f32_f32_long_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_f32_f32_f32_f32_long_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_int_int__void
#define FL_TYPE_fl_fn_ptr_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__void
#define FL_TYPE_fl_fn_int_str__void
typedef struct { void (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_bool
#define FL_TYPE_fl_arr_bool
typedef struct { bool *ptr; int64_t len; } fl_arr_bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_bool) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void
#define FL_TYPE_fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void
typedef struct { void (*fn)(void *ctx, void *, void *, void *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int64_t); void *ctx; } fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int__void
#define FL_TYPE_fl_fn_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t); void *ctx; } fl_fn_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int__void
#define FL_TYPE_fl_fn_int_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, int32_t); void *ctx; } fl_fn_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_long__void
#define FL_TYPE_fl_fn_ptr_long__void
typedef struct { void (*fn)(void *ctx, void *, int64_t); void *ctx; } fl_fn_ptr_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int_long_long__void
#define FL_TYPE_fl_fn_ptr_int_long_long__void
typedef struct { void (*fn)(void *ctx, void *, int32_t, int64_t, int64_t); void *ctx; } fl_fn_ptr_int_long_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int_long_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_int__void
#define FL_TYPE_fl_fn_str_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, int32_t); void *ctx; } fl_fn_str_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr_int_int_int_int_int_long__void
#define FL_TYPE_fl_fn_ptr_ptr_int_int_int_int_int_long__void
typedef struct { void (*fn)(void *ctx, void *, void *, int32_t, int32_t, int32_t, int32_t, int32_t, int64_t); void *ctx; } fl_fn_ptr_ptr_int_int_int_int_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr_int_int_int_int_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int_int_int_long__void
#define FL_TYPE_fl_fn_long_int_int_int_long__void
typedef struct { void (*fn)(void *ctx, int64_t, int32_t, int32_t, int32_t, int64_t); void *ctx; } fl_fn_long_int_int_int_long__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int_int_int_long__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__void
#define FL_TYPE_fl_fn_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32_f32_f32__void
#define FL_TYPE_fl_fn_f32_f32_f32_f32__void
typedef struct { void (*fn)(void *ctx, float, float, float, float); void *ctx; } fl_fn_f32_f32_f32_f32__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32_f32_f32__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_ptr_ptr_int_int_int_int_int__void
#define FL_TYPE_fl_fn_ptr_ptr_ptr_int_int_int_int_int__void
typedef struct { void (*fn)(void *ctx, void *, void *, void *, int32_t, int32_t, int32_t, int32_t, int32_t); void *ctx; } fl_fn_ptr_ptr_ptr_int_int_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_ptr_ptr_int_int_int_int_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_ptr_int__bool
#define FL_TYPE_fl_fn_ptr_int__bool
typedef struct { bool (*fn)(void *ctx, void *, int32_t); void *ctx; } fl_fn_ptr_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_ptr_int__bool) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_system_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_SYSTEM_FDG_ABI_VERSION 1u
uint32_t nemi_system_fdg_abi_version(void); /* compare before calling the library */
void nemi_system_fdg_init(void);
void nemi_system_fdg_keep(void); /* what calls on this thread made so far stays until nemi_system_fdg_thread_end */
void nemi_system_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_system_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_system_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_system_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_system_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_system_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_system_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

int64_t nemi_system_fdg_udp_open(int32_t port, int32_t family, bool loopback, bool broadcast);
bool nemi_system_fdg_udp_send(int64_t socket, bool v6, fl_arr_u8 to, void *data, int32_t size);
bool nemi_system_fdg_udp_broadcast(int64_t socket, bool v6, fl_arr_u8 to, void *data, int32_t size);
int32_t nemi_system_fdg_udp_recv(int64_t socket, fl_arr_u8 from, void *data, int32_t size);
int64_t nemi_system_fdg_tcp_connect(fl_arr_u8 to);
int32_t nemi_system_fdg_tcp_state(int64_t socket);
int32_t nemi_system_fdg_tcp_send(int64_t socket, void *data, int32_t size);
int32_t nemi_system_fdg_tcp_recv(int64_t socket, void *data, int32_t size);
int64_t nemi_system_fdg_tcp_listen(int32_t port, bool loopback);
int64_t nemi_system_fdg_tcp_accept(int64_t listener, fl_arr_u8 from);
void nemi_system_fdg_close(int64_t socket);
int32_t nemi_system_fdg_port(int64_t socket);
bool nemi_system_fdg_is_v6(int64_t socket);
int32_t nemi_system_fdg_family(fl_arr_u8 address);
int32_t nemi_system_fdg_size(fl_arr_u8 address);
int32_t nemi_system_fdg_text(fl_arr_u8 address, fl_arr_u8 a1);
int32_t nemi_system_fdg_resolve(fl_str host, int32_t port, bool prefer_v4, fl_arr_u8 a3);
bool nemi_system_fdg_ssl_available(void);
bool nemi_system_fdg_ssl_client(fl_arr_long row, fl_str host, bool verify, fl_str roots, fl_arr_str protocols, fl_fn_str__void told);
bool nemi_system_fdg_ssl_server(fl_arr_long row, fl_str certificate, fl_str key, fl_arr_str protocols, fl_arr_u8 kept, fl_fn_str__void told);
void nemi_system_fdg_ssl_close(fl_arr_long row);
void nemi_system_fdg_ssl_put(fl_arr_long row, void *data, int32_t size);
int32_t nemi_system_fdg_ssl_take(fl_arr_long row, void *room, int32_t size);
int32_t nemi_system_fdg_ssl_shake(fl_arr_long row, fl_fn_str__void told, fl_fn_str__void chosen);
int32_t nemi_system_fdg_ssl_write(fl_arr_long row, void *data, int64_t size, fl_fn_str__void told);
int32_t nemi_system_fdg_ssl_read(fl_arr_long row, void *room, int32_t size, fl_fn_str__void told);
bool nemi_system_fdg_schannel_client(fl_arr_long row, bool verify, fl_str roots, fl_fn_str__void told);
void nemi_system_fdg_schannel_close(fl_arr_long row);
int32_t nemi_system_fdg_schannel_shake(fl_arr_long row, fl_str host, fl_arr_str protocols, void *data, int32_t size, fl_fn_ptr_int__void send, fl_fn_str__void told, fl_fn_str__void chosen);
int32_t nemi_system_fdg_schannel_write(fl_arr_long row, void *data, int32_t size, fl_fn_ptr_int__void send, fl_fn_str__void told);
int32_t nemi_system_fdg_schannel_read(fl_arr_long row, fl_str host, void *data, int32_t size, fl_fn_ptr_int__void take, fl_fn_ptr_int__void send, fl_fn_str__void told, fl_fn_str__void chosen);
void nemi_system_fdg_v4l2_list(fl_fn_str_str__void found, fl_fn_int_int_int_str__void mode);
bool nemi_system_fdg_v4l2_start(fl_arr_long row, fl_str path, int32_t fps, fl_fn_int_int_int_str__void mode, fl_fn_int__int choose, fl_fn_str__void told);
bool nemi_system_fdg_v4l2_next(fl_arr_long row, fl_fn_ptr_int_long__void picture, fl_fn_str__void told);
void nemi_system_fdg_v4l2_stop(fl_arr_long row);
bool nemi_system_fdg_x11_open(fl_arr_long row, fl_arr_int wish, fl_str title);
int32_t nemi_system_fdg_x11_close(fl_arr_long row);
int32_t nemi_system_fdg_x11_events(fl_arr_long row, fl_fn_int_f32_f32_f32_f32_long_int__void tell, fl_fn_str__void typed);
int32_t nemi_system_fdg_x11_title(fl_arr_long row, fl_str title);
int32_t nemi_system_fdg_x11_fullscreen(fl_arr_long row, bool on);
bool nemi_system_fdg_x11_lock(fl_arr_long row, bool on);
bool nemi_system_fdg_x11_cursor(fl_arr_long row, fl_arr_u8 rgba, fl_arr_u8 bgra, int32_t width, int32_t height, int32_t x, int32_t y);
bool nemi_system_fdg_x11_gl_start(fl_arr_long row, bool whole);
int32_t nemi_system_fdg_x11_gl_show(fl_arr_long row);
int32_t nemi_system_fdg_x11_gl_stop(fl_arr_long row);
int32_t nemi_system_fdg_window_kind(int32_t i);
bool nemi_system_fdg_win32_open(fl_arr_long row, fl_arr_int wish, fl_str title, void *messages, bool scaled);
int32_t nemi_system_fdg_win32_events(fl_arr_long row);
int64_t nemi_system_fdg_win32_message(fl_arr_long row, int64_t own, int64_t kind, int64_t w, int64_t l, fl_fn_int_f32_f32_f32_f32_long_int__void tell, fl_fn_ptr_int_int_int__void shape);
bool nemi_system_fdg_win32_lock(fl_arr_long row, bool on);
bool nemi_system_fdg_win32_cursor(fl_arr_long row, fl_arr_u8 bgra, int32_t width, int32_t height, int32_t x, int32_t y);
bool nemi_system_fdg_win32_copy_text(fl_arr_long row, fl_str text);
bool nemi_system_fdg_win32_copy_png(fl_arr_long row, fl_arr_u8 file);
bool nemi_system_fdg_win32_browse(fl_str url);
int32_t nemi_system_fdg_win32_show(fl_arr_long row, int32_t mode, int32_t presence);
int32_t nemi_system_fdg_win32_close(fl_arr_long row);
int32_t nemi_system_fdg_win32_title(fl_arr_long row, fl_str text);
int32_t nemi_system_fdg_win32_wait(fl_arr_long row, int32_t milliseconds);
int32_t nemi_system_fdg_win32_gl_show(fl_arr_long row);
int32_t nemi_system_fdg_win32_measure(fl_arr_long row);
int32_t nemi_system_fdg_win32_fullscreen(fl_arr_long row, bool on);
int32_t nemi_system_fdg_win32_copied(fl_arr_long row, fl_fn_str__void told);
int32_t nemi_system_fdg_win32_complain(fl_str text);
int32_t nemi_system_fdg_win32_variable(fl_str name, fl_fn_str__void told);
int32_t nemi_system_fdg_win32_content(fl_fn_str__void told);
int32_t nemi_system_fdg_pads_find(fl_arr_long row, int64_t now, fl_fn_int_str__void found);
bool nemi_system_fdg_pads_read(fl_arr_long row, int32_t pad, fl_arr_bool buttons, fl_arr_f32 axes);
bool nemi_system_fdg_pads_motors(fl_arr_long row, int32_t pad, bool connected);
int32_t nemi_system_fdg_pads_shake(fl_arr_long row, int32_t pad, float low, float high);
int32_t nemi_system_fdg_xinput_poll(fl_arr_long row, int32_t known, int64_t now, fl_arr_bool buttons, fl_arr_f32 axes);
bool nemi_system_fdg_xinput_motors(fl_arr_long row);
int32_t nemi_system_fdg_xinput_shake(fl_arr_long row, int32_t pad, float low, float high);
int32_t nemi_system_fdg_memory(bool windows, fl_arr_long a1);
int32_t nemi_system_fdg_linux_release(fl_fn_str__void told);
int32_t nemi_system_fdg_windows_version(fl_fn_str__void told);
int32_t nemi_system_fdg_android_property(fl_str name, fl_fn_str__void told);
int32_t nemi_system_fdg_android_heat(fl_arr_long row);
bool nemi_system_fdg_speech_there(fl_str path);
bool nemi_system_fdg_speech_say(fl_arr_long running, fl_str text, fl_str language, bool interrupt);
int32_t nemi_system_fdg_speech_stop(fl_arr_long running);
bool nemi_system_fdg_sapi_there(fl_arr_long voice);
bool nemi_system_fdg_sapi_say(fl_arr_long voice, fl_str text, bool interrupt);
int32_t nemi_system_fdg_sapi_stop(fl_arr_long voice);
bool nemi_system_fdg_windows_reader(void);
int32_t nemi_system_fdg_media_close(fl_arr_long row);
int32_t nemi_system_fdg_media_reset(fl_arr_long row);
bool nemi_system_fdg_media_open_pictures(fl_arr_long row, bool hevc, int32_t width, int32_t height, void *first, int32_t first_size, void *second, int32_t second_size);
bool nemi_system_fdg_media_open_sound(fl_arr_long row, int32_t rate, int32_t channels, void *config, int32_t size);
bool nemi_system_fdg_media_put(fl_arr_long row, void *data, int32_t size, int64_t time, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
int32_t nemi_system_fdg_media_finish(fl_arr_long row, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
bool nemi_system_fdg_media_start_pictures(fl_arr_long row, int32_t width, int32_t height, int32_t frames, int32_t per, int32_t kilobits, int32_t keys);
int32_t nemi_system_fdg_media_start_sound(fl_arr_long row, int32_t rate, int32_t channels);
bool nemi_system_fdg_media_put_picture(fl_arr_long row, void *light, void *color, int32_t stride, int32_t color_stride, int32_t width, int32_t height, int64_t time, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
int32_t nemi_system_fdg_media_put_sound(fl_arr_long row, void *data, int32_t count, int64_t time, bool end, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
bool nemi_system_fdg_media_results(fl_arr_long row, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
bool nemi_system_fdg_media_end(fl_arr_long row, bool asked, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
void nemi_system_fdg_camera2_list(fl_fn_str_int__void found, fl_fn_int_int_int__void mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_system_fdg_keep() to keep it until nemi_system_fdg_thread_end() */
fl_str nemi_system_fdg_camera2_start(fl_arr_long row, fl_str id, int32_t fps, fl_fn_int_int_int__void mode, fl_fn_int__int choose, void *pictures, void *device, void *session);
void nemi_system_fdg_camera2_stop(fl_arr_long row);
void nemi_system_fdg_camera2_picture(void *reader, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
int64_t nemi_system_fdg_java_machine(void);
bool nemi_system_fdg_java_tls_client(fl_arr_long row, int64_t vm, fl_str host, fl_str roots, bool verify, fl_arr_str protocols, fl_fn_str__void told);
void nemi_system_fdg_java_tls_close(fl_arr_long row, int64_t vm);
void nemi_system_fdg_java_tls_step(fl_arr_long row, int64_t vm, void *data, int32_t size, void *plain, int32_t plain_size, fl_fn_ptr_int__void send, fl_fn_ptr_int__void take, fl_fn_str__void told, fl_fn_str__void chosen);
int64_t nemi_system_fdg_activity_call(int64_t vm, int64_t game, fl_arr_long known, fl_str name, fl_str kind, fl_arr_str texts, fl_arr_long numbers, fl_fn_str__void told);
bool nemi_system_fdg_activity_copy(int64_t vm, int64_t game, void *data, int32_t size);
void nemi_system_fdg_java_text(int64_t vm, void *text, fl_fn_str__void told);
void nemi_system_fdg_java_leave(int64_t vm);
bool nemi_system_fdg_android_event(fl_arr_long row, fl_arr_f32 pad_rows, void *event, int64_t vm, float scale, fl_fn_int__bool known, fl_fn_int_f32_f32_f32_f32_long_int__void tell);
void nemi_system_fdg_android_wishes(fl_fn_str__void give);
void nemi_system_fdg_android_fast_cores(void);
void nemi_system_fdg_android_say(int32_t kind, fl_str line);
int32_t nemi_system_fdg_android_density(int64_t assets);
float nemi_system_fdg_android_fit(int64_t window, bool weak, float factor, fl_arr_int size);
bool nemi_system_fdg_android_fit_asked(void);
void nemi_system_fdg_android_window_size(int64_t window, fl_arr_int size);
bool nemi_system_fdg_gles_begin(fl_arr_long row, fl_fn_str__void gpu);
bool nemi_system_fdg_gles_open(fl_arr_long row, int64_t window);
void nemi_system_fdg_gles_size(fl_arr_long row, fl_arr_int size);
void nemi_system_fdg_gles_show(fl_arr_long row);
void nemi_system_fdg_gles_close(fl_arr_long row);
void nemi_system_fdg_gles_end(fl_arr_long row);
bool nemi_system_fdg_apk_open(fl_arr_long row, int64_t assets, fl_str path);
bool nemi_system_fdg_apk_read(fl_arr_long row, int64_t from, void *to, int64_t bytes);
void nemi_system_fdg_apk_close(fl_arr_long row);
bool nemi_system_fdg_apk_whole(int64_t assets, fl_str path, fl_fn_ptr_long__void take);
int32_t nemi_system_fdg_android_catch_prints(void);
bool nemi_system_fdg_android_next_prints(int32_t from, fl_arr_u8 kept, fl_arr_int held);
int32_t nemi_system_fdg_android_drain(int64_t queue, fl_fn_int__bool known);
bool nemi_system_fdg_android_frame(fl_arr_f64 row, fl_arr_f32 wall, fl_arr_f32 cpu, double start, double ms, double window, int64_t most, fl_str backend);
int32_t nemi_system_fdg_apple_close(fl_arr_long row);
int32_t nemi_system_fdg_apple_reset(fl_arr_long row);
bool nemi_system_fdg_apple_open_pictures(fl_arr_long row, bool hevc, bool full, void *sets, fl_arr_long sizes, int32_t prefix);
bool nemi_system_fdg_apple_put(fl_arr_long row, void *data, int32_t size, bool alone, int64_t time, int64_t duration, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
int32_t nemi_system_fdg_apple_finish(fl_arr_long row, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
bool nemi_system_fdg_apple_start_pictures(fl_arr_long row, int32_t width, int32_t height, int32_t frames, int32_t per, int32_t kilobits, int32_t keys);
bool nemi_system_fdg_apple_put_picture(fl_arr_long row, void *light, void *color, int32_t stride, int32_t color_stride, int64_t time);
int32_t nemi_system_fdg_apple_waiting(fl_arr_long row);
int32_t nemi_system_fdg_apple_end(fl_arr_long row);
bool nemi_system_fdg_apple_results(fl_arr_long row, fl_fn_ptr_ptr_ptr_int_int_int_int_int_int_long__void take);
bool nemi_system_fdg_apple_open_sound(fl_arr_long row, void *cookie, int32_t size, int32_t rate, int32_t channels, int32_t other_channels);
bool nemi_system_fdg_apple_put_sound(fl_arr_long row, void *data, int32_t size, fl_fn_ptr_int__void take);
int32_t nemi_system_fdg_apple_start_sound(fl_arr_long row, int32_t rate, int32_t channels);
int32_t nemi_system_fdg_apple_encode_sound(fl_arr_long row, void *data, int32_t count, bool end, fl_fn_ptr_int_long_long__void take);
bool nemi_system_fdg_apple_tls_client(fl_arr_long row, fl_str host, fl_str roots, bool verify, fl_arr_str protocols, fl_fn_str__void told);
void nemi_system_fdg_apple_tls_step(fl_arr_long row, void *data, int32_t size, void *plain, int32_t plain_size, void *room, fl_fn_int__void take, fl_fn_str__void told, fl_fn_str__void chosen);
void nemi_system_fdg_apple_tls_close(fl_arr_long row);
void nemi_system_fdg_apple_cameras(bool computer, fl_fn_str_str_int__void found, fl_fn_int_int_int__void mode);
/* the result lives until the call after next on this thread: copy it, or call nemi_system_fdg_keep() to keep it until nemi_system_fdg_thread_end() */
fl_str nemi_system_fdg_apple_camera_start(fl_arr_long row, bool computer, fl_str id, int32_t width, int32_t height, int32_t fps, void *viewer);
void nemi_system_fdg_apple_camera_stop(fl_arr_long row);
void nemi_system_fdg_apple_camera_picture(fl_arr_long row, void *sample, fl_fn_ptr_ptr_int_int_int_int_int_long__void take);
/* the result lives until the call after next on this thread: copy it, or call nemi_system_fdg_keep() to keep it until nemi_system_fdg_thread_end() */
fl_str nemi_system_fdg_arcore_find(fl_arr_long row, int64_t vm, int64_t game);
/* the result lives until the call after next on this thread: copy it, or call nemi_system_fdg_keep() to keep it until nemi_system_fdg_thread_end() */
fl_str nemi_system_fdg_arcore_start(fl_arr_long row, fl_arr_long planes, fl_arr_long anchors, int64_t vm, int64_t game, bool horizontal, bool vertical, bool light, bool depth);
void nemi_system_fdg_arcore_stop(fl_arr_long row, fl_arr_long planes, fl_arr_long anchors);
void nemi_system_fdg_arcore_display(fl_arr_long row, int32_t turn, int32_t width, int32_t height);
int32_t nemi_system_fdg_arcore_update(fl_arr_long row);
void nemi_system_fdg_arcore_read(fl_arr_long row, fl_arr_long planes, fl_arr_long anchors, int32_t n, fl_arr_f32 numbers, fl_fn_int__void camera, fl_fn_long_int_int_int_long__void plane, fl_fn_int_int__void anchor, fl_fn_f32_f32_f32_f32__void light);
int64_t nemi_system_fdg_arcore_add(fl_arr_long row, fl_arr_long planes, int64_t plane, fl_arr_f32 pose);
void nemi_system_fdg_arcore_drop(fl_arr_long row, int64_t anchor);
void nemi_system_fdg_arcore_picture(fl_arr_long row, fl_arr_f32 six, fl_fn_ptr_ptr_ptr_int_int_int_int_int__void take);
void nemi_system_fdg_arcore_depth(fl_arr_long row, fl_arr_f32 six, fl_fn_ptr_int_int_int__void take);
int32_t nemi_system_fdg_java_http(int64_t vm, fl_str address, fl_str method, fl_arr_str headers, void *body, int32_t size, int32_t connect, int32_t read, bool follow, bool alone, fl_fn_int__bool began, fl_fn_str_str__void header, fl_fn_ptr_int__bool took, fl_fn_str__void why);
int32_t nemi_system_fdg_windows_http(fl_str address, fl_str method, fl_arr_str headers, void *body, int32_t size, int32_t connect, int32_t read, bool follow, bool alone, fl_fn_int__bool began, fl_fn_str_str__void header, fl_fn_ptr_int__bool took, fl_fn_str__void why);
int64_t nemi_system_fdg_curl_open(void);
int32_t nemi_system_fdg_curl_http(int64_t curl, fl_str address, fl_str method, fl_arr_str headers, void *body, int32_t size, int32_t connect, int32_t read, bool follow, bool alone, void *line, void *part, void *of, fl_fn_str__void why);
void nemi_system_fdg_http_headers(fl_str block, fl_fn_str_str__void take);

#ifdef __cplusplus
}
#endif
#endif
