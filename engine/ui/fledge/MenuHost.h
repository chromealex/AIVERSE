/* What menus.fdg calls in the engine: its `extern fn` lines. The library can be a DLL of its own (NEMI_FLEDGE_DLL), which cannot see
 * functions of the program, so the program gives it this table. */
#ifndef NEMI_UI_FLEDGE_MENU_HOST_H
#define NEMI_UI_FLEDGE_MENU_HOST_H
#include <stdbool.h>
#include <stdint.h>

/* X(result, name, parameters, arguments); V: without a result */
#define NEMI_MENU_HOST(X, V) \
    X(int64_t, load, (const char *name), (name)) \
    V(show, (int64_t id, bool visible), (id, visible)) \
    V(front, (int64_t id), (id)) \
    V(close, (int64_t id), (id)) \
    X(const char *, part, (int64_t id), (id)) \
    V(value, (const char *key, const char *json), (key, json)) \
    V(profile, (const char *json, bool save), (json, save)) \
    X(const char *, changed, (void), ()) \
    V(params, (const char *name, const char *json, bool asked), (name, json, asked)) \
    X(bool, hook, (const char *name, const char *what), (name, what)) \
    X(bool, call, (const char *name), (name)) \
    V(choice, (const char *name, const char *which), (name, which)) \
    V(event, (const char *name, const char *json), (name, json)) \
    V(current, (const char *name), (name)) \
    V(answer, (const char *json), (json)) \
    V(done, (int32_t done, const char *json), (done, json)) \
    X(const char *, data, (const char *what), (what)) \
    X(const char *, text, (const char *key, const char *name, double n), (key, name, n)) \
    X(bool, has_text, (const char *key), (key)) \
    X(bool, is, (const char *what), (what)) \
    V(engine_menu, (bool on), (on)) \
    X(double, now, (void), ()) \
    V(service, (const char *what, const char *id, int32_t done), (what, id, done)) \
    V(log, (const char *text), (text))

#define NEMI_X(result, name, parameters, arguments) result (*name) parameters;
#define NEMI_V(name, parameters, arguments) void (*name) parameters;
typedef struct nemi_menu_host {
    NEMI_MENU_HOST(NEMI_X, NEMI_V)
} nemi_menu_host;
#undef NEMI_X
#undef NEMI_V

#ifdef __cplusplus
extern "C"
#endif
/* Before the first menus open. The table has to stay. */
void nemi_menus_bind(const nemi_menu_host *host);
#endif
