/* try_scene.h: the C interface of the Fledge library try_scene, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless try_scene_keep() keeps it until try_scene_thread_end(). */
#ifndef FLEDGE_TRY_SCENE_H
#define FLEDGE_TRY_SCENE_H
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
typedef uint8_t InboxDo;
enum { InboxDo_FACTS = 0, InboxDo_SUBMIT = 1, InboxDo_PEEK = 2, InboxDo_TAKE = 3, InboxDo_TAKE_BEST = 4, InboxDo_FAILED = 5, InboxDo_CLEAR = 6, InboxDo_FORGET_COUNTS = 7 };
typedef struct Vec { float x; float y; float z; } Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Vec) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Vec) == 4);
FL_STATIC_ASSERT(offsetof(Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(Vec, y) == 4);
FL_STATIC_ASSERT(offsetof(Vec, z) == 8);
typedef struct Hit { float fraction; float depth; Vec normal; bool is_there; } Hit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Hit) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(Hit) == 4);
FL_STATIC_ASSERT(offsetof(Hit, fraction) == 0);
FL_STATIC_ASSERT(offsetof(Hit, depth) == 4);
FL_STATIC_ASSERT(offsetof(Hit, normal) == 8);
FL_STATIC_ASSERT(offsetof(Hit, is_there) == 20);
typedef struct Struck { Hit hit; int32_t who; int32_t invalid; } Struck; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Struck) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(Struck) == 4);
FL_STATIC_ASSERT(offsetof(Struck, hit) == 0);
FL_STATIC_ASSERT(offsetof(Struck, who) == 24);
FL_STATIC_ASSERT(offsetof(Struck, invalid) == 28);
typedef struct Way { Vec from; Vec to; float radius; } Way; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Way) == 4);
FL_STATIC_ASSERT(offsetof(Way, from) == 0);
FL_STATIC_ASSERT(offsetof(Way, to) == 12);
FL_STATIC_ASSERT(offsetof(Way, radius) == 24);
typedef struct Ground { float free; Vec up; bool is_there; } Ground; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Ground) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Ground) == 4);
FL_STATIC_ASSERT(offsetof(Ground, free) == 0);
FL_STATIC_ASSERT(offsetof(Ground, up) == 4);
FL_STATIC_ASSERT(offsetof(Ground, is_there) == 16);
typedef struct Push { Vec sum; int32_t consulted; int32_t accepted; int32_t outside; int32_t invalid; } Push; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Push) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Push) == 4);
FL_STATIC_ASSERT(offsetof(Push, sum) == 0);
FL_STATIC_ASSERT(offsetof(Push, consulted) == 12);
FL_STATIC_ASSERT(offsetof(Push, accepted) == 16);
FL_STATIC_ASSERT(offsetof(Push, outside) == 20);
FL_STATIC_ASSERT(offsetof(Push, invalid) == 24);
typedef struct Pushed { Vec v; bool is_there; } Pushed; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Pushed) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Pushed) == 4);
FL_STATIC_ASSERT(offsetof(Pushed, v) == 0);
FL_STATIC_ASSERT(offsetof(Pushed, is_there) == 12);
#ifndef FL_TYPE_fl_fn_InboxDo_long_long_ptr_ptr__long
#define FL_TYPE_fl_fn_InboxDo_long_long_ptr_ptr__long
typedef struct { int64_t (*fn)(void *ctx, InboxDo, int64_t, int64_t, void *, void *); void *ctx; } fl_fn_InboxDo_long_long_ptr_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_InboxDo_long_long_ptr_ptr__long) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__Hit
#define FL_TYPE_fl_fn_int__Hit
typedef struct { Hit (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__Hit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__Hit) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Vec__f32
#define FL_TYPE_fl_fn_Vec__f32
typedef struct { float (*fn)(void *ctx, Vec); void *ctx; } fl_fn_Vec__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Vec__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_Vec__Ground
#define FL_TYPE_fl_fn_Vec__Ground
typedef struct { Ground (*fn)(void *ctx, Vec); void *ctx; } fl_fn_Vec__Ground;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_Vec__Ground) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__Pushed
#define FL_TYPE_fl_fn_int__Pushed
typedef struct { Pushed (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__Pushed;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__Pushed) == FL_ALIGNOF(void *));
#endif

/* the library: try_scene_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_TRY_SCENE_ABI_VERSION 1u
uint32_t try_scene_abi_version(void); /* compare before calling the library */
void try_scene_init(void);
void try_scene_keep(void); /* what calls on this thread made so far stays until try_scene_thread_end */
void try_scene_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *try_scene_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t try_scene_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void try_scene_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *try_scene_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *try_scene_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t try_scene_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call try_scene_keep() to keep it until try_scene_thread_end() */
fl_fn_InboxDo_long_long_ptr_ptr__long nemi_fdg_fx_inbox(int32_t most);
Struck nemi_fdg_fx_first_hit(int32_t count, Way w, fl_fn_int__Hit ask);
bool nemi_fdg_fx_is_reach(float near);
Hit nemi_fdg_fx_hit_distances(Way w, float near, fl_fn_Vec__f32 at);
bool nemi_fdg_fx_is_step(float metres);
Hit nemi_fdg_fx_hit_ground(Way w, float metres, fl_fn_Vec__Ground at);
bool nemi_fdg_fx_is_field(int64_t id, float weight);
Push nemi_fdg_fx_push_at(Vec place, fl_arr_f32 weights, fl_fn_int__Pushed ask);

#ifdef __cplusplus
}
#endif
#endif
