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
typedef struct S_vectors_Vec S_vectors_Vec;
typedef struct S_fx_playback_Line S_fx_playback_Line;
typedef struct S_fx_playback_Playback S_fx_playback_Playback;
struct S_vectors_Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vectors_Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vectors_Vec) == 12, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
#endif
struct S_fx_playback_Line { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_playback_Line) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Line, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Line, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Line, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Line, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Line, f4) == 32, "layout");
#endif
struct S_fx_playback_Playback { void * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; S_fx_playback_Line * f6; S_fx_playback_Line * f7; S_fx_playback_Line * f8; S_fx_playback_Line * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_playback_Playback) + 7) / 8 == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f21) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f22) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f23) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_playback_Playback, f24) == 192, "layout");
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static void * f_fx_playback_of(void * v0, void * v1, void * v2, void * v3);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0);
static inline int64_t f_done_frame(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2);
static inline int32_t f_choose_fx_backend(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_is_gpu(int32_t v0);
static inline uint8_t f_is_finite_fx_backend(S_vectors_Vec v0);
static void f__bring_fx_playback(void * v0, void * v1, int64_t v2);
static void * f__float_at_fx_playback(tn_arr * v0, int64_t v1);
static void * f__long_at_fx_playback(tn_arr * v0, int64_t v1);
static S_fx_playback_Line * f__line_fx_playback(void);
static S_fx_playback_Playback * f_playback(void * v0, void * v1, void * v2, void * v3);
static inline int64_t f__ask_fx_playback(S_fx_playback_Playback * v0, int32_t v1, int64_t v2, int64_t v3);
static void f__count_fx_playback(S_fx_playback_Playback * v0, int32_t v1);
static void f__add_fx_playback(S_fx_playback_Line * v0, int64_t v1, int32_t v2, float v3, float v4);
static inline int32_t f__take_fx_playback(S_fx_playback_Line * v0, int32_t v1);
static inline int32_t f__find_fx_playback(S_fx_playback_Line * v0, int64_t v1);
static inline int32_t f__all_fx_playback(S_fx_playback_Playback * v0);
static void f__tell_counts(S_fx_playback_Playback * v0);
static inline int64_t f__bits_fx_playback(float v0);
static inline S_vectors_Vec f__at_fx_playback(tn_arr * v0, int32_t v1);
static void f__wait_fx_playback(S_fx_playback_Playback * v0, int32_t v1, uint8_t v2, int64_t v3, int64_t v4);
static void f__make_room_fx_playback(S_fx_playback_Playback * v0);
static void f__retire_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2, uint8_t v3);
static void f__retire_pool(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2);
static void f__drop_pool(S_fx_playback_Playback * v0, int32_t v1);
static void f__collect_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1);
static inline int64_t f_used_slots(S_fx_playback_Playback * v0);
static void f__snapshot_fx_playback(S_fx_playback_Playback * v0);
static inline int32_t f__kernel_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2, int32_t v3, tn_str * v4, int32_t v5, int32_t v6);
static inline int32_t f__lend(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, uint8_t v2, uint8_t v3);
static void f__free_kernels(S_gpu_Gpu * v0, S_fx_playback_Playback * v1);
static inline int32_t f__pool_named(S_fx_playback_Playback * v0, int64_t v1);
static inline uint8_t f__is_alike(S_fx_playback_Playback * v0, int32_t v1);
static inline uint8_t f__chooses_gpu(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2);
static inline int32_t f__start_pooled(S_gpu_Gpu * v0, S_fx_playback_Playback * v1);
static inline int32_t f__order_of(S_fx_playback_Playback * v0, int32_t v1);
static inline int32_t f__free_source(S_fx_playback_Playback * v0);
static inline int32_t f__open_pool(S_fx_playback_Playback * v0, int32_t v1, int32_t v2);
static inline uint8_t f__leave_pool(S_fx_playback_Playback * v0, int32_t v1, uint8_t v2);
static void f__recover_fx_playback(S_fx_playback_Playback * v0, int32_t v1);
static inline int32_t f__recovered(S_fx_playback_Playback * v0, int32_t v1);
static inline int64_t f__start_fx_playback(S_fx_playback_Playback * v0, int32_t v1, int32_t v2, int64_t v3);
static inline uint8_t f__end_key(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int64_t v2);
static inline uint8_t f__play_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int64_t v2);
static inline uint8_t f__play_alone(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int64_t v2, float v3, uint8_t v4);
static inline uint8_t f__change_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, uint8_t v2, int64_t v3, void * v4);
static void f__advance_fx_playback(S_fx_playback_Playback * v0, int32_t v1, int64_t v2, float v3);
static inline uint8_t f__is_shown(S_fx_playback_Playback * v0, int32_t v1);
static void f__update_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, float v2, uint8_t v3);
static inline uint8_t f__update_pool(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2, int64_t v3, float v4);
static inline uint8_t f__see_fx_playback(S_fx_playback_Playback * v0);
static void f__show_fx_playback(S_fx_playback_Playback * v0);
static void f__hits_fx_playback(S_fx_playback_Playback * v0, int64_t v1, uint8_t v2);
static inline uint8_t f__clear_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1);
static void f__forget_all_fx_playback(S_fx_playback_Playback * v0);
static void f__reset_fx_playback(S_fx_playback_Playback * v0);
static void f__set_quality(S_fx_playback_Playback * v0, int64_t v1);
static inline int64_t f__live_fx_playback(S_fx_playback_Playback * v0, int64_t v1);
static inline uint8_t f__all_looks(S_fx_playback_Playback * v0, int32_t v1);
static inline int64_t f_operate_fx_playback(S_fx_playback_Playback * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static inline int64_t f__work_fx_playback(S_fx_playback_Playback * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5);
static inline int64_t f_shader_x_bcu_float(float v0);
static inline int64_t f_fx_playback_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static void * f_fx_playback_of(void * v0, void * v1, void * v2, void * v3) {
S_fx_playback_Playback * v4;
uint8_t v5;
void * v6;
int64_t v7;
int64_t v8;
void * v9;
S_fx_playback_Playback * t_1 = f_playback(v0, v1, v2, v3);
v4 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_fx_playback_of_lambda;
*(S_fx_playback_Playback * *)((char *)t_2 + 8) = v4;
return t_2;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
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
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address_gpu(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 5162, 92073361656);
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
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(1), INT64_C(0));
return t_2;
}
static inline int64_t f_done_frame(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(2), INT64_C(0));
return t_2;
}
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(6), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 38, ((int64_t)v1), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v2), ((int64_t)v3));
int64_t t_3 = f_ask_gpu(t_1, 38, ((int64_t)v1), t_2);
return (t_3 != INT64_C(0));
}
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 39, ((int64_t)v1), INT64_C(0));
return t_2;
}
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2) {
return ((S_vectors_Vec){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline int32_t f_choose_fx_backend(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int64_t v3) {
int64_t v4;
uint8_t v5;
uint8_t v6;
if ((v1 == 0)) {
return 1;
}
uint8_t t_1 = (v3 == INT64_C(0));
if (!t_1) {
t_1 = (v3 > INT64_C(65536));
}
if (t_1) {
return 2;
}
uint8_t t_2 = ((v2 & (~INT64_C(57607))) != INT64_C(0));
if (!t_2) {
t_2 = ((v2 & INT64_C(1)) == INT64_C(0));
}
if (t_2) {
return 3;
}
uint8_t t_3 = f_healthy_gpu(v0);
if ((!t_3)) {
return 4;
}
int64_t t_4 = f_fact_gpu(v0, 0);
v4 = t_4;
if ((v4 == INT64_C(3))) {
if ((v1 != 2)) {
return 5;
}
uint8_t t_5 = f_can_with(v0, 12, 3, 1);
if ((!t_5)) {
return 6;
}
}
uint8_t t_6 = (v4 == INT64_C(1));
if (t_6) {
t_6 = (v1 != 2);
}
if (t_6) {
return 7;
}
uint8_t t_7 = f_can_gpu(v0, 0);
uint8_t t_8 = (!t_7);
if (!t_8) {
uint8_t t_9 = f_can_with(v0, 10, 3, 0);
t_8 = (!t_9);
}
if (t_8) {
return 8;
}
v5 = ((v2 & INT64_C(32768)) != INT64_C(0));
v6 = ((v2 & INT64_C(256)) != INT64_C(0));
uint8_t t_10 = v5;
if (t_10) {
uint8_t t_11 = (!v6);
if (!t_11) {
t_11 = ((v2 & INT64_C(4)) == INT64_C(0));
}
t_10 = t_11;
}
if (t_10) {
return 9;
}
uint8_t t_12 = v6;
if (t_12) {
t_12 = (!v5);
}
if (t_12) {
return 10;
}
uint8_t t_13 = v5;
if (t_13) {
uint8_t t_14 = (v4 != INT64_C(0));
if (!t_14) {
t_14 = (v3 > INT64_C(4096));
}
uint8_t t_15 = t_14;
if (!t_15) {
int64_t t_16 = f_frame_gpu(v0);
t_15 = (t_16 == INT64_C(0));
}
t_13 = t_15;
}
if (t_13) {
return 11;
}
uint8_t t_17 = ((v2 & INT64_C(16384)) != INT64_C(0));
if (t_17) {
uint8_t t_18 = (v4 != INT64_C(0));
if (!t_18) {
t_18 = (v3 > INT64_C(4096));
}
t_17 = t_18;
}
if (t_17) {
return 12;
}
uint8_t t_19 = (v4 != INT64_C(0));
if (t_19) {
t_19 = (v4 != INT64_C(3));
}
uint8_t t_20 = t_19;
if (t_20) {
t_20 = (v4 != INT64_C(1));
}
if (t_20) {
return 15;
}
int32_t t_21;
uint8_t t_22 = v5;
switch (t_22) {
case INT64_C(1):
{
t_21 = 14;
break;
}
default: {
t_21 = 13;
break;
}
}
return t_21;
}
static inline uint8_t f_is_gpu(int32_t v0) {
uint8_t t_1 = (v0 == 13);
if (!t_1) {
t_1 = (v0 == 14);
}
return t_1;
}
static inline uint8_t f_is_finite_fx_backend(S_vectors_Vec v0) {
float t_1 = v0.f0;
float t_2 = v0.f0;
uint8_t t_3 = ((t_1 - t_2) == (0.0f));
if (t_3) {
float t_4 = v0.f1;
float t_5 = v0.f1;
t_3 = ((t_4 - t_5) == (0.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = v0.f2;
t_6 = ((t_7 - t_8) == (0.0f));
}
return t_6;
}
static inline void f__bring_fx_playback(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at_fx_playback(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_fx_playback(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline S_fx_playback_Line * f__line_fx_playback(void) {
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 5158, 16592666808);
((int32_t *)t_1->p)[0] = 0;
tn_arr * t_2 = tn_del_arr_fill(72, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666808);
tn_arr * t_3 = tn_del_arr_fill(72, &(int32_t){ 0 }, 4, 5158, 16592666808);
tn_arr * t_4 = tn_del_arr_fill(72, &(float){ (0.0f) }, 4, 5161, 16592666808);
tn_arr * t_5 = tn_del_arr_fill(72, &(float){ (0.0f) }, 4, 5161, 16592666808);
S_fx_playback_Line * t_6 = tn_alloc(sizeof(S_fx_playback_Line));
t_6->f0 = t_1;
t_6->f1 = t_2;
t_6->f2 = t_3;
t_6->f3 = t_4;
t_6->f4 = t_5;
return t_6;
}
static S_fx_playback_Playback * f_playback(void * v0, void * v1, void * v2, void * v3) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(3, 8, 16592666812);
#else
tn_arr * t_1 = tn_arr_new(3, 4, 16592666812);
#endif
((void * *)t_1->p)[0] = v1;
((void * *)t_1->p)[1] = v2;
((void * *)t_1->p)[2] = v3;
tn_arr * t_2 = tn_del_arr_fill(72, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666812);
tn_arr * t_3 = tn_del_arr_fill(12, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666812);
tn_arr * t_4 = tn_del_arr_fill(11, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666812);
tn_arr * t_5 = tn_del_arr_fill(23, &(float){ (0.0f) }, 4, 5161, 16592666813);
S_fx_playback_Line * t_6 = f__line_fx_playback();
S_fx_playback_Line * t_7 = f__line_fx_playback();
S_fx_playback_Line * t_8 = f__line_fx_playback();
S_fx_playback_Line * t_9 = f__line_fx_playback();
tn_arr * t_10 = tn_del_arr_fill(72, &(uint8_t){ 0 }, 1, 5165, 16592666814);
tn_arr * t_11 = tn_del_arr_fill(72, &(int32_t){ 0 }, 4, 5158, 16592666814);
tn_arr * t_12 = tn_del_arr_fill(72, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666814);
tn_arr * t_13 = tn_del_arr_fill((72 * 6), &(float){ (0.0f) }, 4, 5161, 16592666814);
tn_arr * t_14 = tn_del_arr_fill(72, &(uint8_t){ 0 }, 1, 5165, 16592666814);
tn_arr * t_15 = tn_del_arr_fill(8, &(int32_t){ 0 }, 4, 5158, 16592666815);
tn_arr * t_16 = tn_del_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666815);
tn_arr * t_17 = tn_del_arr_fill(8, &(int32_t){ (-1) }, 4, 5158, 16592666815);
tn_arr * t_18 = tn_del_arr_fill(8, &(int32_t){ 0 }, 4, 5158, 16592666815);
tn_arr * t_19 = tn_del_arr_fill(8, &(uint8_t){ 0 }, 1, 5165, 16592666816);
tn_arr * t_20 = tn_del_arr_fill(8, &(uint8_t){ 0 }, 1, 5165, 16592666816);
tn_arr * t_21 = tn_del_arr_fill(8, &(uint8_t){ 0 }, 1, 5165, 16592666816);
tn_arr * t_22 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5161, 16592666816);
tn_arr * t_23 = tn_del_arr_fill((8 * 23), &(float){ (0.0f) }, 4, 5161, 16592666817);
tn_arr * t_24 = tn_del_arr_fill(((4 * 2) * 72), &(int64_t){ INT64_C(0) }, 8, 5162, 16592666817);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_25 = tn_arr_new(1, 8, 16592666817);
#else
tn_arr * t_25 = tn_arr_new(1, 4, 16592666817);
#endif
((tn_arr * *)t_25->p)[0] = t_24;
S_fx_playback_Playback * t_26 = tn_alloc(sizeof(S_fx_playback_Playback));
t_26->f0 = v0;
t_26->f1 = t_1;
t_26->f2 = t_2;
t_26->f3 = t_3;
t_26->f4 = t_4;
t_26->f5 = t_5;
t_26->f6 = t_6;
t_26->f7 = t_7;
t_26->f8 = t_8;
t_26->f9 = t_9;
t_26->f10 = t_10;
t_26->f11 = t_11;
t_26->f12 = t_12;
t_26->f13 = t_13;
t_26->f14 = t_14;
t_26->f15 = t_15;
t_26->f16 = t_16;
t_26->f17 = t_17;
t_26->f18 = t_18;
t_26->f19 = t_19;
t_26->f20 = t_20;
t_26->f21 = t_21;
t_26->f22 = t_22;
t_26->f23 = t_23;
t_26->f24 = t_25;
return t_26;
}
static inline int64_t f__ask_fx_playback(S_fx_playback_Playback * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, v1, v2, v3);
return t_2;
}
static inline void f__count_fx_playback(S_fx_playback_Playback * v0, int32_t v1) {
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666824, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
}
static inline void f__add_fx_playback(S_fx_playback_Line * v0, int64_t v1, int32_t v2, float v3, float v4) {
int32_t v5;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666828, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
v5 = t_3;
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666829, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = v1;
tn_arr * t_6 = v0->f2;
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592666830, t_7, t_6->len);
((int32_t *)t_6->p)[t_7] = v2;
tn_arr * t_8 = v0->f3;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592666831, t_9, t_8->len);
((float *)t_8->p)[t_9] = v3;
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666832, t_11, t_10->len);
((float *)t_10->p)[t_11] = v4;
tn_arr * t_12 = v0->f0;
int64_t t_13 = (int64_t)0;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_14), 0)) tn_panic(217, 16592666833, 0, 0);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592666833, t_13, t_12->len);
((int32_t *)t_12->p)[t_13] = t_14;
}
static inline int32_t f__take_fx_playback(S_fx_playback_Line * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666838, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666839, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16592666839, 0, 0);
v3 = t_7;
int32_t t_8 = v3;
tn_arr *r_9 = v0->f1; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
int64_t t_10 = 1;
int64_t t_11 = INT64_C(0) + t_10;
tn_arr *r_12 = v0->f1; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
tn_arr *r_13 = v0->f2; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
int64_t t_14 = 1;
int64_t t_15 = INT64_C(0) + t_14;
tn_arr *r_16 = v0->f2; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
tn_arr *r_17 = v0->f3; int64_t l_17 = r_17 ? r_17->len : 0; void *d_17 = r_17 ? r_17->p : 0;
int64_t t_18 = 1;
int64_t t_19 = INT64_C(0) + t_18;
tn_arr *r_20 = v0->f3; int64_t l_20 = r_20 ? r_20->len : 0; void *d_20 = r_20 ? r_20->p : 0;
tn_arr *r_21 = v0->f4; int64_t l_21 = r_21 ? r_21->len : 0; void *d_21 = r_21 ? r_21->p : 0;
int64_t t_22 = 1;
int64_t t_23 = INT64_C(0) + t_22;
tn_arr *r_24 = v0->f4; int64_t l_24 = r_24 ? r_24->len : 0; void *d_24 = r_24 ? r_24->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_8, l_9) && tn_fits(t_11, v1, t_8, l_12) && tn_fits(INT64_C(0), v1, t_8, l_13) && tn_fits(t_15, v1, t_8, l_16) && tn_fits(INT64_C(0), v1, t_8, l_17) && tn_fits(t_19, v1, t_8, l_20) && tn_fits(INT64_C(0), v1, t_8, l_21) && tn_fits(t_23, v1, t_8, l_24), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_8; v4++) {
int64_t t_25 = (int64_t)v4;
int64_t t_26 = ((int64_t *)d_12)[((int64_t)v4 + (int64_t)1)];
((int64_t *)d_9)[t_25] = t_26;
int64_t t_27 = (int64_t)v4;
int32_t t_28 = ((int32_t *)d_16)[((int64_t)v4 + (int64_t)1)];
((int32_t *)d_13)[t_27] = t_28;
int64_t t_29 = (int64_t)v4;
float t_30 = ((float *)d_20)[((int64_t)v4 + (int64_t)1)];
((float *)d_17)[t_29] = t_30;
int64_t t_31 = (int64_t)v4;
float t_32 = ((float *)d_24)[((int64_t)v4 + (int64_t)1)];
((float *)d_21)[t_31] = t_32;
}
} else {
for (v4 = v1; v4 < t_8; v4++) {
tn_arr * t_33 = v0->f1;
int64_t t_34 = (int64_t)v4;
tn_arr * t_35 = v0->f1;
int64_t t_36 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16592666841, t_36, t_35->len);
int64_t t_37 = ((int64_t *)t_35->p)[t_36];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16592666841, t_34, t_33->len);
((int64_t *)t_33->p)[t_34] = t_37;
tn_arr * t_38 = v0->f2;
int64_t t_39 = (int64_t)v4;
tn_arr * t_40 = v0->f2;
int64_t t_41 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16592666842, t_41, t_40->len);
int32_t t_42 = ((int32_t *)t_40->p)[t_41];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592666842, t_39, t_38->len);
((int32_t *)t_38->p)[t_39] = t_42;
tn_arr * t_43 = v0->f3;
int64_t t_44 = (int64_t)v4;
tn_arr * t_45 = v0->f3;
int64_t t_46 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16592666843, t_46, t_45->len);
float t_47 = ((float *)t_45->p)[t_46];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16592666843, t_44, t_43->len);
((float *)t_43->p)[t_44] = t_47;
tn_arr * t_48 = v0->f4;
int64_t t_49 = (int64_t)v4;
tn_arr * t_50 = v0->f4;
int64_t t_51 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16592666844, t_51, t_50->len);
float t_52 = ((float *)t_50->p)[t_51];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16592666844, t_49, t_48->len);
((float *)t_48->p)[t_49] = t_52;
}

}

tn_arr * t_53 = v0->f0;
int64_t t_54 = (int64_t)0;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16592666846, t_54, t_53->len);
((int32_t *)t_53->p)[t_54] = v3;
return v2;
}
static inline int32_t f__find_fx_playback(S_fx_playback_Line * v0, int64_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666851, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
int32_t t_4 = t_3;
tn_arr *r_5 = v0->f1; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) {
int64_t t_6 = ((int64_t *)d_5)[(int64_t)v2];
if ((t_6 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666852, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 == v1)) {
return v2;
}
}

}

return (-1);
}
static inline int32_t f__all_fx_playback(S_fx_playback_Playback * v0) {
S_fx_playback_Line * t_1 = v0->f6;
tn_arr * t_2 = t_1->f0;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592666857, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
S_fx_playback_Line * t_5 = v0->f7;
tn_arr * t_6 = t_5->f0;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592666857, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_4, t_8, &t_9), 0)) tn_panic(217, 16592666857, 0, 0);
S_fx_playback_Line * t_10 = v0->f8;
tn_arr * t_11 = t_10->f0;
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592666857, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_9, t_13, &t_14), 0)) tn_panic(217, 16592666857, 0, 0);
S_fx_playback_Line * t_15 = v0->f9;
tn_arr * t_16 = t_15->f0;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592666857, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_14, t_18, &t_19), 0)) tn_panic(217, 16592666857, 0, 0);
return t_19;
}
static void f__tell_counts(S_fx_playback_Playback * v0) {
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)43;
S_fx_playback_Line * t_3 = v0->f6;
tn_arr * t_4 = t_3->f0;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666860, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666860, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)t_6);
tn_arr * t_7 = v0->f2;
int64_t t_8 = (int64_t)44;
S_fx_playback_Line * t_9 = v0->f7;
tn_arr * t_10 = t_9->f0;
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666861, t_11, t_10->len);
int32_t t_12 = ((int32_t *)t_10->p)[t_11];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666861, t_8, t_7->len);
((int64_t *)t_7->p)[t_8] = ((int64_t)t_12);
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)45;
S_fx_playback_Line * t_15 = v0->f8;
tn_arr * t_16 = t_15->f0;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592666862, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592666862, t_14, t_13->len);
((int64_t *)t_13->p)[t_14] = ((int64_t)t_18);
tn_arr * t_19 = v0->f2;
int64_t t_20 = (int64_t)46;
S_fx_playback_Line * t_21 = v0->f9;
tn_arr * t_22 = t_21->f0;
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16592666863, t_23, t_22->len);
int32_t t_24 = ((int32_t *)t_22->p)[t_23];
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16592666863, t_20, t_19->len);
((int64_t *)t_19->p)[t_20] = ((int64_t)t_24);
}
static inline int64_t f__bits_fx_playback(float v0) {
int64_t t_1 = f_shader_x_bcu_float(v0);
return ((int64_t)t_1);
}
static inline S_vectors_Vec f__at_fx_playback(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16592666868, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 16592666868, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16592666868, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 16592666868, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16592666868, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
S_vectors_Vec t_9 = f_vec_vectors(t_2, t_5, t_8);
return t_9;
}
static void f__wait_fx_playback(S_fx_playback_Playback * v0, int32_t v1, uint8_t v2, int64_t v3, int64_t v4) {
tn_arr * v5;
int32_t v6;
tn_arr * t_1 = v0->f24;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666873, t_2, t_1->len);
tn_arr * t_3 = ((tn_arr * *)t_1->p)[t_2];
v5 = t_3;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)48;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666874, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16592666874, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_6), 4, &t_7), 0)) tn_panic(217, 16592666874, 0, 0);
v6 = t_7;
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592666875, t_8, v5->len);
((int64_t *)v5->p)[t_8] = ((int64_t)v1);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_9), 0)) tn_panic(217, 16592666876, 0, 0);
int64_t t_10 = (int64_t)t_9;
int64_t t_11 = f_yes_gpu(v2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592666876, t_10, v5->len);
((int64_t *)v5->p)[t_10] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_12), 0)) tn_panic(217, 16592666877, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592666877, t_13, v5->len);
((int64_t *)v5->p)[t_13] = v3;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_14), 0)) tn_panic(217, 16592666878, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592666878, t_15, v5->len);
((int64_t *)v5->p)[t_15] = v4;
tn_arr * t_16 = v0->f2;
int64_t t_17 = (int64_t)48;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592666879, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
((int64_t *)t_16->p)[t_17] = (t_18 + INT64_C(1));
tn_arr * t_19 = v0->f2;
int64_t t_20 = (int64_t)50;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16592666880, t_20, t_19->len);
int64_t t_21 = ((int64_t *)t_19->p)[t_20];
((int64_t *)t_19->p)[t_20] = (t_21 + v3);
}
static void f__make_room_fx_playback(S_fx_playback_Playback * v0) {
tn_arr * v1;
int32_t v2;
tn_arr * v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f24;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666885, t_2, t_1->len);
tn_arr * t_3 = ((tn_arr * *)t_1->p)[t_2];
v1 = t_3;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)48;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666886, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16592666886, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_6), 4, &t_7), 0)) tn_panic(217, 16592666886, 0, 0);
v2 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, ((4 * 2) * 72), &t_8), 0)) tn_panic(217, 16592666887, 0, 0);
int32_t t_9 = v1->len;
if ((t_8 <= t_9)) {
return;
}
int32_t t_10 = v1->len;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(2, t_10, &t_11), 0)) tn_panic(217, 16592666888, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_11, ((4 * 2) * 72), &t_12), 0)) tn_panic(217, 16592666888, 0, 0);
tn_arr * t_13 = tn_del_arr_fill(t_12, &(int64_t){ INT64_C(0) }, 8, 5162, 16592666888);
static const int32_t D_14[] = { 0, 2, 8, 0, 5162 };
tn_arr * t_15 = tn_keep_made(t_13, ks, D_14);
v3 = t_15;
int32_t t_16 = v2;
int64_t l_17 = v3->len; void *d_17 = (void *)v3->p;
int64_t l_18 = v1->len; void *d_18 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_16, l_17) && tn_fits(INT64_C(0), 0, t_16, l_18), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_16; v4++) {
int64_t t_19 = (int64_t)v4;
int64_t t_20 = ((int64_t *)d_18)[(int64_t)v4];
((int64_t *)d_17)[t_19] = t_20;
}
} else {
for (v4 = 0; v4 < t_16; v4++) {
int64_t t_21 = (int64_t)v4;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_18, 0)) tn_panic(1, 16592666889, t_22, l_18);
int64_t t_23 = ((int64_t *)d_18)[t_22];
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_17, 0)) tn_panic(1, 16592666889, t_21, l_17);
((int64_t *)d_17)[t_21] = t_23;
}

}

tn_arr * t_24 = v0->f24;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592666890, t_25, t_24->len);
((tn_arr * *)t_24->p)[t_25] = v3;
}
static void f__retire_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2, uint8_t v3) {
int64_t v4;
int64_t t_1 = f__ask_fx_playback(v1, 5, ((int64_t)v2), INT64_C(0));
v4 = t_1;
if (((v4 & INT64_C(1)) == INT64_C(0))) {
int64_t t_2 = f_yes_gpu(v3);
int64_t t_3 = f__ask_fx_playback(v1, 19, ((int64_t)v2), t_2);
return;
}
int64_t t_4 = f__ask_fx_playback(v1, 17, ((int64_t)v2), INT64_C(0));
if (((v4 & INT64_C(16)) != INT64_C(0))) {
int64_t t_5 = f_yes_gpu(v3);
int64_t t_6 = f__ask_fx_playback(v1, 18, ((int64_t)v2), t_5);
}
int64_t t_7 = f__ask_fx_playback(v1, 6, ((int64_t)v2), INT64_C(0));
int64_t t_8 = f_frame_gpu(v0);
f__wait_fx_playback(v1, v2, 0, t_7, t_8);
f__count_fx_playback(v1, 31);
}
static void f__retire_pool(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2) {
tn_arr * t_1 = v1->f2;
int64_t t_2 = (int64_t)49;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666907, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
tn_arr * t_4 = v1->f18;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666907, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
((int64_t *)t_1->p)[t_2] = (t_3 - ((int64_t)t_6));
tn_arr * t_7 = v1->f17;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666908, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
tn_arr * t_10 = v1->f18;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592666908, t_11, t_10->len);
int32_t t_12 = ((int32_t *)t_10->p)[t_11];
int64_t t_13 = f_frame_gpu(v0);
f__wait_fx_playback(v1, t_9, 1, ((int64_t)t_12), t_13);
f__count_fx_playback(v1, 29);
}
static void f__drop_pool(S_fx_playback_Playback * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = v0->f15;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666914, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v0->f2;
int64_t t_5 = (int64_t)47;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666915, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16592666915, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_6), 1, &t_7), 0)) tn_panic(217, 16592666915, 0, 0);
v3 = t_7;
int32_t t_8 = v3;
tn_arr *r_9 = v0->f15; int64_t l_9 = r_9 ? r_9->len : 0; void *d_9 = r_9 ? r_9->p : 0;
int64_t t_10 = 1;
int64_t t_11 = INT64_C(0) + t_10;
tn_arr *r_12 = v0->f15; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_8, l_9) && tn_fits(t_11, v1, t_8, l_12), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_8; v4++) {
int64_t t_13 = (int64_t)v4;
int32_t t_14 = ((int32_t *)d_12)[((int64_t)v4 + (int64_t)1)];
((int32_t *)d_9)[t_13] = t_14;
}
} else {
for (v4 = v1; v4 < t_8; v4++) {
tn_arr * t_15 = v0->f15;
int64_t t_16 = (int64_t)v4;
tn_arr * t_17 = v0->f15;
int64_t t_18 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592666916, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592666916, t_16, t_15->len);
((int32_t *)t_15->p)[t_16] = t_19;
}

}

tn_arr * t_20 = v0->f17;
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592666917, t_21, t_20->len);
((int32_t *)t_20->p)[t_21] = (-1);
tn_arr * t_22 = v0->f2;
int64_t t_23 = (int64_t)47;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16592666918, t_23, t_22->len);
((int64_t *)t_22->p)[t_23] = ((int64_t)v3);
}
static void f__collect_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1) {
int64_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t t_1 = f_can_update_shared(v0);
if ((!t_1)) {
return;
}
int64_t t_2 = f_done_frame(v0);
v2 = t_2;
if ((v2 == INT64_C(0))) {
return;
}
tn_arr * t_3 = v1->f24;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16592666926, t_4, t_3->len);
tn_arr * t_5 = ((tn_arr * *)t_3->p)[t_4];
v3 = t_5;
v4 = 0;
int64_t l_6 = v3->len; void *d_6 = (void *)v3->p;
{
for (v5 = 0; v5 < 2; v5++) {
tn_arr * t_7 = v1->f2;
int64_t t_8 = (int64_t)48;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592666930, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16592666930, t_9, 4);
int32_t t_10 = ((int32_t)t_9);
{
for (v6 = 0; v6 < t_10; v6++) {
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_11), 0)) tn_panic(217, 16592666931, 0, 0);
v7 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_12), 0)) tn_panic(217, 16592666932, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_6, 0)) tn_panic(1, 16592666932, t_13, l_6);
int64_t t_14 = ((int64_t *)d_6)[t_13];
uint8_t t_15 = (t_14 != (INT64_C(1) - ((int64_t)v5)));
if (!t_15) {
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_16), 0)) tn_panic(217, 16592666932, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_6, 0)) tn_panic(1, 16592666932, t_17, l_6);
int64_t t_18 = ((int64_t *)d_6)[t_17];
t_15 = (t_18 == INT64_C(0));
}
uint8_t t_19 = t_15;
if (!t_19) {
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_20), 0)) tn_panic(217, 16592666932, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_6, 0)) tn_panic(1, 16592666932, t_21, l_6);
int64_t t_22 = ((int64_t *)d_6)[t_21];
t_19 = (v2 < t_22);
}
if (t_19) {
continue;
}
int32_t t_23;
uint8_t t_24 = (v5 == 0);
switch (t_24) {
case INT64_C(1):
{
t_23 = 34;
break;
}
default: {
t_23 = 19;
break;
}
}
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_6, 0)) tn_panic(1, 16592666933, t_25, l_6);
int64_t t_26 = ((int64_t *)d_6)[t_25];
int64_t t_27 = f__ask_fx_playback(v1, t_23, t_26, INT64_C(1));
tn_arr * t_28 = v1->f2;
int64_t t_29 = (int64_t)50;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16592666934, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_31), 0)) tn_panic(217, 16592666934, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_6, 0)) tn_panic(1, 16592666934, t_32, l_6);
int64_t t_33 = ((int64_t *)d_6)[t_32];
((int64_t *)t_28->p)[t_29] = (t_30 - t_33);
int32_t t_34;
uint8_t t_35 = (v5 == 0);
switch (t_35) {
case INT64_C(1):
{
t_34 = 30;
break;
}
default: {
t_34 = 32;
break;
}
}
f__count_fx_playback(v1, t_34);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_36), 0)) tn_panic(217, 16592666936, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_6, 0)) tn_panic(1, 16592666936, t_37, l_6);
((int64_t *)d_6)[t_37] = INT64_C(-1);
}

}

}

}

tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)48;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592666939, t_39, t_38->len);
int64_t t_40 = ((int64_t *)t_38->p)[t_39];
if (__builtin_expect((int32_t)t_40 != t_40, 0)) tn_panic(17, 16592666939, t_40, 4);
int32_t t_41 = ((int32_t)t_40);
int64_t l_42 = v3->len; void *d_42 = (void *)v3->p;
{
for (v8 = 0; v8 < t_41; v8++) {
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v8, 4, &t_43), 0)) tn_panic(217, 16592666940, 0, 0);
v9 = t_43;
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_44), 0)) tn_panic(217, 16592666941, 0, 0);
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_42, 0)) tn_panic(1, 16592666941, t_45, l_42);
int64_t t_46 = ((int64_t *)d_42)[t_45];
if ((t_46 < INT64_C(0))) {
continue;
}
int64_t t_47 = v4;
int64_t t_48 = 4;
int64_t t_49 = t_47 * t_48;
int64_t t_50 = INT64_C(0) + t_49;
int64_t t_51 = v9;
int64_t t_52 = INT64_C(0) + t_51;
if (__builtin_expect_with_probability(__builtin_expect(t_49 == (int32_t)t_49 && tn_fits_int(t_50, 0, 4) && tn_fits(t_50, 0, 4, l_42) && tn_fits_int(t_52, 0, 4) && tn_fits(t_52, 0, 4, l_42), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_53 = (((int64_t)v4 * (int64_t)4) + (int64_t)v10);
int64_t t_54 = ((int64_t *)d_42)[((int64_t)v9 + (int64_t)v10)];
((int64_t *)d_42)[t_53] = t_54;
}
} else {
for (v10 = 0; v10 < 4; v10++) {
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_55), 0)) tn_panic(217, 16592666942, 0, 0);
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v10, &t_56), 0)) tn_panic(217, 16592666942, 0, 0);
int64_t t_57 = (int64_t)t_56;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v9, v10, &t_58), 0)) tn_panic(217, 16592666942, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_42, 0)) tn_panic(1, 16592666942, t_59, l_42);
int64_t t_60 = ((int64_t *)d_42)[t_59];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_42, 0)) tn_panic(1, 16592666942, t_57, l_42);
((int64_t *)d_42)[t_57] = t_60;
}

}

int32_t t_61; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_61), 0)) tn_panic(217, 16592666943, 0, 0);
v4 = t_61;
}

}

tn_arr * t_62 = v1->f2;
int64_t t_63 = (int64_t)48;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16592666945, t_63, t_62->len);
((int64_t *)t_62->p)[t_63] = ((int64_t)v4);
}
static inline int64_t f_used_slots(S_fx_playback_Playback * v0) {
int64_t v1;
S_fx_playback_Line * v2;
int32_t v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)49;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592666951, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
tn_arr * t_5 = v0->f2;
int64_t t_6 = (int64_t)50;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592666951, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
v1 = (t_4 + t_7);
S_fx_playback_Line * t_8 = v0->f6;
S_fx_playback_Line * t_9 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(2, 8, 16592666952);
#else
tn_arr * t_10 = tn_arr_new(2, 4, 16592666952);
#endif
((S_fx_playback_Line * *)t_10->p)[0] = t_8;
((S_fx_playback_Line * *)t_10->p)[1] = t_9;
tn_arr * t_11 = t_10;
int32_t t_12 = t_11->len;
for (int64_t it_11 = 0; it_11 < t_12; it_11++) {
v2 = ((S_fx_playback_Line * *)t_11->p)[it_11];
tn_arr * t_13 = v2->f0;
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592666953, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
int32_t t_16 = t_15;
{
for (v3 = 0; v3 < t_16; v3++) {
tn_arr * t_17 = v2->f2;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592666954, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
int64_t t_20 = f__ask_fx_playback(v0, 6, ((int64_t)t_19), INT64_C(0));
v1 = (v1 + t_20);
}

}

}


int64_t t_21 = v1;
tn_release(mark); tn_del_out(dr_1); return t_21;
}
static void f__snapshot_fx_playback(S_fx_playback_Playback * v0) {
tn_arr * v1;
int32_t v2;
S_fx_playback_Line * v3;
int32_t v4;
int32_t v5;
int64_t v6;
int32_t v7;
tn_arr * v8;
int32_t v9;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f2;
v1 = t_2;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t t_4 = 56;
int64_t t_5 = INT64_C(0) + t_4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_5, 0, 9, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < 9; v2++) {
int64_t t_6 = ((int64_t)56 + (int64_t)v2);
((int64_t *)d_3)[t_6] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 9; v2++) {
int64_t t_7 = ((int64_t)56 + (int64_t)v2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16592666962, t_7, l_3);
((int64_t *)d_3)[t_7] = INT64_C(0);
}

}

S_fx_playback_Line * t_8 = v0->f6;
S_fx_playback_Line * t_9 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(2, 8, 16592666963);
#else
tn_arr * t_10 = tn_arr_new(2, 4, 16592666963);
#endif
((S_fx_playback_Line * *)t_10->p)[0] = t_8;
((S_fx_playback_Line * *)t_10->p)[1] = t_9;
tn_arr * t_11 = t_10;
int32_t t_12 = t_11->len;
int64_t l_13 = v1->len; void *d_13 = (void *)v1->p;
for (int64_t it_11 = 0; it_11 < t_12; it_11++) {
v3 = ((S_fx_playback_Line * *)t_11->p)[it_11];
tn_arr * t_14 = v3->f0;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592666964, t_15, t_14->len);
int32_t t_16 = ((int32_t *)t_14->p)[t_15];
int32_t t_17 = t_16;
{
for (v4 = 0; v4 < t_17; v4++) {
tn_arr * t_18 = v3->f2;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16592666965, t_19, t_18->len);
int32_t t_20 = ((int32_t *)t_18->p)[t_19];
v5 = t_20;
int64_t t_21 = f__ask_fx_playback(v0, 5, ((int64_t)v5), INT64_C(0));
v6 = t_21;
if (((v6 & INT64_C(4)) != INT64_C(0))) {
int64_t t_22 = (int64_t)56;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666968, t_22, l_13);
int64_t t_23 = ((int64_t *)d_13)[t_22];
((int64_t *)d_13)[t_22] = (t_23 + INT64_C(1));
if (((v6 & INT64_C(32)) != INT64_C(0))) {
int64_t t_24 = ((int64_t)56 + (int64_t)2);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666969, t_24, l_13);
int64_t t_25 = ((int64_t *)d_13)[t_24];
((int64_t *)d_13)[t_24] = (t_25 + INT64_C(1));
}
} else {
if (((v6 & INT64_C(8)) != INT64_C(0))) {
int64_t t_26 = ((int64_t)56 + (int64_t)3);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666970, t_26, l_13);
int64_t t_27 = ((int64_t *)d_13)[t_26];
((int64_t *)d_13)[t_26] = (t_27 + INT64_C(1));
} else {
if (((v6 & INT64_C(16)) != INT64_C(0))) {
int64_t t_28 = ((int64_t)56 + (int64_t)1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666970, t_28, l_13);
int64_t t_29 = ((int64_t *)d_13)[t_28];
((int64_t *)d_13)[t_28] = (t_29 + INT64_C(1));
}
}
}
int64_t t_30 = ((int64_t)56 + (int64_t)6);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666971, t_30, l_13);
int64_t t_31 = ((int64_t *)d_13)[t_30];
int64_t t_32 = f__ask_fx_playback(v0, 6, ((int64_t)v5), INT64_C(0));
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666971, t_30, l_13);
((int64_t *)d_13)[t_30] = (t_31 + t_32);
int64_t t_33 = ((int64_t)56 + (int64_t)8);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666972, t_33, l_13);
int64_t t_34 = ((int64_t *)d_13)[t_33];
int64_t t_35 = f__ask_fx_playback(v0, 7, ((int64_t)v5), INT64_C(0));
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_13, 0)) tn_panic(1, 16592666972, t_33, l_13);
((int64_t *)d_13)[t_33] = (t_34 + t_35);
}

}

}


int64_t t_36 = ((int64_t)56 + (int64_t)4);
S_fx_playback_Line * t_37 = v0->f8;
tn_arr * t_38 = t_37->f0;
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592666975, t_39, t_38->len);
int32_t t_40 = ((int32_t *)t_38->p)[t_39];
S_fx_playback_Line * t_41 = v0->f9;
tn_arr * t_42 = t_41->f0;
int64_t t_43 = (int64_t)0;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16592666975, t_43, t_42->len);
int32_t t_44 = ((int32_t *)t_42->p)[t_43];
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666975, t_36, v1->len);
((int64_t *)v1->p)[t_36] = (((int64_t)t_40) + ((int64_t)t_44));
int64_t t_45 = ((int64_t)56 + (int64_t)5);
int64_t t_46 = (int64_t)47;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666976, t_46, v1->len);
int64_t t_47 = ((int64_t *)v1->p)[t_46];
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666976, t_45, v1->len);
((int64_t *)v1->p)[t_45] = t_47;
int64_t t_48 = ((int64_t)56 + (int64_t)6);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666977, t_48, v1->len);
int64_t t_49 = ((int64_t *)v1->p)[t_48];
int64_t t_50 = (int64_t)49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666977, t_50, v1->len);
int64_t t_51 = ((int64_t *)v1->p)[t_50];
((int64_t *)v1->p)[t_48] = (t_49 + t_51);
int64_t t_52 = ((int64_t)56 + (int64_t)7);
int64_t t_53 = (int64_t)50;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666978, t_53, v1->len);
int64_t t_54 = ((int64_t *)v1->p)[t_53];
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666978, t_52, v1->len);
((int64_t *)v1->p)[t_52] = t_54;
int64_t t_55 = (int64_t)47;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666979, t_55, v1->len);
int64_t t_56 = ((int64_t *)v1->p)[t_55];
if (__builtin_expect((int32_t)t_56 != t_56, 0)) tn_panic(17, 16592666979, t_56, 4);
int32_t t_57 = ((int32_t)t_56);
int64_t l_58 = v1->len; void *d_58 = (void *)v1->p;
{
for (v7 = 0; v7 < t_57; v7++) {
int64_t t_59 = ((int64_t)56 + (int64_t)8);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_58, 0)) tn_panic(1, 16592666979, t_59, l_58);
int64_t t_60 = ((int64_t *)d_58)[t_59];
tn_arr * t_61 = v0->f17;
tn_arr * t_62 = v0->f15;
int64_t t_63 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16592666979, t_63, t_62->len);
int32_t t_64 = ((int32_t *)t_62->p)[t_63];
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16592666979, t_65, t_61->len);
int32_t t_66 = ((int32_t *)t_61->p)[t_65];
int64_t t_67 = f__ask_fx_playback(v0, 30, ((int64_t)t_66), INT64_C(0));
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_58, 0)) tn_panic(1, 16592666979, t_59, l_58);
((int64_t *)d_58)[t_59] = (t_60 + t_67);
}

}

tn_arr * t_68 = v0->f24;
int64_t t_69 = (int64_t)0;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 16592666980, t_69, t_68->len);
tn_arr * t_70 = ((tn_arr * *)t_68->p)[t_69];
v8 = t_70;
int64_t t_71 = (int64_t)48;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v1->len, 0)) tn_panic(1, 16592666981, t_71, v1->len);
int64_t t_72 = ((int64_t *)v1->p)[t_71];
if (__builtin_expect((int32_t)t_72 != t_72, 0)) tn_panic(17, 16592666981, t_72, 4);
int32_t t_73 = ((int32_t)t_72);
int64_t l_74 = v1->len; void *d_74 = (void *)v1->p;
int64_t l_75 = v8->len; void *d_75 = (void *)v8->p;
int64_t t_76 = INT64_C(0) * 4;
int64_t t_77 = 1;
int64_t t_78 = t_76 + t_77;
int64_t t_79 = INT64_C(0) * 4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_76, (int64_t)(0) * 4, ((int64_t)(t_73) - 1) * 4 + 1) && tn_fits_int(t_78, (int64_t)(0) * 4, ((int64_t)(t_73) - 1) * 4 + 1) && tn_fits(t_78, (int64_t)(0) * 4, ((int64_t)(t_73) - 1) * 4 + 1, l_75) && tn_fits_int(t_79, (int64_t)(0) * 4, ((int64_t)(t_73) - 1) * 4 + 1) && tn_fits(t_79, (int64_t)(0) * 4, ((int64_t)(t_73) - 1) * 4 + 1, l_75), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_73; v9++) {
int64_t t_80 = ((int64_t)56 + (int64_t)8);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_74, 0)) tn_panic(1, 16592666981, t_80, l_74);
int64_t t_81 = ((int64_t *)d_74)[t_80];
int32_t t_82;
int64_t t_83 = ((int64_t *)d_75)[(((int64_t)v9 * (int64_t)4) + (int64_t)1)];
uint8_t t_84 = (t_83 != INT64_C(0));
switch (t_84) {
case INT64_C(1):
{
t_82 = 30;
break;
}
default: {
t_82 = 7;
break;
}
}
int64_t t_85 = ((int64_t *)d_75)[((int64_t)v9 * (int64_t)4)];
int64_t t_86 = f__ask_fx_playback(v0, t_82, t_85, INT64_C(0));
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)l_74, 0)) tn_panic(1, 16592666981, t_80, l_74);
((int64_t *)d_74)[t_80] = (t_81 + t_86);
}
} else {
for (v9 = 0; v9 < t_73; v9++) {
int64_t t_87 = ((int64_t)56 + (int64_t)8);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_74, 0)) tn_panic(1, 16592666981, t_87, l_74);
int64_t t_88 = ((int64_t *)d_74)[t_87];
int32_t t_89;
int32_t t_90; if (__builtin_expect(__builtin_mul_overflow(v9, 4, &t_90), 0)) tn_panic(217, 16592666981, 0, 0);
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(t_90, 1, &t_91), 0)) tn_panic(217, 16592666981, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_75, 0)) tn_panic(1, 16592666981, t_92, l_75);
int64_t t_93 = ((int64_t *)d_75)[t_92];
uint8_t t_94 = (t_93 != INT64_C(0));
switch (t_94) {
case INT64_C(1):
{
t_89 = 30;
break;
}
default: {
t_89 = 7;
break;
}
}
int32_t t_95; if (__builtin_expect(__builtin_mul_overflow(v9, 4, &t_95), 0)) tn_panic(217, 16592666981, 0, 0);
int64_t t_96 = (int64_t)t_95;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_75, 0)) tn_panic(1, 16592666981, t_96, l_75);
int64_t t_97 = ((int64_t *)d_75)[t_96];
int64_t t_98 = f__ask_fx_playback(v0, t_89, t_97, INT64_C(0));
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_74, 0)) tn_panic(1, 16592666981, t_87, l_74);
((int64_t *)d_74)[t_87] = (t_88 + t_98);
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline int32_t f__kernel_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2, int32_t v3, tn_str * v4, int32_t v5, int32_t v6) {
tn_arr * t_1 = v1->f2;
int64_t t_2 = (int64_t)55;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592666992, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (((t_3 & ((int64_t)v2)) == INT64_C(0))) {
tn_arr * t_4 = v1->f2;
int64_t t_5 = (int64_t)55;
tn_arr * t_6 = v1->f2;
int64_t t_7 = (int64_t)55;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592666993, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592666993, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = (t_8 | ((int64_t)v2));
tn_arr * t_9 = v1->f2;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(40, v3, &t_10), 0)) tn_panic(217, 16592666994, 0, 0);
int64_t t_11 = (int64_t)t_10;
tn_arr * t_12 = v1->f1;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592666994, t_13, t_12->len);
void * t_14 = ((void * *)t_12->p)[t_13];
int32_t t_15 = f_create_kernel(v0, t_14, 0, v4);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592666994, t_11, t_9->len);
((int64_t *)t_9->p)[t_11] = ((int64_t)t_15);
int32_t t_16;
tn_arr * t_17 = v1->f2;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(40, v3, &t_18), 0)) tn_panic(217, 16592666995, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592666995, t_19, t_17->len);
int64_t t_20 = ((int64_t *)t_17->p)[t_19];
uint8_t t_21 = (t_20 != INT64_C(0));
switch (t_21) {
case INT64_C(1):
{
t_16 = v5;
break;
}
default: {
t_16 = v6;
break;
}
}
f__count_fx_playback(v1, t_16);
}
tn_arr * t_22 = v1->f2;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(40, v3, &t_23), 0)) tn_panic(217, 16592666997, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16592666997, t_24, t_22->len);
int64_t t_25 = ((int64_t *)t_22->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 16592666997, t_25, 4);
return ((int32_t)t_25);
}
static inline int32_t f__lend(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, uint8_t v2, uint8_t v3) {
int64_t v4;
int32_t v5;
int64_t t_1 = f_fact_gpu(v0, 0);
v4 = t_1;
int32_t t_2;
uint8_t t_3 = (v4 != INT64_C(1));
if (t_3) {
static const struct { int32_t len; char d[31]; } s_4 = { 30, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,71,80,85,32,101,118,111,108,117,116,105,111,110,0 } };
int32_t t_5 = f__kernel_fx_playback(v0, v1, 2, 0, ((tn_str *)&s_4), 19, 20);
t_3 = (t_5 != 0);
}
uint8_t t_6 = t_3;
switch (t_6) {
case INT64_C(1):
{
t_2 = 8;
break;
}
default: {
t_2 = 0;
break;
}
}
v5 = t_2;
if ((v4 != INT64_C(0))) {
return v5;
}
uint8_t t_7 = v2;
if (t_7) {
static const struct { int32_t len; char d[32]; } s_8 = { 31, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,71,80,85,32,97,108,112,104,97,32,115,111,114,116,0 } };
int32_t t_9 = f__kernel_fx_playback(v0, v1, 4, 1, ((tn_str *)&s_8), 21, 23);
t_7 = (t_9 != 0);
}
if (t_7) {
v5 = (v5 | 16);
}
uint8_t t_10 = v3;
if (t_10) {
static const struct { int32_t len; char d[35]; } s_11 = { 34, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,108,105,118,101,45,115,108,111,116,32,99,111,109,112,97,99,116,0 } };
int32_t t_12 = f__kernel_fx_playback(v0, v1, 8, 2, ((tn_str *)&s_11), 22, 23);
t_10 = (t_12 != 0);
}
if (t_10) {
v5 = (v5 | 32);
}
return v5;
}
static void f__free_kernels(S_gpu_Gpu * v0, S_fx_playback_Playback * v1) {
int32_t v2;
int32_t v3;
int64_t t_1 = 42;
int64_t t_2 = t_1 - INT64_C(0);
int64_t t_3 = 42;
int64_t t_4 = t_3 - INT64_C(0);
{
for (v2 = 0; v2 < 3; v2++) {
tn_arr * t_5 = v1->f2;
int64_t t_6 = ((int64_t)42 - (int64_t)v2);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592667013, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16592667013, t_7, 4);
v3 = ((int32_t)t_7);
if ((v3 != 0)) {
f_destroy_compute(v0, v3);
}
tn_arr * t_8 = v1->f2;
int64_t t_9 = ((int64_t)42 - (int64_t)v2);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667015, t_9, t_8->len);
((int64_t *)t_8->p)[t_9] = INT64_C(0);
}

}

}
static inline int32_t f__pool_named(S_fx_playback_Playback * v0, int64_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)47;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667022, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16592667022, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
tn_arr *r_5 = v0->f15; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
tn_arr *r_6 = v0->f15; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_7 = v0->f16;
int32_t t_8 = ((int32_t *)d_5)[(int64_t)v2];
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667023, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
if ((t_10 == v1)) {
int32_t t_11 = ((int32_t *)d_6)[(int64_t)v2];
return t_11;
}
}
} else {
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_12 = v0->f16;
tn_arr * t_13 = v0->f15;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667023, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667023, t_16, t_12->len);
int64_t t_17 = ((int64_t *)t_12->p)[t_16];
if ((t_17 == v1)) {
tn_arr * t_18 = v0->f15;
int64_t t_19 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16592667023, t_19, t_18->len);
int32_t t_20 = ((int32_t *)t_18->p)[t_19];
return t_20;
}
}

}

return (-1);
}
static inline uint8_t f__is_alike(S_fx_playback_Playback * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 23, &t_1), 0)) tn_panic(217, 16592667029, 0, 0);
v2 = t_1;
int64_t t_2 = v2;
int64_t t_3 = INT64_C(0) + t_2;
tn_arr *r_4 = v0->f23; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
tn_arr *r_5 = v0->f5; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_3, 0, 6) && tn_fits(t_3, 0, 6, l_4) && tn_fits(INT64_C(0), 0, 6, l_5), 1), 1, 1.0)) {
for (v3 = 0; v3 < 6; v3++) {
float t_6 = ((float *)d_4)[((int64_t)v2 + (int64_t)v3)];
float t_7 = ((float *)d_5)[(int64_t)v3];
if ((t_6 != t_7)) {
return 0;
}
}
} else {
for (v3 = 0; v3 < 6; v3++) {
tn_arr * t_8 = v0->f23;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_9), 0)) tn_panic(217, 16592667031, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667031, t_10, t_8->len);
float t_11 = ((float *)t_8->p)[t_10];
tn_arr * t_12 = v0->f5;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667031, t_13, t_12->len);
float t_14 = ((float *)t_12->p)[t_13];
if ((t_11 != t_14)) {
return 0;
}
}

}

tn_arr * t_15 = v0->f5;
int64_t t_16 = (int64_t)5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592667034, t_16, t_15->len);
float t_17 = ((float *)t_15->p)[t_16];
if ((t_17 != (0.0f))) {
int64_t t_18 = v2;
int64_t t_19 = INT64_C(0) + t_18;
tn_arr *r_20 = v0->f23; int64_t l_20 = r_20 ? r_20->len : 0; void *d_20 = r_20 ? r_20->p : 0;
tn_arr *r_21 = v0->f5; int64_t l_21 = r_21 ? r_21->len : 0; void *d_21 = r_21 ? r_21->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_19, 6, 14) && tn_fits(t_19, 6, 14, l_20) && tn_fits(INT64_C(0), 6, 14, l_21), 1), 1, 1.0)) {
for (v4 = 6; v4 < 14; v4++) {
float t_22 = ((float *)d_20)[((int64_t)v2 + (int64_t)v4)];
float t_23 = ((float *)d_21)[(int64_t)v4];
if ((t_22 != t_23)) {
return 0;
}
}
} else {
for (v4 = 6; v4 < 14; v4++) {
tn_arr * t_24 = v0->f23;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v2, v4, &t_25), 0)) tn_panic(217, 16592667036, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667036, t_26, t_24->len);
float t_27 = ((float *)t_24->p)[t_26];
tn_arr * t_28 = v0->f5;
int64_t t_29 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16592667036, t_29, t_28->len);
float t_30 = ((float *)t_28->p)[t_29];
if ((t_27 != t_30)) {
return 0;
}
}

}

}
int64_t t_31 = v2;
int64_t t_32 = INT64_C(0) + t_31;
tn_arr *r_33 = v0->f23; int64_t l_33 = r_33 ? r_33->len : 0; void *d_33 = r_33 ? r_33->p : 0;
tn_arr *r_34 = v0->f5; int64_t l_34 = r_34 ? r_34->len : 0; void *d_34 = r_34 ? r_34->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_32, 14, 23) && tn_fits(t_32, 14, 23, l_33) && tn_fits(INT64_C(0), 14, 23, l_34), 1), 1, 1.0)) {
for (v5 = 14; v5 < 23; v5++) {
float t_35 = ((float *)d_33)[((int64_t)v2 + (int64_t)v5)];
float t_36 = ((float *)d_34)[(int64_t)v5];
if ((t_35 != t_36)) {
return 0;
}
}
} else {
for (v5 = 14; v5 < 23; v5++) {
tn_arr * t_37 = v0->f23;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v2, v5, &t_38), 0)) tn_panic(217, 16592667040, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16592667040, t_39, t_37->len);
float t_40 = ((float *)t_37->p)[t_39];
tn_arr * t_41 = v0->f5;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16592667040, t_42, t_41->len);
float t_43 = ((float *)t_41->p)[t_42];
if ((t_40 != t_43)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__chooses_gpu(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2) {
tn_arr * t_1 = v1->f3;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667045, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
tn_arr * t_4 = v1->f3;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667045, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
int32_t t_7 = f_choose_fx_backend(v0, v2, t_3, t_6);
uint8_t t_8 = f_is_gpu(t_7);
return t_8;
}
static inline int32_t f__start_pooled(S_gpu_Gpu * v0, S_fx_playback_Playback * v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
uint8_t v5;
int32_t v6;
int64_t v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v1->f3;
v2 = t_1;
tn_arr * t_2 = v1->f4;
int64_t t_3 = (int64_t)4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592667059, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
v3 = t_4;
tn_arr * t_5 = v1->f4;
int64_t t_6 = (int64_t)3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592667060, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
uint8_t t_8 = (t_7 == INT64_C(0));
if (!t_8) {
t_8 = (v3 <= INT64_C(0));
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v3 > INT64_C(65536));
}
uint8_t t_10 = t_9;
if (!t_10) {
int64_t t_11 = (int64_t)8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667060, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
t_10 = (t_12 == INT64_C(0));
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = (int64_t)9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667060, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
t_13 = (t_15 != INT64_C(0));
}
uint8_t t_16 = t_13;
if (!t_16) {
int64_t t_17 = (int64_t)10;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667060, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
t_16 = (t_18 == INT64_C(0));
}
uint8_t t_19 = t_16;
if (!t_19) {
int64_t t_20 = (int64_t)11;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667060, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
t_19 = (t_21 != INT64_C(0));
}
uint8_t t_22 = t_19;
if (!t_22) {
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667060, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16592667060, t_24, 4);
uint8_t t_25 = f__chooses_gpu(v0, v1, ((int32_t)t_24));
t_22 = (!t_25);
}
if (t_22) {
return (-1);
}
void * t_26 = v1->f0;
tn_arr * t_27 = v1->f5;
void * t_28 = f__float_at_fx_playback(t_27, INT64_C(0));
int64_t t_29 = f_data_at(t_26, 1, INT64_C(0), INT64_C(0), t_28, (INT64_C(4) * INT64_C(23)));
tn_arr * t_30 = v1->f4;
int64_t t_31 = (int64_t)2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592667064, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
int32_t t_33 = f__pool_named(v1, t_32);
v4 = t_33;
v5 = (v4 < 0);
if (v5) {
tn_arr * t_34 = v1->f2;
int64_t t_35 = (int64_t)47;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16592667067, t_35, t_34->len);
int64_t t_36 = ((int64_t *)t_34->p)[t_35];
uint8_t t_37 = (t_36 >= INT64_C(8));
if (!t_37) {
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)49;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667067, t_39, t_38->len);
int64_t t_40 = ((int64_t *)t_38->p)[t_39];
t_37 = (v3 > (INT64_C(65536) - t_40));
}
uint8_t t_41 = t_37;
if (!t_41) {
int64_t t_42 = f_used_slots(v1);
t_41 = ((t_42 + v3) > INT64_C(65536));
}
if (t_41) {
return (-1);
}
int64_t t_43 = (int64_t)7;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667068, t_43, v2->len);
int64_t t_44 = ((int64_t *)v2->p)[t_43];
int32_t t_45 = f__lend(v0, v1, 0, (t_44 != INT64_C(0)));
int64_t t_46 = f__ask_fx_playback(v1, 21, v3, ((int64_t)t_45));
if (__builtin_expect((int32_t)t_46 != t_46, 0)) tn_panic(17, 16592667068, t_46, 4);
int32_t t_47; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_46), 1, &t_47), 0)) tn_panic(217, 16592667068, 0, 0);
v6 = t_47;
if ((v6 < 0)) {
f__count_fx_playback(v1, 15);
return (-1);
}
tn_arr * t_48 = v1->f2;
int64_t t_49 = (int64_t)52;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16592667073, t_49, t_48->len);
int64_t t_50 = ((int64_t *)t_48->p)[t_49];
int64_t t_51 = f__ask_fx_playback(v1, 29, ((int64_t)v6), t_50);
int32_t t_52 = f__open_pool(v1, v6, ((int32_t)v3));
v4 = t_52;
} else {
tn_arr * t_53 = v1->f21;
int64_t t_54 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16592667075, t_54, t_53->len);
uint8_t t_55 = ((tn_u8 *)t_53->p)[t_54];
uint8_t t_56 = t_55;
if (!t_56) {
tn_arr * t_57 = v1->f18;
int64_t t_58 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16592667075, t_58, t_57->len);
int32_t t_59 = ((int32_t *)t_57->p)[t_58];
t_56 = (((int64_t)t_59) != v3);
}
uint8_t t_60 = t_56;
if (!t_60) {
tn_arr * t_61 = v1->f19;
int64_t t_62 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16592667075, t_62, t_61->len);
uint8_t t_63 = ((tn_u8 *)t_61->p)[t_62];
int64_t t_64 = (int64_t)7;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667075, t_64, v2->len);
int64_t t_65 = ((int64_t *)v2->p)[t_64];
t_60 = (t_63 != (t_65 != INT64_C(0)));
}
uint8_t t_66 = t_60;
if (!t_66) {
uint8_t t_67 = f__is_alike(v1, v4);
t_66 = (!t_67);
}
if (t_66) {
return (-1);
}
}
tn_arr * t_68 = v1->f2;
int64_t t_69 = (int64_t)51;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 16592667076, t_69, t_68->len);
int64_t t_70 = ((int64_t *)t_68->p)[t_69];
((int64_t *)t_68->p)[t_69] = (t_70 + INT64_C(1));
tn_arr * t_71 = v1->f2;
int64_t t_72 = (int64_t)51;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16592667077, t_72, t_71->len);
int64_t t_73 = ((int64_t *)t_71->p)[t_72];
v7 = t_73;
int32_t t_74 = f__free_source(v1);
v8 = t_74;
int64_t t_75 = v8;
int64_t t_76 = 6;
int64_t t_77 = t_75 * t_76;
int64_t t_78 = INT64_C(0) + t_77;
int64_t t_79 = 5;
int64_t t_80 = INT64_C(0) + t_79;
{
for (v9 = 0; v9 < 6; v9++) {
tn_arr * t_81 = v1->f13;
int32_t t_82; if (__builtin_expect(__builtin_mul_overflow(v8, 6, &t_82), 0)) tn_panic(217, 16592667079, 0, 0);
int32_t t_83; if (__builtin_expect(__builtin_add_overflow(t_82, v9, &t_83), 0)) tn_panic(217, 16592667079, 0, 0);
int64_t t_84 = (int64_t)t_83;
tn_arr * t_85 = v1->f4;
int64_t t_86 = ((int64_t)5 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16592667079, t_86, t_85->len);
int64_t t_87 = ((int64_t *)t_85->p)[t_86];
float t_88 = f_number_gpu(t_87);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_81->len, 0)) tn_panic(1, 16592667079, t_84, t_81->len);
((float *)t_81->p)[t_84] = t_88;
}

}

void * t_89 = v1->f0;
tn_arr * t_90 = v1->f17;
int64_t t_91 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16592667080, t_91, t_90->len);
int32_t t_92 = ((int32_t *)t_90->p)[t_91];
tn_arr * t_93 = v1->f13;
void * t_94 = f__float_at_fx_playback(t_93, (INT64_C(24) * ((int64_t)((int64_t)v8))));
int64_t t_95 = f_data_at(t_89, 22, ((int64_t)t_92), v7, t_94, INT64_C(24));
if ((t_95 == INT64_C(0))) {
f__count_fx_playback(v1, 15);
if (v5) {
tn_arr * t_96 = v1->f17;
int64_t t_97 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)t_96->len, 0)) tn_panic(1, 16592667083, t_97, t_96->len);
int32_t t_98 = ((int32_t *)t_96->p)[t_97];
int64_t t_99 = f__ask_fx_playback(v1, 34, ((int64_t)t_98), INT64_C(0));
tn_arr * t_100 = v1->f2;
int64_t t_101 = (int64_t)49;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16592667084, t_101, t_100->len);
int64_t t_102 = ((int64_t *)t_100->p)[t_101];
tn_arr * t_103 = v1->f18;
int64_t t_104 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16592667084, t_104, t_103->len);
int32_t t_105 = ((int32_t *)t_103->p)[t_104];
((int64_t *)t_100->p)[t_101] = (t_102 - ((int64_t)t_105));
int32_t t_106 = f__order_of(v1, v4);
f__drop_pool(v1, t_106);
}
return (-1);
}
tn_arr * t_107 = v1->f10;
int64_t t_108 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 16592667089, t_108, t_107->len);
((tn_u8 *)t_107->p)[t_108] = 1;
tn_arr * t_109 = v1->f11;
int64_t t_110 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)t_109->len, 0)) tn_panic(1, 16592667090, t_110, t_109->len);
((int32_t *)t_109->p)[t_110] = v4;
tn_arr * t_111 = v1->f12;
int64_t t_112 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_111->len, 0)) tn_panic(1, 16592667091, t_112, t_111->len);
((int64_t *)t_111->p)[t_112] = v7;
tn_arr * t_113 = v1->f14;
int64_t t_114 = (int64_t)v8;
int64_t t_115 = (int64_t)3;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667092, t_115, v2->len);
int64_t t_116 = ((int64_t *)v2->p)[t_115];
uint8_t t_117 = (t_116 != INT64_C(0));
if (t_117) {
int64_t t_118 = (int64_t)5;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667092, t_118, v2->len);
int64_t t_119 = ((int64_t *)v2->p)[t_118];
uint8_t t_120 = (t_119 == INT64_C(0));
if (!t_120) {
int64_t t_121 = (int64_t)4;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v2->len, 0)) tn_panic(1, 16592667092, t_121, v2->len);
int64_t t_122 = ((int64_t *)v2->p)[t_121];
t_120 = (t_122 != INT64_C(0));
}
t_117 = t_120;
}
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_113->len, 0)) tn_panic(1, 16592667092, t_114, t_113->len);
((tn_u8 *)t_113->p)[t_114] = t_117;
int64_t t_123 = f__ask_fx_playback(v1, 2, ((int64_t)v8), INT64_C(0));
return v8;
}
static inline int32_t f__order_of(S_fx_playback_Playback * v0, int32_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)47;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667098, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16592667098, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
tn_arr *r_5 = v0->f15; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_4; v2++) {
int32_t t_6 = ((int32_t *)d_5)[(int64_t)v2];
if ((t_6 == v1)) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_4; v2++) {
tn_arr * t_7 = v0->f15;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667099, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
if ((t_9 == v1)) {
return v2;
}
}

}

return (-1);
}
static inline int32_t f__free_source(S_fx_playback_Playback * v0) {
int32_t v1;
tn_arr *r_1 = v0->f10; int64_t l_1 = r_1 ? r_1->len : 0; void *d_1 = r_1 ? r_1->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 72, l_1), 1), 1, 1.0)) {
for (v1 = 0; v1 < 72; v1++) {
uint8_t t_2 = ((tn_u8 *)d_1)[(int64_t)v1];
if ((!t_2)) {
return v1;
}
}
} else {
for (v1 = 0; v1 < 72; v1++) {
tn_arr * t_3 = v0->f10;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16592667106, t_4, t_3->len);
uint8_t t_5 = ((tn_u8 *)t_3->p)[t_4];
if ((!t_5)) {
return v1;
}
}

}

if (__builtin_expect(!0, 0)) tn_panic(8, 16592667108, 0, 0);
return 0;
}
static inline int32_t f__open_pool(S_fx_playback_Playback * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int64_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
v3 = 0;
tn_arr *r_1 = v0->f17; int64_t l_1 = r_1 ? r_1->len : 0; void *d_1 = r_1 ? r_1->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 8, l_1), 1), 1, 1.0)) {
for (v4 = 0; v4 < 8; v4++) {
int32_t t_2 = ((int32_t *)d_1)[(int64_t)v4];
if ((t_2 < 0)) {
v3 = v4;
break;
}
}
} else {
for (v4 = 0; v4 < 8; v4++) {
tn_arr * t_3 = v0->f17;
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16592667115, t_4, t_3->len);
int32_t t_5 = ((int32_t *)t_3->p)[t_4];
if ((t_5 < 0)) {
v3 = v4;
break;
}
}

}

tn_arr * t_6 = v0->f4;
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592667120, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
v5 = t_8;
tn_arr * t_9 = v0->f2;
int64_t t_10 = (int64_t)47;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667121, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 16592667121, t_11, 4);
v6 = ((int32_t)t_11);
tn_arr * t_12 = v0->f2;
int64_t t_13 = (int64_t)47;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667122, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 16592667122, t_14, 4);
int32_t t_15 = ((int32_t)t_14);
if (__builtin_expect(tn_counts_in(v6, INT64_C(-1), 0, t_15), 1)) {
for (v7 = 0; v7 < t_15; v7++) {
tn_arr * t_16 = v0->f16;
tn_arr * t_17 = v0->f15;
int32_t t_18; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_18), 0)) tn_panic(217, 16592667123, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592667123, t_19, t_17->len);
int32_t t_20 = ((int32_t *)t_17->p)[t_19];
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667123, t_21, t_16->len);
int64_t t_22 = ((int64_t *)t_16->p)[t_21];
int64_t t_23 = f__ask_fx_playback(v0, 36, v5, t_22);
if ((t_23 == INT64_C(0))) {
break;
}
tn_arr * t_24 = v0->f15;
int64_t t_25 = (int64_t)v6;
tn_arr * t_26 = v0->f15;
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_27), 0)) tn_panic(217, 16592667124, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16592667124, t_28, t_26->len);
int32_t t_29 = ((int32_t *)t_26->p)[t_28];
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667124, t_25, t_24->len);
((int32_t *)t_24->p)[t_25] = t_29;
v6 = (v6 - 1);
}
} else {
for (v7 = 0; v7 < t_15; v7++) {
tn_arr * t_30 = v0->f16;
tn_arr * t_31 = v0->f15;
int32_t t_32; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_32), 0)) tn_panic(217, 16592667123, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16592667123, t_33, t_31->len);
int32_t t_34 = ((int32_t *)t_31->p)[t_33];
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592667123, t_35, t_30->len);
int64_t t_36 = ((int64_t *)t_30->p)[t_35];
int64_t t_37 = f__ask_fx_playback(v0, 36, v5, t_36);
if ((t_37 == INT64_C(0))) {
break;
}
tn_arr * t_38 = v0->f15;
int64_t t_39 = (int64_t)v6;
tn_arr * t_40 = v0->f15;
int32_t t_41; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_41), 0)) tn_panic(217, 16592667124, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16592667124, t_42, t_40->len);
int32_t t_43 = ((int32_t *)t_40->p)[t_42];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667124, t_39, t_38->len);
((int32_t *)t_38->p)[t_39] = t_43;
int32_t t_44; if (__builtin_expect(__builtin_sub_overflow(v6, 1, &t_44), 0)) tn_panic(217, 16592667125, 0, 0);
v6 = t_44;
}

}

tn_arr * t_45 = v0->f15;
int64_t t_46 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16592667127, t_46, t_45->len);
((int32_t *)t_45->p)[t_46] = v3;
tn_arr * t_47 = v0->f16;
int64_t t_48 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16592667128, t_48, t_47->len);
((int64_t *)t_47->p)[t_48] = v5;
tn_arr * t_49 = v0->f17;
int64_t t_50 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16592667129, t_50, t_49->len);
((int32_t *)t_49->p)[t_50] = v1;
tn_arr * t_51 = v0->f18;
int64_t t_52 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16592667130, t_52, t_51->len);
((int32_t *)t_51->p)[t_52] = v2;
tn_arr * t_53 = v0->f19;
int64_t t_54 = (int64_t)v3;
tn_arr * t_55 = v0->f3;
int64_t t_56 = (int64_t)7;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16592667131, t_56, t_55->len);
int64_t t_57 = ((int64_t *)t_55->p)[t_56];
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16592667131, t_54, t_53->len);
((tn_u8 *)t_53->p)[t_54] = (t_57 != INT64_C(0));
tn_arr * t_58 = v0->f20;
int64_t t_59 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16592667132, t_59, t_58->len);
((tn_u8 *)t_58->p)[t_59] = 0;
tn_arr * t_60 = v0->f21;
int64_t t_61 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16592667133, t_61, t_60->len);
((tn_u8 *)t_60->p)[t_61] = 0;
tn_arr * t_62 = v0->f22;
int64_t t_63 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16592667134, t_63, t_62->len);
((float *)t_62->p)[t_63] = (0.0f);
int64_t t_64 = v3;
int64_t t_65 = 23;
int64_t t_66 = t_64 * t_65;
int64_t t_67 = INT64_C(0) + t_66;
tn_arr *r_68 = v0->f23; int64_t l_68 = r_68 ? r_68->len : 0; void *d_68 = r_68 ? r_68->p : 0;
tn_arr *r_69 = v0->f5; int64_t l_69 = r_69 ? r_69->len : 0; void *d_69 = r_69 ? r_69->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_67, 0, 23, l_68) && tn_fits(INT64_C(0), 0, 23, l_69), 1), 1, 1.0)) {
for (v8 = 0; v8 < 23; v8++) {
int64_t t_70 = (((int64_t)v3 * (int64_t)23) + (int64_t)v8);
float t_71 = ((float *)d_69)[(int64_t)v8];
((float *)d_68)[t_70] = t_71;
}
} else {
for (v8 = 0; v8 < 23; v8++) {
tn_arr * t_72 = v0->f23;
int64_t t_73 = (((int64_t)v3 * (int64_t)23) + (int64_t)v8);
tn_arr * t_74 = v0->f5;
int64_t t_75 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16592667135, t_75, t_74->len);
float t_76 = ((float *)t_74->p)[t_75];
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)t_72->len, 0)) tn_panic(1, 16592667135, t_73, t_72->len);
((float *)t_72->p)[t_73] = t_76;
}

}

tn_arr * t_77 = v0->f2;
int64_t t_78 = (int64_t)47;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16592667136, t_78, t_77->len);
int64_t t_79 = ((int64_t *)t_77->p)[t_78];
((int64_t *)t_77->p)[t_78] = (t_79 + INT64_C(1));
tn_arr * t_80 = v0->f2;
int64_t t_81 = (int64_t)49;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16592667137, t_81, t_80->len);
int64_t t_82 = ((int64_t *)t_80->p)[t_81];
((int64_t *)t_80->p)[t_81] = (t_82 + ((int64_t)v2));
return v3;
}
static inline uint8_t f__leave_pool(S_fx_playback_Playback * v0, int32_t v1, uint8_t v2) {
tn_arr * t_1 = v0->f17;
tn_arr * t_2 = v0->f11;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592667142, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667142, t_5, t_1->len);
int32_t t_6 = ((int32_t *)t_1->p)[t_5];
tn_arr * t_7 = v0->f12;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667142, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
int64_t t_10 = f_yes_gpu(v2);
int64_t t_11 = f__ask_fx_playback(v0, 24, ((int64_t)t_6), (((int64_t)((uint64_t)t_9 << (1 & 63))) | t_10));
return (t_11 != INT64_C(0));
}
static void f__recover_fx_playback(S_fx_playback_Playback * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int64_t v4;
int32_t v5;
int32_t v6;
float v7;
float v8;
int32_t v9;
v2 = 0;
S_fx_playback_Line * t_1 = v0->f8;
tn_arr * t_2 = t_1->f0;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592667148, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
int32_t t_5 = t_4;
if (__builtin_expect(tn_counts_in(v2, INT64_C(1), 0, t_5), 1)) {
for (v3 = 0; v3 < t_5; v3++) {
tn_arr * t_6 = v0->f11;
S_fx_playback_Line * t_7 = v0->f8;
tn_arr * t_8 = t_7->f2;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667149, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16592667149, t_11, t_6->len);
int32_t t_12 = ((int32_t *)t_6->p)[t_11];
if ((t_12 != v1)) {
v2 = (v2 + 1);
continue;
}
S_fx_playback_Line * t_13 = v0->f8;
tn_arr * t_14 = t_13->f1;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667153, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
v4 = t_16;
S_fx_playback_Line * t_17 = v0->f8;
int32_t t_18 = f__take_fx_playback(t_17, v2);
int32_t t_19 = f__recovered(v0, t_18);
v5 = t_19;
if ((v5 >= 0)) {
S_fx_playback_Line * t_20 = v0->f6;
f__add_fx_playback(t_20, v4, v5, (0.0f), (0.0f));
}
}
} else {
for (v3 = 0; v3 < t_5; v3++) {
tn_arr * t_21 = v0->f11;
S_fx_playback_Line * t_22 = v0->f8;
tn_arr * t_23 = t_22->f2;
int64_t t_24 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16592667149, t_24, t_23->len);
int32_t t_25 = ((int32_t *)t_23->p)[t_24];
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16592667149, t_26, t_21->len);
int32_t t_27 = ((int32_t *)t_21->p)[t_26];
if ((t_27 != v1)) {
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_28), 0)) tn_panic(217, 16592667150, 0, 0);
v2 = t_28;
continue;
}
S_fx_playback_Line * t_29 = v0->f8;
tn_arr * t_30 = t_29->f1;
int64_t t_31 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592667153, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
v4 = t_32;
S_fx_playback_Line * t_33 = v0->f8;
int32_t t_34 = f__take_fx_playback(t_33, v2);
int32_t t_35 = f__recovered(v0, t_34);
v5 = t_35;
if ((v5 >= 0)) {
S_fx_playback_Line * t_36 = v0->f6;
f__add_fx_playback(t_36, v4, v5, (0.0f), (0.0f));
}
}

}

v2 = 0;
S_fx_playback_Line * t_37 = v0->f9;
tn_arr * t_38 = t_37->f0;
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667158, t_39, t_38->len);
int32_t t_40 = ((int32_t *)t_38->p)[t_39];
int32_t t_41 = t_40;
if (__builtin_expect(tn_counts_in(v2, INT64_C(1), 0, t_41), 1)) {
for (v6 = 0; v6 < t_41; v6++) {
tn_arr * t_42 = v0->f11;
S_fx_playback_Line * t_43 = v0->f9;
tn_arr * t_44 = t_43->f2;
int64_t t_45 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16592667159, t_45, t_44->len);
int32_t t_46 = ((int32_t *)t_44->p)[t_45];
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16592667159, t_47, t_42->len);
int32_t t_48 = ((int32_t *)t_42->p)[t_47];
if ((t_48 != v1)) {
v2 = (v2 + 1);
continue;
}
S_fx_playback_Line * t_49 = v0->f9;
tn_arr * t_50 = t_49->f3;
int64_t t_51 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16592667163, t_51, t_50->len);
float t_52 = ((float *)t_50->p)[t_51];
v7 = t_52;
S_fx_playback_Line * t_53 = v0->f9;
tn_arr * t_54 = t_53->f4;
int64_t t_55 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 16592667164, t_55, t_54->len);
float t_56 = ((float *)t_54->p)[t_55];
v8 = t_56;
S_fx_playback_Line * t_57 = v0->f9;
int32_t t_58 = f__take_fx_playback(t_57, v2);
int32_t t_59 = f__recovered(v0, t_58);
v9 = t_59;
if ((v9 >= 0)) {
S_fx_playback_Line * t_60 = v0->f7;
f__add_fx_playback(t_60, INT64_C(0), v9, v7, v8);
}
}
} else {
for (v6 = 0; v6 < t_41; v6++) {
tn_arr * t_61 = v0->f11;
S_fx_playback_Line * t_62 = v0->f9;
tn_arr * t_63 = t_62->f2;
int64_t t_64 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 16592667159, t_64, t_63->len);
int32_t t_65 = ((int32_t *)t_63->p)[t_64];
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16592667159, t_66, t_61->len);
int32_t t_67 = ((int32_t *)t_61->p)[t_66];
if ((t_67 != v1)) {
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_68), 0)) tn_panic(217, 16592667160, 0, 0);
v2 = t_68;
continue;
}
S_fx_playback_Line * t_69 = v0->f9;
tn_arr * t_70 = t_69->f3;
int64_t t_71 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16592667163, t_71, t_70->len);
float t_72 = ((float *)t_70->p)[t_71];
v7 = t_72;
S_fx_playback_Line * t_73 = v0->f9;
tn_arr * t_74 = t_73->f4;
int64_t t_75 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16592667164, t_75, t_74->len);
float t_76 = ((float *)t_74->p)[t_75];
v8 = t_76;
S_fx_playback_Line * t_77 = v0->f9;
int32_t t_78 = f__take_fx_playback(t_77, v2);
int32_t t_79 = f__recovered(v0, t_78);
v9 = t_79;
if ((v9 >= 0)) {
S_fx_playback_Line * t_80 = v0->f7;
f__add_fx_playback(t_80, INT64_C(0), v9, v7, v8);
}
}

}

}
static inline int32_t f__recovered(S_fx_playback_Playback * v0, int32_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f10;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667171, t_2, t_1->len);
((tn_u8 *)t_1->p)[t_2] = 0;
int32_t t_3;
tn_arr * t_4 = v0->f14;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667172, t_5, t_4->len);
uint8_t t_6 = ((tn_u8 *)t_4->p)[t_5];
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
int64_t t_8 = f__start_fx_playback(v0, 1, v1, (INT64_C(24) * ((int64_t)((int64_t)v1))));
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 16592667172, t_8, 4);
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_8), 1, &t_9), 0)) tn_panic(217, 16592667172, 0, 0);
t_3 = t_9;
break;
}
default: {
t_3 = (-1);
break;
}
}
v2 = t_3;
int32_t t_10;
uint8_t t_11 = (v2 >= 0);
switch (t_11) {
case INT64_C(1):
{
t_10 = 26;
break;
}
default: {
t_10 = 27;
break;
}
}
f__count_fx_playback(v0, t_10);
return v2;
}
static inline int64_t f__start_fx_playback(S_fx_playback_Playback * v0, int32_t v1, int32_t v2, int64_t v3) {
void * t_1 = v0->f0;
tn_arr * t_2 = v0->f13;
void * t_3 = f__float_at_fx_playback(t_2, v3);
int64_t t_4 = f_data_at(t_1, 4, ((int64_t)v1), ((int64_t)v2), t_3, INT64_C(24));
return t_4;
}
static inline uint8_t f__end_key(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int64_t v2) {
int32_t v3;
int32_t v4;
S_fx_playback_Line * t_1 = v1->f8;
int32_t t_2 = f__find_fx_playback(t_1, v2);
v3 = t_2;
if ((v3 >= 0)) {
S_fx_playback_Line * t_3 = v1->f8;
tn_arr * t_4 = t_3->f2;
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667185, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
uint8_t t_7 = f__leave_pool(v1, t_6, 1);
if ((!t_7)) {
return 0;
}
tn_arr * t_8 = v1->f10;
S_fx_playback_Line * t_9 = v1->f8;
int32_t t_10 = f__take_fx_playback(t_9, v3);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667186, t_11, t_8->len);
((tn_u8 *)t_8->p)[t_11] = 0;
}
S_fx_playback_Line * t_12 = v1->f6;
int32_t t_13 = f__find_fx_playback(t_12, v2);
v4 = t_13;
if ((v4 >= 0)) {
S_fx_playback_Line * t_14 = v1->f6;
int32_t t_15 = f__take_fx_playback(t_14, v4);
f__retire_fx_playback(v0, v1, t_15, 1);
}
return 1;
}
static inline uint8_t f__play_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int64_t v2) {
uint8_t v3;
float v4;
tn_arr * v5;
uint8_t v6;
int32_t v7;
tn_arr * t_1 = v1->f4;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667194, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
f__count_fx_playback(v1, 4);
return 0;
}
v3 = (v2 == INT64_C(0));
tn_arr * t_4 = v1->f4;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667199, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
float t_7 = f_number_gpu(t_6);
v4 = t_7;
uint8_t t_8 = v3;
if (t_8) {
uint8_t t_9 = ((uint8_t)tn_lt_f32((0.0f), v4));
if (t_9) {
t_9 = (v4 <= (60.0f));
}
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
int32_t t_11 = f__all_fx_playback(v1);
uint8_t t_12 = (t_11 >= 64);
if (t_12) {
uint8_t t_13 = v3;
if (!t_13) {
S_fx_playback_Line * t_14 = v1->f6;
int32_t t_15 = f__find_fx_playback(t_14, v2);
uint8_t t_16 = (t_15 < 0);
if (t_16) {
S_fx_playback_Line * t_17 = v1->f8;
int32_t t_18 = f__find_fx_playback(t_17, v2);
t_16 = (t_18 < 0);
}
t_13 = t_16;
}
t_12 = t_13;
}
t_10 = t_12;
}
if (t_10) {
f__count_fx_playback(v1, 5);
return 0;
}
tn_arr * t_19 = v1->f3;
v5 = t_19;
void * t_20 = v1->f0;
int64_t t_21 = f_answer_gpu(t_20, 0, INT64_C(0), INT64_C(0), v5, (INT64_C(8) * INT64_C(12)));
if ((t_21 == INT64_C(0))) {
f__count_fx_playback(v1, 6);
return 0;
}
tn_arr * t_22 = v1->f2;
int64_t t_23 = (int64_t)53;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16592667209, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
v6 = (t_24 != INT64_C(0));
tn_arr * t_25 = v1->f4;
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16592667210, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
uint8_t t_28 = (t_27 != INT64_C(0));
if (t_28) {
t_28 = (!v6);
}
uint8_t t_29 = t_28;
if (t_29) {
tn_arr * t_30 = v1->f2;
int64_t t_31 = (int64_t)54;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592667210, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
t_29 = (t_32 == INT64_C(0));
}
if (t_29) {
int32_t t_33 = f__start_pooled(v0, v1);
v7 = t_33;
if ((v7 >= 0)) {
uint8_t t_34 = (!v3);
if (t_34) {
uint8_t t_35 = f__end_key(v0, v1, v2);
t_34 = (!t_35);
}
if (t_34) {
uint8_t t_36 = f__leave_pool(v1, v7, 1);
tn_arr * t_37 = v1->f10;
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16592667215, t_38, t_37->len);
((tn_u8 *)t_37->p)[t_38] = 0;
f__count_fx_playback(v1, 6);
return 0;
}
if (v3) {
f__count_fx_playback(v1, 7);
}
S_fx_playback_Line * t_39;
uint8_t t_40 = v3;
switch (t_40) {
case INT64_C(1):
{
S_fx_playback_Line * t_41 = v1->f9;
t_39 = t_41;
break;
}
default: {
S_fx_playback_Line * t_42 = v1->f8;
t_39 = t_42;
break;
}
}
f__add_fx_playback(t_39, v2, v7, (0.0f), v4);
f__count_fx_playback(v1, 0);
f__count_fx_playback(v1, 12);
return 1;
}
f__count_fx_playback(v1, 13);
}
uint8_t t_43 = f__play_alone(v0, v1, v2, v4, v6);
return t_43;
}
static inline uint8_t f__play_alone(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int64_t v2, float v3, uint8_t v4) {
tn_arr * v5;
int32_t v6;
int32_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
tn_arr * t_1 = v1->f3;
v5 = t_1;
int32_t t_2;
uint8_t t_3 = v4;
switch (t_3) {
case INT64_C(1):
{
t_2 = (1 | 2);
break;
}
default: {
t_2 = 0;
break;
}
}
v6 = t_2;
tn_arr * t_4 = v1->f4;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16592667234, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if ((t_6 != INT64_C(0))) {
tn_arr * t_7 = v1->f4;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667235, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
int32_t t_10 = f__pool_named(v1, t_9);
v7 = t_10;
uint8_t t_11 = (v7 >= 0);
if (t_11) {
tn_arr * t_12 = v1->f21;
int64_t t_13 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667236, t_13, t_12->len);
uint8_t t_14 = ((tn_u8 *)t_12->p)[t_13];
t_11 = t_14;
}
if (t_11) {
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667237, t_15, v5->len);
int64_t t_16 = ((int64_t *)v5->p)[t_15];
uint8_t t_17 = (t_16 == INT64_C(0));
if (!t_17) {
uint8_t t_18 = (!v4);
if (t_18) {
int64_t t_19 = (int64_t)5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667237, t_19, v5->len);
int64_t t_20 = ((int64_t *)v5->p)[t_19];
t_18 = (t_20 != INT64_C(0));
}
uint8_t t_21 = t_18;
if (t_21) {
int64_t t_22 = (int64_t)4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667237, t_22, v5->len);
int64_t t_23 = ((int64_t *)v5->p)[t_22];
t_21 = (t_23 == INT64_C(0));
}
t_17 = t_21;
}
if (t_17) {
f__count_fx_playback(v1, 17);
return 0;
}
v6 = (v6 | 1);
}
}
int32_t t_24;
uint8_t t_25 = ((v6 & 1) != 0);
switch (t_25) {
case INT64_C(1):
{
t_24 = 0;
break;
}
default: {
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667244, t_26, v5->len);
int64_t t_27 = ((int64_t *)v5->p)[t_26];
if (__builtin_expect((int32_t)t_27 != t_27, 0)) tn_panic(17, 16592667244, t_27, 4);
t_24 = ((int32_t)t_27);
break;
}
}
uint8_t t_28 = f__chooses_gpu(v0, v1, t_24);
v8 = t_28;
uint8_t t_29 = v8;
if (t_29) {
int64_t t_30 = f_used_slots(v1);
int64_t t_31 = (int64_t)2;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667245, t_31, v5->len);
int64_t t_32 = ((int64_t *)v5->p)[t_31];
t_29 = ((t_30 + t_32) > INT64_C(65536));
}
if (t_29) {
int64_t t_33 = (int64_t)3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667247, t_33, v5->len);
int64_t t_34 = ((int64_t *)v5->p)[t_33];
uint8_t t_35 = (t_34 == INT64_C(0));
if (!t_35) {
int64_t t_36 = (int64_t)4;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667247, t_36, v5->len);
int64_t t_37 = ((int64_t *)v5->p)[t_36];
t_35 = (t_37 == INT64_C(0));
}
if (t_35) {
f__count_fx_playback(v1, 17);
return 0;
}
v6 = (1 | 4);
f__count_fx_playback(v1, 16);
v8 = 0;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)55;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667255, t_39, t_38->len);
int64_t t_40 = ((int64_t *)t_38->p)[t_39];
if (((t_40 & INT64_C(1)) == INT64_C(0))) {
tn_arr * t_41 = v1->f2;
int64_t t_42 = (int64_t)55;
tn_arr * t_43 = v1->f2;
int64_t t_44 = (int64_t)55;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16592667256, t_44, t_43->len);
int64_t t_45 = ((int64_t *)t_43->p)[t_44];
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16592667256, t_42, t_41->len);
((int64_t *)t_41->p)[t_42] = (t_45 | INT64_C(1));
int64_t t_46 = f__ask_fx_playback(v1, 3, INT64_C(0), INT64_C(0));
}
if (v8) {
int64_t t_47 = (int64_t)6;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667259, t_47, v5->len);
int64_t t_48 = ((int64_t *)v5->p)[t_47];
int64_t t_49 = (int64_t)7;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v5->len, 0)) tn_panic(1, 16592667259, t_49, v5->len);
int64_t t_50 = ((int64_t *)v5->p)[t_49];
int32_t t_51 = f__lend(v0, v1, (t_48 != INT64_C(0)), (t_50 != INT64_C(0)));
v6 = (v6 | t_51);
}
v9 = (72 - 1);
int64_t t_52 = v9;
int64_t t_53 = 6;
int64_t t_54 = t_52 * t_53;
int64_t t_55 = INT64_C(0) + t_54;
int64_t t_56 = 5;
int64_t t_57 = INT64_C(0) + t_56;
{
for (v10 = 0; v10 < 6; v10++) {
tn_arr * t_58 = v1->f13;
int64_t t_59 = (((int64_t)v9 * (int64_t)6) + (int64_t)v10);
tn_arr * t_60 = v1->f4;
int64_t t_61 = ((int64_t)5 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16592667261, t_61, t_60->len);
int64_t t_62 = ((int64_t *)t_60->p)[t_61];
float t_63 = f_number_gpu(t_62);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16592667261, t_59, t_58->len);
((float *)t_58->p)[t_59] = t_63;
}

}

int64_t t_64 = f__start_fx_playback(v1, v6, (-1), (INT64_C(24) * ((int64_t)((int64_t)v9))));
if (__builtin_expect((int32_t)t_64 != t_64, 0)) tn_panic(17, 16592667262, t_64, 4);
int32_t t_65; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_64), 1, &t_65), 0)) tn_panic(217, 16592667262, 0, 0);
v11 = t_65;
if ((v11 < 0)) {
f__count_fx_playback(v1, 6);
return 0;
}
tn_arr * t_66 = v1->f2;
int64_t t_67 = (int64_t)52;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)t_66->len, 0)) tn_panic(1, 16592667267, t_67, t_66->len);
int64_t t_68 = ((int64_t *)t_66->p)[t_67];
int64_t t_69 = f__ask_fx_playback(v1, 8, ((int64_t)v11), t_68);
if ((v2 == INT64_C(0))) {
S_fx_playback_Line * t_70 = v1->f7;
f__add_fx_playback(t_70, INT64_C(0), v11, (0.0f), v3);
f__count_fx_playback(v1, 7);
} else {
uint8_t t_71 = f__end_key(v0, v1, v2);
if ((!t_71)) {
int64_t t_72 = f__ask_fx_playback(v1, 19, ((int64_t)v11), INT64_C(1));
f__count_fx_playback(v1, 6);
return 0;
}
S_fx_playback_Line * t_73 = v1->f6;
f__add_fx_playback(t_73, v2, v11, (0.0f), (0.0f));
}
f__count_fx_playback(v1, 0);
return 1;
}
static inline uint8_t f__change_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, uint8_t v2, int64_t v3, void * v4) {
uint8_t v5;
uint8_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
uint8_t v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
if ((v3 == INT64_C(0))) {
f__count_fx_playback(v1, 5);
uint8_t t_2 = 0;
tn_release(mark); tn_del_out(dr_1); return t_2;
}
v5 = (v2 == 2);
v6 = (v2 == 4);
int32_t t_3;
uint8_t t_4 = v5;
switch (t_4) {
case INT64_C(1):
{
t_3 = 1;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = v6;
switch (t_6) {
case INT64_C(1):
{
t_5 = 3;
break;
}
default: {
t_5 = 2;
break;
}
}
t_3 = t_5;
break;
}
}
v7 = t_3;
S_fx_playback_Line * t_7 = v1->f8;
int32_t t_8 = f__find_fx_playback(t_7, v3);
v8 = t_8;
if ((v8 >= 0)) {
S_fx_playback_Line * t_9 = v1->f8;
tn_arr * t_10 = t_9->f2;
int64_t t_11 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592667294, t_11, t_10->len);
int32_t t_12 = ((int32_t *)t_10->p)[t_11];
v9 = t_12;
tn_arr * t_13 = v1->f11;
int64_t t_14 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667295, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
v10 = t_15;
tn_arr * t_16 = v1->f21;
int64_t t_17 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667296, t_17, t_16->len);
uint8_t t_18 = ((tn_u8 *)t_16->p)[t_17];
uint8_t t_19 = t_18;
if (!t_19) {
uint8_t t_20 = f_healthy_gpu(v0);
t_19 = (!t_20);
}
v11 = t_19;
if (v5) {
tn_arr * t_21 = tn_del_arr_fill(6, &(float){ (0.0f) }, 4, 5161, 16592667298);
v12 = t_21;
void * t_22 = f__float_at_fx_playback(v12, INT64_C(0));
f__bring_fx_playback(t_22, v4, INT64_C(24));
uint8_t t_23 = v11;
if (t_23) {
S_vectors_Vec t_24 = f__at_fx_playback(v12, 0);
uint8_t t_25 = f_is_finite_fx_backend(t_24);
uint8_t t_26 = t_25;
if (t_26) {
S_vectors_Vec t_27 = f__at_fx_playback(v12, 3);
uint8_t t_28 = f_is_finite_fx_backend(t_27);
t_26 = t_28;
}
t_23 = (!t_26);
}
if (t_23) {
uint8_t t_29 = 0;
tn_release(mark); tn_del_out(dr_1); return t_29;
}
uint8_t t_30 = (!v11);
if (t_30) {
void * t_31 = v1->f0;
tn_arr * t_32 = v1->f17;
int64_t t_33 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16592667302, t_33, t_32->len);
int32_t t_34 = ((int32_t *)t_32->p)[t_33];
tn_arr * t_35 = v1->f12;
int64_t t_36 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16592667302, t_36, t_35->len);
int64_t t_37 = ((int64_t *)t_35->p)[t_36];
int64_t t_38 = f_data_at(t_31, 23, ((int64_t)t_34), t_37, v4, INT64_C(24));
t_30 = (t_38 == INT64_C(0));
}
if (t_30) {
f__count_fx_playback(v1, 6);
uint8_t t_39 = 0;
tn_release(mark); tn_del_out(dr_1); return t_39;
}
int64_t l_40 = v12->len; void *d_40 = (void *)v12->p;
int64_t t_41 = v9;
int64_t t_42 = 6;
int64_t t_43 = t_41 * t_42;
int64_t t_44 = INT64_C(0) + t_43;
tn_arr *r_45 = v1->f13; int64_t l_45 = r_45 ? r_45->len : 0; void *d_45 = r_45 ? r_45->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_43 == (int32_t)t_43 && tn_fits_int(t_44, 0, 6) && tn_fits(t_44, 0, 6, l_45) && tn_fits(INT64_C(0), 0, 6, l_40), 1), 1, 1.0)) {
for (v13 = 0; v13 < 6; v13++) {
int64_t t_46 = (((int64_t)v9 * (int64_t)6) + (int64_t)v13);
float t_47 = ((float *)d_40)[(int64_t)v13];
((float *)d_45)[t_46] = t_47;
}
} else {
for (v13 = 0; v13 < 6; v13++) {
tn_arr * t_48 = v1->f13;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v9, 6, &t_49), 0)) tn_panic(217, 16592667306, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, v13, &t_50), 0)) tn_panic(217, 16592667306, 0, 0);
int64_t t_51 = (int64_t)t_50;
int64_t t_52 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_40, 0)) tn_panic(1, 16592667306, t_52, l_40);
float t_53 = ((float *)d_40)[t_52];
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16592667306, t_51, t_48->len);
((float *)t_48->p)[t_51] = t_53;
}

}

} else {
uint8_t t_54 = (!v11);
if (t_54) {
uint8_t t_55 = f__leave_pool(v1, v9, v6);
t_54 = (!t_55);
}
if (t_54) {
f__count_fx_playback(v1, 6);
uint8_t t_56 = 0;
tn_release(mark); tn_del_out(dr_1); return t_56;
}
tn_arr * t_57 = v1->f10;
S_fx_playback_Line * t_58 = v1->f8;
int32_t t_59 = f__take_fx_playback(t_58, v8);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16592667312, t_60, t_57->len);
((tn_u8 *)t_57->p)[t_60] = 0;
}
f__count_fx_playback(v1, v7);
uint8_t t_61 = 1;
tn_release(mark); tn_del_out(dr_1); return t_61;
}
S_fx_playback_Line * t_62 = v1->f6;
int32_t t_63 = f__find_fx_playback(t_62, v3);
v14 = t_63;
if ((v14 < 0)) {
f__count_fx_playback(v1, 4);
uint8_t t_64 = 0;
tn_release(mark); tn_del_out(dr_1); return t_64;
}
if (v5) {
void * t_65 = v1->f0;
S_fx_playback_Line * t_66 = v1->f6;
tn_arr * t_67 = t_66->f2;
int64_t t_68 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16592667322, t_68, t_67->len);
int32_t t_69 = ((int32_t *)t_67->p)[t_68];
int64_t t_70 = f_data_at(t_65, 13, ((int64_t)t_69), INT64_C(0), v4, INT64_C(24));
} else {
S_fx_playback_Line * t_71 = v1->f6;
int32_t t_72 = f__take_fx_playback(t_71, v14);
f__retire_fx_playback(v0, v1, t_72, v6);
}
f__count_fx_playback(v1, v7);
uint8_t t_73 = 1;
tn_release(mark); tn_del_out(dr_1); return t_73;
}
static void f__advance_fx_playback(S_fx_playback_Playback * v0, int32_t v1, int64_t v2, float v3) {
uint8_t v4;
int64_t t_1 = f__ask_fx_playback(v0, 9, ((int64_t)v1), INT64_C(0));
if ((t_1 != INT64_C(0))) {
f__count_fx_playback(v0, 25);
}
int64_t t_2 = f__ask_fx_playback(v0, 10, ((int64_t)v1), v2);
int64_t t_3 = f__ask_fx_playback(v0, 11, ((int64_t)v1), INT64_C(0));
uint8_t t_4 = f__is_shown(v0, v1);
if ((!t_4)) {
return;
}
int64_t t_5 = f__bits_fx_playback(v3);
int64_t t_6 = f__ask_fx_playback(v0, 12, ((int64_t)v1), t_5);
v4 = (t_6 != INT64_C(0));
int64_t t_7 = f__ask_fx_playback(v0, 5, ((int64_t)v1), INT64_C(0));
if (((t_7 & INT64_C(16)) != INT64_C(0))) {
f__count_fx_playback(v0, 24);
}
if ((!v4)) {
f__count_fx_playback(v0, 6);
}
}
static inline uint8_t f__is_shown(S_fx_playback_Playback * v0, int32_t v1) {
int64_t t_1 = f__ask_fx_playback(v0, 5, ((int64_t)v1), INT64_C(0));
return ((t_1 & (INT64_C(2) | INT64_C(32))) == INT64_C(2));
}
static void f__update_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, float v2, uint8_t v3) {
S_fx_playback_Line * v4;
int32_t v5;
int64_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
S_fx_playback_Line * v10;
int32_t v11;
int32_t v12;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
if (v3) {
S_fx_playback_Line * t_2 = v1->f6;
S_fx_playback_Line * t_3 = v1->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 16592667344);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 16592667344);
#endif
((S_fx_playback_Line * *)t_4->p)[0] = t_2;
((S_fx_playback_Line * *)t_4->p)[1] = t_3;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v4 = ((S_fx_playback_Line * *)t_5->p)[it_5];
tn_arr * t_7 = v4->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667345, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int32_t t_10 = t_9;
{
for (v5 = 0; v5 < t_10; v5++) {
tn_arr * t_11 = v4->f2;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667345, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
int64_t t_14 = f__ask_fx_playback(v1, 14, ((int64_t)t_13), INT64_C(0));
}

}

}


}
uint8_t t_15 = (v2 >= (0.0f));
if (t_15) {
t_15 = (v2 <= (0.1f));
}
if ((!t_15)) {
f__count_fx_playback(v1, 6);
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int64_t t_16 = f__bits_fx_playback(v2);
int64_t t_17 = f__ask_fx_playback(v1, 35, t_16, INT64_C(0));
v6 = t_17;
S_fx_playback_Line * t_18 = v1->f6;
tn_arr * t_19 = t_18->f0;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16592667353, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int32_t t_22 = t_21;
{
for (v7 = 0; v7 < t_22; v7++) {
S_fx_playback_Line * t_23 = v1->f6;
tn_arr * t_24 = t_23->f2;
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667353, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
f__advance_fx_playback(v1, t_26, v6, v2);
}

}

v8 = 0;
S_fx_playback_Line * t_27 = v1->f7;
tn_arr * t_28 = t_27->f0;
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16592667355, t_29, t_28->len);
int32_t t_30 = ((int32_t *)t_28->p)[t_29];
int32_t t_31 = t_30;
if (__builtin_expect(tn_counts_in(v8, INT64_C(1), 0, t_31), 1)) {
for (v9 = 0; v9 < t_31; v9++) {
S_fx_playback_Line * t_32 = v1->f7;
tn_arr * t_33 = t_32->f3;
int64_t t_34 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16592667356, t_34, t_33->len);
float t_35 = ((float *)t_33->p)[t_34];
S_fx_playback_Line * t_36 = v1->f7;
tn_arr * t_37 = t_36->f4;
int64_t t_38 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16592667356, t_38, t_37->len);
float t_39 = ((float *)t_37->p)[t_38];
if (((t_35 + v2) >= t_39)) {
S_fx_playback_Line * t_40 = v1->f7;
int32_t t_41 = f__take_fx_playback(t_40, v8);
f__retire_fx_playback(v0, v1, t_41, 1);
f__count_fx_playback(v1, 8);
continue;
}
S_fx_playback_Line * t_42 = v1->f7;
tn_arr * t_43 = t_42->f2;
int64_t t_44 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16592667361, t_44, t_43->len);
int32_t t_45 = ((int32_t *)t_43->p)[t_44];
f__advance_fx_playback(v1, t_45, v6, v2);
S_fx_playback_Line * t_46 = v1->f7;
tn_arr * t_47 = t_46->f3;
int64_t t_48 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16592667362, t_48, t_47->len);
float t_49 = ((float *)t_47->p)[t_48];
((float *)t_47->p)[t_48] = (t_49 + v2);
v8 = (v8 + 1);
}
} else {
for (v9 = 0; v9 < t_31; v9++) {
S_fx_playback_Line * t_50 = v1->f7;
tn_arr * t_51 = t_50->f3;
int64_t t_52 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16592667356, t_52, t_51->len);
float t_53 = ((float *)t_51->p)[t_52];
S_fx_playback_Line * t_54 = v1->f7;
tn_arr * t_55 = t_54->f4;
int64_t t_56 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16592667356, t_56, t_55->len);
float t_57 = ((float *)t_55->p)[t_56];
if (((t_53 + v2) >= t_57)) {
S_fx_playback_Line * t_58 = v1->f7;
int32_t t_59 = f__take_fx_playback(t_58, v8);
f__retire_fx_playback(v0, v1, t_59, 1);
f__count_fx_playback(v1, 8);
continue;
}
S_fx_playback_Line * t_60 = v1->f7;
tn_arr * t_61 = t_60->f2;
int64_t t_62 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16592667361, t_62, t_61->len);
int32_t t_63 = ((int32_t *)t_61->p)[t_62];
f__advance_fx_playback(v1, t_63, v6, v2);
S_fx_playback_Line * t_64 = v1->f7;
tn_arr * t_65 = t_64->f3;
int64_t t_66 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 16592667362, t_66, t_65->len);
float t_67 = ((float *)t_65->p)[t_66];
((float *)t_65->p)[t_66] = (t_67 + v2);
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_68), 0)) tn_panic(217, 16592667363, 0, 0);
v8 = t_68;
}

}

v8 = 0;
S_fx_playback_Line * t_69 = v1->f9;
v10 = t_69;
tn_arr * t_70 = v10->f0;
int64_t t_71 = (int64_t)0;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16592667367, t_71, t_70->len);
int32_t t_72 = ((int32_t *)t_70->p)[t_71];
int32_t t_73 = t_72;
if (__builtin_expect(tn_counts_in(v8, INT64_C(1), 0, t_73), 1)) {
for (v11 = 0; v11 < t_73; v11++) {
tn_arr * t_74 = v10->f3;
int64_t t_75 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16592667368, t_75, t_74->len);
float t_76 = ((float *)t_74->p)[t_75];
tn_arr * t_77 = v10->f4;
int64_t t_78 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16592667368, t_78, t_77->len);
float t_79 = ((float *)t_77->p)[t_78];
if (((t_76 + v2) >= t_79)) {
tn_arr * t_80 = v10->f2;
int64_t t_81 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16592667369, t_81, t_80->len);
int32_t t_82 = ((int32_t *)t_80->p)[t_81];
uint8_t t_83 = f__leave_pool(v1, t_82, 1);
if (t_83) {
tn_arr * t_84 = v1->f10;
int32_t t_85 = f__take_fx_playback(v10, v8);
int64_t t_86 = (int64_t)t_85;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_84->len, 0)) tn_panic(1, 16592667370, t_86, t_84->len);
((tn_u8 *)t_84->p)[t_86] = 0;
f__count_fx_playback(v1, 8);
f__count_fx_playback(v1, 14);
continue;
}
f__count_fx_playback(v1, 15);
} else {
tn_arr * t_87 = v10->f3;
int64_t t_88 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 16592667376, t_88, t_87->len);
float t_89 = ((float *)t_87->p)[t_88];
((float *)t_87->p)[t_88] = (t_89 + v2);
}
v8 = (v8 + 1);
}
} else {
for (v11 = 0; v11 < t_73; v11++) {
tn_arr * t_90 = v10->f3;
int64_t t_91 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16592667368, t_91, t_90->len);
float t_92 = ((float *)t_90->p)[t_91];
tn_arr * t_93 = v10->f4;
int64_t t_94 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_93->len, 0)) tn_panic(1, 16592667368, t_94, t_93->len);
float t_95 = ((float *)t_93->p)[t_94];
if (((t_92 + v2) >= t_95)) {
tn_arr * t_96 = v10->f2;
int64_t t_97 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)t_96->len, 0)) tn_panic(1, 16592667369, t_97, t_96->len);
int32_t t_98 = ((int32_t *)t_96->p)[t_97];
uint8_t t_99 = f__leave_pool(v1, t_98, 1);
if (t_99) {
tn_arr * t_100 = v1->f10;
int32_t t_101 = f__take_fx_playback(v10, v8);
int64_t t_102 = (int64_t)t_101;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16592667370, t_102, t_100->len);
((tn_u8 *)t_100->p)[t_102] = 0;
f__count_fx_playback(v1, 8);
f__count_fx_playback(v1, 14);
continue;
}
f__count_fx_playback(v1, 15);
} else {
tn_arr * t_103 = v10->f3;
int64_t t_104 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16592667376, t_104, t_103->len);
float t_105 = ((float *)t_103->p)[t_104];
((float *)t_103->p)[t_104] = (t_105 + v2);
}
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_106), 0)) tn_panic(217, 16592667377, 0, 0);
v8 = t_106;
}

}

f__collect_fx_playback(v0, v1);
v8 = 0;
tn_arr * t_107 = v1->f2;
int64_t t_108 = (int64_t)47;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 16592667381, t_108, t_107->len);
int64_t t_109 = ((int64_t *)t_107->p)[t_108];
if (__builtin_expect((int32_t)t_109 != t_109, 0)) tn_panic(17, 16592667381, t_109, 4);
int32_t t_110 = ((int32_t)t_109);
if (__builtin_expect(tn_counts_in(v8, INT64_C(1), 0, t_110), 1)) {
for (v12 = 0; v12 < t_110; v12++) {
tn_arr * t_111 = v1->f15;
int64_t t_112 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_111->len, 0)) tn_panic(1, 16592667382, t_112, t_111->len);
int32_t t_113 = ((int32_t *)t_111->p)[t_112];
uint8_t t_114 = f__update_pool(v0, v1, t_113, v6, v2);
if (t_114) {
v8 = (v8 + 1);
} else {
f__drop_pool(v1, v8);
}
}
} else {
for (v12 = 0; v12 < t_110; v12++) {
tn_arr * t_115 = v1->f15;
int64_t t_116 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)t_115->len, 0)) tn_panic(1, 16592667382, t_116, t_115->len);
int32_t t_117 = ((int32_t *)t_115->p)[t_116];
uint8_t t_118 = f__update_pool(v0, v1, t_117, v6, v2);
if (t_118) {
int32_t t_119; if (__builtin_expect(__builtin_add_overflow(v8, 1, &t_119), 0)) tn_panic(217, 16592667382, 0, 0);
v8 = t_119;
} else {
f__drop_pool(v1, v8);
}
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f__update_pool(S_gpu_Gpu * v0, S_fx_playback_Playback * v1, int32_t v2, int64_t v3, float v4) {
int32_t v5;
uint8_t v6;
tn_arr * t_1 = v1->f17;
int64_t t_2 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667388, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
v5 = t_3;
int64_t t_4 = f__ask_fx_playback(v1, 28, ((int64_t)v5), v3);
tn_arr * t_5 = v1->f21;
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592667390, t_6, t_5->len);
uint8_t t_7 = ((tn_u8 *)t_5->p)[t_6];
uint8_t t_8 = t_7;
if (!t_8) {
uint8_t t_9 = f_healthy_gpu(v0);
t_8 = (!t_9);
}
v6 = t_8;
if ((!v6)) {
int64_t t_10 = f__ask_fx_playback(v1, 26, ((int64_t)v5), INT64_C(0));
uint8_t t_11 = (t_10 == INT64_C(0));
if (t_11) {
int64_t t_12 = f__ask_fx_playback(v1, 27, ((int64_t)v5), INT64_C(0));
t_11 = (t_12 == INT64_C(0));
}
if (t_11) {
tn_arr * t_13 = v1->f20;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667393, t_14, t_13->len);
((tn_u8 *)t_13->p)[t_14] = 0;
tn_arr * t_15 = v1->f22;
int64_t t_16 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592667394, t_16, t_15->len);
float t_17 = ((float *)t_15->p)[t_16];
((float *)t_15->p)[t_16] = (t_17 + v4);
tn_arr * t_18 = v1->f22;
int64_t t_19 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16592667395, t_19, t_18->len);
float t_20 = ((float *)t_18->p)[t_19];
if ((t_20 < (5.0f))) {
return 1;
}
f__retire_pool(v0, v1, v2);
f__count_fx_playback(v1, 18);
return 0;
}
tn_arr * t_21 = v1->f22;
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16592667400, t_22, t_21->len);
((float *)t_21->p)[t_22] = (0.0f);
tn_arr * t_23 = v1->f20;
int64_t t_24 = (int64_t)v2;
int64_t t_25 = f__bits_fx_playback(v4);
int64_t t_26 = f__ask_fx_playback(v1, 25, ((int64_t)v5), t_25);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16592667401, t_24, t_23->len);
((tn_u8 *)t_23->p)[t_24] = (t_26 != INT64_C(0));
tn_arr * t_27 = v1->f20;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16592667402, t_28, t_27->len);
uint8_t t_29 = ((tn_u8 *)t_27->p)[t_28];
if (t_29) {
return 1;
}
f__count_fx_playback(v1, 15);
}
f__recover_fx_playback(v1, v2);
f__retire_pool(v0, v1, v2);
return 0;
}
static inline uint8_t f__see_fx_playback(S_fx_playback_Playback * v0) {
uint8_t v1;
S_fx_playback_Line * v2;
int32_t v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v1 = 1;
S_fx_playback_Line * t_2 = v0->f6;
S_fx_playback_Line * t_3 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 16592667413);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 16592667413);
#endif
((S_fx_playback_Line * *)t_4->p)[0] = t_2;
((S_fx_playback_Line * *)t_4->p)[1] = t_3;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v2 = ((S_fx_playback_Line * *)t_5->p)[it_5];
tn_arr * t_7 = v2->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667414, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int32_t t_10 = t_9;
{
for (v3 = 0; v3 < t_10; v3++) {
tn_arr * t_11 = v2->f2;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667415, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
int64_t t_14 = f__ask_fx_playback(v0, 15, ((int64_t)t_13), INT64_C(0));
if ((t_14 == INT64_C(0))) {
f__count_fx_playback(v0, 6);
v1 = 0;
}
}

}

}


uint8_t t_15 = v1;
tn_release(mark); tn_del_out(dr_1); return t_15;
}
static void f__show_fx_playback(S_fx_playback_Playback * v0) {
S_fx_playback_Line * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_fx_playback_Line * t_2 = v0->f6;
S_fx_playback_Line * t_3 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 16592667426);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 16592667426);
#endif
((S_fx_playback_Line * *)t_4->p)[0] = t_2;
((S_fx_playback_Line * *)t_4->p)[1] = t_3;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v1 = ((S_fx_playback_Line * *)t_5->p)[it_5];
tn_arr * t_7 = v1->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667427, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int32_t t_10 = t_9;
{
for (v2 = 0; v2 < t_10; v2++) {
tn_arr * t_11 = v1->f2;
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667428, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
uint8_t t_14 = f__is_shown(v0, t_13);
uint8_t t_15 = t_14;
if (t_15) {
tn_arr * t_16 = v1->f2;
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667428, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
int64_t t_19 = f__ask_fx_playback(v0, 16, ((int64_t)t_18), INT64_C(0));
t_15 = (t_19 == INT64_C(0));
}
if (t_15) {
f__count_fx_playback(v0, 6);
}
}

}

}


tn_arr * t_20 = v0->f2;
int64_t t_21 = (int64_t)47;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592667431, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
if (__builtin_expect((int32_t)t_22 != t_22, 0)) tn_panic(17, 16592667431, t_22, 4);
int32_t t_23 = ((int32_t)t_22);
{
for (v3 = 0; v3 < t_23; v3++) {
tn_arr * t_24 = v0->f15;
int64_t t_25 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667432, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
v4 = t_26;
tn_arr * t_27 = v0->f17;
int64_t t_28 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16592667433, t_28, t_27->len);
int32_t t_29 = ((int32_t *)t_27->p)[t_28];
v5 = t_29;
tn_arr * t_30 = v0->f20;
int64_t t_31 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16592667434, t_31, t_30->len);
uint8_t t_32 = ((tn_u8 *)t_30->p)[t_31];
uint8_t t_33 = (!t_32);
if (!t_33) {
tn_arr * t_34 = v0->f21;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16592667434, t_35, t_34->len);
uint8_t t_36 = ((tn_u8 *)t_34->p)[t_35];
t_33 = t_36;
}
uint8_t t_37 = t_33;
if (!t_37) {
int64_t t_38 = f__ask_fx_playback(v0, 27, ((int64_t)v5), INT64_C(0));
t_37 = (t_38 == INT64_C(0));
}
uint8_t t_39 = t_37;
if (!t_39) {
int64_t t_40 = f__ask_fx_playback(v0, 32, ((int64_t)v5), INT64_C(0));
t_39 = (t_40 == INT64_C(0));
}
if (t_39) {
continue;
}
int64_t t_41 = f__ask_fx_playback(v0, 31, ((int64_t)v5), INT64_C(0));
uint8_t t_42 = (t_41 != INT64_C(0));
if (!t_42) {
int64_t t_43 = f__ask_fx_playback(v0, 32, ((int64_t)v5), INT64_C(0));
t_42 = (t_43 == INT64_C(0));
}
if (t_42) {
continue;
}
tn_arr * t_44 = v0->f20;
int64_t t_45 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16592667436, t_45, t_44->len);
((tn_u8 *)t_44->p)[t_45] = 0;
tn_arr * t_46 = v0->f21;
int64_t t_47 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 16592667437, t_47, t_46->len);
((tn_u8 *)t_46->p)[t_47] = 1;
f__count_fx_playback(v0, 28);
f__count_fx_playback(v0, 15);
}

}

tn_release(mark); tn_del_out(dr_1);
}
static void f__hits_fx_playback(S_fx_playback_Playback * v0, int64_t v1, uint8_t v2) {
int64_t v3;
tn_arr * v4;
S_fx_playback_Line * v5;
int32_t v6;
int64_t v7;
int64_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v3 = v1;
tn_arr * t_2 = tn_del_arr_new(0, 2, 8, 5162, 16592667446);
((int64_t *)t_2->p)[0] = INT64_C(0);
((int64_t *)t_2->p)[1] = INT64_C(0);
v4 = t_2;
S_fx_playback_Line * t_3 = v0->f6;
S_fx_playback_Line * t_4 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(2, 8, 16592667447);
#else
tn_arr * t_5 = tn_arr_new(2, 4, 16592667447);
#endif
((S_fx_playback_Line * *)t_5->p)[0] = t_3;
((S_fx_playback_Line * *)t_5->p)[1] = t_4;
tn_arr * t_6 = t_5;
int32_t t_7 = t_6->len;
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
for (int64_t it_6 = 0; it_6 < t_7; it_6++) {
v5 = ((S_fx_playback_Line * *)t_6->p)[it_6];
tn_arr * t_9 = v5->f0;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667448, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12 = t_11;
{
for (v6 = 0; v6 < t_12; v6++) {
if ((v3 <= INT64_C(0))) {
{ tn_release(mark); tn_del_out(dr_1); return; }
}
int64_t t_13 = (int64_t)0;
tn_arr * t_14 = v5->f1;
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667450, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 16592667450, t_13, l_8);
((int64_t *)d_8)[t_13] = t_16;
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_8, 0)) tn_panic(1, 16592667451, t_17, l_8);
((int64_t *)d_8)[t_17] = v3;
void * t_18 = v0->f0;
tn_arr * t_19 = v5->f2;
int64_t t_20 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16592667452, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int64_t t_22 = f_yes_gpu(v2);
int64_t t_23 = f_answer_gpu(t_18, 20, ((int64_t)t_21), t_22, v4, INT64_C(16));
v7 = t_23;
v8 = (v7 & INT64_C(4294967295));
tn_arr * t_24 = v0->f2;
int32_t t_25;
uint8_t t_26 = v2;
switch (t_26) {
case INT64_C(1):
{
t_25 = 11;
break;
}
default: {
t_25 = 9;
break;
}
}
int64_t t_27 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667454, t_27, t_24->len);
int64_t t_28 = ((int64_t *)t_24->p)[t_27];
((int64_t *)t_24->p)[t_27] = (t_28 + v8);
tn_arr * t_29 = v0->f2;
int64_t t_30 = (int64_t)10;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16592667455, t_30, t_29->len);
int64_t t_31 = ((int64_t *)t_29->p)[t_30];
((int64_t *)t_29->p)[t_30] = (t_31 + (v7 >> (32 & 63)));
v3 = (v3 - (v8 + (v7 >> (32 & 63))));
}

}

}


tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f__clear_fx_playback(S_gpu_Gpu * v0, S_fx_playback_Playback * v1) {
S_fx_playback_Line * v2;
int32_t v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
uint8_t t_2 = f_can_update_shared(v0);
if ((!t_2)) {
uint8_t t_3 = 0;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
S_fx_playback_Line * t_4 = v1->f6;
S_fx_playback_Line * t_5 = v1->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 16592667466);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 16592667466);
#endif
((S_fx_playback_Line * *)t_6->p)[0] = t_4;
((S_fx_playback_Line * *)t_6->p)[1] = t_5;
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v2 = ((S_fx_playback_Line * *)t_7->p)[it_7];
tn_arr * t_9 = v2->f0;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667467, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12 = t_11;
{
for (v3 = 0; v3 < t_12; v3++) {
tn_arr * t_13 = v2->f2;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667467, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
f__retire_fx_playback(v0, v1, t_15, 1);
}

}

}


tn_arr * t_16 = v1->f2;
int64_t t_17 = (int64_t)47;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667469, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
if (__builtin_expect((int32_t)t_18 != t_18, 0)) tn_panic(17, 16592667469, t_18, 4);
int32_t t_19 = ((int32_t)t_18);
{
for (v4 = 0; v4 < t_19; v4++) {
tn_arr * t_20 = v1->f15;
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592667470, t_21, t_20->len);
int32_t t_22 = ((int32_t *)t_20->p)[t_21];
f__retire_pool(v0, v1, t_22);
tn_arr * t_23 = v1->f17;
tn_arr * t_24 = v1->f15;
int64_t t_25 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667471, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16592667471, t_27, t_23->len);
((int32_t *)t_23->p)[t_27] = (-1);
}

}

f__forget_all_fx_playback(v1);
uint8_t t_28 = 1;
tn_release(mark); tn_del_out(dr_1); return t_28;
}
static void f__forget_all_fx_playback(S_fx_playback_Playback * v0) {
S_fx_playback_Line * v1;
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_fx_playback_Line * t_2 = v0->f6;
S_fx_playback_Line * t_3 = v0->f7;
S_fx_playback_Line * t_4 = v0->f8;
S_fx_playback_Line * t_5 = v0->f9;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(4, 8, 16592667478);
#else
tn_arr * t_6 = tn_arr_new(4, 4, 16592667478);
#endif
((S_fx_playback_Line * *)t_6->p)[0] = t_2;
((S_fx_playback_Line * *)t_6->p)[1] = t_3;
((S_fx_playback_Line * *)t_6->p)[2] = t_4;
((S_fx_playback_Line * *)t_6->p)[3] = t_5;
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v1 = ((S_fx_playback_Line * *)t_7->p)[it_7];
tn_arr * t_9 = v1->f0;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667478, t_10, t_9->len);
((int32_t *)t_9->p)[t_10] = 0;
}


tn_arr *r_11 = v0->f10; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 72, l_11), 1), 1, 1.0)) {
for (v2 = 0; v2 < 72; v2++) {
int64_t t_12 = (int64_t)v2;
((tn_u8 *)d_11)[t_12] = 0;
}
} else {
for (v2 = 0; v2 < 72; v2++) {
tn_arr * t_13 = v0->f10;
int64_t t_14 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667479, t_14, t_13->len);
((tn_u8 *)t_13->p)[t_14] = 0;
}

}

tn_arr * t_15 = v0->f2;
int64_t t_16 = (int64_t)47;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592667480, t_16, t_15->len);
((int64_t *)t_15->p)[t_16] = INT64_C(0);
tn_release(mark); tn_del_out(dr_1);
}
static void f__reset_fx_playback(S_fx_playback_Playback * v0) {
S_fx_playback_Line * v1;
int32_t v2;
int32_t v3;
tn_arr * v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_fx_playback_Line * t_2 = v0->f6;
S_fx_playback_Line * t_3 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 16592667485);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 16592667485);
#endif
((S_fx_playback_Line * *)t_4->p)[0] = t_2;
((S_fx_playback_Line * *)t_4->p)[1] = t_3;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v1 = ((S_fx_playback_Line * *)t_5->p)[it_5];
tn_arr * t_7 = v1->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667486, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int32_t t_10 = t_9;
{
for (v2 = 0; v2 < t_10; v2++) {
tn_arr * t_11 = v1->f2;
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16592667486, t_12, t_11->len);
int32_t t_13 = ((int32_t *)t_11->p)[t_12];
int64_t t_14 = f__ask_fx_playback(v0, 19, ((int64_t)t_13), INT64_C(1));
}

}

}


tn_arr * t_15 = v0->f2;
int64_t t_16 = (int64_t)47;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16592667488, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
if (__builtin_expect((int32_t)t_17 != t_17, 0)) tn_panic(17, 16592667488, t_17, 4);
int32_t t_18 = ((int32_t)t_17);
{
for (v3 = 0; v3 < t_18; v3++) {
tn_arr * t_19 = v0->f17;
tn_arr * t_20 = v0->f15;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16592667489, t_21, t_20->len);
int32_t t_22 = ((int32_t *)t_20->p)[t_21];
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16592667489, t_23, t_19->len);
int32_t t_24 = ((int32_t *)t_19->p)[t_23];
int64_t t_25 = f__ask_fx_playback(v0, 34, ((int64_t)t_24), INT64_C(0));
tn_arr * t_26 = v0->f17;
tn_arr * t_27 = v0->f15;
int64_t t_28 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16592667490, t_28, t_27->len);
int32_t t_29 = ((int32_t *)t_27->p)[t_28];
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16592667490, t_30, t_26->len);
((int32_t *)t_26->p)[t_30] = (-1);
}

}

f__forget_all_fx_playback(v0);
tn_arr * t_31 = v0->f24;
int64_t t_32 = (int64_t)0;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16592667493, t_32, t_31->len);
tn_arr * t_33 = ((tn_arr * *)t_31->p)[t_32];
v4 = t_33;
tn_arr * t_34 = v0->f2;
int64_t t_35 = (int64_t)48;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16592667494, t_35, t_34->len);
int64_t t_36 = ((int64_t *)t_34->p)[t_35];
if (__builtin_expect((int32_t)t_36 != t_36, 0)) tn_panic(17, 16592667494, t_36, 4);
int32_t t_37 = ((int32_t)t_36);
int64_t l_38 = v4->len; void *d_38 = (void *)v4->p;
int64_t t_39 = INT64_C(0) * 4;
int64_t t_40 = 1;
int64_t t_41 = t_39 + t_40;
int64_t t_42 = INT64_C(0) * 4;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_39, (int64_t)(0) * 4, ((int64_t)(t_37) - 1) * 4 + 1) && tn_fits_int(t_41, (int64_t)(0) * 4, ((int64_t)(t_37) - 1) * 4 + 1) && tn_fits(t_41, (int64_t)(0) * 4, ((int64_t)(t_37) - 1) * 4 + 1, l_38) && tn_fits_int(t_42, (int64_t)(0) * 4, ((int64_t)(t_37) - 1) * 4 + 1) && tn_fits(t_42, (int64_t)(0) * 4, ((int64_t)(t_37) - 1) * 4 + 1, l_38), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_37; v5++) {
int32_t t_43;
int64_t t_44 = ((int64_t *)d_38)[(((int64_t)v5 * (int64_t)4) + (int64_t)1)];
uint8_t t_45 = (t_44 != INT64_C(0));
switch (t_45) {
case INT64_C(1):
{
t_43 = 34;
break;
}
default: {
t_43 = 19;
break;
}
}
int64_t t_46 = ((int64_t *)d_38)[((int64_t)v5 * (int64_t)4)];
int64_t t_47 = f__ask_fx_playback(v0, t_43, t_46, INT64_C(1));
}
} else {
for (v5 = 0; v5 < t_37; v5++) {
int32_t t_48;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_49), 0)) tn_panic(217, 16592667494, 0, 0);
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 16592667494, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_38, 0)) tn_panic(1, 16592667494, t_51, l_38);
int64_t t_52 = ((int64_t *)d_38)[t_51];
uint8_t t_53 = (t_52 != INT64_C(0));
switch (t_53) {
case INT64_C(1):
{
t_48 = 34;
break;
}
default: {
t_48 = 19;
break;
}
}
int32_t t_54; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_54), 0)) tn_panic(217, 16592667494, 0, 0);
int64_t t_55 = (int64_t)t_54;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_38, 0)) tn_panic(1, 16592667494, t_55, l_38);
int64_t t_56 = ((int64_t *)d_38)[t_55];
int64_t t_57 = f__ask_fx_playback(v0, t_48, t_56, INT64_C(1));
}

}

tn_arr * t_58 = v0->f2;
int64_t t_59 = (int64_t)48;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16592667495, t_59, t_58->len);
((int64_t *)t_58->p)[t_59] = INT64_C(0);
tn_arr * t_60 = v0->f2;
int64_t t_61 = (int64_t)50;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16592667496, t_61, t_60->len);
((int64_t *)t_60->p)[t_61] = INT64_C(0);
tn_arr * t_62 = v0->f2;
int64_t t_63 = (int64_t)49;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16592667497, t_63, t_62->len);
((int64_t *)t_62->p)[t_63] = INT64_C(0);
tn_release(mark); tn_del_out(dr_1);
}
static void f__set_quality(S_fx_playback_Playback * v0, int64_t v1) {
S_fx_playback_Line * v2;
int32_t v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)52;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16592667501, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = v1;
S_fx_playback_Line * t_4 = v0->f6;
S_fx_playback_Line * t_5 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 16592667502);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 16592667502);
#endif
((S_fx_playback_Line * *)t_6->p)[0] = t_4;
((S_fx_playback_Line * *)t_6->p)[1] = t_5;
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) {
v2 = ((S_fx_playback_Line * *)t_7->p)[it_7];
tn_arr * t_9 = v2->f0;
int64_t t_10 = (int64_t)0;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16592667503, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
int32_t t_12 = t_11;
{
for (v3 = 0; v3 < t_12; v3++) {
tn_arr * t_13 = v2->f2;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16592667503, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
int64_t t_16 = f__ask_fx_playback(v0, 8, ((int64_t)t_15), v1);
}

}

}


tn_arr * t_17 = v0->f2;
int64_t t_18 = (int64_t)47;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16592667505, t_18, t_17->len);
int64_t t_19 = ((int64_t *)t_17->p)[t_18];
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 16592667505, t_19, 4);
int32_t t_20 = ((int32_t)t_19);
{
for (v4 = 0; v4 < t_20; v4++) {
tn_arr * t_21 = v0->f17;
tn_arr * t_22 = v0->f15;
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16592667505, t_23, t_22->len);
int32_t t_24 = ((int32_t *)t_22->p)[t_23];
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16592667505, t_25, t_21->len);
int32_t t_26 = ((int32_t *)t_21->p)[t_25];
int64_t t_27 = f__ask_fx_playback(v0, 29, ((int64_t)t_26), v1);
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f__live_fx_playback(S_fx_playback_Playback * v0, int64_t v1) {
int32_t v2;
S_fx_playback_Line * v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16592667510, v1, 4);
v2 = ((int32_t)v1);
S_fx_playback_Line * t_2 = v0->f6;
S_fx_playback_Line * t_3 = v0->f7;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(2, 8, 16592667511);
#else
tn_arr * t_4 = tn_arr_new(2, 4, 16592667511);
#endif
((S_fx_playback_Line * *)t_4->p)[0] = t_2;
((S_fx_playback_Line * *)t_4->p)[1] = t_3;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v3 = ((S_fx_playback_Line * *)t_5->p)[it_5];
tn_arr * t_7 = v3->f0;
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16592667512, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
if ((v2 < t_9)) {
tn_arr * t_10 = v3->f2;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592667512, t_11, t_10->len);
int32_t t_12 = ((int32_t *)t_10->p)[t_11];
int64_t t_13 = ((int64_t)t_12);
tn_release(mark); tn_del_out(dr_1); return t_13;
}
tn_arr * t_14 = v3->f0;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16592667513, t_15, t_14->len);
int32_t t_16 = ((int32_t *)t_14->p)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(v2, t_16, &t_17), 0)) tn_panic(217, 16592667513, 0, 0);
v2 = t_17;
}


tn_arr * t_18 = v0->f2;
int64_t t_19 = (int64_t)47;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16592667515, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16592667515, t_20, 4);
int32_t t_21 = ((int32_t)t_20);
tn_arr *r_22 = v0->f15; int64_t l_22 = r_22 ? r_22->len : 0; void *d_22 = r_22 ? r_22->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_21, l_22) && tn_counts_in(v2, INT64_C(-1), 0, t_21), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_21; v4++) {
int32_t t_23 = ((int32_t *)d_22)[(int64_t)v4];
v5 = t_23;
tn_arr * t_24 = v0->f20;
int64_t t_25 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16592667517, t_25, t_24->len);
uint8_t t_26 = ((tn_u8 *)t_24->p)[t_25];
uint8_t t_27 = (!t_26);
if (!t_27) {
tn_arr * t_28 = v0->f21;
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16592667517, t_29, t_28->len);
uint8_t t_30 = ((tn_u8 *)t_28->p)[t_29];
t_27 = t_30;
}
if (t_27) {
continue;
}
if ((v2 == 0)) {
tn_arr * t_31 = v0->f17;
int64_t t_32 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16592667518, t_32, t_31->len);
int32_t t_33 = ((int32_t *)t_31->p)[t_32];
int64_t t_34 = (((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (32 & 63))) | ((int64_t)((int64_t)t_33)));
tn_release(mark); tn_del_out(dr_1); return t_34;
}
v2 = (v2 - 1);
}
} else {
for (v4 = 0; v4 < t_21; v4++) {
tn_arr * t_35 = v0->f15;
int64_t t_36 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16592667516, t_36, t_35->len);
int32_t t_37 = ((int32_t *)t_35->p)[t_36];
v5 = t_37;
tn_arr * t_38 = v0->f20;
int64_t t_39 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16592667517, t_39, t_38->len);
uint8_t t_40 = ((tn_u8 *)t_38->p)[t_39];
uint8_t t_41 = (!t_40);
if (!t_41) {
tn_arr * t_42 = v0->f21;
int64_t t_43 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16592667517, t_43, t_42->len);
uint8_t t_44 = ((tn_u8 *)t_42->p)[t_43];
t_41 = t_44;
}
if (t_41) {
continue;
}
if ((v2 == 0)) {
tn_arr * t_45 = v0->f17;
int64_t t_46 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16592667518, t_46, t_45->len);
int32_t t_47 = ((int32_t *)t_45->p)[t_46];
int64_t t_48 = (((int64_t)((uint64_t)((int64_t)INT64_C(1)) << (32 & 63))) | ((int64_t)((int64_t)t_47)));
tn_release(mark); tn_del_out(dr_1); return t_48;
}
int32_t t_49; if (__builtin_expect(__builtin_sub_overflow(v2, 1, &t_49), 0)) tn_panic(217, 16592667519, 0, 0);
v2 = t_49;
}

}

int64_t t_50 = INT64_C(-1);
tn_release(mark); tn_del_out(dr_1); return t_50;
}
static inline uint8_t f__all_looks(S_fx_playback_Playback * v0, int32_t v1) {
uint8_t v2;
int32_t v3;
int32_t v4;
v2 = 1;
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)47;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16592667526, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16592667526, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v3 = 0; v3 < t_4; v3++) {
tn_arr * t_5 = v0->f15;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16592667527, t_6, t_5->len);
int32_t t_7 = ((int32_t *)t_5->p)[t_6];
v4 = t_7;
tn_arr * t_8 = v0->f20;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667528, t_9, t_8->len);
uint8_t t_10 = ((tn_u8 *)t_8->p)[t_9];
uint8_t t_11 = t_10;
if (t_11) {
tn_arr * t_12 = v0->f21;
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16592667528, t_13, t_12->len);
uint8_t t_14 = ((tn_u8 *)t_12->p)[t_13];
t_11 = (!t_14);
}
uint8_t t_15 = t_11;
if (t_15) {
tn_arr * t_16 = v0->f17;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16592667528, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
int64_t t_19 = f__ask_fx_playback(v0, v1, ((int64_t)t_18), INT64_C(0));
t_15 = (t_19 == INT64_C(0));
}
if (t_15) {
v2 = 0;
}
}

}

return v2;
}
static inline int64_t f_operate_fx_playback(S_fx_playback_Playback * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 == 0)) {
tn_arr * t_1 = v0->f2;
void * t_2 = f__long_at_fx_playback(t_1, INT64_C(0));
int64_t t_3 = f_address_gpu(t_2);
return t_3;
}
tn_ks = ks; tn_ksd = 0;
f__make_room_fx_playback(v0);
v6 = INT64_C(0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_4); tn_del_round(dr_5);
S_gpu_Gpu * t_6 = tn_alloc(sizeof(S_gpu_Gpu));
t_6->f0 = v2;
int64_t t_7 = f__work_fx_playback(v0, v1, t_6, v3, v4, v5);
v6 = t_7;
}
tn_release(m_4); tn_del_round(dr_5);
}
 tn_del_out(dr_5);
return v6;
}
static inline int64_t f__work_fx_playback(S_fx_playback_Playback * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5) {
int64_t v6;
v6 = INT64_C(1);
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
tn_arr * t_2 = v0->f4;
void * t_3 = f__long_at_fx_playback(t_2, INT64_C(0));
f__bring_fx_playback(t_3, v5, (INT64_C(8) * INT64_C(11)));
uint8_t t_4 = f__play_fx_playback(v2, v0, v3);
int64_t t_5 = f_yes_gpu(t_4);
v6 = t_5;
break;
}
case INT64_C(2):
case INT64_C(3):
case INT64_C(4):
{
uint8_t t_6 = f__change_fx_playback(v2, v0, v1, v3, v5);
int64_t t_7 = f_yes_gpu(t_6);
v6 = t_7;
break;
}
case INT64_C(5):
{
f__set_quality(v0, v3);
break;
}
case INT64_C(6):
{
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)53;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16592667551, t_9, t_8->len);
((int64_t *)t_8->p)[t_9] = v3;
break;
}
case INT64_C(7):
{
tn_arr * t_10 = v0->f2;
int64_t t_11 = (int64_t)54;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16592667552, t_11, t_10->len);
((int64_t *)t_10->p)[t_11] = v3;
break;
}
case INT64_C(8):
{
float t_12 = f_number_gpu(v3);
f__update_fx_playback(v2, v0, t_12, (v4 != INT64_C(0)));
break;
}
case INT64_C(9):
{
uint8_t t_13 = f__see_fx_playback(v0);
int64_t t_14 = f_yes_gpu(t_13);
v6 = t_14;
break;
}
case INT64_C(10):
{
f__show_fx_playback(v0);
break;
}
case INT64_C(11):
case INT64_C(12):
{
f__hits_fx_playback(v0, v3, (v1 == 12));
break;
}
case INT64_C(13):
{
uint8_t t_15 = f__clear_fx_playback(v2, v0);
int64_t t_16 = f_yes_gpu(t_15);
v6 = t_16;
break;
}
case INT64_C(14):
{
f__reset_fx_playback(v0);
break;
}
case INT64_C(15):
{
int64_t t_17 = f__live_fx_playback(v0, v3);
return t_17;
break;
}
case INT64_C(16):
{
uint8_t t_18 = f__all_looks(v0, 33);
int64_t t_19 = f_yes_gpu(t_18);
return t_19;
break;
}
case INT64_C(17):
{
uint8_t t_20 = f__all_looks(v0, 32);
int64_t t_21 = f_yes_gpu(t_20);
return t_21;
break;
}
case INT64_C(18):
{
f__snapshot_fx_playback(v0);
break;
}
case INT64_C(19):
{
int64_t t_22 = f_used_slots(v0);
return t_22;
break;
}
case INT64_C(20):
{
f__free_kernels(v2, v0);
break;
}
default: __builtin_unreachable();
}
f__tell_counts(v0);
return v6;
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
static inline int64_t f_fx_playback_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_playback_Playback * t_1 = *(S_fx_playback_Playback * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_fx_playback(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t PlaybackDo;
enum { PlaybackDo_FACTS = 0, PlaybackDo_PLAY = 1, PlaybackDo_MOVE = 2, PlaybackDo_STOP = 3, PlaybackDo_KILL = 4, PlaybackDo_QUALITY = 5, PlaybackDo_FORCE_TWIN = 6, PlaybackDo_FIELD = 7, PlaybackDo_UPDATE = 8, PlaybackDo_SEE = 9, PlaybackDo_SHOW = 10, PlaybackDo_TELL_HITS = 11, PlaybackDo_PLAY_HITS = 12, PlaybackDo_CLEAR = 13, PlaybackDo_RESET = 14, PlaybackDo_LIVE = 15, PlaybackDo_PREPARE = 16, PlaybackDo_LOOKS_READY = 17, PlaybackDo_SNAPSHOT = 18, PlaybackDo_USED = 19, PlaybackDo_FREE_KERNELS = 20 };
#ifndef FL_TYPE_fl_fn_PlaybackDo_ptr_long_long_ptr__long
#define FL_TYPE_fl_fn_PlaybackDo_ptr_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, PlaybackDo, void *, int64_t, int64_t, void *); void *ctx; } fl_fn_PlaybackDo_ptr_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_PlaybackDo_ptr_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_fn_PlaybackDo_ptr_long_long_ptr__long nemi_fdg_fx_playback(void *host, void *move_kernel, void *sort_kernel, void *pack_kernel);
static int64_t fl_shim_27a70d4d(void *ctx, PlaybackDo a0, void * a1, int64_t a2, int64_t a3, void * a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 0);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t x = ((int64_t (*)(void *, uint8_t, void *, int64_t, int64_t, void *))*(void **)ctx)(ctx, (uint8_t)(a0), (void *)(a1), (int64_t)(a2), (int64_t)(a3), (void *)(a4));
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
__attribute__((visibility("default"))) fl_fn_PlaybackDo_ptr_long_long_ptr__long nemi_fdg_fx_playback(void *fl_a0, void *fl_a1, void *fl_a2, void *fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q1 = (void *)(fl_a1);
		void * q2 = (void *)(fl_a2);
		void * q3 = (void *)(fl_a3);
		void * x = f_fx_playback_of(q0, q1, q2, q3);
		tn_lib_ok();
		fl_fn_PlaybackDo_ptr_long_long_ptr__long r = (fl_fn_PlaybackDo_ptr_long_long_ptr__long){ fl_shim_27a70d4d, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_PlaybackDo_ptr_long_long_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
