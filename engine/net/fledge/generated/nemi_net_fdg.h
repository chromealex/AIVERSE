/* nemi_net_fdg.h: the C interface of the Fledge library nemi_net_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_net_fdg_keep() keeps it until nemi_net_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_NET_FDG_H
#define FLEDGE_NEMI_NET_FDG_H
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

/* the library: nemi_net_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_NET_FDG_ABI_VERSION 1u
uint32_t nemi_net_fdg_abi_version(void); /* compare before calling the library */
void nemi_net_fdg_init(void);
void nemi_net_fdg_keep(void); /* what calls on this thread made so far stays until nemi_net_fdg_thread_end */
void nemi_net_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_net_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_net_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_net_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */

int64_t nemi_net_fdg_udp_open(int32_t port, int32_t family, bool loopback, bool broadcast);
bool nemi_net_fdg_udp_send(int64_t socket, bool v6, fl_arr_u8 to, void *data, int32_t size);
bool nemi_net_fdg_udp_broadcast(int64_t socket, bool v6, fl_arr_u8 to, void *data, int32_t size);
int32_t nemi_net_fdg_udp_recv(int64_t socket, fl_arr_u8 from, void *data, int32_t size);
int64_t nemi_net_fdg_tcp_connect(fl_arr_u8 to);
int32_t nemi_net_fdg_tcp_state(int64_t socket);
int32_t nemi_net_fdg_tcp_send(int64_t socket, void *data, int32_t size);
int32_t nemi_net_fdg_tcp_recv(int64_t socket, void *data, int32_t size);
int64_t nemi_net_fdg_tcp_listen(int32_t port, bool loopback);
int64_t nemi_net_fdg_tcp_accept(int64_t listener, fl_arr_u8 from);
void nemi_net_fdg_close(int64_t socket);
int32_t nemi_net_fdg_port(int64_t socket);
bool nemi_net_fdg_is_v6(int64_t socket);
int32_t nemi_net_fdg_family(fl_arr_u8 address);
int32_t nemi_net_fdg_size(fl_arr_u8 address);
int32_t nemi_net_fdg_text(fl_arr_u8 address, fl_arr_u8 a1);
int32_t nemi_net_fdg_resolve(fl_str host, int32_t port, bool prefer_v4, fl_arr_u8 a3);
bool nemi_net_fdg_ssl_available(void);
bool nemi_net_fdg_ssl_client(fl_arr_long row, fl_str host, bool verify, fl_str roots, fl_arr_str protocols, fl_fn_str__void told);
bool nemi_net_fdg_ssl_server(fl_arr_long row, fl_str certificate, fl_str key, fl_arr_str protocols, fl_arr_u8 kept, fl_fn_str__void told);
void nemi_net_fdg_ssl_close(fl_arr_long row);
void nemi_net_fdg_ssl_put(fl_arr_long row, void *data, int32_t size);
int32_t nemi_net_fdg_ssl_take(fl_arr_long row, void *room, int32_t size);
int32_t nemi_net_fdg_ssl_shake(fl_arr_long row, fl_fn_str__void told, fl_fn_str__void chosen);
int32_t nemi_net_fdg_ssl_write(fl_arr_long row, void *data, int64_t size, fl_fn_str__void told);
int32_t nemi_net_fdg_ssl_read(fl_arr_long row, void *room, int32_t size, fl_fn_str__void told);
bool nemi_net_fdg_schannel_client(fl_arr_long row, bool verify, fl_str roots, fl_fn_str__void told);
void nemi_net_fdg_schannel_close(fl_arr_long row);
int32_t nemi_net_fdg_schannel_shake(fl_arr_long row, fl_str host, fl_arr_str protocols, void *data, int32_t size, fl_fn_ptr_int__void send, fl_fn_str__void told, fl_fn_str__void chosen);
int32_t nemi_net_fdg_schannel_write(fl_arr_long row, void *data, int32_t size, fl_fn_ptr_int__void send, fl_fn_str__void told);
int32_t nemi_net_fdg_schannel_read(fl_arr_long row, fl_str host, void *data, int32_t size, fl_fn_ptr_int__void take, fl_fn_ptr_int__void send, fl_fn_str__void told, fl_fn_str__void chosen);

#ifdef __cplusplus
}
#endif
#endif
