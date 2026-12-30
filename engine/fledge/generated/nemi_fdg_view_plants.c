#include "nemi_fdg_start.h"
// Made by tools/fledge/generate.py from engine/fledge. Do not edit.
// 32-bit ARM and x86, where only Clang has integers of this size.
#ifndef __SIZEOF_INT128__
#define __int128 _BitInt(128)
#endif
// Android has no ucontext functions. Only coroutines on 32 bits call them, and code of the engine starts none.
#if defined(__ANDROID__) && !defined(__LP64__)
#define getcontext(c) abort()
#define makecontext(...) abort()
#define swapcontext(a, b) abort()
#endif
typedef struct S_view_planet_Orb S_view_planet_Orb;
typedef struct S_view_planet_OrbSpot S_view_planet_OrbSpot;
typedef struct S_planet_plants_OrbPlant S_planet_plants_OrbPlant;
typedef struct S_planet_plants_OrbWoods S_planet_plants_OrbWoods;
typedef struct S_globe_GlobeShape S_globe_GlobeShape;
typedef struct S_globe_GlobePlace S_globe_GlobePlace;
typedef struct S_globe_GlobePlant S_globe_GlobePlant;
typedef struct S_globe__Cell S_globe__Cell;
typedef struct S_land2_LandAir S_land2_LandAir;
typedef struct S_land2_LandClimate S_land2_LandClimate;
typedef struct S_land2_LandCell S_land2_LandCell;
typedef struct S_land2_LandSide S_land2_LandSide;
typedef struct S_land2_LandSpecies S_land2_LandSpecies;
typedef struct S_lattice2_Spot S_lattice2_Spot;
typedef struct S_vec3 S_vec3;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_view_planet_OrbSpot { int32_t f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_view_planet_OrbSpot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_OrbSpot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_OrbSpot, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_OrbSpot, f2) == 8, "layout");
_Static_assert(sizeof(struct S_view_planet_OrbSpot) == 12, "layout");
#endif
struct S_planet_plants_OrbPlant { S_vec3 f0; S_vec3 f1; int32_t f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_planet_plants_OrbPlant) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbPlant, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbPlant, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbPlant, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbPlant, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbPlant, f4) == 32, "layout");
_Static_assert(sizeof(struct S_planet_plants_OrbPlant) == 36, "layout");
#endif
struct S_planet_plants_OrbWoods { uint64_t f0; uint64_t f1; float f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_planet_plants_OrbWoods) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbWoods, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbWoods, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbWoods, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbWoods, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_planet_plants_OrbWoods, f4) == 24, "layout");
_Static_assert(sizeof(struct S_planet_plants_OrbWoods) == 32, "layout");
#endif
struct S_globe_GlobeShape { int64_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_globe_GlobeShape) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobeShape, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobeShape, f1) == 8, "layout");
_Static_assert(sizeof(struct S_globe_GlobeShape) == 16, "layout");
#endif
struct S_globe_GlobePlace { int64_t f0; int64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_globe_GlobePlace) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlace, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlace, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlace, f2) == 16, "layout");
_Static_assert(sizeof(struct S_globe_GlobePlace) == 24, "layout");
#endif
struct S_globe_GlobePlant { int32_t f0; uint32_t f1; uint32_t f2; uint32_t f3; uint32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_globe_GlobePlant) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlant, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlant, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlant, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlant, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlant, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_globe_GlobePlant, f5) == 20, "layout");
_Static_assert(sizeof(struct S_globe_GlobePlant) == 24, "layout");
#endif
struct S_land2_LandCell { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; int64_t f4; int64_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land2_LandCell) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandCell, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandCell, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandCell, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandCell, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandCell, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandCell, f5) == 40, "layout");
_Static_assert(sizeof(struct S_land2_LandCell) == 48, "layout");
#endif
struct S_globe__Cell { S_land2_LandCell f0; uint64_t f1; uint64_t f2; int64_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_globe__Cell) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_globe__Cell, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_globe__Cell, f1) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_globe__Cell, f2) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_globe__Cell, f3) == 64, "layout");
_Static_assert(sizeof(struct S_globe__Cell) == 72, "layout");
#endif
struct S_land2_LandAir { uint64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land2_LandAir) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f5) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandAir, f6) == 28, "layout");
_Static_assert(sizeof(struct S_land2_LandAir) == 32, "layout");
#endif
struct S_land2_LandClimate { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land2_LandClimate) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandClimate, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandClimate, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandClimate, f2) == 8, "layout");
_Static_assert(sizeof(struct S_land2_LandClimate) == 12, "layout");
#endif
struct S_land2_LandSide { uint64_t f0; uint64_t f1; int64_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land2_LandSide) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSide, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSide, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSide, f2) == 16, "layout");
_Static_assert(sizeof(struct S_land2_LandSide) == 24, "layout");
#endif
struct S_land2_LandSpecies { uint64_t f0; uint64_t f1; uint64_t f2; uint64_t f3; uint32_t f4; uint32_t f5; uint32_t f6; int32_t f7; int32_t f8; int32_t f9; uint32_t f10; uint32_t f11; uint32_t f12; uint32_t f13; uint32_t f14; uint8_t f15; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land2_LandSpecies) + 7) / 8 == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f8) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f9) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f11) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f12) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f13) == 68, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f14) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_land2_LandSpecies, f15) == 76, "layout");
_Static_assert(sizeof(struct S_land2_LandSpecies) == 80, "layout");
#endif
struct S_lattice2_Spot { int64_t f0; int64_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_lattice2_Spot) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_lattice2_Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_lattice2_Spot, f1) == 8, "layout");
_Static_assert(sizeof(struct S_lattice2_Spot) == 16, "layout");
struct S_view_planet_Orb { tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; int32_t f0; int32_t f1; float f2; };
_Static_assert((sizeof(struct S_view_planet_Orb) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f0) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f1) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_view_planet_Orb, f2) == 40, "layout");
#else
struct S_view_planet_Orb { int32_t f0; int32_t f1; float f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; };
#endif
#define x_tanf tanf
#define x_atan2f atan2f
static tn_arr * f_orb_plants(int32_t v0, int32_t v1, float v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_planet_plants_OrbWoods v6);
static inline float f_tanf_math(float v0);
static inline float f_atan2f_math(float v0, float v1);
static inline uint64_t f_mix_trees(uint64_t v0);
static inline float f_between_view_ground(float v0, float v1, float v2, float v3, float v4, float v5);
static inline int32_t f_side_view_planet(S_view_planet_Orb * v0);
static inline int32_t f_at_view_planet(S_view_planet_Orb * v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_vec3 f_unit_view_planet(S_vec3 v0);
static inline S_vec3 f_way_to(int32_t v0, int32_t v1, float v2, float v3);
static inline float f__along_view_planet(float v0, float v1, float v2);
static inline S_view_planet_OrbSpot f_spot_view_planet(int32_t v0, S_vec3 v1);
static inline float f_height_view_planet(S_view_planet_Orb * v0, S_vec3 v1);
static inline float f_height_on(S_view_planet_Orb * v0, int32_t v1, float v2, float v3);
static inline S_land2_LandSpecies f__species(int32_t v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static tn_arr * f__all_planet_plants(void);
static tn_arr * f_plants_planet_plants(S_view_planet_Orb * v0, tn_arr * v1, tn_arr * v2, S_planet_plants_OrbWoods v3);
static inline S_globe__Cell f__cell_globe(S_globe_GlobePlace v0, int32_t v1);
static inline int64_t f__within_globe(S_globe__Cell v0, uint64_t v1);
static inline uint64_t f__floor_globe(int64_t v0);
static inline S_land2_LandClimate f_climate_globe(S_globe_GlobeShape v0, S_land2_LandAir v1, S_globe_GlobePlace v2, int32_t v3);
static inline S_globe_GlobePlant f_plant_globe(S_globe_GlobeShape v0, S_land2_LandAir v1, S_globe_GlobePlace v2, int32_t v3, int32_t v4, uint64_t v5, int32_t v6, tn_arr * v7);
static inline int64_t f_part_land(int64_t v0, int64_t v1);
static inline int64_t f_smooth_land(int64_t v0);
static inline int64_t f_between_land(int64_t v0, int64_t v1, int64_t v2);
static inline int64_t f_corner_land(uint64_t v0, uint64_t v1, uint64_t v2);
static inline S_land2_LandSide f__across_land(int64_t v0, int32_t v1);
static inline S_land2_LandSide f__along_land(int64_t v0, int32_t v1);
static inline S_land2_LandCell f__cell_land(S_land2_LandSide v0, S_land2_LandSide v1);
static inline S_land2_LandCell f_cell_land(int64_t v0, int64_t v1, int32_t v2);
static inline int64_t f_within_land(S_land2_LandCell v0, uint64_t v1);
static inline int32_t f_kind_land(int32_t v0, int32_t v1, int32_t v2, int32_t v3);
static inline S_land2_LandClimate f_weather_land(S_land2_LandAir v0, int64_t v1, int64_t v2, int32_t v3, int64_t v4);
static inline int32_t f_pick_land(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, uint64_t v5);
static inline uint8_t f__grows_land(S_land2_LandSpecies v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint64_t f_line_lattice(int64_t v0);
static inline uint64_t f_row_lattice(int64_t v0);
static inline S_lattice2_Spot f_spot_lattice(int64_t v0, int32_t v1);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_length_vec3(S_vec3 v0);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static tn_arr * f_orb_plants(int32_t v0, int32_t v1, float v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, S_planet_plants_OrbWoods v6) {
S_view_planet_Orb * v7;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_vec3), 49408901126);
tn_arr * t_2 = tn_arr_new(0, sizeof(S_vec3), 49408901126);
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 5153, 49408901126);
S_view_planet_Orb * t_4 = tn_alloc(sizeof(S_view_planet_Orb));
t_4->f0 = v0;
t_4->f1 = v1;
t_4->f2 = v2;
t_4->f3 = t_1;
t_4->f4 = v3;
t_4->f5 = t_2;
t_4->f6 = t_3;
v7 = t_4;
tn_arr * t_5 = f_plants_planet_plants(v7, v4, v5, v6);
return t_5;
}
static inline float f_tanf_math(float v0) { return x_tanf(v0); }
static inline float f_atan2f_math(float v0, float v1) { return x_atan2f(v0, v1); }
static inline uint64_t f_mix_trees(uint64_t v0) {
uint64_t v1;
v1 = ((v0 ^ (v0 >> (30 & 63))) * ((uint64_t)UINT64_C(13787848793156543929)));
v1 = ((v1 ^ (v1 >> (27 & 63))) * ((uint64_t)UINT64_C(10723151780598845931)));
return (v1 ^ (v1 >> (31 & 63)));
}
static inline float f_between_view_ground(float v0, float v1, float v2, float v3, float v4, float v5) {
if ((v4 >= v5)) {
return ((v0 + ((v1 - v0) * v4)) + ((v3 - v1) * v5));
}
return ((v0 + ((v3 - v2) * v4)) + ((v2 - v0) * v5));
}
static inline int32_t f_side_view_planet(S_view_planet_Orb * v0) {
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 15988686879, 0, 0);
return t_3;
}
static inline int32_t f_at_view_planet(S_view_planet_Orb * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_1, t_2, &t_3), 0)) tn_panic(217, 15988686881, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 15988686881, 0, 0);
v4 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, v4, &t_5), 0)) tn_panic(217, 15988686882, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, v3, &t_6), 0)) tn_panic(217, 15988686882, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(t_6, v4, &t_7), 0)) tn_panic(217, 15988686882, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, v2, &t_8), 0)) tn_panic(217, 15988686882, 0, 0);
return t_8;
}
static inline S_vec3 f_unit_view_planet(S_vec3 v0) {
float v1;
float v2;
float t_1 = f_shader_fn_length_vec3(v0);
v1 = t_1;
if ((v1 <= (1e-8f))) {
S_vec3 t_2 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
return t_2;
}
v2 = ((1.0f) / v1);
S_vec3 t_3 = f_shader_mul_vec3_float(v0, v2);
return t_3;
}
static inline S_vec3 f_way_to(int32_t v0, int32_t v1, float v2, float v3) {
float v4;
float v5;
v4 = (f_tanf_math((((((2.0f) * v2) / ((float)v0)) - (1.0f)) * (0.7853982f))));
v5 = (f_tanf_math((((((2.0f) * v3) / ((float)v0)) - (1.0f)) * (0.7853982f))));
if ((v1 <= 0)) {
S_vec3 t_1 = f_shader_new_vec3_float_float_float((1.0f), ((0.0f) - v5), ((0.0f) - v4));
S_vec3 t_2 = f_unit_view_planet(t_1);
return t_2;
}
if ((v1 == 1)) {
S_vec3 t_3 = f_shader_new_vec3_float_float_float((-1.0f), ((0.0f) - v5), v4);
S_vec3 t_4 = f_unit_view_planet(t_3);
return t_4;
}
if ((v1 == 2)) {
S_vec3 t_5 = f_shader_new_vec3_float_float_float(v4, (1.0f), v5);
S_vec3 t_6 = f_unit_view_planet(t_5);
return t_6;
}
if ((v1 == 3)) {
S_vec3 t_7 = f_shader_new_vec3_float_float_float(v4, (-1.0f), ((0.0f) - v5));
S_vec3 t_8 = f_unit_view_planet(t_7);
return t_8;
}
if ((v1 == 4)) {
S_vec3 t_9 = f_shader_new_vec3_float_float_float(v4, ((0.0f) - v5), (1.0f));
S_vec3 t_10 = f_unit_view_planet(t_9);
return t_10;
}
S_vec3 t_11 = f_shader_new_vec3_float_float_float(((0.0f) - v4), ((0.0f) - v5), (-1.0f));
S_vec3 t_12 = f_unit_view_planet(t_11);
return t_12;
}
static inline float f__along_view_planet(float v0, float v1, float v2) {
float t_1 = tn_max_f32((((((f_atan2f_math(v0, v1)) / (0.7853982f)) + (1.0f)) * (0.5f)) * v2), (0.0f));
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline S_view_planet_OrbSpot f_spot_view_planet(int32_t v0, S_vec3 v1) {
float v2;
float v3;
float v4;
int32_t v5;
float v6;
float v7;
float v8;
float v9;
float v10;
float t_1 = v1.f0;
float t_2 = fabsf(t_1);
v2 = t_2;
float t_3 = v1.f1;
float t_4 = fabsf(t_3);
v3 = t_4;
float t_5 = v1.f2;
float t_6 = fabsf(t_5);
v4 = t_6;
v5 = 0;
v6 = (0.0f);
float t_7 = v1.f1;
v7 = (- t_7);
v8 = v2;
uint8_t t_8 = (v2 >= v3);
if (t_8) {
t_8 = (v2 >= v4);
}
if (t_8) {
int32_t t_9;
float t_10 = v1.f0;
uint8_t t_11 = (t_10 >= (0.0f));
switch (t_11) {
case INT64_C(1):
{
t_9 = 0;
break;
}
default: {
t_9 = 1;
break;
}
}
v5 = t_9;
float t_12;
float t_13 = v1.f0;
uint8_t t_14 = (t_13 >= (0.0f));
switch (t_14) {
case INT64_C(1):
{
float t_15 = v1.f2;
t_12 = (- t_15);
break;
}
default: {
float t_16 = v1.f2;
t_12 = t_16;
break;
}
}
v6 = t_12;
} else {
if ((v3 >= v4)) {
int32_t t_17;
float t_18 = v1.f1;
uint8_t t_19 = (t_18 >= (0.0f));
switch (t_19) {
case INT64_C(1):
{
t_17 = 2;
break;
}
default: {
t_17 = 3;
break;
}
}
v5 = t_17;
float t_20 = v1.f0;
v6 = t_20;
float t_21;
float t_22 = v1.f1;
uint8_t t_23 = (t_22 >= (0.0f));
switch (t_23) {
case INT64_C(1):
{
float t_24 = v1.f2;
t_21 = t_24;
break;
}
default: {
float t_25 = v1.f2;
t_21 = (- t_25);
break;
}
}
v7 = t_21;
v8 = v3;
} else {
int32_t t_26;
float t_27 = v1.f2;
uint8_t t_28 = (t_27 >= (0.0f));
switch (t_28) {
case INT64_C(1):
{
t_26 = 4;
break;
}
default: {
t_26 = 5;
break;
}
}
v5 = t_26;
float t_29;
float t_30 = v1.f2;
uint8_t t_31 = (t_30 >= (0.0f));
switch (t_31) {
case INT64_C(1):
{
float t_32 = v1.f0;
t_29 = t_32;
break;
}
default: {
float t_33 = v1.f0;
t_29 = (- t_33);
break;
}
}
v6 = t_29;
v8 = v4;
}
}
float t_34 = tn_max_f32(v8, (1e-6f));
v9 = t_34;
v10 = ((float)v0);
float t_35 = f__along_view_planet(v6, v9, v10);
float t_36 = f__along_view_planet(v7, v9, v10);
return ((S_view_planet_OrbSpot){ .f0 = v5, .f1 = t_35, .f2 = t_36 });
}
static inline float f_height_view_planet(S_view_planet_Orb * v0, S_vec3 v1) {
S_view_planet_OrbSpot v2;
tn_arr * t_1 = v0->f4;
int32_t t_2 = t_1->len;
if ((t_2 == 0)) {
return (0.0f);
}
int32_t t_3 = v0->f0;
S_view_planet_OrbSpot t_4 = f_spot_view_planet(t_3, v1);
v2 = t_4;
int32_t t_5 = v2.f0;
float t_6 = v2.f1;
float t_7 = v2.f2;
float t_8 = f_height_on(v0, t_5, t_6, t_7);
return t_8;
}
static inline float f_height_on(S_view_planet_Orb * v0, int32_t v1, float v2, float v3) {
float v4;
float v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v0->f4;
int32_t t_2 = t_1->len;
if ((t_2 == 0)) {
return (0.0f);
}
int32_t t_3 = v0->f1;
v4 = (v2 * ((float)t_3));
int32_t t_4 = v0->f1;
v5 = (v3 * ((float)t_4));
int32_t t_5 = tn_f2i32(v4);
int32_t t_6 = f_side_view_planet(v0);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 15988686951, 0, 0);
int32_t t_8 = t_7 < t_5 ? t_7 : t_5;
v6 = t_8;
int32_t t_9 = tn_f2i32(v5);
int32_t t_10 = f_side_view_planet(v0);
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 15988686952, 0, 0);
int32_t t_12 = t_11 < t_9 ? t_11 : t_9;
v7 = t_12;
int32_t t_13 = f_at_view_planet(v0, v1, v6, v7);
v8 = t_13;
int32_t t_14 = f_side_view_planet(v0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v8, t_14, &t_15), 0)) tn_panic(217, 15988686954, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, 1, &t_16), 0)) tn_panic(217, 15988686954, 0, 0);
v9 = t_16;
tn_arr * t_17 = v0->f4;
int64_t t_18 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 15988686955, t_18, t_17->len);
float t_19 = ((float *)t_17->p)[t_18];
tn_arr * t_20 = v0->f4;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_21), 0)) tn_panic(217, 15988686955, 0, 0);
int64_t t_22 = (int64_t)t_21;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15988686955, t_22, t_20->len);
float t_23 = ((float *)t_20->p)[t_22];
tn_arr * t_24 = v0->f4;
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 15988686955, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
tn_arr * t_27 = v0->f4;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_28), 0)) tn_panic(217, 15988686955, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15988686955, t_29, t_27->len);
float t_30 = ((float *)t_27->p)[t_29];
float t_31 = f_between_view_ground(t_19, t_23, t_26, t_30, (v4 - ((float)v6)), (v5 - ((float)v7)));
return t_31;
}
static inline S_land2_LandSpecies f__species(int32_t v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
int64_t t_1 = ((int64_t)v0);
if (__builtin_expect((uint32_t)t_1 != t_1, 0)) tn_panic(17, 16441671714, t_1, 5);
int64_t t_2 = ((int64_t)v1);
if (__builtin_expect((uint32_t)t_2 != t_2, 0)) tn_panic(17, 16441671714, t_2, 5);
int64_t t_3 = ((int64_t)v3);
if (__builtin_expect((uint32_t)t_3 != t_3, 0)) tn_panic(17, 16441671714, t_3, 5);
int64_t t_4 = ((int64_t)v4);
if (__builtin_expect((uint32_t)t_4 != t_4, 0)) tn_panic(17, 16441671714, t_4, 5);
S_land2_LandSpecies t_5 = (S_land2_LandSpecies){ .f0 = UINT64_C(0), .f1 = UINT64_C(0), .f2 = UINT64_C(0), .f3 = UINT64_C(0), .f4 = INT64_C(1), .f5 = t_1, .f6 = t_2, .f7 = INT32_MIN, .f8 = 2147483647, .f9 = v2, .f10 = t_3, .f11 = t_4, .f12 = INT64_C(1000), .f13 = INT64_C(1000), .f14 = INT64_C(1000), .f15 = 0 };
return t_5;
}
static tn_arr * f__all_planet_plants(void) {
S_land2_LandSpecies t_1 = f__species((2 | 16), 3, 700, 800, 1200);
S_land2_LandSpecies t_2 = f__species(((2 | 8) | 16), 2, 700, 800, 1200);
S_land2_LandSpecies t_3 = f__species((16 | 8), 3, 600, 800, 1250);
S_land2_LandSpecies t_4 = f__species(((16 | 32) | 8), 2, 600, 800, 1200);
S_land2_LandSpecies t_5 = f__species(32, 3, 500, 850, 1200);
S_land2_LandSpecies t_6 = f__species((((4 | 8) | 2) | 64), 1, 3000, 600, 1500);
S_land2_LandSpecies t_7 = f__species((4 | 64), 2, 3000, 600, 1400);
tn_arr * t_8 = tn_arr_new(7, sizeof(S_land2_LandSpecies), 16441671720);
((S_land2_LandSpecies *)t_8->p)[0] = t_1;
((S_land2_LandSpecies *)t_8->p)[1] = t_2;
((S_land2_LandSpecies *)t_8->p)[2] = t_3;
((S_land2_LandSpecies *)t_8->p)[3] = t_4;
((S_land2_LandSpecies *)t_8->p)[4] = t_5;
((S_land2_LandSpecies *)t_8->p)[5] = t_6;
((S_land2_LandSpecies *)t_8->p)[6] = t_7;
return t_8;
}
static tn_arr * f_plants_planet_plants(S_view_planet_Orb * v0, tn_arr * v1, tn_arr * v2, S_planet_plants_OrbWoods v3) {
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
float v8;
float v9;
float v10;
int64_t v11;
S_globe_GlobeShape v12;
S_land2_LandAir v13;
int32_t v14;
float v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
float v22;
float v23;
float v24;
float v25;
float v26;
float v27;
int32_t v28;
S_vec3 v29;
S_globe_GlobePlace v30;
uint64_t v31;
S_globe_GlobePlant v32;
S_vec3 v33;
float v34;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_planet_plants_OrbPlant), 16441671733);
v4 = t_1;
tn_arr * t_2 = f__all_planet_plants();
v5 = t_2;
int32_t t_3 = v0->f0;
v6 = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_4), 0)) tn_panic(217, 16441671736, 0, 0);
v7 = t_4;
float t_5 = v0->f2;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(4, v6, &t_6), 0)) tn_panic(217, 16441671737, 0, 0);
v8 = (((6.2831855f) * t_5) / ((float)t_6));
float t_7;
float t_8 = v3.f4;
uint8_t t_9 = (t_8 > (-100000000.0f));
switch (t_9) {
case INT64_C(1):
{
float t_10 = v3.f4;
t_7 = t_10;
break;
}
default: {
t_7 = (-1000000000.0f);
break;
}
}
v9 = t_7;
float t_11;
uint8_t t_12 = (v9 > (-100000000.0f));
switch (t_12) {
case INT64_C(1):
{
t_11 = v9;
break;
}
default: {
t_11 = (0.0f);
break;
}
}
v10 = t_11;
float t_13 = v0->f2;
int64_t t_14 = tn_f2i((t_13 * (100.0f)));
int64_t t_15 = INT64_C(100);
int64_t t_16 = t_15 > t_14 ? t_15 : t_14;
int64_t t_17 = INT64_C(250000000);
int64_t t_18 = t_17 < t_16 ? t_17 : t_16;
v11 = t_18;
v12 = ((S_globe_GlobeShape){ .f0 = v11, .f1 = 450 });
uint64_t t_19 = v3.f0;
int64_t t_20 = INT64_C(2);
int64_t t_21 = (v11 / t_20);
int64_t t_22 = INT64_C(100);
int64_t t_23 = t_22 > t_21 ? t_22 : t_21;
v13 = ((S_land2_LandAir){ .f0 = t_19, .f1 = 0, .f2 = 600, .f3 = 550, .f4 = ((int32_t)t_23), .f5 = 320, .f6 = 45 });
float t_24 = v3.f2;
float t_25 = tn_max_f32(t_24, (0.0f));
float t_26 = tn_min_f32(t_25, (1.0f));
int32_t t_27 = tn_f2i32(((t_26 * (1000.0f)) + (0.5f)));
v14 = t_27;
v15 = ((float)v11);
{
for (v16 = 0; v16 < 6; v16++) {
int32_t t_28 = v6;
{
for (v17 = 0; v17 < t_28; v17++) {
int32_t t_29 = v6;
{
for (v18 = 0; v18 < t_29; v18++) {
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(v16, v6, &t_30), 0)) tn_panic(217, 16441671748, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, v17, &t_31), 0)) tn_panic(217, 16441671748, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_mul_overflow(t_31, v6, &t_32), 0)) tn_panic(217, 16441671748, 0, 0);
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(t_32, v18, &t_33), 0)) tn_panic(217, 16441671748, 0, 0);
v19 = t_33;
int32_t t_34;
int32_t t_35 = v2->len;
uint8_t t_36 = (v19 < t_35);
switch (t_36) {
case INT64_C(1):
{
int64_t t_37 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 16441671749, t_37, v2->len);
int32_t t_38 = ((tn_u8 *)v2->p)[t_37];
t_34 = t_38;
break;
}
default: {
t_34 = 1;
break;
}
}
v20 = t_34;
uint8_t t_39 = ((v20 & 2) != 0);
if (!t_39) {
t_39 = ((v20 & 1) == 0);
}
if (t_39) {
continue;
}
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v16, v7, &t_40), 0)) tn_panic(217, 16441671751, 0, 0);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(t_40, v17, &t_41), 0)) tn_panic(217, 16441671751, 0, 0);
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(t_41, v7, &t_42), 0)) tn_panic(217, 16441671751, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, v18, &t_43), 0)) tn_panic(217, 16441671751, 0, 0);
v21 = t_43;
int64_t t_44 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 16441671752, t_44, v1->len);
float t_45 = ((float *)v1->p)[t_44];
v22 = t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v21, 1, &t_46), 0)) tn_panic(217, 16441671753, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 16441671753, t_47, v1->len);
float t_48 = ((float *)v1->p)[t_47];
v23 = t_48;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v21, v7, &t_49), 0)) tn_panic(217, 16441671754, 0, 0);
int64_t t_50 = (int64_t)t_49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 16441671754, t_50, v1->len);
float t_51 = ((float *)v1->p)[t_50];
v24 = t_51;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v21, v7, &t_52), 0)) tn_panic(217, 16441671755, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(t_52, 1, &t_53), 0)) tn_panic(217, 16441671755, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 16441671755, t_54, v1->len);
float t_55 = ((float *)v1->p)[t_54];
v25 = t_55;
v26 = ((((v22 + v23) + v24) + v25) * (0.25f));
if (((uint8_t)tn_lt_f32(v26, (v9 + (0.15f))))) {
continue;
}
float t_56 = tn_max_f32(v22, v23);
float t_57 = tn_max_f32(v24, v25);
float t_58 = tn_max_f32(t_56, t_57);
float t_59 = tn_min_f32(v22, v23);
float t_60 = tn_min_f32(v24, v25);
float t_61 = tn_min_f32(t_59, t_60);
v27 = (t_58 - t_61);
float t_62 = tn_min_f32((v27 / v8), (20.0f));
int32_t t_63 = tn_f2i32((t_62 * (1000.0f)));
v28 = t_63;
S_vec3 t_64 = f_way_to(v6, v16, (((float)v18) + (0.5f)), (((float)v17) + (0.5f)));
v29 = t_64;
float t_65 = v29.f0;
int64_t t_66 = tn_f2i((t_65 * v15));
float t_67 = v29.f1;
int64_t t_68 = tn_f2i((t_67 * v15));
float t_69 = v29.f2;
int64_t t_70 = tn_f2i((t_69 * v15));
v30 = ((S_globe_GlobePlace){ .f0 = t_66, .f1 = t_68, .f2 = t_70 });
uint64_t t_71 = v3.f1;
v31 = (t_71 + (((uint64_t)((int64_t)v19)) * ((uint64_t)UINT64_C(11400714819323198485))));
int32_t t_72 = tn_f2i32(((v26 - v10) * (100.0f)));
S_globe_GlobePlant t_73 = f_plant_globe(v12, v13, v30, t_72, v28, v31, v14, v5);
v32 = t_73;
int32_t t_74 = v32.f0;
if ((t_74 < 0)) {
continue;
}
int64_t t_75 = v32.f3;
int64_t t_76 = v32.f4;
S_vec3 t_77 = f_way_to(v6, v16, (((float)v18) + (((float)t_75) * (0.001f))), (((float)v17) + (((float)t_76) * (0.001f))));
v33 = t_77;
float t_78 = v3.f3;
int64_t t_79 = v32.f2;
float t_80;
int32_t t_81 = v32.f0;
uint8_t t_82 = (t_81 >= 5);
switch (t_82) {
case INT64_C(1):
{
t_80 = (2.0f);
break;
}
default: {
t_80 = (1.0f);
break;
}
}
v34 = (((t_78 * ((float)t_79)) * (0.001f)) * t_80);
float t_83 = v0->f2;
float t_84 = f_height_view_planet(v0, v33);
S_vec3 t_85 = f_shader_mul_vec3_float(v33, (t_83 + t_84));
int32_t t_86 = v32.f0;
int64_t t_87 = v32.f1;
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_planet_plants_OrbPlant));
((S_planet_plants_OrbPlant *)v4->p)[v4->len++] = ((S_planet_plants_OrbPlant){ .f0 = t_85, .f1 = v33, .f2 = t_86, .f3 = (((float)t_87) * (1.7453292e-5f)), .f4 = v34 });
}

}

}

}

}

}

return v4;
}
static inline S_globe__Cell f__cell_globe(S_globe_GlobePlace v0, int32_t v1) {
S_lattice2_Spot v2;
int64_t t_1 = v0.f1;
S_lattice2_Spot t_2 = f_spot_lattice(t_1, v1);
v2 = t_2;
int64_t t_3 = v0.f0;
int64_t t_4 = v0.f2;
S_land2_LandCell t_5 = f_cell_land(t_3, t_4, v1);
int64_t t_6 = v2.f0;
uint64_t t_7 = f__floor_globe(t_6);
int64_t t_8 = v2.f0;
uint64_t t_9 = f__floor_globe((t_8 + INT64_C(1)));
int64_t t_10 = v2.f1;
int64_t t_11 = f_smooth_land(t_10);
return ((S_globe__Cell){ .f0 = t_5, .f1 = t_7, .f2 = t_9, .f3 = t_11 });
}
static inline int64_t f__within_globe(S_globe__Cell v0, uint64_t v1) {
S_land2_LandCell t_1 = v0.f0;
uint64_t t_2 = v0.f1;
int64_t t_3 = f_within_land(t_1, (v1 ^ t_2));
S_land2_LandCell t_4 = v0.f0;
uint64_t t_5 = v0.f2;
int64_t t_6 = f_within_land(t_4, (v1 ^ t_5));
int64_t t_7 = v0.f3;
int64_t t_8 = f_between_land(t_3, t_6, t_7);
return t_8;
}
static inline uint64_t f__floor_globe(int64_t v0) {
uint64_t t_1 = f_mix_trees((((uint64_t)v0) + ((uint64_t)UINT64_C(2685821657736338717))));
return t_1;
}
static inline S_land2_LandClimate f_climate_globe(S_globe_GlobeShape v0, S_land2_LandAir v1, S_globe_GlobePlace v2, int32_t v3) {
int64_t v4;
S_globe__Cell v5;
int64_t t_1 = v2.f1;
int64_t t_2 = t_1 < 0 ? -t_1 : t_1;
int64_t t_3 = v0.f0;
int64_t t_4 = (t_2 * INT64_C(1000));
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 17582522418, 0, 0);
if (__builtin_expect(t_3 == -1 && t_4 == INT64_MIN, 0)) tn_panic(3, 17582522418, 0, 0);
v4 = (t_4 / t_3);
int32_t t_5 = v1.f4;
S_globe__Cell t_6 = f__cell_globe(v2, t_5);
v5 = t_6;
uint64_t t_7 = v1.f0;
int64_t t_8 = f__within_globe(v5, t_7);
uint64_t t_9 = v1.f0;
int64_t t_10 = f__within_globe(v5, (t_9 ^ UINT64_C(4053554385)));
int64_t t_11 = (v4 * v4);
int64_t t_12 = INT64_C(1000);
int32_t t_13 = v0.f1;
int64_t t_14 = ((t_11 / t_12) * ((int64_t)t_13));
int64_t t_15 = INT64_C(1000);
S_land2_LandClimate t_16 = f_weather_land(v1, t_8, t_10, v3, (t_14 / t_15));
return t_16;
}
static inline S_globe_GlobePlant f_plant_globe(S_globe_GlobeShape v0, S_land2_LandAir v1, S_globe_GlobePlace v2, int32_t v3, int32_t v4, uint64_t v5, int32_t v6, tn_arr * v7) {
int32_t v8;
uint64_t v9;
int32_t v10;
uint64_t v11;
int64_t v12;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_land2_LandClimate t_2 = f_climate_globe(v0, v1, v2, v3);
int32_t t_3 = t_2.f2;
v8 = t_3;
uint64_t t_4 = f_mix_trees((v5 ^ ((uint64_t)UINT64_C(8952906670231211105))));
v9 = t_4;
int32_t t_5;
uint64_t t_6 = UINT64_C(1000);
if (__builtin_expect(t_6 == 0, 0)) tn_panic(2, 17582522427, 0, 0);
uint8_t t_7 = ((v9 % t_6) >= ((uint64_t)((int64_t)v6)));
switch (t_7) {
case INT64_C(1):
{
t_5 = (-1);
break;
}
default: {
tn_arr * t_8 = tn_del_arr_new(0, 0, 4, 5153, 17582522427);
uint64_t t_9 = f_mix_trees((v9 ^ UINT64_C(6173645484463755247)));
int32_t t_10 = f_pick_land(v7, t_8, v8, v3, v4, t_9);
t_5 = t_10;
break;
}
}
v10 = t_5;
if ((v10 < 0)) {
S_globe_GlobePlant t_11 = (S_globe_GlobePlant){ .f0 = (-1), .f1 = INT64_C(0), .f2 = INT64_C(1000), .f3 = INT64_C(500), .f4 = INT64_C(500), .f5 = v8 };
S_globe_GlobePlant t_12 = t_11;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
uint64_t t_13 = f_mix_trees((v9 ^ UINT64_C(10822812065997700370)));
v11 = t_13;
int64_t t_14 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v7->len, 0)) tn_panic(1, 17582522430, t_14, v7->len);
int64_t t_15 = ((S_land2_LandSpecies *)v7->p)[t_14].f10;
v12 = ((int64_t)t_15);
uint64_t t_16 = UINT64_C(360000);
if (__builtin_expect(t_16 == 0, 0)) tn_panic(2, 17582522433, 0, 0);
uint64_t t_17 = (v11 % t_16);
if (__builtin_expect(t_17 > INT32_MAX, 0)) tn_panic(117, 17582522433, t_17, 4);
int64_t t_18 = ((int64_t)((int32_t)t_17));
if (__builtin_expect((uint32_t)t_18 != t_18, 0)) tn_panic(17, 17582522433, t_18, 5);
int64_t t_19 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v7->len, 0)) tn_panic(1, 17582522434, t_19, v7->len);
int64_t t_20 = ((S_land2_LandSpecies *)v7->p)[t_19].f11;
int64_t t_21 = INT64_C(0);
int64_t t_22 = (((int64_t)t_20) - v12);
int64_t t_23 = t_22 > t_21 ? t_22 : t_21;
uint64_t t_24 = (v11 >> (20 & 63));
uint64_t t_25 = ((uint64_t)(t_23 + INT64_C(1)));
if (__builtin_expect(t_25 == 0, 0)) tn_panic(2, 17582522434, 0, 0);
int64_t t_26 = (v12 + ((int64_t)(t_24 % t_25)));
if (__builtin_expect((uint32_t)t_26 != t_26, 0)) tn_panic(17, 17582522434, t_26, 5);
uint64_t t_27 = (v11 >> (40 & 63));
uint64_t t_28 = UINT64_C(600);
if (__builtin_expect(t_28 == 0, 0)) tn_panic(2, 17582522435, 0, 0);
uint64_t t_29 = (t_27 % t_28);
if (__builtin_expect(t_29 > INT32_MAX, 0)) tn_panic(117, 17582522435, t_29, 4);
int64_t t_30 = (INT64_C(200) + ((int64_t)((int32_t)t_29)));
if (__builtin_expect((uint32_t)t_30 != t_30, 0)) tn_panic(17, 17582522435, t_30, 5);
uint64_t t_31 = (v11 >> (50 & 63));
uint64_t t_32 = UINT64_C(600);
if (__builtin_expect(t_32 == 0, 0)) tn_panic(2, 17582522436, 0, 0);
uint64_t t_33 = (t_31 % t_32);
if (__builtin_expect(t_33 > INT32_MAX, 0)) tn_panic(117, 17582522436, t_33, 4);
int64_t t_34 = (INT64_C(200) + ((int64_t)((int32_t)t_33)));
if (__builtin_expect((uint32_t)t_34 != t_34, 0)) tn_panic(17, 17582522436, t_34, 5);
S_globe_GlobePlant t_35 = ((S_globe_GlobePlant){ .f0 = v10, .f1 = t_18, .f2 = t_26, .f3 = t_30, .f4 = t_34, .f5 = v8 });
tn_release(mark); tn_del_out(dr_1); return t_35;
}
static inline int64_t f_part_land(int64_t v0, int64_t v1) {
int64_t t_1 = (v0 * v1);
int64_t t_2 = INT64_C(65536);
return (t_1 / t_2);
}
static inline int64_t f_smooth_land(int64_t v0) {
int64_t t_1 = f_part_land(v0, v0);
int64_t t_2 = f_part_land(t_1, ((INT64_C(3) * INT64_C(65536)) - (INT64_C(2) * v0)));
return t_2;
}
static inline int64_t f_between_land(int64_t v0, int64_t v1, int64_t v2) {
int64_t t_1 = f_part_land((v1 - v0), v2);
return (v0 + t_1);
}
static inline int64_t f_corner_land(uint64_t v0, uint64_t v1, uint64_t v2) {
uint64_t t_1 = f_mix_trees(((v2 ^ v0) ^ v1));
return ((((int64_t)(t_1 & UINT64_C(65535))) * INT64_C(2)) - INT64_C(65535));
}
static inline S_land2_LandSide f__across_land(int64_t v0, int32_t v1) {
S_lattice2_Spot v2;
S_lattice2_Spot t_1 = f_spot_lattice(v0, v1);
v2 = t_1;
int64_t t_2 = v2.f0;
uint64_t t_3 = f_line_lattice(t_2);
int64_t t_4 = v2.f0;
uint64_t t_5 = f_line_lattice((t_4 + INT64_C(1)));
int64_t t_6 = v2.f1;
int64_t t_7 = f_smooth_land(t_6);
return ((S_land2_LandSide){ .f0 = t_3, .f1 = t_5, .f2 = t_7 });
}
static inline S_land2_LandSide f__along_land(int64_t v0, int32_t v1) {
S_lattice2_Spot v2;
S_lattice2_Spot t_1 = f_spot_lattice(v0, v1);
v2 = t_1;
int64_t t_2 = v2.f0;
uint64_t t_3 = f_row_lattice(t_2);
int64_t t_4 = v2.f0;
uint64_t t_5 = f_row_lattice((t_4 + INT64_C(1)));
int64_t t_6 = v2.f1;
int64_t t_7 = f_smooth_land(t_6);
return ((S_land2_LandSide){ .f0 = t_3, .f1 = t_5, .f2 = t_7 });
}
static inline S_land2_LandCell f__cell_land(S_land2_LandSide v0, S_land2_LandSide v1) {
uint64_t t_1 = v0.f0;
uint64_t t_2 = v0.f1;
uint64_t t_3 = v1.f0;
uint64_t t_4 = v1.f1;
int64_t t_5 = v0.f2;
int64_t t_6 = v1.f2;
return ((S_land2_LandCell){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4, .f4 = t_5, .f5 = t_6 });
}
static inline S_land2_LandCell f_cell_land(int64_t v0, int64_t v1, int32_t v2) {
S_land2_LandSide t_1 = f__across_land(v0, v2);
S_land2_LandSide t_2 = f__along_land(v1, v2);
S_land2_LandCell t_3 = f__cell_land(t_1, t_2);
return t_3;
}
static inline int64_t f_within_land(S_land2_LandCell v0, uint64_t v1) {
int64_t v2;
uint64_t t_1 = v0.f0;
uint64_t t_2 = v0.f2;
int64_t t_3 = f_corner_land(t_1, t_2, v1);
uint64_t t_4 = v0.f1;
uint64_t t_5 = v0.f2;
int64_t t_6 = f_corner_land(t_4, t_5, v1);
int64_t t_7 = v0.f4;
int64_t t_8 = f_between_land(t_3, t_6, t_7);
v2 = t_8;
uint64_t t_9 = v0.f0;
uint64_t t_10 = v0.f3;
int64_t t_11 = f_corner_land(t_9, t_10, v1);
uint64_t t_12 = v0.f1;
uint64_t t_13 = v0.f3;
int64_t t_14 = f_corner_land(t_12, t_13, v1);
int64_t t_15 = v0.f4;
int64_t t_16 = f_between_land(t_11, t_14, t_15);
int64_t t_17 = v0.f5;
int64_t t_18 = f_between_land(v2, t_16, t_17);
return t_18;
}
static inline int32_t f_kind_land(int32_t v0, int32_t v1, int32_t v2, int32_t v3) {
if ((v2 < v3)) {
return 0;
}
if (((((int64_t)((int64_t)v2)) - ((int64_t)v3)) > INT64_C(300000))) {
return 6;
}
if ((v0 < 250)) {
return 1;
}
if ((v1 > 750)) {
return 5;
}
uint8_t t_1 = (v0 > 650);
if (t_1) {
t_1 = (v1 < 320);
}
if (t_1) {
return 2;
}
int32_t t_2;
uint8_t t_3 = (v1 < 440);
switch (t_3) {
case INT64_C(1):
{
t_2 = 3;
break;
}
default: {
t_2 = 4;
break;
}
}
return t_2;
}
static inline S_land2_LandClimate f_weather_land(S_land2_LandAir v0, int64_t v1, int64_t v2, int32_t v3, int64_t v4) {
int32_t v5;
int32_t v6;
int32_t t_1 = v0.f2;
int32_t t_2 = v0.f5;
int64_t t_3 = (v1 * ((int64_t)t_2));
int64_t t_4 = INT64_C(65536);
int32_t t_5 = v0.f1;
int64_t t_6 = INT64_C(0);
int64_t t_7 = (((int64_t)((int64_t)v3)) - ((int64_t)t_5));
int64_t t_8 = t_7 > t_6 ? t_7 : t_6;
int32_t t_9 = v0.f6;
int64_t t_10 = (t_8 * ((int64_t)t_9));
int64_t t_11 = INT64_C(10000);
int64_t t_12 = (((((int64_t)t_1) + (t_3 / t_4)) - (t_10 / t_11)) - v4);
int64_t t_13 = INT64_C(0);
int64_t t_14 = t_13 > t_12 ? t_13 : t_12;
int64_t t_15 = INT64_C(1000);
int64_t t_16 = t_15 < t_14 ? t_15 : t_14;
v5 = ((int32_t)t_16);
int32_t t_17 = v0.f3;
int32_t t_18 = v0.f5;
int64_t t_19 = (v2 * ((int64_t)t_18));
int64_t t_20 = INT64_C(65536);
int64_t t_21 = (((int64_t)t_17) + (t_19 / t_20));
int64_t t_22 = INT64_C(0);
int64_t t_23 = t_22 > t_21 ? t_22 : t_21;
int64_t t_24 = INT64_C(1000);
int64_t t_25 = t_24 < t_23 ? t_24 : t_23;
v6 = ((int32_t)t_25);
int32_t t_26 = v0.f1;
int32_t t_27 = f_kind_land(v5, v6, v3, t_26);
return ((S_land2_LandClimate){ .f0 = v5, .f1 = v6, .f2 = t_27 });
}
static inline int32_t f_pick_land(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, uint64_t v5) {
uint64_t v6;
S_land2_LandSpecies v7;
uint64_t v8;
int32_t v9;
int32_t v10;
v6 = UINT64_C(0);
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v7 = ((S_land2_LandSpecies *)t_1->p)[it_1];
uint8_t t_3 = f__grows_land(v7, v2, v3, v4);
if (t_3) {
int64_t t_4 = v7.f6;
v6 = (v6 + ((uint64_t)t_4));
}
}


if ((v6 == UINT64_C(0))) {
return (-1);
}
if (__builtin_expect(v6 == 0, 0)) tn_panic(2, 17733517586, 0, 0);
v8 = (v5 % v6);
int32_t t_5 = v0->len;
int32_t t_6 = t_5;
int64_t l_7 = v1->len; void *d_7 = (void *)v1->p;
int64_t l_8 = v0->len; void *d_8 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_6; v9++) {
int32_t t_9;
int32_t t_10 = v1->len;
uint8_t t_11 = (t_10 > 0);
switch (t_11) {
case INT64_C(1):
{
int32_t t_12 = ((int32_t *)d_7)[(int64_t)v9];
t_9 = t_12;
break;
}
default: {
t_9 = v9;
break;
}
}
v10 = t_9;
int64_t t_13 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 17733517589, t_13, l_8);
S_land2_LandSpecies t_14 = ((S_land2_LandSpecies *)d_8)[t_13];
uint8_t t_15 = f__grows_land(t_14, v2, v3, v4);
if ((!t_15)) {
continue;
}
int64_t t_16 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 17733517590, t_16, l_8);
int64_t t_17 = ((S_land2_LandSpecies *)d_8)[t_16].f6;
if ((v8 < ((uint64_t)t_17))) {
return v10;
}
int64_t t_18 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_8, 0)) tn_panic(1, 17733517591, t_18, l_8);
int64_t t_19 = ((S_land2_LandSpecies *)d_8)[t_18].f6;
v8 = (v8 - ((uint64_t)t_19));
}
} else {
for (v9 = 0; v9 < t_6; v9++) {
int32_t t_20;
int32_t t_21 = v1->len;
uint8_t t_22 = (t_21 > 0);
switch (t_22) {
case INT64_C(1):
{
int64_t t_23 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_7, 0)) tn_panic(1, 17733517588, t_23, l_7);
int32_t t_24 = ((int32_t *)d_7)[t_23];
t_20 = t_24;
break;
}
default: {
t_20 = v9;
break;
}
}
v10 = t_20;
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_8, 0)) tn_panic(1, 17733517589, t_25, l_8);
S_land2_LandSpecies t_26 = ((S_land2_LandSpecies *)d_8)[t_25];
uint8_t t_27 = f__grows_land(t_26, v2, v3, v4);
if ((!t_27)) {
continue;
}
int64_t t_28 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_8, 0)) tn_panic(1, 17733517590, t_28, l_8);
int64_t t_29 = ((S_land2_LandSpecies *)d_8)[t_28].f6;
if ((v8 < ((uint64_t)t_29))) {
return v10;
}
int64_t t_30 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_8, 0)) tn_panic(1, 17733517591, t_30, l_8);
int64_t t_31 = ((S_land2_LandSpecies *)d_8)[t_30].f6;
v8 = (v8 - ((uint64_t)t_31));
}

}

return (-1);
}
static inline uint8_t f__grows_land(S_land2_LandSpecies v0, int32_t v1, int32_t v2, int32_t v3) {
int64_t t_1 = v0.f5;
uint8_t t_2 = (((((int64_t)t_1) >> (v1 & 63)) & INT64_C(1)) == INT64_C(1));
if (t_2) {
int32_t t_3 = v0.f7;
t_2 = (v2 >= t_3);
}
uint8_t t_4 = t_2;
if (t_4) {
int32_t t_5 = v0.f8;
t_4 = (v2 <= t_5);
}
uint8_t t_6 = t_4;
if (t_6) {
int32_t t_7 = v0.f9;
t_6 = (v3 <= t_7);
}
return t_6;
}
static inline uint64_t f_line_lattice(int64_t v0) {
uint64_t t_1 = f_mix_trees((((uint64_t)v0) + ((uint64_t)UINT64_C(11400714819323198485))));
return t_1;
}
static inline uint64_t f_row_lattice(int64_t v0) {
uint64_t t_1 = f_mix_trees((((uint64_t)v0) + ((uint64_t)UINT64_C(15111065706836454659))));
return t_1;
}
static inline S_lattice2_Spot f_spot_lattice(int64_t v0, int32_t v1) {
int64_t v2;
int64_t v3;
int64_t v4;
int64_t t_1 = ((int64_t)v1);
if (__builtin_expect(t_1 == 0, 0)) tn_panic(2, 19209912344, 0, 0);
if (__builtin_expect(t_1 == -1 && v0 == INT64_MIN, 0)) tn_panic(3, 19209912344, 0, 0);
v2 = (v0 / t_1);
v3 = (v0 - (v2 * ((int64_t)v1)));
v4 = (v3 >> (63 & 63));
int64_t t_2 = ((v3 + (v4 & ((int64_t)v1))) * INT64_C(65536));
int64_t t_3 = ((int64_t)v1);
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 19209912347, 0, 0);
if (__builtin_expect(t_3 == -1 && t_2 == INT64_MIN, 0)) tn_panic(3, 19209912347, 0, 0);
return ((S_lattice2_Spot){ .f0 = (v2 + v4), .f1 = (t_2 / t_3) });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline float f_shader_fn_length_vec3(S_vec3 v0) {
float t_1 = f_shader_fn_dot_vec3_vec3(v0, v0);
float t_2 = sqrtf(t_1);
return t_2;
}
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct OrbPlant { vec3 local; vec3 up; int32_t kind; float turn; float size; } OrbPlant; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OrbPlant) == 36);
FL_STATIC_ASSERT(FL_ALIGNOF(OrbPlant) == 4);
FL_STATIC_ASSERT(offsetof(OrbPlant, local) == 0);
FL_STATIC_ASSERT(offsetof(OrbPlant, up) == 12);
FL_STATIC_ASSERT(offsetof(OrbPlant, kind) == 24);
FL_STATIC_ASSERT(offsetof(OrbPlant, turn) == 28);
FL_STATIC_ASSERT(offsetof(OrbPlant, size) == 32);
typedef struct OrbWoods { uint64_t seed; uint64_t place; float cover; float size; float sea; } OrbWoods; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(OrbWoods) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(OrbWoods) == 8);
FL_STATIC_ASSERT(offsetof(OrbWoods, seed) == 0);
FL_STATIC_ASSERT(offsetof(OrbWoods, place) == 8);
FL_STATIC_ASSERT(offsetof(OrbWoods, cover) == 16);
FL_STATIC_ASSERT(offsetof(OrbWoods, size) == 20);
FL_STATIC_ASSERT(offsetof(OrbWoods, sea) == 24);
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_OrbPlant
#define FL_TYPE_fl_arr_OrbPlant
typedef struct { OrbPlant *ptr; int64_t len; } fl_arr_OrbPlant;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_OrbPlant) == FL_ALIGNOF(int64_t));
#endif
fl_arr_OrbPlant nemi_fdg_orb_plants(int32_t cells, int32_t k, float radius, fl_arr_f32 heights, fl_arr_f32 corners, fl_arr_u8 flags, OrbWoods woods);
static inline S_planet_plants_OrbWoods fl_in_OrbWoods(OrbWoods v) { S_planet_plants_OrbWoods r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(OrbWoods) == sizeof(S_planet_plants_OrbWoods));
__attribute__((visibility("default"))) fl_arr_OrbPlant nemi_fdg_orb_plants(int32_t fl_a0, int32_t fl_a1, float fl_a2, fl_arr_f32 fl_a3, fl_arr_f32 fl_a4, fl_arr_u8 fl_a5, OrbWoods fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		float q2 = (float)(fl_a2);
		S_planet_plants_OrbWoods q6 = fl_in_OrbWoods(fl_a6);
		int room = tn_lib_room(3);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(uint8_t));
		tn_arr * x = f_orb_plants(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_OrbPlant r = (fl_arr_OrbPlant){ (OrbPlant *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_OrbPlant r;
	memset(&r, 0, sizeof r);
	return r;
}
