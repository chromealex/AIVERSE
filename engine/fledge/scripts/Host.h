/* What scripts of games in Fledge call in the engine: the `extern fn` lines of view.fdg, ui.fdg, game.fdg, state.fdg,
 * native.fdg and sound.fdg.
 * The scripts can be a DLL of their own (NEMI_FLEDGE_DLL), which cannot see functions of the program, so the program
 * gives them this table (Host.c has the functions with the names that Fledge looks for). */
#ifndef NEMI_FLEDGE_SCRIPTS_HOST_H
#define NEMI_FLEDGE_SCRIPTS_HOST_H
#include <stdbool.h>
#include <stdint.h>

/* X(result, name, parameters, arguments); V: without a result */
#define NEMI_SCRIPT_HOST(X, V) \
    V(view_listen, (const char *event), (event)) \
    X(double, view_number, (const char *key), (key)) \
    X(int64_t, view_entity, (const char *key), (key)) \
    X(const char *, view_text, (const char *key), (key)) \
    X(int32_t, view_player, (void), ()) \
    X(const char *, view_screen, (void), ()) \
    V(view_notice, (const char *text, double seconds, const char *style), (text, seconds, style)) \
    V(view_effect, (const char *name, double x, double z, double y), (name, x, z, y)) \
    V(view_sound, (const char *name, double x, double z), (name, x, z)) \
    X(bool, view_camera, (double *out), (out)) \
    V(view_set_camera, (double x, double z, double zoom, double pitch, double yaw), (x, z, zoom, pitch, yaw)) \
    X(int32_t, view_selection_count, (void), ()) \
    V(view_selection, (int64_t *out, int32_t n), (out, n)) \
    V(view_select, (const int64_t *units, int32_t n), (units, n)) \
    V(view_log, (const char *text), (text)) \
    X(bool, view_position, (int64_t unit, double *out), (unit, out)) \
    X(bool, view_to_screen, (double x, double z, double y, double *out), (x, z, y, out)) \
    V(view_draw, (const double *points, const uint32_t *colors, int32_t n, int32_t layer), (points, colors, n, layer)) \
    X(bool, view_send, (const char *command, const double *args, int32_t n, const int64_t *units, int32_t many), \
      (command, args, n, units, many)) \
    X(const char *, view_translate, (const char *key), (key)) \
    X(const char *, view_menu, (const char *action, const char *args), (action, args)) \
    X(const char *, view_data, (const char *name), (name)) \
    X(int64_t, state_version, (void), ()) \
    X(int32_t, state_size, (void), ()) \
    V(state_bytes, (uint8_t *out, int32_t n), (out, n)) \
    X(double, state_real, (int64_t bits), (bits)) \
    V(ui_open, (const char *name, const char *params), (name, params)) \
    V(ui_close, (const char *name), (name)) \
    V(ui_text, (const char *key, const char *value), (key, value)) \
    V(ui_number, (const char *key, double value), (key, value)) \
    V(ui_flag, (const char *key, bool value), (key, value)) \
    V(ui_data, (const char *key, const char *json), (key, json)) \
    X(double, ui_arg_number, (int32_t at), (at)) \
    X(const char *, ui_arg_text, (int32_t at), (at)) \
    X(int32_t, game_find_units, (int32_t owner, const char *kind), (owner, kind)) \
    V(game_found, (int64_t *out, int32_t n), (out, n)) \
    X(bool, game_unit, (int64_t id, double *out), (id, out)) \
    X(const char *, game_unit_kind, (int64_t id), (id)) \
    X(double, game_resource, (int32_t player, const char *name), (player, name)) \
    X(int32_t, game_tick, (void), ()) \
    X(bool, game_idle, (int64_t id), (id)) \
    X(bool, game_supply, (int32_t player, double *out), (player, out)) \
    X(int32_t, native_snapshot, (const char *module), (module)) \
    X(int32_t, native_field, (int32_t value, const char *key), (value, key)) \
    X(int32_t, native_item, (int32_t value, int32_t at), (value, at)) \
    X(int32_t, native_count, (int32_t value), (value)) \
    X(double, native_number, (int32_t value), (value)) \
    X(int64_t, native_whole, (int32_t value), (value)) \
    X(const char *, native_text, (int32_t value), (value)) \
    X(int32_t, sound_say, (const char *text, const char *voice, int32_t seed, double pitch, int64_t speaker, const char *label, bool interrupt), \
      (text, voice, seed, pitch, speaker, label, interrupt)) \
    V(sound_silence, (int64_t speaker, double fade), (speaker, fade)) \
    X(int32_t, sound_speaker, (int64_t speaker), (speaker)) \
    X(int32_t, sound_queued, (int64_t speaker), (speaker)) \
    X(bool, sound_speaking, (int32_t line, double *out), (line, out)) \
    X(const char *, sound_caption, (int32_t line, int32_t part), (line, part)) \
    X(bool, view_progression, (double *out), (out)) \
    V(view_progression_items, (double *out, int32_t n), (out, n)) \
    X(const char *, view_offer, (void), ()) \
    X(bool, view_choose, (int32_t card), (card)) \
    V(view_ground, (const double *points, const uint32_t *colors, int32_t n, int32_t layer), (points, colors, n, layer))

/* of documents.fdg */
#define NEMI_DOCUMENT_HOST(X, V) \
    X(int64_t, document_load, (const char *name), (name)) \
    V(document_show, (int64_t id, bool visible), (id, visible)) \
    V(document_close, (int64_t id), (id)) \
    X(const char *, document_screens, (int64_t id), (id))

#define NEMI_X(result, name, parameters, arguments) result (*name) parameters;
#define NEMI_V(name, parameters, arguments) void (*name) parameters;
typedef struct nemi_script_host {
    NEMI_SCRIPT_HOST(NEMI_X, NEMI_V)
} nemi_script_host;
typedef struct nemi_document_host {
    NEMI_DOCUMENT_HOST(NEMI_X, NEMI_V)
} nemi_document_host;
#undef NEMI_X
#undef NEMI_V

#ifdef __cplusplus
extern "C" {
#endif
/* Before the first script starts. The table has to stay. */
void nemi_scripts_bind(const nemi_script_host *host);
void nemi_documents_bind(const nemi_document_host *host);
#ifdef __cplusplus
}

/* The memory of a thread is freed as a whole: when the last of those who hold it lets go. */
extern "C" void nemi_scripts_thread_end(void);
namespace nemi {
inline thread_local int scriptHolders = 0;
inline void holdScripts() { ++scriptHolders; }
inline void letScriptsGo() { if (--scriptHolders == 0) nemi_scripts_thread_end(); }
}
#endif
#endif
