/* nemi_web_fdg.h: the C interface of the Fledge library nemi_web_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_web_fdg_keep() keeps it until nemi_web_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_WEB_FDG_H
#define FLEDGE_NEMI_WEB_FDG_H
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
typedef uint8_t SocketNews;
enum { SocketNews_OPEN = 0, SocketNews_DATA = 1, SocketNews_CLOSED = 2 };
typedef uint8_t PageNews;
enum { PageNews_MOUSE_DOWN = 0, PageNews_MOUSE_UP = 1, PageNews_MOUSE_MOVE = 2, PageNews_WHEEL = 3, PageNews_KEY_DOWN = 4, PageNews_KEY_UP = 5, PageNews_CHAR = 6, PageNews_TOUCH_BEGIN = 7, PageNews_TOUCH_MOVE = 8, PageNews_TOUCH_END = 9, PageNews_TOUCH_CANCEL = 10, PageNews_RESIZED = 11 };
typedef uint8_t CameraTrouble;
enum { CameraTrouble_NONE = 0, CameraTrouble_REFUSED = 1, CameraTrouble_NO_CAMERA = 2, CameraTrouble_NOT_THERE = 3 };
typedef struct PageRoom { double width; double height; double scale; } PageRoom; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(PageRoom) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(PageRoom) == 8);
FL_STATIC_ASSERT(offsetof(PageRoom, width) == 0);
FL_STATIC_ASSERT(offsetof(PageRoom, height) == 8);
FL_STATIC_ASSERT(offsetof(PageRoom, scale) == 16);
typedef struct WebChunk { double time; double length; int32_t size; bool key; } WebChunk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WebChunk) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WebChunk) == 8);
FL_STATIC_ASSERT(offsetof(WebChunk, time) == 0);
FL_STATIC_ASSERT(offsetof(WebChunk, length) == 8);
FL_STATIC_ASSERT(offsetof(WebChunk, size) == 16);
FL_STATIC_ASSERT(offsetof(WebChunk, key) == 20);
typedef struct WebPicture { double time; double length; int32_t width; int32_t height; } WebPicture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(WebPicture) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(WebPicture) == 8);
FL_STATIC_ASSERT(offsetof(WebPicture, time) == 0);
FL_STATIC_ASSERT(offsetof(WebPicture, length) == 8);
FL_STATIC_ASSERT(offsetof(WebPicture, width) == 16);
FL_STATIC_ASSERT(offsetof(WebPicture, height) == 20);
typedef struct CameraState { int32_t width; int32_t height; CameraTrouble trouble; } CameraState; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CameraState) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(CameraState) == 4);
FL_STATIC_ASSERT(offsetof(CameraState, width) == 0);
FL_STATIC_ASSERT(offsetof(CameraState, height) == 4);
FL_STATIC_ASSERT(offsetof(CameraState, trouble) == 8);
#ifndef FL_TYPE_fl_fn_long_SocketNews__void
#define FL_TYPE_fl_fn_long_SocketNews__void
typedef struct { void (*fn)(void *ctx, int64_t, SocketNews); void *ctx; } fl_fn_long_SocketNews__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_SocketNews__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int__ptr
#define FL_TYPE_fl_fn_long_int__ptr
typedef struct { void * (*fn)(void *ctx, int64_t, int32_t); void *ctx; } fl_fn_long_int__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_f64__void
#define FL_TYPE_fl_fn_long_f64__void
typedef struct { void (*fn)(void *ctx, int64_t, double); void *ctx; } fl_fn_long_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_int_bool_str__void
#define FL_TYPE_fl_fn_long_int_bool_str__void
typedef struct { void (*fn)(void *ctx, int64_t, int32_t, bool, fl_str); void *ctx; } fl_fn_long_int_bool_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_int_bool_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_PageNews_f64_f64_f64_f64_long_int__void
#define FL_TYPE_fl_fn_PageNews_f64_f64_f64_f64_long_int__void
typedef struct { void (*fn)(void *ctx, PageNews, double, double, double, double, int64_t, int32_t); void *ctx; } fl_fn_PageNews_f64_f64_f64_f64_long_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_PageNews_f64_f64_f64_f64_long_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_PageNews_str_int_bool__void
#define FL_TYPE_fl_fn_PageNews_str_int_bool__void
typedef struct { void (*fn)(void *ctx, PageNews, fl_str, int32_t, bool); void *ctx; } fl_fn_PageNews_str_int_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_PageNews_str_int_bool__void) == FL_ALIGNOF(void *));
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
#ifndef FL_TYPE_fl_fn_f64__void
#define FL_TYPE_fl_fn_f64__void
typedef struct { void (*fn)(void *ctx, double); void *ctx; } fl_fn_f64__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f64__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_int__void
#define FL_TYPE_fl_fn_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, int32_t); void *ctx; } fl_fn_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__void
#define FL_TYPE_fl_fn_bool__void
typedef struct { void (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long_bool_str__void
#define FL_TYPE_fl_fn_long_bool_str__void
typedef struct { void (*fn)(void *ctx, int64_t, bool, fl_str); void *ctx; } fl_fn_long_bool_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long_bool_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_str_str__void
#define FL_TYPE_fl_fn_str_str_str__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, fl_str); void *ctx; } fl_fn_str_str_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u16
#define FL_TYPE_fl_arr_u16
typedef struct { uint16_t *ptr; int64_t len; } fl_arr_u16;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u16) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_str_str_int__void
#define FL_TYPE_fl_fn_str_str_int__void
typedef struct { void (*fn)(void *ctx, fl_str, fl_str, int32_t); void *ctx; } fl_fn_str_str_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_str_int__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool_bool__void
#define FL_TYPE_fl_fn_bool_bool__void
typedef struct { void (*fn)(void *ctx, bool, bool); void *ctx; } fl_fn_bool_bool__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool_bool__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_bool__ptr
#define FL_TYPE_fl_fn_int_bool__ptr
typedef struct { void * (*fn)(void *ctx, int32_t, bool); void *ctx; } fl_fn_int_bool__ptr;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_bool__ptr) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_int__void
#define FL_TYPE_fl_fn_int_int_int__void
typedef struct { void (*fn)(void *ctx, int32_t, int32_t, int32_t); void *ctx; } fl_fn_int_int_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_int__void) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_web_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_WEB_FDG_ABI_VERSION 1u
uint32_t nemi_web_fdg_abi_version(void); /* compare before calling the library */
void nemi_web_fdg_init(void);
void nemi_web_fdg_keep(void); /* what calls on this thread made so far stays until nemi_web_fdg_thread_end */
void nemi_web_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_web_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_web_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_web_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_web_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_web_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_web_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_web_fdg_keep() to keep it until nemi_web_fdg_thread_end() */
fl_str nemi_web_fdg_breathe(void);
void *nemi_web_fdg_socket_ears(fl_fn_long_SocketNews__void news, fl_fn_long_int__ptr room);
void *nemi_web_fdg_socket_open(void *ears, int64_t id, fl_str url, fl_str protocol);
void nemi_web_fdg_socket_send(void *socket, void *data, int32_t count);
void nemi_web_fdg_socket_close(void *socket, fl_str reason);
void *nemi_web_fdg_request_ears(fl_fn_long_int__ptr room, fl_fn_long_f64__void progress, fl_fn_long_int_bool_str__void done);
void *nemi_web_fdg_request(void *ears, int64_t id, fl_str url, fl_str method, fl_arr_str heads, void *body, int32_t size, double limit, int32_t time, bool strict, bool stay);
void nemi_web_fdg_request_drop(void *call);
void *nemi_web_fdg_page_open(fl_fn_PageNews_f64_f64_f64_f64_long_int__void event, fl_fn_PageNews_str_int_bool__void key, fl_fn_void__void toggle, fl_fn_int__void typed, fl_fn_void__void ended, fl_fn_f64__void keyboard, fl_fn_str_int__void pasted, fl_fn_bool__void fullscreen, fl_fn_void__void loaded, fl_fn_long_bool_str__void answer, fl_fn_str_str_str__void news);
void nemi_web_fdg_page_listen(void *home);
bool nemi_web_fdg_page_mobile(void);
void nemi_web_fdg_page_keyboard(void *home, bool show, double x, double y, double w, double h, bool touch);
void nemi_web_fdg_page_safe_area(void *home, fl_arr_f32 a1);
PageRoom nemi_web_fdg_page_room(bool high);
double nemi_web_fdg_page_scale(PageRoom room, double asked, bool mobile, bool weak, double limit);
void nemi_web_fdg_page_pixels(int32_t width, int32_t height);
void nemi_web_fdg_page_fullscreen(void *home, bool full, fl_str orientation);
void nemi_web_fdg_page_storage(void *home, fl_str folder);
void nemi_web_fdg_page_save(void *home);
void nemi_web_fdg_page_copy(void *home, fl_str words);
void nemi_web_fdg_page_open_address(fl_str url);
void nemi_web_fdg_page_title(fl_str words);
/* the result lives until the call after next on this thread: copy it, or call nemi_web_fdg_keep() to keep it until nemi_web_fdg_thread_end() */
fl_str nemi_web_fdg_page_graphics(void);
void nemi_web_fdg_page_pointer(void *pixels, int32_t w, int32_t h, int32_t x, int32_t y);
bool nemi_web_fdg_page_pointer_locked(void);
bool nemi_web_fdg_page_lock_pointer(void *home, bool lock);
void nemi_web_fdg_page_restart(void);
void nemi_web_fdg_page_fresh_canvas(void);
void nemi_web_fdg_page_trouble(void *home, bool show);
bool nemi_web_fdg_plugin_has(fl_str name);
void nemi_web_fdg_plugin_call(void *home, fl_str name, fl_str method, fl_str args, int64_t id);
void nemi_web_fdg_pads(fl_arr_f32 a0);
int32_t nemi_web_fdg_vibrating(void);
void nemi_web_fdg_motors(int32_t index, double low, double high);
void nemi_web_fdg_vibrate(fl_arr_u16 ms, fl_arr_u8 strength);
void nemi_web_fdg_still(void);
bool nemi_web_fdg_voice(void);
void nemi_web_fdg_say(fl_str words, fl_str language, bool now);
void nemi_web_fdg_hush(void);
void *nemi_web_fdg_codec_ears(void);
void *nemi_web_fdg_codec_ask(void *ears, bool sound);
int32_t nemi_web_fdg_codec_can(void *question);
void *nemi_web_fdg_encoder(void *ears, int32_t width, int32_t height, int32_t num, int32_t den, int32_t kbps, int32_t interval);
void *nemi_web_fdg_sound_encoder(void *ears, int32_t rate, int32_t channels);
void *nemi_web_fdg_decoder(void *ears, fl_str name, void *record, int32_t size, int32_t width, int32_t height);
bool nemi_web_fdg_encode(void *one, void *pixels, int32_t width, int32_t height, double time, double length);
bool nemi_web_fdg_encode_sound(void *one, void *samples, int32_t count);
bool nemi_web_fdg_decode(void *one, void *data, int32_t size, double time, double length, bool key);
void nemi_web_fdg_codec_flush(void *ears, void *one);
void nemi_web_fdg_codec_reset(void *one);
bool nemi_web_fdg_codec_broken(void *one);
int32_t nemi_web_fdg_codec_waiting(void *one, bool movie);
int32_t nemi_web_fdg_codec_config(void *one, void *to);
void nemi_web_fdg_codec_close(void *one, bool movie);
WebChunk nemi_web_fdg_chunk(void *one);
void nemi_web_fdg_chunk_take(void *one, void *to);
WebPicture nemi_web_fdg_picture(void *one);
void nemi_web_fdg_picture_take(void *one, void *to, int32_t width, int32_t height);
void *nemi_web_fdg_camera_ears(void);
void *nemi_web_fdg_camera_open(void *ears, int32_t width, int32_t height, int32_t fps, fl_str device);
CameraState nemi_web_fdg_camera_state(void *one);
bool nemi_web_fdg_camera_take(void *one, void *to, int32_t width, int32_t height);
void nemi_web_fdg_camera_close(void *one);
void nemi_web_fdg_camera_list(void *ears, fl_fn_str_str_int__void found);
void *nemi_web_fdg_xr_open(fl_fn_bool_bool__void supported, fl_fn_bool__void started, fl_fn_void__void ended, fl_fn_int_bool__ptr room, fl_fn_int_int_int__void frame);
void nemi_web_fdg_xr_start(void *home, bool ar);
void nemi_web_fdg_xr_stop(void *home);

#ifdef __cplusplus
}
#endif
#endif
