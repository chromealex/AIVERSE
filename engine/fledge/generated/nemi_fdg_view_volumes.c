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
typedef struct S_vec3 S_vec3;
struct S_vec3 { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vec3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vec3, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vec3) == 12, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern double x_sin(double) __asm__(TN_S1(__USER_LABEL_PREFIX__) "sin") __attribute__((const));
#define x_expf expf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static inline int64_t f_gas_gpu_bytes(int64_t v0);
static inline uint8_t f_gas_gpu_make(void * v0, int64_t v1, void * v2, tn_arr * v3);
static void f_gas_gpu_destroy(void * v0, tn_arr * v1);
static void f_gas_gpu_mark(void * v0, tn_arr * v1);
static tn_str * f_gas_gpu_step(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, float v9);
static tn_str * f_gas_gpu_clear(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, float v9);
static tn_str * f_gas_gpu_give(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int64_t v6, float v7, float v8, float v9);
static inline uint8_t f_volume_undoes(tn_arr * v0, tn_arr * v1, float v2);
static inline int32_t f_volume_head(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6);
static inline int32_t f_volume_draw_on(void * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10);
static inline double f_sin(double v0);
static inline float f_expf_math(float v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_address(void * v0);
static void * f_nothing_gpu(void);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline float f__pulse(float v0, int32_t v1);
static void f_flicker_gas_box(tn_arr * v0, int32_t v1);
static inline int64_t f_bytes_gas_gpu(int64_t v0);
static inline uint8_t f_make_gas_gpu(S_gpu_Gpu * v0, int64_t v1, void * v2, tn_arr * v3);
static inline int32_t f__storage_gas_gpu(S_gpu_Gpu * v0, int64_t v1, tn_str * v2);
static void f_destroy(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_ready_gas_gpu(S_gpu_Gpu * v0);
static void f_mark_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1);
static inline int64_t f__bits_gas_gpu(float v0);
static void f__place_gas_gpu(tn_arr * v0, int32_t v1, S_vec3 v2);
static tn_arr * f_numbers_gas_gpu(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, float v5, int64_t v6);
static void f__source_gas_gpu(tn_arr * v0, int32_t v1, tn_arr * v2, float v3);
static inline uint8_t f__pass_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int64_t v8);
static inline uint8_t f__walls_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static tn_str * f_clear_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static tn_str * f_step_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static tn_str * f__step_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static tn_str * f_give_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int64_t v6, S_vec3 v7);
static inline int64_t f__bits_volume_draw(float v0);
static inline uint8_t f_undoes(tn_arr * v0, tn_arr * v1, float v2);
static inline int64_t f__byte_volume_draw(float v0);
static tn_arr * f_numbers_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6);
static inline int32_t f_head_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6);
static inline int32_t f_draw_volume_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, int32_t v7, int32_t v8);
static inline int64_t f_shader_x_bcu_float(float v0);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec3 f_shader_fn_normalize_vec3(S_vec3 v0);
static inline float f_shader_fn_length_vec3(S_vec3 v0);
static inline float f_shader_fn_dot_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline int64_t f_gas_gpu_bytes(int64_t v0) {
int64_t t_1 = f_bytes_gas_gpu(v0);
return t_1;
}
static inline uint8_t f_gas_gpu_make(void * v0, int64_t v1, void * v2, tn_arr * v3) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
uint8_t t_2 = f_make_gas_gpu(t_1, v1, v2, v3);
return t_2;
}
static void f_gas_gpu_destroy(void * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v0;
f_destroy(t_2, v1);
tn_release(mark); tn_del_out(dr_1);
}
static void f_gas_gpu_mark(void * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v0;
f_mark_gas_gpu(t_2, v1);
tn_release(mark); tn_del_out(dr_1);
}
static tn_str * f_gas_gpu_step(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, float v9) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 45801799694, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
tn_arr * t_4 = f_numbers_gas_gpu(v4, v5, v6, v7, v8, v9, t_3);
tn_str * t_5 = f_step_gas_gpu(t_1, v1, v2, v3, t_4, v6);
return t_5;
}
static tn_str * f_gas_gpu_clear(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, float v9) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 45801799697, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
tn_arr * t_4 = f_numbers_gas_gpu(v4, v5, v6, v7, v8, v9, t_3);
tn_str * t_5 = f_clear_gas_gpu(t_1, v1, v2, v3, t_4);
return t_5;
}
static tn_str * f_gas_gpu_give(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int64_t v6, float v7, float v8, float v9) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_vec3 t_2 = f_shader_new_vec3_float_float_float(v7, v8, v9);
tn_str * t_3 = f_give_gas_gpu(t_1, v1, v2, v3, v4, v5, v6, t_2);
return t_3;
}
static inline uint8_t f_volume_undoes(tn_arr * v0, tn_arr * v1, float v2) {
uint8_t t_1 = f_undoes(v0, v1, v2);
return t_1;
}
static inline int32_t f_volume_head(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6) {
int32_t t_1 = f_head_volume_draw(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline int32_t f_volume_draw_on(void * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, tn_arr * v8, tn_arr * v9, tn_arr * v10) {
S_gpu_Gpu * v11;
tn_arr * v12;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
v11 = t_1;
int64_t t_2 = f_fact_gpu(v11, 2);
int64_t t_3 = f_fact_gpu(v11, 1);
tn_arr * t_4 = f_numbers_volume_draw(v6, v7, v8, v9, v10, (t_2 != INT64_C(0)), (t_3 != INT64_C(0)));
v12 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v7->len, 0)) tn_panic(1, 45801799710, t_5, v7->len);
int64_t t_6 = ((uint32_t *)v7->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 45801799710, t_6, 4);
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v7->len, 0)) tn_panic(1, 45801799710, t_7, v7->len);
int64_t t_8 = ((uint32_t *)v7->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 45801799710, t_8, 4);
int32_t t_9 = f_draw_volume_draw(v11, v1, v2, v3, v4, v5, v12, ((int32_t)t_6), ((int32_t)t_8));
return t_9;
}
static inline double f_sin(double v0) { return x_sin(v0); }
static inline float f_expf_math(float v0) { return x_expf(v0); }
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_address(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 3352, 92073361526);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361526, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361575, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 3, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
return (t_4 != INT64_C(0));
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 3352, 92073361619);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v2));
void * t_5 = f_nothing_gpu();
int64_t t_6 = f_make_gpu(t_2, 9, t_3, t_4, t_5, INT64_C(0), v3);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 92073361619, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
tn_release(mark); tn_del_out(dr_1); return t_7;
}
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 11, ((int64_t)v1), INT64_C(0));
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
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 15, ((int64_t)v1), ((int64_t)v2));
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
static inline uint8_t f_dispatch(S_gpu_Gpu * v0, int64_t v1, int64_t v2) {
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
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(3), INT64_C(0));
return t_2;
}
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(6), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 39, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline float f__pulse(float v0, int32_t v1) {
double v2;
v2 = ((((6.28318530718) * ((double)v1)) * ((double)(0.016666668f))) * ((double)v0));
return ((float)(((0.5) + ((0.32) * (f_sin(v2)))) + ((0.18) * (f_sin(((1.71) * v2))))));
}
static void f_flicker_gas_box(tn_arr * v0, int32_t v1) {
float v2;
int64_t t_1 = (int64_t)11;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 87224746162, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
if ((t_2 == (0.0f))) {
return;
}
int64_t t_3 = (int64_t)11;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 87224746163, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
float t_5 = f__pulse(t_4, v1);
v2 = t_5;
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 87224746164, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
((float *)v0->p)[t_6] = (t_7 * ((0.65f) + ((0.55f) * v2)));
int64_t t_8 = ((int64_t)4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 87224746165, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
((float *)v0->p)[t_8] = (t_9 * ((0.25f) + ((1.25f) * v2)));
int64_t t_10 = ((int64_t)4 + (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 87224746166, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
((float *)v0->p)[t_10] = (t_11 * ((0.25f) + ((1.25f) * v2)));
}
static inline int64_t f_bytes_gas_gpu(int64_t v0) {
return (((v0 * v0) * v0) * (((INT64_C(3) * INT64_C(32)) + INT64_C(4)) + (INT64_C(3) * INT64_C(4))));
}
static inline uint8_t f_make_gas_gpu(S_gpu_Gpu * v0, int64_t v1, void * v2, tn_arr * v3) {
int64_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
v4 = ((v1 * v1) * v1);
int64_t l_1 = v3->len; void *d_1 = (void *)v3->p;
int64_t t_2 = 0;
int64_t t_3 = INT64_C(0) + t_2;
if (__builtin_expect_with_probability(tn_fits(t_3, 0, 3, l_1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) { 
int64_t t_4 = ((int64_t)0 + (int64_t)v5);
static const struct { int32_t len; char d[23]; } s_5 = { 22, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,99,101,108,108,115,0 } };
int32_t t_6 = f__storage_gas_gpu(v0, (v4 * INT64_C(32)), ((tn_str *)&s_5));
int64_t t_7 = ((int64_t)t_6);
if (__builtin_expect((uint32_t)t_7 != t_7, 0)) tn_panic(17, 112759668783, t_7, 5);
((uint32_t *)d_1)[t_4] = t_7;
}
} else {
for (v5 = 0; v5 < 3; v5++) { 
int64_t t_8 = ((int64_t)0 + (int64_t)v5);
static const struct { int32_t len; char d[23]; } s_9 = { 22, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,99,101,108,108,115,0 } };
int32_t t_10 = f__storage_gas_gpu(v0, (v4 * INT64_C(32)), ((tn_str *)&s_9));
int64_t t_11 = ((int64_t)t_10);
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 112759668783, t_11, 5);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 112759668783, t_8, l_1);
((uint32_t *)d_1)[t_8] = t_11;
}

}

int64_t t_12 = (int64_t)5;
static const struct { int32_t len; char d[28]; } s_13 = { 27, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,115,111,108,105,100,32,109,97,115,107,0 } };
int32_t t_14 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_13));
int64_t t_15 = ((int64_t)t_14);
if (__builtin_expect((uint32_t)t_15 != t_15, 0)) tn_panic(17, 112759668784, t_15, 5);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 112759668784, t_12, v3->len);
((uint32_t *)v3->p)[t_12] = t_15;
int64_t l_16 = v3->len; void *d_16 = (void *)v3->p;
int64_t t_17 = 3;
int64_t t_18 = INT64_C(0) + t_17;
if (__builtin_expect_with_probability(tn_fits(t_18, 0, 2, l_16), 1, 1.0)) {
for (v6 = 0; v6 < 2; v6++) { 
int64_t t_19 = ((int64_t)3 + (int64_t)v6);
static const struct { int32_t len; char d[26]; } s_20 = { 25, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,112,114,101,115,115,117,114,101,0 } };
int32_t t_21 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_20));
int64_t t_22 = ((int64_t)t_21);
if (__builtin_expect((uint32_t)t_22 != t_22, 0)) tn_panic(17, 112759668785, t_22, 5);
((uint32_t *)d_16)[t_19] = t_22;
}
} else {
for (v6 = 0; v6 < 2; v6++) { 
int64_t t_23 = ((int64_t)3 + (int64_t)v6);
static const struct { int32_t len; char d[26]; } s_24 = { 25, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,112,114,101,115,115,117,114,101,0 } };
int32_t t_25 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_24));
int64_t t_26 = ((int64_t)t_25);
if (__builtin_expect((uint32_t)t_26 != t_26, 0)) tn_panic(17, 112759668785, t_26, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_16, 0)) tn_panic(1, 112759668785, t_23, l_16);
((uint32_t *)d_16)[t_23] = t_26;
}

}

int64_t t_27 = (int64_t)6;
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,100,105,118,101,114,103,101,110,99,101,0 } };
int32_t t_29 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_28));
int64_t t_30 = ((int64_t)t_29);
if (__builtin_expect((uint32_t)t_30 != t_30, 0)) tn_panic(17, 112759668786, t_30, 5);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 112759668786, t_27, v3->len);
((uint32_t *)v3->p)[t_27] = t_30;
int64_t t_31 = (int64_t)8;
static const struct { int32_t len; char d[27]; } s_32 = { 26, { 83,112,101,99,116,114,97,70,88,32,100,101,110,115,101,32,118,111,108,117,109,101,32,103,97,115,0 } };
int32_t t_33 = f_create_kernel(v0, v2, 0, ((tn_str *)&s_32));
int64_t t_34 = ((int64_t)t_33);
if (__builtin_expect((uint32_t)t_34 != t_34, 0)) tn_panic(17, 112759668787, t_34, 5);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 112759668787, t_31, v3->len);
((uint32_t *)v3->p)[t_31] = t_34;
int64_t l_35 = v3->len; void *d_35 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 7, l_35), 1, 1.0)) {
for (v7 = 0; v7 < 7; v7++) { 
int64_t t_36 = ((uint32_t *)d_35)[(int64_t)v7];
if ((t_36 == INT64_C(0))) {
return 0;
}
}
} else {
for (v7 = 0; v7 < 7; v7++) { 
int64_t t_37 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_35, 0)) tn_panic(1, 112759668789, t_37, l_35);
int64_t t_38 = ((uint32_t *)d_35)[t_37];
if ((t_38 == INT64_C(0))) {
return 0;
}
}

}

int64_t t_39 = (int64_t)8;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 112759668791, t_39, v3->len);
int64_t t_40 = ((uint32_t *)v3->p)[t_39];
return (t_40 != INT64_C(0));
}
static inline int32_t f__storage_gas_gpu(S_gpu_Gpu * v0, int64_t v1, tn_str * v2) {
int32_t t_1 = f_create_buffer(v0, 2, v1, 0, v2);
return t_1;
}
static void f_destroy(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 10, l_1), 1, 1.0)) {
for (v2 = 0; v2 < 10; v2++) { 
int64_t t_2 = ((uint32_t *)d_1)[(int64_t)v2];
if ((t_2 == INT64_C(0))) {
continue;
}
if ((v2 < 8)) {
int64_t t_3 = ((uint32_t *)d_1)[(int64_t)v2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 112759668799, t_3, 4);
f_destroy_buffer(v0, ((int32_t)t_3));
} else {
int64_t t_4 = ((uint32_t *)d_1)[(int64_t)v2];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 112759668799, t_4, 4);
f_destroy_compute(v0, ((int32_t)t_4));
}
int64_t t_5 = (int64_t)v2;
((uint32_t *)d_1)[t_5] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 10; v2++) { 
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 112759668798, t_6, l_1);
int64_t t_7 = ((uint32_t *)d_1)[t_6];
if ((t_7 == INT64_C(0))) {
continue;
}
if ((v2 < 8)) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 112759668799, t_8, l_1);
int64_t t_9 = ((uint32_t *)d_1)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 112759668799, t_9, 4);
f_destroy_buffer(v0, ((int32_t)t_9));
} else {
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 112759668799, t_10, l_1);
int64_t t_11 = ((uint32_t *)d_1)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 112759668799, t_11, 4);
f_destroy_compute(v0, ((int32_t)t_11));
}
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 112759668800, t_12, l_1);
((uint32_t *)d_1)[t_12] = INT64_C(0);
}

}

}
static inline uint8_t f_ready_gas_gpu(S_gpu_Gpu * v0) {
uint8_t t_1 = f_healthy_gpu(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f_can_update_shared(v0);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
int64_t t_5 = f_fence_gpu(v0);
t_4 = (t_5 != INT64_C(0));
}
return t_4;
}
static void f_mark_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1) {
int64_t v2;
int64_t t_1 = f_fence_gpu(v0);
v2 = t_1;
if ((v2 == INT64_C(0))) {
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668809, t_2, v1->len);
((int64_t *)v1->p)[t_2] = INT64_C(-1);
} else {
int64_t t_3 = (int64_t)4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668809, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
if ((t_4 != INT64_C(-1))) {
int64_t t_5 = (int64_t)4;
int64_t t_6 = (int64_t)4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668809, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
int64_t t_8 = v2 > t_7 ? v2 : t_7;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668809, t_5, v1->len);
((int64_t *)v1->p)[t_5] = t_8;
}
}
}
static inline int64_t f__bits_gas_gpu(float v0) {
int64_t t_1 = f_shader_x_bcu_float(v0);
return t_1;
}
static void f__place_gas_gpu(tn_arr * v0, int32_t v1, S_vec3 v2) {
int64_t t_1 = (int64_t)v1;
float t_2 = v2.f0;
int64_t t_3 = f__bits_gas_gpu(t_2);
if (__builtin_expect((uint32_t)t_3 != t_3, 0)) tn_panic(17, 112759668815, t_3, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668815, t_1, v0->len);
((uint32_t *)v0->p)[t_1] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 112759668816, 0, 0);
int64_t t_5 = (int64_t)t_4;
float t_6 = v2.f1;
int64_t t_7 = f__bits_gas_gpu(t_6);
if (__builtin_expect((uint32_t)t_7 != t_7, 0)) tn_panic(17, 112759668816, t_7, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668816, t_5, v0->len);
((uint32_t *)v0->p)[t_5] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 112759668817, 0, 0);
int64_t t_9 = (int64_t)t_8;
float t_10 = v2.f2;
int64_t t_11 = f__bits_gas_gpu(t_10);
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 112759668817, t_11, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668817, t_9, v0->len);
((uint32_t *)v0->p)[t_9] = t_11;
}
static tn_arr * f_numbers_gas_gpu(tn_arr * v0, int32_t v1, int32_t v2, tn_arr * v3, tn_arr * v4, float v5, int64_t v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_vec3 v11;
S_vec3 v12;
int32_t v13;
tn_arr * v14;
int32_t v15;
int32_t v16;
tn_arr * t_1 = tn_arr_fill(232, &(uint32_t){ INT64_C(0) }, 4, 112759668822);
v7 = t_1;
int32_t t_2 = v3->len;
v8 = (t_2 / 12);
int32_t t_3;
uint8_t t_4 = (v5 >= (0.0f));
switch (t_4) {
case INT64_C(1):
{
t_3 = 1;
break;
}
default: {
t_3 = 0;
break;
}
}
v9 = t_3;
int64_t t_5 = (int64_t)1;
int64_t t_6 = ((int64_t)v1);
if (__builtin_expect((uint32_t)t_6 != t_6, 0)) tn_panic(17, 112759668825, t_6, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v7->len, 0)) tn_panic(1, 112759668825, t_5, v7->len);
((uint32_t *)v7->p)[t_5] = t_6;
int64_t t_7 = (int64_t)2;
int64_t t_8 = (((int64_t)v8) + ((int64_t)v9));
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 112759668826, t_8, 5);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v7->len, 0)) tn_panic(1, 112759668826, t_7, v7->len);
((uint32_t *)v7->p)[t_7] = t_8;
int64_t t_9 = (int64_t)3;
int64_t t_10;
uint8_t t_11 = (v2 > 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = INT64_C(1);
break;
}
default: {
t_10 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint32_t)t_10 != t_10, 0)) tn_panic(17, 112759668827, t_10, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v7->len, 0)) tn_panic(1, 112759668827, t_9, v7->len);
((uint32_t *)v7->p)[t_9] = t_10;
int64_t l_12 = v7->len; void *d_12 = (void *)v7->p;
int64_t l_13 = v0->len; void *d_13 = (void *)v0->p;
int64_t t_14 = 4;
int64_t t_15 = INT64_C(0) + t_14;
int64_t t_16 = 2;
int64_t t_17 = INT64_C(0) + t_16;
int64_t t_18 = 8;
int64_t t_19 = INT64_C(0) + t_18;
int64_t t_20 = 14;
int64_t t_21 = INT64_C(0) + t_20;
int64_t t_22 = 12;
int64_t t_23 = INT64_C(0) + t_22;
int64_t t_24 = 18;
int64_t t_25 = INT64_C(0) + t_24;
if (__builtin_expect_with_probability(tn_fits(t_15, 0, 4, l_12) && tn_fits(t_17, 0, 4, l_13) && tn_fits(t_19, 0, 4, l_12) && tn_fits(t_21, 0, 4, l_13) && tn_fits(t_23, 0, 4, l_12) && tn_fits(t_25, 0, 4, l_13), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) { 
int64_t t_26 = ((int64_t)4 + (int64_t)v10);
float t_27 = ((float *)d_13)[((int64_t)2 + (int64_t)v10)];
int64_t t_28 = f__bits_gas_gpu(t_27);
if (__builtin_expect((uint32_t)t_28 != t_28, 0)) tn_panic(17, 112759668829, t_28, 5);
((uint32_t *)d_12)[t_26] = t_28;
int64_t t_29 = ((int64_t)8 + (int64_t)v10);
float t_30 = ((float *)d_13)[((int64_t)14 + (int64_t)v10)];
int64_t t_31 = f__bits_gas_gpu((f_expf_math(((- t_30) * (0.016666668f)))));
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 112759668830, t_31, 5);
((uint32_t *)d_12)[t_29] = t_31;
int64_t t_32 = ((int64_t)12 + (int64_t)v10);
float t_33 = ((float *)d_13)[((int64_t)18 + (int64_t)v10)];
int64_t t_34 = f__bits_gas_gpu(t_33);
if (__builtin_expect((uint32_t)t_34 != t_34, 0)) tn_panic(17, 112759668831, t_34, 5);
((uint32_t *)d_12)[t_32] = t_34;
}
} else {
for (v10 = 0; v10 < 4; v10++) { 
int64_t t_35 = ((int64_t)4 + (int64_t)v10);
int64_t t_36 = ((int64_t)2 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_13, 0)) tn_panic(1, 112759668829, t_36, l_13);
float t_37 = ((float *)d_13)[t_36];
int64_t t_38 = f__bits_gas_gpu(t_37);
if (__builtin_expect((uint32_t)t_38 != t_38, 0)) tn_panic(17, 112759668829, t_38, 5);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_12, 0)) tn_panic(1, 112759668829, t_35, l_12);
((uint32_t *)d_12)[t_35] = t_38;
int64_t t_39 = ((int64_t)8 + (int64_t)v10);
int64_t t_40 = ((int64_t)14 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_13, 0)) tn_panic(1, 112759668830, t_40, l_13);
float t_41 = ((float *)d_13)[t_40];
int64_t t_42 = f__bits_gas_gpu((f_expf_math(((- t_41) * (0.016666668f)))));
if (__builtin_expect((uint32_t)t_42 != t_42, 0)) tn_panic(17, 112759668830, t_42, 5);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_12, 0)) tn_panic(1, 112759668830, t_39, l_12);
((uint32_t *)d_12)[t_39] = t_42;
int64_t t_43 = ((int64_t)12 + (int64_t)v10);
int64_t t_44 = ((int64_t)18 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_13, 0)) tn_panic(1, 112759668831, t_44, l_13);
float t_45 = ((float *)d_13)[t_44];
int64_t t_46 = f__bits_gas_gpu(t_45);
if (__builtin_expect((uint32_t)t_46 != t_46, 0)) tn_panic(17, 112759668831, t_46, 5);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_12, 0)) tn_panic(1, 112759668831, t_43, l_12);
((uint32_t *)d_12)[t_43] = t_46;
}

}

int64_t t_47 = (int64_t)16;
int64_t t_48 = (int64_t)12;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668833, t_48, v0->len);
float t_49 = ((float *)v0->p)[t_48];
int64_t t_50 = f__bits_gas_gpu(t_49);
if (__builtin_expect((uint32_t)t_50 != t_50, 0)) tn_panic(17, 112759668833, t_50, 5);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v7->len, 0)) tn_panic(1, 112759668833, t_47, v7->len);
((uint32_t *)v7->p)[t_47] = t_50;
int64_t t_51 = (int64_t)17;
int64_t t_52 = (int64_t)13;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668834, t_52, v0->len);
float t_53 = ((float *)v0->p)[t_52];
int64_t t_54 = f__bits_gas_gpu(t_53);
if (__builtin_expect((uint32_t)t_54 != t_54, 0)) tn_panic(17, 112759668834, t_54, 5);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v7->len, 0)) tn_panic(1, 112759668834, t_51, v7->len);
((uint32_t *)v7->p)[t_51] = t_54;
int64_t t_55 = (int64_t)18;
int64_t t_56 = (int64_t)22;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668835, t_56, v0->len);
float t_57 = ((float *)v0->p)[t_56];
int64_t t_58 = f__bits_gas_gpu(t_57);
if (__builtin_expect((uint32_t)t_58 != t_58, 0)) tn_panic(17, 112759668835, t_58, 5);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v7->len, 0)) tn_panic(1, 112759668835, t_55, v7->len);
((uint32_t *)v7->p)[t_55] = t_58;
int64_t t_59 = (int64_t)6;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668836, t_59, v0->len);
float t_60 = ((float *)v0->p)[t_59];
int64_t t_61 = (int64_t)7;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668836, t_61, v0->len);
float t_62 = ((float *)v0->p)[t_61];
int64_t t_63 = (int64_t)8;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668836, t_63, v0->len);
float t_64 = ((float *)v0->p)[t_63];
S_vec3 t_65 = f_shader_new_vec3_float_float_float(t_60, t_62, t_64);
v11 = t_65;
S_vec3 t_66;
float t_67 = f_shader_fn_length_vec3(v11);
uint8_t t_68 = (t_67 > (1e-6f));
switch (t_68) {
case INT64_C(1):
{
S_vec3 t_69 = f_shader_neg_vec3(v11);
S_vec3 t_70 = f_shader_fn_normalize_vec3(t_69);
t_66 = t_70;
break;
}
default: {
S_vec3 t_71 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
t_66 = t_71;
break;
}
}
v12 = t_66;
int64_t l_72 = v7->len; void *d_72 = (void *)v7->p;
int64_t l_73 = v0->len; void *d_73 = (void *)v0->p;
int64_t t_74 = 20;
int64_t t_75 = INT64_C(0) + t_74;
int64_t t_76 = 9;
int64_t t_77 = INT64_C(0) + t_76;
if (__builtin_expect_with_probability(tn_fits(t_75, 0, 3, l_72) && tn_fits(t_77, 0, 3, l_73), 1, 1.0)) {
for (v13 = 0; v13 < 3; v13++) { 
int64_t t_78 = ((int64_t)20 + (int64_t)v13);
float t_79 = ((float *)d_73)[((int64_t)9 + (int64_t)v13)];
int64_t t_80 = f__bits_gas_gpu(t_79);
if (__builtin_expect((uint32_t)t_80 != t_80, 0)) tn_panic(17, 112759668838, t_80, 5);
((uint32_t *)d_72)[t_78] = t_80;
}
} else {
for (v13 = 0; v13 < 3; v13++) { 
int64_t t_81 = ((int64_t)20 + (int64_t)v13);
int64_t t_82 = ((int64_t)9 + (int64_t)v13);
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_73, 0)) tn_panic(1, 112759668838, t_82, l_73);
float t_83 = ((float *)d_73)[t_82];
int64_t t_84 = f__bits_gas_gpu(t_83);
if (__builtin_expect((uint32_t)t_84 != t_84, 0)) tn_panic(17, 112759668838, t_84, 5);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_72, 0)) tn_panic(1, 112759668838, t_81, l_72);
((uint32_t *)d_72)[t_81] = t_84;
}

}

f__place_gas_gpu(v7, 24, v12);
tn_arr * t_85 = tn_arr_fill(12, &(float){ (0.0f) }, 4, 112759668840);
v14 = t_85;
int32_t t_86 = v8;
int64_t l_87 = v14->len; void *d_87 = (void *)v14->p;
int64_t l_88 = v3->len; void *d_88 = (void *)v3->p;
{
for (v15 = 0; v15 < t_86; v15++) { 
int64_t t_89 = v15;
int64_t t_90 = 12;
int64_t t_91 = t_89 * t_90;
int64_t t_92 = INT64_C(0) + t_91;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 12, l_87) && tn_fits(t_92, 0, 12, l_88), 1, 1.0)) {
for (v16 = 0; v16 < 12; v16++) { 
int64_t t_93 = (int64_t)v16;
float t_94 = ((float *)d_88)[(((int64_t)v15 * (int64_t)12) + (int64_t)v16)];
((float *)d_87)[t_93] = t_94;
}
} else {
for (v16 = 0; v16 < 12; v16++) { 
int64_t t_95 = (int64_t)v16;
int64_t t_96 = (((int64_t)v15 * (int64_t)12) + (int64_t)v16);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_88, 0)) tn_panic(1, 112759668842, t_96, l_88);
float t_97 = ((float *)d_88)[t_96];
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_87, 0)) tn_panic(1, 112759668842, t_95, l_87);
((float *)d_87)[t_95] = t_97;
}

}

if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 112759668843, v6, 4);
f_flicker_gas_box(v14, ((int32_t)v6));
f__source_gas_gpu(v7, v15, v14, (0.016666668f));
}

}

if ((v9 == 1)) {
f__source_gas_gpu(v7, v8, v4, v5);
}
return v7;
}
static void f__source_gas_gpu(tn_arr * v0, int32_t v1, tn_arr * v2, float v3) {
int32_t v4;
int32_t v5;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 12, &t_1), 0)) tn_panic(217, 112759668851, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(28, t_1, &t_2), 0)) tn_panic(217, 112759668851, 0, 0);
v4 = t_2;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t t_5 = v4;
int64_t t_6 = INT64_C(0) + t_5;
if (__builtin_expect_with_probability(tn_fits_int(t_6, 0, 11) && tn_fits(t_6, 0, 11, l_3) && tn_fits(INT64_C(0), 0, 11, l_4), 1, 1.0)) {
for (v5 = 0; v5 < 11; v5++) { 
int64_t t_7 = ((int64_t)v4 + (int64_t)v5);
float t_8 = ((float *)d_4)[(int64_t)v5];
int64_t t_9 = f__bits_gas_gpu(t_8);
if (__builtin_expect((uint32_t)t_9 != t_9, 0)) tn_panic(17, 112759668852, t_9, 5);
((uint32_t *)d_3)[t_7] = t_9;
}
} else {
for (v5 = 0; v5 < 11; v5++) { 
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_10), 0)) tn_panic(217, 112759668852, 0, 0);
int64_t t_11 = (int64_t)t_10;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_4, 0)) tn_panic(1, 112759668852, t_12, l_4);
float t_13 = ((float *)d_4)[t_12];
int64_t t_14 = f__bits_gas_gpu(t_13);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 112759668852, t_14, 5);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 112759668852, t_11, l_3);
((uint32_t *)d_3)[t_11] = t_14;
}

}

int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, 11, &t_15), 0)) tn_panic(217, 112759668853, 0, 0);
int64_t t_16 = (int64_t)t_15;
int64_t t_17 = f__bits_gas_gpu(v3);
if (__builtin_expect((uint32_t)t_17 != t_17, 0)) tn_panic(17, 112759668853, t_17, 5);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 112759668853, t_16, v0->len);
((uint32_t *)v0->p)[t_16] = t_17;
}
static inline uint8_t f__pass_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int64_t v8) {
uint8_t v9;
int64_t t_1 = (int64_t)8;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668857, t_1, v1->len);
int64_t t_2 = ((uint32_t *)v1->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 112759668857, t_2, 4);
uint8_t t_3 = f_begin_compute(v0, ((int32_t)t_2));
if ((!t_3)) {
return 0;
}
f_mark_gas_gpu(v0, v2);
int64_t t_4 = ((int64_t)0 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668859, t_4, v1->len);
int64_t t_5 = ((uint32_t *)v1->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 112759668859, t_5, 4);
f_compute_buffer(v0, 0, ((int32_t)t_5));
int64_t t_6 = ((int64_t)0 + (int64_t)v6);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668860, t_6, v1->len);
int64_t t_7 = ((uint32_t *)v1->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 112759668860, t_7, 4);
f_compute_buffer(v0, 1, ((int32_t)t_7));
int64_t t_8 = (int64_t)5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668861, t_8, v1->len);
int64_t t_9 = ((uint32_t *)v1->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 112759668861, t_9, 4);
f_compute_buffer(v0, 2, ((int32_t)t_9));
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(3, v7, &t_10), 0)) tn_panic(217, 112759668862, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668862, t_11, v1->len);
int64_t t_12 = ((uint32_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 112759668862, t_12, 4);
f_compute_buffer(v0, 3, ((int32_t)t_12));
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow((3 + 1), v7, &t_13), 0)) tn_panic(217, 112759668863, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668863, t_14, v1->len);
int64_t t_15 = ((uint32_t *)v1->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 112759668863, t_15, 4);
f_compute_buffer(v0, 4, ((int32_t)t_15));
int64_t t_16 = (int64_t)6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668864, t_16, v1->len);
int64_t t_17 = ((uint32_t *)v1->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 112759668864, t_17, 4);
f_compute_buffer(v0, 5, ((int32_t)t_17));
int64_t t_18 = (int64_t)0;
int64_t t_19 = ((int64_t)v4);
if (__builtin_expect((uint32_t)t_19 != t_19, 0)) tn_panic(17, 112759668865, t_19, 5);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 112759668865, t_18, v3->len);
((uint32_t *)v3->p)[t_18] = t_19;
f_compute_words(v0, v3);
uint8_t t_20 = f_dispatch(v0, v8, INT64_C(1));
v9 = t_20;
f_end_compute(v0);
if (v9) {
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668869, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
((int64_t *)v2->p)[t_21] = (t_22 + INT64_C(1));
}
return v9;
}
static inline uint8_t f__walls_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668874, t_1, v2->len);
int64_t t_2 = ((int64_t *)v2->p)[t_1];
if ((t_2 != INT64_C(0))) {
return 1;
}
f_mark_gas_gpu(v0, v2);
int64_t t_3 = (int64_t)5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 112759668876, t_3, v1->len);
int64_t t_4 = ((uint32_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 112759668876, t_4, 4);
int32_t t_5 = v3->len;
uint8_t t_6 = f_update_storage(v0, ((int32_t)t_4), v3, ((int64_t)t_5), INT64_C(0));
if ((!t_6)) {
return 0;
}
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668877, t_7, v2->len);
((int64_t *)v2->p)[t_7] = INT64_C(1);
return 1;
}
static tn_str * f_clear_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
int32_t v6;
uint8_t t_1 = f_ready_gas_gpu(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__walls_gas_gpu(v0, v1, v2, v3);
t_2 = (!t_3);
}
if (t_2) {
static const struct { int32_t len; char d[47]; } s_4 = { 46, { 71,80,85,32,118,111,108,117,109,101,32,99,108,101,97,114,32,114,101,113,117,105,114,101,115,32,97,99,116,105,118,101,32,104,101,97,108,116,104,121,32,102,114,97,109,101,0 } };
return ((tn_str *)&s_4);
}
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668884, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 112759668884, t_6, 4);
v5 = ((int32_t)t_6);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_7), 0)) tn_panic(217, 112759668885, 0, 0);
v6 = (t_7 % 3);
int32_t t_8 = v3->len;
uint8_t t_9 = f__pass_gas_gpu(v0, v1, v2, v4, 0, v5, v6, 0, ((int64_t)t_8));
if ((!t_9)) {
static const struct { int32_t len; char d[35]; } s_10 = { 34, { 71,80,85,32,118,111,108,117,109,101,32,99,108,101,97,114,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_10);
}
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668887, t_11, v2->len);
((int64_t *)v2->p)[t_11] = ((int64_t)v6);
int64_t t_12 = (int64_t)5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668888, t_12, v2->len);
((int64_t *)v2->p)[t_12] = INT64_C(1);
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668889, t_13, v2->len);
((int64_t *)v2->p)[t_13] = INT64_C(0);
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
return ((tn_str *)&s_14);
}
static tn_str * f_step_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
tn_str * v6;
tn_str * t_1 = f__step_gas_gpu(v0, v1, v2, v3, v4, v5);
v6 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v6, ((tn_str *)&s_2)))) {
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668895, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
((int64_t *)v2->p)[t_3] = (t_4 + INT64_C(1));
}
return v6;
}
static tn_str * f__step_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
int64_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t t_1 = f_ready_gas_gpu(v0);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f__walls_gas_gpu(v0, v1, v2, v3);
t_2 = (!t_3);
}
if (t_2) {
static const struct { int32_t len; char d[57]; } s_4 = { 56, { 71,80,85,32,118,111,108,117,109,101,32,114,101,113,117,105,114,101,115,32,97,99,116,105,118,101,32,104,101,97,108,116,104,121,32,102,114,97,109,101,32,97,110,100,32,109,97,115,107,32,117,112,108,111,97,100,0 } };
return ((tn_str *)&s_4);
}
int32_t t_5 = v3->len;
v6 = ((int64_t)((int64_t)t_5));
int64_t t_6 = (int64_t)5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668902, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 == INT64_C(0))) {
uint8_t t_8 = f__pass_gas_gpu(v0, v1, v2, v4, 0, 1, 0, 0, v6);
if ((!t_8)) {
static const struct { int32_t len; char d[34]; } s_9 = { 33, { 71,80,85,32,118,111,108,117,109,101,32,105,110,105,116,105,97,108,32,99,108,101,97,114,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_9);
}
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668904, t_10, v2->len);
((int64_t *)v2->p)[t_10] = INT64_C(0);
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668905, t_11, v2->len);
((int64_t *)v2->p)[t_11] = INT64_C(1);
}
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668907, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 112759668907, t_13, 4);
v7 = ((int32_t)t_13);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_14), 0)) tn_panic(217, 112759668908, 0, 0);
v8 = (t_14 % 3);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_15), 0)) tn_panic(217, 112759668909, 0, 0);
v9 = (t_15 % 3);
uint8_t t_16 = f__pass_gas_gpu(v0, v1, v2, v4, 1, v7, v8, 0, v6);
if ((!t_16)) {
static const struct { int32_t len; char d[30]; } s_17 = { 29, { 71,80,85,32,118,111,108,117,109,101,32,97,100,118,101,99,116,105,111,110,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_17);
}
if ((v5 > 0)) {
uint8_t t_18 = f__pass_gas_gpu(v0, v1, v2, v4, 2, v8, v9, 1, v6);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 71,80,85,32,118,111,108,117,109,101,32,100,105,118,101,114,103,101,110,99,101,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_19);
}
int32_t t_20 = v5;
{
for (v10 = 0; v10 < t_20; v10++) { 
uint8_t t_21 = f__pass_gas_gpu(v0, v1, v2, v4, 3, v8, v9, (v10 % 2), v6);
if ((!t_21)) {
static const struct { int32_t len; char d[39]; } s_22 = { 38, { 71,80,85,32,118,111,108,117,109,101,32,112,114,101,115,115,117,114,101,32,105,116,101,114,97,116,105,111,110,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_22);
}
}

}

}
uint8_t t_23 = f__pass_gas_gpu(v0, v1, v2, v4, 4, v8, v9, (v5 % 2), v6);
if ((!t_23)) {
static const struct { int32_t len; char d[31]; } s_24 = { 30, { 71,80,85,32,118,111,108,117,109,101,32,112,114,111,106,101,99,116,105,111,110,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_24);
}
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668918, t_25, v2->len);
((int64_t *)v2->p)[t_25] = ((int64_t)v9);
int64_t t_26 = (int64_t)1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668919, t_26, v2->len);
int64_t t_27 = ((int64_t *)v2->p)[t_26];
((int64_t *)v2->p)[t_26] = (t_27 + INT64_C(1));
static const struct { int32_t len; char d[1]; } s_28 = { 0, { 0 } };
return ((tn_str *)&s_28);
}
static tn_str * f_give_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int64_t v6, S_vec3 v7) {
tn_arr * v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
uint8_t v13;
tn_arr * t_1 = tn_arr_fill(12, &(uint32_t){ INT64_C(0) }, 4, 112759668925);
v8 = t_1;
int64_t l_2 = v8->len; void *d_2 = (void *)v8->p;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
int64_t t_4 = 2;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 4, l_2) && tn_fits(t_5, 0, 4, l_3), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) { 
int64_t t_6 = (int64_t)v9;
float t_7 = ((float *)d_3)[((int64_t)2 + (int64_t)v9)];
int64_t t_8 = f__bits_gas_gpu(t_7);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 112759668926, t_8, 5);
((uint32_t *)d_2)[t_6] = t_8;
}
} else {
for (v9 = 0; v9 < 4; v9++) { 
int64_t t_9 = (int64_t)v9;
int64_t t_10 = ((int64_t)2 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 112759668926, t_10, l_3);
float t_11 = ((float *)d_3)[t_10];
int64_t t_12 = f__bits_gas_gpu(t_11);
if (__builtin_expect((uint32_t)t_12 != t_12, 0)) tn_panic(17, 112759668926, t_12, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 112759668926, t_9, l_2);
((uint32_t *)d_2)[t_9] = t_12;
}

}

f__place_gas_gpu(v8, 4, v7);
int64_t t_13 = (int64_t)9;
int64_t t_14 = ((int64_t)v4);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 112759668928, t_14, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v8->len, 0)) tn_panic(1, 112759668928, t_13, v8->len);
((uint32_t *)v8->p)[t_13] = t_14;
int64_t t_15 = (int64_t)10;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 112759668929, v6, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v8->len, 0)) tn_panic(1, 112759668929, t_15, v8->len);
((uint32_t *)v8->p)[t_15] = v6;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668930, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 112759668930, t_17, 4);
v10 = ((int32_t)t_17);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_18), 0)) tn_panic(217, 112759668931, 0, 0);
v11 = (t_18 % 3);
int64_t l_19 = v1->len; void *d_19 = (void *)v1->p;
int64_t l_20 = v8->len; void *d_20 = (void *)v8->p;
int64_t l_21 = v2->len; void *d_21 = (void *)v2->p;
{
for (v12 = 0; v12 < 3; v12++) { 
int64_t t_22 = (int64_t)9;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_19, 0)) tn_panic(1, 112759668933, t_22, l_19);
int64_t t_23 = ((uint32_t *)d_19)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 112759668933, t_23, 4);
uint8_t t_24 = f_begin_compute(v0, ((int32_t)t_23));
if ((!t_24)) {
static const struct { int32_t len; char d[37]; } s_25 = { 36, { 80,97,114,116,105,99,108,101,32,100,101,112,111,115,105,116,105,111,110,32,101,110,99,111,100,101,114,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_25);
}
f_mark_gas_gpu(v0, v2);
int64_t t_26 = (int64_t)8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_20, 0)) tn_panic(1, 112759668935, t_26, l_20);
((uint32_t *)d_20)[t_26] = ((int64_t)v12);
f_compute_buffer(v0, 0, v5);
int64_t t_27 = ((int64_t)0 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_19, 0)) tn_panic(1, 112759668937, t_27, l_19);
int64_t t_28 = ((uint32_t *)d_19)[t_27];
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 112759668937, t_28, 4);
f_compute_buffer(v0, 1, ((int32_t)t_28));
int64_t t_29 = ((int64_t)0 + (int64_t)v11);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_19, 0)) tn_panic(1, 112759668938, t_29, l_19);
int64_t t_30 = ((uint32_t *)d_19)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 112759668938, t_30, 4);
f_compute_buffer(v0, 2, ((int32_t)t_30));
int64_t t_31 = (int64_t)5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_19, 0)) tn_panic(1, 112759668939, t_31, l_19);
int64_t t_32 = ((uint32_t *)d_19)[t_31];
if (__builtin_expect((int32_t)t_32 != t_32, 0)) tn_panic(17, 112759668939, t_32, 4);
f_compute_buffer(v0, 3, ((int32_t)t_32));
int64_t t_33 = (int64_t)7;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_19, 0)) tn_panic(1, 112759668940, t_33, l_19);
int64_t t_34 = ((uint32_t *)d_19)[t_33];
if (__builtin_expect((int32_t)t_34 != t_34, 0)) tn_panic(17, 112759668940, t_34, 4);
f_compute_buffer(v0, 4, ((int32_t)t_34));
f_compute_words(v0, v8);
int64_t t_35;
uint8_t t_36 = (v12 == 1);
switch (t_36) {
case INT64_C(1):
{
t_35 = v6;
break;
}
default: {
t_35 = ((((int64_t)((int64_t)v4)) * ((int64_t)v4)) * ((int64_t)v4));
break;
}
}
uint8_t t_37 = f_dispatch(v0, t_35, INT64_C(1));
v13 = t_37;
f_end_compute(v0);
if ((!v13)) {
static const struct { int32_t len; char d[38]; } s_38 = { 37, { 80,97,114,116,105,99,108,101,32,100,101,112,111,115,105,116,105,111,110,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_38);
}
int64_t t_39 = (int64_t)2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_21, 0)) tn_panic(1, 112759668945, t_39, l_21);
int64_t t_40 = ((int64_t *)d_21)[t_39];
((int64_t *)d_21)[t_39] = (t_40 + INT64_C(1));
}

}

int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 112759668947, t_41, v2->len);
((int64_t *)v2->p)[t_41] = ((int64_t)v11);
static const struct { int32_t len; char d[1]; } s_42 = { 0, { 0 } };
return ((tn_str *)&s_42);
}
static inline int64_t f__bits_volume_draw(float v0) {
int64_t t_1 = f_shader_x_bcu_float(v0);
return t_1;
}
static inline uint8_t f_undoes(tn_arr * v0, tn_arr * v1, float v2) {
int32_t v3;
int32_t v4;
float v5;
int32_t v6;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
{
for (v3 = 0; v3 < 4; v3++) { 
{
for (v4 = 0; v4 < 4; v4++) { 
v5 = (0.0f);
int64_t t_3 = INT64_C(0) * 4;
int64_t t_4 = v4;
int64_t t_5 = t_3 + t_4;
int64_t t_6 = v3;
int64_t t_7 = 4;
int64_t t_8 = t_6 * t_7;
int64_t t_9 = INT64_C(0) + t_8;
if (__builtin_expect_with_probability(tn_fits(t_5, (int64_t)(0) * 4, ((int64_t)(4) - 1) * 4 + 1, l_1) && tn_fits(t_9, 0, 4, l_2), 1, 1.0)) {
for (v6 = 0; v6 < 4; v6++) { 
float t_10 = ((float *)d_1)[(((int64_t)v6 * (int64_t)4) + (int64_t)v4)];
float t_11 = ((float *)d_2)[(((int64_t)v3 * (int64_t)4) + (int64_t)v6)];
v5 = (v5 + (t_10 * t_11));
}
} else {
for (v6 = 0; v6 < 4; v6++) { 
int64_t t_12 = (((int64_t)v6 * (int64_t)4) + (int64_t)v4);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 133496307752, t_12, l_1);
float t_13 = ((float *)d_1)[t_12];
int64_t t_14 = (((int64_t)v3 * (int64_t)4) + (int64_t)v6);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_2, 0)) tn_panic(1, 133496307752, t_14, l_2);
float t_15 = ((float *)d_2)[t_14];
v5 = (v5 + (t_13 * t_15));
}

}

float t_16;
uint8_t t_17 = (v4 == v3);
switch (t_17) {
case INT64_C(1):
{
t_16 = (1.0f);
break;
}
default: {
t_16 = (0.0f);
break;
}
}
float t_18 = (v5 - t_16);
float t_19 = fabsf(t_18);
if ((!(t_19 <= v2))) {
return 0;
}
}

}

}

}

return 1;
}
static inline int64_t f__byte_volume_draw(float v0) {
double t_1 = tn_max_f64(((double)v0), (0.0));
double t_2 = tn_min_f64(t_1, (1.0));
double t_3 = floor(((t_2 * (255.0)) + (0.5)));
int64_t t_4 = tn_f2i(t_3);
return t_4;
}
static tn_arr * f_numbers_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_vec3 v11;
uint8_t v12;
S_vec3 v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
tn_arr * t_1 = tn_arr_fill(88, &(uint32_t){ INT64_C(0) }, 4, 133496307763);
v7 = t_1;
int64_t l_2 = v7->len; void *d_2 = (void *)v7->p;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 16, l_2) && tn_fits(INT64_C(0), 0, 16, l_3), 1, 1.0)) {
for (v8 = 0; v8 < 16; v8++) { 
int64_t t_4 = (int64_t)v8;
float t_5 = ((float *)d_3)[(int64_t)v8];
int64_t t_6 = f__bits_volume_draw(t_5);
if (__builtin_expect((uint32_t)t_6 != t_6, 0)) tn_panic(17, 133496307764, t_6, 5);
((uint32_t *)d_2)[t_4] = t_6;
}
} else {
for (v8 = 0; v8 < 16; v8++) { 
int64_t t_7 = (int64_t)v8;
int64_t t_8 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 133496307764, t_8, l_3);
float t_9 = ((float *)d_3)[t_8];
int64_t t_10 = f__bits_volume_draw(t_9);
if (__builtin_expect((uint32_t)t_10 != t_10, 0)) tn_panic(17, 133496307764, t_10, 5);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_2, 0)) tn_panic(1, 133496307764, t_7, l_2);
((uint32_t *)d_2)[t_7] = t_10;
}

}

int64_t l_11 = v7->len; void *d_11 = (void *)v7->p;
int64_t l_12 = v1->len; void *d_12 = (void *)v1->p;
int64_t l_13 = v2->len; void *d_13 = (void *)v2->p;
int64_t t_14 = 16;
int64_t t_15 = INT64_C(0) + t_14;
int64_t t_16 = 20;
int64_t t_17 = INT64_C(0) + t_16;
int64_t t_18 = 0;
int64_t t_19 = INT64_C(0) + t_18;
if (__builtin_expect_with_probability(tn_fits(t_15, 0, 4, l_11) && tn_fits(INT64_C(0), 0, 4, l_12) && tn_fits(t_17, 0, 4, l_11) && tn_fits(t_19, 0, 4, l_13), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) { 
int64_t t_20 = ((int64_t)16 + (int64_t)v9);
int64_t t_21 = ((uint32_t *)d_12)[(int64_t)v9];
((uint32_t *)d_11)[t_20] = t_21;
int64_t t_22 = ((int64_t)20 + (int64_t)v9);
float t_23 = ((float *)d_13)[((int64_t)0 + (int64_t)v9)];
int64_t t_24 = f__bits_volume_draw(t_23);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 133496307767, t_24, 5);
((uint32_t *)d_11)[t_22] = t_24;
}
} else {
for (v9 = 0; v9 < 4; v9++) { 
int64_t t_25 = ((int64_t)16 + (int64_t)v9);
int64_t t_26 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_12, 0)) tn_panic(1, 133496307766, t_26, l_12);
int64_t t_27 = ((uint32_t *)d_12)[t_26];
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_11, 0)) tn_panic(1, 133496307766, t_25, l_11);
((uint32_t *)d_11)[t_25] = t_27;
int64_t t_28 = ((int64_t)20 + (int64_t)v9);
int64_t t_29 = ((int64_t)0 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_13, 0)) tn_panic(1, 133496307767, t_29, l_13);
float t_30 = ((float *)d_13)[t_29];
int64_t t_31 = f__bits_volume_draw(t_30);
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 133496307767, t_31, 5);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_11, 0)) tn_panic(1, 133496307767, t_28, l_11);
((uint32_t *)d_11)[t_28] = t_31;
}

}

int64_t t_32 = (int64_t)24;
float t_33;
uint8_t t_34 = v5;
switch (t_34) {
case INT64_C(1):
{
t_33 = (1.0f);
break;
}
default: {
t_33 = (0.0f);
break;
}
}
int64_t t_35 = f__bits_volume_draw(t_33);
if (__builtin_expect((uint32_t)t_35 != t_35, 0)) tn_panic(17, 133496307769, t_35, 5);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307769, t_32, v7->len);
((uint32_t *)v7->p)[t_32] = t_35;
int64_t t_36 = (int64_t)25;
float t_37;
uint8_t t_38 = v6;
switch (t_38) {
case INT64_C(1):
{
t_37 = (1.0f);
break;
}
default: {
t_37 = (2.0f);
break;
}
}
int64_t t_39 = f__bits_volume_draw(t_37);
if (__builtin_expect((uint32_t)t_39 != t_39, 0)) tn_panic(17, 133496307770, t_39, 5);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307770, t_36, v7->len);
((uint32_t *)v7->p)[t_36] = t_39;
int64_t t_40 = (int64_t)26;
int64_t t_41 = (int64_t)4;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307771, t_41, v2->len);
float t_42 = ((float *)v2->p)[t_41];
int64_t t_43 = f__bits_volume_draw(t_42);
if (__builtin_expect((uint32_t)t_43 != t_43, 0)) tn_panic(17, 133496307771, t_43, 5);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307771, t_40, v7->len);
((uint32_t *)v7->p)[t_40] = t_43;
int64_t t_44 = (int64_t)27;
int64_t t_45 = (int64_t)5;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307772, t_45, v2->len);
float t_46 = ((float *)v2->p)[t_45];
int64_t t_47 = f__bits_volume_draw(t_46);
if (__builtin_expect((uint32_t)t_47 != t_47, 0)) tn_panic(17, 133496307772, t_47, 5);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307772, t_44, v7->len);
((uint32_t *)v7->p)[t_44] = t_47;
int64_t l_48 = v7->len; void *d_48 = (void *)v7->p;
int64_t l_49 = v3->len; void *d_49 = (void *)v3->p;
int64_t l_50 = v2->len; void *d_50 = (void *)v2->p;
int64_t t_51 = 28;
int64_t t_52 = INT64_C(0) + t_51;
int64_t t_53 = 32;
int64_t t_54 = INT64_C(0) + t_53;
int64_t t_55 = 3;
int64_t t_56 = INT64_C(0) + t_55;
int64_t t_57 = 52;
int64_t t_58 = INT64_C(0) + t_57;
int64_t t_59 = 11;
int64_t t_60 = INT64_C(0) + t_59;
if (__builtin_expect_with_probability(tn_fits(t_52, 0, 3, l_48) && tn_fits(INT64_C(0), 0, 3, l_49) && tn_fits(t_54, 0, 3, l_48) && tn_fits(t_56, 0, 3, l_49) && tn_fits(t_58, 0, 3, l_48) && tn_fits(t_60, 0, 3, l_49), 1, 1.0)) {
for (v10 = 0; v10 < 3; v10++) { 
int64_t t_61 = ((int64_t)28 + (int64_t)v10);
float t_62 = ((float *)d_49)[(int64_t)v10];
int64_t t_63 = f__bits_volume_draw(t_62);
if (__builtin_expect((uint32_t)t_63 != t_63, 0)) tn_panic(17, 133496307774, t_63, 5);
((uint32_t *)d_48)[t_61] = t_63;
int64_t t_64 = ((int64_t)32 + (int64_t)v10);
float t_65 = ((float *)d_49)[((int64_t)3 + (int64_t)v10)];
int64_t t_66 = f__bits_volume_draw(t_65);
if (__builtin_expect((uint32_t)t_66 != t_66, 0)) tn_panic(17, 133496307775, t_66, 5);
((uint32_t *)d_48)[t_64] = t_66;
int64_t t_67 = ((int64_t)52 + (int64_t)v10);
float t_68 = ((float *)d_49)[((int64_t)11 + (int64_t)v10)];
int64_t t_69 = (int64_t)11;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_50, 0)) tn_panic(1, 133496307776, t_69, l_50);
float t_70 = ((float *)d_50)[t_69];
int64_t t_71 = f__bits_volume_draw((t_68 * t_70));
if (__builtin_expect((uint32_t)t_71 != t_71, 0)) tn_panic(17, 133496307776, t_71, 5);
((uint32_t *)d_48)[t_67] = t_71;
}
} else {
for (v10 = 0; v10 < 3; v10++) { 
int64_t t_72 = ((int64_t)28 + (int64_t)v10);
int64_t t_73 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)l_49, 0)) tn_panic(1, 133496307774, t_73, l_49);
float t_74 = ((float *)d_49)[t_73];
int64_t t_75 = f__bits_volume_draw(t_74);
if (__builtin_expect((uint32_t)t_75 != t_75, 0)) tn_panic(17, 133496307774, t_75, 5);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_48, 0)) tn_panic(1, 133496307774, t_72, l_48);
((uint32_t *)d_48)[t_72] = t_75;
int64_t t_76 = ((int64_t)32 + (int64_t)v10);
int64_t t_77 = ((int64_t)3 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_49, 0)) tn_panic(1, 133496307775, t_77, l_49);
float t_78 = ((float *)d_49)[t_77];
int64_t t_79 = f__bits_volume_draw(t_78);
if (__builtin_expect((uint32_t)t_79 != t_79, 0)) tn_panic(17, 133496307775, t_79, 5);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_48, 0)) tn_panic(1, 133496307775, t_76, l_48);
((uint32_t *)d_48)[t_76] = t_79;
int64_t t_80 = ((int64_t)52 + (int64_t)v10);
int64_t t_81 = ((int64_t)11 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_49, 0)) tn_panic(1, 133496307776, t_81, l_49);
float t_82 = ((float *)d_49)[t_81];
int64_t t_83 = (int64_t)11;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_50, 0)) tn_panic(1, 133496307776, t_83, l_50);
float t_84 = ((float *)d_50)[t_83];
int64_t t_85 = f__bits_volume_draw((t_82 * t_84));
if (__builtin_expect((uint32_t)t_85 != t_85, 0)) tn_panic(17, 133496307776, t_85, 5);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_48, 0)) tn_panic(1, 133496307776, t_80, l_48);
((uint32_t *)d_48)[t_80] = t_85;
}

}

int64_t t_86 = (int64_t)31;
int64_t t_87 = (int64_t)6;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307778, t_87, v3->len);
float t_88 = ((float *)v3->p)[t_87];
int64_t t_89 = f__bits_volume_draw(t_88);
if (__builtin_expect((uint32_t)t_89 != t_89, 0)) tn_panic(17, 133496307778, t_89, 5);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307778, t_86, v7->len);
((uint32_t *)v7->p)[t_86] = t_89;
int64_t t_90 = (int64_t)35;
int64_t t_91 = (int64_t)7;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307779, t_91, v3->len);
float t_92 = ((float *)v3->p)[t_91];
int64_t t_93 = f__bits_volume_draw(t_92);
if (__builtin_expect((uint32_t)t_93 != t_93, 0)) tn_panic(17, 133496307779, t_93, 5);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307779, t_90, v7->len);
((uint32_t *)v7->p)[t_90] = t_93;
int64_t t_94 = (int64_t)36;
int64_t t_95 = (int64_t)6;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307780, t_95, v2->len);
float t_96 = ((float *)v2->p)[t_95];
int64_t t_97 = f__bits_volume_draw(t_96);
if (__builtin_expect((uint32_t)t_97 != t_97, 0)) tn_panic(17, 133496307780, t_97, 5);
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307780, t_94, v7->len);
((uint32_t *)v7->p)[t_94] = t_97;
int64_t t_98 = (int64_t)37;
int64_t t_99 = (int64_t)7;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307781, t_99, v2->len);
float t_100 = ((float *)v2->p)[t_99];
int64_t t_101 = f__bits_volume_draw(t_100);
if (__builtin_expect((uint32_t)t_101 != t_101, 0)) tn_panic(17, 133496307781, t_101, 5);
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307781, t_98, v7->len);
((uint32_t *)v7->p)[t_98] = t_101;
int64_t t_102 = (int64_t)38;
int64_t t_103 = (int64_t)8;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307782, t_103, v2->len);
float t_104 = ((float *)v2->p)[t_103];
int64_t t_105 = f__bits_volume_draw(t_104);
if (__builtin_expect((uint32_t)t_105 != t_105, 0)) tn_panic(17, 133496307782, t_105, 5);
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307782, t_102, v7->len);
((uint32_t *)v7->p)[t_102] = t_105;
int64_t t_106 = (int64_t)39;
int64_t t_107 = (int64_t)9;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307783, t_107, v2->len);
float t_108 = ((float *)v2->p)[t_107];
int64_t t_109 = f__bits_volume_draw(t_108);
if (__builtin_expect((uint32_t)t_109 != t_109, 0)) tn_panic(17, 133496307783, t_109, 5);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307783, t_106, v7->len);
((uint32_t *)v7->p)[t_106] = t_109;
int64_t t_110 = (int64_t)13;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307784, t_110, v2->len);
float t_111 = ((float *)v2->p)[t_110];
int64_t t_112 = ((int64_t)13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307784, t_112, v2->len);
float t_113 = ((float *)v2->p)[t_112];
int64_t t_114 = ((int64_t)13 + (int64_t)2);
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307784, t_114, v2->len);
float t_115 = ((float *)v2->p)[t_114];
S_vec3 t_116 = f_shader_new_vec3_float_float_float(t_111, t_113, t_115);
v11 = t_116;
float t_117 = f_shader_fn_length_vec3(v11);
v12 = (t_117 > (1e-6f));
S_vec3 t_118;
uint8_t t_119 = v12;
switch (t_119) {
case INT64_C(1):
{
S_vec3 t_120 = f_shader_fn_normalize_vec3(v11);
t_118 = t_120;
break;
}
default: {
S_vec3 t_121 = f_shader_new_vec3_float_float_float((0.0f), (0.0f), (0.0f));
t_118 = t_121;
break;
}
}
v13 = t_118;
int64_t t_122 = (int64_t)40;
float t_123 = v13.f0;
int64_t t_124 = f__bits_volume_draw(t_123);
if (__builtin_expect((uint32_t)t_124 != t_124, 0)) tn_panic(17, 133496307787, t_124, 5);
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307787, t_122, v7->len);
((uint32_t *)v7->p)[t_122] = t_124;
int64_t t_125 = (int64_t)41;
float t_126 = v13.f1;
int64_t t_127 = f__bits_volume_draw(t_126);
if (__builtin_expect((uint32_t)t_127 != t_127, 0)) tn_panic(17, 133496307788, t_127, 5);
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307788, t_125, v7->len);
((uint32_t *)v7->p)[t_125] = t_127;
int64_t t_128 = (int64_t)42;
float t_129 = v13.f2;
int64_t t_130 = f__bits_volume_draw(t_129);
if (__builtin_expect((uint32_t)t_130 != t_130, 0)) tn_panic(17, 133496307789, t_130, 5);
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307789, t_128, v7->len);
((uint32_t *)v7->p)[t_128] = t_130;
int64_t t_131 = (int64_t)43;
float t_132;
uint8_t t_133 = v12;
switch (t_133) {
case INT64_C(1):
{
int64_t t_134 = ((int64_t)13 + (int64_t)3);
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307790, t_134, v2->len);
float t_135 = ((float *)v2->p)[t_134];
t_132 = t_135;
break;
}
default: {
t_132 = (0.0f);
break;
}
}
int64_t t_136 = f__bits_volume_draw(t_132);
if (__builtin_expect((uint32_t)t_136 != t_136, 0)) tn_panic(17, 133496307790, t_136, 5);
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307790, t_131, v7->len);
((uint32_t *)v7->p)[t_131] = t_136;
int64_t l_137 = v7->len; void *d_137 = (void *)v7->p;
int64_t l_138 = v2->len; void *d_138 = (void *)v2->p;
int64_t t_139 = 44;
int64_t t_140 = INT64_C(0) + t_139;
int64_t t_141 = 13;
int64_t t_142 = 4;
int64_t t_143 = t_141 + t_142;
int64_t t_144 = INT64_C(0) + t_143;
if (__builtin_expect_with_probability(tn_fits(t_140, 0, 3, l_137) && tn_fits(t_144, 0, 3, l_138), 1, 1.0)) {
for (v14 = 0; v14 < 3; v14++) { 
int64_t t_145 = ((int64_t)44 + (int64_t)v14);
float t_146 = ((float *)d_138)[(((int64_t)13 + (int64_t)4) + (int64_t)v14)];
float t_147 = tn_max_f32(t_146, (0.0f));
int64_t t_148 = f__bits_volume_draw(t_147);
if (__builtin_expect((uint32_t)t_148 != t_148, 0)) tn_panic(17, 133496307791, t_148, 5);
((uint32_t *)d_137)[t_145] = t_148;
}
} else {
for (v14 = 0; v14 < 3; v14++) { 
int64_t t_149 = ((int64_t)44 + (int64_t)v14);
int64_t t_150 = (((int64_t)13 + (int64_t)4) + (int64_t)v14);
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)l_138, 0)) tn_panic(1, 133496307791, t_150, l_138);
float t_151 = ((float *)d_138)[t_150];
float t_152 = tn_max_f32(t_151, (0.0f));
int64_t t_153 = f__bits_volume_draw(t_152);
if (__builtin_expect((uint32_t)t_153 != t_153, 0)) tn_panic(17, 133496307791, t_153, 5);
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)l_137, 0)) tn_panic(1, 133496307791, t_149, l_137);
((uint32_t *)d_137)[t_149] = t_153;
}

}

int64_t t_154 = (int64_t)47;
int64_t t_155 = (int64_t)20;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307793, t_155, v2->len);
float t_156 = ((float *)v2->p)[t_155];
int64_t t_157 = f__byte_volume_draw(t_156);
int64_t t_158 = ((int64_t)20 + (int64_t)1);
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307793, t_158, v2->len);
float t_159 = ((float *)v2->p)[t_158];
int64_t t_160 = f__byte_volume_draw(t_159);
int64_t t_161 = ((int64_t)20 + (int64_t)2);
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307793, t_161, v2->len);
float t_162 = ((float *)v2->p)[t_161];
int64_t t_163 = f__byte_volume_draw(t_162);
int64_t t_164 = f__bits_volume_draw(((float)((t_157 + (t_160 * INT64_C(256))) + (t_163 * INT64_C(65536)))));
if (__builtin_expect((uint32_t)t_164 != t_164, 0)) tn_panic(17, 133496307793, t_164, 5);
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307793, t_154, v7->len);
((uint32_t *)v7->p)[t_154] = t_164;
int32_t t_165 = v4->len;
v15 = (t_165 / 8);
int64_t t_166 = (int64_t)48;
int64_t t_167 = (int64_t)10;
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307795, t_167, v2->len);
float t_168 = ((float *)v2->p)[t_167];
int64_t t_169 = f__bits_volume_draw(t_168);
if (__builtin_expect((uint32_t)t_169 != t_169, 0)) tn_panic(17, 133496307795, t_169, 5);
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307795, t_166, v7->len);
((uint32_t *)v7->p)[t_166] = t_169;
int64_t t_170 = (int64_t)49;
int64_t t_171 = f__bits_volume_draw(((float)v15));
if (__builtin_expect((uint32_t)t_171 != t_171, 0)) tn_panic(17, 133496307796, t_171, 5);
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307796, t_170, v7->len);
((uint32_t *)v7->p)[t_170] = t_171;
int64_t t_172 = (int64_t)50;
int64_t t_173 = (int64_t)9;
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307797, t_173, v3->len);
float t_174 = ((float *)v3->p)[t_173];
int64_t t_175 = f__bits_volume_draw(t_174);
if (__builtin_expect((uint32_t)t_175 != t_175, 0)) tn_panic(17, 133496307797, t_175, 5);
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307797, t_172, v7->len);
((uint32_t *)v7->p)[t_172] = t_175;
int64_t t_176 = (int64_t)51;
int64_t t_177 = (int64_t)10;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307798, t_177, v3->len);
float t_178 = ((float *)v3->p)[t_177];
int64_t t_179 = f__bits_volume_draw(t_178);
if (__builtin_expect((uint32_t)t_179 != t_179, 0)) tn_panic(17, 133496307798, t_179, 5);
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307798, t_176, v7->len);
((uint32_t *)v7->p)[t_176] = t_179;
int64_t t_180 = (int64_t)55;
int64_t t_181 = (int64_t)12;
if (__builtin_expect((uint64_t)t_181 >= (uint64_t)v2->len, 0)) tn_panic(1, 133496307799, t_181, v2->len);
float t_182 = ((float *)v2->p)[t_181];
int64_t t_183 = f__bits_volume_draw(t_182);
if (__builtin_expect((uint32_t)t_183 != t_183, 0)) tn_panic(17, 133496307799, t_183, 5);
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)v7->len, 0)) tn_panic(1, 133496307799, t_180, v7->len);
((uint32_t *)v7->p)[t_180] = t_183;
int32_t t_184 = 4 < v15 ? 4 : v15;
int32_t t_185 = t_184;
int64_t l_186 = v7->len; void *d_186 = (void *)v7->p;
int64_t l_187 = v4->len; void *d_187 = (void *)v4->p;
{
for (v16 = 0; v16 < t_185; v16++) { 
v17 = (v16 * 8);
int64_t t_188 = 56;
int64_t t_189 = v16;
int64_t t_190 = 4;
int64_t t_191 = t_189 * t_190;
int64_t t_192 = t_188 + t_191;
int64_t t_193 = INT64_C(0) + t_192;
int64_t t_194 = v17;
int64_t t_195 = INT64_C(0) + t_194;
int64_t t_196 = 72;
int64_t t_197 = v16;
int64_t t_198 = 4;
int64_t t_199 = t_197 * t_198;
int64_t t_200 = t_196 + t_199;
int64_t t_201 = INT64_C(0) + t_200;
int64_t t_202 = v17;
int64_t t_203 = 3;
int64_t t_204 = t_202 + t_203;
int64_t t_205 = INT64_C(0) + t_204;
if (__builtin_expect_with_probability(tn_fits(t_193, 0, 3, l_186) && tn_fits(t_195, 0, 3, l_187) && tn_fits(t_201, 0, 3, l_186) && tn_fits(t_205, 0, 3, l_187), 1, 1.0)) {
for (v18 = 0; v18 < 3; v18++) { 
int64_t t_206 = (((int64_t)56 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
float t_207 = ((float *)d_187)[((int64_t)v17 + (int64_t)v18)];
int64_t t_208 = f__bits_volume_draw(t_207);
if (__builtin_expect((uint32_t)t_208 != t_208, 0)) tn_panic(17, 133496307803, t_208, 5);
((uint32_t *)d_186)[t_206] = t_208;
int64_t t_209 = (((int64_t)72 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
float t_210 = ((float *)d_187)[(((int64_t)v17 + (int64_t)3) + (int64_t)v18)];
int64_t t_211 = f__bits_volume_draw(t_210);
if (__builtin_expect((uint32_t)t_211 != t_211, 0)) tn_panic(17, 133496307804, t_211, 5);
((uint32_t *)d_186)[t_209] = t_211;
}
} else {
for (v18 = 0; v18 < 3; v18++) { 
int64_t t_212 = (((int64_t)56 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
int64_t t_213 = ((int64_t)v17 + (int64_t)v18);
if (__builtin_expect((uint64_t)t_213 >= (uint64_t)l_187, 0)) tn_panic(1, 133496307803, t_213, l_187);
float t_214 = ((float *)d_187)[t_213];
int64_t t_215 = f__bits_volume_draw(t_214);
if (__builtin_expect((uint32_t)t_215 != t_215, 0)) tn_panic(17, 133496307803, t_215, 5);
if (__builtin_expect((uint64_t)t_212 >= (uint64_t)l_186, 0)) tn_panic(1, 133496307803, t_212, l_186);
((uint32_t *)d_186)[t_212] = t_215;
int64_t t_216 = (((int64_t)72 + ((int64_t)v16 * (int64_t)4)) + (int64_t)v18);
int64_t t_217 = (((int64_t)v17 + (int64_t)3) + (int64_t)v18);
if (__builtin_expect((uint64_t)t_217 >= (uint64_t)l_187, 0)) tn_panic(1, 133496307804, t_217, l_187);
float t_218 = ((float *)d_187)[t_217];
int64_t t_219 = f__bits_volume_draw(t_218);
if (__builtin_expect((uint32_t)t_219 != t_219, 0)) tn_panic(17, 133496307804, t_219, 5);
if (__builtin_expect((uint64_t)t_216 >= (uint64_t)l_186, 0)) tn_panic(1, 133496307804, t_216, l_186);
((uint32_t *)d_186)[t_216] = t_219;
}

}

int64_t t_220 = ((int64_t)59 + ((int64_t)v16 * (int64_t)4));
int64_t t_221 = ((int64_t)v17 + (int64_t)6);
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)l_187, 0)) tn_panic(1, 133496307806, t_221, l_187);
float t_222 = ((float *)d_187)[t_221];
int64_t t_223 = f__bits_volume_draw(t_222);
if (__builtin_expect((uint32_t)t_223 != t_223, 0)) tn_panic(17, 133496307806, t_223, 5);
if (__builtin_expect((uint64_t)t_220 >= (uint64_t)l_186, 0)) tn_panic(1, 133496307806, t_220, l_186);
((uint32_t *)d_186)[t_220] = t_223;
int64_t t_224 = ((int64_t)75 + ((int64_t)v16 * (int64_t)4));
int64_t t_225 = ((int64_t)v17 + (int64_t)7);
if (__builtin_expect((uint64_t)t_225 >= (uint64_t)l_187, 0)) tn_panic(1, 133496307807, t_225, l_187);
float t_226 = ((float *)d_187)[t_225];
int64_t t_227 = f__bits_volume_draw(t_226);
if (__builtin_expect((uint32_t)t_227 != t_227, 0)) tn_panic(17, 133496307807, t_227, 5);
if (__builtin_expect((uint64_t)t_224 >= (uint64_t)l_186, 0)) tn_panic(1, 133496307807, t_224, l_186);
((uint32_t *)d_186)[t_224] = t_227;
}

}

return v7;
}
static inline int32_t f_head_volume_draw(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, uint8_t v5, uint8_t v6) {
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t l_2 = v1->len; void *d_2 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 8, l_1) && tn_fits(INT64_C(0), 0, 8, l_2), 1, 1.0)) {
for (v7 = 0; v7 < 8; v7++) { 
int64_t t_3 = (int64_t)v7;
float t_4 = ((float *)d_2)[(int64_t)v7];
((float *)d_1)[t_3] = t_4;
}
} else {
for (v7 = 0; v7 < 8; v7++) { 
int64_t t_5 = (int64_t)v7;
int64_t t_6 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 133496307816, t_6, l_2);
float t_7 = ((float *)d_2)[t_6];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_1, 0)) tn_panic(1, 133496307816, t_5, l_1);
((float *)d_1)[t_5] = t_7;
}

}

int64_t t_8 = (int64_t)2;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 133496307817, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = tn_f2i(t_10);
int64_t t_12;
uint8_t t_13 = v5;
switch (t_13) {
case INT64_C(1):
{
t_12 = INT64_C(131072);
break;
}
default: {
t_12 = INT64_C(0);
break;
}
}
int64_t t_14;
uint8_t t_15 = v6;
switch (t_15) {
case INT64_C(1):
{
t_14 = INT64_C(65536);
break;
}
default: {
t_14 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307817, t_8, v0->len);
((float *)v0->p)[t_8] = ((float)((t_11 | t_12) | t_14));
v8 = 8;
int32_t t_16 = v3->len;
if ((t_16 > 0)) {
int64_t l_17 = v0->len; void *d_17 = (void *)v0->p;
int64_t l_18 = v3->len; void *d_18 = (void *)v3->p;
int64_t t_19 = 8;
int64_t t_20 = INT64_C(0) + t_19;
if (__builtin_expect_with_probability(tn_fits(t_20, 0, 4, l_17) && tn_fits(INT64_C(0), 0, 4, l_18), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) { 
int64_t t_21 = ((int64_t)8 + (int64_t)v9);
float t_22 = ((float *)d_18)[(int64_t)v9];
((float *)d_17)[t_21] = t_22;
}
} else {
for (v9 = 0; v9 < 4; v9++) { 
int64_t t_23 = ((int64_t)8 + (int64_t)v9);
int64_t t_24 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_18, 0)) tn_panic(1, 133496307820, t_24, l_18);
float t_25 = ((float *)d_18)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_17, 0)) tn_panic(1, 133496307820, t_23, l_17);
((float *)d_17)[t_23] = t_25;
}

}

int64_t t_26 = (int64_t)12;
int64_t t_27 = (int64_t)4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307821, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307821, t_26, v0->len);
((float *)v0->p)[t_26] = t_28;
int64_t t_29 = (int64_t)13;
int64_t t_30 = (int64_t)5;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307822, t_30, v3->len);
float t_31 = ((float *)v3->p)[t_30];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307822, t_29, v0->len);
((float *)v0->p)[t_29] = t_31;
int64_t t_32 = (int64_t)14;
int64_t t_33 = (int64_t)6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307823, t_33, v3->len);
float t_34 = ((float *)v3->p)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307823, t_32, v0->len);
((float *)v0->p)[t_32] = t_34;
int64_t t_35 = (int64_t)15;
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307824, t_36, v3->len);
float t_37 = ((float *)v3->p)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307824, t_35, v0->len);
((float *)v0->p)[t_35] = t_37;
int64_t t_38 = (int64_t)16;
int64_t t_39 = (int64_t)8;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307825, t_39, v3->len);
float t_40 = ((float *)v3->p)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307825, t_38, v0->len);
((float *)v0->p)[t_38] = t_40;
int64_t t_41 = (int64_t)17;
int64_t t_42 = (int64_t)9;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307826, t_42, v3->len);
float t_43 = ((float *)v3->p)[t_42];
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307826, t_41, v0->len);
((float *)v0->p)[t_41] = t_43;
int64_t t_44 = (int64_t)18;
int64_t t_45 = (int64_t)8;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v4->len, 0)) tn_panic(1, 133496307827, t_45, v4->len);
float t_46 = ((float *)v4->p)[t_45];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307827, t_44, v0->len);
((float *)v0->p)[t_44] = t_46;
int64_t t_47 = (int64_t)19;
int64_t t_48 = (int64_t)10;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307828, t_48, v3->len);
float t_49 = ((float *)v3->p)[t_48];
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307828, t_47, v0->len);
((float *)v0->p)[t_47] = t_49;
int64_t l_50 = v0->len; void *d_50 = (void *)v0->p;
int64_t l_51 = v4->len; void *d_51 = (void *)v4->p;
int64_t t_52 = 20;
int64_t t_53 = INT64_C(0) + t_52;
int64_t t_54 = 3;
int64_t t_55 = INT64_C(0) + t_54;
if (__builtin_expect_with_probability(tn_fits(t_53, 0, 3, l_50) && tn_fits(t_55, 0, 3, l_51), 1, 1.0)) {
for (v10 = 0; v10 < 3; v10++) { 
int64_t t_56 = ((int64_t)20 + (int64_t)v10);
float t_57 = ((float *)d_51)[((int64_t)3 + (int64_t)v10)];
((float *)d_50)[t_56] = t_57;
}
} else {
for (v10 = 0; v10 < 3; v10++) { 
int64_t t_58 = ((int64_t)20 + (int64_t)v10);
int64_t t_59 = ((int64_t)3 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_51, 0)) tn_panic(1, 133496307829, t_59, l_51);
float t_60 = ((float *)d_51)[t_59];
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_50, 0)) tn_panic(1, 133496307829, t_58, l_50);
((float *)d_50)[t_58] = t_60;
}

}

int64_t t_61 = (int64_t)23;
int64_t t_62 = (int64_t)7;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v4->len, 0)) tn_panic(1, 133496307830, t_62, v4->len);
float t_63 = ((float *)v4->p)[t_62];
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307830, t_61, v0->len);
((float *)v0->p)[t_61] = t_63;
int64_t t_64 = (int64_t)24;
int64_t t_65 = (int64_t)11;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307831, t_65, v3->len);
float t_66 = ((float *)v3->p)[t_65];
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307831, t_64, v0->len);
((float *)v0->p)[t_64] = t_66;
int64_t t_67 = (int64_t)25;
int64_t t_68 = (int64_t)12;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v3->len, 0)) tn_panic(1, 133496307832, t_68, v3->len);
float t_69 = ((float *)v3->p)[t_68];
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307832, t_67, v0->len);
((float *)v0->p)[t_67] = t_69;
int64_t t_70 = (int64_t)26;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307833, t_70, v0->len);
((float *)v0->p)[t_70] = (0.0f);
int64_t t_71 = (int64_t)27;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v0->len, 0)) tn_panic(1, 133496307834, t_71, v0->len);
((float *)v0->p)[t_71] = (0.0f);
v8 = 28;
}
int64_t l_72 = v0->len; void *d_72 = (void *)v0->p;
int64_t l_73 = v2->len; void *d_73 = (void *)v2->p;
int64_t t_74 = v8;
int64_t t_75 = INT64_C(0) + t_74;
if (__builtin_expect_with_probability(tn_fits(t_75, 0, 12, l_72) && tn_fits(INT64_C(0), 0, 12, l_73), 1, 1.0)) {
for (v11 = 0; v11 < 12; v11++) { 
int64_t t_76 = ((int64_t)v8 + (int64_t)v11);
float t_77 = ((float *)d_73)[(int64_t)v11];
((float *)d_72)[t_76] = t_77;
}
} else {
for (v11 = 0; v11 < 12; v11++) { 
int64_t t_78 = ((int64_t)v8 + (int64_t)v11);
int64_t t_79 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_73, 0)) tn_panic(1, 133496307837, t_79, l_73);
float t_80 = ((float *)d_73)[t_79];
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_72, 0)) tn_panic(1, 133496307837, t_78, l_72);
((float *)d_72)[t_78] = t_80;
}

}

return ((v8 / 4) + 3);
}
static inline int32_t f_draw_volume_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, tn_arr * v5, tn_arr * v6, int32_t v7, int32_t v8) {
int32_t v9;
uint8_t v10;
int32_t v11;
uint8_t v12;
uint8_t t_1 = f_begin_compute(v0, v1);
if ((!t_1)) {
return 0;
}
int32_t t_2 = v5->len;
int32_t t_3 = t_2;
int64_t l_4 = v5->len; void *d_4 = (void *)v5->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
for (v9 = 0; v9 < t_3; v9++) { 
int32_t t_5 = ((int32_t *)d_4)[(int64_t)v9];
f_compute_buffer(v0, v9, t_5);
}
} else {
for (v9 = 0; v9 < t_3; v9++) { 
int64_t t_6 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 133496307847, t_6, l_4);
int32_t t_7 = ((int32_t *)d_4)[t_6];
f_compute_buffer(v0, v9, t_7);
}

}

uint8_t t_8 = f_compute_image(v0, 0, v4);
v10 = t_8;
int32_t t_9;
int64_t t_10 = f_fact_gpu(v0, 0);
uint8_t t_11 = (t_10 == INT64_C(0));
switch (t_11) {
case INT64_C(1):
{
t_9 = 1;
break;
}
default: {
t_9 = 0;
break;
}
}
v11 = t_9;
f_compute_texture(v0, v11, v2);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_12), 0)) tn_panic(217, 133496307851, 0, 0);
f_compute_texture(v0, t_12, v3);
f_compute_words(v0, v6);
uint8_t t_13 = v10;
if (t_13) {
uint8_t t_14 = f_dispatch(v0, ((int64_t)v7), ((int64_t)v8));
t_13 = t_14;
}
v12 = t_13;
f_end_compute(v0);
int32_t t_15;
uint8_t t_16 = v12;
switch (t_16) {
case INT64_C(1):
{
t_15 = 2;
break;
}
default: {
t_15 = 1;
break;
}
}
return t_15;
}
static inline int64_t f_shader_x_bcu_float(float v0) {
double v1;
int64_t v2;
double v3;
int64_t v4;
v1 = ((double)v0);
v2 = INT64_C(0);
uint8_t t_1 = ((uint8_t)tn_lt_f64(v1, (0.0)));
if (!t_1) {
uint8_t t_2 = (v1 == (0.0));
if (t_2) {
t_2 = ((uint8_t)tn_lt_f64(((1.0) / v1), (0.0)));
}
t_1 = t_2;
}
if (t_1) {
v2 = INT64_C(2147483648);
v1 = (- v1);
}
if ((v1 == (0.0))) {
return v2;
}
if ((v1 != v1)) {
return INT64_C(2143289344);
}
if ((v1 > (3.4028235677973366e38))) {
return (v2 | INT64_C(2139095040));
}
v3 = (1.1754943508222875e-38);
if (((uint8_t)tn_lt_f64(v1, v3))) {
int64_t t_3 = tn_f2i(((v1 / (1.401298464324817e-45)) + (0.5)));
return (v2 | t_3);
}
v4 = INT64_C(1);
for (;;) { 
if (!((v3 * (2.0)) <= v1)) break;
v3 = (v3 * (2.0));
v4 = (v4 + INT64_C(1));
}


int64_t t_4 = tn_f2i(((((v1 / v3) - (1.0)) * (8388608.0)) + (0.5)));
return ((v2 | ((int64_t)((uint64_t)v4 << (23 & 63)))) | t_4);
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec3 f_shader_neg_vec3(S_vec3 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (- t_1), .f1 = (- t_2), .f2 = (- t_3) });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline S_vec3 f_shader_fn_normalize_vec3(S_vec3 v0) {
float t_1 = f_shader_fn_length_vec3(v0);
S_vec3 t_2 = f_shader_mul_vec3_float(v0, ((1.0f) / t_1));
return t_2;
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
#ifndef FL_TYPE_fl_arr_int
#define FL_TYPE_fl_arr_int
typedef struct { int32_t *ptr; int64_t len; } fl_arr_int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_int) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_f32
#define FL_TYPE_fl_arr_f32
typedef struct { float *ptr; int64_t len; } fl_arr_f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_f32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
int64_t nemi_fdg_gas_gpu_bytes(int64_t n);
bool nemi_fdg_gas_gpu_make(void *door, int64_t n, void *kernel, fl_arr_u32 parts);
void nemi_fdg_gas_gpu_destroy(void *door, fl_arr_u32 parts);
void nemi_fdg_gas_gpu_mark(void *door, fl_arr_long now);
fl_str nemi_fdg_gas_gpu_step(void *door, fl_arr_u32 parts, fl_arr_long now, fl_arr_u32 walls, fl_arr_f32 box, int32_t n, int32_t rounds, fl_arr_f32 sources, fl_arr_f32 once, float seconds);
fl_str nemi_fdg_gas_gpu_clear(void *door, fl_arr_u32 parts, fl_arr_long now, fl_arr_u32 walls, fl_arr_f32 box, int32_t n, int32_t rounds, fl_arr_f32 sources, fl_arr_f32 once, float seconds);
fl_str nemi_fdg_gas_gpu_give(void *door, fl_arr_u32 parts, fl_arr_long now, fl_arr_f32 box, int32_t n, int32_t states, int64_t slots, float smoke, float heat, float fuel);
bool nemi_fdg_volume_undoes(fl_arr_f32 a, fl_arr_f32 b, float slack);
int32_t nemi_fdg_volume_head(fl_arr_f32 to, fl_arr_f32 head, fl_arr_f32 ways, fl_arr_f32 gas, fl_arr_f32 look, bool near, bool filtered);
int32_t nemi_fdg_volume_draw(void *door, int32_t kernel, int32_t scene, int32_t depth, int32_t target, fl_arr_int buffers, fl_arr_f32 inverse, fl_arr_u32 size, fl_arr_f32 view, fl_arr_f32 look, fl_arr_f32 lights);
__attribute__((visibility("default"))) int64_t nemi_fdg_gas_gpu_bytes(int64_t fl_a0) {
	tn_lib_ok();
	int64_t x = f_gas_gpu_bytes((int64_t)(fl_a0));
	return (int64_t)(x);
}
__attribute__((visibility("default"))) bool nemi_fdg_gas_gpu_make(void *fl_a0, int64_t fl_a1, void *fl_a2, fl_arr_u32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		void * q2 = (void *)(fl_a2);
		tn_arr * q3 = tn_lib_view((fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		uint8_t x = f_gas_gpu_make(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_gas_gpu_destroy(void *fl_a0, fl_arr_u32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		f_gas_gpu_destroy(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_gas_gpu_mark(void *fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_gas_gpu_mark(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_gas_gpu_step(void *fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, fl_arr_u32 fl_a3, fl_arr_f32 fl_a4, int32_t fl_a5, int32_t fl_a6, fl_arr_f32 fl_a7, fl_arr_f32 fl_a8, float fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		float q9 = (float)(fl_a9);
		int room = tn_lib_room(6);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(float));
		tn_str * x = f_gas_gpu_step(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_gas_gpu_clear(void *fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, fl_arr_u32 fl_a3, fl_arr_f32 fl_a4, int32_t fl_a5, int32_t fl_a6, fl_arr_f32 fl_a7, fl_arr_f32 fl_a8, float fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		float q9 = (float)(fl_a9);
		int room = tn_lib_room(6);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(float));
		tn_str * x = f_gas_gpu_clear(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_gas_gpu_give(void *fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, fl_arr_f32 fl_a3, int32_t fl_a4, int32_t fl_a5, int64_t fl_a6, float fl_a7, float fl_a8, float fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		float q7 = (float)(fl_a7);
		float q8 = (float)(fl_a8);
		float q9 = (float)(fl_a9);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_str * x = f_gas_gpu_give(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
		tn_lib_ok();
		fl_str r = (fl_str){ tn_lib_cstr(x), (x)->len };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_str r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_volume_undoes(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, float fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		uint8_t x = f_volume_undoes(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_volume_head(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, fl_arr_f32 fl_a3, fl_arr_f32 fl_a4, bool fl_a5, bool fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		int32_t x = f_volume_head(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_volume_draw(void *fl_a0, int32_t fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, fl_arr_int fl_a5, fl_arr_f32 fl_a6, fl_arr_u32 fl_a7, fl_arr_f32 fl_a8, fl_arr_f32 fl_a9, fl_arr_f32 fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(6);
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(uint32_t));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(float));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(float));
		tn_arr * q10 = tn_lib_view_in(&room, (fl_a10).ptr, (fl_a10).len, sizeof(float));
		int32_t x = f_volume_draw_on(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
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
