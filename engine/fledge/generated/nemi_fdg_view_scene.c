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
typedef struct S_vectors_Vec S_vectors_Vec;
typedef struct S_fx_effect_Paint S_fx_effect_Paint;
typedef struct S_volume_scene_Effects S_volume_scene_Effects;
typedef struct S_volume_scene_Host S_volume_scene_Host;
typedef struct S_volume_scene_Rules S_volume_scene_Rules;
typedef struct S_volume_scene_Air S_volume_scene_Air;
typedef struct S_fx_inbox_InboxOfC S_fx_inbox_InboxOfC;
typedef struct S_fx_surroundings_Way S_fx_surroundings_Way;
typedef struct S_fx_surroundings_Hit S_fx_surroundings_Hit;
typedef struct S_fx_surroundings_Struck S_fx_surroundings_Struck;
typedef struct S_fx_surroundings_Ground S_fx_surroundings_Ground;
typedef struct S_fx_surroundings_Pushed S_fx_surroundings_Pushed;
typedef struct S_fx_surroundings_Push S_fx_surroundings_Push;
typedef struct S_fx_signals_Signal S_fx_signals_Signal;
typedef struct S_fx_signals_Inbox S_fx_signals_Inbox;
#if __SIZEOF_POINTER__ == 8
typedef struct S_collections_Heap__640b85ba_2 S_collections_Heap__640b85ba_2;
#else
typedef struct S_collections_Heap__4d16e6a3_2 S_collections_Heap__4d16e6a3_2;
#endif
struct S_vectors_Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vectors_Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vectors_Vec) == 12, "layout");
#endif
struct S_fx_effect_Paint { float f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_effect_Paint) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_effect_Paint, f3) == 12, "layout");
_Static_assert(sizeof(struct S_fx_effect_Paint) == 16, "layout");
#endif
struct S_volume_scene_Air { S_vectors_Vec f0; S_vectors_Vec f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_scene_Air) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Air, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Air, f1) == 12, "layout");
_Static_assert(sizeof(struct S_volume_scene_Air) == 24, "layout");
#endif
struct S_fx_surroundings_Way { S_vectors_Vec f0; S_vectors_Vec f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_surroundings_Way) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Way, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Way, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Way, f2) == 24, "layout");
_Static_assert(sizeof(struct S_fx_surroundings_Way) == 28, "layout");
#endif
struct S_fx_surroundings_Hit { float f0; float f1; S_vectors_Vec f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_surroundings_Hit) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Hit, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Hit, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Hit, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Hit, f3) == 20, "layout");
_Static_assert(sizeof(struct S_fx_surroundings_Hit) == 24, "layout");
#endif
struct S_fx_surroundings_Struck { S_fx_surroundings_Hit f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_surroundings_Struck) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Struck, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Struck, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Struck, f2) == 28, "layout");
_Static_assert(sizeof(struct S_fx_surroundings_Struck) == 32, "layout");
#endif
struct S_fx_surroundings_Ground { float f0; S_vectors_Vec f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_surroundings_Ground) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Ground, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Ground, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Ground, f2) == 16, "layout");
_Static_assert(sizeof(struct S_fx_surroundings_Ground) == 20, "layout");
#endif
struct S_fx_surroundings_Pushed { S_vectors_Vec f0; uint8_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_surroundings_Pushed) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Pushed, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Pushed, f1) == 12, "layout");
_Static_assert(sizeof(struct S_fx_surroundings_Pushed) == 16, "layout");
#endif
struct S_fx_surroundings_Push { S_vectors_Vec f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_surroundings_Push) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Push, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Push, f1) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Push, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Push, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_surroundings_Push, f4) == 24, "layout");
_Static_assert(sizeof(struct S_fx_surroundings_Push) == 28, "layout");
#endif
struct S_fx_signals_Signal { int64_t f0; int64_t f1; int32_t f2; float f3; S_vectors_Vec f4; S_vectors_Vec f5; S_fx_effect_Paint f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_signals_Signal) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f3) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Signal, f6) == 48, "layout");
_Static_assert(sizeof(struct S_fx_signals_Signal) == 64, "layout");
#endif
typedef struct { int32_t tag; tn_u128 v0_0 TN_WIDE_MEMBER; } E_3a8a73e1;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_3a8a73e1) == 24, "layout");
_Static_assert(__builtin_offsetof(E_3a8a73e1, v0_0) == 8, "layout");
#endif
struct S_volume_scene_Effects { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_scene_Effects) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Effects, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Effects, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Effects, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Effects, f3) == 24, "layout");
#endif
struct S_volume_scene_Host { void * f0; void * f1; void * f2; void * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_volume_scene_Host) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Host, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Host, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Host, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Host, f3) == 24, "layout");
struct S_volume_scene_Rules { tn_str * f1; tn_str * f2; int32_t f0; uint8_t f3; };
_Static_assert((sizeof(struct S_volume_scene_Rules) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Rules, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Rules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Rules, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_volume_scene_Rules, f3) == 20, "layout");
#else
struct S_volume_scene_Rules { int32_t f0; tn_str * f1; tn_str * f2; uint8_t f3; };
#endif
struct S_fx_inbox_InboxOfC { S_fx_signals_Inbox * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_fx_inbox_InboxOfC) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_inbox_InboxOfC, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_inbox_InboxOfC, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_inbox_InboxOfC, f2) == 16, "layout");
struct S_fx_signals_Inbox { tn_arr * f1; int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; int64_t f7; int64_t f8; int64_t f9; int64_t f10; int64_t f11; int64_t f12; int64_t f13; int64_t f14; int64_t f15; int64_t f16; int32_t f0; };
_Static_assert((sizeof(struct S_fx_signals_Inbox) + 7) / 8 == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f4) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f5) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f7) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f8) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f9) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f10) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f11) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f12) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f13) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f14) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f15) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f16) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_fx_signals_Inbox, f0) == 128, "layout");
struct S_collections_Heap__640b85ba_2 { tn_arr * f0; uint8_t f1; };
_Static_assert((sizeof(struct S_collections_Heap__640b85ba_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_collections_Heap__640b85ba_2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_collections_Heap__640b85ba_2, f1) == 8, "layout");
#else
struct S_fx_signals_Inbox { int64_t f2; int64_t f3; int64_t f4; int64_t f5; int64_t f6; int64_t f7; int64_t f8; int64_t f9; int64_t f10; int64_t f11; int64_t f12; int64_t f13; int64_t f14; int64_t f15; int64_t f16; int32_t f0; tn_arr * f1; };
struct S_collections_Heap__4d16e6a3_2 { tn_arr * f0; uint8_t f1; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define x_ceil ceil
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_encoding_f64_bits fdg_encoding_f64_bits
static void * f_fx_inbox_of(int32_t v0);
static inline S_fx_surroundings_Struck f_fx_first_hit(int32_t v0, S_fx_surroundings_Way v1, void * v2);
static inline uint8_t f_fx_is_reach(float v0);
static inline S_fx_surroundings_Hit f_fx_hit_distances(S_fx_surroundings_Way v0, float v1, void * v2);
static inline uint8_t f_fx_is_step(float v0);
static inline S_fx_surroundings_Hit f_fx_hit_ground(S_fx_surroundings_Way v0, float v1, void * v2);
static inline uint8_t f_fx_is_field(int64_t v0, float v1);
static inline S_fx_surroundings_Push f_fx_push_at(S_vectors_Vec v0, tn_arr * v1, void * v2);
static void f_volumes_synchronize(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, uint8_t v8, int32_t v9, tn_str * v10, tn_str * v11, void * v12, void * v13, void * v14, void * v15);
static void f_volumes_advance(tn_arr * v0, tn_arr * v1, float v2, void * v3);
static tn_arr * f_volumes_far_first(tn_arr * v0, float v1, float v2, float v3);
static void f_gas_put(tn_arr * v0, tn_arr * v1, float v2, float v3, float v4, float v5, uint8_t v6);
static inline S_volume_scene_Air f_gas_air(S_volume_scene_Air v0, float v1, float v2, void * v3);
static void f_spans_begin(tn_arr * v0, int64_t v1);
static inline int64_t f_spans_claim(tn_arr * v0, int64_t v1, int64_t v2);
static void f_spans_give_back(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline int64_t f_spans_page(int64_t v0, int64_t v1, int64_t v2);
static inline double f_ceil(double v0);
static inline uint64_t f_f64_bits_encoding(double v0);
static inline int64_t f_bits_gpu(float v0);
static inline float f_number_gpu(int64_t v0);
static inline int64_t f_address_gpu(void * v0);
static inline S_vectors_Vec f___vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1);
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2);
static inline S_vectors_Vec f_up_vectors(float v0);
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline int32_t f_rank_cue_graph(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4);
static tn_u128 f__place_cue_graph(int32_t v0, int32_t v1, double v2, int32_t v3, uint8_t v4);
static void f_begin_shared_spans(tn_arr * v0, int64_t v1);
static void f__write_shared_spans(tn_arr * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static void f__copy_shared_spans(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f__is_done_shared_spans(int64_t v0, int64_t v1);
static void f__take_out_shared_spans(tn_arr * v0, int32_t v1);
static void f__free_shared_spans(tn_arr * v0, int64_t v1, int64_t v2);
static inline int64_t f_claim_shared_spans(tn_arr * v0, int64_t v1, int64_t v2);
static void f_give_back_shared_spans(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline int64_t f_page_bytes_shared_spans(int64_t v0, int64_t v1, int64_t v2);
static inline uint8_t f__is_wanted(S_volume_scene_Effects * v0, int32_t v1, S_volume_scene_Rules * v2);
static inline uint8_t f__is_same_volume_scene(S_volume_scene_Effects * v0, int32_t v1, S_volume_scene_Effects * v2, int32_t v3, S_volume_scene_Rules * v4);
static void f_synchronize(S_volume_scene_Effects * v0, S_volume_scene_Effects * v1, S_volume_scene_Rules * v2, S_volume_scene_Host * v3);
static void f_advance_volume_scene(tn_arr * v0, tn_arr * v1, float v2, void * v3);
static tn_arr * f_far_first(tn_arr * v0, float v1, float v2, float v3);
static inline float f__length2(tn_arr * v0, int32_t v1, float v2, float v3, float v4);
static void f__put_volume_scene(tn_arr * v0, int32_t v1, float v2, float v3, float v4, float v5);
static void f_put_volume_scene(tn_arr * v0, tn_arr * v1, float v2, float v3, float v4, float v5, uint8_t v6);
static void f__put_source(tn_arr * v0, int32_t v1, float v2, float v3, float v4, float v5);
static inline S_volume_scene_Air f_air_volume_scene(S_volume_scene_Air v0, float v1, float v2, void * v3);
static inline float f__push_volume_scene(float v0);
static inline uint8_t f__is_within(S_vectors_Vec v0, float v1);
static inline S_vectors_Vec f__three_volume_scene(void * v0, int32_t v1);
static void f__bring_fx_inbox(void * v0, void * v1, int64_t v2);
static void * f__score_at(tn_arr * v0, int64_t v1);
static void * f__long_at_fx_inbox(tn_arr * v0, int64_t v1);
static S_fx_inbox_InboxOfC * f_inbox_of_c(int32_t v0);
static void f__tell_fx_inbox(S_fx_inbox_InboxOfC * v0);
static inline int64_t f__pair_fx_inbox(int64_t v0, int64_t v1);
static inline int64_t f__low_fx_inbox(int64_t v0);
static inline int64_t f__floats_fx_inbox(float v0, float v1);
static inline float f__first_fx_inbox(int64_t v0);
static inline float f__second_fx_inbox(int64_t v0);
static inline S_fx_signals_Signal f__signal_fx_inbox(tn_arr * v0);
static inline int64_t f__hand_over(tn_arr * v0, void * v1);
static inline int64_t f__best_fx_inbox(S_fx_inbox_InboxOfC * v0, int32_t v1, void * v2, void * v3);
static void f__forget_counts(S_fx_inbox_InboxOfC * v0);
static inline int64_t f__work_fx_inbox(S_fx_inbox_InboxOfC * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
static inline int64_t f_operate_inbox(S_fx_inbox_InboxOfC * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
static inline uint8_t f__is_finite_fx_surroundings(float v0);
static inline uint8_t f__is_near_fx_surroundings(float v0);
static inline uint8_t f_is_place(S_vectors_Vec v0);
static inline float f__length_fx_surroundings(S_vectors_Vec v0);
static inline S_fx_surroundings_Hit f_nothing_fx_surroundings(void);
static inline S_fx_surroundings_Hit f__hit_fx_surroundings(float v0, float v1, S_vectors_Vec v2);
static inline uint8_t f__is_sound_fx_surroundings(S_fx_surroundings_Hit v0, float v1);
static inline S_fx_surroundings_Struck f_first_hit(int32_t v0, S_fx_surroundings_Way v1, void * v2);
static inline uint8_t f_is_reach(float v0);
static inline float f__distance_fx_surroundings(S_vectors_Vec v0, void * v1);
static inline float f__nowhere_fx_surroundings(void);
static inline uint8_t f__is_known_fx_surroundings(float v0);
static inline S_vectors_Vec f__slope_fx_surroundings(S_vectors_Vec v0, float v1, void * v2);
static inline S_fx_surroundings_Hit f_hit_distances(S_fx_surroundings_Way v0, float v1, void * v2);
static inline uint8_t f_is_step(float v0);
static inline S_fx_surroundings_Ground f__ground_fx_surroundings(S_fx_surroundings_Way v0, S_vectors_Vec v1, float v2, void * v3);
static inline S_fx_surroundings_Hit f__crossing_fx_surroundings(S_fx_surroundings_Way v0, S_vectors_Vec v1, float v2, float v3, S_fx_surroundings_Ground v4, void * v5);
static inline S_fx_surroundings_Hit f_hit_ground(S_fx_surroundings_Way v0, float v1, void * v2);
static inline uint8_t f_is_field(int64_t v0, float v1);
static inline uint8_t f__is_push(S_vectors_Vec v0);
static inline float f__within_fx_surroundings(float v0);
static inline S_fx_surroundings_Push f_push_at(S_vectors_Vec v0, tn_arr * v1, void * v2);
static inline uint64_t f_f64_bits_core(double v0);
static inline uint8_t f__is_finite_fx_signals(float v0);
static inline uint8_t f__are_finite_fx_signals(S_vectors_Vec v0);
static S_fx_signals_Inbox * f_inbox(int32_t v0);
static inline uint8_t f__is_sound_fx_signals(S_fx_signals_Signal v0);
static inline int32_t f__last_of_fx_signals(S_fx_signals_Inbox * v0, int64_t v1);
static inline uint8_t f_submit_fx_signals(S_fx_signals_Inbox * v0, S_fx_signals_Signal v1, uint8_t v2, int64_t v3);
static inline int32_t f__first_start(S_fx_signals_Inbox * v0);
static inline uint8_t f__goes_into_end(S_fx_signals_Inbox * v0, S_fx_signals_Signal v1);
static inline uint8_t f__make_room_fx_signals(S_fx_signals_Inbox * v0, S_fx_signals_Signal v1);
static void f__keep_rest(S_fx_signals_Inbox * v0, tn_arr * v1);
static tn_arr * f_take_first(S_fx_signals_Inbox * v0, int32_t v1);
static tn_arr * f_take_best(S_fx_signals_Inbox * v0, int32_t v1, tn_arr * v2);
static void f_clear_fx_signals(S_fx_signals_Inbox * v0);
#if __SIZEOF_POINTER__ == 8
static void f_heap_push_u128_(S_collections_Heap__640b85ba_2 * v0, tn_u128 v1);
static E_3a8a73e1 f_heap_pop_u128_(S_collections_Heap__640b85ba_2 * v0);
static S_collections_Heap__640b85ba_2 * f_max_heap_of_u128_(tn_arr * v0);
static void f_sift_up_u128_(S_collections_Heap__640b85ba_2 * v0, int32_t v1);
static void f_sift_hole_u128_(S_collections_Heap__640b85ba_2 * v0, tn_u128 v1);
static void f_heapify_u128_(S_collections_Heap__640b85ba_2 * v0);
static void f_sift_down_u128_(S_collections_Heap__640b85ba_2 * v0, int32_t v1);
#else
static void f_heap_push_u128_(S_collections_Heap__4d16e6a3_2 * v0, tn_u128 v1);
static E_3a8a73e1 f_heap_pop_u128_(S_collections_Heap__4d16e6a3_2 * v0);
static S_collections_Heap__4d16e6a3_2 * f_max_heap_of_u128_(tn_arr * v0);
static void f_sift_up_u128_(S_collections_Heap__4d16e6a3_2 * v0, int32_t v1);
static void f_sift_hole_u128_(S_collections_Heap__4d16e6a3_2 * v0, tn_u128 v1);
static void f_heapify_u128_(S_collections_Heap__4d16e6a3_2 * v0);
static void f_sift_down_u128_(S_collections_Heap__4d16e6a3_2 * v0, int32_t v1);
#endif
static inline int64_t f_fx_inbox_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5);
struct c_mesh_reduce_946 { int64_t a_329; float *o_329; tn_arr * v0; float v1; float v2; float v3; };
static void w_mesh_reduce_852(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_946 *c = c_;
int64_t a_329 = c->a_329; float *o_329 = c->o_329;
tn_arr * v0 = c->v0;
float v1 = c->v1;
float v2 = c->v2;
float v3 = c->v3;
int32_t v4;
for (int64_t i_329 = lo; i_329 < hi; i_329++) {
v4 = a_329 + i_329;
int32_t t_330; if (__builtin_expect(__builtin_mul_overflow(v4, 3, &t_330), 0)) tn_panic(217, 16760438897, 0, 0);
float t_331 = f__length2(v0, t_330, v1, v2, v3);
o_329[i_329] = t_331;
}
}
struct c_mesh_reduce_1322 { S_fx_signals_Signal * p_593; int64_t *o_593; };
static void w_mesh_reduce_1195(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_1322 *c = c_;
S_fx_signals_Signal * p_593 = c->p_593; int64_t *o_593 = c->o_593;
S_fx_signals_Signal v8;
for (int64_t i_593 = lo; i_593 < hi; i_593++) {
v8 = p_593[i_593];
int64_t t_594 = v8.f0;
o_593[i_593] = t_594;
}
}
static void * f_fx_inbox_of(int32_t v0) {
S_fx_inbox_InboxOfC * v1;
uint8_t v2;
int64_t v3;
int64_t v4;
void * v5;
void * v6;
S_fx_inbox_InboxOfC * t_1 = f_inbox_of_c(v0);
v1 = t_1;
#if __SIZEOF_POINTER__ == 8
void * t_2 = tn_alloc(16);
#else
void * t_2 = tn_alloc(12);
#endif
*(void **)t_2 = (void *)f_fx_inbox_of_lambda;
*(S_fx_inbox_InboxOfC * *)((char *)t_2 + 8) = v1;
return t_2;
}
static inline S_fx_surroundings_Struck f_fx_first_hit(int32_t v0, S_fx_surroundings_Way v1, void * v2) {
S_fx_surroundings_Struck t_1 = f_first_hit(v0, v1, v2);
return t_1;
}
static inline uint8_t f_fx_is_reach(float v0) {
uint8_t t_1 = f_is_reach(v0);
return t_1;
}
static inline S_fx_surroundings_Hit f_fx_hit_distances(S_fx_surroundings_Way v0, float v1, void * v2) {
S_fx_surroundings_Hit t_1 = f_hit_distances(v0, v1, v2);
return t_1;
}
static inline uint8_t f_fx_is_step(float v0) {
uint8_t t_1 = f_is_step(v0);
return t_1;
}
static inline S_fx_surroundings_Hit f_fx_hit_ground(S_fx_surroundings_Way v0, float v1, void * v2) {
S_fx_surroundings_Hit t_1 = f_hit_ground(v0, v1, v2);
return t_1;
}
static inline uint8_t f_fx_is_field(int64_t v0, float v1) {
uint8_t t_1 = f_is_field(v0, v1);
return t_1;
}
static inline S_fx_surroundings_Push f_fx_push_at(S_vectors_Vec v0, tn_arr * v1, void * v2) {
S_fx_surroundings_Push t_1 = f_push_at(v0, v1, v2);
return t_1;
}
static void f_volumes_synchronize(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7, uint8_t v8, int32_t v9, tn_str * v10, tn_str * v11, void * v12, void * v13, void * v14, void * v15) {
S_volume_scene_Effects * t_1 = tn_alloc(sizeof(S_volume_scene_Effects));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
t_1->f3 = v3;
S_volume_scene_Effects * t_2 = tn_alloc(sizeof(S_volume_scene_Effects));
t_2->f0 = v4;
t_2->f1 = v5;
t_2->f2 = v6;
t_2->f3 = v7;
S_volume_scene_Rules * t_3 = tn_alloc(sizeof(S_volume_scene_Rules));
t_3->f0 = v9;
t_3->f1 = v10;
t_3->f2 = v11;
t_3->f3 = v8;
S_volume_scene_Host * t_4 = tn_alloc(sizeof(S_volume_scene_Host));
t_4->f0 = v12;
t_4->f1 = v13;
t_4->f2 = v14;
t_4->f3 = v15;
f_synchronize(t_1, t_2, t_3, t_4);
}
static void f_volumes_advance(tn_arr * v0, tn_arr * v1, float v2, void * v3) {
f_advance_volume_scene(v0, v1, v2, v3);
}
static tn_arr * f_volumes_far_first(tn_arr * v0, float v1, float v2, float v3) {
tn_arr * t_1 = f_far_first(v0, v1, v2, v3);
return t_1;
}
static void f_gas_put(tn_arr * v0, tn_arr * v1, float v2, float v3, float v4, float v5, uint8_t v6) {
f_put_volume_scene(v0, v1, v2, v3, v4, v5, v6);
}
static inline S_volume_scene_Air f_gas_air(S_volume_scene_Air v0, float v1, float v2, void * v3) {
S_volume_scene_Air t_1 = f_air_volume_scene(v0, v1, v2, v3);
return t_1;
}
static void f_spans_begin(tn_arr * v0, int64_t v1) {
f_begin_shared_spans(v0, v1);
}
static inline int64_t f_spans_claim(tn_arr * v0, int64_t v1, int64_t v2) {
int64_t t_1 = f_claim_shared_spans(v0, v1, v2);
return t_1;
}
static void f_spans_give_back(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
f_give_back_shared_spans(v0, v1, v2, v3, v4);
}
static inline int64_t f_spans_page(int64_t v0, int64_t v1, int64_t v2) {
int64_t t_1 = f_page_bytes_shared_spans(v0, v1, v2);
return t_1;
}
static inline double f_ceil(double v0) { return x_ceil(v0); }
static inline uint64_t f_f64_bits_encoding(double v0) {
uint64_t t_1 = f_f64_bits_core(v0);
return t_1;
}
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline float f_number_gpu(int64_t v0) { return x_nemi_gpu_float(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline S_vectors_Vec f___vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vectors_Vec){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vectors_Vec){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6) });
}
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vectors_Vec){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2) {
return ((S_vectors_Vec){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vectors_Vec f_up_vectors(float v0) {
S_vectors_Vec t_1 = f_vec_vectors((0.0f), v0, (0.0f));
return t_1;
}
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return (((t_1 * t_2) + (t_3 * t_4)) + (t_5 * t_6));
}
static inline int32_t f_rank_cue_graph(tn_arr * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4) {
int32_t v5;
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
tn_map * v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
tn_arr * v14;
int32_t v15;
#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_2 * v16;
#else
S_collections_Heap__4d16e6a3_2 * v16;
#endif
int32_t v17;
tn_u128 v18;
int32_t v19;
int32_t v20;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
v5 = t_2;
tn_arr * t_3 = tn_del_arr_fill(v5, &(int32_t){ (-1) }, 4, 5173, 15351152986);
v6 = t_3;
tn_arr * t_4 = tn_del_arr_fill(v5, &(uint8_t){ 0 }, 1, 5180, 15351152987);
v7 = t_4;
tn_arr * t_5 = tn_del_arr_fill(v5, &(int32_t){ 0 }, 4, 5173, 15351152988);
v8 = t_5;
tn_map * t_6 = tn_map_new(0);
v9 = t_6;
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5173, 15351152990);
v10 = t_7;
int32_t t_8 = v5;
{
for (v11 = 0; v11 < t_8; v11++) {
v12 = v11;
int64_t t_9 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 15351152993, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
if ((t_10 != INT64_C(0))) {
int64_t t_11 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 15351152994, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
int32_t *p_13 = tn_map_find(v9, (int64_t)t_12, 0);
int32_t t_14 = p_13 ? *p_13 : (-1);
v13 = t_14;
if ((v13 >= 0)) {
int64_t t_15 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v6->len, 0)) tn_panic(1, 15351152996, t_15, v6->len);
((int32_t *)v6->p)[t_15] = v11;
int64_t t_16 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v8->len, 0)) tn_panic(1, 15351152997, t_16, v8->len);
int32_t t_17 = ((int32_t *)v8->p)[t_16];
v12 = t_17;
}
int64_t t_18 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 15351152999, t_18, v0->len);
int64_t t_19 = ((int64_t *)v0->p)[t_18];
*(int32_t *)tn_map_put(v9, (int64_t)t_19, 0) = v11;
}
int64_t t_20 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v8->len, 0)) tn_panic(1, 15351153001, t_20, v8->len);
((int32_t *)v8->p)[t_20] = v12;
if ((v12 == v11)) {
tn_del_alive(v10, 0, 15351153002);
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow(v10, 4);
((int32_t *)v10->p)[v10->len++] = v11;
}
int64_t t_21 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 15351153003, t_21, v1->len);
int32_t t_22 = ((tn_u8 *)v1->p)[t_21];
if ((t_22 >= 2)) {
int64_t t_23 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v7->len, 0)) tn_panic(1, 15351153003, t_23, v7->len);
((tn_u8 *)v7->p)[t_23] = 1;
}
}

}

int32_t t_24 = v10->len;
tn_arr * t_25 = tn_arr_fill(t_24, &(tn_u128){ ((tn_u128)((tn_u128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(0)))) }, 16, 15351153005);
v14 = t_25;
int32_t t_26 = v10->len;
int32_t t_27 = t_26;
int64_t l_28 = v14->len; void *d_28 = (void *)v14->p;
int64_t l_29 = v10->len; void *d_29 = (void *)v10->p;
int64_t l_30 = v2->len; void *d_30 = (void *)v2->p;
int64_t l_31 = v1->len; void *d_31 = (void *)v1->p;
int64_t l_32 = v7->len; void *d_32 = (void *)v7->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_27, l_28) && tn_fits(INT64_C(0), 0, t_27, l_29), 1), 1, 1.0)) {
for (v15 = 0; v15 < t_27; v15++) {
int64_t t_33 = (int64_t)v15;
int32_t t_34 = ((int32_t *)d_29)[(int64_t)v15];
int32_t t_35 = ((int32_t *)d_29)[(int64_t)v15];
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_30, 0)) tn_panic(1, 15351153006, t_36, l_30);
double t_37 = ((double *)d_30)[t_36];
int32_t t_38 = ((int32_t *)d_29)[(int64_t)v15];
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_31, 0)) tn_panic(1, 15351153006, t_39, l_31);
int32_t t_40 = ((tn_u8 *)d_31)[t_39];
int32_t t_41 = ((int32_t *)d_29)[(int64_t)v15];
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_32, 0)) tn_panic(1, 15351153006, t_42, l_32);
uint8_t t_43 = ((tn_u8 *)d_32)[t_42];
tn_u128 t_44 = f__place_cue_graph(t_34, v5, t_37, t_40, t_43);
((tn_u128 *)d_28)[t_33] = t_44;
}
} else {
for (v15 = 0; v15 < t_27; v15++) {
int64_t t_45 = (int64_t)v15;
int64_t t_46 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_29, 0)) tn_panic(1, 15351153006, t_46, l_29);
int32_t t_47 = ((int32_t *)d_29)[t_46];
int64_t t_48 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_29, 0)) tn_panic(1, 15351153006, t_48, l_29);
int32_t t_49 = ((int32_t *)d_29)[t_48];
int64_t t_50 = (int64_t)t_49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_30, 0)) tn_panic(1, 15351153006, t_50, l_30);
double t_51 = ((double *)d_30)[t_50];
int64_t t_52 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_29, 0)) tn_panic(1, 15351153006, t_52, l_29);
int32_t t_53 = ((int32_t *)d_29)[t_52];
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_31, 0)) tn_panic(1, 15351153006, t_54, l_31);
int32_t t_55 = ((tn_u8 *)d_31)[t_54];
int64_t t_56 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_29, 0)) tn_panic(1, 15351153006, t_56, l_29);
int32_t t_57 = ((int32_t *)d_29)[t_56];
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_32, 0)) tn_panic(1, 15351153006, t_58, l_32);
uint8_t t_59 = ((tn_u8 *)d_32)[t_58];
tn_u128 t_60 = f__place_cue_graph(t_47, v5, t_51, t_55, t_59);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_28, 0)) tn_panic(1, 15351153006, t_45, l_28);
((tn_u128 *)d_28)[t_45] = t_60;
}

}

#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_2 * t_61 = f_max_heap_of_u128_(v14);
#else
S_collections_Heap__4d16e6a3_2 * t_61 = f_max_heap_of_u128_(v14);
#endif
v16 = t_61;
v17 = 0;
tn_side sv0; tn_side_enter(&sv0);
char *m_62 = tn_mark();
int64_t dr_63 = tn_del_in();
for (;;) { tn_release(m_62); tn_del_round(dr_63);
if (!(v17 < v3)) break;
E_3a8a73e1 t_64 = f_heap_pop_u128_(v16);
E_3a8a73e1 t_65 = t_64;
switch (t_65.tag) {
case INT64_C(0):
{
v18 = t_65.v0_0;
tn_u128 t_66 = (v18 & ((tn_u128)((tn_u128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(4294967295)))));
if (__builtin_expect((tn_u128)(int64_t)t_66 != (tn_u128)t_66 || (int64_t)t_66 < 0, 0)) tn_no_fit(t_66, 0, 6, 15351153011);
int64_t t_67 = ((int64_t)t_66);
if (__builtin_expect((int32_t)t_67 != t_67, 0)) tn_panic(17, 15351153011, t_67, 4);
int32_t t_68; if (__builtin_expect(__builtin_sub_overflow((v5 - 1), ((int32_t)t_67), &t_68), 0)) tn_panic(217, 15351153011, 0, 0);
v19 = t_68;
int64_t t_69 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v4->len, 0)) tn_panic(1, 15351153012, t_69, v4->len);
((int32_t *)v4->p)[t_69] = v19;
v17 = (v17 + 1);
int64_t t_70 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v6->len, 0)) tn_panic(1, 15351153014, t_70, v6->len);
int32_t t_71 = ((int32_t *)v6->p)[t_70];
v20 = t_71;
if ((v20 >= 0)) {
int64_t t_72 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 15351153015, t_72, v2->len);
double t_73 = ((double *)v2->p)[t_72];
int64_t t_74 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v1->len, 0)) tn_panic(1, 15351153015, t_74, v1->len);
int32_t t_75 = ((tn_u8 *)v1->p)[t_74];
int64_t t_76 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v8->len, 0)) tn_panic(1, 15351153015, t_76, v8->len);
int32_t t_77 = ((int32_t *)v8->p)[t_76];
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v7->len, 0)) tn_panic(1, 15351153015, t_78, v7->len);
uint8_t t_79 = ((tn_u8 *)v7->p)[t_78];
tn_u128 t_80 = f__place_cue_graph(v20, v5, t_73, t_75, t_79);
tn_ks = &sv0; tn_ksd = 0;
f_heap_push_u128_(v16, t_80);
}
break;
}
case INT64_C(1):
{
goto end_81;
break;
}
default: __builtin_unreachable();
}
}
end_81:;
tn_release(m_62); tn_del_round(dr_63);
tn_side_exit(&sv0); tn_del_out(dr_63);
int32_t t_82 = v17;
tn_release(mark); tn_del_out(dr_1); return t_82;
}
static tn_u128 f__place_cue_graph(int32_t v0, int32_t v1, double v2, int32_t v3, uint8_t v4) {
double v5;
double v6;
double t_1;
uint8_t t_2 = ((v2 - v2) == (0.0));
switch (t_2) {
case INT64_C(1):
{
double t_3 = tn_max_f64(v2, (0.0));
double t_4 = tn_min_f64(t_3, (1000000.0));
t_1 = t_4;
break;
}
default: {
t_1 = (0.0);
break;
}
}
v5 = t_1;
double t_5;
uint8_t t_6 = (v3 >= 2);
switch (t_6) {
case INT64_C(1):
{
t_5 = (4000000.0);
break;
}
default: {
double t_7;
uint8_t t_8 = v4;
switch (t_8) {
case INT64_C(1):
{
t_7 = (2000000.0);
break;
}
default: {
t_7 = (0.0);
break;
}
}
t_5 = t_7;
break;
}
}
v6 = (v5 + t_5);
uint64_t t_9 = f_f64_bits_encoding((v6 + (0.0)));
tn_u128 t_10 = ((tn_u128)((tn_u128)((tn_u128)((tn_u128)t_9)) << (64 & 127))) | ((tn_u128)((((tn_i128)v1) - ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(1)))) - ((tn_i128)v0)));
return t_10;
}
static void f_begin_shared_spans(tn_arr * v0, int64_t v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661583, t_1, v0->len);
((int64_t *)v0->p)[t_1] = INT64_C(1);
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661584, t_2, v0->len);
((int64_t *)v0->p)[t_2] = INT64_C(0);
f__write_shared_spans(v0, 0, INT64_C(0), v1, INT64_C(0));
}
static inline void f__write_shared_spans(tn_arr * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
int32_t v5;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 3, &t_1), 0)) tn_panic(217, 16743661589, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(2, t_1, &t_2), 0)) tn_panic(217, 16743661589, 0, 0);
v5 = t_2;
int64_t t_3 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661590, t_3, v0->len);
((int64_t *)v0->p)[t_3] = v2;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_4), 0)) tn_panic(217, 16743661591, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661591, t_5, v0->len);
((int64_t *)v0->p)[t_5] = v3;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_6), 0)) tn_panic(217, 16743661592, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661592, t_7, v0->len);
((int64_t *)v0->p)[t_7] = v4;
}
static void f__copy_shared_spans(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
int64_t t_2 = 2;
int64_t t_3 = v2;
int64_t t_4 = 3;
int64_t t_5 = t_3 * t_4;
int64_t t_6 = t_2 + t_5;
int64_t t_7 = INT64_C(0) + t_6;
int64_t t_8 = 2;
int64_t t_9 = v1;
int64_t t_10 = 3;
int64_t t_11 = t_9 * t_10;
int64_t t_12 = t_8 + t_11;
int64_t t_13 = INT64_C(0) + t_12;
if (__builtin_expect_with_probability(__builtin_expect(t_5 == (int32_t)t_5 && t_6 == (int32_t)t_6 && tn_fits_int(t_7, 0, 3) && tn_fits(t_7, 0, 3, l_1) && t_11 == (int32_t)t_11 && t_12 == (int32_t)t_12 && tn_fits_int(t_13, 0, 3) && tn_fits(t_13, 0, 3, l_1), 1), 1, 1.0)) {
for (v3 = 0; v3 < 3; v3++) {
int64_t t_14 = (((int64_t)2 + ((int64_t)v2 * (int64_t)3)) + (int64_t)v3);
int64_t t_15 = ((int64_t *)d_1)[(((int64_t)2 + ((int64_t)v1 * (int64_t)3)) + (int64_t)v3)];
((int64_t *)d_1)[t_14] = t_15;
}
} else {
for (v3 = 0; v3 < 3; v3++) {
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v2, 3, &t_16), 0)) tn_panic(217, 16743661595, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(2, t_16, &t_17), 0)) tn_panic(217, 16743661595, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, v3, &t_18), 0)) tn_panic(217, 16743661595, 0, 0);
int64_t t_19 = (int64_t)t_18;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(v1, 3, &t_20), 0)) tn_panic(217, 16743661595, 0, 0);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(2, t_20, &t_21), 0)) tn_panic(217, 16743661595, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(t_21, v3, &t_22), 0)) tn_panic(217, 16743661595, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_1, 0)) tn_panic(1, 16743661595, t_23, l_1);
int64_t t_24 = ((int64_t *)d_1)[t_23];
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_1, 0)) tn_panic(1, 16743661595, t_19, l_1);
((int64_t *)d_1)[t_19] = t_24;
}

}

}
static inline uint8_t f__is_done_shared_spans(int64_t v0, int64_t v1) {
uint8_t t_1 = (v0 != INT64_C(-1));
if (t_1) {
t_1 = (v0 <= v1);
}
return t_1;
}
static void f__take_out_shared_spans(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_1), 0)) tn_panic(217, 16743661600, 0, 0);
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661600, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661600, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
int64_t t_6 = (t_3 + t_5);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16743661600, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
{
for (v2 = t_1; v2 < t_7; v2++) {
f__copy_shared_spans(v0, v2, (v2 - 1));
}

}

}
static void f__free_shared_spans(tn_arr * v0, int64_t v1, int64_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
uint8_t v6;
int32_t v7;
v3 = 0;
for (;;) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661605, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
uint8_t t_3 = (((int64_t)v3) < t_2);
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v3, 3, &t_4), 0)) tn_panic(217, 16743661605, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(2, t_4, &t_5), 0)) tn_panic(217, 16743661605, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661605, t_6, v0->len);
int64_t t_7 = ((int64_t *)v0->p)[t_6];
t_3 = (t_7 < v1);
}
if (!t_3) break;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_8), 0)) tn_panic(217, 16743661605, 0, 0);
v3 = t_8;
}


int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_9), 0)) tn_panic(217, 16743661606, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(t_9, 3, &t_10), 0)) tn_panic(217, 16743661606, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(2, t_10, &t_11), 0)) tn_panic(217, 16743661606, 0, 0);
v4 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v3, 3, &t_12), 0)) tn_panic(217, 16743661607, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(2, t_12, &t_13), 0)) tn_panic(217, 16743661607, 0, 0);
v5 = t_13;
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661608, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
uint8_t t_16 = (((int64_t)v3) < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661608, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
t_16 = (t_18 == (v1 + v2));
}
v6 = t_16;
uint8_t t_19 = (v3 > 0);
if (t_19) {
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661609, t_20, v0->len);
int64_t t_21 = ((int64_t *)v0->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_22), 0)) tn_panic(217, 16743661609, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661609, t_23, v0->len);
int64_t t_24 = ((int64_t *)v0->p)[t_23];
t_19 = ((t_21 + t_24) == v1);
}
if (t_19) {
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_25), 0)) tn_panic(217, 16743661610, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661610, t_26, v0->len);
int64_t t_27 = ((int64_t *)v0->p)[t_26];
((int64_t *)v0->p)[t_26] = (t_27 + v2);
if (v6) {
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_28), 0)) tn_panic(217, 16743661612, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661612, t_29, v0->len);
int64_t t_30 = ((int64_t *)v0->p)[t_29];
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_31), 0)) tn_panic(217, 16743661612, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661612, t_32, v0->len);
int64_t t_33 = ((int64_t *)v0->p)[t_32];
((int64_t *)v0->p)[t_29] = (t_30 + t_33);
f__take_out_shared_spans(v0, v3);
int64_t t_34 = (int64_t)0;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661614, t_34, v0->len);
int64_t t_35 = ((int64_t *)v0->p)[t_34];
((int64_t *)v0->p)[t_34] = (t_35 - INT64_C(1));
}
} else {
if (v6) {
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661617, t_36, v0->len);
((int64_t *)v0->p)[t_36] = v1;
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_37), 0)) tn_panic(217, 16743661618, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661618, t_38, v0->len);
int64_t t_39 = ((int64_t *)v0->p)[t_38];
((int64_t *)v0->p)[t_38] = (t_39 + v2);
} else {
int64_t t_40 = (int64_t)0;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661620, t_40, v0->len);
int64_t t_41 = ((int64_t *)v0->p)[t_40];
int64_t t_42 = (int64_t)1;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661620, t_42, v0->len);
int64_t t_43 = ((int64_t *)v0->p)[t_42];
int64_t t_44 = (t_41 + t_43);
if (__builtin_expect((int32_t)t_44 != t_44, 0)) tn_panic(17, 16743661620, t_44, 4);
int32_t t_45; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_44), v3, &t_45), 0)) tn_panic(217, 16743661620, 0, 0);
int32_t t_46 = t_45;
int64_t l_47 = v0->len; void *d_47 = (void *)v0->p;
{
for (v7 = 0; v7 < t_46; v7++) {
int64_t t_48 = (int64_t)0;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_47, 0)) tn_panic(1, 16743661620, t_48, l_47);
int64_t t_49 = ((int64_t *)d_47)[t_48];
int64_t t_50 = (int64_t)1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_47, 0)) tn_panic(1, 16743661620, t_50, l_47);
int64_t t_51 = ((int64_t *)d_47)[t_50];
int64_t t_52 = (t_49 + t_51);
if (__builtin_expect((int32_t)t_52 != t_52, 0)) tn_panic(17, 16743661620, t_52, 4);
int32_t t_53; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_52), 1, &t_53), 0)) tn_panic(217, 16743661620, 0, 0);
int32_t t_54; if (__builtin_expect(__builtin_sub_overflow(t_53, v7, &t_54), 0)) tn_panic(217, 16743661620, 0, 0);
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_47, 0)) tn_panic(1, 16743661620, t_55, l_47);
int64_t t_56 = ((int64_t *)d_47)[t_55];
int64_t t_57 = (int64_t)1;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_47, 0)) tn_panic(1, 16743661620, t_57, l_47);
int64_t t_58 = ((int64_t *)d_47)[t_57];
int64_t t_59 = (t_56 + t_58);
if (__builtin_expect((int32_t)t_59 != t_59, 0)) tn_panic(17, 16743661620, t_59, 4);
int32_t t_60; if (__builtin_expect(__builtin_sub_overflow(((int32_t)t_59), v7, &t_60), 0)) tn_panic(217, 16743661620, 0, 0);
f__copy_shared_spans(v0, t_54, t_60);
}

}

f__write_shared_spans(v0, v3, v1, v2, INT64_C(0));
int64_t t_61 = (int64_t)0;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661622, t_61, v0->len);
int64_t t_62 = ((int64_t *)v0->p)[t_61];
((int64_t *)v0->p)[t_61] = (t_62 + INT64_C(1));
}
}
}
static inline int64_t f_claim_shared_spans(tn_arr * v0, int64_t v1, int64_t v2) {
int32_t v3;
int32_t v4;
int64_t v5;
int64_t v6;
int64_t v7;
int32_t v8;
int32_t v9;
int64_t v10;
if ((v1 <= INT64_C(0))) {
return INT64_C(-1);
}
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661629, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 16743661629, t_2, 4);
v3 = ((int32_t)t_2);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
for (;;) {
uint8_t t_4 = (v2 > INT64_C(0));
if (t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661630, t_5, l_3);
int64_t t_6 = ((int64_t *)d_3)[t_5];
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661630, t_7, l_3);
int64_t t_8 = ((int64_t *)d_3)[t_7];
t_4 = (((int64_t)v3) < (t_6 + t_8));
}
if (!t_4) break;
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v3, 3, &t_9), 0)) tn_panic(217, 16743661631, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(2, t_9, &t_10), 0)) tn_panic(217, 16743661631, 0, 0);
v4 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_11), 0)) tn_panic(217, 16743661632, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661632, t_12, l_3);
int64_t t_13 = ((int64_t *)d_3)[t_12];
uint8_t t_14 = f__is_done_shared_spans(t_13, v2);
if ((!t_14)) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_15), 0)) tn_panic(217, 16743661633, 0, 0);
v3 = t_15;
continue;
}
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661636, t_16, l_3);
int64_t t_17 = ((int64_t *)d_3)[t_16];
v5 = t_17;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_18), 0)) tn_panic(217, 16743661637, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661637, t_19, l_3);
int64_t t_20 = ((int64_t *)d_3)[t_19];
v6 = t_20;
f__take_out_shared_spans(v0, v3);
int64_t t_21 = (int64_t)1;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661639, t_21, l_3);
int64_t t_22 = ((int64_t *)d_3)[t_21];
((int64_t *)d_3)[t_21] = (t_22 - INT64_C(1));
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661640, t_23, l_3);
int64_t t_24 = ((int64_t *)d_3)[t_23];
v7 = t_24;
f__free_shared_spans(v0, v5, v6);
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_3, 0)) tn_panic(1, 16743661642, t_25, l_3);
int64_t t_26 = ((int64_t *)d_3)[t_25];
int64_t t_27 = (t_26 - v7);
if (__builtin_expect((int32_t)t_27 != t_27, 0)) tn_panic(17, 16743661642, t_27, 4);
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v3, ((int32_t)t_27), &t_28), 0)) tn_panic(217, 16743661642, 0, 0);
v3 = t_28;
}


int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661644, t_29, v0->len);
int64_t t_30 = ((int64_t *)v0->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16743661644, t_30, 4);
int32_t t_31 = ((int32_t)t_30);
int64_t l_32 = v0->len; void *d_32 = (void *)v0->p;
{
for (v8 = 0; v8 < t_31; v8++) {
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v8, 3, &t_33), 0)) tn_panic(217, 16743661645, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(2, t_33, &t_34), 0)) tn_panic(217, 16743661645, 0, 0);
v9 = t_34;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_35), 0)) tn_panic(217, 16743661646, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_32, 0)) tn_panic(1, 16743661646, t_36, l_32);
int64_t t_37 = ((int64_t *)d_32)[t_36];
if ((t_37 < v1)) {
continue;
}
int64_t t_38 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_32, 0)) tn_panic(1, 16743661647, t_38, l_32);
int64_t t_39 = ((int64_t *)d_32)[t_38];
v10 = t_39;
int64_t t_40 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_32, 0)) tn_panic(1, 16743661648, t_40, l_32);
int64_t t_41 = ((int64_t *)d_32)[t_40];
((int64_t *)d_32)[t_40] = (t_41 + v1);
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_42), 0)) tn_panic(217, 16743661649, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_32, 0)) tn_panic(1, 16743661649, t_43, l_32);
int64_t t_44 = ((int64_t *)d_32)[t_43];
((int64_t *)d_32)[t_43] = (t_44 - v1);
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_45), 0)) tn_panic(217, 16743661650, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_32, 0)) tn_panic(1, 16743661650, t_46, l_32);
int64_t t_47 = ((int64_t *)d_32)[t_46];
if ((t_47 == INT64_C(0))) {
f__take_out_shared_spans(v0, v8);
int64_t t_48 = (int64_t)0;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_32, 0)) tn_panic(1, 16743661652, t_48, l_32);
int64_t t_49 = ((int64_t *)d_32)[t_48];
((int64_t *)d_32)[t_48] = (t_49 - INT64_C(1));
}
return v10;
}

}

return INT64_C(-1);
}
static void f_give_back_shared_spans(tn_arr * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
uint8_t t_1 = (v3 == INT64_C(0));
if (!t_1) {
uint8_t t_2 = f__is_done_shared_spans(v3, v4);
t_1 = t_2;
}
if (t_1) {
f__free_shared_spans(v0, v1, v2);
return;
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661665, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661665, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
int64_t t_7 = (t_4 + t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16743661665, t_7, 4);
f__write_shared_spans(v0, ((int32_t)t_7), v1, v2, v3);
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16743661666, t_8, v0->len);
int64_t t_9 = ((int64_t *)v0->p)[t_8];
((int64_t *)v0->p)[t_8] = (t_9 + INT64_C(1));
}
static inline int64_t f_page_bytes_shared_spans(int64_t v0, int64_t v1, int64_t v2) {
int64_t v3;
v3 = ((int64_t)INT64_C(1048576));
for (;;) {
uint8_t t_1 = (v3 < (INT64_C(2) * v0));
if (t_1) {
t_1 = (v3 < INT64_C(33554432));
}
if (!t_1) break;
v3 = (v3 * INT64_C(2));
}


int64_t t_2;
uint8_t t_3 = (v3 < v0);
if (!t_3) {
t_3 = (v1 >= INT64_C(16));
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v3 > (INT64_C(134217728) - v2));
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_2 = INT64_C(0);
break;
}
default: {
t_2 = v3;
break;
}
}
return t_2;
}
static inline uint8_t f__is_wanted(S_volume_scene_Effects * v0, int32_t v1, S_volume_scene_Rules * v2) {
int32_t v3;
tn_arr * v4;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16760438824, t_2, t_1->len);
tn_str * t_3 = ((tn_str * *)t_1->p)[t_2];
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
uint8_t t_5 = ((uint8_t)tn_streq(t_3, ((tn_str *)&s_4)));
if (!t_5) {
tn_arr * t_6 = v0->f2;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_7), 0)) tn_panic(217, 16760438824, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 1, &t_8), 0)) tn_panic(217, 16760438824, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16760438824, t_9, t_6->len);
int64_t t_10 = ((int64_t *)t_6->p)[t_9];
t_5 = ((t_10 & INT64_C(1)) == INT64_C(0));
}
if (t_5) {
return 0;
}
uint8_t t_11 = v2->f3;
if ((!t_11)) {
return 1;
}
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 16760438826, 0, 0);
v3 = t_12;
tn_arr * t_13 = v0->f3;
v4 = t_13;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v4->len, 0)) tn_panic(1, 16760438828, t_14, v4->len);
float t_15 = ((float *)v4->p)[t_14];
float t_16 = fabsf(t_15);
uint8_t t_17 = (t_16 <= (1000000.0f));
if (t_17) {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_18), 0)) tn_panic(217, 16760438828, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16760438828, t_19, v4->len);
float t_20 = ((float *)v4->p)[t_19];
float t_21 = fabsf(t_20);
t_17 = (t_21 <= (1000000.0f));
}
uint8_t t_22 = t_17;
if (t_22) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_23), 0)) tn_panic(217, 16760438828, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v4->len, 0)) tn_panic(1, 16760438828, t_24, v4->len);
float t_25 = ((float *)v4->p)[t_24];
float t_26 = fabsf(t_25);
t_22 = (t_26 <= (1000000.0f));
}
uint8_t t_27 = t_22;
if (t_27) {
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_28), 0)) tn_panic(217, 16760438828, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v4->len, 0)) tn_panic(1, 16760438828, t_29, v4->len);
float t_30 = ((float *)v4->p)[t_29];
t_27 = (t_30 >= (0.001f));
}
uint8_t t_31 = t_27;
if (t_31) {
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_32), 0)) tn_panic(217, 16760438828, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v4->len, 0)) tn_panic(1, 16760438828, t_33, v4->len);
float t_34 = ((float *)v4->p)[t_33];
t_31 = (t_34 <= (100.0f));
}
return t_31;
}
static inline uint8_t f__is_same_volume_scene(S_volume_scene_Effects * v0, int32_t v1, S_volume_scene_Effects * v2, int32_t v3, S_volume_scene_Rules * v4) {
tn_arr * t_1 = v0->f2;
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_2), 0)) tn_panic(217, 16760438832, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16760438832, t_3, t_1->len);
int64_t t_4 = ((int64_t *)t_1->p)[t_3];
tn_arr * t_5 = v2->f2;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_6), 0)) tn_panic(217, 16760438832, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16760438832, t_7, t_5->len);
int64_t t_8 = ((int64_t *)t_5->p)[t_7];
uint8_t t_9 = (t_4 != t_8);
if (!t_9) {
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16760438832, t_11, t_10->len);
tn_str * t_12 = ((tn_str * *)t_10->p)[t_11];
tn_arr * t_13 = v2->f1;
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16760438832, t_14, t_13->len);
tn_str * t_15 = ((tn_str * *)t_13->p)[t_14];
t_9 = ((uint8_t)!tn_streq(t_12, t_15));
}
if (t_9) {
return 0;
}
uint8_t t_16 = v4->f3;
uint8_t t_17 = (!t_16);
if (!t_17) {
tn_arr * t_18 = v0->f2;
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v1, 2, &t_19), 0)) tn_panic(217, 16760438833, 0, 0);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16760438833, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16760438833, t_21, t_18->len);
int64_t t_22 = ((int64_t *)t_18->p)[t_21];
tn_arr * t_23 = v2->f2;
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v3, 2, &t_24), 0)) tn_panic(217, 16760438833, 0, 0);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_24, 1, &t_25), 0)) tn_panic(217, 16760438833, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16760438833, t_26, t_23->len);
int64_t t_27 = ((int64_t *)t_23->p)[t_26];
uint8_t t_28 = ((t_22 | INT64_C(1)) == t_27);
if (t_28) {
tn_arr * t_29 = v0->f3;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_30), 0)) tn_panic(217, 16760438833, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 3, &t_31), 0)) tn_panic(217, 16760438833, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16760438833, t_32, t_29->len);
float t_33 = ((float *)t_29->p)[t_32];
tn_arr * t_34 = v2->f3;
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v3, 4, &t_35), 0)) tn_panic(217, 16760438833, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, 3, &t_36), 0)) tn_panic(217, 16760438833, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16760438833, t_37, t_34->len);
float t_38 = ((float *)t_34->p)[t_37];
t_28 = (t_33 == t_38);
}
t_17 = t_28;
}
return t_17;
}
static void f_synchronize(S_volume_scene_Effects * v0, S_volume_scene_Effects * v1, S_volume_scene_Rules * v2, S_volume_scene_Host * v3) {
tn_map * v4;
int32_t v5;
tn_map * v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
tn_str * v12;
tn_map * t_1 = tn_map_new(0);
v4 = t_1;
tn_arr * t_2 = v1->f0;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
tn_arr *r_5 = v1->f0; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
tn_arr *r_6 = v1->f0; int64_t l_6 = r_6 ? r_6->len : 0; void *d_6 = r_6 ? r_6->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_4, l_5) && tn_fits(INT64_C(0), 0, t_4, l_6), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_4; v5++) {
uint8_t t_7 = f__is_wanted(v1, v5, v2);
uint8_t t_8 = t_7;
if (t_8) {
tn_str * t_9 = ((tn_str * *)d_5)[(int64_t)v5];
uint8_t t_10 = tn_map_find(v4, (int64_t)t_9, 1) != 0;
t_8 = (!t_10);
}
if (t_8) {
tn_str * t_11 = ((tn_str * *)d_6)[(int64_t)v5];
*(int32_t *)tn_map_put(v4, (int64_t)t_11, 1) = v5;
}
}
} else {
for (v5 = 0; v5 < t_4; v5++) {
uint8_t t_12 = f__is_wanted(v1, v5, v2);
uint8_t t_13 = t_12;
if (t_13) {
tn_arr * t_14 = v1->f0;
int64_t t_15 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16760438840, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
uint8_t t_17 = tn_map_find(v4, (int64_t)t_16, 1) != 0;
t_13 = (!t_17);
}
if (t_13) {
tn_arr * t_18 = v1->f0;
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16760438840, t_19, t_18->len);
tn_str * t_20 = ((tn_str * *)t_18->p)[t_19];
*(int32_t *)tn_map_put(v4, (int64_t)t_20, 1) = v5;
}
}

}

tn_map * t_21 = tn_map_new(0);
v6 = t_21;
tn_arr * t_22 = v0->f0;
int32_t t_23 = t_22->len;
int32_t t_24 = t_23;
{
for (v7 = 0; v7 < t_24; v7++) {
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16760438843, t_26, t_25->len);
tn_str * t_27 = ((tn_str * *)t_25->p)[t_26];
int32_t *p_28 = tn_map_find(v4, (int64_t)t_27, 1);
int32_t t_29 = p_28 ? *p_28 : (-1);
v8 = t_29;
uint8_t t_30 = (v8 < 0);
if (!t_30) {
uint8_t t_31 = f__is_same_volume_scene(v0, v7, v1, v8, v2);
t_30 = (!t_31);
}
if (t_30) {
void * t_32 = v3->f0;
((void (*)(void *, int32_t))*(void **)t_32)(t_32, v7);
} else {
uint8_t t_33 = v2->f3;
uint8_t t_34 = t_33;
if (t_34) {
void * t_35 = v3->f1;
uint8_t t_36 = ((uint8_t (*)(void *, int32_t, int32_t))*(void **)t_35)(t_35, v7, v8);
t_34 = (!t_36);
}
if (t_34) {
void * t_37 = v3->f3;
static const struct { int32_t len; char d[32]; } s_38 = { 31, { 73,110,118,97,108,105,100,32,118,111,108,117,109,101,32,102,111,108,108,111,119,32,116,114,97,110,115,102,111,114,109,0 } };
((void (*)(void *, tn_str *))*(void **)t_37)(t_37, ((tn_str *)&s_38));
void * t_39 = v3->f0;
((void (*)(void *, int32_t))*(void **)t_39)(t_39, v7);
} else {
tn_arr * t_40 = v0->f0;
int64_t t_41 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16760438850, t_41, t_40->len);
tn_str * t_42 = ((tn_str * *)t_40->p)[t_41];
*(uint8_t *)tn_map_put(v6, (int64_t)t_42, 1) = 1;
}
}
}

}

tn_arr * t_43 = tn_map_keys(v4, 10, 16760438853);
v9 = t_43;
tn_sort(v9, 10);
int32_t t_44 = v6->len;
v10 = t_44;
v11 = 0;
tn_arr * t_45 = v9;
for (int64_t it_45 = 0; it_45 < t_45->len; it_45++) {
v12 = ((tn_str * *)t_45->p)[it_45];
uint8_t t_46 = tn_map_find(v6, (int64_t)v12, 1) != 0;
if (t_46) {
continue;
}
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_47), 0)) tn_panic(217, 16760438859, 0, 0);
v11 = t_47;
int32_t t_48 = v2->f0;
if ((v11 > t_48)) {
void * t_49 = v3->f3;
tn_str * t_50 = v2->f1;
((void (*)(void *, tn_str *))*(void **)t_49)(t_49, t_50);
return;
}
int32_t t_51 = v2->f0;
if ((v10 >= t_51)) {
void * t_52 = v3->f3;
tn_str * t_53 = v2->f2;
((void (*)(void *, tn_str *))*(void **)t_52)(t_52, t_53);
return;
}
void * t_54 = v3->f2;
int32_t t_55 = *(int32_t *)tn_map_at(v4, (int64_t)v12, 1, 16760438868);
uint8_t t_56 = ((uint8_t (*)(void *, int32_t))*(void **)t_54)(t_54, t_55);
if (t_56) {
v10 = (v10 + 1);
}
}


}
static void f_advance_volume_scene(tn_arr * v0, tn_arr * v1, float v2, void * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
{
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_3 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16760438882, t_3, v1->len);
int32_t t_4 = ((int32_t *)v1->p)[t_3];
if (((t_4 & 2) != 0)) {
continue;
}
int64_t t_5 = (int64_t)v4;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438883, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
float t_8 = tn_min_f32(v2, (0.1f));
float t_9 = tn_min_f32((((float)4) * (0.016666668f)), (t_7 + t_8));
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438883, t_5, v0->len);
((float *)v0->p)[t_5] = t_9;
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16760438884, t_10, v1->len);
int32_t t_11 = ((int32_t *)v1->p)[t_10];
uint8_t t_12 = ((t_11 & 1) == 0);
if (t_12) {
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438884, t_13, v0->len);
float t_14 = ((float *)v0->p)[t_13];
t_12 = (t_14 < (0.016666668f));
}
if (t_12) {
continue;
}
{
for (v5 = 0; v5 < 4; v5++) {
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438886, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
if ((t_16 < (0.016666668f))) {
break;
}
int32_t t_17 = ((int32_t (*)(void *, int32_t))*(void **)v3)(v3, v4);
v6 = t_17;
if ((v6 == 2)) {
int64_t t_18 = (int64_t)v4;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16760438888, t_19, v1->len);
int32_t t_20 = ((int32_t *)v1->p)[t_19];
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16760438888, t_18, v1->len);
((int32_t *)v1->p)[t_18] = (t_20 | 2);
}
if ((v6 != 0)) {
break;
}
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438890, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
((float *)v0->p)[t_21] = (t_22 - (0.016666668f));
}

}

}

}

}
static tn_arr * f_far_first(tn_arr * v0, float v1, float v2, float v3) {
int32_t v4;
tn_arr * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t t_1 = v0->len;
int64_t a_2 = 0, n_2 = tn_range_len(a_2, (t_1 / 3), 16760438897);
tn_arr *t_2 = tn_arr_new(n_2, 4, 16760438897);
float *o_2 = t_2->p;
struct c_mesh_reduce_946 c_mesh_reduce_946 = { a_2, o_2, v0, v1, v2, v3 };
if (tn_par(w_mesh_reduce_852, &c_mesh_reduce_946, sizeof c_mesh_reduce_946, n_2, 29, 0)) {
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v4 = a_2 + i_2;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v4, 3, &t_3), 0)) tn_panic(217, 16760438897, 0, 0);
float t_4 = f__length2(v0, t_3, v1, v2, v3);
o_2[i_2] = t_4;
}
}
v5 = t_2;
int32_t t_5 = v5->len;
tn_arr * t_6 = tn_range(0, t_5, 16760438898);
v6 = t_6;
int32_t t_7 = v6->len;
int32_t t_8 = t_7;
int64_t l_9 = v6->len; void *d_9 = (void *)v6->p;
int64_t l_10 = v5->len; void *d_10 = (void *)v5->p;
{
for (v7 = 1; v7 < t_8; v7++) {
v8 = v7;
for (;;) {
uint8_t t_11 = (v8 > 0);
if (t_11) {
int64_t t_12 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_9, 0)) tn_panic(1, 16760438901, t_12, l_9);
int32_t t_13 = ((int32_t *)d_9)[t_12];
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 16760438901, t_14, l_10);
float t_15 = ((float *)d_10)[t_14];
int64_t t_16 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_9, 0)) tn_panic(1, 16760438901, t_16, l_9);
int32_t t_17 = ((int32_t *)d_9)[t_16];
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_10, 0)) tn_panic(1, 16760438901, t_18, l_10);
float t_19 = ((float *)d_10)[t_18];
t_11 = ((uint8_t)tn_lt_f32(t_15, t_19));
}
if (!t_11) break;
int64_t t_20 = ((int64_t)v8 - (int64_t)1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_9, 0)) tn_panic(1, 16760438902, t_20, l_9);
int32_t t_21 = ((int32_t *)d_9)[t_20];
v9 = t_21;
int64_t t_22 = ((int64_t)v8 - (int64_t)1);
int64_t t_23 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_9, 0)) tn_panic(1, 16760438903, t_23, l_9);
int32_t t_24 = ((int32_t *)d_9)[t_23];
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_9, 0)) tn_panic(1, 16760438903, t_22, l_9);
((int32_t *)d_9)[t_22] = t_24;
int64_t t_25 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_9, 0)) tn_panic(1, 16760438904, t_25, l_9);
((int32_t *)d_9)[t_25] = v9;
v8 = (v8 - 1);
}


}

}

return v6;
}
static inline float f__length2(tn_arr * v0, int32_t v1, float v2, float v3, float v4) {
float v5;
float v6;
float v7;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438912, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
v5 = (t_2 - v2);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 16760438913, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438913, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
v6 = (t_5 - v3);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 16760438914, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438914, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
v7 = (t_8 - v4);
return (((v5 * v5) + (v6 * v6)) + (v7 * v7));
}
static inline void f__put_volume_scene(tn_arr * v0, int32_t v1, float v2, float v3, float v4, float v5) {
int64_t t_1 = (int64_t)v1;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438930, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438930, t_1, v0->len);
((float *)v0->p)[t_1] = ((t_3 * v5) + v2);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_4), 0)) tn_panic(217, 16760438931, 0, 0);
int64_t t_5 = (int64_t)t_4;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_6), 0)) tn_panic(217, 16760438931, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438931, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438931, t_5, v0->len);
((float *)v0->p)[t_5] = ((t_8 * v5) + v3);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_9), 0)) tn_panic(217, 16760438932, 0, 0);
int64_t t_10 = (int64_t)t_9;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_11), 0)) tn_panic(217, 16760438932, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438932, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438932, t_10, v0->len);
((float *)v0->p)[t_10] = ((t_13 * v5) + v4);
}
static void f_put_volume_scene(tn_arr * v0, tn_arr * v1, float v2, float v3, float v4, float v5, uint8_t v6) {
int32_t v7;
int32_t v8;
int32_t v9;
if (v6) {
f__put_volume_scene(v0, 2, v2, v3, v4, v5);
}
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438938, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
((float *)v0->p)[t_1] = (t_2 * v5);
int64_t t_3 = (int64_t)37;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16760438939, t_3, v1->len);
int64_t t_4 = ((uint32_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16760438939, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
int64_t l_6 = v0->len; void *d_6 = (void *)v0->p;
{
for (v7 = 0; v7 < t_5; v7++) {
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v7, 8, &t_7), 0)) tn_panic(217, 16760438940, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow((37 + 1), t_7, &t_8), 0)) tn_panic(217, 16760438940, 0, 0);
v8 = t_8;
f__put_volume_scene(v0, v8, v2, v3, v4, v5);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v8, 6, &t_9), 0)) tn_panic(217, 16760438942, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_6, 0)) tn_panic(1, 16760438942, t_10, l_6);
float t_11 = ((float *)d_6)[t_10];
((float *)d_6)[t_10] = (t_11 * v5);
}

}

f__put_source(v0, 71, v2, v3, v4, v5);
int64_t t_12 = ((int64_t)85 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16760438945, t_12, v1->len);
int64_t t_13 = ((uint32_t *)v1->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16760438945, t_13, 4);
int32_t t_14 = ((int32_t)t_13);
{
for (v9 = 0; v9 < t_14; v9++) {
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v9, 12, &t_15), 0)) tn_panic(217, 16760438945, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(85, t_15, &t_16), 0)) tn_panic(217, 16760438945, 0, 0);
f__put_source(v0, t_16, v2, v3, v4, v5);
}

}

}
static void f__put_source(tn_arr * v0, int32_t v1, float v2, float v3, float v4, float v5) {
f__put_volume_scene(v0, v1, v2, v3, v4, v5);
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_1), 0)) tn_panic(217, 16760438950, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16760438950, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
((float *)v0->p)[t_2] = (t_3 * v5);
}
static inline S_volume_scene_Air f_air_volume_scene(S_volume_scene_Air v0, float v1, float v2, void * v3) {
S_volume_scene_Air v4;
S_vectors_Vec v5;
S_vectors_Vec v6;
S_vectors_Vec v7;
v4 = v0;
if (((uint8_t)tn_lt_f32((0.0f), v1))) {
S_vectors_Vec t_1 = f__three_volume_scene(v3, 0);
v5 = t_1;
uint8_t t_2 = f__is_within(v5, (10000.0f));
if (t_2) {
float t_3 = v4.f0.f0;
float t_4 = v5.f0;
float t_5 = f__push_volume_scene((t_3 + (t_4 * v1)));
float t_6 = v4.f0.f1;
float t_7 = v5.f1;
float t_8 = f__push_volume_scene((t_6 + (t_7 * v1)));
float t_9 = v4.f0.f2;
float t_10 = v5.f2;
float t_11 = f__push_volume_scene((t_9 + (t_10 * v1)));
v4.f0 = ((S_vectors_Vec){ .f0 = t_5, .f1 = t_8, .f2 = t_11 });
}
}
if (((uint8_t)tn_lt_f32((0.0f), v2))) {
S_vectors_Vec t_12 = f__three_volume_scene(v3, 3);
v6 = t_12;
uint8_t t_13 = f__is_within(v6, (100.0f));
if (t_13) {
S_vectors_Vec t_14 = v4.f1;
v7 = t_14;
float t_15 = v7.f0;
float t_16 = v6.f0;
float t_17 = v7.f0;
float t_18 = v7.f1;
float t_19 = v6.f1;
float t_20 = v7.f1;
float t_21 = v7.f2;
float t_22 = v6.f2;
float t_23 = v7.f2;
S_vectors_Vec t_24 = (S_vectors_Vec){ .f0 = (t_15 + ((t_16 - t_17) * v2)), .f1 = (t_18 + ((t_19 - t_20) * v2)), .f2 = (t_21 + ((t_22 - t_23) * v2)) };
v4.f1 = t_24;
}
}
return v4;
}
static inline float f__push_volume_scene(float v0) {
float t_1 = tn_max_f32(v0, (- (100.0f)));
float t_2 = tn_min_f32(t_1, (100.0f));
return t_2;
}
static inline uint8_t f__is_within(S_vectors_Vec v0, float v1) {
float t_1 = v0.f0;
float t_2 = fabsf(t_1);
uint8_t t_3 = (t_2 <= v1);
if (t_3) {
float t_4 = v0.f1;
float t_5 = fabsf(t_4);
t_3 = (t_5 <= v1);
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = fabsf(t_7);
t_6 = (t_8 <= v1);
}
return t_6;
}
static inline S_vectors_Vec f__three_volume_scene(void * v0, int32_t v1) {
float v2;
float v3;
float t_1 = ((float (*)(void *, int32_t))*(void **)v0)(v0, v1);
v2 = t_1;
if ((v2 != v2)) {
return ((S_vectors_Vec){ .f0 = v2, .f1 = v2, .f2 = v2 });
}
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 16760438985, 0, 0);
float t_3 = ((float (*)(void *, int32_t))*(void **)v0)(v0, t_2);
v3 = t_3;
if ((v3 != v3)) {
return ((S_vectors_Vec){ .f0 = v3, .f1 = v3, .f2 = v3 });
}
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_4), 0)) tn_panic(217, 16760438987, 0, 0);
float t_5 = ((float (*)(void *, int32_t))*(void **)v0)(v0, t_4);
return ((S_vectors_Vec){ .f0 = v2, .f1 = v3, .f2 = t_5 });
}
static inline void f__bring_fx_inbox(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__score_at(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_fx_inbox(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static S_fx_inbox_InboxOfC * f_inbox_of_c(int32_t v0) {
S_fx_inbox_InboxOfC * v1;
S_fx_signals_Inbox * t_1 = f_inbox(v0);
tn_arr * t_2 = tn_del_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 5177, 16777216025);
tn_arr * t_3 = tn_del_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 5177, 16777216025);
S_fx_inbox_InboxOfC * t_4 = tn_alloc(sizeof(S_fx_inbox_InboxOfC));
t_4->f0 = t_1;
t_4->f1 = t_2;
t_4->f2 = t_3;
v1 = t_4;
f__tell_fx_inbox(v1);
return v1;
}
static void f__tell_fx_inbox(S_fx_inbox_InboxOfC * v0) {
S_fx_signals_Inbox * v1;
tn_arr * v2;
S_fx_signals_Inbox * t_1 = v0->f0;
v1 = t_1;
tn_arr * t_2 = v0->f2;
v2 = t_2;
int64_t t_3 = (int64_t)0;
int64_t t_4 = v1->f2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216033, t_3, v2->len);
((int64_t *)v2->p)[t_3] = t_4;
int64_t t_5 = (int64_t)1;
tn_arr * t_6 = v1->f1;
int32_t t_7 = t_6->len;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216034, t_5, v2->len);
((int64_t *)v2->p)[t_5] = ((int64_t)t_7);
int64_t t_8 = (int64_t)2;
int64_t t_9 = v1->f3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216035, t_8, v2->len);
((int64_t *)v2->p)[t_8] = t_9;
int64_t t_10 = (int64_t)3;
int64_t t_11 = v1->f4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216036, t_10, v2->len);
((int64_t *)v2->p)[t_10] = t_11;
int64_t t_12 = (int64_t)4;
int64_t t_13 = v1->f5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216037, t_12, v2->len);
((int64_t *)v2->p)[t_12] = t_13;
int64_t t_14 = (int64_t)5;
int64_t t_15 = v1->f9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216038, t_14, v2->len);
((int64_t *)v2->p)[t_14] = t_15;
int64_t t_16 = (int64_t)6;
int64_t t_17 = v1->f10;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216039, t_16, v2->len);
((int64_t *)v2->p)[t_16] = t_17;
int64_t t_18 = (int64_t)7;
int64_t t_19 = v1->f11;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216040, t_18, v2->len);
((int64_t *)v2->p)[t_18] = t_19;
int64_t t_20 = (int64_t)8;
int64_t t_21 = v1->f12;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216041, t_20, v2->len);
((int64_t *)v2->p)[t_20] = t_21;
int64_t t_22 = (int64_t)9;
int64_t t_23 = v1->f8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216042, t_22, v2->len);
((int64_t *)v2->p)[t_22] = t_23;
int64_t t_24 = (int64_t)10;
int64_t t_25 = v1->f13;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216043, t_24, v2->len);
((int64_t *)v2->p)[t_24] = t_25;
int64_t t_26 = (int64_t)11;
int64_t t_27 = v1->f15;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216044, t_26, v2->len);
((int64_t *)v2->p)[t_26] = t_27;
int64_t t_28 = (int64_t)12;
int64_t t_29 = v1->f16;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216045, t_28, v2->len);
((int64_t *)v2->p)[t_28] = t_29;
int64_t t_30 = (int64_t)13;
int64_t t_31 = v1->f6;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216046, t_30, v2->len);
((int64_t *)v2->p)[t_30] = t_31;
int64_t t_32 = (int64_t)14;
int64_t t_33 = v1->f7;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216047, t_32, v2->len);
((int64_t *)v2->p)[t_32] = t_33;
int64_t t_34 = (int64_t)15;
int64_t t_35 = v1->f14;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 16777216048, t_34, v2->len);
((int64_t *)v2->p)[t_34] = t_35;
}
static inline int64_t f__pair_fx_inbox(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int64_t f__low_fx_inbox(int64_t v0) {
return (v0 & INT64_C(4294967295));
}
static inline int64_t f__floats_fx_inbox(float v0, float v1) {
int64_t t_1 = f_bits_gpu(v0);
int64_t t_2 = f_bits_gpu(v1);
int64_t t_3 = f__pair_fx_inbox(t_1, t_2);
return t_3;
}
static inline float f__first_fx_inbox(int64_t v0) {
int64_t t_1 = f__low_fx_inbox(v0);
float t_2 = f_number_gpu(t_1);
return t_2;
}
static inline float f__second_fx_inbox(int64_t v0) {
int64_t t_1 = f__low_fx_inbox((v0 >> (32 & 63)));
float t_2 = f_number_gpu(t_1);
return t_2;
}
static inline S_fx_signals_Signal f__signal_fx_inbox(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_5, v0->len);
int64_t t_6 = ((int64_t *)v0->p)[t_5];
int64_t t_7 = f__low_fx_inbox(t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16777216062, t_7, 4);
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_8, v0->len);
int64_t t_9 = ((int64_t *)v0->p)[t_8];
float t_10 = f__second_fx_inbox(t_9);
int64_t t_11 = (int64_t)3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_11, v0->len);
int64_t t_12 = ((int64_t *)v0->p)[t_11];
float t_13 = f__first_fx_inbox(t_12);
int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_14, v0->len);
int64_t t_15 = ((int64_t *)v0->p)[t_14];
float t_16 = f__second_fx_inbox(t_15);
int64_t t_17 = (int64_t)4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216062, t_17, v0->len);
int64_t t_18 = ((int64_t *)v0->p)[t_17];
float t_19 = f__first_fx_inbox(t_18);
S_vectors_Vec t_20 = f_vec_vectors(t_13, t_16, t_19);
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_21, v0->len);
int64_t t_22 = ((int64_t *)v0->p)[t_21];
float t_23 = f__second_fx_inbox(t_22);
int64_t t_24 = (int64_t)5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_24, v0->len);
int64_t t_25 = ((int64_t *)v0->p)[t_24];
float t_26 = f__first_fx_inbox(t_25);
int64_t t_27 = (int64_t)5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_27, v0->len);
int64_t t_28 = ((int64_t *)v0->p)[t_27];
float t_29 = f__second_fx_inbox(t_28);
S_vectors_Vec t_30 = f_vec_vectors(t_23, t_26, t_29);
int64_t t_31 = (int64_t)6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_31, v0->len);
int64_t t_32 = ((int64_t *)v0->p)[t_31];
float t_33 = f__first_fx_inbox(t_32);
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_34, v0->len);
int64_t t_35 = ((int64_t *)v0->p)[t_34];
float t_36 = f__second_fx_inbox(t_35);
int64_t t_37 = (int64_t)7;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_37, v0->len);
int64_t t_38 = ((int64_t *)v0->p)[t_37];
float t_39 = f__first_fx_inbox(t_38);
int64_t t_40 = (int64_t)7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 16777216063, t_40, v0->len);
int64_t t_41 = ((int64_t *)v0->p)[t_40];
float t_42 = f__second_fx_inbox(t_41);
S_fx_signals_Signal t_43 = (S_fx_signals_Signal){ .f0 = t_2, .f1 = t_4, .f2 = ((int32_t)t_7), .f3 = t_10, .f4 = t_20, .f5 = t_30, .f6 = ((S_fx_effect_Paint){ .f0 = t_33, .f1 = t_36, .f2 = t_39, .f3 = t_42 }) };
return t_43;
}
static inline int64_t f__hand_over(tn_arr * v0, void * v1) {
tn_arr * v2;
int32_t v3;
S_fx_signals_Signal v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(t_2, 8, &t_3), 0)) tn_panic(217, 16777216067, 0, 0);
tn_arr * t_4 = tn_del_arr_fill(t_3, &(int64_t){ INT64_C(0) }, 8, 5177, 16777216067);
v2 = t_4;
v3 = 0;
tn_arr * t_5 = v0;
int32_t t_6 = t_5->len;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
if (tn_counts(v3, INT64_C(8), t_6)) {
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v4 = ((S_fx_signals_Signal *)t_5->p)[it_5];
int64_t t_8 = (int64_t)v3;
int64_t t_9 = v4.f0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216070, t_8, l_7);
((int64_t *)d_7)[t_8] = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 16777216071, 0, 0);
int64_t t_11 = (int64_t)t_10;
int64_t t_12 = v4.f1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216071, t_11, l_7);
((int64_t *)d_7)[t_11] = t_12;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_13), 0)) tn_panic(217, 16777216072, 0, 0);
int64_t t_14 = (int64_t)t_13;
int32_t t_15 = v4.f2;
float t_16 = v4.f3;
int64_t t_17 = f_bits_gpu(t_16);
int64_t t_18 = f__pair_fx_inbox(((int64_t)t_15), t_17);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216072, t_14, l_7);
((int64_t *)d_7)[t_14] = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_19), 0)) tn_panic(217, 16777216073, 0, 0);
int64_t t_20 = (int64_t)t_19;
float t_21 = v4.f4.f0;
float t_22 = v4.f4.f1;
int64_t t_23 = f__floats_fx_inbox(t_21, t_22);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216073, t_20, l_7);
((int64_t *)d_7)[t_20] = t_23;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_24), 0)) tn_panic(217, 16777216074, 0, 0);
int64_t t_25 = (int64_t)t_24;
float t_26 = v4.f4.f2;
float t_27 = v4.f5.f0;
int64_t t_28 = f__floats_fx_inbox(t_26, t_27);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216074, t_25, l_7);
((int64_t *)d_7)[t_25] = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v3, 5, &t_29), 0)) tn_panic(217, 16777216075, 0, 0);
int64_t t_30 = (int64_t)t_29;
float t_31 = v4.f5.f1;
float t_32 = v4.f5.f2;
int64_t t_33 = f__floats_fx_inbox(t_31, t_32);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216075, t_30, l_7);
((int64_t *)d_7)[t_30] = t_33;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_34), 0)) tn_panic(217, 16777216076, 0, 0);
int64_t t_35 = (int64_t)t_34;
float t_36 = v4.f6.f0;
float t_37 = v4.f6.f1;
int64_t t_38 = f__floats_fx_inbox(t_36, t_37);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216076, t_35, l_7);
((int64_t *)d_7)[t_35] = t_38;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v3, 7, &t_39), 0)) tn_panic(217, 16777216077, 0, 0);
int64_t t_40 = (int64_t)t_39;
float t_41 = v4.f6.f2;
float t_42 = v4.f6.f3;
int64_t t_43 = f__floats_fx_inbox(t_41, t_42);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216077, t_40, l_7);
((int64_t *)d_7)[t_40] = t_43;
v3 = (v3 + 8);
}

} else
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v4 = ((S_fx_signals_Signal *)t_5->p)[it_5];
int64_t t_44 = (int64_t)v3;
int64_t t_45 = v4.f0;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216070, t_44, l_7);
((int64_t *)d_7)[t_44] = t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_46), 0)) tn_panic(217, 16777216071, 0, 0);
int64_t t_47 = (int64_t)t_46;
int64_t t_48 = v4.f1;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216071, t_47, l_7);
((int64_t *)d_7)[t_47] = t_48;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_49), 0)) tn_panic(217, 16777216072, 0, 0);
int64_t t_50 = (int64_t)t_49;
int32_t t_51 = v4.f2;
float t_52 = v4.f3;
int64_t t_53 = f_bits_gpu(t_52);
int64_t t_54 = f__pair_fx_inbox(((int64_t)t_51), t_53);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216072, t_50, l_7);
((int64_t *)d_7)[t_50] = t_54;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_55), 0)) tn_panic(217, 16777216073, 0, 0);
int64_t t_56 = (int64_t)t_55;
float t_57 = v4.f4.f0;
float t_58 = v4.f4.f1;
int64_t t_59 = f__floats_fx_inbox(t_57, t_58);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216073, t_56, l_7);
((int64_t *)d_7)[t_56] = t_59;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_60), 0)) tn_panic(217, 16777216074, 0, 0);
int64_t t_61 = (int64_t)t_60;
float t_62 = v4.f4.f2;
float t_63 = v4.f5.f0;
int64_t t_64 = f__floats_fx_inbox(t_62, t_63);
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216074, t_61, l_7);
((int64_t *)d_7)[t_61] = t_64;
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(v3, 5, &t_65), 0)) tn_panic(217, 16777216075, 0, 0);
int64_t t_66 = (int64_t)t_65;
float t_67 = v4.f5.f1;
float t_68 = v4.f5.f2;
int64_t t_69 = f__floats_fx_inbox(t_67, t_68);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216075, t_66, l_7);
((int64_t *)d_7)[t_66] = t_69;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_70), 0)) tn_panic(217, 16777216076, 0, 0);
int64_t t_71 = (int64_t)t_70;
float t_72 = v4.f6.f0;
float t_73 = v4.f6.f1;
int64_t t_74 = f__floats_fx_inbox(t_72, t_73);
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216076, t_71, l_7);
((int64_t *)d_7)[t_71] = t_74;
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v3, 7, &t_75), 0)) tn_panic(217, 16777216077, 0, 0);
int64_t t_76 = (int64_t)t_75;
float t_77 = v4.f6.f2;
float t_78 = v4.f6.f3;
int64_t t_79 = f__floats_fx_inbox(t_77, t_78);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_7, 0)) tn_panic(1, 16777216077, t_76, l_7);
((int64_t *)d_7)[t_76] = t_79;
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v3, 8, &t_80), 0)) tn_panic(217, 16777216078, 0, 0);
v3 = t_80;
}


int32_t t_81 = v0->len;
if ((t_81 > 0)) {
void * t_82 = f__long_at_fx_inbox(v2, INT64_C(0));
int32_t t_83 = v2->len;
f__bring_fx_inbox(v1, t_82, (((int64_t)((int64_t)t_83)) * INT64_C(8)));
}
int32_t t_84 = v0->len;
int64_t t_85 = ((int64_t)t_84);
tn_release(mark); tn_del_out(dr_1); return t_85;
}
static inline int64_t f__best_fx_inbox(S_fx_inbox_InboxOfC * v0, int32_t v1, void * v2, void * v3) {
int32_t v4;
tn_arr * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_signals_Inbox * t_1 = v0->f0;
tn_arr * t_2 = t_1->f1;
int32_t t_3 = t_2->len;
v4 = t_3;
tn_arr * t_4 = tn_del_arr_fill(v4, &(double){ (0.0) }, 8, 5178, 16777216086);
v5 = t_4;
if ((v4 > 0)) {
void * t_5 = f__score_at(v5, INT64_C(0));
f__bring_fx_inbox(t_5, v2, (((int64_t)((int64_t)v4)) * INT64_C(8)));
}
S_fx_signals_Inbox * t_6 = v0->f0;
tn_ks = ks; tn_ksd = 0;
tn_arr * t_7 = f_take_best(t_6, v1, v5);
int64_t t_8 = f__hand_over(t_7, v3);
return t_8;
}
static void f__forget_counts(S_fx_inbox_InboxOfC * v0) {
S_fx_signals_Inbox * v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_fx_signals_Inbox * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v1->f0;
S_fx_signals_Inbox * t_3 = f_inbox(t_2);
#if __SIZEOF_POINTER__ == 8
static const int32_t D_4[] = { 0, 3, 132, 1, 0, 7, -1, 2, 64, 0, -1 };
#else
static const int32_t D_4[] = { 0, 3, 128, 1, 124, 7, -1, 2, 64, 0, -1 };
#endif
S_fx_signals_Inbox * t_5 = tn_keep_made(t_3, ks, D_4);
#if __SIZEOF_POINTER__ == 8
{ static const int32_t D[] = { 0, 3, 132, 1, 0, 0, -1 }; tn_drop_ks(ks, ksd, (void *)(v0->f0), D); }
#else
{ static const int32_t D[] = { 0, 3, 128, 1, 124, 0, -1 }; tn_drop_ks(ks, ksd, (void *)(v0->f0), D); }
#endif
v0->f0 = t_5;
S_fx_signals_Inbox * t_6 = v0->f0;
int64_t t_7 = v1->f2;
t_6->f2 = t_7;
S_fx_signals_Inbox * t_8 = v0->f0;
tn_arr * t_9 = v1->f1;
t_8->f1 = t_9;
}
static inline int64_t f__work_fx_inbox(S_fx_inbox_InboxOfC * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
int64_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v6 = INT64_C(0);
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
tn_arr * t_2 = v0->f2;
void * t_3 = f__long_at_fx_inbox(t_2, INT64_C(0));
int64_t t_4 = f_address_gpu(t_3);
return t_4;
break;
}
case INT64_C(1):
{
tn_arr * t_5 = v0->f1;
void * t_6 = f__long_at_fx_inbox(t_5, INT64_C(0));
f__bring_fx_inbox(t_6, v4, (INT64_C(8) * INT64_C(8)));
int64_t t_7;
S_fx_signals_Inbox * t_8 = v0->f0;
tn_arr * t_9 = v0->f1;
S_fx_signals_Signal t_10 = f__signal_fx_inbox(t_9);
tn_ks = ks; tn_ksd = 0;
uint8_t t_11 = f_submit_fx_signals(t_8, t_10, (v2 != INT64_C(0)), v3);
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_7 = INT64_C(1);
break;
}
default: {
t_7 = INT64_C(0);
break;
}
}
v6 = t_7;
break;
}
case INT64_C(2):
{
S_fx_signals_Inbox * t_13 = v0->f0;
tn_arr * t_14 = t_13->f1;
int64_t t_15 = f__hand_over(t_14, v4);
v6 = t_15;
break;
}
case INT64_C(3):
{
S_fx_signals_Inbox * t_16 = v0->f0;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16777216108, v2, 4);
tn_ks = ks; tn_ksd = 0;
tn_arr * t_17 = f_take_first(t_16, ((int32_t)v2));
int64_t t_18 = f__hand_over(t_17, v4);
v6 = t_18;
break;
}
case INT64_C(4):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16777216109, v2, 4);
tn_ks = ks; tn_ksd = 0;
int64_t t_19 = f__best_fx_inbox(v0, ((int32_t)v2), v5, v4);
v6 = t_19;
break;
}
case INT64_C(5):
{
S_fx_signals_Inbox * t_20 = v0->f0;
int64_t t_21 = t_20->f15;
t_20->f15 = (t_21 + v2);
break;
}
case INT64_C(6):
{
S_fx_signals_Inbox * t_22 = v0->f0;
tn_ks = ks; tn_ksd = ksd;
f_clear_fx_signals(t_22);
break;
}
case INT64_C(7):
{
break;
}
default: __builtin_unreachable();
}
f__tell_fx_inbox(v0);
return v6;
}
static inline int64_t f_operate_inbox(S_fx_inbox_InboxOfC * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 == 7)) {
tn_ks = ks; tn_ksd = ksd;
f__forget_counts(v0);
}
v6 = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_1 = tn_mark();
int64_t dr_2 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_1); tn_del_round(dr_2);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_3 = f__work_fx_inbox(v0, v1, v2, v3, v4, v5);
v6 = t_3;
}
tn_release(m_1); tn_del_round(dr_2);
}
tn_side_exit(&sv0); tn_del_out(dr_2);
return v6;
}
static inline uint8_t f__is_finite_fx_surroundings(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__is_near_fx_surroundings(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (10000000.0f));
}
static inline uint8_t f_is_place(S_vectors_Vec v0) {
float t_1 = v0.f0;
uint8_t t_2 = f__is_near_fx_surroundings(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f__is_near_fx_surroundings(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f__is_near_fx_surroundings(t_7);
t_6 = t_8;
}
return t_6;
}
static inline float f__length_fx_surroundings(S_vectors_Vec v0) {
float t_1 = f_dot_vectors(v0, v0);
float t_2 = sqrtf(t_1);
return t_2;
}
static inline S_fx_surroundings_Hit f_nothing_fx_surroundings(void) {
S_vectors_Vec t_1 = f_up_vectors((0.0f));
return ((S_fx_surroundings_Hit){ .f0 = (1.0f), .f1 = (0.0f), .f2 = t_1, .f3 = 0 });
}
static inline S_fx_surroundings_Hit f__hit_fx_surroundings(float v0, float v1, S_vectors_Vec v2) {
return ((S_fx_surroundings_Hit){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = 1 });
}
static inline uint8_t f__is_sound_fx_surroundings(S_fx_surroundings_Hit v0, float v1) {
S_vectors_Vec t_1 = v0.f2;
uint8_t t_2 = f_is_place(t_1);
uint8_t t_3 = t_2;
if (t_3) {
uint8_t t_4 = f__is_finite_fx_surroundings(v1);
t_3 = t_4;
}
uint8_t t_5 = t_3;
if (t_5) {
t_5 = (v1 > (1e-5f));
}
uint8_t t_6 = t_5;
if (t_6) {
float t_7 = v0.f0;
t_6 = (t_7 >= (0.0f));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v0.f0;
t_8 = (t_9 <= (1.0f));
}
uint8_t t_10 = t_8;
if (t_10) {
float t_11 = v0.f1;
t_10 = (t_11 >= (0.0f));
}
uint8_t t_12 = t_10;
if (t_12) {
float t_13 = v0.f1;
t_12 = (t_13 <= (10000.0f));
}
uint8_t t_14 = t_12;
if (t_14) {
float t_15 = v0.f1;
uint8_t t_16 = ((uint8_t)tn_lt_f32((0.0f), t_15));
if (t_16) {
float t_17 = v0.f0;
t_16 = (t_17 != (0.0f));
}
t_14 = (!t_16);
}
return t_14;
}
static inline S_fx_surroundings_Struck f_first_hit(int32_t v0, S_fx_surroundings_Way v1, void * v2) {
S_fx_surroundings_Struck v3;
int32_t v4;
S_fx_surroundings_Hit v5;
float v6;
S_fx_surroundings_Hit t_1 = f_nothing_fx_surroundings();
v3 = ((S_fx_surroundings_Struck){ .f0 = t_1, .f1 = (-1), .f2 = 0 });
S_vectors_Vec t_2 = v1.f0;
uint8_t t_3 = f_is_place(t_2);
uint8_t t_4 = (!t_3);
if (!t_4) {
S_vectors_Vec t_5 = v1.f1;
uint8_t t_6 = f_is_place(t_5);
t_4 = (!t_6);
}
uint8_t t_7 = t_4;
if (!t_7) {
float t_8 = v1.f2;
uint8_t t_9 = (t_8 >= (0.0f));
if (t_9) {
float t_10 = v1.f2;
t_9 = (t_10 <= (10000.0f));
}
t_7 = (!t_9);
}
if (t_7) {
v3.f2 = 1;
return v3;
}
int32_t t_11 = v0;
{
for (v4 = 0; v4 < t_11; v4++) {
S_fx_surroundings_Hit t_12 = ((S_fx_surroundings_Hit (*)(void *, int32_t))*(void **)v2)(v2, v4);
v5 = t_12;
uint8_t t_13 = v5.f3;
if ((!t_13)) {
continue;
}
S_vectors_Vec t_14 = v5.f2;
float t_15 = f__length_fx_surroundings(t_14);
v6 = t_15;
uint8_t t_16 = f__is_sound_fx_surroundings(v5, v6);
if ((!t_16)) {
int32_t t_17 = v3.f2;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(t_17, 1, &t_18), 0)) tn_panic(217, 16793993272, 0, 0);
v3.f2 = t_18;
continue;
}
S_vectors_Vec t_19 = v5.f2;
S_vectors_Vec t_20 = f___vectors_n_2(t_19, ((1.0f) / v6));
v5.f2 = t_20;
int32_t t_21 = v3.f1;
uint8_t t_22 = (t_21 < 0);
if (!t_22) {
float t_23 = v5.f0;
float t_24 = v3.f0.f0;
t_22 = ((uint8_t)tn_lt_f32(t_23, t_24));
}
if (t_22) {
v3.f0 = v5;
v3.f1 = v4;
}
}

}

return v3;
}
static inline uint8_t f_is_reach(float v0) {
uint8_t t_1 = (v0 >= (1e-5f));
if (t_1) {
t_1 = (v0 <= (0.1f));
}
return t_1;
}
static inline float f__distance_fx_surroundings(S_vectors_Vec v0, void * v1) {
float v2;
uint8_t t_1 = f_is_place(v0);
if ((!t_1)) {
float t_2 = f__nowhere_fx_surroundings();
return t_2;
}
float t_3 = ((float (*)(void *, S_vectors_Vec))*(void **)v1)(v1, v0);
v2 = t_3;
float t_4;
uint8_t t_5 = f__is_near_fx_surroundings(v2);
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = v2;
break;
}
default: {
float t_7 = f__nowhere_fx_surroundings();
t_4 = t_7;
break;
}
}
return t_4;
}
static inline float f__nowhere_fx_surroundings(void) {
return ((0.0f) / (0.0f));
}
static inline uint8_t f__is_known_fx_surroundings(float v0) {
return (v0 == v0);
}
static inline S_vectors_Vec f__slope_fx_surroundings(S_vectors_Vec v0, float v1, void * v2) {
S_vectors_Vec v3;
S_vectors_Vec v4;
S_vectors_Vec v5;
S_vectors_Vec t_1 = f_vec_vectors(v1, (0.0f), (0.0f));
v3 = t_1;
S_vectors_Vec t_2 = f_up_vectors(v1);
v4 = t_2;
S_vectors_Vec t_3 = f_vec_vectors((0.0f), (0.0f), v1);
v5 = t_3;
S_vectors_Vec t_4 = f___vectors(v0, v3);
float t_5 = f__distance_fx_surroundings(t_4, v2);
S_vectors_Vec t_6 = f___vectors_n(v0, v3);
float t_7 = f__distance_fx_surroundings(t_6, v2);
S_vectors_Vec t_8 = f___vectors(v0, v4);
float t_9 = f__distance_fx_surroundings(t_8, v2);
S_vectors_Vec t_10 = f___vectors_n(v0, v4);
float t_11 = f__distance_fx_surroundings(t_10, v2);
S_vectors_Vec t_12 = f___vectors(v0, v5);
float t_13 = f__distance_fx_surroundings(t_12, v2);
S_vectors_Vec t_14 = f___vectors_n(v0, v5);
float t_15 = f__distance_fx_surroundings(t_14, v2);
S_vectors_Vec t_16 = f_vec_vectors((t_5 - t_7), (t_9 - t_11), (t_13 - t_15));
return t_16;
}
static inline S_fx_surroundings_Hit f_hit_distances(S_fx_surroundings_Way v0, float v1, void * v2) {
S_vectors_Vec v3;
float v4;
float v5;
int32_t v6;
float v7;
S_vectors_Vec v8;
float v9;
float v10;
S_vectors_Vec v11;
float v12;
S_vectors_Vec v13;
S_vectors_Vec t_1 = v0.f1;
S_vectors_Vec t_2 = v0.f0;
S_vectors_Vec t_3 = f___vectors_n(t_1, t_2);
v3 = t_3;
float t_4 = f__length_fx_surroundings(v3);
v4 = t_4;
uint8_t t_5 = f__is_finite_fx_surroundings(v4);
if ((!t_5)) {
S_fx_surroundings_Hit t_6 = f_nothing_fx_surroundings();
return t_6;
}
v5 = (0.0f);
{
for (v6 = 0; v6 < 48; v6++) {
float t_7;
uint8_t t_8 = (v4 > (1e-8f));
switch (t_8) {
case INT64_C(1):
{
t_7 = (v5 / v4);
break;
}
default: {
t_7 = (0.0f);
break;
}
}
v7 = t_7;
S_vectors_Vec t_9 = v0.f0;
S_vectors_Vec t_10 = f___vectors_n_2(v3, v7);
S_vectors_Vec t_11 = f___vectors(t_9, t_10);
v8 = t_11;
float t_12 = f__distance_fx_surroundings(v8, v2);
v9 = t_12;
uint8_t t_13 = f__is_known_fx_surroundings(v9);
if ((!t_13)) {
S_fx_surroundings_Hit t_14 = f_nothing_fx_surroundings();
return t_14;
}
float t_15 = v0.f2;
v10 = (v9 - t_15);
if ((v10 <= v1)) {
S_vectors_Vec t_16 = f__slope_fx_surroundings(v8, v1, v2);
v11 = t_16;
float t_17 = f__length_fx_surroundings(v11);
v12 = t_17;
uint8_t t_18 = f__is_finite_fx_surroundings(v12);
uint8_t t_19 = t_18;
if (t_19) {
t_19 = (v12 > (1e-8f));
}
if ((!t_19)) {
S_fx_surroundings_Hit t_20 = f_nothing_fx_surroundings();
return t_20;
}
S_vectors_Vec t_21 = f___vectors_n_2(v11, ((1.0f) / v12));
v13 = t_21;
uint8_t t_22 = (v7 == (0.0f));
if (t_22) {
t_22 = (v10 >= (- v1));
}
uint8_t t_23 = t_22;
if (t_23) {
float t_24 = f_dot_vectors(v3, v13);
t_23 = (t_24 >= (0.0f));
}
if (t_23) {
S_fx_surroundings_Hit t_25 = f_nothing_fx_surroundings();
return t_25;
}
float t_26;
uint8_t t_27 = (v7 == (0.0f));
switch (t_27) {
case INT64_C(1):
{
float t_28 = tn_max_f32((0.0f), (- v10));
t_26 = t_28;
break;
}
default: {
t_26 = (0.0f);
break;
}
}
S_fx_surroundings_Hit t_29 = f__hit_fx_surroundings(v7, t_26, v13);
return t_29;
}
if ((v5 >= v4)) {
S_fx_surroundings_Hit t_30 = f_nothing_fx_surroundings();
return t_30;
}
float t_31 = tn_min_f32(v4, (v5 + v10));
v5 = t_31;
}

}

S_fx_surroundings_Hit t_32 = f_nothing_fx_surroundings();
return t_32;
}
static inline uint8_t f_is_step(float v0) {
uint8_t t_1 = (v0 >= (0.01f));
if (t_1) {
t_1 = (v0 <= (100.0f));
}
return t_1;
}
static inline S_fx_surroundings_Ground f__ground_fx_surroundings(S_fx_surroundings_Way v0, S_vectors_Vec v1, float v2, void * v3) {
S_fx_surroundings_Ground v4;
float v5;
S_vectors_Vec t_1 = v0.f0;
S_vectors_Vec t_2 = f___vectors_n_2(v1, v2);
S_vectors_Vec t_3 = f___vectors(t_1, t_2);
S_fx_surroundings_Ground t_4 = ((S_fx_surroundings_Ground (*)(void *, S_vectors_Vec))*(void **)v3)(v3, t_3);
v4 = t_4;
uint8_t t_5 = v4.f2;
if ((!t_5)) {
return v4;
}
S_vectors_Vec t_6 = v4.f1;
float t_7 = f__length_fx_surroundings(t_6);
v5 = t_7;
float t_8 = v4.f0;
uint8_t t_9 = f__is_finite_fx_surroundings(t_8);
uint8_t t_10 = t_9;
if (t_10) {
S_vectors_Vec t_11 = v4.f1;
uint8_t t_12 = f_is_place(t_11);
t_10 = t_12;
}
uint8_t t_13 = t_10;
if (t_13) {
uint8_t t_14 = f__is_finite_fx_surroundings(v5);
t_13 = t_14;
}
uint8_t t_15 = t_13;
if (t_15) {
t_15 = (v5 > (1e-5f));
}
v4.f2 = t_15;
S_vectors_Vec t_16 = v4.f1;
S_vectors_Vec t_17 = f___vectors_n_2(t_16, ((1.0f) / v5));
v4.f1 = t_17;
return v4;
}
static inline S_fx_surroundings_Hit f__crossing_fx_surroundings(S_fx_surroundings_Way v0, S_vectors_Vec v1, float v2, float v3, S_fx_surroundings_Ground v4, void * v5) {
float v6;
float v7;
S_fx_surroundings_Ground v8;
int32_t v9;
float v10;
S_fx_surroundings_Ground v11;
v6 = v2;
v7 = v3;
v8 = v4;
{
for (v9 = 0; v9 < 10; v9++) {
v10 = ((v6 + v7) * (0.5f));
S_fx_surroundings_Ground t_1 = f__ground_fx_surroundings(v0, v1, v10, v5);
v11 = t_1;
uint8_t t_2 = v11.f2;
if ((!t_2)) {
S_fx_surroundings_Hit t_3 = f_nothing_fx_surroundings();
return t_3;
}
float t_4 = v11.f0;
float t_5 = v0.f2;
if (((uint8_t)tn_lt_f32((0.0f), (t_4 - t_5)))) {
v6 = v10;
} else {
v7 = v10;
v8 = v11;
}
}

}

S_vectors_Vec t_6 = v8.f1;
S_fx_surroundings_Hit t_7 = f__hit_fx_surroundings(v6, (0.0f), t_6);
return t_7;
}
static inline S_fx_surroundings_Hit f_hit_ground(S_fx_surroundings_Way v0, float v1, void * v2) {
S_vectors_Vec v3;
float v4;
int32_t v5;
S_fx_surroundings_Ground v6;
float v7;
float v8;
int32_t v9;
float v10;
S_fx_surroundings_Ground v11;
S_vectors_Vec t_1 = v0.f1;
S_vectors_Vec t_2 = v0.f0;
S_vectors_Vec t_3 = f___vectors_n(t_1, t_2);
v3 = t_3;
float t_4 = f__length_fx_surroundings(v3);
v4 = t_4;
uint8_t t_5 = f__is_finite_fx_surroundings(v4);
if ((!t_5)) {
S_fx_surroundings_Hit t_6 = f_nothing_fx_surroundings();
return t_6;
}
double t_7 = tn_max_f64((f_ceil((((double)v4) / ((double)v1)))), (1.0));
double t_8 = tn_min_f64(t_7, (64.0));
int32_t t_9 = tn_f2i32(t_8);
v5 = t_9;
S_fx_surroundings_Ground t_10 = f__ground_fx_surroundings(v0, v3, (0.0f), v2);
v6 = t_10;
uint8_t t_11 = v6.f2;
if ((!t_11)) {
S_fx_surroundings_Hit t_12 = f_nothing_fx_surroundings();
return t_12;
}
float t_13 = v6.f0;
float t_14 = v0.f2;
v7 = (t_13 - t_14);
uint8_t t_15 = ((uint8_t)tn_lt_f32(v7, (0.0f)));
if (!t_15) {
uint8_t t_16 = (v7 <= (0.001f));
if (t_16) {
S_vectors_Vec t_17 = v6.f1;
float t_18 = f_dot_vectors(v3, t_17);
t_16 = ((uint8_t)tn_lt_f32(t_18, (0.0f)));
}
t_15 = t_16;
}
if (t_15) {
float t_19 = tn_max_f32((0.0f), (- v7));
S_vectors_Vec t_20 = v6.f1;
S_fx_surroundings_Hit t_21 = f__hit_fx_surroundings((0.0f), t_19, t_20);
return t_21;
}
v8 = (0.0f);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_22), 0)) tn_panic(217, 16793993382, 0, 0);
int32_t t_23 = t_22;
{
for (v9 = 1; v9 < t_23; v9++) {
v10 = (((float)v9) / ((float)v5));
S_fx_surroundings_Ground t_24 = f__ground_fx_surroundings(v0, v3, v10, v2);
v11 = t_24;
uint8_t t_25 = v11.f2;
if ((!t_25)) {
S_fx_surroundings_Hit t_26 = f_nothing_fx_surroundings();
return t_26;
}
float t_27 = v11.f0;
float t_28 = v0.f2;
if (((t_27 - t_28) <= (0.0f))) {
S_fx_surroundings_Hit t_29 = f__crossing_fx_surroundings(v0, v3, v8, v10, v11, v2);
return t_29;
}
v8 = v10;
}

}

S_fx_surroundings_Hit t_30 = f_nothing_fx_surroundings();
return t_30;
}
static inline uint8_t f_is_field(int64_t v0, float v1) {
uint8_t t_1 = (v0 != INT64_C(0));
if (t_1) {
t_1 = (v1 >= (0.0f));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v1 <= (16.0f));
}
return t_2;
}
static inline uint8_t f__is_push(S_vectors_Vec v0) {
float t_1 = v0.f0;
float t_2 = fabsf(t_1);
uint8_t t_3 = (t_2 <= (100.0f));
if (t_3) {
float t_4 = v0.f1;
float t_5 = fabsf(t_4);
t_3 = (t_5 <= (100.0f));
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
float t_8 = fabsf(t_7);
t_6 = (t_8 <= (100.0f));
}
return t_6;
}
static inline float f__within_fx_surroundings(float v0) {
float t_1 = tn_max_f32(v0, (- (1000.0f)));
float t_2 = tn_min_f32(t_1, (1000.0f));
return t_2;
}
static inline S_fx_surroundings_Push f_push_at(S_vectors_Vec v0, tn_arr * v1, void * v2) {
S_fx_surroundings_Push v3;
int32_t v4;
S_fx_surroundings_Pushed v5;
float v6;
S_vectors_Vec t_1 = f_up_vectors((0.0f));
v3 = ((S_fx_surroundings_Push){ .f0 = t_1, .f1 = 0, .f2 = 0, .f3 = 0, .f4 = 0 });
float t_2 = v0.f0;
uint8_t t_3 = f__is_finite_fx_surroundings(t_2);
uint8_t t_4 = (!t_3);
if (!t_4) {
float t_5 = v0.f1;
uint8_t t_6 = f__is_finite_fx_surroundings(t_5);
t_4 = (!t_6);
}
uint8_t t_7 = t_4;
if (!t_7) {
float t_8 = v0.f2;
uint8_t t_9 = f__is_finite_fx_surroundings(t_8);
t_7 = (!t_9);
}
if (t_7) {
v3.f4 = 1;
return v3;
}
int32_t t_10 = v1->len;
int32_t t_11 = t_10;
{
for (v4 = 0; v4 < t_11; v4++) {
int32_t t_12 = v3.f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 16793993420, 0, 0);
v3.f1 = t_13;
S_fx_surroundings_Pushed t_14 = ((S_fx_surroundings_Pushed (*)(void *, int32_t))*(void **)v2)(v2, v4);
v5 = t_14;
uint8_t t_15 = v5.f1;
if ((!t_15)) {
int32_t t_16 = v3.f3;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 16793993423, 0, 0);
v3.f3 = t_17;
continue;
}
S_vectors_Vec t_18 = v5.f0;
uint8_t t_19 = f__is_push(t_18);
if ((!t_19)) {
int32_t t_20 = v3.f4;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 1, &t_21), 0)) tn_panic(217, 16793993427, 0, 0);
v3.f4 = t_21;
continue;
}
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16793993430, t_22, v1->len);
float t_23 = ((float *)v1->p)[t_22];
v6 = t_23;
float t_24 = v3.f0.f0;
float t_25 = v5.f0.f0;
float t_26 = f__within_fx_surroundings((t_24 + (t_25 * v6)));
float t_27 = v3.f0.f1;
float t_28 = v5.f0.f1;
float t_29 = f__within_fx_surroundings((t_27 + (t_28 * v6)));
float t_30 = v3.f0.f2;
float t_31 = v5.f0.f2;
float t_32 = f__within_fx_surroundings((t_30 + (t_31 * v6)));
S_vectors_Vec t_33 = f_vec_vectors(t_26, t_29, t_32);
v3.f0 = t_33;
int32_t t_34 = v3.f2;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(t_34, 1, &t_35), 0)) tn_panic(217, 16793993432, 0, 0);
v3.f2 = t_35;
}

}

return v3;
}
static inline uint64_t f_f64_bits_core(double v0) { return x_fdg_encoding_f64_bits(v0); }
static inline uint8_t f__is_finite_fx_signals(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f__are_finite_fx_signals(S_vectors_Vec v0) {
float t_1 = v0.f0;
uint8_t t_2 = f__is_finite_fx_signals(t_1);
uint8_t t_3 = t_2;
if (t_3) {
float t_4 = v0.f1;
uint8_t t_5 = f__is_finite_fx_signals(t_4);
t_3 = t_5;
}
uint8_t t_6 = t_3;
if (t_6) {
float t_7 = v0.f2;
uint8_t t_8 = f__is_finite_fx_signals(t_7);
t_6 = t_8;
}
return t_6;
}
static inline S_fx_signals_Inbox * f_inbox(int32_t v0) {
int32_t t_1 = 1 > v0 ? 1 : v0;
int32_t t_2 = 65536 < t_1 ? 65536 : t_1;
tn_arr * t_3 = tn_arr_new(0, sizeof(S_fx_signals_Signal), 21424505013);
S_fx_signals_Inbox * t_4 = tn_alloc(sizeof(S_fx_signals_Inbox));
t_4->f0 = t_2;
t_4->f1 = t_3;
t_4->f2 = INT64_C(1);
t_4->f3 = INT64_C(0);
t_4->f4 = INT64_C(0);
t_4->f5 = INT64_C(0);
t_4->f6 = INT64_C(0);
t_4->f7 = INT64_C(0);
t_4->f8 = INT64_C(0);
t_4->f9 = INT64_C(0);
t_4->f10 = INT64_C(0);
t_4->f11 = INT64_C(0);
t_4->f12 = INT64_C(0);
t_4->f13 = INT64_C(0);
t_4->f14 = INT64_C(0);
t_4->f15 = INT64_C(0);
t_4->f16 = INT64_C(0);
return t_4;
}
static inline uint8_t f__is_sound_fx_signals(S_fx_signals_Signal v0) {
S_fx_effect_Paint v1;
S_fx_effect_Paint t_1 = v0.f6;
v1 = t_1;
S_vectors_Vec t_2 = v0.f4;
uint8_t t_3 = f__are_finite_fx_signals(t_2);
uint8_t t_4 = (!t_3);
if (!t_4) {
S_vectors_Vec t_5 = v0.f5;
uint8_t t_6 = f__are_finite_fx_signals(t_5);
t_4 = (!t_6);
}
uint8_t t_7 = t_4;
if (!t_7) {
float t_8 = v1.f0;
uint8_t t_9 = f__is_finite_fx_signals(t_8);
t_7 = (!t_9);
}
uint8_t t_10 = t_7;
if (!t_10) {
float t_11 = v1.f1;
uint8_t t_12 = f__is_finite_fx_signals(t_11);
t_10 = (!t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
float t_14 = v1.f2;
uint8_t t_15 = f__is_finite_fx_signals(t_14);
t_13 = (!t_15);
}
uint8_t t_16 = t_13;
if (!t_16) {
float t_17 = v1.f3;
uint8_t t_18 = f__is_finite_fx_signals(t_17);
t_16 = (!t_18);
}
if (t_16) {
return 0;
}
float t_19 = v0.f3;
uint8_t t_20 = ((uint8_t)tn_lt_f32((0.0f), t_19));
if (t_20) {
float t_21 = v0.f3;
t_20 = (t_21 <= (10000.0f));
}
uint8_t t_22 = t_20;
if (t_22) {
int32_t t_23 = v0.f2;
uint8_t t_24 = (t_23 == 0);
if (!t_24) {
int64_t t_25 = v0.f0;
t_24 = (t_25 != INT64_C(0));
}
t_22 = t_24;
}
return t_22;
}
static inline int32_t f__last_of_fx_signals(S_fx_signals_Inbox * v0, int64_t v1) {
int32_t v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_4 = v0->f1;
tn_arr * t_5 = v0->f1;
int32_t t_6 = t_5->len;
int64_t t_7 = (((int64_t)t_6 - (int64_t)1) - (int64_t)v2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 21424505025, t_7, t_4->len);
int64_t t_8 = ((S_fx_signals_Signal *)t_4->p)[t_7].f0;
if ((t_8 == v1)) {
tn_arr * t_9 = v0->f1;
int32_t t_10 = t_9->len;
return ((t_10 - 1) - v2);
}
}

}

return (-1);
}
static inline uint8_t f_submit_fx_signals(S_fx_signals_Inbox * v0, S_fx_signals_Signal v1, uint8_t v2, int64_t v3) {
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = v0->f3;
v0->f3 = (t_1 + INT64_C(1));
uint8_t t_2 = (v3 == INT64_C(0));
if (!t_2) {
int64_t t_3 = v0->f2;
t_2 = (v3 != t_3);
}
if (t_2) {
int64_t t_4 = v0->f12;
v0->f12 = (t_4 + INT64_C(1));
return 0;
}
if ((!v2)) {
int64_t t_5 = v0->f10;
v0->f10 = (t_5 + INT64_C(1));
return 0;
}
uint8_t t_6 = f__is_sound_fx_signals(v1);
if ((!t_6)) {
int64_t t_7 = v0->f11;
v0->f11 = (t_7 + INT64_C(1));
return 0;
}
int32_t t_8 = v1.f2;
if ((t_8 == 1)) {
int64_t t_9 = v1.f0;
int32_t t_10 = f__last_of_fx_signals(v0, t_9);
v4 = t_10;
uint8_t t_11 = (v4 >= 0);
if (t_11) {
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21424505047, t_13, t_12->len);
int32_t t_14 = ((S_fx_signals_Signal *)t_12->p)[t_13].f2;
t_11 = (t_14 == 1);
}
if (t_11) {
tn_arr * t_15 = v0->f1;
int64_t t_16 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 21424505048, t_16, t_15->len);
S_vectors_Vec t_17 = v1.f4;
((S_fx_signals_Signal *)t_15->p)[t_16].f4 = t_17;
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 21424505049, t_19, t_18->len);
S_vectors_Vec t_20 = v1.f5;
((S_fx_signals_Signal *)t_18->p)[t_19].f5 = t_20;
int64_t t_21 = v0->f5;
v0->f5 = (t_21 + INT64_C(1));
int64_t t_22 = v0->f4;
v0->f4 = (t_22 + INT64_C(1));
return 1;
}
}
tn_arr * t_23 = v0->f1;
int32_t t_24 = t_23->len;
int32_t t_25 = v0->f0;
if ((t_24 >= t_25)) {
int32_t t_26 = v1.f2;
uint8_t t_27 = (t_26 >= 2);
if (t_27) {
tn_ks = ks; tn_ksd = 0;
uint8_t t_28 = f__goes_into_end(v0, v1);
t_27 = t_28;
}
if (t_27) {
return 1;
}
uint8_t t_29 = f__make_room_fx_signals(v0, v1);
if ((!t_29)) {
return 0;
}
}
tn_arr * t_30 = v0->f1;
if (__builtin_expect(t_30->len == t_30->cap, 0)) tn_grow_in(t_30, sizeof(S_fx_signals_Signal), ks);
((S_fx_signals_Signal *)t_30->p)[t_30->len++] = v1;
int64_t t_31 = v0->f4;
v0->f4 = (t_31 + INT64_C(1));
return 1;
}
static inline int32_t f__first_start(S_fx_signals_Inbox * v0) {
int32_t v1;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f1; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_3; v1++) {
int64_t t_5 = (int64_t)v1;
int32_t t_6 = ((S_fx_signals_Signal *)d_4)[t_5].f2;
if ((t_6 < 2)) {
return v1;
}
}
} else {
for (v1 = 0; v1 < t_3; v1++) {
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 21424505065, t_8, t_7->len);
int32_t t_9 = ((S_fx_signals_Signal *)t_7->p)[t_8].f2;
if ((t_9 < 2)) {
return v1;
}
}

}

return (-1);
}
static inline uint8_t f__goes_into_end(S_fx_signals_Inbox * v0, S_fx_signals_Signal v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1;
int32_t t_2 = f__first_start(v0);
uint8_t t_3 = (t_2 < 0);
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = v1.f0;
int32_t t_5 = f__last_of_fx_signals(v0, t_4);
t_1 = t_5;
break;
}
default: {
t_1 = (-1);
break;
}
}
v2 = t_1;
if ((v2 < 0)) {
return 0;
}
int32_t t_6 = v1.f2;
if ((t_6 == 3)) {
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 21424505073, t_8, t_7->len);
((S_fx_signals_Signal *)t_7->p)[t_8] = v1;
}
int64_t t_9 = v0->f6;
v0->f6 = (t_9 + INT64_C(1));
int64_t t_10 = v0->f4;
v0->f4 = (t_10 + INT64_C(1));
return 1;
}
static inline uint8_t f__make_room_fx_signals(S_fx_signals_Inbox * v0, S_fx_signals_Signal v1) {
int32_t v2;
int32_t t_1 = f__first_start(v0);
v2 = t_1;
int32_t t_2 = v1.f2;
uint8_t t_3 = (t_2 < 2);
if (!t_3) {
uint8_t t_4 = (v2 < 0);
if (t_4) {
tn_arr * t_5 = v0->f1;
int32_t t_6 = t_5->len;
int32_t t_7 = v0->f0;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(2, t_7, &t_8), 0)) tn_panic(217, 21424505082, 0, 0);
t_4 = (t_6 >= t_8);
}
t_3 = t_4;
}
if (t_3) {
int64_t t_9 = v0->f9;
v0->f9 = (t_9 + INT64_C(1));
return 0;
}
if ((v2 < 0)) {
int64_t t_10 = v0->f7;
v0->f7 = (t_10 + INT64_C(1));
return 1;
}
tn_arr * t_11 = v0->f1;
int64_t t_12 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 21424505090, t_12, t_11->len);
S_fx_signals_Signal t_13 = ((S_fx_signals_Signal *)t_11->p)[t_12];
tn_remove_at(t_11, t_12, sizeof(S_fx_signals_Signal));
int64_t t_14 = v0->f8;
v0->f8 = (t_14 + INT64_C(1));
return 1;
}
static void f__keep_rest(S_fx_signals_Inbox * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v2 = 0;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
tn_arr *r_5 = v0->f1; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4) && tn_fits(INT64_C(0), 0, t_3, l_5) && tn_counts_in(v2, INT64_C(1), 0, t_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) {
uint8_t t_6 = ((tn_u8 *)d_4)[(int64_t)v3];
if (t_6) {
continue;
}
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)v2;
S_fx_signals_Signal t_9 = ((S_fx_signals_Signal *)d_5)[(int64_t)v3];
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 21424505104, t_8, t_7->len);
((S_fx_signals_Signal *)t_7->p)[t_8] = t_9;
v2 = (v2 + 1);
}
} else {
for (v3 = 0; v3 < t_3; v3++) {
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 21424505103, t_10, l_4);
uint8_t t_11 = ((tn_u8 *)d_4)[t_10];
if (t_11) {
continue;
}
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)v2;
tn_arr * t_14 = v0->f1;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 21424505104, t_15, t_14->len);
S_fx_signals_Signal t_16 = ((S_fx_signals_Signal *)t_14->p)[t_15];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 21424505104, t_13, t_12->len);
((S_fx_signals_Signal *)t_12->p)[t_13] = t_16;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_17), 0)) tn_panic(217, 21424505105, 0, 0);
v2 = t_17;
}

}

for (;;) {
tn_arr * t_18 = v0->f1;
int32_t t_19 = t_18->len;
if (!(t_19 > v2)) break;
tn_arr * t_20 = v0->f1;
if (__builtin_expect(t_20->len == 0, 0)) tn_panic(4, 21424505107, 0, 0);
S_fx_signals_Signal t_21 = ((S_fx_signals_Signal *)t_20->p)[--t_20->len];
}


}
static tn_arr * f_take_first(S_fx_signals_Inbox * v0, int32_t v1) {
int32_t v2;
tn_arr * v3;
tn_arr * v4;
int32_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2 < v1 ? t_2 : v1;
v2 = t_3;
tn_arr * t_4 = v0->f1;
tn_arr * t_5 = tn_arr_slice(t_4, 0, (int64_t)v2, sizeof(S_fx_signals_Signal), -1, 21424505112);
v3 = t_5;
tn_arr * t_6 = v0->f1;
int32_t t_7 = t_6->len;
tn_arr * t_8 = tn_del_arr_fill(t_7, &(uint8_t){ 0 }, 1, 5180, 21424505113);
v4 = t_8;
int32_t t_9 = v2;
int64_t l_10 = v4->len; void *d_10 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_9, l_10), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_9; v5++) {
int64_t t_11 = (int64_t)v5;
((tn_u8 *)d_10)[t_11] = 1;
}
} else {
for (v5 = 0; v5 < t_9; v5++) {
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_10, 0)) tn_panic(1, 21424505114, t_12, l_10);
((tn_u8 *)d_10)[t_12] = 1;
}

}

tn_ks = ks; tn_ksd = 0;
f__keep_rest(v0, v4);
int64_t t_13 = v0->f13;
v0->f13 = (t_13 + ((int64_t)v2));
return v3;
}
static tn_arr * f_take_best(S_fx_signals_Inbox * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_arr * v5;
int32_t v6;
tn_arr * v7;
S_fx_signals_Signal v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
v3 = t_2;
tn_arr * t_3 = tn_arr_new(0, sizeof(S_fx_signals_Signal), 21424505123);
v4 = t_3;
uint8_t t_4 = (v1 < 1);
if (!t_4) {
t_4 = (v3 == 0);
}
if (t_4) {
return v4;
}
tn_arr * t_5 = tn_del_arr_fill(v3, &(uint8_t){ 0 }, 1, 5168, 21424505125);
v5 = t_5;
int32_t t_6 = v3;
int64_t l_7 = v5->len; void *d_7 = (void *)v5->p;
tn_arr *r_8 = v0->f1; int64_t l_8 = r_8 ? r_8->len : 0; void *d_8 = r_8 ? r_8->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits(INT64_C(0), 0, t_6, l_8), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_6; v6++) {
int64_t t_9 = (int64_t)v6;
int64_t t_10 = (int64_t)v6;
int32_t t_11 = ((S_fx_signals_Signal *)d_8)[t_10].f2;
if (__builtin_expect((uint8_t)t_11 != t_11, 0)) tn_panic(17, 21424505126, t_11, 1);
((tn_u8 *)d_7)[t_9] = t_11;
}
} else {
for (v6 = 0; v6 < t_6; v6++) {
int64_t t_12 = (int64_t)v6;
tn_arr * t_13 = v0->f1;
int64_t t_14 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 21424505126, t_14, t_13->len);
int32_t t_15 = ((S_fx_signals_Signal *)t_13->p)[t_14].f2;
if (__builtin_expect((uint8_t)t_15 != t_15, 0)) tn_panic(17, 21424505126, t_15, 1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_7, 0)) tn_panic(1, 21424505126, t_12, l_7);
((tn_u8 *)d_7)[t_12] = t_15;
}

}

int32_t t_16 = v3 < v1 ? v3 : v1;
tn_arr * t_17 = tn_del_arr_fill(t_16, &(int32_t){ 0 }, 4, 5173, 21424505127);
v7 = t_17;
tn_arr * t_18 = v0->f1;
tn_arr *x_19 = t_18;
int64_t n_19 = x_19->len;
S_fx_signals_Signal *p_19 = x_19->p;
tn_arr *t_19 = tn_arr_new(n_19, 8, 21424505128);
int64_t *o_19 = t_19->p;
struct c_mesh_reduce_1322 c_mesh_reduce_1322 = { p_19, o_19 };
if (tn_par(w_mesh_reduce_1195, &c_mesh_reduce_1322, sizeof c_mesh_reduce_1322, n_19, 6, 0)) {
} else {
for (int64_t i_19 = 0; i_19 < n_19; i_19++) {
v8 = p_19[i_19];
int64_t t_20 = v8.f0;
o_19[i_19] = t_20;
}
}
int32_t t_21 = v7->len;
int32_t t_22 = f_rank_cue_graph(t_19, v5, v2, t_21, v7);
v9 = t_22;
tn_arr * t_23 = tn_del_arr_fill(v3, &(uint8_t){ 0 }, 1, 5180, 21424505129);
v10 = t_23;
int32_t t_24 = v9;
{
for (v11 = 0; v11 < t_24; v11++) {
int64_t t_25 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v7->len, 0)) tn_panic(1, 21424505131, t_25, v7->len);
int32_t t_26 = ((int32_t *)v7->p)[t_25];
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v10->len, 0)) tn_panic(1, 21424505131, t_27, v10->len);
((tn_u8 *)v10->p)[t_27] = 1;
tn_arr * t_28 = v0->f1;
int64_t t_29 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v7->len, 0)) tn_panic(1, 21424505132, t_29, v7->len);
int32_t t_30 = ((int32_t *)v7->p)[t_29];
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 21424505132, t_31, t_28->len);
S_fx_signals_Signal t_32 = ((S_fx_signals_Signal *)t_28->p)[t_31];
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, sizeof(S_fx_signals_Signal));
((S_fx_signals_Signal *)v4->p)[v4->len++] = t_32;
}

}

tn_ks = ks; tn_ksd = 0;
f__keep_rest(v0, v10);
int64_t t_33 = v0->f14;
v0->f14 = (t_33 + ((int64_t)v9));
int64_t t_34 = v0->f13;
v0->f13 = (t_34 + ((int64_t)v9));
return v4;
}
static inline void f_clear_fx_signals(S_fx_signals_Inbox * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_arr_new_in(ks, 0, sizeof(S_fx_signals_Signal), 21424505147);
{ static const int32_t D[] = { 0, 2, 64, 0, -1 }; tn_drop_ks(ks, ksd, (void *)(v0->f1), D); }
v0->f1 = t_1;
int64_t t_2 = v0->f2;
v0->f2 = (t_2 + INT64_C(1));
int64_t t_3 = v0->f16;
v0->f16 = (t_3 + INT64_C(1));
}
#if __SIZEOF_POINTER__ == 8
static void f_heap_push_u128_(S_collections_Heap__640b85ba_2 * v0, tn_u128 v1) {
#else
static void f_heap_push_u128_(S_collections_Heap__4d16e6a3_2 * v0, tn_u128 v1) {
#endif
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 16, ks);
((tn_u128 *)t_1->p)[t_1->len++] = v1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
f_sift_up_u128_(v0, (t_3 - 1));
}
#if __SIZEOF_POINTER__ == 8
static E_3a8a73e1 f_heap_pop_u128_(S_collections_Heap__640b85ba_2 * v0) {
#else
static E_3a8a73e1 f_heap_pop_u128_(S_collections_Heap__4d16e6a3_2 * v0) {
#endif
int32_t v1;
tn_u128 v2;
tn_u128 v3;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
v1 = t_2;
if ((v1 == 0)) {
return ((E_3a8a73e1){ .tag = 1 });
}
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 99170124037, t_4, t_3->len);
tn_u128 t_5 = ((tn_u128 *)t_3->p)[t_4];
v2 = t_5;
tn_arr * t_6 = v0->f0;
if (__builtin_expect(t_6->len == 0, 0)) tn_panic(4, 99170124038, 0, 0);
tn_u128 t_7 = ((tn_u128 *)t_6->p)[--t_6->len];
v3 = t_7;
if ((v1 > 1)) {
f_sift_hole_u128_(v0, v3);
}
return ((E_3a8a73e1){ .tag = 0, .v0_0 = v2 });
}
#if __SIZEOF_POINTER__ == 8
static S_collections_Heap__640b85ba_2 * f_max_heap_of_u128_(tn_arr * v0) {
S_collections_Heap__640b85ba_2 * v1;
#else
static S_collections_Heap__4d16e6a3_2 * f_max_heap_of_u128_(tn_arr * v0) {
S_collections_Heap__4d16e6a3_2 * v1;
#endif
tn_arr * t_1 = tn_arr_copy(v0, 16, 99170124022);
#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_2 * t_2 = tn_alloc(sizeof(S_collections_Heap__640b85ba_2));
#else
S_collections_Heap__4d16e6a3_2 * t_2 = tn_alloc(sizeof(S_collections_Heap__4d16e6a3_2));
#endif
t_2->f0 = t_1;
t_2->f1 = 1;
v1 = t_2;
f_heapify_u128_(v1);
return v1;
}
#if __SIZEOF_POINTER__ == 8
static void f_sift_up_u128_(S_collections_Heap__640b85ba_2 * v0, int32_t v1) {
#else
static void f_sift_up_u128_(S_collections_Heap__4d16e6a3_2 * v0, int32_t v1) {
#endif
tn_arr * v2;
int64_t v3;
tn_u128 v4;
int64_t v5;
tn_u128 v6;
int64_t v7;
tn_u128 v8;
tn_arr * t_1 = v0->f0;
v2 = t_1;
v3 = ((int64_t)v1);
if (__builtin_expect((uint64_t)v3 >= (uint64_t)v2->len, 0)) tn_panic(1, 19629342949, v3, v2->len);
tn_u128 t_2 = ((tn_u128 *)v2->p)[v3];
v4 = t_2;
uint8_t t_3 = v0->f1;
if (t_3) {
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
for (;;) {
if (!(v3 > INT64_C(0))) break;
v5 = ((v3 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v5 >= (uint64_t)l_4, 0)) tn_panic(1, 19629342953, v5, l_4);
tn_u128 t_5 = ((tn_u128 *)d_4)[v5];
v6 = t_5;
if ((v6 >= v4)) {
break;
}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)l_4, 0)) tn_panic(1, 19629342957, v3, l_4);
((tn_u128 *)d_4)[v3] = v6;
v3 = v5;
}


} else {
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
for (;;) {
if (!(v3 > INT64_C(0))) break;
v7 = ((v3 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v7 >= (uint64_t)l_6, 0)) tn_panic(1, 19629342963, v7, l_6);
tn_u128 t_7 = ((tn_u128 *)d_6)[v7];
v8 = t_7;
if ((v8 <= v4)) {
break;
}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)l_6, 0)) tn_panic(1, 19629342967, v3, l_6);
((tn_u128 *)d_6)[v3] = v8;
v3 = v7;
}


}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)v2->len, 0)) tn_panic(1, 19629342971, v3, v2->len);
((tn_u128 *)v2->p)[v3] = v4;
}
#if __SIZEOF_POINTER__ == 8
static void f_sift_hole_u128_(S_collections_Heap__640b85ba_2 * v0, tn_u128 v1) {
#else
static void f_sift_hole_u128_(S_collections_Heap__4d16e6a3_2 * v0, tn_u128 v1) {
#endif
tn_arr * v2;
int64_t v3;
int64_t v4;
int64_t v5;
tn_u128 v6;
tn_u128 v7;
int64_t v8;
tn_u128 v9;
int64_t v10;
tn_u128 v11;
tn_u128 v12;
int64_t v13;
tn_u128 v14;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v2->len;
v3 = ((int64_t)t_2);
v4 = INT64_C(0);
uint8_t t_3 = v0->f1;
if (t_3) {
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
for (;;) {
if (!1) break;
v5 = ((INT64_C(2) * v4) + INT64_C(1));
if ((v5 >= v3)) {
break;
}
if (__builtin_expect((uint64_t)v5 >= (uint64_t)l_4, 0)) tn_panic(1, 19629343035, v5, l_4);
tn_u128 t_5 = ((tn_u128 *)d_4)[v5];
v6 = t_5;
if (((v5 + INT64_C(1)) < v3)) {
int64_t t_6 = (v5 + INT64_C(1));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 19629343037, t_6, l_4);
tn_u128 t_7 = ((tn_u128 *)d_4)[t_6];
v7 = t_7;
if ((v7 > v6)) {
v5 = (v5 + INT64_C(1));
v6 = v7;
}
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_4, 0)) tn_panic(1, 19629343043, v4, l_4);
((tn_u128 *)d_4)[v4] = v6;
v4 = v5;
}


int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
for (;;) {
if (!(v4 > INT64_C(0))) break;
v8 = ((v4 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v8 >= (uint64_t)l_8, 0)) tn_panic(1, 19629343048, v8, l_8);
tn_u128 t_9 = ((tn_u128 *)d_8)[v8];
v9 = t_9;
if ((v9 >= v1)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_8, 0)) tn_panic(1, 19629343052, v4, l_8);
((tn_u128 *)d_8)[v4] = v9;
v4 = v8;
}


} else {
int64_t l_10 = v2->len; void *d_10 = (void *)v2->p;
for (;;) {
if (!1) break;
v10 = ((INT64_C(2) * v4) + INT64_C(1));
if ((v10 >= v3)) {
break;
}
if (__builtin_expect((uint64_t)v10 >= (uint64_t)l_10, 0)) tn_panic(1, 19629343061, v10, l_10);
tn_u128 t_11 = ((tn_u128 *)d_10)[v10];
v11 = t_11;
if (((v10 + INT64_C(1)) < v3)) {
int64_t t_12 = (v10 + INT64_C(1));
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_10, 0)) tn_panic(1, 19629343063, t_12, l_10);
tn_u128 t_13 = ((tn_u128 *)d_10)[t_12];
v12 = t_13;
if ((v12 < v11)) {
v10 = (v10 + INT64_C(1));
v11 = v12;
}
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_10, 0)) tn_panic(1, 19629343069, v4, l_10);
((tn_u128 *)d_10)[v4] = v11;
v4 = v10;
}


int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
for (;;) {
if (!(v4 > INT64_C(0))) break;
v13 = ((v4 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_14, 0)) tn_panic(1, 19629343074, v13, l_14);
tn_u128 t_15 = ((tn_u128 *)d_14)[v13];
v14 = t_15;
if ((v14 <= v1)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_14, 0)) tn_panic(1, 19629343078, v4, l_14);
((tn_u128 *)d_14)[v4] = v14;
v4 = v13;
}


}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)v2->len, 0)) tn_panic(1, 19629343082, v4, v2->len);
((tn_u128 *)v2->p)[v4] = v1;
}
#if __SIZEOF_POINTER__ == 8
static void f_heapify_u128_(S_collections_Heap__640b85ba_2 * v0) {
#else
static void f_heapify_u128_(S_collections_Heap__4d16e6a3_2 * v0) {
#endif
int32_t v1;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
v1 = ((t_2 / 2) - 1);
for (;;) {
if (!(v1 >= 0)) break;
f_sift_down_u128_(v0, v1);
v1 = (v1 - 1);
}


}
#if __SIZEOF_POINTER__ == 8
static void f_sift_down_u128_(S_collections_Heap__640b85ba_2 * v0, int32_t v1) {
#else
static void f_sift_down_u128_(S_collections_Heap__4d16e6a3_2 * v0, int32_t v1) {
#endif
tn_arr * v2;
int64_t v3;
int64_t v4;
tn_u128 v5;
int64_t v6;
tn_u128 v7;
tn_u128 v8;
int64_t v9;
tn_u128 v10;
tn_u128 v11;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int32_t t_2 = v2->len;
v3 = ((int64_t)t_2);
v4 = ((int64_t)v1);
if (__builtin_expect((uint64_t)v4 >= (uint64_t)v2->len, 0)) tn_panic(1, 19629342978, v4, v2->len);
tn_u128 t_3 = ((tn_u128 *)v2->p)[v4];
v5 = t_3;
uint8_t t_4 = v0->f1;
if (t_4) {
int64_t l_5 = v2->len; void *d_5 = (void *)v2->p;
for (;;) {
if (!1) break;
v6 = ((INT64_C(2) * v4) + INT64_C(1));
if ((v6 >= v3)) {
break;
}
if (__builtin_expect((uint64_t)v6 >= (uint64_t)l_5, 0)) tn_panic(1, 19629342985, v6, l_5);
tn_u128 t_6 = ((tn_u128 *)d_5)[v6];
v7 = t_6;
if (((v6 + INT64_C(1)) < v3)) {
int64_t t_7 = (v6 + INT64_C(1));
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 19629342987, t_7, l_5);
tn_u128 t_8 = ((tn_u128 *)d_5)[t_7];
v8 = t_8;
if ((v8 > v7)) {
v6 = (v6 + INT64_C(1));
v7 = v8;
}
}
if ((v7 <= v5)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_5, 0)) tn_panic(1, 19629342996, v4, l_5);
((tn_u128 *)d_5)[v4] = v7;
v4 = v6;
}


} else {
int64_t l_9 = v2->len; void *d_9 = (void *)v2->p;
for (;;) {
if (!1) break;
v9 = ((INT64_C(2) * v4) + INT64_C(1));
if ((v9 >= v3)) {
break;
}
if (__builtin_expect((uint64_t)v9 >= (uint64_t)l_9, 0)) tn_panic(1, 19629343005, v9, l_9);
tn_u128 t_10 = ((tn_u128 *)d_9)[v9];
v10 = t_10;
if (((v9 + INT64_C(1)) < v3)) {
int64_t t_11 = (v9 + INT64_C(1));
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_9, 0)) tn_panic(1, 19629343007, t_11, l_9);
tn_u128 t_12 = ((tn_u128 *)d_9)[t_11];
v11 = t_12;
if ((v11 < v10)) {
v9 = (v9 + INT64_C(1));
v10 = v11;
}
}
if ((v10 >= v5)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_9, 0)) tn_panic(1, 19629343016, v4, l_9);
((tn_u128 *)d_9)[v4] = v10;
v4 = v9;
}


}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)v2->len, 0)) tn_panic(1, 19629343020, v4, v2->len);
((tn_u128 *)v2->p)[v4] = v5;
}
static inline int64_t f_fx_inbox_of_lambda(void * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4, void * v5) {
S_fx_inbox_InboxOfC * t_1 = *(S_fx_inbox_InboxOfC * *)((char *)v0 + 8);
int64_t t_2 = f_operate_inbox(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t InboxDo;
enum { InboxDo_FACTS = 0, InboxDo_SUBMIT = 1, InboxDo_PEEK = 2, InboxDo_TAKE = 3, InboxDo_TAKE_BEST = 4, InboxDo_FAILED = 5, InboxDo_CLEAR = 6, InboxDo_FORGET_COUNTS = 7 };
typedef struct vectors_Vec { float x; float y; float z; } vectors_Vec; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(vectors_Vec) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(vectors_Vec) == 4);
FL_STATIC_ASSERT(offsetof(vectors_Vec, x) == 0);
FL_STATIC_ASSERT(offsetof(vectors_Vec, y) == 4);
FL_STATIC_ASSERT(offsetof(vectors_Vec, z) == 8);
typedef struct Hit { float fraction; float depth; vectors_Vec normal; bool is_there; } Hit; /* fields: largest first, as Fledge keeps them */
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
typedef struct Way { vectors_Vec from; vectors_Vec to; float radius; } Way; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Way) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Way) == 4);
FL_STATIC_ASSERT(offsetof(Way, from) == 0);
FL_STATIC_ASSERT(offsetof(Way, to) == 12);
FL_STATIC_ASSERT(offsetof(Way, radius) == 24);
typedef struct Ground { float free; vectors_Vec up; bool is_there; } Ground; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Ground) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(Ground) == 4);
FL_STATIC_ASSERT(offsetof(Ground, free) == 0);
FL_STATIC_ASSERT(offsetof(Ground, up) == 4);
FL_STATIC_ASSERT(offsetof(Ground, is_there) == 16);
typedef struct Push { vectors_Vec sum; int32_t consulted; int32_t accepted; int32_t outside; int32_t invalid; } Push; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Push) == 28);
FL_STATIC_ASSERT(FL_ALIGNOF(Push) == 4);
FL_STATIC_ASSERT(offsetof(Push, sum) == 0);
FL_STATIC_ASSERT(offsetof(Push, consulted) == 12);
FL_STATIC_ASSERT(offsetof(Push, accepted) == 16);
FL_STATIC_ASSERT(offsetof(Push, outside) == 20);
FL_STATIC_ASSERT(offsetof(Push, invalid) == 24);
typedef struct Pushed { vectors_Vec v; bool is_there; } Pushed; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Pushed) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(Pushed) == 4);
FL_STATIC_ASSERT(offsetof(Pushed, v) == 0);
FL_STATIC_ASSERT(offsetof(Pushed, is_there) == 12);
typedef struct volume_scene_Air { vectors_Vec wind; vectors_Vec gravity; } volume_scene_Air; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(volume_scene_Air) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(volume_scene_Air) == 4);
FL_STATIC_ASSERT(offsetof(volume_scene_Air, wind) == 0);
FL_STATIC_ASSERT(offsetof(volume_scene_Air, gravity) == 12);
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
#ifndef FL_TYPE_fl_arr_str
#define FL_TYPE_fl_arr_str
typedef struct { fl_str *ptr; int64_t len; } fl_arr_str;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_str) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__bool
#define FL_TYPE_fl_fn_int_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_str__void
#define FL_TYPE_fl_fn_str__void
typedef struct { void (*fn)(void *ctx, fl_str); void *ctx; } fl_fn_str__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_str__void) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__f32
#define FL_TYPE_fl_fn_int__f32
typedef struct { float (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__void
#define FL_TYPE_fl_fn_int__void
typedef struct { void (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__void;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__void) == FL_ALIGNOF(void *));
#endif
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
#ifndef FL_TYPE_fl_fn_vectors_Vec__f32
#define FL_TYPE_fl_fn_vectors_Vec__f32
typedef struct { float (*fn)(void *ctx, vectors_Vec); void *ctx; } fl_fn_vectors_Vec__f32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_vectors_Vec__f32) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_vectors_Vec__Ground
#define FL_TYPE_fl_fn_vectors_Vec__Ground
typedef struct { Ground (*fn)(void *ctx, vectors_Vec); void *ctx; } fl_fn_vectors_Vec__Ground;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_vectors_Vec__Ground) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__Pushed
#define FL_TYPE_fl_fn_int__Pushed
typedef struct { Pushed (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__Pushed;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__Pushed) == FL_ALIGNOF(void *));
#endif
fl_fn_InboxDo_long_long_ptr_ptr__long nemi_fdg_fx_inbox(int32_t most);
Struck nemi_fdg_fx_first_hit(int32_t count, Way w, fl_fn_int__Hit ask);
bool nemi_fdg_fx_is_reach(float near);
Hit nemi_fdg_fx_hit_distances(Way w, float near, fl_fn_vectors_Vec__f32 at);
bool nemi_fdg_fx_is_step(float metres);
Hit nemi_fdg_fx_hit_ground(Way w, float metres, fl_fn_vectors_Vec__Ground at);
bool nemi_fdg_fx_is_field(int64_t id, float weight);
Push nemi_fdg_fx_push_at(vectors_Vec place, fl_arr_f32 weights, fl_fn_int__Pushed ask);
void nemi_fdg_volumes_synchronize(fl_arr_str ids, fl_arr_str names, fl_arr_long marks, fl_arr_f32 places, fl_arr_str wanted_ids, fl_arr_str wanted_names, fl_arr_long wanted_marks, fl_arr_f32 wanted_places, bool follows, int32_t most, fl_str too_new, fl_str too_many, fl_fn_int__void drop, fl_fn_int_int__bool follow, fl_fn_int__bool admit, fl_fn_str__void say);
void nemi_fdg_volumes_advance(fl_arr_f32 phases, fl_arr_int states, float dt, fl_fn_int__int tick);
fl_arr_int nemi_fdg_volumes_far_first(fl_arr_f32 centers, float x, float y, float z);
void nemi_fdg_gas_put(fl_arr_f32 f, fl_arr_u32 w, float x, float y, float z, float scale, bool with_box);
volume_scene_Air nemi_fdg_gas_air(volume_scene_Air own, float response, float blend, fl_fn_int__f32 ask);
void nemi_fdg_spans_begin(fl_arr_long s, int64_t words);
int64_t nemi_fdg_spans_claim(fl_arr_long s, int64_t words, int64_t done);
void nemi_fdg_spans_give_back(fl_arr_long s, int64_t first, int64_t words, int64_t frame, int64_t done);
int64_t nemi_fdg_spans_page(int64_t bytes, int64_t pages, int64_t all);
static inline vectors_Vec fl_out_vectors_Vec(S_vectors_Vec v) { vectors_Vec r; memcpy(&r, &v, sizeof r); return r; }
static inline S_vectors_Vec fl_in_vectors_Vec(vectors_Vec v) { S_vectors_Vec r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(vectors_Vec) == sizeof(S_vectors_Vec));
static inline Hit fl_out_Hit(S_fx_surroundings_Hit v) { Hit r; memcpy(&r, &v, sizeof r); return r; }
static inline S_fx_surroundings_Hit fl_in_Hit(Hit v) { S_fx_surroundings_Hit r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Hit) == sizeof(S_fx_surroundings_Hit));
static inline Struck fl_out_Struck(S_fx_surroundings_Struck v) { Struck r; memcpy(&r, &v, sizeof r); return r; }
static inline S_fx_surroundings_Way fl_in_Way(Way v) { S_fx_surroundings_Way r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Way) == sizeof(S_fx_surroundings_Way));
static inline S_fx_surroundings_Ground fl_in_Ground(Ground v) { S_fx_surroundings_Ground r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Ground) == sizeof(S_fx_surroundings_Ground));
static inline Push fl_out_Push(S_fx_surroundings_Push v) { Push r; memcpy(&r, &v, sizeof r); return r; }
static inline S_fx_surroundings_Pushed fl_in_Pushed(Pushed v) { S_fx_surroundings_Pushed r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Pushed) == sizeof(S_fx_surroundings_Pushed));
static inline volume_scene_Air fl_out_volume_scene_Air(S_volume_scene_Air v) { volume_scene_Air r; memcpy(&r, &v, sizeof r); return r; }
static inline S_volume_scene_Air fl_in_volume_scene_Air(volume_scene_Air v) { S_volume_scene_Air r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(volume_scene_Air) == sizeof(S_volume_scene_Air));
static uint8_t fl_tramp_5159a156(void *self, int32_t b0) {
	bool r = ((bool (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (uint8_t)((r) != 0);
}
static uint8_t fl_tramp_22dfd0a4(void *self, int32_t b0, int32_t b1) {
	bool r = ((bool (*)(void *, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1));
	return (uint8_t)((r) != 0);
}
static int32_t fl_tramp_d487c60e(void *self, int32_t b0) {
	int32_t r = ((int32_t (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (int32_t)(r);
}
static void fl_tramp_92103f32(void *self, tn_str * b0) {
	((void (*)(void *, fl_str))((void **)self)[1])(((void **)self)[2], (fl_str){ tn_lib_cstr(b0), (b0)->len });
}
static float fl_tramp_437d3cc5(void *self, int32_t b0) {
	float r = ((float (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (float)(r);
}
static void fl_tramp_c4c2651e(void *self, int32_t b0) {
	((void (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
}
static int64_t fl_shim_d5f5d959(void *ctx, InboxDo a0, int64_t a1, int64_t a2, void * a3, void * a4) {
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
static S_fx_surroundings_Hit fl_tramp_f45e12df(void *self, int32_t b0) {
	Hit r = ((Hit (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return fl_in_Hit(r);
}
static float fl_tramp_6eca1d97(void *self, S_vectors_Vec b0) {
	float r = ((float (*)(void *, vectors_Vec))((void **)self)[1])(((void **)self)[2], fl_out_vectors_Vec(b0));
	return (float)(r);
}
static S_fx_surroundings_Ground fl_tramp_c095168d(void *self, S_vectors_Vec b0) {
	Ground r = ((Ground (*)(void *, vectors_Vec))((void **)self)[1])(((void **)self)[2], fl_out_vectors_Vec(b0));
	return fl_in_Ground(r);
}
static S_fx_surroundings_Pushed fl_tramp_15659076(void *self, int32_t b0) {
	Pushed r = ((Pushed (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return fl_in_Pushed(r);
}
__attribute__((visibility("default"))) fl_fn_InboxDo_long_long_ptr_ptr__long nemi_fdg_fx_inbox(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		void * x = f_fx_inbox_of(q0);
		tn_lib_ok();
		fl_fn_InboxDo_long_long_ptr_ptr__long r = (fl_fn_InboxDo_long_long_ptr_ptr__long){ fl_shim_d5f5d959, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_InboxDo_long_long_ptr_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) Struck nemi_fdg_fx_first_hit(int32_t fl_a0, Way fl_a1, fl_fn_int__Hit fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		S_fx_surroundings_Way q1 = fl_in_Way(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_f45e12df, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_fx_surroundings_Struck x = f_fx_first_hit(q0, q1, q2);
		tn_lib_ok();
		Struck r = fl_out_Struck(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	Struck r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_fx_is_reach(float fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_fx_is_reach((float)(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) Hit nemi_fdg_fx_hit_distances(Way fl_a0, float fl_a1, fl_fn_vectors_Vec__f32 fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_fx_surroundings_Way q0 = fl_in_Way(fl_a0);
		float q1 = (float)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_6eca1d97, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_fx_surroundings_Hit x = f_fx_hit_distances(q0, q1, q2);
		tn_lib_ok();
		Hit r = fl_out_Hit(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	Hit r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_fx_is_step(float fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_fx_is_step((float)(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) Hit nemi_fdg_fx_hit_ground(Way fl_a0, float fl_a1, fl_fn_vectors_Vec__Ground fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_fx_surroundings_Way q0 = fl_in_Way(fl_a0);
		float q1 = (float)(fl_a1);
		void * q2 = tn_lib_closure((void *)fl_tramp_c095168d, (void *)(fl_a2).fn, (fl_a2).ctx);
		S_fx_surroundings_Hit x = f_fx_hit_ground(q0, q1, q2);
		tn_lib_ok();
		Hit r = fl_out_Hit(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	Hit r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_fx_is_field(int64_t fl_a0, float fl_a1) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_fx_is_field((int64_t)(fl_a0), (float)(fl_a1));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) Push nemi_fdg_fx_push_at(vectors_Vec fl_a0, fl_arr_f32 fl_a1, fl_fn_int__Pushed fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_vectors_Vec q0 = fl_in_vectors_Vec(fl_a0);
		void * q2 = tn_lib_closure((void *)fl_tramp_15659076, (void *)(fl_a2).fn, (fl_a2).ctx);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(float));
		S_fx_surroundings_Push x = f_fx_push_at(q0, q1, q2);
		tn_lib_ok();
		Push r = fl_out_Push(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	Push r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_volumes_synchronize(fl_arr_str fl_a0, fl_arr_str fl_a1, fl_arr_long fl_a2, fl_arr_f32 fl_a3, fl_arr_str fl_a4, fl_arr_str fl_a5, fl_arr_long fl_a6, fl_arr_f32 fl_a7, bool fl_a8, int32_t fl_a9, fl_str fl_a10, fl_str fl_a11, fl_fn_int__void fl_a12, fl_fn_int_int__bool fl_a13, fl_fn_int__bool fl_a14, fl_fn_str__void fl_a15) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_strs((fl_a0).ptr, (fl_a0).len);
		tn_arr * q1 = tn_lib_strs((fl_a1).ptr, (fl_a1).len);
		tn_arr * q4 = tn_lib_strs((fl_a4).ptr, (fl_a4).len);
		tn_arr * q5 = tn_lib_strs((fl_a5).ptr, (fl_a5).len);
		uint8_t q8 = (uint8_t)((fl_a8) != 0);
		int32_t q9 = (int32_t)(fl_a9);
		tn_str * q10 = tn_lib_str((fl_a10).ptr, (fl_a10).len);
		tn_str * q11 = tn_lib_str((fl_a11).ptr, (fl_a11).len);
		void * q12 = tn_lib_closure((void *)fl_tramp_c4c2651e, (void *)(fl_a12).fn, (fl_a12).ctx);
		void * q13 = tn_lib_closure((void *)fl_tramp_22dfd0a4, (void *)(fl_a13).fn, (fl_a13).ctx);
		void * q14 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a14).fn, (fl_a14).ctx);
		void * q15 = tn_lib_closure((void *)fl_tramp_92103f32, (void *)(fl_a15).fn, (fl_a15).ctx);
		int room = tn_lib_room(4);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int64_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(float));
		f_volumes_synchronize(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11, q12, q13, q14, q15);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_volumes_advance(fl_arr_f32 fl_a0, fl_arr_int fl_a1, float fl_a2, fl_fn_int__int fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp_d487c60e, (void *)(fl_a3).fn, (fl_a3).ctx);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_volumes_advance(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_arr_int nemi_fdg_volumes_far_first(fl_arr_f32 fl_a0, float fl_a1, float fl_a2, float fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * x = f_volumes_far_first(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) void nemi_fdg_gas_put(fl_arr_f32 fl_a0, fl_arr_u32 fl_a1, float fl_a2, float fl_a3, float fl_a4, float fl_a5, bool fl_a6) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_gas_put(&s0, &s1, (float)(fl_a2), (float)(fl_a3), (float)(fl_a4), (float)(fl_a5), (uint8_t)((fl_a6) != 0));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return;
		}
		tn_guard = b.before;
		tn_lib_stopped();
		return;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		float q2 = (float)(fl_a2);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		uint8_t q6 = (uint8_t)((fl_a6) != 0);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		f_gas_put(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) volume_scene_Air nemi_fdg_gas_air(volume_scene_Air fl_a0, float fl_a1, float fl_a2, fl_fn_int__f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_volume_scene_Air q0 = fl_in_volume_scene_Air(fl_a0);
		float q1 = (float)(fl_a1);
		float q2 = (float)(fl_a2);
		void * q3 = tn_lib_closure((void *)fl_tramp_437d3cc5, (void *)(fl_a3).fn, (fl_a3).ctx);
		S_volume_scene_Air x = f_gas_air(q0, q1, q2, q3);
		tn_lib_ok();
		volume_scene_Air r = fl_out_volume_scene_Air(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	volume_scene_Air r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_spans_begin(fl_arr_long fl_a0, int64_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_spans_begin(&s0, (int64_t)(fl_a1));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return;
		}
		tn_guard = b.before;
		tn_lib_stopped();
		return;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		f_spans_begin(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_spans_claim(fl_arr_long fl_a0, int64_t fl_a1, int64_t fl_a2) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int64_t x = f_spans_claim(&s0, (int64_t)(fl_a1), (int64_t)(fl_a2));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (int64_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		int64_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int64_t x = f_spans_claim(q0, q1, q2);
		tn_lib_ok();
		int64_t r = (int64_t)(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int64_t r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_spans_give_back(fl_arr_long fl_a0, int64_t fl_a1, int64_t fl_a2, int64_t fl_a3, int64_t fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_spans_give_back(&s0, (int64_t)(fl_a1), (int64_t)(fl_a2), (int64_t)(fl_a3), (int64_t)(fl_a4));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return;
		}
		tn_guard = b.before;
		tn_lib_stopped();
		return;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		f_spans_give_back(q0, q1, q2, q3, q4);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_spans_page(int64_t fl_a0, int64_t fl_a1, int64_t fl_a2) {
	{
		tn_lib_ok(); // a short call
		int64_t x = f_spans_page((int64_t)(fl_a0), (int64_t)(fl_a1), (int64_t)(fl_a2));
		return (int64_t)(x);
	}
}
