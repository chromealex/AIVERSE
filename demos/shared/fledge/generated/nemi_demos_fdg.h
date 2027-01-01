/* nemi_demos_fdg.h: the C interface of the Fledge library nemi_demos_fdg, made by `fledge build --release --lib`. Do not edit.
 * Rules (spec/export.md): call from any thread; a str, array or function value you get stays valid during the next
 * call on the same thread and is freed when the call after it starts, unless nemi_demos_fdg_keep() keeps it until nemi_demos_fdg_thread_end(). */
#ifndef FLEDGE_NEMI_DEMOS_FDG_H
#define FLEDGE_NEMI_DEMOS_FDG_H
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
#ifndef FLEDGE_vec4
#define FLEDGE_vec4
typedef struct vec4 { float x; float y; float z; float w; } vec4; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(vec4) == 4);
FL_STATIC_ASSERT(offsetof(vec4, x) == 0);
FL_STATIC_ASSERT(offsetof(vec4, y) == 4);
FL_STATIC_ASSERT(offsetof(vec4, z) == 8);
FL_STATIC_ASSERT(offsetof(vec4, w) == 12);
typedef struct DemosVault { float grille; float gate; float treasure; float key; float pull; float red; float hero_x; float hero_z; float heading; int32_t key_x; int32_t key_z; bool has_key; bool lever; bool finished; bool walking; } DemosVault; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosVault) == 48);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosVault) == 4);
FL_STATIC_ASSERT(offsetof(DemosVault, grille) == 0);
FL_STATIC_ASSERT(offsetof(DemosVault, gate) == 4);
FL_STATIC_ASSERT(offsetof(DemosVault, treasure) == 8);
FL_STATIC_ASSERT(offsetof(DemosVault, key) == 12);
FL_STATIC_ASSERT(offsetof(DemosVault, pull) == 16);
FL_STATIC_ASSERT(offsetof(DemosVault, red) == 20);
FL_STATIC_ASSERT(offsetof(DemosVault, hero_x) == 24);
FL_STATIC_ASSERT(offsetof(DemosVault, hero_z) == 28);
FL_STATIC_ASSERT(offsetof(DemosVault, heading) == 32);
FL_STATIC_ASSERT(offsetof(DemosVault, key_x) == 36);
FL_STATIC_ASSERT(offsetof(DemosVault, key_z) == 40);
FL_STATIC_ASSERT(offsetof(DemosVault, has_key) == 44);
FL_STATIC_ASSERT(offsetof(DemosVault, lever) == 45);
FL_STATIC_ASSERT(offsetof(DemosVault, finished) == 46);
FL_STATIC_ASSERT(offsetof(DemosVault, walking) == 47);
#ifndef FLEDGE_vec3
#define FLEDGE_vec3
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
#endif
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct DemosMelt { int32_t solid; int32_t liquid; int32_t hottest; } DemosMelt; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosMelt) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosMelt) == 4);
FL_STATIC_ASSERT(offsetof(DemosMelt, solid) == 0);
FL_STATIC_ASSERT(offsetof(DemosMelt, liquid) == 4);
FL_STATIC_ASSERT(offsetof(DemosMelt, hottest) == 8);
typedef struct DemosRings { float note; bool blow; } DemosRings; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosRings) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosRings) == 4);
FL_STATIC_ASSERT(offsetof(DemosRings, note) == 0);
FL_STATIC_ASSERT(offsetof(DemosRings, blow) == 4);
typedef struct DemosListener { float x; float z; float yaw; float stride; } DemosListener; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosListener) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosListener) == 4);
FL_STATIC_ASSERT(offsetof(DemosListener, x) == 0);
FL_STATIC_ASSERT(offsetof(DemosListener, z) == 4);
FL_STATIC_ASSERT(offsetof(DemosListener, yaw) == 8);
FL_STATIC_ASSERT(offsetof(DemosListener, stride) == 12);
typedef struct DemosBurst { float x; float y; float z; float age; float radius; } DemosBurst; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosBurst) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosBurst) == 4);
FL_STATIC_ASSERT(offsetof(DemosBurst, x) == 0);
FL_STATIC_ASSERT(offsetof(DemosBurst, y) == 4);
FL_STATIC_ASSERT(offsetof(DemosBurst, z) == 8);
FL_STATIC_ASSERT(offsetof(DemosBurst, age) == 12);
FL_STATIC_ASSERT(offsetof(DemosBurst, radius) == 16);
typedef struct DemosXrHit { float x; float y; float z; int32_t kind; } DemosXrHit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DemosXrHit) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(DemosXrHit) == 4);
FL_STATIC_ASSERT(offsetof(DemosXrHit, x) == 0);
FL_STATIC_ASSERT(offsetof(DemosXrHit, y) == 4);
FL_STATIC_ASSERT(offsetof(DemosXrHit, z) == 8);
FL_STATIC_ASSERT(offsetof(DemosXrHit, kind) == 12);
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_vec4
#define FL_TYPE_fl_arr_vec4
typedef struct { vec4 *ptr; int64_t len; } fl_arr_vec4;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_vec4) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f64
#define FL_TYPE_fl_arr_f64
typedef struct { double *ptr; int64_t len; } fl_arr_f64;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f64) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif

/* the library: nemi_demos_fdg_init is optional (the first call does it); see spec/export.md */
#define FLEDGE_NEMI_DEMOS_FDG_ABI_VERSION 1u
uint32_t nemi_demos_fdg_abi_version(void); /* compare before calling the library */
void nemi_demos_fdg_init(void);
void nemi_demos_fdg_keep(void); /* what calls on this thread made so far stays until nemi_demos_fdg_thread_end */
void nemi_demos_fdg_thread_end(void); /* frees all memory of this thread; call before it ends */
const char *nemi_demos_fdg_error(void); /* after a call on this thread: NULL, the text of `fail`, or the JSON of a runtime error */
int32_t nemi_demos_fdg_error_code(void); /* the variant of an error enum after `fail`, else -1 */
void nemi_demos_fdg_on_error(void (*handler)(void *ctx, const char *json), void *ctx); /* called on every runtime error */
typedef struct fl_memory fl_memory; /* memory for data that stays between calls (spec/export.md, Memory of its own) */
fl_memory *nemi_demos_fdg_memory_new(int64_t bytes); /* bytes: about how much it will hold, or 0; NULL without memory */
fl_memory *nemi_demos_fdg_memory_use(fl_memory *m); /* calls on this thread keep what they make in m, NULL: as usual; gives what was used before */
int32_t nemi_demos_fdg_memory_free(fl_memory *m); /* frees all that is in m, on any thread; 0 when m is in use */

/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_corners(int32_t shape, float x, float y, float z, float detail);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_indices(int32_t shape, float x, float y, float z, float detail);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_slabs(float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_ground(float radius, float height, float dirt, bool plain);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_ground_indices(void);
float nemi_demos_ground_height(float radius, float height, float x, float z);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_tufts(float radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_chronos(float time, float player, int32_t running, bool echo, float echo_at, int32_t echo_running, bool unlocked, float share);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_fold(double seconds, bool open, bool loaded, bool in_b, bool blocked, int32_t arrival, float to_x, float to_z);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_forensics(float time, float weight, int32_t testimony, int32_t alibis, int32_t asked_testimony, int32_t asked_alibis, int32_t speaker);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_glyph(float motion, bool open, bool refused, bool first_known, bool second_known, int32_t selected, int32_t glow);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_nexus(float t, bool linked, int32_t health, int32_t loss, int32_t other_health, int32_t other_loss, int32_t flash);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_oath(float time, bool ward, bool equipped, bool stopped, int32_t flight, int32_t burst);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_palimpsest(double seconds, bool intact, float top);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_parallax(bool ready, float half_x, float half_y, float half_z, float at_y, float depth, int32_t kilos);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_polaris(double seconds, float at, float pull, bool strong, bool left_north, bool right_north);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_resonance(double seconds, bool joined, bool slow, float low, bool low_sounds, float high, bool high_sounds);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_lab_umbra(float time, float lamp_x, float lamp_y, float lamp_z, fl_arr_f32 plate_at, fl_arr_f32 ground_at, float x, float z, bool held, bool right);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_softlock(float time, DemosVault now, fl_arr_int walls, fl_arr_int trapped, fl_arr_f32 trail);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_transmute(float time, float swapped, float pressed, float lent, float height, float peak, float left);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_melting(float t, int32_t tool, float at_x, float at_y, float at_z, bool lava, float steam);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_soft_ground(fl_arr_f32 stones, int32_t crossing, float x, float z, float carried);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_town(fl_arr_int owners, fl_arr_int up, int32_t tick, fl_arr_f32 people);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_workshop(fl_arr_f32 things, fl_arr_f32 bars, fl_arr_f32 ripples, float z, float half);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_bench_shape(int32_t what);
vec3 nemi_demos_bench_cell(float x, float y, float z, int32_t wide, int32_t deep);
vec4 nemi_demos_bench_hit(fl_arr_u8 matter, int32_t wide, int32_t high, int32_t deep, float x, float y, float z, float dx, float dy, float dz);
DemosMelt nemi_demos_bench_tally(fl_arr_u8 matter, fl_arr_int energies, fl_arr_int warmth, fl_arr_int middles, int32_t stone);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_str nemi_demos_house_bank(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_str nemi_demos_house_materials(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_house_doors(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_house_walls(fl_arr_f32 doors);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_house_places(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_house_blocks(fl_arr_f32 walls, fl_arr_f32 doors, int32_t material, float corner_x, float corner_z, float wide, float deep);
int32_t nemi_demos_house_door_at(fl_arr_f32 doors, float x, float y, float z, float dx, float dy, float dz);
void nemi_demos_house_walk(fl_arr_f32 who, float x, float z);
void nemi_demos_house_step(fl_arr_f32 who, float seconds, fl_arr_f32 walls, fl_arr_f32 doors, fl_arr_f32 places, fl_arr_f32 way);
void nemi_demos_house_swing(fl_arr_f32 doors, fl_arr_f32 beats, float seconds);
DemosRings nemi_demos_house_rings(fl_arr_f64 clock, double seconds);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_rooms(float time, int32_t material, fl_arr_f32 walls, fl_arr_f32 doors, DemosListener who, fl_arr_f32 sources, fl_arr_f32 ways, fl_arr_int points);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_composer(float t, float camera, fl_str names, fl_arr_f32 bodies, fl_arr_f32 shots, fl_arr_int counts, fl_str effect, DemosBurst first, DemosBurst second);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_plate_stand(float middle);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_plinths(float gap, float high);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_u8 nemi_demos_plate_painting(void);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_str nemi_demos_plate_recipe(int32_t columns, fl_arr_f32 hits, int32_t strength, int32_t radius);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_plate_corners(int32_t columns, fl_arr_f32 points, float middle);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_plate_triangles(int32_t columns, int32_t rows);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_plate_lines(int32_t columns, fl_arr_f32 points, float middle);
vec4 nemi_demos_leaf(fl_str name, int32_t season);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_season_ground(int32_t season);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_wood(int32_t count);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_plot_ground(float moisture, bool meadow);
vec4 nemi_demos_plant(float foliage, bool meadow);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_clump(float size);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_tussock(fl_arr_int paint);
vec3 nemi_demos_sign(float size, float time, bool meadow);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_int nemi_demos_compared(fl_arr_long rows);
DemosXrHit nemi_demos_xr_ray(float ax, float ay, float az, float bx, float by, float bz);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_vec4 nemi_demos_xr_hands(float step, float info_x, float info_y, float info_z, float menu_x, float menu_y, float menu_z);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_u8 nemi_demos_xr_brightness(int32_t width, int32_t height);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_u8 nemi_demos_xr_tones(int32_t width, int32_t height);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_arr_f32 nemi_demos_xr_distances(int32_t width, int32_t height);
/* the result lives until the call after next on this thread: copy it, or call nemi_demos_fdg_keep() to keep it until nemi_demos_fdg_thread_end() */
fl_str nemi_demos_xr_panel(bool second);

#ifdef __cplusplus
}
#endif
#endif
