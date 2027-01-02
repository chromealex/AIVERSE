/* nemi_game_fdg.h: the C interface of the Fledge library nemi_game_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_game_fdg_keep() keeps it until nemi_game_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_GAME_FDG_H
#define FLEDGE_NEMI_GAME_FDG_H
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
typedef struct HeadlessFlags { uint64_t seed; uint64_t twinTicks; uint64_t ratioBits; double stuckSeconds; double deadEndSeconds; double idleSeconds; double frozenSeconds; uint32_t desyncAt; uint32_t maxSeconds; uint32_t saveAt; uint32_t restoreAt; uint32_t restoreTicks; int32_t desyncDetail; int32_t players; int32_t benchPaths; int32_t benchClear; int32_t benchNav; int32_t benchBody; int32_t benchGroup; int32_t benchFlow; int32_t planetHpa; int32_t workers; int32_t difficulty; bool desyncState; bool verifyRestore; bool cowSnapshots; bool profile; bool quiet; bool dump; bool luaTwinParity; bool requireTwins; bool playtestFrames; bool playtestTwin; } HeadlessFlags; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(HeadlessFlags) == 136);
FL_STATIC_ASSERT(FL_ALIGNOF(HeadlessFlags) == 8);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, seed) == 0);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, twinTicks) == 8);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, ratioBits) == 16);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, stuckSeconds) == 24);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, deadEndSeconds) == 32);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, idleSeconds) == 40);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, frozenSeconds) == 48);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, desyncAt) == 56);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, maxSeconds) == 60);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, saveAt) == 64);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, restoreAt) == 68);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, restoreTicks) == 72);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, desyncDetail) == 76);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, players) == 80);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, benchPaths) == 84);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, benchClear) == 88);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, benchNav) == 92);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, benchBody) == 96);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, benchGroup) == 100);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, benchFlow) == 104);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, planetHpa) == 108);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, workers) == 112);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, difficulty) == 116);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, desyncState) == 120);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, verifyRestore) == 121);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, cowSnapshots) == 122);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, profile) == 123);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, quiet) == 124);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, dump) == 125);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, luaTwinParity) == 126);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, requireTwins) == 127);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, playtestFrames) == 128);
FL_STATIC_ASSERT(offsetof(HeadlessFlags, playtestTwin) == 129);
typedef struct GroupFrame { int64_t paths; int64_t fields; int64_t bytes; bool ok; } GroupFrame; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroupFrame) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(GroupFrame) == 8);
FL_STATIC_ASSERT(offsetof(GroupFrame, paths) == 0);
FL_STATIC_ASSERT(offsetof(GroupFrame, fields) == 8);
FL_STATIC_ASSERT(offsetof(GroupFrame, bytes) == 16);
FL_STATIC_ASSERT(offsetof(GroupFrame, ok) == 24);
typedef struct ReplayMark { int64_t tick; int64_t value; } ReplayMark; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(ReplayMark) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(ReplayMark) == 8);
FL_STATIC_ASSERT(offsetof(ReplayMark, tick) == 0);
FL_STATIC_ASSERT(offsetof(ReplayMark, value) == 8);
typedef struct OutcomeRow { int32_t slot; int32_t team; int32_t alive; int64_t units; int64_t structures; int64_t score; } OutcomeRow; /* fields: in the order of the Fledge struct (@c) */
FL_STATIC_ASSERT(sizeof(OutcomeRow) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(OutcomeRow) == 8);
FL_STATIC_ASSERT(offsetof(OutcomeRow, slot) == 0);
FL_STATIC_ASSERT(offsetof(OutcomeRow, team) == 4);
FL_STATIC_ASSERT(offsetof(OutcomeRow, alive) == 8);
FL_STATIC_ASSERT(offsetof(OutcomeRow, units) == 16);
FL_STATIC_ASSERT(offsetof(OutcomeRow, structures) == 24);
FL_STATIC_ASSERT(offsetof(OutcomeRow, score) == 32);
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_long_ptr_long__long
#define FL_TYPE_fl_fn_int_long_ptr_long__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, int64_t, void *, int64_t); void *ctx; } fl_fn_int_long_ptr_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_long_ptr_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_ptr_long__long
#define FL_TYPE_fl_fn_int_ptr_long__long
typedef struct { int64_t (*fn)(void *ctx, int32_t, void *, int64_t); void *ctx; } fl_fn_int_ptr_long__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_ptr_long__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_HeadlessFlags
#define FL_TYPE_fl_arr_HeadlessFlags
typedef struct { HeadlessFlags *ptr; int64_t len; } fl_arr_HeadlessFlags;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_HeadlessFlags) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_void__GroupFrame
#define FL_TYPE_fl_fn_void__GroupFrame
typedef struct { GroupFrame (*fn)(void *ctx); void *ctx; } fl_fn_void__GroupFrame;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__GroupFrame) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__arr_long
#define FL_TYPE_fl_fn_bool__arr_long
typedef struct { fl_arr_long (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__arr_long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__bool
#define FL_TYPE_fl_fn_void__bool
typedef struct { bool (*fn)(void *ctx); void *ctx; } fl_fn_void__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__u64
#define FL_TYPE_fl_fn_void__u64
typedef struct { uint64_t (*fn)(void *ctx); void *ctx; } fl_fn_void__u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__u64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__bool
#define FL_TYPE_fl_fn_str__bool
typedef struct { bool (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__ReplayMark
#define FL_TYPE_fl_fn_void__ReplayMark
typedef struct { ReplayMark (*fn)(void *ctx); void *ctx; } fl_fn_void__ReplayMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__ReplayMark) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__bool
#define FL_TYPE_fl_fn_bool__bool
typedef struct { bool (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__str
#define FL_TYPE_fl_fn_int__str
typedef struct { fl_str (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__long
#define FL_TYPE_fl_fn_bool__long
typedef struct { int64_t (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__ReplayMark
#define FL_TYPE_fl_fn_bool__ReplayMark
typedef struct { ReplayMark (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__ReplayMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__ReplayMark) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_ReplayMark
#define FL_TYPE_fl_arr_ReplayMark
typedef struct { ReplayMark *ptr; int64_t len; } fl_arr_ReplayMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_ReplayMark) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__ReplayMark
#define FL_TYPE_fl_fn_int__ReplayMark
typedef struct { ReplayMark (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__ReplayMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__ReplayMark) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_long__ReplayMark
#define FL_TYPE_fl_fn_long__ReplayMark
typedef struct { ReplayMark (*fn)(void *ctx, int64_t); void *ctx; } fl_fn_long__ReplayMark;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_long__ReplayMark) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str_arr_long__str
#define FL_TYPE_fl_fn_str_arr_long__str
typedef struct { fl_str (*fn)(void *ctx, fl_str, fl_arr_long); void *ctx; } fl_fn_str_arr_long__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str_arr_long__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__long
#define FL_TYPE_fl_fn_str__long
typedef struct { int64_t (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__str
#define FL_TYPE_fl_fn_void__str
typedef struct { fl_str (*fn)(void *ctx); void *ctx; } fl_fn_void__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_void__int
#define FL_TYPE_fl_fn_void__int
typedef struct { int32_t (*fn)(void *ctx); void *ctx; } fl_fn_void__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool__u64
#define FL_TYPE_fl_fn_bool__u64
typedef struct { uint64_t (*fn)(void *ctx, bool); void *ctx; } fl_fn_bool__u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool__u64) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_void__long
#define FL_TYPE_fl_fn_void__long
typedef struct { int64_t (*fn)(void *ctx); void *ctx; } fl_fn_void__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_void__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_bool_bool__bool
#define FL_TYPE_fl_fn_bool_bool__bool
typedef struct { bool (*fn)(void *ctx, bool, bool); void *ctx; } fl_fn_bool_bool__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_bool_bool__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int_arr_u8__arr_u8
#define FL_TYPE_fl_fn_int_int_arr_u8__arr_u8
typedef struct { fl_arr_u8 (*fn)(void *ctx, int32_t, int32_t, fl_arr_u8); void *ctx; } fl_fn_int_int_arr_u8__arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int_arr_u8__arr_u8) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__str
#define FL_TYPE_fl_fn_str__str
typedef struct { fl_str (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__str) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_str__bool
#define FL_TYPE_fl_fn_int_str__bool
typedef struct { bool (*fn)(void *ctx, int32_t, fl_str); void *ctx; } fl_fn_int_str__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_str__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_OutcomeRow
#define FL_TYPE_fl_arr_OutcomeRow
typedef struct { OutcomeRow *ptr; int64_t len; } fl_arr_OutcomeRow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OutcomeRow) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u64
#define FL_TYPE_fl_arr_u64
typedef struct { uint64_t *ptr; int64_t len; } fl_arr_u64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int_arr_u64__str
#define FL_TYPE_fl_fn_int_arr_u64__str
typedef struct { fl_str (*fn)(void *ctx, int32_t, fl_arr_u64); void *ctx; } fl_fn_int_arr_u64__str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_arr_u64__str) == FL_ALIGNOF(void *));
#endif

/* the library: nemi_game_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_GAME_FDG_ABI_VERSION 1u
uint32_t nemi_game_fdg_abi_version(void); /* compare before calling the library */
void nemi_game_fdg_init(void);
void nemi_game_fdg_keep(void); /* what calls on this thread made so far stays until nemi_game_fdg_thread_end */
void nemi_game_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_game_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_game_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_game_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_game_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_game_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_game_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_host_rules(fl_str rules, fl_str map_);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_fn_int_long_ptr_long__long nemi_game_fdg_match(int32_t hooks, int32_t standard, int32_t modules, fl_fn_int_ptr_long__long host);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_options(fl_arr_str argv, fl_str project, fl_arr_HeadlessFlags flags);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_dispatch(fl_arr_str argv, fl_str project, bool posix, fl_arr_HeadlessFlags flags, fl_arr_long route);
int32_t nemi_game_fdg_group_clock(HeadlessFlags flags, fl_str kind, bool planet, int32_t w, int32_t h, int64_t rate, int64_t initial, bool histogram, fl_fn_void__GroupFrame step, fl_fn_bool__arr_long positions, fl_fn_void__bool profile, fl_fn_void__u64 checksum, fl_fn_str__bool emit);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_match_clock(HeadlessFlags flags, int64_t tick, int64_t rate, int64_t interval, bool finished, bool save, fl_fn_void__bool begin, fl_fn_void__bool capture, fl_fn_void__ReplayMark step, fl_fn_bool__bool sample, fl_fn_void__bool checkpoint, fl_fn_void__bool report, fl_fn_void__bool write, fl_fn_void__bool errors, fl_arr_long code);
bool nemi_game_fdg_restore_verify(int64_t at, int64_t initial, fl_arr_long expected, fl_fn_int__str load, fl_fn_bool__long bots, fl_fn_bool__ReplayMark sample, fl_fn_void__bool commands, fl_fn_void__bool errors, fl_fn_str__bool emit);
int32_t nemi_game_fdg_finish_match(fl_str timing, fl_str log, fl_str record, fl_str archive, fl_arr_ReplayMark times, int64_t rate, ReplayMark last, int32_t count, fl_fn_int__ReplayMark get_mark, fl_fn_str__bool emit);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_play_recording(int64_t start, ReplayMark last, int64_t commands, int32_t count, fl_fn_int__ReplayMark get_mark, fl_fn_long__ReplayMark advance, fl_arr_long code);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_actor_mode(bool record, bool generate);
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_actor_arena(HeadlessFlags flags, fl_str rules, fl_str map_, fl_str load, fl_str save, fl_fn_str_arr_long__str read_asset, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_actor_run(HeadlessFlags flags, int64_t rate, fl_str load, fl_str save, fl_fn_str__long restore, fl_fn_void__bool prepare, fl_fn_bool__long advance, fl_fn_void__bool rewind, fl_fn_void__str serialize, fl_fn_void__int winner, fl_fn_bool__u64 sum, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_twin_plan(fl_str project, fl_str override_, fl_str manifest);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_twin_ids(fl_str modules);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_twin_report(fl_str report, uint64_t seed, bool require_twins, fl_arr_long code);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_playtest_setup(int32_t level, fl_arr_long think, fl_arr_u8 typed);
int32_t nemi_game_fdg_playtest_clock(double seconds, int64_t tick, int64_t rate, int64_t interval, bool progress, bool twice, fl_fn_void__long step, fl_fn_bool__bool sample, fl_fn_bool_bool__bool finish, fl_fn_void__bool twin);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_playtest_difference(fl_str why);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_playtest_fields(uint64_t seed, uint64_t checksum, int64_t commands, int32_t status, int32_t result, fl_str winner);
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_playtest_prepare(fl_str dir, fl_str map_path, uint64_t seed, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_playtest_progress(fl_str dir, fl_str id, int64_t tick, int64_t rate);
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_playtest_output(fl_str json, fl_str id, fl_str project, fl_str map_file, fl_str relative, fl_str dir, uint64_t seed, int64_t seconds, fl_str archive, int32_t count, fl_fn_int__str label, fl_fn_int__str picture, fl_arr_long code, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_softlock_output(fl_arr_long words, fl_str map_text, fl_str dir, bool frames, fl_fn_int_int_arr_u8__arr_u8 png, fl_arr_long code, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_read_file(fl_str path, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
bool nemi_game_fdg_write_file(fl_str path, fl_str bytes);
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_save_match(fl_str path, fl_str bytes, int64_t seconds, uint64_t checksum, fl_arr_long slots, fl_fn_int__str state, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
int32_t nemi_game_fdg_load_match(fl_str path, bool quiet, fl_arr_long slots, fl_fn_str__str restore, fl_fn_void__long seconds, fl_fn_int_str__bool apply, fl_fn_str__bool emit, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* *out lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
int32_t nemi_game_fdg_generate_stage(fl_str project, fl_str source, fl_str record, fl_str preset, fl_str symmetry, fl_str params, int32_t players, uint64_t seed, fl_str *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
int32_t nemi_game_fdg_generate_report(fl_str compact, fl_str genOut, bool quiet, fl_fn_str__bool emit, bool *out); /* 0 and *out: done; 1: an error of `fail`, see nemi_game_fdg_error(); 101: a runtime error */
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_float_literal(fl_str text);
bool nemi_game_fdg_blob_has_key(fl_arr_u8 blob, fl_arr_u8 key);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_required_files(fl_arr_u8 text, int32_t first, fl_fn_int__int next_at);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_core_access(fl_str name);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_arr_str nemi_game_fdg_event_names(void);
bool nemi_game_fdg_outcome_write(int32_t result, int64_t tick, fl_arr_OutcomeRow rows, fl_arr_u8 a3);
int32_t nemi_game_fdg_fx_text(int64_t raw, fl_arr_u8 a1);
bool nemi_game_fdg_parse_base(fl_arr_u8 text, int32_t base, fl_arr_long a2);
uint64_t nemi_game_fdg_recording_sum(fl_str rules, fl_str map_file);
/* the result lives until the call after next on this thread: copy it, or call nemi_game_fdg_keep() to keep it until nemi_game_fdg_thread_end() */
fl_str nemi_game_fdg_desync_report(fl_str path, fl_str replay_path, fl_str build, ReplayMark mark, uint64_t data_hash, uint64_t seed, int32_t detail, int32_t count, fl_arr_u8 state, fl_fn_int_arr_u64__str entry, fl_arr_long code);

#ifdef __cplusplus
}
#endif
#endif
