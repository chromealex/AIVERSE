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
typedef struct S_graph_pool_Rules S_graph_pool_Rules;
typedef struct S_graph_pool_Effect S_graph_pool_Effect;
typedef struct S_graph_pool_Group S_graph_pool_Group;
typedef struct S_graph_pool_Source S_graph_pool_Source;
typedef struct S_graph_pool_Pool S_graph_pool_Pool;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct { int32_t tag; } tn_enum;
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
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
struct S_graph_pool_Rules { tn_arr * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_graph_pool_Rules) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Rules, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Rules, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Rules, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Rules, f0) == 24, "layout");
struct S_graph_pool_Effect { S_graph_pool_Rules * f2; tn_arr * f3; int64_t f4; int32_t f0; int32_t f1; };
_Static_assert((sizeof(struct S_graph_pool_Effect) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Effect, f2) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Effect, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Effect, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Effect, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Effect, f1) == 28, "layout");
struct S_graph_pool_Group { int64_t f5; S_graph_pool_Rules * f9; int32_t f6; float f7; float f8; uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_graph_pool_Group) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f5) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f9) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f7) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f8) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f0) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f1) == 29, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f2) == 30, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f3) == 31, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Group, f4) == 32, "layout");
struct S_graph_pool_Source { tn_arr * f1; int64_t f2; int64_t f3; int64_t f7; int64_t f17; tn_arr * f21; int64_t f23; int64_t f24; int64_t f29; tn_arr * f33; int64_t f34; tn_arr * f36; int32_t f0; int32_t f8; S_vec3 f10; S_vec3 f11; S_vec3 f12; S_vec4 f13; float f14; float f15; float f16; float f18; float f19; float f20; int32_t f22; S_vec4 f25; S_vec3 f31; int32_t f32; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f9; uint8_t f26; uint8_t f27; uint8_t f28; uint8_t f30; uint8_t f35; };
_Static_assert((sizeof(struct S_graph_pool_Source) + 7) / 8 == 29, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f7) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f17) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f21) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f23) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f24) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f29) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f33) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f34) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f36) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f0) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f8) == 100, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f10) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f11) == 116, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f12) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f13) == 140, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f14) == 156, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f15) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f16) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f18) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f19) == 172, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f20) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f22) == 180, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f25) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f31) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f32) == 212, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f4) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f5) == 217, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f6) == 218, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f9) == 219, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f26) == 220, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f27) == 221, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f28) == 222, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f30) == 223, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Source, f35) == 224, "layout");
struct S_graph_pool_Pool { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; S_gpu_Gpu * f10; void * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; int64_t f18; int64_t f19; int32_t f20; int32_t f21; uint8_t f22; uint8_t f23; };
_Static_assert((sizeof(struct S_graph_pool_Pool) + 7) / 8 == 22, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f21) == 164, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f22) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_pool_Pool, f23) == 169, "layout");
typedef struct { int32_t tag; S_graph_pool_Source * f0; } V_c50cc20c;
_Static_assert((sizeof(V_c50cc20c) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_c50cc20c, f0) == 8, "layout");
#else
struct S_graph_pool_Rules { int32_t f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
struct S_graph_pool_Effect { int64_t f4; int32_t f0; int32_t f1; S_graph_pool_Rules * f2; tn_arr * f3; };
struct S_graph_pool_Group { int64_t f5; int32_t f6; float f7; float f8; S_graph_pool_Rules * f9; uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
struct S_graph_pool_Source { int64_t f2; int64_t f3; int64_t f7; int64_t f17; int64_t f23; int64_t f24; int64_t f29; int64_t f34; int32_t f0; tn_arr * f1; int32_t f8; S_vec3 f10; S_vec3 f11; S_vec3 f12; S_vec4 f13; float f14; float f15; float f16; float f18; float f19; float f20; tn_arr * f21; int32_t f22; S_vec4 f25; S_vec3 f31; int32_t f32; tn_arr * f33; tn_arr * f36; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f9; uint8_t f26; uint8_t f27; uint8_t f28; uint8_t f30; uint8_t f35; };
struct S_graph_pool_Pool { int64_t f18; int64_t f19; tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; S_gpu_Gpu * f10; void * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; int32_t f20; int32_t f21; uint8_t f22; uint8_t f23; };
typedef struct { int32_t tag; S_graph_pool_Source * f0; } V_e04f0ede;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define x_fmod fmod
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static tn_str * f_pool_text_view_graph_pool(int32_t v0);
static void * f_graph_pool_of(uint8_t v0, tn_arr * v1, void * v2);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline int64_t f_begin_retirement(S_gpu_Gpu * v0);
static inline int32_t f_retirement(S_gpu_Gpu * v0, int64_t v1);
static void f_end_retirement(S_gpu_Gpu * v0, int64_t v1, uint8_t v2);
static inline double f__rest_of_graph_pool(double v0, double v1);
static void f__bring_graph_pool(void * v0, void * v1, int64_t v2);
static void * f__float_at_graph_pool(tn_arr * v0, int64_t v1);
static void * f__long_at_graph_pool(tn_arr * v0, int64_t v1);
static tn_str * f_pool_text_graph_pool(int32_t v0);
static inline int64_t f__tell_graph_pool(S_graph_pool_Pool * v0, int32_t v1, int64_t v2, int64_t v3);
static inline uint8_t f__say_graph_pool(S_graph_pool_Pool * v0, int32_t v1);
static inline uint8_t f__number_graph_pool(float v0);
static inline uint8_t f__numbers_graph_pool(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f_is_blocked(S_graph_pool_Pool * v0);
static inline uint8_t f__lives_graph_pool(S_graph_pool_Group * v0);
static inline uint8_t f__is_group(S_graph_pool_Pool * v0, int32_t v1);
static void f__look_graph_pool(S_graph_pool_Pool * v0, int32_t v1);
static inline uint8_t f__is_drained(S_graph_pool_Pool * v0, int32_t v1);
static inline int64_t f_recovered_at(int64_t v0, int64_t v1);
static inline int64_t f__live_groups(S_graph_pool_Pool * v0);
static S_graph_pool_Rules * f__empty_rules(void);
static S_graph_pool_Rules * f__rules_graph_pool(int32_t v0, tn_arr * v1);
static S_graph_pool_Pool * f_pool_graph_pool(S_gpu_Gpu * v0, uint8_t v1, tn_arr * v2, void * v3);
static void f__recount(S_graph_pool_Pool * v0);
static inline uint8_t f__bind_graph_pool(S_graph_pool_Pool * v0, int32_t v1, S_graph_pool_Effect * v2);
static inline int32_t f__free_group(S_graph_pool_Pool * v0);
static void f__put_group(S_graph_pool_Pool * v0, int32_t v1, S_graph_pool_Group * v2);
static S_graph_pool_Group * f__group_graph_pool(int32_t v0, uint8_t v1, tn_arr * v2);
static inline uint8_t f_define_graph_pool(S_graph_pool_Pool * v0, int32_t v1, int32_t v2, tn_arr * v3);
static inline uint8_t f_shed(S_graph_pool_Pool * v0, tn_arr * v1);
static tn_enum * f__source_graph_pool(S_graph_pool_Pool * v0, int64_t v1, int64_t v2);
static inline uint8_t f__is_current(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static S_graph_pool_Source * f__new_source(S_graph_pool_Pool * v0, int32_t v1, int64_t v2);
static inline int64_t f_make_source(S_graph_pool_Pool * v0, int32_t v1);
static void f__drop_graph_pool(S_graph_pool_Pool * v0, int32_t v1);
static void f__rest_graph_pool(S_graph_pool_Source * v0);
static inline uint8_t f__can_kill(S_graph_pool_Pool * v0, int32_t v1);
static inline uint8_t f_can_stop(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, uint8_t v2);
static inline uint8_t f__kill_clouds(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f_kill_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline S_vec3 f__place_graph_pool(tn_arr * v0, int32_t v1);
static inline uint8_t f_put_graph_pool(S_graph_pool_Source * v0, tn_arr * v1);
static inline uint8_t f_flow_graph_pool(S_graph_pool_Source * v0, float v1, float v2, float v3, int64_t v4);
static inline int64_t f__definition_graph_pool(S_graph_pool_Source * v0);
static inline uint8_t f__is_valid_birth(S_vec3 v0);
static inline uint8_t f__refuse_graph_pool(S_graph_pool_Pool * v0, int32_t v1);
static inline uint8_t f__burst_graph_pool(S_graph_pool_Pool * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_enum * v4);
static inline uint8_t f__is_active(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f_emit_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, tn_arr * v2);
static inline uint8_t f_begin_graph_pool(S_graph_pool_Pool * v0, uint8_t v1);
static inline uint8_t f__has_own(S_graph_pool_Pool * v0);
static void f__retire_graph_pool(S_graph_pool_Pool * v0);
static inline uint8_t f__latch(uint8_t v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f__auto_budget(S_graph_pool_Pool * v0, int64_t v1);
static void f__tick_graph_pool(S_graph_pool_Pool * v0, float v1);
static inline int64_t f__tick_source(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, float v2, int64_t v3);
static inline uint8_t f_step_graph_pool(S_graph_pool_Pool * v0, float v1);
static inline uint8_t f__is_plain_graph_pool(S_vec4 v0);
static inline uint8_t f__owns_graph_pool(S_graph_pool_Source * v0, int32_t v1);
static tn_arr * f__groups_of(S_graph_pool_Source * v0);
static inline uint8_t f__has_look_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__set_look_graph_pool(S_graph_pool_Pool * v0, int32_t v1, int64_t v2, S_vec4 v3);
static inline uint8_t f_is_shown_graph_pool(S_graph_pool_Pool * v0);
static inline uint8_t f__paint_graph_pool(S_graph_pool_Pool * v0);
static void f_draw_graph_pool(S_graph_pool_Pool * v0);
static inline uint8_t f_redraw(S_graph_pool_Pool * v0);
static inline S_vec3 f__births_of(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__has_births(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__set_birth(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2, S_vec3 v3);
static inline int32_t f__flags_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f_can_add(int32_t v0, uint8_t v1);
static inline uint8_t f__can_move(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__is_base(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__has_graph(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__is_target(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2);
static inline int64_t f__targets_graph_pool(S_graph_pool_Pool * v0, int64_t v1, int64_t v2);
static inline int64_t f__find_graph_pool(S_graph_pool_Pool * v0, int64_t v1, int64_t v2);
static void f__describe_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__succeed(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int32_t v2, tn_arr * v3);
static inline uint8_t f__take_back_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2);
static inline uint8_t f_reset_graph_pool(S_graph_pool_Pool * v0);
static inline int64_t f_operate_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static tn_arr * f__floats_graph_pool(void * v0, int32_t v1);
static tn_arr * f__definition_at(void * v0);
static inline int64_t f__work_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4);
static inline int64_t f__work_source(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4);
static inline int64_t f__with_source_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, uint8_t v2, int64_t v3, void * v4);
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec4 f_shader_new_vec4_float(float v0);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_vec3 f_shader_new_vec3_float(float v0);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2);
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline int64_t f_graph_pool_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
struct c_mesh_reduce_950 { int32_t * p_356; tn_u8 *o_356; tn_arr * v3; };
static void w_mesh_reduce_856(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_950 *c = c_;
int32_t * p_356 = c->p_356; tn_u8 *o_356 = c->o_356;
tn_arr * v3 = c->v3;
int32_t v14;
for (int64_t i_356 = lo; i_356 < hi; i_356++) {
v14 = p_356[i_356];
int32_t t_357 = v3->len;
uint8_t t_358 = (v14 < t_357);
if (t_358) {
int64_t t_359 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_359 >= (uint64_t)v3->len, 0)) tn_panic(1, 16877880309, t_359, v3->len);
uint8_t t_360 = ((tn_u8 *)v3->p)[t_359];
t_358 = t_360;
}
if (!t_358) { *acc = 1; return; }
}
}
struct c_mesh_reduce_951 { int32_t * p_361; int64_t *o_361; S_graph_pool_Pool * v0; };
static void w_mesh_reduce_857(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_951 *c = c_;
int32_t * p_361 = c->p_361; int64_t *o_361 = c->o_361;
S_graph_pool_Pool * v0 = c->v0;
int32_t v6;
for (int64_t i_361 = lo; i_361 < hi; i_361++) {
v6 = p_361[i_361];
tn_arr * t_362 = v0->f16;
int64_t t_363 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_363 >= (uint64_t)t_362->len, 0)) tn_panic(1, 16877880389, t_363, t_362->len);
S_graph_pool_Source * t_364 = ((S_graph_pool_Source * *)t_362->p)[t_363];
int64_t t_365 = t_364->f23;
o_361[i_361] = t_365;
}
}
static tn_str * f_pool_text_view_graph_pool(int32_t v0) {
tn_str * t_1 = f_pool_text_graph_pool(v0);
return t_1;
}
static void * f_graph_pool_of(uint8_t v0, tn_arr * v1, void * v2) {
S_graph_pool_Pool * v3;
uint8_t v4;
void * v5;
int64_t v6;
int64_t v7;
void * v8;
void * t_1 = f_nothing_gpu();
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = t_1;
S_graph_pool_Pool * t_3 = f_pool_graph_pool(t_2, v0, v1, v2);
v3 = t_3;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_graph_pool_of_lambda;
*(S_graph_pool_Pool * *)((char *)t_4 + 8) = v3;
return t_4;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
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
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(0), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(6), INT64_C(0));
return (t_2 != INT64_C(0));
}
static inline int64_t f_begin_retirement(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 43, INT64_C(0), INT64_C(0));
return t_2;
}
static inline int32_t f_retirement(S_gpu_Gpu * v0, int64_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 44, v1, INT64_C(0));
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 92073362013, t_2, 4);
return ((int32_t)t_2);
}
static void f_end_retirement(S_gpu_Gpu * v0, int64_t v1, uint8_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v2);
int64_t t_3 = f_ask_gpu(t_1, 45, v1, t_2);
}
static inline double f__rest_of_graph_pool(double v0, double v1) { return x_fmod(v0, v1); }
static inline void f__bring_graph_pool(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at_graph_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at_graph_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f_pool_text_graph_pool(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[75]; } s_3 = { 74, { 105,110,118,97,108,105,100,32,83,112,101,99,116,114,97,70,88,32,112,111,111,108,32,98,117,114,115,116,44,32,109,105,115,115,105,110,103,32,102,114,97,109,101,47,101,102,102,101,99,116,32,111,114,32,102,114,97,109,101,32,98,117,100,103,101,116,32,114,101,97,99,104,101,100,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[58]; } s_4 = { 57, { 110,111,110,102,105,110,105,116,101,32,111,114,32,117,110,98,111,117,110,100,101,100,32,83,112,101,99,116,114,97,70,88,32,112,111,111,108,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,115,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[61]; } s_5 = { 60, { 83,112,101,99,116,114,97,70,88,32,101,109,105,115,115,105,111,110,32,114,101,106,101,99,116,101,100,58,32,114,101,116,105,114,101,100,44,32,112,97,117,115,101,100,32,111,114,32,115,116,97,108,101,32,115,111,117,114,99,101,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[40]; } s_6 = { 39, { 115,104,97,114,101,100,32,67,80,85,32,112,111,111,108,101,100,32,111,110,101,45,115,104,111,116,32,119,97,115,32,114,101,106,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[76]; } s_7 = { 75, { 83,112,101,99,116,114,97,70,88,32,112,111,111,108,32,98,101,103,105,110,32,102,114,97,109,101,32,114,101,113,117,105,114,101,115,32,97,32,104,101,97,108,116,104,121,44,32,117,110,98,108,111,99,107,101,100,32,119,111,114,108,100,32,97,110,100,32,118,105,101,119,112,111,114,116,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[65]; } s_8 = { 64, { 83,112,101,99,116,114,97,70,88,32,112,111,111,108,32,115,116,101,112,32,109,117,115,116,32,114,117,110,32,111,110,99,101,32,98,101,102,111,114,101,32,114,101,110,100,101,114,32,119,105,116,104,32,100,116,32,105,110,32,91,48,44,49,93,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[63]; } s_9 = { 62, { 83,112,101,99,116,114,97,70,88,32,99,114,101,97,116,101,83,111,117,114,99,101,58,32,117,110,114,101,97,100,121,47,98,108,111,99,107,101,100,32,112,111,111,108,32,111,114,32,117,110,107,110,111,119,110,32,101,102,102,101,99,116,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(8):
{
static const struct { int32_t len; char d[56]; } s_10 = { 55, { 83,112,101,99,116,114,97,70,88,32,109,97,120,105,109,117,109,32,97,99,116,105,118,101,47,114,101,117,115,97,98,108,101,32,115,111,117,114,99,101,32,115,108,111,116,115,32,101,120,99,101,101,100,101,100,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(9):
{
static const struct { int32_t len; char d[66]; } s_11 = { 65, { 83,112,101,99,116,114,97,70,88,32,115,101,108,101,99,116,105,118,101,32,71,80,85,32,107,105,108,108,32,109,117,115,116,32,98,101,32,98,101,102,111,114,101,32,116,104,101,32,115,99,101,110,101,32,114,101,110,100,101,114,32,112,97,115,115,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(10):
{
static const struct { int32_t len; char d[49]; } s_12 = { 48, { 83,112,101,99,116,114,97,70,88,32,109,97,120,32,117,110,105,113,117,101,32,71,80,85,32,114,101,115,111,117,114,99,101,32,103,114,111,117,112,115,32,114,101,97,99,104,101,100,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[67]; } s_13 = { 66, { 71,80,85,32,99,111,109,112,117,116,101,32,111,114,32,114,101,113,117,105,114,101,100,32,113,117,97,108,105,116,121,32,117,110,97,118,97,105,108,97,98,108,101,32,102,111,114,32,112,111,111,108,101,100,32,71,80,85,32,101,109,105,116,116,101,114,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(12):
{
static const struct { int32_t len; char d[44]; } s_14 = { 43, { 71,80,85,32,114,101,115,111,117,114,99,101,32,103,114,111,117,112,32,114,101,113,117,105,114,101,100,32,98,117,116,32,117,110,115,117,112,112,111,114,116,101,100,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(13):
{
static const struct { int32_t len; char d[77]; } s_15 = { 76, { 83,112,101,99,116,114,97,70,88,32,108,111,97,100,32,112,111,108,105,99,121,32,109,117,115,116,32,102,105,116,32,103,108,111,98,97,108,32,98,117,114,115,116,32,98,117,100,103,101,116,32,97,110,100,32,99,104,97,110,103,101,32,98,101,116,119,101,101,110,32,102,114,97,109,101,115,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
case INT64_C(14):
{
static const struct { int32_t len; char d[46]; } s_16 = { 45, { 76,105,118,101,32,103,114,97,112,104,32,115,117,99,99,101,115,115,111,114,32,101,120,99,101,101,100,115,32,71,80,85,32,103,114,111,117,112,32,98,117,100,103,101,116,0 } };
t_1 = ((tn_str *)&s_16);
break;
}
case INT64_C(15):
{
static const struct { int32_t len; char d[171]; } s_17 = { 170, { 83,112,101,99,116,114,97,70,88,32,103,114,97,112,104,105,99,115,32,68,101,118,105,99,101,32,108,111,115,116,59,32,100,111,32,110,111,116,32,114,101,112,108,97,121,32,69,67,83,32,86,70,88,46,32,83,104,117,116,100,111,119,110,32,116,104,105,115,32,112,111,111,108,32,119,104,105,108,101,32,111,108,100,32,68,101,118,105,99,101,32,115,116,105,108,108,32,108,105,118,101,115,44,32,116,104,101,110,32,114,101,98,117,105,108,100,32,116,104,101,32,101,102,102,101,99,116,32,100,101,102,105,110,105,116,105,111,110,115,32,111,110,32,97,32,114,101,99,111,118,101,114,101,100,32,103,114,97,112,104,105,99,115,32,68,101,118,105,99,101,0 } };
t_1 = ((tn_str *)&s_17);
break;
}
case INT64_C(16):
{
static const struct { int32_t len; char d[73]; } s_18 = { 72, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,114,101,115,111,117,114,99,101,115,32,119,101,114,101,32,108,111,115,116,59,32,101,120,112,108,105,99,105,116,32,114,101,110,100,101,114,101,114,32,114,101,99,114,101,97,116,105,111,110,32,114,101,113,117,105,114,101,100,0 } };
t_1 = ((tn_str *)&s_18);
break;
}
case INT64_C(17):
{
static const struct { int32_t len; char d[91]; } s_19 = { 90, { 83,112,101,99,116,114,97,70,88,32,114,111,108,108,98,97,99,107,32,109,117,115,116,32,101,120,101,99,117,116,101,32,105,110,115,105,100,101,32,68,101,118,105,99,101,58,58,98,101,103,105,110,70,114,97,109,101,44,32,111,117,116,115,105,100,101,32,114,101,110,100,101,114,47,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,115,0 } };
t_1 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_1 = ((tn_str *)&s_20);
break;
}
}
return t_1;
}
static inline int64_t f__tell_graph_pool(S_graph_pool_Pool * v0, int32_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f11;
void * t_2 = f_nothing_gpu();
int64_t t_3 = f_data_at(t_1, v1, v2, v3, t_2, INT64_C(0));
return t_3;
}
static inline uint8_t f__say_graph_pool(S_graph_pool_Pool * v0, int32_t v1) {
int64_t t_1 = f__tell_graph_pool(v0, 0, ((int64_t)v1), INT64_C(0));
return (v1 == 0);
}
static inline uint8_t f__number_graph_pool(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (10000000.0f));
}
static inline uint8_t f__numbers_graph_pool(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 16877879547, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_2, l_3), 1), 1, 1.0)) {
for (v3 = v1; v3 < t_2; v3++) {
float t_4 = ((float *)d_3)[(int64_t)v3];
uint8_t t_5 = f__number_graph_pool(t_4);
if ((!t_5)) {
return 0;
}
}
} else {
for (v3 = v1; v3 < t_2; v3++) {
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 16877879548, t_6, l_3);
float t_7 = ((float *)d_3)[t_6];
uint8_t t_8 = f__number_graph_pool(t_7);
if ((!t_8)) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_is_blocked(S_graph_pool_Pool * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)6;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879553, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16877879553, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(0));
}
uint8_t t_8 = t_4;
if (!t_8) {
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16877879553, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
uint8_t t_12 = (t_11 != INT64_C(0));
if (t_12) {
S_gpu_Gpu * t_13 = v0->f10;
uint8_t t_14 = f_healthy_gpu(t_13);
t_12 = (!t_14);
}
t_8 = t_12;
}
return t_8;
}
static inline uint8_t f__lives_graph_pool(S_graph_pool_Group * v0) {
uint8_t t_1 = v0->f0;
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = v0->f1;
t_2 = (!t_3);
}
return t_2;
}
static inline uint8_t f__is_group(S_graph_pool_Pool * v0, int32_t v1) {
uint8_t t_1 = (v1 >= 0);
if (t_1) {
tn_arr * t_2 = v0->f14;
int32_t t_3 = t_2->len;
t_1 = (v1 < t_3);
}
uint8_t t_4 = t_1;
if (t_4) {
tn_arr * t_5 = v0->f14;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16877879557, t_6, t_5->len);
S_graph_pool_Group * t_7 = ((S_graph_pool_Group * *)t_5->p)[t_6];
uint8_t t_8 = f__lives_graph_pool(t_7);
t_4 = t_8;
}
return t_4;
}
static void f__look_graph_pool(S_graph_pool_Pool * v0, int32_t v1) {
int64_t t_1 = f__tell_graph_pool(v0, 8, ((int64_t)v1), INT64_C(0));
}
static inline uint8_t f__is_drained(S_graph_pool_Pool * v0, int32_t v1) {
f__look_graph_pool(v0, v1);
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)6;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879563, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
return (t_3 != INT64_C(0));
}
static inline int64_t f_recovered_at(int64_t v0, int64_t v1) {
int64_t t_1 = INT64_C(100);
int64_t t_2 = INT64_C(100);
int64_t t_3 = ((v0 % t_2) * v1);
int64_t t_4 = INT64_C(100);
return (((v0 / t_1) * v1) + (t_3 / t_4));
}
static inline int64_t f__live_groups(S_graph_pool_Pool * v0) {
int64_t v1;
S_graph_pool_Group * v2;
v1 = INT64_C(0);
tn_arr * t_1 = v0->f14;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) {
v2 = ((S_graph_pool_Group * *)t_2->p)[it_2];
uint8_t t_4 = f__lives_graph_pool(v2);
if (t_4) {
v1 = (v1 + INT64_C(1));
}
}


return v1;
}
static inline S_graph_pool_Rules * f__empty_rules(void) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5179, 16877879577);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5182, 16877879577);
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 5182, 16877879577);
S_graph_pool_Rules * t_4 = tn_alloc(sizeof(S_graph_pool_Rules));
t_4->f0 = 0;
t_4->f1 = t_1;
t_4->f2 = t_2;
t_4->f3 = t_3;
return t_4;
}
static S_graph_pool_Rules * f__rules_graph_pool(int32_t v0, tn_arr * v1) {
S_graph_pool_Rules * v2;
int32_t v3;
S_graph_pool_Rules * t_1 = f__empty_rules();
v2 = t_1;
v2->f0 = v0;
int64_t t_2 = (int64_t)10;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879583, t_2, v1->len);
float t_3 = ((float *)v1->p)[t_2];
int32_t t_4 = tn_f2i32(t_3);
int32_t t_5 = t_4;
{
for (v3 = 0; v3 < t_5; v3++) {
tn_arr * t_6 = v2->f1;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_7), 0)) tn_panic(217, 16877879584, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(11, t_7, &t_8), 0)) tn_panic(217, 16877879584, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879584, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int32_t t_11 = tn_f2i32(t_10);
tn_del_alive(t_6, 0, 16877879584);
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow(t_6, 4);
((int32_t *)t_6->p)[t_6->len++] = t_11;
tn_arr * t_12 = v2->f2;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_13), 0)) tn_panic(217, 16877879585, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(12, t_13, &t_14), 0)) tn_panic(217, 16877879585, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879585, t_15, v1->len);
float t_16 = ((float *)v1->p)[t_15];
tn_del_alive(t_12, 0, 16877879585);
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow(t_12, 4);
((float *)t_12->p)[t_12->len++] = t_16;
tn_arr * t_17 = v2->f3;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_18), 0)) tn_panic(217, 16877879586, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(13, t_18, &t_19), 0)) tn_panic(217, 16877879586, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879586, t_20, v1->len);
float t_21 = ((float *)v1->p)[t_20];
tn_del_alive(t_17, 0, 16877879586);
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
((float *)t_17->p)[t_17->len++] = t_21;
}

}

return v2;
}
static S_graph_pool_Pool * f_pool_graph_pool(S_gpu_Gpu * v0, uint8_t v1, tn_arr * v2, void * v3) {
tn_arr * v4;
int32_t v5;
S_graph_pool_Pool * v6;
tn_arr * t_1 = tn_del_arr_fill(9, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879592);
v4 = t_1;
int64_t l_2 = v4->len; void *d_2 = (void *)v4->p;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 9, l_2) && tn_fits(INT64_C(0), 0, 9, l_3), 1), 1, 1.0)) {
for (v5 = 0; v5 < 9; v5++) {
int64_t t_4 = (int64_t)v5;
int64_t t_5 = ((int64_t *)d_3)[(int64_t)v5];
((int64_t *)d_2)[t_4] = t_5;
}
} else {
for (v5 = 0; v5 < 9; v5++) {
int64_t t_6 = (int64_t)v5;
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16877879593, t_7, l_3);
int64_t t_8 = ((int64_t *)d_3)[t_7];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 16877879593, t_6, l_2);
((int64_t *)d_2)[t_6] = t_8;
}

}

tn_arr * t_9 = tn_del_arr_fill(22, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879595);
tn_arr * t_10 = tn_del_arr_fill(29, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879595);
tn_arr * t_11 = tn_del_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879595);
tn_arr * t_12 = tn_del_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879595);
tn_arr * t_13 = tn_del_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879595);
tn_arr * t_14 = tn_del_arr_fill((16 * 4), &(float){ (0.0f) }, 4, 5182, 16877879596);
tn_arr * t_15 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5182, 16877879596);
tn_arr * t_16 = tn_del_arr_fill(24, &(float){ (0.0f) }, 4, 5182, 16877879596);
tn_arr * t_17 = tn_del_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 5183, 16877879596);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(0, 8, 16877879596);
#else
tn_arr * t_18 = tn_arr_new(0, 4, 16877879596);
#endif
tn_arr * t_19 = tn_del_arr_new(0, 0, 4, 5179, 16877879596);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 16877879596);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 16877879596);
#endif
tn_arr * t_21 = tn_del_arr_new(0, 0, 1, 5186, 16877879596);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(0, 8, 16877879597);
#else
tn_arr * t_22 = tn_arr_new(0, 4, 16877879597);
#endif
tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 5179, 16877879597);
S_graph_pool_Pool * t_24 = tn_alloc(sizeof(S_graph_pool_Pool));
t_24->f0 = t_9;
t_24->f1 = t_10;
t_24->f2 = t_11;
t_24->f3 = t_12;
t_24->f4 = t_13;
t_24->f5 = v4;
t_24->f6 = t_14;
t_24->f7 = t_15;
t_24->f8 = t_16;
t_24->f9 = t_17;
t_24->f10 = v0;
t_24->f11 = v3;
t_24->f12 = t_18;
t_24->f13 = t_19;
t_24->f14 = t_20;
t_24->f15 = t_21;
t_24->f16 = t_22;
t_24->f17 = t_23;
t_24->f18 = INT64_C(1);
t_24->f19 = INT64_C(1);
t_24->f20 = 0;
t_24->f21 = 0;
t_24->f22 = 0;
t_24->f23 = 0;
v6 = t_24;
tn_arr * t_25 = v6->f0;
int64_t t_26 = (int64_t)0;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16877879599, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = INT64_C(1);
tn_arr * t_27 = v6->f0;
int64_t t_28 = (int64_t)5;
int64_t t_29 = f_yes_gpu(v1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16877879600, t_28, t_27->len);
((int64_t *)t_27->p)[t_28] = t_29;
tn_arr * t_30 = v6->f0;
int64_t t_31 = (int64_t)10;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16877879601, t_31, t_30->len);
((int64_t *)t_30->p)[t_31] = INT64_C(4294967295);
tn_arr * t_32 = v6->f0;
int64_t t_33 = (int64_t)16;
tn_arr * t_34 = v6->f2;
void * t_35 = f__long_at_graph_pool(t_34, INT64_C(0));
int64_t t_36 = f_address_gpu(t_35);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16877879602, t_33, t_32->len);
((int64_t *)t_32->p)[t_33] = t_36;
tn_arr * t_37 = v6->f0;
int64_t t_38 = (int64_t)17;
tn_arr * t_39 = v6->f3;
void * t_40 = f__long_at_graph_pool(t_39, INT64_C(0));
int64_t t_41 = f_address_gpu(t_40);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16877879603, t_38, t_37->len);
((int64_t *)t_37->p)[t_38] = t_41;
tn_arr * t_42 = v6->f0;
int64_t t_43 = (int64_t)18;
tn_arr * t_44 = v6->f6;
void * t_45 = f__float_at_graph_pool(t_44, INT64_C(0));
int64_t t_46 = f_address_gpu(t_45);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16877879604, t_43, t_42->len);
((int64_t *)t_42->p)[t_43] = t_46;
tn_arr * t_47 = v6->f0;
int64_t t_48 = (int64_t)19;
tn_arr * t_49 = v6->f9;
void * t_50 = f__long_at_graph_pool(t_49, INT64_C(0));
int64_t t_51 = f_address_gpu(t_50);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16877879605, t_48, t_47->len);
((int64_t *)t_47->p)[t_48] = t_51;
tn_arr * t_52 = v6->f0;
int64_t t_53 = (int64_t)20;
tn_arr * t_54 = v6->f4;
void * t_55 = f__long_at_graph_pool(t_54, INT64_C(0));
int64_t t_56 = f_address_gpu(t_55);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16877879606, t_53, t_52->len);
((int64_t *)t_52->p)[t_53] = t_56;
tn_arr * t_57 = v6->f0;
int64_t t_58 = (int64_t)21;
tn_arr * t_59 = v6->f7;
void * t_60 = f__float_at_graph_pool(t_59, INT64_C(0));
int64_t t_61 = f_address_gpu(t_60);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16877879607, t_58, t_57->len);
((int64_t *)t_57->p)[t_58] = t_61;
tn_arr * t_62 = v6->f1;
int64_t t_63 = (int64_t)11;
int64_t t_64 = (int64_t)2;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v4->len, 0)) tn_panic(1, 16877879608, t_64, v4->len);
int64_t t_65 = ((int64_t *)v4->p)[t_64];
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16877879608, t_63, t_62->len);
((int64_t *)t_62->p)[t_63] = t_65;
return v6;
}
static void f__recount(S_graph_pool_Pool * v0) {
tn_arr * v1;
S_graph_pool_Effect * v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879616, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(1);
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)0;
int64_t t_5 = f__live_groups(v0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877879617, t_4, t_3->len);
((int64_t *)t_3->p)[t_4] = t_5;
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 5179, 16877879618);
v1 = t_6;
tn_arr * t_7 = v0->f12;
tn_arr * t_8 = t_7;
for (int64_t it_8 = 0; it_8 < t_8->len; it_8++) {
v2 = ((S_graph_pool_Effect * *)t_8->p)[it_8];
int32_t t_9 = v2->f1;
uint8_t t_10 = (t_9 < 0);
if (t_10) {
int32_t t_11 = v2->f0;
t_10 = (t_11 >= 0);
}
if (t_10) {
int32_t t_12 = v2->f0;
tn_del_alive(v1, 0, 16877879620);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_12;
}
}


tn_sort(v1, 4);
tn_arr * t_13 = tn_del_arr_new(ks, 0, 4, 5179, 16877879623);
v3 = t_13;
tn_arr * t_14 = v1;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v4 = ((int32_t *)t_14->p)[it_14];
int32_t t_15 = v3->len;
uint8_t t_16 = (t_15 == 0);
if (!t_16) {
int32_t t_17 = v3->len;
int64_t t_18 = ((int64_t)t_17 - (int64_t)1);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 16877879625, t_18, v3->len);
int32_t t_19 = ((int32_t *)v3->p)[t_18];
t_16 = (t_19 != v4);
}
if (t_16) {
tn_del_alive(v3, 0, 16877879625);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
((int32_t *)v3->p)[v3->len++] = v4;
}
}


tn_arr * t_20 = v0->f1;
int64_t t_21 = (int64_t)1;
int32_t t_22 = v3->len;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16877879627, t_21, t_20->len);
((int64_t *)t_20->p)[t_21] = ((int64_t)t_22);
v5 = 0;
tn_arr * t_23 = v0->f13;
tn_arr * t_24 = t_23;
int32_t t_25 = t_24->len;
int64_t l_26 = v3->len; void *d_26 = (void *)v3->p;
for (int64_t it_24 = 0; it_24 < t_25; it_24++) {
v6 = ((int32_t *)t_24->p)[it_24];
for (;;) {
int32_t t_27 = v3->len;
uint8_t t_28 = (v5 < t_27);
if (t_28) {
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_26, 0)) tn_panic(1, 16877879630, t_29, l_26);
int32_t t_30 = ((int32_t *)d_26)[t_29];
t_28 = (t_30 < v6);
}
if (!t_28) break;
v5 = (v5 + 1);
}


int32_t t_31 = v3->len;
uint8_t t_32 = (v5 == t_31);
if (!t_32) {
int64_t t_33 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_26, 0)) tn_panic(1, 16877879631, t_33, l_26);
int32_t t_34 = ((int32_t *)d_26)[t_33];
t_32 = (t_34 != v6);
}
if (t_32) {
int64_t t_35 = f__tell_graph_pool(v0, 7, ((int64_t)v6), INT64_C(0));
}
}


v0->f13 = v3;
}
static inline uint8_t f__bind_graph_pool(S_graph_pool_Pool * v0, int32_t v1, S_graph_pool_Effect * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int64_t t_1 = v0->f18;
v2->f4 = t_1;
int64_t t_2 = v0->f18;
v0->f18 = (t_2 + INT64_C(1));
tn_arr * t_3 = v0->f12;
int32_t t_4 = t_3->len;
if ((v1 < t_4)) {
tn_arr * t_5 = v0->f12;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16877879639, t_6, t_5->len);
((S_graph_pool_Effect * *)t_5->p)[t_6] = v2;
} else {
tn_arr * t_7 = v0->f12;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, 8, ks);
#else
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow_in(t_7, 4, ks);
#endif
((S_graph_pool_Effect * *)t_7->p)[t_7->len++] = v2;
}
tn_ks = ks; tn_ksd = 0;
f__recount(v0);
uint8_t t_8 = f__say_graph_pool(v0, 0);
return t_8;
}
static inline int32_t f__free_group(S_graph_pool_Pool * v0) {
int32_t v1;
S_graph_pool_Group * v2;
tn_arr * t_1 = v0->f14;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f14; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_3; v1++) {
S_graph_pool_Group * t_5 = ((S_graph_pool_Group * *)d_4)[(int64_t)v1];
v2 = t_5;
uint8_t t_6 = v2->f0;
if ((!t_6)) {
return v1;
}
}
} else {
for (v1 = 0; v1 < t_3; v1++) {
tn_arr * t_7 = v0->f14;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16877879647, t_8, t_7->len);
S_graph_pool_Group * t_9 = ((S_graph_pool_Group * *)t_7->p)[t_8];
v2 = t_9;
uint8_t t_10 = v2->f0;
if ((!t_10)) {
return v1;
}
}

}

tn_arr * t_11 = v0->f14;
int32_t t_12 = t_11->len;
return t_12;
}
static inline void f__put_group(S_graph_pool_Pool * v0, int32_t v1, S_graph_pool_Group * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f14;
int32_t t_2 = t_1->len;
if ((v1 == t_2)) {
tn_arr * t_3 = v0->f14;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 8, ks);
#else
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 4, ks);
#endif
((S_graph_pool_Group * *)t_3->p)[t_3->len++] = v2;
} else {
tn_arr * t_4 = v0->f14;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877879654, t_5, t_4->len);
((S_graph_pool_Group * *)t_4->p)[t_5] = v2;
}
}
static S_graph_pool_Group * f__group_graph_pool(int32_t v0, uint8_t v1, tn_arr * v2) {
int64_t t_1 = (int64_t)8;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877879659, t_1, v2->len);
float t_2 = ((float *)v2->p)[t_1];
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877879659, t_3, v2->len);
float t_4 = ((float *)v2->p)[t_3];
S_graph_pool_Rules * t_5;
uint8_t t_6 = v1;
switch (t_6) {
case INT64_C(1):
{
S_graph_pool_Rules * t_7 = f__rules_graph_pool(v0, v2);
t_5 = t_7;
break;
}
default: {
S_graph_pool_Rules * t_8 = f__empty_rules();
t_5 = t_8;
break;
}
}
S_graph_pool_Group * t_9 = tn_alloc(sizeof(S_graph_pool_Group));
t_9->f0 = 1;
t_9->f1 = 0;
t_9->f2 = 0;
t_9->f3 = ((v0 & 64) != 0);
t_9->f4 = v1;
t_9->f5 = INT64_C(0);
t_9->f6 = 0;
t_9->f7 = t_2;
t_9->f8 = t_4;
t_9->f9 = t_5;
return t_9;
}
static inline uint8_t f_define_graph_pool(S_graph_pool_Pool * v0, int32_t v1, int32_t v2, tn_arr * v3) {
S_graph_pool_Effect * v4;
int32_t v5;
S_graph_pool_Group * v6;
int32_t v7;
int64_t v8;
S_graph_pool_Rules * t_1 = f__rules_graph_pool(v2, v3);
tn_arr * t_2 = tn_arr_slice(v3, 0, (int64_t)8, 4, 5182, 16877879666);
S_graph_pool_Effect * t_3 = tn_alloc(sizeof(S_graph_pool_Effect));
t_3->f0 = (-1);
t_3->f1 = (-1);
t_3->f2 = t_1;
t_3->f3 = t_2;
t_3->f4 = INT64_C(0);
v4 = t_3;
if (((v2 & 1) != 0)) {
uint8_t t_4 = ((v2 & 2) != 0);
if (t_4) {
t_4 = ((v2 & 4) != 0);
}
if (t_4) {
tn_arr * t_5 = v0->f14;
int32_t t_6 = t_5->len;
int32_t t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
{
for (v5 = 0; v5 < t_7; v5++) { tn_release(m_8); tn_del_round(dr_9);
tn_arr * t_10 = v0->f14;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877879670, t_11, t_10->len);
S_graph_pool_Group * t_12 = ((S_graph_pool_Group * *)t_10->p)[t_11];
v6 = t_12;
uint8_t t_13 = f__lives_graph_pool(v6);
uint8_t t_14 = t_13;
if (t_14) {
int64_t t_15 = f__tell_graph_pool(v0, 4, ((int64_t)v5), INT64_C(0));
t_14 = (t_15 != INT64_C(0));
}
if (t_14) {
v4->f1 = v5;
tn_ks = &sv0; tn_ksd = 0;
uint8_t t_16 = f__bind_graph_pool(v0, v1, v4);
uint8_t t_17 = t_16;
tn_side_exit(&sv0);
uint8_t t_18 = t_17;
tn_del_out(dr_9);
return t_18;
}
}
tn_release(m_8); tn_del_round(dr_9);
}
tn_side_exit(&sv0); tn_del_out(dr_9);
int32_t t_19 = f__free_group(v0);
v7 = t_19;
int64_t t_20 = f__live_groups(v0);
tn_arr * t_21 = v0->f5;
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16877879677, t_22, t_21->len);
int64_t t_23 = ((int64_t *)t_21->p)[t_22];
if ((t_20 < t_23)) {
int64_t t_24 = f__tell_graph_pool(v0, 5, ((int64_t)v7), INT64_C(0));
if ((t_24 != INT64_C(0))) {
S_graph_pool_Group * t_25 = f__group_graph_pool(v2, 0, v3);
f__put_group(v0, v7, t_25);
v4->f1 = v7;
uint8_t t_26 = f__bind_graph_pool(v0, v1, v4);
return t_26;
}
} else {
uint8_t t_27 = f__say_graph_pool(v0, 10);
}
} else {
if (((v2 & 2) == 0)) {
int64_t t_28 = f__tell_graph_pool(v0, 2, INT64_C(-1), INT64_C(0));
} else {
uint8_t t_29 = f__say_graph_pool(v0, 11);
}
}
}
if (((v2 & 8) != 0)) {
int64_t t_30 = f__tell_graph_pool(v0, 1, INT64_C(12), INT64_C(0));
return 0;
}
int64_t t_31 = f__tell_graph_pool(v0, 6, INT64_C(0), INT64_C(0));
v8 = t_31;
if ((v8 < INT64_C(0))) {
return 0;
}
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 16877879692, v8, 4);
v4->f0 = ((int32_t)v8);
uint8_t t_32 = f__bind_graph_pool(v0, v1, v4);
return t_32;
}
static inline uint8_t f_shed(S_graph_pool_Pool * v0, tn_arr * v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879697, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879697, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
uint8_t t_7 = (t_6 != INT64_C(0));
if (t_7) {
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879697, t_8, v1->len);
int64_t t_9 = ((int64_t *)v1->p)[t_8];
tn_arr * t_10 = v0->f5;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877879697, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
uint8_t t_13 = (t_9 > t_12);
if (!t_13) {
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879697, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
tn_arr * t_16 = v0->f5;
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16877879697, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
t_13 = (t_15 > t_18);
}
uint8_t t_19 = t_13;
if (!t_19) {
int64_t t_20 = (int64_t)5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879697, t_20, v1->len);
int64_t t_21 = ((int64_t *)v1->p)[t_20];
t_19 = (t_21 < INT64_C(1));
}
uint8_t t_22 = t_19;
if (!t_22) {
int64_t t_23 = (int64_t)5;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879697, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
t_22 = (t_24 > INT64_C(100));
}
t_7 = t_22;
}
t_4 = t_7;
}
if (t_4) {
uint8_t t_25 = f__say_graph_pool(v0, 13);
return t_25;
}
int64_t l_26 = v1->len; void *d_26 = (void *)v1->p;
int64_t t_27 = 3;
int64_t t_28 = INT64_C(0) + t_27;
tn_arr *r_29 = v0->f5; int64_t l_29 = r_29 ? r_29->len : 0; void *d_29 = r_29 ? r_29->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_28, 0, 6, l_29) && tn_fits(INT64_C(0), 0, 6, l_26), 1), 1, 1.0)) {
for (v2 = 0; v2 < 6; v2++) {
int64_t t_30 = ((int64_t)3 + (int64_t)v2);
int64_t t_31 = ((int64_t *)d_26)[(int64_t)v2];
((int64_t *)d_29)[t_30] = t_31;
}
} else {
for (v2 = 0; v2 < 6; v2++) {
tn_arr * t_32 = v0->f5;
int64_t t_33 = ((int64_t)3 + (int64_t)v2);
int64_t t_34 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_26, 0)) tn_panic(1, 16877879698, t_34, l_26);
int64_t t_35 = ((int64_t *)d_26)[t_34];
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16877879698, t_33, t_32->len);
((int64_t *)t_32->p)[t_33] = t_35;
}

}

v0->f22 = 0;
v0->f23 = 0;
tn_arr * t_36 = v0->f1;
int64_t t_37 = (int64_t)8;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16877879701, t_37, t_36->len);
((int64_t *)t_36->p)[t_37] = INT64_C(0);
tn_arr * t_38 = v0->f1;
int64_t t_39 = (int64_t)9;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16877879702, t_39, t_38->len);
((int64_t *)t_38->p)[t_39] = INT64_C(0);
uint8_t t_40 = f__say_graph_pool(v0, 0);
return t_40;
}
static inline tn_enum * f__source_graph_pool(S_graph_pool_Pool * v0, int64_t v1, int64_t v2) {
S_graph_pool_Source * v3;
uint8_t t_1 = (v1 < INT64_C(0));
if (!t_1) {
tn_arr * t_2 = v0->f16;
int32_t t_3 = t_2->len;
t_1 = (v1 >= ((int64_t)t_3));
}
if (t_1) {
return ((tn_enum *)&tags[1]);
}
tn_arr * t_4 = v0->f16;
int64_t t_5 = (int64_t)((int32_t)v1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877879710, t_5, t_4->len);
S_graph_pool_Source * t_6 = ((S_graph_pool_Source * *)t_4->p)[t_5];
v3 = t_6;
tn_enum * t_7;
uint8_t t_8 = v3->f4;
uint8_t t_9 = t_8;
if (t_9) {
int64_t t_10 = v3->f3;
t_9 = (t_10 == v2);
}
uint8_t t_11 = t_9;
switch (t_11) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_c50cc20c));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_e04f0ede));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_c50cc20c *)t_12)->f0 = v3;
#else
((V_e04f0ede *)t_12)->f0 = v3;
#endif
t_7 = t_12;
break;
}
default: {
t_7 = ((tn_enum *)&tags[1]);
break;
}
}
return t_7;
}
static inline uint8_t f__is_current(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
tn_arr * t_1 = v0->f12;
int32_t t_2 = v1->f0;
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879714, t_3, t_1->len);
S_graph_pool_Effect * t_4 = ((S_graph_pool_Effect * *)t_1->p)[t_3];
int64_t t_5 = t_4->f4;
int64_t t_6 = v1->f2;
return (t_5 == t_6);
}
static S_graph_pool_Source * f__new_source(S_graph_pool_Pool * v0, int32_t v1, int64_t v2) {
S_graph_pool_Effect * v3;
S_graph_pool_Source * v4;
tn_arr * t_1 = v0->f12;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879717, t_2, t_1->len);
S_graph_pool_Effect * t_3 = ((S_graph_pool_Effect * *)t_1->p)[t_2];
v3 = t_3;
tn_arr * t_4 = v3->f3;
tn_arr * t_5 = tn_arr_copy(t_4, 4, 16877879719);
int64_t t_6 = v3->f4;
int64_t t_7 = v0->f19;
int32_t t_8 = v3->f1;
S_vec3 t_9 = f_shader_new_vec3_float((0.0f));
S_vec3 t_10 = f_shader_new_vec3_float((0.0f));
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec4 t_12 = f_shader_new_vec4_float((1.0f));
tn_arr * t_13 = tn_del_arr_new(0, 0, 8, 5183, 16877879721);
S_vec4 t_14 = f_shader_new_vec4_float((1.0f));
S_vec3 t_15 = f_shader_new_vec3_float((0.0f));
tn_arr * t_16 = tn_del_arr_new(0, 0, 4, 5179, 16877879722);
tn_arr * t_17 = tn_del_arr_new(0, 0, 4, 5182, 16877879722);
S_graph_pool_Source * t_18 = tn_alloc(sizeof(S_graph_pool_Source));
t_18->f0 = v1;
t_18->f1 = t_5;
t_18->f2 = t_6;
t_18->f3 = v2;
t_18->f4 = 1;
t_18->f5 = 0;
t_18->f6 = 0;
t_18->f7 = t_7;
t_18->f8 = t_8;
t_18->f9 = 0;
t_18->f10 = t_9;
t_18->f11 = t_10;
t_18->f12 = t_11;
t_18->f13 = t_12;
t_18->f14 = (0.0f);
t_18->f15 = (0.0f);
t_18->f16 = (0.0f);
t_18->f17 = INT64_C(8);
t_18->f18 = (0.0f);
t_18->f19 = (0.0f);
t_18->f20 = (0.0f);
t_18->f21 = t_13;
t_18->f22 = 64;
t_18->f23 = INT64_C(0);
t_18->f24 = INT64_C(1);
t_18->f25 = t_14;
t_18->f26 = 0;
t_18->f27 = 0;
t_18->f28 = 0;
t_18->f29 = INT64_C(1);
t_18->f30 = 0;
t_18->f31 = t_15;
t_18->f32 = (-1);
t_18->f33 = t_16;
t_18->f34 = INT64_C(1);
t_18->f35 = 0;
t_18->f36 = t_17;
v4 = t_18;
int64_t t_19 = v0->f19;
v0->f19 = (t_19 + INT64_C(1));
int32_t t_20 = v4->f8;
if ((t_20 >= 0)) {
int64_t t_21 = f__tell_graph_pool(v0, 30, INT64_C(0), INT64_C(0));
v4->f23 = t_21;
}
tn_arr * t_22 = v0->f1;
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16877879726, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
((int64_t *)t_22->p)[t_23] = (t_24 + INT64_C(1));
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)15;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16877879727, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = v2;
uint8_t t_27 = f__say_graph_pool(v0, 0);
return v4;
}
static inline int64_t f_make_source(S_graph_pool_Pool * v0, int32_t v1) {
int32_t v2;
S_graph_pool_Source * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 0);
}
if (t_2) {
uint8_t t_3 = f__say_graph_pool(v0, 7);
return INT64_C(-1);
}
tn_side sv0; tn_side_enter(&sv0);
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (;;) { tn_release(m_4); tn_del_round(dr_5);
tn_arr * t_6 = v0->f17;
int32_t t_7 = t_6->len;
if (!(t_7 > 0)) break;
tn_arr * t_8 = v0->f17;
if (__builtin_expect(t_8->len == 0, 0)) tn_panic(4, 16877879738, 0, 0);
int32_t t_9 = ((int32_t *)t_8->p)[--t_8->len];
v2 = t_9;
tn_arr * t_10 = v0->f16;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877879739, t_11, t_10->len);
S_graph_pool_Source * t_12 = ((S_graph_pool_Source * *)t_10->p)[t_11];
v3 = t_12;
uint8_t t_13 = v3->f6;
uint8_t t_14 = t_13;
if (!t_14) {
int64_t t_15 = v3->f3;
t_14 = (t_15 == INT64_C(4294967295));
}
if (t_14) {
v3->f6 = 1;
continue;
}
tn_arr * t_16 = v0->f16;
int64_t t_17 = (int64_t)v2;
int64_t t_18 = v3->f3;
S_graph_pool_Source * t_19 = f__new_source(v0, v1, (t_18 + INT64_C(1)));
#if __SIZEOF_POINTER__ == 8
static const int32_t D_20[] = { 0, 3, 232, 4, 0, 13, 40, 17, 72, 21, 88, 13, -1, 2, 4, 0, 5182, 2, 8, 0, 5183, 2, 4, 0, 5179 };
#else
static const int32_t D_20[] = { 0, 3, 216, 4, 68, 13, 152, 17, 192, 21, 196, 13, -1, 2, 4, 0, 5182, 2, 8, 0, 5183, 2, 4, 0, 5179 };
#endif
S_graph_pool_Source * t_21 = tn_keep_made(t_19, (ks ? ks : &sv0), D_20);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16877879744, t_17, t_16->len);
((S_graph_pool_Source * *)t_16->p)[t_17] = t_21;
int64_t t_22 = ((int64_t)v2);
tn_side_exit(&sv0);
int64_t t_23 = t_22;
tn_del_out(dr_5);
return t_23;
}
tn_release(m_4); tn_del_round(dr_5);
tn_side_exit(&sv0); tn_del_out(dr_5);
tn_arr * t_24 = v0->f16;
int32_t t_25 = t_24->len;
tn_arr * t_26 = v0->f5;
int64_t t_27 = (int64_t)2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16877879747, t_27, t_26->len);
int64_t t_28 = ((int64_t *)t_26->p)[t_27];
if ((((int64_t)t_25) >= t_28)) {
uint8_t t_29 = f__say_graph_pool(v0, 8);
return INT64_C(-1);
}
tn_arr * t_30 = v0->f16;
S_graph_pool_Source * t_31 = f__new_source(v0, v1, INT64_C(1));
#if __SIZEOF_POINTER__ == 8
static const int32_t D_32[] = { 0, 3, 232, 4, 0, 13, 40, 17, 72, 21, 88, 13, -1, 2, 4, 0, 5182, 2, 8, 0, 5183, 2, 4, 0, 5179 };
#else
static const int32_t D_32[] = { 0, 3, 216, 4, 68, 13, 152, 17, 192, 21, 196, 13, -1, 2, 4, 0, 5182, 2, 8, 0, 5183, 2, 4, 0, 5179 };
#endif
S_graph_pool_Source * t_33 = tn_keep_made(t_31, ks, D_32);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_30->len == t_30->cap, 0)) tn_grow_in(t_30, 8, ks);
#else
if (__builtin_expect(t_30->len == t_30->cap, 0)) tn_grow_in(t_30, 4, ks);
#endif
((S_graph_pool_Source * *)t_30->p)[t_30->len++] = t_33;
tn_arr * t_34 = v0->f16;
int32_t t_35 = t_34->len;
return (((int64_t)t_35) - INT64_C(1));
}
static void f__drop_graph_pool(S_graph_pool_Pool * v0, int32_t v1) {
S_graph_pool_Source * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f16;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879756, t_2, t_1->len);
S_graph_pool_Source * t_3 = ((S_graph_pool_Source * *)t_1->p)[t_2];
v2 = t_3;
v2->f4 = 0;
v2->f5 = 0;
v2->f2 = INT64_C(0);
v2->f7 = INT64_C(0);
tn_arr * t_4 = tn_del_arr_new(ks, 0, 8, 5183, 16877879761);
v2->f21 = t_4;
v2->f23 = INT64_C(0);
v2->f24 = INT64_C(1);
S_vec4 t_5 = f_shader_new_vec4_float((1.0f));
v2->f25 = t_5;
v2->f26 = 0;
v2->f27 = 0;
v2->f28 = 0;
v2->f30 = 0;
v2->f32 = (-1);
tn_arr * t_6 = tn_del_arr_new(ks, 0, 4, 5179, 16877879770);
v2->f33 = t_6;
v2->f35 = 0;
v2->f9 = 0;
uint8_t t_7 = v2->f6;
if ((!t_7)) {
tn_arr * t_8 = v0->f17;
tn_del_alive(t_8, 0, 16877879773);
if (__builtin_expect(t_8->len == t_8->cap, 0)) tn_grow_in(t_8, 4, ks);
((int32_t *)t_8->p)[t_8->len++] = v1;
}
}
static inline void f__rest_graph_pool(S_graph_pool_Source * v0) {
v0->f5 = 1;
v0->f18 = (0.0f);
v0->f19 = (0.0f);
S_vec3 t_1 = v0->f10;
v0->f11 = t_1;
}
static inline uint8_t f__can_kill(S_graph_pool_Pool * v0, int32_t v1) {
uint8_t t_1 = f__is_group(v0, v1);
if ((!t_1)) {
return 0;
}
f__look_graph_pool(v0, v1);
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16877879786, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
return (t_4 != INT64_C(0));
}
static inline uint8_t f_can_stop(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, uint8_t v2) {
int32_t v3;
uint8_t t_1 = (!v2);
if (!t_1) {
int32_t t_2 = v1->f8;
t_1 = (t_2 < 0);
}
if (t_1) {
return 1;
}
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)5;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877879791, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
uint8_t t_6 = (t_5 == INT64_C(0));
if (!t_6) {
S_gpu_Gpu * t_7 = v0->f10;
uint8_t t_8 = f_healthy_gpu(t_7);
t_6 = (!t_8);
}
uint8_t t_9 = t_6;
if (!t_9) {
S_gpu_Gpu * t_10 = v0->f10;
uint8_t t_11 = f_can_update_shared(t_10);
t_9 = (!t_11);
}
uint8_t t_12 = t_9;
if (!t_12) {
int32_t t_13 = v1->f8;
uint8_t t_14 = f__can_kill(v0, t_13);
t_12 = (!t_14);
}
if (t_12) {
return 0;
}
int32_t t_15 = v1->f32;
uint8_t t_16 = (t_15 >= 0);
if (t_16) {
int32_t t_17 = v1->f32;
uint8_t t_18 = f__can_kill(v0, t_17);
t_16 = (!t_18);
}
if (t_16) {
return 0;
}
tn_arr * t_19 = v1->f33;
tn_arr * t_20 = t_19;
int32_t t_21 = t_20->len;
for (int64_t it_20 = 0; it_20 < t_21; it_20++) {
v3 = ((int32_t *)t_20->p)[it_20];
uint8_t t_22 = f__can_kill(v0, v3);
if ((!t_22)) {
return 0;
}
}


return 1;
}
static inline uint8_t f__kill_clouds(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int32_t v2;
uint8_t t_1 = f_can_stop(v0, v1, 1);
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v1->f8;
int64_t t_4 = v1->f7;
int64_t t_5 = f__tell_graph_pool(v0, 15, ((int64_t)t_3), t_4);
t_2 = (t_5 == INT64_C(0));
}
if (t_2) {
return 0;
}
int32_t t_6 = v1->f32;
uint8_t t_7 = (t_6 >= 0);
if (t_7) {
int32_t t_8 = v1->f32;
int64_t t_9 = v1->f7;
int64_t t_10 = f__tell_graph_pool(v0, 15, ((int64_t)t_8), t_9);
t_7 = (t_10 == INT64_C(0));
}
if (t_7) {
return 0;
}
tn_arr * t_11 = v1->f33;
tn_arr * t_12 = t_11;
int32_t t_13 = t_12->len;
for (int64_t it_12 = 0; it_12 < t_13; it_12++) {
v2 = ((int32_t *)t_12->p)[it_12];
int64_t t_14 = v1->f7;
int64_t t_15 = f__tell_graph_pool(v0, 15, ((int64_t)v2), t_14);
if ((t_15 == INT64_C(0))) {
return 0;
}
}


return 1;
}
static inline uint8_t f_kill_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int64_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f8;
if ((t_1 >= 0)) {
uint8_t t_2 = f__kill_clouds(v0, v1);
if ((!t_2)) {
uint8_t t_3 = f__say_graph_pool(v0, 9);
return t_3;
}
} else {
tn_arr * t_4 = v1->f21;
tn_arr * t_5 = t_4;
int32_t t_6 = t_5->len;
for (int64_t it_5 = 0; it_5 < t_6; it_5++) {
v2 = ((int64_t *)t_5->p)[it_5];
int64_t t_7 = f__tell_graph_pool(v0, 14, v2, INT64_C(0));
}


tn_arr * t_8 = tn_del_arr_new(ks, 0, 8, 5183, 16877879813);
v1->f21 = t_8;
}
tn_arr * t_9 = v0->f1;
int64_t t_10 = (int64_t)12;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16877879815, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
((int64_t *)t_9->p)[t_10] = (t_11 + INT64_C(1));
uint8_t t_12 = f__say_graph_pool(v0, 0);
return t_12;
}
static inline S_vec3 f__place_graph_pool(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16877879819, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 16877879819, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16877879819, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 16877879819, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16877879819, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
S_vec3 t_9 = f_shader_new_vec3_float_float_float(t_2, t_5, t_8);
return t_9;
}
static inline uint8_t f_put_graph_pool(S_graph_pool_Source * v0, tn_arr * v1) {
S_vec3 v2;
uint8_t t_1 = f__numbers_graph_pool(v1, 0, 10);
if ((!t_1)) {
return 0;
}
S_vec3 t_2 = f__place_graph_pool(v1, 0);
v2 = t_2;
uint8_t t_3 = v0->f9;
if ((!t_3)) {
v0->f11 = v2;
}
v0->f10 = v2;
S_vec3 t_4 = f__place_graph_pool(v1, 3);
v0->f12 = t_4;
int64_t t_5 = (int64_t)6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879827, t_5, v1->len);
float t_6 = ((float *)v1->p)[t_5];
int64_t t_7 = (int64_t)7;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879827, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
int64_t t_9 = (int64_t)8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879827, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = (int64_t)9;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877879827, t_11, v1->len);
float t_12 = ((float *)v1->p)[t_11];
S_vec4 t_13 = f_shader_new_vec4_float_float_float_float(t_6, t_8, t_10, t_12);
v0->f13 = t_13;
v0->f9 = 1;
return 1;
}
static inline uint8_t f_flow_graph_pool(S_graph_pool_Source * v0, float v1, float v2, float v3, int64_t v4) {
uint8_t t_1 = (v1 >= (0.0f));
if (t_1) {
t_1 = (v1 <= (120.0f));
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v2 >= (0.0f));
}
uint8_t t_3 = t_2;
if (t_3) {
t_3 = (v2 <= (100000.0f));
}
uint8_t t_4 = t_3;
if (t_4) {
t_4 = (v3 >= (0.0f));
}
uint8_t t_5 = t_4;
if (t_5) {
t_5 = (v3 <= (86400.0f));
}
uint8_t t_6 = t_5;
if (t_6) {
t_6 = (v4 >= INT64_C(1));
}
uint8_t t_7 = t_6;
if (t_7) {
t_7 = (v4 <= INT64_C(64));
}
if ((!t_7)) {
return 0;
}
int64_t t_8 = v0->f29;
v0->f29 = (t_8 + INT64_C(1));
v0->f30 = 0;
v0->f28 = 1;
v0->f14 = v1;
v0->f15 = v2;
v0->f16 = v3;
v0->f17 = v4;
v0->f18 = (0.0f);
v0->f19 = (0.0f);
v0->f20 = (0.0f);
S_vec3 t_9 = v0->f10;
v0->f11 = t_9;
return 1;
}
static inline int64_t f__definition_graph_pool(S_graph_pool_Source * v0) {
int64_t t_1;
int32_t t_2 = v0->f32;
uint8_t t_3 = (t_2 >= 0);
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = v0->f32;
t_1 = ((int64_t)((uint64_t)((int64_t)(((int64_t)t_4) + INT64_C(1))) << (32 & 63)));
break;
}
default: {
int32_t t_5 = v0->f0;
t_1 = ((int64_t)t_5);
break;
}
}
return t_1;
}
static inline uint8_t f__is_valid_birth(S_vec3 v0) {
float t_1 = v0.f0;
uint8_t t_2 = (t_1 >= (0.0f));
if (t_2) {
float t_3 = v0.f0;
t_2 = (t_3 <= (120.0f));
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f1;
t_4 = (t_5 >= (0.01f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v0.f1;
t_6 = (t_7 <= (60.0f));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v0.f2;
t_8 = (t_9 >= (0.0f));
}
uint8_t t_10 = t_8;
if (t_10) {
float t_11 = v0.f2;
t_10 = (t_11 <= (500.0f));
}
return t_10;
}
static inline uint8_t f__refuse_graph_pool(S_graph_pool_Pool * v0, int32_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)17;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879856, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
uint8_t t_4;
uint8_t t_5 = (v1 == 0);
switch (t_5) {
case INT64_C(1):
{
t_4 = 0;
break;
}
default: {
uint8_t t_6 = f__say_graph_pool(v0, v1);
t_4 = t_6;
break;
}
}
return t_4;
}
static inline uint8_t f__burst_graph_pool(S_graph_pool_Pool * v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_enum * v4) {
S_graph_pool_Effect * v5;
S_graph_pool_Rules * v6;
int32_t v7;
int64_t v8;
uint8_t v9;
int64_t v10;
S_vec3 v11;
S_graph_pool_Source * v12;
tn_arr * v13;
tn_arr * v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
float v19;
void * v20;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
uint8_t t_2 = f_is_blocked(v0);
t_1 = t_2;
}
uint8_t t_3 = t_1;
if (!t_3) {
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877879862, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
t_3 = (t_6 == INT64_C(0));
}
uint8_t t_7 = t_3;
if (!t_7) {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16877879862, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
t_7 = (t_10 != INT64_C(0));
}
uint8_t t_11 = t_7;
if (!t_11) {
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)18;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16877879862, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
tn_arr * t_15 = v0->f5;
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16877879862, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
t_11 = (t_14 >= t_17);
}
uint8_t t_18 = t_11;
if (!t_18) {
uint8_t t_19 = f__numbers_graph_pool(v2, 0, 10);
t_18 = (!t_19);
}
if (t_18) {
uint8_t t_20 = f__refuse_graph_pool(v0, 1);
return t_20;
}
tn_arr * t_21 = v0->f12;
int64_t t_22 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16877879863, t_22, t_21->len);
S_graph_pool_Effect * t_23 = ((S_graph_pool_Effect * *)t_21->p)[t_22];
v5 = t_23;
S_graph_pool_Rules * t_24 = v5->f2;
v6 = t_24;
int32_t t_25 = v5->f1;
v7 = t_25;
v8 = ((int64_t)v1);
v9 = 0;
v10 = INT64_C(0);
S_vec3 t_26 = f_shader_new_vec3_float((0.0f));
v11 = t_26;
tn_enum * t_27 = v4;
switch (t_27->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_c50cc20c *)t_27)->f0;
#else
v12 = ((V_e04f0ede *)t_27)->f0;
#endif
uint8_t t_28 = v12->f30;
v9 = t_28;
int64_t t_29 = v12->f7;
v10 = t_29;
S_vec3 t_30 = v12->f31;
v11 = t_30;
int32_t t_31 = v12->f32;
if ((t_31 >= 0)) {
int32_t t_32 = v5->f1;
uint8_t t_33 = (t_32 < 0);
if (!t_33) {
int32_t t_34 = v12->f32;
uint8_t t_35 = f__is_group(v0, t_34);
t_33 = (!t_35);
}
uint8_t t_36 = t_33;
if (!t_36) {
tn_arr * t_37 = v0->f14;
int32_t t_38 = v12->f32;
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16877879875, t_39, t_37->len);
S_graph_pool_Group * t_40 = ((S_graph_pool_Group * *)t_37->p)[t_39];
uint8_t t_41 = t_40->f4;
t_36 = (!t_41);
}
if (t_36) {
return 0;
}
int32_t t_42 = v12->f32;
v7 = t_42;
tn_arr * t_43 = v0->f14;
int64_t t_44 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16877879877, t_44, t_43->len);
S_graph_pool_Group * t_45 = ((S_graph_pool_Group * *)t_43->p)[t_44];
S_graph_pool_Rules * t_46 = t_45->f9;
v6 = t_46;
int64_t t_47 = f__definition_graph_pool(v12);
v8 = t_47;
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
tn_arr * t_48 = v0->f8;
v13 = t_48;
tn_arr * t_49;
int32_t t_50 = v3->len;
uint8_t t_51 = (t_50 > 0);
switch (t_51) {
case INT64_C(1):
{
t_49 = v3;
break;
}
default: {
tn_arr * t_52 = v5->f3;
t_49 = t_52;
break;
}
}
v14 = t_49;
int64_t l_53 = v13->len; void *d_53 = (void *)v13->p;
int64_t l_54 = v2->len; void *d_54 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 10, l_53) && tn_fits(INT64_C(0), 0, 10, l_54), 1), 1, 1.0)) {
for (v15 = 0; v15 < 10; v15++) {
int64_t t_55 = (int64_t)v15;
float t_56 = ((float *)d_54)[(int64_t)v15];
((float *)d_53)[t_55] = t_56;
}
} else {
for (v15 = 0; v15 < 10; v15++) {
int64_t t_57 = (int64_t)v15;
int64_t t_58 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_54, 0)) tn_panic(1, 16877879883, t_58, l_54);
float t_59 = ((float *)d_54)[t_58];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_53, 0)) tn_panic(1, 16877879883, t_57, l_53);
((float *)d_53)[t_57] = t_59;
}

}

int64_t l_60 = v13->len; void *d_60 = (void *)v13->p;
int64_t l_61 = v14->len; void *d_61 = (void *)v14->p;
int64_t t_62 = 10;
int64_t t_63 = INT64_C(0) + t_62;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_63, 0, 8, l_60) && tn_fits(INT64_C(0), 0, 8, l_61), 1), 1, 1.0)) {
for (v16 = 0; v16 < 8; v16++) {
int64_t t_64 = ((int64_t)10 + (int64_t)v16);
float t_65 = ((float *)d_61)[(int64_t)v16];
((float *)d_60)[t_64] = t_65;
}
} else {
for (v16 = 0; v16 < 8; v16++) {
int64_t t_66 = ((int64_t)10 + (int64_t)v16);
int64_t t_67 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_61, 0)) tn_panic(1, 16877879884, t_67, l_61);
float t_68 = ((float *)d_61)[t_67];
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_60, 0)) tn_panic(1, 16877879884, t_66, l_60);
((float *)d_60)[t_66] = t_68;
}

}

uint8_t t_69 = f__numbers_graph_pool(v13, 10, 8);
if ((!t_69)) {
uint8_t t_70 = f__refuse_graph_pool(v0, 2);
return t_70;
}
tn_arr * t_71 = v6->f1;
int32_t t_72 = t_71->len;
int32_t t_73 = t_72;
int64_t l_74 = v13->len; void *d_74 = (void *)v13->p;
{
for (v17 = 0; v17 < t_73; v17++) {
tn_arr * t_75 = v6->f1;
int64_t t_76 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_75->len, 0)) tn_panic(1, 16877879887, t_76, t_75->len);
int32_t t_77 = ((int32_t *)t_75->p)[t_76];
v18 = t_77;
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(10, v18, &t_78), 0)) tn_panic(217, 16877879888, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_74, 0)) tn_panic(1, 16877879888, t_79, l_74);
float t_80 = ((float *)d_74)[t_79];
v19 = t_80;
tn_arr * t_81 = v6->f2;
int64_t t_82 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_81->len, 0)) tn_panic(1, 16877879889, t_82, t_81->len);
float t_83 = ((float *)t_81->p)[t_82];
uint8_t t_84 = (v19 >= t_83);
if (t_84) {
tn_arr * t_85 = v6->f3;
int64_t t_86 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16877879889, t_86, t_85->len);
float t_87 = ((float *)t_85->p)[t_86];
t_84 = (v19 <= t_87);
}
if ((!t_84)) {
int64_t t_88 = f__tell_graph_pool(v0, 3, v8, ((int64_t)v17));
uint8_t t_89 = f__refuse_graph_pool(v0, 0);
return t_89;
}
}

}

void * t_90 = f__float_at_graph_pool(v13, INT64_C(0));
v20 = t_90;
int32_t t_91 = v6->f0;
if (((t_91 & 32) != 0)) {
tn_arr * t_92 = v0->f0;
int64_t t_93 = (int64_t)14;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)t_92->len, 0)) tn_panic(1, 16877879896, t_93, t_92->len);
((int64_t *)t_92->p)[t_93] = INT64_C(1);
void * t_94 = v0->f11;
int64_t t_95 = f_data_at(t_94, 10, v8, INT64_C(0), v20, INT64_C(0));
if ((t_95 == INT64_C(0))) {
uint8_t t_96 = f__refuse_graph_pool(v0, 0);
return t_96;
}
} else {
tn_arr * t_97 = v0->f0;
int64_t t_98 = (int64_t)14;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 16877879898, t_98, t_97->len);
int64_t t_99 = ((int64_t *)t_97->p)[t_98];
if ((t_99 != INT64_C(0))) {
tn_arr * t_100 = v0->f0;
int64_t t_101 = (int64_t)14;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16877879899, t_101, t_100->len);
((int64_t *)t_100->p)[t_101] = INT64_C(0);
int64_t t_102 = f__tell_graph_pool(v0, 10, INT64_C(-1), INT64_C(0));
}
}
tn_arr * t_103 = v0->f0;
int64_t t_104 = (int64_t)13;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16877879902, t_104, t_103->len);
((int64_t *)t_103->p)[t_104] = INT64_C(0);
if ((v7 >= 0)) {
if (v9) {
uint8_t t_105 = f__is_valid_birth(v11);
if ((!t_105)) {
return 0;
}
int64_t t_106 = (int64_t)18;
float t_107 = v11.f0;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v13->len, 0)) tn_panic(1, 16877879906, t_106, v13->len);
((float *)v13->p)[t_106] = t_107;
int64_t t_108 = (int64_t)19;
float t_109 = v11.f1;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v13->len, 0)) tn_panic(1, 16877879907, t_108, v13->len);
((float *)v13->p)[t_108] = t_109;
int64_t t_110 = (int64_t)20;
float t_111 = v11.f2;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v13->len, 0)) tn_panic(1, 16877879908, t_110, v13->len);
((float *)v13->p)[t_110] = t_111;
}
uint8_t t_112 = f__is_group(v0, v7);
if ((!t_112)) {
return 0;
}
tn_arr * t_113 = v0->f0;
int64_t t_114 = (int64_t)12;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_113->len, 0)) tn_panic(1, 16877879911, t_114, t_113->len);
((int64_t *)t_113->p)[t_114] = v10;
void * t_115 = v0->f11;
int64_t t_116;
int32_t t_117 = v6->f0;
uint8_t t_118 = ((t_117 & 16) != 0);
switch (t_118) {
case INT64_C(1):
{
t_116 = INT64_C(1);
break;
}
default: {
t_116 = INT64_C(0);
break;
}
}
int64_t t_119;
uint8_t t_120 = v9;
switch (t_120) {
case INT64_C(1):
{
t_119 = INT64_C(2);
break;
}
default: {
t_119 = INT64_C(0);
break;
}
}
int64_t t_121 = f_data_at(t_115, 11, ((int64_t)v7), (t_116 + t_119), v20, INT64_C(0));
if ((t_121 == INT64_C(0))) {
uint8_t t_122 = f__refuse_graph_pool(v0, 0);
return t_122;
}
} else {
if (v9) {
return 0;
}
tn_arr * t_123 = v0->f0;
int64_t t_124 = (int64_t)13;
void * t_125 = v0->f11;
int32_t t_126 = v5->f0;
int64_t t_127 = f_data_at(t_125, 12, ((int64_t)t_126), INT64_C(0), v20, INT64_C(0));
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)t_123->len, 0)) tn_panic(1, 16877879915, t_124, t_123->len);
((int64_t *)t_123->p)[t_124] = t_127;
tn_arr * t_128 = v0->f0;
int64_t t_129 = (int64_t)13;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)t_128->len, 0)) tn_panic(1, 16877879916, t_129, t_128->len);
int64_t t_130 = ((int64_t *)t_128->p)[t_129];
if ((t_130 == INT64_C(0))) {
uint8_t t_131 = f__refuse_graph_pool(v0, 4);
return t_131;
}
}
tn_arr * t_132 = v0->f1;
int64_t t_133 = (int64_t)16;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)t_132->len, 0)) tn_panic(1, 16877879918, t_133, t_132->len);
int64_t t_134 = ((int64_t *)t_132->p)[t_133];
((int64_t *)t_132->p)[t_133] = (t_134 + INT64_C(1));
tn_arr * t_135 = v0->f1;
int64_t t_136 = (int64_t)18;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)t_135->len, 0)) tn_panic(1, 16877879919, t_136, t_135->len);
int64_t t_137 = ((int64_t *)t_135->p)[t_136];
((int64_t *)t_135->p)[t_136] = (t_137 + INT64_C(1));
uint8_t t_138 = f__say_graph_pool(v0, 0);
return t_138;
}
static inline uint8_t f__is_active(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
uint8_t t_1 = v1->f5;
uint8_t t_2 = (!t_1);
if (t_2) {
uint8_t t_3 = f__is_current(v0, v1);
t_2 = t_3;
}
return t_2;
}
static inline uint8_t f_emit_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, tn_arr * v2) {
int64_t v3;
tn_arr * v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__is_active(v0, v1);
if ((!t_1)) {
uint8_t t_2 = f__say_graph_pool(v0, 3);
return t_2;
}
int32_t t_3 = v1->f0;
tn_arr * t_4 = v1->f1;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_c50cc20c));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_e04f0ede));
#endif
t_5->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_c50cc20c *)t_5)->f0 = v1;
#else
((V_e04f0ede *)t_5)->f0 = v1;
#endif
uint8_t t_6 = f__burst_graph_pool(v0, t_3, v2, t_4, t_5);
if ((!t_6)) {
return 0;
}
int32_t t_7 = v1->f8;
if ((t_7 >= 0)) {
v1->f26 = 1;
int32_t t_8 = v1->f32;
if ((t_8 >= 0)) {
v1->f35 = 1;
}
return 1;
}
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)13;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16877879934, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
v3 = t_11;
tn_arr * t_12 = v1->f21;
int32_t t_13 = t_12->len;
int32_t t_14 = v1->f22;
if ((t_13 >= t_14)) {
tn_arr * t_15 = tn_del_arr_new(ks, 0, 8, 5183, 16877879936);
v4 = t_15;
tn_arr * t_16 = v1->f21;
tn_arr * t_17 = t_16;
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) {
v5 = ((int64_t *)t_17->p)[it_17];
int64_t t_18 = f__tell_graph_pool(v0, 13, v5, INT64_C(0));
if ((t_18 != INT64_C(0))) {
tn_del_alive(v4, 0, 16877879938);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow_in(v4, 8, ks);
((int64_t *)v4->p)[v4->len++] = v5;
}
}


v1->f21 = v4;
int32_t t_19 = v4->len;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(t_19, 2, &t_20), 0)) tn_panic(217, 16877879941, 0, 0);
int32_t t_21 = t_20 > 64 ? t_20 : 64;
v1->f22 = t_21;
}
tn_arr * t_22 = v1->f21;
int32_t t_23 = t_22->len;
if ((t_23 >= 65536)) {
tn_arr * t_24 = v1->f21;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16877879944, t_25, t_24->len);
int64_t t_26 = ((int64_t *)t_24->p)[t_25];
int64_t t_27 = f__tell_graph_pool(v0, 14, t_26, INT64_C(0));
tn_arr * t_28 = v1->f21;
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16877879945, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
tn_remove_at(t_28, t_29, 8);
}
tn_arr * t_31 = v1->f21;
tn_del_alive(t_31, 0, 16877879947);
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow_in(t_31, 8, ks);
((int64_t *)t_31->p)[t_31->len++] = v3;
return 1;
}
static inline uint8_t f_begin_graph_pool(S_graph_pool_Pool * v0, uint8_t v1) {
S_graph_pool_Source * v2;
int32_t v3;
S_graph_pool_Group * v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877879954, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 != INT64_C(0));
}
uint8_t t_6 = t_2;
if (!t_6) {
t_6 = (!v1);
}
if (t_6) {
uint8_t t_7 = f__say_graph_pool(v0, 5);
return t_7;
}
tn_arr * t_8 = v0->f16;
tn_arr * t_9 = t_8;
int32_t t_10 = t_9->len;
for (int64_t it_9 = 0; it_9 < t_10; it_9++) {
v2 = ((S_graph_pool_Source * *)t_9->p)[it_9];
uint8_t t_11 = v2->f4;
uint8_t t_12 = t_11;
if (t_12) {
int32_t t_13 = v2->f32;
t_12 = (t_13 >= 0);
}
if (t_12) {
v2->f35 = 1;
}
}


tn_ks = ks; tn_ksd = 0;
f__retire_graph_pool(v0);
int64_t t_14 = f__tell_graph_pool(v0, 18, INT64_C(0), INT64_C(0));
tn_arr * t_15 = v0->f0;
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16877879961, t_16, t_15->len);
((int64_t *)t_15->p)[t_16] = INT64_C(1);
tn_arr * t_17 = v0->f0;
int64_t t_18 = (int64_t)2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16877879962, t_18, t_17->len);
((int64_t *)t_17->p)[t_18] = INT64_C(0);
tn_arr * t_19 = v0->f0;
int64_t t_20 = (int64_t)3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16877879963, t_20, t_19->len);
((int64_t *)t_19->p)[t_20] = INT64_C(0);
tn_arr * t_21 = v0->f1;
int64_t t_22 = (int64_t)18;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16877879964, t_22, t_21->len);
((int64_t *)t_21->p)[t_22] = INT64_C(0);
tn_arr * t_23 = v0->f1;
int64_t t_24 = (int64_t)20;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16877879965, t_24, t_23->len);
((int64_t *)t_23->p)[t_24] = INT64_C(0);
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)19;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16877879966, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = INT64_C(0);
int64_t t_27 = f__tell_graph_pool(v0, 17, INT64_C(0), INT64_C(0));
tn_arr * t_28 = v0->f14;
int32_t t_29 = t_28->len;
int32_t t_30 = t_29;
{
for (v3 = 0; v3 < t_30; v3++) {
tn_arr * t_31 = v0->f14;
int64_t t_32 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16877879969, t_32, t_31->len);
S_graph_pool_Group * t_33 = ((S_graph_pool_Group * *)t_31->p)[t_32];
v4 = t_33;
v4->f2 = 0;
uint8_t t_34 = f__lives_graph_pool(v4);
if (t_34) {
int64_t t_35 = f__tell_graph_pool(v0, 16, ((int64_t)v3), INT64_C(0));
}
}

}

uint8_t t_36 = f__say_graph_pool(v0, 0);
return t_36;
}
static inline uint8_t f__has_own(S_graph_pool_Pool * v0) {
S_graph_pool_Group * v1;
tn_arr * t_1 = v0->f14;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) {
v1 = ((S_graph_pool_Group * *)t_2->p)[it_2];
uint8_t t_4 = v1->f4;
uint8_t t_5 = t_4;
if (t_5) {
uint8_t t_6 = f__lives_graph_pool(v1);
t_5 = t_6;
}
if (t_5) {
return 1;
}
}


return 0;
}
static void f__retire_graph_pool(S_graph_pool_Pool * v0) {
int32_t v1;
tn_arr * v2;
tn_arr * v3;
S_graph_pool_Effect * v4;
S_graph_pool_Source * v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_graph_pool_Group * v11;
int32_t v12;
S_graph_pool_Group * v13;
int32_t v14;
S_graph_pool_Group * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877879988, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
uint8_t t_5 = f__has_own(v0);
t_4 = t_5;
}
if (t_4) {
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16877879989, t_7, t_6->len);
((int64_t *)t_6->p)[t_7] = INT64_C(0);
tn_arr * t_8 = v0->f14;
int32_t t_9 = t_8->len;
v1 = t_9;
tn_arr * t_10 = tn_del_arr_fill(v1, &(uint8_t){ 0 }, 1, 5186, 16877879991);
v2 = t_10;
tn_arr * t_11 = tn_del_arr_fill(v1, &(uint8_t){ 0 }, 1, 5186, 16877879992);
v3 = t_11;
tn_arr * t_12 = v0->f12;
tn_arr * t_13 = t_12;
int32_t t_14 = t_13->len;
int64_t l_15 = v2->len; void *d_15 = (void *)v2->p;
for (int64_t it_13 = 0; it_13 < t_14; it_13++) {
v4 = ((S_graph_pool_Effect * *)t_13->p)[it_13];
int32_t t_16 = v4->f1;
if ((t_16 >= 0)) {
int32_t t_17 = v4->f1;
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_15, 0)) tn_panic(1, 16877879994, t_18, l_15);
((tn_u8 *)d_15)[t_18] = 1;
}
}


tn_arr * t_19 = v0->f16;
tn_arr * t_20 = t_19;
int32_t t_21 = t_20->len;
int64_t l_22 = v2->len; void *d_22 = (void *)v2->p;
int64_t l_23 = v3->len; void *d_23 = (void *)v3->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_24 = tn_mark();
int64_t dr_25 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_21; it_20++) { tn_release(m_24); tn_del_round(dr_25);
v5 = ((S_graph_pool_Source * *)t_20->p)[it_20];
uint8_t t_26 = v5->f4;
uint8_t t_27 = (!t_26);
if (!t_27) {
int32_t t_28 = v5->f8;
t_27 = (t_28 < 0);
}
if (t_27) {
continue;
}
int32_t t_29 = v5->f8;
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_22, 0)) tn_panic(1, 16877879998, t_30, l_22);
((tn_u8 *)d_22)[t_30] = 1;
int32_t t_31 = v5->f32;
if ((t_31 >= 0)) {
int32_t t_32 = v5->f32;
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_22, 0)) tn_panic(1, 16877879999, t_33, l_22);
((tn_u8 *)d_22)[t_33] = 1;
}
tn_arr * t_34 = v5->f33;
int32_t t_35 = t_34->len;
if ((t_35 == 0)) {
continue;
}
uint8_t t_36 = v5->f35;
if (t_36) {
tn_arr * t_37 = tn_del_arr_new((ks ? ks : &sv0), 0, 4, 5179, 16877880003);
v6 = t_37;
tn_arr * t_38 = v5->f33;
tn_arr * t_39 = t_38;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) {
v7 = ((int32_t *)t_39->p)[it_39];
uint8_t t_40 = f__is_group(v0, v7);
uint8_t t_41 = t_40;
if (t_41) {
tn_arr * t_42 = v0->f14;
int64_t t_43 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16877880005, t_43, t_42->len);
S_graph_pool_Group * t_44 = ((S_graph_pool_Group * *)t_42->p)[t_43];
uint8_t t_45 = t_44->f4;
t_41 = t_45;
}
uint8_t t_46 = t_41;
if (t_46) {
uint8_t t_47 = f__is_drained(v0, v7);
t_46 = t_47;
}
if ((!t_46)) {
tn_del_alive(v6, 0, 16877880005);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, (ks ? ks : &sv0));
((int32_t *)v6->p)[v6->len++] = v7;
}
}


v5->f33 = v6;
}
tn_arr * t_48 = v5->f33;
tn_arr * t_49 = t_48;
int32_t t_50 = t_49->len;
for (int64_t it_49 = 0; it_49 < t_50; it_49++) {
v8 = ((int32_t *)t_49->p)[it_49];
int64_t t_51 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_22, 0)) tn_panic(1, 16877880010, t_51, l_22);
((tn_u8 *)d_22)[t_51] = 1;
int64_t t_52 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_23, 0)) tn_panic(1, 16877880011, t_52, l_23);
((tn_u8 *)d_23)[t_52] = 1;
}


}
tn_release(m_24); tn_del_round(dr_25);
tn_side_exit(&sv0); tn_del_out(dr_25);
v9 = 0;
tn_arr * t_53 = v0->f14;
int32_t t_54 = t_53->len;
int32_t t_55 = t_54;
int64_t l_56 = v3->len; void *d_56 = (void *)v3->p;
int64_t l_57 = v2->len; void *d_57 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_55, l_56) && tn_fits(INT64_C(0), 0, t_55, l_57) && tn_counts_in(v9, INT64_C(1), 0, t_55), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_55; v10++) {
tn_arr * t_58 = v0->f14;
int64_t t_59 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16877880016, t_59, t_58->len);
S_graph_pool_Group * t_60 = ((S_graph_pool_Group * *)t_58->p)[t_59];
v11 = t_60;
uint8_t t_61 = v11->f4;
uint8_t t_62 = (!t_61);
if (!t_62) {
uint8_t t_63 = f__lives_graph_pool(v11);
t_62 = (!t_63);
}
uint8_t t_64 = t_62;
if (!t_64) {
uint8_t t_65 = ((tn_u8 *)d_56)[(int64_t)v10];
uint8_t t_66 = (!t_65);
if (t_66) {
uint8_t t_67 = ((tn_u8 *)d_57)[(int64_t)v10];
t_66 = t_67;
}
t_64 = t_66;
}
uint8_t t_68 = t_64;
if (!t_68) {
uint8_t t_69 = f__is_drained(v0, v10);
t_68 = t_69;
}
if (t_68) {
continue;
}
int32_t t_70 = v11->f6;
if ((t_70 < 30)) {
int32_t t_71 = v11->f6;
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(t_71, 1, &t_72), 0)) tn_panic(217, 16877880018, 0, 0);
v11->f6 = t_72;
}
int32_t t_73 = v11->f6;
uint8_t t_74 = (t_73 >= 30);
if (t_74) {
t_74 = (v9 < 4);
}
uint8_t t_75 = t_74;
if (t_75) {
int64_t t_76 = f__tell_graph_pool(v0, 20, ((int64_t)v10), INT64_C(0));
t_75 = (t_76 != INT64_C(0));
}
if (t_75) {
v11->f6 = 0;
v9 = (v9 + 1);
}
}
} else {
for (v10 = 0; v10 < t_55; v10++) {
tn_arr * t_77 = v0->f14;
int64_t t_78 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16877880016, t_78, t_77->len);
S_graph_pool_Group * t_79 = ((S_graph_pool_Group * *)t_77->p)[t_78];
v11 = t_79;
uint8_t t_80 = v11->f4;
uint8_t t_81 = (!t_80);
if (!t_81) {
uint8_t t_82 = f__lives_graph_pool(v11);
t_81 = (!t_82);
}
uint8_t t_83 = t_81;
if (!t_83) {
int64_t t_84 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_56, 0)) tn_panic(1, 16877880017, t_84, l_56);
uint8_t t_85 = ((tn_u8 *)d_56)[t_84];
uint8_t t_86 = (!t_85);
if (t_86) {
int64_t t_87 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_57, 0)) tn_panic(1, 16877880017, t_87, l_57);
uint8_t t_88 = ((tn_u8 *)d_57)[t_87];
t_86 = t_88;
}
t_83 = t_86;
}
uint8_t t_89 = t_83;
if (!t_89) {
uint8_t t_90 = f__is_drained(v0, v10);
t_89 = t_90;
}
if (t_89) {
continue;
}
int32_t t_91 = v11->f6;
if ((t_91 < 30)) {
int32_t t_92 = v11->f6;
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(t_92, 1, &t_93), 0)) tn_panic(217, 16877880018, 0, 0);
v11->f6 = t_93;
}
int32_t t_94 = v11->f6;
uint8_t t_95 = (t_94 >= 30);
if (t_95) {
t_95 = (v9 < 4);
}
uint8_t t_96 = t_95;
if (t_96) {
int64_t t_97 = f__tell_graph_pool(v0, 20, ((int64_t)v10), INT64_C(0));
t_96 = (t_97 != INT64_C(0));
}
if (t_96) {
v11->f6 = 0;
v9 = (v9 + 1);
}
}

}

tn_arr * t_98 = v0->f14;
int32_t t_99 = t_98->len;
int32_t t_100 = t_99;
int64_t l_101 = v2->len; void *d_101 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_100, l_101), 1), 1, 1.0)) {
for (v12 = 0; v12 < t_100; v12++) {
tn_arr * t_102 = v0->f14;
int64_t t_103 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)t_102->len, 0)) tn_panic(1, 16877880025, t_103, t_102->len);
S_graph_pool_Group * t_104 = ((S_graph_pool_Group * *)t_102->p)[t_103];
v13 = t_104;
uint8_t t_105 = f__lives_graph_pool(v13);
uint8_t t_106 = (!t_105);
if (!t_106) {
uint8_t t_107 = ((tn_u8 *)d_101)[(int64_t)v12];
t_106 = t_107;
}
uint8_t t_108 = t_106;
if (!t_108) {
uint8_t t_109 = v13->f4;
uint8_t t_110 = t_109;
if (t_110) {
uint8_t t_111 = f__is_drained(v0, v12);
t_110 = (!t_111);
}
t_108 = t_110;
}
if (t_108) {
continue;
}
v13->f1 = 1;
v13->f2 = 0;
int64_t t_112 = f__tell_graph_pool(v0, 21, ((int64_t)v12), INT64_C(0));
}
} else {
for (v12 = 0; v12 < t_100; v12++) {
tn_arr * t_113 = v0->f14;
int64_t t_114 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_113->len, 0)) tn_panic(1, 16877880025, t_114, t_113->len);
S_graph_pool_Group * t_115 = ((S_graph_pool_Group * *)t_113->p)[t_114];
v13 = t_115;
uint8_t t_116 = f__lives_graph_pool(v13);
uint8_t t_117 = (!t_116);
if (!t_117) {
int64_t t_118 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_101, 0)) tn_panic(1, 16877880026, t_118, l_101);
uint8_t t_119 = ((tn_u8 *)d_101)[t_118];
t_117 = t_119;
}
uint8_t t_120 = t_117;
if (!t_120) {
uint8_t t_121 = v13->f4;
uint8_t t_122 = t_121;
if (t_122) {
uint8_t t_123 = f__is_drained(v0, v12);
t_122 = (!t_123);
}
t_120 = t_122;
}
if (t_120) {
continue;
}
v13->f1 = 1;
v13->f2 = 0;
int64_t t_124 = f__tell_graph_pool(v0, 21, ((int64_t)v12), INT64_C(0));
}

}

tn_arr * t_125 = v0->f1;
int64_t t_126 = (int64_t)0;
int64_t t_127 = f__live_groups(v0);
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)t_125->len, 0)) tn_panic(1, 16877880031, t_126, t_125->len);
((int64_t *)t_125->p)[t_126] = t_127;
}
tn_arr * t_128 = v0->f0;
int64_t t_129 = (int64_t)5;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)t_128->len, 0)) tn_panic(1, 16877880033, t_129, t_128->len);
int64_t t_130 = ((int64_t *)t_128->p)[t_129];
if ((t_130 == INT64_C(0))) {
return;
}
tn_arr * t_131 = v0->f14;
int32_t t_132 = t_131->len;
int32_t t_133 = t_132;
{
for (v14 = 0; v14 < t_133; v14++) {
tn_arr * t_134 = v0->f14;
int64_t t_135 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)t_134->len, 0)) tn_panic(1, 16877880035, t_135, t_134->len);
S_graph_pool_Group * t_136 = ((S_graph_pool_Group * *)t_134->p)[t_135];
v15 = t_136;
uint8_t t_137 = v15->f1;
uint8_t t_138 = (!t_137);
if (!t_138) {
uint8_t t_139 = v15->f0;
t_138 = (!t_139);
}
if (t_138) {
continue;
}
int64_t t_140 = v15->f5;
if ((t_140 == INT64_C(0))) {
S_gpu_Gpu * t_141 = v0->f10;
int64_t t_142 = f_begin_retirement(t_141);
v15->f5 = t_142;
continue;
}
S_gpu_Gpu * t_143 = v0->f10;
int64_t t_144 = v15->f5;
int32_t t_145 = f_retirement(t_143, t_144);
if ((t_145 != 1)) {
continue;
}
S_gpu_Gpu * t_146 = v0->f10;
int64_t t_147 = v15->f5;
f_end_retirement(t_146, t_147, 0);
v15->f5 = INT64_C(0);
v15->f0 = 0;
int64_t t_148 = f__tell_graph_pool(v0, 22, ((int64_t)v14), INT64_C(0));
}

}

}
static inline uint8_t f__latch(uint8_t v0, int64_t v1, int64_t v2, int64_t v3) {
if ((v2 == INT64_C(0))) {
return 0;
}
uint8_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
int64_t t_3 = f_recovered_at(v2, v3);
t_1 = (v1 > t_3);
break;
}
default: {
t_1 = (v1 >= v2);
break;
}
}
return t_1;
}
static inline int64_t f__auto_budget(S_graph_pool_Pool * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
tn_arr * t_1 = v0->f5;
v2 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)7;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16877880058, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = INT64_C(0);
int64_t t_4 = (int64_t)3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880059, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if ((t_5 == INT64_C(0))) {
v0->f22 = 0;
v0->f23 = 0;
return v1;
}
v3 = v1;
int64_t t_6 = (int64_t)4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880065, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 > INT64_C(0))) {
int64_t t_8 = (int64_t)4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880065, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = t_9 < v3 ? t_9 : v3;
v3 = t_10;
}
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880066, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
int64_t t_13 = (v1 - t_12);
int64_t t_14 = INT64_C(0);
int64_t t_15 = t_14 > t_13 ? t_14 : t_13;
int64_t t_16 = t_15 < v3 ? t_15 : v3;
v3 = t_16;
uint8_t t_17 = v0->f22;
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)21;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16877880067, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
tn_arr * t_21 = v0->f1;
int64_t t_22 = (int64_t)22;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16877880067, t_22, t_21->len);
int64_t t_23 = ((int64_t *)t_21->p)[t_22];
int64_t t_24 = (int64_t)6;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880067, t_24, v2->len);
int64_t t_25 = ((int64_t *)v2->p)[t_24];
int64_t t_26 = (int64_t)8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880067, t_26, v2->len);
int64_t t_27 = ((int64_t *)v2->p)[t_26];
uint8_t t_28 = f__latch(t_17, (t_20 + t_23), t_25, t_27);
v0->f22 = t_28;
uint8_t t_29 = v0->f23;
int64_t t_30 = f__tell_graph_pool(v0, 19, INT64_C(0), INT64_C(0));
int64_t t_31 = (int64_t)7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880068, t_31, v2->len);
int64_t t_32 = ((int64_t *)v2->p)[t_31];
int64_t t_33 = (int64_t)8;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 16877880068, t_33, v2->len);
int64_t t_34 = ((int64_t *)v2->p)[t_33];
uint8_t t_35 = f__latch(t_29, t_30, t_32, t_34);
v0->f23 = t_35;
uint8_t t_36 = v0->f22;
uint8_t t_37 = t_36;
if (!t_37) {
uint8_t t_38 = v0->f23;
t_37 = t_38;
}
if (t_37) {
v3 = INT64_C(0);
}
tn_arr * t_39 = v0->f1;
int64_t t_40 = (int64_t)7;
uint8_t t_41 = v0->f22;
uint8_t t_42 = t_41;
if (!t_42) {
uint8_t t_43 = v0->f23;
t_42 = t_43;
}
uint8_t t_44 = t_42;
if (!t_44) {
t_44 = (v3 < v1);
}
int64_t t_45 = f_yes_gpu(t_44);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16877880070, t_40, t_39->len);
((int64_t *)t_39->p)[t_40] = t_45;
return v3;
}
static void f__tick_graph_pool(S_graph_pool_Pool * v0, float v1) {
int64_t v2;
int32_t v3;
int32_t v4;
int64_t v5;
int32_t v6;
int32_t v7;
S_graph_pool_Source * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f5;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877880078, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)18;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877880078, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
int64_t t_7 = (t_3 - t_6);
int64_t t_8 = INT64_C(0);
int64_t t_9 = t_8 > t_7 ? t_8 : t_7;
int64_t t_10 = f__auto_budget(v0, t_9);
v2 = t_10;
tn_arr * t_11 = v0->f1;
int64_t t_12 = (int64_t)8;
uint8_t t_13 = v0->f22;
int64_t t_14 = f_yes_gpu(t_13);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16877880079, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = t_14;
tn_arr * t_15 = v0->f1;
int64_t t_16 = (int64_t)9;
uint8_t t_17 = v0->f23;
int64_t t_18 = f_yes_gpu(t_17);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16877880080, t_16, t_15->len);
((int64_t *)t_15->p)[t_16] = t_18;
uint8_t t_19 = v0->f22;
uint8_t t_20 = t_19;
if (!t_20) {
uint8_t t_21 = v0->f23;
t_20 = t_21;
}
if (t_20) {
tn_arr * t_22 = v0->f1;
int64_t t_23 = (int64_t)10;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16877880081, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
((int64_t *)t_22->p)[t_23] = (t_24 + INT64_C(1));
}
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)6;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16877880082, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = v2;
tn_arr * t_27 = v0->f16;
int32_t t_28 = t_27->len;
v3 = t_28;
if ((v3 == 0)) {
return;
}
int32_t t_29 = v0->f21;
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 16877880086, 0, 0);
v4 = (t_29 % v3);
int32_t t_30 = (v4 + 1);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 16877880087, 0, 0);
v0->f21 = (t_30 % v3);
v5 = INT64_C(0);
int32_t t_31 = v3;
tn_side sv0; tn_side_enter(&sv0);
char *m_32 = tn_mark();
int64_t dr_33 = tn_del_in();
{
for (v6 = 0; v6 < t_31; v6++) { tn_release(m_32); tn_del_round(dr_33);
int32_t t_34;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_35), 0)) tn_panic(217, 16877880090, 0, 0);
uint8_t t_36 = (t_35 < v3);
switch (t_36) {
case INT64_C(1):
{
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_37), 0)) tn_panic(217, 16877880090, 0, 0);
t_34 = t_37;
break;
}
default: {
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_38), 0)) tn_panic(217, 16877880090, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_sub_overflow(t_38, v3, &t_39), 0)) tn_panic(217, 16877880090, 0, 0);
t_34 = t_39;
break;
}
}
v7 = t_34;
tn_arr * t_40 = v0->f16;
int64_t t_41 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16877880091, t_41, t_40->len);
S_graph_pool_Source * t_42 = ((S_graph_pool_Source * *)t_40->p)[t_41];
v8 = t_42;
uint8_t t_43 = v8->f4;
if ((!t_43)) {
continue;
}
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_44 = f__tick_source(v0, v8, v1, (v2 - v5));
v5 = (v5 + t_44);
S_vec3 t_45 = v8->f10;
v8->f11 = t_45;
}
tn_release(m_32); tn_del_round(dr_33);
}
tn_side_exit(&sv0); tn_del_out(dr_33);
}
static inline int64_t f__tick_source(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, float v2, int64_t v3) {
float v4;
float v5;
uint8_t v6;
float v7;
S_vec3 v8;
float v9;
double v10;
double v11;
int64_t v12;
int64_t v13;
float v14;
double v15;
double v16;
int64_t v17;
int64_t v18;
int64_t v19;
tn_arr * v20;
int32_t v21;
S_vec3 v22;
float v23;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1->f5;
uint8_t t_2 = t_1;
if (!t_2) {
uint8_t t_3 = v1->f9;
t_2 = (!t_3);
}
if (t_2) {
return INT64_C(0);
}
float t_4;
uint8_t t_5 = v1->f30;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
float t_7 = v1->f31.f0;
t_4 = t_7;
break;
}
default: {
float t_8 = v1->f14;
t_4 = t_8;
break;
}
}
v4 = t_4;
uint8_t t_9 = (v4 <= (0.0f));
if (t_9) {
float t_10 = v1->f15;
t_9 = (t_10 <= (0.0f));
}
if (t_9) {
return INT64_C(0);
}
v5 = v2;
float t_11 = v1->f16;
if (((uint8_t)tn_lt_f32((0.0f), t_11))) {
float t_12 = v1->f16;
float t_13 = v1->f20;
float t_14 = tn_max_f32((0.0f), (t_12 - t_13));
float t_15 = tn_min_f32(v2, t_14);
v5 = t_15;
float t_16 = v1->f16;
float t_17 = v1->f20;
float t_18 = tn_min_f32(t_16, (t_17 + v2));
v1->f20 = t_18;
}
float t_19 = v1->f16;
uint8_t t_20 = ((uint8_t)tn_lt_f32((0.0f), t_19));
if (t_20) {
float t_21 = v1->f20;
float t_22 = v1->f16;
t_20 = (t_21 >= t_22);
}
v6 = t_20;
if ((v5 <= (0.0f))) {
if (v6) {
v1->f5 = 1;
}
return INT64_C(0);
}
uint8_t t_23 = f__is_current(v0, v1);
if ((!t_23)) {
v1->f5 = 1;
return INT64_C(0);
}
float t_24;
uint8_t t_25 = ((uint8_t)tn_lt_f32((0.0f), v2));
switch (t_25) {
case INT64_C(1):
{
t_24 = (v5 / v2);
break;
}
default: {
t_24 = (0.0f);
break;
}
}
v7 = t_24;
S_vec3 t_26 = v1->f10;
S_vec3 t_27 = v1->f11;
S_vec3 t_28 = f_shader_sub_vec3_vec3(t_26, t_27);
S_vec3 t_29 = f_shader_mul_vec3_float(t_28, v7);
v8 = t_29;
float t_30 = v8.f0;
float t_31 = v8.f0;
float t_32 = v8.f1;
float t_33 = v8.f1;
float t_34 = v8.f2;
float t_35 = v8.f2;
float t_36 = sqrtf((((t_30 * t_31) + (t_32 * t_33)) + (t_34 * t_35)));
v9 = t_36;
uint8_t t_37 = f__number_graph_pool(v9);
if ((!t_37)) {
return INT64_C(0);
}
float t_38 = v1->f18;
v10 = (((double)t_38) + (((double)v5) * ((double)v4)));
double t_39 = floor(v10);
v11 = t_39;
double t_40 = tn_min_f64(v11, (4294967295.0));
int64_t t_41 = tn_f2i(t_40);
v12 = t_41;
v1->f18 = ((float)(v10 - v11));
v13 = v12;
float t_42 = v1->f19;
v14 = t_42;
v1->f19 = (0.0f);
float t_43 = v1->f15;
if (((uint8_t)tn_lt_f32((0.0f), t_43))) {
v15 = (((double)v14) + ((double)v9));
float t_44 = v1->f15;
v16 = ((double)t_44);
double t_45 = floor((v15 / v16));
double t_46 = tn_min_f64(t_45, (4294967295.0));
int64_t t_47 = tn_f2i(t_46);
v13 = (v13 + t_47);
double t_48 = f__rest_of_graph_pool(v15, v16);
v1->f19 = ((float)t_48);
}
int64_t t_49 = v1->f17;
tn_arr * t_50 = v0->f5;
int64_t t_51 = (int64_t)1;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16877880133, t_51, t_50->len);
int64_t t_52 = ((int64_t *)t_50->p)[t_51];
tn_arr * t_53 = v0->f1;
int64_t t_54 = (int64_t)18;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16877880133, t_54, t_53->len);
int64_t t_55 = ((int64_t *)t_53->p)[t_54];
int64_t t_56 = (t_52 - t_55);
int64_t t_57 = INT64_C(0);
int64_t t_58 = t_57 > t_56 ? t_57 : t_56;
int64_t t_59 = t_58 < t_49 ? t_58 : t_49;
v17 = t_59;
int64_t t_60 = INT64_C(0);
int64_t t_61 = t_60 > v3 ? t_60 : v3;
int64_t t_62 = t_61 < v17 ? t_61 : v17;
int64_t t_63 = t_62 < v13 ? t_62 : v13;
v18 = t_63;
tn_arr * t_64 = v0->f5;
int64_t t_65 = (int64_t)3;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16877880135, t_65, t_64->len);
int64_t t_66 = ((int64_t *)t_64->p)[t_65];
if ((t_66 != INT64_C(0))) {
tn_arr * t_67 = v0->f1;
int64_t t_68 = (int64_t)5;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 16877880135, t_68, t_67->len);
int64_t t_69 = ((int64_t *)t_67->p)[t_68];
int64_t t_70 = v17 < v13 ? v17 : v13;
((int64_t *)t_67->p)[t_68] = (t_69 + (t_70 - v18));
}
tn_arr * t_71 = v0->f1;
int64_t t_72 = (int64_t)4;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16877880136, t_72, t_71->len);
int64_t t_73 = ((int64_t *)t_71->p)[t_72];
((int64_t *)t_71->p)[t_72] = (t_73 + (v13 - v18));
v19 = INT64_C(0);
float t_74 = v1->f12.f0;
float t_75 = v1->f12.f1;
float t_76 = v1->f12.f2;
float t_77 = v1->f13.f0;
float t_78 = v1->f13.f1;
float t_79 = v1->f13.f2;
float t_80 = v1->f13.f3;
tn_arr * t_81 = tn_del_arr_new(0, 10, 4, 5182, 16877880138);
((float *)t_81->p)[0] = (0.0f);
((float *)t_81->p)[1] = (0.0f);
((float *)t_81->p)[2] = (0.0f);
((float *)t_81->p)[3] = t_74;
((float *)t_81->p)[4] = t_75;
((float *)t_81->p)[5] = t_76;
((float *)t_81->p)[6] = t_77;
((float *)t_81->p)[7] = t_78;
((float *)t_81->p)[8] = t_79;
((float *)t_81->p)[9] = t_80;
v20 = t_81;
if (__builtin_expect((int32_t)v18 != v18, 0)) tn_panic(17, 16877880139, v18, 4);
int32_t t_82 = ((int32_t)v18);
tn_side sv0; tn_side_enter(&sv0);
char *m_83 = tn_mark();
int64_t dr_84 = tn_del_in();
{
for (v21 = 0; v21 < t_82; v21++) { tn_release(m_83); tn_del_round(dr_84);
S_vec3 t_85 = v1->f10;
v22 = t_85;
uint8_t t_86 = (((int64_t)v21) >= v12);
if (t_86) {
float t_87 = v1->f15;
t_86 = ((uint8_t)tn_lt_f32((0.0f), t_87));
}
uint8_t t_88 = t_86;
if (t_88) {
t_88 = (v9 > (1e-6f));
}
if (t_88) {
float t_89 = v1->f15;
float t_90 = v1->f15;
v23 = ((t_89 - v14) + (((float)(((int64_t)v21) - v12)) * t_90));
S_vec3 t_91 = v1->f11;
float t_92 = f_shader_fn_clamp_float_float_float((v23 / v9), (0.0f), (1.0f));
S_vec3 t_93 = f_shader_mul_vec3_float(v8, t_92);
S_vec3 t_94 = f_shader_add_vec3_vec3(t_91, t_93);
v22 = t_94;
}
int64_t t_95 = (int64_t)0;
float t_96 = v22.f0;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v20->len, 0)) tn_panic(1, 16877880145, t_95, v20->len);
((float *)v20->p)[t_95] = t_96;
int64_t t_97 = (int64_t)1;
float t_98 = v22.f1;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v20->len, 0)) tn_panic(1, 16877880146, t_97, v20->len);
((float *)v20->p)[t_97] = t_98;
int64_t t_99 = (int64_t)2;
float t_100 = v22.f2;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v20->len, 0)) tn_panic(1, 16877880147, t_99, v20->len);
((float *)v20->p)[t_99] = t_100;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_101 = f_emit_graph_pool(v0, v1, v20);
if ((!t_101)) {
tn_arr * t_102 = v0->f1;
int64_t t_103 = (int64_t)4;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)t_102->len, 0)) tn_panic(1, 16877880149, t_103, t_102->len);
int64_t t_104 = ((int64_t *)t_102->p)[t_103];
((int64_t *)t_102->p)[t_103] = (t_104 + (v18 - ((int64_t)v21)));
break;
}
tn_arr * t_105 = v0->f1;
int64_t t_106 = (int64_t)3;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)t_105->len, 0)) tn_panic(1, 16877880152, t_106, t_105->len);
int64_t t_107 = ((int64_t *)t_105->p)[t_106];
((int64_t *)t_105->p)[t_106] = (t_107 + INT64_C(1));
v19 = (v19 + INT64_C(1));
}
tn_release(m_83); tn_del_round(dr_84);
}
tn_side_exit(&sv0); tn_del_out(dr_84);
if (v6) {
v1->f5 = 1;
}
return v19;
}
static inline uint8_t f_step_graph_pool(S_graph_pool_Pool * v0, float v1) {
uint8_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_graph_pool_Group * v8;
int32_t v9;
S_graph_pool_Group * v10;
int32_t v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877880162, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_2;
if (!t_6) {
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16877880162, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
t_6 = (t_9 != INT64_C(0));
}
uint8_t t_10 = t_6;
if (!t_10) {
uint8_t t_11 = (v1 >= (0.0f));
if (t_11) {
t_11 = (v1 <= (1.0f));
}
t_10 = (!t_11);
}
if (t_10) {
uint8_t t_12 = f__say_graph_pool(v0, 6);
return t_12;
}
tn_ks = ks; tn_ksd = 0;
f__tick_graph_pool(v0, v1);
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16877880164, t_14, t_13->len);
((int64_t *)t_13->p)[t_14] = INT64_C(1);
int64_t t_15 = f__tell_graph_pool(v0, 23, INT64_C(0), INT64_C(0));
v2 = 1;
v3 = 0;
tn_arr * t_16 = v0->f14;
int32_t t_17 = t_16->len;
v4 = t_17;
int32_t t_18;
uint8_t t_19 = (v4 > 0);
switch (t_19) {
case INT64_C(1):
{
int32_t t_20 = v0->f20;
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16877880170, 0, 0);
t_18 = (t_20 % v4);
break;
}
default: {
t_18 = 0;
break;
}
}
v5 = t_18;
if ((v4 > 0)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_21), 0)) tn_panic(217, 16877880171, 0, 0);
v0->f20 = (t_21 % v4);
}
int32_t t_22 = v4;
if (__builtin_expect(tn_counts_in(v3, INT64_C(1), 0, t_22), 1)) {
for (v6 = 0; v6 < t_22; v6++) {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v5, v6, &t_23), 0)) tn_panic(217, 16877880173, 0, 0);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16877880173, 0, 0);
v7 = (t_23 % v4);
tn_arr * t_24 = v0->f14;
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16877880174, t_25, t_24->len);
S_graph_pool_Group * t_26 = ((S_graph_pool_Group * *)t_24->p)[t_25];
v8 = t_26;
uint8_t t_27 = f__lives_graph_pool(v8);
uint8_t t_28 = t_27;
if (t_28) {
int64_t t_29 = f__tell_graph_pool(v0, 24, ((int64_t)v7), INT64_C(0));
t_28 = (t_29 != INT64_C(0));
}
v8->f2 = t_28;
uint8_t t_30 = f__lives_graph_pool(v8);
if ((!t_30)) {
continue;
}
uint8_t t_31 = v8->f2;
if ((!t_31)) {
v2 = 0;
} else {
uint8_t t_32 = ((uint8_t)tn_lt_f32((0.0f), v1));
if (t_32) {
t_32 = (v3 < 8);
}
uint8_t t_33 = t_32;
if (t_33) {
uint8_t t_34 = v8->f3;
t_33 = t_34;
}
uint8_t t_35 = t_33;
if (t_35) {
int64_t t_36 = f__tell_graph_pool(v0, 25, ((int64_t)v7), INT64_C(0));
t_35 = (t_36 != INT64_C(0));
}
if (t_35) {
v3 = (v3 + 1);
tn_arr * t_37 = v0->f1;
int64_t t_38 = (int64_t)13;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16877880181, t_38, t_37->len);
int64_t t_39 = ((int64_t *)t_37->p)[t_38];
((int64_t *)t_37->p)[t_38] = (t_39 + INT64_C(1));
}
}
}
} else {
for (v6 = 0; v6 < t_22; v6++) {
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v5, v6, &t_40), 0)) tn_panic(217, 16877880173, 0, 0);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 16877880173, 0, 0);
v7 = (t_40 % v4);
tn_arr * t_41 = v0->f14;
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16877880174, t_42, t_41->len);
S_graph_pool_Group * t_43 = ((S_graph_pool_Group * *)t_41->p)[t_42];
v8 = t_43;
uint8_t t_44 = f__lives_graph_pool(v8);
uint8_t t_45 = t_44;
if (t_45) {
int64_t t_46 = f__tell_graph_pool(v0, 24, ((int64_t)v7), INT64_C(0));
t_45 = (t_46 != INT64_C(0));
}
v8->f2 = t_45;
uint8_t t_47 = f__lives_graph_pool(v8);
if ((!t_47)) {
continue;
}
uint8_t t_48 = v8->f2;
if ((!t_48)) {
v2 = 0;
} else {
uint8_t t_49 = ((uint8_t)tn_lt_f32((0.0f), v1));
if (t_49) {
t_49 = (v3 < 8);
}
uint8_t t_50 = t_49;
if (t_50) {
uint8_t t_51 = v8->f3;
t_50 = t_51;
}
uint8_t t_52 = t_50;
if (t_52) {
int64_t t_53 = f__tell_graph_pool(v0, 25, ((int64_t)v7), INT64_C(0));
t_52 = (t_53 != INT64_C(0));
}
if (t_52) {
v3 = (v3 + 1);
tn_arr * t_54 = v0->f1;
int64_t t_55 = (int64_t)13;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 16877880181, t_55, t_54->len);
int64_t t_56 = ((int64_t *)t_54->p)[t_55];
((int64_t *)t_54->p)[t_55] = (t_56 + INT64_C(1));
}
}
}

}

tn_arr * t_57 = v0->f1;
int64_t t_58 = (int64_t)22;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16877880184, t_58, t_57->len);
((int64_t *)t_57->p)[t_58] = INT64_C(0);
tn_arr * t_59 = v0->f1;
int64_t t_60 = (int64_t)23;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 16877880185, t_60, t_59->len);
((int64_t *)t_59->p)[t_60] = INT64_C(0);
tn_arr * t_61 = v0->f14;
int32_t t_62 = t_61->len;
int32_t t_63 = t_62;
{
for (v9 = 0; v9 < t_63; v9++) {
tn_arr * t_64 = v0->f14;
int64_t t_65 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16877880187, t_65, t_64->len);
S_graph_pool_Group * t_66 = ((S_graph_pool_Group * *)t_64->p)[t_65];
v10 = t_66;
uint8_t t_67 = f__lives_graph_pool(v10);
if ((!t_67)) {
continue;
}
f__look_graph_pool(v0, v9);
tn_arr * t_68 = v0->f1;
int64_t t_69 = (int64_t)22;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 16877880190, t_69, t_68->len);
int64_t t_70 = ((int64_t *)t_68->p)[t_69];
tn_arr * t_71 = v0->f2;
int64_t t_72 = (int64_t)0;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16877880190, t_72, t_71->len);
int64_t t_73 = ((int64_t *)t_71->p)[t_72];
((int64_t *)t_68->p)[t_69] = (t_70 + t_73);
tn_arr * t_74 = v0->f1;
int64_t t_75 = (int64_t)23;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16877880191, t_75, t_74->len);
int64_t t_76 = ((int64_t *)t_74->p)[t_75];
tn_arr * t_77 = v0->f2;
int64_t t_78 = (int64_t)1;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16877880191, t_78, t_77->len);
int64_t t_79 = ((int64_t *)t_77->p)[t_78];
((int64_t *)t_74->p)[t_75] = (t_76 + t_79);
}

}

int64_t t_80 = f__tell_graph_pool(v0, 9, INT64_C(0), INT64_C(0));
int64_t t_81 = 24;
int64_t t_82 = INT64_C(0) + t_81;
tn_arr *r_83 = v0->f1; int64_t l_83 = r_83 ? r_83->len : 0; void *d_83 = r_83 ? r_83->p : 0;
int64_t t_84 = 8;
int64_t t_85 = INT64_C(0) + t_84;
tn_arr *r_86 = v0->f2; int64_t l_86 = r_86 ? r_86->len : 0; void *d_86 = r_86 ? r_86->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_82, 0, 5, l_83) && tn_fits(t_85, 0, 5, l_86), 1), 1, 1.0)) {
for (v11 = 0; v11 < 5; v11++) {
int64_t t_87 = ((int64_t)24 + (int64_t)v11);
int64_t t_88 = ((int64_t *)d_86)[((int64_t)8 + (int64_t)v11)];
((int64_t *)d_83)[t_87] = t_88;
}
} else {
for (v11 = 0; v11 < 5; v11++) {
tn_arr * t_89 = v0->f1;
int64_t t_90 = ((int64_t)24 + (int64_t)v11);
tn_arr * t_91 = v0->f2;
int64_t t_92 = ((int64_t)8 + (int64_t)v11);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_91->len, 0)) tn_panic(1, 16877880194, t_92, t_91->len);
int64_t t_93 = ((int64_t *)t_91->p)[t_92];
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 16877880194, t_90, t_89->len);
((int64_t *)t_89->p)[t_90] = t_93;
}

}

tn_arr * t_94 = v0->f1;
int64_t t_95 = (int64_t)23;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)t_94->len, 0)) tn_panic(1, 16877880195, t_95, t_94->len);
int64_t t_96 = ((int64_t *)t_94->p)[t_95];
tn_arr * t_97 = v0->f2;
int64_t t_98 = (int64_t)8;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 16877880195, t_98, t_97->len);
int64_t t_99 = ((int64_t *)t_97->p)[t_98];
((int64_t *)t_94->p)[t_95] = (t_96 + t_99);
tn_arr * t_100 = v0->f1;
int64_t t_101 = (int64_t)21;
tn_arr * t_102 = v0->f2;
int64_t t_103 = ((int64_t)8 + (int64_t)5);
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)t_102->len, 0)) tn_panic(1, 16877880196, t_103, t_102->len);
int64_t t_104 = ((int64_t *)t_102->p)[t_103];
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16877880196, t_101, t_100->len);
((int64_t *)t_100->p)[t_101] = t_104;
return v2;
}
static inline uint8_t f__is_plain_graph_pool(S_vec4 v0) {
float t_1 = v0.f0;
uint8_t t_2 = (t_1 == (1.0f));
if (t_2) {
float t_3 = v0.f1;
t_2 = (t_3 == (1.0f));
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f2;
t_4 = (t_5 == (1.0f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v0.f3;
t_6 = (t_7 == (1.0f));
}
return t_6;
}
static inline uint8_t f__owns_graph_pool(S_graph_pool_Source * v0, int32_t v1) {
uint8_t t_1 = v0->f4;
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v0->f8;
t_2 = (t_3 < 0);
}
if (t_2) {
return 0;
}
int32_t t_4 = v0->f8;
uint8_t t_5 = (t_4 == v1);
if (!t_5) {
int32_t t_6 = v0->f32;
t_5 = (t_6 == v1);
}
uint8_t t_7 = t_5;
if (!t_7) {
tn_arr * t_8 = v0->f33;
uint8_t t_9 = tn_index_i32(t_8, (int64_t)((int64_t)v1)) >= 0;
t_7 = t_9;
}
return t_7;
}
static tn_arr * f__groups_of(S_graph_pool_Source * v0) {
tn_arr * v1;
int32_t v2;
uint8_t t_1 = v0->f4;
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v0->f8;
t_2 = (t_3 < 0);
}
if (t_2) {
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5179, 16877880211);
return t_4;
}
int32_t t_5 = v0->f8;
tn_arr * t_6 = tn_del_arr_new(0, 1, 4, 5179, 16877880212);
((int32_t *)t_6->p)[0] = t_5;
v1 = t_6;
tn_arr * t_7 = v0->f33;
tn_arr * t_8 = t_7;
tn_side sv0; tn_side_enter(&sv0);
char *m_9 = tn_mark();
int64_t dr_10 = tn_del_in();
for (int64_t it_8 = 0; it_8 < t_8->len; it_8++) { tn_release(m_9); tn_del_round(dr_10);
v2 = ((int32_t *)t_8->p)[it_8];
uint8_t t_11 = tn_index_i32(v1, (int64_t)((int64_t)v2)) >= 0;
if (t_11) {
tn_arr * t_12 = tn_del_arr_new(&sv0, 0, 4, 5179, 16877880214);
tn_arr * t_13 = t_12;
tn_side_exit(&sv0);
tn_arr * t_14 = t_13;
tn_del_out(dr_10);
return t_14;
}
tn_del_alive(v1, 0, 16877880215);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, 4, &sv0);
((int32_t *)v1->p)[v1->len++] = v2;
}
tn_release(m_9); tn_del_round(dr_10);
tn_side_exit(&sv0); tn_del_out(dr_10);
int32_t t_15 = v0->f32;
if ((t_15 >= 0)) {
int32_t t_16 = v0->f32;
uint8_t t_17 = tn_index_i32(v1, (int64_t)((int64_t)t_16)) >= 0;
if (t_17) {
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 5179, 16877880218);
return t_18;
}
int32_t t_19 = v0->f32;
tn_del_alive(v1, 0, 16877880219);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_19;
}
tn_arr * t_20;
int32_t t_21 = v1->len;
uint8_t t_22 = (t_21 > (4 + 1));
switch (t_22) {
case INT64_C(1):
{
tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 5179, 16877880221);
t_20 = t_23;
break;
}
default: {
t_20 = v1;
break;
}
}
return t_20;
}
static inline uint8_t f__has_look_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
uint8_t v2;
tn_arr * v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
uint8_t t_2 = v1->f4;
uint8_t t_3 = (!t_2);
if (!t_3) {
uint8_t t_4 = v1->f26;
t_3 = (!t_4);
}
uint8_t t_5 = t_3;
if (!t_5) {
int32_t t_6 = v1->f8;
t_5 = (t_6 < 0);
}
uint8_t t_7 = t_5;
if (!t_7) {
int64_t t_8 = v1->f7;
t_7 = (t_8 == INT64_C(0));
}
uint8_t t_9 = t_7;
if (!t_9) {
int64_t t_10 = v1->f23;
t_9 = (t_10 == INT64_C(0));
}
uint8_t t_11 = t_9;
if (!t_11) {
int32_t t_12 = v1->f32;
uint8_t t_13 = (t_12 >= 0);
if (t_13) {
uint8_t t_14 = v1->f35;
t_13 = (!t_14);
}
t_11 = t_13;
}
uint8_t t_15 = t_11;
if (!t_15) {
uint8_t t_16 = f__is_current(v0, v1);
t_15 = (!t_16);
}
if (t_15) {
uint8_t t_17 = 0;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
v2 = 0;
tn_arr * t_18 = f__groups_of(v1);
v3 = t_18;
tn_arr * t_19 = v3;
int32_t t_20 = t_19->len;
for (int64_t it_19 = 0; it_19 < t_20; it_19++) {
v4 = ((int32_t *)t_19->p)[it_19];
uint8_t t_21 = f__is_group(v0, v4);
uint8_t t_22 = (!t_21);
if (!t_22) {
tn_arr * t_23 = v0->f14;
int64_t t_24 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16877880229, t_24, t_23->len);
S_graph_pool_Group * t_25 = ((S_graph_pool_Group * *)t_23->p)[t_24];
uint8_t t_26 = t_25->f2;
t_22 = (!t_26);
}
if (t_22) {
uint8_t t_27 = 0;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
f__look_graph_pool(v0, v4);
tn_arr * t_28 = v0->f2;
int64_t t_29 = (int64_t)3;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16877880231, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
if ((t_30 == INT64_C(0))) {
uint8_t t_31 = 0;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
tn_arr * t_32 = v0->f2;
int64_t t_33 = (int64_t)4;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16877880232, t_33, t_32->len);
int64_t t_34 = ((int64_t *)t_32->p)[t_33];
if ((t_34 != INT64_C(0))) {
v2 = 1;
}
}


uint8_t t_35 = v2;
tn_release(mark); tn_del_out(dr_1); return t_35;
}
static inline uint8_t f__set_look_graph_pool(S_graph_pool_Pool * v0, int32_t v1, int64_t v2, S_vec4 v3) {
S_graph_pool_Source * v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_graph_pool_Source * v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f16;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16877880238, t_3, t_2->len);
S_graph_pool_Source * t_4 = ((S_graph_pool_Source * *)t_2->p)[t_3];
v4 = t_4;
uint8_t t_5 = f__has_look_graph_pool(v0, v4);
if ((!t_5)) {
uint8_t t_6 = 0;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
uint8_t t_7 = f__is_plain_graph_pool(v3);
if ((!t_7)) {
tn_arr * t_8 = f__groups_of(v4);
tn_arr * t_9 = t_8;
int32_t t_10 = t_9->len;
for (int64_t it_9 = 0; it_9 < t_10; it_9++) {
v5 = ((int32_t *)t_9->p)[it_9];
v6 = 0;
tn_arr * t_11 = v0->f16;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
tn_arr *r_14 = v0->f16; int64_t l_14 = r_14 ? r_14->len : 0; void *d_14 = r_14 ? r_14->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_13, l_14) && tn_counts_in(v6, INT64_C(1), 0, t_13), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_13; v7++) {
S_graph_pool_Source * t_15 = ((S_graph_pool_Source * *)d_14)[(int64_t)v7];
v8 = t_15;
uint8_t t_16 = (v7 != v1);
if (t_16) {
uint8_t t_17 = f__owns_graph_pool(v8, v5);
t_16 = t_17;
}
uint8_t t_18 = t_16;
if (t_18) {
S_vec4 t_19 = v8->f25;
uint8_t t_20 = f__is_plain_graph_pool(t_19);
t_18 = (!t_20);
}
uint8_t t_21 = t_18;
if (t_21) {
uint8_t t_22 = f__is_current(v0, v8);
t_21 = t_22;
}
if (t_21) {
v6 = (v6 + 1);
}
}
} else {
for (v7 = 0; v7 < t_13; v7++) {
tn_arr * t_23 = v0->f16;
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16877880244, t_24, t_23->len);
S_graph_pool_Source * t_25 = ((S_graph_pool_Source * *)t_23->p)[t_24];
v8 = t_25;
uint8_t t_26 = (v7 != v1);
if (t_26) {
uint8_t t_27 = f__owns_graph_pool(v8, v5);
t_26 = t_27;
}
uint8_t t_28 = t_26;
if (t_28) {
S_vec4 t_29 = v8->f25;
uint8_t t_30 = f__is_plain_graph_pool(t_29);
t_28 = (!t_30);
}
uint8_t t_31 = t_28;
if (t_31) {
uint8_t t_32 = f__is_current(v0, v8);
t_31 = t_32;
}
if (t_31) {
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_33), 0)) tn_panic(217, 16877880245, 0, 0);
v6 = t_33;
}
}

}

if ((v6 >= 16)) {
uint8_t t_34 = 0;
tn_release(mark); tn_del_out(dr_1); return t_34;
}
}


}
int64_t t_35 = v4->f24;
if ((v2 != t_35)) {
uint8_t t_36 = 0;
tn_release(mark); tn_del_out(dr_1); return t_36;
}
v4->f25 = v3;
int64_t t_37 = v4->f24;
v4->f24 = (t_37 + INT64_C(1));
v4->f27 = 1;
uint8_t t_38 = 1;
tn_release(mark); tn_del_out(dr_1); return t_38;
}
static inline uint8_t f_is_shown_graph_pool(S_graph_pool_Pool * v0) {
S_graph_pool_Source * v1;
tn_arr * t_1 = v0->f16;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
for (int64_t it_2 = 0; it_2 < t_3; it_2++) {
v1 = ((S_graph_pool_Source * *)t_2->p)[it_2];
uint8_t t_4 = v1->f4;
uint8_t t_5 = t_4;
if (t_5) {
uint8_t t_6 = v1->f27;
t_5 = t_6;
}
if (t_5) {
return 0;
}
}


return 1;
}
static inline uint8_t f__paint_graph_pool(S_graph_pool_Pool * v0) {
uint8_t v1;
uint8_t v2;
tn_arr * v3;
int32_t v4;
S_graph_pool_Group * v5;
int32_t v6;
uint8_t v7;
uint8_t v8;
S_graph_pool_Source * v9;
int32_t v10;
int64_t v11;
S_graph_pool_Source * v12;
tn_arr * v13;
int32_t v14;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)20;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16877880265, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = INT64_C(0);
v1 = 1;
uint8_t t_4 = f_is_shown_graph_pool(v0);
v2 = (!t_4);
int32_t t_5;
uint8_t t_6 = v2;
switch (t_6) {
case INT64_C(1):
{
tn_arr * t_7 = v0->f14;
int32_t t_8 = t_7->len;
t_5 = t_8;
break;
}
default: {
t_5 = 0;
break;
}
}
tn_arr * t_9 = tn_del_arr_fill(t_5, &(uint8_t){ 0 }, 1, 5186, 16877880268);
v3 = t_9;
tn_arr * t_10 = v0->f14;
int32_t t_11 = t_10->len;
int32_t t_12 = t_11;
int64_t l_13 = v3->len; void *d_13 = (void *)v3->p;
{
for (v4 = 0; v4 < t_12; v4++) {
tn_arr * t_14 = v0->f14;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16877880270, t_15, t_14->len);
S_graph_pool_Group * t_16 = ((S_graph_pool_Group * *)t_14->p)[t_15];
v5 = t_16;
uint8_t t_17 = f__lives_graph_pool(v5);
uint8_t t_18 = (!t_17);
if (!t_18) {
uint8_t t_19 = v5->f2;
t_18 = (!t_19);
}
if (t_18) {
continue;
}
v6 = 0;
v7 = 0;
v8 = 1;
tn_arr * t_20 = v0->f16;
tn_arr * t_21 = t_20;
int32_t t_22 = t_21->len;
for (int64_t it_21 = 0; it_21 < t_22; it_21++) {
v9 = ((S_graph_pool_Source * *)t_21->p)[it_21];
uint8_t t_23 = f__owns_graph_pool(v9, v4);
uint8_t t_24 = (!t_23);
if (!t_24) {
uint8_t t_25 = f__is_current(v0, v9);
t_24 = (!t_25);
}
if (t_24) {
continue;
}
uint8_t t_26 = v9->f27;
if (t_26) {
v7 = 1;
}
S_vec4 t_27 = v9->f25;
uint8_t t_28 = f__is_plain_graph_pool(t_27);
if (t_28) {
continue;
}
if ((v6 >= 16)) {
v8 = 0;
continue;
}
tn_arr * t_29 = v0->f3;
int64_t t_30 = (int64_t)v6;
int64_t t_31 = v9->f7;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16877880283, t_30, t_29->len);
((int64_t *)t_29->p)[t_30] = t_31;
int64_t t_32 = v6;
int64_t t_33 = 4;
int64_t t_34 = t_32 * t_33;
int64_t t_35 = INT64_C(0) + t_34;
tn_arr *r_36 = v0->f6; int64_t l_36 = r_36 ? r_36->len : 0; void *d_36 = r_36 ? r_36->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_34 == (int32_t)t_34 && tn_fits(t_35, 0, 4, l_36), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_37 = (((int64_t)v6 * (int64_t)4) + (int64_t)v10);
S_vec4 t_38 = v9->f25;
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 0,1,2,3,0 } };
int64_t t_40 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)((tn_str *)&s_39)->len, 0)) tn_panic(1, 16877880284, t_40, ((tn_str *)&s_39)->len);
int32_t t_41 = (uint8_t)((tn_str *)&s_39)->d[t_40];
float t_42 = f_shader_at_vec4(t_38, t_41);
((float *)d_36)[t_37] = t_42;
}
} else {
for (v10 = 0; v10 < 4; v10++) {
tn_arr * t_43 = v0->f6;
int32_t t_44; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_44), 0)) tn_panic(217, 16877880284, 0, 0);
int64_t t_45 = ((int64_t)t_44 + (int64_t)v10);
S_vec4 t_46 = v9->f25;
static const struct { int32_t len; char d[5]; } s_47 = { 4, { 0,1,2,3,0 } };
int64_t t_48 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)((tn_str *)&s_47)->len, 0)) tn_panic(1, 16877880284, t_48, ((tn_str *)&s_47)->len);
int32_t t_49 = (uint8_t)((tn_str *)&s_47)->d[t_48];
float t_50 = f_shader_at_vec4(t_46, t_49);
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16877880284, t_45, t_43->len);
((float *)t_43->p)[t_45] = t_50;
}

}

v6 = (v6 + 1);
}


if ((!v8)) {
v1 = 0;
continue;
}
uint8_t t_51 = v7;
if (!t_51) {
t_51 = (v6 > 0);
}
if (t_51) {
f__look_graph_pool(v0, v4);
tn_arr * t_52 = v0->f2;
int64_t t_53 = (int64_t)5;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16877880294, t_53, t_52->len);
int64_t t_54 = ((int64_t *)t_52->p)[t_53];
if ((t_54 != INT64_C(0))) {
if (v2) {
int64_t t_55 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)l_13, 0)) tn_panic(1, 16877880295, t_55, l_13);
((tn_u8 *)d_13)[t_55] = 1;
}
continue;
}
}
int64_t t_56 = f__tell_graph_pool(v0, 27, ((int64_t)v4), ((int64_t)v6));
v11 = t_56;
tn_arr * t_57 = v0->f1;
int64_t t_58 = (int64_t)20;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16877880300, t_58, t_57->len);
int64_t t_59 = ((int64_t *)t_57->p)[t_58];
((int64_t *)t_57->p)[t_58] = (t_59 + v11);
if ((v11 == INT64_C(0))) {
uint8_t t_60 = v7;
if (!t_60) {
t_60 = (v6 > 0);
}
if (t_60) {
v1 = 0;
}
} else {
uint8_t t_61 = v2;
if (t_61) {
t_61 = v7;
}
if (t_61) {
int64_t t_62 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_13, 0)) tn_panic(1, 16877880303, t_62, l_13);
((tn_u8 *)d_13)[t_62] = 1;
}
}
}

}

if ((!v2)) {
uint8_t t_63 = v1;
tn_release(mark); tn_del_out(dr_1); return t_63;
}
tn_arr * t_64 = v0->f16;
tn_arr * t_65 = t_64;
int32_t t_66 = t_65->len;
int64_t l_67 = v3->len; void *d_67 = (void *)v3->p;
char *m_68 = tn_mark();
int64_t dr_69 = tn_del_in();
for (int64_t it_65 = 0; it_65 < t_66; it_65++) { tn_release(m_68); tn_del_round(dr_69);
v12 = ((S_graph_pool_Source * *)t_65->p)[it_65];
uint8_t t_70 = v12->f4;
uint8_t t_71 = (!t_70);
if (!t_71) {
uint8_t t_72 = v12->f27;
t_71 = (!t_72);
}
if (t_71) {
continue;
}
tn_arr * t_73 = f__groups_of(v12);
v13 = t_73;
uint8_t t_74 = f__is_current(v0, v12);
uint8_t t_75 = t_74;
if (t_75) {
int32_t t_76 = v13->len;
t_75 = (t_76 > 0);
}
uint8_t t_77 = t_75;
if (t_77) {
tn_arr *x_78 = v13;
int64_t n_78 = x_78->len;
int32_t *p_78 = x_78->p;
uint8_t t_78 = 1;
struct c_mesh_reduce_950 c_mesh_reduce_950 = { p_78, 0, v3 };
if (tn_par(w_mesh_reduce_856, &c_mesh_reduce_950, sizeof c_mesh_reduce_950, n_78, 7, 1)) {
t_78 = !tn_par_any();
} else {
for (int64_t i_78 = 0; i_78 < n_78; i_78++) {
v14 = p_78[i_78];
int32_t t_79 = v3->len;
uint8_t t_80 = (v14 < t_79);
if (t_80) {
int64_t t_81 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_67, 0)) tn_panic(1, 16877880309, t_81, l_67);
uint8_t t_82 = ((tn_u8 *)d_67)[t_81];
t_80 = t_82;
}
if (!t_80) { t_78 = 0; break; }
}
}
t_77 = t_78;
}
if (t_77) {
v12->f27 = 0;
} else {
v1 = 0;
}
}
tn_release(m_68); tn_del_round(dr_69);
 tn_del_out(dr_69);
uint8_t t_83 = v1;
if (t_83) {
uint8_t t_84 = f_is_shown_graph_pool(v0);
t_83 = t_84;
}
uint8_t t_85 = t_83;
tn_release(mark); tn_del_out(dr_1); return t_85;
}
static void f_draw_graph_pool(S_graph_pool_Pool * v0) {
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877880315, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_2;
if (!t_6) {
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16877880315, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
t_6 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_6;
if (!t_10) {
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16877880315, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
t_10 = (t_13 != INT64_C(0));
}
if (t_10) {
return;
}
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16877880316, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = INT64_C(1);
tn_arr * t_16 = v0->f1;
int64_t t_17 = (int64_t)19;
int64_t t_18 = f__tell_graph_pool(v0, 26, INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16877880317, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = t_18;
uint8_t t_19 = f__paint_graph_pool(v0);
}
static inline uint8_t f_redraw(S_graph_pool_Pool * v0) {
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877880323, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 != INT64_C(0));
}
if (t_2) {
return 0;
}
int64_t t_6 = f__tell_graph_pool(v0, 26, INT64_C(0), INT64_C(0));
uint8_t t_7 = f__paint_graph_pool(v0);
return t_7;
}
static inline S_vec3 f__births_of(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
S_graph_pool_Group * v2;
uint8_t t_1 = v1->f30;
if (t_1) {
S_vec3 t_2 = v1->f31;
return t_2;
}
tn_arr * t_3 = v0->f14;
int32_t t_4;
int32_t t_5 = v1->f32;
uint8_t t_6 = (t_5 >= 0);
switch (t_6) {
case INT64_C(1):
{
int32_t t_7 = v1->f32;
t_4 = t_7;
break;
}
default: {
int32_t t_8 = v1->f8;
t_4 = t_8;
break;
}
}
int64_t t_9 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16877880332, t_9, t_3->len);
S_graph_pool_Group * t_10 = ((S_graph_pool_Group * *)t_3->p)[t_9];
v2 = t_10;
float t_11 = v1->f14;
float t_12 = v2->f7;
float t_13 = v2->f8;
S_vec3 t_14 = f_shader_new_vec3_float_float_float(t_11, t_12, t_13);
return t_14;
}
static inline uint8_t f__has_births(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int32_t v2;
uint8_t t_1 = v1->f4;
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = v1->f5;
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1->f8;
t_4 = (t_5 < 0);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = v1->f9;
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = v1->f28;
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
int64_t t_11 = v1->f23;
t_10 = (t_11 == INT64_C(0));
}
uint8_t t_12 = t_10;
if (!t_12) {
uint8_t t_13 = f__is_current(v0, v1);
t_12 = (!t_13);
}
if (t_12) {
return 0;
}
int32_t t_14;
int32_t t_15 = v1->f32;
uint8_t t_16 = (t_15 >= 0);
switch (t_16) {
case INT64_C(1):
{
int32_t t_17 = v1->f32;
t_14 = t_17;
break;
}
default: {
int32_t t_18 = v1->f8;
t_14 = t_18;
break;
}
}
v2 = t_14;
uint8_t t_19 = f__is_group(v0, v2);
uint8_t t_20 = (!t_19);
if (!t_20) {
tn_arr * t_21 = v0->f14;
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16877880339, t_22, t_21->len);
S_graph_pool_Group * t_23 = ((S_graph_pool_Group * *)t_21->p)[t_22];
uint8_t t_24 = t_23->f2;
t_20 = (!t_24);
}
if (t_20) {
return 0;
}
f__look_graph_pool(v0, v2);
tn_arr * t_25 = v0->f2;
int64_t t_26 = (int64_t)2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16877880341, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
uint8_t t_28 = (t_27 != INT64_C(0));
if (t_28) {
S_vec3 t_29 = f__births_of(v0, v1);
uint8_t t_30 = f__is_valid_birth(t_29);
t_28 = t_30;
}
return t_28;
}
static inline uint8_t f__set_birth(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2, S_vec3 v3) {
S_vec3 v4;
uint8_t t_1 = f__has_births(v0, v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = v1->f29;
t_2 = (t_3 != v2);
}
if (t_2) {
return 0;
}
v1->f30 = 0;
S_vec3 t_4 = f__births_of(v0, v1);
v4 = t_4;
float t_5 = v3.f0;
float t_6 = v4.f0;
uint8_t t_7 = (t_5 == t_6);
if (t_7) {
float t_8 = v3.f1;
float t_9 = v4.f1;
t_7 = (t_8 == t_9);
}
uint8_t t_10 = t_7;
if (t_10) {
float t_11 = v3.f2;
float t_12 = v4.f2;
t_10 = (t_11 == t_12);
}
if ((!t_10)) {
v1->f30 = 1;
v1->f31 = v3;
}
int64_t t_13 = v1->f29;
v1->f29 = (t_13 + INT64_C(1));
return 1;
}
static inline int32_t f__flags_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int32_t t_1;
int32_t t_2 = v1->f32;
uint8_t t_3 = (t_2 >= 0);
switch (t_3) {
case INT64_C(1):
{
tn_arr * t_4 = v0->f14;
int32_t t_5 = v1->f32;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877880356, t_6, t_4->len);
S_graph_pool_Group * t_7 = ((S_graph_pool_Group * *)t_4->p)[t_6];
S_graph_pool_Rules * t_8 = t_7->f9;
int32_t t_9 = t_8->f0;
t_1 = t_9;
break;
}
default: {
tn_arr * t_10 = v0->f12;
int32_t t_11 = v1->f0;
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877880356, t_12, t_10->len);
S_graph_pool_Effect * t_13 = ((S_graph_pool_Effect * *)t_10->p)[t_12];
S_graph_pool_Rules * t_14 = t_13->f2;
int32_t t_15 = t_14->f0;
t_1 = t_15;
break;
}
}
return t_1;
}
static inline uint8_t f_can_add(int32_t v0, uint8_t v1) {
uint8_t t_1 = (v0 < 4);
if (t_1) {
int32_t t_2;
uint8_t t_3 = v1;
switch (t_3) {
case INT64_C(1):
{
t_2 = 1;
break;
}
default: {
t_2 = 0;
break;
}
}
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v0, t_2, &t_4), 0)) tn_panic(217, 16877880358, 0, 0);
t_1 = (t_4 < 4);
}
return t_1;
}
static inline uint8_t f__can_move(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
uint8_t t_1 = f__has_births(v0, v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = v1->f27;
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1->f32;
uint8_t t_6 = (t_5 >= 0);
if (t_6) {
uint8_t t_7 = v1->f35;
t_6 = (!t_7);
}
t_4 = t_6;
}
uint8_t t_8 = t_4;
if (!t_8) {
tn_arr * t_9 = v1->f33;
int32_t t_10 = t_9->len;
int32_t t_11 = v1->f32;
uint8_t t_12 = f_can_add(t_10, (t_11 >= 0));
t_8 = (!t_12);
}
if (t_8) {
return 0;
}
int32_t t_13 = v1->f32;
uint8_t t_14 = (t_13 < 0);
if (!t_14) {
tn_arr * t_15 = v0->f14;
int32_t t_16 = v1->f32;
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16877880362, t_17, t_15->len);
S_graph_pool_Group * t_18 = ((S_graph_pool_Group * *)t_15->p)[t_17];
uint8_t t_19 = t_18->f4;
t_14 = t_19;
}
uint8_t t_20 = t_14;
if (t_20) {
int32_t t_21 = f__flags_graph_pool(v0, v1);
t_20 = ((t_21 & 256) != 0);
}
return t_20;
}
static inline uint8_t f__is_base(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int32_t t_1 = f__flags_graph_pool(v0, v1);
return ((t_1 & 1024) == 0);
}
static inline uint8_t f__has_graph(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
uint8_t t_1 = f__can_move(v0, v1);
uint8_t t_2 = t_1;
if (t_2) {
int32_t t_3;
uint8_t t_4 = f__is_base(v0, v1);
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f12;
int32_t t_7 = v1->f0;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16877880368, t_8, t_6->len);
S_graph_pool_Effect * t_9 = ((S_graph_pool_Effect * *)t_6->p)[t_8];
S_graph_pool_Rules * t_10 = t_9->f2;
int32_t t_11 = t_10->f0;
t_3 = t_11;
break;
}
default: {
int32_t t_12 = f__flags_graph_pool(v0, v1);
t_3 = t_12;
break;
}
}
t_2 = ((t_3 & 3072) == 3072);
}
return t_2;
}
static inline uint8_t f__is_target(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2) {
uint8_t t_1 = f_is_blocked(v0);
if (t_1) {
return 0;
}
if ((v2 == INT64_C(0))) {
uint8_t t_2 = f__has_look_graph_pool(v0, v1);
return t_2;
}
if ((v2 == INT64_C(1))) {
uint8_t t_3 = f__has_births(v0, v1);
return t_3;
}
uint8_t t_4;
uint8_t t_5 = (v2 == INT64_C(2));
switch (t_5) {
case INT64_C(1):
{
uint8_t t_6 = f__can_move(v0, v1);
uint8_t t_7 = t_6;
if (t_7) {
int32_t t_8 = f__flags_graph_pool(v0, v1);
t_7 = ((t_8 & 512) != 0);
}
t_4 = t_7;
break;
}
default: {
uint8_t t_9 = f__has_graph(v0, v1);
t_4 = t_9;
break;
}
}
return t_4;
}
static inline int64_t f__targets_graph_pool(S_graph_pool_Pool * v0, int64_t v1, int64_t v2) {
tn_arr * v3;
int32_t v4;
S_graph_pool_Source * v5;
int32_t v6;
int64_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5179, 16877880384);
v3 = t_1;
tn_arr * t_2 = v0->f16;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v4 = 0; v4 < t_4; v4++) {
tn_arr * t_5 = v0->f16;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16877880386, t_6, t_5->len);
S_graph_pool_Source * t_7 = ((S_graph_pool_Source * *)t_5->p)[t_6];
v5 = t_7;
uint8_t t_8 = f__is_target(v0, v5, v1);
if (t_8) {
tn_del_alive(v3, 0, 16877880387);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = v4;
}
}

}

tn_arr *x_9 = v3;
int64_t n_9 = x_9->len;
int32_t *p_9 = x_9->p;
tn_arr *t_9 = tn_arr_new(n_9, 8, 16877880389);
int64_t *o_9 = t_9->p;
struct c_mesh_reduce_951 c_mesh_reduce_951 = { p_9, o_9, v0 };
if (tn_par(w_mesh_reduce_857, &c_mesh_reduce_951, sizeof c_mesh_reduce_951, n_9, 10, 0)) {
} else {
for (int64_t i_9 = 0; i_9 < n_9; i_9++) {
v6 = p_9[i_9];
tn_arr * t_10 = v0->f16;
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877880389, t_11, t_10->len);
S_graph_pool_Source * t_12 = ((S_graph_pool_Source * *)t_10->p)[t_11];
int64_t t_13 = t_12->f23;
o_9[i_9] = t_13;
}
}
tn_sort_keys(x_9, 4, t_9, 6);
int32_t t_14 = v3->len;
int64_t t_15 = ((int64_t)((int64_t)t_14));
int64_t t_16 = v2 < t_15 ? v2 : t_15;
v7 = t_16;
tn_arr * t_17 = v0->f9;
int32_t t_18 = t_17->len;
if ((v7 > ((int64_t)t_18))) {
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v7), 2, &t_19), 0)) tn_panic(217, 16877880392, 0, 0);
tn_arr * t_20 = tn_del_arr_fill(t_19, &(int64_t){ INT64_C(0) }, 8, 5183, 16877880392);
static const int32_t D_21[] = { 0, 2, 8, 0, 5183 };
tn_arr * t_22 = tn_keep_made(t_20, ks, D_21);
v0->f9 = t_22;
tn_arr * t_23 = v0->f0;
int64_t t_24 = (int64_t)19;
tn_arr * t_25 = v0->f9;
void * t_26 = f__long_at_graph_pool(t_25, INT64_C(0));
int64_t t_27 = f_address_gpu(t_26);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16877880393, t_24, t_23->len);
((int64_t *)t_23->p)[t_24] = t_27;
}
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 16877880395, v7, 4);
int32_t t_28 = ((int32_t)v7);
int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
tn_arr *r_30 = v0->f9; int64_t l_30 = r_30 ? r_30->len : 0; void *d_30 = r_30 ? r_30->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_28, l_30) && tn_fits(INT64_C(0), 0, t_28, l_29), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_28; v8++) {
int64_t t_31 = (int64_t)v8;
int32_t t_32 = ((int32_t *)d_29)[(int64_t)v8];
((int64_t *)d_30)[t_31] = ((int64_t)t_32);
}
} else {
for (v8 = 0; v8 < t_28; v8++) {
tn_arr * t_33 = v0->f9;
int64_t t_34 = (int64_t)v8;
int64_t t_35 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_29, 0)) tn_panic(1, 16877880395, t_35, l_29);
int32_t t_36 = ((int32_t *)d_29)[t_35];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16877880395, t_34, t_33->len);
((int64_t *)t_33->p)[t_34] = ((int64_t)t_36);
}

}

return v7;
}
static inline int64_t f__find_graph_pool(S_graph_pool_Pool * v0, int64_t v1, int64_t v2) {
int32_t v3;
S_graph_pool_Source * v4;
if ((v1 == INT64_C(0))) {
return INT64_C(-1);
}
tn_arr * t_1 = v0->f16;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) {
tn_arr * t_4 = v0->f16;
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877880402, t_5, t_4->len);
S_graph_pool_Source * t_6 = ((S_graph_pool_Source * *)t_4->p)[t_5];
v4 = t_6;
int64_t t_7 = v4->f23;
if ((t_7 == v1)) {
int64_t t_8;
uint8_t t_9 = (v2 < INT64_C(0));
if (!t_9) {
uint8_t t_10 = f__is_target(v0, v4, v2);
t_9 = t_10;
}
uint8_t t_11 = t_9;
switch (t_11) {
case INT64_C(1):
{
t_8 = ((int64_t)v3);
break;
}
default: {
t_8 = INT64_C(-1);
break;
}
}
return t_8;
}
}

}

return INT64_C(-1);
}
static void f__describe_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int32_t v2;
S_vec3 v3;
tn_arr * t_1 = v0->f4;
int64_t t_2 = (int64_t)0;
int64_t t_3 = v1->f23;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877880410, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = t_3;
tn_arr * t_4 = v0->f4;
int64_t t_5 = (int64_t)1;
int64_t t_6 = v1->f24;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16877880411, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = t_6;
tn_arr * t_7 = v0->f4;
int64_t t_8 = (int64_t)2;
int64_t t_9 = v1->f29;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16877880412, t_8, t_7->len);
((int64_t *)t_7->p)[t_8] = t_9;
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)3;
int64_t t_12 = v1->f34;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877880413, t_11, t_10->len);
((int64_t *)t_10->p)[t_11] = t_12;
tn_arr * t_13 = v0->f4;
int64_t t_14 = (int64_t)4;
int32_t t_15 = v1->f0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16877880414, t_14, t_13->len);
((int64_t *)t_13->p)[t_14] = ((int64_t)t_15);
tn_arr * t_16 = v0->f4;
int64_t t_17 = (int64_t)5;
int64_t t_18 = f__definition_graph_pool(v1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16877880415, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = t_18;
tn_arr * t_19 = v0->f4;
int64_t t_20 = (int64_t)6;
uint8_t t_21 = f__is_base(v0, v1);
int64_t t_22 = f_yes_gpu(t_21);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16877880416, t_20, t_19->len);
((int64_t *)t_19->p)[t_20] = t_22;
tn_arr *r_23 = v0->f7; int64_t l_23 = r_23 ? r_23->len : 0; void *d_23 = r_23 ? r_23->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_23), 1), 1, 1.0)) {
for (v2 = 0; v2 < 4; v2++) {
int64_t t_24 = (int64_t)v2;
S_vec4 t_25 = v1->f25;
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 0,1,2,3,0 } };
int64_t t_27 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)((tn_str *)&s_26)->len, 0)) tn_panic(1, 16877880417, t_27, ((tn_str *)&s_26)->len);
int32_t t_28 = (uint8_t)((tn_str *)&s_26)->d[t_27];
float t_29 = f_shader_at_vec4(t_25, t_28);
((float *)d_23)[t_24] = t_29;
}
} else {
for (v2 = 0; v2 < 4; v2++) {
tn_arr * t_30 = v0->f7;
int64_t t_31 = (int64_t)v2;
S_vec4 t_32 = v1->f25;
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 0,1,2,3,0 } };
int64_t t_34 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)((tn_str *)&s_33)->len, 0)) tn_panic(1, 16877880417, t_34, ((tn_str *)&s_33)->len);
int32_t t_35 = (uint8_t)((tn_str *)&s_33)->d[t_34];
float t_36 = f_shader_at_vec4(t_32, t_35);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16877880417, t_31, t_30->len);
((float *)t_30->p)[t_31] = t_36;
}

}

int32_t t_37 = v1->f8;
if ((t_37 < 0)) {
return;
}
S_vec3 t_38 = f__births_of(v0, v1);
v3 = t_38;
tn_arr * t_39 = v0->f7;
int64_t t_40 = (int64_t)4;
float t_41 = v3.f0;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16877880420, t_40, t_39->len);
((float *)t_39->p)[t_40] = t_41;
tn_arr * t_42 = v0->f7;
int64_t t_43 = (int64_t)5;
float t_44 = v3.f1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16877880421, t_43, t_42->len);
((float *)t_42->p)[t_43] = t_44;
tn_arr * t_45 = v0->f7;
int64_t t_46 = (int64_t)6;
float t_47 = v3.f2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16877880422, t_46, t_45->len);
((float *)t_45->p)[t_46] = t_47;
}
static inline uint8_t f__succeed(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int32_t v2, tn_arr * v3) {
int32_t v4;
int64_t t_1 = f__live_groups(v0);
tn_arr * t_2 = v0->f5;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16877880427, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if ((t_1 >= t_4)) {
uint8_t t_5 = f__say_graph_pool(v0, 14);
return t_5;
}
int32_t t_6 = f__free_group(v0);
v4 = t_6;
int64_t t_7 = f__tell_graph_pool(v0, 5, ((int64_t)v4), INT64_C(1));
if ((t_7 == INT64_C(0))) {
return 0;
}
S_graph_pool_Group * t_8 = f__group_graph_pool(v2, 1, v3);
f__put_group(v0, v4, t_8);
int32_t t_9 = v1->f32;
if ((t_9 >= 0)) {
tn_arr * t_10 = v1->f33;
int32_t t_11 = v1->f32;
tn_del_alive(t_10, 0, 16877880431);
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow(t_10, 4);
((int32_t *)t_10->p)[t_10->len++] = t_11;
}
tn_arr * t_12 = v1->f1;
v1->f36 = t_12;
tn_arr * t_13 = tn_arr_slice(v3, 0, (int64_t)8, 4, 5182, 16877880433);
v1->f1 = t_13;
v1->f32 = v4;
v1->f35 = 0;
int64_t t_14 = v1->f34;
v1->f34 = (t_14 + INT64_C(1));
int64_t t_15 = v1->f29;
v1->f29 = (t_15 + INT64_C(1));
tn_arr * t_16 = v0->f0;
int64_t t_17 = (int64_t)4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16877880438, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = INT64_C(1);
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16877880439, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
((int64_t *)t_18->p)[t_19] = (t_20 + INT64_C(1));
uint8_t t_21 = f__say_graph_pool(v0, 0);
return t_21;
}
static inline uint8_t f__take_back_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2) {
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877880444, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
uint8_t t_5 = f_is_blocked(v0);
t_4 = t_5;
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = v1->f4;
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
int32_t t_9 = v1->f32;
t_8 = (t_9 < 0);
}
uint8_t t_10 = t_8;
if (!t_10) {
uint8_t t_11 = v1->f35;
t_10 = t_11;
}
uint8_t t_12 = t_10;
if (!t_12) {
int64_t t_13 = v1->f34;
t_12 = (t_13 != v2);
}
if (t_12) {
return 0;
}
int32_t t_14 = v1->f32;
uint8_t t_15 = f__is_group(v0, t_14);
uint8_t t_16 = (!t_15);
if (!t_16) {
tn_arr * t_17 = v0->f14;
int32_t t_18 = v1->f32;
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16877880445, t_19, t_17->len);
S_graph_pool_Group * t_20 = ((S_graph_pool_Group * *)t_17->p)[t_19];
uint8_t t_21 = t_20->f4;
t_16 = (!t_21);
}
uint8_t t_22 = t_16;
if (!t_22) {
int32_t t_23 = v1->f32;
uint8_t t_24 = f__is_drained(v0, t_23);
t_22 = (!t_24);
}
if (t_22) {
return 0;
}
tn_arr * t_25 = v1->f33;
int32_t t_26 = t_25->len;
if ((t_26 == 0)) {
v1->f32 = (-1);
} else {
tn_arr * t_27 = v1->f33;
tn_arr * t_28 = v1->f33;
int32_t t_29 = t_28->len;
int64_t t_30 = ((int64_t)t_29 - (int64_t)1);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16877880447, t_30, t_27->len);
int32_t t_31 = ((int32_t *)t_27->p)[t_30];
v3 = t_31;
uint8_t t_32 = f__is_group(v0, v3);
uint8_t t_33 = (!t_32);
if (!t_33) {
tn_arr * t_34 = v0->f14;
int64_t t_35 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16877880448, t_35, t_34->len);
S_graph_pool_Group * t_36 = ((S_graph_pool_Group * *)t_34->p)[t_35];
uint8_t t_37 = t_36->f4;
t_33 = (!t_37);
}
if (t_33) {
return 0;
}
tn_arr * t_38 = v1->f33;
if (__builtin_expect(t_38->len == 0, 0)) tn_panic(4, 16877880449, 0, 0);
int32_t t_39 = ((int32_t *)t_38->p)[--t_38->len];
v1->f32 = t_39;
}
int32_t t_40 = v1->f32;
v1->f35 = (t_40 >= 0);
tn_arr * t_41 = v1->f36;
tn_arr * t_42 = tn_arr_copy(t_41, 4, 16877880452);
static const int32_t D_43[] = { 0, 2, 4, 0, 5182 };
tn_arr * t_44 = tn_keep_made(t_42, ks, D_43);
v1->f1 = t_44;
int64_t t_45 = v1->f34;
v1->f34 = (t_45 + INT64_C(1));
int64_t t_46 = v1->f29;
v1->f29 = (t_46 + INT64_C(1));
tn_arr * t_47 = v0->f0;
int64_t t_48 = (int64_t)4;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16877880455, t_48, t_47->len);
((int64_t *)t_47->p)[t_48] = INT64_C(1);
return 1;
}
static inline uint8_t f_reset_graph_pool(S_graph_pool_Pool * v0) {
tn_arr * v1;
int32_t v2;
S_graph_pool_Group * v3;
int32_t v4;
int32_t v5;
S_graph_pool_Source * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v1 = t_1;
int64_t t_2 = (int64_t)6;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880464, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
if ((t_3 == INT64_C(0))) {
tn_arr * t_4 = v0->f14;
int32_t t_5 = t_4->len;
tn_arr * t_6 = tn_del_arr_fill(t_5, &(uint8_t){ 0 }, 1, 5186, 16877880465);
static const int32_t D_7[] = { 0, 2, 1, 0, 5186 };
tn_arr * t_8 = tn_keep_made(t_6, ks, D_7);
v0->f15 = t_8;
int64_t t_9 = (int64_t)9;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880466, t_9, v1->len);
((int64_t *)v1->p)[t_9] = INT64_C(0);
}
int64_t t_10 = (int64_t)6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880468, t_10, v1->len);
((int64_t *)v1->p)[t_10] = INT64_C(1);
int64_t t_11 = (int64_t)8;
tn_arr * t_12 = v0->f14;
int32_t t_13 = t_12->len;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880469, t_11, v1->len);
((int64_t *)v1->p)[t_11] = ((int64_t)t_13);
int64_t t_14 = (int64_t)10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880470, t_14, v1->len);
((int64_t *)v1->p)[t_14] = INT64_C(4294967295);
int64_t t_15 = (int64_t)11;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880471, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
((int64_t *)v1->p)[t_15] = (t_16 + INT64_C(1));
int64_t t_17 = (int64_t)5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880472, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
uint8_t t_19 = (t_18 == INT64_C(0));
if (!t_19) {
S_gpu_Gpu * t_20 = v0->f10;
uint8_t t_21 = f_healthy_gpu(t_20);
t_19 = (!t_21);
}
if (t_19) {
int64_t t_22 = (int64_t)7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880473, t_22, v1->len);
((int64_t *)v1->p)[t_22] = INT64_C(1);
uint8_t t_23 = f__say_graph_pool(v0, 15);
return t_23;
}
int64_t t_24 = (int64_t)7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880476, t_24, v1->len);
int64_t t_25 = ((int64_t *)v1->p)[t_24];
if ((t_25 != INT64_C(0))) {
uint8_t t_26 = f__say_graph_pool(v0, 16);
return t_26;
}
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880477, t_27, v1->len);
int64_t t_28 = ((int64_t *)v1->p)[t_27];
uint8_t t_29 = (t_28 != INT64_C(0));
if (!t_29) {
S_gpu_Gpu * t_30 = v0->f10;
uint8_t t_31 = f_can_update_shared(t_30);
t_29 = (!t_31);
}
if (t_29) {
uint8_t t_32 = f__say_graph_pool(v0, 17);
return t_32;
}
tn_arr * t_33 = v0->f14;
int32_t t_34 = t_33->len;
int32_t t_35 = t_34;
int64_t l_36 = v1->len; void *d_36 = (void *)v1->p;
{
for (v2 = 0; v2 < t_35; v2++) {
tn_arr * t_37 = v0->f14;
int64_t t_38 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16877880479, t_38, t_37->len);
S_graph_pool_Group * t_39 = ((S_graph_pool_Group * *)t_37->p)[t_38];
v3 = t_39;
v3->f2 = 0;
tn_arr * t_40 = v0->f15;
int64_t t_41 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16877880481, t_41, t_40->len);
uint8_t t_42 = ((tn_u8 *)t_40->p)[t_41];
if (t_42) {
continue;
}
uint8_t t_43 = f__lives_graph_pool(v3);
uint8_t t_44 = t_43;
if (t_44) {
int64_t t_45 = (int64_t)9;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_36, 0)) tn_panic(1, 16877880482, t_45, l_36);
int64_t t_46 = ((int64_t *)d_36)[t_45];
int64_t t_47 = f__tell_graph_pool(v0, 28, ((int64_t)v2), t_46);
t_44 = (t_47 == INT64_C(0));
}
if (t_44) {
int64_t t_48 = (int64_t)10;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_36, 0)) tn_panic(1, 16877880483, t_48, l_36);
((int64_t *)d_36)[t_48] = ((int64_t)v2);
return 0;
}
tn_arr * t_49 = v0->f15;
int64_t t_50 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16877880486, t_50, t_49->len);
((tn_u8 *)t_49->p)[t_50] = 1;
int64_t t_51 = (int64_t)9;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_36, 0)) tn_panic(1, 16877880487, t_51, l_36);
int64_t t_52 = ((int64_t *)d_36)[t_51];
((int64_t *)d_36)[t_51] = (t_52 + INT64_C(1));
}

}

int64_t t_53 = f__tell_graph_pool(v0, 29, INT64_C(0), INT64_C(0));
tn_arr * t_54 = tn_del_arr_new(0, 6, 4, 5179, 16877880490);
((int32_t *)t_54->p)[0] = 18;
((int32_t *)t_54->p)[1] = 20;
((int32_t *)t_54->p)[2] = 19;
((int32_t *)t_54->p)[3] = 21;
((int32_t *)t_54->p)[4] = 22;
((int32_t *)t_54->p)[5] = 2;
tn_arr * t_55 = t_54;
int32_t t_56 = t_55->len;
for (int64_t it_55 = 0; it_55 < t_56; it_55++) {
v4 = ((int32_t *)t_55->p)[it_55];
tn_arr * t_57 = v0->f1;
int64_t t_58 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16877880490, t_58, t_57->len);
((int64_t *)t_57->p)[t_58] = INT64_C(0);
}


tn_arr * t_59 = v0->f16;
int32_t t_60 = t_59->len;
int32_t t_61 = t_60;
tn_side sv0; tn_side_enter(&sv0);
char *m_62 = tn_mark();
int64_t dr_63 = tn_del_in();
{
for (v5 = 0; v5 < t_61; v5++) { tn_release(m_62); tn_del_round(dr_63);
tn_arr * t_64 = v0->f16;
int64_t t_65 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16877880492, t_65, t_64->len);
S_graph_pool_Source * t_66 = ((S_graph_pool_Source * *)t_64->p)[t_65];
v6 = t_66;
uint8_t t_67 = v6->f4;
if (t_67) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__drop_graph_pool(v0, v5);
}
}
tn_release(m_62); tn_del_round(dr_63);
}
tn_side_exit(&sv0); tn_del_out(dr_63);
int64_t t_68 = (int64_t)4;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880495, t_68, v1->len);
((int64_t *)v1->p)[t_68] = INT64_C(1);
int64_t t_69 = (int64_t)6;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v1->len, 0)) tn_panic(1, 16877880496, t_69, v1->len);
((int64_t *)v1->p)[t_69] = INT64_C(0);
uint8_t t_70 = f__say_graph_pool(v0, 0);
return t_70;
}
static inline int64_t f_operate_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
void * v6;
int64_t v7;
int32_t v8;
if ((v1 == 0)) {
tn_arr * t_1;
uint8_t t_2 = (v3 == INT64_C(0));
switch (t_2) {
case INT64_C(1):
{
tn_arr * t_3 = v0->f0;
t_1 = t_3;
break;
}
default: {
tn_arr * t_4 = v0->f1;
t_1 = t_4;
break;
}
}
void * t_5 = f__long_at_graph_pool(t_1, INT64_C(0));
int64_t t_6 = f_address_gpu(t_5);
return t_6;
}
S_gpu_Gpu * t_7 = v0->f10;
void * t_8 = t_7->f0;
v6 = t_8;
S_gpu_Gpu * t_9 = v0->f10;
t_9->f0 = v2;
v7 = INT64_C(0);
if ((v1 == 1)) {
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16877880511, v3, 4);
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16877880511, v4, 4);
tn_arr * t_10 = f__definition_at(v5);
uint8_t t_11 = f_define_graph_pool(v0, ((int32_t)v3), ((int32_t)v4), t_10);
int64_t t_12 = f_yes_gpu(t_11);
v7 = t_12;
} else {
if ((v1 == 34)) {
tn_arr * t_13 = v0->f16;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16877880513, v3, 4);
int64_t t_14 = (int64_t)((int32_t)v3);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16877880513, t_14, t_13->len);
S_graph_pool_Source * t_15 = ((S_graph_pool_Source * *)t_13->p)[t_14];
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16877880513, v4, 4);
tn_arr * t_16 = f__definition_at(v5);
uint8_t t_17 = f__succeed(v0, t_15, ((int32_t)v4), t_16);
int64_t t_18 = f_yes_gpu(t_17);
v7 = t_18;
} else {
tn_side sv0; tn_side_enter(&sv0);
char *m_19 = tn_mark();
int64_t dr_20 = tn_del_in();
{
for (v8 = 0; v8 < 1; v8++) { tn_release(m_19); tn_del_round(dr_20);
tn_ks = &sv0; tn_ksd = 0;
int64_t t_21 = f__work_graph_pool(v0, v1, v3, v4, v5);
v7 = t_21;
}
tn_release(m_19); tn_del_round(dr_20);
}
tn_side_exit(&sv0); tn_del_out(dr_20);
}
}
S_gpu_Gpu * t_22 = v0->f10;
t_22->f0 = v6;
return v7;
}
static tn_arr * f__floats_graph_pool(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(float){ (0.0f) }, 4, 5182, 16877880522);
v2 = t_1;
void * t_2 = f__float_at_graph_pool(v2, INT64_C(0));
f__bring_graph_pool(t_2, v0, (INT64_C(4) * ((int64_t)((int64_t)v1))));
return v2;
}
static tn_arr * f__definition_at(void * v0) {
tn_arr * t_1 = f__floats_graph_pool(v0, 11);
int64_t t_2 = ((int64_t)11 - (int64_t)1);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16877880529, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
int32_t t_4 = tn_f2i32(t_3);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(3, t_4, &t_5), 0)) tn_panic(217, 16877880529, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(11, t_5, &t_6), 0)) tn_panic(217, 16877880529, 0, 0);
tn_arr * t_7 = f__floats_graph_pool(v0, t_6);
return t_7;
}
static inline int64_t f__work_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
tn_arr * v5;
tn_arr * v6;
S_graph_pool_Group * v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
break;
}
case INT64_C(2):
{
tn_arr * t_2 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880534, v2, 4);
int64_t t_3 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16877880534, t_3, t_2->len);
S_graph_pool_Effect * t_4 = ((S_graph_pool_Effect * *)t_2->p)[t_3];
S_graph_pool_Rules * t_5 = t_4->f2;
int32_t t_6 = t_5->f0;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16877880534, v3, 4);
t_5->f0 = (t_6 | ((int32_t)v3));
break;
}
case INT64_C(3):
{
tn_arr * t_7 = tn_del_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 5183, 16877880536);
v5 = t_7;
void * t_8 = f__long_at_graph_pool(v5, INT64_C(0));
f__bring_graph_pool(t_8, v4, INT64_C(48));
uint8_t t_9 = f_shed(v0, v5);
int64_t t_10 = f_yes_gpu(t_9);
return t_10;
break;
}
case INT64_C(4):
{
tn_arr * t_11 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880540, v2, 4);
int64_t t_12 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16877880540, t_12, t_11->len);
S_graph_pool_Effect * t_13 = ((S_graph_pool_Effect * *)t_11->p)[t_12];
tn_arr * t_14 = t_13->f3;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16877880540, v3, 4);
int64_t t_15 = (int64_t)((int32_t)v3);
tn_arr * t_16 = f__floats_graph_pool(v4, 1);
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16877880540, t_17, t_16->len);
float t_18 = ((float *)t_16->p)[t_17];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16877880540, t_15, t_14->len);
((float *)t_14->p)[t_15] = t_18;
break;
}
case INT64_C(5):
{
tn_arr * t_19 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880541, v2, 4);
int64_t t_20 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16877880541, t_20, t_19->len);
S_graph_pool_Effect * t_21 = ((S_graph_pool_Effect * *)t_19->p)[t_20];
tn_arr * t_22 = t_21->f3;
void * t_23 = f__float_at_graph_pool(t_22, INT64_C(0));
f__bring_graph_pool(t_23, v4, INT64_C(32));
break;
}
case INT64_C(6):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880542, v2, 4);
tn_ks = ks; tn_ksd = 0;
int64_t t_24 = f_make_source(v0, ((int32_t)v2));
return t_24;
break;
}
case INT64_C(22):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880543, v2, 4);
tn_arr * t_25 = f__floats_graph_pool(v4, 10);
tn_arr * t_26;
uint8_t t_27 = (v3 != INT64_C(0));
switch (t_27) {
case INT64_C(1):
{
tn_arr * t_28 = f__floats_graph_pool(v4, 18);
tn_arr * t_29 = tn_arr_slice(t_28, 10, (int64_t)18, 4, 5182, 16877880543);
t_26 = t_29;
break;
}
default: {
tn_arr * t_30 = tn_del_arr_new(0, 0, 4, 5182, 16877880543);
t_26 = t_30;
break;
}
}
uint8_t t_31 = f__burst_graph_pool(v0, ((int32_t)v2), t_25, t_26, ((tn_enum *)&tags[1]));
int64_t t_32 = f_yes_gpu(t_31);
return t_32;
break;
}
case INT64_C(23):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_33 = f_begin_graph_pool(v0, (v2 != INT64_C(0)));
int64_t t_34 = f_yes_gpu(t_33);
return t_34;
break;
}
case INT64_C(24):
{
tn_arr * t_35 = f__floats_graph_pool(v4, 1);
int64_t t_36 = (int64_t)0;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16877880545, t_36, t_35->len);
float t_37 = ((float *)t_35->p)[t_36];
tn_ks = ks; tn_ksd = 0;
uint8_t t_38 = f_step_graph_pool(v0, t_37);
int64_t t_39 = f_yes_gpu(t_38);
return t_39;
break;
}
case INT64_C(25):
{
f_draw_graph_pool(v0);
break;
}
case INT64_C(26):
{
uint8_t t_40 = f_redraw(v0);
int64_t t_41 = f_yes_gpu(t_40);
return t_41;
break;
}
case INT64_C(27):
{
tn_arr * t_42 = v0->f0;
int64_t t_43 = (int64_t)1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16877880549, t_43, t_42->len);
((int64_t *)t_42->p)[t_43] = INT64_C(0);
tn_arr * t_44 = v0->f0;
int64_t t_45 = (int64_t)2;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 16877880550, t_45, t_44->len);
((int64_t *)t_44->p)[t_45] = INT64_C(0);
tn_arr * t_46 = v0->f0;
int64_t t_47 = (int64_t)3;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 16877880551, t_47, t_46->len);
((int64_t *)t_46->p)[t_47] = INT64_C(0);
break;
}
case INT64_C(28):
{
tn_ks = ks; tn_ksd = 0;
int64_t t_48 = f__targets_graph_pool(v0, v2, v3);
return t_48;
break;
}
case INT64_C(29):
{
int64_t t_49 = f__find_graph_pool(v0, v2, v3);
return t_49;
break;
}
case INT64_C(30):
{
tn_arr * t_50 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880555, v2, 4);
int64_t t_51 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16877880555, t_51, t_50->len);
S_graph_pool_Source * t_52 = ((S_graph_pool_Source * *)t_50->p)[t_51];
f__describe_graph_pool(v0, t_52);
break;
}
case INT64_C(31):
{
tn_arr * t_53 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880556, v2, 4);
int64_t t_54 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 16877880556, t_54, t_53->len);
S_graph_pool_Source * t_55 = ((S_graph_pool_Source * *)t_53->p)[t_54];
tn_arr * t_56 = t_55->f1;
void * t_57 = f__float_at_graph_pool(t_56, INT64_C(0));
f__bring_graph_pool(v4, t_57, INT64_C(32));
break;
}
case INT64_C(32):
{
tn_arr * t_58 = f__floats_graph_pool(v4, 4);
v6 = t_58;
uint8_t t_59 = f_is_blocked(v0);
uint8_t t_60 = (!t_59);
if (t_60) {
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880559, v2, 4);
int64_t t_61 = (int64_t)0;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v6->len, 0)) tn_panic(1, 16877880559, t_61, v6->len);
float t_62 = ((float *)v6->p)[t_61];
int64_t t_63 = (int64_t)1;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v6->len, 0)) tn_panic(1, 16877880559, t_63, v6->len);
float t_64 = ((float *)v6->p)[t_63];
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v6->len, 0)) tn_panic(1, 16877880559, t_65, v6->len);
float t_66 = ((float *)v6->p)[t_65];
int64_t t_67 = (int64_t)3;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v6->len, 0)) tn_panic(1, 16877880559, t_67, v6->len);
float t_68 = ((float *)v6->p)[t_67];
S_vec4 t_69 = f_shader_new_vec4_float_float_float_float(t_62, t_64, t_66, t_68);
uint8_t t_70 = f__set_look_graph_pool(v0, ((int32_t)v2), v3, t_69);
t_60 = t_70;
}
int64_t t_71 = f_yes_gpu(t_60);
return t_71;
break;
}
case INT64_C(33):
{
uint8_t t_72 = f_is_blocked(v0);
uint8_t t_73 = (!t_72);
if (t_73) {
tn_arr * t_74 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880561, v2, 4);
int64_t t_75 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16877880561, t_75, t_74->len);
S_graph_pool_Source * t_76 = ((S_graph_pool_Source * *)t_74->p)[t_75];
tn_arr * t_77 = f__floats_graph_pool(v4, 3);
S_vec3 t_78 = f__place_graph_pool(t_77, 0);
uint8_t t_79 = f__set_birth(v0, t_76, v3, t_78);
t_73 = t_79;
}
int64_t t_80 = f_yes_gpu(t_73);
return t_80;
break;
}
case INT64_C(35):
{
tn_arr * t_81 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880562, v2, 4);
int64_t t_82 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_81->len, 0)) tn_panic(1, 16877880562, t_82, t_81->len);
S_graph_pool_Source * t_83 = ((S_graph_pool_Source * *)t_81->p)[t_82];
tn_ks = ks; tn_ksd = 0;
uint8_t t_84 = f__take_back_graph_pool(v0, t_83, v3);
int64_t t_85 = f_yes_gpu(t_84);
return t_85;
break;
}
case INT64_C(36):
{
uint8_t t_86 = f_is_shown_graph_pool(v0);
int64_t t_87 = f_yes_gpu(t_86);
return t_87;
break;
}
case INT64_C(37):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_88 = f_reset_graph_pool(v0);
int64_t t_89 = f_yes_gpu(t_88);
return t_89;
break;
}
case INT64_C(38):
{
uint8_t t_90 = (v2 < INT64_C(0));
if (!t_90) {
tn_arr * t_91 = v0->f14;
int32_t t_92 = t_91->len;
t_90 = (v2 >= ((int64_t)t_92));
}
if (t_90) {
return INT64_C(0);
}
tn_arr * t_93 = v0->f14;
int64_t t_94 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_93->len, 0)) tn_panic(1, 16877880567, t_94, t_93->len);
S_graph_pool_Group * t_95 = ((S_graph_pool_Group * *)t_93->p)[t_94];
v7 = t_95;
uint8_t t_96 = f__lives_graph_pool(v7);
int64_t t_97 = f_yes_gpu(t_96);
uint8_t t_98 = v7->f2;
int64_t t_99 = f_yes_gpu(t_98);
tn_arr * t_100 = v0->f15;
int32_t t_101 = t_100->len;
uint8_t t_102 = (v2 < ((int64_t)t_101));
if (t_102) {
tn_arr * t_103 = v0->f15;
int64_t t_104 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16877880568, t_104, t_103->len);
uint8_t t_105 = ((tn_u8 *)t_103->p)[t_104];
t_102 = t_105;
}
int64_t t_106 = f_yes_gpu(t_102);
return ((t_97 + (INT64_C(2) * t_99)) + (INT64_C(4) * t_106));
break;
}
case INT64_C(39):
{
tn_arr * t_107 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16877880570, v2, 4);
int64_t t_108 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)t_107->len, 0)) tn_panic(1, 16877880570, t_108, t_107->len);
S_graph_pool_Effect * t_109 = ((S_graph_pool_Effect * *)t_107->p)[t_108];
int32_t t_110 = t_109->f1;
uint8_t t_111 = f__can_kill(v0, t_110);
int64_t t_112 = f_yes_gpu(t_111);
return t_112;
break;
}
case INT64_C(40):
{
tn_arr * t_113 = v0->f1;
int64_t t_114 = (int64_t)14;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_113->len, 0)) tn_panic(1, 16877880572, t_114, t_113->len);
int64_t t_115 = ((int64_t *)t_113->p)[t_114];
((int64_t *)t_113->p)[t_114] = (t_115 + v2);
tn_arr * t_116 = v0->f1;
int64_t t_117 = (int64_t)15;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)t_116->len, 0)) tn_panic(1, 16877880573, t_117, t_116->len);
int64_t t_118 = ((int64_t *)t_116->p)[t_117];
((int64_t *)t_116->p)[t_117] = (t_118 + v3);
break;
}
default: {
tn_ks = ks; tn_ksd = 0;
int64_t t_119 = f__work_source(v0, v1, v2, v3, v4);
return t_119;
break;
}
}
return INT64_C(1);
}
static inline int64_t f__work_source(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
S_graph_pool_Source * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_enum * t_1 = f__source_graph_pool(v0, v2, v3);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_c50cc20c *)t_2)->f0;
#else
v5 = ((V_e04f0ede *)t_2)->f0;
#endif
tn_ks = ks; tn_ksd = 0;
int64_t t_3 = f__with_source_graph_pool(v0, v5, v1, v2, v4);
return t_3;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
int64_t t_4;
uint8_t t_5 = (v1 == 21);
switch (t_5) {
case INT64_C(1):
{
uint8_t t_6 = f__say_graph_pool(v0, 3);
int64_t t_7 = f_yes_gpu(t_6);
t_4 = t_7;
break;
}
default: {
int64_t t_8;
uint8_t t_9 = (v1 == 19);
switch (t_9) {
case INT64_C(1):
{
t_8 = INT64_C(-1);
break;
}
default: {
t_8 = INT64_C(0);
break;
}
}
t_4 = t_8;
break;
}
}
return t_4;
}
static inline int64_t f__with_source_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, uint8_t v2, int64_t v3, void * v4) {
tn_arr * v5;
tn_arr * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v2;
switch (t_1) {
case INT64_C(7):
{
break;
}
case INT64_C(8):
{
uint8_t t_2 = f__is_current(v0, v1);
int64_t t_3 = f_yes_gpu(t_2);
return t_3;
break;
}
case INT64_C(9):
{
uint8_t t_4 = f__is_active(v0, v1);
int64_t t_5 = f_yes_gpu(t_4);
return t_5;
break;
}
case INT64_C(10):
{
f__rest_graph_pool(v1);
break;
}
case INT64_C(11):
{
uint8_t t_6 = f__is_current(v0, v1);
if ((!t_6)) {
return INT64_C(0);
}
v1->f5 = 0;
break;
}
case INT64_C(12):
{
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16877880596, v3, 4);
tn_ks = ks; tn_ksd = 0;
f__drop_graph_pool(v0, ((int32_t)v3));
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16877880597, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 > INT64_C(0))) {
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16877880597, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
((int64_t *)t_10->p)[t_11] = (t_12 - INT64_C(1));
}
int32_t t_13 = v1->f8;
if ((t_13 >= 0)) {
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16877880598, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = INT64_C(1);
}
break;
}
case INT64_C(13):
{
uint8_t t_16 = f_can_stop(v0, v1, 1);
int64_t t_17 = f_yes_gpu(t_16);
return t_17;
break;
}
case INT64_C(14):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_18 = f_kill_graph_pool(v0, v1);
int64_t t_19 = f_yes_gpu(t_18);
return t_19;
break;
}
case INT64_C(15):
{
f__rest_graph_pool(v1);
break;
}
case INT64_C(16):
{
tn_arr * t_20 = f__floats_graph_pool(v4, 10);
uint8_t t_21 = f_put_graph_pool(v1, t_20);
int64_t t_22 = f_yes_gpu(t_21);
return t_22;
break;
}
case INT64_C(17):
{
v1->f9 = 0;
v1->f18 = (0.0f);
v1->f19 = (0.0f);
break;
}
case INT64_C(18):
{
tn_arr * t_23 = f__floats_graph_pool(v4, 4);
v5 = t_23;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 16877880611, t_24, v5->len);
float t_25 = ((float *)v5->p)[t_24];
int64_t t_26 = (int64_t)1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16877880611, t_26, v5->len);
float t_27 = ((float *)v5->p)[t_26];
int64_t t_28 = (int64_t)2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v5->len, 0)) tn_panic(1, 16877880611, t_28, v5->len);
float t_29 = ((float *)v5->p)[t_28];
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 16877880611, t_30, v5->len);
float t_31 = ((float *)v5->p)[t_30];
int64_t t_32 = tn_f2i(t_31);
uint8_t t_33 = f_flow_graph_pool(v1, t_25, t_27, t_29, t_32);
int64_t t_34 = f_yes_gpu(t_33);
return t_34;
break;
}
case INT64_C(19):
{
int64_t t_35;
uint8_t t_36 = f__is_current(v0, v1);
uint8_t t_37 = t_36;
switch (t_37) {
case INT64_C(1):
{
int64_t t_38 = f__definition_graph_pool(v1);
t_35 = t_38;
break;
}
default: {
t_35 = INT64_C(-1);
break;
}
}
return t_35;
break;
}
case INT64_C(20):
{
tn_arr * t_39 = f__floats_graph_pool(v4, 2);
v6 = t_39;
tn_arr * t_40 = v1->f1;
int64_t t_41 = (int64_t)0;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 16877880616, t_41, v6->len);
float t_42 = ((float *)v6->p)[t_41];
int32_t t_43 = tn_f2i32(t_42);
int64_t t_44 = (int64_t)t_43;
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v6->len, 0)) tn_panic(1, 16877880616, t_45, v6->len);
float t_46 = ((float *)v6->p)[t_45];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16877880616, t_44, t_40->len);
((float *)t_40->p)[t_44] = t_46;
break;
}
case INT64_C(21):
{
tn_arr * t_47 = f__floats_graph_pool(v4, 10);
tn_ks = ks; tn_ksd = 0;
uint8_t t_48 = f_emit_graph_pool(v0, v1, t_47);
int64_t t_49 = f_yes_gpu(t_48);
return t_49;
break;
}
default: {
return INT64_C(0);
break;
}
}
return INT64_C(1);
}
static inline S_vec3 f_shader_sub_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6) });
}
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_vec4 f_shader_new_vec4_float(float v0) {
return ((S_vec4){ .f0 = v0, .f1 = v0, .f2 = v0, .f3 = v0 });
}
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2) {
return ((S_vec3){ .f0 = v0, .f1 = v1, .f2 = v2 });
}
static inline S_vec3 f_shader_new_vec3_float(float v0) {
return ((S_vec3){ .f0 = v0, .f1 = v0, .f2 = v0 });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
}
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2) {
float t_1 = tn_max_f32(v0, v1);
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1) {
if ((v1 == 0)) {
float t_1 = v0.f0;
return t_1;
}
if ((v1 == 1)) {
float t_2 = v0.f1;
return t_2;
}
if ((v1 == 2)) {
float t_3 = v0.f2;
return t_3;
}
float t_4 = v0.f3;
return t_4;
}
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
return ((S_vec3){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6) });
}
static inline int64_t f_graph_pool_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
S_graph_pool_Pool * t_1 = *(S_graph_pool_Pool * *)((char *)v0 + 8);
int64_t t_2 = f_operate_graph_pool(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t SwarmDo;
enum { SwarmDo_FACTS = 0, SwarmDo_DEFINE = 1, SwarmDo_GRAPH_KNOWN = 2, SwarmDo_SHED = 3, SwarmDo_DEFAULT = 4, SwarmDo_DEFAULTS = 5, SwarmDo_MAKE_SOURCE = 6, SwarmDo_EXISTS = 7, SwarmDo_IS_CURRENT = 8, SwarmDo_IS_ACTIVE = 9, SwarmDo_PAUSE = 10, SwarmDo_RESUME = 11, SwarmDo_RETIRE = 12, SwarmDo_CAN_STOP = 13, SwarmDo_KILL = 14, SwarmDo_STOP = 15, SwarmDo_PLACE = 16, SwarmDo_DETACH = 17, SwarmDo_FLOW = 18, SwarmDo_DEFINITION = 19, SwarmDo_VALUE = 20, SwarmDo_EMIT = 21, SwarmDo_BURST = 22, SwarmDo_BEGIN = 23, SwarmDo_STEP = 24, SwarmDo_DRAW = 25, SwarmDo_REDRAW = 26, SwarmDo_END = 27, SwarmDo_TARGETS = 28, SwarmDo_FIND = 29, SwarmDo_SOURCE = 30, SwarmDo_VALUES = 31, SwarmDo_SET_LOOK = 32, SwarmDo_SET_BIRTH = 33, SwarmDo_SUCCEED = 34, SwarmDo_BACK = 35, SwarmDo_SHOWN = 36, SwarmDo_RESET = 37, SwarmDo_GROUP = 38, SwarmDo_ON_GPU = 39, SwarmDo_CHILDREN = 40 };
#ifndef FL_TYPE_fl_arr_long
#define FL_TYPE_fl_arr_long
typedef struct { int64_t *ptr; int64_t len; } fl_arr_long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_long) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_fn_SwarmDo_ptr_long_long_ptr__long
#define FL_TYPE_fl_fn_SwarmDo_ptr_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, SwarmDo, void *, int64_t, int64_t, void *); void *ctx; } fl_fn_SwarmDo_ptr_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_SwarmDo_ptr_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_str nemi_fdg_pool_text(int32_t code);
fl_fn_SwarmDo_ptr_long_long_ptr__long nemi_fdg_graph_pool(bool has_device, fl_arr_long limits, void *host);
static int64_t fl_shim_9d5ad071(void *ctx, SwarmDo a0, void * a1, int64_t a2, int64_t a3, void * a4) {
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
__attribute__((visibility("default"))) fl_str nemi_fdg_pool_text(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_pool_text_view_graph_pool(q0);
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
__attribute__((visibility("default"))) fl_fn_SwarmDo_ptr_long_long_ptr__long nemi_fdg_graph_pool(bool fl_a0, fl_arr_long fl_a1, void *fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		void * q2 = (void *)(fl_a2);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		void * x = f_graph_pool_of(q0, q1, q2);
		tn_lib_ok();
		fl_fn_SwarmDo_ptr_long_long_ptr__long r = (fl_fn_SwarmDo_ptr_long_long_ptr__long){ fl_shim_9d5ad071, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_SwarmDo_ptr_long_long_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
