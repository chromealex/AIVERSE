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
typedef struct S_fx_cues__Held S_fx_cues__Held;
typedef struct S_fx_cues_Cues S_fx_cues_Cues;
struct S_fx_cues__Held { int64_t f0; int64_t f1; int64_t f2; int32_t f3; int32_t f4; float f5; int32_t f6; int32_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_cues__Held) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f4) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f6) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f7) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues__Held, f8) == 44, "layout");
_Static_assert(sizeof(struct S_fx_cues__Held) == 48, "layout");
struct S_fx_cues_Cues { tn_arr * f0; void * f1; tn_arr * f2; tn_map * f3; tn_arr * f4; tn_arr * f5; tn_arr * f7; tn_arr * f8; tn_map * f9; tn_arr * f11; tn_arr * f13; tn_arr * f14; int32_t f6; int32_t f10; int32_t f12; };
_Static_assert((sizeof(struct S_fx_cues_Cues) + 7) / 8 == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f9) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f11) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f13) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f14) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f6) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f10) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_cues_Cues, f12) == 104, "layout");
#else
struct S_fx_cues_Cues { tn_arr * f0; void * f1; tn_arr * f2; tn_map * f3; tn_arr * f4; tn_arr * f5; int32_t f6; tn_arr * f7; tn_arr * f8; tn_map * f9; int32_t f10; tn_arr * f11; int32_t f12; tn_arr * f13; tn_arr * f14; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static void * f_fx_cues_of(void * v0, tn_arr * v1);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_address_gpu(void * v0);
static void * f_pointer_gpu(int64_t v0);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline uint8_t f_sound_particle_program(float v0);
static void f__bring_fx_cues(void * v0, void * v1, int64_t v2);
static void * f__float_at_fx_cues(tn_arr * v0, int64_t v1);
static void * f__long_at_fx_cues(tn_arr * v0, int64_t v1);
static S_fx_cues_Cues * f_cues(void * v0, tn_arr * v1);
static inline int64_t f__ask_fx_cues(S_fx_cues_Cues * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f__finite_fx_cues(tn_arr * v0, int32_t v1);
static inline uint8_t f__is_sound_fx_cues(tn_arr * v0, int64_t v1);
static void f__only_given(tn_arr * v0, int64_t v1);
static void f__take_fx_cues(S_fx_cues_Cues * v0, void * v1, void * v2, int32_t v3, int32_t v4);
static void * f__after_fx_cues(void * v0, int64_t v1);
static inline uint8_t f_tick_fx_cues(S_fx_cues_Cues * v0, int64_t v1, int32_t v2, void * v3, void * v4);
static void f__close_up(S_fx_cues_Cues * v0);
static void f__track_fx_cues(S_fx_cues_Cues * v0, int64_t v1);
static inline int32_t f_flush_fx_cues(S_fx_cues_Cues * v0);
static void f__retire_fx_cues(S_fx_cues_Cues * v0, S_fx_cues__Held v1);
static void f__drop_fx_cues(S_fx_cues_Cues * v0, int32_t v1);
static inline S_fx_cues__Held f__with_fx_cues(S_fx_cues__Held v0, int32_t v1, int32_t v2, uint8_t v3);
static void f__in_order_fx_cues(tn_arr * v0);
static void f_hold_fx_cues(S_fx_cues_Cues * v0, int32_t v1, void * v2, void * v3);
static void f__let_go_fx_cues(S_fx_cues_Cues * v0, int32_t v1);
static void f__go_on_fx_cues(S_fx_cues_Cues * v0, int32_t v1, int32_t v2, int32_t v3, uint8_t v4);
static void f_reset_fx_cues(S_fx_cues_Cues * v0);
static inline int64_t f_operate_fx_cues(S_fx_cues_Cues * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
static inline int64_t f_fx_cues_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
struct c_mesh_reduce_938 { int64_t * p_295; int64_t *o_295; };
static void w_mesh_reduce_844(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_938 *c = c_;
int64_t * p_295 = c->p_295; int64_t *o_295 = c->o_295;
int64_t v1;
for (int64_t i_295 = lo; i_295 < hi; i_295++) {
v1 = p_295[i_295];
o_295[i_295] = (v1 ^ (INT64_C(-9223372036854775807) - INT64_C(1)));
}
}
static void * f_fx_cues_of(void * v0, tn_arr * v1) {
S_fx_cues_Cues * v2;
uint8_t v3;
int64_t v4;
int64_t v5;
void * v6;
void * v7;
S_fx_cues_Cues * t_1 = f_cues(v0, v1);
v2 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_fx_cues_of_lambda;
*(S_fx_cues_Cues * *)((char *)t_2 + 8) = v2;
return t_2;
}
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_pointer_gpu(int64_t v0) { return x_nemi_gpu_pointer(v0); }
static inline int64_t f_yes_gpu(uint8_t v0) {
int64_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = INT64_C(1);
break;
}
default: {
t_1 = INT64_C(0);
break;
}
}
return t_1;
}
static inline uint8_t f_sound_particle_program(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (10000000.0f));
}
static inline void f__bring_fx_cues(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at_fx_cues(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_fx_cues(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static S_fx_cues_Cues * f_cues(void * v0, tn_arr * v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(20, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112283);
v2 = t_1;
int64_t t_2 = (int64_t)15;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112284, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
int64_t t_5 = INT64_C(8192);
int64_t t_6 = t_5 < t_4 ? t_5 : t_4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112284, t_2, v2->len);
((int64_t *)v2->p)[t_2] = t_6;
int64_t t_7 = (int64_t)16;
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112285, t_8, v1->len);
int64_t t_9 = ((int64_t *)v1->p)[t_8];
int64_t t_10 = INT64_C(1024);
int64_t t_11 = t_10 < t_9 ? t_10 : t_9;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112285, t_7, v2->len);
((int64_t *)v2->p)[t_7] = t_11;
int64_t t_12 = (int64_t)17;
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112286, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
int64_t t_15 = INT64_C(1024);
int64_t t_16 = t_15 < t_14 ? t_15 : t_14;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112286, t_12, v2->len);
((int64_t *)v2->p)[t_12] = t_16;
int64_t t_17 = (int64_t)18;
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112287, t_18, v1->len);
int64_t t_19 = ((int64_t *)v1->p)[t_18];
int64_t t_20 = INT64_C(4096);
int64_t t_21 = t_20 < t_19 ? t_20 : t_19;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112287, t_17, v2->len);
((int64_t *)v2->p)[t_17] = t_21;
int64_t t_22 = (int64_t)19;
int64_t t_23 = (int64_t)4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112289, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
int64_t t_25 = INT64_C(1);
int64_t t_26 = t_25 > t_24 ? t_25 : t_24;
int64_t t_27 = INT64_C(16384);
int64_t t_28 = t_27 < t_26 ? t_27 : t_26;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16559112289, t_22, v2->len);
((int64_t *)v2->p)[t_22] = t_28;
tn_arr * t_29 = tn_del_arr_new(0, 0, 4, 5163, 16559112291);
tn_map * t_30 = tn_map_new(0);
tn_arr * t_31 = tn_del_arr_new(0, 0, 4, 5166, 16559112291);
tn_arr * t_32 = tn_del_arr_new(0, 0, 4, 5163, 16559112291);
tn_arr * t_33 = tn_arr_new(0, sizeof(S_fx_cues__Held), 16559112291);
tn_arr * t_34 = tn_del_arr_new(0, 0, 4, 5166, 16559112291);
tn_map * t_35 = tn_map_new(0);
tn_arr * t_36 = tn_del_arr_new(0, 0, 8, 5167, 16559112291);
tn_arr * t_37 = tn_del_arr_fill(19, &(float){ (0.0f) }, 4, 5166, 16559112291);
tn_arr * t_38 = tn_del_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 5167, 16559112291);
S_fx_cues_Cues * t_39 = tn_alloc(sizeof(S_fx_cues_Cues));
t_39->f0 = v2;
t_39->f1 = v0;
t_39->f2 = t_29;
t_39->f3 = t_30;
t_39->f4 = t_31;
t_39->f5 = t_32;
t_39->f6 = 0;
t_39->f7 = t_33;
t_39->f8 = t_34;
t_39->f9 = t_35;
t_39->f10 = 0;
t_39->f11 = t_36;
t_39->f12 = 0;
t_39->f13 = t_37;
t_39->f14 = t_38;
return t_39;
}
static inline int64_t f__ask_fx_cues(S_fx_cues_Cues * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f1;
tn_arr * t_2 = v0->f13;
void * t_3 = f__float_at_fx_cues(t_2, INT64_C(0));
int64_t t_4 = f_data_at(t_1, v1, v2, v3, t_3, (INT64_C(4) * INT64_C(19)));
return t_4;
}
static inline uint8_t f__finite_fx_cues(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v1;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_1; v2++) {
float t_3 = ((float *)d_2)[(int64_t)v2];
float t_4 = fabsf(t_3);
if ((!(t_4 <= (3.4028235e38f)))) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_1; v2++) {
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_2, 0)) tn_panic(1, 16559112299, t_5, l_2);
float t_6 = ((float *)d_2)[t_5];
float t_7 = fabsf(t_6);
if ((!(t_7 <= (3.4028235e38f)))) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__is_sound_fx_cues(tn_arr * v0, int64_t v1) {
int32_t v2;
uint8_t t_1 = f__finite_fx_cues(v0, 7);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = (int64_t)6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16559112305, t_3, v0->len);
float t_4 = ((float *)v0->p)[t_3];
t_2 = (t_4 <= (0.0f));
}
uint8_t t_5 = t_2;
if (!t_5) {
int64_t t_6 = (int64_t)6;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16559112305, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
t_5 = (t_7 > (1000.0f));
}
if (t_5) {
return 0;
}
int64_t l_8 = v0->len; void *d_8 = (void *)v0->p;
{
for (v2 = 0; v2 < 8; v2++) {
uint8_t t_9 = (((v1 >> (v2 & 63)) & INT64_C(1)) != INT64_C(0));
if (t_9) {
int64_t t_10 = ((int64_t)11 + (int64_t)v2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_8, 0)) tn_panic(1, 16559112307, t_10, l_8);
float t_11 = ((float *)d_8)[t_10];
uint8_t t_12 = f_sound_particle_program(t_11);
t_9 = (!t_12);
}
if (t_9) {
return 0;
}
}

}

return 1;
}
static void f__only_given(tn_arr * v0, int64_t v1) {
int32_t v2;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
{
for (v2 = 0; v2 < 8; v2++) {
if ((((v1 >> (v2 & 63)) & INT64_C(1)) == INT64_C(0))) {
int64_t t_2 = ((int64_t)11 + (int64_t)v2);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)l_1, 0)) tn_panic(1, 16559112314, t_2, l_1);
((float *)d_1)[t_2] = (0.0f);
}
}

}

}
static void f__take_fx_cues(S_fx_cues_Cues * v0, void * v1, void * v2, int32_t v3, int32_t v4) {
tn_arr * t_1 = v0->f13;
void * t_2 = f__float_at_fx_cues(t_1, INT64_C(0));
f__bring_fx_cues(t_2, v1, (INT64_C(4) * INT64_C(19)));
tn_arr * t_3 = v0->f14;
void * t_4 = f__long_at_fx_cues(t_3, INT64_C(0));
f__bring_fx_cues(t_4, v2, (INT64_C(8) * ((int64_t)((int64_t)v4))));
}
static void * f__after_fx_cues(void * v0, int64_t v1) {
int64_t t_1 = f_address_gpu(v0);
void * t_2 = f_pointer_gpu((t_1 + v1));
return t_2;
}
static inline uint8_t f_tick_fx_cues(S_fx_cues_Cues * v0, int64_t v1, int32_t v2, void * v3, void * v4) {
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v5 = t_1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112328, t_2, v5->len);
int64_t t_3 = ((int64_t *)v5->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112328, t_5, v5->len);
int64_t t_6 = ((int64_t *)v5->p)[t_5];
t_4 = (((uint64_t)v1) <= ((uint64_t)t_6));
}
if (t_4) {
int64_t t_7 = (int64_t)3;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112329, t_7, v5->len);
int64_t t_8 = ((int64_t *)v5->p)[t_7];
((int64_t *)v5->p)[t_7] = (t_8 + INT64_C(1));
return 0;
}
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112332, t_9, v5->len);
((int64_t *)v5->p)[t_9] = INT64_C(1);
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112333, t_10, v5->len);
((int64_t *)v5->p)[t_10] = v1;
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112334, t_11, v5->len);
int64_t t_12 = ((int64_t *)v5->p)[t_11];
((int64_t *)v5->p)[t_11] = (t_12 + INT64_C(1));
f__close_up(v0);
v6 = 0;
int32_t t_13 = v2;
{
for (v7 = 0; v7 < t_13; v7++) {
void * t_14 = f__after_fx_cues(v3, ((INT64_C(4) * INT64_C(19)) * ((int64_t)((int64_t)v7))));
void * t_15 = f__after_fx_cues(v4, ((INT64_C(8) * INT64_C(2)) * ((int64_t)((int64_t)v7))));
f__take_fx_cues(v0, t_14, t_15, v7, 2);
tn_map * t_16 = v0->f3;
tn_arr * t_17 = v0->f14;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16559112339, t_18, t_17->len);
int64_t t_19 = ((int64_t *)t_17->p)[t_18];
int32_t *p_20 = tn_map_find(t_16, (int64_t)t_19, 0);
int32_t t_21 = p_20 ? *p_20 : (-1);
v8 = t_21;
uint8_t t_22 = (v8 < 0);
if (!t_22) {
tn_arr * t_23 = v0->f13;
tn_arr * t_24 = v0->f14;
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16559112340, t_25, t_24->len);
int64_t t_26 = ((int64_t *)t_24->p)[t_25];
uint8_t t_27 = f__is_sound_fx_cues(t_23, t_26);
t_22 = (!t_27);
}
uint8_t t_28 = t_22;
if (!t_28) {
tn_arr * t_29 = v0->f13;
uint8_t t_30 = f__finite_fx_cues(t_29, 11);
t_28 = (!t_30);
}
if (t_28) {
int64_t t_31 = (int64_t)7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112341, t_31, v5->len);
int64_t t_32 = ((int64_t *)v5->p)[t_31];
((int64_t *)v5->p)[t_31] = (t_32 + INT64_C(1));
continue;
}
int64_t t_33 = (int64_t)16;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112344, t_33, v5->len);
int64_t t_34 = ((int64_t *)v5->p)[t_33];
uint8_t t_35 = (((int64_t)v6) >= t_34);
if (!t_35) {
tn_arr * t_36 = v0->f5;
int32_t t_37 = t_36->len;
int64_t t_38 = (int64_t)15;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112344, t_38, v5->len);
int64_t t_39 = ((int64_t *)v5->p)[t_38];
t_35 = (((int64_t)t_37) >= t_39);
}
if (t_35) {
int64_t t_40 = (int64_t)6;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112345, t_40, v5->len);
int64_t t_41 = ((int64_t *)v5->p)[t_40];
((int64_t *)v5->p)[t_40] = (t_41 + INT64_C(1));
continue;
}
tn_arr * t_42 = v0->f13;
tn_arr * t_43 = v0->f14;
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16559112348, t_44, t_43->len);
int64_t t_45 = ((int64_t *)t_43->p)[t_44];
f__only_given(t_42, t_45);
tn_arr * t_46 = v0->f5;
tn_arr * t_47 = v0->f2;
int64_t t_48 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16559112349, t_48, t_47->len);
int32_t t_49 = ((int32_t *)t_47->p)[t_48];
tn_del_alive(t_46, 0, 16559112349);
if (__builtin_expect(t_46->len == t_46->cap, 0)) tn_grow_in(t_46, 4, ks);
((int32_t *)t_46->p)[t_46->len++] = t_49;
{
for (v9 = 0; v9 < 19; v9++) {
tn_arr * t_50 = v0->f4;
tn_arr * t_51 = v0->f13;
int64_t t_52 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16559112350, t_52, t_51->len);
float t_53 = ((float *)t_51->p)[t_52];
tn_del_alive(t_50, 0, 16559112350);
if (__builtin_expect(t_50->len == t_50->cap, 0)) tn_grow_in(t_50, 4, ks);
((float *)t_50->p)[t_50->len++] = t_53;
}

}

int32_t t_54; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_54), 0)) tn_panic(217, 16559112351, 0, 0);
v6 = t_54;
int64_t t_55 = (int64_t)4;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112352, t_55, v5->len);
int64_t t_56 = ((int64_t *)v5->p)[t_55];
((int64_t *)v5->p)[t_55] = (t_56 + INT64_C(1));
}

}

int64_t t_57 = (int64_t)12;
tn_arr * t_58 = v0->f5;
int32_t t_59 = t_58->len;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v5->len, 0)) tn_panic(1, 16559112354, t_57, v5->len);
((int64_t *)v5->p)[t_57] = ((int64_t)t_59);
return 1;
}
static void f__close_up(S_fx_cues_Cues * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f6;
if ((t_1 == 0)) {
return;
}
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
int32_t t_4 = v0->f6;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 16559112361, 0, 0);
v1 = t_5;
int32_t t_6 = v1;
tn_arr *r_7 = v0->f5; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_6; v2++) {
int64_t t_8 = (int64_t)v2;
tn_arr * t_9 = v0->f5;
int32_t t_10 = v0->f6;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v2, &t_11), 0)) tn_panic(217, 16559112362, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16559112362, t_12, t_9->len);
int32_t t_13 = ((int32_t *)t_9->p)[t_12];
((int32_t *)d_7)[t_8] = t_13;
}
} else {
for (v2 = 0; v2 < t_6; v2++) {
tn_arr * t_14 = v0->f5;
int64_t t_15 = (int64_t)v2;
tn_arr * t_16 = v0->f5;
int32_t t_17 = v0->f6;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v2, &t_18), 0)) tn_panic(217, 16559112362, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16559112362, t_19, t_16->len);
int32_t t_20 = ((int32_t *)t_16->p)[t_19];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16559112362, t_15, t_14->len);
((int32_t *)t_14->p)[t_15] = t_20;
}

}

int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v1, 19, &t_21), 0)) tn_panic(217, 16559112363, 0, 0);
int32_t t_22 = t_21;
tn_arr *r_23 = v0->f4; int64_t l_23 = r_23 ? r_23->len : 0; void *d_23 = r_23 ? r_23->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_22, l_23), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_22; v3++) {
int64_t t_24 = (int64_t)v3;
tn_arr * t_25 = v0->f4;
int32_t t_26 = v0->f6;
int32_t t_27; if (__builtin_expect(__builtin_mul_overflow(t_26, 19, &t_27), 0)) tn_panic(217, 16559112363, 0, 0);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(t_27, v3, &t_28), 0)) tn_panic(217, 16559112363, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16559112363, t_29, t_25->len);
float t_30 = ((float *)t_25->p)[t_29];
((float *)d_23)[t_24] = t_30;
}
} else {
for (v3 = 0; v3 < t_22; v3++) {
tn_arr * t_31 = v0->f4;
int64_t t_32 = (int64_t)v3;
tn_arr * t_33 = v0->f4;
int32_t t_34 = v0->f6;
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(t_34, 19, &t_35), 0)) tn_panic(217, 16559112363, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, v3, &t_36), 0)) tn_panic(217, 16559112363, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16559112363, t_37, t_33->len);
float t_38 = ((float *)t_33->p)[t_37];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16559112363, t_32, t_31->len);
((float *)t_31->p)[t_32] = t_38;
}

}

for (;;) {
tn_arr * t_39 = v0->f5;
int32_t t_40 = t_39->len;
if (!(t_40 > v1)) break;
tn_arr * t_41 = v0->f5;
if (__builtin_expect(t_41->len == 0, 0)) tn_panic(4, 16559112364, 0, 0);
int32_t t_42 = ((int32_t *)t_41->p)[--t_41->len];
}


for (;;) {
tn_arr * t_43 = v0->f4;
int32_t t_44 = t_43->len;
int32_t t_45; if (__builtin_expect(__builtin_mul_overflow(v1, 19, &t_45), 0)) tn_panic(217, 16559112365, 0, 0);
if (!(t_44 > t_45)) break;
tn_arr * t_46 = v0->f4;
if (__builtin_expect(t_46->len == 0, 0)) tn_panic(4, 16559112365, 0, 0);
float t_47 = ((float *)t_46->p)[--t_46->len];
}


v0->f6 = 0;
}
static void f__track_fx_cues(S_fx_cues_Cues * v0, int64_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)19;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112370, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16559112370, t_3, 4);
v2 = ((int32_t)t_3);
tn_arr * t_4 = v0->f11;
int32_t t_5 = t_4->len;
if ((t_5 >= v2)) {
tn_arr * t_6 = v0->f11;
int32_t t_7 = v0->f12;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16559112373, t_8, t_6->len);
int64_t t_9 = ((int64_t *)t_6->p)[t_8];
int64_t t_10 = f__ask_fx_cues(v0, 4, t_9, INT64_C(0));
tn_arr * t_11 = v0->f11;
int32_t t_12 = v0->f12;
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16559112374, t_13, t_11->len);
((int64_t *)t_11->p)[t_13] = v1;
int32_t t_14 = v0->f12;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, 1, &t_15), 0)) tn_panic(217, 16559112375, 0, 0);
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 16559112375, 0, 0);
v0->f12 = (t_15 % v2);
tn_arr * t_16 = v0->f0;
int64_t t_17 = (int64_t)9;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16559112376, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
((int64_t *)t_16->p)[t_17] = (t_18 + INT64_C(1));
} else {
tn_arr * t_19 = v0->f11;
tn_del_alive(t_19, 0, 16559112377);
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow_in(t_19, 8, ks);
((int64_t *)t_19->p)[t_19->len++] = v1;
}
tn_arr * t_20 = v0->f0;
int64_t t_21 = (int64_t)14;
tn_arr * t_22 = v0->f11;
int32_t t_23 = t_22->len;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16559112378, t_21, t_20->len);
((int64_t *)t_20->p)[t_21] = ((int64_t)t_23);
}
static inline int32_t f_flush_fx_cues(S_fx_cues_Cues * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int64_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v1 = t_1;
tn_arr * t_2 = v0->f5;
int32_t t_3 = t_2->len;
int32_t t_4 = v0->f6;
int32_t t_5; if (__builtin_expect(__builtin_sub_overflow(t_3, t_4, &t_5), 0)) tn_panic(217, 16559112384, 0, 0);
v2 = t_5;
int64_t t_6 = f__ask_fx_cues(v0, 0, INT64_C(0), INT64_C(0));
if ((t_6 == INT64_C(0))) {
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112386, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
((int64_t *)v1->p)[t_7] = (t_8 + ((int64_t)v2));
tn_arr * t_9 = v0->f5;
int32_t t_10 = t_9->len;
v0->f6 = t_10;
f__close_up(v0);
int64_t t_11 = (int64_t)12;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112389, t_11, v1->len);
((int64_t *)v1->p)[t_11] = INT64_C(0);
return (-1);
}
v3 = 0;
int64_t t_12 = (int64_t)17;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112393, t_12, v1->len);
int64_t t_13 = ((int64_t *)v1->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16559112393, t_13, 4);
int32_t t_14 = ((int32_t)t_13);
int32_t t_15 = t_14 < v2 ? t_14 : v2;
int32_t t_16 = t_15;
tn_side sv0; tn_side_enter(&sv0);
char *m_17 = tn_mark();
int64_t dr_18 = tn_del_in();
{
for (v4 = 0; v4 < t_16; v4++) { tn_release(m_17); tn_del_round(dr_18);
int32_t t_19 = v0->f6;
v5 = t_19;
int32_t t_20 = v0->f6;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 16559112395, 0, 0);
v0->f6 = t_21;
tn_arr *r_22 = v0->f13; int64_t l_22 = r_22 ? r_22->len : 0; void *d_22 = r_22 ? r_22->p : 0;
int64_t t_23 = v5;
int64_t t_24 = 19;
int64_t t_25 = t_23 * t_24;
int64_t t_26 = INT64_C(0) + t_25;
tn_arr *r_27 = v0->f4; int64_t l_27 = r_27 ? r_27->len : 0; void *d_27 = r_27 ? r_27->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 19, l_22) && t_25 == (int32_t)t_25 && tn_fits_int(t_26, 0, 19) && tn_fits(t_26, 0, 19, l_27), 1), 1, 1.0)) {
for (v6 = 0; v6 < 19; v6++) {
int64_t t_28 = (int64_t)v6;
float t_29 = ((float *)d_27)[(((int64_t)v5 * (int64_t)19) + (int64_t)v6)];
((float *)d_22)[t_28] = t_29;
}
} else {
for (v6 = 0; v6 < 19; v6++) {
tn_arr * t_30 = v0->f13;
int64_t t_31 = (int64_t)v6;
tn_arr * t_32 = v0->f4;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v5, 19, &t_33), 0)) tn_panic(217, 16559112396, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, v6, &t_34), 0)) tn_panic(217, 16559112396, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16559112396, t_35, t_32->len);
float t_36 = ((float *)t_32->p)[t_35];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16559112396, t_31, t_30->len);
((float *)t_30->p)[t_31] = t_36;
}

}

tn_arr * t_37 = v0->f5;
int64_t t_38 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16559112397, t_38, t_37->len);
int32_t t_39 = ((int32_t *)t_37->p)[t_38];
int64_t t_40 = f__ask_fx_cues(v0, 1, ((int64_t)t_39), INT64_C(0));
v7 = t_40;
if ((v7 != INT64_C(0))) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__track_fx_cues(v0, v7);
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_41), 0)) tn_panic(217, 16559112400, 0, 0);
v3 = t_41;
int64_t t_42 = (int64_t)5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112401, t_42, v1->len);
int64_t t_43 = ((int64_t *)v1->p)[t_42];
((int64_t *)v1->p)[t_42] = (t_43 + INT64_C(1));
} else {
int64_t t_44 = (int64_t)8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112402, t_44, v1->len);
int64_t t_45 = ((int64_t *)v1->p)[t_44];
((int64_t *)v1->p)[t_44] = (t_45 + INT64_C(1));
}
}
tn_release(m_17); tn_del_round(dr_18);
}
tn_side_exit(&sv0); tn_del_out(dr_18);
f__close_up(v0);
int64_t t_46 = (int64_t)12;
tn_arr * t_47 = v0->f5;
int32_t t_48 = t_47->len;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 16559112405, t_46, v1->len);
((int64_t *)v1->p)[t_46] = ((int64_t)t_48);
return v3;
}
static void f__retire_fx_cues(S_fx_cues_Cues * v0, S_fx_cues__Held v1) {
int32_t t_1;
uint8_t t_2 = v1.f8;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 4;
break;
}
default: {
t_1 = 3;
break;
}
}
int64_t t_4 = v1.f1;
int64_t t_5 = f__ask_fx_cues(v0, t_1, t_4, INT64_C(0));
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)10;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16559112411, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
((int64_t *)t_6->p)[t_7] = (t_8 + INT64_C(1));
}
static void f__drop_fx_cues(S_fx_cues_Cues * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_map * t_1 = v0->f9;
tn_arr * t_2 = v0->f7;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16559112416, t_3, t_2->len);
int64_t t_4 = ((S_fx_cues__Held *)t_2->p)[t_3].f0;
tn_map_del(t_1, (int64_t)t_4, 0);
tn_arr * t_5 = v0->f7;
int32_t t_6 = t_5->len;
v2 = (t_6 - 1);
if ((v1 != v2)) {
tn_arr * t_7 = v0->f7;
int64_t t_8 = (int64_t)v1;
tn_arr * t_9 = v0->f7;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16559112419, t_10, t_9->len);
S_fx_cues__Held t_11 = ((S_fx_cues__Held *)t_9->p)[t_10];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16559112419, t_8, t_7->len);
((S_fx_cues__Held *)t_7->p)[t_8] = t_11;
int64_t t_12 = 8;
int64_t t_13 = v1;
int64_t t_14 = t_12 * t_13;
int64_t t_15 = INT64_C(0) + t_14;
tn_arr *r_16 = v0->f8; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
int64_t t_17 = 8;
int64_t t_18 = v2;
int64_t t_19 = t_17 * t_18;
int64_t t_20 = INT64_C(0) + t_19;
tn_arr *r_21 = v0->f8; int64_t l_21 = r_21 ? r_21->len : 0; void *d_21 = r_21 ? r_21->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_14 == (int32_t)t_14 && tn_fits_int(t_15, 0, 8) && tn_fits(t_15, 0, 8, l_16) && t_19 == (int32_t)t_19 && tn_fits_int(t_20, 0, 8) && tn_fits(t_20, 0, 8, l_21), 1), 1, 1.0)) {
for (v3 = 0; v3 < 8; v3++) {
int64_t t_22 = (((int64_t)8 * (int64_t)v1) + (int64_t)v3);
float t_23 = ((float *)d_21)[(((int64_t)8 * (int64_t)v2) + (int64_t)v3)];
((float *)d_16)[t_22] = t_23;
}
} else {
for (v3 = 0; v3 < 8; v3++) {
tn_arr * t_24 = v0->f8;
int32_t t_25; if (__builtin_expect(__builtin_mul_overflow(8, v1, &t_25), 0)) tn_panic(217, 16559112420, 0, 0);
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(t_25, v3, &t_26), 0)) tn_panic(217, 16559112420, 0, 0);
int64_t t_27 = (int64_t)t_26;
tn_arr * t_28 = v0->f8;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(8, v2, &t_29), 0)) tn_panic(217, 16559112420, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, v3, &t_30), 0)) tn_panic(217, 16559112420, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16559112420, t_31, t_28->len);
float t_32 = ((float *)t_28->p)[t_31];
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16559112420, t_27, t_24->len);
((float *)t_24->p)[t_27] = t_32;
}

}

tn_map * t_33 = v0->f9;
tn_arr * t_34 = v0->f7;
int64_t t_35 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16559112421, t_35, t_34->len);
int64_t t_36 = ((S_fx_cues__Held *)t_34->p)[t_35].f0;
*(int32_t *)tn_map_put_in(t_33, (int64_t)t_36, 0, ks) = v1;
}
tn_arr * t_37 = v0->f7;
if (__builtin_expect(t_37->len == 0, 0)) tn_panic(4, 16559112423, 0, 0);
S_fx_cues__Held t_38 = ((S_fx_cues__Held *)t_37->p)[--t_37->len];
{
for (v4 = 0; v4 < 8; v4++) {
tn_arr * t_39 = v0->f8;
if (__builtin_expect(t_39->len == 0, 0)) tn_panic(4, 16559112424, 0, 0);
float t_40 = ((float *)t_39->p)[--t_39->len];
}

}

}
static inline S_fx_cues__Held f__with_fx_cues(S_fx_cues__Held v0, int32_t v1, int32_t v2, uint8_t v3) {
int64_t t_1 = v0.f0;
int64_t t_2 = v0.f1;
int64_t t_3 = v0.f2;
int32_t t_4 = v0.f3;
int32_t t_5 = v0.f4;
float t_6 = v0.f5;
S_fx_cues__Held t_7 = (S_fx_cues__Held){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = t_4, .f4 = t_5, .f5 = t_6, .f6 = v1, .f7 = v2, .f8 = v3 };
return t_7;
}
static void f__in_order_fx_cues(tn_arr * v0) {
int64_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr *x_2 = v0;
int64_t n_2 = x_2->len;
int64_t *p_2 = x_2->p;
tn_arr *t_2 = tn_arr_new(n_2, 8, 16559112433);
int64_t *o_2 = t_2->p;
struct c_mesh_reduce_938 c_mesh_reduce_938 = { p_2, o_2 };
if (tn_par(w_mesh_reduce_844, &c_mesh_reduce_938, sizeof c_mesh_reduce_938, n_2, 6, 0)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v1 = p_2[i_2];
o_2[i_2] = (v1 ^ (INT64_C(-9223372036854775807) - INT64_C(1)));
}
}
tn_sort_keys(x_2, 8, t_2, 6);
tn_release(mark); tn_del_out(dr_1);
}
static void f_hold_fx_cues(S_fx_cues_Cues * v0, int32_t v1, void * v2, void * v3) {
tn_arr * v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_map * v10;
int32_t v11;
int32_t v12;
int64_t v13;
int32_t v14;
S_fx_cues__Held v15;
int32_t v16;
int64_t v17;
int32_t v18;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int32_t t_2;
int32_t t_3 = v0->f10;
uint8_t t_4 = (t_3 >= 2147483646);
switch (t_4) {
case INT64_C(1):
{
t_2 = 2;
break;
}
default: {
int32_t t_5 = v0->f10;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 2, &t_6), 0)) tn_panic(217, 16559112439, 0, 0);
t_2 = t_6;
break;
}
}
v0->f10 = t_2;
int32_t t_7 = v0->f10;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16559112440, 0, 0);
v5 = t_8;
int32_t t_9 = v0->f10;
v6 = t_9;
v7 = 0;
int32_t t_10 = v1;
if (__builtin_expect(tn_counts_in(v7, INT64_C(1), 0, t_10), 1)) {
for (v8 = 0; v8 < t_10; v8++) {
void * t_11 = f__after_fx_cues(v2, ((INT64_C(4) * INT64_C(19)) * ((int64_t)((int64_t)v8))));
void * t_12 = f__after_fx_cues(v3, ((INT64_C(8) * INT64_C(5)) * ((int64_t)((int64_t)v8))));
f__take_fx_cues(v0, t_11, t_12, v8, 5);
tn_arr * t_13 = v0->f14;
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16559112445, t_14, t_13->len);
int64_t t_15 = ((int64_t *)t_13->p)[t_14];
uint8_t t_16 = (t_15 < INT64_C(0));
if (!t_16) {
tn_arr * t_17 = v0->f13;
tn_arr * t_18 = v0->f14;
int64_t t_19 = (int64_t)3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16559112445, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
uint8_t t_21 = f__is_sound_fx_cues(t_17, t_20);
t_16 = (!t_21);
}
if (t_16) {
continue;
}
tn_map * t_22 = v0->f9;
tn_arr * t_23 = v0->f14;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16559112446, t_24, t_23->len);
int64_t t_25 = ((int64_t *)t_23->p)[t_24];
int32_t *p_26 = tn_map_find(t_22, (int64_t)t_25, 0);
int32_t t_27 = p_26 ? *p_26 : (-1);
v9 = t_27;
uint8_t t_28 = (v9 < 0);
if (!t_28) {
tn_arr * t_29 = v0->f7;
int64_t t_30 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16559112447, t_30, t_29->len);
int32_t t_31 = ((S_fx_cues__Held *)t_29->p)[t_30].f7;
t_28 = (t_31 == v5);
}
if (t_28) {
continue;
}
tn_arr * t_32 = v0->f7;
int64_t t_33 = (int64_t)v9;
tn_arr * t_34 = v0->f7;
int64_t t_35 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16559112448, t_35, t_34->len);
S_fx_cues__Held t_36 = ((S_fx_cues__Held *)t_34->p)[t_35];
tn_arr * t_37 = v0->f7;
int64_t t_38 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16559112448, t_38, t_37->len);
int32_t t_39 = ((S_fx_cues__Held *)t_37->p)[t_38].f6;
tn_arr * t_40 = v0->f7;
int64_t t_41 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16559112448, t_41, t_40->len);
uint8_t t_42 = ((S_fx_cues__Held *)t_40->p)[t_41].f8;
S_fx_cues__Held t_43 = f__with_fx_cues(t_36, t_39, v5, t_42);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16559112448, t_33, t_32->len);
((S_fx_cues__Held *)t_32->p)[t_33] = t_43;
v7 = (v7 + 1);
}
} else {
for (v8 = 0; v8 < t_10; v8++) {
void * t_44 = f__after_fx_cues(v2, ((INT64_C(4) * INT64_C(19)) * ((int64_t)((int64_t)v8))));
void * t_45 = f__after_fx_cues(v3, ((INT64_C(8) * INT64_C(5)) * ((int64_t)((int64_t)v8))));
f__take_fx_cues(v0, t_44, t_45, v8, 5);
tn_arr * t_46 = v0->f14;
int64_t t_47 = (int64_t)1;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 16559112445, t_47, t_46->len);
int64_t t_48 = ((int64_t *)t_46->p)[t_47];
uint8_t t_49 = (t_48 < INT64_C(0));
if (!t_49) {
tn_arr * t_50 = v0->f13;
tn_arr * t_51 = v0->f14;
int64_t t_52 = (int64_t)3;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16559112445, t_52, t_51->len);
int64_t t_53 = ((int64_t *)t_51->p)[t_52];
uint8_t t_54 = f__is_sound_fx_cues(t_50, t_53);
t_49 = (!t_54);
}
if (t_49) {
continue;
}
tn_map * t_55 = v0->f9;
tn_arr * t_56 = v0->f14;
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16559112446, t_57, t_56->len);
int64_t t_58 = ((int64_t *)t_56->p)[t_57];
int32_t *p_59 = tn_map_find(t_55, (int64_t)t_58, 0);
int32_t t_60 = p_59 ? *p_59 : (-1);
v9 = t_60;
uint8_t t_61 = (v9 < 0);
if (!t_61) {
tn_arr * t_62 = v0->f7;
int64_t t_63 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16559112447, t_63, t_62->len);
int32_t t_64 = ((S_fx_cues__Held *)t_62->p)[t_63].f7;
t_61 = (t_64 == v5);
}
if (t_61) {
continue;
}
tn_arr * t_65 = v0->f7;
int64_t t_66 = (int64_t)v9;
tn_arr * t_67 = v0->f7;
int64_t t_68 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16559112448, t_68, t_67->len);
S_fx_cues__Held t_69 = ((S_fx_cues__Held *)t_67->p)[t_68];
tn_arr * t_70 = v0->f7;
int64_t t_71 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16559112448, t_71, t_70->len);
int32_t t_72 = ((S_fx_cues__Held *)t_70->p)[t_71].f6;
tn_arr * t_73 = v0->f7;
int64_t t_74 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_73->len, 0)) tn_panic(1, 16559112448, t_74, t_73->len);
uint8_t t_75 = ((S_fx_cues__Held *)t_73->p)[t_74].f8;
S_fx_cues__Held t_76 = f__with_fx_cues(t_69, t_72, v5, t_75);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 16559112448, t_66, t_65->len);
((S_fx_cues__Held *)t_65->p)[t_66] = t_76;
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_77), 0)) tn_panic(217, 16559112449, 0, 0);
v7 = t_77;
}

}

tn_arr * t_78 = v0->f7;
int32_t t_79 = t_78->len;
if ((v7 < t_79)) {
tn_ks = ks; tn_ksd = 0;
f__let_go_fx_cues(v0, v5);
}
tn_map * t_80 = tn_map_new(0);
v10 = t_80;
int32_t t_81 = v1;
tn_side sv0; tn_side_enter(&sv0);
char *m_82 = tn_mark();
int64_t dr_83 = tn_del_in();
{
for (v11 = 0; v11 < t_81; v11++) { tn_release(m_82); tn_del_round(dr_83);
void * t_84 = f__after_fx_cues(v2, ((INT64_C(4) * INT64_C(19)) * ((int64_t)((int64_t)v11))));
void * t_85 = f__after_fx_cues(v3, ((INT64_C(8) * INT64_C(5)) * ((int64_t)((int64_t)v11))));
f__take_fx_cues(v0, t_84, t_85, v11, 5);
tn_arr * t_86 = v0->f14;
int64_t t_87 = (int64_t)1;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_86->len, 0)) tn_panic(1, 16559112455, t_87, t_86->len);
int64_t t_88 = ((int64_t *)t_86->p)[t_87];
if (__builtin_expect((int32_t)t_88 != t_88, 0)) tn_panic(17, 16559112455, t_88, 4);
v12 = ((int32_t)t_88);
uint8_t t_89 = (v12 == (-1));
if (!t_89) {
tn_arr * t_90 = v0->f13;
tn_arr * t_91 = v0->f14;
int64_t t_92 = (int64_t)3;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_91->len, 0)) tn_panic(1, 16559112456, t_92, t_91->len);
int64_t t_93 = ((int64_t *)t_91->p)[t_92];
uint8_t t_94 = f__is_sound_fx_cues(t_90, t_93);
t_89 = (!t_94);
}
if (t_89) {
continue;
}
if ((v12 < 0)) {
int64_t t_95 = (int64_t)7;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112458, t_95, v4->len);
int64_t t_96 = ((int64_t *)v4->p)[t_95];
((int64_t *)v4->p)[t_95] = (t_96 + INT64_C(1));
continue;
}
tn_arr * t_97 = v0->f14;
int64_t t_98 = (int64_t)0;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 16559112461, t_98, t_97->len);
int64_t t_99 = ((int64_t *)t_97->p)[t_98];
v13 = t_99;
tn_map * t_100 = v0->f9;
int32_t *p_101 = tn_map_find(t_100, (int64_t)v13, 0);
int32_t t_102 = p_101 ? *p_101 : (-1);
v14 = t_102;
uint8_t t_103;
uint8_t t_104 = (v14 >= 0);
switch (t_104) {
case INT64_C(1):
{
tn_arr * t_105 = v0->f7;
int64_t t_106 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)t_105->len, 0)) tn_panic(1, 16559112463, t_106, t_105->len);
int32_t t_107 = ((S_fx_cues__Held *)t_105->p)[t_106].f7;
t_103 = (t_107 == v6);
break;
}
default: {
uint8_t t_108 = tn_map_find(v10, (int64_t)v13, 0) != 0;
t_103 = t_108;
break;
}
}
if (t_103) {
continue;
}
if ((v14 >= 0)) {
tn_arr * t_109 = v0->f7;
int64_t t_110 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)t_109->len, 0)) tn_panic(1, 16559112465, t_110, t_109->len);
S_fx_cues__Held t_111 = ((S_fx_cues__Held *)t_109->p)[t_110];
v15 = t_111;
int32_t t_112 = v15.f3;
uint8_t t_113 = (t_112 != v12);
if (!t_113) {
int32_t t_114 = v15.f4;
tn_arr * t_115 = v0->f2;
int64_t t_116 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)t_115->len, 0)) tn_panic(1, 16559112466, t_116, t_115->len);
int32_t t_117 = ((int32_t *)t_115->p)[t_116];
t_113 = (t_114 != t_117);
}
uint8_t t_118 = t_113;
if (!t_118) {
int64_t t_119 = v15.f2;
tn_arr * t_120 = v0->f14;
int64_t t_121 = (int64_t)2;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)t_120->len, 0)) tn_panic(1, 16559112466, t_121, t_120->len);
int64_t t_122 = ((int64_t *)t_120->p)[t_121];
t_118 = (t_119 != t_122);
}
uint8_t t_123 = t_118;
if (!t_123) {
float t_124 = v15.f5;
tn_arr * t_125 = v0->f13;
int64_t t_126 = (int64_t)6;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)t_125->len, 0)) tn_panic(1, 16559112466, t_126, t_125->len);
float t_127 = ((float *)t_125->p)[t_126];
t_123 = (t_124 != t_127);
}
if (t_123) {
f__retire_fx_cues(v0, v15);
} else {
int64_t t_128 = v15.f1;
int64_t t_129 = f__ask_fx_cues(v0, 5, t_128, INT64_C(0));
if ((t_129 != INT64_C(0))) {
tn_arr * t_130 = v0->f14;
int64_t t_131 = (int64_t)3;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)t_130->len, 0)) tn_panic(1, 16559112469, t_131, t_130->len);
int64_t t_132 = ((int64_t *)t_130->p)[t_131];
if (__builtin_expect((int32_t)t_132 != t_132, 0)) tn_panic(17, 16559112469, t_132, 4);
tn_arr * t_133 = v0->f14;
int64_t t_134 = (int64_t)4;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)t_133->len, 0)) tn_panic(1, 16559112469, t_134, t_133->len);
int64_t t_135 = ((int64_t *)t_133->p)[t_134];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__go_on_fx_cues(v0, v14, ((int32_t)t_132), v6, (t_135 != INT64_C(0)));
continue;
} else {
int64_t t_136 = v15.f1;
int64_t t_137 = f__ask_fx_cues(v0, 4, t_136, INT64_C(0));
}
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__drop_fx_cues(v0, v14);
int64_t t_138 = (int64_t)11;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112476, t_138, v4->len);
int64_t t_139 = ((int64_t *)v4->p)[t_138];
((int64_t *)v4->p)[t_138] = (t_139 + INT64_C(1));
}
tn_arr * t_140 = v0->f7;
int32_t t_141 = t_140->len;
int64_t t_142 = (int64_t)18;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112478, t_142, v4->len);
int64_t t_143 = ((int64_t *)v4->p)[t_142];
if ((((int64_t)t_141) >= t_143)) {
int64_t t_144 = (int64_t)6;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112479, t_144, v4->len);
int64_t t_145 = ((int64_t *)v4->p)[t_144];
((int64_t *)v4->p)[t_144] = (t_145 + INT64_C(1));
*(uint8_t *)tn_map_put_in(v10, (int64_t)v13, 0, &sv0) = 1;
continue;
}
tn_arr * t_146 = v0->f13;
tn_arr * t_147 = v0->f14;
int64_t t_148 = (int64_t)3;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)t_147->len, 0)) tn_panic(1, 16559112483, t_148, t_147->len);
int64_t t_149 = ((int64_t *)t_147->p)[t_148];
f__only_given(t_146, t_149);
tn_arr *r_150 = v0->f13; int64_t l_150 = r_150 ? r_150->len : 0; void *d_150 = r_150 ? r_150->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 7, 11, l_150), 1), 1, 1.0)) {
for (v16 = 7; v16 < 11; v16++) {
int64_t t_151 = (int64_t)v16;
((float *)d_150)[t_151] = (1.0f);
}
} else {
for (v16 = 7; v16 < 11; v16++) {
tn_arr * t_152 = v0->f13;
int64_t t_153 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)t_152->len, 0)) tn_panic(1, 16559112484, t_153, t_152->len);
((float *)t_152->p)[t_153] = (1.0f);
}

}

tn_arr * t_154 = v0->f2;
int64_t t_155 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)t_154->len, 0)) tn_panic(1, 16559112485, t_155, t_154->len);
int32_t t_156 = ((int32_t *)t_154->p)[t_155];
int64_t t_157 = f__ask_fx_cues(v0, 1, ((int64_t)t_156), INT64_C(0));
v17 = t_157;
if ((v17 == INT64_C(0))) {
int64_t t_158 = (int64_t)8;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112487, t_158, v4->len);
int64_t t_159 = ((int64_t *)v4->p)[t_158];
((int64_t *)v4->p)[t_158] = (t_159 + INT64_C(1));
*(uint8_t *)tn_map_put_in(v10, (int64_t)v13, 0, &sv0) = 1;
continue;
}
tn_map * t_160 = v0->f9;
tn_arr * t_161 = v0->f7;
int32_t t_162 = t_161->len;
*(int32_t *)tn_map_put_in(t_160, (int64_t)v13, 0, (ks ? ks : &sv0)) = t_162;
tn_arr * t_163 = v0->f7;
tn_arr * t_164 = v0->f14;
int64_t t_165 = (int64_t)2;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)t_164->len, 0)) tn_panic(1, 16559112492, t_165, t_164->len);
int64_t t_166 = ((int64_t *)t_164->p)[t_165];
tn_arr * t_167 = v0->f2;
int64_t t_168 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)t_167->len, 0)) tn_panic(1, 16559112492, t_168, t_167->len);
int32_t t_169 = ((int32_t *)t_167->p)[t_168];
tn_arr * t_170 = v0->f13;
int64_t t_171 = (int64_t)6;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)t_170->len, 0)) tn_panic(1, 16559112492, t_171, t_170->len);
float t_172 = ((float *)t_170->p)[t_171];
tn_arr * t_173 = v0->f14;
int64_t t_174 = (int64_t)3;
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)t_173->len, 0)) tn_panic(1, 16559112492, t_174, t_173->len);
int64_t t_175 = ((int64_t *)t_173->p)[t_174];
if (__builtin_expect((int32_t)t_175 != t_175, 0)) tn_panic(17, 16559112492, t_175, 4);
tn_arr * t_176 = v0->f14;
int64_t t_177 = (int64_t)4;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)t_176->len, 0)) tn_panic(1, 16559112492, t_177, t_176->len);
int64_t t_178 = ((int64_t *)t_176->p)[t_177];
S_fx_cues__Held t_179 = (S_fx_cues__Held){ .f0 = v13, .f1 = v17, .f2 = t_166, .f3 = v12, .f4 = t_169, .f5 = t_172, .f6 = ((int32_t)t_175), .f7 = v6, .f8 = (t_178 != INT64_C(0)) };
if (__builtin_expect(t_163->len == t_163->cap, 0)) tn_grow_in(t_163, sizeof(S_fx_cues__Held), (ks ? ks : &sv0));
((S_fx_cues__Held *)t_163->p)[t_163->len++] = t_179;
{
for (v18 = 0; v18 < 8; v18++) {
tn_arr * t_180 = v0->f8;
tn_arr * t_181 = v0->f13;
int64_t t_182 = ((int64_t)11 + (int64_t)v18);
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)t_181->len, 0)) tn_panic(1, 16559112493, t_182, t_181->len);
float t_183 = ((float *)t_181->p)[t_182];
tn_del_alive(t_180, 0, 16559112493);
if (__builtin_expect(t_180->len == t_180->cap, 0)) tn_grow_in(t_180, 4, (ks ? ks : &sv0));
((float *)t_180->p)[t_180->len++] = t_183;
}

}

}
tn_release(m_82); tn_del_round(dr_83);
}
tn_side_exit(&sv0); tn_del_out(dr_83);
int64_t t_184 = (int64_t)13;
tn_arr * t_185 = v0->f7;
int32_t t_186 = t_185->len;
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)v4->len, 0)) tn_panic(1, 16559112495, t_184, v4->len);
((int64_t *)v4->p)[t_184] = ((int64_t)t_186);
}
static void f__let_go_fx_cues(S_fx_cues_Cues * v0, int32_t v1) {
tn_arr * v2;
S_fx_cues__Held v3;
int64_t v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 8, 5167, 16559112499);
v2 = t_1;
tn_arr * t_2 = v0->f7;
tn_arr * t_3 = t_2;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) {
v3 = ((S_fx_cues__Held *)t_3->p)[it_3];
int32_t t_4 = v3.f7;
if ((t_4 != v1)) {
int64_t t_5 = v3.f0;
tn_del_alive(v2, 0, 16559112501);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = t_5;
}
}


f__in_order_fx_cues(v2);
tn_arr * t_6 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) { tn_release(m_7); tn_del_round(dr_8);
v4 = ((int64_t *)t_6->p)[it_6];
tn_map * t_9 = v0->f9;
int32_t t_10 = *(int32_t *)tn_map_at(t_9, (int64_t)v4, 0, 16559112505);
v5 = t_10;
tn_arr * t_11 = v0->f7;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16559112506, t_12, t_11->len);
S_fx_cues__Held t_13 = ((S_fx_cues__Held *)t_11->p)[t_12];
f__retire_fx_cues(v0, t_13);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__drop_fx_cues(v0, v5);
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
}
static void f__go_on_fx_cues(S_fx_cues_Cues * v0, int32_t v1, int32_t v2, int32_t v3, uint8_t v4) {
S_fx_cues__Held v5;
uint8_t v6;
int32_t v7;
int32_t v8;
float v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f7;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16559112513, t_2, t_1->len);
S_fx_cues__Held t_3 = ((S_fx_cues__Held *)t_1->p)[t_2];
v5 = t_3;
int32_t t_4 = v5.f6;
v6 = (v2 != t_4);
int64_t t_5 = 8;
int64_t t_6 = v1;
int64_t t_7 = t_5 * t_6;
int64_t t_8 = INT64_C(0) + t_7;
tn_arr *r_9 = v0->f8; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_7 == (int32_t)t_7 && tn_fits_int(t_8, 0, 8) && tn_fits(t_8, 0, 8, l_9), 1), 1, 1.0)) {
for (v7 = 0; v7 < 8; v7++) {
uint8_t t_10 = (((v2 >> (v7 & 31)) & 1) != 0);
if (t_10) {
float t_11 = ((float *)d_9)[(((int64_t)8 * (int64_t)v1) + (int64_t)v7)];
tn_arr * t_12 = v0->f13;
int64_t t_13 = ((int64_t)11 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16559112516, t_13, t_12->len);
float t_14 = ((float *)t_12->p)[t_13];
t_10 = (t_11 != t_14);
}
if (t_10) {
v6 = 1;
}
}
} else {
for (v7 = 0; v7 < 8; v7++) {
uint8_t t_15 = (((v2 >> (v7 & 31)) & 1) != 0);
if (t_15) {
tn_arr * t_16 = v0->f8;
int32_t t_17; if (__builtin_expect(__builtin_mul_overflow(8, v1, &t_17), 0)) tn_panic(217, 16559112516, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v7, &t_18), 0)) tn_panic(217, 16559112516, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16559112516, t_19, t_16->len);
float t_20 = ((float *)t_16->p)[t_19];
tn_arr * t_21 = v0->f13;
int64_t t_22 = ((int64_t)11 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16559112516, t_22, t_21->len);
float t_23 = ((float *)t_21->p)[t_22];
t_15 = (t_20 != t_23);
}
if (t_15) {
v6 = 1;
}
}

}

if (v6) {
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
int64_t t_26 = 8;
int64_t t_27 = v1;
int64_t t_28 = t_26 * t_27;
int64_t t_29 = INT64_C(0) + t_28;
int64_t t_30 = 11;
int64_t t_31 = INT64_C(0) + t_30;
{
for (v8 = 0; v8 < 8; v8++) { tn_release(m_24); tn_del_round(dr_25);
float t_32;
uint8_t t_33 = (((v2 >> (v8 & 31)) & 1) != 0);
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v0->f13;
int64_t t_35 = ((int64_t)11 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16559112520, t_35, t_34->len);
float t_36 = ((float *)t_34->p)[t_35];
t_32 = t_36;
break;
}
default: {
t_32 = (0.0f);
break;
}
}
v9 = t_32;
int32_t t_37 = v5.f6;
if (((((v2 | t_37) >> (v8 & 31)) & 1) != 0)) {
void * t_38 = v0->f1;
int64_t t_39 = v5.f1;
tn_arr * t_40 = tn_del_arr_new(0, 1, 4, 5166, 16559112521);
((float *)t_40->p)[0] = v9;
void * t_41 = f__float_at_fx_cues(t_40, INT64_C(0));
int64_t t_42 = f_data_at(t_38, 6, t_39, ((int64_t)v8), t_41, INT64_C(4));
}
tn_arr * t_43 = v0->f8;
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(8, v1, &t_44), 0)) tn_panic(217, 16559112522, 0, 0);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(t_44, v8, &t_45), 0)) tn_panic(217, 16559112522, 0, 0);
int64_t t_46 = (int64_t)t_45;
tn_arr * t_47 = v0->f13;
int64_t t_48 = ((int64_t)11 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16559112522, t_48, t_47->len);
float t_49 = ((float *)t_47->p)[t_48];
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16559112522, t_46, t_43->len);
((float *)t_43->p)[t_46] = t_49;
}
tn_release(m_24); tn_del_round(dr_25);
}
 tn_del_out(dr_25);
}
tn_arr * t_50 = v0->f7;
int64_t t_51 = (int64_t)v1;
S_fx_cues__Held t_52 = f__with_fx_cues(v5, v2, v3, v4);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16559112525, t_51, t_50->len);
((S_fx_cues__Held *)t_50->p)[t_51] = t_52;
int64_t t_53 = v5.f1;
int64_t t_54 = f__ask_fx_cues(v0, 2, t_53, INT64_C(0));
}
static void f_reset_fx_cues(S_fx_cues_Cues * v0) {
tn_arr * v1;
S_fx_cues__Held v2;
int64_t v3;
int32_t v4;
int64_t v5;
int32_t v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5167, 16559112531);
v1 = t_2;
tn_arr * t_3 = v0->f7;
tn_arr * t_4 = t_3;
for (int64_t it_4 = 0; it_4 < t_4->len; it_4++) {
v2 = ((S_fx_cues__Held *)t_4->p)[it_4];
int64_t t_5 = v2.f0;
tn_del_alive(v1, 0, 16559112532);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 8);
((int64_t *)v1->p)[v1->len++] = t_5;
}


f__in_order_fx_cues(v1);
tn_arr * t_6 = v1;
int32_t t_7 = t_6->len;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v3 = ((int64_t *)t_6->p)[it_6];
tn_arr * t_8 = v0->f7;
tn_map * t_9 = v0->f9;
int32_t t_10 = *(int32_t *)tn_map_at(t_9, (int64_t)v3, 0, 16559112534);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16559112534, t_11, t_8->len);
int64_t t_12 = ((S_fx_cues__Held *)t_8->p)[t_11].f1;
int64_t t_13 = f__ask_fx_cues(v0, 4, t_12, INT64_C(0));
}


tn_arr * t_14 = v0->f11;
int32_t t_15 = t_14->len;
int32_t t_16 = t_15;
{
for (v4 = 0; v4 < t_16; v4++) {
tn_arr * t_17 = v0->f11;
int32_t t_18 = v0->f12;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, v4, &t_19), 0)) tn_panic(217, 16559112535, 0, 0);
tn_arr * t_20 = v0->f11;
int32_t t_21 = t_20->len;
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 16559112535, 0, 0);
int64_t t_22 = (int64_t)(t_19 % t_21);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16559112535, t_22, t_17->len);
int64_t t_23 = ((int64_t *)t_17->p)[t_22];
int64_t t_24 = f__ask_fx_cues(v0, 4, t_23, INT64_C(0));
}

}

tn_arr * t_25 = v1;
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) {
v5 = ((int64_t *)t_25->p)[it_25];
tn_map * t_26 = v0->f9;
tn_map_del(t_26, (int64_t)v5, 0);
}


for (;;) {
tn_arr * t_27 = v0->f7;
int32_t t_28 = t_27->len;
if (!(t_28 > 0)) break;
tn_arr * t_29 = v0->f7;
if (__builtin_expect(t_29->len == 0, 0)) tn_panic(4, 16559112537, 0, 0);
S_fx_cues__Held t_30 = ((S_fx_cues__Held *)t_29->p)[--t_29->len];
}


for (;;) {
tn_arr * t_31 = v0->f8;
int32_t t_32 = t_31->len;
if (!(t_32 > 0)) break;
tn_arr * t_33 = v0->f8;
if (__builtin_expect(t_33->len == 0, 0)) tn_panic(4, 16559112538, 0, 0);
float t_34 = ((float *)t_33->p)[--t_33->len];
}


for (;;) {
tn_arr * t_35 = v0->f11;
int32_t t_36 = t_35->len;
if (!(t_36 > 0)) break;
tn_arr * t_37 = v0->f11;
if (__builtin_expect(t_37->len == 0, 0)) tn_panic(4, 16559112539, 0, 0);
int64_t t_38 = ((int64_t *)t_37->p)[--t_37->len];
}


v0->f12 = 0;
tn_arr * t_39 = v0->f5;
int32_t t_40 = t_39->len;
v0->f6 = t_40;
f__close_up(v0);
tn_arr *r_41 = v0->f0; int64_t l_41 = r_41 ? r_41->len : 0; void *d_41 = r_41 ? r_41->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 15, l_41), 1), 1, 1.0)) {
for (v6 = 0; v6 < 15; v6++) {
int64_t t_42 = (int64_t)v6;
((int64_t *)d_41)[t_42] = INT64_C(0);
}
} else {
for (v6 = 0; v6 < 15; v6++) {
tn_arr * t_43 = v0->f0;
int64_t t_44 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16559112543, t_44, t_43->len);
((int64_t *)t_43->p)[t_44] = INT64_C(0);
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f_operate_fx_cues(S_fx_cues_Cues * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
uint8_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
tn_arr * t_2 = v0->f0;
void * t_3 = f__long_at_fx_cues(t_2, INT64_C(0));
int64_t t_4 = f_address_gpu(t_3);
return t_4;
break;
}
case INT64_C(1):
{
tn_arr * t_5 = v0->f2;
int32_t t_6 = t_5->len;
if ((v2 < ((int64_t)t_6))) {
tn_arr * t_7 = v0->f2;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16559112550, v2, 4);
int64_t t_8 = (int64_t)((int32_t)v2);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16559112550, v3, 4);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16559112550, t_8, t_7->len);
((int32_t *)t_7->p)[t_8] = ((int32_t)v3);
} else {
tn_arr * t_9 = v0->f2;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16559112550, v3, 4);
tn_del_alive(t_9, 0, 16559112550);
if (__builtin_expect(t_9->len == t_9->cap, 0)) tn_grow_in(t_9, 4, ks);
((int32_t *)t_9->p)[t_9->len++] = ((int32_t)v3);
}
break;
}
case INT64_C(2):
{
tn_map * t_10 = v0->f3;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16559112551, v3, 4);
*(int32_t *)tn_map_put_in(t_10, (int64_t)v2, 0, ks) = ((int32_t)v3);
break;
}
case INT64_C(3):
{
tn_map * t_11 = v0->f3;
tn_map_del(t_11, (int64_t)v2, 0);
break;
}
case INT64_C(4):
{
v6 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_12); tn_del_round(dr_13);
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16559112555, v2, 4);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_14 = f_tick_fx_cues(v0, v3, ((int32_t)v2), v4, v5);
v6 = t_14;
}
tn_release(m_12); tn_del_round(dr_13);
}
tn_side_exit(&sv0); tn_del_out(dr_13);
int64_t t_15 = f_yes_gpu(v6);
return t_15;
break;
}
case INT64_C(5):
{
v8 = 0;
tn_side sv1; tn_side_enter(&sv1);
char *m_16 = tn_mark();
int64_t dr_17 = tn_del_in();
{
for (v9 = 0; v9 < 1; v9++) { tn_release(m_16); tn_del_round(dr_17);
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
int32_t t_18 = f_flush_fx_cues(v0);
v8 = t_18;
}
tn_release(m_16); tn_del_round(dr_17);
}
tn_side_exit(&sv1); tn_del_out(dr_17);
return ((int64_t)v8);
break;
}
case INT64_C(6):
{
tn_side sv2; tn_side_enter(&sv2);
char *m_19 = tn_mark();
int64_t dr_20 = tn_del_in();
{
for (v10 = 0; v10 < 1; v10++) { tn_release(m_19); tn_del_round(dr_20);
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16559112563, v2, 4);
tn_ks = (ks ? ks : &sv2); tn_ksd = 0;
f_hold_fx_cues(v0, ((int32_t)v2), v4, v5);
}
tn_release(m_19); tn_del_round(dr_20);
}
tn_side_exit(&sv2); tn_del_out(dr_20);
break;
}
case INT64_C(7):
{
{
for (v11 = 0; v11 < 1; v11++) {
f_reset_fx_cues(v0);
}

}

break;
}
default: __builtin_unreachable();
}
return INT64_C(0);
}
static inline int64_t f_fx_cues_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_cues_Cues * t_1 = *(S_fx_cues_Cues * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_fx_cues(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t CueDo;
enum { CueDo_FACTS = 0, CueDo_NAME = 1, CueDo_BIND = 2, CueDo_UNBIND = 3, CueDo_TICK = 4, CueDo_FLUSH = 5, CueDo_HOLD = 6, CueDo_RESET = 7 };
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_CueDo_long_long_ptr_ptr__long
#define FL_TYPE_fl_fn_CueDo_long_long_ptr_ptr__long
typedef struct { int64_t (*fn)(void *ctx, CueDo, int64_t, int64_t, void *, void *); void *ctx; } fl_fn_CueDo_long_long_ptr_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_CueDo_long_long_ptr_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_fn_CueDo_long_long_ptr_ptr__long nemi_fdg_fx_cues(void *world, fl_arr_long limits);
static int64_t fl_shim_bd2e55bf(void *ctx, CueDo a0, int64_t a1, int64_t a2, void * a3, void * a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *, void *))*(void **)ctx)(ctx, (uint8_t)(a0), (int64_t)(a1), (int64_t)(a2), (void *)(a3), (void *)(a4));
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_fn_CueDo_long_long_ptr_ptr__long nemi_fdg_fx_cues(void *fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		void * x = f_fx_cues_of(q0, q1);
		tn_lib_ok();
		fl_fn_CueDo_long_long_ptr_ptr__long r = (fl_fn_CueDo_long_long_ptr_ptr__long){ fl_shim_bd2e55bf, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_CueDo_long_long_ptr_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
