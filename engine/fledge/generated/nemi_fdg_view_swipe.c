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
typedef struct S_real_Fix S_real_Fix;
typedef struct S_real_Float S_real_Float;
typedef struct S_region_swipe_Land S_region_swipe_Land;
typedef struct S_region_swipe_SwipeUnit S_region_swipe_SwipeUnit;
typedef struct S_region_swipe_SwipeSource S_region_swipe_SwipeSource;
typedef struct S_region_swipe_SwipeAim S_region_swipe_SwipeAim;
typedef struct S_region_swipe_SwipeArrow S_region_swipe_SwipeArrow;
typedef struct S_region_swipe_SwipeStroke S_region_swipe_SwipeStroke;
typedef struct S_region_swipe__Path S_region_swipe__Path;
typedef struct S_region_swipe__Spot S_region_swipe__Spot;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_mat4 S_mat4;
#if __SIZEOF_POINTER__ == 8
typedef struct S_region_swipe__Shore__065c_n S_region_swipe__Shore__065c_n;
#else
typedef struct S_region_swipe__Shore__ae78868a S_region_swipe__Shore__ae78868a;
#endif
typedef struct S_region_swipe__Rank__a165bd47 S_region_swipe__Rank__a165bd47;
#if __SIZEOF_POINTER__ == 8
typedef struct S_region_swipe__Shore__065c5307_2 S_region_swipe__Shore__065c5307_2;
#else
typedef struct S_region_swipe__Shore__ae78868a_2 S_region_swipe__Shore__ae78868a_2;
#endif
typedef struct S_region_swipe__Rank__98a_n S_region_swipe__Rank__98a_n;
struct S_vec4 { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_vec4) == 16, "layout");
#endif
struct S_mat4 { S_vec4 f0; S_vec4 f1; S_vec4 f2; S_vec4 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_mat4) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_mat4, f3) == 48, "layout");
_Static_assert(sizeof(struct S_mat4) == 64, "layout");
#endif
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_real_Fix { int64_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Fix) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Fix, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Fix) == 8, "layout");
#endif
struct S_real_Float { double f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_real_Float) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_real_Float, f0) == 0, "layout");
_Static_assert(sizeof(struct S_real_Float) == 8, "layout");
#endif
struct S_region_swipe_SwipeUnit { int64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe_SwipeUnit) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeUnit, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeUnit, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeUnit, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeUnit, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeUnit, f4) == 20, "layout");
_Static_assert(sizeof(struct S_region_swipe_SwipeUnit) == 24, "layout");
#endif
struct S_region_swipe_SwipeSource { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe_SwipeSource) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeSource, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeSource, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeSource, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeSource, f3) == 12, "layout");
_Static_assert(sizeof(struct S_region_swipe_SwipeSource) == 16, "layout");
#endif
struct S_region_swipe_SwipeAim { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe_SwipeAim) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeAim, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeAim, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeAim, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeAim, f3) == 12, "layout");
_Static_assert(sizeof(struct S_region_swipe_SwipeAim) == 16, "layout");
#endif
struct S_region_swipe_SwipeArrow { double f0; double f1; S_vec3 f2; S_vec3 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe_SwipeArrow) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeArrow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeArrow, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeArrow, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeArrow, f3) == 28, "layout");
_Static_assert(sizeof(struct S_region_swipe_SwipeArrow) == 40, "layout");
#endif
struct S_region_swipe_SwipeStroke { float f0; float f1; float f2; float f3; float f4; float f5; float f6; int32_t f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe_SwipeStroke) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_SwipeStroke, f7) == 28, "layout");
_Static_assert(sizeof(struct S_region_swipe_SwipeStroke) == 32, "layout");
#endif
struct S_region_swipe__Spot { float f0; float f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe__Spot) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Spot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Spot, f1) == 4, "layout");
_Static_assert(sizeof(struct S_region_swipe__Spot) == 8, "layout");
#endif
struct S_region_swipe__Rank__a165bd47 { S_real_Fix f0; int64_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe__Rank__a165bd47) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__a165bd47, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__a165bd47, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__a165bd47, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__a165bd47, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__a165bd47, f4) == 24, "layout");
_Static_assert(sizeof(struct S_region_swipe__Rank__a165bd47) == 32, "layout");
#endif
struct S_region_swipe__Rank__98a_n { S_real_Float f0; int64_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe__Rank__98a_n) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__98a_n, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__98a_n, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__98a_n, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__98a_n, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Rank__98a_n, f4) == 24, "layout");
_Static_assert(sizeof(struct S_region_swipe__Rank__98a_n) == 32, "layout");
struct S_region_swipe_Land { tn_arr * f2; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_region_swipe_Land) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_Land, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_Land, f0) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe_Land, f1) == 12, "layout");
#else
struct S_region_swipe_Land { int32_t f0; int32_t f1; tn_arr * f2; };
#endif
struct S_region_swipe__Path { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_region_swipe__Path) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Path, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Path, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Path, f2) == 16, "layout");
struct S_region_swipe__Shore__065c_n { tn_arr * f0; tn_arr * f1; };
_Static_assert((sizeof(struct S_region_swipe__Shore__065c_n) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Shore__065c_n, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Shore__065c_n, f1) == 8, "layout");
struct S_region_swipe__Shore__065c5307_2 { tn_arr * f0; tn_arr * f1; };
_Static_assert((sizeof(struct S_region_swipe__Shore__065c5307_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Shore__065c5307_2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_region_swipe__Shore__065c5307_2, f1) == 8, "layout");
#else
struct S_region_swipe__Shore__ae78868a { tn_arr * f0; tn_arr * f1; };
struct S_region_swipe__Shore__ae78868a_2 { tn_arr * f0; tn_arr * f1; };
#endif
#define x_expf expf
#define x_hypotf hypotf
#define x_fdg_math_sin2f fdg_math_sin2f
#define x_fdg_math_cos2f fdg_math_cos2f
static tn_arr * f_joined_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static tn_arr * f_grouped_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, void * v4);
static inline uint8_t f_reaches_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static inline int32_t f_flag_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5);
static tn_arr * f_chosen_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_region_swipe_SwipeAim v9);
static tn_arr * f_chosen_float(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_region_swipe_SwipeAim v9);
static tn_arr * f_strokes_view_swipe(tn_arr * v0, int32_t v1, S_mat4 v2, float v3, float v4, float v5, void * v6);
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1);
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1);
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1);
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1);
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1);
static inline float f_hypotf_region_swipe(float v0, float v1);
static inline float f_expf_region_swipe(float v0);
static inline int32_t f__next_region_swipe(S_region_swipe_Land * v0, int32_t v1, int32_t v2);
static tn_arr * f_joined_region_swipe(S_region_swipe_Land * v0, tn_arr * v1);
static tn_arr * f_grouped_region_swipe(S_region_swipe_Land * v0, tn_arr * v1, void * v2);
static inline uint8_t f_reaches_region_swipe(S_region_swipe_Land * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static void f__side_region_swipe(tn_map * v0, int32_t v1, int32_t v2);
static inline int32_t f_flag_cell(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, int32_t v3);
static S_region_swipe__Path * f__new_path(void);
static inline float f__between_region_swipe(float v0, float v1, float v2);
static inline uint8_t f__on_screen_region_swipe(S_mat4 v0, S_vec3 v1, float v2, float v3, S_region_swipe__Path * v4, int32_t v5);
static inline S_region_swipe__Spot f__at_region_swipe(S_region_swipe__Path * v0, float v1);
static tn_arr * f_strokes_region_swipe(tn_arr * v0, int32_t v1, S_mat4 v2, float v3, float v4, float v5, void * v6);
static void f__arrow_region_swipe(tn_arr * v0, S_region_swipe__Path * v1, float v2, float v3, int32_t v4);
static void f__ring_region_swipe(tn_arr * v0, S_region_swipe__Path * v1, float v2, float v3);
static inline float f_sin2f(float v0);
static inline float f_cos2f(float v0);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1);
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1);
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2);
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1);
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2);
static tn_arr * f_chosen_real_Fix_(S_region_swipe_Land * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_region_swipe_SwipeAim v7, S_real_Fix v8);
static tn_arr * f_chosen_real_Float_(S_region_swipe_Land * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_region_swipe_SwipeAim v7, S_real_Float v8);
#if __SIZEOF_POINTER__ == 8
static void f__outline_real_Fix_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__065c_n * v3, S_real_Fix v4);
static inline S_real_Fix f__nearest_real_Fix__region_swipe(S_region_swipe__Shore__065c_n * v0, S_real_Fix v1, S_real_Fix v2);
#else
static void f__outline_real_Fix_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__ae78868a * v3, S_real_Fix v4);
static inline S_real_Fix f__nearest_real_Fix__region_swipe(S_region_swipe__Shore__ae78868a * v0, S_real_Fix v1, S_real_Fix v2);
#endif
static inline uint8_t f__before_real_Fix__region_swipe(S_region_swipe__Rank__a165bd47 v0, S_region_swipe__Rank__a165bd47 v1);
#if __SIZEOF_POINTER__ == 8
static void f__outline_real_Float_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__065c5307_2 * v3, S_real_Float v4);
static inline S_real_Float f__nearest_real_Float__region_swipe(S_region_swipe__Shore__065c5307_2 * v0, S_real_Float v1, S_real_Float v2);
#else
static void f__outline_real_Float_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__ae78868a_2 * v3, S_real_Float v4);
static inline S_real_Float f__nearest_real_Float__region_swipe(S_region_swipe__Shore__ae78868a_2 * v0, S_real_Float v1, S_real_Float v2);
#endif
static inline uint8_t f__before_real_Float__region_swipe(S_region_swipe__Rank__98a_n v0, S_region_swipe__Rank__98a_n v1);
typedef struct { int64_t none; } c_mesh_reduce_1529;
static inline uint8_t l_mesh_reduce_153(c_mesh_reduce_1529 *c, S_region_swipe__Rank__a165bd47 v29, S_region_swipe__Rank__a165bd47 v30) {
uint8_t t_1 = f__before_real_Fix__region_swipe(v29, v30);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_153, S_region_swipe__Rank__a165bd47, c_mesh_reduce_1529, l_mesh_reduce_153)
typedef struct { int64_t none; } c_mesh_reduce_1530;
static inline uint8_t l_mesh_reduce_154(c_mesh_reduce_1530 *c, S_region_swipe__Rank__98a_n v29, S_region_swipe__Rank__98a_n v30) {
uint8_t t_1 = f__before_real_Float__region_swipe(v29, v30);
uint8_t r = t_1;
return r;
}
TN_SORT_BY(s_mesh_reduce_154, S_region_swipe__Rank__98a_n, c_mesh_reduce_1530, l_mesh_reduce_154)
static tn_arr * f_joined_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
S_region_swipe_Land * t_1 = tn_alloc(sizeof(S_region_swipe_Land));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
tn_arr * t_2 = f_joined_region_swipe(t_1, v3);
return t_2;
}
static tn_arr * f_grouped_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, void * v4) {
S_region_swipe_Land * t_1 = tn_alloc(sizeof(S_region_swipe_Land));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
tn_arr * t_2 = f_grouped_region_swipe(t_1, v3, v4);
return t_2;
}
static inline uint8_t f_reaches_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
S_region_swipe_Land * t_1 = tn_alloc(sizeof(S_region_swipe_Land));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
uint8_t t_2 = f_reaches_region_swipe(t_1, v3, v4, v5);
return t_2;
}
static inline int32_t f_flag_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5) {
S_region_swipe_Land * t_1 = tn_alloc(sizeof(S_region_swipe_Land));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
int32_t t_2 = f_flag_cell(t_1, v3, v4, v5);
return t_2;
}
static tn_arr * f_chosen_view_swipe(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_region_swipe_SwipeAim v9) {
S_region_swipe_Land * t_1 = tn_alloc(sizeof(S_region_swipe_Land));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
tn_arr * t_2 = f_chosen_real_Fix_(t_1, v3, v4, v5, v6, v7, v8, v9, ((S_real_Fix){ .f0 = INT64_C(0) }));
return t_2;
}
static tn_arr * f_chosen_float(int32_t v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, S_region_swipe_SwipeAim v9) {
S_region_swipe_Land * t_1 = tn_alloc(sizeof(S_region_swipe_Land));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
tn_arr * t_2 = f_chosen_real_Float_(t_1, v3, v4, v5, v6, v7, v8, v9, ((S_real_Float){ .f0 = (0.0) }));
return t_2;
}
static tn_arr * f_strokes_view_swipe(tn_arr * v0, int32_t v1, S_mat4 v2, float v3, float v4, float v5, void * v6) {
tn_arr * t_1 = f_strokes_region_swipe(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline S_real_Fix f___real(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 + t_2) });
}
static inline S_real_Fix f___real_n(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return ((S_real_Fix){ .f0 = (t_1 - t_2) });
}
static inline S_real_Fix f___real_n_2(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
tn_i128 t_3 = (((tn_i128)((tn_i128)t_1)) * ((tn_i128)((tn_i128)t_2))) + ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(32768)));
return ((S_real_Fix){ .f0 = ((int64_t)((t_3 >> (16 & 127)))) });
}
static inline uint8_t f___real_n_4(S_real_Fix v0, S_real_Fix v1) {
int64_t t_1 = v0.f0;
int64_t t_2 = v1.f0;
return (t_1 < t_2);
}
static inline S_real_Float f___real_n_5(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 + t_2) });
}
static inline S_real_Float f___real_n_6(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 - t_2) });
}
static inline S_real_Float f___real_n_7(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((S_real_Float){ .f0 = (t_1 * t_2) });
}
static inline uint8_t f___real_n_9(S_real_Float v0, S_real_Float v1) {
double t_1 = v0.f0;
double t_2 = v1.f0;
return ((uint8_t)tn_lt_f64(t_1, t_2));
}
static inline float f_hypotf_region_swipe(float v0, float v1) { return x_hypotf(v0, v1); }
static inline float f_expf_region_swipe(float v0) { return x_expf(v0); }
static inline int32_t f__next_region_swipe(S_region_swipe_Land * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t t_1 = v0->f0;
if (__builtin_expect(t_1 == 0, 0)) tn_panic(2, 16995319823, 0, 0);
if (__builtin_expect(t_1 == -1 && v1 == INT32_MIN, 0)) tn_panic(3, 16995319823, 0, 0);
v3 = (v1 % t_1);
int32_t t_2 = v0->f0;
if (__builtin_expect(t_2 == 0, 0)) tn_panic(2, 16995319824, 0, 0);
if (__builtin_expect(t_2 == -1 && v1 == INT32_MIN, 0)) tn_panic(3, 16995319824, 0, 0);
v4 = (v1 / t_2);
if ((v2 == 0)) {
int32_t t_3;
uint8_t t_4 = (v3 > 0);
switch (t_4) {
case INT64_C(1):
{
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_5), 0)) tn_panic(217, 16995319825, 0, 0);
t_3 = t_5;
break;
}
default: {
t_3 = (-1);
break;
}
}
return t_3;
}
if ((v2 == 1)) {
int32_t t_6;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_7), 0)) tn_panic(217, 16995319826, 0, 0);
int32_t t_8 = v0->f0;
uint8_t t_9 = (t_7 < t_8);
switch (t_9) {
case INT64_C(1):
{
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_10), 0)) tn_panic(217, 16995319826, 0, 0);
t_6 = t_10;
break;
}
default: {
t_6 = (-1);
break;
}
}
return t_6;
}
if ((v2 == 2)) {
int32_t t_11;
uint8_t t_12 = (v4 > 0);
switch (t_12) {
case INT64_C(1):
{
int32_t t_13 = v0->f0;
int32_t t_14; if (__builtin_expect(__builtin_sub_overflow(v1, t_13, &t_14), 0)) tn_panic(217, 16995319827, 0, 0);
t_11 = t_14;
break;
}
default: {
t_11 = (-1);
break;
}
}
return t_11;
}
int32_t t_15;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_16), 0)) tn_panic(217, 16995319828, 0, 0);
int32_t t_17 = v0->f1;
uint8_t t_18 = (t_16 < t_17);
switch (t_18) {
case INT64_C(1):
{
int32_t t_19 = v0->f0;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v1, t_19, &t_20), 0)) tn_panic(217, 16995319828, 0, 0);
t_15 = t_20;
break;
}
default: {
t_15 = (-1);
break;
}
}
return t_15;
}
static tn_arr * f_joined_region_swipe(S_region_swipe_Land * v0, tn_arr * v1) {
tn_arr * v2;
int32_t v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_arr * t_1 = v0->f2;
v2 = t_1;
int32_t t_2 = v2->len;
v3 = t_2;
tn_arr * t_3 = tn_arr_slice(v2, 0, (int64_t)v3, 4, 5163, 16995319835);
v4 = t_3;
tn_arr * t_4 = tn_del_arr_fill(v3, &(uint8_t){ 0 }, 1, 5170, 16995319836);
v5 = t_4;
int32_t t_5 = v3;
int64_t l_6 = v5->len; void *d_6 = (void *)v5->p;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t l_9 = v4->len; void *d_9 = (void *)v4->p;
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v6 = 0; v6 < t_5; v6++) { tn_release(m_10); tn_del_round(dr_11);
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_6, 0)) tn_panic(1, 16995319838, t_12, l_6);
uint8_t t_13 = ((tn_u8 *)d_6)[t_12];
uint8_t t_14 = t_13;
if (!t_14) {
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_7, 0)) tn_panic(1, 16995319838, t_15, l_7);
int32_t t_16 = ((int32_t *)d_7)[t_15];
t_14 = (t_16 < 0);
}
if (t_14) {
continue;
}
int64_t t_17 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_6, 0)) tn_panic(1, 16995319839, t_17, l_6);
((tn_u8 *)d_6)[t_17] = 1;
int64_t t_18 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_8, 0)) tn_panic(1, 16995319840, t_18, l_8);
int32_t t_19 = ((tn_u8 *)d_8)[t_18];
v7 = t_19;
if ((v7 == 0)) {
int64_t t_20 = (int64_t)v6;
int64_t t_21 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_7, 0)) tn_panic(1, 16995319842, t_21, l_7);
int32_t t_22 = ((int32_t *)d_7)[t_21];
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v3, t_22, &t_23), 0)) tn_panic(217, 16995319842, 0, 0);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_9, 0)) tn_panic(1, 16995319842, t_20, l_9);
((int32_t *)d_9)[t_20] = t_23;
continue;
}
tn_arr * t_24 = tn_del_arr_new(0, 1, 4, 5163, 16995319845);
((int32_t *)t_24->p)[0] = v6;
v8 = t_24;
v9 = 0;
for (;;) {
int32_t t_25 = v8->len;
if (!(v9 < t_25)) break;
int64_t t_26 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v8->len, 0)) tn_panic(1, 16995319848, t_26, v8->len);
int32_t t_27 = ((int32_t *)v8->p)[t_26];
v10 = t_27;
int64_t t_28 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_9, 0)) tn_panic(1, 16995319849, t_28, l_9);
((int32_t *)d_9)[t_28] = v6;
{
for (v11 = 0; v11 < 4; v11++) {
int32_t t_29 = f__next_region_swipe(v0, v10, v11);
v12 = t_29;
uint8_t t_30 = (v12 >= 0);
if (t_30) {
int64_t t_31 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_6, 0)) tn_panic(1, 16995319852, t_31, l_6);
uint8_t t_32 = ((tn_u8 *)d_6)[t_31];
t_30 = (!t_32);
}
uint8_t t_33 = t_30;
if (t_33) {
int64_t t_34 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_7, 0)) tn_panic(1, 16995319852, t_34, l_7);
int32_t t_35 = ((int32_t *)d_7)[t_34];
t_33 = (t_35 >= 0);
}
uint8_t t_36 = t_33;
if (t_36) {
int64_t t_37 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_8, 0)) tn_panic(1, 16995319852, t_37, l_8);
int32_t t_38 = ((tn_u8 *)d_8)[t_37];
t_36 = (t_38 == v7);
}
if (t_36) {
int64_t t_39 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_6, 0)) tn_panic(1, 16995319853, t_39, l_6);
((tn_u8 *)d_6)[t_39] = 1;
tn_del_alive(v8, 0, 16995319854);
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, 4);
((int32_t *)v8->p)[v8->len++] = v12;
}
}

}

v9 = (v9 + 1);
}


}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
return v4;
}
static tn_arr * f_grouped_region_swipe(S_region_swipe_Land * v0, tn_arr * v1, void * v2) {
tn_arr * v3;
int32_t v4;
tn_map * v5;
tn_arr * v6;
int32_t v7;
tn_map * v8;
int32_t v9;
int32_t v10;
tn_arr * v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_arr * t_1 = v0->f2;
v3 = t_1;
int32_t t_2 = v3->len;
v4 = t_2;
tn_map * t_3 = tn_map_new(0);
v5 = t_3;
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5163, 16995319869);
v6 = t_4;
int32_t t_5 = v4;
{
for (v7 = 0; v7 < t_5; v7++) {
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 16995319871, t_6, v3->len);
int32_t t_7 = ((int32_t *)v3->p)[t_6];
uint8_t t_8 = (t_7 >= 0);
if (t_8) {
int64_t t_9 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 16995319871, t_9, v3->len);
int32_t t_10 = ((int32_t *)v3->p)[t_9];
uint8_t t_11 = tn_map_find(v5, (int64_t)t_10, 0) != 0;
t_8 = (!t_11);
}
if (t_8) {
int64_t t_12 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16995319872, t_12, v3->len);
int32_t t_13 = ((int32_t *)v3->p)[t_12];
*(int32_t *)tn_map_put(v5, (int64_t)t_13, 0) = v7;
int64_t t_14 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16995319873, t_14, v3->len);
int32_t t_15 = ((int32_t *)v3->p)[t_14];
tn_del_alive(v6, 0, 16995319873);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = t_15;
}
}

}

tn_sort(v6, 4);
tn_map * t_16 = tn_map_new(0);
v8 = t_16;
tn_arr * t_17 = v6;
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) {
v9 = ((int32_t *)t_17->p)[it_17];
int32_t t_18 = *(int32_t *)tn_map_at(v5, (int64_t)v9, 0, 16995319879);
int32_t t_19 = ((int32_t (*)(void *, int32_t))*(void **)v2)(v2, t_18);
v10 = t_19;
int32_t t_20;
uint8_t t_21 = (v10 >= 0);
if (t_21) {
t_21 = (v10 < v4);
}
uint8_t t_22 = t_21;
if (t_22) {
int64_t t_23 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16995319880, t_23, v3->len);
int32_t t_24 = ((int32_t *)v3->p)[t_23];
t_22 = (t_24 >= 0);
}
uint8_t t_25 = t_22;
switch (t_25) {
case INT64_C(1):
{
t_20 = v10;
break;
}
default: {
t_20 = (-1);
break;
}
}
*(int32_t *)tn_map_put(v8, (int64_t)v9, 0) = t_20;
}


int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_26), 0)) tn_panic(217, 16995319882, 0, 0);
tn_arr * t_27 = tn_del_arr_fill(t_26, &(int32_t){ (-1) }, 4, 5163, 16995319882);
v11 = t_27;
int32_t t_28 = v4;
int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
int64_t l_30 = v11->len; void *d_30 = (void *)v11->p;
int64_t l_31 = v1->len; void *d_31 = (void *)v1->p;
int64_t t_32 = v4;
int64_t t_33 = INT64_C(0) + t_32;
int64_t t_34 = v4;
int64_t t_35 = INT64_C(0) + t_34;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_28, l_29) && tn_fits(INT64_C(0), 0, t_28, l_30) && tn_fits_int(t_33, 0, t_28) && tn_fits(t_33, 0, t_28, l_30) && tn_fits_int(t_35, 0, t_28) && tn_fits(t_35, 0, t_28, l_30) && tn_fits(INT64_C(0), 0, t_28, l_31), 1), 1, 1.0)) {
for (v12 = 0; v12 < t_28; v12++) {
int32_t t_36 = ((int32_t *)d_29)[(int64_t)v12];
if ((t_36 < 0)) {
int64_t t_37 = (int64_t)v12;
int32_t t_38 = ((int32_t *)d_29)[(int64_t)v12];
((int32_t *)d_30)[t_37] = t_38;
int64_t t_39 = ((int64_t)v4 + (int64_t)v12);
int32_t t_40 = ((int32_t *)d_29)[(int64_t)v12];
((int32_t *)d_30)[t_39] = t_40;
continue;
}
int32_t t_41 = ((int32_t *)d_29)[(int64_t)v12];
int32_t t_42 = *(int32_t *)tn_map_at(v5, (int64_t)t_41, 0, 16995319889);
v13 = t_42;
int32_t t_43 = ((int32_t *)d_29)[(int64_t)v12];
int32_t t_44 = *(int32_t *)tn_map_at(v8, (int64_t)t_43, 0, 16995319890);
v14 = t_44;
int64_t t_45 = ((int64_t)v4 + (int64_t)v12);
((int32_t *)d_30)[t_45] = v13;
int64_t t_46 = (int64_t)v12;
int32_t t_47;
uint8_t t_48 = (v14 < 0);
if (!t_48) {
int32_t t_49 = v1->len;
uint8_t t_50 = (t_49 == v4);
if (t_50) {
int32_t t_51 = ((tn_u8 *)d_31)[(int64_t)v12];
int64_t t_52 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_31, 0)) tn_panic(1, 16995319892, t_52, l_31);
int32_t t_53 = ((tn_u8 *)d_31)[t_52];
t_50 = (t_51 != t_53);
}
t_48 = t_50;
}
uint8_t t_54 = t_48;
switch (t_54) {
case INT64_C(1):
{
t_47 = v13;
break;
}
default: {
t_47 = v14;
break;
}
}
((int32_t *)d_30)[t_46] = t_47;
}
} else {
for (v12 = 0; v12 < t_28; v12++) {
int64_t t_55 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_29, 0)) tn_panic(1, 16995319884, t_55, l_29);
int32_t t_56 = ((int32_t *)d_29)[t_55];
if ((t_56 < 0)) {
int64_t t_57 = (int64_t)v12;
int64_t t_58 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_29, 0)) tn_panic(1, 16995319885, t_58, l_29);
int32_t t_59 = ((int32_t *)d_29)[t_58];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_30, 0)) tn_panic(1, 16995319885, t_57, l_30);
((int32_t *)d_30)[t_57] = t_59;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v4, v12, &t_60), 0)) tn_panic(217, 16995319886, 0, 0);
int64_t t_61 = (int64_t)t_60;
int64_t t_62 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_29, 0)) tn_panic(1, 16995319886, t_62, l_29);
int32_t t_63 = ((int32_t *)d_29)[t_62];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_30, 0)) tn_panic(1, 16995319886, t_61, l_30);
((int32_t *)d_30)[t_61] = t_63;
continue;
}
int64_t t_64 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_29, 0)) tn_panic(1, 16995319889, t_64, l_29);
int32_t t_65 = ((int32_t *)d_29)[t_64];
int32_t t_66 = *(int32_t *)tn_map_at(v5, (int64_t)t_65, 0, 16995319889);
v13 = t_66;
int64_t t_67 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_29, 0)) tn_panic(1, 16995319890, t_67, l_29);
int32_t t_68 = ((int32_t *)d_29)[t_67];
int32_t t_69 = *(int32_t *)tn_map_at(v8, (int64_t)t_68, 0, 16995319890);
v14 = t_69;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v4, v12, &t_70), 0)) tn_panic(217, 16995319891, 0, 0);
int64_t t_71 = (int64_t)t_70;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_30, 0)) tn_panic(1, 16995319891, t_71, l_30);
((int32_t *)d_30)[t_71] = v13;
int64_t t_72 = (int64_t)v12;
int32_t t_73;
uint8_t t_74 = (v14 < 0);
if (!t_74) {
int32_t t_75 = v1->len;
uint8_t t_76 = (t_75 == v4);
if (t_76) {
int64_t t_77 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_31, 0)) tn_panic(1, 16995319892, t_77, l_31);
int32_t t_78 = ((tn_u8 *)d_31)[t_77];
int64_t t_79 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_31, 0)) tn_panic(1, 16995319892, t_79, l_31);
int32_t t_80 = ((tn_u8 *)d_31)[t_79];
t_76 = (t_78 != t_80);
}
t_74 = t_76;
}
uint8_t t_81 = t_74;
switch (t_81) {
case INT64_C(1):
{
t_73 = v13;
break;
}
default: {
t_73 = v14;
break;
}
}
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_30, 0)) tn_panic(1, 16995319892, t_72, l_30);
((int32_t *)d_30)[t_72] = t_73;
}

}

tn_arr * t_82 = v6;
for (int64_t it_82 = 0; it_82 < t_82->len; it_82++) {
v15 = ((int32_t *)t_82->p)[it_82];
int32_t t_83 = *(int32_t *)tn_map_at(v5, (int64_t)v15, 0, 16995319894);
tn_del_alive(v11, 0, 16995319894);
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, 4);
((int32_t *)v11->p)[v11->len++] = t_83;
}


return v11;
}
static inline uint8_t f_reaches_region_swipe(S_region_swipe_Land * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
tn_map * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_map * v10;
int32_t v11;
tn_map * v12;
tn_arr * v13;
int32_t v14;
int32_t v15;
int32_t v16;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_map * t_2 = tn_map_new(0);
v4 = t_2;
tn_arr * t_3 = v0->f2;
int32_t t_4 = t_3->len;
int32_t t_5 = t_4;
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v5 = 0; v5 < t_5; v5++) { tn_release(m_6); tn_del_round(dr_7);
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16995319902, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
v6 = t_10;
if ((v6 < 0)) {
continue;
}
tn_arr * t_11 = tn_del_arr_new(0, 2, 4, 5163, 16995319904);
((int32_t *)t_11->p)[0] = 1;
((int32_t *)t_11->p)[1] = 3;
tn_arr * t_12 = t_11;
tn_side sv1; tn_side_enter(&sv1);
char *m_13 = tn_mark();
int64_t dr_14 = tn_del_in();
for (int64_t it_12 = 0; it_12 < t_12->len; it_12++) { tn_release(m_13); tn_del_round(dr_14);
v7 = ((int32_t *)t_12->p)[it_12];
int32_t t_15 = f__next_region_swipe(v0, v5, v7);
v8 = t_15;
if ((v8 < 0)) {
continue;
}
tn_arr * t_16 = v0->f2;
int64_t t_17 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16995319907, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
v9 = t_18;
uint8_t t_19 = (v9 < 0);
if (!t_19) {
t_19 = (v6 == v9);
}
if (t_19) {
continue;
}
tn_ks = &sv0; tn_ksd = 0;
f__side_region_swipe(v4, v6, v9);
tn_ks = &sv0; tn_ksd = 0;
f__side_region_swipe(v4, v9, v6);
}
tn_release(m_13); tn_del_round(dr_14);
tn_side_exit(&sv1); tn_del_out(dr_14);
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
tn_map * t_20 = tn_map_new(0);
v10 = t_20;
tn_arr * t_21 = v1;
int32_t t_22 = t_21->len;
for (int64_t it_21 = 0; it_21 < t_22; it_21++) {
v11 = ((int32_t *)t_21->p)[it_21];
*(uint8_t *)tn_map_put(v10, (int64_t)v11, 0) = 1;
}


tn_map * t_23 = tn_map_new(1);
*(uint8_t *)tn_map_put(t_23, (int64_t)v3, 0) = 1;
v12 = t_23;
tn_arr * t_24 = tn_del_arr_new(0, 1, 4, 5163, 16995319916);
((int32_t *)t_24->p)[0] = v3;
v13 = t_24;
v14 = 0;
for (;;) {
int32_t t_25 = v13->len;
if (!(v14 < t_25)) break;
int64_t t_26 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v13->len, 0)) tn_panic(1, 16995319919, t_26, v13->len);
int32_t t_27 = ((int32_t *)v13->p)[t_26];
uint8_t t_28 = tn_map_find(v4, (int64_t)t_27, 0) != 0;
if (t_28) {
int64_t t_29 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v13->len, 0)) tn_panic(1, 16995319920, t_29, v13->len);
int32_t t_30 = ((int32_t *)v13->p)[t_29];
tn_arr * t_31 = *(tn_arr * *)tn_map_at(v4, (int64_t)t_30, 0, 16995319920);
tn_arr * t_32 = t_31;
for (int64_t it_32 = 0; it_32 < t_32->len; it_32++) {
v15 = ((int32_t *)t_32->p)[it_32];
uint8_t t_33 = tn_map_find(v12, (int64_t)v15, 0) != 0;
uint8_t t_34 = (!t_33);
if (t_34) {
uint8_t t_35 = tn_map_find(v10, (int64_t)v15, 0) != 0;
t_34 = t_35;
}
if (t_34) {
*(uint8_t *)tn_map_put(v12, (int64_t)v15, 0) = 1;
tn_del_alive(v13, 0, 16995319923);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 4);
((int32_t *)v13->p)[v13->len++] = v15;
}
}


}
v14 = (v14 + 1);
}


tn_arr * t_36 = v2;
int32_t t_37 = t_36->len;
for (int64_t it_36 = 0; it_36 < t_37; it_36++) {
v16 = ((int32_t *)t_36->p)[it_36];
uint8_t t_38 = tn_map_find(v12, (int64_t)v16, 0) != 0;
if ((!t_38)) {
uint8_t t_39 = 0;
tn_release(mark); tn_del_out(dr_1); return t_39;
}
}


int32_t t_40 = v2->len;
uint8_t t_41 = (t_40 > 0);
tn_release(mark); tn_del_out(dr_1); return t_41;
}
static inline void f__side_region_swipe(tn_map * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = tn_map_find(v0, (int64_t)v1, 0) != 0;
if ((!t_1)) {
tn_arr * t_2 = tn_del_arr_new(ks, 1, 4, 5163, 16995319934);
((int32_t *)t_2->p)[0] = v2;
*(tn_arr * *)tn_map_put_in(v0, (int64_t)v1, 0, ks) = t_2;
} else {
tn_arr * t_3 = *(tn_arr * *)tn_map_at(v0, (int64_t)v1, 0, 16995319935);
v3 = t_3;
int32_t t_4 = v3->len;
int64_t t_5 = ((int64_t)t_4 - (int64_t)1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 16995319936, t_5, v3->len);
int32_t t_6 = ((int32_t *)v3->p)[t_5];
if ((t_6 != v2)) {
tn_del_alive(v3, 0, 16995319936);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
((int32_t *)v3->p)[v3->len++] = v2;
}
}
}
static inline int32_t f_flag_cell(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, int32_t v3) {
float v4;
float v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
float v10;
int32_t v11;
float v12;
float v13;
float v14;
v4 = (0.0f);
v5 = (0.0f);
v6 = 0;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = v1->len;
int32_t t_4 = t_3 < t_2 ? t_3 : t_2;
v7 = t_4;
int32_t t_5 = v7;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
tn_arr *r_7 = v0->f2; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_5, l_7) && tn_fits(INT64_C(0), 0, t_5, l_6) && tn_counts_in(v6, INT64_C(1), 0, t_5), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_5; v8++) {
int32_t t_8 = ((int32_t *)d_7)[(int64_t)v8];
uint8_t t_9 = (t_8 == v2);
if (t_9) {
int32_t t_10 = ((tn_u8 *)d_6)[(int64_t)v8];
t_9 = (t_10 == v3);
}
if (t_9) {
int32_t t_11 = v0->f0;
if (__builtin_expect(t_11 == 0, 0)) tn_panic(2, 16995320078, 0, 0);
v4 = (v4 + (((float)(v8 % t_11)) + (0.5f)));
int32_t t_12 = v0->f0;
if (__builtin_expect(t_12 == 0, 0)) tn_panic(2, 16995320079, 0, 0);
v5 = (v5 + (((float)(v8 / t_12)) + (0.5f)));
v6 = (v6 + 1);
}
}
} else {
for (v8 = 0; v8 < t_5; v8++) {
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16995320077, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
uint8_t t_16 = (t_15 == v2);
if (t_16) {
int64_t t_17 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_6, 0)) tn_panic(1, 16995320077, t_17, l_6);
int32_t t_18 = ((tn_u8 *)d_6)[t_17];
t_16 = (t_18 == v3);
}
if (t_16) {
int32_t t_19 = v0->f0;
if (__builtin_expect(t_19 == 0, 0)) tn_panic(2, 16995320078, 0, 0);
v4 = (v4 + (((float)(v8 % t_19)) + (0.5f)));
int32_t t_20 = v0->f0;
if (__builtin_expect(t_20 == 0, 0)) tn_panic(2, 16995320079, 0, 0);
v5 = (v5 + (((float)(v8 / t_20)) + (0.5f)));
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_21), 0)) tn_panic(217, 16995320080, 0, 0);
v6 = t_21;
}
}

}

if ((v6 == 0)) {
return (-1);
}
v4 = (v4 / ((float)v6));
v5 = (v5 / ((float)v6));
v9 = (-1);
v10 = (1e30f);
int32_t t_22 = v7;
int64_t l_23 = v1->len; void *d_23 = (void *)v1->p;
tn_arr *r_24 = v0->f2; int64_t l_24 = r_24 ? r_24->len : 0; void *d_24 = r_24 ? r_24->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_22, l_24) && tn_fits(INT64_C(0), 0, t_22, l_23), 1), 1, 1.0)) {
for (v11 = 0; v11 < t_22; v11++) {
int32_t t_25 = ((int32_t *)d_24)[(int64_t)v11];
uint8_t t_26 = (t_25 != v2);
if (!t_26) {
int32_t t_27 = ((tn_u8 *)d_23)[(int64_t)v11];
t_26 = (t_27 != v3);
}
if (t_26) {
continue;
}
int32_t t_28 = v0->f0;
if (__builtin_expect(t_28 == 0, 0)) tn_panic(2, 16995320090, 0, 0);
v12 = ((((float)(v11 % t_28)) + (0.5f)) - v4);
int32_t t_29 = v0->f0;
if (__builtin_expect(t_29 == 0, 0)) tn_panic(2, 16995320091, 0, 0);
v13 = ((((float)(v11 / t_29)) + (0.5f)) - v5);
v14 = ((v12 * v12) + (v13 * v13));
if (((uint8_t)tn_lt_f32(v14, v10))) {
v10 = v14;
v9 = v11;
}
}
} else {
for (v11 = 0; v11 < t_22; v11++) {
tn_arr * t_30 = v0->f2;
int64_t t_31 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16995320089, t_31, t_30->len);
int32_t t_32 = ((int32_t *)t_30->p)[t_31];
uint8_t t_33 = (t_32 != v2);
if (!t_33) {
int64_t t_34 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_23, 0)) tn_panic(1, 16995320089, t_34, l_23);
int32_t t_35 = ((tn_u8 *)d_23)[t_34];
t_33 = (t_35 != v3);
}
if (t_33) {
continue;
}
int32_t t_36 = v0->f0;
if (__builtin_expect(t_36 == 0, 0)) tn_panic(2, 16995320090, 0, 0);
v12 = ((((float)(v11 % t_36)) + (0.5f)) - v4);
int32_t t_37 = v0->f0;
if (__builtin_expect(t_37 == 0, 0)) tn_panic(2, 16995320091, 0, 0);
v13 = ((((float)(v11 / t_37)) + (0.5f)) - v5);
v14 = ((v12 * v12) + (v13 * v13));
if (((uint8_t)tn_lt_f32(v14, v10))) {
v10 = v14;
v9 = v11;
}
}

}

return v9;
}
static inline S_region_swipe__Path * f__new_path(void) {
tn_arr * t_1 = tn_del_arr_fill((48 + 1), &(float){ (0.0f) }, 4, 5166, 16995320112);
tn_arr * t_2 = tn_del_arr_fill((48 + 1), &(float){ (0.0f) }, 4, 5166, 16995320112);
tn_arr * t_3 = tn_del_arr_fill((48 + 1), &(float){ (0.0f) }, 4, 5166, 16995320112);
S_region_swipe__Path * t_4 = tn_alloc(sizeof(S_region_swipe__Path));
t_4->f0 = t_1;
t_4->f1 = t_2;
t_4->f2 = t_3;
return t_4;
}
static inline float f__between_region_swipe(float v0, float v1, float v2) {
float t_1;
uint8_t t_2 = ((uint8_t)tn_lt_f32(v0, v1));
switch (t_2) {
case INT64_C(1):
{
t_1 = v1;
break;
}
default: {
float t_3;
uint8_t t_4 = ((uint8_t)tn_lt_f32(v2, v0));
switch (t_4) {
case INT64_C(1):
{
t_3 = v2;
break;
}
default: {
t_3 = v0;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline uint8_t f__on_screen_region_swipe(S_mat4 v0, S_vec3 v1, float v2, float v3, S_region_swipe__Path * v4, int32_t v5) {
S_vec4 v6;
float t_1 = v1.f0;
float t_2 = v1.f1;
float t_3 = v1.f2;
S_vec4 t_4 = f_shader_new_vec4_float_float_float_float(t_1, t_2, t_3, (1.0f));
S_vec4 t_5 = f_shader_mul_mat4_vec4(v0, t_4);
v6 = t_5;
float t_6 = v6.f3;
if ((t_6 <= (0.0001f))) {
return 0;
}
tn_arr * t_7 = v4->f0;
int64_t t_8 = (int64_t)v5;
float t_9 = v6.f0;
float t_10 = v6.f3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16995320121, t_8, t_7->len);
((float *)t_7->p)[t_8] = ((((t_9 / t_10) * (0.5f)) + (0.5f)) * v2);
tn_arr * t_11 = v4->f1;
int64_t t_12 = (int64_t)v5;
float t_13 = v6.f1;
float t_14 = v6.f3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16995320122, t_12, t_11->len);
((float *)t_11->p)[t_12] = (((1.0f) - (((t_13 / t_14) * (0.5f)) + (0.5f))) * v3);
return 1;
}
static inline S_region_swipe__Spot f__at_region_swipe(S_region_swipe__Path * v0, float v1) {
float v2;
int32_t v3;
float v4;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)48;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16995320127, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
float t_4 = f__between_region_swipe(v1, (0.0f), t_3);
v2 = t_4;
v3 = 1;
for (;;) {
uint8_t t_5 = (v3 < 48);
if (t_5) {
tn_arr * t_6 = v0->f2;
int64_t t_7 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16995320129, t_7, t_6->len);
float t_8 = ((float *)t_6->p)[t_7];
t_5 = ((uint8_t)tn_lt_f32(t_8, v2));
}
if (!t_5) break;
v3 = (v3 + 1);
}


tn_arr * t_9 = v0->f2;
int32_t t_10; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_10), 0)) tn_panic(217, 16995320130, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16995320130, t_11, t_9->len);
float t_12 = ((float *)t_9->p)[t_11];
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16995320130, t_14, t_13->len);
float t_15 = ((float *)t_13->p)[t_14];
tn_arr * t_16 = v0->f2;
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_17), 0)) tn_panic(217, 16995320130, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16995320130, t_18, t_16->len);
float t_19 = ((float *)t_16->p)[t_18];
float t_20 = tn_max_f32((0.001f), (t_15 - t_19));
v4 = ((v2 - t_12) / t_20);
tn_arr * t_21 = v0->f0;
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_22), 0)) tn_panic(217, 16995320131, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16995320131, t_23, t_21->len);
float t_24 = ((float *)t_21->p)[t_23];
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16995320131, t_26, t_25->len);
float t_27 = ((float *)t_25->p)[t_26];
tn_arr * t_28 = v0->f0;
int32_t t_29; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_29), 0)) tn_panic(217, 16995320131, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16995320131, t_30, t_28->len);
float t_31 = ((float *)t_28->p)[t_30];
tn_arr * t_32 = v0->f1;
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_33), 0)) tn_panic(217, 16995320131, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16995320131, t_34, t_32->len);
float t_35 = ((float *)t_32->p)[t_34];
tn_arr * t_36 = v0->f1;
int64_t t_37 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16995320131, t_37, t_36->len);
float t_38 = ((float *)t_36->p)[t_37];
tn_arr * t_39 = v0->f1;
int32_t t_40; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_40), 0)) tn_panic(217, 16995320131, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16995320131, t_41, t_39->len);
float t_42 = ((float *)t_39->p)[t_41];
return ((S_region_swipe__Spot){ .f0 = (t_24 + ((t_27 - t_31) * v4)), .f1 = (t_35 + ((t_38 - t_42) * v4)) });
}
static tn_arr * f_strokes_region_swipe(tn_arr * v0, int32_t v1, S_mat4 v2, float v3, float v4, float v5, void * v6) {
tn_arr * v7;
S_region_swipe__Path * v8;
S_region_swipe__Path * v9;
int32_t v10;
S_region_swipe_SwipeArrow v11;
float v12;
float v13;
float v14;
float v15;
float v16;
float v17;
uint8_t v18;
int32_t v19;
float v20;
float v21;
float v22;
float v23;
float v24;
float v25;
tn_arr * t_1 = tn_arr_new(0, sizeof(S_region_swipe_SwipeStroke), 16995320136);
v7 = t_1;
S_region_swipe__Path * t_2 = f__new_path();
v8 = t_2;
S_region_swipe__Path * t_3 = f__new_path();
v9 = t_3;
int32_t t_4 = v0->len;
int32_t t_5 = t_4;
{
for (v10 = 0; v10 < t_5; v10++) {
int64_t t_6 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16995320140, t_6, v0->len);
S_region_swipe_SwipeArrow t_7 = ((S_region_swipe_SwipeArrow *)v0->p)[t_6];
v11 = t_7;
float t_8 = v11.f3.f0;
float t_9 = v11.f2.f0;
v12 = (t_8 - t_9);
float t_10 = v11.f3.f2;
float t_11 = v11.f2.f2;
v13 = (t_10 - t_11);
float t_12 = f_hypotf_region_swipe(v12, v13);
v14 = t_12;
if ((v14 < (0.01f))) {
continue;
}
double t_13 = v11.f1;
double t_14 = tn_max_f64((t_13 / (0.4)), (0.0));
double t_15 = tn_min_f64(t_14, (1.0));
v15 = ((float)t_15);
v16 = ((v15 * v15) * ((3.0f) - ((2.0f) * v15)));
float t_16 = f__between_region_swipe((v14 * (0.22f)), (0.4f), (7.0f));
v17 = t_16;
v18 = 1;
int32_t t_17 = (48 + 1);
{
for (v19 = 0; v19 < t_17; v19++) {
v20 = (((float)v19) / ((float)48));
v21 = (((4.0f) * v20) * ((1.0f) - v20));
float t_18 = v11.f2.f0;
v22 = ((t_18 + (v12 * v20)) - ((v13 * (0.045f)) * v21));
float t_19 = v11.f2.f2;
v23 = ((t_19 + (v13 * v20)) + ((v12 * (0.045f)) * v21));
float t_20 = ((float (*)(void *, float, float))*(void **)v6)(v6, v22, v23);
v24 = t_20;
S_vec3 t_21 = f_shader_new_vec3_float_float_float(v22, (v24 + (0.025f)), v23);
uint8_t t_22 = f__on_screen_region_swipe(v2, t_21, v3, v4, v8, v19);
if ((!t_22)) {
v18 = 0;
}
S_vec3 t_23 = f_shader_new_vec3_float_float_float(v22, ((v24 + (0.3f)) + (v17 * v21)), v23);
uint8_t t_24 = f__on_screen_region_swipe(v2, t_23, v3, v4, v9, v19);
if ((!t_24)) {
v18 = 0;
}
}

}

if ((!v18)) {
continue;
}
f__arrow_region_swipe(v7, v8, (v16 * (0.13f)), v5, 1);
f__arrow_region_swipe(v7, v9, v16, v5, 0);
double t_25 = v11.f0;
double t_26 = tn_max_f64(t_25, (0.0));
double t_27 = tn_min_f64(t_26, (1.4));
v25 = ((float)t_27);
uint8_t t_28 = (v10 < v1);
if (t_28) {
t_28 = (v25 < (0.6f));
}
if (t_28) {
f__ring_region_swipe(v7, v8, (v25 / (0.6f)), v16);
}
}

}

return v7;
}
static void f__arrow_region_swipe(tn_arr * v0, S_region_swipe__Path * v1, float v2, float v3, int32_t v4) {
int32_t v5;
float v6;
float v7;
float v8;
float v9;
S_region_swipe__Spot v10;
int32_t v11;
float v12;
S_region_swipe__Spot v13;
float v14;
float v15;
float v16;
float v17;
S_region_swipe__Spot v18;
float v19;
float v20;
float v21;
float v22;
float v23;
int32_t v24;
float v25;
float v26;
float v27;
float v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = (48 + 1);
int64_t t_2 = 1;
int64_t t_3 = INT64_C(0) - t_2;
int64_t t_4 = 1;
int64_t t_5 = INT64_C(0) - t_4;
int64_t t_6 = 1;
int64_t t_7 = INT64_C(0) - t_6;
{
for (v5 = 1; v5 < t_1; v5++) {
tn_arr * t_8 = v1->f2;
int64_t t_9 = (int64_t)v5;
tn_arr * t_10 = v1->f2;
int64_t t_11 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16995320168, t_11, t_10->len);
float t_12 = ((float *)t_10->p)[t_11];
tn_arr * t_13 = v1->f0;
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16995320168, t_14, t_13->len);
float t_15 = ((float *)t_13->p)[t_14];
tn_arr * t_16 = v1->f0;
int64_t t_17 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16995320168, t_17, t_16->len);
float t_18 = ((float *)t_16->p)[t_17];
tn_arr * t_19 = v1->f1;
int64_t t_20 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16995320168, t_20, t_19->len);
float t_21 = ((float *)t_19->p)[t_20];
tn_arr * t_22 = v1->f1;
int64_t t_23 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16995320168, t_23, t_22->len);
float t_24 = ((float *)t_22->p)[t_23];
float t_25 = f_hypotf_region_swipe((t_15 - t_18), (t_21 - t_24));
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16995320168, t_9, t_8->len);
((float *)t_8->p)[t_9] = (t_12 + t_25);
}

}

tn_arr * t_26 = v1->f2;
int64_t t_27 = (int64_t)48;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16995320169, t_27, t_26->len);
float t_28 = ((float *)t_26->p)[t_27];
v6 = t_28;
if ((v6 < (16.0f))) {
return;
}
float t_29 = tn_min_f32((25.0f), (v6 * (0.3f)));
v7 = t_29;
v8 = (v6 - v7);
float t_30 = tn_min_f32((9.0f), (v6 * (0.12f)));
v9 = t_30;
tn_arr * t_31 = v1->f0;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16995320174, t_32, t_31->len);
float t_33 = ((float *)t_31->p)[t_32];
tn_arr * t_34 = v1->f1;
int64_t t_35 = (int64_t)0;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16995320174, t_35, t_34->len);
float t_36 = ((float *)t_34->p)[t_35];
v10 = ((S_region_swipe__Spot){ .f0 = t_33, .f1 = t_36 });
int32_t t_37 = (48 + 1);
{
for (v11 = 1; v11 < t_37; v11++) {
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16995320176, t_39, t_38->len);
float t_40 = ((float *)t_38->p)[t_39];
float t_41 = tn_min_f32(t_40, v8);
v12 = t_41;
S_region_swipe__Spot t_42 = f__at_region_swipe(v1, v12);
v13 = t_42;
float t_43 = tn_max_f32((1.0f), v8);
v14 = (v12 / t_43);
v15 = (v14 - v3);
float t_44 = f_expf_region_swipe((((- v15) * v15) / (0.012f)));
v16 = (((0.12f) + ((0.22f) * v14)) + ((0.25f) * t_44));
float t_45 = tn_min_f32((1.0f), (v14 * (5.0f)));
v17 = ((0.55f) + ((0.45f) * t_45));
float t_46 = v10.f0;
float t_47 = v10.f1;
float t_48 = v13.f0;
float t_49 = v13.f1;
S_region_swipe_SwipeStroke t_50 = (S_region_swipe_SwipeStroke){ .f0 = t_46, .f1 = t_47, .f2 = t_48, .f3 = t_49, .f4 = (v9 * v17), .f5 = v2, .f6 = v16, .f7 = v4 };
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_region_swipe_SwipeStroke), ks);
((S_region_swipe_SwipeStroke *)v0->p)[v0->len++] = t_50;
v10 = v13;
tn_arr * t_51 = v1->f2;
int64_t t_52 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16995320184, t_52, t_51->len);
float t_53 = ((float *)t_51->p)[t_52];
if ((t_53 >= v8)) {
break;
}
}

}

S_region_swipe__Spot t_54 = f__at_region_swipe(v1, v8);
v18 = t_54;
tn_arr * t_55 = v1->f0;
int64_t t_56 = (int64_t)48;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16995320187, t_56, t_55->len);
float t_57 = ((float *)t_55->p)[t_56];
float t_58 = v18.f0;
v19 = (t_57 - t_58);
tn_arr * t_59 = v1->f1;
int64_t t_60 = (int64_t)48;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 16995320188, t_60, t_59->len);
float t_61 = ((float *)t_59->p)[t_60];
float t_62 = v18.f1;
v20 = (t_61 - t_62);
float t_63 = f_hypotf_region_swipe(v19, v20);
v21 = t_63;
if ((v21 < (0.001f))) {
return;
}
v22 = (v19 / v21);
v23 = (v20 / v21);
{
for (v24 = 0; v24 < 17; v24++) {
v25 = (((float)v24) / (16.0f));
v26 = ((v7 * (0.42f)) * ((1.0f) - v25));
float t_64 = v18.f0;
v27 = (t_64 + (v19 * v25));
float t_65 = v18.f1;
v28 = (t_65 + (v20 * v25));
float t_66;
uint8_t t_67 = (v4 != 0);
switch (t_67) {
case INT64_C(1):
{
t_66 = (0.0f);
break;
}
default: {
t_66 = (1.0f);
break;
}
}
S_region_swipe_SwipeStroke t_68 = (S_region_swipe_SwipeStroke){ .f0 = (v27 - (v23 * v26)), .f1 = (v28 + (v22 * v26)), .f2 = (v27 + (v23 * v26)), .f3 = (v28 - (v22 * v26)), .f4 = ((v21 / (16.0f)) + t_66), .f5 = v2, .f6 = (0.34f), .f7 = v4 };
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_region_swipe_SwipeStroke), ks);
((S_region_swipe_SwipeStroke *)v0->p)[v0->len++] = t_68;
}

}

}
static void f__ring_region_swipe(tn_arr * v0, S_region_swipe__Path * v1, float v2, float v3) {
float v4;
float v5;
float v6;
int32_t v7;
float v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v4 = ((7.0f) + ((18.0f) * v2));
tn_arr * t_1 = v1->f0;
int64_t t_2 = (int64_t)48;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16995320205, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
v5 = t_3;
tn_arr * t_4 = v1->f1;
int64_t t_5 = (int64_t)48;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16995320206, t_5, t_4->len);
float t_6 = ((float *)t_4->p)[t_5];
v6 = t_6;
{
for (v7 = 0; v7 < 24; v7++) {
v8 = ((((float)v7) * (6.2831855f)) / (24.0f));
v9 = ((((float)(v7 + 1)) * (6.2831855f)) / (24.0f));
S_region_swipe_SwipeStroke t_7 = (S_region_swipe_SwipeStroke){ .f0 = (v5 + ((f_cos2f(v8)) * v4)), .f1 = (v6 + ((f_sin2f(v8)) * v4)), .f2 = (v5 + ((f_cos2f(v9)) * v4)), .f3 = (v6 + ((f_sin2f(v9)) * v4)), .f4 = (2.0f), .f5 = ((v3 * ((1.0f) - v2)) * (0.65f)), .f6 = (0.55f), .f7 = 0 };
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, sizeof(S_region_swipe_SwipeStroke), ks);
((S_region_swipe_SwipeStroke *)v0->p)[v0->len++] = t_7;
}

}

}
static inline float f_sin2f(float v0) { return x_fdg_math_sin2f(v0); }
static inline float f_cos2f(float v0) { return x_fdg_math_cos2f(v0); }
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1) {
float t_1 = v0.f0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1.f0;
float t_4 = v1.f1;
float t_5 = v0.f2.f0;
float t_6 = v1.f2;
float t_7 = v0.f3.f0;
float t_8 = v1.f3;
float t_9 = v0.f0.f1;
float t_10 = v1.f0;
float t_11 = v0.f1.f1;
float t_12 = v1.f1;
float t_13 = v0.f2.f1;
float t_14 = v1.f2;
float t_15 = v0.f3.f1;
float t_16 = v1.f3;
float t_17 = v0.f0.f2;
float t_18 = v1.f0;
float t_19 = v0.f1.f2;
float t_20 = v1.f1;
float t_21 = v0.f2.f2;
float t_22 = v1.f2;
float t_23 = v0.f3.f2;
float t_24 = v1.f3;
float t_25 = v0.f0.f3;
float t_26 = v1.f0;
float t_27 = v0.f1.f3;
float t_28 = v1.f1;
float t_29 = v0.f2.f3;
float t_30 = v1.f2;
float t_31 = v0.f3.f3;
float t_32 = v1.f3;
S_vec4 t_33 = (S_vec4){ .f0 = ((((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6)) + (t_7 * t_8)), .f1 = ((((t_9 * t_10) + (t_11 * t_12)) + (t_13 * t_14)) + (t_15 * t_16)), .f2 = ((((t_17 * t_18) + (t_19 * t_20)) + (t_21 * t_22)) + (t_23 * t_24)), .f3 = ((((t_25 * t_26) + (t_27 * t_28)) + (t_29 * t_30)) + (t_31 * t_32)) };
return t_33;
}
static inline S_real_Fix f_whole_real(S_real_Fix v0, int64_t v1) {
return ((S_real_Fix){ .f0 = (v1 * INT64_C(65536)) });
}
static inline S_real_Fix f_ratio_real(S_real_Fix v0, int64_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int64_t t_1;
uint8_t t_2 = (v2 < INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
t_1 = (- v1);
break;
}
default: {
t_1 = v1;
break;
}
}
v3 = (t_1 * INT64_C(65536));
int64_t t_3 = v2 < 0 ? -v2 : v2;
v4 = t_3;
int64_t t_4;
uint8_t t_5 = (v3 >= INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
int64_t t_6 = INT64_C(2);
int64_t t_7 = (v3 + (v4 / t_6));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403545, 0, 0);
if (__builtin_expect(v4 == -1 && t_7 == INT64_MIN, 0)) tn_panic(3, 124000403545, 0, 0);
t_4 = (t_7 / v4);
break;
}
default: {
int64_t t_8 = INT64_C(2);
int64_t t_9 = ((- v3) + (v4 / t_8));
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 124000403545, 0, 0);
if (__builtin_expect(v4 == -1 && t_9 == INT64_MIN, 0)) tn_panic(3, 124000403545, 0, 0);
t_4 = (- (t_9 / v4));
break;
}
}
return ((S_real_Fix){ .f0 = t_4 });
}
static inline S_real_Float f_whole_real_n(S_real_Float v0, int64_t v1) {
return ((S_real_Float){ .f0 = ((double)v1) });
}
static inline S_real_Float f_ratio_real_n(S_real_Float v0, int64_t v1, int64_t v2) {
return ((S_real_Float){ .f0 = (((double)v1) / ((double)v2)) });
}
static tn_arr * f_chosen_real_Fix_(S_region_swipe_Land * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_region_swipe_SwipeAim v7, S_real_Fix v8) {
int32_t v9;
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
#if __SIZEOF_POINTER__ == 8
S_region_swipe__Shore__065c_n * v13;
#else
S_region_swipe__Shore__ae78868a * v13;
#endif
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
S_region_swipe_SwipeSource v22;
tn_arr * v23;
int32_t v24;
int32_t v25;
S_region_swipe_SwipeUnit v26;
S_real_Fix v27;
S_real_Fix v28;
S_region_swipe__Rank__a165bd47 v29;
S_region_swipe__Rank__a165bd47 v30;
int32_t v31;
S_region_swipe__Rank__a165bd47 v32;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
v9 = t_2;
tn_arr * t_3;
int32_t t_4 = v7.f3;
uint8_t t_5 = (t_4 != 0);
switch (t_5) {
case INT64_C(1):
{
t_3 = v1;
break;
}
default: {
tn_arr * t_6 = v0->f2;
t_3 = t_6;
break;
}
}
v10 = t_3;
tn_arr * t_7 = tn_del_arr_fill(v9, &(int32_t){ (-1) }, 4, 5163, 16995319993);
v11 = t_7;
tn_arr * t_8 = tn_del_arr_new(0, 0, 4, 5163, 16995319994);
v12 = t_8;
tn_arr * t_9 = tn_arr_new(0, sizeof(S_real_Fix), 16995319995);
tn_arr * t_10 = tn_arr_new(0, sizeof(S_real_Fix), 16995319995);
#if __SIZEOF_POINTER__ == 8
S_region_swipe__Shore__065c_n * t_11 = tn_alloc(sizeof(S_region_swipe__Shore__065c_n));
#else
S_region_swipe__Shore__ae78868a * t_11 = tn_alloc(sizeof(S_region_swipe__Shore__ae78868a));
#endif
t_11->f0 = t_9;
t_11->f1 = t_10;
v13 = t_11;
int32_t t_12 = v9;
{
for (v14 = 0; v14 < t_12; v14++) {
int64_t t_13 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v10->len, 0)) tn_panic(1, 16995319997, t_13, v10->len);
int32_t t_14 = ((int32_t *)v10->p)[t_13];
int32_t t_15 = v7.f0;
if ((t_14 != t_15)) {
continue;
}
{
for (v15 = 0; v15 < 4; v15++) {
int32_t t_16 = f__next_region_swipe(v0, v14, v15);
v16 = t_16;
uint8_t t_17 = (v16 < 0);
if (!t_17) {
int64_t t_18 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v10->len, 0)) tn_panic(1, 16995320000, t_18, v10->len);
int32_t t_19 = ((int32_t *)v10->p)[t_18];
t_17 = (t_19 < 0);
}
uint8_t t_20 = t_17;
if (!t_20) {
int64_t t_21 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v10->len, 0)) tn_panic(1, 16995320000, t_21, v10->len);
int32_t t_22 = ((int32_t *)v10->p)[t_21];
int32_t t_23 = v7.f0;
t_20 = (t_22 == t_23);
}
if (t_20) {
continue;
}
int32_t t_24 = v7.f3;
if ((t_24 == 0)) {
tn_arr * t_25 = v13->f0;
int32_t t_26 = v0->f0;
int64_t t_27 = ((int64_t)v14);
int64_t t_28 = ((int64_t)t_26);
if (__builtin_expect(t_28 == 0, 0)) tn_panic(2, 16995320002, 0, 0);
int32_t t_29 = v0->f0;
int64_t t_30 = ((int64_t)v16);
int64_t t_31 = ((int64_t)t_29);
if (__builtin_expect(t_31 == 0, 0)) tn_panic(2, 16995320002, 0, 0);
S_real_Fix t_32 = f_ratio_real(v8, ((int64_t)(((t_27 % t_28) + (t_30 % t_31)) + INT64_C(1))), INT64_C(2));
if (__builtin_expect(t_25->len == t_25->cap, 0)) tn_grow(t_25, sizeof(S_real_Fix));
((S_real_Fix *)t_25->p)[t_25->len++] = t_32;
tn_arr * t_33 = v13->f1;
int32_t t_34 = v0->f0;
int64_t t_35 = ((int64_t)v14);
int64_t t_36 = ((int64_t)t_34);
if (__builtin_expect(t_36 == 0, 0)) tn_panic(2, 16995320003, 0, 0);
int32_t t_37 = v0->f0;
int64_t t_38 = ((int64_t)v16);
int64_t t_39 = ((int64_t)t_37);
if (__builtin_expect(t_39 == 0, 0)) tn_panic(2, 16995320003, 0, 0);
S_real_Fix t_40 = f_ratio_real(v8, ((int64_t)(((t_35 / t_36) + (t_38 / t_39)) + INT64_C(1))), INT64_C(2));
if (__builtin_expect(t_33->len == t_33->cap, 0)) tn_grow(t_33, sizeof(S_real_Fix));
((S_real_Fix *)t_33->p)[t_33->len++] = t_40;
}
int32_t t_41 = v2->len;
uint8_t t_42 = (v16 < t_41);
if (t_42) {
int64_t t_43 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16995320005, t_43, v2->len);
int32_t t_44 = ((tn_u8 *)v2->p)[t_43];
t_42 = (t_44 == v3);
}
uint8_t t_45 = t_42;
if (t_45) {
int64_t t_46 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320005, t_46, v11->len);
int32_t t_47 = ((int32_t *)v11->p)[t_46];
t_45 = (t_47 < 0);
}
if (t_45) {
int64_t t_48 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320006, t_48, v11->len);
((int32_t *)v11->p)[t_48] = 0;
tn_del_alive(v12, 0, 16995320007);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((int32_t *)v12->p)[v12->len++] = v16;
}
}

}

}

}

int32_t t_49 = v7.f3;
if ((t_49 != 0)) {
int32_t t_50 = v7.f0;
f__outline_real_Fix_(v0, v10, t_50, v13, v8);
}
v17 = 0;
for (;;) {
int32_t t_51 = v12->len;
if (!(v17 < t_51)) break;
{
for (v18 = 0; v18 < 4; v18++) {
int64_t t_52 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320015, t_52, v12->len);
int32_t t_53 = ((int32_t *)v12->p)[t_52];
int32_t t_54 = f__next_region_swipe(v0, t_53, v18);
v19 = t_54;
uint8_t t_55 = (v19 >= 0);
if (t_55) {
tn_arr * t_56 = v0->f2;
int64_t t_57 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16995320016, t_57, t_56->len);
int32_t t_58 = ((int32_t *)t_56->p)[t_57];
t_55 = (t_58 >= 0);
}
uint8_t t_59 = t_55;
if (t_59) {
int32_t t_60 = v2->len;
t_59 = (v19 < t_60);
}
uint8_t t_61 = t_59;
if (t_61) {
int64_t t_62 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16995320016, t_62, v2->len);
int32_t t_63 = ((tn_u8 *)v2->p)[t_62];
t_61 = (t_63 == v3);
}
uint8_t t_64 = t_61;
if (t_64) {
int64_t t_65 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320016, t_65, v11->len);
int32_t t_66 = ((int32_t *)v11->p)[t_65];
t_64 = (t_66 < 0);
}
if (t_64) {
int64_t t_67 = (int64_t)v19;
int64_t t_68 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320017, t_68, v12->len);
int32_t t_69 = ((int32_t *)v12->p)[t_68];
int64_t t_70 = (int64_t)t_69;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320017, t_70, v11->len);
int32_t t_71 = ((int32_t *)v11->p)[t_70];
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(t_71, 1, &t_72), 0)) tn_panic(217, 16995320017, 0, 0);
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320017, t_67, v11->len);
((int32_t *)v11->p)[t_67] = t_72;
tn_del_alive(v12, 0, 16995320018);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((int32_t *)v12->p)[v12->len++] = v19;
}
}

}

v17 = (v17 + 1);
}


tn_arr * t_73 = tn_del_arr_new(0, 0, 4, 5163, 16995320023);
v20 = t_73;
v21 = 0;
tn_arr * t_74 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_75 = tn_mark();
int64_t dr_76 = tn_del_in();
for (int64_t it_74 = 0; it_74 < t_74->len; it_74++) { tn_release(m_75); tn_del_round(dr_76);
v22 = ((S_region_swipe_SwipeSource *)t_74->p)[it_74];
int32_t t_77 = v22.f0;
int32_t t_78 = v7.f1;
uint8_t t_79 = (t_77 == t_78);
if (!t_79) {
int32_t t_80 = v22.f2;
uint8_t t_81 = (t_80 >= 0);
if (t_81) {
int32_t t_82 = v22.f3;
uint8_t t_83 = (t_82 < 0);
if (!t_83) {
int32_t t_84 = v22.f3;
t_83 = (t_84 >= v9);
}
t_81 = t_83;
}
t_79 = t_81;
}
if (t_79) {
continue;
}
tn_arr * t_85 = tn_arr_new(0, sizeof(S_region_swipe__Rank__a165bd47), 16995320027);
v23 = t_85;
v24 = 0;
int32_t t_86 = v4->len;
int32_t t_87 = t_86;
{
for (v25 = 0; v25 < t_87; v25++) {
int64_t t_88 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v4->len, 0)) tn_panic(1, 16995320030, t_88, v4->len);
S_region_swipe_SwipeUnit t_89 = ((S_region_swipe_SwipeUnit *)v4->p)[t_88];
v26 = t_89;
int32_t t_90 = v26.f1;
int32_t t_91 = v22.f0;
uint8_t t_92 = (t_90 != t_91);
if (!t_92) {
int32_t t_93 = v26.f3;
int32_t t_94 = v7.f0;
t_92 = (t_93 == t_94);
}
uint8_t t_95 = t_92;
if (!t_95) {
int32_t t_96 = v26.f2;
t_95 = (t_96 < 0);
}
uint8_t t_97 = t_95;
if (!t_97) {
int32_t t_98 = v26.f2;
t_97 = (t_98 >= v9);
}
uint8_t t_99 = t_97;
if (!t_99) {
int32_t t_100 = v26.f2;
int64_t t_101 = (int64_t)t_100;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320031, t_101, v11->len);
int32_t t_102 = ((int32_t *)v11->p)[t_101];
t_99 = (t_102 < 0);
}
if (t_99) {
continue;
}
int32_t t_103 = v7.f3;
uint8_t t_104 = (t_103 != 0);
if (t_104) {
int32_t t_105 = v26.f4;
t_104 = (t_105 == 0);
}
uint8_t t_106 = t_104;
if (t_106) {
int32_t t_107 = v26.f2;
int64_t t_108 = (int64_t)t_107;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v1->len, 0)) tn_panic(1, 16995320032, t_108, v1->len);
int32_t t_109 = ((int32_t *)v1->p)[t_108];
int32_t t_110 = v22.f1;
t_106 = (t_109 != t_110);
}
if (t_106) {
continue;
}
int32_t t_111; if (__builtin_expect(__builtin_mul_overflow(v25, 2, &t_111), 0)) tn_panic(217, 16995320033, 0, 0);
int64_t t_112 = (int64_t)t_111;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v5->len, 0)) tn_panic(1, 16995320033, t_112, v5->len);
S_real_Fix t_113 = ((S_real_Fix *)v5->p)[t_112];
int32_t t_114; if (__builtin_expect(__builtin_mul_overflow(v25, 2, &t_114), 0)) tn_panic(217, 16995320033, 0, 0);
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(t_114, 1, &t_115), 0)) tn_panic(217, 16995320033, 0, 0);
int64_t t_116 = (int64_t)t_115;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)v5->len, 0)) tn_panic(1, 16995320033, t_116, v5->len);
S_real_Fix t_117 = ((S_real_Fix *)v5->p)[t_116];
S_real_Fix t_118 = f__nearest_real_Fix__region_swipe(v13, t_113, t_117);
int64_t t_119 = v26.f0;
int32_t t_120 = v26.f2;
int64_t t_121 = (int64_t)t_120;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320033, t_121, v11->len);
int32_t t_122 = ((int32_t *)v11->p)[t_121];
if (__builtin_expect(v23->len == v23->cap, 0)) tn_grow(v23, sizeof(S_region_swipe__Rank__a165bd47));
((S_region_swipe__Rank__a165bd47 *)v23->p)[v23->len++] = ((S_region_swipe__Rank__a165bd47){ .f0 = t_118, .f1 = t_119, .f2 = t_122, .f3 = v25, .f4 = 1 });
int32_t t_123; if (__builtin_expect(__builtin_add_overflow(v24, 1, &t_123), 0)) tn_panic(217, 16995320034, 0, 0);
v24 = t_123;
}

}

int32_t t_124 = v22.f2;
uint8_t t_125 = (t_124 > 0);
if (t_125) {
int32_t t_126 = v22.f3;
int32_t t_127 = v2->len;
t_125 = (t_126 < t_127);
}
uint8_t t_128 = t_125;
if (t_128) {
int32_t t_129 = v22.f3;
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)v2->len, 0)) tn_panic(1, 16995320036, t_130, v2->len);
int32_t t_131 = ((tn_u8 *)v2->p)[t_130];
t_128 = (t_131 == v3);
}
uint8_t t_132 = t_128;
if (t_132) {
int32_t t_133 = v22.f3;
int64_t t_134 = (int64_t)t_133;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320036, t_134, v11->len);
int32_t t_135 = ((int32_t *)v11->p)[t_134];
t_132 = (t_135 >= 0);
}
if (t_132) {
int32_t t_136 = v22.f3;
int32_t t_137 = v0->f0;
int64_t t_138 = ((int64_t)t_136);
int64_t t_139 = ((int64_t)t_137);
if (__builtin_expect(t_139 == 0, 0)) tn_panic(2, 16995320037, 0, 0);
S_real_Fix t_140 = f_ratio_real(v8, ((int64_t)((INT64_C(2) * (t_138 % t_139)) + INT64_C(1))), INT64_C(2));
v27 = t_140;
int32_t t_141 = v22.f3;
int32_t t_142 = v0->f0;
int64_t t_143 = ((int64_t)t_141);
int64_t t_144 = ((int64_t)t_142);
if (__builtin_expect(t_144 == 0, 0)) tn_panic(2, 16995320038, 0, 0);
S_real_Fix t_145 = f_ratio_real(v8, ((int64_t)((INT64_C(2) * (t_143 / t_144)) + INT64_C(1))), INT64_C(2));
v28 = t_145;
S_real_Fix t_146 = f__nearest_real_Fix__region_swipe(v13, v27, v28);
int32_t t_147 = v22.f3;
int64_t t_148 = (int64_t)t_147;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320039, t_148, v11->len);
int32_t t_149 = ((int32_t *)v11->p)[t_148];
int32_t t_150 = v22.f2;
if (__builtin_expect(v23->len == v23->cap, 0)) tn_grow(v23, sizeof(S_region_swipe__Rank__a165bd47));
((S_region_swipe__Rank__a165bd47 *)v23->p)[v23->len++] = ((S_region_swipe__Rank__a165bd47){ .f0 = t_146, .f1 = INT64_C(0), .f2 = t_149, .f3 = (-1), .f4 = t_150 });
int32_t t_151 = v22.f2;
int32_t t_152; if (__builtin_expect(__builtin_add_overflow(v24, t_151, &t_152), 0)) tn_panic(217, 16995320040, 0, 0);
v24 = t_152;
}
c_mesh_reduce_1529 q_153 = { 0 };
s_mesh_reduce_153(&q_153, v23, 1);
int32_t t_154;
uint8_t t_155 = (v24 > 1);
switch (t_155) {
case INT64_C(1):
{
int32_t t_156; if (__builtin_expect(__builtin_sub_overflow(v24, 1, &t_156), 0)) tn_panic(217, 16995320043, 0, 0);
int32_t t_157 = v7.f2;
int32_t t_158; if (__builtin_expect(__builtin_mul_overflow(v24, t_157, &t_158), 0)) tn_panic(217, 16995320043, 0, 0);
int32_t t_159 = (t_158 / 100);
int32_t t_160 = t_159 > 1 ? t_159 : 1;
int32_t t_161 = t_160 < t_156 ? t_160 : t_156;
t_154 = t_161;
break;
}
default: {
t_154 = v24;
break;
}
}
v31 = t_154;
int32_t t_162; if (__builtin_expect(__builtin_add_overflow(v21, v31, &t_162), 0)) tn_panic(217, 16995320044, 0, 0);
v21 = t_162;
tn_arr * t_163 = v23;
for (int64_t it_163 = 0; it_163 < t_163->len; it_163++) {
v32 = ((S_region_swipe__Rank__a165bd47 *)t_163->p)[it_163];
if ((v31 == 0)) {
break;
}
int32_t t_164 = v32.f3;
if ((t_164 >= 0)) {
int32_t t_165 = v32.f3;
tn_del_alive(v20, 0, 16995320047);
if (__builtin_expect(v20->len == v20->cap, 0)) tn_grow_in(v20, 4, &sv0);
((int32_t *)v20->p)[v20->len++] = t_165;
}
int32_t t_166 = v32.f4;
int32_t t_167 = t_166 < v31 ? t_166 : v31;
int32_t t_168; if (__builtin_expect(__builtin_sub_overflow(v31, t_167, &t_168), 0)) tn_panic(217, 16995320048, 0, 0);
v31 = t_168;
}


}
tn_release(m_75); tn_del_round(dr_76);
tn_side_exit(&sv0); tn_del_out(dr_76);
tn_del_alive(v20, 0, 16995320051);
if (__builtin_expect(v20->len == v20->cap, 0)) tn_grow(v20, 4);
((int32_t *)v20->p)[v20->len++] = v21;
return v20;
}
static tn_arr * f_chosen_real_Float_(S_region_swipe_Land * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, S_region_swipe_SwipeAim v7, S_real_Float v8) {
int32_t v9;
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
#if __SIZEOF_POINTER__ == 8
S_region_swipe__Shore__065c5307_2 * v13;
#else
S_region_swipe__Shore__ae78868a_2 * v13;
#endif
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
S_region_swipe_SwipeSource v22;
tn_arr * v23;
int32_t v24;
int32_t v25;
S_region_swipe_SwipeUnit v26;
S_real_Float v27;
S_real_Float v28;
S_region_swipe__Rank__98a_n v29;
S_region_swipe__Rank__98a_n v30;
int32_t v31;
S_region_swipe__Rank__98a_n v32;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
v9 = t_2;
tn_arr * t_3;
int32_t t_4 = v7.f3;
uint8_t t_5 = (t_4 != 0);
switch (t_5) {
case INT64_C(1):
{
t_3 = v1;
break;
}
default: {
tn_arr * t_6 = v0->f2;
t_3 = t_6;
break;
}
}
v10 = t_3;
tn_arr * t_7 = tn_del_arr_fill(v9, &(int32_t){ (-1) }, 4, 5163, 16995319993);
v11 = t_7;
tn_arr * t_8 = tn_del_arr_new(0, 0, 4, 5163, 16995319994);
v12 = t_8;
tn_arr * t_9 = tn_arr_new(0, sizeof(S_real_Float), 16995319995);
tn_arr * t_10 = tn_arr_new(0, sizeof(S_real_Float), 16995319995);
#if __SIZEOF_POINTER__ == 8
S_region_swipe__Shore__065c5307_2 * t_11 = tn_alloc(sizeof(S_region_swipe__Shore__065c5307_2));
#else
S_region_swipe__Shore__ae78868a_2 * t_11 = tn_alloc(sizeof(S_region_swipe__Shore__ae78868a_2));
#endif
t_11->f0 = t_9;
t_11->f1 = t_10;
v13 = t_11;
int32_t t_12 = v9;
{
for (v14 = 0; v14 < t_12; v14++) {
int64_t t_13 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v10->len, 0)) tn_panic(1, 16995319997, t_13, v10->len);
int32_t t_14 = ((int32_t *)v10->p)[t_13];
int32_t t_15 = v7.f0;
if ((t_14 != t_15)) {
continue;
}
{
for (v15 = 0; v15 < 4; v15++) {
int32_t t_16 = f__next_region_swipe(v0, v14, v15);
v16 = t_16;
uint8_t t_17 = (v16 < 0);
if (!t_17) {
int64_t t_18 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v10->len, 0)) tn_panic(1, 16995320000, t_18, v10->len);
int32_t t_19 = ((int32_t *)v10->p)[t_18];
t_17 = (t_19 < 0);
}
uint8_t t_20 = t_17;
if (!t_20) {
int64_t t_21 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v10->len, 0)) tn_panic(1, 16995320000, t_21, v10->len);
int32_t t_22 = ((int32_t *)v10->p)[t_21];
int32_t t_23 = v7.f0;
t_20 = (t_22 == t_23);
}
if (t_20) {
continue;
}
int32_t t_24 = v7.f3;
if ((t_24 == 0)) {
tn_arr * t_25 = v13->f0;
int32_t t_26 = v0->f0;
int64_t t_27 = ((int64_t)v14);
int64_t t_28 = ((int64_t)t_26);
if (__builtin_expect(t_28 == 0, 0)) tn_panic(2, 16995320002, 0, 0);
int32_t t_29 = v0->f0;
int64_t t_30 = ((int64_t)v16);
int64_t t_31 = ((int64_t)t_29);
if (__builtin_expect(t_31 == 0, 0)) tn_panic(2, 16995320002, 0, 0);
S_real_Float t_32 = f_ratio_real_n(v8, ((int64_t)(((t_27 % t_28) + (t_30 % t_31)) + INT64_C(1))), INT64_C(2));
if (__builtin_expect(t_25->len == t_25->cap, 0)) tn_grow(t_25, sizeof(S_real_Float));
((S_real_Float *)t_25->p)[t_25->len++] = t_32;
tn_arr * t_33 = v13->f1;
int32_t t_34 = v0->f0;
int64_t t_35 = ((int64_t)v14);
int64_t t_36 = ((int64_t)t_34);
if (__builtin_expect(t_36 == 0, 0)) tn_panic(2, 16995320003, 0, 0);
int32_t t_37 = v0->f0;
int64_t t_38 = ((int64_t)v16);
int64_t t_39 = ((int64_t)t_37);
if (__builtin_expect(t_39 == 0, 0)) tn_panic(2, 16995320003, 0, 0);
S_real_Float t_40 = f_ratio_real_n(v8, ((int64_t)(((t_35 / t_36) + (t_38 / t_39)) + INT64_C(1))), INT64_C(2));
if (__builtin_expect(t_33->len == t_33->cap, 0)) tn_grow(t_33, sizeof(S_real_Float));
((S_real_Float *)t_33->p)[t_33->len++] = t_40;
}
int32_t t_41 = v2->len;
uint8_t t_42 = (v16 < t_41);
if (t_42) {
int64_t t_43 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16995320005, t_43, v2->len);
int32_t t_44 = ((tn_u8 *)v2->p)[t_43];
t_42 = (t_44 == v3);
}
uint8_t t_45 = t_42;
if (t_45) {
int64_t t_46 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320005, t_46, v11->len);
int32_t t_47 = ((int32_t *)v11->p)[t_46];
t_45 = (t_47 < 0);
}
if (t_45) {
int64_t t_48 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320006, t_48, v11->len);
((int32_t *)v11->p)[t_48] = 0;
tn_del_alive(v12, 0, 16995320007);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((int32_t *)v12->p)[v12->len++] = v16;
}
}

}

}

}

int32_t t_49 = v7.f3;
if ((t_49 != 0)) {
int32_t t_50 = v7.f0;
f__outline_real_Float_(v0, v10, t_50, v13, v8);
}
v17 = 0;
for (;;) {
int32_t t_51 = v12->len;
if (!(v17 < t_51)) break;
{
for (v18 = 0; v18 < 4; v18++) {
int64_t t_52 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320015, t_52, v12->len);
int32_t t_53 = ((int32_t *)v12->p)[t_52];
int32_t t_54 = f__next_region_swipe(v0, t_53, v18);
v19 = t_54;
uint8_t t_55 = (v19 >= 0);
if (t_55) {
tn_arr * t_56 = v0->f2;
int64_t t_57 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16995320016, t_57, t_56->len);
int32_t t_58 = ((int32_t *)t_56->p)[t_57];
t_55 = (t_58 >= 0);
}
uint8_t t_59 = t_55;
if (t_59) {
int32_t t_60 = v2->len;
t_59 = (v19 < t_60);
}
uint8_t t_61 = t_59;
if (t_61) {
int64_t t_62 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16995320016, t_62, v2->len);
int32_t t_63 = ((tn_u8 *)v2->p)[t_62];
t_61 = (t_63 == v3);
}
uint8_t t_64 = t_61;
if (t_64) {
int64_t t_65 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320016, t_65, v11->len);
int32_t t_66 = ((int32_t *)v11->p)[t_65];
t_64 = (t_66 < 0);
}
if (t_64) {
int64_t t_67 = (int64_t)v19;
int64_t t_68 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v12->len, 0)) tn_panic(1, 16995320017, t_68, v12->len);
int32_t t_69 = ((int32_t *)v12->p)[t_68];
int64_t t_70 = (int64_t)t_69;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320017, t_70, v11->len);
int32_t t_71 = ((int32_t *)v11->p)[t_70];
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(t_71, 1, &t_72), 0)) tn_panic(217, 16995320017, 0, 0);
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320017, t_67, v11->len);
((int32_t *)v11->p)[t_67] = t_72;
tn_del_alive(v12, 0, 16995320018);
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
((int32_t *)v12->p)[v12->len++] = v19;
}
}

}

v17 = (v17 + 1);
}


tn_arr * t_73 = tn_del_arr_new(0, 0, 4, 5163, 16995320023);
v20 = t_73;
v21 = 0;
tn_arr * t_74 = v6;
tn_side sv0; tn_side_enter(&sv0);
char *m_75 = tn_mark();
int64_t dr_76 = tn_del_in();
for (int64_t it_74 = 0; it_74 < t_74->len; it_74++) { tn_release(m_75); tn_del_round(dr_76);
v22 = ((S_region_swipe_SwipeSource *)t_74->p)[it_74];
int32_t t_77 = v22.f0;
int32_t t_78 = v7.f1;
uint8_t t_79 = (t_77 == t_78);
if (!t_79) {
int32_t t_80 = v22.f2;
uint8_t t_81 = (t_80 >= 0);
if (t_81) {
int32_t t_82 = v22.f3;
uint8_t t_83 = (t_82 < 0);
if (!t_83) {
int32_t t_84 = v22.f3;
t_83 = (t_84 >= v9);
}
t_81 = t_83;
}
t_79 = t_81;
}
if (t_79) {
continue;
}
tn_arr * t_85 = tn_arr_new(0, sizeof(S_region_swipe__Rank__98a_n), 16995320027);
v23 = t_85;
v24 = 0;
int32_t t_86 = v4->len;
int32_t t_87 = t_86;
{
for (v25 = 0; v25 < t_87; v25++) {
int64_t t_88 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v4->len, 0)) tn_panic(1, 16995320030, t_88, v4->len);
S_region_swipe_SwipeUnit t_89 = ((S_region_swipe_SwipeUnit *)v4->p)[t_88];
v26 = t_89;
int32_t t_90 = v26.f1;
int32_t t_91 = v22.f0;
uint8_t t_92 = (t_90 != t_91);
if (!t_92) {
int32_t t_93 = v26.f3;
int32_t t_94 = v7.f0;
t_92 = (t_93 == t_94);
}
uint8_t t_95 = t_92;
if (!t_95) {
int32_t t_96 = v26.f2;
t_95 = (t_96 < 0);
}
uint8_t t_97 = t_95;
if (!t_97) {
int32_t t_98 = v26.f2;
t_97 = (t_98 >= v9);
}
uint8_t t_99 = t_97;
if (!t_99) {
int32_t t_100 = v26.f2;
int64_t t_101 = (int64_t)t_100;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320031, t_101, v11->len);
int32_t t_102 = ((int32_t *)v11->p)[t_101];
t_99 = (t_102 < 0);
}
if (t_99) {
continue;
}
int32_t t_103 = v7.f3;
uint8_t t_104 = (t_103 != 0);
if (t_104) {
int32_t t_105 = v26.f4;
t_104 = (t_105 == 0);
}
uint8_t t_106 = t_104;
if (t_106) {
int32_t t_107 = v26.f2;
int64_t t_108 = (int64_t)t_107;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v1->len, 0)) tn_panic(1, 16995320032, t_108, v1->len);
int32_t t_109 = ((int32_t *)v1->p)[t_108];
int32_t t_110 = v22.f1;
t_106 = (t_109 != t_110);
}
if (t_106) {
continue;
}
int32_t t_111; if (__builtin_expect(__builtin_mul_overflow(v25, 2, &t_111), 0)) tn_panic(217, 16995320033, 0, 0);
int64_t t_112 = (int64_t)t_111;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v5->len, 0)) tn_panic(1, 16995320033, t_112, v5->len);
S_real_Float t_113 = ((S_real_Float *)v5->p)[t_112];
int32_t t_114; if (__builtin_expect(__builtin_mul_overflow(v25, 2, &t_114), 0)) tn_panic(217, 16995320033, 0, 0);
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(t_114, 1, &t_115), 0)) tn_panic(217, 16995320033, 0, 0);
int64_t t_116 = (int64_t)t_115;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)v5->len, 0)) tn_panic(1, 16995320033, t_116, v5->len);
S_real_Float t_117 = ((S_real_Float *)v5->p)[t_116];
S_real_Float t_118 = f__nearest_real_Float__region_swipe(v13, t_113, t_117);
int64_t t_119 = v26.f0;
int32_t t_120 = v26.f2;
int64_t t_121 = (int64_t)t_120;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320033, t_121, v11->len);
int32_t t_122 = ((int32_t *)v11->p)[t_121];
if (__builtin_expect(v23->len == v23->cap, 0)) tn_grow(v23, sizeof(S_region_swipe__Rank__98a_n));
((S_region_swipe__Rank__98a_n *)v23->p)[v23->len++] = ((S_region_swipe__Rank__98a_n){ .f0 = t_118, .f1 = t_119, .f2 = t_122, .f3 = v25, .f4 = 1 });
int32_t t_123; if (__builtin_expect(__builtin_add_overflow(v24, 1, &t_123), 0)) tn_panic(217, 16995320034, 0, 0);
v24 = t_123;
}

}

int32_t t_124 = v22.f2;
uint8_t t_125 = (t_124 > 0);
if (t_125) {
int32_t t_126 = v22.f3;
int32_t t_127 = v2->len;
t_125 = (t_126 < t_127);
}
uint8_t t_128 = t_125;
if (t_128) {
int32_t t_129 = v22.f3;
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)v2->len, 0)) tn_panic(1, 16995320036, t_130, v2->len);
int32_t t_131 = ((tn_u8 *)v2->p)[t_130];
t_128 = (t_131 == v3);
}
uint8_t t_132 = t_128;
if (t_132) {
int32_t t_133 = v22.f3;
int64_t t_134 = (int64_t)t_133;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320036, t_134, v11->len);
int32_t t_135 = ((int32_t *)v11->p)[t_134];
t_132 = (t_135 >= 0);
}
if (t_132) {
int32_t t_136 = v22.f3;
int32_t t_137 = v0->f0;
int64_t t_138 = ((int64_t)t_136);
int64_t t_139 = ((int64_t)t_137);
if (__builtin_expect(t_139 == 0, 0)) tn_panic(2, 16995320037, 0, 0);
S_real_Float t_140 = f_ratio_real_n(v8, ((int64_t)((INT64_C(2) * (t_138 % t_139)) + INT64_C(1))), INT64_C(2));
v27 = t_140;
int32_t t_141 = v22.f3;
int32_t t_142 = v0->f0;
int64_t t_143 = ((int64_t)t_141);
int64_t t_144 = ((int64_t)t_142);
if (__builtin_expect(t_144 == 0, 0)) tn_panic(2, 16995320038, 0, 0);
S_real_Float t_145 = f_ratio_real_n(v8, ((int64_t)((INT64_C(2) * (t_143 / t_144)) + INT64_C(1))), INT64_C(2));
v28 = t_145;
S_real_Float t_146 = f__nearest_real_Float__region_swipe(v13, v27, v28);
int32_t t_147 = v22.f3;
int64_t t_148 = (int64_t)t_147;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)v11->len, 0)) tn_panic(1, 16995320039, t_148, v11->len);
int32_t t_149 = ((int32_t *)v11->p)[t_148];
int32_t t_150 = v22.f2;
if (__builtin_expect(v23->len == v23->cap, 0)) tn_grow(v23, sizeof(S_region_swipe__Rank__98a_n));
((S_region_swipe__Rank__98a_n *)v23->p)[v23->len++] = ((S_region_swipe__Rank__98a_n){ .f0 = t_146, .f1 = INT64_C(0), .f2 = t_149, .f3 = (-1), .f4 = t_150 });
int32_t t_151 = v22.f2;
int32_t t_152; if (__builtin_expect(__builtin_add_overflow(v24, t_151, &t_152), 0)) tn_panic(217, 16995320040, 0, 0);
v24 = t_152;
}
c_mesh_reduce_1530 q_153 = { 0 };
s_mesh_reduce_154(&q_153, v23, 1);
int32_t t_154;
uint8_t t_155 = (v24 > 1);
switch (t_155) {
case INT64_C(1):
{
int32_t t_156; if (__builtin_expect(__builtin_sub_overflow(v24, 1, &t_156), 0)) tn_panic(217, 16995320043, 0, 0);
int32_t t_157 = v7.f2;
int32_t t_158; if (__builtin_expect(__builtin_mul_overflow(v24, t_157, &t_158), 0)) tn_panic(217, 16995320043, 0, 0);
int32_t t_159 = (t_158 / 100);
int32_t t_160 = t_159 > 1 ? t_159 : 1;
int32_t t_161 = t_160 < t_156 ? t_160 : t_156;
t_154 = t_161;
break;
}
default: {
t_154 = v24;
break;
}
}
v31 = t_154;
int32_t t_162; if (__builtin_expect(__builtin_add_overflow(v21, v31, &t_162), 0)) tn_panic(217, 16995320044, 0, 0);
v21 = t_162;
tn_arr * t_163 = v23;
for (int64_t it_163 = 0; it_163 < t_163->len; it_163++) {
v32 = ((S_region_swipe__Rank__98a_n *)t_163->p)[it_163];
if ((v31 == 0)) {
break;
}
int32_t t_164 = v32.f3;
if ((t_164 >= 0)) {
int32_t t_165 = v32.f3;
tn_del_alive(v20, 0, 16995320047);
if (__builtin_expect(v20->len == v20->cap, 0)) tn_grow_in(v20, 4, &sv0);
((int32_t *)v20->p)[v20->len++] = t_165;
}
int32_t t_166 = v32.f4;
int32_t t_167 = t_166 < v31 ? t_166 : v31;
int32_t t_168; if (__builtin_expect(__builtin_sub_overflow(v31, t_167, &t_168), 0)) tn_panic(217, 16995320048, 0, 0);
v31 = t_168;
}


}
tn_release(m_75); tn_del_round(dr_76);
tn_side_exit(&sv0); tn_del_out(dr_76);
tn_del_alive(v20, 0, 16995320051);
if (__builtin_expect(v20->len == v20->cap, 0)) tn_grow(v20, 4);
((int32_t *)v20->p)[v20->len++] = v21;
return v20;
}
#if __SIZEOF_POINTER__ == 8
static void f__outline_real_Fix_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__065c_n * v3, S_real_Fix v4) {
#else
static void f__outline_real_Fix_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__ae78868a * v3, S_real_Fix v4) {
#endif
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v5 = 0; v5 < t_3; v5++) {
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16995320058, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
if ((t_5 != v2)) {
continue;
}
{
for (v6 = 0; v6 < 4; v6++) {
int32_t t_6 = f__next_region_swipe(v0, v5, v6);
v7 = t_6;
uint8_t t_7 = (v7 >= 0);
if (t_7) {
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16995320061, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
t_7 = (t_9 == v2);
}
if (t_7) {
continue;
}
int32_t t_10;
uint8_t t_11 = (v6 == 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = (-1);
break;
}
default: {
int32_t t_12;
uint8_t t_13 = (v6 == 1);
switch (t_13) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 0;
break;
}
}
t_10 = t_12;
break;
}
}
v8 = t_10;
int32_t t_14;
uint8_t t_15 = (v6 == 2);
switch (t_15) {
case INT64_C(1):
{
t_14 = (-1);
break;
}
default: {
int32_t t_16;
uint8_t t_17 = (v6 == 3);
switch (t_17) {
case INT64_C(1):
{
t_16 = 1;
break;
}
default: {
t_16 = 0;
break;
}
}
t_14 = t_16;
break;
}
}
v9 = t_14;
tn_arr * t_18 = v3->f0;
int32_t t_19 = v0->f0;
int64_t t_20 = ((int64_t)v5);
int64_t t_21 = ((int64_t)t_19);
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 16995320064, 0, 0);
S_real_Fix t_22 = f_ratio_real(v4, ((int64_t)(((INT64_C(2) * (t_20 % t_21)) + INT64_C(1)) + ((int64_t)v8))), INT64_C(2));
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow_in(t_18, sizeof(S_real_Fix), ks);
((S_real_Fix *)t_18->p)[t_18->len++] = t_22;
tn_arr * t_23 = v3->f1;
int32_t t_24 = v0->f0;
int64_t t_25 = ((int64_t)v5);
int64_t t_26 = ((int64_t)t_24);
if (__builtin_expect(t_26 == 0, 0)) tn_panic(2, 16995320065, 0, 0);
S_real_Fix t_27 = f_ratio_real(v4, ((int64_t)(((INT64_C(2) * (t_25 / t_26)) + INT64_C(1)) + ((int64_t)v9))), INT64_C(2));
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, sizeof(S_real_Fix), ks);
((S_real_Fix *)t_23->p)[t_23->len++] = t_27;
}

}

}

}

}
#if __SIZEOF_POINTER__ == 8
static inline S_real_Fix f__nearest_real_Fix__region_swipe(S_region_swipe__Shore__065c_n * v0, S_real_Fix v1, S_real_Fix v2) {
#else
static inline S_real_Fix f__nearest_real_Fix__region_swipe(S_region_swipe__Shore__ae78868a * v0, S_real_Fix v1, S_real_Fix v2) {
#endif
S_real_Fix v3;
int32_t v4;
S_real_Fix v5;
S_real_Fix v6;
S_real_Fix v7;
S_real_Fix t_1 = f_whole_real(v1, INT64_C(1000000));
v3 = t_1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
tn_arr *r_5 = v0->f0; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
tn_arr *r_6 = v0->f1; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_4; v4++) {
S_real_Fix t_7 = ((S_real_Fix *)d_5)[(int64_t)v4];
S_real_Fix t_8 = f___real_n(t_7, v1);
v5 = t_8;
S_real_Fix t_9 = ((S_real_Fix *)d_6)[(int64_t)v4];
S_real_Fix t_10 = f___real_n(t_9, v2);
v6 = t_10;
S_real_Fix t_11 = f___real_n_2(v5, v5);
S_real_Fix t_12 = f___real_n_2(v6, v6);
S_real_Fix t_13 = f___real(t_11, t_12);
v7 = t_13;
uint8_t t_14 = f___real_n_4(v7, v3);
if (t_14) {
v3 = v7;
}
}
} else {
for (v4 = 0; v4 < t_4; v4++) {
tn_arr * t_15 = v0->f0;
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16995319970, t_16, t_15->len);
S_real_Fix t_17 = ((S_real_Fix *)t_15->p)[t_16];
S_real_Fix t_18 = f___real_n(t_17, v1);
v5 = t_18;
tn_arr * t_19 = v0->f1;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16995319971, t_20, t_19->len);
S_real_Fix t_21 = ((S_real_Fix *)t_19->p)[t_20];
S_real_Fix t_22 = f___real_n(t_21, v2);
v6 = t_22;
S_real_Fix t_23 = f___real_n_2(v5, v5);
S_real_Fix t_24 = f___real_n_2(v6, v6);
S_real_Fix t_25 = f___real(t_23, t_24);
v7 = t_25;
uint8_t t_26 = f___real_n_4(v7, v3);
if (t_26) {
v3 = v7;
}
}

}

return v3;
}
static inline uint8_t f__before_real_Fix__region_swipe(S_region_swipe__Rank__a165bd47 v0, S_region_swipe__Rank__a165bd47 v1) {
int32_t t_1 = v0.f2;
int32_t t_2 = v1.f2;
if ((t_1 != t_2)) {
int32_t t_3 = v0.f2;
int32_t t_4 = v1.f2;
return (t_3 < t_4);
}
S_real_Fix t_5 = v0.f0;
S_real_Fix t_6 = v1.f0;
uint8_t t_7 = f___real_n_4(t_5, t_6);
if (t_7) {
return 1;
}
S_real_Fix t_8 = v1.f0;
S_real_Fix t_9 = v0.f0;
uint8_t t_10 = f___real_n_4(t_8, t_9);
if (t_10) {
return 0;
}
int32_t t_11 = v0.f3;
uint8_t t_12 = (t_11 < 0);
if (!t_12) {
int32_t t_13 = v1.f3;
t_12 = (t_13 < 0);
}
if (t_12) {
int32_t t_14 = v1.f3;
return (t_14 >= 0);
}
int64_t t_15 = v0.f1;
int64_t t_16 = v1.f1;
return (((uint64_t)t_15) < ((uint64_t)t_16));
}
#if __SIZEOF_POINTER__ == 8
static void f__outline_real_Float_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__065c5307_2 * v3, S_real_Float v4) {
#else
static void f__outline_real_Float_(S_region_swipe_Land * v0, tn_arr * v1, int32_t v2, S_region_swipe__Shore__ae78868a_2 * v3, S_real_Float v4) {
#endif
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v5 = 0; v5 < t_3; v5++) {
int64_t t_4 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16995320058, t_4, v1->len);
int32_t t_5 = ((int32_t *)v1->p)[t_4];
if ((t_5 != v2)) {
continue;
}
{
for (v6 = 0; v6 < 4; v6++) {
int32_t t_6 = f__next_region_swipe(v0, v5, v6);
v7 = t_6;
uint8_t t_7 = (v7 >= 0);
if (t_7) {
int64_t t_8 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16995320061, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
t_7 = (t_9 == v2);
}
if (t_7) {
continue;
}
int32_t t_10;
uint8_t t_11 = (v6 == 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = (-1);
break;
}
default: {
int32_t t_12;
uint8_t t_13 = (v6 == 1);
switch (t_13) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 0;
break;
}
}
t_10 = t_12;
break;
}
}
v8 = t_10;
int32_t t_14;
uint8_t t_15 = (v6 == 2);
switch (t_15) {
case INT64_C(1):
{
t_14 = (-1);
break;
}
default: {
int32_t t_16;
uint8_t t_17 = (v6 == 3);
switch (t_17) {
case INT64_C(1):
{
t_16 = 1;
break;
}
default: {
t_16 = 0;
break;
}
}
t_14 = t_16;
break;
}
}
v9 = t_14;
tn_arr * t_18 = v3->f0;
int32_t t_19 = v0->f0;
int64_t t_20 = ((int64_t)v5);
int64_t t_21 = ((int64_t)t_19);
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 16995320064, 0, 0);
S_real_Float t_22 = f_ratio_real_n(v4, ((int64_t)(((INT64_C(2) * (t_20 % t_21)) + INT64_C(1)) + ((int64_t)v8))), INT64_C(2));
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow_in(t_18, sizeof(S_real_Float), ks);
((S_real_Float *)t_18->p)[t_18->len++] = t_22;
tn_arr * t_23 = v3->f1;
int32_t t_24 = v0->f0;
int64_t t_25 = ((int64_t)v5);
int64_t t_26 = ((int64_t)t_24);
if (__builtin_expect(t_26 == 0, 0)) tn_panic(2, 16995320065, 0, 0);
S_real_Float t_27 = f_ratio_real_n(v4, ((int64_t)(((INT64_C(2) * (t_25 / t_26)) + INT64_C(1)) + ((int64_t)v9))), INT64_C(2));
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, sizeof(S_real_Float), ks);
((S_real_Float *)t_23->p)[t_23->len++] = t_27;
}

}

}

}

}
#if __SIZEOF_POINTER__ == 8
static inline S_real_Float f__nearest_real_Float__region_swipe(S_region_swipe__Shore__065c5307_2 * v0, S_real_Float v1, S_real_Float v2) {
#else
static inline S_real_Float f__nearest_real_Float__region_swipe(S_region_swipe__Shore__ae78868a_2 * v0, S_real_Float v1, S_real_Float v2) {
#endif
S_real_Float v3;
int32_t v4;
S_real_Float v5;
S_real_Float v6;
S_real_Float v7;
S_real_Float t_1 = f_whole_real_n(v1, INT64_C(1000000));
v3 = t_1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
tn_arr *r_5 = v0->f0; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
tn_arr *r_6 = v0->f1; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_4; v4++) {
S_real_Float t_7 = ((S_real_Float *)d_5)[(int64_t)v4];
S_real_Float t_8 = f___real_n_6(t_7, v1);
v5 = t_8;
S_real_Float t_9 = ((S_real_Float *)d_6)[(int64_t)v4];
S_real_Float t_10 = f___real_n_6(t_9, v2);
v6 = t_10;
S_real_Float t_11 = f___real_n_7(v5, v5);
S_real_Float t_12 = f___real_n_7(v6, v6);
S_real_Float t_13 = f___real_n_5(t_11, t_12);
v7 = t_13;
uint8_t t_14 = f___real_n_9(v7, v3);
if (t_14) {
v3 = v7;
}
}
} else {
for (v4 = 0; v4 < t_4; v4++) {
tn_arr * t_15 = v0->f0;
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16995319970, t_16, t_15->len);
S_real_Float t_17 = ((S_real_Float *)t_15->p)[t_16];
S_real_Float t_18 = f___real_n_6(t_17, v1);
v5 = t_18;
tn_arr * t_19 = v0->f1;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16995319971, t_20, t_19->len);
S_real_Float t_21 = ((S_real_Float *)t_19->p)[t_20];
S_real_Float t_22 = f___real_n_6(t_21, v2);
v6 = t_22;
S_real_Float t_23 = f___real_n_7(v5, v5);
S_real_Float t_24 = f___real_n_7(v6, v6);
S_real_Float t_25 = f___real_n_5(t_23, t_24);
v7 = t_25;
uint8_t t_26 = f___real_n_9(v7, v3);
if (t_26) {
v3 = v7;
}
}

}

return v3;
}
static inline uint8_t f__before_real_Float__region_swipe(S_region_swipe__Rank__98a_n v0, S_region_swipe__Rank__98a_n v1) {
int32_t t_1 = v0.f2;
int32_t t_2 = v1.f2;
if ((t_1 != t_2)) {
int32_t t_3 = v0.f2;
int32_t t_4 = v1.f2;
return (t_3 < t_4);
}
S_real_Float t_5 = v0.f0;
S_real_Float t_6 = v1.f0;
uint8_t t_7 = f___real_n_9(t_5, t_6);
if (t_7) {
return 1;
}
S_real_Float t_8 = v1.f0;
S_real_Float t_9 = v0.f0;
uint8_t t_10 = f___real_n_9(t_8, t_9);
if (t_10) {
return 0;
}
int32_t t_11 = v0.f3;
uint8_t t_12 = (t_11 < 0);
if (!t_12) {
int32_t t_13 = v1.f3;
t_12 = (t_13 < 0);
}
if (t_12) {
int32_t t_14 = v1.f3;
return (t_14 >= 0);
}
int64_t t_15 = v0.f1;
int64_t t_16 = v1.f1;
return (((uint64_t)t_15) < ((uint64_t)t_16));
}
typedef struct Fix { int64_t raw; } Fix; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Fix) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Fix) == 8);
FL_STATIC_ASSERT(offsetof(Fix, raw) == 0);
typedef struct Float { double v; } Float; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Float) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(Float) == 8);
FL_STATIC_ASSERT(offsetof(Float, v) == 0);
typedef struct vec3 { float x; float y; float z; } vec3; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec3) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vec3) == 4);
FL_STATIC_ASSERT(offsetof(vec3, x) == 0);
FL_STATIC_ASSERT(offsetof(vec3, y) == 4);
FL_STATIC_ASSERT(offsetof(vec3, z) == 8);
typedef struct vec4 { float x; float y; float z; float w; } vec4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vec4) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(vec4) == 4);
FL_STATIC_ASSERT(offsetof(vec4, x) == 0);
FL_STATIC_ASSERT(offsetof(vec4, y) == 4);
FL_STATIC_ASSERT(offsetof(vec4, z) == 8);
FL_STATIC_ASSERT(offsetof(vec4, w) == 12);
typedef struct mat4 { vec4 x; vec4 y; vec4 z; vec4 w; } mat4; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(mat4) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(mat4) == 4);
FL_STATIC_ASSERT(offsetof(mat4, x) == 0);
FL_STATIC_ASSERT(offsetof(mat4, y) == 16);
FL_STATIC_ASSERT(offsetof(mat4, z) == 32);
FL_STATIC_ASSERT(offsetof(mat4, w) == 48);
typedef struct SwipeUnit { int64_t id; int32_t region; int32_t cell; int32_t order; int32_t grouped; } SwipeUnit; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwipeUnit) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SwipeUnit) == 8);
FL_STATIC_ASSERT(offsetof(SwipeUnit, id) == 0);
FL_STATIC_ASSERT(offsetof(SwipeUnit, region) == 8);
FL_STATIC_ASSERT(offsetof(SwipeUnit, cell) == 12);
FL_STATIC_ASSERT(offsetof(SwipeUnit, order) == 16);
FL_STATIC_ASSERT(offsetof(SwipeUnit, grouped) == 20);
typedef struct SwipeSource { int32_t region; int32_t start; int32_t reserve; int32_t origin; } SwipeSource; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwipeSource) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SwipeSource) == 4);
FL_STATIC_ASSERT(offsetof(SwipeSource, region) == 0);
FL_STATIC_ASSERT(offsetof(SwipeSource, start) == 4);
FL_STATIC_ASSERT(offsetof(SwipeSource, reserve) == 8);
FL_STATIC_ASSERT(offsetof(SwipeSource, origin) == 12);
typedef struct SwipeAim { int32_t target; int32_t here; int32_t percent; int32_t grouped; } SwipeAim; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwipeAim) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(SwipeAim) == 4);
FL_STATIC_ASSERT(offsetof(SwipeAim, target) == 0);
FL_STATIC_ASSERT(offsetof(SwipeAim, here) == 4);
FL_STATIC_ASSERT(offsetof(SwipeAim, percent) == 8);
FL_STATIC_ASSERT(offsetof(SwipeAim, grouped) == 12);
typedef struct SwipeStroke { float ax; float ay; float bx; float by; float width; float alpha; float light; int32_t shadow; } SwipeStroke; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwipeStroke) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(SwipeStroke) == 4);
FL_STATIC_ASSERT(offsetof(SwipeStroke, ax) == 0);
FL_STATIC_ASSERT(offsetof(SwipeStroke, ay) == 4);
FL_STATIC_ASSERT(offsetof(SwipeStroke, bx) == 8);
FL_STATIC_ASSERT(offsetof(SwipeStroke, by) == 12);
FL_STATIC_ASSERT(offsetof(SwipeStroke, width) == 16);
FL_STATIC_ASSERT(offsetof(SwipeStroke, alpha) == 20);
FL_STATIC_ASSERT(offsetof(SwipeStroke, light) == 24);
FL_STATIC_ASSERT(offsetof(SwipeStroke, shadow) == 28);
typedef struct SwipeArrow { double age; double left; vec3 from; vec3 to; } SwipeArrow; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SwipeArrow) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(SwipeArrow) == 8);
FL_STATIC_ASSERT(offsetof(SwipeArrow, age) == 0);
FL_STATIC_ASSERT(offsetof(SwipeArrow, left) == 8);
FL_STATIC_ASSERT(offsetof(SwipeArrow, from) == 16);
FL_STATIC_ASSERT(offsetof(SwipeArrow, to) == 28);
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Fix
#define FL_TYPE_fl_arr_Fix
typedef struct { Fix *ptr; int64_t len; } fl_arr_Fix;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Fix) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_Float
#define FL_TYPE_fl_arr_Float
typedef struct { Float *ptr; int64_t len; } fl_arr_Float;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Float) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_f32_f32__f32
#define FL_TYPE_fl_fn_f32_f32__f32
typedef struct { float (*fn)(void *ctx, float, float); void *ctx; } fl_fn_f32_f32__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_f32_f32__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_arr_SwipeUnit
#define FL_TYPE_fl_arr_SwipeUnit
typedef struct { SwipeUnit *ptr; int64_t len; } fl_arr_SwipeUnit;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwipeUnit) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwipeSource
#define FL_TYPE_fl_arr_SwipeSource
typedef struct { SwipeSource *ptr; int64_t len; } fl_arr_SwipeSource;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwipeSource) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwipeStroke
#define FL_TYPE_fl_arr_SwipeStroke
typedef struct { SwipeStroke *ptr; int64_t len; } fl_arr_SwipeStroke;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwipeStroke) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SwipeArrow
#define FL_TYPE_fl_arr_SwipeArrow
typedef struct { SwipeArrow *ptr; int64_t len; } fl_arr_SwipeArrow;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SwipeArrow) == FL_ALIGNOF(int64_t));
#endif
fl_arr_int nemi_fdg_swipe_joined(int32_t w, int32_t h, fl_arr_int cells, fl_arr_u8 owners);
fl_arr_int nemi_fdg_swipe_grouped(int32_t w, int32_t h, fl_arr_int cells, fl_arr_u8 owners, fl_fn_int__int target);
bool nemi_fdg_swipe_reaches(int32_t w, int32_t h, fl_arr_int cells, fl_arr_int own, fl_arr_int from, int32_t target);
int32_t nemi_fdg_swipe_flag(int32_t w, int32_t h, fl_arr_int cells, fl_arr_u8 owners, int32_t region, int32_t owner);
fl_arr_int nemi_fdg_swipe_chosen(int32_t w, int32_t h, fl_arr_int cells, fl_arr_int before, fl_arr_u8 owners, int32_t player, fl_arr_SwipeUnit units, fl_arr_Fix places, fl_arr_SwipeSource sources, SwipeAim aim);
fl_arr_int nemi_fdg_swipe_chosen_float(int32_t w, int32_t h, fl_arr_int cells, fl_arr_int before, fl_arr_u8 owners, int32_t player, fl_arr_SwipeUnit units, fl_arr_Float places, fl_arr_SwipeSource sources, SwipeAim aim);
fl_arr_SwipeStroke nemi_fdg_swipe_strokes(fl_arr_SwipeArrow arrows, int32_t running, mat4 view, float w, float h, float sweep, fl_fn_f32_f32__f32 ground);
static inline S_mat4 fl_in_mat4(mat4 v) { S_mat4 r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(mat4) == sizeof(S_mat4));
static inline S_region_swipe_SwipeAim fl_in_SwipeAim(SwipeAim v) { S_region_swipe_SwipeAim r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(SwipeAim) == sizeof(S_region_swipe_SwipeAim));
static float fl_tramp_4ff75b80(void *self, float b0, float b1) {
	float r = ((float (*)(void *, float, float))((void **)self)[1])(((void **)self)[2], (float)(b0), (float)(b1));
	return (float)(r);
}
static int32_t fl_tramp_d487c60e(void *self, int32_t b0) {
	int32_t r = ((int32_t (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (int32_t)(r);
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_swipe_joined(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_u8 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * x = f_joined_view_swipe(q0, q1, q2, q3);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_swipe_grouped(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_u8 fl_a3, fl_fn_int__int fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		void * q4 = tn_lib_closure((void *)fl_tramp_d487c60e, (void *)(fl_a4).fn, (fl_a4).ctx);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		tn_arr * x = f_grouped_view_swipe(q0, q1, q2, q3, q4);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_swipe_reaches(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		uint8_t x = f_reaches_view_swipe(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		bool r = ((x) != 0);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	bool r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_swipe_flag(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_u8 fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int room = tn_lib_room(2);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint8_t));
		int32_t x = f_flag_view_swipe(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		int32_t r = (int32_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_swipe_chosen(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_u8 fl_a4, int32_t fl_a5, fl_arr_SwipeUnit fl_a6, fl_arr_Fix fl_a7, fl_arr_SwipeSource fl_a8, SwipeAim fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q5 = (int32_t)(fl_a5);
		S_region_swipe_SwipeAim q9 = fl_in_SwipeAim(fl_a9);
		int room = tn_lib_room(6);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_region_swipe_SwipeUnit));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_real_Fix));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_region_swipe_SwipeSource));
		tn_arr * x = f_chosen_view_swipe(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_swipe_chosen_float(int32_t fl_a0, int32_t fl_a1, fl_arr_int fl_a2, fl_arr_int fl_a3, fl_arr_u8 fl_a4, int32_t fl_a5, fl_arr_SwipeUnit fl_a6, fl_arr_Float fl_a7, fl_arr_SwipeSource fl_a8, SwipeAim fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q5 = (int32_t)(fl_a5);
		S_region_swipe_SwipeAim q9 = fl_in_SwipeAim(fl_a9);
		int room = tn_lib_room(6);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint8_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_region_swipe_SwipeUnit));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(S_real_Float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(S_region_swipe_SwipeSource));
		tn_arr * x = f_chosen_float(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		fl_arr_int r = (fl_arr_int){ (int32_t *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_int r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_arr_SwipeStroke nemi_fdg_swipe_strokes(fl_arr_SwipeArrow fl_a0, int32_t fl_a1, mat4 fl_a2, float fl_a3, float fl_a4, float fl_a5, fl_fn_f32_f32__f32 fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q1 = (int32_t)(fl_a1);
		S_mat4 q2 = fl_in_mat4(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		void * q6 = tn_lib_closure((void *)fl_tramp_4ff75b80, (void *)(fl_a6).fn, (fl_a6).ctx);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_region_swipe_SwipeArrow));
		tn_arr * x = f_strokes_view_swipe(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_arr_SwipeStroke r = (fl_arr_SwipeStroke){ (SwipeStroke *)(x)->p, (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_arr_SwipeStroke r;
	memset(&r, 0, sizeof r);
	return r;
}
