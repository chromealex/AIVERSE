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
static inline double f_sin(double v0);
static inline float f_expf_math(float v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline float f__pulse(float v0, int32_t v1);
static void f_flicker_gas_box(tn_arr * v0, int32_t v1);
static inline int64_t f_bytes_gas_gpu(int64_t v0);
static inline uint8_t f_make_gas_gpu(S_gpu_Gpu * v0, int64_t v1, void * v2, tn_arr * v3);
static inline int32_t f__storage_gas_gpu(S_gpu_Gpu * v0, int64_t v1, tn_str * v2);
static void f_destroy_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1);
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
f_destroy_gas_gpu(t_2, v1);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 45801799693, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
tn_arr * t_4 = f_numbers_gas_gpu(v4, v5, v6, v7, v8, v9, t_3);
tn_str * t_5 = f_step_gas_gpu(t_1, v1, v2, v3, t_4, v6);
return t_5;
}
static tn_str * f_gas_gpu_clear(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7, tn_arr * v8, float v9) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 45801799696, t_2, v2->len);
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
static inline double f_sin(double v0) { return x_sin(v0); }
static inline float f_expf_math(float v0) { return x_expf(v0); }
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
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
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361607, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 3, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
return (t_4 != INT64_C(0));
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address_gpu(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 5167, 92073361656);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v2));
void * t_5 = f_nothing_gpu();
int64_t t_6 = f_make_gpu(t_2, 9, t_3, t_4, t_5, INT64_C(0), v3);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 92073361656, t_6, 4);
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
static inline float f__pulse(float v0, int32_t v1) {
double v2;
v2 = ((((6.28318530718) * ((double)v1)) * ((double)(0.016666668f))) * ((double)v0));
return ((float)(((0.5) + ((0.32) * (f_sin(v2)))) + ((0.18) * (f_sin(((1.71) * v2))))));
}
static void f_flicker_gas_box(tn_arr * v0, int32_t v1) {
float v2;
int64_t t_1 = (int64_t)11;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142706, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
if ((t_2 == (0.0f))) {
return;
}
int64_t t_3 = (int64_t)11;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142707, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
float t_5 = f__pulse(t_4, v1);
v2 = t_5;
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142708, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
((float *)v0->p)[t_6] = (t_7 * ((0.65f) + ((0.55f) * v2)));
int64_t t_8 = ((int64_t)4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142709, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
((float *)v0->p)[t_8] = (t_9 * ((0.25f) + ((1.25f) * v2)));
int64_t t_10 = ((int64_t)4 + (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142710, t_10, v0->len);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_3, 0, 3, l_1), 1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_4 = ((int64_t)0 + (int64_t)v5);
static const struct { int32_t len; char d[23]; } s_5 = { 22, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,99,101,108,108,115,0 } };
int32_t t_6 = f__storage_gas_gpu(v0, (v4 * INT64_C(32)), ((tn_str *)&s_5));
int64_t t_7 = ((int64_t)t_6);
if (__builtin_expect((uint32_t)t_7 != t_7, 0)) tn_panic(17, 16944988207, t_7, 5);
((uint32_t *)d_1)[t_4] = t_7;
}
} else {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_8 = ((int64_t)0 + (int64_t)v5);
static const struct { int32_t len; char d[23]; } s_9 = { 22, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,99,101,108,108,115,0 } };
int32_t t_10 = f__storage_gas_gpu(v0, (v4 * INT64_C(32)), ((tn_str *)&s_9));
int64_t t_11 = ((int64_t)t_10);
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 16944988207, t_11, 5);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 16944988207, t_8, l_1);
((uint32_t *)d_1)[t_8] = t_11;
}

}

int64_t t_12 = (int64_t)5;
static const struct { int32_t len; char d[28]; } s_13 = { 27, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,115,111,108,105,100,32,109,97,115,107,0 } };
int32_t t_14 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_13));
int64_t t_15 = ((int64_t)t_14);
if (__builtin_expect((uint32_t)t_15 != t_15, 0)) tn_panic(17, 16944988208, t_15, 5);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16944988208, t_12, v3->len);
((uint32_t *)v3->p)[t_12] = t_15;
int64_t l_16 = v3->len; void *d_16 = (void *)v3->p;
int64_t t_17 = 3;
int64_t t_18 = INT64_C(0) + t_17;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_18, 0, 2, l_16), 1), 1, 1.0)) {
for (v6 = 0; v6 < 2; v6++) {
int64_t t_19 = ((int64_t)3 + (int64_t)v6);
static const struct { int32_t len; char d[26]; } s_20 = { 25, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,112,114,101,115,115,117,114,101,0 } };
int32_t t_21 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_20));
int64_t t_22 = ((int64_t)t_21);
if (__builtin_expect((uint32_t)t_22 != t_22, 0)) tn_panic(17, 16944988209, t_22, 5);
((uint32_t *)d_16)[t_19] = t_22;
}
} else {
for (v6 = 0; v6 < 2; v6++) {
int64_t t_23 = ((int64_t)3 + (int64_t)v6);
static const struct { int32_t len; char d[26]; } s_24 = { 25, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,112,114,101,115,115,117,114,101,0 } };
int32_t t_25 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_24));
int64_t t_26 = ((int64_t)t_25);
if (__builtin_expect((uint32_t)t_26 != t_26, 0)) tn_panic(17, 16944988209, t_26, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_16, 0)) tn_panic(1, 16944988209, t_23, l_16);
((uint32_t *)d_16)[t_23] = t_26;
}

}

int64_t t_27 = (int64_t)6;
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,100,105,118,101,114,103,101,110,99,101,0 } };
int32_t t_29 = f__storage_gas_gpu(v0, (v4 * INT64_C(4)), ((tn_str *)&s_28));
int64_t t_30 = ((int64_t)t_29);
if (__builtin_expect((uint32_t)t_30 != t_30, 0)) tn_panic(17, 16944988210, t_30, 5);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16944988210, t_27, v3->len);
((uint32_t *)v3->p)[t_27] = t_30;
int64_t t_31 = (int64_t)8;
static const struct { int32_t len; char d[27]; } s_32 = { 26, { 83,112,101,99,116,114,97,70,88,32,100,101,110,115,101,32,118,111,108,117,109,101,32,103,97,115,0 } };
int32_t t_33 = f_create_kernel(v0, v2, 0, ((tn_str *)&s_32));
int64_t t_34 = ((int64_t)t_33);
if (__builtin_expect((uint32_t)t_34 != t_34, 0)) tn_panic(17, 16944988211, t_34, 5);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 16944988211, t_31, v3->len);
((uint32_t *)v3->p)[t_31] = t_34;
int64_t l_35 = v3->len; void *d_35 = (void *)v3->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 7, l_35), 1), 1, 1.0)) {
for (v7 = 0; v7 < 7; v7++) {
int64_t t_36 = ((uint32_t *)d_35)[(int64_t)v7];
if ((t_36 == INT64_C(0))) {
return 0;
}
}
} else {
for (v7 = 0; v7 < 7; v7++) {
int64_t t_37 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_35, 0)) tn_panic(1, 16944988213, t_37, l_35);
int64_t t_38 = ((uint32_t *)d_35)[t_37];
if ((t_38 == INT64_C(0))) {
return 0;
}
}

}

int64_t t_39 = (int64_t)8;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 16944988215, t_39, v3->len);
int64_t t_40 = ((uint32_t *)v3->p)[t_39];
return (t_40 != INT64_C(0));
}
static inline int32_t f__storage_gas_gpu(S_gpu_Gpu * v0, int64_t v1, tn_str * v2) {
int32_t t_1 = f_create_buffer(v0, 2, v1, 0, v2);
return t_1;
}
static void f_destroy_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 10, l_1), 1), 1, 1.0)) {
for (v2 = 0; v2 < 10; v2++) {
int64_t t_2 = ((uint32_t *)d_1)[(int64_t)v2];
if ((t_2 == INT64_C(0))) {
continue;
}
if ((v2 < 8)) {
int64_t t_3 = ((uint32_t *)d_1)[(int64_t)v2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16944988223, t_3, 4);
f_destroy_buffer(v0, ((int32_t)t_3));
} else {
int64_t t_4 = ((uint32_t *)d_1)[(int64_t)v2];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16944988223, t_4, 4);
f_destroy_compute(v0, ((int32_t)t_4));
}
int64_t t_5 = (int64_t)v2;
((uint32_t *)d_1)[t_5] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 10; v2++) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 16944988222, t_6, l_1);
int64_t t_7 = ((uint32_t *)d_1)[t_6];
if ((t_7 == INT64_C(0))) {
continue;
}
if ((v2 < 8)) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 16944988223, t_8, l_1);
int64_t t_9 = ((uint32_t *)d_1)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16944988223, t_9, 4);
f_destroy_buffer(v0, ((int32_t)t_9));
} else {
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 16944988223, t_10, l_1);
int64_t t_11 = ((uint32_t *)d_1)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 16944988223, t_11, 4);
f_destroy_compute(v0, ((int32_t)t_11));
}
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 16944988224, t_12, l_1);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988233, t_2, v1->len);
((int64_t *)v1->p)[t_2] = INT64_C(-1);
} else {
int64_t t_3 = (int64_t)4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988233, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
if ((t_4 != INT64_C(-1))) {
int64_t t_5 = (int64_t)4;
int64_t t_6 = (int64_t)4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988233, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
int64_t t_8 = v2 > t_7 ? v2 : t_7;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988233, t_5, v1->len);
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
if (__builtin_expect((uint32_t)t_3 != t_3, 0)) tn_panic(17, 16944988239, t_3, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988239, t_1, v0->len);
((uint32_t *)v0->p)[t_1] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 16944988240, 0, 0);
int64_t t_5 = (int64_t)t_4;
float t_6 = v2.f1;
int64_t t_7 = f__bits_gas_gpu(t_6);
if (__builtin_expect((uint32_t)t_7 != t_7, 0)) tn_panic(17, 16944988240, t_7, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988240, t_5, v0->len);
((uint32_t *)v0->p)[t_5] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_8), 0)) tn_panic(217, 16944988241, 0, 0);
int64_t t_9 = (int64_t)t_8;
float t_10 = v2.f2;
int64_t t_11 = f__bits_gas_gpu(t_10);
if (__builtin_expect((uint32_t)t_11 != t_11, 0)) tn_panic(17, 16944988241, t_11, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988241, t_9, v0->len);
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
tn_arr * t_1 = tn_arr_fill(232, &(uint32_t){ INT64_C(0) }, 4, 16944988246);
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
if (__builtin_expect((uint32_t)t_6 != t_6, 0)) tn_panic(17, 16944988249, t_6, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v7->len, 0)) tn_panic(1, 16944988249, t_5, v7->len);
((uint32_t *)v7->p)[t_5] = t_6;
int64_t t_7 = (int64_t)2;
int64_t t_8 = (((int64_t)v8) + ((int64_t)v9));
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 16944988250, t_8, 5);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v7->len, 0)) tn_panic(1, 16944988250, t_7, v7->len);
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
if (__builtin_expect((uint32_t)t_10 != t_10, 0)) tn_panic(17, 16944988251, t_10, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v7->len, 0)) tn_panic(1, 16944988251, t_9, v7->len);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_15, 0, 4, l_12) && tn_fits(t_17, 0, 4, l_13) && tn_fits(t_19, 0, 4, l_12) && tn_fits(t_21, 0, 4, l_13) && tn_fits(t_23, 0, 4, l_12) && tn_fits(t_25, 0, 4, l_13), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_26 = ((int64_t)4 + (int64_t)v10);
float t_27 = ((float *)d_13)[((int64_t)2 + (int64_t)v10)];
int64_t t_28 = f__bits_gas_gpu(t_27);
if (__builtin_expect((uint32_t)t_28 != t_28, 0)) tn_panic(17, 16944988253, t_28, 5);
((uint32_t *)d_12)[t_26] = t_28;
int64_t t_29 = ((int64_t)8 + (int64_t)v10);
float t_30 = ((float *)d_13)[((int64_t)14 + (int64_t)v10)];
int64_t t_31 = f__bits_gas_gpu((f_expf_math(((- t_30) * (0.016666668f)))));
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16944988254, t_31, 5);
((uint32_t *)d_12)[t_29] = t_31;
int64_t t_32 = ((int64_t)12 + (int64_t)v10);
float t_33 = ((float *)d_13)[((int64_t)18 + (int64_t)v10)];
int64_t t_34 = f__bits_gas_gpu(t_33);
if (__builtin_expect((uint32_t)t_34 != t_34, 0)) tn_panic(17, 16944988255, t_34, 5);
((uint32_t *)d_12)[t_32] = t_34;
}
} else {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_35 = ((int64_t)4 + (int64_t)v10);
int64_t t_36 = ((int64_t)2 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_13, 0)) tn_panic(1, 16944988253, t_36, l_13);
float t_37 = ((float *)d_13)[t_36];
int64_t t_38 = f__bits_gas_gpu(t_37);
if (__builtin_expect((uint32_t)t_38 != t_38, 0)) tn_panic(17, 16944988253, t_38, 5);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_12, 0)) tn_panic(1, 16944988253, t_35, l_12);
((uint32_t *)d_12)[t_35] = t_38;
int64_t t_39 = ((int64_t)8 + (int64_t)v10);
int64_t t_40 = ((int64_t)14 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_13, 0)) tn_panic(1, 16944988254, t_40, l_13);
float t_41 = ((float *)d_13)[t_40];
int64_t t_42 = f__bits_gas_gpu((f_expf_math(((- t_41) * (0.016666668f)))));
if (__builtin_expect((uint32_t)t_42 != t_42, 0)) tn_panic(17, 16944988254, t_42, 5);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_12, 0)) tn_panic(1, 16944988254, t_39, l_12);
((uint32_t *)d_12)[t_39] = t_42;
int64_t t_43 = ((int64_t)12 + (int64_t)v10);
int64_t t_44 = ((int64_t)18 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_13, 0)) tn_panic(1, 16944988255, t_44, l_13);
float t_45 = ((float *)d_13)[t_44];
int64_t t_46 = f__bits_gas_gpu(t_45);
if (__builtin_expect((uint32_t)t_46 != t_46, 0)) tn_panic(17, 16944988255, t_46, 5);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_12, 0)) tn_panic(1, 16944988255, t_43, l_12);
((uint32_t *)d_12)[t_43] = t_46;
}

}

int64_t t_47 = (int64_t)16;
int64_t t_48 = (int64_t)12;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988257, t_48, v0->len);
float t_49 = ((float *)v0->p)[t_48];
int64_t t_50 = f__bits_gas_gpu(t_49);
if (__builtin_expect((uint32_t)t_50 != t_50, 0)) tn_panic(17, 16944988257, t_50, 5);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v7->len, 0)) tn_panic(1, 16944988257, t_47, v7->len);
((uint32_t *)v7->p)[t_47] = t_50;
int64_t t_51 = (int64_t)17;
int64_t t_52 = (int64_t)13;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988258, t_52, v0->len);
float t_53 = ((float *)v0->p)[t_52];
int64_t t_54 = f__bits_gas_gpu(t_53);
if (__builtin_expect((uint32_t)t_54 != t_54, 0)) tn_panic(17, 16944988258, t_54, 5);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v7->len, 0)) tn_panic(1, 16944988258, t_51, v7->len);
((uint32_t *)v7->p)[t_51] = t_54;
int64_t t_55 = (int64_t)18;
int64_t t_56 = (int64_t)22;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988259, t_56, v0->len);
float t_57 = ((float *)v0->p)[t_56];
int64_t t_58 = f__bits_gas_gpu(t_57);
if (__builtin_expect((uint32_t)t_58 != t_58, 0)) tn_panic(17, 16944988259, t_58, 5);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v7->len, 0)) tn_panic(1, 16944988259, t_55, v7->len);
((uint32_t *)v7->p)[t_55] = t_58;
int64_t t_59 = (int64_t)6;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988260, t_59, v0->len);
float t_60 = ((float *)v0->p)[t_59];
int64_t t_61 = (int64_t)7;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988260, t_61, v0->len);
float t_62 = ((float *)v0->p)[t_61];
int64_t t_63 = (int64_t)8;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988260, t_63, v0->len);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_75, 0, 3, l_72) && tn_fits(t_77, 0, 3, l_73), 1), 1, 1.0)) {
for (v13 = 0; v13 < 3; v13++) {
int64_t t_78 = ((int64_t)20 + (int64_t)v13);
float t_79 = ((float *)d_73)[((int64_t)9 + (int64_t)v13)];
int64_t t_80 = f__bits_gas_gpu(t_79);
if (__builtin_expect((uint32_t)t_80 != t_80, 0)) tn_panic(17, 16944988262, t_80, 5);
((uint32_t *)d_72)[t_78] = t_80;
}
} else {
for (v13 = 0; v13 < 3; v13++) {
int64_t t_81 = ((int64_t)20 + (int64_t)v13);
int64_t t_82 = ((int64_t)9 + (int64_t)v13);
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)l_73, 0)) tn_panic(1, 16944988262, t_82, l_73);
float t_83 = ((float *)d_73)[t_82];
int64_t t_84 = f__bits_gas_gpu(t_83);
if (__builtin_expect((uint32_t)t_84 != t_84, 0)) tn_panic(17, 16944988262, t_84, 5);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_72, 0)) tn_panic(1, 16944988262, t_81, l_72);
((uint32_t *)d_72)[t_81] = t_84;
}

}

f__place_gas_gpu(v7, 24, v12);
tn_arr * t_85 = tn_del_arr_fill(12, &(float){ (0.0f) }, 4, 5166, 16944988264);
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
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 12, l_87) && tn_fits(t_92, 0, 12, l_88), 1), 1, 1.0)) {
for (v16 = 0; v16 < 12; v16++) {
int64_t t_93 = (int64_t)v16;
float t_94 = ((float *)d_88)[(((int64_t)v15 * (int64_t)12) + (int64_t)v16)];
((float *)d_87)[t_93] = t_94;
}
} else {
for (v16 = 0; v16 < 12; v16++) {
int64_t t_95 = (int64_t)v16;
int64_t t_96 = (((int64_t)v15 * (int64_t)12) + (int64_t)v16);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_88, 0)) tn_panic(1, 16944988266, t_96, l_88);
float t_97 = ((float *)d_88)[t_96];
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_87, 0)) tn_panic(1, 16944988266, t_95, l_87);
((float *)d_87)[t_95] = t_97;
}

}

if (__builtin_expect((int32_t)v6 != v6, 0)) tn_panic(17, 16944988267, v6, 4);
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
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 12, &t_1), 0)) tn_panic(217, 16944988275, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(28, t_1, &t_2), 0)) tn_panic(217, 16944988275, 0, 0);
v4 = t_2;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t t_5 = v4;
int64_t t_6 = INT64_C(0) + t_5;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_6, 0, 11) && tn_fits(t_6, 0, 11, l_3) && tn_fits(INT64_C(0), 0, 11, l_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < 11; v5++) {
int64_t t_7 = ((int64_t)v4 + (int64_t)v5);
float t_8 = ((float *)d_4)[(int64_t)v5];
int64_t t_9 = f__bits_gas_gpu(t_8);
if (__builtin_expect((uint32_t)t_9 != t_9, 0)) tn_panic(17, 16944988276, t_9, 5);
((uint32_t *)d_3)[t_7] = t_9;
}
} else {
for (v5 = 0; v5 < 11; v5++) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_10), 0)) tn_panic(217, 16944988276, 0, 0);
int64_t t_11 = (int64_t)t_10;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_4, 0)) tn_panic(1, 16944988276, t_12, l_4);
float t_13 = ((float *)d_4)[t_12];
int64_t t_14 = f__bits_gas_gpu(t_13);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 16944988276, t_14, 5);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16944988276, t_11, l_3);
((uint32_t *)d_3)[t_11] = t_14;
}

}

int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v4, 11, &t_15), 0)) tn_panic(217, 16944988277, 0, 0);
int64_t t_16 = (int64_t)t_15;
int64_t t_17 = f__bits_gas_gpu(v3);
if (__builtin_expect((uint32_t)t_17 != t_17, 0)) tn_panic(17, 16944988277, t_17, 5);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 16944988277, t_16, v0->len);
((uint32_t *)v0->p)[t_16] = t_17;
}
static inline uint8_t f__pass_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int64_t v8) {
uint8_t v9;
int64_t t_1 = (int64_t)8;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988281, t_1, v1->len);
int64_t t_2 = ((uint32_t *)v1->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 16944988281, t_2, 4);
uint8_t t_3 = f_begin_compute(v0, ((int32_t)t_2));
if ((!t_3)) {
return 0;
}
f_mark_gas_gpu(v0, v2);
int64_t t_4 = ((int64_t)0 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988283, t_4, v1->len);
int64_t t_5 = ((uint32_t *)v1->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16944988283, t_5, 4);
f_compute_buffer(v0, 0, ((int32_t)t_5));
int64_t t_6 = ((int64_t)0 + (int64_t)v6);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988284, t_6, v1->len);
int64_t t_7 = ((uint32_t *)v1->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16944988284, t_7, 4);
f_compute_buffer(v0, 1, ((int32_t)t_7));
int64_t t_8 = (int64_t)5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988285, t_8, v1->len);
int64_t t_9 = ((uint32_t *)v1->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16944988285, t_9, 4);
f_compute_buffer(v0, 2, ((int32_t)t_9));
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(3, v7, &t_10), 0)) tn_panic(217, 16944988286, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988286, t_11, v1->len);
int64_t t_12 = ((uint32_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16944988286, t_12, 4);
f_compute_buffer(v0, 3, ((int32_t)t_12));
int32_t t_13; if (__builtin_expect(__builtin_sub_overflow((3 + 1), v7, &t_13), 0)) tn_panic(217, 16944988287, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988287, t_14, v1->len);
int64_t t_15 = ((uint32_t *)v1->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16944988287, t_15, 4);
f_compute_buffer(v0, 4, ((int32_t)t_15));
int64_t t_16 = (int64_t)6;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988288, t_16, v1->len);
int64_t t_17 = ((uint32_t *)v1->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 16944988288, t_17, 4);
f_compute_buffer(v0, 5, ((int32_t)t_17));
int64_t t_18 = (int64_t)0;
int64_t t_19 = ((int64_t)v4);
if (__builtin_expect((uint32_t)t_19 != t_19, 0)) tn_panic(17, 16944988289, t_19, 5);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 16944988289, t_18, v3->len);
((uint32_t *)v3->p)[t_18] = t_19;
f_compute_words(v0, v3);
uint8_t t_20 = f_dispatch_gpu(v0, v8, INT64_C(1));
v9 = t_20;
f_end_compute(v0);
if (v9) {
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988293, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
((int64_t *)v2->p)[t_21] = (t_22 + INT64_C(1));
}
return v9;
}
static inline uint8_t f__walls_gas_gpu(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988298, t_1, v2->len);
int64_t t_2 = ((int64_t *)v2->p)[t_1];
if ((t_2 != INT64_C(0))) {
return 1;
}
f_mark_gas_gpu(v0, v2);
int64_t t_3 = (int64_t)5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16944988300, t_3, v1->len);
int64_t t_4 = ((uint32_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16944988300, t_4, 4);
int32_t t_5 = v3->len;
uint8_t t_6 = f_update_storage(v0, ((int32_t)t_4), v3, ((int64_t)t_5), INT64_C(0));
if ((!t_6)) {
return 0;
}
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988301, t_7, v2->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988308, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16944988308, t_6, 4);
v5 = ((int32_t)t_6);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_7), 0)) tn_panic(217, 16944988309, 0, 0);
v6 = (t_7 % 3);
int32_t t_8 = v3->len;
uint8_t t_9 = f__pass_gas_gpu(v0, v1, v2, v4, 0, v5, v6, 0, ((int64_t)t_8));
if ((!t_9)) {
static const struct { int32_t len; char d[35]; } s_10 = { 34, { 71,80,85,32,118,111,108,117,109,101,32,99,108,101,97,114,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_10);
}
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988311, t_11, v2->len);
((int64_t *)v2->p)[t_11] = ((int64_t)v6);
int64_t t_12 = (int64_t)5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988312, t_12, v2->len);
((int64_t *)v2->p)[t_12] = INT64_C(1);
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988313, t_13, v2->len);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988319, t_3, v2->len);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988326, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 == INT64_C(0))) {
uint8_t t_8 = f__pass_gas_gpu(v0, v1, v2, v4, 0, 1, 0, 0, v6);
if ((!t_8)) {
static const struct { int32_t len; char d[34]; } s_9 = { 33, { 71,80,85,32,118,111,108,117,109,101,32,105,110,105,116,105,97,108,32,99,108,101,97,114,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_9);
}
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988328, t_10, v2->len);
((int64_t *)v2->p)[t_10] = INT64_C(0);
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988329, t_11, v2->len);
((int64_t *)v2->p)[t_11] = INT64_C(1);
}
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988331, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16944988331, t_13, 4);
v7 = ((int32_t)t_13);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_14), 0)) tn_panic(217, 16944988332, 0, 0);
v8 = (t_14 % 3);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_15), 0)) tn_panic(217, 16944988333, 0, 0);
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
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988342, t_25, v2->len);
((int64_t *)v2->p)[t_25] = ((int64_t)v9);
int64_t t_26 = (int64_t)1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988343, t_26, v2->len);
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
tn_arr * t_1 = tn_arr_fill(12, &(uint32_t){ INT64_C(0) }, 4, 16944988349);
v8 = t_1;
int64_t l_2 = v8->len; void *d_2 = (void *)v8->p;
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
int64_t t_4 = 2;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_2) && tn_fits(t_5, 0, 4, l_3), 1), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_6 = (int64_t)v9;
float t_7 = ((float *)d_3)[((int64_t)2 + (int64_t)v9)];
int64_t t_8 = f__bits_gas_gpu(t_7);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 16944988350, t_8, 5);
((uint32_t *)d_2)[t_6] = t_8;
}
} else {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_9 = (int64_t)v9;
int64_t t_10 = ((int64_t)2 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 16944988350, t_10, l_3);
float t_11 = ((float *)d_3)[t_10];
int64_t t_12 = f__bits_gas_gpu(t_11);
if (__builtin_expect((uint32_t)t_12 != t_12, 0)) tn_panic(17, 16944988350, t_12, 5);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_2, 0)) tn_panic(1, 16944988350, t_9, l_2);
((uint32_t *)d_2)[t_9] = t_12;
}

}

f__place_gas_gpu(v8, 4, v7);
int64_t t_13 = (int64_t)9;
int64_t t_14 = ((int64_t)v4);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 16944988352, t_14, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v8->len, 0)) tn_panic(1, 16944988352, t_13, v8->len);
((uint32_t *)v8->p)[t_13] = t_14;
int64_t t_15 = (int64_t)10;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16944988353, v6, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v8->len, 0)) tn_panic(1, 16944988353, t_15, v8->len);
((uint32_t *)v8->p)[t_15] = v6;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988354, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 16944988354, t_17, 4);
v10 = ((int32_t)t_17);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_18), 0)) tn_panic(217, 16944988355, 0, 0);
v11 = (t_18 % 3);
int64_t l_19 = v1->len; void *d_19 = (void *)v1->p;
int64_t l_20 = v8->len; void *d_20 = (void *)v8->p;
int64_t l_21 = v2->len; void *d_21 = (void *)v2->p;
{
for (v12 = 0; v12 < 3; v12++) {
int64_t t_22 = (int64_t)9;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_19, 0)) tn_panic(1, 16944988357, t_22, l_19);
int64_t t_23 = ((uint32_t *)d_19)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 16944988357, t_23, 4);
uint8_t t_24 = f_begin_compute(v0, ((int32_t)t_23));
if ((!t_24)) {
static const struct { int32_t len; char d[37]; } s_25 = { 36, { 80,97,114,116,105,99,108,101,32,100,101,112,111,115,105,116,105,111,110,32,101,110,99,111,100,101,114,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_25);
}
f_mark_gas_gpu(v0, v2);
int64_t t_26 = (int64_t)8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_20, 0)) tn_panic(1, 16944988359, t_26, l_20);
((uint32_t *)d_20)[t_26] = ((int64_t)v12);
f_compute_buffer(v0, 0, v5);
int64_t t_27 = ((int64_t)0 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_19, 0)) tn_panic(1, 16944988361, t_27, l_19);
int64_t t_28 = ((uint32_t *)d_19)[t_27];
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 16944988361, t_28, 4);
f_compute_buffer(v0, 1, ((int32_t)t_28));
int64_t t_29 = ((int64_t)0 + (int64_t)v11);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_19, 0)) tn_panic(1, 16944988362, t_29, l_19);
int64_t t_30 = ((uint32_t *)d_19)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16944988362, t_30, 4);
f_compute_buffer(v0, 2, ((int32_t)t_30));
int64_t t_31 = (int64_t)5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_19, 0)) tn_panic(1, 16944988363, t_31, l_19);
int64_t t_32 = ((uint32_t *)d_19)[t_31];
if (__builtin_expect((int32_t)t_32 != t_32, 0)) tn_panic(17, 16944988363, t_32, 4);
f_compute_buffer(v0, 3, ((int32_t)t_32));
int64_t t_33 = (int64_t)7;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_19, 0)) tn_panic(1, 16944988364, t_33, l_19);
int64_t t_34 = ((uint32_t *)d_19)[t_33];
if (__builtin_expect((int32_t)t_34 != t_34, 0)) tn_panic(17, 16944988364, t_34, 4);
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
uint8_t t_37 = f_dispatch_gpu(v0, t_35, INT64_C(1));
v13 = t_37;
f_end_compute(v0);
if ((!v13)) {
static const struct { int32_t len; char d[38]; } s_38 = { 37, { 80,97,114,116,105,99,108,101,32,100,101,112,111,115,105,116,105,111,110,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,0 } };
return ((tn_str *)&s_38);
}
int64_t t_39 = (int64_t)2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_21, 0)) tn_panic(1, 16944988369, t_39, l_21);
int64_t t_40 = ((int64_t *)d_21)[t_39];
((int64_t *)d_21)[t_39] = (t_40 + INT64_C(1));
}

}

int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16944988371, t_41, v2->len);
((int64_t *)v2->p)[t_41] = ((int64_t)v11);
static const struct { int32_t len; char d[1]; } s_42 = { 0, { 0 } };
return ((tn_str *)&s_42);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_gas_gpu_bytes(int64_t fl_a0) {
	{
		tn_lib_ok(); // a short call
		int64_t x = f_gas_gpu_bytes((int64_t)(fl_a0));
		return (int64_t)(x);
	}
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
