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
typedef struct S_gpu_Gpu S_gpu_Gpu;
typedef struct S_gi_bounce_GiLamp S_gi_bounce_GiLamp;
typedef struct S_gi_bounce_GiSky S_gi_bounce_GiSky;
typedef struct S_gi_lattice_GiTicket S_gi_lattice_GiTicket;
typedef struct S_gi_pages_GiPatch S_gi_pages_GiPatch;
typedef struct S_gi_pages_WordRows S_gi_pages_WordRows;
typedef struct S_gi_tree_GiTri S_gi_tree_GiTri;
typedef struct S_gi_tree_GiRow S_gi_tree_GiRow;
typedef struct S_gi_card_GiHeld S_gi_card_GiHeld;
typedef struct S_gi_card_GiSent S_gi_card_GiSent;
typedef struct S_gi_card__Part S_gi_card__Part;
typedef struct S_gi_card_GiCard S_gi_card_GiCard;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
struct S_vec4 { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec4) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_vec4, f3) == 12, "layout");
_Static_assert(sizeof(struct S_vec4) == 16, "layout");
#endif
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_gi_bounce_GiLamp { int64_t f0; S_vec3 f1; S_vec3 f2; S_vec3 f3; float f4; float f5; float f6; float f7; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_bounce_GiLamp) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f4) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f5) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f6) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiLamp, f7) == 56, "layout");
_Static_assert(sizeof(struct S_gi_bounce_GiLamp) == 64, "layout");
#endif
struct S_gi_bounce_GiSky { S_vec3 f0; S_vec3 f1; S_vec3 f2; float f3; float f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_bounce_GiSky) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f3) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_bounce_GiSky, f4) == 40, "layout");
_Static_assert(sizeof(struct S_gi_bounce_GiSky) == 44, "layout");
#endif
struct S_gi_lattice_GiTicket { int64_t f0; S_vec3 f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_lattice_GiTicket) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_lattice_GiTicket, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_lattice_GiTicket, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_lattice_GiTicket, f2) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_lattice_GiTicket, f3) == 24, "layout");
_Static_assert(sizeof(struct S_gi_lattice_GiTicket) == 32, "layout");
#endif
struct S_gi_pages_GiPatch { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_pages_GiPatch) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_GiPatch, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_GiPatch, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_GiPatch, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_GiPatch, f3) == 12, "layout");
_Static_assert(sizeof(struct S_gi_pages_GiPatch) == 16, "layout");
#endif
struct S_gi_tree_GiTri { S_vec4 f0; S_vec4 f1; S_vec4 f2; S_vec4 f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_tree_GiTri) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_tree_GiTri, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_tree_GiTri, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_tree_GiTri, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_tree_GiTri, f3) == 48, "layout");
_Static_assert(sizeof(struct S_gi_tree_GiTri) == 64, "layout");
#endif
struct S_gi_tree_GiRow { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_tree_GiRow) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_tree_GiRow, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_tree_GiRow, f1) == 4, "layout");
_Static_assert(sizeof(struct S_gi_tree_GiRow) == 8, "layout");
#endif
struct S_gi_card_GiHeld { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_card_GiHeld) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiHeld, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiHeld, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiHeld, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiHeld, f3) == 12, "layout");
_Static_assert(sizeof(struct S_gi_card_GiHeld) == 16, "layout");
#endif
struct S_gi_card_GiSent { int64_t f0; S_gi_card_GiHeld f1; int32_t f2; uint8_t f3; uint8_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_card_GiSent) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiSent, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiSent, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiSent, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiSent, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiSent, f4) == 29, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiSent, f5) == 30, "layout");
_Static_assert(sizeof(struct S_gi_card_GiSent) == 32, "layout");
#endif
struct S_gi_card__Part { int64_t f0; int32_t f1; uint8_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_card__Part) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card__Part, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card__Part, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card__Part, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card__Part, f3) == 13, "layout");
_Static_assert(sizeof(struct S_gi_card__Part) == 16, "layout");
#endif
struct S_gi_card_GiCard { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; int32_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_card_GiCard) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f5) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f7) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_card_GiCard, f9) == 36, "layout");
_Static_assert(sizeof(struct S_gi_card_GiCard) == 40, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
#endif
struct S_gi_pages_WordRows { tn_arr * f0; tn_arr * f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gi_pages_WordRows) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_WordRows, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_WordRows, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gi_pages_WordRows, f2) == 16, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static inline S_gi_card_GiSent f_gi_send(void * v0, S_gi_card_GiHeld v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline int32_t f_gi_lamps(void * v0, tn_arr * v1);
static inline uint8_t f_gi_run(void * v0, S_gi_card_GiCard v1, tn_arr * v2, int32_t v3, float v4, S_gi_bounce_GiSky v5);
static inline uint8_t f_gi_good_tris(tn_arr * v0);
static inline int32_t f_gi_changed_pages(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_floats_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f_bits_gpu(float v0);
static void * f_nothing_gpu(void);
static void * f_inside_ints(tn_arr * v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_floats_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_cone_gi_bounce(S_gi_bounce_GiLamp v0);
static inline uint8_t f_key_before_gi_bounce(int64_t v0, int64_t v1);
static inline uint8_t f_finite_gi_lattice(float v0);
static inline uint8_t f_finite3_gi_lattice(S_vec3 v0);
static inline int32_t f_grow_gi_pages(int32_t v0, int32_t v1, int32_t v2);
static inline uint8_t f__send_gi_pages(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, int64_t v4, int32_t v5, int64_t v6);
static inline uint8_t f__differs_gi_pages(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline uint8_t f__finite_gi_tree(S_vec4 v0);
static inline uint8_t f__color_gi_tree(S_vec4 v0);
static inline uint8_t f_good_tri(S_gi_tree_GiTri v0);
static inline uint8_t f__near_gi_tree(S_vec4 v0);
static inline S_gi_card_GiSent f_send_gi_card(S_gpu_Gpu * v0, S_gi_card_GiHeld v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline S_gi_card_GiSent f__refused_gi_card(int32_t v0, int32_t v1, uint8_t v2);
static inline uint8_t f__positive3(S_vec3 v0);
static inline uint8_t f__good_lamp(S_gi_bounce_GiLamp v0);
static inline int32_t f_lamps_gi_card(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_run_gi_card(S_gpu_Gpu * v0, S_gi_card_GiCard v1, tn_arr * v2, int32_t v3, float v4, S_gi_bounce_GiSky v5);
static inline int64_t f__bits_gi_card(float v0);
static inline int32_t f__word_gi_card(float v0);
static inline uint8_t f_good_tris(tn_arr * v0);
static inline int32_t f_changed_pages(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__differs_gi_card(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline int64_t f_shader_cvt_u32_int(int32_t v0);
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0);
static inline int32_t f_before_gi_pages(S_gi_pages_WordRows * v0);
static inline int32_t f_many_gi_pages(S_gi_pages_WordRows * v0);
static inline int32_t f_bytes_gi_pages(S_gi_pages_WordRows * v0);
static inline uint8_t f_differ_gi_pages(S_gi_pages_WordRows * v0, int32_t v1, int32_t v2);
static inline uint8_t f_send_gi_pages(S_gi_pages_WordRows * v0, S_gpu_Gpu * v1, int32_t v2, int32_t v3, int32_t v4);
static inline S_gi_pages_GiPatch f_patch_rows_gi_pages_WordRows_(S_gi_pages_WordRows * v0, uint8_t v1, tn_arr * v2);
static inline S_gi_card_GiSent f_send_rows_gi_pages_WordRows__gi_pages_WordRows_(S_gpu_Gpu * v0, S_gi_card_GiHeld v1, uint8_t v2, S_gi_pages_WordRows * v3, S_gi_pages_WordRows * v4);
static inline S_gi_card__Part f__send_gi_pages_WordRows_(S_gpu_Gpu * v0, int32_t v1, S_gi_pages_WordRows * v2, uint8_t v3);
typedef struct { int64_t none; } c_mesh_reduce_863;
static inline uint8_t l_mesh_reduce_92(c_mesh_reduce_863 *c, S_gi_bounce_GiLamp v3, S_gi_bounce_GiLamp v4) {
int64_t t_1 = v3.f0;
int64_t t_2 = v4.f0;
uint8_t t_3 = f_key_before_gi_bounce(t_1, t_2);
uint8_t r = t_3;
return r;
}
TN_SORT_BY(s_mesh_reduce_92, S_gi_bounce_GiLamp, c_mesh_reduce_863, l_mesh_reduce_92)
static inline S_gi_card_GiSent f_gi_send(void * v0, S_gi_card_GiHeld v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_gi_card_GiSent t_2 = f_send_gi_card(t_1, v1, v2, v3, v4, v5, v6);
return t_2;
}
static inline int32_t f_gi_lamps(void * v0, tn_arr * v1) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_lamps_gi_card(t_1, v1);
return t_2;
}
static inline uint8_t f_gi_run(void * v0, S_gi_card_GiCard v1, tn_arr * v2, int32_t v3, float v4, S_gi_bounce_GiSky v5) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
uint8_t t_2 = f_run_gi_card(t_1, v1, v2, v3, v4, v5);
return t_2;
}
static inline uint8_t f_gi_good_tris(tn_arr * v0) {
uint8_t t_1 = f_good_tris(v0);
return t_1;
}
static inline int32_t f_gi_changed_pages(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t t_1 = f_changed_pages(v0, v1, v2);
return t_1;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f__make_floats_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline void * f_inside_ints(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5167, 92073361553);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361553, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_floats_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
v5 = (INT64_C(4) * ((int64_t)((int64_t)t_2)));
void * t_3 = v0->f0;
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5167, 92073361568);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_floats_gpu(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361568, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 12, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 13, ((int64_t)v1), ((int64_t)v2));
}
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 16, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
}
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1) {
void * t_1 = v0->f0;
int32_t t_2 = v1->len;
int64_t t_3 = f_word_uniforms(t_1, 17, 0, v1, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
}
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 18, v1, v2);
return (t_2 != INT64_C(0));
}
static void f_end_compute(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 20, INT64_C(0), INT64_C(0));
}
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_cone_gi_bounce(S_gi_bounce_GiLamp v0) {
float t_1 = v0.f7;
return (t_1 > (-1.5f));
}
static inline uint8_t f_key_before_gi_bounce(int64_t v0, int64_t v1) {
uint8_t t_1;
uint8_t t_2 = ((v0 < INT64_C(0)) == (v1 < INT64_C(0)));
switch (t_2) {
case INT64_C(1):
{
t_1 = (v0 < v1);
break;
}
default: {
t_1 = (v1 < INT64_C(0));
break;
}
}
return t_1;
}
static inline uint8_t f_finite_gi_lattice(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f_finite3_gi_lattice(S_vec3 v0) {
float t_1 = v0.f0;
uint8_t t_2 = f_finite_gi_lattice(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f_finite_gi_lattice(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f_finite_gi_lattice(t_7);
t_6 = t_8;
}
return t_6;
}
static inline int32_t f_grow_gi_pages(int32_t v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v0 > 1 ? v0 : 1;
v3 = t_1;
for (;;) {
if (!(v3 < v1)) break;
int32_t t_2;
uint8_t t_3 = (v3 > (v2 / 2));
switch (t_3) {
case INT64_C(1):
{
t_2 = v2;
break;
}
default: {
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_4), 0)) tn_panic(217, 11140071470, 0, 0);
t_2 = t_4;
break;
}
}
v3 = t_2;
}


return v3;
}
static inline uint8_t f__send_gi_pages(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, int64_t v4, int32_t v5, int64_t v6) {
void * t_1 = v0->f0;
void * t_2 = f_inside_ints(v2, v6);
int64_t t_3 = f_data_at(t_1, 2, ((int64_t)v1), (v4 * ((int64_t)((int64_t)v3))), t_2, (v4 * ((int64_t)((int64_t)v5))));
return (t_3 != INT64_C(0));
}
static inline uint8_t f__differs_gi_pages(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t v5;
v4 = 0;
if (1) {
int32_t t_1 = ((int32_t)((((int64_t)v2) + ((int64_t)v3))));
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_1, l_2) && tn_fits(INT64_C(0), v2, t_1, l_3), 1), 1, 1.0)) {
for (v5 = v2; v5 < t_1; v5++) {
int32_t t_4 = ((int32_t *)d_2)[(int64_t)v5];
int32_t t_5 = ((int32_t *)d_3)[(int64_t)v5];
v4 = (v4 | (t_4 ^ t_5));
}
} else {
for (v5 = v2; v5 < t_1; v5++) {
int64_t t_6 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 11140071745, t_6, l_2);
int32_t t_7 = ((int32_t *)d_2)[t_6];
int64_t t_8 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 11140071745, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
v4 = (v4 | (t_7 ^ t_9));
}

}

}
return (v4 != 0);
}
static inline uint8_t f__finite_gi_tree(S_vec4 v0) {
float t_1 = v0.f0;
uint8_t t_2 = f_finite_gi_lattice(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f_finite_gi_lattice(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f_finite_gi_lattice(t_7);
t_6 = t_8;
}
return t_6;
}
static inline uint8_t f__color_gi_tree(S_vec4 v0) {
uint8_t t_1 = f__finite_gi_tree(v0);
uint8_t t_2 = t_1;
if (t_2) {
float t_3 = v0.f0;
t_2 = (t_3 >= (0.0f));
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f1;
t_4 = (t_5 >= (0.0f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v0.f2;
t_6 = (t_7 >= (0.0f));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v0.f0;
t_8 = (t_9 <= (10000.0f));
}
uint8_t t_10 = t_8;
if (t_10) {
float t_11 = v0.f1;
t_10 = (t_11 <= (10000.0f));
}
uint8_t t_12 = t_10;
if (t_12) {
float t_13 = v0.f2;
t_12 = (t_13 <= (10000.0f));
}
return t_12;
}
static inline uint8_t f_good_tri(S_gi_tree_GiTri v0) {
S_vec4 t_1 = v0.f0;
uint8_t t_2 = f__near_gi_tree(t_1);
uint8_t t_3 = t_2;
if (t_3) {
S_vec4 t_4 = v0.f1;
uint8_t t_5 = f__near_gi_tree(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
S_vec4 t_7 = v0.f2;
uint8_t t_8 = f__near_gi_tree(t_7);
t_6 = t_8;
}
uint8_t t_9 = t_6;
if (t_9) {
S_vec4 t_10 = v0.f3;
uint8_t t_11 = f__color_gi_tree(t_10);
t_9 = t_11;
}
return t_9;
}
static inline uint8_t f__near_gi_tree(S_vec4 v0) {
uint8_t t_1 = f__finite_gi_tree(v0);
uint8_t t_2 = t_1;
if (t_2) {
float t_3 = v0.f0;
float t_4 = fabsf(t_3);
t_2 = (t_4 <= (50000000.0f));
}
uint8_t t_5 = t_2;
if (t_5) {
float t_6 = v0.f1;
float t_7 = fabsf(t_6);
t_5 = (t_7 <= (50000000.0f));
}
uint8_t t_8 = t_5;
if (t_8) {
float t_9 = v0.f2;
float t_10 = fabsf(t_9);
t_8 = (t_10 <= (50000000.0f));
}
return t_8;
}
static inline S_gi_card_GiSent f_send_gi_card(S_gpu_Gpu * v0, S_gi_card_GiHeld v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
S_gi_pages_WordRows * t_1 = tn_alloc(sizeof(S_gi_pages_WordRows));
t_1->f0 = v3;
t_1->f1 = v5;
t_1->f2 = 16;
S_gi_pages_WordRows * t_2 = tn_alloc(sizeof(S_gi_pages_WordRows));
t_2->f0 = v4;
t_2->f1 = v6;
t_2->f2 = 12;
S_gi_card_GiSent t_3 = f_send_rows_gi_pages_WordRows__gi_pages_WordRows_(v0, v1, v2, t_1, t_2);
return t_3;
}
static inline S_gi_card_GiSent f__refused_gi_card(int32_t v0, int32_t v1, uint8_t v2) {
S_gi_card_GiSent t_1 = (S_gi_card_GiSent){ .f0 = INT64_C(0), .f1 = ((S_gi_card_GiHeld){ .f0 = v0, .f1 = v1, .f2 = 0, .f3 = 0 }), .f2 = 0, .f3 = 0, .f4 = 0, .f5 = v2 };
return t_1;
}
static inline uint8_t f__positive3(S_vec3 v0) {
uint8_t t_1 = f_finite3_gi_lattice(v0);
uint8_t t_2 = t_1;
if (t_2) {
float t_3 = v0.f0;
t_2 = (t_3 >= (0.0f));
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f1;
t_4 = (t_5 >= (0.0f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v0.f2;
t_6 = (t_7 >= (0.0f));
}
return t_6;
}
static inline uint8_t f__good_lamp(S_gi_bounce_GiLamp v0) {
S_vec3 t_1 = v0.f1;
uint8_t t_2 = f_finite3_gi_lattice(t_1);
uint8_t t_3 = (!t_2);
if (!t_3) {
S_vec3 t_4 = v0.f2;
uint8_t t_5 = f__positive3(t_4);
t_3 = (!t_5);
}
uint8_t t_6 = t_3;
if (!t_6) {
float t_7 = v0.f4;
uint8_t t_8 = f_finite_gi_lattice(t_7);
t_6 = (!t_8);
}
uint8_t t_9 = t_6;
if (!t_9) {
float t_10 = v0.f4;
t_9 = (t_10 <= (0.0f));
}
if (t_9) {
return 0;
}
float t_11 = v0.f5;
uint8_t t_12 = f_finite_gi_lattice(t_11);
uint8_t t_13 = (!t_12);
if (!t_13) {
float t_14 = v0.f5;
t_13 = ((uint8_t)tn_lt_f32(t_14, (0.0f)));
}
uint8_t t_15 = t_13;
if (!t_15) {
float t_16 = v0.f7;
uint8_t t_17 = f_finite_gi_lattice(t_16);
t_15 = (!t_17);
}
uint8_t t_18 = t_15;
if (!t_18) {
float t_19 = v0.f6;
uint8_t t_20 = f_finite_gi_lattice(t_19);
t_18 = (!t_20);
}
if (t_18) {
return 0;
}
uint8_t t_21 = f_cone_gi_bounce(v0);
if ((!t_21)) {
return 1;
}
S_vec3 t_22 = v0.f3;
uint8_t t_23 = f_finite3_gi_lattice(t_22);
uint8_t t_24 = t_23;
if (t_24) {
S_vec3 t_25 = v0.f3;
S_vec3 t_26 = v0.f3;
float t_27 = f_shader_fn_dot_vec3_vec3(t_25, t_26);
float t_28 = (t_27 - (1.0f));
float t_29 = fabsf(t_28);
t_24 = (t_29 <= (0.002f));
}
uint8_t t_30 = t_24;
if (t_30) {
float t_31 = v0.f7;
t_30 = (t_31 >= (-1.0f));
}
uint8_t t_32 = t_30;
if (t_32) {
float t_33 = v0.f7;
t_32 = (t_33 < (1.0f));
}
uint8_t t_34 = t_32;
if (t_34) {
float t_35 = v0.f6;
float t_36 = v0.f7;
t_34 = (t_35 >= t_36);
}
uint8_t t_37 = t_34;
if (t_37) {
float t_38 = v0.f6;
t_37 = (t_38 <= (1.0f));
}
return t_37;
}
static inline int32_t f_lamps_gi_card(S_gpu_Gpu * v0, tn_arr * v1) {
S_gi_bounce_GiLamp v2;
S_gi_bounce_GiLamp v3;
S_gi_bounce_GiLamp v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
S_gi_bounce_GiLamp v8;
tn_arr * v9;
int32_t v10;
int32_t t_1 = v1->len;
if ((t_1 == 0)) {
static const struct { int32_t len; char d[25]; } s_2 = { 24, { 71,73,32,98,111,117,110,100,101,100,32,99,111,109,112,117,116,101,32,105,110,112,117,116,0 } };
int32_t t_3 = f_create_buffer(v0, 2, INT64_C(64), 0, ((tn_str *)&s_2));
return t_3;
}
tn_arr * t_4 = v1;
int32_t t_5 = t_4->len;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) {
v2 = ((S_gi_bounce_GiLamp *)t_4->p)[it_4];
uint8_t t_6 = f__good_lamp(v2);
if ((!t_6)) {
return 0;
}
}


c_mesh_reduce_863 q_7 = { 0 };
s_mesh_reduce_92(&q_7, v1, 1);
int32_t t_8 = v1->len;
int32_t t_9 = t_8;
int64_t l_10 = v1->len; void *d_10 = (void *)v1->p;
int64_t t_11 = 1;
int64_t t_12 = INT64_C(0) - t_11;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, t_9, l_10) && tn_fits(t_12, 1, t_9, l_10), 1), 1, 1.0)) {
for (v5 = 1; v5 < t_9; v5++) {
int64_t t_13 = (int64_t)v5;
int64_t t_14 = ((S_gi_bounce_GiLamp *)d_10)[t_13].f0;
int64_t t_15 = ((int64_t)v5 - (int64_t)1);
int64_t t_16 = ((S_gi_bounce_GiLamp *)d_10)[t_15].f0;
if ((t_14 == t_16)) {
return 0;
}
}
} else {
for (v5 = 1; v5 < t_9; v5++) {
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_10, 0)) tn_panic(1, 15233712226, t_17, l_10);
int64_t t_18 = ((S_gi_bounce_GiLamp *)d_10)[t_17].f0;
int64_t t_19 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_10, 0)) tn_panic(1, 15233712226, t_19, l_10);
int64_t t_20 = ((S_gi_bounce_GiLamp *)d_10)[t_19].f0;
if ((t_18 == t_20)) {
return 0;
}
}

}

int32_t t_21 = v1->len;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(16, t_21, &t_22), 0)) tn_panic(217, 15233712227, 0, 0);
tn_arr * t_23 = tn_del_arr_fill(t_22, &(float){ (0.0f) }, 4, 5166, 15233712227);
v6 = t_23;
int32_t t_24 = v1->len;
int32_t t_25 = t_24;
int64_t l_26 = v1->len; void *d_26 = (void *)v1->p;
int64_t l_27 = v6->len; void *d_27 = (void *)v6->p;
char *m_28 = tn_mark();
int64_t dr_29 = tn_del_in();
{
for (v7 = 0; v7 < t_25; v7++) { tn_release(m_28); tn_del_round(dr_29);
int64_t t_30 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_26, 0)) tn_panic(1, 15233712229, t_30, l_26);
S_gi_bounce_GiLamp t_31 = ((S_gi_bounce_GiLamp *)d_26)[t_30];
v8 = t_31;
float t_32 = v8.f1.f0;
float t_33 = v8.f1.f1;
float t_34 = v8.f1.f2;
float t_35 = v8.f4;
float t_36 = v8.f2.f0;
float t_37 = v8.f2.f1;
float t_38 = v8.f2.f2;
float t_39 = v8.f5;
float t_40 = v8.f3.f0;
float t_41 = v8.f3.f1;
float t_42 = v8.f3.f2;
float t_43 = v8.f7;
float t_44 = v8.f6;
tn_arr * t_45 = tn_del_arr_new(0, 13, 4, 5166, 15233712230);
((float *)t_45->p)[0] = t_32;
((float *)t_45->p)[1] = t_33;
((float *)t_45->p)[2] = t_34;
((float *)t_45->p)[3] = t_35;
((float *)t_45->p)[4] = t_36;
((float *)t_45->p)[5] = t_37;
((float *)t_45->p)[6] = t_38;
((float *)t_45->p)[7] = t_39;
((float *)t_45->p)[8] = t_40;
((float *)t_45->p)[9] = t_41;
((float *)t_45->p)[10] = t_42;
((float *)t_45->p)[11] = t_43;
((float *)t_45->p)[12] = t_44;
v9 = t_45;
int32_t t_46 = v9->len;
int32_t t_47 = t_46;
int64_t l_48 = v9->len; void *d_48 = (void *)v9->p;
int64_t t_49 = 16;
int64_t t_50 = v7;
int64_t t_51 = t_49 * t_50;
int64_t t_52 = INT64_C(0) + t_51;
if (__builtin_expect_with_probability(__builtin_expect(t_51 == (int32_t)t_51 && tn_fits_int(t_52, 0, t_47) && tn_fits(t_52, 0, t_47, l_27) && tn_fits(INT64_C(0), 0, t_47, l_48), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_47; v10++) {
int64_t t_53 = (((int64_t)16 * (int64_t)v7) + (int64_t)v10);
float t_54 = ((float *)d_48)[(int64_t)v10];
((float *)d_27)[t_53] = t_54;
}
} else {
for (v10 = 0; v10 < t_47; v10++) {
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(16, v7, &t_55), 0)) tn_panic(217, 15233712231, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v10, &t_56), 0)) tn_panic(217, 15233712231, 0, 0);
int64_t t_57 = (int64_t)t_56;
int64_t t_58 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_48, 0)) tn_panic(1, 15233712231, t_58, l_48);
float t_59 = ((float *)d_48)[t_58];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_27, 0)) tn_panic(1, 15233712231, t_57, l_27);
((float *)d_27)[t_57] = t_59;
}

}

}
tn_release(m_28); tn_del_round(dr_29);
}
 tn_del_out(dr_29);
static const struct { int32_t len; char d[25]; } s_60 = { 24, { 71,73,32,98,111,117,110,100,101,100,32,99,111,109,112,117,116,101,32,105,110,112,117,116,0 } };
int32_t t_61 = f_create_floats_gpu(v0, 2, v6, 0, ((tn_str *)&s_60));
return t_61;
}
static inline uint8_t f_run_gi_card(S_gpu_Gpu * v0, S_gi_card_GiCard v1, tn_arr * v2, int32_t v3, float v4, S_gi_bounce_GiSky v5) {
int32_t v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
S_gi_lattice_GiTicket v10;
tn_arr * v11;
int32_t v12;
S_gi_bounce_GiSky v13;
uint8_t v14;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
v6 = t_2;
uint8_t t_3 = (v6 == 0);
if (!t_3) {
int32_t t_4 = v1.f9;
t_3 = (v6 > t_4);
}
uint8_t t_5 = t_3;
if (!t_5) {
uint8_t t_6 = f_finite_gi_lattice(v4);
t_5 = (!t_6);
}
uint8_t t_7 = t_5;
if (!t_7) {
t_7 = (v4 <= (0.0f));
}
uint8_t t_8 = t_7;
if (!t_8) {
t_8 = (v4 > (1000.0f));
}
if (t_8) {
uint8_t t_9 = 0;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
int32_t t_10 = v1.f9;
tn_arr * t_11 = tn_del_arr_fill(t_10, &(uint8_t){ 0 }, 1, 5170, 15233712246);
v7 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(4, v6, &t_12), 0)) tn_panic(217, 15233712247, 0, 0);
tn_arr * t_13 = tn_del_arr_fill(t_12, &(int32_t){ 0 }, 4, 5163, 15233712247);
v8 = t_13;
int32_t t_14 = v6;
int64_t l_15 = v2->len; void *d_15 = (void *)v2->p;
int64_t l_16 = v7->len; void *d_16 = (void *)v7->p;
int64_t l_17 = v8->len; void *d_17 = (void *)v8->p;
int64_t t_18 = INT64_C(0) * 4;
int64_t t_19 = INT64_C(0) * 4;
int64_t t_20 = 1;
int64_t t_21 = t_19 + t_20;
int64_t t_22 = INT64_C(0) * 4;
int64_t t_23 = 2;
int64_t t_24 = t_22 + t_23;
int64_t t_25 = INT64_C(0) * 4;
int64_t t_26 = 3;
int64_t t_27 = t_25 + t_26;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_14, l_15) && tn_fits_int(t_18, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits(t_18, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1, l_17) && tn_fits_int(t_19, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits_int(t_21, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits(t_21, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1, l_17) && tn_fits_int(t_22, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits_int(t_24, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits(t_24, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1, l_17) && tn_fits_int(t_25, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits_int(t_27, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1) && tn_fits(t_27, (int64_t)(0) * 4, ((int64_t)(t_14) - 1) * 4 + 1, l_17), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_14; v9++) {
S_gi_lattice_GiTicket t_28 = ((S_gi_lattice_GiTicket *)d_15)[(int64_t)v9];
v10 = t_28;
int32_t t_29 = v10.f2;
uint8_t t_30 = (t_29 < 0);
if (!t_30) {
int32_t t_31 = v10.f2;
int32_t t_32 = v1.f9;
t_30 = (t_31 >= t_32);
}
uint8_t t_33 = t_30;
if (!t_33) {
S_vec3 t_34 = v10.f1;
uint8_t t_35 = f_finite3_gi_lattice(t_34);
t_33 = (!t_35);
}
if (t_33) {
uint8_t t_36 = 0;
tn_release(mark); tn_del_out(dr_1); return t_36;
}
int32_t t_37 = v10.f2;
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_16, 0)) tn_panic(1, 15233712251, t_38, l_16);
uint8_t t_39 = ((tn_u8 *)d_16)[t_38];
if (t_39) {
uint8_t t_40 = 0;
tn_release(mark); tn_del_out(dr_1); return t_40;
}
int32_t t_41 = v10.f2;
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_16, 0)) tn_panic(1, 15233712252, t_42, l_16);
((tn_u8 *)d_16)[t_42] = 1;
int64_t t_43 = ((int64_t)4 * (int64_t)v9);
int32_t t_44 = v10.f2;
((int32_t *)d_17)[t_43] = t_44;
int64_t t_45 = (((int64_t)4 * (int64_t)v9) + (int64_t)1);
float t_46 = v10.f1.f0;
int32_t t_47 = f__word_gi_card(t_46);
((int32_t *)d_17)[t_45] = t_47;
int64_t t_48 = (((int64_t)4 * (int64_t)v9) + (int64_t)2);
float t_49 = v10.f1.f1;
int32_t t_50 = f__word_gi_card(t_49);
((int32_t *)d_17)[t_48] = t_50;
int64_t t_51 = (((int64_t)4 * (int64_t)v9) + (int64_t)3);
float t_52 = v10.f1.f2;
int32_t t_53 = f__word_gi_card(t_52);
((int32_t *)d_17)[t_51] = t_53;
}
} else {
for (v9 = 0; v9 < t_14; v9++) {
int64_t t_54 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_15, 0)) tn_panic(1, 15233712249, t_54, l_15);
S_gi_lattice_GiTicket t_55 = ((S_gi_lattice_GiTicket *)d_15)[t_54];
v10 = t_55;
int32_t t_56 = v10.f2;
uint8_t t_57 = (t_56 < 0);
if (!t_57) {
int32_t t_58 = v10.f2;
int32_t t_59 = v1.f9;
t_57 = (t_58 >= t_59);
}
uint8_t t_60 = t_57;
if (!t_60) {
S_vec3 t_61 = v10.f1;
uint8_t t_62 = f_finite3_gi_lattice(t_61);
t_60 = (!t_62);
}
if (t_60) {
uint8_t t_63 = 0;
tn_release(mark); tn_del_out(dr_1); return t_63;
}
int32_t t_64 = v10.f2;
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_16, 0)) tn_panic(1, 15233712251, t_65, l_16);
uint8_t t_66 = ((tn_u8 *)d_16)[t_65];
if (t_66) {
uint8_t t_67 = 0;
tn_release(mark); tn_del_out(dr_1); return t_67;
}
int32_t t_68 = v10.f2;
int64_t t_69 = (int64_t)t_68;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_16, 0)) tn_panic(1, 15233712252, t_69, l_16);
((tn_u8 *)d_16)[t_69] = 1;
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(4, v9, &t_70), 0)) tn_panic(217, 15233712253, 0, 0);
int64_t t_71 = (int64_t)t_70;
int32_t t_72 = v10.f2;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_17, 0)) tn_panic(1, 15233712253, t_71, l_17);
((int32_t *)d_17)[t_71] = t_72;
int32_t t_73; if (__builtin_expect(__builtin_mul_overflow(4, v9, &t_73), 0)) tn_panic(217, 15233712254, 0, 0);
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(t_73, 1, &t_74), 0)) tn_panic(217, 15233712254, 0, 0);
int64_t t_75 = (int64_t)t_74;
float t_76 = v10.f1.f0;
int32_t t_77 = f__word_gi_card(t_76);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_17, 0)) tn_panic(1, 15233712254, t_75, l_17);
((int32_t *)d_17)[t_75] = t_77;
int32_t t_78; if (__builtin_expect(__builtin_mul_overflow(4, v9, &t_78), 0)) tn_panic(217, 15233712255, 0, 0);
int32_t t_79; if (__builtin_expect(__builtin_add_overflow(t_78, 2, &t_79), 0)) tn_panic(217, 15233712255, 0, 0);
int64_t t_80 = (int64_t)t_79;
float t_81 = v10.f1.f1;
int32_t t_82 = f__word_gi_card(t_81);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_17, 0)) tn_panic(1, 15233712255, t_80, l_17);
((int32_t *)d_17)[t_80] = t_82;
int32_t t_83; if (__builtin_expect(__builtin_mul_overflow(4, v9, &t_83), 0)) tn_panic(217, 15233712256, 0, 0);
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(t_83, 3, &t_84), 0)) tn_panic(217, 15233712256, 0, 0);
int64_t t_85 = (int64_t)t_84;
float t_86 = v10.f1.f2;
int32_t t_87 = f__word_gi_card(t_86);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_17, 0)) tn_panic(1, 15233712256, t_85, l_17);
((int32_t *)d_17)[t_85] = t_87;
}

}

void * t_88 = v0->f0;
int32_t t_89 = v1.f4;
void * t_90 = f_inside_ints(v8, INT64_C(0));
int64_t t_91 = f_data_at(t_88, 2, ((int64_t)t_89), INT64_C(0), t_90, (INT64_C(16) * ((int64_t)((int64_t)v6))));
uint8_t t_92 = (t_91 == INT64_C(0));
if (!t_92) {
int32_t t_93 = v1.f0;
uint8_t t_94 = f_begin_compute(v0, t_93);
t_92 = (!t_94);
}
if (t_92) {
uint8_t t_95 = 0;
tn_release(mark); tn_del_out(dr_1); return t_95;
}
int32_t t_96 = v1.f1;
int32_t t_97 = v1.f3;
int32_t t_98 = v1.f4;
int32_t t_99 = v1.f2;
tn_arr * t_100 = tn_del_arr_new(0, 4, 4, 5163, 15233712259);
((int32_t *)t_100->p)[0] = t_96;
((int32_t *)t_100->p)[1] = t_97;
((int32_t *)t_100->p)[2] = t_98;
((int32_t *)t_100->p)[3] = t_99;
v11 = t_100;
int64_t l_101 = v11->len; void *d_101 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_101), 1), 1, 1.0)) {
for (v12 = 0; v12 < 4; v12++) {
int32_t t_102 = ((int32_t *)d_101)[(int64_t)v12];
f_compute_buffer(v0, v12, t_102);
}
} else {
for (v12 = 0; v12 < 4; v12++) {
int64_t t_103 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_101, 0)) tn_panic(1, 15233712260, t_103, l_101);
int32_t t_104 = ((int32_t *)d_101)[t_103];
f_compute_buffer(v0, v12, t_104);
}

}

int32_t t_105 = v1.f5;
uint8_t t_106 = f_compute_image(v0, 0, t_105);
if ((!t_106)) {
f_end_compute(v0);
uint8_t t_107 = 0;
tn_release(mark); tn_del_out(dr_1); return t_107;
}
v13 = v5;
int32_t t_108 = v1.f6;
int64_t t_109 = f_shader_cvt_u32_int(t_108);
if (__builtin_expect((uint32_t)t_109 != t_109, 0)) tn_panic(17, 15233712266, t_109, 5);
int32_t t_110 = v1.f8;
int64_t t_111 = f_shader_cvt_u32_int(t_110);
if (__builtin_expect((uint32_t)t_111 != t_111, 0)) tn_panic(17, 15233712266, t_111, 5);
int64_t t_112 = f_shader_cvt_u32_int(v6);
if (__builtin_expect((uint32_t)t_112 != t_112, 0)) tn_panic(17, 15233712266, t_112, 5);
int64_t t_113 = f_shader_cvt_u32_int(v3);
if (__builtin_expect((uint32_t)t_113 != t_113, 0)) tn_panic(17, 15233712266, t_113, 5);
int64_t t_114 = f__bits_gi_card(v4);
if (__builtin_expect((uint32_t)t_114 != t_114, 0)) tn_panic(17, 15233712266, t_114, 5);
int32_t t_115 = v1.f7;
int64_t t_116 = f_shader_cvt_u32_int(t_115);
if (__builtin_expect((uint32_t)t_116 != t_116, 0)) tn_panic(17, 15233712266, t_116, 5);
float t_117 = v13.f0.f0;
int64_t t_118 = f__bits_gi_card(t_117);
if (__builtin_expect((uint32_t)t_118 != t_118, 0)) tn_panic(17, 15233712266, t_118, 5);
float t_119 = v13.f0.f1;
int64_t t_120 = f__bits_gi_card(t_119);
if (__builtin_expect((uint32_t)t_120 != t_120, 0)) tn_panic(17, 15233712266, t_120, 5);
float t_121 = v13.f0.f2;
int64_t t_122 = f__bits_gi_card(t_121);
if (__builtin_expect((uint32_t)t_122 != t_122, 0)) tn_panic(17, 15233712266, t_122, 5);
float t_123 = v13.f3;
int64_t t_124 = f__bits_gi_card(t_123);
if (__builtin_expect((uint32_t)t_124 != t_124, 0)) tn_panic(17, 15233712266, t_124, 5);
float t_125 = v13.f1.f0;
int64_t t_126 = f__bits_gi_card(t_125);
if (__builtin_expect((uint32_t)t_126 != t_126, 0)) tn_panic(17, 15233712267, t_126, 5);
float t_127 = v13.f1.f1;
int64_t t_128 = f__bits_gi_card(t_127);
if (__builtin_expect((uint32_t)t_128 != t_128, 0)) tn_panic(17, 15233712267, t_128, 5);
float t_129 = v13.f1.f2;
int64_t t_130 = f__bits_gi_card(t_129);
if (__builtin_expect((uint32_t)t_130 != t_130, 0)) tn_panic(17, 15233712267, t_130, 5);
float t_131 = v13.f4;
int64_t t_132 = f__bits_gi_card(t_131);
if (__builtin_expect((uint32_t)t_132 != t_132, 0)) tn_panic(17, 15233712267, t_132, 5);
float t_133 = v13.f2.f0;
int64_t t_134 = f__bits_gi_card(t_133);
if (__builtin_expect((uint32_t)t_134 != t_134, 0)) tn_panic(17, 15233712267, t_134, 5);
float t_135 = v13.f2.f1;
int64_t t_136 = f__bits_gi_card(t_135);
if (__builtin_expect((uint32_t)t_136 != t_136, 0)) tn_panic(17, 15233712267, t_136, 5);
float t_137 = v13.f2.f2;
int64_t t_138 = f__bits_gi_card(t_137);
if (__builtin_expect((uint32_t)t_138 != t_138, 0)) tn_panic(17, 15233712267, t_138, 5);
tn_arr * t_139 = tn_arr_new(20, 4, 15233712266);
((uint32_t *)t_139->p)[0] = t_109;
((uint32_t *)t_139->p)[1] = t_111;
((uint32_t *)t_139->p)[2] = t_112;
((uint32_t *)t_139->p)[3] = t_113;
((uint32_t *)t_139->p)[4] = t_114;
((uint32_t *)t_139->p)[5] = t_116;
((uint32_t *)t_139->p)[6] = INT64_C(0);
((uint32_t *)t_139->p)[7] = INT64_C(0);
((uint32_t *)t_139->p)[8] = t_118;
((uint32_t *)t_139->p)[9] = t_120;
((uint32_t *)t_139->p)[10] = t_122;
((uint32_t *)t_139->p)[11] = t_124;
((uint32_t *)t_139->p)[12] = t_126;
((uint32_t *)t_139->p)[13] = t_128;
((uint32_t *)t_139->p)[14] = t_130;
((uint32_t *)t_139->p)[15] = t_132;
((uint32_t *)t_139->p)[16] = t_134;
((uint32_t *)t_139->p)[17] = t_136;
((uint32_t *)t_139->p)[18] = t_138;
((uint32_t *)t_139->p)[19] = INT64_C(0);
f_compute_words(v0, t_139);
uint8_t t_140 = f_dispatch_gpu(v0, ((int64_t)v6), INT64_C(1));
v14 = t_140;
f_end_compute(v0);
uint8_t t_141 = v14;
tn_release(mark); tn_del_out(dr_1); return t_141;
}
static inline int64_t f__bits_gi_card(float v0) {
int64_t t_1 = f_bits_gpu(v0);
int64_t t_2 = f_shader_cvt_u32_i64(((tn_i128)t_1));
return t_2;
}
static inline int32_t f__word_gi_card(float v0) {
int64_t t_1 = f_bits_gpu(v0);
return ((int32_t)(t_1));
}
static inline uint8_t f_good_tris(tn_arr * v0) {
S_gi_tree_GiTri v1;
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v1 = ((S_gi_tree_GiTri *)t_1->p)[it_1];
uint8_t t_3 = f_good_tri(v1);
if ((!t_3)) {
return 0;
}
}


return 1;
}
static inline int32_t f_changed_pages(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
v3 = (2048 * 16);
v4 = 0;
v5 = 0;
int64_t l_1 = v2->len; void *d_1 = (void *)v2->p;
for (;;) {
int32_t t_2 = v1->len;
if (!(v5 < t_2)) break;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v5, v3, &t_3), 0)) tn_panic(217, 15233712359, 0, 0);
int32_t t_4 = v1->len;
int32_t t_5 = t_4 < t_3 ? t_4 : t_3;
v6 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v5, v3, &t_6), 0)) tn_panic(217, 15233712360, 0, 0);
int32_t t_7 = v0->len;
int32_t t_8 = t_7 < t_6 ? t_7 : t_6;
uint8_t t_9 = (t_8 != v6);
if (!t_9) {
uint8_t t_10 = f__differs_gi_card(v0, v1, v5, v6);
t_9 = t_10;
}
if (t_9) {
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_1, 0)) tn_panic(1, 15233712361, t_11, l_1);
((int32_t *)d_1)[t_11] = (v5 / v3);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_12), 0)) tn_panic(217, 15233712362, 0, 0);
v4 = t_12;
}
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, v3, &t_13), 0)) tn_panic(217, 15233712364, 0, 0);
v5 = t_13;
}


return v4;
}
static inline uint8_t f__differs_gi_card(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1 = v3;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_1, l_2) && tn_fits(INT64_C(0), v2, t_1, l_3), 1), 1, 1.0)) {
for (v4 = v2; v4 < t_1; v4++) {
int32_t t_4 = ((int32_t *)d_2)[(int64_t)v4];
int32_t t_5 = ((int32_t *)d_3)[(int64_t)v4];
if ((t_4 != t_5)) {
return 1;
}
}
} else {
for (v4 = v2; v4 < t_1; v4++) {
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 15233712370, t_6, l_2);
int32_t t_7 = ((int32_t *)d_2)[t_6];
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 15233712370, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
if ((t_7 != t_9)) {
return 1;
}
}

}

return 0;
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
static inline int64_t f_shader_cvt_u32_int(int32_t v0) {
return (((int64_t)((int64_t)v0)) & INT64_C(4294967295));
}
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0) {
tn_i128 t_1 = (((tn_i128)v0) & ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(4294967295))));
if (__builtin_expect((tn_u128)(int64_t)t_1 != (tn_u128)t_1, 0)) tn_no_fit(t_1, t_1 < 0, 6, 16777217);
return ((int64_t)t_1);
}
static inline int32_t f_before_gi_pages(S_gi_pages_WordRows * v0) {
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = v0->f2;
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 11140071624, 0, 0);
return (t_2 / t_3);
}
static inline int32_t f_many_gi_pages(S_gi_pages_WordRows * v0) {
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = v0->f2;
if (__builtin_expect(t_3 == 0, 0)) tn_panic(2, 11140071625, 0, 0);
return (t_2 / t_3);
}
static inline int32_t f_bytes_gi_pages(S_gi_pages_WordRows * v0) {
int32_t t_1 = v0->f2;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(4, t_1, &t_2), 0)) tn_panic(217, 11140071626, 0, 0);
return t_2;
}
static inline uint8_t f_differ_gi_pages(S_gi_pages_WordRows * v0, int32_t v1, int32_t v2) {
tn_arr * t_1 = v0->f0;
tn_arr * t_2 = v0->f1;
int32_t t_3 = v0->f2;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, t_3, &t_4), 0)) tn_panic(217, 11140071627, 0, 0);
int32_t t_5 = v0->f2;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v2, t_5, &t_6), 0)) tn_panic(217, 11140071627, 0, 0);
uint8_t t_7 = f__differs_gi_pages(t_1, t_2, t_4, t_6);
return t_7;
}
static inline uint8_t f_send_gi_pages(S_gi_pages_WordRows * v0, S_gpu_Gpu * v1, int32_t v2, int32_t v3, int32_t v4) {
tn_arr * t_1 = v0->f1;
int32_t t_2 = v0->f2;
int32_t t_3 = v0->f2;
uint8_t t_4 = f__send_gi_pages(v1, v2, t_1, v3, (INT64_C(4) * ((int64_t)((int64_t)t_2))), v4, ((INT64_C(4) * ((int64_t)((int64_t)t_3))) * ((int64_t)((int64_t)v3))));
return t_4;
}
static inline S_gi_pages_GiPatch f_patch_rows_gi_pages_WordRows_(S_gi_pages_WordRows * v0, uint8_t v1, tn_arr * v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_many_gi_pages(v0);
v3 = t_1;
int32_t t_2;
uint8_t t_3 = v1;
switch (t_3) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
int32_t t_4 = f_before_gi_pages(v0);
int32_t t_5 = v3 < t_4 ? v3 : t_4;
t_2 = t_5;
break;
}
}
v4 = t_2;
if ((v3 == 0)) {
return ((S_gi_pages_GiPatch){ .f0 = 0, .f1 = 0, .f2 = 0, .f3 = 0 });
}
v5 = 0;
v6 = 0;
v7 = (-1);
v8 = 0;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
for (;;) {
if (!(v8 <= v3)) break;
uint8_t t_7 = (v7 < 0);
if (t_7) {
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v8, 16, &t_8), 0)) tn_panic(217, 11140071721, 0, 0);
t_7 = (t_8 <= v4);
}
uint8_t t_9 = t_7;
if (t_9) {
uint8_t t_10 = f_differ_gi_pages(v0, v8, 16);
t_9 = (!t_10);
}
if (t_9) {
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v8, 16, &t_11), 0)) tn_panic(217, 11140071722, 0, 0);
v8 = t_11;
continue;
}
uint8_t t_12 = (v8 < v3);
if (t_12) {
uint8_t t_13 = (v8 >= v4);
if (!t_13) {
uint8_t t_14 = f_differ_gi_pages(v0, v8, 1);
t_13 = t_14;
}
t_12 = t_13;
}
if (t_12) {
if ((v7 < 0)) {
v7 = v8;
}
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_15), 0)) tn_panic(217, 11140071727, 0, 0);
v5 = t_15;
} else {
if ((v7 >= 0)) {
int32_t t_16 = v2->len;
if ((v6 < t_16)) {
int64_t t_17 = (int64_t)v6;
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(v8, v7, &t_18), 0)) tn_panic(217, 11140071729, 0, 0);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_6, 0)) tn_panic(1, 11140071729, t_17, l_6);
((S_gi_tree_GiRow *)d_6)[t_17] = ((S_gi_tree_GiRow){ .f0 = v7, .f1 = t_18 });
}
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_19), 0)) tn_panic(217, 11140071730, 0, 0);
v6 = t_19;
v7 = (-1);
}
}
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_20), 0)) tn_panic(217, 11140071733, 0, 0);
v8 = t_20;
}


uint8_t t_21 = v1;
if (!t_21) {
int32_t t_22 = v2->len;
t_21 = (v6 > t_22);
}
uint8_t t_23 = t_21;
if (!t_23) {
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v3, 3, &t_24), 0)) tn_panic(217, 11140071735, 0, 0);
t_23 = (v5 > (t_24 / 5));
}
if (t_23) {
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 11140071736, t_25, v2->len);
((S_gi_tree_GiRow *)v2->p)[t_25] = ((S_gi_tree_GiRow){ .f0 = 0, .f1 = v3 });
return ((S_gi_pages_GiPatch){ .f0 = 1, .f1 = v5, .f2 = v3, .f3 = 1 });
}
return ((S_gi_pages_GiPatch){ .f0 = 0, .f1 = v5, .f2 = v5, .f3 = v6 });
}
static inline S_gi_card_GiSent f_send_rows_gi_pages_WordRows__gi_pages_WordRows_(S_gpu_Gpu * v0, S_gi_card_GiHeld v1, uint8_t v2, S_gi_pages_WordRows * v3, S_gi_pages_WordRows * v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
uint8_t v9;
uint8_t v10;
int32_t v11;
int32_t v12;
S_gi_card__Part v13;
S_gi_card__Part v14;
int32_t t_1 = f_many_gi_pages(v3);
v5 = t_1;
int32_t t_2 = f_many_gi_pages(v4);
v6 = t_2;
int32_t t_3 = v1.f2;
int32_t t_4 = f_grow_gi_pages(t_3, v5, 8192);
v7 = t_4;
int32_t t_5 = v1.f3;
int32_t t_6 = f_grow_gi_pages(t_5, v6, 20480);
v8 = t_6;
int32_t t_7 = v1.f2;
v9 = (v7 > t_7);
int32_t t_8 = v1.f3;
v10 = (v8 > t_8);
v11 = 0;
v12 = 0;
if (v9) {
static const struct { int32_t len; char d[25]; } s_9 = { 24, { 71,73,32,98,111,117,110,100,101,100,32,99,111,109,112,117,116,101,32,105,110,112,117,116,0 } };
int32_t t_10 = f_create_buffer(v0, 2, (INT64_C(64) * ((int64_t)((int64_t)v7))), 0, ((tn_str *)&s_9));
v11 = t_10;
if ((v11 == 0)) {
S_gi_card_GiSent t_11 = f__refused_gi_card(0, 0, 0);
return t_11;
}
}
if (v10) {
static const struct { int32_t len; char d[25]; } s_12 = { 24, { 71,73,32,98,111,117,110,100,101,100,32,99,111,109,112,117,116,101,32,105,110,112,117,116,0 } };
int32_t t_13 = f_create_buffer(v0, 2, (INT64_C(48) * ((int64_t)((int64_t)v8))), 0, ((tn_str *)&s_12));
v12 = t_13;
if ((v12 == 0)) {
S_gi_card_GiSent t_14 = f__refused_gi_card(v11, 0, 0);
return t_14;
}
}
int32_t t_15;
uint8_t t_16 = v9;
switch (t_16) {
case INT64_C(1):
{
t_15 = v11;
break;
}
default: {
int32_t t_17 = v1.f0;
t_15 = t_17;
break;
}
}
uint8_t t_18 = v9;
if (!t_18) {
t_18 = (!v2);
}
S_gi_card__Part t_19 = f__send_gi_pages_WordRows_(v0, t_15, v3, t_18);
v13 = t_19;
uint8_t t_20 = v13.f3;
if ((!t_20)) {
S_gi_card_GiSent t_21 = f__refused_gi_card(v11, v12, 1);
return t_21;
}
int32_t t_22;
uint8_t t_23 = v10;
switch (t_23) {
case INT64_C(1):
{
t_22 = v12;
break;
}
default: {
int32_t t_24 = v1.f1;
t_22 = t_24;
break;
}
}
uint8_t t_25 = v10;
if (!t_25) {
t_25 = (!v2);
}
S_gi_card__Part t_26 = f__send_gi_pages_WordRows_(v0, t_22, v4, t_25);
v14 = t_26;
uint8_t t_27 = v14.f3;
uint8_t t_28 = (!t_27);
if (!t_28) {
uint8_t t_29 = f_healthy_gpu(v0);
t_28 = (!t_29);
}
if (t_28) {
S_gi_card_GiSent t_30 = f__refused_gi_card(v11, v12, 1);
return t_30;
}
int64_t t_31 = v13.f0;
int64_t t_32 = v14.f0;
int32_t t_33 = v13.f1;
int32_t t_34 = v14.f1;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_33, t_34, &t_35), 0)) tn_panic(217, 15233712185, 0, 0);
uint8_t t_36 = v9;
if (!t_36) {
t_36 = v10;
}
uint8_t t_37 = t_36;
if (!t_37) {
uint8_t t_38 = v13.f2;
t_37 = t_38;
}
uint8_t t_39 = t_37;
if (!t_39) {
uint8_t t_40 = v14.f2;
t_39 = t_40;
}
S_gi_card_GiSent t_41 = (S_gi_card_GiSent){ .f0 = (t_31 + t_32), .f1 = ((S_gi_card_GiHeld){ .f0 = v11, .f1 = v12, .f2 = v7, .f3 = v8 }), .f2 = t_35, .f3 = t_39, .f4 = 1, .f5 = 1 };
return t_41;
}
static inline S_gi_card__Part f__send_gi_pages_WordRows_(S_gpu_Gpu * v0, int32_t v1, S_gi_pages_WordRows * v2, uint8_t v3) {
int32_t v4;
int64_t v5;
tn_arr * v6;
S_gi_pages_GiPatch v7;
int64_t v8;
int32_t v9;
int64_t v10;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f_many_gi_pages(v2);
v4 = t_2;
int32_t t_3 = f_bytes_gi_pages(v2);
v5 = ((int64_t)((int64_t)t_3));
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_4), 0)) tn_panic(217, 15233712201, 0, 0);
int32_t t_5 = t_4 < 16 ? t_4 : 16;
tn_arr * t_6 = tn_arr_fill(t_5, (S_gi_tree_GiRow[]){ ((S_gi_tree_GiRow){ .f0 = 0, .f1 = 0 }) }, sizeof(S_gi_tree_GiRow), 15233712201);
v6 = t_6;
S_gi_pages_GiPatch t_7 = f_patch_rows_gi_pages_WordRows_(v2, v3, v6);
v7 = t_7;
v8 = INT64_C(0);
int32_t t_8 = v7.f3;
int32_t t_9 = t_8;
int64_t l_10 = v6->len; void *d_10 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_9, l_10), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_9; v9++) {
int64_t t_11 = (int64_t)v9;
int32_t t_12 = ((S_gi_tree_GiRow *)d_10)[t_11].f1;
v10 = (v5 * ((int64_t)((int64_t)t_12)));
int64_t t_13 = (int64_t)v9;
int32_t t_14 = ((S_gi_tree_GiRow *)d_10)[t_13].f0;
int64_t t_15 = (int64_t)v9;
int32_t t_16 = ((S_gi_tree_GiRow *)d_10)[t_15].f1;
uint8_t t_17 = f_send_gi_pages(v2, v0, v1, t_14, t_16);
if ((!t_17)) {
S_gi_card__Part t_18 = ((S_gi_card__Part){ .f0 = INT64_C(0), .f1 = 0, .f2 = 0, .f3 = 0 });
tn_release(mark); tn_del_out(dr_1); return t_18;
}
v8 = (v8 + v10);
}
} else {
for (v9 = 0; v9 < t_9; v9++) {
int64_t t_19 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_10, 0)) tn_panic(1, 15233712205, t_19, l_10);
int32_t t_20 = ((S_gi_tree_GiRow *)d_10)[t_19].f1;
v10 = (v5 * ((int64_t)((int64_t)t_20)));
int64_t t_21 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_10, 0)) tn_panic(1, 15233712206, t_21, l_10);
int32_t t_22 = ((S_gi_tree_GiRow *)d_10)[t_21].f0;
int64_t t_23 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_10, 0)) tn_panic(1, 15233712206, t_23, l_10);
int32_t t_24 = ((S_gi_tree_GiRow *)d_10)[t_23].f1;
uint8_t t_25 = f_send_gi_pages(v2, v0, v1, t_22, t_24);
if ((!t_25)) {
S_gi_card__Part t_26 = ((S_gi_card__Part){ .f0 = INT64_C(0), .f1 = 0, .f2 = 0, .f3 = 0 });
tn_release(mark); tn_del_out(dr_1); return t_26;
}
v8 = (v8 + v10);
}

}

int32_t t_27 = v7.f3;
int32_t t_28 = v7.f0;
uint8_t t_29 = (t_28 != 0);
if (!t_29) {
uint8_t t_30 = v3;
if (t_30) {
t_30 = (v4 > 0);
}
t_29 = t_30;
}
S_gi_card__Part t_31 = ((S_gi_card__Part){ .f0 = v8, .f1 = t_27, .f2 = t_29, .f3 = 1 });
tn_release(mark); tn_del_out(dr_1); return t_31;
}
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
typedef struct GiTicket { int64_t revision; vec3 place; int32_t at; int32_t reasons; } GiTicket; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiTicket) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(GiTicket) == 8);
FL_STATIC_ASSERT(offsetof(GiTicket, revision) == 0);
FL_STATIC_ASSERT(offsetof(GiTicket, place) == 8);
FL_STATIC_ASSERT(offsetof(GiTicket, at) == 20);
FL_STATIC_ASSERT(offsetof(GiTicket, reasons) == 24);
typedef struct GiSky { vec3 sun_way; vec3 sun_color; vec3 sky_color; float sun; float sky; } GiSky; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiSky) == 44);
FL_STATIC_ASSERT(FL_ALIGNOF(GiSky) == 4);
FL_STATIC_ASSERT(offsetof(GiSky, sun_way) == 0);
FL_STATIC_ASSERT(offsetof(GiSky, sun_color) == 12);
FL_STATIC_ASSERT(offsetof(GiSky, sky_color) == 24);
FL_STATIC_ASSERT(offsetof(GiSky, sun) == 36);
FL_STATIC_ASSERT(offsetof(GiSky, sky) == 40);
typedef struct GiLamp { int64_t key; vec3 place; vec3 color; vec3 way; float radius; float power; float inner; float outer; } GiLamp; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiLamp) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(GiLamp) == 8);
FL_STATIC_ASSERT(offsetof(GiLamp, key) == 0);
FL_STATIC_ASSERT(offsetof(GiLamp, place) == 8);
FL_STATIC_ASSERT(offsetof(GiLamp, color) == 20);
FL_STATIC_ASSERT(offsetof(GiLamp, way) == 32);
FL_STATIC_ASSERT(offsetof(GiLamp, radius) == 44);
FL_STATIC_ASSERT(offsetof(GiLamp, power) == 48);
FL_STATIC_ASSERT(offsetof(GiLamp, inner) == 52);
FL_STATIC_ASSERT(offsetof(GiLamp, outer) == 56);
typedef struct GiTri { vec4 a; vec4 b; vec4 c; vec4 color; } GiTri; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiTri) == 64);
FL_STATIC_ASSERT(FL_ALIGNOF(GiTri) == 4);
FL_STATIC_ASSERT(offsetof(GiTri, a) == 0);
FL_STATIC_ASSERT(offsetof(GiTri, b) == 16);
FL_STATIC_ASSERT(offsetof(GiTri, c) == 32);
FL_STATIC_ASSERT(offsetof(GiTri, color) == 48);
typedef struct GiHeld { int32_t tris; int32_t nodes; int32_t tri_room; int32_t node_room; } GiHeld; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiHeld) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(GiHeld) == 4);
FL_STATIC_ASSERT(offsetof(GiHeld, tris) == 0);
FL_STATIC_ASSERT(offsetof(GiHeld, nodes) == 4);
FL_STATIC_ASSERT(offsetof(GiHeld, tri_room) == 8);
FL_STATIC_ASSERT(offsetof(GiHeld, node_room) == 12);
typedef struct GiSent { int64_t bytes; GiHeld now; int32_t parts; bool full; bool ok; bool begun; } GiSent; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiSent) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(GiSent) == 8);
FL_STATIC_ASSERT(offsetof(GiSent, bytes) == 0);
FL_STATIC_ASSERT(offsetof(GiSent, now) == 8);
FL_STATIC_ASSERT(offsetof(GiSent, parts) == 24);
FL_STATIC_ASSERT(offsetof(GiSent, full) == 28);
FL_STATIC_ASSERT(offsetof(GiSent, ok) == 29);
FL_STATIC_ASSERT(offsetof(GiSent, begun) == 30);
typedef struct GiCard { int32_t kernel; int32_t tris; int32_t nodes; int32_t lamps; int32_t jobs; int32_t picture; int32_t tri_count; int32_t node_count; int32_t lamp_count; int32_t probes; } GiCard; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GiCard) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(GiCard) == 4);
FL_STATIC_ASSERT(offsetof(GiCard, kernel) == 0);
FL_STATIC_ASSERT(offsetof(GiCard, tris) == 4);
FL_STATIC_ASSERT(offsetof(GiCard, nodes) == 8);
FL_STATIC_ASSERT(offsetof(GiCard, lamps) == 12);
FL_STATIC_ASSERT(offsetof(GiCard, jobs) == 16);
FL_STATIC_ASSERT(offsetof(GiCard, picture) == 20);
FL_STATIC_ASSERT(offsetof(GiCard, tri_count) == 24);
FL_STATIC_ASSERT(offsetof(GiCard, node_count) == 28);
FL_STATIC_ASSERT(offsetof(GiCard, lamp_count) == 32);
FL_STATIC_ASSERT(offsetof(GiCard, probes) == 36);
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GiTicket
#define FL_TYPE_fl_arr_GiTicket
typedef struct { GiTicket *ptr; int64_t len; } fl_arr_GiTicket;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GiTicket) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GiLamp
#define FL_TYPE_fl_arr_GiLamp
typedef struct { GiLamp *ptr; int64_t len; } fl_arr_GiLamp;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GiLamp) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GiTri
#define FL_TYPE_fl_arr_GiTri
typedef struct { GiTri *ptr; int64_t len; } fl_arr_GiTri;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GiTri) == FL_ALIGNOF(int64_t));
#endif
GiSent nemi_fdg_gi_send(void *door, GiHeld held, bool sure, fl_arr_int tris_before, fl_arr_int nodes_before, fl_arr_int tris, fl_arr_int nodes);
int32_t nemi_fdg_gi_lamps(void *door, fl_arr_GiLamp all);
bool nemi_fdg_gi_run(void *door, GiCard c, fl_arr_GiTicket tickets, int32_t rays, float reach, GiSky sky);
bool nemi_fdg_gi_good_tris(fl_arr_GiTri tris);
int32_t nemi_fdg_gi_changed_pages(fl_arr_int before, fl_arr_int now, fl_arr_int a2);
static inline S_gi_bounce_GiSky fl_in_GiSky(GiSky v) { S_gi_bounce_GiSky r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(GiSky) == sizeof(S_gi_bounce_GiSky));
static inline S_gi_card_GiHeld fl_in_GiHeld(GiHeld v) { S_gi_card_GiHeld r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(GiHeld) == sizeof(S_gi_card_GiHeld));
static inline GiSent fl_out_GiSent(S_gi_card_GiSent v) { GiSent r; memcpy(&r, &v, sizeof r); return r; }
static inline S_gi_card_GiCard fl_in_GiCard(GiCard v) { S_gi_card_GiCard r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(GiCard) == sizeof(S_gi_card_GiCard));
__attribute__((visibility("default"))) GiSent nemi_fdg_gi_send(void *fl_a0, GiHeld fl_a1, bool fl_a2, fl_arr_int fl_a3, fl_arr_int fl_a4, fl_arr_int fl_a5, fl_arr_int fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_gi_card_GiHeld q1 = fl_in_GiHeld(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int room = tn_lib_room(4);
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		S_gi_card_GiSent x = f_gi_send(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		GiSent r = fl_out_GiSent(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	GiSent r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_gi_lamps(void *fl_a0, fl_arr_GiLamp fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(S_gi_bounce_GiLamp));
		int32_t x = f_gi_lamps(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_gi_run(void *fl_a0, GiCard fl_a1, fl_arr_GiTicket fl_a2, int32_t fl_a3, float fl_a4, GiSky fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_gi_card_GiCard q1 = fl_in_GiCard(fl_a1);
		int32_t q3 = (int32_t)(fl_a3);
		float q4 = (float)(fl_a4);
		S_gi_bounce_GiSky q5 = fl_in_GiSky(fl_a5);
		tn_arr * q2 = tn_lib_view((fl_a2).ptr, (fl_a2).len, sizeof(S_gi_lattice_GiTicket));
		uint8_t x = f_gi_run(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_gi_good_tris(fl_arr_GiTri fl_a0) {
	if (TN_LIKELY(tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_ok(); // a short call
		uint8_t x = f_gi_good_tris(&s0);
		return ((x) != 0);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_gi_tree_GiTri));
		uint8_t x = f_gi_good_tris(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_gi_changed_pages(fl_arr_int fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_gi_changed_pages(&s0, &s1, &s2);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (int32_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		int32_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t x = f_gi_changed_pages(q0, q1, q2);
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
