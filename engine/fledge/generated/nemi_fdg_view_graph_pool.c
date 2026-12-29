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
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fmod fmod
static tn_str * f_pool_text_view_graph_pool(int32_t v0);
static void * f_graph_pool_of(uint8_t v0, tn_arr * v1, void * v2);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_address(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline int64_t f_begin_retirement(S_gpu_Gpu * v0);
static inline int32_t f_retirement(S_gpu_Gpu * v0, int64_t v1);
static void f_end_retirement(S_gpu_Gpu * v0, int64_t v1, uint8_t v2);
static inline double f__rest_of_graph_pool(double v0, double v1);
static void f__bring_graph_pool(void * v0, void * v1, int64_t v2);
static void * f__float_at(tn_arr * v0, int64_t v1);
static void * f__long_at(tn_arr * v0, int64_t v1);
static tn_str * f_pool_text_graph_pool(int32_t v0);
static inline int64_t f__tell_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3);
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
static inline uint8_t f_define(S_graph_pool_Pool * v0, int32_t v1, int32_t v2, tn_arr * v3);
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
static inline uint8_t f__has_look(S_graph_pool_Pool * v0, S_graph_pool_Source * v1);
static inline uint8_t f__set_look(S_graph_pool_Pool * v0, int32_t v1, int64_t v2, S_vec4 v3);
static inline uint8_t f_is_shown(S_graph_pool_Pool * v0);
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
static inline int64_t f_operate_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5);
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
struct c_mesh_reduce_758 { int32_t * p_333; tn_u8 *o_333; tn_arr * v3; };
static void w_mesh_reduce_701(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_758 *c = c_;
int32_t * p_333 = c->p_333; tn_u8 *o_333 = c->o_333;
tn_arr * v3 = c->v3;
int32_t v14;
for (int64_t i_333 = lo; i_333 < hi; i_333++) {
v14 = p_333[i_333];
int32_t t_334 = v3->len;
uint8_t t_335 = (v14 < t_334);
if (t_335) {
int64_t t_336 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_336 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700353497, t_336, v3->len);
uint8_t t_337 = ((tn_u8 *)v3->p)[t_336];
t_335 = t_337;
}
if (!t_335) { *acc = 1; return; }
}
}
struct c_mesh_reduce_759 { int32_t * p_338; int64_t *o_338; S_graph_pool_Pool * v0; };
static void w_mesh_reduce_702(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_759 *c = c_;
int32_t * p_338 = c->p_338; int64_t *o_338 = c->o_338;
S_graph_pool_Pool * v0 = c->v0;
int32_t v6;
for (int64_t i_338 = lo; i_338 < hi; i_338++) {
v6 = p_338[i_338];
tn_arr * t_339 = v0->f16;
int64_t t_340 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_340 >= (uint64_t)t_339->len, 0)) tn_panic(1, 12700353577, t_340, t_339->len);
S_graph_pool_Source * t_341 = ((S_graph_pool_Source * *)t_339->p)[t_340];
int64_t t_342 = t_341->f23;
o_338[i_338] = t_342;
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
static inline int64_t f_address(void * v0) { return x_nemi_gpu_address(v0); }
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
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 92073361981, t_2, 4);
return ((int32_t)t_2);
}
static void f_end_retirement(S_gpu_Gpu * v0, int64_t v1, uint8_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_yes_gpu(v2);
int64_t t_3 = f_ask_gpu(t_1, 45, v1, t_2);
}
static inline double f__rest_of_graph_pool(double v0, double v1) { return x_fmod(v0, v1); }
static inline void f__bring_graph_pool(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__float_at(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_at(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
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
static inline int64_t f__tell_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3) {
void * t_1 = v0->f11;
void * t_2 = f_nothing_gpu();
int64_t t_3 = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *))*(void **)t_1)(t_1, v1, v2, v3, t_2);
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
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, v2, &t_1), 0)) tn_panic(217, 12700352735, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v1, t_2, l_3), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 12700352736, t_6, l_3);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352741, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)7;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 12700352741, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(0));
}
uint8_t t_8 = t_4;
if (!t_8) {
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 12700352741, t_10, t_9->len);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 12700352745, t_6, t_5->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352751, t_2, t_1->len);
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
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4393, 12700352765);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 4396, 12700352765);
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 4396, 12700352765);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352771, t_2, v1->len);
float t_3 = ((float *)v1->p)[t_2];
int32_t t_4 = tn_f2i32(t_3);
int32_t t_5 = t_4;
{
for (v3 = 0; v3 < t_5; v3++) { 
tn_arr * t_6 = v2->f1;
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_7), 0)) tn_panic(217, 12700352772, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(11, t_7, &t_8), 0)) tn_panic(217, 12700352772, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352772, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int32_t t_11 = tn_f2i32(t_10);
tn_del_alive(t_6, 0, 12700352772);
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow(t_6, 4);
((int32_t *)t_6->p)[t_6->len++] = t_11;
tn_arr * t_12 = v2->f2;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_13), 0)) tn_panic(217, 12700352773, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(12, t_13, &t_14), 0)) tn_panic(217, 12700352773, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352773, t_15, v1->len);
float t_16 = ((float *)v1->p)[t_15];
tn_del_alive(t_12, 0, 12700352773);
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow(t_12, 4);
((float *)t_12->p)[t_12->len++] = t_16;
tn_arr * t_17 = v2->f3;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(3, v3, &t_18), 0)) tn_panic(217, 12700352774, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(13, t_18, &t_19), 0)) tn_panic(217, 12700352774, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352774, t_20, v1->len);
float t_21 = ((float *)v1->p)[t_20];
tn_del_alive(t_17, 0, 12700352774);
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
tn_arr * t_1 = tn_arr_fill(9, &(int64_t){ INT64_C(0) }, 8, 12700352780);
v4 = t_1;
int64_t l_2 = v4->len; void *d_2 = (void *)v4->p;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 9, l_2) && tn_fits(INT64_C(0), 0, 9, l_3), 1, 1.0)) {
for (v5 = 0; v5 < 9; v5++) { 
int64_t t_4 = (int64_t)v5;
int64_t t_5 = ((int64_t *)d_3)[(int64_t)v5];
((int64_t *)d_2)[t_4] = t_5;
}
} else {
for (v5 = 0; v5 < 9; v5++) { 
int64_t t_6 = (int64_t)v5;
int64_t t_7 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 12700352781, t_7, l_3);
int64_t t_8 = ((int64_t *)d_3)[t_7];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 12700352781, t_6, l_2);
((int64_t *)d_2)[t_6] = t_8;
}

}

tn_arr * t_9 = tn_arr_fill(22, &(int64_t){ INT64_C(0) }, 8, 12700352783);
tn_arr * t_10 = tn_arr_fill(29, &(int64_t){ INT64_C(0) }, 8, 12700352783);
tn_arr * t_11 = tn_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 12700352783);
tn_arr * t_12 = tn_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 12700352783);
tn_arr * t_13 = tn_arr_fill(8, &(int64_t){ INT64_C(0) }, 8, 12700352783);
tn_arr * t_14 = tn_arr_fill((16 * 4), &(float){ (0.0f) }, 4, 12700352784);
tn_arr * t_15 = tn_arr_fill(8, &(float){ (0.0f) }, 4, 12700352784);
tn_arr * t_16 = tn_arr_fill(24, &(float){ (0.0f) }, 4, 12700352784);
tn_arr * t_17 = tn_arr_fill(16, &(int64_t){ INT64_C(0) }, 8, 12700352784);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_18 = tn_arr_new(0, 8, 12700352784);
#else
tn_arr * t_18 = tn_arr_new(0, 4, 12700352784);
#endif
tn_arr * t_19 = tn_del_arr_new(0, 0, 4, 4393, 12700352784);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 12700352784);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 12700352784);
#endif
tn_arr * t_21 = tn_del_arr_new(0, 0, 1, 4400, 12700352784);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_22 = tn_arr_new(0, 8, 12700352785);
#else
tn_arr * t_22 = tn_arr_new(0, 4, 12700352785);
#endif
tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 4393, 12700352785);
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
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12700352787, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = INT64_C(1);
tn_arr * t_27 = v6->f0;
int64_t t_28 = (int64_t)5;
int64_t t_29 = f_yes_gpu(v1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 12700352788, t_28, t_27->len);
((int64_t *)t_27->p)[t_28] = t_29;
tn_arr * t_30 = v6->f0;
int64_t t_31 = (int64_t)10;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 12700352789, t_31, t_30->len);
((int64_t *)t_30->p)[t_31] = INT64_C(4294967295);
tn_arr * t_32 = v6->f0;
int64_t t_33 = (int64_t)16;
tn_arr * t_34 = v6->f2;
void * t_35 = f__long_at(t_34, INT64_C(0));
int64_t t_36 = f_address(t_35);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 12700352790, t_33, t_32->len);
((int64_t *)t_32->p)[t_33] = t_36;
tn_arr * t_37 = v6->f0;
int64_t t_38 = (int64_t)17;
tn_arr * t_39 = v6->f3;
void * t_40 = f__long_at(t_39, INT64_C(0));
int64_t t_41 = f_address(t_40);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 12700352791, t_38, t_37->len);
((int64_t *)t_37->p)[t_38] = t_41;
tn_arr * t_42 = v6->f0;
int64_t t_43 = (int64_t)18;
tn_arr * t_44 = v6->f6;
void * t_45 = f__float_at(t_44, INT64_C(0));
int64_t t_46 = f_address(t_45);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 12700352792, t_43, t_42->len);
((int64_t *)t_42->p)[t_43] = t_46;
tn_arr * t_47 = v6->f0;
int64_t t_48 = (int64_t)19;
tn_arr * t_49 = v6->f9;
void * t_50 = f__long_at(t_49, INT64_C(0));
int64_t t_51 = f_address(t_50);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 12700352793, t_48, t_47->len);
((int64_t *)t_47->p)[t_48] = t_51;
tn_arr * t_52 = v6->f0;
int64_t t_53 = (int64_t)20;
tn_arr * t_54 = v6->f4;
void * t_55 = f__long_at(t_54, INT64_C(0));
int64_t t_56 = f_address(t_55);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 12700352794, t_53, t_52->len);
((int64_t *)t_52->p)[t_53] = t_56;
tn_arr * t_57 = v6->f0;
int64_t t_58 = (int64_t)21;
tn_arr * t_59 = v6->f7;
void * t_60 = f__float_at(t_59, INT64_C(0));
int64_t t_61 = f_address(t_60);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 12700352795, t_58, t_57->len);
((int64_t *)t_57->p)[t_58] = t_61;
tn_arr * t_62 = v6->f1;
int64_t t_63 = (int64_t)11;
int64_t t_64 = (int64_t)2;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v4->len, 0)) tn_panic(1, 12700352796, t_64, v4->len);
int64_t t_65 = ((int64_t *)v4->p)[t_64];
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 12700352796, t_63, t_62->len);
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
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352804, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(1);
tn_arr * t_3 = v0->f1;
int64_t t_4 = (int64_t)0;
int64_t t_5 = f__live_groups(v0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700352805, t_4, t_3->len);
((int64_t *)t_3->p)[t_4] = t_5;
tn_arr * t_6 = tn_del_arr_new(0, 0, 4, 4393, 12700352806);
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
tn_del_alive(v1, 0, 12700352808);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_12;
}
}


tn_sort(v1, 4);
tn_arr * t_13 = tn_del_arr_new(0, 0, 4, 4393, 12700352811);
v3 = t_13;
tn_arr * t_14 = v1;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) { 
v4 = ((int32_t *)t_14->p)[it_14];
int32_t t_15 = v3->len;
uint8_t t_16 = (t_15 == 0);
if (!t_16) {
int32_t t_17 = v3->len;
int64_t t_18 = ((int64_t)t_17 - (int64_t)1);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700352813, t_18, v3->len);
int32_t t_19 = ((int32_t *)v3->p)[t_18];
t_16 = (t_19 != v4);
}
if (t_16) {
tn_del_alive(v3, 0, 12700352813);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = v4;
}
}


tn_arr * t_20 = v0->f1;
int64_t t_21 = (int64_t)1;
int32_t t_22 = v3->len;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 12700352815, t_21, t_20->len);
((int64_t *)t_20->p)[t_21] = ((int64_t)t_22);
v5 = 0;
tn_arr * t_23 = v0->f13;
tn_arr * t_24 = t_23;
for (int64_t it_24 = 0; it_24 < t_24->len; it_24++) { 
v6 = ((int32_t *)t_24->p)[it_24];
for (;;) { 
int32_t t_25 = v3->len;
uint8_t t_26 = (v5 < t_25);
if (t_26) {
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700352818, t_27, v3->len);
int32_t t_28 = ((int32_t *)v3->p)[t_27];
t_26 = (t_28 < v6);
}
if (!t_26) break;
v5 = (v5 + 1);
}


int32_t t_29 = v3->len;
uint8_t t_30 = (v5 == t_29);
if (!t_30) {
int64_t t_31 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700352819, t_31, v3->len);
int32_t t_32 = ((int32_t *)v3->p)[t_31];
t_30 = (t_32 != v6);
}
if (t_30) {
int64_t t_33 = f__tell_graph_pool(v0, 7, ((int64_t)v6), INT64_C(0));
}
}


v0->f13 = v3;
}
static inline uint8_t f__bind_graph_pool(S_graph_pool_Pool * v0, int32_t v1, S_graph_pool_Effect * v2) {
int64_t t_1 = v0->f18;
v2->f4 = t_1;
int64_t t_2 = v0->f18;
v0->f18 = (t_2 + INT64_C(1));
tn_arr * t_3 = v0->f12;
int32_t t_4 = t_3->len;
if ((v1 < t_4)) {
tn_arr * t_5 = v0->f12;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 12700352827, t_6, t_5->len);
((S_graph_pool_Effect * *)t_5->p)[t_6] = v2;
} else {
tn_arr * t_7 = v0->f12;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow(t_7, 8);
#else
if (__builtin_expect(t_7->len == t_7->cap, 0)) tn_grow(t_7, 4);
#endif
((S_graph_pool_Effect * *)t_7->p)[t_7->len++] = v2;
}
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12700352835, t_8, t_7->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700352842, t_5, t_4->len);
((S_graph_pool_Group * *)t_4->p)[t_5] = v2;
}
}
static S_graph_pool_Group * f__group_graph_pool(int32_t v0, uint8_t v1, tn_arr * v2) {
int64_t t_1 = (int64_t)8;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700352847, t_1, v2->len);
float t_2 = ((float *)v2->p)[t_1];
int64_t t_3 = (int64_t)9;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700352847, t_3, v2->len);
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
static inline uint8_t f_define(S_graph_pool_Pool * v0, int32_t v1, int32_t v2, tn_arr * v3) {
S_graph_pool_Effect * v4;
int32_t v5;
S_graph_pool_Group * v6;
int32_t v7;
int64_t v8;
S_graph_pool_Rules * t_1 = f__rules_graph_pool(v2, v3);
tn_arr * t_2 = tn_arr_slice(v3, 0, (int64_t)8, 4, 12700352854);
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
{
for (v5 = 0; v5 < t_7; v5++) { 
tn_arr * t_8 = v0->f14;
int64_t t_9 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 12700352858, t_9, t_8->len);
S_graph_pool_Group * t_10 = ((S_graph_pool_Group * *)t_8->p)[t_9];
v6 = t_10;
uint8_t t_11 = f__lives_graph_pool(v6);
uint8_t t_12 = t_11;
if (t_12) {
int64_t t_13 = f__tell_graph_pool(v0, 4, ((int64_t)v5), INT64_C(0));
t_12 = (t_13 != INT64_C(0));
}
if (t_12) {
v4->f1 = v5;
uint8_t t_14 = f__bind_graph_pool(v0, v1, v4);
return t_14;
}
}

}

int32_t t_15 = f__free_group(v0);
v7 = t_15;
int64_t t_16 = f__live_groups(v0);
tn_arr * t_17 = v0->f5;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 12700352865, t_18, t_17->len);
int64_t t_19 = ((int64_t *)t_17->p)[t_18];
if ((t_16 < t_19)) {
int64_t t_20 = f__tell_graph_pool(v0, 5, ((int64_t)v7), INT64_C(0));
if ((t_20 != INT64_C(0))) {
S_graph_pool_Group * t_21 = f__group_graph_pool(v2, 0, v3);
f__put_group(v0, v7, t_21);
v4->f1 = v7;
uint8_t t_22 = f__bind_graph_pool(v0, v1, v4);
return t_22;
}
} else {
uint8_t t_23 = f__say_graph_pool(v0, 10);
}
} else {
if (((v2 & 2) == 0)) {
int64_t t_24 = f__tell_graph_pool(v0, 2, INT64_C(-1), INT64_C(0));
} else {
uint8_t t_25 = f__say_graph_pool(v0, 11);
}
}
}
if (((v2 & 8) != 0)) {
int64_t t_26 = f__tell_graph_pool(v0, 1, INT64_C(12), INT64_C(0));
return 0;
}
int64_t t_27 = f__tell_graph_pool(v0, 6, INT64_C(0), INT64_C(0));
v8 = t_27;
if ((v8 < INT64_C(0))) {
return 0;
}
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 12700352880, v8, 4);
v4->f0 = ((int32_t)v8);
uint8_t t_28 = f__bind_graph_pool(v0, v1, v4);
return t_28;
}
static inline uint8_t f_shed(S_graph_pool_Pool * v0, tn_arr * v1) {
int32_t v2;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352885, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352885, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
uint8_t t_7 = (t_6 != INT64_C(0));
if (t_7) {
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352885, t_8, v1->len);
int64_t t_9 = ((int64_t *)v1->p)[t_8];
tn_arr * t_10 = v0->f5;
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 12700352885, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
uint8_t t_13 = (t_9 > t_12);
if (!t_13) {
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352885, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
tn_arr * t_16 = v0->f5;
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 12700352885, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
t_13 = (t_15 > t_18);
}
uint8_t t_19 = t_13;
if (!t_19) {
int64_t t_20 = (int64_t)5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352885, t_20, v1->len);
int64_t t_21 = ((int64_t *)v1->p)[t_20];
t_19 = (t_21 < INT64_C(1));
}
uint8_t t_22 = t_19;
if (!t_22) {
int64_t t_23 = (int64_t)5;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700352885, t_23, v1->len);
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
if (__builtin_expect_with_probability(tn_fits(t_28, 0, 6, l_29) && tn_fits(INT64_C(0), 0, 6, l_26), 1, 1.0)) {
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
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_26, 0)) tn_panic(1, 12700352886, t_34, l_26);
int64_t t_35 = ((int64_t *)d_26)[t_34];
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 12700352886, t_33, t_32->len);
((int64_t *)t_32->p)[t_33] = t_35;
}

}

v0->f22 = 0;
v0->f23 = 0;
tn_arr * t_36 = v0->f1;
int64_t t_37 = (int64_t)8;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 12700352889, t_37, t_36->len);
((int64_t *)t_36->p)[t_37] = INT64_C(0);
tn_arr * t_38 = v0->f1;
int64_t t_39 = (int64_t)9;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 12700352890, t_39, t_38->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700352898, t_5, t_4->len);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352902, t_3, t_1->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352905, t_2, t_1->len);
S_graph_pool_Effect * t_3 = ((S_graph_pool_Effect * *)t_1->p)[t_2];
v3 = t_3;
tn_arr * t_4 = v3->f3;
tn_arr * t_5 = tn_arr_copy(t_4, 4, 12700352907);
int64_t t_6 = v3->f4;
int64_t t_7 = v0->f19;
int32_t t_8 = v3->f1;
S_vec3 t_9 = f_shader_new_vec3_float((0.0f));
S_vec3 t_10 = f_shader_new_vec3_float((0.0f));
S_vec3 t_11 = f_shader_new_vec3_float_float_float((0.0f), (1.0f), (0.0f));
S_vec4 t_12 = f_shader_new_vec4_float((1.0f));
tn_arr * t_13 = tn_del_arr_new(0, 0, 8, 4397, 12700352909);
S_vec4 t_14 = f_shader_new_vec4_float((1.0f));
S_vec3 t_15 = f_shader_new_vec3_float((0.0f));
tn_arr * t_16 = tn_del_arr_new(0, 0, 4, 4393, 12700352910);
tn_arr * t_17 = tn_del_arr_new(0, 0, 4, 4396, 12700352910);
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
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 12700352914, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
((int64_t *)t_22->p)[t_23] = (t_24 + INT64_C(1));
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)15;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12700352915, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = v2;
uint8_t t_27 = f__say_graph_pool(v0, 0);
return v4;
}
static inline int64_t f_make_source(S_graph_pool_Pool * v0, int32_t v1) {
int32_t v2;
S_graph_pool_Source * v3;
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 0);
}
if (t_2) {
uint8_t t_3 = f__say_graph_pool(v0, 7);
return INT64_C(-1);
}
for (;;) { 
tn_arr * t_4 = v0->f17;
int32_t t_5 = t_4->len;
if (!(t_5 > 0)) break;
tn_arr * t_6 = v0->f17;
if (__builtin_expect(t_6->len == 0, 0)) tn_panic(4, 12700352926, 0, 0);
int32_t t_7 = ((int32_t *)t_6->p)[--t_6->len];
v2 = t_7;
tn_arr * t_8 = v0->f16;
int64_t t_9 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 12700352927, t_9, t_8->len);
S_graph_pool_Source * t_10 = ((S_graph_pool_Source * *)t_8->p)[t_9];
v3 = t_10;
uint8_t t_11 = v3->f6;
uint8_t t_12 = t_11;
if (!t_12) {
int64_t t_13 = v3->f3;
t_12 = (t_13 == INT64_C(4294967295));
}
if (t_12) {
v3->f6 = 1;
continue;
}
tn_arr * t_14 = v0->f16;
int64_t t_15 = (int64_t)v2;
int64_t t_16 = v3->f3;
S_graph_pool_Source * t_17 = f__new_source(v0, v1, (t_16 + INT64_C(1)));
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 12700352932, t_15, t_14->len);
((S_graph_pool_Source * *)t_14->p)[t_15] = t_17;
return ((int64_t)v2);
}


tn_arr * t_18 = v0->f16;
int32_t t_19 = t_18->len;
tn_arr * t_20 = v0->f5;
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 12700352935, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
if ((((int64_t)t_19) >= t_22)) {
uint8_t t_23 = f__say_graph_pool(v0, 8);
return INT64_C(-1);
}
tn_arr * t_24 = v0->f16;
S_graph_pool_Source * t_25 = f__new_source(v0, v1, INT64_C(1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_graph_pool_Source * *)t_24->p)[t_24->len++] = t_25;
tn_arr * t_26 = v0->f16;
int32_t t_27 = t_26->len;
return (((int64_t)t_27) - INT64_C(1));
}
static void f__drop_graph_pool(S_graph_pool_Pool * v0, int32_t v1) {
S_graph_pool_Source * v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f16;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700352944, t_2, t_1->len);
S_graph_pool_Source * t_3 = ((S_graph_pool_Source * *)t_1->p)[t_2];
v2 = t_3;
v2->f4 = 0;
v2->f5 = 0;
v2->f2 = INT64_C(0);
v2->f7 = INT64_C(0);
tn_arr * t_4 = tn_del_arr_new(ks, 0, 8, 4397, 12700352949);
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
tn_arr * t_6 = tn_del_arr_new(ks, 0, 4, 4393, 12700352958);
v2->f33 = t_6;
v2->f35 = 0;
v2->f9 = 0;
uint8_t t_7 = v2->f6;
if ((!t_7)) {
tn_arr * t_8 = v0->f17;
tn_del_alive(t_8, 0, 12700352961);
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 12700352974, t_3, t_2->len);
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
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700352979, t_4, t_3->len);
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
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { 
v3 = ((int32_t *)t_20->p)[it_20];
uint8_t t_21 = f__can_kill(v0, v3);
if ((!t_21)) {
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
for (int64_t it_12 = 0; it_12 < t_12->len; it_12++) { 
v2 = ((int32_t *)t_12->p)[it_12];
int64_t t_13 = v1->f7;
int64_t t_14 = f__tell_graph_pool(v0, 15, ((int64_t)v2), t_13);
if ((t_14 == INT64_C(0))) {
return 0;
}
}


return 1;
}
static inline uint8_t f_kill_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
int64_t v2;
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
for (int64_t it_5 = 0; it_5 < t_5->len; it_5++) { 
v2 = ((int64_t *)t_5->p)[it_5];
int64_t t_6 = f__tell_graph_pool(v0, 14, v2, INT64_C(0));
}


tn_arr * t_7 = tn_del_arr_new(0, 0, 8, 4397, 12700353001);
v1->f21 = t_7;
}
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)12;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 12700353003, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
((int64_t *)t_8->p)[t_9] = (t_10 + INT64_C(1));
uint8_t t_11 = f__say_graph_pool(v0, 0);
return t_11;
}
static inline S_vec3 f__place_graph_pool(tn_arr * v0, int32_t v1) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 12700353007, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 12700353007, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 12700353007, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 12700353007, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 12700353007, t_7, v0->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353015, t_5, v1->len);
float t_6 = ((float *)v1->p)[t_5];
int64_t t_7 = (int64_t)7;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353015, t_7, v1->len);
float t_8 = ((float *)v1->p)[t_7];
int64_t t_9 = (int64_t)8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353015, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = (int64_t)9;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353015, t_11, v1->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353044, t_2, t_1->len);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700353050, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
t_3 = (t_6 == INT64_C(0));
}
uint8_t t_7 = t_3;
if (!t_7) {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 12700353050, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
t_7 = (t_10 != INT64_C(0));
}
uint8_t t_11 = t_7;
if (!t_11) {
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)18;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 12700353050, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
tn_arr * t_15 = v0->f5;
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 12700353050, t_16, t_15->len);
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
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12700353051, t_22, t_21->len);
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
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_37->len, 0)) tn_panic(1, 12700353063, t_39, t_37->len);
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
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 12700353065, t_44, t_43->len);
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
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 10, l_53) && tn_fits(INT64_C(0), 0, 10, l_54), 1, 1.0)) {
for (v15 = 0; v15 < 10; v15++) { 
int64_t t_55 = (int64_t)v15;
float t_56 = ((float *)d_54)[(int64_t)v15];
((float *)d_53)[t_55] = t_56;
}
} else {
for (v15 = 0; v15 < 10; v15++) { 
int64_t t_57 = (int64_t)v15;
int64_t t_58 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_54, 0)) tn_panic(1, 12700353071, t_58, l_54);
float t_59 = ((float *)d_54)[t_58];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_53, 0)) tn_panic(1, 12700353071, t_57, l_53);
((float *)d_53)[t_57] = t_59;
}

}

int64_t l_60 = v13->len; void *d_60 = (void *)v13->p;
int64_t l_61 = v14->len; void *d_61 = (void *)v14->p;
int64_t t_62 = 10;
int64_t t_63 = INT64_C(0) + t_62;
if (__builtin_expect_with_probability(tn_fits(t_63, 0, 8, l_60) && tn_fits(INT64_C(0), 0, 8, l_61), 1, 1.0)) {
for (v16 = 0; v16 < 8; v16++) { 
int64_t t_64 = ((int64_t)10 + (int64_t)v16);
float t_65 = ((float *)d_61)[(int64_t)v16];
((float *)d_60)[t_64] = t_65;
}
} else {
for (v16 = 0; v16 < 8; v16++) { 
int64_t t_66 = ((int64_t)10 + (int64_t)v16);
int64_t t_67 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_61, 0)) tn_panic(1, 12700353072, t_67, l_61);
float t_68 = ((float *)d_61)[t_67];
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_60, 0)) tn_panic(1, 12700353072, t_66, l_60);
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
{
for (v17 = 0; v17 < t_73; v17++) { 
tn_arr * t_74 = v6->f1;
int64_t t_75 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 12700353075, t_75, t_74->len);
int32_t t_76 = ((int32_t *)t_74->p)[t_75];
v18 = t_76;
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(10, v18, &t_77), 0)) tn_panic(217, 12700353076, 0, 0);
int64_t t_78 = (int64_t)t_77;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v13->len, 0)) tn_panic(1, 12700353076, t_78, v13->len);
float t_79 = ((float *)v13->p)[t_78];
v19 = t_79;
tn_arr * t_80 = v6->f2;
int64_t t_81 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 12700353077, t_81, t_80->len);
float t_82 = ((float *)t_80->p)[t_81];
uint8_t t_83 = (v19 >= t_82);
if (t_83) {
tn_arr * t_84 = v6->f3;
int64_t t_85 = (int64_t)v17;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_84->len, 0)) tn_panic(1, 12700353077, t_85, t_84->len);
float t_86 = ((float *)t_84->p)[t_85];
t_83 = (v19 <= t_86);
}
if ((!t_83)) {
int64_t t_87 = f__tell_graph_pool(v0, 3, v8, ((int64_t)v17));
uint8_t t_88 = f__refuse_graph_pool(v0, 0);
return t_88;
}
}

}

void * t_89 = f__float_at(v13, INT64_C(0));
v20 = t_89;
int32_t t_90 = v6->f0;
if (((t_90 & 32) != 0)) {
tn_arr * t_91 = v0->f0;
int64_t t_92 = (int64_t)14;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_91->len, 0)) tn_panic(1, 12700353084, t_92, t_91->len);
((int64_t *)t_91->p)[t_92] = INT64_C(1);
void * t_93 = v0->f11;
int64_t t_94 = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *))*(void **)t_93)(t_93, 10, v8, INT64_C(0), v20);
if ((t_94 == INT64_C(0))) {
uint8_t t_95 = f__refuse_graph_pool(v0, 0);
return t_95;
}
} else {
tn_arr * t_96 = v0->f0;
int64_t t_97 = (int64_t)14;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)t_96->len, 0)) tn_panic(1, 12700353086, t_97, t_96->len);
int64_t t_98 = ((int64_t *)t_96->p)[t_97];
if ((t_98 != INT64_C(0))) {
tn_arr * t_99 = v0->f0;
int64_t t_100 = (int64_t)14;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 12700353087, t_100, t_99->len);
((int64_t *)t_99->p)[t_100] = INT64_C(0);
int64_t t_101 = f__tell_graph_pool(v0, 10, INT64_C(-1), INT64_C(0));
}
}
tn_arr * t_102 = v0->f0;
int64_t t_103 = (int64_t)13;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)t_102->len, 0)) tn_panic(1, 12700353090, t_103, t_102->len);
((int64_t *)t_102->p)[t_103] = INT64_C(0);
if ((v7 >= 0)) {
if (v9) {
uint8_t t_104 = f__is_valid_birth(v11);
if ((!t_104)) {
return 0;
}
int64_t t_105 = (int64_t)18;
float t_106 = v11.f0;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v13->len, 0)) tn_panic(1, 12700353094, t_105, v13->len);
((float *)v13->p)[t_105] = t_106;
int64_t t_107 = (int64_t)19;
float t_108 = v11.f1;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v13->len, 0)) tn_panic(1, 12700353095, t_107, v13->len);
((float *)v13->p)[t_107] = t_108;
int64_t t_109 = (int64_t)20;
float t_110 = v11.f2;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v13->len, 0)) tn_panic(1, 12700353096, t_109, v13->len);
((float *)v13->p)[t_109] = t_110;
}
uint8_t t_111 = f__is_group(v0, v7);
if ((!t_111)) {
return 0;
}
tn_arr * t_112 = v0->f0;
int64_t t_113 = (int64_t)12;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)t_112->len, 0)) tn_panic(1, 12700353099, t_113, t_112->len);
((int64_t *)t_112->p)[t_113] = v10;
void * t_114 = v0->f11;
int64_t t_115;
int32_t t_116 = v6->f0;
uint8_t t_117 = ((t_116 & 16) != 0);
switch (t_117) {
case INT64_C(1):
{
t_115 = INT64_C(1);
break;
}
default: {
t_115 = INT64_C(0);
break;
}
}
int64_t t_118;
uint8_t t_119 = v9;
switch (t_119) {
case INT64_C(1):
{
t_118 = INT64_C(2);
break;
}
default: {
t_118 = INT64_C(0);
break;
}
}
int64_t t_120 = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *))*(void **)t_114)(t_114, 11, ((int64_t)v7), (t_115 + t_118), v20);
if ((t_120 == INT64_C(0))) {
uint8_t t_121 = f__refuse_graph_pool(v0, 0);
return t_121;
}
} else {
if (v9) {
return 0;
}
tn_arr * t_122 = v0->f0;
int64_t t_123 = (int64_t)13;
void * t_124 = v0->f11;
int32_t t_125 = v5->f0;
int64_t t_126 = ((int64_t (*)(void *, uint8_t, int64_t, int64_t, void *))*(void **)t_124)(t_124, 12, ((int64_t)t_125), INT64_C(0), v20);
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)t_122->len, 0)) tn_panic(1, 12700353103, t_123, t_122->len);
((int64_t *)t_122->p)[t_123] = t_126;
tn_arr * t_127 = v0->f0;
int64_t t_128 = (int64_t)13;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)t_127->len, 0)) tn_panic(1, 12700353104, t_128, t_127->len);
int64_t t_129 = ((int64_t *)t_127->p)[t_128];
if ((t_129 == INT64_C(0))) {
uint8_t t_130 = f__refuse_graph_pool(v0, 4);
return t_130;
}
}
tn_arr * t_131 = v0->f1;
int64_t t_132 = (int64_t)16;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)t_131->len, 0)) tn_panic(1, 12700353106, t_132, t_131->len);
int64_t t_133 = ((int64_t *)t_131->p)[t_132];
((int64_t *)t_131->p)[t_132] = (t_133 + INT64_C(1));
tn_arr * t_134 = v0->f1;
int64_t t_135 = (int64_t)18;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)t_134->len, 0)) tn_panic(1, 12700353107, t_135, t_134->len);
int64_t t_136 = ((int64_t *)t_134->p)[t_135];
((int64_t *)t_134->p)[t_135] = (t_136 + INT64_C(1));
uint8_t t_137 = f__say_graph_pool(v0, 0);
return t_137;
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 12700353122, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
v3 = t_11;
tn_arr * t_12 = v1->f21;
int32_t t_13 = t_12->len;
int32_t t_14 = v1->f22;
if ((t_13 >= t_14)) {
tn_arr * t_15 = tn_del_arr_new(0, 0, 8, 4397, 12700353124);
v4 = t_15;
tn_arr * t_16 = v1->f21;
tn_arr * t_17 = t_16;
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) { 
v5 = ((int64_t *)t_17->p)[it_17];
int64_t t_18 = f__tell_graph_pool(v0, 13, v5, INT64_C(0));
if ((t_18 != INT64_C(0))) {
tn_del_alive(v4, 0, 12700353126);
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
((int64_t *)v4->p)[v4->len++] = v5;
}
}


v1->f21 = v4;
int32_t t_19 = v4->len;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(t_19, 2, &t_20), 0)) tn_panic(217, 12700353129, 0, 0);
int32_t t_21 = t_20 > 64 ? t_20 : 64;
v1->f22 = t_21;
}
tn_arr * t_22 = v1->f21;
int32_t t_23 = t_22->len;
if ((t_23 >= 65536)) {
tn_arr * t_24 = v1->f21;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 12700353132, t_25, t_24->len);
int64_t t_26 = ((int64_t *)t_24->p)[t_25];
int64_t t_27 = f__tell_graph_pool(v0, 14, t_26, INT64_C(0));
tn_arr * t_28 = v1->f21;
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 12700353133, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
tn_remove_at(t_28, t_29, 8);
}
tn_arr * t_31 = v1->f21;
tn_del_alive(t_31, 0, 12700353135);
if (__builtin_expect(t_31->len == t_31->cap, 0)) tn_grow(t_31, 8);
((int64_t *)t_31->p)[t_31->len++] = v3;
return 1;
}
static inline uint8_t f_begin_graph_pool(S_graph_pool_Pool * v0, uint8_t v1) {
S_graph_pool_Source * v2;
int32_t v3;
S_graph_pool_Group * v4;
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700353142, t_4, t_3->len);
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


f__retire_graph_pool(v0);
int64_t t_14 = f__tell_graph_pool(v0, 18, INT64_C(0), INT64_C(0));
tn_arr * t_15 = v0->f0;
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 12700353149, t_16, t_15->len);
((int64_t *)t_15->p)[t_16] = INT64_C(1);
tn_arr * t_17 = v0->f0;
int64_t t_18 = (int64_t)2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 12700353150, t_18, t_17->len);
((int64_t *)t_17->p)[t_18] = INT64_C(0);
tn_arr * t_19 = v0->f0;
int64_t t_20 = (int64_t)3;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 12700353151, t_20, t_19->len);
((int64_t *)t_19->p)[t_20] = INT64_C(0);
tn_arr * t_21 = v0->f1;
int64_t t_22 = (int64_t)18;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12700353152, t_22, t_21->len);
((int64_t *)t_21->p)[t_22] = INT64_C(0);
tn_arr * t_23 = v0->f1;
int64_t t_24 = (int64_t)20;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 12700353153, t_24, t_23->len);
((int64_t *)t_23->p)[t_24] = INT64_C(0);
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)19;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12700353154, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = INT64_C(0);
int64_t t_27 = f__tell_graph_pool(v0, 17, INT64_C(0), INT64_C(0));
tn_arr * t_28 = v0->f14;
int32_t t_29 = t_28->len;
int32_t t_30 = t_29;
{
for (v3 = 0; v3 < t_30; v3++) { 
tn_arr * t_31 = v0->f14;
int64_t t_32 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 12700353157, t_32, t_31->len);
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
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353176, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (!t_4) {
uint8_t t_5 = f__has_own(v0);
t_4 = t_5;
}
if (t_4) {
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 12700353177, t_7, t_6->len);
((int64_t *)t_6->p)[t_7] = INT64_C(0);
tn_arr * t_8 = v0->f14;
int32_t t_9 = t_8->len;
v1 = t_9;
tn_arr * t_10 = tn_arr_fill(v1, &(uint8_t){ 0 }, 1, 12700353179);
v2 = t_10;
tn_arr * t_11 = tn_arr_fill(v1, &(uint8_t){ 0 }, 1, 12700353180);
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
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_15, 0)) tn_panic(1, 12700353182, t_18, l_15);
((tn_u8 *)d_15)[t_18] = 1;
}
}


tn_arr * t_19 = v0->f16;
tn_arr * t_20 = t_19;
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { 
v5 = ((S_graph_pool_Source * *)t_20->p)[it_20];
uint8_t t_21 = v5->f4;
uint8_t t_22 = (!t_21);
if (!t_22) {
int32_t t_23 = v5->f8;
t_22 = (t_23 < 0);
}
if (t_22) {
continue;
}
int32_t t_24 = v5->f8;
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353186, t_25, v2->len);
((tn_u8 *)v2->p)[t_25] = 1;
int32_t t_26 = v5->f32;
if ((t_26 >= 0)) {
int32_t t_27 = v5->f32;
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353187, t_28, v2->len);
((tn_u8 *)v2->p)[t_28] = 1;
}
tn_arr * t_29 = v5->f33;
int32_t t_30 = t_29->len;
if ((t_30 == 0)) {
continue;
}
uint8_t t_31 = v5->f35;
if (t_31) {
tn_arr * t_32 = tn_del_arr_new(0, 0, 4, 4393, 12700353191);
v6 = t_32;
tn_arr * t_33 = v5->f33;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) { 
v7 = ((int32_t *)t_34->p)[it_34];
uint8_t t_35 = f__is_group(v0, v7);
uint8_t t_36 = t_35;
if (t_36) {
tn_arr * t_37 = v0->f14;
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 12700353193, t_38, t_37->len);
S_graph_pool_Group * t_39 = ((S_graph_pool_Group * *)t_37->p)[t_38];
uint8_t t_40 = t_39->f4;
t_36 = t_40;
}
uint8_t t_41 = t_36;
if (t_41) {
uint8_t t_42 = f__is_drained(v0, v7);
t_41 = t_42;
}
if ((!t_41)) {
tn_del_alive(v6, 0, 12700353193);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
((int32_t *)v6->p)[v6->len++] = v7;
}
}


v5->f33 = v6;
}
tn_arr * t_43 = v5->f33;
tn_arr * t_44 = t_43;
int32_t t_45 = t_44->len;
int64_t l_46 = v2->len; void *d_46 = (void *)v2->p;
int64_t l_47 = v3->len; void *d_47 = (void *)v3->p;
for (int64_t it_44 = 0; it_44 < t_45; it_44++) { 
v8 = ((int32_t *)t_44->p)[it_44];
int64_t t_48 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_46, 0)) tn_panic(1, 12700353198, t_48, l_46);
((tn_u8 *)d_46)[t_48] = 1;
int64_t t_49 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_47, 0)) tn_panic(1, 12700353199, t_49, l_47);
((tn_u8 *)d_47)[t_49] = 1;
}


}


v9 = 0;
tn_arr * t_50 = v0->f14;
int32_t t_51 = t_50->len;
int32_t t_52 = t_51;
{
for (v10 = 0; v10 < t_52; v10++) { 
tn_arr * t_53 = v0->f14;
int64_t t_54 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 12700353204, t_54, t_53->len);
S_graph_pool_Group * t_55 = ((S_graph_pool_Group * *)t_53->p)[t_54];
v11 = t_55;
uint8_t t_56 = v11->f4;
uint8_t t_57 = (!t_56);
if (!t_57) {
uint8_t t_58 = f__lives_graph_pool(v11);
t_57 = (!t_58);
}
uint8_t t_59 = t_57;
if (!t_59) {
int64_t t_60 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700353205, t_60, v3->len);
uint8_t t_61 = ((tn_u8 *)v3->p)[t_60];
uint8_t t_62 = (!t_61);
if (t_62) {
int64_t t_63 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353205, t_63, v2->len);
uint8_t t_64 = ((tn_u8 *)v2->p)[t_63];
t_62 = t_64;
}
t_59 = t_62;
}
uint8_t t_65 = t_59;
if (!t_65) {
uint8_t t_66 = f__is_drained(v0, v10);
t_65 = t_66;
}
if (t_65) {
continue;
}
int32_t t_67 = v11->f6;
if ((t_67 < 30)) {
int32_t t_68 = v11->f6;
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(t_68, 1, &t_69), 0)) tn_panic(217, 12700353206, 0, 0);
v11->f6 = t_69;
}
int32_t t_70 = v11->f6;
uint8_t t_71 = (t_70 >= 30);
if (t_71) {
t_71 = (v9 < 4);
}
uint8_t t_72 = t_71;
if (t_72) {
int64_t t_73 = f__tell_graph_pool(v0, 20, ((int64_t)v10), INT64_C(0));
t_72 = (t_73 != INT64_C(0));
}
if (t_72) {
v11->f6 = 0;
v9 = (v9 + 1);
}
}

}

tn_arr * t_74 = v0->f14;
int32_t t_75 = t_74->len;
int32_t t_76 = t_75;
{
for (v12 = 0; v12 < t_76; v12++) { 
tn_arr * t_77 = v0->f14;
int64_t t_78 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 12700353213, t_78, t_77->len);
S_graph_pool_Group * t_79 = ((S_graph_pool_Group * *)t_77->p)[t_78];
v13 = t_79;
uint8_t t_80 = f__lives_graph_pool(v13);
uint8_t t_81 = (!t_80);
if (!t_81) {
int64_t t_82 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353214, t_82, v2->len);
uint8_t t_83 = ((tn_u8 *)v2->p)[t_82];
t_81 = t_83;
}
uint8_t t_84 = t_81;
if (!t_84) {
uint8_t t_85 = v13->f4;
uint8_t t_86 = t_85;
if (t_86) {
uint8_t t_87 = f__is_drained(v0, v12);
t_86 = (!t_87);
}
t_84 = t_86;
}
if (t_84) {
continue;
}
v13->f1 = 1;
v13->f2 = 0;
int64_t t_88 = f__tell_graph_pool(v0, 21, ((int64_t)v12), INT64_C(0));
}

}

tn_arr * t_89 = v0->f1;
int64_t t_90 = (int64_t)0;
int64_t t_91 = f__live_groups(v0);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 12700353219, t_90, t_89->len);
((int64_t *)t_89->p)[t_90] = t_91;
}
tn_arr * t_92 = v0->f0;
int64_t t_93 = (int64_t)5;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)t_92->len, 0)) tn_panic(1, 12700353221, t_93, t_92->len);
int64_t t_94 = ((int64_t *)t_92->p)[t_93];
if ((t_94 == INT64_C(0))) {
return;
}
tn_arr * t_95 = v0->f14;
int32_t t_96 = t_95->len;
int32_t t_97 = t_96;
{
for (v14 = 0; v14 < t_97; v14++) { 
tn_arr * t_98 = v0->f14;
int64_t t_99 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)t_98->len, 0)) tn_panic(1, 12700353223, t_99, t_98->len);
S_graph_pool_Group * t_100 = ((S_graph_pool_Group * *)t_98->p)[t_99];
v15 = t_100;
uint8_t t_101 = v15->f1;
uint8_t t_102 = (!t_101);
if (!t_102) {
uint8_t t_103 = v15->f0;
t_102 = (!t_103);
}
if (t_102) {
continue;
}
int64_t t_104 = v15->f5;
if ((t_104 == INT64_C(0))) {
S_gpu_Gpu * t_105 = v0->f10;
int64_t t_106 = f_begin_retirement(t_105);
v15->f5 = t_106;
continue;
}
S_gpu_Gpu * t_107 = v0->f10;
int64_t t_108 = v15->f5;
int32_t t_109 = f_retirement(t_107, t_108);
if ((t_109 != 1)) {
continue;
}
S_gpu_Gpu * t_110 = v0->f10;
int64_t t_111 = v15->f5;
f_end_retirement(t_110, t_111, 0);
v15->f5 = INT64_C(0);
v15->f0 = 0;
int64_t t_112 = f__tell_graph_pool(v0, 22, ((int64_t)v14), INT64_C(0));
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
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 12700353246, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = INT64_C(0);
int64_t t_4 = (int64_t)3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353247, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if ((t_5 == INT64_C(0))) {
v0->f22 = 0;
v0->f23 = 0;
return v1;
}
v3 = v1;
int64_t t_6 = (int64_t)4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353253, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 > INT64_C(0))) {
int64_t t_8 = (int64_t)4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353253, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = t_9 < v3 ? t_9 : v3;
v3 = t_10;
}
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353254, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
int64_t t_13 = (v1 - t_12);
int64_t t_14 = INT64_C(0);
int64_t t_15 = t_14 > t_13 ? t_14 : t_13;
int64_t t_16 = t_15 < v3 ? t_15 : v3;
v3 = t_16;
uint8_t t_17 = v0->f22;
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)21;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 12700353255, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
tn_arr * t_21 = v0->f1;
int64_t t_22 = (int64_t)22;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12700353255, t_22, t_21->len);
int64_t t_23 = ((int64_t *)t_21->p)[t_22];
int64_t t_24 = (int64_t)6;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353255, t_24, v2->len);
int64_t t_25 = ((int64_t *)v2->p)[t_24];
int64_t t_26 = (int64_t)8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353255, t_26, v2->len);
int64_t t_27 = ((int64_t *)v2->p)[t_26];
uint8_t t_28 = f__latch(t_17, (t_20 + t_23), t_25, t_27);
v0->f22 = t_28;
uint8_t t_29 = v0->f23;
int64_t t_30 = f__tell_graph_pool(v0, 19, INT64_C(0), INT64_C(0));
int64_t t_31 = (int64_t)7;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353256, t_31, v2->len);
int64_t t_32 = ((int64_t *)v2->p)[t_31];
int64_t t_33 = (int64_t)8;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 12700353256, t_33, v2->len);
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
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 12700353258, t_40, t_39->len);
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
tn_arr * t_1 = v0->f5;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353266, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)18;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700353266, t_5, t_4->len);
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
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 12700353267, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = t_14;
tn_arr * t_15 = v0->f1;
int64_t t_16 = (int64_t)9;
uint8_t t_17 = v0->f23;
int64_t t_18 = f_yes_gpu(t_17);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 12700353268, t_16, t_15->len);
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
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 12700353269, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
((int64_t *)t_22->p)[t_23] = (t_24 + INT64_C(1));
}
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)6;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12700353270, t_26, t_25->len);
((int64_t *)t_25->p)[t_26] = v2;
tn_arr * t_27 = v0->f16;
int32_t t_28 = t_27->len;
v3 = t_28;
if ((v3 == 0)) {
return;
}
int32_t t_29 = v0->f21;
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 12700353274, 0, 0);
v4 = (t_29 % v3);
int32_t t_30 = (v4 + 1);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 12700353275, 0, 0);
v0->f21 = (t_30 % v3);
v5 = INT64_C(0);
int32_t t_31 = v3;
{
for (v6 = 0; v6 < t_31; v6++) { 
int32_t t_32;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_33), 0)) tn_panic(217, 12700353278, 0, 0);
uint8_t t_34 = (t_33 < v3);
switch (t_34) {
case INT64_C(1):
{
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_35), 0)) tn_panic(217, 12700353278, 0, 0);
t_32 = t_35;
break;
}
default: {
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v4, v6, &t_36), 0)) tn_panic(217, 12700353278, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(t_36, v3, &t_37), 0)) tn_panic(217, 12700353278, 0, 0);
t_32 = t_37;
break;
}
}
v7 = t_32;
tn_arr * t_38 = v0->f16;
int64_t t_39 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 12700353279, t_39, t_38->len);
S_graph_pool_Source * t_40 = ((S_graph_pool_Source * *)t_38->p)[t_39];
v8 = t_40;
uint8_t t_41 = v8->f4;
if ((!t_41)) {
continue;
}
int64_t t_42 = f__tick_source(v0, v8, v1, (v2 - v5));
v5 = (v5 + t_42);
S_vec3 t_43 = v8->f10;
v8->f11 = t_43;
}

}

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
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 12700353321, t_51, t_50->len);
int64_t t_52 = ((int64_t *)t_50->p)[t_51];
tn_arr * t_53 = v0->f1;
int64_t t_54 = (int64_t)18;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 12700353321, t_54, t_53->len);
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
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 12700353323, t_65, t_64->len);
int64_t t_66 = ((int64_t *)t_64->p)[t_65];
if ((t_66 != INT64_C(0))) {
tn_arr * t_67 = v0->f1;
int64_t t_68 = (int64_t)5;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_67->len, 0)) tn_panic(1, 12700353323, t_68, t_67->len);
int64_t t_69 = ((int64_t *)t_67->p)[t_68];
int64_t t_70 = v17 < v13 ? v17 : v13;
((int64_t *)t_67->p)[t_68] = (t_69 + (t_70 - v18));
}
tn_arr * t_71 = v0->f1;
int64_t t_72 = (int64_t)4;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 12700353324, t_72, t_71->len);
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
tn_arr * t_81 = tn_del_arr_new(0, 10, 4, 4396, 12700353326);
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
if (__builtin_expect((int32_t)v18 != v18, 0)) tn_panic(17, 12700353327, v18, 4);
int32_t t_82 = ((int32_t)v18);
{
for (v21 = 0; v21 < t_82; v21++) { 
S_vec3 t_83 = v1->f10;
v22 = t_83;
uint8_t t_84 = (((int64_t)v21) >= v12);
if (t_84) {
float t_85 = v1->f15;
t_84 = ((uint8_t)tn_lt_f32((0.0f), t_85));
}
uint8_t t_86 = t_84;
if (t_86) {
t_86 = (v9 > (1e-6f));
}
if (t_86) {
float t_87 = v1->f15;
float t_88 = v1->f15;
v23 = ((t_87 - v14) + (((float)(((int64_t)v21) - v12)) * t_88));
S_vec3 t_89 = v1->f11;
float t_90 = f_shader_fn_clamp_float_float_float((v23 / v9), (0.0f), (1.0f));
S_vec3 t_91 = f_shader_mul_vec3_float(v8, t_90);
S_vec3 t_92 = f_shader_add_vec3_vec3(t_89, t_91);
v22 = t_92;
}
int64_t t_93 = (int64_t)0;
float t_94 = v22.f0;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v20->len, 0)) tn_panic(1, 12700353333, t_93, v20->len);
((float *)v20->p)[t_93] = t_94;
int64_t t_95 = (int64_t)1;
float t_96 = v22.f1;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v20->len, 0)) tn_panic(1, 12700353334, t_95, v20->len);
((float *)v20->p)[t_95] = t_96;
int64_t t_97 = (int64_t)2;
float t_98 = v22.f2;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v20->len, 0)) tn_panic(1, 12700353335, t_97, v20->len);
((float *)v20->p)[t_97] = t_98;
uint8_t t_99 = f_emit_graph_pool(v0, v1, v20);
if ((!t_99)) {
tn_arr * t_100 = v0->f1;
int64_t t_101 = (int64_t)4;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 12700353337, t_101, t_100->len);
int64_t t_102 = ((int64_t *)t_100->p)[t_101];
((int64_t *)t_100->p)[t_101] = (t_102 + (v18 - ((int64_t)v21)));
break;
}
tn_arr * t_103 = v0->f1;
int64_t t_104 = (int64_t)3;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 12700353340, t_104, t_103->len);
int64_t t_105 = ((int64_t *)t_103->p)[t_104];
((int64_t *)t_103->p)[t_104] = (t_105 + INT64_C(1));
v19 = (v19 + INT64_C(1));
}

}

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
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700353350, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_2;
if (!t_6) {
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12700353350, t_8, t_7->len);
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
f__tick_graph_pool(v0, v1);
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 12700353352, t_14, t_13->len);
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
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 12700353358, 0, 0);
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
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_21), 0)) tn_panic(217, 12700353359, 0, 0);
v0->f20 = (t_21 % v4);
}
int32_t t_22 = v4;
{
for (v6 = 0; v6 < t_22; v6++) { 
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v5, v6, &t_23), 0)) tn_panic(217, 12700353361, 0, 0);
if (__builtin_expect(v4 == 0, 0)) tn_panic(2, 12700353361, 0, 0);
v7 = (t_23 % v4);
tn_arr * t_24 = v0->f14;
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 12700353362, t_25, t_24->len);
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
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 12700353369, t_38, t_37->len);
int64_t t_39 = ((int64_t *)t_37->p)[t_38];
((int64_t *)t_37->p)[t_38] = (t_39 + INT64_C(1));
}
}
}

}

tn_arr * t_40 = v0->f1;
int64_t t_41 = (int64_t)22;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 12700353372, t_41, t_40->len);
((int64_t *)t_40->p)[t_41] = INT64_C(0);
tn_arr * t_42 = v0->f1;
int64_t t_43 = (int64_t)23;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 12700353373, t_43, t_42->len);
((int64_t *)t_42->p)[t_43] = INT64_C(0);
tn_arr * t_44 = v0->f14;
int32_t t_45 = t_44->len;
int32_t t_46 = t_45;
{
for (v9 = 0; v9 < t_46; v9++) { 
tn_arr * t_47 = v0->f14;
int64_t t_48 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 12700353375, t_48, t_47->len);
S_graph_pool_Group * t_49 = ((S_graph_pool_Group * *)t_47->p)[t_48];
v10 = t_49;
uint8_t t_50 = f__lives_graph_pool(v10);
if ((!t_50)) {
continue;
}
f__look_graph_pool(v0, v9);
tn_arr * t_51 = v0->f1;
int64_t t_52 = (int64_t)22;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 12700353378, t_52, t_51->len);
int64_t t_53 = ((int64_t *)t_51->p)[t_52];
tn_arr * t_54 = v0->f2;
int64_t t_55 = (int64_t)0;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 12700353378, t_55, t_54->len);
int64_t t_56 = ((int64_t *)t_54->p)[t_55];
((int64_t *)t_51->p)[t_52] = (t_53 + t_56);
tn_arr * t_57 = v0->f1;
int64_t t_58 = (int64_t)23;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 12700353379, t_58, t_57->len);
int64_t t_59 = ((int64_t *)t_57->p)[t_58];
tn_arr * t_60 = v0->f2;
int64_t t_61 = (int64_t)1;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 12700353379, t_61, t_60->len);
int64_t t_62 = ((int64_t *)t_60->p)[t_61];
((int64_t *)t_57->p)[t_58] = (t_59 + t_62);
}

}

int64_t t_63 = f__tell_graph_pool(v0, 9, INT64_C(0), INT64_C(0));
int64_t t_64 = 24;
int64_t t_65 = INT64_C(0) + t_64;
tn_arr *r_66 = v0->f1; int64_t l_66 = r_66 ? r_66->len : 0; void *d_66 = r_66 ? r_66->p : 0;
int64_t t_67 = 8;
int64_t t_68 = INT64_C(0) + t_67;
tn_arr *r_69 = v0->f2; int64_t l_69 = r_69 ? r_69->len : 0; void *d_69 = r_69 ? r_69->p : 0;
if (__builtin_expect_with_probability(tn_fits(t_65, 0, 5, l_66) && tn_fits(t_68, 0, 5, l_69), 1, 1.0)) {
for (v11 = 0; v11 < 5; v11++) { 
int64_t t_70 = ((int64_t)24 + (int64_t)v11);
int64_t t_71 = ((int64_t *)d_69)[((int64_t)8 + (int64_t)v11)];
((int64_t *)d_66)[t_70] = t_71;
}
} else {
for (v11 = 0; v11 < 5; v11++) { 
tn_arr * t_72 = v0->f1;
int64_t t_73 = ((int64_t)24 + (int64_t)v11);
tn_arr * t_74 = v0->f2;
int64_t t_75 = ((int64_t)8 + (int64_t)v11);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 12700353382, t_75, t_74->len);
int64_t t_76 = ((int64_t *)t_74->p)[t_75];
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)t_72->len, 0)) tn_panic(1, 12700353382, t_73, t_72->len);
((int64_t *)t_72->p)[t_73] = t_76;
}

}

tn_arr * t_77 = v0->f1;
int64_t t_78 = (int64_t)23;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 12700353383, t_78, t_77->len);
int64_t t_79 = ((int64_t *)t_77->p)[t_78];
tn_arr * t_80 = v0->f2;
int64_t t_81 = (int64_t)8;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 12700353383, t_81, t_80->len);
int64_t t_82 = ((int64_t *)t_80->p)[t_81];
((int64_t *)t_77->p)[t_78] = (t_79 + t_82);
tn_arr * t_83 = v0->f1;
int64_t t_84 = (int64_t)21;
tn_arr * t_85 = v0->f2;
int64_t t_86 = ((int64_t)8 + (int64_t)5);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 12700353384, t_86, t_85->len);
int64_t t_87 = ((int64_t *)t_85->p)[t_86];
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_83->len, 0)) tn_panic(1, 12700353384, t_84, t_83->len);
((int64_t *)t_83->p)[t_84] = t_87;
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
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 4393, 12700353399);
return t_4;
}
int32_t t_5 = v0->f8;
tn_arr * t_6 = tn_del_arr_new(0, 1, 4, 4393, 12700353400);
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
tn_arr * t_12 = tn_del_arr_new(&sv0, 0, 4, 4393, 12700353402);
tn_arr * t_13 = t_12;
tn_side_exit(&sv0);
tn_arr * t_14 = t_13;
tn_del_out(dr_10);
return t_14;
}
tn_del_alive(v1, 0, 12700353403);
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
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 4393, 12700353406);
return t_18;
}
int32_t t_19 = v0->f32;
tn_del_alive(v1, 0, 12700353407);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = t_19;
}
tn_arr * t_20;
int32_t t_21 = v1->len;
uint8_t t_22 = (t_21 > (4 + 1));
switch (t_22) {
case INT64_C(1):
{
tn_arr * t_23 = tn_del_arr_new(0, 0, 4, 4393, 12700353409);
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
static inline uint8_t f__has_look(S_graph_pool_Pool * v0, S_graph_pool_Source * v1) {
uint8_t v2;
tn_arr * v3;
int32_t v4;
uint8_t t_1 = v1->f4;
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = v1->f26;
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1->f8;
t_4 = (t_5 < 0);
}
uint8_t t_6 = t_4;
if (!t_6) {
int64_t t_7 = v1->f7;
t_6 = (t_7 == INT64_C(0));
}
uint8_t t_8 = t_6;
if (!t_8) {
int64_t t_9 = v1->f23;
t_8 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_8;
if (!t_10) {
int32_t t_11 = v1->f32;
uint8_t t_12 = (t_11 >= 0);
if (t_12) {
uint8_t t_13 = v1->f35;
t_12 = (!t_13);
}
t_10 = t_12;
}
uint8_t t_14 = t_10;
if (!t_14) {
uint8_t t_15 = f__is_current(v0, v1);
t_14 = (!t_15);
}
if (t_14) {
return 0;
}
v2 = 0;
tn_arr * t_16 = f__groups_of(v1);
v3 = t_16;
tn_arr * t_17 = v3;
for (int64_t it_17 = 0; it_17 < t_17->len; it_17++) { 
v4 = ((int32_t *)t_17->p)[it_17];
uint8_t t_18 = f__is_group(v0, v4);
uint8_t t_19 = (!t_18);
if (!t_19) {
tn_arr * t_20 = v0->f14;
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 12700353417, t_21, t_20->len);
S_graph_pool_Group * t_22 = ((S_graph_pool_Group * *)t_20->p)[t_21];
uint8_t t_23 = t_22->f2;
t_19 = (!t_23);
}
if (t_19) {
return 0;
}
f__look_graph_pool(v0, v4);
tn_arr * t_24 = v0->f2;
int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 12700353419, t_25, t_24->len);
int64_t t_26 = ((int64_t *)t_24->p)[t_25];
if ((t_26 == INT64_C(0))) {
return 0;
}
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)4;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 12700353420, t_28, t_27->len);
int64_t t_29 = ((int64_t *)t_27->p)[t_28];
if ((t_29 != INT64_C(0))) {
v2 = 1;
}
}


return v2;
}
static inline uint8_t f__set_look(S_graph_pool_Pool * v0, int32_t v1, int64_t v2, S_vec4 v3) {
S_graph_pool_Source * v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_graph_pool_Source * v8;
tn_arr * t_1 = v0->f16;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353426, t_2, t_1->len);
S_graph_pool_Source * t_3 = ((S_graph_pool_Source * *)t_1->p)[t_2];
v4 = t_3;
uint8_t t_4 = f__has_look(v0, v4);
if ((!t_4)) {
return 0;
}
uint8_t t_5 = f__is_plain_graph_pool(v3);
if ((!t_5)) {
tn_arr * t_6 = f__groups_of(v4);
tn_arr * t_7 = t_6;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) { 
v5 = ((int32_t *)t_7->p)[it_7];
v6 = 0;
tn_arr * t_9 = v0->f16;
int32_t t_10 = t_9->len;
int32_t t_11 = t_10;
tn_arr *r_12 = v0->f16; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_11, l_12) && tn_counts_in(v6, INT64_C(1), 0, t_11), 1, 1.0)) {
for (v7 = 0; v7 < t_11; v7++) { 
S_graph_pool_Source * t_13 = ((S_graph_pool_Source * *)d_12)[(int64_t)v7];
v8 = t_13;
uint8_t t_14 = (v7 != v1);
if (t_14) {
uint8_t t_15 = f__owns_graph_pool(v8, v5);
t_14 = t_15;
}
uint8_t t_16 = t_14;
if (t_16) {
S_vec4 t_17 = v8->f25;
uint8_t t_18 = f__is_plain_graph_pool(t_17);
t_16 = (!t_18);
}
uint8_t t_19 = t_16;
if (t_19) {
uint8_t t_20 = f__is_current(v0, v8);
t_19 = t_20;
}
if (t_19) {
v6 = (v6 + 1);
}
}
} else {
for (v7 = 0; v7 < t_11; v7++) { 
tn_arr * t_21 = v0->f16;
int64_t t_22 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12700353432, t_22, t_21->len);
S_graph_pool_Source * t_23 = ((S_graph_pool_Source * *)t_21->p)[t_22];
v8 = t_23;
uint8_t t_24 = (v7 != v1);
if (t_24) {
uint8_t t_25 = f__owns_graph_pool(v8, v5);
t_24 = t_25;
}
uint8_t t_26 = t_24;
if (t_26) {
S_vec4 t_27 = v8->f25;
uint8_t t_28 = f__is_plain_graph_pool(t_27);
t_26 = (!t_28);
}
uint8_t t_29 = t_26;
if (t_29) {
uint8_t t_30 = f__is_current(v0, v8);
t_29 = t_30;
}
if (t_29) {
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_31), 0)) tn_panic(217, 12700353433, 0, 0);
v6 = t_31;
}
}

}

if ((v6 >= 16)) {
return 0;
}
}


}
int64_t t_32 = v4->f24;
if ((v2 != t_32)) {
return 0;
}
v4->f25 = v3;
int64_t t_33 = v4->f24;
v4->f24 = (t_33 + INT64_C(1));
v4->f27 = 1;
return 1;
}
static inline uint8_t f_is_shown(S_graph_pool_Pool * v0) {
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
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)20;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353453, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(0);
v1 = 1;
uint8_t t_3 = f_is_shown(v0);
v2 = (!t_3);
int32_t t_4;
uint8_t t_5 = v2;
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = v0->f14;
int32_t t_7 = t_6->len;
t_4 = t_7;
break;
}
default: {
t_4 = 0;
break;
}
}
tn_arr * t_8 = tn_arr_fill(t_4, &(uint8_t){ 0 }, 1, 12700353456);
v3 = t_8;
tn_arr * t_9 = v0->f14;
int32_t t_10 = t_9->len;
int32_t t_11 = t_10;
{
for (v4 = 0; v4 < t_11; v4++) { 
tn_arr * t_12 = v0->f14;
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 12700353458, t_13, t_12->len);
S_graph_pool_Group * t_14 = ((S_graph_pool_Group * *)t_12->p)[t_13];
v5 = t_14;
uint8_t t_15 = f__lives_graph_pool(v5);
uint8_t t_16 = (!t_15);
if (!t_16) {
uint8_t t_17 = v5->f2;
t_16 = (!t_17);
}
if (t_16) {
continue;
}
v6 = 0;
v7 = 0;
v8 = 1;
tn_arr * t_18 = v0->f16;
tn_arr * t_19 = t_18;
int32_t t_20 = t_19->len;
for (int64_t it_19 = 0; it_19 < t_20; it_19++) { 
v9 = ((S_graph_pool_Source * *)t_19->p)[it_19];
uint8_t t_21 = f__owns_graph_pool(v9, v4);
uint8_t t_22 = (!t_21);
if (!t_22) {
uint8_t t_23 = f__is_current(v0, v9);
t_22 = (!t_23);
}
if (t_22) {
continue;
}
uint8_t t_24 = v9->f27;
if (t_24) {
v7 = 1;
}
S_vec4 t_25 = v9->f25;
uint8_t t_26 = f__is_plain_graph_pool(t_25);
if (t_26) {
continue;
}
if ((v6 >= 16)) {
v8 = 0;
continue;
}
tn_arr * t_27 = v0->f3;
int64_t t_28 = (int64_t)v6;
int64_t t_29 = v9->f7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 12700353471, t_28, t_27->len);
((int64_t *)t_27->p)[t_28] = t_29;
int64_t t_30 = v6;
int64_t t_31 = 4;
int64_t t_32 = t_30 * t_31;
int64_t t_33 = INT64_C(0) + t_32;
tn_arr *r_34 = v0->f6; int64_t l_34 = r_34 ? r_34->len : 0; void *d_34 = r_34 ? r_34->p : 0;
if (__builtin_expect_with_probability(t_32 == (int32_t)t_32 && tn_fits(t_33, 0, 4, l_34), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) { 
int64_t t_35 = (((int64_t)v6 * (int64_t)4) + (int64_t)v10);
S_vec4 t_36 = v9->f25;
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 0,1,2,3,0 } };
int64_t t_38 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)((tn_str *)&s_37)->len, 0)) tn_panic(1, 12700353472, t_38, ((tn_str *)&s_37)->len);
int32_t t_39 = (uint8_t)((tn_str *)&s_37)->d[t_38];
float t_40 = f_shader_at_vec4(t_36, t_39);
((float *)d_34)[t_35] = t_40;
}
} else {
for (v10 = 0; v10 < 4; v10++) { 
tn_arr * t_41 = v0->f6;
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(v6, 4, &t_42), 0)) tn_panic(217, 12700353472, 0, 0);
int64_t t_43 = ((int64_t)t_42 + (int64_t)v10);
S_vec4 t_44 = v9->f25;
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 0,1,2,3,0 } };
int64_t t_46 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)((tn_str *)&s_45)->len, 0)) tn_panic(1, 12700353472, t_46, ((tn_str *)&s_45)->len);
int32_t t_47 = (uint8_t)((tn_str *)&s_45)->d[t_46];
float t_48 = f_shader_at_vec4(t_44, t_47);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_41->len, 0)) tn_panic(1, 12700353472, t_43, t_41->len);
((float *)t_41->p)[t_43] = t_48;
}

}

v6 = (v6 + 1);
}


if ((!v8)) {
v1 = 0;
continue;
}
uint8_t t_49 = v7;
if (!t_49) {
t_49 = (v6 > 0);
}
if (t_49) {
f__look_graph_pool(v0, v4);
tn_arr * t_50 = v0->f2;
int64_t t_51 = (int64_t)5;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 12700353482, t_51, t_50->len);
int64_t t_52 = ((int64_t *)t_50->p)[t_51];
if ((t_52 != INT64_C(0))) {
if (v2) {
int64_t t_53 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700353483, t_53, v3->len);
((tn_u8 *)v3->p)[t_53] = 1;
}
continue;
}
}
int64_t t_54 = f__tell_graph_pool(v0, 27, ((int64_t)v4), ((int64_t)v6));
v11 = t_54;
tn_arr * t_55 = v0->f1;
int64_t t_56 = (int64_t)20;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 12700353488, t_56, t_55->len);
int64_t t_57 = ((int64_t *)t_55->p)[t_56];
((int64_t *)t_55->p)[t_56] = (t_57 + v11);
if ((v11 == INT64_C(0))) {
uint8_t t_58 = v7;
if (!t_58) {
t_58 = (v6 > 0);
}
if (t_58) {
v1 = 0;
}
} else {
uint8_t t_59 = v2;
if (t_59) {
t_59 = v7;
}
if (t_59) {
int64_t t_60 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v3->len, 0)) tn_panic(1, 12700353491, t_60, v3->len);
((tn_u8 *)v3->p)[t_60] = 1;
}
}
}

}

if ((!v2)) {
return v1;
}
tn_arr * t_61 = v0->f16;
tn_arr * t_62 = t_61;
int32_t t_63 = t_62->len;
int64_t l_64 = v3->len; void *d_64 = (void *)v3->p;
char *m_65 = tn_mark();
int64_t dr_66 = tn_del_in();
for (int64_t it_62 = 0; it_62 < t_63; it_62++) { tn_release(m_65); tn_del_round(dr_66);
v12 = ((S_graph_pool_Source * *)t_62->p)[it_62];
uint8_t t_67 = v12->f4;
uint8_t t_68 = (!t_67);
if (!t_68) {
uint8_t t_69 = v12->f27;
t_68 = (!t_69);
}
if (t_68) {
continue;
}
tn_arr * t_70 = f__groups_of(v12);
v13 = t_70;
uint8_t t_71 = f__is_current(v0, v12);
uint8_t t_72 = t_71;
if (t_72) {
int32_t t_73 = v13->len;
t_72 = (t_73 > 0);
}
uint8_t t_74 = t_72;
if (t_74) {
tn_arr *x_75 = v13;
int64_t n_75 = x_75->len;
int32_t *p_75 = x_75->p;
uint8_t t_75 = 1;
struct c_mesh_reduce_758 c_mesh_reduce_758 = { p_75, 0, v3 };
if (tn_par(w_mesh_reduce_701, &c_mesh_reduce_758, sizeof c_mesh_reduce_758, n_75, 7, 1)) {
t_75 = !tn_par_any();
} else {
for (int64_t i_75 = 0; i_75 < n_75; i_75++) {
v14 = p_75[i_75];
int32_t t_76 = v3->len;
uint8_t t_77 = (v14 < t_76);
if (t_77) {
int64_t t_78 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_64, 0)) tn_panic(1, 12700353497, t_78, l_64);
uint8_t t_79 = ((tn_u8 *)d_64)[t_78];
t_77 = t_79;
}
if (!t_77) { t_75 = 0; break; }
}
}
t_74 = t_75;
}
if (t_74) {
v12->f27 = 0;
} else {
v1 = 0;
}
}
tn_release(m_65); tn_del_round(dr_66);
 tn_del_out(dr_66);
uint8_t t_80 = v1;
if (t_80) {
uint8_t t_81 = f_is_shown(v0);
t_80 = t_81;
}
return t_80;
}
static void f_draw_graph_pool(S_graph_pool_Pool * v0) {
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700353503, t_4, t_3->len);
int64_t t_5 = ((int64_t *)t_3->p)[t_4];
t_2 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_2;
if (!t_6) {
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12700353503, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
t_6 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_6;
if (!t_10) {
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 12700353503, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
t_10 = (t_13 != INT64_C(0));
}
if (t_10) {
return;
}
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 12700353504, t_15, t_14->len);
((int64_t *)t_14->p)[t_15] = INT64_C(1);
tn_arr * t_16 = v0->f1;
int64_t t_17 = (int64_t)19;
int64_t t_18 = f__tell_graph_pool(v0, 26, INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 12700353505, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = t_18;
uint8_t t_19 = f__paint_graph_pool(v0);
}
static inline uint8_t f_redraw(S_graph_pool_Pool * v0) {
uint8_t t_1 = f_is_blocked(v0);
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700353511, t_4, t_3->len);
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
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_3->len, 0)) tn_panic(1, 12700353520, t_9, t_3->len);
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
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12700353527, t_22, t_21->len);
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
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 12700353529, t_26, t_25->len);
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
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700353544, t_6, t_4->len);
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
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 12700353544, t_12, t_10->len);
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
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v0, t_2, &t_4), 0)) tn_panic(217, 12700353546, 0, 0);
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
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_15->len, 0)) tn_panic(1, 12700353550, t_17, t_15->len);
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
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 12700353556, t_8, t_6->len);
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
uint8_t t_2 = f__has_look(v0, v1);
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
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4393, 12700353572);
v3 = t_1;
tn_arr * t_2 = v0->f16;
int32_t t_3 = t_2->len;
int32_t t_4 = t_3;
{
for (v4 = 0; v4 < t_4; v4++) { 
tn_arr * t_5 = v0->f16;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 12700353574, t_6, t_5->len);
S_graph_pool_Source * t_7 = ((S_graph_pool_Source * *)t_5->p)[t_6];
v5 = t_7;
uint8_t t_8 = f__is_target(v0, v5, v1);
if (t_8) {
tn_del_alive(v3, 0, 12700353575);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
((int32_t *)v3->p)[v3->len++] = v4;
}
}

}

tn_arr *x_9 = v3;
int64_t n_9 = x_9->len;
int32_t *p_9 = x_9->p;
tn_arr *t_9 = tn_arr_new(n_9, 8, 12700353577);
int64_t *o_9 = t_9->p;
struct c_mesh_reduce_759 c_mesh_reduce_759 = { p_9, o_9, v0 };
if (tn_par(w_mesh_reduce_702, &c_mesh_reduce_759, sizeof c_mesh_reduce_759, n_9, 10, 0)) {
} else {
for (int64_t i_9 = 0; i_9 < n_9; i_9++) {
v6 = p_9[i_9];
tn_arr * t_10 = v0->f16;
int64_t t_11 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 12700353577, t_11, t_10->len);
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
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v7), 2, &t_19), 0)) tn_panic(217, 12700353580, 0, 0);
tn_arr * t_20 = tn_arr_fill(t_19, &(int64_t){ INT64_C(0) }, 8, 12700353580);
v0->f9 = t_20;
tn_arr * t_21 = v0->f0;
int64_t t_22 = (int64_t)19;
tn_arr * t_23 = v0->f9;
void * t_24 = f__long_at(t_23, INT64_C(0));
int64_t t_25 = f_address(t_24);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 12700353581, t_22, t_21->len);
((int64_t *)t_21->p)[t_22] = t_25;
}
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 12700353583, v7, 4);
int32_t t_26 = ((int32_t)v7);
int64_t l_27 = v3->len; void *d_27 = (void *)v3->p;
tn_arr *r_28 = v0->f9; int64_t l_28 = r_28 ? r_28->len : 0; void *d_28 = r_28 ? r_28->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_26, l_28) && tn_fits(INT64_C(0), 0, t_26, l_27), 1, 1.0)) {
for (v8 = 0; v8 < t_26; v8++) { 
int64_t t_29 = (int64_t)v8;
int32_t t_30 = ((int32_t *)d_27)[(int64_t)v8];
((int64_t *)d_28)[t_29] = ((int64_t)t_30);
}
} else {
for (v8 = 0; v8 < t_26; v8++) { 
tn_arr * t_31 = v0->f9;
int64_t t_32 = (int64_t)v8;
int64_t t_33 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_27, 0)) tn_panic(1, 12700353583, t_33, l_27);
int32_t t_34 = ((int32_t *)d_27)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 12700353583, t_32, t_31->len);
((int64_t *)t_31->p)[t_32] = ((int64_t)t_34);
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
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700353590, t_5, t_4->len);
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
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353598, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = t_3;
tn_arr * t_4 = v0->f4;
int64_t t_5 = (int64_t)1;
int64_t t_6 = v1->f24;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 12700353599, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = t_6;
tn_arr * t_7 = v0->f4;
int64_t t_8 = (int64_t)2;
int64_t t_9 = v1->f29;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12700353600, t_8, t_7->len);
((int64_t *)t_7->p)[t_8] = t_9;
tn_arr * t_10 = v0->f4;
int64_t t_11 = (int64_t)3;
int64_t t_12 = v1->f34;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 12700353601, t_11, t_10->len);
((int64_t *)t_10->p)[t_11] = t_12;
tn_arr * t_13 = v0->f4;
int64_t t_14 = (int64_t)4;
int32_t t_15 = v1->f0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 12700353602, t_14, t_13->len);
((int64_t *)t_13->p)[t_14] = ((int64_t)t_15);
tn_arr * t_16 = v0->f4;
int64_t t_17 = (int64_t)5;
int64_t t_18 = f__definition_graph_pool(v1);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 12700353603, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = t_18;
tn_arr * t_19 = v0->f4;
int64_t t_20 = (int64_t)6;
uint8_t t_21 = f__is_base(v0, v1);
int64_t t_22 = f_yes_gpu(t_21);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 12700353604, t_20, t_19->len);
((int64_t *)t_19->p)[t_20] = t_22;
tn_arr *r_23 = v0->f7; int64_t l_23 = r_23 ? r_23->len : 0; void *d_23 = r_23 ? r_23->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 4, l_23), 1, 1.0)) {
for (v2 = 0; v2 < 4; v2++) { 
int64_t t_24 = (int64_t)v2;
S_vec4 t_25 = v1->f25;
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 0,1,2,3,0 } };
int64_t t_27 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)((tn_str *)&s_26)->len, 0)) tn_panic(1, 12700353605, t_27, ((tn_str *)&s_26)->len);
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
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)((tn_str *)&s_33)->len, 0)) tn_panic(1, 12700353605, t_34, ((tn_str *)&s_33)->len);
int32_t t_35 = (uint8_t)((tn_str *)&s_33)->d[t_34];
float t_36 = f_shader_at_vec4(t_32, t_35);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 12700353605, t_31, t_30->len);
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
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 12700353608, t_40, t_39->len);
((float *)t_39->p)[t_40] = t_41;
tn_arr * t_42 = v0->f7;
int64_t t_43 = (int64_t)5;
float t_44 = v3.f1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 12700353609, t_43, t_42->len);
((float *)t_42->p)[t_43] = t_44;
tn_arr * t_45 = v0->f7;
int64_t t_46 = (int64_t)6;
float t_47 = v3.f2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 12700353610, t_46, t_45->len);
((float *)t_45->p)[t_46] = t_47;
}
static inline uint8_t f__succeed(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int32_t v2, tn_arr * v3) {
int32_t v4;
int64_t t_1 = f__live_groups(v0);
tn_arr * t_2 = v0->f5;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 12700353615, t_3, t_2->len);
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
tn_del_alive(t_10, 0, 12700353619);
if (__builtin_expect(t_10->len == t_10->cap, 0)) tn_grow(t_10, 4);
((int32_t *)t_10->p)[t_10->len++] = t_11;
}
tn_arr * t_12 = v1->f1;
v1->f36 = t_12;
tn_arr * t_13 = tn_arr_slice(v3, 0, (int64_t)8, 4, 12700353621);
v1->f1 = t_13;
v1->f32 = v4;
v1->f35 = 0;
int64_t t_14 = v1->f34;
v1->f34 = (t_14 + INT64_C(1));
int64_t t_15 = v1->f29;
v1->f29 = (t_15 + INT64_C(1));
tn_arr * t_16 = v0->f0;
int64_t t_17 = (int64_t)4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 12700353626, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = INT64_C(1);
tn_arr * t_18 = v0->f1;
int64_t t_19 = (int64_t)0;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 12700353627, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
((int64_t *)t_18->p)[t_19] = (t_20 + INT64_C(1));
uint8_t t_21 = f__say_graph_pool(v0, 0);
return t_21;
}
static inline uint8_t f__take_back_graph_pool(S_graph_pool_Pool * v0, S_graph_pool_Source * v1, int64_t v2) {
int32_t v3;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353632, t_2, t_1->len);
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
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 12700353633, t_19, t_17->len);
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
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_27->len, 0)) tn_panic(1, 12700353635, t_30, t_27->len);
int32_t t_31 = ((int32_t *)t_27->p)[t_30];
v3 = t_31;
uint8_t t_32 = f__is_group(v0, v3);
uint8_t t_33 = (!t_32);
if (!t_33) {
tn_arr * t_34 = v0->f14;
int64_t t_35 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 12700353636, t_35, t_34->len);
S_graph_pool_Group * t_36 = ((S_graph_pool_Group * *)t_34->p)[t_35];
uint8_t t_37 = t_36->f4;
t_33 = (!t_37);
}
if (t_33) {
return 0;
}
tn_arr * t_38 = v1->f33;
if (__builtin_expect(t_38->len == 0, 0)) tn_panic(4, 12700353637, 0, 0);
int32_t t_39 = ((int32_t *)t_38->p)[--t_38->len];
v1->f32 = t_39;
}
int32_t t_40 = v1->f32;
v1->f35 = (t_40 >= 0);
tn_arr * t_41 = v1->f36;
tn_arr * t_42 = tn_arr_copy(t_41, 4, 12700353640);
v1->f1 = t_42;
int64_t t_43 = v1->f34;
v1->f34 = (t_43 + INT64_C(1));
int64_t t_44 = v1->f29;
v1->f29 = (t_44 + INT64_C(1));
tn_arr * t_45 = v0->f0;
int64_t t_46 = (int64_t)4;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 12700353643, t_46, t_45->len);
((int64_t *)t_45->p)[t_46] = INT64_C(1);
return 1;
}
static inline uint8_t f_reset_graph_pool(S_graph_pool_Pool * v0) {
tn_arr * v1;
int32_t v2;
S_graph_pool_Group * v3;
int32_t v4;
int32_t v5;
S_graph_pool_Source * v6;
tn_arr * t_1 = v0->f0;
v1 = t_1;
int64_t t_2 = (int64_t)6;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353652, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
if ((t_3 == INT64_C(0))) {
tn_arr * t_4 = v0->f14;
int32_t t_5 = t_4->len;
tn_arr * t_6 = tn_arr_fill(t_5, &(uint8_t){ 0 }, 1, 12700353653);
v0->f15 = t_6;
int64_t t_7 = (int64_t)9;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353654, t_7, v1->len);
((int64_t *)v1->p)[t_7] = INT64_C(0);
}
int64_t t_8 = (int64_t)6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353656, t_8, v1->len);
((int64_t *)v1->p)[t_8] = INT64_C(1);
int64_t t_9 = (int64_t)8;
tn_arr * t_10 = v0->f14;
int32_t t_11 = t_10->len;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353657, t_9, v1->len);
((int64_t *)v1->p)[t_9] = ((int64_t)t_11);
int64_t t_12 = (int64_t)10;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353658, t_12, v1->len);
((int64_t *)v1->p)[t_12] = INT64_C(4294967295);
int64_t t_13 = (int64_t)11;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353659, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
((int64_t *)v1->p)[t_13] = (t_14 + INT64_C(1));
int64_t t_15 = (int64_t)5;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353660, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
uint8_t t_17 = (t_16 == INT64_C(0));
if (!t_17) {
S_gpu_Gpu * t_18 = v0->f10;
uint8_t t_19 = f_healthy_gpu(t_18);
t_17 = (!t_19);
}
if (t_17) {
int64_t t_20 = (int64_t)7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353661, t_20, v1->len);
((int64_t *)v1->p)[t_20] = INT64_C(1);
uint8_t t_21 = f__say_graph_pool(v0, 15);
return t_21;
}
int64_t t_22 = (int64_t)7;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353664, t_22, v1->len);
int64_t t_23 = ((int64_t *)v1->p)[t_22];
if ((t_23 != INT64_C(0))) {
uint8_t t_24 = f__say_graph_pool(v0, 16);
return t_24;
}
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353665, t_25, v1->len);
int64_t t_26 = ((int64_t *)v1->p)[t_25];
uint8_t t_27 = (t_26 != INT64_C(0));
if (!t_27) {
S_gpu_Gpu * t_28 = v0->f10;
uint8_t t_29 = f_can_update_shared(t_28);
t_27 = (!t_29);
}
if (t_27) {
uint8_t t_30 = f__say_graph_pool(v0, 17);
return t_30;
}
tn_arr * t_31 = v0->f14;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
{
for (v2 = 0; v2 < t_33; v2++) { 
tn_arr * t_34 = v0->f14;
int64_t t_35 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 12700353667, t_35, t_34->len);
S_graph_pool_Group * t_36 = ((S_graph_pool_Group * *)t_34->p)[t_35];
v3 = t_36;
v3->f2 = 0;
tn_arr * t_37 = v0->f15;
int64_t t_38 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 12700353669, t_38, t_37->len);
uint8_t t_39 = ((tn_u8 *)t_37->p)[t_38];
if (t_39) {
continue;
}
uint8_t t_40 = f__lives_graph_pool(v3);
uint8_t t_41 = t_40;
if (t_41) {
int64_t t_42 = (int64_t)9;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353670, t_42, v1->len);
int64_t t_43 = ((int64_t *)v1->p)[t_42];
int64_t t_44 = f__tell_graph_pool(v0, 28, ((int64_t)v2), t_43);
t_41 = (t_44 == INT64_C(0));
}
if (t_41) {
int64_t t_45 = (int64_t)10;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353671, t_45, v1->len);
((int64_t *)v1->p)[t_45] = ((int64_t)v2);
return 0;
}
tn_arr * t_46 = v0->f15;
int64_t t_47 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 12700353674, t_47, t_46->len);
((tn_u8 *)t_46->p)[t_47] = 1;
int64_t t_48 = (int64_t)9;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353675, t_48, v1->len);
int64_t t_49 = ((int64_t *)v1->p)[t_48];
((int64_t *)v1->p)[t_48] = (t_49 + INT64_C(1));
}

}

int64_t t_50 = f__tell_graph_pool(v0, 29, INT64_C(0), INT64_C(0));
tn_arr * t_51 = tn_del_arr_new(0, 6, 4, 4393, 12700353678);
((int32_t *)t_51->p)[0] = 18;
((int32_t *)t_51->p)[1] = 20;
((int32_t *)t_51->p)[2] = 19;
((int32_t *)t_51->p)[3] = 21;
((int32_t *)t_51->p)[4] = 22;
((int32_t *)t_51->p)[5] = 2;
tn_arr * t_52 = t_51;
int32_t t_53 = t_52->len;
for (int64_t it_52 = 0; it_52 < t_53; it_52++) { 
v4 = ((int32_t *)t_52->p)[it_52];
tn_arr * t_54 = v0->f1;
int64_t t_55 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 12700353678, t_55, t_54->len);
((int64_t *)t_54->p)[t_55] = INT64_C(0);
}


tn_arr * t_56 = v0->f16;
int32_t t_57 = t_56->len;
int32_t t_58 = t_57;
tn_side sv0; tn_side_enter(&sv0);
char *m_59 = tn_mark();
int64_t dr_60 = tn_del_in();
{
for (v5 = 0; v5 < t_58; v5++) { tn_release(m_59); tn_del_round(dr_60);
tn_arr * t_61 = v0->f16;
int64_t t_62 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 12700353680, t_62, t_61->len);
S_graph_pool_Source * t_63 = ((S_graph_pool_Source * *)t_61->p)[t_62];
v6 = t_63;
uint8_t t_64 = v6->f4;
if (t_64) {
tn_ks = &sv0; tn_ksd = 0;
f__drop_graph_pool(v0, v5);
}
}
tn_release(m_59); tn_del_round(dr_60);
}
tn_side_exit(&sv0); tn_del_out(dr_60);
int64_t t_65 = (int64_t)4;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353683, t_65, v1->len);
((int64_t *)v1->p)[t_65] = INT64_C(1);
int64_t t_66 = (int64_t)6;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v1->len, 0)) tn_panic(1, 12700353684, t_66, v1->len);
((int64_t *)v1->p)[t_66] = INT64_C(0);
uint8_t t_67 = f__say_graph_pool(v0, 0);
return t_67;
}
static inline int64_t f_operate_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5) {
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
void * t_5 = f__long_at(t_1, INT64_C(0));
int64_t t_6 = f_address(t_5);
return t_6;
}
S_gpu_Gpu * t_7 = v0->f10;
void * t_8 = t_7->f0;
v6 = t_8;
S_gpu_Gpu * t_9 = v0->f10;
void * t_10 = v2->f0;
t_9->f0 = t_10;
v7 = INT64_C(0);
{
for (v8 = 0; v8 < 1; v8++) { 
int64_t t_11 = f__work_graph_pool(v0, v1, v3, v4, v5);
v7 = t_11;
}

}

S_gpu_Gpu * t_12 = v0->f10;
t_12->f0 = v6;
return v7;
}
static tn_arr * f__floats_graph_pool(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_arr_fill(v1, &(float){ (0.0f) }, 4, 12700353703);
v2 = t_1;
void * t_2 = f__float_at(v2, INT64_C(0));
f__bring_graph_pool(t_2, v0, (INT64_C(4) * ((int64_t)((int64_t)v1))));
return v2;
}
static tn_arr * f__definition_at(void * v0) {
tn_arr * t_1 = f__floats_graph_pool(v0, 11);
int64_t t_2 = ((int64_t)11 - (int64_t)1);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 12700353710, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
int32_t t_4 = tn_f2i32(t_3);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(3, t_4, &t_5), 0)) tn_panic(217, 12700353710, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(11, t_5, &t_6), 0)) tn_panic(217, 12700353710, 0, 0);
tn_arr * t_7 = f__floats_graph_pool(v0, t_6);
return t_7;
}
static inline int64_t f__work_graph_pool(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
tn_arr * v5;
tn_arr * v6;
S_graph_pool_Group * v7;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353715, v2, 4);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 12700353715, v3, 4);
tn_arr * t_2 = f__definition_at(v4);
uint8_t t_3 = f_define(v0, ((int32_t)v2), ((int32_t)v3), t_2);
int64_t t_4 = f_yes_gpu(t_3);
return t_4;
break;
}
case INT64_C(2):
{
tn_arr * t_5 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353716, v2, 4);
int64_t t_6 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 12700353716, t_6, t_5->len);
S_graph_pool_Effect * t_7 = ((S_graph_pool_Effect * *)t_5->p)[t_6];
S_graph_pool_Rules * t_8 = t_7->f2;
int32_t t_9 = t_8->f0;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 12700353716, v3, 4);
t_8->f0 = (t_9 | ((int32_t)v3));
break;
}
case INT64_C(3):
{
tn_arr * t_10 = tn_arr_fill(6, &(int64_t){ INT64_C(0) }, 8, 12700353718);
v5 = t_10;
void * t_11 = f__long_at(v5, INT64_C(0));
f__bring_graph_pool(t_11, v4, INT64_C(48));
uint8_t t_12 = f_shed(v0, v5);
int64_t t_13 = f_yes_gpu(t_12);
return t_13;
break;
}
case INT64_C(4):
{
tn_arr * t_14 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353722, v2, 4);
int64_t t_15 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 12700353722, t_15, t_14->len);
S_graph_pool_Effect * t_16 = ((S_graph_pool_Effect * *)t_14->p)[t_15];
tn_arr * t_17 = t_16->f3;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 12700353722, v3, 4);
int64_t t_18 = (int64_t)((int32_t)v3);
tn_arr * t_19 = f__floats_graph_pool(v4, 1);
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 12700353722, t_20, t_19->len);
float t_21 = ((float *)t_19->p)[t_20];
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 12700353722, t_18, t_17->len);
((float *)t_17->p)[t_18] = t_21;
break;
}
case INT64_C(5):
{
tn_arr * t_22 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353723, v2, 4);
int64_t t_23 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 12700353723, t_23, t_22->len);
S_graph_pool_Effect * t_24 = ((S_graph_pool_Effect * *)t_22->p)[t_23];
tn_arr * t_25 = f__floats_graph_pool(v4, 8);
t_24->f3 = t_25;
break;
}
case INT64_C(6):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353724, v2, 4);
int64_t t_26 = f_make_source(v0, ((int32_t)v2));
return t_26;
break;
}
case INT64_C(22):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353725, v2, 4);
tn_arr * t_27 = f__floats_graph_pool(v4, 10);
tn_arr * t_28;
uint8_t t_29 = (v3 != INT64_C(0));
switch (t_29) {
case INT64_C(1):
{
tn_arr * t_30 = f__floats_graph_pool(v4, 18);
tn_arr * t_31 = tn_arr_slice(t_30, 10, (int64_t)18, 4, 12700353725);
t_28 = t_31;
break;
}
default: {
tn_arr * t_32 = tn_del_arr_new(0, 0, 4, 4396, 12700353725);
t_28 = t_32;
break;
}
}
uint8_t t_33 = f__burst_graph_pool(v0, ((int32_t)v2), t_27, t_28, ((tn_enum *)&tags[1]));
int64_t t_34 = f_yes_gpu(t_33);
return t_34;
break;
}
case INT64_C(23):
{
uint8_t t_35 = f_begin_graph_pool(v0, (v2 != INT64_C(0)));
int64_t t_36 = f_yes_gpu(t_35);
return t_36;
break;
}
case INT64_C(24):
{
tn_arr * t_37 = f__floats_graph_pool(v4, 1);
int64_t t_38 = (int64_t)0;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 12700353727, t_38, t_37->len);
float t_39 = ((float *)t_37->p)[t_38];
uint8_t t_40 = f_step_graph_pool(v0, t_39);
int64_t t_41 = f_yes_gpu(t_40);
return t_41;
break;
}
case INT64_C(25):
{
f_draw_graph_pool(v0);
break;
}
case INT64_C(26):
{
uint8_t t_42 = f_redraw(v0);
int64_t t_43 = f_yes_gpu(t_42);
return t_43;
break;
}
case INT64_C(27):
{
tn_arr * t_44 = v0->f0;
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_44->len, 0)) tn_panic(1, 12700353731, t_45, t_44->len);
((int64_t *)t_44->p)[t_45] = INT64_C(0);
tn_arr * t_46 = v0->f0;
int64_t t_47 = (int64_t)2;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 12700353732, t_47, t_46->len);
((int64_t *)t_46->p)[t_47] = INT64_C(0);
tn_arr * t_48 = v0->f0;
int64_t t_49 = (int64_t)3;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 12700353733, t_49, t_48->len);
((int64_t *)t_48->p)[t_49] = INT64_C(0);
break;
}
case INT64_C(28):
{
int64_t t_50 = f__targets_graph_pool(v0, v2, v3);
return t_50;
break;
}
case INT64_C(29):
{
int64_t t_51 = f__find_graph_pool(v0, v2, v3);
return t_51;
break;
}
case INT64_C(30):
{
tn_arr * t_52 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353737, v2, 4);
int64_t t_53 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 12700353737, t_53, t_52->len);
S_graph_pool_Source * t_54 = ((S_graph_pool_Source * *)t_52->p)[t_53];
f__describe_graph_pool(v0, t_54);
break;
}
case INT64_C(31):
{
tn_arr * t_55 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353738, v2, 4);
int64_t t_56 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_55->len, 0)) tn_panic(1, 12700353738, t_56, t_55->len);
S_graph_pool_Source * t_57 = ((S_graph_pool_Source * *)t_55->p)[t_56];
tn_arr * t_58 = t_57->f1;
void * t_59 = f__float_at(t_58, INT64_C(0));
f__bring_graph_pool(v4, t_59, INT64_C(32));
break;
}
case INT64_C(32):
{
tn_arr * t_60 = f__floats_graph_pool(v4, 4);
v6 = t_60;
uint8_t t_61 = f_is_blocked(v0);
uint8_t t_62 = (!t_61);
if (t_62) {
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353741, v2, 4);
int64_t t_63 = (int64_t)0;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v6->len, 0)) tn_panic(1, 12700353741, t_63, v6->len);
float t_64 = ((float *)v6->p)[t_63];
int64_t t_65 = (int64_t)1;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v6->len, 0)) tn_panic(1, 12700353741, t_65, v6->len);
float t_66 = ((float *)v6->p)[t_65];
int64_t t_67 = (int64_t)2;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v6->len, 0)) tn_panic(1, 12700353741, t_67, v6->len);
float t_68 = ((float *)v6->p)[t_67];
int64_t t_69 = (int64_t)3;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v6->len, 0)) tn_panic(1, 12700353741, t_69, v6->len);
float t_70 = ((float *)v6->p)[t_69];
S_vec4 t_71 = f_shader_new_vec4_float_float_float_float(t_64, t_66, t_68, t_70);
uint8_t t_72 = f__set_look(v0, ((int32_t)v2), v3, t_71);
t_62 = t_72;
}
int64_t t_73 = f_yes_gpu(t_62);
return t_73;
break;
}
case INT64_C(33):
{
uint8_t t_74 = f_is_blocked(v0);
uint8_t t_75 = (!t_74);
if (t_75) {
tn_arr * t_76 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353743, v2, 4);
int64_t t_77 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)t_76->len, 0)) tn_panic(1, 12700353743, t_77, t_76->len);
S_graph_pool_Source * t_78 = ((S_graph_pool_Source * *)t_76->p)[t_77];
tn_arr * t_79 = f__floats_graph_pool(v4, 3);
S_vec3 t_80 = f__place_graph_pool(t_79, 0);
uint8_t t_81 = f__set_birth(v0, t_78, v3, t_80);
t_75 = t_81;
}
int64_t t_82 = f_yes_gpu(t_75);
return t_82;
break;
}
case INT64_C(34):
{
tn_arr * t_83 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353744, v2, 4);
int64_t t_84 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_83->len, 0)) tn_panic(1, 12700353744, t_84, t_83->len);
S_graph_pool_Source * t_85 = ((S_graph_pool_Source * *)t_83->p)[t_84];
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 12700353744, v3, 4);
tn_arr * t_86 = f__definition_at(v4);
uint8_t t_87 = f__succeed(v0, t_85, ((int32_t)v3), t_86);
int64_t t_88 = f_yes_gpu(t_87);
return t_88;
break;
}
case INT64_C(35):
{
tn_arr * t_89 = v0->f16;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353745, v2, 4);
int64_t t_90 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_89->len, 0)) tn_panic(1, 12700353745, t_90, t_89->len);
S_graph_pool_Source * t_91 = ((S_graph_pool_Source * *)t_89->p)[t_90];
uint8_t t_92 = f__take_back_graph_pool(v0, t_91, v3);
int64_t t_93 = f_yes_gpu(t_92);
return t_93;
break;
}
case INT64_C(36):
{
uint8_t t_94 = f_is_shown(v0);
int64_t t_95 = f_yes_gpu(t_94);
return t_95;
break;
}
case INT64_C(37):
{
uint8_t t_96 = f_reset_graph_pool(v0);
int64_t t_97 = f_yes_gpu(t_96);
return t_97;
break;
}
case INT64_C(38):
{
uint8_t t_98 = (v2 < INT64_C(0));
if (!t_98) {
tn_arr * t_99 = v0->f14;
int32_t t_100 = t_99->len;
t_98 = (v2 >= ((int64_t)t_100));
}
if (t_98) {
return INT64_C(0);
}
tn_arr * t_101 = v0->f14;
int64_t t_102 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)t_101->len, 0)) tn_panic(1, 12700353750, t_102, t_101->len);
S_graph_pool_Group * t_103 = ((S_graph_pool_Group * *)t_101->p)[t_102];
v7 = t_103;
uint8_t t_104 = f__lives_graph_pool(v7);
int64_t t_105 = f_yes_gpu(t_104);
uint8_t t_106 = v7->f2;
int64_t t_107 = f_yes_gpu(t_106);
tn_arr * t_108 = v0->f15;
int32_t t_109 = t_108->len;
uint8_t t_110 = (v2 < ((int64_t)t_109));
if (t_110) {
tn_arr * t_111 = v0->f15;
int64_t t_112 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_111->len, 0)) tn_panic(1, 12700353751, t_112, t_111->len);
uint8_t t_113 = ((tn_u8 *)t_111->p)[t_112];
t_110 = t_113;
}
int64_t t_114 = f_yes_gpu(t_110);
return ((t_105 + (INT64_C(2) * t_107)) + (INT64_C(4) * t_114));
break;
}
case INT64_C(39):
{
tn_arr * t_115 = v0->f12;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 12700353753, v2, 4);
int64_t t_116 = (int64_t)((int32_t)v2);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)t_115->len, 0)) tn_panic(1, 12700353753, t_116, t_115->len);
S_graph_pool_Effect * t_117 = ((S_graph_pool_Effect * *)t_115->p)[t_116];
int32_t t_118 = t_117->f1;
uint8_t t_119 = f__can_kill(v0, t_118);
int64_t t_120 = f_yes_gpu(t_119);
return t_120;
break;
}
case INT64_C(40):
{
tn_arr * t_121 = v0->f1;
int64_t t_122 = (int64_t)14;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)t_121->len, 0)) tn_panic(1, 12700353755, t_122, t_121->len);
int64_t t_123 = ((int64_t *)t_121->p)[t_122];
((int64_t *)t_121->p)[t_122] = (t_123 + v2);
tn_arr * t_124 = v0->f1;
int64_t t_125 = (int64_t)15;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)t_124->len, 0)) tn_panic(1, 12700353756, t_125, t_124->len);
int64_t t_126 = ((int64_t *)t_124->p)[t_125];
((int64_t *)t_124->p)[t_125] = (t_126 + v3);
break;
}
default: {
int64_t t_127 = f__work_source(v0, v1, v2, v3, v4);
return t_127;
break;
}
}
return INT64_C(1);
}
static inline int64_t f__work_source(S_graph_pool_Pool * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
S_graph_pool_Source * v5;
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
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 12700353779, v3, 4);
f__drop_graph_pool(v0, ((int32_t)v3));
tn_arr * t_7 = v0->f1;
int64_t t_8 = (int64_t)2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 12700353780, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 > INT64_C(0))) {
tn_arr * t_10 = v0->f1;
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 12700353780, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
((int64_t *)t_10->p)[t_11] = (t_12 - INT64_C(1));
}
int32_t t_13 = v1->f8;
if ((t_13 >= 0)) {
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 12700353781, t_15, t_14->len);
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
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 12700353794, t_24, v5->len);
float t_25 = ((float *)v5->p)[t_24];
int64_t t_26 = (int64_t)1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 12700353794, t_26, v5->len);
float t_27 = ((float *)v5->p)[t_26];
int64_t t_28 = (int64_t)2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v5->len, 0)) tn_panic(1, 12700353794, t_28, v5->len);
float t_29 = ((float *)v5->p)[t_28];
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 12700353794, t_30, v5->len);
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
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 12700353799, t_41, v6->len);
float t_42 = ((float *)v6->p)[t_41];
int32_t t_43 = tn_f2i32(t_42);
int64_t t_44 = (int64_t)t_43;
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v6->len, 0)) tn_panic(1, 12700353799, t_45, v6->len);
float t_46 = ((float *)v6->p)[t_45];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_40->len, 0)) tn_panic(1, 12700353799, t_44, t_40->len);
((float *)t_40->p)[t_44] = t_46;
break;
}
case INT64_C(21):
{
tn_arr * t_47 = f__floats_graph_pool(v4, 10);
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
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v2;
int64_t t_3 = f_operate_graph_pool(t_1, v1, t_2, v3, v4, v5);
return t_3;
}
typedef uint8_t SwarmDo;
enum { SwarmDo_FACTS = 0, SwarmDo_DEFINE = 1, SwarmDo_GRAPH_KNOWN = 2, SwarmDo_SHED = 3, SwarmDo_DEFAULT = 4, SwarmDo_DEFAULTS = 5, SwarmDo_MAKE_SOURCE = 6, SwarmDo_EXISTS = 7, SwarmDo_IS_CURRENT = 8, SwarmDo_IS_ACTIVE = 9, SwarmDo_PAUSE = 10, SwarmDo_RESUME = 11, SwarmDo_RETIRE = 12, SwarmDo_CAN_STOP = 13, SwarmDo_KILL = 14, SwarmDo_STOP = 15, SwarmDo_PLACE = 16, SwarmDo_DETACH = 17, SwarmDo_FLOW = 18, SwarmDo_DEFINITION = 19, SwarmDo_VALUE = 20, SwarmDo_EMIT = 21, SwarmDo_BURST = 22, SwarmDo_BEGIN = 23, SwarmDo_STEP = 24, SwarmDo_DRAW = 25, SwarmDo_REDRAW = 26, SwarmDo_END = 27, SwarmDo_TARGETS = 28, SwarmDo_FIND = 29, SwarmDo_SOURCE = 30, SwarmDo_VALUES = 31, SwarmDo_SET_LOOK = 32, SwarmDo_SET_BIRTH = 33, SwarmDo_SUCCEED = 34, SwarmDo_BACK = 35, SwarmDo_SHOWN = 36, SwarmDo_RESET = 37, SwarmDo_GROUP = 38, SwarmDo_ON_GPU = 39, SwarmDo_CHILDREN = 40 };
typedef uint8_t SwarmAsk;
enum { SwarmAsk_SAY = 0, SwarmAsk_SAY_IF_SILENT = 1, SwarmAsk_EXPLAIN = 2, SwarmAsk_OUT_OF_RANGE = 3, SwarmAsk_MATCH = 4, SwarmAsk_MAKE = 5, SwarmAsk_CPU_DEFINE = 6, SwarmAsk_CPU_RELEASE = 7, SwarmAsk_LOOK = 8, SwarmAsk_SHARE = 9, SwarmAsk_SAMPLE = 10, SwarmAsk_BIRTH = 11, SwarmAsk_CPU_PLAY = 12, SwarmAsk_CPU_ALIVE = 13, SwarmAsk_CPU_KILL = 14, SwarmAsk_KILL = 15, SwarmAsk_VIEW = 16, SwarmAsk_CPU_VIEW = 17, SwarmAsk_COLLECT = 18, SwarmAsk_READING = 19, SwarmAsk_PROVE = 20, SwarmAsk_RETIRE = 21, SwarmAsk_FREE = 22, SwarmAsk_CPU_STEP = 23, SwarmAsk_STEP = 24, SwarmAsk_ASK_CHILDREN = 25, SwarmAsk_CPU_DRAW = 26, SwarmAsk_DRAW = 27, SwarmAsk_CLEAR = 28, SwarmAsk_CPU_CLEAR = 29, SwarmAsk_PUBLICATION = 30 };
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
#ifndef FL_TYPE_fl_fn_SwarmAsk_long_long_ptr__long
#define FL_TYPE_fl_fn_SwarmAsk_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, SwarmAsk, int64_t, int64_t, void *); void *ctx; } fl_fn_SwarmAsk_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_SwarmAsk_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_str nemi_fdg_pool_text(int32_t code);
fl_fn_SwarmDo_ptr_long_long_ptr__long nemi_fdg_graph_pool(bool has_device, fl_arr_long limits, fl_fn_SwarmAsk_long_long_ptr__long ask);
static int64_t fl_tramp_885911c3(void *self, uint8_t b0, int64_t b1, int64_t b2, void * b3) {
	int64_t r = ((int64_t (*)(void *, SwarmAsk, int64_t, int64_t, void *))((void **)self)[1])(((void **)self)[2], (SwarmAsk)(b0), (int64_t)(b1), (int64_t)(b2), (void *)(b3));
	return (int64_t)(r);
}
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
__attribute__((visibility("default"))) fl_fn_SwarmDo_ptr_long_long_ptr__long nemi_fdg_graph_pool(bool fl_a0, fl_arr_long fl_a1, fl_fn_SwarmAsk_long_long_ptr__long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q0 = (uint8_t)((fl_a0) != 0);
		void * q2 = tn_lib_closure((void *)fl_tramp_885911c3, (void *)(fl_a2).fn, (fl_a2).ctx);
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
