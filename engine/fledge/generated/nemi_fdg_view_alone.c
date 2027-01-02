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
typedef struct S_json_Reader S_json_Reader;
typedef struct S_json_tree_Tree S_json_tree_Tree;
typedef struct S_effect_graph__Way S_effect_graph__Way;
typedef struct S_effect_graph__Calls S_effect_graph__Calls;
typedef struct S_graph_inputs_Input S_graph_inputs_Input;
typedef struct S_graph_inputs_Source S_graph_inputs_Source;
typedef struct S_graph_values_Common S_graph_values_Common;
typedef struct S_graph_values_Graph S_graph_values_Graph;
typedef struct S_graph_values_Age S_graph_values_Age;
typedef struct S_program_alone_Crowd S_program_alone_Crowd;
typedef struct S_program_alone_Places S_program_alone_Places;
typedef struct S_program_alone_Step S_program_alone_Step;
typedef struct { int32_t tag; } tn_enum;
struct S_graph_inputs_Input { int32_t f0; float f1; float f2; float f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_inputs_Input) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Input, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Input, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Input, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Input, f3) == 12, "layout");
_Static_assert(sizeof(struct S_graph_inputs_Input) == 16, "layout");
#endif
struct S_graph_inputs_Source { float f0; float f1; float f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_inputs_Source) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Source, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Source, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Source, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_inputs_Source, f3) == 12, "layout");
_Static_assert(sizeof(struct S_graph_inputs_Source) == 16, "layout");
#endif
struct S_graph_values_Age { double f1; int32_t f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_values_Age) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Age, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Age, f0) == 8, "layout");
_Static_assert(sizeof(struct S_graph_values_Age) == 16, "layout");
#endif
typedef struct { int32_t tag; float v0_0; } E_5ad6f36e;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_5ad6f36e) == 8, "layout");
_Static_assert(__builtin_offsetof(E_5ad6f36e, v0_0) == 4, "layout");
#endif
typedef struct { int32_t tag; S_graph_inputs_Input v0_0; } E_7d0a1b6a;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_7d0a1b6a) == 20, "layout");
_Static_assert(__builtin_offsetof(E_7d0a1b6a, v0_0) == 4, "layout");
#endif
typedef struct { int32_t tag; S_graph_inputs_Source v0_0; } E_2c2c7680;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_2c2c7680) == 20, "layout");
_Static_assert(__builtin_offsetof(E_2c2c7680, v0_0) == 4, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
struct S_json_Reader { tn_str * f0; tn_str * f3; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; int32_t f1; int32_t f2; int32_t f4; uint8_t f5; };
_Static_assert((sizeof(struct S_json_Reader) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f3) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f7) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f8) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f9) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f10) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f1) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f2) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f4) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_json_Reader, f5) == 68, "layout");
struct S_json_tree_Tree { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_json_tree_Tree) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f0) == 24, "layout");
#else
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
#endif
struct S_effect_graph__Way { tn_map * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_effect_graph__Way) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Way, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Way, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Way, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Way, f3) == 24, "layout");
#endif
struct S_effect_graph__Calls { S_json_tree_Tree * f0; tn_map * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_effect_graph__Calls) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Calls, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Calls, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Calls, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_effect_graph__Calls, f3) == 24, "layout");
#endif
struct S_graph_values_Common { tn_arr * f0; S_json_tree_Tree * f1; tn_arr * f2; tn_arr * f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_values_Common) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Common, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Common, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Common, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Common, f3) == 24, "layout");
#endif
struct S_graph_values_Graph { S_graph_values_Common * f0; S_json_tree_Tree * f1; S_json_tree_Tree * f2; tn_map * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_map * f11; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_graph_values_Graph) + 7) / 8 == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_values_Graph, f11) == 88, "layout");
#endif
struct S_program_alone_Crowd { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_program_alone_Crowd) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Crowd, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Crowd, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Crowd, f2) == 16, "layout");
#endif
struct S_program_alone_Places { tn_arr * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_program_alone_Places) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Places, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Places, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Places, f2) == 16, "layout");
struct S_program_alone_Step { int64_t f1; tn_arr * f4; tn_arr * f6; int32_t f0; int32_t f2; float f3; uint8_t f5; };
_Static_assert((sizeof(struct S_program_alone_Step) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_program_alone_Step, f5) == 36, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_2;
_Static_assert((sizeof(V_93a359bc_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_13;
_Static_assert((sizeof(V_93a359bc_13) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_13, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_21;
_Static_assert((sizeof(V_93a359bc_21) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_21, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_22;
_Static_assert((sizeof(V_93a359bc_22) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_22, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5;
_Static_assert((sizeof(V_d67427f5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_50;
_Static_assert((sizeof(V_93a359bc_50) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_50, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_35;
_Static_assert((sizeof(V_caa9cd69_35) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_35, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_67;
_Static_assert((sizeof(V_93a359bc_67) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_67, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_36;
_Static_assert((sizeof(V_caa9cd69_36) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_36, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_68;
_Static_assert((sizeof(V_93a359bc_68) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_68, f0) == 8, "layout");
typedef struct { int32_t tag; S_effect_graph__Way * f0; } V_815c2e37;
_Static_assert((sizeof(V_815c2e37) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_815c2e37, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_274;
_Static_assert((sizeof(V_93a359bc_274) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_274, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5_2;
_Static_assert((sizeof(V_d67427f5_2) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5_2, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_69;
_Static_assert((sizeof(V_caa9cd69_69) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_69, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_275;
_Static_assert((sizeof(V_93a359bc_275) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_275, f0) == 8, "layout");
typedef struct { int32_t tag; S_graph_values_Graph * f0; } V_c372f54f;
_Static_assert((sizeof(V_c372f54f) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_c372f54f, f0) == 8, "layout");
#else
struct S_program_alone_Step { int64_t f1; int32_t f0; int32_t f2; float f3; tn_arr * f4; tn_arr * f6; uint8_t f5; };
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_2;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_13;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_21;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_22;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_50;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_35;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_67;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_36;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_68;
typedef struct { int32_t tag; S_effect_graph__Way * f0; } V_ec2f509f;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_274;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7_2;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_69;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_275;
typedef struct { int32_t tag; S_graph_values_Graph * f0; } V_3644da71;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_pow pow
#define x_ceil ceil
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_math_sin2 fdg_math_sin2
#define x_fdg_math_cos2 fdg_math_cos2
#define x_fdg_json_out fdg_json_out
#define x_fdg_json_text fdg_json_text
#define x_fdg_json_take fdg_json_take
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
static S_program_alone_Crowd * f__crowd_view_alone(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_alone_create(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_alone_is_source(tn_arr * v0, int64_t v1, int64_t v2);
static inline uint8_t f_alone_retire(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3);
static inline uint8_t f_alone_set(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, tn_arr * v6, uint8_t v7);
static inline uint8_t f_alone_spawn(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5);
static inline uint8_t f_alone_born(tn_arr * v0, tn_arr * v1, int64_t v2);
static inline uint8_t f_alone_kill(tn_arr * v0, tn_arr * v1, int64_t v2);
static void f_alone_clear(tn_arr * v0, tn_arr * v1);
static void f_alone_begin(tn_arr * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_alone_acquire(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int64_t v6, int64_t v7);
static inline uint8_t f_alone_is_alive(tn_arr * v0, int64_t v1, int64_t v2, uint8_t v3);
static inline uint8_t f_alone_told(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_alone_release(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, int64_t v6);
static tn_str * f_alone_open(void * v0, tn_arr * v1, void * v2, tn_arr * v3, int64_t v4);
static void f_alone_close(void * v0, tn_arr * v1);
static tn_str * f_alone_run(void * v0, tn_arr * v1, int32_t v2, int64_t v3, int32_t v4, float v5, tn_arr * v6, uint8_t v7, tn_arr * v8, tn_arr * v9);
static inline uint8_t f_kept_reads(tn_arr * v0);
static inline uint8_t f_kept_same(tn_arr * v0, tn_arr * v1);
static void f_kept_keep(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_kept_stay(tn_arr * v0);
static tn_str * f_library_merge(tn_str * v0, tn_str * v1, uint8_t v2);
static tn_enum * f__merged_view_alone(tn_str * v0, tn_str * v1, uint8_t v2);
static inline double f_pow(double v0, double v1);
static inline double f_ceil(double v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static tn_str * f__text_gpu(void * v0, int32_t v1);
static inline int64_t f_bits_gpu(float v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static tn_str * f_last_error(S_gpu_Gpu * v0);
static inline uint64_t f_hash_of(tn_arr * v0);
static S_json_Reader * f_reader_json(tn_str * v0);
static void f_space_json(S_json_Reader * v0);
static void f_done_json(S_json_Reader * v0);
static inline uint8_t f_take_json(S_json_Reader * v0, int32_t v1);
static inline uint8_t f_null_json(S_json_Reader * v0);
static inline uint8_t f_open_json(S_json_Reader * v0, int32_t v1);
static inline uint8_t f_next_item(S_json_Reader * v0);
static inline uint8_t f_next_key(S_json_Reader * v0);
static tn_str * f_string(S_json_Reader * v0);
static tn_str * f_utf8_json(int32_t v0);
static tn_str * f_number_text(S_json_Reader * v0);
static inline uint8_t f_bool_of(S_json_Reader * v0);
static tn_str * f_quote_json(tn_str * v0);
static void * f_writer(void);
static tn_str * f_written_json(void * v0);
static void f_put_str_json(void * v0, tn_str * v1);
static S_json_tree_Tree * f_nothing_json_tree(void);
static S_json_tree_Tree * f_flag_json_tree(uint8_t v0);
static S_json_tree_Tree * f_text_json_tree(tn_str * v0);
static S_json_tree_Tree * f_literal_json_tree(tn_str * v0);
static S_json_tree_Tree * f_list_json_tree(tn_arr * v0);
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1);
static S_json_tree_Tree * f__value_json_tree(S_json_Reader * v0);
static tn_enum * f_read_json_tree(tn_str * v0);
static void f__put_json_tree(tn_arr * v0, S_json_tree_Tree * v1);
static tn_str * f_write_json_tree(S_json_tree_Tree * v0);
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline uint8_t f_has_name_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static S_json_tree_Tree * f_part_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static tn_str * f_text_of_json_tree(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2);
static inline uint8_t f_is_text_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline double f_number_of_json_tree(S_json_tree_Tree * v0);
static inline int32_t f_whole_of(S_json_tree_Tree * v0, tn_str * v1, int32_t v2);
static inline uint8_t f_is_plain_json_tree(S_json_tree_Tree * v0);
static S_json_tree_Tree * f_with_json_tree(S_json_tree_Tree * v0, tn_str * v1, S_json_tree_Tree * v2);
static S_json_tree_Tree * f_merged_json_tree(S_json_tree_Tree * v0, S_json_tree_Tree * v1);
static S_json_tree_Tree * f_decimal_json_tree(double v0);
static S_json_tree_Tree * f_decimals_json_tree(double v0, int32_t v1);
static tn_str * f_places_json_tree(double v0, int32_t v1);
static tn_str * f__large_json_tree(double v0, int32_t v1);
static inline uint8_t f__is_output_effect_graph(tn_str * v0);
static inline uint8_t f__on_way(tn_str * v0);
static inline uint8_t f_is_position(S_json_tree_Tree * v0);
static tn_enum * f__with_parameters(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3);
static tn_enum * f__nodes_effect_graph(S_json_tree_Tree * v0);
static tn_enum * f__links_effect_graph(S_effect_graph__Way * v0, S_json_tree_Tree * v1);
static tn_enum * f__emitter_effect_graph(S_effect_graph__Way * v0, int32_t v1, S_json_tree_Tree * v2, S_json_tree_Tree * v3);
static tn_enum * f__first_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1);
static tn_str * f__module_effect_graph(tn_str * v0);
static inline uint8_t f__is_stage(tn_str * v0);
static tn_enum * f_placed_effect_graph(S_json_tree_Tree * v0, tn_str * v1, S_json_tree_Tree * v2);
static tn_enum * f__placed_effect_graph(S_json_tree_Tree * v0, tn_arr * v1, int32_t v2, S_json_tree_Tree * v3);
static tn_str * f__operation(tn_str * v0);
static tn_str * f__lost_effect_graph(tn_str * v0);
static S_json_tree_Tree * f__variable_effect_graph(tn_str * v0);
static tn_enum * f__formula_effect_graph(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2, tn_arr * v3, int32_t v4);
static tn_enum * f__formula_of(S_json_tree_Tree * v0, tn_str * v1, tn_map * v2, tn_arr * v3, tn_arr * v4, int32_t v5);
static tn_enum * f__visit_effect_graph(S_effect_graph__Calls * v0, tn_str * v1);
static tn_enum * f__functions(S_json_tree_Tree * v0, tn_arr * v1);
static tn_enum * f__checked_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1, tn_arr * v2, S_json_tree_Tree * v3);
static tn_enum * f__connected(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2);
static tn_enum * f__stage_effect_graph(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_map * v2, tn_arr * v3);
static tn_enum * f__second_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1, tn_arr * v2);
static tn_enum * f_effect_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1);
static inline uint8_t f_is_name_graph_inputs(tn_str * v0);
static tn_enum * f__one_of_graph_inputs(S_json_tree_Tree * v0, tn_arr * v1);
static E_5ad6f36e f__number_graph_inputs(S_json_tree_Tree * v0, tn_str * v1, float v2);
static tn_enum * f_inputs(S_json_tree_Tree * v0);
static E_7d0a1b6a f__input_graph_inputs(S_json_tree_Tree * v0, int32_t v1);
static tn_enum * f_sources_graph_inputs(S_json_tree_Tree * v0, tn_arr * v1, tn_arr * v2);
static E_2c2c7680 f__source_graph_inputs(S_json_tree_Tree * v0, S_graph_inputs_Input v1);
static S_graph_values_Common * f_common(S_json_tree_Tree * v0, tn_arr * v1);
static inline int32_t f__sort_of(tn_str * v0);
static inline uint8_t f_is_value_graph_values(tn_str * v0);
static inline double f__number_graph_values(S_json_tree_Tree * v0);
static inline uint8_t f_bounded_graph_values(double v0);
static inline uint8_t f__is_number_graph_values(S_json_tree_Tree * v0);
static inline uint8_t f_is_vector(S_json_tree_Tree * v0, int32_t v1);
static tn_enum * f__wrong_graph_values(S_graph_values_Graph * v0, tn_str * v1);
static inline uint8_t f__refuse_graph_values(S_graph_values_Graph * v0, tn_str * v1);
static inline uint8_t f__same_type(S_json_tree_Tree * v0, S_json_tree_Tree * v1);
static inline uint8_t f_is_id_graph_values(tn_str * v0);
static tn_enum * f_graph_graph_values(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, S_graph_values_Common * v3);
static inline uint8_t f__ready_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1);
static inline int32_t f_value_place(S_graph_values_Graph * v0, tn_str * v1);
static inline uint8_t f__named_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__check_graph_values(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2);
static inline uint8_t f_sound_graph_values(S_graph_values_Graph * v0);
static inline uint8_t f__step_graph_values(S_graph_values_Graph * v0);
static inline uint8_t f__has_age(S_graph_values_Graph * v0, tn_str * v1);
static inline uint8_t f__names_age(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2);
static tn_enum * f__parameter_graph_values(S_graph_values_Graph * v0, tn_str * v1);
static inline int32_t f__common_part(int32_t v0, int32_t v1);
static inline S_graph_values_Age f__age(int32_t v0, int32_t v1);
static tn_enum * f__curve_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2);
static tn_enum * f_resolved_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1);
static tn_enum * f__resolved_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2, S_graph_values_Age v3);
static tn_enum * f_value_graph_values(S_graph_values_Graph * v0, tn_str * v1, int32_t v2, S_graph_values_Age v3);
static tn_enum * f__calculated(S_graph_values_Graph * v0, int32_t v1, tn_str * v2, int32_t v3, S_graph_values_Age v4);
static tn_str * f__only_running(tn_str * v0);
static tn_enum * f__input_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_str * v2, tn_str * v3, int32_t v4, S_graph_values_Age v5);
static inline uint8_t f__is_type(S_json_tree_Tree * v0, tn_str * v1);
static tn_enum * f__call_graph_values(S_graph_values_Graph * v0, int32_t v1, int32_t v2, S_graph_values_Age v3);
static tn_enum * f__literal_graph_values(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, int32_t v4, S_graph_values_Age v5);
static tn_enum * f__composed(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, S_json_tree_Tree * v4, int32_t v5, S_graph_values_Age v6);
static tn_enum * f__bounded_graph_values(S_graph_values_Graph * v0, double v1, tn_str * v2);
static tn_enum * f__of_vectors(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, S_json_tree_Tree * v4, int32_t v5, S_graph_values_Age v6);
static tn_enum * f__of_one_graph_values(S_graph_values_Graph * v0, tn_str * v1, tn_str * v2, S_json_tree_Tree * v3);
static tn_enum * f__by_parts(S_graph_values_Graph * v0, tn_str * v1, tn_str * v2, S_json_tree_Tree * v3, S_json_tree_Tree * v4);
static tn_enum * f__of_two_graph_values(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, S_json_tree_Tree * v4, S_json_tree_Tree * v5, int32_t v6, S_graph_values_Age v7);
static inline int32_t f_field_particle_program(tn_str * v0);
static inline uint8_t f_known_particle_program(tn_str * v0);
static tn_enum * f__checked_graph_library(S_json_tree_Tree * v0);
static tn_enum * f_check_graph_library(S_json_tree_Tree * v0);
static tn_enum * f_merged_graph_library(S_json_tree_Tree * v0, S_json_tree_Tree * v1, uint8_t v2);
static inline int64_t f__hash_kept_files(tn_arr * v0);
static inline uint8_t f_needs_reading(tn_arr * v0);
static inline uint8_t f_is_same_kept_files(tn_arr * v0, tn_arr * v1);
static void f_keep_kept_files(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_stay_kept_files(tn_arr * v0);
static inline uint8_t f__changed_program_alone(S_program_alone_Crowd * v0);
static inline uint8_t f_is_value_program_alone(float v0);
static inline uint8_t f__are_values(tn_arr * v0);
static void f__put_program_alone(tn_arr * v0, int32_t v1, tn_arr * v2);
static inline int32_t f_create_program_alone(S_program_alone_Crowd * v0, tn_arr * v1);
static inline uint8_t f_is_source(S_program_alone_Crowd * v0, int64_t v1, int64_t v2);
static inline uint8_t f_retire_program_alone(S_program_alone_Crowd * v0, int64_t v1, int64_t v2);
static inline uint8_t f_set_program_alone(S_program_alone_Crowd * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, uint8_t v5);
static inline uint8_t f_is_particle(S_program_alone_Crowd * v0, int64_t v1);
static inline uint8_t f_settle_program_alone(S_program_alone_Crowd * v0, int64_t v1, int64_t v2, int64_t v3);
static inline uint8_t f_born(S_program_alone_Crowd * v0, int64_t v1);
static inline uint8_t f_kill_program_alone(S_program_alone_Crowd * v0, int64_t v1);
static void f_clear_program_alone(S_program_alone_Crowd * v0);
static void f_begin_program_alone(S_program_alone_Places * v0);
static inline int32_t f_acquire(S_program_alone_Places * v0, S_program_alone_Crowd * v1, int64_t v2, int64_t v3);
static inline uint8_t f_is_alive(S_program_alone_Places * v0, int64_t v1, int64_t v2);
static inline uint8_t f_needs_birth(S_program_alone_Places * v0, int64_t v1, int64_t v2);
static inline uint8_t f_birth_told(S_program_alone_Places * v0, S_program_alone_Crowd * v1, int64_t v2, int64_t v3);
static inline uint8_t f_release_program_alone(S_program_alone_Places * v0, S_program_alone_Crowd * v1, int64_t v2, int64_t v3);
static inline uint8_t f_is_ready_program_alone(tn_arr * v0);
static void f_close_program_alone(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f__is_own(int64_t v0);
static tn_str * f__refusal_program_alone(S_gpu_Gpu * v0, tn_arr * v1, int64_t v2);
static tn_str * f_open_program_alone(S_gpu_Gpu * v0, tn_arr * v1, void * v2, tn_arr * v3, int64_t v4);
static inline uint8_t f__differs_program_alone(int64_t v0, int64_t v1);
static inline uint8_t f__is_news(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static void f__tell_program_alone(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4);
static tn_str * f_run_program_alone(S_gpu_Gpu * v0, tn_arr * v1, S_program_alone_Step * v2, tn_arr * v3);
static inline double f_sin2(double v0);
static inline double f_cos2(double v0);
static void * f_out_core(void);
static void f_text_core(void * v0, tn_str * v1, int64_t v2);
static tn_str * f_take_core(void * v0);
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2);
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5);
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3);
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2);
static tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static void f_fail(S_json_Reader * v0, tn_str * v1);
static void f_expected(S_json_Reader * v0, tn_str * v1);
static inline uint8_t f_close_core(S_json_Reader * v0);
static tn_str * f_known_core(S_json_Reader * v0, int32_t v1, int32_t v2);
static inline int32_t f_hex4(tn_str * v0, int32_t v1, int32_t v2);
struct c_mesh_reduce_876 { S_json_tree_Tree * * p_44; tn_u8 *o_44; };
static void w_mesh_reduce_784(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_876 *c = c_;
S_json_tree_Tree * * p_44 = c->p_44; tn_u8 *o_44 = c->o_44;
S_json_tree_Tree * v1;
for (int64_t i_44 = lo; i_44 < hi; i_44++) {
v1 = p_44[i_44];
int32_t t_45 = v1->f0;
uint8_t t_46 = (t_45 == 2);
if (t_46) {
tn_str * t_47 = v1->f1;
uint8_t t_48 = tn_is_float(t_47, 15418261520);
t_46 = t_48;
}
uint8_t t_49 = t_46;
if (t_49) {
tn_str * t_50 = v1->f1;
double t_51 = tn_parse_float(t_50, 15418261520);
double t_52 = fabs(t_51);
t_49 = (t_52 <= (100000.0));
}
if (!t_49) { *acc = 1; return; }
}
}
struct c_mesh_reduce_900 { int64_t a_119; tn_u8 *o_119; tn_str * v0; };
static void w_mesh_reduce_806(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_900 *c = c_;
int64_t a_119 = c->a_119; tn_u8 *o_119 = c->o_119;
tn_str * v0 = c->v0;
int32_t v1;
for (int64_t i_119 = lo; i_119 < hi; i_119++) {
v1 = a_119 + i_119;
int64_t t_120 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_120, v0->len);
int32_t t_121 = (uint8_t)v0->d[t_120];
uint8_t t_122 = (t_121 >= 97);
if (t_122) {
int64_t t_123 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_123, v0->len);
int32_t t_124 = (uint8_t)v0->d[t_123];
t_122 = (t_124 <= 122);
}
uint8_t t_125 = t_122;
if (!t_125) {
int64_t t_126 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_126, v0->len);
int32_t t_127 = (uint8_t)v0->d[t_126];
uint8_t t_128 = (t_127 >= 65);
if (t_128) {
int64_t t_129 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_129, v0->len);
int32_t t_130 = (uint8_t)v0->d[t_129];
t_128 = (t_130 <= 90);
}
t_125 = t_128;
}
uint8_t t_131 = t_125;
if (!t_131) {
int64_t t_132 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_132, v0->len);
int32_t t_133 = (uint8_t)v0->d[t_132];
uint8_t t_134 = (t_133 >= 48);
if (t_134) {
int64_t t_135 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_135, v0->len);
int32_t t_136 = (uint8_t)v0->d[t_135];
t_134 = (t_136 <= 57);
}
t_131 = t_134;
}
uint8_t t_137 = t_131;
if (!t_137) {
int64_t t_138 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_138, v0->len);
int32_t t_139 = (uint8_t)v0->d[t_138];
t_137 = (t_139 == 95);
}
if (!t_137) { *acc = 1; return; }
}
}
struct c_mesh_reduce_901 { S_graph_inputs_Input * p_140; tn_u8 *o_140; int32_t v6; };
static void w_mesh_reduce_807(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_901 *c = c_;
S_graph_inputs_Input * p_140 = c->p_140; tn_u8 *o_140 = c->o_140;
int32_t v6 = c->v6;
S_graph_inputs_Input v7;
for (int64_t i_140 = lo; i_140 < hi; i_140++) {
v7 = p_140[i_140];
int32_t t_141 = v7.f0;
if ((t_141 == v6)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_907 { S_json_tree_Tree * * p_170; tn_u8 *o_170; };
static void w_mesh_reduce_813(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_907 *c = c_;
S_json_tree_Tree * * p_170 = c->p_170; tn_u8 *o_170 = c->o_170;
S_json_tree_Tree * v2;
for (int64_t i_170 = lo; i_170 < hi; i_170++) {
v2 = p_170[i_170];
uint8_t t_171 = f__is_number_graph_values(v2);
if (!t_171) { *acc = 1; return; }
}
}
struct c_mesh_reduce_908 { int64_t a_172; tn_u8 *o_172; tn_str * v0; };
static void w_mesh_reduce_814(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_908 *c = c_;
int64_t a_172 = c->a_172; tn_u8 *o_172 = c->o_172;
tn_str * v0 = c->v0;
int32_t v1;
for (int64_t i_172 = lo; i_172 < hi; i_172++) {
v1 = a_172 + i_172;
int64_t t_173 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_173, v0->len);
int32_t t_174 = (uint8_t)v0->d[t_173];
uint8_t t_175 = (t_174 >= 97);
if (t_175) {
int64_t t_176 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_176, v0->len);
int32_t t_177 = (uint8_t)v0->d[t_176];
t_175 = (t_177 <= 122);
}
uint8_t t_178 = t_175;
if (!t_178) {
int64_t t_179 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_179 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_179, v0->len);
int32_t t_180 = (uint8_t)v0->d[t_179];
uint8_t t_181 = (t_180 >= 65);
if (t_181) {
int64_t t_182 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_182, v0->len);
int32_t t_183 = (uint8_t)v0->d[t_182];
t_181 = (t_183 <= 90);
}
t_178 = t_181;
}
uint8_t t_184 = t_178;
if (!t_184) {
int64_t t_185 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_185 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_185, v0->len);
int32_t t_186 = (uint8_t)v0->d[t_185];
uint8_t t_187 = (t_186 >= 48);
if (t_187) {
int64_t t_188 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_188 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_188, v0->len);
int32_t t_189 = (uint8_t)v0->d[t_188];
t_187 = (t_189 <= 57);
}
t_184 = t_187;
}
uint8_t t_190 = t_184;
if (!t_190) {
int64_t t_191 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_191 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_191, v0->len);
int32_t t_192 = (uint8_t)v0->d[t_191];
t_190 = (t_192 == 95);
}
uint8_t t_193 = t_190;
if (!t_193) {
int64_t t_194 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_194 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_194, v0->len);
int32_t t_195 = (uint8_t)v0->d[t_194];
t_193 = (t_195 == 45);
}
if (!t_193) { *acc = 1; return; }
}
}
struct c_mesh_reduce_909 { S_json_tree_Tree * * p_196; double *o_196; };
static void w_mesh_reduce_815(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_909 *c = c_;
S_json_tree_Tree * * p_196 = c->p_196; double *o_196 = c->o_196;
S_json_tree_Tree * v11;
for (int64_t i_196 = lo; i_196 < hi; i_196++) {
v11 = p_196[i_196];
double t_197 = f__number_graph_values(v11);
o_196[i_196] = t_197;
}
}
struct c_mesh_reduce_910 { S_json_tree_Tree * * p_198; double *o_198; };
static void w_mesh_reduce_816(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_910 *c = c_;
S_json_tree_Tree * * p_198 = c->p_198; double *o_198 = c->o_198;
S_json_tree_Tree * v13;
for (int64_t i_198 = lo; i_198 < hi; i_198++) {
v13 = p_198[i_198];
double t_199 = f__number_graph_values(v13);
o_198[i_198] = t_199;
}
}
struct c_mesh_reduce_911 { double * p_200; tn_u8 *o_200; };
static void w_mesh_reduce_817(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_911 *c = c_;
double * p_200 = c->p_200; tn_u8 *o_200 = c->o_200;
double v19;
for (int64_t i_200 = lo; i_200 < hi; i_200++) {
v19 = p_200[i_200];
uint8_t t_201 = f_bounded_graph_values(v19);
if ((!t_201)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_912 { double * p_202; S_json_tree_Tree * *o_202; };
static void w_mesh_reduce_818(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_912 *c = c_;
double * p_202 = c->p_202; S_json_tree_Tree * *o_202 = c->o_202;
double v22;
for (int64_t i_202 = lo; i_202 < hi; i_202++) {
v22 = p_202[i_202];
S_json_tree_Tree * t_203 = f_decimal_json_tree(v22);
o_202[i_202] = t_203;
}
}
struct c_mesh_reduce_938 { tn_str * * p_299; tn_str * *o_299; tn_arr * v2; };
static void w_mesh_reduce_844(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_938 *c = c_;
tn_str * * p_299 = c->p_299; tn_str * *o_299 = c->o_299;
tn_arr * v2 = c->v2;
tn_str * v3;
int64_t k_299 = base + *acc;
for (int64_t i_299 = lo; i_299 < hi; i_299++) {
v3 = p_299[i_299];
uint8_t t_300 = tn_index_str(v2, (int64_t)v3) >= 0;
o_299[k_299] = v3; k_299 += (!t_300);
}
*acc = k_299 - base;
}
struct c_mesh_reduce_939 { tn_str * * p_301; tn_str * *o_301; };
static void w_mesh_reduce_845(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_939 *c = c_;
tn_str * * p_301 = c->p_301; tn_str * *o_301 = c->o_301;
tn_str * v5;
for (int64_t i_301 = lo; i_301 < hi; i_301++) {
v5 = p_301[i_301];
static const struct { int32_t len; char d[36]; } s_302 = { 35, { 117,110,107,110,111,119,110,32,102,117,110,99,116,105,111,110,45,108,105,98,114,97,114,121,32,114,111,111,116,32,107,101,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_303 = { 1, { 39,0 } };
tn_str * t_304 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_302), v5, ((tn_str *)&s_303) }, 3);
o_301[i_301] = t_304;
}
}
struct c_mesh_reduce_940 { float * p_305; tn_u8 *o_305; };
static void w_mesh_reduce_846(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_940 *c = c_;
float * p_305 = c->p_305; tn_u8 *o_305 = c->o_305;
float v1;
for (int64_t i_305 = lo; i_305 < hi; i_305++) {
v1 = p_305[i_305];
uint8_t t_306 = f_is_value_program_alone(v1);
if (!t_306) { *acc = 1; return; }
}
}
struct c_mesh_reduce_941 { int64_t a_307; tn_u8 *o_307; tn_arr * v0; };
static void w_mesh_reduce_847(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_941 *c = c_;
int64_t a_307 = c->a_307; tn_u8 *o_307 = c->o_307;
tn_arr * v0 = c->v0;
int32_t v1;
for (int64_t i_307 = lo; i_307 < hi; i_307++) {
v1 = a_307 + i_307;
int64_t t_308 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_308 >= (uint64_t)v0->len, 0)) tn_panic(1, 16726884561, t_308, v0->len);
int32_t t_309 = ((int32_t *)v0->p)[t_308];
if (!(t_309 != 0)) { *acc = 1; return; }
}
}
struct c_mesh_reduce_942 { int64_t a_310; tn_u8 *o_310; tn_arr * v1; };
static void w_mesh_reduce_848(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_942 *c = c_;
int64_t a_310 = c->a_310; tn_u8 *o_310 = c->o_310;
tn_arr * v1 = c->v1;
int32_t v3;
for (int64_t i_310 = lo; i_310 < hi; i_310++) {
v3 = a_310 + i_310;
int32_t t_311; if (__builtin_expect(__builtin_mul_overflow(v3, 8, &t_311), 0)) tn_panic(217, 16726884574, 0, 0);
int32_t t_312; if (__builtin_expect(__builtin_add_overflow(4, t_311, &t_312), 0)) tn_panic(217, 16726884574, 0, 0);
int32_t t_313; if (__builtin_expect(__builtin_add_overflow(t_312, 2, &t_313), 0)) tn_panic(217, 16726884574, 0, 0);
int64_t t_314 = (int64_t)t_313;
if (__builtin_expect((uint64_t)t_314 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884574, t_314, v1->len);
int64_t t_315 = ((uint32_t *)v1->p)[t_314];
uint8_t t_316 = f__is_own(t_315);
if (t_316) { *acc = 1; return; }
}
}
struct c_mesh_reduce_943 { int64_t a_317; tn_u8 *o_317; tn_arr * v1; int32_t v4; };
static void w_mesh_reduce_849(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_943 *c = c_;
int64_t a_317 = c->a_317; tn_u8 *o_317 = c->o_317;
tn_arr * v1 = c->v1;
int32_t v4 = c->v4;
int32_t v5;
for (int64_t i_317 = lo; i_317 < hi; i_317++) {
v5 = a_317 + i_317;
int32_t t_318; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_318), 0)) tn_panic(217, 16726884576, 0, 0);
int32_t t_319; if (__builtin_expect(__builtin_add_overflow(v4, t_318, &t_319), 0)) tn_panic(217, 16726884576, 0, 0);
int64_t t_320 = (int64_t)t_319;
if (__builtin_expect((uint64_t)t_320 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884576, t_320, v1->len);
int64_t t_321 = ((uint32_t *)v1->p)[t_320];
uint8_t t_322 = (t_321 == INT64_C(1));
if (t_322) {
int32_t t_323; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_323), 0)) tn_panic(217, 16726884576, 0, 0);
int32_t t_324; if (__builtin_expect(__builtin_add_overflow(v4, t_323, &t_324), 0)) tn_panic(217, 16726884576, 0, 0);
int32_t t_325; if (__builtin_expect(__builtin_add_overflow(t_324, 1, &t_325), 0)) tn_panic(217, 16726884576, 0, 0);
int64_t t_326 = (int64_t)t_325;
if (__builtin_expect((uint64_t)t_326 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884576, t_326, v1->len);
int64_t t_327 = ((uint32_t *)v1->p)[t_326];
uint8_t t_328 = f__is_own(t_327);
t_322 = t_328;
}
if (t_322) { *acc = 1; return; }
}
}
static inline S_program_alone_Crowd * f__crowd_view_alone(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
S_program_alone_Crowd * t_1 = tn_alloc(sizeof(S_program_alone_Crowd));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
return t_1;
}
static inline int32_t f_alone_create(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
S_program_alone_Crowd * t_1 = f__crowd_view_alone(v0, v1, v2);
int32_t t_2 = f_create_program_alone(t_1, v3);
return t_2;
}
static inline uint8_t f_alone_is_source(tn_arr * v0, int64_t v1, int64_t v2) {
tn_arr * t_1 = tn_arr_new(0, 4, 127624282123);
tn_arr * t_2 = tn_del_arr_new(0, 0, 8, 5184, 127624282123);
S_program_alone_Crowd * t_3 = f__crowd_view_alone(v0, t_1, t_2);
uint8_t t_4 = f_is_source(t_3, v1, v2);
return t_4;
}
static inline uint8_t f_alone_retire(tn_arr * v0, tn_arr * v1, int64_t v2, int64_t v3) {
tn_arr * t_1 = tn_arr_new(0, 4, 127624282124);
S_program_alone_Crowd * t_2 = f__crowd_view_alone(v0, t_1, v1);
uint8_t t_3 = f_retire_program_alone(t_2, v2, v3);
return t_3;
}
static inline uint8_t f_alone_set(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5, tn_arr * v6, uint8_t v7) {
S_program_alone_Crowd * t_1 = f__crowd_view_alone(v0, v1, v2);
uint8_t t_2 = f_set_program_alone(t_1, v3, v4, v5, v6, v7);
return t_2;
}
static inline uint8_t f_alone_spawn(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5) {
S_program_alone_Crowd * t_1 = f__crowd_view_alone(v0, v1, v2);
uint8_t t_2 = f_settle_program_alone(t_1, v3, v4, v5);
return t_2;
}
static inline uint8_t f_alone_born(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_arr * t_1 = tn_arr_new(0, 4, 127624282127);
S_program_alone_Crowd * t_2 = f__crowd_view_alone(t_1, v0, v1);
uint8_t t_3 = f_born(t_2, v2);
return t_3;
}
static inline uint8_t f_alone_kill(tn_arr * v0, tn_arr * v1, int64_t v2) {
tn_arr * t_1 = tn_arr_new(0, 4, 127624282128);
S_program_alone_Crowd * t_2 = f__crowd_view_alone(t_1, v0, v1);
uint8_t t_3 = f_kill_program_alone(t_2, v2);
return t_3;
}
static void f_alone_clear(tn_arr * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_new(0, 4, 127624282129);
S_program_alone_Crowd * t_3 = f__crowd_view_alone(t_2, v0, v1);
f_clear_program_alone(t_3);
tn_release(mark); tn_del_out(dr_1);
}
static void f_alone_begin(tn_arr * v0, tn_arr * v1, tn_arr * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_program_alone_Places * t_2 = tn_alloc(sizeof(S_program_alone_Places));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
f_begin_program_alone(t_2);
tn_release(mark); tn_del_out(dr_1);
}
static inline int32_t f_alone_acquire(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, int64_t v6, int64_t v7) {
S_program_alone_Places * t_1 = tn_alloc(sizeof(S_program_alone_Places));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
S_program_alone_Crowd * t_2 = f__crowd_view_alone(v3, v4, v5);
int32_t t_3 = f_acquire(t_1, t_2, v6, v7);
return t_3;
}
static inline uint8_t f_alone_is_alive(tn_arr * v0, int64_t v1, int64_t v2, uint8_t v3) {
S_program_alone_Places * v4;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 127624282134);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5180, 127624282134);
S_program_alone_Places * t_3 = tn_alloc(sizeof(S_program_alone_Places));
t_3->f0 = v0;
t_3->f1 = t_1;
t_3->f2 = t_2;
v4 = t_3;
uint8_t t_4;
uint8_t t_5 = v3;
switch (t_5) {
case INT64_C(1):
{
uint8_t t_6 = f_needs_birth(v4, v1, v2);
t_4 = t_6;
break;
}
default: {
uint8_t t_7 = f_is_alive(v4, v1, v2);
t_4 = t_7;
break;
}
}
return t_4;
}
static inline uint8_t f_alone_told(tn_arr * v0, tn_arr * v1, tn_arr * v2, int64_t v3, int64_t v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5180, 127624282137);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 5180, 127624282137);
S_program_alone_Places * t_3 = tn_alloc(sizeof(S_program_alone_Places));
t_3->f0 = v0;
t_3->f1 = t_1;
t_3->f2 = t_2;
tn_arr * t_4 = tn_arr_new(0, 4, 127624282137);
S_program_alone_Crowd * t_5 = f__crowd_view_alone(t_4, v1, v2);
uint8_t t_6 = f_birth_told(t_3, t_5, v3, v4);
return t_6;
}
static inline uint8_t f_alone_release(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int64_t v5, int64_t v6) {
S_program_alone_Places * t_1 = tn_alloc(sizeof(S_program_alone_Places));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = v2;
tn_arr * t_2 = tn_arr_new(0, 4, 127624282138);
S_program_alone_Crowd * t_3 = f__crowd_view_alone(t_2, v3, v4);
uint8_t t_4 = f_release_program_alone(t_1, t_3, v5, v6);
return t_4;
}
static tn_str * f_alone_open(void * v0, tn_arr * v1, void * v2, tn_arr * v3, int64_t v4) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
tn_str * t_2 = f_open_program_alone(t_1, v1, v2, v3, v4);
return t_2;
}
static void f_alone_close(void * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v0;
f_close_program_alone(t_2, v1);
tn_release(mark); tn_del_out(dr_1);
}
static tn_str * f_alone_run(void * v0, tn_arr * v1, int32_t v2, int64_t v3, int32_t v4, float v5, tn_arr * v6, uint8_t v7, tn_arr * v8, tn_arr * v9) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_program_alone_Step * t_2 = tn_alloc(sizeof(S_program_alone_Step));
t_2->f0 = v2;
t_2->f1 = v3;
t_2->f2 = v4;
t_2->f3 = v5;
t_2->f4 = v6;
t_2->f5 = v7;
t_2->f6 = v8;
tn_str * t_3 = f_run_program_alone(t_1, v1, t_2, v9);
return t_3;
}
static inline uint8_t f_kept_reads(tn_arr * v0) {
uint8_t t_1 = f_needs_reading(v0);
return t_1;
}
static inline uint8_t f_kept_same(tn_arr * v0, tn_arr * v1) {
uint8_t t_1 = f_is_same_kept_files(v0, v1);
return t_1;
}
static void f_kept_keep(tn_arr * v0, tn_arr * v1) {
f_keep_kept_files(v0, v1);
}
static inline uint8_t f_kept_stay(tn_arr * v0) {
uint8_t t_1 = f_stay_kept_files(v0);
return t_1;
}
static tn_str * f_library_merge(tn_str * v0, tn_str * v1, uint8_t v2) {
tn_str * v3;
tn_str * v4;
tn_enum * t_1 = f__merged_view_alone(v0, v1, v2);
tn_enum * t_2 = t_1;
switch (t_2->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_21 *)t_2)->f0;
#else
v3 = ((V_ea9277c9_21 *)t_2)->f0;
#endif
return v3;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_22 *)t_2)->f0;
#else
v4 = ((V_ea9277c9_22 *)t_2)->f0;
#endif
return v4;
break;
}
default: __builtin_unreachable();
}
}
static tn_enum * f__merged_view_alone(tn_str * v0, tn_str * v1, uint8_t v2) {
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
tn_str * v6;
tn_str * v7;
S_json_tree_Tree * v8;
tn_str * v9;
S_json_tree_Tree * v10;
S_json_tree_Tree * t_1;
tn_enum * t_2 = f_read_json_tree(v1);
tn_enum * t_3 = t_2;
switch (t_3->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_3)->f0;
#else
v4 = ((V_929f09d7 *)t_3)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_93a359bc_22));
#else
v3 = ((V_ea9277c9_50 *)t_3)->f0;
tn_enum * t_4 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_4->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_4)->f0 = v3;
#else
((V_ea9277c9_22 *)t_4)->f0 = v3;
#endif
return t_4;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
if (((uint8_t)tn_streq(v0, ((tn_str *)&s_5)))) {
tn_enum * t_6 = f_check_graph_library(v5);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_22));
#else
v6 = ((V_ea9277c9_13 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_8)->f0 = v6;
#else
((V_ea9277c9_22 *)t_8)->f0 = v6;
#endif
return t_8;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_10->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_10)->f0 = ((tn_str *)&s_9);
#else
((V_ea9277c9_21 *)t_10)->f0 = ((tn_str *)&s_9);
#endif
return t_10;
}
S_json_tree_Tree * t_11;
S_json_tree_Tree * t_12;
tn_enum * t_13 = f_read_json_tree(v0);
tn_enum * t_14 = t_13;
switch (t_14->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_14)->f0;
#else
v8 = ((V_929f09d7 *)t_14)->f0;
#endif
t_12 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_22));
#else
v7 = ((V_ea9277c9_50 *)t_14)->f0;
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_15)->f0 = v7;
#else
((V_ea9277c9_22 *)t_15)->f0 = v7;
#endif
return t_15;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t_16 = f_merged_graph_library(t_12, v5, v2);
tn_enum * t_17 = t_16;
switch (t_17->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_d67427f5 *)t_17)->f0;
#else
v10 = ((V_929f09d7 *)t_17)->f0;
#endif
t_11 = v10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_50 *)t_17)->f0;
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_22));
#else
v9 = ((V_ea9277c9_50 *)t_17)->f0;
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_22));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_22 *)t_18)->f0 = v9;
#else
((V_ea9277c9_22 *)t_18)->f0 = v9;
#endif
return t_18;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_str * t_19 = f_write_json_tree(t_11);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_21));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_21));
#endif
t_20->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_21 *)t_20)->f0 = t_19;
#else
((V_ea9277c9_21 *)t_20)->f0 = t_19;
#endif
return t_20;
}
static inline double f_pow(double v0, double v1) { return x_pow(v0, v1); }
static inline double f_ceil(double v0) { return x_ceil(v0); }
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline tn_str * f__text_gpu(void * v0, int32_t v1) { return tn_from_cstr(x_nemi_gpu_text(v0, v1)); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5184, 92073361553);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361553, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
v5 = (INT64_C(4) * ((int64_t)((int64_t)t_2)));
void * t_3 = v0->f0;
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5184, 92073361563);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_words(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361563, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 5, ((int64_t)v1), INT64_C(0));
}
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361586, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 1, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
}
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_address_gpu(v1);
tn_arr * t_4 = tn_del_arr_new(0, 1, 8, 5184, 92073361656);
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
static tn_str * f_last_error(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
tn_str * t_2 = f__text_gpu(t_1, 41);
return t_2;
}
static inline uint64_t f_hash_of(tn_arr * v0) {
uint64_t v1;
int32_t v2;
v1 = UINT64_C(1469598103934665603);
tn_arr * t_1 = v0;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v2 = ((tn_u8 *)t_1->p)[it_1];
v1 = ((v1 ^ ((uint64_t)((int64_t)v2))) * UINT64_C(1099511628211));
}


return v1;
}
static inline S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 5185, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 5184, 27581743132);
((int64_t *)t_6->p)[0] = INT64_C(0);
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_8 = tn_arr_fill(64, &(tn_str *){ ((tn_str *)&s_7) }, 8, 27581743132);
#else
tn_arr * t_8 = tn_arr_fill(64, &(tn_str *){ ((tn_str *)&s_7) }, 4, 27581743132);
#endif
S_json_Reader * t_9 = tn_alloc(sizeof(S_json_Reader));
t_9->f0 = v0;
t_9->f1 = 0;
t_9->f2 = t_1;
t_9->f3 = ((tn_str *)&s_2);
t_9->f4 = 0;
t_9->f5 = 0;
t_9->f6 = ((tn_str *)&s_3);
t_9->f7 = ((tn_str *)&s_4);
t_9->f8 = t_5;
t_9->f9 = t_6;
t_9->f10 = t_8;
return t_9;
}
static void f_space_json(S_json_Reader * v0) {
int32_t v1;
tn_str * v2;
int32_t v3;
int32_t t_1 = v0->f1;
v1 = t_1;
tn_str * t_2 = v0->f0;
v2 = t_2;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->d;
for (;;) {
int32_t t_4 = v0->f2;
if (!(v1 < t_4)) break;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 27581743139, t_5, l_3);
int32_t t_6 = (uint8_t)((char *)d_3)[t_5];
v3 = t_6;
uint8_t t_7 = (v3 != 32);
if (t_7) {
t_7 = (v3 != 10);
}
uint8_t t_8 = t_7;
if (t_8) {
t_8 = (v3 != 13);
}
uint8_t t_9 = t_8;
if (t_9) {
t_9 = (v3 != 9);
}
if (t_9) {
break;
}
v1 = (v1 + 1);
}


v0->f1 = v1;
}
static void f_done_json(S_json_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 < t_2)) {
static const struct { int32_t len; char d[13]; } s_3 = { 12, { 117,110,101,120,112,101,99,116,101,100,32,96,0 } };
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743149, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
tn_str * t_8 = tn_chr(t_7, 27581743149);
static const struct { int32_t len; char d[18]; } s_9 = { 17, { 96,32,97,102,116,101,114,32,116,104,101,32,118,97,108,117,101,0 } };
tn_str * t_10 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), t_8, ((tn_str *)&s_9) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_10);
}
}
static inline uint8_t f_take_json(S_json_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 < t_2);
if (t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743155, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 == v1);
}
if (t_3) {
int32_t t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 27581743156, 0, 0);
v0->f1 = t_9;
return 1;
}
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 96,0 } };
tn_str * t_11 = tn_chr(v1, 27581743159);
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 96,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_11, ((tn_str *)&s_12) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, t_13);
return 0;
}
static inline uint8_t f_null_json(S_json_Reader * v0) {
tn_str * v1;
int32_t v2;
f_space_json(v0);
tn_str * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v0->f1;
v2 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v2, 4, &t_3), 0)) tn_panic(217, 27581743168, 0, 0);
int32_t t_4 = v0->f2;
uint8_t t_5 = (t_3 <= t_4);
if (t_5) {
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_6, v1->len);
int32_t t_7 = (uint8_t)v1->d[t_6];
t_5 = (t_7 == 110);
}
uint8_t t_8 = t_5;
if (t_8) {
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_9), 0)) tn_panic(217, 27581743168, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_10, v1->len);
int32_t t_11 = (uint8_t)v1->d[t_10];
t_8 = (t_11 == 117);
}
uint8_t t_12 = t_8;
if (t_12) {
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_13), 0)) tn_panic(217, 27581743168, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_14, v1->len);
int32_t t_15 = (uint8_t)v1->d[t_14];
t_12 = (t_15 == 108);
}
uint8_t t_16 = t_12;
if (t_16) {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, 3, &t_17), 0)) tn_panic(217, 27581743168, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743168, t_18, v1->len);
int32_t t_19 = (uint8_t)v1->d[t_18];
t_16 = (t_19 == 108);
}
if (t_16) {
int32_t t_20 = v0->f1;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(t_20, 4, &t_21), 0)) tn_panic(217, 27581743169, 0, 0);
v0->f1 = t_21;
return 1;
}
return 0;
}
static inline uint8_t f_open_json(S_json_Reader * v0, int32_t v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_1 = f_take_json(v0, v1);
if ((!t_1)) {
return 0;
}
v0->f5 = 1;
int32_t t_2 = v0->f4;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(t_2, 1, &t_3), 0)) tn_panic(217, 27581743179, 0, 0);
v0->f4 = t_3;
int32_t t_4 = v0->f4;
if ((t_4 > 500)) {
static const struct { int32_t len; char d[24]; } s_5 = { 23, { 110,101,115,116,105,110,103,32,100,101,101,112,101,114,32,116,104,97,110,32,53,48,48,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_5));
}
return 1;
}
static inline uint8_t f_next_item(S_json_Reader * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 < t_2);
if (t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743187, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 == 93);
}
if (t_3) {
uint8_t t_8 = f_close_core(v0);
return t_8;
}
uint8_t t_9 = v0->f5;
if ((!t_9)) {
int32_t t_10 = v0->f1;
int32_t t_11 = v0->f2;
uint8_t t_12 = (t_10 >= t_11);
if (!t_12) {
tn_str * t_13 = v0->f0;
int32_t t_14 = v0->f1;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 27581743189, t_15, t_13->len);
int32_t t_16 = (uint8_t)t_13->d[t_15];
t_12 = (t_16 != 44);
}
if (t_12) {
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 96,44,96,32,111,114,32,96,93,96,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_17));
return 0;
}
int32_t t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 27581743193, 0, 0);
v0->f1 = t_19;
}
v0->f5 = 0;
tn_str * t_20 = v0->f3;
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
return ((uint8_t)tn_streq(t_20, ((tn_str *)&s_21)));
}
static inline uint8_t f_next_key(S_json_Reader * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 < t_2);
if (t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743202, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 == 125);
}
if (t_3) {
uint8_t t_8 = f_close_core(v0);
return t_8;
}
uint8_t t_9 = v0->f5;
if ((!t_9)) {
int32_t t_10 = v0->f1;
int32_t t_11 = v0->f2;
uint8_t t_12 = (t_10 >= t_11);
if (!t_12) {
tn_str * t_13 = v0->f0;
int32_t t_14 = v0->f1;
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 27581743204, t_15, t_13->len);
int32_t t_16 = (uint8_t)t_13->d[t_15];
t_12 = (t_16 != 44);
}
if (t_12) {
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 96,44,96,32,111,114,32,96,125,96,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_17));
return 0;
}
int32_t t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 27581743208, 0, 0);
v0->f1 = t_19;
f_space_json(v0);
}
v0->f5 = 0;
int32_t t_20 = v0->f1;
int32_t t_21 = v0->f2;
uint8_t t_22 = (t_20 >= t_21);
if (!t_22) {
tn_str * t_23 = v0->f0;
int32_t t_24 = v0->f1;
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_23->len, 0)) tn_panic(1, 27581743212, t_25, t_23->len);
int32_t t_26 = (uint8_t)t_23->d[t_25];
t_22 = (t_26 != 34);
}
if (t_22) {
static const struct { int32_t len; char d[16]; } s_27 = { 15, { 97,32,107,101,121,32,105,110,32,113,117,111,116,101,115,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_27));
return 0;
}
tn_str * t_28 = v0->f0;
v1 = t_28;
int32_t t_29 = v0->f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 1, &t_30), 0)) tn_panic(217, 27581743217, 0, 0);
v2 = t_30;
int32_t t_31 = v1->len;
int64_t t_32 = f_plain_core(v1, ((int64_t)((int64_t)t_31)), ((int64_t)v2));
if (__builtin_expect((int32_t)t_32 != t_32, 0)) tn_panic(17, 27581743218, t_32, 4);
v3 = ((int32_t)t_32);
int32_t t_33 = v0->f2;
uint8_t t_34 = (v3 < t_33);
if (t_34) {
int64_t t_35 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743219, t_35, v1->len);
int32_t t_36 = (uint8_t)v1->d[t_35];
t_34 = (t_36 == 34);
}
if (t_34) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_37 = f_known_core(v0, v2, v3);
tn_str * t_38 = tn_keep_ks(t_37, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f6), D); }
v0->f6 = t_38;
v0->f1 = (v3 + 1);
} else {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_39 = f_string(v0);
tn_str * t_40 = tn_keep_ks(t_39, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f6), D); }
v0->f6 = t_40;
}
tn_ks = ks; tn_ksd = ksd;
uint8_t t_41 = f_take_json(v0, 58);
return t_41;
}
static tn_str * f_string(S_json_Reader * v0) {
tn_str * v1;
int64_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
tn_str * v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
uint8_t t_3 = (t_1 >= t_2);
if (!t_3) {
tn_str * t_4 = v0->f0;
int32_t t_5 = v0->f1;
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 27581743230, t_6, t_4->len);
int32_t t_7 = (uint8_t)t_4->d[t_6];
t_3 = (t_7 != 34);
}
if (t_3) {
static const struct { int32_t len; char d[9]; } s_8 = { 8, { 97,32,115,116,114,105,110,103,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_8));
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
return ((tn_str *)&s_9);
}
tn_str * t_10 = v0->f0;
v1 = t_10;
int32_t t_11 = v1->len;
v2 = ((int64_t)((int64_t)t_11));
int32_t t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 1, &t_13), 0)) tn_panic(217, 27581743236, 0, 0);
v3 = t_13;
int64_t t_14 = f_plain_core(v1, v2, ((int64_t)v3));
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 27581743237, t_14, 4);
v4 = ((int32_t)t_14);
int32_t t_15 = v0->f2;
uint8_t t_16 = (v4 < t_15);
if (t_16) {
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743238, t_17, v1->len);
int32_t t_18 = (uint8_t)v1->d[t_17];
t_16 = (t_18 == 34);
}
if (t_16) {
v0->f1 = (v4 + 1);
tn_str * t_19 = tn_slice(v1, v3, (int64_t)v4, 27581743240);
return t_19;
}
int64_t t_20 = f_closing_core(v1, v2, ((int64_t)v4));
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 27581743242, t_20, 4);
v5 = ((int32_t)t_20);
uint8_t t_21 = (v5 >= 0);
if (t_21) {
int32_t t_22 = v0->f2;
t_21 = (v5 < t_22);
}
if (t_21) {
tn_arr * t_23 = v0->f9;
tn_arr * t_24 = v0->f9;
int32_t t_25 = t_24->len;
tn_str * t_26 = f_unescape_core(v1, v2, ((int64_t)v3), ((int64_t)v5), t_23, ((int64_t)t_25));
v6 = t_26;
tn_arr * t_27 = v0->f9;
int32_t t_28 = t_27->len;
uint8_t t_29 = (t_28 > 0);
if (t_29) {
tn_arr * t_30 = v0->f9;
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 27581743245, t_31, t_30->len);
int64_t t_32 = ((int64_t *)t_30->p)[t_31];
t_29 = (t_32 == INT64_C(1));
}
if (t_29) {
v0->f1 = (v5 + 1);
return v6;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_33 = tn_arr_new(0, 8, 27581743251);
#else
tn_arr * t_33 = tn_arr_new(0, 4, 27581743251);
#endif
v7 = t_33;
if ((v3 < v4)) {
tn_str * t_34 = tn_slice(v1, v3, (int64_t)v4, 27581743252);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((tn_str * *)v7->p)[v7->len++] = t_34;
}
v8 = v4;
tn_side sv0; tn_side_enter_f(&sv0);
char *m_35 = tn_mark();
int64_t dr_36 = tn_del_in();
for (;;) { tn_release(m_35); tn_del_round(dr_36); tn_side_round(&sv0);
int32_t t_37 = v0->f2;
if (!(v4 < t_37)) break;
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743255, t_38, v1->len);
int32_t t_39 = (uint8_t)v1->d[t_38];
v9 = t_39;
if ((v9 == 34)) {
if ((v8 < v4)) {
tn_str * t_40 = tn_slice(v1, v8, (int64_t)v4, 27581743257);
tn_str * t_41 = tn_keep_new(t_40, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_41;
}
v0->f1 = (v4 + 1);
static const struct { int32_t len; char d[1]; } s_42 = { 0, { 0 } };
tn_str * t_43 = tn_join(v7, ((tn_str *)&s_42));
tn_str * t_44 = tn_keep_str(t_43, &sv0);
tn_side_exit(&sv0);
tn_str * t_45 = t_44;
tn_del_out(dr_36);
return t_45;
}
if ((v9 < 32)) {
v0->f1 = v4;
static const struct { int32_t len; char d[30]; } s_46 = { 29, { 99,111,110,116,114,111,108,32,99,104,97,114,97,99,116,101,114,32,105,110,32,97,32,115,116,114,105,110,103,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, ((tn_str *)&s_46));
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
tn_str * t_48 = tn_keep_str(((tn_str *)&s_47), &sv0);
tn_side_exit(&sv0);
tn_str * t_49 = t_48;
tn_del_out(dr_36);
return t_49;
}
if ((v9 == 92)) {
if ((v8 < v4)) {
tn_str * t_50 = tn_slice(v1, v8, (int64_t)v4, 27581743267);
tn_str * t_51 = tn_keep_new(t_50, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_51;
}
int32_t t_52 = v0->f2;
if (((v4 + 1) >= t_52)) {
break;
}
int64_t t_53 = ((int64_t)v4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743269, t_53, v1->len);
int32_t t_54 = (uint8_t)v1->d[t_53];
v10 = t_54;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_55), 0)) tn_panic(217, 27581743270, 0, 0);
v4 = t_55;
if ((v10 == 110)) {
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 10,0 } };
tn_str * t_57 = tn_keep_str(((tn_str *)&s_56), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_57;
} else {
if ((v10 == 116)) {
static const struct { int32_t len; char d[2]; } s_58 = { 1, { 9,0 } };
tn_str * t_59 = tn_keep_str(((tn_str *)&s_58), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_59;
} else {
if ((v10 == 114)) {
static const struct { int32_t len; char d[2]; } s_60 = { 1, { 13,0 } };
tn_str * t_61 = tn_keep_str(((tn_str *)&s_60), &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_61;
} else {
uint8_t t_62 = (v10 == 34);
if (!t_62) {
t_62 = (v10 == 92);
}
uint8_t t_63 = t_62;
if (!t_63) {
t_63 = (v10 == 47);
}
if (t_63) {
tn_str * t_64 = tn_chr(v10, 27581743278);
tn_str * t_65 = tn_keep_new(t_64, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_65;
} else {
if ((v10 == 98)) {
tn_str * t_66 = tn_chr(8, 27581743280);
tn_str * t_67 = tn_keep_new(t_66, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_67;
} else {
if ((v10 == 102)) {
tn_str * t_68 = tn_chr(12, 27581743282);
tn_str * t_69 = tn_keep_new(t_68, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_69;
} else {
if ((v10 == 117)) {
int32_t t_70 = v0->f2;
int32_t t_71 = f_hex4(v1, v4, t_70);
v11 = t_71;
if ((v11 >= 0)) {
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_72), 0)) tn_panic(217, 27581743286, 0, 0);
v4 = t_72;
uint8_t t_73 = (v11 >= 55296);
if (t_73) {
t_73 = (v11 < 56320);
}
uint8_t t_74 = t_73;
if (t_74) {
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_75), 0)) tn_panic(217, 27581743287, 0, 0);
int32_t t_76 = v0->f2;
t_74 = (t_75 <= t_76);
}
uint8_t t_77 = t_74;
if (t_77) {
int64_t t_78 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743287, t_78, v1->len);
int32_t t_79 = (uint8_t)v1->d[t_78];
t_77 = (t_79 == 92);
}
uint8_t t_80 = t_77;
if (t_80) {
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_81), 0)) tn_panic(217, 27581743287, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743287, t_82, v1->len);
int32_t t_83 = (uint8_t)v1->d[t_82];
t_80 = (t_83 == 117);
}
if (t_80) {
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_84), 0)) tn_panic(217, 27581743288, 0, 0);
int32_t t_85 = v0->f2;
int32_t t_86 = f_hex4(v1, t_84, t_85);
v12 = t_86;
uint8_t t_87 = (v12 >= 56320);
if (t_87) {
t_87 = (v12 < 57344);
}
if (t_87) {
v11 = ((65536 + ((int32_t)((uint32_t)(v11 - 55296) << (10 & 31)))) + (v12 - 56320));
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_88), 0)) tn_panic(217, 27581743291, 0, 0);
v4 = t_88;
}
}
tn_str * t_89 = f_utf8_json(v11);
tn_str * t_90 = tn_keep_new(t_89, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_90;
} else {
v0->f1 = v4;
static const struct { int32_t len; char d[14]; } s_91 = { 13, { 98,97,100,32,92,117,32,101,115,99,97,112,101,0 } };
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, ((tn_str *)&s_91));
static const struct { int32_t len; char d[1]; } s_92 = { 0, { 0 } };
tn_str * t_93 = tn_keep_str(((tn_str *)&s_92), &sv0);
tn_side_exit(&sv0);
tn_str * t_94 = t_93;
tn_del_out(dr_36);
return t_94;
}
} else {
v0->f1 = (v4 - 2);
static const struct { int32_t len; char d[14]; } s_95 = { 13, { 98,97,100,32,101,115,99,97,112,101,32,96,92,0 } };
tn_str * t_96 = tn_chr(v10, 27581743302);
static const struct { int32_t len; char d[2]; } s_97 = { 1, { 96,0 } };
tn_str * t_98 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_95), t_96, ((tn_str *)&s_97) }, 3);
tn_ks = (ks ? ks : &sv0); tn_ksd = ks ? ksd : 1;
f_fail(v0, t_98);
static const struct { int32_t len; char d[1]; } s_99 = { 0, { 0 } };
tn_str * t_100 = tn_keep_str(((tn_str *)&s_99), &sv0);
tn_side_exit(&sv0);
tn_str * t_101 = t_100;
tn_del_out(dr_36);
return t_101;
}
}
}
}
}
}
}
v8 = v4;
} else {
v4 = (v4 + 1);
}
}
tn_release(m_35); tn_del_round(dr_36); tn_side_round(&sv0);
tn_side_exit(&sv0); tn_del_out(dr_36);
int32_t t_102 = v0->f2;
v0->f1 = t_102;
static const struct { int32_t len; char d[33]; } s_103 = { 32, { 115,116,114,105,110,103,32,119,105,116,104,111,117,116,32,105,116,115,32,99,108,111,115,105,110,103,32,113,117,111,116,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_103));
static const struct { int32_t len; char d[1]; } s_104 = { 0, { 0 } };
return ((tn_str *)&s_104);
}
static inline tn_str * f_utf8_json(int32_t v0) {
if ((v0 < 128)) {
tn_str * t_1 = tn_chr(v0, 27581743317);
return t_1;
}
if ((v0 < 2048)) {
tn_str * t_2 = tn_chr((192 | (v0 >> (6 & 31))), 27581743318);
tn_str * t_3 = tn_chr((128 | (v0 & 63)), 27581743318);
tn_str * t_4 = tn_concat(t_2, t_3);
return t_4;
}
if ((v0 < 65536)) {
tn_str * t_5 = tn_chr((224 | (v0 >> (12 & 31))), 27581743319);
tn_str * t_6 = tn_chr((128 | ((v0 >> (6 & 31)) & 63)), 27581743319);
tn_str * t_7 = tn_chr((128 | (v0 & 63)), 27581743319);
tn_str * t_8 = tn_concat_n((tn_str *[]){ t_5, t_6, t_7 }, 3);
return t_8;
}
tn_str * t_9 = tn_chr((240 | (v0 >> (18 & 31))), 27581743320);
tn_str * t_10 = tn_chr((128 | ((v0 >> (12 & 31)) & 63)), 27581743320);
tn_str * t_11 = tn_chr((128 | ((v0 >> (6 & 31)) & 63)), 27581743320);
tn_str * t_12 = tn_chr((128 | (v0 & 63)), 27581743320);
tn_str * t_13 = tn_concat_n((tn_str *[]){ t_9, t_10, t_11, t_12 }, 4);
return t_13;
}
static tn_str * f_number_text(S_json_Reader * v0) {
tn_str * v1;
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
tn_str * t_1 = v0->f0;
v1 = t_1;
int32_t t_2 = v0->f1;
v2 = t_2;
v3 = v2;
int32_t t_3 = v0->f2;
uint8_t t_4 = (v3 < t_3);
if (t_4) {
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743329, t_5, v1->len);
int32_t t_6 = (uint8_t)v1->d[t_5];
t_4 = (t_6 == 45);
}
if (t_4) {
v3 = (v3 + 1);
}
v4 = v3;
for (;;) {
int32_t t_7 = v0->f2;
uint8_t t_8 = (v3 < t_7);
if (t_8) {
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743331, t_9, v1->len);
int32_t t_10 = (uint8_t)v1->d[t_9];
t_8 = (t_10 >= 48);
}
uint8_t t_11 = t_8;
if (t_11) {
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743331, t_12, v1->len);
int32_t t_13 = (uint8_t)v1->d[t_12];
t_11 = (t_13 <= 57);
}
if (!t_11) break;
v3 = (v3 + 1);
}


uint8_t t_14 = (v3 == v4);
if (!t_14) {
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743332, t_15, v1->len);
int32_t t_16 = (uint8_t)v1->d[t_15];
uint8_t t_17 = (t_16 == 48);
if (t_17) {
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_18), 0)) tn_panic(217, 27581743332, 0, 0);
t_17 = (v3 > t_18);
}
t_14 = t_17;
}
if (t_14) {
v0->f1 = v2;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 97,32,118,97,108,117,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_19));
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 48,0 } };
return ((tn_str *)&s_20);
}
int32_t t_21 = v0->f2;
uint8_t t_22 = (v3 < t_21);
if (t_22) {
int64_t t_23 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743337, t_23, v1->len);
int32_t t_24 = (uint8_t)v1->d[t_23];
t_22 = (t_24 == 46);
}
if (t_22) {
v3 = (v3 + 1);
v5 = v3;
for (;;) {
int32_t t_25 = v0->f2;
uint8_t t_26 = (v3 < t_25);
if (t_26) {
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743340, t_27, v1->len);
int32_t t_28 = (uint8_t)v1->d[t_27];
t_26 = (t_28 >= 48);
}
uint8_t t_29 = t_26;
if (t_29) {
int64_t t_30 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743340, t_30, v1->len);
int32_t t_31 = (uint8_t)v1->d[t_30];
t_29 = (t_31 <= 57);
}
if (!t_29) break;
v3 = (v3 + 1);
}


if ((v3 == v5)) {
v0->f1 = v3;
static const struct { int32_t len; char d[23]; } s_32 = { 22, { 100,105,103,105,116,115,32,109,117,115,116,32,102,111,108,108,111,119,32,96,46,96,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_32));
static const struct { int32_t len; char d[2]; } s_33 = { 1, { 48,0 } };
return ((tn_str *)&s_33);
}
}
int32_t t_34 = v0->f2;
uint8_t t_35 = (v3 < t_34);
if (t_35) {
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743347, t_36, v1->len);
int32_t t_37 = (uint8_t)v1->d[t_36];
uint8_t t_38 = (t_37 == 101);
if (!t_38) {
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743347, t_39, v1->len);
int32_t t_40 = (uint8_t)v1->d[t_39];
t_38 = (t_40 == 69);
}
t_35 = t_38;
}
if (t_35) {
v3 = (v3 + 1);
int32_t t_41 = v0->f2;
uint8_t t_42 = (v3 < t_41);
if (t_42) {
int64_t t_43 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743349, t_43, v1->len);
int32_t t_44 = (uint8_t)v1->d[t_43];
uint8_t t_45 = (t_44 == 43);
if (!t_45) {
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743349, t_46, v1->len);
int32_t t_47 = (uint8_t)v1->d[t_46];
t_45 = (t_47 == 45);
}
t_42 = t_45;
}
if (t_42) {
v3 = (v3 + 1);
}
v6 = v3;
for (;;) {
int32_t t_48 = v0->f2;
uint8_t t_49 = (v3 < t_48);
if (t_49) {
int64_t t_50 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743351, t_50, v1->len);
int32_t t_51 = (uint8_t)v1->d[t_50];
t_49 = (t_51 >= 48);
}
uint8_t t_52 = t_49;
if (t_52) {
int64_t t_53 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 27581743351, t_53, v1->len);
int32_t t_54 = (uint8_t)v1->d[t_53];
t_52 = (t_54 <= 57);
}
if (!t_52) break;
v3 = (v3 + 1);
}


if ((v3 == v6)) {
v0->f1 = v3;
static const struct { int32_t len; char d[32]; } s_55 = { 31, { 100,105,103,105,116,115,32,109,117,115,116,32,102,111,108,108,111,119,32,116,104,101,32,101,120,112,111,110,101,110,116,0 } };
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, ((tn_str *)&s_55));
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 48,0 } };
return ((tn_str *)&s_56);
}
}
v0->f1 = v3;
tn_str * t_57 = tn_slice(v1, v2, (int64_t)v3, 27581743359);
return t_57;
}
static inline uint8_t f_bool_of(S_json_Reader * v0) {
tn_str * v1;
tn_str * v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
tn_str * t_1 = v0->f7;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)));
if (t_3) {
int32_t t_4 = v0->f1;
int32_t t_5 = v0->f2;
t_3 = (t_4 < t_5);
}
uint8_t t_6 = t_3;
if (t_6) {
tn_str * t_7 = v0->f0;
int32_t t_8 = v0->f1;
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 27581743497, t_9, t_7->len);
int32_t t_10 = (uint8_t)t_7->d[t_9];
t_6 = (t_10 == 34);
}
if (t_6) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_11 = f_string(v0);
tn_str * t_12 = tn_strip(t_11);
tn_str * t_13 = tn_case(t_12, 0);
v1 = t_13;
static const struct { int32_t len; char d[5]; } s_14 = { 4, { 116,114,117,101,0 } };
uint8_t t_15 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_14)));
if (!t_15) {
static const struct { int32_t len; char d[2]; } s_16 = { 1, { 49,0 } };
t_15 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_16)));
}
uint8_t t_17 = t_15;
if (!t_17) {
static const struct { int32_t len; char d[4]; } s_18 = { 3, { 121,101,115,0 } };
t_17 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_18)));
}
if (t_17) {
return 1;
}
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 102,97,108,115,101,0 } };
uint8_t t_20 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_19)));
if (!t_20) {
static const struct { int32_t len; char d[2]; } s_21 = { 1, { 48,0 } };
t_20 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_21)));
}
uint8_t t_22 = t_20;
if (!t_22) {
static const struct { int32_t len; char d[3]; } s_23 = { 2, { 110,111,0 } };
t_22 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_23)));
}
uint8_t t_24 = t_22;
if (!t_24) {
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
t_24 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_25)));
}
if (t_24) {
return 0;
}
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 96,0 } };
static const struct { int32_t len; char d[23]; } s_27 = { 22, { 96,32,105,115,32,110,111,116,32,116,114,117,101,32,111,114,32,102,97,108,115,101,0 } };
tn_str * t_28 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_26), v1, ((tn_str *)&s_27) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_28);
return 0;
}
tn_str * t_29 = v0->f0;
v2 = t_29;
int32_t t_30 = v0->f1;
v3 = t_30;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_31), 0)) tn_panic(217, 27581743506, 0, 0);
int32_t t_32 = v0->f2;
uint8_t t_33 = (t_31 <= t_32);
if (t_33) {
int64_t t_34 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_34, v2->len);
int32_t t_35 = (uint8_t)v2->d[t_34];
t_33 = (t_35 == 116);
}
uint8_t t_36 = t_33;
if (t_36) {
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_37), 0)) tn_panic(217, 27581743506, 0, 0);
int64_t t_38 = (int64_t)t_37;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_38, v2->len);
int32_t t_39 = (uint8_t)v2->d[t_38];
t_36 = (t_39 == 114);
}
uint8_t t_40 = t_36;
if (t_40) {
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_41), 0)) tn_panic(217, 27581743506, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_42, v2->len);
int32_t t_43 = (uint8_t)v2->d[t_42];
t_40 = (t_43 == 117);
}
uint8_t t_44 = t_40;
if (t_44) {
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_45), 0)) tn_panic(217, 27581743506, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743506, t_46, v2->len);
int32_t t_47 = (uint8_t)v2->d[t_46];
t_44 = (t_47 == 101);
}
if (t_44) {
int32_t t_48 = v0->f1;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_48, 4, &t_49), 0)) tn_panic(217, 27581743507, 0, 0);
v0->f1 = t_49;
return 1;
}
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v3, 5, &t_50), 0)) tn_panic(217, 27581743510, 0, 0);
int32_t t_51 = v0->f2;
uint8_t t_52 = (t_50 <= t_51);
if (t_52) {
int64_t t_53 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_53, v2->len);
int32_t t_54 = (uint8_t)v2->d[t_53];
t_52 = (t_54 == 102);
}
uint8_t t_55 = t_52;
if (t_55) {
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_56), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_57, v2->len);
int32_t t_58 = (uint8_t)v2->d[t_57];
t_55 = (t_58 == 97);
}
uint8_t t_59 = t_55;
if (t_59) {
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_60), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_61, v2->len);
int32_t t_62 = (uint8_t)v2->d[t_61];
t_59 = (t_62 == 108);
}
uint8_t t_63 = t_59;
if (t_63) {
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_64), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_65, v2->len);
int32_t t_66 = (uint8_t)v2->d[t_65];
t_63 = (t_66 == 115);
}
uint8_t t_67 = t_63;
if (t_67) {
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_68), 0)) tn_panic(217, 27581743510, 0, 0);
int64_t t_69 = (int64_t)t_68;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 27581743510, t_69, v2->len);
int32_t t_70 = (uint8_t)v2->d[t_69];
t_67 = (t_70 == 101);
}
if (t_67) {
int32_t t_71 = v0->f1;
int32_t t_72; if (__builtin_expect(__builtin_add_overflow(t_71, 5, &t_72), 0)) tn_panic(217, 27581743511, 0, 0);
v0->f1 = t_72;
return 0;
}
static const struct { int32_t len; char d[14]; } s_73 = { 13, { 116,114,117,101,32,111,114,32,102,97,108,115,101,0 } };
tn_ks = ks; tn_ksd = ksd;
f_expected(v0, ((tn_str *)&s_73));
return 0;
}
static tn_str * f_quote_json(tn_str * v0) {
void * v1;
void * t_1 = f_writer();
v1 = t_1;
f_put_str_json(v1, v0);
tn_str * t_2 = f_written_json(v1);
return t_2;
}
static void * f_writer(void) {
void * t_1 = f_out_core();
return t_1;
}
static tn_str * f_written_json(void * v0) {
tn_str * t_1 = f_take_core(v0);
return t_1;
}
static void f_put_str_json(void * v0, tn_str * v1) {
int32_t t_1 = v1->len;
f_text_core(v0, v1, ((int64_t)((int64_t)t_1)));
}
static inline S_json_tree_Tree * f_nothing_json_tree(void) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 122641448981);
tn_arr * t_3 = tn_arr_new(0, 8, 122641448981);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 122641448981);
tn_arr * t_3 = tn_arr_new(0, 4, 122641448981);
#endif
S_json_tree_Tree * t_4 = tn_alloc(sizeof(S_json_tree_Tree));
t_4->f0 = 0;
t_4->f1 = ((tn_str *)&s_1);
t_4->f2 = t_2;
t_4->f3 = t_3;
return t_4;
}
static inline S_json_tree_Tree * f_flag_json_tree(uint8_t v0) {
tn_str * t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[5]; } s_3 = { 4, { 116,114,117,101,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_new(0, 8, 122641448983);
tn_arr * t_6 = tn_arr_new(0, 8, 122641448983);
#else
tn_arr * t_5 = tn_arr_new(0, 4, 122641448983);
tn_arr * t_6 = tn_arr_new(0, 4, 122641448983);
#endif
S_json_tree_Tree * t_7 = tn_alloc(sizeof(S_json_tree_Tree));
t_7->f0 = 1;
t_7->f1 = t_1;
t_7->f2 = t_5;
t_7->f3 = t_6;
return t_7;
}
static inline S_json_tree_Tree * f_text_json_tree(tn_str * v0) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 122641448985);
tn_arr * t_2 = tn_arr_new(0, 8, 122641448985);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 122641448985);
tn_arr * t_2 = tn_arr_new(0, 4, 122641448985);
#endif
S_json_tree_Tree * t_3 = tn_alloc(sizeof(S_json_tree_Tree));
t_3->f0 = 3;
t_3->f1 = v0;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static inline S_json_tree_Tree * f_literal_json_tree(tn_str * v0) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 122641448987);
tn_arr * t_2 = tn_arr_new(0, 8, 122641448987);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 122641448987);
tn_arr * t_2 = tn_arr_new(0, 4, 122641448987);
#endif
S_json_tree_Tree * t_3 = tn_alloc(sizeof(S_json_tree_Tree));
t_3->f0 = 2;
t_3->f1 = v0;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static inline S_json_tree_Tree * f_list_json_tree(tn_arr * v0) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 122641448989);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 122641448989);
#endif
S_json_tree_Tree * t_3 = tn_alloc(sizeof(S_json_tree_Tree));
t_3->f0 = 4;
t_3->f1 = ((tn_str *)&s_1);
t_3->f2 = t_2;
t_3->f3 = v0;
return t_3;
}
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
S_json_tree_Tree * t_2 = tn_alloc(sizeof(S_json_tree_Tree));
t_2->f0 = 5;
t_2->f1 = ((tn_str *)&s_1);
t_2->f2 = v0;
t_2->f3 = v1;
return t_2;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f__value_json_tree__2(S_json_Reader * v0) {
int32_t v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_3 = f_number_text(v0);
S_json_tree_Tree * t_4 = f_literal_json_tree(t_3);
return t_4;
}
tn_str * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641448996, t_7, t_5->len);
int32_t t_8 = (uint8_t)t_5->d[t_7];
v1 = t_8;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_string(v0);
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
return t_10;
}
if ((v1 == 123)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 8, 122641448999);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 4, 122641448999);
#endif
S_json_tree_Tree * t_13 = f_object_json_tree(t_11, t_12);
v2 = t_13;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f_open_json(v0, 123);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f_next_key(v0);
if (!t_15) break;
tn_arr * t_16 = v2->f2;
tn_str * t_17 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 8);
#else
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 4);
#endif
((tn_str * *)t_16->p)[t_16->len++] = t_17;
tn_arr * t_18 = v2->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_19 = f__value_json_tree(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 8);
#else
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 4);
#endif
((S_json_tree_Tree * *)t_18->p)[t_18->len++] = t_19;
}


return v2;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 122641449008);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 122641449008);
#endif
S_json_tree_Tree * t_21 = f_list_json_tree(t_20);
v3 = t_21;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_open_json(v0, 91);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_23 = f_next_item(v0);
if (!t_23) break;
tn_arr * t_24 = v3->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_25 = f__value_json_tree(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_json_tree_Tree * *)t_24->p)[t_24->len++] = t_25;
}


return v3;
}
uint8_t t_26 = (v1 == 116);
if (!t_26) {
t_26 = (v1 == 102);
}
if (t_26) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_27 = f_bool_of(v0);
S_json_tree_Tree * t_28 = f_flag_json_tree(t_27);
return t_28;
}
uint8_t t_29 = (v1 == 110);
if (t_29) {
uint8_t t_30 = f_null_json(v0);
t_29 = t_30;
}
if (t_29) {
S_json_tree_Tree * t_31 = f_nothing_json_tree();
return t_31;
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_32 = f_number_text(v0);
S_json_tree_Tree * t_33 = f_literal_json_tree(t_32);
return t_33;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f__value_json_tree__1(S_json_Reader * v0) {
int32_t v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_3 = f_number_text(v0);
S_json_tree_Tree * t_4 = f_literal_json_tree(t_3);
return t_4;
}
tn_str * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641448996, t_7, t_5->len);
int32_t t_8 = (uint8_t)t_5->d[t_7];
v1 = t_8;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_string(v0);
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
return t_10;
}
if ((v1 == 123)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 8, 122641448999);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 4, 122641448999);
#endif
S_json_tree_Tree * t_13 = f_object_json_tree(t_11, t_12);
v2 = t_13;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f_open_json(v0, 123);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f_next_key(v0);
if (!t_15) break;
tn_arr * t_16 = v2->f2;
tn_str * t_17 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 8);
#else
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 4);
#endif
((tn_str * *)t_16->p)[t_16->len++] = t_17;
tn_arr * t_18 = v2->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_19 = f__value_json_tree__2(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 8);
#else
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 4);
#endif
((S_json_tree_Tree * *)t_18->p)[t_18->len++] = t_19;
}


return v2;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 122641449008);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 122641449008);
#endif
S_json_tree_Tree * t_21 = f_list_json_tree(t_20);
v3 = t_21;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_open_json(v0, 91);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_23 = f_next_item(v0);
if (!t_23) break;
tn_arr * t_24 = v3->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_25 = f__value_json_tree__2(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_json_tree_Tree * *)t_24->p)[t_24->len++] = t_25;
}


return v3;
}
uint8_t t_26 = (v1 == 116);
if (!t_26) {
t_26 = (v1 == 102);
}
if (t_26) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_27 = f_bool_of(v0);
S_json_tree_Tree * t_28 = f_flag_json_tree(t_27);
return t_28;
}
uint8_t t_29 = (v1 == 110);
if (t_29) {
uint8_t t_30 = f_null_json(v0);
t_29 = t_30;
}
if (t_29) {
S_json_tree_Tree * t_31 = f_nothing_json_tree();
return t_31;
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_32 = f_number_text(v0);
S_json_tree_Tree * t_33 = f_literal_json_tree(t_32);
return t_33;
}
static S_json_tree_Tree * f__value_json_tree(S_json_Reader * v0) {
int32_t v1;
S_json_tree_Tree * v2;
S_json_tree_Tree * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
f_space_json(v0);
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_3 = f_number_text(v0);
S_json_tree_Tree * t_4 = f_literal_json_tree(t_3);
return t_4;
}
tn_str * t_5 = v0->f0;
int32_t t_6 = v0->f1;
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641448996, t_7, t_5->len);
int32_t t_8 = (uint8_t)t_5->d[t_7];
v1 = t_8;
if ((v1 == 34)) {
tn_ks = ks; tn_ksd = ksd;
tn_str * t_9 = f_string(v0);
S_json_tree_Tree * t_10 = f_text_json_tree(t_9);
return t_10;
}
if ((v1 == 123)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 8, 122641448999);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 122641448999);
tn_arr * t_12 = tn_arr_new(0, 4, 122641448999);
#endif
S_json_tree_Tree * t_13 = f_object_json_tree(t_11, t_12);
v2 = t_13;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_14 = f_open_json(v0, 123);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_15 = f_next_key(v0);
if (!t_15) break;
tn_arr * t_16 = v2->f2;
tn_str * t_17 = v0->f6;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 8);
#else
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow(t_16, 4);
#endif
((tn_str * *)t_16->p)[t_16->len++] = t_17;
tn_arr * t_18 = v2->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_19 = f__value_json_tree__1(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 8);
#else
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow(t_18, 4);
#endif
((S_json_tree_Tree * *)t_18->p)[t_18->len++] = t_19;
}


return v2;
}
if ((v1 == 91)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 122641449008);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 122641449008);
#endif
S_json_tree_Tree * t_21 = f_list_json_tree(t_20);
v3 = t_21;
tn_ks = ks; tn_ksd = ksd;
uint8_t t_22 = f_open_json(v0, 91);
for (;;) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_23 = f_next_item(v0);
if (!t_23) break;
tn_arr * t_24 = v3->f3;
tn_ks = ks; tn_ksd = 0;
S_json_tree_Tree * t_25 = f__value_json_tree__1(v0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 8);
#else
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
#endif
((S_json_tree_Tree * *)t_24->p)[t_24->len++] = t_25;
}


return v3;
}
uint8_t t_26 = (v1 == 116);
if (!t_26) {
t_26 = (v1 == 102);
}
if (t_26) {
tn_ks = ks; tn_ksd = ksd;
uint8_t t_27 = f_bool_of(v0);
S_json_tree_Tree * t_28 = f_flag_json_tree(t_27);
return t_28;
}
uint8_t t_29 = (v1 == 110);
if (t_29) {
uint8_t t_30 = f_null_json(v0);
t_29 = t_30;
}
if (t_29) {
S_json_tree_Tree * t_31 = f_nothing_json_tree();
return t_31;
}
tn_ks = ks; tn_ksd = ksd;
tn_str * t_32 = f_number_text(v0);
S_json_tree_Tree * t_33 = f_literal_json_tree(t_32);
return t_33;
}
static tn_enum * f_read_json_tree(tn_str * v0) {
S_json_Reader * v1;
S_json_tree_Tree * v2;
S_json_Reader * t_1 = f_reader_json(v0);
v1 = t_1;
S_json_tree_Tree * t_2 = f__value_json_tree(v1);
v2 = t_2;
f_done_json(v1);
tn_str * t_3 = v1->f3;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v1->f3;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_50 *)t_6)->f0 = t_5;
#endif
return t_6;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_929f09d7));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_7)->f0 = v2;
#else
((V_929f09d7 *)t_7)->f0 = v2;
#endif
return t_7;
}
static __attribute__((always_inline)) inline void f__put_json_tree__2(tn_arr * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = t_1;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3;
tn_str * t_4 = v1->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,97,108,115,101,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,114,117,101,0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
tn_str * t_9 = tn_keep_ks(t_3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_9;
break;
}
case INT64_C(2):
{
tn_str * t_10 = v1->f1;
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_11;
break;
}
case INT64_C(3):
{
tn_str * t_12 = v1->f1;
tn_str * t_13 = f_quote_json(t_12);
tn_str * t_14 = tn_keep_ks(t_13, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_14;
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 91,0 } };
tn_str * t_16 = tn_keep_str(((tn_str *)&s_15), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_16;
tn_arr * t_17 = v1->f3;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20); tn_del_round(dr_21);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_keep_str(((tn_str *)&s_22), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_23;
}
tn_arr * t_24 = v1->f3;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 122641449035, t_25, t_24->len);
S_json_tree_Tree * t_26 = ((S_json_tree_Tree * *)t_24->p)[t_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree(v0, t_26);
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 93,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 123,0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_30;
tn_arr * t_31 = v1->f3;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v3 = 0; v3 < t_33; v3++) { tn_release(m_34); tn_del_round(dr_35);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 44,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_37;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 122641449043, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
tn_str * t_41 = f_quote_json(t_40);
tn_str * t_42 = tn_keep_ks(t_41, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 58,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_44;
tn_arr * t_45 = v1->f3;
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 122641449045, t_46, t_45->len);
S_json_tree_Tree * t_47 = ((S_json_tree_Tree * *)t_45->p)[t_46];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree(v0, t_47);
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv1); tn_del_out(dr_35);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 125,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,117,108,108,0 } };
tn_str * t_51 = tn_keep_str(((tn_str *)&s_50), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_51;
break;
}
}
}
static __attribute__((always_inline)) inline void f__put_json_tree__1(tn_arr * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = t_1;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3;
tn_str * t_4 = v1->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,97,108,115,101,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,114,117,101,0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
tn_str * t_9 = tn_keep_ks(t_3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_9;
break;
}
case INT64_C(2):
{
tn_str * t_10 = v1->f1;
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_11;
break;
}
case INT64_C(3):
{
tn_str * t_12 = v1->f1;
tn_str * t_13 = f_quote_json(t_12);
tn_str * t_14 = tn_keep_ks(t_13, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_14;
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 91,0 } };
tn_str * t_16 = tn_keep_str(((tn_str *)&s_15), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_16;
tn_arr * t_17 = v1->f3;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20); tn_del_round(dr_21);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_keep_str(((tn_str *)&s_22), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_23;
}
tn_arr * t_24 = v1->f3;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 122641449035, t_25, t_24->len);
S_json_tree_Tree * t_26 = ((S_json_tree_Tree * *)t_24->p)[t_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree__2(v0, t_26);
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 93,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 123,0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_30;
tn_arr * t_31 = v1->f3;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v3 = 0; v3 < t_33; v3++) { tn_release(m_34); tn_del_round(dr_35);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 44,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_37;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 122641449043, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
tn_str * t_41 = f_quote_json(t_40);
tn_str * t_42 = tn_keep_ks(t_41, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 58,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_44;
tn_arr * t_45 = v1->f3;
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 122641449045, t_46, t_45->len);
S_json_tree_Tree * t_47 = ((S_json_tree_Tree * *)t_45->p)[t_46];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree__2(v0, t_47);
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv1); tn_del_out(dr_35);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 125,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,117,108,108,0 } };
tn_str * t_51 = tn_keep_str(((tn_str *)&s_50), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_51;
break;
}
}
}
static void f__put_json_tree(tn_arr * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v1->f0;
int32_t t_2 = t_1;
switch (t_2) {
case INT64_C(1):
{
tn_str * t_3;
tn_str * t_4 = v1->f1;
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
uint8_t t_6 = ((uint8_t)tn_streq(t_4, ((tn_str *)&s_5)));
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[6]; } s_7 = { 5, { 102,97,108,115,101,0 } };
t_3 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 116,114,117,101,0 } };
t_3 = ((tn_str *)&s_8);
break;
}
}
tn_str * t_9 = tn_keep_ks(t_3, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_9;
break;
}
case INT64_C(2):
{
tn_str * t_10 = v1->f1;
tn_str * t_11 = tn_keep_ks(t_10, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_11;
break;
}
case INT64_C(3):
{
tn_str * t_12 = v1->f1;
tn_str * t_13 = f_quote_json(t_12);
tn_str * t_14 = tn_keep_ks(t_13, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_14;
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[2]; } s_15 = { 1, { 91,0 } };
tn_str * t_16 = tn_keep_str(((tn_str *)&s_15), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_16;
tn_arr * t_17 = v1->f3;
int32_t t_18 = t_17->len;
int32_t t_19 = t_18;
tn_side sv0; tn_side_enter(&sv0);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
{
for (v2 = 0; v2 < t_19; v2++) { tn_release(m_20); tn_del_round(dr_21);
if ((v2 > 0)) {
static const struct { int32_t len; char d[2]; } s_22 = { 1, { 44,0 } };
tn_str * t_23 = tn_keep_str(((tn_str *)&s_22), (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v0->p)[v0->len++] = t_23;
}
tn_arr * t_24 = v1->f3;
int64_t t_25 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 122641449035, t_25, t_24->len);
S_json_tree_Tree * t_26 = ((S_json_tree_Tree * *)t_24->p)[t_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
f__put_json_tree__1(v0, t_26);
}
tn_release(m_20); tn_del_round(dr_21);
}
tn_side_exit(&sv0); tn_del_out(dr_21);
static const struct { int32_t len; char d[2]; } s_27 = { 1, { 93,0 } };
tn_str * t_28 = tn_keep_str(((tn_str *)&s_27), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_28;
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 123,0 } };
tn_str * t_30 = tn_keep_str(((tn_str *)&s_29), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_30;
tn_arr * t_31 = v1->f3;
int32_t t_32 = t_31->len;
int32_t t_33 = t_32;
tn_side sv1; tn_side_enter(&sv1);
char *m_34 = tn_mark();
int64_t dr_35 = tn_del_in();
{
for (v3 = 0; v3 < t_33; v3++) { tn_release(m_34); tn_del_round(dr_35);
if ((v3 > 0)) {
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 44,0 } };
tn_str * t_37 = tn_keep_str(((tn_str *)&s_36), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_37;
}
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 122641449043, t_39, t_38->len);
tn_str * t_40 = ((tn_str * *)t_38->p)[t_39];
tn_str * t_41 = f_quote_json(t_40);
tn_str * t_42 = tn_keep_ks(t_41, (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_42;
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 58,0 } };
tn_str * t_44 = tn_keep_str(((tn_str *)&s_43), (ks ? ks : &sv1));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, (ks ? ks : &sv1));
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, (ks ? ks : &sv1));
#endif
((tn_str * *)v0->p)[v0->len++] = t_44;
tn_arr * t_45 = v1->f3;
int64_t t_46 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 122641449045, t_46, t_45->len);
S_json_tree_Tree * t_47 = ((S_json_tree_Tree * *)t_45->p)[t_46];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
f__put_json_tree__1(v0, t_47);
}
tn_release(m_34); tn_del_round(dr_35);
}
tn_side_exit(&sv1); tn_del_out(dr_35);
static const struct { int32_t len; char d[2]; } s_48 = { 1, { 125,0 } };
tn_str * t_49 = tn_keep_str(((tn_str *)&s_48), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_49;
break;
}
default: {
static const struct { int32_t len; char d[5]; } s_50 = { 4, { 110,117,108,108,0 } };
tn_str * t_51 = tn_keep_str(((tn_str *)&s_50), ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 8, ks);
#else
if (__builtin_expect(v0->len == v0->cap, 0)) tn_grow_in(v0, 4, ks);
#endif
((tn_str * *)v0->p)[v0->len++] = t_51;
break;
}
}
}
static tn_str * f_write_json_tree(S_json_tree_Tree * v0) {
tn_arr * v1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 122641449055);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 122641449055);
#endif
v1 = t_1;
f__put_json_tree(v1, v0);
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = tn_join(v1, ((tn_str *)&s_2));
return t_3;
}
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f2; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
tn_str * t_5 = ((tn_str * *)d_4)[(int64_t)v2];
if (((uint8_t)tn_streq(t_5, v1))) {
return v2;
}
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_6 = v0->f2;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 122641449063, t_7, t_6->len);
tn_str * t_8 = ((tn_str * *)t_6->p)[t_7];
if (((uint8_t)tn_streq(t_8, v1))) {
return v2;
}
}

}

return (-1);
}
static inline uint8_t f_has_name_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t t_1 = f_place_json_tree(v0, v1);
return (t_1 >= 0);
}
static S_json_tree_Tree * f_part_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t v2;
int32_t t_1 = f_place_json_tree(v0, v1);
v2 = t_1;
S_json_tree_Tree * t_2;
uint8_t t_3 = (v2 < 0);
switch (t_3) {
case INT64_C(1):
{
S_json_tree_Tree * t_4 = f_nothing_json_tree();
t_2 = t_4;
break;
}
default: {
tn_arr * t_5 = v0->f3;
int64_t t_6 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 122641449073, t_6, t_5->len);
S_json_tree_Tree * t_7 = ((S_json_tree_Tree * *)t_5->p)[t_6];
t_2 = t_7;
break;
}
}
return t_2;
}
static tn_str * f_text_of_json_tree(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2) {
S_json_tree_Tree * v3;
S_json_tree_Tree * t_1 = f_part_json_tree(v0, v1);
v3 = t_1;
tn_str * t_2;
int32_t t_3 = v3->f0;
uint8_t t_4 = (t_3 == 3);
switch (t_4) {
case INT64_C(1):
{
tn_str * t_5 = v3->f1;
t_2 = t_5;
break;
}
default: {
t_2 = v2;
break;
}
}
return t_2;
}
static inline uint8_t f_is_text_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_json_tree_Tree * t_2 = f_part_json_tree(v0, v1);
int32_t t_3 = t_2->f0;
uint8_t t_4 = (t_3 == 3);
tn_release(mark); tn_del_out(dr_1); return t_4;
}
static inline double f_number_of_json_tree(S_json_tree_Tree * v0) {
double t_1;
tn_str * t_2 = v0->f1;
uint8_t t_3 = tn_is_float(t_2, 122641449083);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
tn_str * t_5 = v0->f1;
double t_6 = tn_parse_float(t_5, 122641449083);
t_1 = t_6;
break;
}
default: {
t_1 = (0.0);
break;
}
}
return t_1;
}
static inline int32_t f_whole_of(S_json_tree_Tree * v0, tn_str * v1, int32_t v2) {
S_json_tree_Tree * v3;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_json_tree_Tree * t_2 = f_part_json_tree(v0, v1);
v3 = t_2;
int32_t t_3 = v3->f0;
if ((t_3 != 2)) {
int32_t t_4 = v2;
tn_release(mark); tn_del_out(dr_1); return t_4;
}
double t_5 = f_number_of_json_tree(v3);
double t_6 = tn_max_f64(t_5, (-2147483648.0));
double t_7 = tn_min_f64(t_6, (2147483647.0));
int32_t t_8 = tn_f2i32(t_7);
int32_t t_9 = t_8;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
static inline uint8_t f_is_plain_json_tree(S_json_tree_Tree * v0) {
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 == 2);
if (t_2) {
tn_str * t_3 = v0->f1;
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 46,0 } };
uint8_t t_5 = tn_find(t_3, ((tn_str *)&s_4)) >= 0;
t_2 = (!t_5);
}
uint8_t t_6 = t_2;
if (t_6) {
tn_str * t_7 = v0->f1;
static const struct { int32_t len; char d[2]; } s_8 = { 1, { 101,0 } };
uint8_t t_9 = tn_find(t_7, ((tn_str *)&s_8)) >= 0;
t_6 = (!t_9);
}
uint8_t t_10 = t_6;
if (t_10) {
tn_str * t_11 = v0->f1;
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 69,0 } };
uint8_t t_13 = tn_find(t_11, ((tn_str *)&s_12)) >= 0;
t_10 = (!t_13);
}
return t_10;
}
static S_json_tree_Tree * f_with_json_tree(S_json_tree_Tree * v0, tn_str * v1, S_json_tree_Tree * v2) {
int32_t v3;
tn_arr * v4;
tn_arr * v5;
int32_t t_1 = f_place_json_tree(v0, v1);
v3 = t_1;
tn_arr * t_2 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_copy(t_2, 8, 122641449098);
#else
tn_arr * t_3 = tn_arr_copy(t_2, 4, 122641449098);
#endif
v4 = t_3;
tn_arr * t_4 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_5 = tn_arr_copy(t_4, 8, 122641449099);
#else
tn_arr * t_5 = tn_arr_copy(t_4, 4, 122641449099);
#endif
v5 = t_5;
if ((v3 < 0)) {
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 8);
#else
if (__builtin_expect(v4->len == v4->cap, 0)) tn_grow(v4, 4);
#endif
((tn_str * *)v4->p)[v4->len++] = v1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = v2;
} else {
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v5->len, 0)) tn_panic(1, 122641449104, t_6, v5->len);
((S_json_tree_Tree * *)v5->p)[t_6] = v2;
}
S_json_tree_Tree * t_7 = f_object_json_tree(v4, v5);
return t_7;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f_merged_json_tree__6(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f_merged_json_tree__5(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree__6(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f_merged_json_tree__4(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree__5(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f_merged_json_tree__3(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree__4(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f_merged_json_tree__2(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree__3(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static __attribute__((always_inline)) inline S_json_tree_Tree * f_merged_json_tree__1(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree__2(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static S_json_tree_Tree * f_merged_json_tree(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
int32_t v3;
int32_t v4;
uint8_t v5;
tn_arr * t_1 = v0->f2;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_copy(t_1, 8, 122641449129);
#else
tn_arr * t_2 = tn_arr_copy(t_1, 4, 122641449129);
#endif
tn_arr * t_3 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_copy(t_3, 8, 122641449129);
#else
tn_arr * t_4 = tn_arr_copy(t_3, 4, 122641449129);
#endif
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
v2 = t_5;
tn_arr * t_6 = v1->f2;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v3 = 0; v3 < t_8; v3++) {
tn_arr * t_9 = v1->f2;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 122641449131, t_10, t_9->len);
tn_str * t_11 = ((tn_str * *)t_9->p)[t_10];
int32_t t_12 = f_place_json_tree(v2, t_11);
v4 = t_12;
if ((v4 < 0)) {
tn_arr * t_13 = v2->f2;
tn_arr * t_14 = v1->f2;
int64_t t_15 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 122641449133, t_15, t_14->len);
tn_str * t_16 = ((tn_str * *)t_14->p)[t_15];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 8);
#else
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow(t_13, 4);
#endif
((tn_str * *)t_13->p)[t_13->len++] = t_16;
tn_arr * t_17 = v2->f3;
tn_arr * t_18 = v1->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 122641449134, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 8);
#else
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow(t_17, 4);
#endif
((S_json_tree_Tree * *)t_17->p)[t_17->len++] = t_20;
} else {
tn_arr * t_21 = v2->f3;
int64_t t_22 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 122641449136, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
int32_t t_24 = t_23->f0;
uint8_t t_25 = (t_24 == 5);
if (t_25) {
tn_arr * t_26 = v1->f3;
int64_t t_27 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 122641449136, t_27, t_26->len);
S_json_tree_Tree * t_28 = ((S_json_tree_Tree * *)t_26->p)[t_27];
int32_t t_29 = t_28->f0;
t_25 = (t_29 == 5);
}
v5 = t_25;
tn_arr * t_30 = v2->f3;
int64_t t_31 = (int64_t)v4;
S_json_tree_Tree * t_32;
uint8_t t_33 = v5;
switch (t_33) {
case INT64_C(1):
{
tn_arr * t_34 = v2->f3;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 122641449137, t_35, t_34->len);
S_json_tree_Tree * t_36 = ((S_json_tree_Tree * *)t_34->p)[t_35];
tn_arr * t_37 = v1->f3;
int64_t t_38 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 122641449137, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = f_merged_json_tree__1(t_36, t_39);
t_32 = t_40;
break;
}
default: {
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 122641449137, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
t_32 = t_43;
break;
}
}
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 122641449137, t_31, t_30->len);
((S_json_tree_Tree * *)t_30->p)[t_31] = t_32;
}
}

}

return v2;
}
static S_json_tree_Tree * f_decimal_json_tree(double v0) {
S_json_tree_Tree * t_1 = f_decimals_json_tree(v0, 6);
return t_1;
}
static S_json_tree_Tree * f_decimals_json_tree(double v0, int32_t v1) {
tn_str * t_1 = f_places_json_tree(v0, v1);
S_json_tree_Tree * t_2 = f_literal_json_tree(t_1);
return t_2;
}
static tn_str * f_places_json_tree(double v0, int32_t v1) {
int32_t v2;
int32_t v3;
double v4;
double v5;
double v6;
double v7;
double v8;
double v9;
double v10;
int64_t v11;
double v12;
tn_str * v13;
int32_t v14;
tn_str * v15;
int32_t v16;
tn_str * v17;
v2 = 1;
int32_t t_1 = v1;
{
for (v3 = 0; v3 < t_1; v3++) {
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(v2, 10, &t_2), 0)) tn_panic(217, 122641449156, 0, 0);
v2 = t_2;
}

}

v4 = ((double)v2);
double t_3 = fabs(v0);
v5 = t_3;
v6 = (v5 * v4);
if ((!(v6 < (9007199254740992.0)))) {
tn_str * t_4;
uint8_t t_5 = ((uint8_t)tn_lt_f64(v0, (0.0)));
switch (t_5) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 45,0 } };
t_4 = ((tn_str *)&s_6);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_7 = { 0, { 0 } };
t_4 = ((tn_str *)&s_7);
break;
}
}
tn_str * t_8 = f__large_json_tree(v5, v1);
tn_str * t_9 = tn_concat(t_4, t_8);
return t_9;
}
v7 = ((134217729.0) * v5);
v8 = (v7 - (v7 - v5));
v9 = (v5 - v8);
v10 = (((v8 * v4) - v6) + (v9 * v4));
double t_10 = floor(v6);
int64_t t_11 = tn_f2i(t_10);
v11 = t_11;
double t_12 = floor(v6);
v12 = ((v6 - t_12) - (0.5));
uint8_t t_13 = ((uint8_t)tn_lt_f64((0.0), (v12 + v10)));
if (!t_13) {
uint8_t t_14 = ((v12 + v10) == (0.0));
if (t_14) {
int64_t t_15 = INT64_C(2);
t_14 = ((v11 % t_15) == INT64_C(1));
}
t_13 = t_14;
}
if (t_13) {
v11 = (v11 + INT64_C(1));
}
tn_str * t_16;
uint8_t t_17 = ((uint8_t)tn_lt_f64(v0, (0.0)));
if (t_17) {
t_17 = (v11 != INT64_C(0));
}
uint8_t t_18 = t_17;
switch (t_18) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 45,0 } };
t_16 = ((tn_str *)&s_19);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
t_16 = ((tn_str *)&s_20);
break;
}
}
v13 = t_16;
int64_t t_21 = ((int64_t)v2);
if (__builtin_expect(t_21 == 0, 0)) tn_panic(2, 122641449170, 0, 0);
if (__builtin_expect(t_21 == -1 && v11 == INT64_MIN, 0)) tn_panic(3, 122641449170, 0, 0);
v14 = ((int32_t)(v11 % t_21));
int64_t t_22 = ((int64_t)v2);
if (__builtin_expect(t_22 == 0, 0)) tn_panic(2, 122641449171, 0, 0);
if (__builtin_expect(t_22 == -1 && v11 == INT64_MIN, 0)) tn_panic(3, 122641449171, 0, 0);
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, (v11 / t_22));
tn_str * t_25 = tn_concat(v13, t_24);
v15 = t_25;
if ((v14 == 0)) {
return v15;
}
v16 = v1;
for (;;) {
if (!((v14 % 10) == 0)) break;
v14 = (v14 / 10);
int32_t t_26; if (__builtin_expect(__builtin_sub_overflow(v16, 1, &t_26), 0)) tn_panic(217, 122641449176, 0, 0);
v16 = t_26;
}


tn_str * t_27 = tn_str_int(v14);
v17 = t_27;
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 46,0 } };
static const struct { int32_t len; char d[10]; } s_29 = { 9, { 48,48,48,48,48,48,48,48,48,0 } };
int32_t t_30 = v17->len;
int32_t t_31; if (__builtin_expect(__builtin_sub_overflow(v16, t_30, &t_31), 0)) tn_panic(217, 122641449179, 0, 0);
tn_str * t_32 = tn_slice(((tn_str *)&s_29), 0, (int64_t)t_31, 122641449179);
tn_str * t_33 = tn_concat_n((tn_str *[]){ v15, ((tn_str *)&s_28), t_32, v17 }, 4);
return t_33;
}
static tn_str * f__large_json_tree(double v0, int32_t v1) {
double v2;
tn_str * v3;
double v4;
int32_t v5;
tn_arr * v6;
int32_t v7;
int64_t v8;
int32_t v9;
int64_t v10;
tn_str * v11;
int32_t v12;
tn_str * v13;
int own11 = 0;
if (((v0 - v0) != (0.0))) {
tn_str * t_1;
uint8_t t_2 = (v0 == v0);
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[4]; } s_3 = { 3, { 105,110,102,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
default: {
static const struct { int32_t len; char d[4]; } s_4 = { 3, { 110,97,110,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
}
return t_1;
}
if ((v0 < (9007199254740992.0))) {
double t_5 = floor(v0);
v2 = t_5;
tn_str * t_6 = f_places_json_tree((v0 - v2), v1);
v3 = t_6;
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 49,0 } };
if (((uint8_t)tn_streq(v3, ((tn_str *)&s_7)))) {
int64_t t_8 = tn_f2i(v2);
tn_str * t_9 = tn_str_int((t_8 + INT64_C(1)));
return t_9;
}
int64_t t_10 = tn_f2i(v2);
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, t_10);
int32_t t_13 = v3->len;
tn_str * t_14 = tn_slice(v3, 1, (int64_t)t_13, 122641449189);
tn_str * t_15 = tn_concat(t_12, t_14);
return t_15;
}
v4 = v0;
v5 = 0;
for (;;) {
if (!(v4 >= (9007199254740992.0))) break;
v4 = (v4 * (0.5));
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_16), 0)) tn_panic(217, 122641449195, 0, 0);
v5 = t_16;
}


int64_t t_17 = tn_f2i(v4);
int64_t t_18 = INT64_C(1000000000);
int64_t t_19 = tn_f2i(v4);
int64_t t_20 = INT64_C(1000000000);
tn_arr * t_21 = tn_del_arr_new(0, 2, 8, 5184, 122641449197);
((int64_t *)t_21->p)[0] = (t_17 % t_18);
((int64_t *)t_21->p)[1] = (t_19 / t_20);
v6 = t_21;
for (;;) {
if (!(v5 > 0)) break;
int32_t t_22 = 29 < v5 ? 29 : v5;
v7 = t_22;
v5 = (v5 - v7);
v8 = INT64_C(0);
int32_t t_23 = v6->len;
int32_t t_24 = t_23;
int64_t l_25 = v6->len; void *d_25 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_24, l_25), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_24; v9++) {
int64_t t_26 = ((int64_t *)d_25)[(int64_t)v9];
v10 = ((t_26 * ((int64_t)((uint64_t)INT64_C(1) << (v7 & 63)))) + v8);
int64_t t_27 = (int64_t)v9;
int64_t t_28 = INT64_C(1000000000);
((int64_t *)d_25)[t_27] = (v10 % t_28);
int64_t t_29 = INT64_C(1000000000);
v8 = (v10 / t_29);
}
} else {
for (v9 = 0; v9 < t_24; v9++) {
int64_t t_30 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_25, 0)) tn_panic(1, 122641449203, t_30, l_25);
int64_t t_31 = ((int64_t *)d_25)[t_30];
v10 = ((t_31 * ((int64_t)((uint64_t)INT64_C(1) << (v7 & 63)))) + v8);
int64_t t_32 = (int64_t)v9;
int64_t t_33 = INT64_C(1000000000);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_25, 0)) tn_panic(1, 122641449204, t_32, l_25);
((int64_t *)d_25)[t_32] = (v10 % t_33);
int64_t t_34 = INT64_C(1000000000);
v8 = (v10 / t_34);
}

}

if ((v8 > INT64_C(0))) {
tn_del_alive(v6, 0, 122641449207);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
((int64_t *)v6->p)[v6->len++] = v8;
}
}


for (;;) {
int32_t t_35 = v6->len;
int64_t t_36 = ((int64_t)t_35 - (int64_t)1);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v6->len, 0)) tn_panic(1, 122641449209, t_36, v6->len);
int64_t t_37 = ((int64_t *)v6->p)[t_36];
if (!(t_37 == INT64_C(0))) break;
if (__builtin_expect(v6->len == 0, 0)) tn_panic(4, 122641449209, 0, 0);
int64_t t_38 = ((int64_t *)v6->p)[--v6->len];
}


int32_t t_39 = v6->len;
int64_t t_40 = ((int64_t)t_39 - (int64_t)1);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 122641449210, t_40, v6->len);
int64_t t_41 = ((int64_t *)v6->p)[t_40];
tn_str * t_42 = tn_str_int(t_41);
v11 = t_42;
own11 = 0;
int32_t t_43 = v6->len;
int32_t t_44 = t_43;
int64_t l_45 = v6->len; void *d_45 = (void *)v6->p;
tn_side sv0; tn_side_enter(&sv0);
char *m_46 = tn_mark();
int64_t dr_47 = tn_del_in();
{
for (v12 = 1; v12 < t_44; v12++) { tn_release(m_46); tn_del_round(dr_47);
int32_t t_48 = v6->len;
int64_t t_49 = (((int64_t)t_48 - (int64_t)1) - (int64_t)v12);
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_45, 0)) tn_panic(1, 122641449212, t_49, l_45);
int64_t t_50 = ((int64_t *)d_45)[t_49];
tn_str * t_51 = tn_str_int(t_50);
v13 = t_51;
static const struct { int32_t len; char d[10]; } s_52 = { 9, { 48,48,48,48,48,48,48,48,48,0 } };
int32_t t_53 = v13->len;
tn_str * t_54 = tn_slice(((tn_str *)&s_52), 0, (int64_t)(9 - t_53), 122641449213);
v11 = tn_append_in(v11, own11, t_54, &sv0); own11 = 1;
v11 = tn_append_in(v11, own11, v13, &sv0); own11 = 1;
}
tn_release(m_46); tn_del_round(dr_47);
}
tn_side_exit(&sv0); tn_del_out(dr_47);
own11 = 0;
return v11;
}
static inline uint8_t f__is_output_effect_graph(tn_str * v0) {
static const struct { int32_t len; char d[13]; } s_1 = { 12, { 83,112,114,105,116,101,79,117,116,112,117,116,0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[11]; } s_3 = { 10, { 77,101,115,104,79,117,116,112,117,116,0 } };
t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_3)));
}
uint8_t t_4 = t_2;
if (!t_4) {
static const struct { int32_t len; char d[13]; } s_5 = { 12, { 82,105,98,98,111,110,79,117,116,112,117,116,0 } };
t_4 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_5)));
}
return t_4;
}
static inline uint8_t f__on_way(tn_str * v0) {
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 83,112,97,119,110,0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[11]; } s_3 = { 10, { 73,110,105,116,105,97,108,105,122,101,0 } };
t_2 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_3)));
}
uint8_t t_4 = t_2;
if (!t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 85,112,100,97,116,101,0 } };
t_4 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_5)));
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__is_output_effect_graph(v0);
t_6 = t_7;
}
return t_6;
}
static inline uint8_t f_is_position(S_json_tree_Tree * v0) {
S_json_tree_Tree * v1;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 == 4);
if (t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 == 2);
}
uint8_t t_5 = t_2;
if (t_5) {
tn_arr * t_6 = v0->f3;
tn_arr *x_7 = t_6;
int64_t n_7 = x_7->len;
S_json_tree_Tree * *p_7 = x_7->p;
uint8_t t_7 = 1;
struct c_mesh_reduce_876 c_mesh_reduce_876 = { p_7, 0 };
if (tn_par(w_mesh_reduce_784, &c_mesh_reduce_876, sizeof c_mesh_reduce_876, n_7, 113, 1)) {
t_7 = !tn_par_any();
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v1 = p_7[i_7];
int32_t t_8 = v1->f0;
uint8_t t_9 = (t_8 == 2);
if (t_9) {
tn_str * t_10 = v1->f1;
uint8_t t_11 = tn_is_float(t_10, 15418261520);
t_9 = t_11;
}
uint8_t t_12 = t_9;
if (t_12) {
tn_str * t_13 = v1->f1;
double t_14 = tn_parse_float(t_13, 15418261520);
double t_15 = fabs(t_14);
t_12 = (t_15 <= (100000.0));
}
if (!t_12) { t_7 = 0; break; }
}
}
t_5 = t_7;
}
return t_5;
}
static __attribute__((always_inline)) inline tn_enum * f__with_parameters__6(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static __attribute__((always_inline)) inline tn_enum * f__with_parameters__5(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters__6(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static __attribute__((always_inline)) inline tn_enum * f__with_parameters__4(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters__5(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static __attribute__((always_inline)) inline tn_enum * f__with_parameters__3(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters__4(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static __attribute__((always_inline)) inline tn_enum * f__with_parameters__2(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters__3(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static __attribute__((always_inline)) inline tn_enum * f__with_parameters__1(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters__2(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static tn_enum * f__with_parameters(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, int32_t v3) {
tn_str * v4;
tn_arr * v5;
S_json_tree_Tree * v6;
tn_str * v7;
S_json_tree_Tree * v8;
if ((v3 > 24)) {
static const struct { int32_t len; char d[39]; } s_1 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,50,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_2 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_2 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_2->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_2)->f0 = ((tn_str *)&s_1);
#else
((V_ea9277c9_50 *)t_2)->f0 = ((tn_str *)&s_1);
#endif
return t_2;
}
int32_t t_3 = v0->f0;
uint8_t t_4 = (t_3 == 5);
if (t_4) {
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_6 = f_has_name_json_tree(v0, ((tn_str *)&s_5));
t_4 = t_6;
}
if (t_4) {
tn_arr * t_7 = v0->f3;
int32_t t_8 = t_7->len;
uint8_t t_9 = (t_8 != 1);
if (!t_9) {
static const struct { int32_t len; char d[7]; } s_10 = { 6, { 36,112,97,114,97,109,0 } };
uint8_t t_11 = f_is_text_json_tree(v0, ((tn_str *)&s_10));
t_9 = (!t_11);
}
if (t_9) {
static const struct { int32_t len; char d[65]; } s_12 = { 64, { 118,102,120,32,103,114,97,112,104,58,32,36,112,97,114,97,109,32,109,117,115,116,32,98,101,32,116,104,101,32,111,110,108,121,32,112,114,111,112,101,114,116,121,32,97,110,100,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_13 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_13 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_13->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_13)->f0 = ((tn_str *)&s_12);
#else
((V_ea9277c9_50 *)t_13)->f0 = ((tn_str *)&s_12);
#endif
return t_13;
}
tn_arr * t_14 = v0->f3;
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 15418261526, t_15, t_14->len);
S_json_tree_Tree * t_16 = ((S_json_tree_Tree * *)t_14->p)[t_15];
tn_str * t_17 = t_16->f1;
v4 = t_17;
uint8_t t_18 = f_has_name_json_tree(v1, v4);
if ((!t_18)) {
static const struct { int32_t len; char d[31]; } s_19 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v4, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
S_json_tree_Tree * t_23;
uint8_t t_24 = f_has_name_json_tree(v2, v4);
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
t_23 = v2;
break;
}
default: {
t_23 = v1;
break;
}
}
S_json_tree_Tree * t_26 = f_part_json_tree(t_23, v4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = v0->f0;
uint8_t t_29 = (t_28 != 5);
if (t_29) {
int32_t t_30 = v0->f0;
t_29 = (t_30 != 4);
}
if (t_29) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_31 = tn_alloc(sizeof(V_929f09d7));
#endif
t_31->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_31)->f0 = v0;
#else
((V_929f09d7 *)t_31)->f0 = v0;
#endif
return t_31;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_32 = tn_arr_new(0, 8, 15418261531);
#else
tn_arr * t_32 = tn_arr_new(0, 4, 15418261531);
#endif
v5 = t_32;
tn_arr * t_33 = v0->f3;
tn_arr * t_34 = t_33;
for (int64_t it_34 = 0; it_34 < t_34->len; it_34++) {
v6 = ((S_json_tree_Tree * *)t_34->p)[it_34];
S_json_tree_Tree * t_35;
tn_enum * t_36 = f__with_parameters__1(v6, v1, v2, (v3 + 1));
tn_enum * t_37 = t_36;
switch (t_37->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5 *)t_37)->f0;
#else
v8 = ((V_929f09d7 *)t_37)->f0;
#endif
t_35 = v8;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
v7 = ((V_ea9277c9_50 *)t_37)->f0;
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = v7;
#else
((V_ea9277c9_50 *)t_38)->f0 = v7;
#endif
return t_38;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_35;
}


tn_enum * t_39;
int32_t t_40 = v0->f0;
uint8_t t_41 = (t_40 == 4);
switch (t_41) {
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_43 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_43 = tn_alloc(sizeof(V_929f09d7));
#endif
t_43->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_43)->f0 = t_42;
#else
((V_929f09d7 *)t_43)->f0 = t_42;
#endif
t_39 = t_43;
break;
}
default: {
tn_arr * t_44 = v0->f2;
S_json_tree_Tree * t_45 = f_object_json_tree(t_44, v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_929f09d7));
#endif
t_46->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_46)->f0 = t_45;
#else
((V_929f09d7 *)t_46)->f0 = t_45;
#endif
t_39 = t_46;
break;
}
}
return t_39;
}
static tn_enum * f__nodes_effect_graph(S_json_tree_Tree * v0) {
S_effect_graph__Way * v1;
int32_t v2;
S_json_tree_Tree * v3;
tn_str * v4;
tn_str * v5;
S_json_tree_Tree * v6;
tn_str * v7;
tn_map * t_1 = tn_map_new(0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 15418261545);
tn_arr * t_3 = tn_arr_new(0, 8, 15418261545);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 15418261545);
tn_arr * t_3 = tn_arr_new(0, 4, 15418261545);
#endif
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 5180, 15418261545);
S_effect_graph__Way * t_5 = tn_alloc(sizeof(S_effect_graph__Way));
t_5->f0 = t_1;
t_5->f1 = t_2;
t_5->f2 = t_3;
t_5->f3 = t_4;
v1 = t_5;
tn_arr * t_6 = v0->f3;
int32_t t_7 = t_6->len;
int32_t t_8 = t_7;
{
for (v2 = 0; v2 < t_8; v2++) {
tn_arr * t_9 = v0->f3;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15418261547, t_10, t_9->len);
S_json_tree_Tree * t_11 = ((S_json_tree_Tree * *)t_9->p)[t_10];
v3 = t_11;
static const struct { int32_t len; char d[3]; } s_12 = { 2, { 105,100,0 } };
uint8_t t_13 = f_is_text_json_tree(v3, ((tn_str *)&s_12));
uint8_t t_14 = (!t_13);
if (!t_14) {
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 116,121,112,101,0 } };
uint8_t t_16 = f_is_text_json_tree(v3, ((tn_str *)&s_15));
t_14 = (!t_16);
}
if (t_14) {
static const struct { int32_t len; char d[44]; } s_17 = { 43, { 118,102,120,32,103,114,97,112,104,58,32,110,111,100,101,32,114,101,113,117,105,114,101,115,32,115,116,114,105,110,103,32,105,100,32,97,110,100,32,116,121,112,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_274));
#else
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_274));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_274 *)t_18)->f0 = ((tn_str *)&s_17);
#else
((V_ea9277c9_274 *)t_18)->f0 = ((tn_str *)&s_17);
#endif
return t_18;
}
static const struct { int32_t len; char d[3]; } s_19 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_20 = { 0, { 0 } };
tn_str * t_21 = f_text_of_json_tree(v3, ((tn_str *)&s_19), ((tn_str *)&s_20));
v4 = t_21;
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
tn_str * t_24 = f_text_of_json_tree(v3, ((tn_str *)&s_22), ((tn_str *)&s_23));
v5 = t_24;
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
uint8_t t_26 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_25)));
if (!t_26) {
int32_t t_27 = v4->len;
t_26 = (t_27 > 64);
}
uint8_t t_28 = t_26;
if (!t_28) {
uint8_t t_29 = f_is_id_graph_values(v4);
t_28 = (!t_29);
}
uint8_t t_30 = t_28;
if (!t_30) {
uint8_t t_31 = f__on_way(v5);
t_30 = (!t_31);
}
if (t_30) {
static const struct { int32_t len; char d[36]; } s_32 = { 35, { 118,102,120,32,103,114,97,112,104,58,32,105,110,118,97,108,105,100,32,105,100,47,116,121,112,101,32,97,116,32,110,111,100,101,32,0 } };
_Alignas(8) char b_33[72];
tn_str * t_34 = tn_str_int_at(b_33, v2);
tn_str * t_35 = tn_concat(((tn_str *)&s_32), t_34);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_36 = tn_alloc(sizeof(V_93a359bc_274));
#else
tn_enum * t_36 = tn_alloc(sizeof(V_ea9277c9_274));
#endif
t_36->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_274 *)t_36)->f0 = t_35;
#else
((V_ea9277c9_274 *)t_36)->f0 = t_35;
#endif
return t_36;
}
tn_map * t_37 = v1->f0;
uint8_t t_38 = tn_map_find(t_37, (int64_t)v4, 1) != 0;
if (t_38) {
static const struct { int32_t len; char d[31]; } s_39 = { 30, { 118,102,120,32,103,114,97,112,104,58,32,100,117,112,108,105,99,97,116,101,32,110,111,100,101,32,105,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_40 = { 1, { 39,0 } };
tn_str * t_41 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_39), v4, ((tn_str *)&s_40) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_42 = tn_alloc(sizeof(V_93a359bc_274));
#else
tn_enum * t_42 = tn_alloc(sizeof(V_ea9277c9_274));
#endif
t_42->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_274 *)t_42)->f0 = t_41;
#else
((V_ea9277c9_274 *)t_42)->f0 = t_41;
#endif
return t_42;
}
static const struct { int32_t len; char d[11]; } s_43 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_44 = f_part_json_tree(v3, ((tn_str *)&s_43));
v6 = t_44;
int32_t t_45 = v6->f0;
uint8_t t_46 = (t_45 != 0);
if (t_46) {
int32_t t_47 = v6->f0;
t_46 = (t_47 != 5);
}
if (t_46) {
static const struct { int32_t len; char d[27]; } s_48 = { 26, { 118,102,120,32,103,114,97,112,104,58,32,112,114,111,112,101,114,116,105,101,115,32,111,102,32,39,0 } };
static const struct { int32_t len; char d[20]; } s_49 = { 19, { 39,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_50 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_48), v4, ((tn_str *)&s_49) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_51 = tn_alloc(sizeof(V_93a359bc_274));
#else
tn_enum * t_51 = tn_alloc(sizeof(V_ea9277c9_274));
#endif
t_51->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_274 *)t_51)->f0 = t_50;
#else
((V_ea9277c9_274 *)t_51)->f0 = t_50;
#endif
return t_51;
}
static const struct { int32_t len; char d[9]; } s_52 = { 8, { 112,111,115,105,116,105,111,110,0 } };
uint8_t t_53 = f_has_name_json_tree(v3, ((tn_str *)&s_52));
uint8_t t_54 = t_53;
if (t_54) {
static const struct { int32_t len; char d[9]; } s_55 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_json_tree_Tree * t_56 = f_part_json_tree(v3, ((tn_str *)&s_55));
uint8_t t_57 = f_is_position(t_56);
t_54 = (!t_57);
}
if (t_54) {
static const struct { int32_t len; char d[25]; } s_58 = { 24, { 118,102,120,32,103,114,97,112,104,58,32,112,111,115,105,116,105,111,110,32,111,102,32,39,0 } };
static const struct { int32_t len; char d[42]; } s_59 = { 41, { 39,32,109,117,115,116,32,98,101,32,116,119,111,32,98,111,117,110,100,101,100,32,110,117,109,101,114,105,99,32,99,111,111,114,100,105,110,97,116,101,115,0 } };
tn_str * t_60 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_58), v4, ((tn_str *)&s_59) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_61 = tn_alloc(sizeof(V_93a359bc_274));
#else
tn_enum * t_61 = tn_alloc(sizeof(V_ea9277c9_274));
#endif
t_61->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_274 *)t_61)->f0 = t_60;
#else
((V_ea9277c9_274 *)t_61)->f0 = t_60;
#endif
return t_61;
}
tn_arr * t_62 = v3->f2;
tn_arr * t_63 = t_62;
int32_t t_64 = t_63->len;
char *m_65 = tn_mark();
int64_t dr_66 = tn_del_in();
for (int64_t it_63 = 0; it_63 < t_64; it_63++) { tn_release(m_65); tn_del_round(dr_66);
v7 = ((tn_str * *)t_63->p)[it_63];
static const struct { int32_t len; char d[3]; } s_67 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[11]; } s_69 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
static const struct { int32_t len; char d[9]; } s_70 = { 8, { 112,111,115,105,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_71 = tn_arr_new(4, 8, 15418261557);
#else
tn_arr * t_71 = tn_arr_new(4, 4, 15418261557);
#endif
((tn_str * *)t_71->p)[0] = ((tn_str *)&s_67);
((tn_str * *)t_71->p)[1] = ((tn_str *)&s_68);
((tn_str * *)t_71->p)[2] = ((tn_str *)&s_69);
((tn_str * *)t_71->p)[3] = ((tn_str *)&s_70);
uint8_t t_72 = tn_index_str(t_71, (int64_t)v7) >= 0;
if ((!t_72)) {
static const struct { int32_t len; char d[30]; } s_73 = { 29, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,110,111,100,101,32,107,101,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_74 = { 1, { 39,0 } };
tn_str * t_75 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_73), v7, ((tn_str *)&s_74) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_76 = tn_alloc(sizeof(V_93a359bc_274));
#else
tn_enum * t_76 = tn_alloc(sizeof(V_ea9277c9_274));
#endif
t_76->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_274 *)t_76)->f0 = t_75;
#else
((V_ea9277c9_274 *)t_76)->f0 = t_75;
#endif
tn_enum * t_77 = t_76;
tn_del_out(dr_66);
return t_77;
}
}
tn_release(m_65); tn_del_round(dr_66);
 tn_del_out(dr_66);
tn_map * t_78 = v1->f0;
*(int32_t *)tn_map_put(t_78, (int64_t)v4, 1) = v2;
tn_arr * t_79 = v1->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_79->len == t_79->cap, 0)) tn_grow(t_79, 8);
#else
if (__builtin_expect(t_79->len == t_79->cap, 0)) tn_grow(t_79, 4);
#endif
((tn_str * *)t_79->p)[t_79->len++] = v5;
tn_arr * t_80 = v1->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_80->len == t_80->cap, 0)) tn_grow(t_80, 8);
#else
if (__builtin_expect(t_80->len == t_80->cap, 0)) tn_grow(t_80, 4);
#endif
((S_json_tree_Tree * *)t_80->p)[t_80->len++] = v6;
tn_arr * t_81 = v1->f3;
tn_del_alive(t_81, 0, 15418261562);
if (__builtin_expect(t_81->len == t_81->cap, 0)) tn_grow(t_81, 4);
((int32_t *)t_81->p)[t_81->len++] = (-1);
}

}

#if __SIZEOF_POINTER__ == 8
tn_enum * t_82 = tn_alloc(sizeof(V_815c2e37));
#else
tn_enum * t_82 = tn_alloc(sizeof(V_ec2f509f));
#endif
t_82->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_815c2e37 *)t_82)->f0 = v1;
#else
((V_ec2f509f *)t_82)->f0 = v1;
#endif
return t_82;
}
static tn_enum * f__links_effect_graph(S_effect_graph__Way * v0, S_json_tree_Tree * v1) {
S_json_tree_Tree * v2;
tn_str * v3;
tn_str * v4;
int32_t v5;
int32_t v6;
tn_arr * v7;
tn_arr * v8;
int32_t v9;
int32_t v10;
tn_arr * t_1 = v1->f3;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v2 = ((S_json_tree_Tree * *)t_2->p)[it_2];
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 102,114,111,109,0 } };
uint8_t t_7 = f_is_text_json_tree(v2, ((tn_str *)&s_6));
uint8_t t_8 = (!t_7);
if (!t_8) {
static const struct { int32_t len; char d[3]; } s_9 = { 2, { 116,111,0 } };
uint8_t t_10 = f_is_text_json_tree(v2, ((tn_str *)&s_9));
t_8 = (!t_10);
}
uint8_t t_11 = t_8;
if (!t_11) {
tn_arr * t_12 = v2->f3;
int32_t t_13 = t_12->len;
t_11 = (t_13 != 2);
}
if (t_11) {
static const struct { int32_t len; char d[43]; } s_14 = { 42, { 118,102,120,32,103,114,97,112,104,58,32,108,105,110,107,32,114,101,113,117,105,114,101,115,32,123,102,114,111,109,44,116,111,125,32,115,116,114,105,110,103,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_15)->f0 = ((tn_str *)&s_14);
#else
((V_ea9277c9_13 *)t_15)->f0 = ((tn_str *)&s_14);
#endif
tn_enum * t_16 = t_15;
tn_del_out(dr_5);
return t_16;
}
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 102,114,111,109,0 } };
static const struct { int32_t len; char d[1]; } s_18 = { 0, { 0 } };
tn_str * t_19 = f_text_of_json_tree(v2, ((tn_str *)&s_17), ((tn_str *)&s_18));
v3 = t_19;
static const struct { int32_t len; char d[3]; } s_20 = { 2, { 116,111,0 } };
static const struct { int32_t len; char d[1]; } s_21 = { 0, { 0 } };
tn_str * t_22 = f_text_of_json_tree(v2, ((tn_str *)&s_20), ((tn_str *)&s_21));
v4 = t_22;
tn_map * t_23 = v0->f0;
uint8_t t_24 = tn_map_find(t_23, (int64_t)v3, 1) != 0;
uint8_t t_25 = (!t_24);
if (!t_25) {
tn_map * t_26 = v0->f0;
uint8_t t_27 = tn_map_find(t_26, (int64_t)v4, 1) != 0;
t_25 = (!t_27);
}
uint8_t t_28 = t_25;
if (!t_28) {
t_28 = ((uint8_t)tn_streq(v3, v4));
}
if (t_28) {
static const struct { int32_t len; char d[25]; } s_29 = { 24, { 118,102,120,32,103,114,97,112,104,58,32,105,110,118,97,108,105,100,32,108,105,110,107,32,0 } };
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 32,45,62,32,0 } };
tn_str * t_31 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_29), v3, ((tn_str *)&s_30), v4 }, 4);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_13 *)t_32)->f0 = t_31;
#endif
tn_enum * t_33 = t_32;
tn_del_out(dr_5);
return t_33;
}
tn_map * t_34 = v0->f0;
int32_t t_35 = *(int32_t *)tn_map_at(t_34, (int64_t)v3, 1, 15418261573);
v5 = t_35;
tn_map * t_36 = v0->f0;
int32_t t_37 = *(int32_t *)tn_map_at(t_36, (int64_t)v4, 1, 15418261574);
v6 = t_37;
tn_arr * t_38 = v0->f3;
int64_t t_39 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 15418261575, t_39, t_38->len);
int32_t t_40 = ((int32_t *)t_38->p)[t_39];
if ((t_40 >= 0)) {
static const struct { int32_t len; char d[50]; } s_41 = { 49, { 118,102,120,32,103,114,97,112,104,58,32,100,117,112,108,105,99,97,116,101,32,108,105,110,107,32,111,114,32,109,117,108,116,105,112,108,101,32,105,110,112,117,116,115,32,116,111,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_42 = { 1, { 39,0 } };
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v4, ((tn_str *)&s_42) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_44 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_44 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_44->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_44)->f0 = t_43;
#else
((V_ea9277c9_13 *)t_44)->f0 = t_43;
#endif
tn_enum * t_45 = t_44;
tn_del_out(dr_5);
return t_45;
}
tn_arr * t_46 = v0->f1;
int64_t t_47 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 15418261576, t_47, t_46->len);
tn_str * t_48 = ((tn_str * *)t_46->p)[t_47];
uint8_t t_49 = f__is_output_effect_graph(t_48);
uint8_t t_50 = t_49;
if (!t_50) {
tn_arr * t_51 = v0->f1;
int64_t t_52 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 15418261576, t_52, t_51->len);
tn_str * t_53 = ((tn_str * *)t_51->p)[t_52];
static const struct { int32_t len; char d[6]; } s_54 = { 5, { 83,112,97,119,110,0 } };
t_50 = ((uint8_t)tn_streq(t_53, ((tn_str *)&s_54)));
}
if (t_50) {
static const struct { int32_t len; char d[71]; } s_55 = { 70, { 118,102,120,32,103,114,97,112,104,58,32,111,117,116,112,117,116,32,99,97,110,110,111,116,32,104,97,118,101,32,111,117,116,103,111,105,110,103,32,108,105,110,107,115,59,32,83,112,97,119,110,32,99,97,110,110,111,116,32,104,97,118,101,32,105,110,112,117,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_56 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_56 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_56->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_56)->f0 = ((tn_str *)&s_55);
#else
((V_ea9277c9_13 *)t_56)->f0 = ((tn_str *)&s_55);
#endif
tn_enum * t_57 = t_56;
tn_del_out(dr_5);
return t_57;
}
tn_arr * t_58 = v0->f3;
int64_t t_59 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 15418261577, t_59, t_58->len);
((int32_t *)t_58->p)[t_59] = v5;
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
tn_map * t_60 = v0->f0;
tn_arr * t_61 = tn_map_keys(t_60, 10, 15418261579);
v7 = t_61;
tn_sort(v7, 10);
int32_t t_62 = v7->len;
tn_arr * t_63 = tn_del_arr_fill(t_62, &(int32_t){ (-1) }, 4, 5180, 15418261581);
v8 = t_63;
int32_t t_64 = v7->len;
int32_t t_65 = t_64;
int64_t l_66 = v7->len; void *d_66 = (void *)v7->p;
int64_t l_67 = v8->len; void *d_67 = (void *)v8->p;
char *m_68 = tn_mark();
int64_t dr_69 = tn_del_in();
{
for (v9 = 0; v9 < t_65; v9++) { tn_release(m_68); tn_del_round(dr_69);
tn_map * t_70 = v0->f0;
int64_t t_71 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_66, 0)) tn_panic(1, 15418261583, t_71, l_66);
tn_str * t_72 = ((tn_str * *)d_66)[t_71];
int32_t t_73 = *(int32_t *)tn_map_at(t_70, (int64_t)t_72, 1, 15418261583);
v10 = t_73;
char *m_74 = tn_mark();
int64_t dr_75 = tn_del_in();
for (;;) { tn_release(m_74); tn_del_round(dr_75);
if (!(v10 >= 0)) break;
int64_t t_76 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_67, 0)) tn_panic(1, 15418261585, t_76, l_67);
int32_t t_77 = ((int32_t *)d_67)[t_76];
if ((t_77 == v9)) {
static const struct { int32_t len; char d[29]; } s_78 = { 28, { 118,102,120,32,103,114,97,112,104,58,32,99,121,99,108,101,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
tn_map * t_79 = v0->f0;
tn_arr * t_80 = tn_map_keys(t_79, 10, 15418261585);
int64_t t_81 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 15418261585, t_81, t_80->len);
tn_str * t_82 = ((tn_str * *)t_80->p)[t_81];
static const struct { int32_t len; char d[2]; } s_83 = { 1, { 39,0 } };
tn_str * t_84 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_78), t_82, ((tn_str *)&s_83) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_85 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_85 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_85->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_85)->f0 = t_84;
#else
((V_ea9277c9_13 *)t_85)->f0 = t_84;
#endif
tn_enum * t_86 = t_85;
tn_del_out(dr_69);
return t_86;
}
int64_t t_87 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_67, 0)) tn_panic(1, 15418261586, t_87, l_67);
((int32_t *)d_67)[t_87] = v9;
tn_arr * t_88 = v0->f3;
int64_t t_89 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)t_88->len, 0)) tn_panic(1, 15418261587, t_89, t_88->len);
int32_t t_90 = ((int32_t *)t_88->p)[t_89];
v10 = t_90;
}
tn_release(m_74); tn_del_round(dr_75);
 tn_del_out(dr_75);
}
tn_release(m_68); tn_del_round(dr_69);
}
 tn_del_out(dr_69);
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__emitter_effect_graph(S_effect_graph__Way * v0, int32_t v1, S_json_tree_Tree * v2, S_json_tree_Tree * v3) {
tn_str * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
S_json_tree_Tree * v9;
int32_t v10;
S_json_tree_Tree * v11;
tn_str * v12;
S_json_tree_Tree * v13;
S_json_tree_Tree * v14;
tn_map * t_1 = v0->f0;
tn_arr * t_2 = tn_map_keys(t_1, 10, 15418261594);
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 15418261594, t_3, t_2->len);
tn_str * t_4 = ((tn_str * *)t_2->p)[t_3];
v4 = t_4;
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 5180, 15418261595);
v5 = t_5;
v6 = v1;
for (;;) {
if (!(v6 >= 0)) break;
tn_del_alive(v5, 0, 15418261598);
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
((int32_t *)v5->p)[v5->len++] = v6;
tn_arr * t_6 = v0->f3;
int64_t t_7 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 15418261599, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
v6 = t_8;
}


int32_t t_9 = v5->len;
v7 = t_9;
uint8_t t_10 = (v7 < 3);
if (!t_10) {
tn_arr * t_11 = v0->f1;
int64_t t_12 = ((int64_t)v7 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v5->len, 0)) tn_panic(1, 15418261602, t_12, v5->len);
int32_t t_13 = ((int32_t *)v5->p)[t_12];
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15418261602, t_14, t_11->len);
tn_str * t_15 = ((tn_str * *)t_11->p)[t_14];
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 83,112,97,119,110,0 } };
t_10 = ((uint8_t)!tn_streq(t_15, ((tn_str *)&s_16)));
}
uint8_t t_17 = t_10;
if (!t_17) {
tn_arr * t_18 = v0->f1;
int64_t t_19 = ((int64_t)v7 - (int64_t)2);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v5->len, 0)) tn_panic(1, 15418261602, t_19, v5->len);
int32_t t_20 = ((int32_t *)v5->p)[t_19];
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_18->len, 0)) tn_panic(1, 15418261602, t_21, t_18->len);
tn_str * t_22 = ((tn_str * *)t_18->p)[t_21];
static const struct { int32_t len; char d[11]; } s_23 = { 10, { 73,110,105,116,105,97,108,105,122,101,0 } };
t_17 = ((uint8_t)!tn_streq(t_22, ((tn_str *)&s_23)));
}
if (t_17) {
static const struct { int32_t len; char d[20]; } s_24 = { 19, { 118,102,120,32,103,114,97,112,104,58,32,111,117,116,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[53]; } s_25 = { 52, { 39,32,110,101,101,100,115,32,83,112,97,119,110,32,45,62,32,73,110,105,116,105,97,108,105,122,101,32,45,62,32,91,85,112,100,97,116,101,46,46,46,93,32,45,62,32,79,117,116,112,117,116,0 } };
tn_str * t_26 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_24), v4, ((tn_str *)&s_25) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_27->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_27)->f0 = t_26;
#else
((V_ea9277c9_50 *)t_27)->f0 = t_26;
#endif
return t_27;
}
int32_t t_28 = (v7 - 2);
int64_t l_29 = v5->len; void *d_29 = (void *)v5->p;
char *m_30 = tn_mark();
int64_t dr_31 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, t_28, l_29), 1), 1, 1.0)) {
for (v8 = 1; v8 < t_28; v8++) { tn_release(m_30); tn_del_round(dr_31);
tn_arr * t_32 = v0->f1;
int32_t t_33 = ((int32_t *)d_29)[(int64_t)v8];
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15418261604, t_34, t_32->len);
tn_str * t_35 = ((tn_str * *)t_32->p)[t_34];
static const struct { int32_t len; char d[7]; } s_36 = { 6, { 85,112,100,97,116,101,0 } };
if (((uint8_t)!tn_streq(t_35, ((tn_str *)&s_36)))) {
static const struct { int32_t len; char d[70]; } s_37 = { 69, { 118,102,120,32,103,114,97,112,104,58,32,111,110,108,121,32,85,112,100,97,116,101,32,110,111,100,101,115,32,109,97,121,32,97,112,112,101,97,114,32,98,101,116,119,101,101,110,32,73,110,105,116,105,97,108,105,122,101,32,97,110,100,32,79,117,116,112,117,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = ((tn_str *)&s_37);
#else
((V_ea9277c9_50 *)t_38)->f0 = ((tn_str *)&s_37);
#endif
tn_enum * t_39 = t_38;
tn_del_out(dr_31);
return t_39;
}
}
} else {
for (v8 = 1; v8 < t_28; v8++) { tn_release(m_30); tn_del_round(dr_31);
tn_arr * t_40 = v0->f1;
int64_t t_41 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_29, 0)) tn_panic(1, 15418261604, t_41, l_29);
int32_t t_42 = ((int32_t *)d_29)[t_41];
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_40->len, 0)) tn_panic(1, 15418261604, t_43, t_40->len);
tn_str * t_44 = ((tn_str * *)t_40->p)[t_43];
static const struct { int32_t len; char d[7]; } s_45 = { 6, { 85,112,100,97,116,101,0 } };
if (((uint8_t)!tn_streq(t_44, ((tn_str *)&s_45)))) {
static const struct { int32_t len; char d[70]; } s_46 = { 69, { 118,102,120,32,103,114,97,112,104,58,32,111,110,108,121,32,85,112,100,97,116,101,32,110,111,100,101,115,32,109,97,121,32,97,112,112,101,97,114,32,98,101,116,119,101,101,110,32,73,110,105,116,105,97,108,105,122,101,32,97,110,100,32,79,117,116,112,117,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_47 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_47 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_47->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_47)->f0 = ((tn_str *)&s_46);
#else
((V_ea9277c9_50 *)t_47)->f0 = ((tn_str *)&s_46);
#endif
tn_enum * t_48 = t_47;
tn_del_out(dr_31);
return t_48;
}
}
tn_release(m_30); tn_del_round(dr_31);
}
 tn_del_out(dr_31);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(0, 8, 15418261606);
tn_arr * t_50 = tn_arr_new(0, 8, 15418261606);
#else
tn_arr * t_49 = tn_arr_new(0, 4, 15418261606);
tn_arr * t_50 = tn_arr_new(0, 4, 15418261606);
#endif
S_json_tree_Tree * t_51 = f_object_json_tree(t_49, t_50);
v9 = t_51;
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_52), 0)) tn_panic(217, 15418261607, 0, 0);
int32_t t_53 = t_52;
{
for (v10 = 1; v10 < t_53; v10++) {
tn_arr * t_54 = v0->f2;
int64_t t_55 = ((int64_t)v7 - (int64_t)v10);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v5->len, 0)) tn_panic(1, 15418261608, t_55, v5->len);
int32_t t_56 = ((int32_t *)v5->p)[t_55];
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_54->len, 0)) tn_panic(1, 15418261608, t_57, t_54->len);
S_json_tree_Tree * t_58 = ((S_json_tree_Tree * *)t_54->p)[t_57];
v11 = t_58;
int32_t t_59 = v11->f0;
if ((t_59 != 0)) {
S_json_tree_Tree * t_60;
tn_enum * t_61 = f__with_parameters(v11, v2, v3, 0);
tn_enum * t_62 = t_61;
switch (t_62->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_d67427f5 *)t_62)->f0;
#else
v13 = ((V_929f09d7 *)t_62)->f0;
#endif
t_60 = v13;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_50 *)t_62)->f0;
tn_enum * t_63 = tn_alloc(sizeof(V_93a359bc_50));
#else
v12 = ((V_ea9277c9_50 *)t_62)->f0;
tn_enum * t_63 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_63->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_63)->f0 = v12;
#else
((V_ea9277c9_50 *)t_63)->f0 = v12;
#endif
return t_63;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
S_json_tree_Tree * t_64 = f_merged_json_tree(v9, t_60);
v9 = t_64;
}
}

}

tn_arr * t_65 = v0->f1;
int64_t t_66 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_65->len, 0)) tn_panic(1, 15418261611, t_66, t_65->len);
tn_str * t_67 = ((tn_str * *)t_65->p)[t_66];
static const struct { int32_t len; char d[13]; } s_68 = { 12, { 82,105,98,98,111,110,79,117,116,112,117,116,0 } };
if (((uint8_t)tn_streq(t_67, ((tn_str *)&s_68)))) {
static const struct { int32_t len; char d[6]; } s_69 = { 5, { 116,114,97,105,108,0 } };
S_json_tree_Tree * t_70 = f_part_json_tree(v9, ((tn_str *)&s_69));
v14 = t_70;
static const struct { int32_t len; char d[7]; } s_71 = { 6, { 104,105,100,100,101,110,0 } };
S_json_tree_Tree * t_72 = f_flag_json_tree(1);
S_json_tree_Tree * t_73 = f_with_json_tree(v9, ((tn_str *)&s_71), t_72);
static const struct { int32_t len; char d[6]; } s_74 = { 5, { 116,114,97,105,108,0 } };
S_json_tree_Tree * t_75;
int32_t t_76 = v14->f0;
uint8_t t_77 = (t_76 == 5);
switch (t_77) {
case INT64_C(1):
{
t_75 = v14;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_78 = tn_arr_new(0, 8, 15418261613);
tn_arr * t_79 = tn_arr_new(0, 8, 15418261613);
#else
tn_arr * t_78 = tn_arr_new(0, 4, 15418261613);
tn_arr * t_79 = tn_arr_new(0, 4, 15418261613);
#endif
S_json_tree_Tree * t_80 = f_object_json_tree(t_78, t_79);
t_75 = t_80;
break;
}
}
static const struct { int32_t len; char d[5]; } s_81 = { 4, { 109,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_82 = { 6, { 114,105,98,98,111,110,0 } };
S_json_tree_Tree * t_83 = f_text_json_tree(((tn_str *)&s_82));
S_json_tree_Tree * t_84 = f_with_json_tree(t_75, ((tn_str *)&s_81), t_83);
S_json_tree_Tree * t_85 = f_with_json_tree(t_73, ((tn_str *)&s_74), t_84);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_86 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_86 = tn_alloc(sizeof(V_929f09d7));
#endif
t_86->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_86)->f0 = t_85;
#else
((V_929f09d7 *)t_86)->f0 = t_85;
#endif
return t_86;
}
tn_arr * t_87 = v0->f1;
int64_t t_88 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 15418261615, t_88, t_87->len);
tn_str * t_89 = ((tn_str * *)t_87->p)[t_88];
static const struct { int32_t len; char d[11]; } s_90 = { 10, { 77,101,115,104,79,117,116,112,117,116,0 } };
uint8_t t_91 = ((uint8_t)tn_streq(t_89, ((tn_str *)&s_90)));
if (t_91) {
static const struct { int32_t len; char d[7]; } s_92 = { 6, { 109,101,115,104,101,115,0 } };
uint8_t t_93 = f_has_name_json_tree(v9, ((tn_str *)&s_92));
t_91 = (!t_93);
}
if (t_91) {
static const struct { int32_t len; char d[24]; } s_94 = { 23, { 118,102,120,32,103,114,97,112,104,58,32,77,101,115,104,79,117,116,112,117,116,32,39,0 } };
static const struct { int32_t len; char d[24]; } s_95 = { 23, { 39,32,110,101,101,100,115,32,109,101,115,104,101,115,32,112,114,111,112,101,114,116,121,0 } };
tn_str * t_96 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_94), v4, ((tn_str *)&s_95) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_97 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_97 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_97->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_97)->f0 = t_96;
#else
((V_ea9277c9_50 *)t_97)->f0 = t_96;
#endif
return t_97;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_98 = tn_alloc(sizeof(V_929f09d7));
#endif
t_98->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_98)->f0 = v9;
#else
((V_929f09d7 *)t_98)->f0 = v9;
#endif
return t_98;
}
static tn_enum * f__first_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
tn_str * v2;
S_json_tree_Tree * v3;
tn_str * v4;
S_json_tree_Tree * v5;
S_json_tree_Tree * v6;
S_json_tree_Tree * v7;
tn_str * v8;
S_effect_graph__Way * v9;
S_effect_graph__Way * v10;
tn_str * v11;
tn_arr * v12;
tn_arr * v13;
S_json_tree_Tree * v14;
tn_str * v15;
S_json_tree_Tree * v16;
S_json_tree_Tree * v17;
tn_str * v18;
S_json_tree_Tree * v19;
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 118,101,114,115,105,111,110,0 } };
S_json_tree_Tree * t_2 = f_part_json_tree(v0, ((tn_str *)&s_1));
int32_t t_3 = t_2->f0;
uint8_t t_4 = (t_3 != 2);
if (!t_4) {
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 118,101,114,115,105,111,110,0 } };
int32_t t_6 = f_whole_of(v0, ((tn_str *)&s_5), 0);
t_4 = (t_6 != 1);
}
if (t_4) {
static const struct { int32_t len; char d[43]; } s_7 = { 42, { 118,102,120,32,103,114,97,112,104,58,32,101,120,112,101,99,116,101,100,32,118,101,114,115,105,111,110,32,49,32,103,114,97,112,104,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_8)->f0 = ((tn_str *)&s_7);
#else
((V_ea9277c9_50 *)t_8)->f0 = ((tn_str *)&s_7);
#endif
return t_8;
}
tn_arr * t_9 = v0->f2;
tn_arr * t_10 = t_9;
int32_t t_11 = t_10->len;
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
for (int64_t it_10 = 0; it_10 < t_11; it_10++) { tn_release(m_12); tn_del_round(dr_13);
v2 = ((tn_str * *)t_10->p)[it_10];
static const struct { int32_t len; char d[8]; } s_14 = { 7, { 118,101,114,115,105,111,110,0 } };
static const struct { int32_t len; char d[11]; } s_15 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 110,111,100,101,115,0 } };
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 108,105,110,107,115,0 } };
static const struct { int32_t len; char d[8]; } s_18 = { 7, { 111,117,116,112,117,116,115,0 } };
static const struct { int32_t len; char d[12]; } s_19 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(6, 8, 15418261622);
#else
tn_arr * t_20 = tn_arr_new(6, 4, 15418261622);
#endif
((tn_str * *)t_20->p)[0] = ((tn_str *)&s_14);
((tn_str * *)t_20->p)[1] = ((tn_str *)&s_15);
((tn_str * *)t_20->p)[2] = ((tn_str *)&s_16);
((tn_str * *)t_20->p)[3] = ((tn_str *)&s_17);
((tn_str * *)t_20->p)[4] = ((tn_str *)&s_18);
((tn_str * *)t_20->p)[5] = ((tn_str *)&s_19);
uint8_t t_21 = tn_index_str(t_20, (int64_t)v2) >= 0;
if ((!t_21)) {
static const struct { int32_t len; char d[35]; } s_22 = { 34, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,114,111,111,116,32,112,114,111,112,101,114,116,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 39,0 } };
tn_str * t_24 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), v2, ((tn_str *)&s_23) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_25 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_25 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_25->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_25)->f0 = t_24;
#else
((V_ea9277c9_50 *)t_25)->f0 = t_24;
#endif
tn_enum * t_26 = t_25;
tn_del_out(dr_13);
return t_26;
}
}
tn_release(m_12); tn_del_round(dr_13);
 tn_del_out(dr_13);
static const struct { int32_t len; char d[11]; } s_27 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_json_tree_Tree * t_28 = f_part_json_tree(v0, ((tn_str *)&s_27));
v3 = t_28;
int32_t t_29 = v3->f0;
uint8_t t_30 = (t_29 != 0);
if (t_30) {
int32_t t_31 = v3->f0;
t_30 = (t_31 != 5);
}
if (t_30) {
static const struct { int32_t len; char d[40]; } s_32 = { 39, { 118,102,120,32,103,114,97,112,104,58,32,112,97,114,97,109,101,116,101,114,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_33 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_33->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_33)->f0 = ((tn_str *)&s_32);
#else
((V_ea9277c9_50 *)t_33)->f0 = ((tn_str *)&s_32);
#endif
return t_33;
}
int32_t t_34 = v1->f0;
if ((t_34 != 5)) {
static const struct { int32_t len; char d[39]; } s_35 = { 38, { 118,102,120,32,103,114,97,112,104,58,32,111,118,101,114,114,105,100,101,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_36 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_36 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_36->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_36)->f0 = ((tn_str *)&s_35);
#else
((V_ea9277c9_50 *)t_36)->f0 = ((tn_str *)&s_35);
#endif
return t_36;
}
tn_arr * t_37 = v1->f2;
tn_arr * t_38 = t_37;
int32_t t_39 = t_38->len;
char *m_40 = tn_mark();
int64_t dr_41 = tn_del_in();
for (int64_t it_38 = 0; it_38 < t_39; it_38++) { tn_release(m_40); tn_del_round(dr_41);
v4 = ((tn_str * *)t_38->p)[it_38];
uint8_t t_42 = f_has_name_json_tree(v3, v4);
if ((!t_42)) {
static const struct { int32_t len; char d[30]; } s_43 = { 29, { 118,102,120,32,103,114,97,112,104,58,32,117,110,107,110,111,119,110,32,111,118,101,114,114,105,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_44 = { 1, { 39,0 } };
tn_str * t_45 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_43), v4, ((tn_str *)&s_44) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_46)->f0 = t_45;
#else
((V_ea9277c9_50 *)t_46)->f0 = t_45;
#endif
tn_enum * t_47 = t_46;
tn_del_out(dr_41);
return t_47;
}
}
tn_release(m_40); tn_del_round(dr_41);
 tn_del_out(dr_41);
static const struct { int32_t len; char d[6]; } s_48 = { 5, { 110,111,100,101,115,0 } };
S_json_tree_Tree * t_49 = f_part_json_tree(v0, ((tn_str *)&s_48));
v5 = t_49;
static const struct { int32_t len; char d[6]; } s_50 = { 5, { 108,105,110,107,115,0 } };
S_json_tree_Tree * t_51 = f_part_json_tree(v0, ((tn_str *)&s_50));
v6 = t_51;
static const struct { int32_t len; char d[8]; } s_52 = { 7, { 111,117,116,112,117,116,115,0 } };
S_json_tree_Tree * t_53 = f_part_json_tree(v0, ((tn_str *)&s_52));
v7 = t_53;
int32_t t_54 = v5->f0;
uint8_t t_55 = (t_54 != 4);
if (!t_55) {
tn_arr * t_56 = v5->f3;
int32_t t_57 = t_56->len;
t_55 = (t_57 == 0);
}
uint8_t t_58 = t_55;
if (!t_58) {
tn_arr * t_59 = v5->f3;
int32_t t_60 = t_59->len;
t_58 = (t_60 > 256);
}
if (t_58) {
static const struct { int32_t len; char d[45]; } s_61 = { 44, { 118,102,120,32,103,114,97,112,104,58,32,110,111,100,101,115,32,109,117,115,116,32,99,111,110,116,97,105,110,32,49,46,46,50,53,54,32,101,110,116,114,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_62->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_62)->f0 = ((tn_str *)&s_61);
#else
((V_ea9277c9_50 *)t_62)->f0 = ((tn_str *)&s_61);
#endif
return t_62;
}
int32_t t_63 = v6->f0;
uint8_t t_64 = (t_63 != 4);
if (!t_64) {
tn_arr * t_65 = v6->f3;
int32_t t_66 = t_65->len;
t_64 = (t_66 > 512);
}
if (t_64) {
static const struct { int32_t len; char d[55]; } s_67 = { 54, { 118,102,120,32,103,114,97,112,104,58,32,108,105,110,107,115,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,32,111,102,32,117,112,32,116,111,32,53,49,50,32,101,110,116,114,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_68->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_68)->f0 = ((tn_str *)&s_67);
#else
((V_ea9277c9_50 *)t_68)->f0 = ((tn_str *)&s_67);
#endif
return t_68;
}
int32_t t_69 = v7->f0;
uint8_t t_70 = (t_69 != 4);
if (!t_70) {
tn_arr * t_71 = v7->f3;
int32_t t_72 = t_71->len;
t_70 = (t_72 == 0);
}
uint8_t t_73 = t_70;
if (!t_73) {
tn_arr * t_74 = v7->f3;
int32_t t_75 = t_74->len;
t_73 = (t_75 > 16);
}
if (t_73) {
static const struct { int32_t len; char d[47]; } s_76 = { 46, { 118,102,120,32,103,114,97,112,104,58,32,111,117,116,112,117,116,115,32,109,117,115,116,32,99,111,110,116,97,105,110,32,49,46,46,49,54,32,110,111,100,101,32,73,68,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_77 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_77 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_77->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_77)->f0 = ((tn_str *)&s_76);
#else
((V_ea9277c9_50 *)t_77)->f0 = ((tn_str *)&s_76);
#endif
return t_77;
}
S_effect_graph__Way * t_78;
tn_enum * t_79 = f__nodes_effect_graph(v5);
tn_enum * t_80 = t_79;
switch (t_80->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_815c2e37 *)t_80)->f0;
#else
v9 = ((V_ec2f509f *)t_80)->f0;
#endif
t_78 = v9;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_274 *)t_80)->f0;
tn_enum * t_81 = tn_alloc(sizeof(V_93a359bc_50));
#else
v8 = ((V_ea9277c9_274 *)t_80)->f0;
tn_enum * t_81 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_81->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_81)->f0 = v8;
#else
((V_ea9277c9_50 *)t_81)->f0 = v8;
#endif
return t_81;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v10 = t_78;
tn_enum * t_82 = f__links_effect_graph(v10, v6);
tn_enum * t_83 = t_82;
switch (t_83->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_13 *)t_83)->f0;
tn_enum * t_84 = tn_alloc(sizeof(V_93a359bc_50));
#else
v11 = ((V_ea9277c9_13 *)t_83)->f0;
tn_enum * t_84 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_84->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_84)->f0 = v11;
#else
((V_ea9277c9_50 *)t_84)->f0 = v11;
#endif
return t_84;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_85 = tn_arr_new(0, 8, 15418261638);
#else
tn_arr * t_85 = tn_arr_new(0, 4, 15418261638);
#endif
v12 = t_85;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_86 = tn_arr_new(0, 8, 15418261639);
#else
tn_arr * t_86 = tn_arr_new(0, 4, 15418261639);
#endif
v13 = t_86;
tn_arr * t_87 = v7->f3;
tn_arr * t_88 = t_87;
for (int64_t it_88 = 0; it_88 < t_88->len; it_88++) {
v14 = ((S_json_tree_Tree * *)t_88->p)[it_88];
int32_t t_89 = v14->f0;
uint8_t t_90 = (t_89 != 3);
if (!t_90) {
tn_map * t_91 = v10->f0;
tn_str * t_92 = v14->f1;
uint8_t t_93 = tn_map_find(t_91, (int64_t)t_92, 1) != 0;
t_90 = (!t_93);
}
if (t_90) {
static const struct { int32_t len; char d[52]; } s_94 = { 51, { 118,102,120,32,103,114,97,112,104,58,32,111,117,116,112,117,116,115,32,109,117,115,116,32,114,101,102,101,114,101,110,99,101,32,101,120,105,115,116,105,110,103,32,110,111,100,101,32,73,68,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_95 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_95 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_95->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_95)->f0 = ((tn_str *)&s_94);
#else
((V_ea9277c9_50 *)t_95)->f0 = ((tn_str *)&s_94);
#endif
return t_95;
}
tn_str * t_96 = v14->f1;
uint8_t t_97 = tn_index_str(v13, (int64_t)t_96) >= 0;
uint8_t t_98 = t_97;
if (!t_98) {
tn_arr * t_99 = v10->f1;
tn_map * t_100 = v10->f0;
tn_str * t_101 = v14->f1;
int32_t t_102 = *(int32_t *)tn_map_at(t_100, (int64_t)t_101, 1, 15418261642);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)t_99->len, 0)) tn_panic(1, 15418261642, t_103, t_99->len);
tn_str * t_104 = ((tn_str * *)t_99->p)[t_103];
uint8_t t_105 = f__is_output_effect_graph(t_104);
t_98 = (!t_105);
}
if (t_98) {
static const struct { int32_t len; char d[42]; } s_106 = { 41, { 118,102,120,32,103,114,97,112,104,58,32,100,117,112,108,105,99,97,116,101,32,111,114,32,110,111,110,45,111,117,116,112,117,116,32,110,111,100,101,32,39,0 } };
tn_str * t_107 = v14->f1;
static const struct { int32_t len; char d[2]; } s_108 = { 1, { 39,0 } };
tn_str * t_109 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_106), t_107, ((tn_str *)&s_108) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_110 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_110 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_110->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_110)->f0 = t_109;
#else
((V_ea9277c9_50 *)t_110)->f0 = t_109;
#endif
return t_110;
}
tn_str * t_111 = v14->f1;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 8);
#else
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 4);
#endif
((tn_str * *)v13->p)[v13->len++] = t_111;
S_json_tree_Tree * t_112;
tn_map * t_113 = v10->f0;
tn_str * t_114 = v14->f1;
int32_t t_115 = *(int32_t *)tn_map_at(t_113, (int64_t)t_114, 1, 15418261644);
tn_enum * t_116 = f__emitter_effect_graph(v10, t_115, v3, v1);
tn_enum * t_117 = t_116;
switch (t_117->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v16 = ((V_d67427f5 *)t_117)->f0;
#else
v16 = ((V_929f09d7 *)t_117)->f0;
#endif
t_112 = v16;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_50 *)t_117)->f0;
tn_enum * t_118 = tn_alloc(sizeof(V_93a359bc_50));
#else
v15 = ((V_ea9277c9_50 *)t_117)->f0;
tn_enum * t_118 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_118->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_118)->f0 = v15;
#else
((V_ea9277c9_50 *)t_118)->f0 = v15;
#endif
return t_118;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 8);
#else
if (__builtin_expect(v12->len == v12->cap, 0)) tn_grow(v12, 4);
#endif
((S_json_tree_Tree * *)v12->p)[v12->len++] = t_112;
}


static const struct { int32_t len; char d[9]; } s_119 = { 8, { 101,109,105,116,116,101,114,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_120 = tn_arr_new(1, 8, 15418261646);
#else
tn_arr * t_120 = tn_arr_new(1, 4, 15418261646);
#endif
((tn_str * *)t_120->p)[0] = ((tn_str *)&s_119);
S_json_tree_Tree * t_121 = f_list_json_tree(v12);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_122 = tn_arr_new(1, 8, 15418261646);
#else
tn_arr * t_122 = tn_arr_new(1, 4, 15418261646);
#endif
((S_json_tree_Tree * *)t_122->p)[0] = t_121;
S_json_tree_Tree * t_123 = f_object_json_tree(t_120, t_122);
v17 = t_123;
static const struct { int32_t len; char d[12]; } s_124 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
uint8_t t_125 = f_has_name_json_tree(v0, ((tn_str *)&s_124));
if ((!t_125)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_126 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_126 = tn_alloc(sizeof(V_929f09d7));
#endif
t_126->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_126)->f0 = v17;
#else
((V_929f09d7 *)t_126)->f0 = v17;
#endif
return t_126;
}
static const struct { int32_t len; char d[12]; } s_127 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
S_json_tree_Tree * t_128;
static const struct { int32_t len; char d[12]; } s_129 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
S_json_tree_Tree * t_130 = f_part_json_tree(v0, ((tn_str *)&s_129));
tn_enum * t_131 = f__with_parameters(t_130, v3, v1, 0);
tn_enum * t_132 = t_131;
switch (t_132->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v19 = ((V_d67427f5 *)t_132)->f0;
#else
v19 = ((V_929f09d7 *)t_132)->f0;
#endif
t_128 = v19;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v18 = ((V_93a359bc_50 *)t_132)->f0;
tn_enum * t_133 = tn_alloc(sizeof(V_93a359bc_50));
#else
v18 = ((V_ea9277c9_50 *)t_132)->f0;
tn_enum * t_133 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_133->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_133)->f0 = v18;
#else
((V_ea9277c9_50 *)t_133)->f0 = v18;
#endif
return t_133;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
S_json_tree_Tree * t_134 = f_with_json_tree(v17, ((tn_str *)&s_127), t_128);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_135 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_135 = tn_alloc(sizeof(V_929f09d7));
#endif
t_135->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_135)->f0 = t_134;
#else
((V_929f09d7 *)t_135)->f0 = t_134;
#endif
return t_135;
}
static tn_str * f__module_effect_graph(tn_str * v0) {
tn_str * t_1;
tn_str * t_2 = v0;
static const struct { int32_t len; char d[22]; } s_3 = { 21, { 80,97,114,116,105,99,108,101,80,114,111,103,114,97,109,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[12]; } s_4 = { 11, { 78,111,105,115,101,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[16]; } s_5 = { 15, { 67,111,108,108,105,115,105,111,110,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[12]; } s_6 = { 11, { 84,114,97,105,108,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[12]; } s_7 = { 11, { 76,105,103,104,116,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[12]; } s_8 = { 11, { 70,111,114,99,101,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[15]; } s_9 = { 14, { 86,101,108,111,99,105,116,121,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[17]; } s_10 = { 16, { 83,117,98,69,109,105,116,116,101,114,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[14]; } s_11 = { 13, { 84,114,105,103,103,101,114,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[22]; } s_12 = { 21, { 73,110,104,101,114,105,116,86,101,108,111,99,105,116,121,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[17]; } s_13 = { 16, { 83,112,101,101,100,76,105,109,105,116,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[19]; } s_14 = { 18, { 67,111,108,111,114,66,121,83,112,101,101,100,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[18]; } s_15 = { 17, { 83,105,122,101,66,121,83,112,101,101,100,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[18]; } s_16 = { 17, { 83,112,105,110,66,121,83,112,101,101,100,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[18]; } s_17 = { 17, { 76,105,102,101,66,121,83,112,101,101,100,77,111,100,117,108,101,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
static const struct { int32_t len; char d[16]; } s_18 = { 15, { 112,97,114,116,105,99,108,101,80,114,111,103,114,97,109,0 } };
t_1 = ((tn_str *)&s_18);
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
static const struct { int32_t len; char d[6]; } s_19 = { 5, { 110,111,105,115,101,0 } };
t_1 = ((tn_str *)&s_19);
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
static const struct { int32_t len; char d[10]; } s_20 = { 9, { 99,111,108,108,105,115,105,111,110,0 } };
t_1 = ((tn_str *)&s_20);
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 116,114,97,105,108,0 } };
t_1 = ((tn_str *)&s_21);
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 108,105,103,104,116,0 } };
t_1 = ((tn_str *)&s_22);
} else
if (tn_streq(t_2, ((tn_str *)&s_8))) {
static const struct { int32_t len; char d[6]; } s_23 = { 5, { 102,111,114,99,101,0 } };
t_1 = ((tn_str *)&s_23);
} else
if (tn_streq(t_2, ((tn_str *)&s_9))) {
static const struct { int32_t len; char d[17]; } s_24 = { 16, { 118,101,108,111,99,105,116,121,79,118,101,114,76,105,102,101,0 } };
t_1 = ((tn_str *)&s_24);
} else
if (tn_streq(t_2, ((tn_str *)&s_10))) {
static const struct { int32_t len; char d[12]; } s_25 = { 11, { 115,117,98,69,109,105,116,116,101,114,115,0 } };
t_1 = ((tn_str *)&s_25);
} else
if (tn_streq(t_2, ((tn_str *)&s_11))) {
static const struct { int32_t len; char d[8]; } s_26 = { 7, { 116,114,105,103,103,101,114,0 } };
t_1 = ((tn_str *)&s_26);
} else
if (tn_streq(t_2, ((tn_str *)&s_12))) {
static const struct { int32_t len; char d[16]; } s_27 = { 15, { 105,110,104,101,114,105,116,86,101,108,111,99,105,116,121,0 } };
t_1 = ((tn_str *)&s_27);
} else
if (tn_streq(t_2, ((tn_str *)&s_13))) {
static const struct { int32_t len; char d[15]; } s_28 = { 14, { 115,112,101,101,100,76,105,109,105,116,65,120,101,115,0 } };
t_1 = ((tn_str *)&s_28);
} else
if (tn_streq(t_2, ((tn_str *)&s_14))) {
static const struct { int32_t len; char d[13]; } s_29 = { 12, { 99,111,108,111,114,66,121,83,112,101,101,100,0 } };
t_1 = ((tn_str *)&s_29);
} else
if (tn_streq(t_2, ((tn_str *)&s_15))) {
static const struct { int32_t len; char d[12]; } s_30 = { 11, { 115,105,122,101,66,121,83,112,101,101,100,0 } };
t_1 = ((tn_str *)&s_30);
} else
if (tn_streq(t_2, ((tn_str *)&s_16))) {
static const struct { int32_t len; char d[12]; } s_31 = { 11, { 115,112,105,110,66,121,83,112,101,101,100,0 } };
t_1 = ((tn_str *)&s_31);
} else
if (tn_streq(t_2, ((tn_str *)&s_17))) {
static const struct { int32_t len; char d[12]; } s_32 = { 11, { 108,105,102,101,66,121,83,112,101,101,100,0 } };
t_1 = ((tn_str *)&s_32);
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_33 = { 0, { 0 } };
t_1 = ((tn_str *)&s_33);
} else
__builtin_unreachable();
return t_1;
}
static inline uint8_t f__is_stage(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
uint8_t t_2 = f__on_way(v0);
uint8_t t_3 = t_2;
if (!t_3) {
tn_str * t_4 = f__module_effect_graph(v0);
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
t_3 = ((uint8_t)!tn_streq(t_4, ((tn_str *)&s_5)));
}
uint8_t t_6 = t_3;
if (!t_6) {
static const struct { int32_t len; char d[12]; } s_7 = { 11, { 83,104,97,112,101,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[15]; } s_8 = { 14, { 70,108,105,112,98,111,111,107,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[15]; } s_9 = { 14, { 77,97,116,101,114,105,97,108,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[11]; } s_10 = { 10, { 83,111,114,116,77,111,100,117,108,101,0 } };
static const struct { int32_t len; char d[13]; } s_11 = { 12, { 67,117,115,116,111,109,77,111,100,117,108,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_12 = tn_arr_new(5, 8, 15418261675);
#else
tn_arr * t_12 = tn_arr_new(5, 4, 15418261675);
#endif
((tn_str * *)t_12->p)[0] = ((tn_str *)&s_7);
((tn_str * *)t_12->p)[1] = ((tn_str *)&s_8);
((tn_str * *)t_12->p)[2] = ((tn_str *)&s_9);
((tn_str * *)t_12->p)[3] = ((tn_str *)&s_10);
((tn_str * *)t_12->p)[4] = ((tn_str *)&s_11);
uint8_t t_13 = tn_index_str(t_12, (int64_t)v0) >= 0;
t_6 = t_13;
}
uint8_t t_14 = t_6;
tn_release(mark); tn_del_out(dr_1); return t_14;
}
static tn_enum * f_placed_effect_graph(S_json_tree_Tree * v0, tn_str * v1, S_json_tree_Tree * v2) {
tn_arr * v3;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 5);
if (!t_2) {
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
t_2 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1->len;
t_4 = (t_5 > 128);
}
if (t_4) {
return ((tn_enum *)&tags[1]);
}
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 46,0 } };
tn_arr * t_7 = tn_split(v1, ((tn_str *)&s_6), 15418261681);
v3 = t_7;
tn_enum * t_8;
int32_t t_9 = v3->len;
uint8_t t_10 = (t_9 <= 8);
switch (t_10) {
case INT64_C(1):
{
tn_enum * t_11 = f__placed_effect_graph(v0, v3, 0, v2);
t_8 = t_11;
break;
}
default: {
t_8 = ((tn_enum *)&tags[1]);
break;
}
}
return t_8;
}
static __attribute__((always_inline)) inline tn_enum * f__placed_effect_graph__2(S_json_tree_Tree * v0, tn_arr * v1, int32_t v2, S_json_tree_Tree * v3) {
tn_str * v4;
S_json_tree_Tree * v5;
tn_arr * v6;
S_json_tree_Tree * v7;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 15418261686, t_1, v1->len);
tn_str * t_2 = ((tn_str * *)v1->p)[t_1];
v4 = t_2;
uint8_t t_3 = f_is_name_graph_inputs(v4);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v0->f0;
if ((t_4 == 5)) {
S_json_tree_Tree * t_5;
int32_t t_6 = v1->len;
uint8_t t_7 = (v2 == (t_6 - 1));
switch (t_7) {
case INT64_C(1):
{
t_5 = v3;
break;
}
default: {
S_json_tree_Tree * t_8;
S_json_tree_Tree * t_9;
uint8_t t_10 = f_has_name_json_tree(v0, v4);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
S_json_tree_Tree * t_12 = f_part_json_tree(v0, v4);
t_9 = t_12;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(0, 8, 15418261689);
tn_arr * t_14 = tn_arr_new(0, 8, 15418261689);
#else
tn_arr * t_13 = tn_arr_new(0, 4, 15418261689);
tn_arr * t_14 = tn_arr_new(0, 4, 15418261689);
#endif
S_json_tree_Tree * t_15 = f_object_json_tree(t_13, t_14);
t_9 = t_15;
break;
}
}
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_16), 0)) tn_panic(217, 15418261689, 0, 0);
tn_enum * t_17 = f__placed_effect_graph(t_9, v1, t_16, v3);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_d67427f5_2 *)t_18)->f0;
#else
v5 = ((V_929f09d7_2 *)t_18)->f0;
#endif
t_8 = v5;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_5 = t_8;
break;
}
}
S_json_tree_Tree * t_19 = f_with_json_tree(v0, v4, t_5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_20->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_20)->f0 = t_19;
#else
((V_929f09d7_2 *)t_20)->f0 = t_19;
#endif
return t_20;
}
int32_t t_21 = v0->f0;
uint8_t t_22 = (t_21 != 4);
if (!t_22) {
uint8_t t_23 = tn_is_int(v4, 0);
t_22 = (!t_23);
}
uint8_t t_24 = t_22;
if (!t_24) {
int32_t t_25 = tn_parse_int(v4, 0, 15418261691);
t_24 = (t_25 < 0);
}
uint8_t t_26 = t_24;
if (!t_26) {
int32_t t_27 = tn_parse_int(v4, 0, 15418261691);
tn_arr * t_28 = v0->f3;
int32_t t_29 = t_28->len;
t_26 = (t_27 >= t_29);
}
if (t_26) {
return ((tn_enum *)&tags[1]);
}
tn_arr * t_30 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_copy(t_30, 8, 15418261692);
#else
tn_arr * t_31 = tn_arr_copy(t_30, 4, 15418261692);
#endif
v6 = t_31;
int32_t t_32 = tn_parse_int(v4, 0, 15418261693);
int64_t t_33 = (int64_t)t_32;
S_json_tree_Tree * t_34;
int32_t t_35 = v1->len;
uint8_t t_36 = (v2 == (t_35 - 1));
switch (t_36) {
case INT64_C(1):
{
t_34 = v3;
break;
}
default: {
S_json_tree_Tree * t_37;
int32_t t_38 = tn_parse_int(v4, 0, 15418261693);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 15418261693, t_39, v6->len);
S_json_tree_Tree * t_40 = ((S_json_tree_Tree * *)v6->p)[t_39];
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_41), 0)) tn_panic(217, 15418261693, 0, 0);
tn_enum * t_42 = f__placed_effect_graph(t_40, v1, t_41, v3);
tn_enum * t_43 = t_42;
switch (t_43->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5_2 *)t_43)->f0;
#else
v7 = ((V_929f09d7_2 *)t_43)->f0;
#endif
t_37 = v7;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_34 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v6->len, 0)) tn_panic(1, 15418261693, t_33, v6->len);
((S_json_tree_Tree * *)v6->p)[t_33] = t_34;
S_json_tree_Tree * t_44 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_45 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_45 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_45->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_45)->f0 = t_44;
#else
((V_929f09d7_2 *)t_45)->f0 = t_44;
#endif
return t_45;
}
static __attribute__((always_inline)) inline tn_enum * f__placed_effect_graph__1(S_json_tree_Tree * v0, tn_arr * v1, int32_t v2, S_json_tree_Tree * v3) {
tn_str * v4;
S_json_tree_Tree * v5;
tn_arr * v6;
S_json_tree_Tree * v7;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 15418261686, t_1, v1->len);
tn_str * t_2 = ((tn_str * *)v1->p)[t_1];
v4 = t_2;
uint8_t t_3 = f_is_name_graph_inputs(v4);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v0->f0;
if ((t_4 == 5)) {
S_json_tree_Tree * t_5;
int32_t t_6 = v1->len;
uint8_t t_7 = (v2 == (t_6 - 1));
switch (t_7) {
case INT64_C(1):
{
t_5 = v3;
break;
}
default: {
S_json_tree_Tree * t_8;
S_json_tree_Tree * t_9;
uint8_t t_10 = f_has_name_json_tree(v0, v4);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
S_json_tree_Tree * t_12 = f_part_json_tree(v0, v4);
t_9 = t_12;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(0, 8, 15418261689);
tn_arr * t_14 = tn_arr_new(0, 8, 15418261689);
#else
tn_arr * t_13 = tn_arr_new(0, 4, 15418261689);
tn_arr * t_14 = tn_arr_new(0, 4, 15418261689);
#endif
S_json_tree_Tree * t_15 = f_object_json_tree(t_13, t_14);
t_9 = t_15;
break;
}
}
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_16), 0)) tn_panic(217, 15418261689, 0, 0);
tn_enum * t_17 = f__placed_effect_graph__2(t_9, v1, t_16, v3);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_d67427f5_2 *)t_18)->f0;
#else
v5 = ((V_929f09d7_2 *)t_18)->f0;
#endif
t_8 = v5;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_5 = t_8;
break;
}
}
S_json_tree_Tree * t_19 = f_with_json_tree(v0, v4, t_5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_20->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_20)->f0 = t_19;
#else
((V_929f09d7_2 *)t_20)->f0 = t_19;
#endif
return t_20;
}
int32_t t_21 = v0->f0;
uint8_t t_22 = (t_21 != 4);
if (!t_22) {
uint8_t t_23 = tn_is_int(v4, 0);
t_22 = (!t_23);
}
uint8_t t_24 = t_22;
if (!t_24) {
int32_t t_25 = tn_parse_int(v4, 0, 15418261691);
t_24 = (t_25 < 0);
}
uint8_t t_26 = t_24;
if (!t_26) {
int32_t t_27 = tn_parse_int(v4, 0, 15418261691);
tn_arr * t_28 = v0->f3;
int32_t t_29 = t_28->len;
t_26 = (t_27 >= t_29);
}
if (t_26) {
return ((tn_enum *)&tags[1]);
}
tn_arr * t_30 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_copy(t_30, 8, 15418261692);
#else
tn_arr * t_31 = tn_arr_copy(t_30, 4, 15418261692);
#endif
v6 = t_31;
int32_t t_32 = tn_parse_int(v4, 0, 15418261693);
int64_t t_33 = (int64_t)t_32;
S_json_tree_Tree * t_34;
int32_t t_35 = v1->len;
uint8_t t_36 = (v2 == (t_35 - 1));
switch (t_36) {
case INT64_C(1):
{
t_34 = v3;
break;
}
default: {
S_json_tree_Tree * t_37;
int32_t t_38 = tn_parse_int(v4, 0, 15418261693);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 15418261693, t_39, v6->len);
S_json_tree_Tree * t_40 = ((S_json_tree_Tree * *)v6->p)[t_39];
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_41), 0)) tn_panic(217, 15418261693, 0, 0);
tn_enum * t_42 = f__placed_effect_graph__2(t_40, v1, t_41, v3);
tn_enum * t_43 = t_42;
switch (t_43->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5_2 *)t_43)->f0;
#else
v7 = ((V_929f09d7_2 *)t_43)->f0;
#endif
t_37 = v7;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_34 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v6->len, 0)) tn_panic(1, 15418261693, t_33, v6->len);
((S_json_tree_Tree * *)v6->p)[t_33] = t_34;
S_json_tree_Tree * t_44 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_45 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_45 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_45->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_45)->f0 = t_44;
#else
((V_929f09d7_2 *)t_45)->f0 = t_44;
#endif
return t_45;
}
static tn_enum * f__placed_effect_graph(S_json_tree_Tree * v0, tn_arr * v1, int32_t v2, S_json_tree_Tree * v3) {
tn_str * v4;
S_json_tree_Tree * v5;
tn_arr * v6;
S_json_tree_Tree * v7;
int64_t t_1 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 15418261686, t_1, v1->len);
tn_str * t_2 = ((tn_str * *)v1->p)[t_1];
v4 = t_2;
uint8_t t_3 = f_is_name_graph_inputs(v4);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v0->f0;
if ((t_4 == 5)) {
S_json_tree_Tree * t_5;
int32_t t_6 = v1->len;
uint8_t t_7 = (v2 == (t_6 - 1));
switch (t_7) {
case INT64_C(1):
{
t_5 = v3;
break;
}
default: {
S_json_tree_Tree * t_8;
S_json_tree_Tree * t_9;
uint8_t t_10 = f_has_name_json_tree(v0, v4);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
S_json_tree_Tree * t_12 = f_part_json_tree(v0, v4);
t_9 = t_12;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(0, 8, 15418261689);
tn_arr * t_14 = tn_arr_new(0, 8, 15418261689);
#else
tn_arr * t_13 = tn_arr_new(0, 4, 15418261689);
tn_arr * t_14 = tn_arr_new(0, 4, 15418261689);
#endif
S_json_tree_Tree * t_15 = f_object_json_tree(t_13, t_14);
t_9 = t_15;
break;
}
}
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_16), 0)) tn_panic(217, 15418261689, 0, 0);
tn_enum * t_17 = f__placed_effect_graph__1(t_9, v1, t_16, v3);
tn_enum * t_18 = t_17;
switch (t_18->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_d67427f5_2 *)t_18)->f0;
#else
v5 = ((V_929f09d7_2 *)t_18)->f0;
#endif
t_8 = v5;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_5 = t_8;
break;
}
}
S_json_tree_Tree * t_19 = f_with_json_tree(v0, v4, t_5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_20->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_20)->f0 = t_19;
#else
((V_929f09d7_2 *)t_20)->f0 = t_19;
#endif
return t_20;
}
int32_t t_21 = v0->f0;
uint8_t t_22 = (t_21 != 4);
if (!t_22) {
uint8_t t_23 = tn_is_int(v4, 0);
t_22 = (!t_23);
}
uint8_t t_24 = t_22;
if (!t_24) {
int32_t t_25 = tn_parse_int(v4, 0, 15418261691);
t_24 = (t_25 < 0);
}
uint8_t t_26 = t_24;
if (!t_26) {
int32_t t_27 = tn_parse_int(v4, 0, 15418261691);
tn_arr * t_28 = v0->f3;
int32_t t_29 = t_28->len;
t_26 = (t_27 >= t_29);
}
if (t_26) {
return ((tn_enum *)&tags[1]);
}
tn_arr * t_30 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_31 = tn_arr_copy(t_30, 8, 15418261692);
#else
tn_arr * t_31 = tn_arr_copy(t_30, 4, 15418261692);
#endif
v6 = t_31;
int32_t t_32 = tn_parse_int(v4, 0, 15418261693);
int64_t t_33 = (int64_t)t_32;
S_json_tree_Tree * t_34;
int32_t t_35 = v1->len;
uint8_t t_36 = (v2 == (t_35 - 1));
switch (t_36) {
case INT64_C(1):
{
t_34 = v3;
break;
}
default: {
S_json_tree_Tree * t_37;
int32_t t_38 = tn_parse_int(v4, 0, 15418261693);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v6->len, 0)) tn_panic(1, 15418261693, t_39, v6->len);
S_json_tree_Tree * t_40 = ((S_json_tree_Tree * *)v6->p)[t_39];
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_41), 0)) tn_panic(217, 15418261693, 0, 0);
tn_enum * t_42 = f__placed_effect_graph__1(t_40, v1, t_41, v3);
tn_enum * t_43 = t_42;
switch (t_43->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5_2 *)t_43)->f0;
#else
v7 = ((V_929f09d7_2 *)t_43)->f0;
#endif
t_37 = v7;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_34 = t_37;
break;
}
}
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v6->len, 0)) tn_panic(1, 15418261693, t_33, v6->len);
((S_json_tree_Tree * *)v6->p)[t_33] = t_34;
S_json_tree_Tree * t_44 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_45 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_45 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_45->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_45)->f0 = t_44;
#else
((V_929f09d7_2 *)t_45)->f0 = t_44;
#endif
return t_45;
}
static tn_str * f__operation(tn_str * v0) {
tn_str * t_1;
static const struct { int32_t len; char d[4]; } s_2 = { 3, { 65,100,100,0 } };
static const struct { int32_t len; char d[9]; } s_3 = { 8, { 83,117,98,116,114,97,99,116,0 } };
static const struct { int32_t len; char d[9]; } s_4 = { 8, { 77,117,108,116,105,112,108,121,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 68,105,118,105,100,101,0 } };
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 77,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_7 = { 3, { 77,97,120,0 } };
static const struct { int32_t len; char d[4]; } s_8 = { 3, { 80,111,119,0 } };
static const struct { int32_t len; char d[4]; } s_9 = { 3, { 83,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_10 = { 3, { 67,111,115,0 } };
static const struct { int32_t len; char d[4]; } s_11 = { 3, { 65,98,115,0 } };
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 78,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 83,113,114,116,0 } };
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 70,108,111,111,114,0 } };
static const struct { int32_t len; char d[5]; } s_15 = { 4, { 67,101,105,108,0 } };
static const struct { int32_t len; char d[9]; } s_16 = { 8, { 83,97,116,117,114,97,116,101,0 } };
static const struct { int32_t len; char d[6]; } s_17 = { 5, { 67,108,97,109,112,0 } };
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 76,101,114,112,0 } };
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 83,101,108,101,99,116,0 } };
static const struct { int32_t len; char d[8]; } s_20 = { 7, { 71,114,101,97,116,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 76,101,115,115,0 } };
static const struct { int32_t len; char d[6]; } s_22 = { 5, { 69,113,117,97,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_23 = tn_arr_new(21, 8, 15418261698);
#else
tn_arr * t_23 = tn_arr_new(21, 4, 15418261698);
#endif
((tn_str * *)t_23->p)[0] = ((tn_str *)&s_2);
((tn_str * *)t_23->p)[1] = ((tn_str *)&s_3);
((tn_str * *)t_23->p)[2] = ((tn_str *)&s_4);
((tn_str * *)t_23->p)[3] = ((tn_str *)&s_5);
((tn_str * *)t_23->p)[4] = ((tn_str *)&s_6);
((tn_str * *)t_23->p)[5] = ((tn_str *)&s_7);
((tn_str * *)t_23->p)[6] = ((tn_str *)&s_8);
((tn_str * *)t_23->p)[7] = ((tn_str *)&s_9);
((tn_str * *)t_23->p)[8] = ((tn_str *)&s_10);
((tn_str * *)t_23->p)[9] = ((tn_str *)&s_11);
((tn_str * *)t_23->p)[10] = ((tn_str *)&s_12);
((tn_str * *)t_23->p)[11] = ((tn_str *)&s_13);
((tn_str * *)t_23->p)[12] = ((tn_str *)&s_14);
((tn_str * *)t_23->p)[13] = ((tn_str *)&s_15);
((tn_str * *)t_23->p)[14] = ((tn_str *)&s_16);
((tn_str * *)t_23->p)[15] = ((tn_str *)&s_17);
((tn_str * *)t_23->p)[16] = ((tn_str *)&s_18);
((tn_str * *)t_23->p)[17] = ((tn_str *)&s_19);
((tn_str * *)t_23->p)[18] = ((tn_str *)&s_20);
((tn_str * *)t_23->p)[19] = ((tn_str *)&s_21);
((tn_str * *)t_23->p)[20] = ((tn_str *)&s_22);
uint8_t t_24 = tn_index_str(t_23, (int64_t)v0) >= 0;
uint8_t t_25 = t_24;
switch (t_25) {
case INT64_C(1):
{
tn_str * t_26 = tn_case(v0, 0);
t_1 = t_26;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_27 = { 0, { 0 } };
t_1 = ((tn_str *)&s_27);
break;
}
}
return t_1;
}
static inline tn_str * f__lost_effect_graph(tn_str * v0) {
static const struct { int32_t len; char d[32]; } s_1 = { 31, { 118,102,120,32,103,114,97,112,104,32,118,50,32,114,117,110,116,105,109,101,32,100,97,116,97,102,108,111,119,58,32,0 } };
tn_str * t_2 = tn_concat(((tn_str *)&s_1), v0);
return t_2;
}
static S_json_tree_Tree * f__variable_effect_graph(tn_str * v0) {
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 118,97,114,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(1, 8, 15418261702);
#else
tn_arr * t_2 = tn_arr_new(1, 4, 15418261702);
#endif
((tn_str * *)t_2->p)[0] = ((tn_str *)&s_1);
S_json_tree_Tree * t_3 = f_text_json_tree(v0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(1, 8, 15418261702);
#else
tn_arr * t_4 = tn_arr_new(1, 4, 15418261702);
#endif
((S_json_tree_Tree * *)t_4->p)[0] = t_3;
S_json_tree_Tree * t_5 = f_object_json_tree(t_2, t_4);
return t_5;
}
static __attribute__((always_inline)) inline tn_enum * f__formula_effect_graph__4(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
tn_str * v5;
tn_str * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_arr * v9;
S_json_tree_Tree * v10;
tn_str * v11;
S_json_tree_Tree * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v4 > 16)) {
static const struct { int32_t len; char d[36]; } s_1 = { 35, { 114,117,110,116,105,109,101,32,101,120,112,114,101,115,115,105,111,110,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,49,54,0 } };
tn_str * t_2 = f__lost_effect_graph(((tn_str *)&s_1));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_3)->f0 = t_2;
#else
((V_ea9277c9_50 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 == 5);
if (t_5) {
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 36,114,117,110,116,105,109,101,0 } };
uint8_t t_7 = f_has_name_json_tree(v0, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
if (!t_8) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 36,110,111,100,101,0 } };
uint8_t t_10 = f_has_name_json_tree(v0, ((tn_str *)&s_9));
t_8 = t_10;
}
t_5 = t_8;
}
if (t_5) {
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
if ((t_12 != 1)) {
static const struct { int32_t len; char d[50]; } s_13 = { 49, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,99,111,110,116,97,105,110,32,111,110,101,32,115,116,114,105,110,103,32,73,68,0 } };
tn_str * t_14 = f__lost_effect_graph(((tn_str *)&s_13));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_15)->f0 = t_14;
#else
((V_ea9277c9_50 *)t_15)->f0 = t_14;
#endif
return t_15;
}
tn_arr * t_16 = v0->f3;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15418261709, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
int32_t t_19 = t_18->f0;
if ((t_19 != 3)) {
static const struct { int32_t len; char d[46]; } s_20 = { 45, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,110,101,101,100,115,32,97,32,115,116,114,105,110,103,32,110,111,100,101,32,73,68,0 } };
tn_str * t_21 = f__lost_effect_graph(((tn_str *)&s_20));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
tn_arr * t_23 = v0->f3;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 15418261710, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_str * t_26 = t_25->f1;
v5 = t_26;
uint8_t t_27 = tn_map_find(v1, (int64_t)v5, 1) != 0;
if ((!t_27)) {
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 117,110,107,110,111,119,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 39,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), v5, ((tn_str *)&s_29) }, 3);
tn_str * t_31 = f__lost_effect_graph(t_30);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_50 *)t_32)->f0 = t_31;
#endif
return t_32;
}
uint8_t t_33 = tn_index_str(v3, (int64_t)v5) >= 0;
if (t_33) {
static const struct { int32_t len; char d[33]; } s_34 = { 32, { 99,121,99,108,101,32,105,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,103,114,97,112,104,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v5, ((tn_str *)&s_35) }, 3);
tn_str * t_37 = f__lost_effect_graph(t_36);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_50 *)t_38)->f0 = t_37;
#endif
return t_38;
}
tn_str * t_39 = tn_keep_ks(v5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_39;
S_json_tree_Tree * t_40;
int32_t t_41 = *(int32_t *)tn_map_at(v1, (int64_t)v5, 1, 15418261714);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261714, t_42, v2->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)v2->p)[t_42];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_44 = f__formula_of(t_43, v5, v1, v2, v3, v4);
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5 *)t_45)->f0;
#else
v7 = ((V_929f09d7 *)t_45)->f0;
#endif
t_40 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_46)->f0 = v6;
#else
((V_ea9277c9_50 *)t_46)->f0 = v6;
#endif
return t_46;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_40;
if (__builtin_expect(v3->len == 0, 0)) tn_panic(4, 15418261715, 0, 0);
tn_str * t_47 = ((tn_str * *)v3->p)[--v3->len];
tn_str * t_48 = t_47;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_48), D); }
#if __SIZEOF_POINTER__ == 8
tn_enum * t_49 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_49 = tn_alloc(sizeof(V_929f09d7));
#endif
t_49->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_49)->f0 = v8;
#else
((V_929f09d7 *)t_49)->f0 = v8;
#endif
return t_49;
}
int32_t t_50 = v0->f0;
uint8_t t_51 = (t_50 != 5);
if (t_51) {
int32_t t_52 = v0->f0;
t_51 = (t_52 != 4);
}
if (t_51) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_929f09d7));
#endif
t_53->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_53)->f0 = v0;
#else
((V_929f09d7 *)t_53)->f0 = v0;
#endif
return t_53;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_54 = tn_arr_new(0, 8, 15418261719);
#else
tn_arr * t_54 = tn_arr_new(0, 4, 15418261719);
#endif
v9 = t_54;
tn_arr * t_55 = v0->f3;
tn_arr * t_56 = t_55;
for (int64_t it_56 = 0; it_56 < t_56->len; it_56++) {
v10 = ((S_json_tree_Tree * *)t_56->p)[it_56];
S_json_tree_Tree * t_57;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_58 = f__formula_effect_graph(v10, v1, v2, v3, (v4 + 1));
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5 *)t_59)->f0;
#else
v12 = ((V_929f09d7 *)t_59)->f0;
#endif
t_57 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_50));
#else
v11 = ((V_ea9277c9_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_60)->f0 = v11;
#else
((V_ea9277c9_50 *)t_60)->f0 = v11;
#endif
return t_60;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((S_json_tree_Tree * *)v9->p)[v9->len++] = t_57;
}


tn_enum * t_61;
int32_t t_62 = v0->f0;
uint8_t t_63 = (t_62 == 4);
switch (t_63) {
case INT64_C(1):
{
S_json_tree_Tree * t_64 = f_list_json_tree(v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_929f09d7));
#endif
t_65->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_65)->f0 = t_64;
#else
((V_929f09d7 *)t_65)->f0 = t_64;
#endif
t_61 = t_65;
break;
}
default: {
tn_arr * t_66 = v0->f2;
S_json_tree_Tree * t_67 = f_object_json_tree(t_66, v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_929f09d7));
#endif
t_68->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_68)->f0 = t_67;
#else
((V_929f09d7 *)t_68)->f0 = t_67;
#endif
t_61 = t_68;
break;
}
}
return t_61;
}
static __attribute__((always_inline)) inline tn_enum * f__formula_effect_graph__3(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
tn_str * v5;
tn_str * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_arr * v9;
S_json_tree_Tree * v10;
tn_str * v11;
S_json_tree_Tree * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v4 > 16)) {
static const struct { int32_t len; char d[36]; } s_1 = { 35, { 114,117,110,116,105,109,101,32,101,120,112,114,101,115,115,105,111,110,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,49,54,0 } };
tn_str * t_2 = f__lost_effect_graph(((tn_str *)&s_1));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_3)->f0 = t_2;
#else
((V_ea9277c9_50 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 == 5);
if (t_5) {
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 36,114,117,110,116,105,109,101,0 } };
uint8_t t_7 = f_has_name_json_tree(v0, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
if (!t_8) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 36,110,111,100,101,0 } };
uint8_t t_10 = f_has_name_json_tree(v0, ((tn_str *)&s_9));
t_8 = t_10;
}
t_5 = t_8;
}
if (t_5) {
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
if ((t_12 != 1)) {
static const struct { int32_t len; char d[50]; } s_13 = { 49, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,99,111,110,116,97,105,110,32,111,110,101,32,115,116,114,105,110,103,32,73,68,0 } };
tn_str * t_14 = f__lost_effect_graph(((tn_str *)&s_13));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_15)->f0 = t_14;
#else
((V_ea9277c9_50 *)t_15)->f0 = t_14;
#endif
return t_15;
}
tn_arr * t_16 = v0->f3;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15418261709, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
int32_t t_19 = t_18->f0;
if ((t_19 != 3)) {
static const struct { int32_t len; char d[46]; } s_20 = { 45, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,110,101,101,100,115,32,97,32,115,116,114,105,110,103,32,110,111,100,101,32,73,68,0 } };
tn_str * t_21 = f__lost_effect_graph(((tn_str *)&s_20));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
tn_arr * t_23 = v0->f3;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 15418261710, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_str * t_26 = t_25->f1;
v5 = t_26;
uint8_t t_27 = tn_map_find(v1, (int64_t)v5, 1) != 0;
if ((!t_27)) {
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 117,110,107,110,111,119,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 39,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), v5, ((tn_str *)&s_29) }, 3);
tn_str * t_31 = f__lost_effect_graph(t_30);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_50 *)t_32)->f0 = t_31;
#endif
return t_32;
}
uint8_t t_33 = tn_index_str(v3, (int64_t)v5) >= 0;
if (t_33) {
static const struct { int32_t len; char d[33]; } s_34 = { 32, { 99,121,99,108,101,32,105,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,103,114,97,112,104,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v5, ((tn_str *)&s_35) }, 3);
tn_str * t_37 = f__lost_effect_graph(t_36);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_50 *)t_38)->f0 = t_37;
#endif
return t_38;
}
tn_str * t_39 = tn_keep_ks(v5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_39;
S_json_tree_Tree * t_40;
int32_t t_41 = *(int32_t *)tn_map_at(v1, (int64_t)v5, 1, 15418261714);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261714, t_42, v2->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)v2->p)[t_42];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_44 = f__formula_of(t_43, v5, v1, v2, v3, v4);
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5 *)t_45)->f0;
#else
v7 = ((V_929f09d7 *)t_45)->f0;
#endif
t_40 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_46)->f0 = v6;
#else
((V_ea9277c9_50 *)t_46)->f0 = v6;
#endif
return t_46;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_40;
if (__builtin_expect(v3->len == 0, 0)) tn_panic(4, 15418261715, 0, 0);
tn_str * t_47 = ((tn_str * *)v3->p)[--v3->len];
tn_str * t_48 = t_47;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_48), D); }
#if __SIZEOF_POINTER__ == 8
tn_enum * t_49 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_49 = tn_alloc(sizeof(V_929f09d7));
#endif
t_49->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_49)->f0 = v8;
#else
((V_929f09d7 *)t_49)->f0 = v8;
#endif
return t_49;
}
int32_t t_50 = v0->f0;
uint8_t t_51 = (t_50 != 5);
if (t_51) {
int32_t t_52 = v0->f0;
t_51 = (t_52 != 4);
}
if (t_51) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_929f09d7));
#endif
t_53->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_53)->f0 = v0;
#else
((V_929f09d7 *)t_53)->f0 = v0;
#endif
return t_53;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_54 = tn_arr_new(0, 8, 15418261719);
#else
tn_arr * t_54 = tn_arr_new(0, 4, 15418261719);
#endif
v9 = t_54;
tn_arr * t_55 = v0->f3;
tn_arr * t_56 = t_55;
for (int64_t it_56 = 0; it_56 < t_56->len; it_56++) {
v10 = ((S_json_tree_Tree * *)t_56->p)[it_56];
S_json_tree_Tree * t_57;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_58 = f__formula_effect_graph__4(v10, v1, v2, v3, (v4 + 1));
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5 *)t_59)->f0;
#else
v12 = ((V_929f09d7 *)t_59)->f0;
#endif
t_57 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_50));
#else
v11 = ((V_ea9277c9_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_60)->f0 = v11;
#else
((V_ea9277c9_50 *)t_60)->f0 = v11;
#endif
return t_60;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((S_json_tree_Tree * *)v9->p)[v9->len++] = t_57;
}


tn_enum * t_61;
int32_t t_62 = v0->f0;
uint8_t t_63 = (t_62 == 4);
switch (t_63) {
case INT64_C(1):
{
S_json_tree_Tree * t_64 = f_list_json_tree(v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_929f09d7));
#endif
t_65->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_65)->f0 = t_64;
#else
((V_929f09d7 *)t_65)->f0 = t_64;
#endif
t_61 = t_65;
break;
}
default: {
tn_arr * t_66 = v0->f2;
S_json_tree_Tree * t_67 = f_object_json_tree(t_66, v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_929f09d7));
#endif
t_68->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_68)->f0 = t_67;
#else
((V_929f09d7 *)t_68)->f0 = t_67;
#endif
t_61 = t_68;
break;
}
}
return t_61;
}
static __attribute__((always_inline)) inline tn_enum * f__formula_effect_graph__2(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
tn_str * v5;
tn_str * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_arr * v9;
S_json_tree_Tree * v10;
tn_str * v11;
S_json_tree_Tree * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v4 > 16)) {
static const struct { int32_t len; char d[36]; } s_1 = { 35, { 114,117,110,116,105,109,101,32,101,120,112,114,101,115,115,105,111,110,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,49,54,0 } };
tn_str * t_2 = f__lost_effect_graph(((tn_str *)&s_1));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_3)->f0 = t_2;
#else
((V_ea9277c9_50 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 == 5);
if (t_5) {
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 36,114,117,110,116,105,109,101,0 } };
uint8_t t_7 = f_has_name_json_tree(v0, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
if (!t_8) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 36,110,111,100,101,0 } };
uint8_t t_10 = f_has_name_json_tree(v0, ((tn_str *)&s_9));
t_8 = t_10;
}
t_5 = t_8;
}
if (t_5) {
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
if ((t_12 != 1)) {
static const struct { int32_t len; char d[50]; } s_13 = { 49, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,99,111,110,116,97,105,110,32,111,110,101,32,115,116,114,105,110,103,32,73,68,0 } };
tn_str * t_14 = f__lost_effect_graph(((tn_str *)&s_13));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_15)->f0 = t_14;
#else
((V_ea9277c9_50 *)t_15)->f0 = t_14;
#endif
return t_15;
}
tn_arr * t_16 = v0->f3;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15418261709, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
int32_t t_19 = t_18->f0;
if ((t_19 != 3)) {
static const struct { int32_t len; char d[46]; } s_20 = { 45, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,110,101,101,100,115,32,97,32,115,116,114,105,110,103,32,110,111,100,101,32,73,68,0 } };
tn_str * t_21 = f__lost_effect_graph(((tn_str *)&s_20));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
tn_arr * t_23 = v0->f3;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 15418261710, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_str * t_26 = t_25->f1;
v5 = t_26;
uint8_t t_27 = tn_map_find(v1, (int64_t)v5, 1) != 0;
if ((!t_27)) {
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 117,110,107,110,111,119,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 39,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), v5, ((tn_str *)&s_29) }, 3);
tn_str * t_31 = f__lost_effect_graph(t_30);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_50 *)t_32)->f0 = t_31;
#endif
return t_32;
}
uint8_t t_33 = tn_index_str(v3, (int64_t)v5) >= 0;
if (t_33) {
static const struct { int32_t len; char d[33]; } s_34 = { 32, { 99,121,99,108,101,32,105,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,103,114,97,112,104,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v5, ((tn_str *)&s_35) }, 3);
tn_str * t_37 = f__lost_effect_graph(t_36);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_50 *)t_38)->f0 = t_37;
#endif
return t_38;
}
tn_str * t_39 = tn_keep_ks(v5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_39;
S_json_tree_Tree * t_40;
int32_t t_41 = *(int32_t *)tn_map_at(v1, (int64_t)v5, 1, 15418261714);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261714, t_42, v2->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)v2->p)[t_42];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_44 = f__formula_of(t_43, v5, v1, v2, v3, v4);
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5 *)t_45)->f0;
#else
v7 = ((V_929f09d7 *)t_45)->f0;
#endif
t_40 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_46)->f0 = v6;
#else
((V_ea9277c9_50 *)t_46)->f0 = v6;
#endif
return t_46;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_40;
if (__builtin_expect(v3->len == 0, 0)) tn_panic(4, 15418261715, 0, 0);
tn_str * t_47 = ((tn_str * *)v3->p)[--v3->len];
tn_str * t_48 = t_47;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_48), D); }
#if __SIZEOF_POINTER__ == 8
tn_enum * t_49 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_49 = tn_alloc(sizeof(V_929f09d7));
#endif
t_49->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_49)->f0 = v8;
#else
((V_929f09d7 *)t_49)->f0 = v8;
#endif
return t_49;
}
int32_t t_50 = v0->f0;
uint8_t t_51 = (t_50 != 5);
if (t_51) {
int32_t t_52 = v0->f0;
t_51 = (t_52 != 4);
}
if (t_51) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_929f09d7));
#endif
t_53->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_53)->f0 = v0;
#else
((V_929f09d7 *)t_53)->f0 = v0;
#endif
return t_53;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_54 = tn_arr_new(0, 8, 15418261719);
#else
tn_arr * t_54 = tn_arr_new(0, 4, 15418261719);
#endif
v9 = t_54;
tn_arr * t_55 = v0->f3;
tn_arr * t_56 = t_55;
for (int64_t it_56 = 0; it_56 < t_56->len; it_56++) {
v10 = ((S_json_tree_Tree * *)t_56->p)[it_56];
S_json_tree_Tree * t_57;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_58 = f__formula_effect_graph__3(v10, v1, v2, v3, (v4 + 1));
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5 *)t_59)->f0;
#else
v12 = ((V_929f09d7 *)t_59)->f0;
#endif
t_57 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_50));
#else
v11 = ((V_ea9277c9_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_60)->f0 = v11;
#else
((V_ea9277c9_50 *)t_60)->f0 = v11;
#endif
return t_60;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((S_json_tree_Tree * *)v9->p)[v9->len++] = t_57;
}


tn_enum * t_61;
int32_t t_62 = v0->f0;
uint8_t t_63 = (t_62 == 4);
switch (t_63) {
case INT64_C(1):
{
S_json_tree_Tree * t_64 = f_list_json_tree(v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_929f09d7));
#endif
t_65->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_65)->f0 = t_64;
#else
((V_929f09d7 *)t_65)->f0 = t_64;
#endif
t_61 = t_65;
break;
}
default: {
tn_arr * t_66 = v0->f2;
S_json_tree_Tree * t_67 = f_object_json_tree(t_66, v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_929f09d7));
#endif
t_68->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_68)->f0 = t_67;
#else
((V_929f09d7 *)t_68)->f0 = t_67;
#endif
t_61 = t_68;
break;
}
}
return t_61;
}
static __attribute__((always_inline)) inline tn_enum * f__formula_effect_graph__1(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
tn_str * v5;
tn_str * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_arr * v9;
S_json_tree_Tree * v10;
tn_str * v11;
S_json_tree_Tree * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v4 > 16)) {
static const struct { int32_t len; char d[36]; } s_1 = { 35, { 114,117,110,116,105,109,101,32,101,120,112,114,101,115,115,105,111,110,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,49,54,0 } };
tn_str * t_2 = f__lost_effect_graph(((tn_str *)&s_1));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_3)->f0 = t_2;
#else
((V_ea9277c9_50 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 == 5);
if (t_5) {
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 36,114,117,110,116,105,109,101,0 } };
uint8_t t_7 = f_has_name_json_tree(v0, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
if (!t_8) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 36,110,111,100,101,0 } };
uint8_t t_10 = f_has_name_json_tree(v0, ((tn_str *)&s_9));
t_8 = t_10;
}
t_5 = t_8;
}
if (t_5) {
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
if ((t_12 != 1)) {
static const struct { int32_t len; char d[50]; } s_13 = { 49, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,99,111,110,116,97,105,110,32,111,110,101,32,115,116,114,105,110,103,32,73,68,0 } };
tn_str * t_14 = f__lost_effect_graph(((tn_str *)&s_13));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_15)->f0 = t_14;
#else
((V_ea9277c9_50 *)t_15)->f0 = t_14;
#endif
return t_15;
}
tn_arr * t_16 = v0->f3;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15418261709, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
int32_t t_19 = t_18->f0;
if ((t_19 != 3)) {
static const struct { int32_t len; char d[46]; } s_20 = { 45, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,110,101,101,100,115,32,97,32,115,116,114,105,110,103,32,110,111,100,101,32,73,68,0 } };
tn_str * t_21 = f__lost_effect_graph(((tn_str *)&s_20));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
tn_arr * t_23 = v0->f3;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 15418261710, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_str * t_26 = t_25->f1;
v5 = t_26;
uint8_t t_27 = tn_map_find(v1, (int64_t)v5, 1) != 0;
if ((!t_27)) {
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 117,110,107,110,111,119,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 39,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), v5, ((tn_str *)&s_29) }, 3);
tn_str * t_31 = f__lost_effect_graph(t_30);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_50 *)t_32)->f0 = t_31;
#endif
return t_32;
}
uint8_t t_33 = tn_index_str(v3, (int64_t)v5) >= 0;
if (t_33) {
static const struct { int32_t len; char d[33]; } s_34 = { 32, { 99,121,99,108,101,32,105,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,103,114,97,112,104,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v5, ((tn_str *)&s_35) }, 3);
tn_str * t_37 = f__lost_effect_graph(t_36);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_50 *)t_38)->f0 = t_37;
#endif
return t_38;
}
tn_str * t_39 = tn_keep_ks(v5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_39;
S_json_tree_Tree * t_40;
int32_t t_41 = *(int32_t *)tn_map_at(v1, (int64_t)v5, 1, 15418261714);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261714, t_42, v2->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)v2->p)[t_42];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_44 = f__formula_of(t_43, v5, v1, v2, v3, v4);
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5 *)t_45)->f0;
#else
v7 = ((V_929f09d7 *)t_45)->f0;
#endif
t_40 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_46)->f0 = v6;
#else
((V_ea9277c9_50 *)t_46)->f0 = v6;
#endif
return t_46;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_40;
if (__builtin_expect(v3->len == 0, 0)) tn_panic(4, 15418261715, 0, 0);
tn_str * t_47 = ((tn_str * *)v3->p)[--v3->len];
tn_str * t_48 = t_47;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_48), D); }
#if __SIZEOF_POINTER__ == 8
tn_enum * t_49 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_49 = tn_alloc(sizeof(V_929f09d7));
#endif
t_49->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_49)->f0 = v8;
#else
((V_929f09d7 *)t_49)->f0 = v8;
#endif
return t_49;
}
int32_t t_50 = v0->f0;
uint8_t t_51 = (t_50 != 5);
if (t_51) {
int32_t t_52 = v0->f0;
t_51 = (t_52 != 4);
}
if (t_51) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_929f09d7));
#endif
t_53->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_53)->f0 = v0;
#else
((V_929f09d7 *)t_53)->f0 = v0;
#endif
return t_53;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_54 = tn_arr_new(0, 8, 15418261719);
#else
tn_arr * t_54 = tn_arr_new(0, 4, 15418261719);
#endif
v9 = t_54;
tn_arr * t_55 = v0->f3;
tn_arr * t_56 = t_55;
for (int64_t it_56 = 0; it_56 < t_56->len; it_56++) {
v10 = ((S_json_tree_Tree * *)t_56->p)[it_56];
S_json_tree_Tree * t_57;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_58 = f__formula_effect_graph__2(v10, v1, v2, v3, (v4 + 1));
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5 *)t_59)->f0;
#else
v12 = ((V_929f09d7 *)t_59)->f0;
#endif
t_57 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_50));
#else
v11 = ((V_ea9277c9_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_60)->f0 = v11;
#else
((V_ea9277c9_50 *)t_60)->f0 = v11;
#endif
return t_60;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((S_json_tree_Tree * *)v9->p)[v9->len++] = t_57;
}


tn_enum * t_61;
int32_t t_62 = v0->f0;
uint8_t t_63 = (t_62 == 4);
switch (t_63) {
case INT64_C(1):
{
S_json_tree_Tree * t_64 = f_list_json_tree(v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_929f09d7));
#endif
t_65->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_65)->f0 = t_64;
#else
((V_929f09d7 *)t_65)->f0 = t_64;
#endif
t_61 = t_65;
break;
}
default: {
tn_arr * t_66 = v0->f2;
S_json_tree_Tree * t_67 = f_object_json_tree(t_66, v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_929f09d7));
#endif
t_68->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_68)->f0 = t_67;
#else
((V_929f09d7 *)t_68)->f0 = t_67;
#endif
t_61 = t_68;
break;
}
}
return t_61;
}
static tn_enum * f__formula_effect_graph(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
tn_str * v5;
tn_str * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_arr * v9;
S_json_tree_Tree * v10;
tn_str * v11;
S_json_tree_Tree * v12;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v4 > 16)) {
static const struct { int32_t len; char d[36]; } s_1 = { 35, { 114,117,110,116,105,109,101,32,101,120,112,114,101,115,115,105,111,110,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,49,54,0 } };
tn_str * t_2 = f__lost_effect_graph(((tn_str *)&s_1));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_3)->f0 = t_2;
#else
((V_ea9277c9_50 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 == 5);
if (t_5) {
static const struct { int32_t len; char d[9]; } s_6 = { 8, { 36,114,117,110,116,105,109,101,0 } };
uint8_t t_7 = f_has_name_json_tree(v0, ((tn_str *)&s_6));
uint8_t t_8 = t_7;
if (!t_8) {
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 36,110,111,100,101,0 } };
uint8_t t_10 = f_has_name_json_tree(v0, ((tn_str *)&s_9));
t_8 = t_10;
}
t_5 = t_8;
}
if (t_5) {
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
if ((t_12 != 1)) {
static const struct { int32_t len; char d[50]; } s_13 = { 49, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,99,111,110,116,97,105,110,32,111,110,101,32,115,116,114,105,110,103,32,73,68,0 } };
tn_str * t_14 = f__lost_effect_graph(((tn_str *)&s_13));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_15->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_15)->f0 = t_14;
#else
((V_ea9277c9_50 *)t_15)->f0 = t_14;
#endif
return t_15;
}
tn_arr * t_16 = v0->f3;
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15418261709, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
int32_t t_19 = t_18->f0;
if ((t_19 != 3)) {
static const struct { int32_t len; char d[46]; } s_20 = { 45, { 114,117,110,116,105,109,101,32,100,97,116,97,32,114,101,102,101,114,101,110,99,101,32,110,101,101,100,115,32,97,32,115,116,114,105,110,103,32,110,111,100,101,32,73,68,0 } };
tn_str * t_21 = f__lost_effect_graph(((tn_str *)&s_20));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
return t_22;
}
tn_arr * t_23 = v0->f3;
int64_t t_24 = (int64_t)0;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 15418261710, t_24, t_23->len);
S_json_tree_Tree * t_25 = ((S_json_tree_Tree * *)t_23->p)[t_24];
tn_str * t_26 = t_25->f1;
v5 = t_26;
uint8_t t_27 = tn_map_find(v1, (int64_t)v5, 1) != 0;
if ((!t_27)) {
static const struct { int32_t len; char d[28]; } s_28 = { 27, { 117,110,107,110,111,119,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_29 = { 1, { 39,0 } };
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_28), v5, ((tn_str *)&s_29) }, 3);
tn_str * t_31 = f__lost_effect_graph(t_30);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_32->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_32)->f0 = t_31;
#else
((V_ea9277c9_50 *)t_32)->f0 = t_31;
#endif
return t_32;
}
uint8_t t_33 = tn_index_str(v3, (int64_t)v5) >= 0;
if (t_33) {
static const struct { int32_t len; char d[33]; } s_34 = { 32, { 99,121,99,108,101,32,105,110,32,114,117,110,116,105,109,101,32,100,97,116,97,32,103,114,97,112,104,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), v5, ((tn_str *)&s_35) }, 3);
tn_str * t_37 = f__lost_effect_graph(t_36);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_38->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_38)->f0 = t_37;
#else
((V_ea9277c9_50 *)t_38)->f0 = t_37;
#endif
return t_38;
}
tn_str * t_39 = tn_keep_ks(v5, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 8, ks);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, 4, ks);
#endif
((tn_str * *)v3->p)[v3->len++] = t_39;
S_json_tree_Tree * t_40;
int32_t t_41 = *(int32_t *)tn_map_at(v1, (int64_t)v5, 1, 15418261714);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261714, t_42, v2->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)v2->p)[t_42];
tn_ks = ks; tn_ksd = 0;
tn_enum * t_44 = f__formula_of(t_43, v5, v1, v2, v3, v4);
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5 *)t_45)->f0;
#else
v7 = ((V_929f09d7 *)t_45)->f0;
#endif
t_40 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_50 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_46)->f0 = v6;
#else
((V_ea9277c9_50 *)t_46)->f0 = v6;
#endif
return t_46;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_40;
if (__builtin_expect(v3->len == 0, 0)) tn_panic(4, 15418261715, 0, 0);
tn_str * t_47 = ((tn_str * *)v3->p)[--v3->len];
tn_str * t_48 = t_47;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_48), D); }
#if __SIZEOF_POINTER__ == 8
tn_enum * t_49 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_49 = tn_alloc(sizeof(V_929f09d7));
#endif
t_49->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_49)->f0 = v8;
#else
((V_929f09d7 *)t_49)->f0 = v8;
#endif
return t_49;
}
int32_t t_50 = v0->f0;
uint8_t t_51 = (t_50 != 5);
if (t_51) {
int32_t t_52 = v0->f0;
t_51 = (t_52 != 4);
}
if (t_51) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_929f09d7));
#endif
t_53->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_53)->f0 = v0;
#else
((V_929f09d7 *)t_53)->f0 = v0;
#endif
return t_53;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_54 = tn_arr_new(0, 8, 15418261719);
#else
tn_arr * t_54 = tn_arr_new(0, 4, 15418261719);
#endif
v9 = t_54;
tn_arr * t_55 = v0->f3;
tn_arr * t_56 = t_55;
for (int64_t it_56 = 0; it_56 < t_56->len; it_56++) {
v10 = ((S_json_tree_Tree * *)t_56->p)[it_56];
S_json_tree_Tree * t_57;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_58 = f__formula_effect_graph__1(v10, v1, v2, v3, (v4 + 1));
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5 *)t_59)->f0;
#else
v12 = ((V_929f09d7 *)t_59)->f0;
#endif
t_57 = v12;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_93a359bc_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_93a359bc_50));
#else
v11 = ((V_ea9277c9_50 *)t_59)->f0;
tn_enum * t_60 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_60)->f0 = v11;
#else
((V_ea9277c9_50 *)t_60)->f0 = v11;
#endif
return t_60;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 8);
#else
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
#endif
((S_json_tree_Tree * *)v9->p)[v9->len++] = t_57;
}


tn_enum * t_61;
int32_t t_62 = v0->f0;
uint8_t t_63 = (t_62 == 4);
switch (t_63) {
case INT64_C(1):
{
S_json_tree_Tree * t_64 = f_list_json_tree(v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_929f09d7));
#endif
t_65->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_65)->f0 = t_64;
#else
((V_929f09d7 *)t_65)->f0 = t_64;
#endif
t_61 = t_65;
break;
}
default: {
tn_arr * t_66 = v0->f2;
S_json_tree_Tree * t_67 = f_object_json_tree(t_66, v9);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_68 = tn_alloc(sizeof(V_929f09d7));
#endif
t_68->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_68)->f0 = t_67;
#else
((V_929f09d7 *)t_68)->f0 = t_67;
#endif
t_61 = t_68;
break;
}
}
return t_61;
}
static tn_enum * f__formula_of(S_json_tree_Tree * v0, tn_str * v1, tn_map * v2, tn_arr * v3, tn_arr * v4, int32_t v5) {
tn_str * v6;
S_json_tree_Tree * v7;
tn_str * v8;
S_json_tree_Tree * v9;
tn_str * v10;
S_json_tree_Tree * v11;
tn_str * v12;
uint8_t v13;
tn_str * v14;
S_json_tree_Tree * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_text_of_json_tree(v0, ((tn_str *)&s_1), ((tn_str *)&s_2));
v6 = t_3;
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_5 = f_part_json_tree(v0, ((tn_str *)&s_4));
v7 = t_5;
tn_str * t_6 = v6;
static const struct { int32_t len; char d[18]; } s_7 = { 17, { 73,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,0 } };
static const struct { int32_t len; char d[14]; } s_8 = { 13, { 68,97,116,97,73,110,116,101,114,102,97,99,101,0 } };
static const struct { int32_t len; char d[14]; } s_9 = { 13, { 65,103,101,78,111,114,109,97,108,105,122,101,100,0 } };
static const struct { int32_t len; char d[13]; } s_10 = { 12, { 80,97,114,116,105,99,108,101,82,101,97,100,0 } };
static const struct { int32_t len; char d[10]; } s_11 = { 9, { 80,97,114,97,109,101,116,101,114,0 } };
if (tn_streq(t_6, ((tn_str *)&s_7))) {
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 112,97,114,97,109,0 } };
static const struct { int32_t len; char d[5]; } s_13 = { 4, { 115,108,111,116,0 } };
int32_t t_14 = f_whole_of(v7, ((tn_str *)&s_13), 0);
_Alignas(8) char b_15[72];
tn_str * t_16 = tn_str_int_at(b_15, t_14);
tn_str * t_17 = tn_concat(((tn_str *)&s_12), t_16);
S_json_tree_Tree * t_18 = f__variable_effect_graph(t_17);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_19 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_19 = tn_alloc(sizeof(V_929f09d7));
#endif
t_19->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_19)->f0 = t_18;
#else
((V_929f09d7 *)t_19)->f0 = t_18;
#endif
return t_19;
} else
if (tn_streq(t_6, ((tn_str *)&s_8))) {
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 112,97,114,97,109,0 } };
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 115,108,111,116,0 } };
int32_t t_22 = f_whole_of(v7, ((tn_str *)&s_21), 0);
_Alignas(8) char b_23[72];
tn_str * t_24 = tn_str_int_at(b_23, t_22);
tn_str * t_25 = tn_concat(((tn_str *)&s_20), t_24);
S_json_tree_Tree * t_26 = f__variable_effect_graph(t_25);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_929f09d7));
#endif
t_27->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_27)->f0 = t_26;
#else
((V_929f09d7 *)t_27)->f0 = t_26;
#endif
return t_27;
} else
if (tn_streq(t_6, ((tn_str *)&s_9))) {
static const struct { int32_t len; char d[14]; } s_28 = { 13, { 97,103,101,78,111,114,109,97,108,105,122,101,100,0 } };
S_json_tree_Tree * t_29 = f__variable_effect_graph(((tn_str *)&s_28));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_929f09d7));
#endif
t_30->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_30)->f0 = t_29;
#else
((V_929f09d7 *)t_30)->f0 = t_29;
#endif
return t_30;
} else
if (tn_streq(t_6, ((tn_str *)&s_10))) {
static const struct { int32_t len; char d[6]; } s_31 = { 5, { 102,105,101,108,100,0 } };
static const struct { int32_t len; char d[1]; } s_32 = { 0, { 0 } };
tn_str * t_33 = f_text_of_json_tree(v7, ((tn_str *)&s_31), ((tn_str *)&s_32));
v8 = t_33;
uint8_t t_34 = f_known_particle_program(v8);
if ((!t_34)) {
static const struct { int32_t len; char d[25]; } s_35 = { 24, { 117,110,107,110,111,119,110,32,112,97,114,116,105,99,108,101,32,102,105,101,108,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_36 = { 1, { 39,0 } };
tn_str * t_37 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_35), v8, ((tn_str *)&s_36) }, 3);
tn_str * t_38 = f__lost_effect_graph(t_37);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_39->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_39)->f0 = t_38;
#else
((V_ea9277c9_50 *)t_39)->f0 = t_38;
#endif
return t_39;
}
S_json_tree_Tree * t_40 = f__variable_effect_graph(v8);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_41 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_41 = tn_alloc(sizeof(V_929f09d7));
#endif
t_41->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_41)->f0 = t_40;
#else
((V_929f09d7 *)t_41)->f0 = t_40;
#endif
return t_41;
} else
if (tn_streq(t_6, ((tn_str *)&s_11))) {
static const struct { int32_t len; char d[7]; } s_42 = { 6, { 36,112,97,114,97,109,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_43 = tn_arr_new(1, 8, 15418261736);
#else
tn_arr * t_43 = tn_arr_new(1, 4, 15418261736);
#endif
((tn_str * *)t_43->p)[0] = ((tn_str *)&s_42);
static const struct { int32_t len; char d[5]; } s_44 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_46 = { 0, { 0 } };
tn_str * t_47 = f_text_of_json_tree(v0, ((tn_str *)&s_45), ((tn_str *)&s_46));
tn_str * t_48 = f_text_of_json_tree(v7, ((tn_str *)&s_44), t_47);
S_json_tree_Tree * t_49 = f_text_json_tree(t_48);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_50 = tn_arr_new(1, 8, 15418261736);
#else
tn_arr * t_50 = tn_arr_new(1, 4, 15418261736);
#endif
((S_json_tree_Tree * *)t_50->p)[0] = t_49;
S_json_tree_Tree * t_51 = f_object_json_tree(t_43, t_50);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_52 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_52 = tn_alloc(sizeof(V_929f09d7));
#endif
t_52->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_52)->f0 = t_51;
#else
((V_929f09d7 *)t_52)->f0 = t_51;
#endif
return t_52;
} else
if (1) {
} else
__builtin_unreachable();
static const struct { int32_t len; char d[6]; } s_53 = { 5, { 70,108,111,97,116,0 } };
uint8_t t_54 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_53)));
if (!t_54) {
static const struct { int32_t len; char d[8]; } s_55 = { 7, { 73,110,116,101,103,101,114,0 } };
t_54 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_55)));
}
if (t_54) {
static const struct { int32_t len; char d[6]; } s_56 = { 5, { 118,97,108,117,101,0 } };
S_json_tree_Tree * t_57 = f_part_json_tree(v7, ((tn_str *)&s_56));
v9 = t_57;
int32_t t_58 = v9->f0;
if ((t_58 != 2)) {
static const struct { int32_t len; char d[25]; } s_59 = { 24, { 114,117,110,116,105,109,101,32,115,99,97,108,97,114,32,108,105,116,101,114,97,108,32,39,0 } };
static const struct { int32_t len; char d[24]; } s_60 = { 23, { 39,32,109,117,115,116,32,99,111,110,116,97,105,110,32,97,32,110,117,109,98,101,114,0 } };
tn_str * t_61 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), v1, ((tn_str *)&s_60) }, 3);
tn_str * t_62 = f__lost_effect_graph(t_61);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_63 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_63 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_63->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_63)->f0 = t_62;
#else
((V_ea9277c9_50 *)t_63)->f0 = t_62;
#endif
return t_63;
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_64 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_64 = tn_alloc(sizeof(V_929f09d7));
#endif
t_64->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_64)->f0 = v9;
#else
((V_929f09d7 *)t_64)->f0 = v9;
#endif
return t_64;
}
tn_str * t_65 = f__operation(v6);
v10 = t_65;
static const struct { int32_t len; char d[1]; } s_66 = { 0, { 0 } };
if (((uint8_t)tn_streq(v10, ((tn_str *)&s_66)))) {
static const struct { int32_t len; char d[12]; } s_67 = { 11, { 100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[46]; } s_68 = { 45, { 39,32,99,97,110,110,111,116,32,103,101,110,101,114,97,116,101,32,97,32,114,117,110,116,105,109,101,32,115,99,97,108,97,114,32,101,120,112,114,101,115,115,105,111,110,0 } };
tn_str * t_69 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_67), v1, ((tn_str *)&s_68) }, 3);
tn_str * t_70 = f__lost_effect_graph(t_69);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_71 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_71 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_71->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_71)->f0 = t_70;
#else
((V_ea9277c9_50 *)t_71)->f0 = t_70;
#endif
return t_71;
}
static const struct { int32_t len; char d[3]; } s_72 = { 2, { 111,112,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_73 = tn_arr_new(1, 8, 15418261746);
#else
tn_arr * t_73 = tn_arr_new(1, 4, 15418261746);
#endif
((tn_str * *)t_73->p)[0] = ((tn_str *)&s_72);
S_json_tree_Tree * t_74 = f_text_json_tree(v10);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_75 = tn_arr_new(1, 8, 15418261746);
#else
tn_arr * t_75 = tn_arr_new(1, 4, 15418261746);
#endif
((S_json_tree_Tree * *)t_75->p)[0] = t_74;
S_json_tree_Tree * t_76 = f_object_json_tree(t_73, t_75);
v11 = t_76;
static const struct { int32_t len; char d[2]; } s_77 = { 1, { 97,0 } };
static const struct { int32_t len; char d[2]; } s_78 = { 1, { 98,0 } };
static const struct { int32_t len; char d[2]; } s_79 = { 1, { 116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_80 = tn_arr_new(3, 8, 15418261747);
#else
tn_arr * t_80 = tn_arr_new(3, 4, 15418261747);
#endif
((tn_str * *)t_80->p)[0] = ((tn_str *)&s_77);
((tn_str * *)t_80->p)[1] = ((tn_str *)&s_78);
((tn_str * *)t_80->p)[2] = ((tn_str *)&s_79);
tn_arr * t_81 = t_80;
for (int64_t it_81 = 0; it_81 < t_81->len; it_81++) {
v12 = ((tn_str * *)t_81->p)[it_81];
static const struct { int32_t len; char d[2]; } s_82 = { 1, { 116,0 } };
uint8_t t_83 = ((uint8_t)tn_streq(v12, ((tn_str *)&s_82)));
if (t_83) {
static const struct { int32_t len; char d[6]; } s_84 = { 5, { 67,108,97,109,112,0 } };
uint8_t t_85 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_84)));
if (!t_85) {
static const struct { int32_t len; char d[7]; } s_86 = { 6, { 83,101,108,101,99,116,0 } };
t_85 = ((uint8_t)tn_streq(v6, ((tn_str *)&s_86)));
}
t_83 = t_85;
}
v13 = t_83;
uint8_t t_87 = v13;
if (!t_87) {
uint8_t t_88 = f_has_name_json_tree(v7, v12);
t_87 = t_88;
}
if (t_87) {
S_json_tree_Tree * t_89;
tn_str * t_90;
uint8_t t_91 = v13;
switch (t_91) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_92 = { 1, { 99,0 } };
t_90 = ((tn_str *)&s_92);
break;
}
default: {
t_90 = v12;
break;
}
}
S_json_tree_Tree * t_93 = f_part_json_tree(v7, t_90);
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_94), 0)) tn_panic(217, 15418261749, 0, 0);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_95 = f__formula_effect_graph(t_93, v2, v3, v4, t_94);
tn_enum * t_96 = t_95;
switch (t_96->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_d67427f5 *)t_96)->f0;
#else
v15 = ((V_929f09d7 *)t_96)->f0;
#endif
t_89 = v15;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_93a359bc_50 *)t_96)->f0;
tn_enum * t_97 = tn_alloc(sizeof(V_93a359bc_50));
#else
v14 = ((V_ea9277c9_50 *)t_96)->f0;
tn_enum * t_97 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_97->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_97)->f0 = v14;
#else
((V_ea9277c9_50 *)t_97)->f0 = v14;
#endif
return t_97;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
S_json_tree_Tree * t_98 = f_with_json_tree(v11, v12, t_89);
v11 = t_98;
}
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_99 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_99 = tn_alloc(sizeof(V_929f09d7));
#endif
t_99->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_99)->f0 = v11;
#else
((V_929f09d7 *)t_99)->f0 = v11;
#endif
return t_99;
}
static __attribute__((always_inline)) inline tn_enum * f__visit_effect_graph__6(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__visit_effect_graph__5(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph__6(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__visit_effect_graph__4(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph__5(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__visit_effect_graph__3(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph__4(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__visit_effect_graph__2(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph__3(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static __attribute__((always_inline)) inline tn_enum * f__visit_effect_graph__1(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph__2(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__visit_effect_graph(S_effect_graph__Calls * v0, tn_str * v1) {
tn_str * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
uint8_t t_2 = tn_index_str(t_1, (int64_t)v1) >= 0;
if (t_2) {
return ((tn_enum *)&tags[0]);
}
S_json_tree_Tree * t_3 = v0->f0;
uint8_t t_4 = f_has_name_json_tree(t_3, v1);
if ((!t_4)) {
static const struct { int32_t len; char d[44]; } s_5 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,101,102,101,114,101,110,99,101,100,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 39,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_5), v1, ((tn_str *)&s_6) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = t_7;
#else
((V_ea9277c9_13 *)t_8)->f0 = t_7;
#endif
return t_8;
}
tn_arr * t_9 = v0->f3;
uint8_t t_10 = tn_index_str(t_9, (int64_t)v1) >= 0;
if (t_10) {
static const struct { int32_t len; char d[46]; } s_11 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,114,101,99,117,114,115,105,118,101,32,102,117,110,99,116,105,111,110,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_11), v1, ((tn_str *)&s_12) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_13 *)t_14)->f0 = t_13;
#endif
return t_14;
}
tn_arr * t_15 = v0->f3;
tn_str * t_16 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f3;
int32_t t_18 = t_17->len;
if ((t_18 > 8)) {
static const struct { int32_t len; char d[44]; } s_19 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,56,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_20->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_20)->f0 = ((tn_str *)&s_19);
#else
((V_ea9277c9_13 *)t_20)->f0 = ((tn_str *)&s_19);
#endif
return t_20;
}
tn_map * t_21 = v0->f1;
uint8_t t_22 = tn_map_find(t_21, (int64_t)v1, 1) != 0;
if (t_22) {
tn_map * t_23 = v0->f1;
tn_arr * t_24 = *(tn_arr * *)tn_map_at(t_23, (int64_t)v1, 1, 15418261767);
tn_arr * t_25 = t_24;
tn_side sv0; tn_side_enter(&sv0);
char *m_26 = tn_mark();
int64_t dr_27 = tn_del_in();
for (int64_t it_25 = 0; it_25 < t_25->len; it_25++) { tn_release(m_26); tn_del_round(dr_27);
v2 = ((tn_str * *)t_25->p)[it_25];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
tn_enum * t_28 = f__visit_effect_graph__1(v0, v2);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_29)->f0;
#else
v3 = ((V_ea9277c9_13 *)t_29)->f0;
#endif
tn_str * t_30 = tn_keep_str(v3, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_13 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_27);
return t_33;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_26); tn_del_round(dr_27);
tn_side_exit(&sv0); tn_del_out(dr_27);
}
tn_arr * t_34 = v0->f3;
if (__builtin_expect(t_34->len == 0, 0)) tn_panic(4, 15418261769, 0, 0);
tn_str * t_35 = ((tn_str * *)t_34->p)[--t_34->len];
tn_str * t_36 = t_35;
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(t_36), D); }
tn_arr * t_37 = v0->f2;
tn_str * t_38 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 8, ks);
#else
if (__builtin_expect(t_37->len == t_37->cap, 0)) tn_grow_in(t_37, 4, ks);
#endif
((tn_str * *)t_37->p)[t_37->len++] = t_38;
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__functions(S_json_tree_Tree * v0, tn_arr * v1) {
S_effect_graph__Calls * v2;
int32_t v3;
tn_str * v4;
S_json_tree_Tree * v5;
S_json_tree_Tree * v6;
tn_arr * v7;
S_json_tree_Tree * v8;
tn_str * v9;
S_graph_values_Graph * v10;
tn_str * v11;
tn_str * v12;
int32_t t_1 = v0->f0;
if ((t_1 == 0)) {
return ((tn_enum *)&tags[0]);
}
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 != 5);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
t_3 = (t_5 > 32);
}
if (t_3) {
static const struct { int32_t len; char d[64]; } s_6 = { 63, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,115,32,109,117,115,116,32,98,101,32,97,32,109,97,112,32,111,102,32,97,116,32,109,111,115,116,32,51,50,32,100,101,102,105,110,105,116,105,111,110,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_7)->f0 = ((tn_str *)&s_6);
#else
((V_ea9277c9_13 *)t_7)->f0 = ((tn_str *)&s_6);
#endif
return t_7;
}
tn_map * t_8 = tn_map_new(0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(0, 8, 15418261777);
tn_arr * t_10 = tn_arr_new(0, 8, 15418261777);
#else
tn_arr * t_9 = tn_arr_new(0, 4, 15418261777);
tn_arr * t_10 = tn_arr_new(0, 4, 15418261777);
#endif
S_effect_graph__Calls * t_11 = tn_alloc(sizeof(S_effect_graph__Calls));
t_11->f0 = v0;
t_11->f1 = t_8;
t_11->f2 = t_9;
t_11->f3 = t_10;
v2 = t_11;
tn_arr * t_12 = v0->f3;
int32_t t_13 = t_12->len;
int32_t t_14 = t_13;
{
for (v3 = 0; v3 < t_14; v3++) {
tn_arr * t_15 = v0->f2;
int64_t t_16 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 15418261779, t_16, t_15->len);
tn_str * t_17 = ((tn_str * *)t_15->p)[t_16];
v4 = t_17;
tn_arr * t_18 = v0->f3;
int64_t t_19 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 15418261780, t_19, t_18->len);
S_json_tree_Tree * t_20 = ((S_json_tree_Tree * *)t_18->p)[t_19];
v5 = t_20;
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 110,111,100,101,115,0 } };
S_json_tree_Tree * t_22 = f_part_json_tree(v5, ((tn_str *)&s_21));
v6 = t_22;
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
uint8_t t_24 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_23)));
if (!t_24) {
int32_t t_25 = v4->len;
t_24 = (t_25 > 64);
}
uint8_t t_26 = t_24;
if (!t_26) {
static const struct { int32_t len; char d[11]; } s_27 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_json_tree_Tree * t_28 = f_part_json_tree(v5, ((tn_str *)&s_27));
int32_t t_29 = t_28->f0;
t_26 = (t_29 != 5);
}
uint8_t t_30 = t_26;
if (!t_30) {
int32_t t_31 = v6->f0;
t_30 = (t_31 != 4);
}
uint8_t t_32 = t_30;
if (!t_32) {
tn_arr * t_33 = v6->f3;
int32_t t_34 = t_33->len;
t_32 = (t_34 == 0);
}
uint8_t t_35 = t_32;
if (!t_35) {
tn_arr * t_36 = v6->f3;
int32_t t_37 = t_36->len;
t_35 = (t_37 > 64);
}
uint8_t t_38 = t_35;
if (!t_38) {
static const struct { int32_t len; char d[7]; } s_39 = { 6, { 111,117,116,112,117,116,0 } };
uint8_t t_40 = f_is_text_json_tree(v5, ((tn_str *)&s_39));
t_38 = (!t_40);
}
if (t_38) {
static const struct { int32_t len; char d[25]; } s_41 = { 24, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[38]; } s_42 = { 37, { 39,32,104,97,115,32,105,110,118,97,108,105,100,32,112,97,114,97,109,101,116,101,114,115,47,110,111,100,101,115,47,111,117,116,112,117,116,0 } };
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v4, ((tn_str *)&s_42) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_44 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_44 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_44->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_44)->f0 = t_43;
#else
((V_ea9277c9_13 *)t_44)->f0 = t_43;
#endif
return t_44;
}
static const struct { int32_t len; char d[8]; } s_45 = { 7, { 114,101,116,117,114,110,115,0 } };
uint8_t t_46 = f_has_name_json_tree(v5, ((tn_str *)&s_45));
uint8_t t_47 = t_46;
if (t_47) {
static const struct { int32_t len; char d[7]; } s_48 = { 6, { 110,117,109,98,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_49 = { 4, { 98,111,111,108,0 } };
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 115,116,114,105,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_51 = { 4, { 118,101,99,50,0 } };
static const struct { int32_t len; char d[5]; } s_52 = { 4, { 118,101,99,51,0 } };
static const struct { int32_t len; char d[5]; } s_53 = { 4, { 118,101,99,52,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_54 = tn_arr_new(6, 8, 15418261783);
#else
tn_arr * t_54 = tn_arr_new(6, 4, 15418261783);
#endif
((tn_str * *)t_54->p)[0] = ((tn_str *)&s_48);
((tn_str * *)t_54->p)[1] = ((tn_str *)&s_49);
((tn_str * *)t_54->p)[2] = ((tn_str *)&s_50);
((tn_str * *)t_54->p)[3] = ((tn_str *)&s_51);
((tn_str * *)t_54->p)[4] = ((tn_str *)&s_52);
((tn_str * *)t_54->p)[5] = ((tn_str *)&s_53);
static const struct { int32_t len; char d[8]; } s_55 = { 7, { 114,101,116,117,114,110,115,0 } };
static const struct { int32_t len; char d[1]; } s_56 = { 0, { 0 } };
tn_str * t_57 = f_text_of_json_tree(v5, ((tn_str *)&s_55), ((tn_str *)&s_56));
uint8_t t_58 = tn_index_str(t_54, (int64_t)t_57) >= 0;
t_47 = (!t_58);
}
if (t_47) {
static const struct { int32_t len; char d[25]; } s_59 = { 24, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[30]; } s_60 = { 29, { 39,32,104,97,115,32,117,110,115,117,112,112,111,114,116,101,100,32,114,101,116,117,114,110,32,116,121,112,101,0 } };
tn_str * t_61 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_59), v4, ((tn_str *)&s_60) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_62->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_62)->f0 = t_61;
#else
((V_ea9277c9_13 *)t_62)->f0 = t_61;
#endif
return t_62;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_63 = tn_arr_new(0, 8, 15418261784);
#else
tn_arr * t_63 = tn_arr_new(0, 4, 15418261784);
#endif
v7 = t_63;
tn_arr * t_64 = v6->f3;
tn_arr * t_65 = t_64;
tn_side sv0; tn_side_enter(&sv0);
char *m_66 = tn_mark();
int64_t dr_67 = tn_del_in();
for (int64_t it_65 = 0; it_65 < t_65->len; it_65++) { tn_release(m_66); tn_del_round(dr_67);
v8 = ((S_json_tree_Tree * *)t_65->p)[it_65];
static const struct { int32_t len; char d[5]; } s_68 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
tn_str * t_70 = f_text_of_json_tree(v8, ((tn_str *)&s_68), ((tn_str *)&s_69));
v9 = t_70;
uint8_t t_71 = f_is_value_graph_values(v9);
if ((!t_71)) {
static const struct { int32_t len; char d[25]; } s_72 = { 24, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[27]; } s_73 = { 26, { 39,32,99,111,110,116,97,105,110,115,32,110,111,110,45,118,97,108,117,101,32,115,116,97,103,101,0 } };
tn_str * t_74 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_72), v4, ((tn_str *)&s_73) }, 3);
tn_str * t_75 = tn_keep_str(t_74, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_76 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_76 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_76->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_76)->f0 = t_75;
#else
((V_ea9277c9_13 *)t_76)->f0 = t_75;
#endif
tn_enum * t_77 = t_76;
tn_side_exit(&sv0);
tn_enum * t_78 = t_77;
tn_del_out(dr_67);
return t_78;
}
static const struct { int32_t len; char d[13]; } s_79 = { 12, { 70,117,110,99,116,105,111,110,67,97,108,108,0 } };
if (((uint8_t)tn_streq(v9, ((tn_str *)&s_79)))) {
static const struct { int32_t len; char d[11]; } s_80 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_81 = f_part_json_tree(v8, ((tn_str *)&s_80));
static const struct { int32_t len; char d[9]; } s_82 = { 8, { 102,117,110,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[9]; } s_83 = { 8, { 102,117,110,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[1]; } s_84 = { 0, { 0 } };
tn_str * t_85 = f_text_of_json_tree(v8, ((tn_str *)&s_83), ((tn_str *)&s_84));
tn_str * t_86 = f_text_of_json_tree(t_81, ((tn_str *)&s_82), t_85);
tn_str * t_87 = tn_keep_str(t_86, &sv0);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 8, &sv0);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow_in(v7, 4, &sv0);
#endif
((tn_str * *)v7->p)[v7->len++] = t_87;
}
}
tn_release(m_66); tn_del_round(dr_67);
tn_side_exit(&sv0); tn_del_out(dr_67);
tn_map * t_88 = v2->f1;
*(tn_arr * *)tn_map_put(t_88, (int64_t)v4, 1) = v7;
static const struct { int32_t len; char d[11]; } s_89 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_json_tree_Tree * t_90 = f_part_json_tree(v5, ((tn_str *)&s_89));
#if __SIZEOF_POINTER__ == 8
tn_arr * t_91 = tn_arr_new(0, 8, 15418261791);
tn_arr * t_92 = tn_arr_new(0, 8, 15418261791);
#else
tn_arr * t_91 = tn_arr_new(0, 4, 15418261791);
tn_arr * t_92 = tn_arr_new(0, 4, 15418261791);
#endif
S_json_tree_Tree * t_93 = f_object_json_tree(t_91, t_92);
S_graph_values_Common * t_94 = f_common(v0, v1);
tn_enum * t_95 = f_graph_graph_values(v6, t_90, t_93, t_94);
tn_enum * t_96 = t_95;
switch (t_96->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_c372f54f *)t_96)->f0;
#else
v10 = ((V_3644da71 *)t_96)->f0;
#endif
uint8_t t_97 = f_sound_graph_values(v10);
if ((!t_97)) {
static const struct { int32_t len; char d[1]; } s_98 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_99 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_99 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_99->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_99)->f0 = ((tn_str *)&s_98);
#else
((V_ea9277c9_13 *)t_99)->f0 = ((tn_str *)&s_98);
#endif
return t_99;
}
static const struct { int32_t len; char d[7]; } s_100 = { 6, { 111,117,116,112,117,116,0 } };
static const struct { int32_t len; char d[1]; } s_101 = { 0, { 0 } };
tn_str * t_102 = f_text_of_json_tree(v5, ((tn_str *)&s_100), ((tn_str *)&s_101));
int32_t t_103 = f_value_place(v10, t_102);
if ((t_103 < 0)) {
static const struct { int32_t len; char d[25]; } s_104 = { 24, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[31]; } s_105 = { 30, { 39,32,111,117,116,112,117,116,32,109,117,115,116,32,110,97,109,101,32,97,32,100,97,116,97,32,110,111,100,101,0 } };
tn_str * t_106 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_104), v4, ((tn_str *)&s_105) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_107 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_107 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_107->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_107)->f0 = t_106;
#else
((V_ea9277c9_13 *)t_107)->f0 = t_106;
#endif
return t_107;
}
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_108 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_109 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_109 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_109->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_109)->f0 = ((tn_str *)&s_108);
#else
((V_ea9277c9_13 *)t_109)->f0 = ((tn_str *)&s_108);
#endif
return t_109;
break;
}
default: __builtin_unreachable();
}
}

}

tn_arr * t_110 = v0->f2;
tn_arr * t_111 = t_110;
tn_side sv1; tn_side_enter_f(&sv1);
char *m_112 = tn_mark();
int64_t dr_113 = tn_del_in();
for (int64_t it_111 = 0; it_111 < t_111->len; it_111++) { tn_release(m_112); tn_del_round(dr_113); tn_side_round(&sv1);
v11 = ((tn_str * *)t_111->p)[it_111];
tn_ks = &sv1; tn_ksd = 1;
tn_enum * t_114 = f__visit_effect_graph(v2, v11);
tn_enum * t_115 = t_114;
switch (t_115->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_13 *)t_115)->f0;
#else
v12 = ((V_ea9277c9_13 *)t_115)->f0;
#endif
tn_str * t_116 = tn_keep_new(v12, &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_117 = tn_alloc_in(&sv1, sizeof(V_93a359bc_13));
#else
tn_enum * t_117 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_13));
#endif
t_117->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_117)->f0 = t_116;
#else
((V_ea9277c9_13 *)t_117)->f0 = t_116;
#endif
tn_enum * t_118 = t_117;
tn_side_exit(&sv1);
tn_enum * t_119 = t_118;
tn_del_out(dr_113);
return t_119;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_112); tn_del_round(dr_113); tn_side_round(&sv1);
tn_side_exit(&sv1); tn_del_out(dr_113);
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__checked_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1, tn_arr * v2, S_json_tree_Tree * v3) {
tn_str * v4;
tn_str * v5;
S_json_tree_Tree * v6;
tn_str * v7;
int32_t v8;
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_text_of_json_tree(v0, ((tn_str *)&s_1), ((tn_str *)&s_2));
v4 = t_3;
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_5 = { 0, { 0 } };
tn_str * t_6 = f_text_of_json_tree(v0, ((tn_str *)&s_4), ((tn_str *)&s_5));
v5 = t_6;
uint8_t t_7 = f__is_stage(v5);
uint8_t t_8 = (!t_7);
if (t_8) {
uint8_t t_9 = f_is_value_graph_values(v5);
t_8 = (!t_9);
}
if (t_8) {
static const struct { int32_t len; char d[34]; } s_10 = { 33, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,110,111,100,101,32,116,121,112,101,32,39,0 } };
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 39,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 39,0 } };
tn_str * t_13 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v5, ((tn_str *)&s_11), v4, ((tn_str *)&s_12) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_50 *)t_14)->f0 = t_13;
#endif
return t_14;
}
static const struct { int32_t len; char d[11]; } s_15 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v0, ((tn_str *)&s_15));
v6 = t_16;
static const struct { int32_t len; char d[11]; } s_17 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
uint8_t t_18 = f_has_name_json_tree(v0, ((tn_str *)&s_17));
uint8_t t_19 = t_18;
if (t_19) {
int32_t t_20 = v6->f0;
t_19 = (t_20 != 5);
}
if (t_19) {
static const struct { int32_t len; char d[30]; } s_21 = { 29, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,112,114,111,112,101,114,116,105,101,115,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[20]; } s_22 = { 19, { 39,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_str * t_23 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_21), v4, ((tn_str *)&s_22) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_24 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_24 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_24->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_24)->f0 = t_23;
#else
((V_ea9277c9_50 *)t_24)->f0 = t_23;
#endif
return t_24;
}
static const struct { int32_t len; char d[9]; } s_25 = { 8, { 112,111,115,105,116,105,111,110,0 } };
uint8_t t_26 = f_has_name_json_tree(v0, ((tn_str *)&s_25));
uint8_t t_27 = t_26;
if (t_27) {
static const struct { int32_t len; char d[9]; } s_28 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_json_tree_Tree * t_29 = f_part_json_tree(v0, ((tn_str *)&s_28));
uint8_t t_30 = f_is_position(t_29);
t_27 = (!t_30);
}
if (t_27) {
static const struct { int32_t len; char d[41]; } s_31 = { 40, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,105,110,118,97,108,105,100,32,110,111,100,101,32,112,111,115,105,116,105,111,110,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_32 = { 1, { 39,0 } };
tn_str * t_33 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_31), v4, ((tn_str *)&s_32) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_34 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_34 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_34->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_34)->f0 = t_33;
#else
((V_ea9277c9_50 *)t_34)->f0 = t_33;
#endif
return t_34;
}
static const struct { int32_t len; char d[18]; } s_35 = { 17, { 73,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,0 } };
uint8_t t_36 = ((uint8_t)!tn_streq(v5, ((tn_str *)&s_35)));
if (t_36) {
static const struct { int32_t len; char d[14]; } s_37 = { 13, { 68,97,116,97,73,110,116,101,114,102,97,99,101,0 } };
t_36 = ((uint8_t)!tn_streq(v5, ((tn_str *)&s_37)));
}
if (t_36) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_929f09d7));
#endif
t_38->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_38)->f0 = v0;
#else
((V_929f09d7 *)t_38)->f0 = v0;
#endif
return t_38;
}
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[5]; } s_40 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_41 = { 0, { 0 } };
tn_str * t_42 = f_text_of_json_tree(v0, ((tn_str *)&s_40), ((tn_str *)&s_41));
tn_str * t_43 = f_text_of_json_tree(v6, ((tn_str *)&s_39), t_42);
v7 = t_43;
int32_t t_44 = f_place_json_tree(v1, v7);
v8 = t_44;
if ((v8 < 0)) {
static const struct { int32_t len; char d[51]; } s_45 = { 50, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,117,110,116,105,109,101,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 39,0 } };
tn_str * t_47 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_45), v7, ((tn_str *)&s_46) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_48 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_48 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_48->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_48)->f0 = t_47;
#else
((V_ea9277c9_50 *)t_48)->f0 = t_47;
#endif
return t_48;
}
static const struct { int32_t len; char d[14]; } s_49 = { 13, { 68,97,116,97,73,110,116,101,114,102,97,99,101,0 } };
uint8_t t_50 = ((uint8_t)tn_streq(v5, ((tn_str *)&s_49)));
if (t_50) {
uint8_t t_51 = f_has_name_json_tree(v3, v7);
t_50 = (!t_51);
}
if (t_50) {
static const struct { int32_t len; char d[35]; } s_52 = { 34, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,68,97,116,97,73,110,116,101,114,102,97,99,101,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[46]; } s_53 = { 45, { 39,32,110,101,101,100,115,32,100,101,99,108,97,114,101,100,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,32,98,105,110,100,105,110,103,32,102,111,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 39,0 } };
tn_str * t_55 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_52), v4, ((tn_str *)&s_53), v7, ((tn_str *)&s_54) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_56 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_56 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_56->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_56)->f0 = t_55;
#else
((V_ea9277c9_50 *)t_56)->f0 = t_55;
#endif
return t_56;
}
static const struct { int32_t len; char d[5]; } s_57 = { 4, { 115,108,111,116,0 } };
uint8_t t_58 = f_has_name_json_tree(v6, ((tn_str *)&s_57));
uint8_t t_59 = t_58;
if (t_59) {
static const struct { int32_t len; char d[5]; } s_60 = { 4, { 115,108,111,116,0 } };
int32_t t_61 = f_whole_of(v6, ((tn_str *)&s_60), (-1));
int64_t t_62 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261814, t_62, v2->len);
int32_t t_63 = ((S_graph_inputs_Input *)v2->p)[t_62].f0;
t_59 = (t_61 != t_63);
}
if (t_59) {
static const struct { int32_t len; char d[61]; } s_64 = { 60, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,115,108,111,116,32,109,105,115,109,97,116,99,104,32,102,111,114,32,114,117,110,116,105,109,101,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_65 = { 1, { 39,0 } };
tn_str * t_66 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), v7, ((tn_str *)&s_65) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_67 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_67 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_67->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_67)->f0 = t_66;
#else
((V_ea9277c9_50 *)t_67)->f0 = t_66;
#endif
return t_67;
}
static const struct { int32_t len; char d[11]; } s_68 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_69;
int32_t t_70 = v6->f0;
uint8_t t_71 = (t_70 == 5);
switch (t_71) {
case INT64_C(1):
{
t_69 = v6;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_72 = tn_arr_new(0, 8, 15418261815);
tn_arr * t_73 = tn_arr_new(0, 8, 15418261815);
#else
tn_arr * t_72 = tn_arr_new(0, 4, 15418261815);
tn_arr * t_73 = tn_arr_new(0, 4, 15418261815);
#endif
S_json_tree_Tree * t_74 = f_object_json_tree(t_72, t_73);
t_69 = t_74;
break;
}
}
static const struct { int32_t len; char d[5]; } s_75 = { 4, { 115,108,111,116,0 } };
int64_t t_76 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261815, t_76, v2->len);
int32_t t_77 = ((S_graph_inputs_Input *)v2->p)[t_76].f0;
tn_str * t_78 = tn_str_int(t_77);
S_json_tree_Tree * t_79 = f_literal_json_tree(t_78);
S_json_tree_Tree * t_80 = f_with_json_tree(t_69, ((tn_str *)&s_75), t_79);
S_json_tree_Tree * t_81 = f_with_json_tree(v0, ((tn_str *)&s_68), t_80);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_82 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_82 = tn_alloc(sizeof(V_929f09d7));
#endif
t_82->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_82)->f0 = t_81;
#else
((V_929f09d7 *)t_82)->f0 = t_81;
#endif
return t_82;
}
static tn_enum * f__connected(S_json_tree_Tree * v0, tn_map * v1, tn_arr * v2) {
tn_arr * v3;
tn_map * v4;
S_json_tree_Tree * v5;
tn_str * v6;
tn_str * v7;
tn_str * v8;
uint8_t v9;
tn_str * v10;
S_json_tree_Tree * v11;
S_json_tree_Tree * v12;
S_json_tree_Tree * v13;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15418261820);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15418261820);
#endif
v3 = t_1;
tn_map * t_2 = tn_map_new(0);
v4 = t_2;
tn_arr * t_3 = v0->f3;
tn_arr * t_4 = t_3;
for (int64_t it_4 = 0; it_4 < t_4->len; it_4++) {
v5 = ((S_json_tree_Tree * *)t_4->p)[it_4];
static const struct { int32_t len; char d[5]; } s_5 = { 4, { 102,114,111,109,0 } };
uint8_t t_6 = f_is_text_json_tree(v5, ((tn_str *)&s_5));
uint8_t t_7 = (!t_6);
if (!t_7) {
static const struct { int32_t len; char d[3]; } s_8 = { 2, { 116,111,0 } };
uint8_t t_9 = f_is_text_json_tree(v5, ((tn_str *)&s_8));
t_7 = (!t_9);
}
if (t_7) {
static const struct { int32_t len; char d[44]; } s_10 = { 43, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,108,105,110,107,32,109,117,115,116,32,104,97,118,101,32,115,116,114,105,110,103,32,102,114,111,109,47,116,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_11)->f0 = ((tn_str *)&s_10);
#else
((V_ea9277c9_275 *)t_11)->f0 = ((tn_str *)&s_10);
#endif
return t_11;
}
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 102,114,111,109,0 } };
static const struct { int32_t len; char d[1]; } s_13 = { 0, { 0 } };
tn_str * t_14 = f_text_of_json_tree(v5, ((tn_str *)&s_12), ((tn_str *)&s_13));
v6 = t_14;
static const struct { int32_t len; char d[3]; } s_15 = { 2, { 116,111,0 } };
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
tn_str * t_17 = f_text_of_json_tree(v5, ((tn_str *)&s_15), ((tn_str *)&s_16));
v7 = t_17;
uint8_t t_18 = tn_map_find(v1, (int64_t)v6, 1) != 0;
uint8_t t_19 = (!t_18);
if (!t_19) {
uint8_t t_20 = tn_map_find(v1, (int64_t)v7, 1) != 0;
t_19 = (!t_20);
}
uint8_t t_21 = t_19;
if (!t_21) {
t_21 = ((uint8_t)tn_streq(v6, v7));
}
if (t_21) {
static const struct { int32_t len; char d[35]; } s_22 = { 34, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,105,110,118,97,108,105,100,32,103,114,97,112,104,32,108,105,110,107,32,39,0 } };
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 39,32,45,62,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_24 = { 1, { 39,0 } };
tn_str * t_25 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), v6, ((tn_str *)&s_23), v7, ((tn_str *)&s_24) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_26)->f0 = t_25;
#else
((V_ea9277c9_275 *)t_26)->f0 = t_25;
#endif
return t_26;
}
tn_arr * t_27 = v5->f2;
tn_arr * t_28 = t_27;
int32_t t_29 = t_28->len;
char *m_30 = tn_mark();
int64_t dr_31 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_29; it_28++) { tn_release(m_30); tn_del_round(dr_31);
v8 = ((tn_str * *)t_28->p)[it_28];
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 102,114,111,109,0 } };
static const struct { int32_t len; char d[3]; } s_33 = { 2, { 116,111,0 } };
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 116,111,80,111,114,116,0 } };
static const struct { int32_t len; char d[9]; } s_35 = { 8, { 102,114,111,109,80,111,114,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_36 = tn_arr_new(4, 8, 15418261828);
#else
tn_arr * t_36 = tn_arr_new(4, 4, 15418261828);
#endif
((tn_str * *)t_36->p)[0] = ((tn_str *)&s_32);
((tn_str * *)t_36->p)[1] = ((tn_str *)&s_33);
((tn_str * *)t_36->p)[2] = ((tn_str *)&s_34);
((tn_str * *)t_36->p)[3] = ((tn_str *)&s_35);
uint8_t t_37 = tn_index_str(t_36, (int64_t)v8) >= 0;
if ((!t_37)) {
static const struct { int32_t len; char d[33]; } s_38 = { 32, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,108,105,110,107,32,107,101,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_39 = { 1, { 39,0 } };
tn_str * t_40 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_38), v8, ((tn_str *)&s_39) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_41 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_41 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_41->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_41)->f0 = t_40;
#else
((V_ea9277c9_275 *)t_41)->f0 = t_40;
#endif
tn_enum * t_42 = t_41;
tn_del_out(dr_31);
return t_42;
}
}
tn_release(m_30); tn_del_round(dr_31);
 tn_del_out(dr_31);
int32_t t_43 = *(int32_t *)tn_map_at(v1, (int64_t)v6, 1, 15418261830);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261830, t_44, v2->len);
S_json_tree_Tree * t_45 = ((S_json_tree_Tree * *)v2->p)[t_44];
static const struct { int32_t len; char d[5]; } s_46 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_47 = { 0, { 0 } };
tn_str * t_48 = f_text_of_json_tree(t_45, ((tn_str *)&s_46), ((tn_str *)&s_47));
uint8_t t_49 = f_is_value_graph_values(t_48);
v9 = t_49;
static const struct { int32_t len; char d[7]; } s_50 = { 6, { 116,111,80,111,114,116,0 } };
uint8_t t_51 = f_has_name_json_tree(v5, ((tn_str *)&s_50));
if ((!t_51)) {
static const struct { int32_t len; char d[9]; } s_52 = { 8, { 102,114,111,109,80,111,114,116,0 } };
uint8_t t_53 = f_has_name_json_tree(v5, ((tn_str *)&s_52));
if (t_53) {
static const struct { int32_t len; char d[53]; } s_54 = { 52, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,101,120,101,99,117,116,105,111,110,32,108,105,110,107,32,99,97,110,110,111,116,32,100,101,99,108,97,114,101,32,102,114,111,109,80,111,114,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_55 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_55 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_55->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_55)->f0 = ((tn_str *)&s_54);
#else
((V_ea9277c9_275 *)t_55)->f0 = ((tn_str *)&s_54);
#endif
return t_55;
}
uint8_t t_56 = v9;
if (!t_56) {
int32_t t_57 = *(int32_t *)tn_map_at(v1, (int64_t)v7, 1, 15418261833);
int64_t t_58 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261833, t_58, v2->len);
S_json_tree_Tree * t_59 = ((S_json_tree_Tree * *)v2->p)[t_58];
static const struct { int32_t len; char d[5]; } s_60 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_61 = { 0, { 0 } };
tn_str * t_62 = f_text_of_json_tree(t_59, ((tn_str *)&s_60), ((tn_str *)&s_61));
uint8_t t_63 = f_is_value_graph_values(t_62);
t_56 = t_63;
}
if (t_56) {
static const struct { int32_t len; char d[42]; } s_64 = { 41, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,100,97,116,97,45,110,111,100,101,32,108,105,110,107,115,32,110,101,101,100,32,116,111,80,111,114,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_65 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_65 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_65->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_65)->f0 = ((tn_str *)&s_64);
#else
((V_ea9277c9_275 *)t_65)->f0 = ((tn_str *)&s_64);
#endif
return t_65;
}
static const struct { int32_t len; char d[5]; } s_66 = { 4, { 102,114,111,109,0 } };
static const struct { int32_t len; char d[3]; } s_67 = { 2, { 116,111,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_68 = tn_arr_new(2, 8, 15418261834);
#else
tn_arr * t_68 = tn_arr_new(2, 4, 15418261834);
#endif
((tn_str * *)t_68->p)[0] = ((tn_str *)&s_66);
((tn_str * *)t_68->p)[1] = ((tn_str *)&s_67);
S_json_tree_Tree * t_69 = f_text_json_tree(v6);
S_json_tree_Tree * t_70 = f_text_json_tree(v7);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_71 = tn_arr_new(2, 8, 15418261834);
#else
tn_arr * t_71 = tn_arr_new(2, 4, 15418261834);
#endif
((S_json_tree_Tree * *)t_71->p)[0] = t_69;
((S_json_tree_Tree * *)t_71->p)[1] = t_70;
S_json_tree_Tree * t_72 = f_object_json_tree(t_68, t_71);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
#else
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 4);
#endif
((S_json_tree_Tree * *)v3->p)[v3->len++] = t_72;
continue;
}
static const struct { int32_t len; char d[7]; } s_73 = { 6, { 116,111,80,111,114,116,0 } };
static const struct { int32_t len; char d[1]; } s_74 = { 0, { 0 } };
tn_str * t_75 = f_text_of_json_tree(v5, ((tn_str *)&s_73), ((tn_str *)&s_74));
v10 = t_75;
if ((!v9)) {
static const struct { int32_t len; char d[49]; } s_76 = { 48, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,100,97,116,97,32,115,111,117,114,99,101,32,109,117,115,116,32,98,101,32,97,32,118,97,108,117,101,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_77 = { 1, { 39,0 } };
tn_str * t_78 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_76), v6, ((tn_str *)&s_77) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_79 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_79 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_79->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_79)->f0 = t_78;
#else
((V_ea9277c9_275 *)t_79)->f0 = t_78;
#endif
return t_79;
}
static const struct { int32_t len; char d[2]; } s_80 = { 1, { 46,0 } };
tn_str * t_81 = tn_concat_n((tn_str *[]){ v7, ((tn_str *)&s_80), v10 }, 3);
uint8_t t_82 = tn_map_find(v4, (int64_t)t_81, 1) != 0;
if (t_82) {
static const struct { int32_t len; char d[36]; } s_83 = { 35, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,100,117,112,108,105,99,97,116,101,32,119,114,105,116,101,114,32,116,111,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_84 = { 1, { 46,0 } };
static const struct { int32_t len; char d[2]; } s_85 = { 1, { 39,0 } };
tn_str * t_86 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_83), v7, ((tn_str *)&s_84), v10, ((tn_str *)&s_85) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_87 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_87 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_87->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_87)->f0 = t_86;
#else
((V_ea9277c9_275 *)t_87)->f0 = t_86;
#endif
return t_87;
}
static const struct { int32_t len; char d[2]; } s_88 = { 1, { 46,0 } };
tn_str * t_89 = tn_concat_n((tn_str *[]){ v7, ((tn_str *)&s_88), v10 }, 3);
*(uint8_t *)tn_map_put(v4, (int64_t)t_89, 1) = 1;
static const struct { int32_t len; char d[9]; } s_90 = { 8, { 102,114,111,109,80,111,114,116,0 } };
uint8_t t_91 = f_has_name_json_tree(v5, ((tn_str *)&s_90));
uint8_t t_92 = t_91;
if (t_92) {
static const struct { int32_t len; char d[9]; } s_93 = { 8, { 102,114,111,109,80,111,114,116,0 } };
static const struct { int32_t len; char d[1]; } s_94 = { 0, { 0 } };
tn_str * t_95 = f_text_of_json_tree(v5, ((tn_str *)&s_93), ((tn_str *)&s_94));
static const struct { int32_t len; char d[6]; } s_96 = { 5, { 118,97,108,117,101,0 } };
t_92 = ((uint8_t)!tn_streq(t_95, ((tn_str *)&s_96)));
}
if (t_92) {
static const struct { int32_t len; char d[55]; } s_97 = { 54, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,118,97,108,117,101,32,110,111,100,101,115,32,101,120,112,111,115,101,32,111,110,108,121,32,116,104,101,32,118,97,108,117,101,32,111,117,116,112,117,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_98 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_98 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_98->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_98)->f0 = ((tn_str *)&s_97);
#else
((V_ea9277c9_275 *)t_98)->f0 = ((tn_str *)&s_97);
#endif
return t_98;
}
int32_t t_99 = *(int32_t *)tn_map_at(v1, (int64_t)v7, 1, 15418261842);
int64_t t_100 = (int64_t)t_99;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261842, t_100, v2->len);
S_json_tree_Tree * t_101 = ((S_json_tree_Tree * *)v2->p)[t_100];
v11 = t_101;
static const struct { int32_t len; char d[11]; } s_102 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_103 = f_part_json_tree(v11, ((tn_str *)&s_102));
v12 = t_103;
S_json_tree_Tree * t_104;
int32_t t_105 = v12->f0;
uint8_t t_106 = (t_105 == 5);
switch (t_106) {
case INT64_C(1):
{
t_104 = v12;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_107 = tn_arr_new(0, 8, 15418261844);
tn_arr * t_108 = tn_arr_new(0, 8, 15418261844);
#else
tn_arr * t_107 = tn_arr_new(0, 4, 15418261844);
tn_arr * t_108 = tn_arr_new(0, 4, 15418261844);
#endif
S_json_tree_Tree * t_109 = f_object_json_tree(t_107, t_108);
t_104 = t_109;
break;
}
}
static const struct { int32_t len; char d[6]; } s_110 = { 5, { 36,110,111,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_111 = tn_arr_new(1, 8, 15418261844);
#else
tn_arr * t_111 = tn_arr_new(1, 4, 15418261844);
#endif
((tn_str * *)t_111->p)[0] = ((tn_str *)&s_110);
S_json_tree_Tree * t_112 = f_text_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_113 = tn_arr_new(1, 8, 15418261844);
#else
tn_arr * t_113 = tn_arr_new(1, 4, 15418261844);
#endif
((S_json_tree_Tree * *)t_113->p)[0] = t_112;
S_json_tree_Tree * t_114 = f_object_json_tree(t_111, t_113);
tn_enum * t_115 = f_placed_effect_graph(t_104, v10, t_114);
tn_enum * t_116 = t_115;
switch (t_116->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_d67427f5_2 *)t_116)->f0;
#else
v13 = ((V_929f09d7_2 *)t_116)->f0;
#endif
int32_t t_117 = *(int32_t *)tn_map_at(v1, (int64_t)v7, 1, 15418261845);
int64_t t_118 = (int64_t)t_117;
static const struct { int32_t len; char d[11]; } s_119 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_120 = f_with_json_tree(v11, ((tn_str *)&s_119), v13);
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v2->len, 0)) tn_panic(1, 15418261845, t_118, v2->len);
((S_json_tree_Tree * *)v2->p)[t_118] = t_120;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[40]; } s_121 = { 39, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,105,110,118,97,108,105,100,32,100,97,116,97,32,105,110,112,117,116,32,112,97,116,104,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_122 = { 1, { 46,0 } };
static const struct { int32_t len; char d[2]; } s_123 = { 1, { 39,0 } };
tn_str * t_124 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_121), v7, ((tn_str *)&s_122), v10, ((tn_str *)&s_123) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_125 = tn_alloc(sizeof(V_93a359bc_275));
#else
tn_enum * t_125 = tn_alloc(sizeof(V_ea9277c9_275));
#endif
t_125->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_275 *)t_125)->f0 = t_124;
#else
((V_ea9277c9_275 *)t_125)->f0 = t_124;
#endif
return t_125;
break;
}
default: __builtin_unreachable();
}
}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_126 = tn_alloc(sizeof(V_caa9cd69_69));
#else
tn_enum * t_126 = tn_alloc(sizeof(V_9cbc26ad_69));
#endif
t_126->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_69 *)t_126)->f0 = v3;
#else
((V_9cbc26ad_69 *)t_126)->f0 = v3;
#endif
return t_126;
}
static tn_enum * f__stage_effect_graph(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_map * v2, tn_arr * v3) {
tn_str * v4;
S_json_tree_Tree * v5;
tn_str * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_str * v9;
S_json_tree_Tree * v10;
static const struct { int32_t len; char d[5]; } s_1 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_text_of_json_tree(v1, ((tn_str *)&s_1), ((tn_str *)&s_2));
v4 = t_3;
static const struct { int32_t len; char d[11]; } s_4 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_5 = f_part_json_tree(v1, ((tn_str *)&s_4));
v5 = t_5;
int32_t t_6 = v5->f0;
if ((t_6 != 5)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(0, 8, 15418261857);
tn_arr * t_8 = tn_arr_new(0, 8, 15418261857);
#else
tn_arr * t_7 = tn_arr_new(0, 4, 15418261857);
tn_arr * t_8 = tn_arr_new(0, 4, 15418261857);
#endif
S_json_tree_Tree * t_9 = f_object_json_tree(t_7, t_8);
v5 = t_9;
}
static const struct { int32_t len; char d[22]; } s_10 = { 21, { 80,97,114,116,105,99,108,101,80,114,111,103,114,97,109,77,111,100,117,108,101,0 } };
uint8_t t_11 = ((uint8_t)tn_streq(v4, ((tn_str *)&s_10)));
if (t_11) {
static const struct { int32_t len; char d[11]; } s_12 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
uint8_t t_13 = f_has_name_json_tree(v1, ((tn_str *)&s_12));
t_11 = t_13;
}
if (t_11) {
S_json_tree_Tree * t_14;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15418261859);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15418261859);
#endif
tn_enum * t_16 = f__formula_effect_graph(v5, v2, v3, t_15, 0);
tn_enum * t_17 = t_16;
switch (t_17->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5 *)t_17)->f0;
#else
v7 = ((V_929f09d7 *)t_17)->f0;
#endif
t_14 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_50 *)t_17)->f0;
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_50 *)t_17)->f0;
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_18)->f0 = v6;
#else
((V_ea9277c9_50 *)t_18)->f0 = v6;
#endif
return t_18;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_14;
static const struct { int32_t len; char d[8]; } s_19 = { 7, { 118,101,114,115,105,111,110,0 } };
int32_t t_20 = f_whole_of(v5, ((tn_str *)&s_19), 0);
if ((t_20 != 1)) {
static const struct { int32_t len; char d[55]; } s_21 = { 54, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,80,97,114,116,105,99,108,101,80,114,111,103,114,97,109,77,111,100,117,108,101,32,114,101,113,117,105,114,101,115,32,118,101,114,115,105,111,110,32,49,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = ((tn_str *)&s_21);
#else
((V_ea9277c9_50 *)t_22)->f0 = ((tn_str *)&s_21);
#endif
return t_22;
}
}
tn_enum * t_23 = f_resolved_graph_values(v0, v5);
tn_enum * t_24 = t_23;
switch (t_24->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_24)->f0;
#else
v8 = ((V_929f09d7_2 *)t_24)->f0;
#endif
v5 = v8;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_25 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_26 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_26 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_26->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_26)->f0 = ((tn_str *)&s_25);
#else
((V_ea9277c9_50 *)t_26)->f0 = ((tn_str *)&s_25);
#endif
return t_26;
break;
}
default: __builtin_unreachable();
}
tn_str * t_27 = f__module_effect_graph(v4);
v9 = t_27;
static const struct { int32_t len; char d[17]; } s_28 = { 16, { 83,117,98,69,109,105,116,116,101,114,77,111,100,117,108,101,0 } };
if (((uint8_t)tn_streq(v4, ((tn_str *)&s_28)))) {
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 105,116,101,109,115,0 } };
S_json_tree_Tree * t_30 = f_part_json_tree(v5, ((tn_str *)&s_29));
int32_t t_31 = t_30->f0;
if ((t_31 != 4)) {
static const struct { int32_t len; char d[60]; } s_32 = { 59, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,83,117,98,69,109,105,116,116,101,114,77,111,100,117,108,101,32,110,101,101,100,115,32,112,114,111,112,101,114,116,105,101,115,46,105,116,101,109,115,32,97,114,114,97,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_33 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_33->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_33)->f0 = ((tn_str *)&s_32);
#else
((V_ea9277c9_50 *)t_33)->f0 = ((tn_str *)&s_32);
#endif
return t_33;
}
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 105,116,101,109,115,0 } };
S_json_tree_Tree * t_35 = f_part_json_tree(v5, ((tn_str *)&s_34));
v5 = t_35;
}
static const struct { int32_t len; char d[1]; } s_36 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v9, ((tn_str *)&s_36)))) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_37 = tn_arr_new(1, 8, 15418261868);
#else
tn_arr * t_37 = tn_arr_new(1, 4, 15418261868);
#endif
((tn_str * *)t_37->p)[0] = v9;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_38 = tn_arr_new(1, 8, 15418261868);
#else
tn_arr * t_38 = tn_arr_new(1, 4, 15418261868);
#endif
((S_json_tree_Tree * *)t_38->p)[0] = v5;
S_json_tree_Tree * t_39 = f_object_json_tree(t_37, t_38);
v5 = t_39;
}
static const struct { int32_t len; char d[3]; } s_40 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[5]; } s_41 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[11]; } s_42 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_43 = tn_arr_new(3, 8, 15418261869);
#else
tn_arr * t_43 = tn_arr_new(3, 4, 15418261869);
#endif
((tn_str * *)t_43->p)[0] = ((tn_str *)&s_40);
((tn_str * *)t_43->p)[1] = ((tn_str *)&s_41);
((tn_str * *)t_43->p)[2] = ((tn_str *)&s_42);
static const struct { int32_t len; char d[3]; } s_44 = { 2, { 105,100,0 } };
S_json_tree_Tree * t_45 = f_part_json_tree(v1, ((tn_str *)&s_44));
tn_str * t_46;
uint8_t t_47 = f__on_way(v4);
uint8_t t_48 = t_47;
switch (t_48) {
case INT64_C(1):
{
t_46 = v4;
break;
}
default: {
static const struct { int32_t len; char d[7]; } s_49 = { 6, { 85,112,100,97,116,101,0 } };
t_46 = ((tn_str *)&s_49);
break;
}
}
S_json_tree_Tree * t_50 = f_text_json_tree(t_46);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_51 = tn_arr_new(3, 8, 15418261869);
#else
tn_arr * t_51 = tn_arr_new(3, 4, 15418261869);
#endif
((S_json_tree_Tree * *)t_51->p)[0] = t_45;
((S_json_tree_Tree * *)t_51->p)[1] = t_50;
((S_json_tree_Tree * *)t_51->p)[2] = v5;
S_json_tree_Tree * t_52 = f_object_json_tree(t_43, t_51);
v10 = t_52;
tn_enum * t_53;
static const struct { int32_t len; char d[9]; } s_54 = { 8, { 112,111,115,105,116,105,111,110,0 } };
uint8_t t_55 = f_has_name_json_tree(v1, ((tn_str *)&s_54));
uint8_t t_56 = t_55;
switch (t_56) {
case INT64_C(1):
{
static const struct { int32_t len; char d[9]; } s_57 = { 8, { 112,111,115,105,116,105,111,110,0 } };
static const struct { int32_t len; char d[9]; } s_58 = { 8, { 112,111,115,105,116,105,111,110,0 } };
S_json_tree_Tree * t_59 = f_part_json_tree(v1, ((tn_str *)&s_58));
S_json_tree_Tree * t_60 = f_with_json_tree(v10, ((tn_str *)&s_57), t_59);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_61 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_61 = tn_alloc(sizeof(V_929f09d7));
#endif
t_61->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_61)->f0 = t_60;
#else
((V_929f09d7 *)t_61)->f0 = t_60;
#endif
t_53 = t_61;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_929f09d7));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_62)->f0 = v10;
#else
((V_929f09d7 *)t_62)->f0 = v10;
#endif
t_53 = t_62;
break;
}
}
return t_53;
}
static tn_enum * f__second_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1, tn_arr * v2) {
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
tn_str * v6;
tn_arr * v7;
tn_arr * v8;
tn_str * v9;
tn_arr * v10;
S_json_tree_Tree * v11;
S_json_tree_Tree * v12;
S_json_tree_Tree * v13;
S_json_tree_Tree * v14;
tn_str * v15;
tn_map * v16;
tn_arr * v17;
S_json_tree_Tree * v18;
tn_str * v19;
S_json_tree_Tree * v20;
tn_str * v21;
tn_arr * v22;
tn_arr * v23;
tn_arr * v24;
S_graph_values_Graph * v25;
S_json_tree_Tree * v26;
tn_str * v27;
S_json_tree_Tree * v28;
S_json_tree_Tree * v29;
S_json_tree_Tree * v30;
S_json_tree_Tree * v31;
tn_arr * t_1 = v0->f2;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v3 = ((tn_str * *)t_2->p)[it_2];
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 118,101,114,115,105,111,110,0 } };
static const struct { int32_t len; char d[11]; } s_7 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
static const struct { int32_t len; char d[6]; } s_8 = { 5, { 110,111,100,101,115,0 } };
static const struct { int32_t len; char d[6]; } s_9 = { 5, { 108,105,110,107,115,0 } };
static const struct { int32_t len; char d[8]; } s_10 = { 7, { 111,117,116,112,117,116,115,0 } };
static const struct { int32_t len; char d[12]; } s_11 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
static const struct { int32_t len; char d[9]; } s_12 = { 8, { 109,101,116,97,100,97,116,97,0 } };
static const struct { int32_t len; char d[12]; } s_13 = { 11, { 100,101,115,99,114,105,112,116,105,111,110,0 } };
static const struct { int32_t len; char d[10]; } s_14 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
static const struct { int32_t len; char d[19]; } s_15 = { 18, { 105,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,115,0 } };
static const struct { int32_t len; char d[15]; } s_16 = { 14, { 100,97,116,97,73,110,116,101,114,102,97,99,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_17 = tn_arr_new(11, 8, 15418261876);
#else
tn_arr * t_17 = tn_arr_new(11, 4, 15418261876);
#endif
((tn_str * *)t_17->p)[0] = ((tn_str *)&s_6);
((tn_str * *)t_17->p)[1] = ((tn_str *)&s_7);
((tn_str * *)t_17->p)[2] = ((tn_str *)&s_8);
((tn_str * *)t_17->p)[3] = ((tn_str *)&s_9);
((tn_str * *)t_17->p)[4] = ((tn_str *)&s_10);
((tn_str * *)t_17->p)[5] = ((tn_str *)&s_11);
((tn_str * *)t_17->p)[6] = ((tn_str *)&s_12);
((tn_str * *)t_17->p)[7] = ((tn_str *)&s_13);
((tn_str * *)t_17->p)[8] = ((tn_str *)&s_14);
((tn_str * *)t_17->p)[9] = ((tn_str *)&s_15);
((tn_str * *)t_17->p)[10] = ((tn_str *)&s_16);
uint8_t t_18 = tn_index_str(t_17, (int64_t)v3) >= 0;
if ((!t_18)) {
static const struct { int32_t len; char d[33]; } s_19 = { 32, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,117,110,107,110,111,119,110,32,114,111,111,116,32,107,101,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_20 = { 1, { 39,0 } };
tn_str * t_21 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_19), v3, ((tn_str *)&s_20) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_22)->f0 = t_21;
#else
((V_ea9277c9_50 *)t_22)->f0 = t_21;
#endif
tn_enum * t_23 = t_22;
tn_del_out(dr_5);
return t_23;
}
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
static const struct { int32_t len; char d[19]; } s_24 = { 18, { 105,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,115,0 } };
S_json_tree_Tree * t_25 = f_part_json_tree(v0, ((tn_str *)&s_24));
v4 = t_25;
static const struct { int32_t len; char d[15]; } s_26 = { 14, { 100,97,116,97,73,110,116,101,114,102,97,99,101,115,0 } };
S_json_tree_Tree * t_27 = f_part_json_tree(v0, ((tn_str *)&s_26));
v5 = t_27;
tn_arr * t_28;
tn_enum * t_29 = f_inputs(v4);
tn_enum * t_30 = t_29;
switch (t_30->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_caa9cd69_35 *)t_30)->f0;
#else
v7 = ((V_9cbc26ad_35 *)t_30)->f0;
#endif
t_28 = v7;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_67 *)t_30)->f0;
tn_enum * t_31 = tn_alloc(sizeof(V_93a359bc_50));
#else
v6 = ((V_ea9277c9_67 *)t_30)->f0;
tn_enum * t_31 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_31)->f0 = v6;
#else
((V_ea9277c9_50 *)t_31)->f0 = v6;
#endif
return t_31;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_28;
tn_arr * t_32 = v4->f2;
tn_enum * t_33 = f_sources_graph_inputs(v5, t_32, v8);
tn_enum * t_34 = t_33;
switch (t_34->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_caa9cd69_36 *)t_34)->f0;
break;
}
case INT64_C(1):
{
v9 = ((V_93a359bc_68 *)t_34)->f0;
tn_enum * t_35 = tn_alloc(sizeof(V_93a359bc_50));
#else
v10 = ((V_9cbc26ad_36 *)t_34)->f0;
break;
}
case INT64_C(1):
{
v9 = ((V_ea9277c9_68 *)t_34)->f0;
tn_enum * t_35 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_35->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_35)->f0 = v9;
#else
((V_ea9277c9_50 *)t_35)->f0 = v9;
#endif
return t_35;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[6]; } s_36 = { 5, { 110,111,100,101,115,0 } };
S_json_tree_Tree * t_37 = f_part_json_tree(v0, ((tn_str *)&s_36));
v11 = t_37;
static const struct { int32_t len; char d[6]; } s_38 = { 5, { 108,105,110,107,115,0 } };
S_json_tree_Tree * t_39 = f_part_json_tree(v0, ((tn_str *)&s_38));
v12 = t_39;
static const struct { int32_t len; char d[8]; } s_40 = { 7, { 111,117,116,112,117,116,115,0 } };
S_json_tree_Tree * t_41 = f_part_json_tree(v0, ((tn_str *)&s_40));
v13 = t_41;
static const struct { int32_t len; char d[10]; } s_42 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
S_json_tree_Tree * t_43 = f_part_json_tree(v0, ((tn_str *)&s_42));
v14 = t_43;
int32_t t_44 = v11->f0;
uint8_t t_45 = (t_44 != 4);
if (!t_45) {
tn_arr * t_46 = v11->f3;
int32_t t_47 = t_46->len;
t_45 = (t_47 == 0);
}
uint8_t t_48 = t_45;
if (!t_48) {
tn_arr * t_49 = v11->f3;
int32_t t_50 = t_49->len;
t_48 = (t_50 > 256);
}
if (t_48) {
static const struct { int32_t len; char d[45]; } s_51 = { 44, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,110,111,100,101,115,32,109,117,115,116,32,104,97,118,101,32,49,46,46,50,53,54,32,101,110,116,114,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_52 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_52 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_52->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_52)->f0 = ((tn_str *)&s_51);
#else
((V_ea9277c9_50 *)t_52)->f0 = ((tn_str *)&s_51);
#endif
return t_52;
}
int32_t t_53 = v12->f0;
uint8_t t_54 = (t_53 != 4);
if (!t_54) {
tn_arr * t_55 = v12->f3;
int32_t t_56 = t_55->len;
t_54 = (t_56 > 512);
}
if (t_54) {
static const struct { int32_t len; char d[62]; } s_57 = { 61, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,108,105,110,107,115,32,109,117,115,116,32,98,101,32,97,110,32,97,114,114,97,121,32,119,105,116,104,32,97,116,32,109,111,115,116,32,53,49,50,32,101,110,116,114,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_58 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_58 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_58->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_58)->f0 = ((tn_str *)&s_57);
#else
((V_ea9277c9_50 *)t_58)->f0 = ((tn_str *)&s_57);
#endif
return t_58;
}
int32_t t_59 = v13->f0;
uint8_t t_60 = (t_59 != 4);
if (!t_60) {
tn_arr * t_61 = v13->f3;
int32_t t_62 = t_61->len;
t_60 = (t_62 == 0);
}
uint8_t t_63 = t_60;
if (!t_63) {
tn_arr * t_64 = v13->f3;
int32_t t_65 = t_64->len;
t_63 = (t_65 > 16);
}
if (t_63) {
static const struct { int32_t len; char d[46]; } s_66 = { 45, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,111,117,116,112,117,116,115,32,109,117,115,116,32,104,97,118,101,32,49,46,46,49,54,32,101,110,116,114,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_67 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_67 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_67->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_67)->f0 = ((tn_str *)&s_66);
#else
((V_ea9277c9_50 *)t_67)->f0 = ((tn_str *)&s_66);
#endif
return t_67;
}
tn_enum * t_68 = f__functions(v14, v2);
tn_enum * t_69 = t_68;
switch (t_69->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_93a359bc_13 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_93a359bc_50));
#else
v15 = ((V_ea9277c9_13 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_70->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_70)->f0 = v15;
#else
((V_ea9277c9_50 *)t_70)->f0 = v15;
#endif
return t_70;
break;
}
default: __builtin_unreachable();
}
tn_map * t_71 = tn_map_new(0);
v16 = t_71;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_72 = tn_arr_new(0, 8, 15418261891);
#else
tn_arr * t_72 = tn_arr_new(0, 4, 15418261891);
#endif
v17 = t_72;
tn_arr * t_73 = v11->f3;
tn_arr * t_74 = t_73;
for (int64_t it_74 = 0; it_74 < t_74->len; it_74++) {
v18 = ((S_json_tree_Tree * *)t_74->p)[it_74];
S_json_tree_Tree * t_75;
tn_enum * t_76 = f__checked_effect_graph(v18, v4, v8, v5);
tn_enum * t_77 = t_76;
switch (t_77->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v20 = ((V_d67427f5 *)t_77)->f0;
#else
v20 = ((V_929f09d7 *)t_77)->f0;
#endif
t_75 = v20;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v19 = ((V_93a359bc_50 *)t_77)->f0;
tn_enum * t_78 = tn_alloc(sizeof(V_93a359bc_50));
#else
v19 = ((V_ea9277c9_50 *)t_77)->f0;
tn_enum * t_78 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_78->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_78)->f0 = v19;
#else
((V_ea9277c9_50 *)t_78)->f0 = v19;
#endif
return t_78;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 8);
#else
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 4);
#endif
((S_json_tree_Tree * *)v17->p)[v17->len++] = t_75;
static const struct { int32_t len; char d[3]; } s_79 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_80 = { 0, { 0 } };
tn_str * t_81 = f_text_of_json_tree(v18, ((tn_str *)&s_79), ((tn_str *)&s_80));
int32_t t_82 = v17->len;
*(int32_t *)tn_map_put(v16, (int64_t)t_81, 1) = (t_82 - 1);
}


tn_arr * t_83;
tn_enum * t_84 = f__connected(v12, v16, v17);
tn_enum * t_85 = t_84;
switch (t_85->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v22 = ((V_caa9cd69_69 *)t_85)->f0;
#else
v22 = ((V_9cbc26ad_69 *)t_85)->f0;
#endif
t_83 = v22;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v21 = ((V_93a359bc_275 *)t_85)->f0;
tn_enum * t_86 = tn_alloc(sizeof(V_93a359bc_50));
#else
v21 = ((V_ea9277c9_275 *)t_85)->f0;
tn_enum * t_86 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_86->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_86)->f0 = v21;
#else
((V_ea9277c9_50 *)t_86)->f0 = v21;
#endif
return t_86;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v23 = t_83;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_87 = tn_arr_new(0, 8, 15418261897);
#else
tn_arr * t_87 = tn_arr_new(0, 4, 15418261897);
#endif
v24 = t_87;
S_json_tree_Tree * t_88 = f_list_json_tree(v17);
static const struct { int32_t len; char d[11]; } s_89 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_json_tree_Tree * t_90 = f_part_json_tree(v0, ((tn_str *)&s_89));
S_graph_values_Common * t_91 = f_common(v14, v2);
tn_enum * t_92 = f_graph_graph_values(t_88, t_90, v1, t_91);
tn_enum * t_93 = t_92;
switch (t_93->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v25 = ((V_c372f54f *)t_93)->f0;
#else
v25 = ((V_3644da71 *)t_93)->f0;
#endif
uint8_t t_94 = f_sound_graph_values(v25);
if ((!t_94)) {
static const struct { int32_t len; char d[1]; } s_95 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_96 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_96 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_96->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_96)->f0 = ((tn_str *)&s_95);
#else
((V_ea9277c9_50 *)t_96)->f0 = ((tn_str *)&s_95);
#endif
return t_96;
}
tn_arr * t_97 = v17;
for (int64_t it_97 = 0; it_97 < t_97->len; it_97++) {
v26 = ((S_json_tree_Tree * *)t_97->p)[it_97];
static const struct { int32_t len; char d[5]; } s_98 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_99 = { 0, { 0 } };
tn_str * t_100 = f_text_of_json_tree(v26, ((tn_str *)&s_98), ((tn_str *)&s_99));
uint8_t t_101 = f_is_value_graph_values(t_100);
if ((!t_101)) {
S_json_tree_Tree * t_102;
tn_enum * t_103 = f__stage_effect_graph(v25, v26, v16, v17);
tn_enum * t_104 = t_103;
switch (t_104->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v28 = ((V_d67427f5 *)t_104)->f0;
#else
v28 = ((V_929f09d7 *)t_104)->f0;
#endif
t_102 = v28;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v27 = ((V_93a359bc_50 *)t_104)->f0;
tn_enum * t_105 = tn_alloc(sizeof(V_93a359bc_50));
#else
v27 = ((V_ea9277c9_50 *)t_104)->f0;
tn_enum * t_105 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_105->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_105)->f0 = v27;
#else
((V_ea9277c9_50 *)t_105)->f0 = v27;
#endif
return t_105;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v24->len == v24->cap, 0)) tn_grow(v24, 8);
#else
if (__builtin_expect(v24->len == v24->cap, 0)) tn_grow(v24, 4);
#endif
((S_json_tree_Tree * *)v24->p)[v24->len++] = t_102;
}
}


tn_arr * t_106 = v13->f3;
tn_arr * t_107 = t_106;
int32_t t_108 = t_107->len;
int64_t l_109 = v17->len; void *d_109 = (void *)v17->p;
char *m_110 = tn_mark();
int64_t dr_111 = tn_del_in();
for (int64_t it_107 = 0; it_107 < t_108; it_107++) { tn_release(m_110); tn_del_round(dr_111);
v29 = ((S_json_tree_Tree * *)t_107->p)[it_107];
int32_t t_112 = v29->f0;
uint8_t t_113 = (t_112 != 3);
if (!t_113) {
tn_str * t_114 = v29->f1;
uint8_t t_115 = tn_map_find(v16, (int64_t)t_114, 1) != 0;
t_113 = (!t_115);
}
uint8_t t_116 = t_113;
if (!t_116) {
tn_str * t_117 = v29->f1;
int32_t t_118 = *(int32_t *)tn_map_at(v16, (int64_t)t_117, 1, 15418261904);
int64_t t_119 = (int64_t)t_118;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)l_109, 0)) tn_panic(1, 15418261904, t_119, l_109);
S_json_tree_Tree * t_120 = ((S_json_tree_Tree * *)d_109)[t_119];
static const struct { int32_t len; char d[5]; } s_121 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_122 = { 0, { 0 } };
tn_str * t_123 = f_text_of_json_tree(t_120, ((tn_str *)&s_121), ((tn_str *)&s_122));
uint8_t t_124 = f__is_output_effect_graph(t_123);
t_116 = (!t_124);
}
if (t_116) {
static const struct { int32_t len; char d[53]; } s_125 = { 52, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,111,117,116,112,117,116,32,109,117,115,116,32,114,101,102,101,114,101,110,99,101,32,97,32,114,101,110,100,101,114,101,114,32,115,116,97,103,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_126 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_126 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_126->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_126)->f0 = ((tn_str *)&s_125);
#else
((V_ea9277c9_50 *)t_126)->f0 = ((tn_str *)&s_125);
#endif
tn_enum * t_127 = t_126;
tn_del_out(dr_111);
return t_127;
}
}
tn_release(m_110); tn_del_round(dr_111);
 tn_del_out(dr_111);
static const struct { int32_t len; char d[8]; } s_128 = { 7, { 118,101,114,115,105,111,110,0 } };
static const struct { int32_t len; char d[6]; } s_129 = { 5, { 110,111,100,101,115,0 } };
static const struct { int32_t len; char d[6]; } s_130 = { 5, { 108,105,110,107,115,0 } };
static const struct { int32_t len; char d[8]; } s_131 = { 7, { 111,117,116,112,117,116,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_132 = tn_arr_new(4, 8, 15418261906);
#else
tn_arr * t_132 = tn_arr_new(4, 4, 15418261906);
#endif
((tn_str * *)t_132->p)[0] = ((tn_str *)&s_128);
((tn_str * *)t_132->p)[1] = ((tn_str *)&s_129);
((tn_str * *)t_132->p)[2] = ((tn_str *)&s_130);
((tn_str * *)t_132->p)[3] = ((tn_str *)&s_131);
static const struct { int32_t len; char d[2]; } s_133 = { 1, { 49,0 } };
S_json_tree_Tree * t_134 = f_literal_json_tree(((tn_str *)&s_133));
S_json_tree_Tree * t_135 = f_list_json_tree(v24);
S_json_tree_Tree * t_136 = f_list_json_tree(v23);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_137 = tn_arr_new(4, 8, 15418261906);
#else
tn_arr * t_137 = tn_arr_new(4, 4, 15418261906);
#endif
((S_json_tree_Tree * *)t_137->p)[0] = t_134;
((S_json_tree_Tree * *)t_137->p)[1] = t_135;
((S_json_tree_Tree * *)t_137->p)[2] = t_136;
((S_json_tree_Tree * *)t_137->p)[3] = v13;
S_json_tree_Tree * t_138 = f_object_json_tree(t_132, t_137);
v30 = t_138;
static const struct { int32_t len; char d[12]; } s_139 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
uint8_t t_140 = f_has_name_json_tree(v0, ((tn_str *)&s_139));
if ((!t_140)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_141 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_141 = tn_alloc(sizeof(V_929f09d7));
#endif
t_141->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_141)->f0 = v30;
#else
((V_929f09d7 *)t_141)->f0 = v30;
#endif
return t_141;
}
static const struct { int32_t len; char d[12]; } s_142 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
S_json_tree_Tree * t_143 = f_part_json_tree(v0, ((tn_str *)&s_142));
tn_enum * t_144 = f_resolved_graph_values(v25, t_143);
tn_enum * t_145 = t_144;
switch (t_145->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v31 = ((V_d67427f5_2 *)t_145)->f0;
#else
v31 = ((V_929f09d7_2 *)t_145)->f0;
#endif
static const struct { int32_t len; char d[12]; } s_146 = { 11, { 102,111,114,99,101,70,105,101,108,100,115,0 } };
S_json_tree_Tree * t_147 = f_with_json_tree(v30, ((tn_str *)&s_146), v31);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_148 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_148 = tn_alloc(sizeof(V_929f09d7));
#endif
t_148->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_148)->f0 = t_147;
#else
((V_929f09d7 *)t_148)->f0 = t_147;
#endif
return t_148;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[1]; } s_149 = { 0, { 0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_150 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_150 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_150->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_150)->f0 = ((tn_str *)&s_149);
#else
((V_ea9277c9_50 *)t_150)->f0 = ((tn_str *)&s_149);
#endif
return t_150;
}
static tn_enum * f_effect_effect_graph(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
tn_arr * v2;
S_json_tree_Tree * v3;
tn_str * v4;
static const struct { int32_t len; char d[8]; } s_1 = { 7, { 118,101,114,115,105,111,110,0 } };
int32_t t_2 = f_whole_of(v0, ((tn_str *)&s_1), 0);
if ((t_2 != 2)) {
tn_enum * t_3 = f__first_effect_graph(v0, v1);
return t_3;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_4 = tn_arr_new(0, 8, 15418261916);
#else
tn_arr * t_4 = tn_arr_new(0, 4, 15418261916);
#endif
v2 = t_4;
tn_enum * t_5 = f__second_effect_graph(v0, v1, v2);
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_d67427f5 *)t_6)->f0;
tn_arr * t_7 = tn_arr_new(0, 8, 15418261918);
tn_arr * t_8 = tn_arr_new(0, 8, 15418261918);
#else
v3 = ((V_929f09d7 *)t_6)->f0;
tn_arr * t_7 = tn_arr_new(0, 4, 15418261918);
tn_arr * t_8 = tn_arr_new(0, 4, 15418261918);
#endif
S_json_tree_Tree * t_9 = f_object_json_tree(t_7, t_8);
tn_enum * t_10 = f__first_effect_graph(v3, t_9);
return t_10;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_93a359bc_50 *)t_6)->f0;
#else
v4 = ((V_ea9277c9_50 *)t_6)->f0;
#endif
static const struct { int32_t len; char d[1]; } s_11 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v4, ((tn_str *)&s_11)))) {
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
#endif
((tn_str * *)v2->p)[v2->len++] = v4;
}
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 10,0 } };
tn_str * t_13 = tn_join(v2, ((tn_str *)&s_12));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_14)->f0 = t_13;
#else
((V_ea9277c9_50 *)t_14)->f0 = t_13;
#endif
return t_14;
break;
}
default: __builtin_unreachable();
}
}
static inline uint8_t f_is_name_graph_inputs(tn_str * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
uint8_t t_3 = ((uint8_t)!tn_streq(v0, ((tn_str *)&s_2)));
if (t_3) {
int32_t t_4 = v0->len;
t_3 = (t_4 <= 64);
}
uint8_t t_5 = t_3;
if (t_5) {
int32_t t_6 = v0->len;
int64_t a_7 = 0, n_7 = tn_range_len(a_7, t_6, 15720251405);
uint8_t t_7 = 1;
struct c_mesh_reduce_900 c_mesh_reduce_900 = { a_7, 0, v0 };
if (tn_par(w_mesh_reduce_806, &c_mesh_reduce_900, sizeof c_mesh_reduce_900, n_7, 29, 1)) {
t_7 = !tn_par_any();
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v1 = a_7 + i_7;
int64_t t_8 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_8, v0->len);
int32_t t_9 = (uint8_t)v0->d[t_8];
uint8_t t_10 = (t_9 >= 97);
if (t_10) {
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_11, v0->len);
int32_t t_12 = (uint8_t)v0->d[t_11];
t_10 = (t_12 <= 122);
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_14, v0->len);
int32_t t_15 = (uint8_t)v0->d[t_14];
uint8_t t_16 = (t_15 >= 65);
if (t_16) {
int64_t t_17 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_17, v0->len);
int32_t t_18 = (uint8_t)v0->d[t_17];
t_16 = (t_18 <= 90);
}
t_13 = t_16;
}
uint8_t t_19 = t_13;
if (!t_19) {
int64_t t_20 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_20, v0->len);
int32_t t_21 = (uint8_t)v0->d[t_20];
uint8_t t_22 = (t_21 >= 48);
if (t_22) {
int64_t t_23 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_23, v0->len);
int32_t t_24 = (uint8_t)v0->d[t_23];
t_22 = (t_24 <= 57);
}
t_19 = t_22;
}
uint8_t t_25 = t_19;
if (!t_25) {
int64_t t_26 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 15720251405, t_26, v0->len);
int32_t t_27 = (uint8_t)v0->d[t_26];
t_25 = (t_27 == 95);
}
if (!t_25) { t_7 = 0; break; }
}
}
t_5 = t_7;
}
uint8_t t_28 = t_5;
tn_release(mark); tn_del_out(dr_1); return t_28;
}
static tn_enum * f__one_of_graph_inputs(S_json_tree_Tree * v0, tn_arr * v1) {
tn_str * v2;
tn_arr * t_1 = v0->f2;
tn_arr * t_2 = t_1;
int32_t t_3 = t_2->len;
char *m_4 = tn_mark();
int64_t dr_5 = tn_del_in();
for (int64_t it_2 = 0; it_2 < t_3; it_2++) { tn_release(m_4); tn_del_round(dr_5);
v2 = ((tn_str * *)t_2->p)[it_2];
uint8_t t_6 = tn_index_str(v1, (int64_t)v2) >= 0;
if ((!t_6)) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_2));
#else
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_2));
#endif
t_7->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_2 *)t_7)->f0 = v2;
#else
((V_ea9277c9_2 *)t_7)->f0 = v2;
#endif
tn_enum * t_8 = t_7;
tn_del_out(dr_5);
return t_8;
}
}
tn_release(m_4); tn_del_round(dr_5);
 tn_del_out(dr_5);
return ((tn_enum *)&tags[1]);
}
static E_5ad6f36e f__number_graph_inputs(S_json_tree_Tree * v0, tn_str * v1, float v2) {
int32_t v3;
S_json_tree_Tree * v4;
int32_t t_1 = f_place_json_tree(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
return ((E_5ad6f36e){ .tag = 0, .v0_0 = v2 });
}
tn_arr * t_2 = v0->f3;
int64_t t_3 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 15720251418, t_3, t_2->len);
S_json_tree_Tree * t_4 = ((S_json_tree_Tree * *)t_2->p)[t_3];
v4 = t_4;
int32_t t_5 = v4->f0;
uint8_t t_6 = (t_5 != 2);
if (!t_6) {
tn_str * t_7 = v4->f1;
uint8_t t_8 = tn_is_float(t_7, 15720251419);
t_6 = (!t_8);
}
uint8_t t_9 = t_6;
if (!t_9) {
tn_str * t_10 = v4->f1;
double t_11 = tn_parse_float(t_10, 15720251419);
double t_12 = fabs(t_11);
t_9 = (!(t_12 <= (10000000.0)));
}
if (t_9) {
return ((E_5ad6f36e){ .tag = 1 });
}
tn_str * t_13 = v4->f1;
double t_14 = tn_parse_float(t_13, 15720251420);
return ((E_5ad6f36e){ .tag = 0, .v0_0 = ((float)t_14) });
}
static tn_enum * f_inputs(S_json_tree_Tree * v0) {
tn_arr * v1;
int32_t v2;
tn_str * v3;
S_json_tree_Tree * v4;
tn_str * v5;
int32_t v6;
S_graph_inputs_Input v7;
S_graph_inputs_Input v8;
int32_t t_1 = v0->f0;
if ((t_1 == 0)) {
tn_arr * t_2 = tn_arr_new(0, sizeof(S_graph_inputs_Input), 15720251425);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_caa9cd69_35));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_9cbc26ad_35));
#endif
t_3->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_35 *)t_3)->f0 = t_2;
#else
((V_9cbc26ad_35 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 != 5);
if (!t_5) {
tn_arr * t_6 = v0->f3;
int32_t t_7 = t_6->len;
t_5 = (t_7 > 8);
}
if (t_5) {
static const struct { int32_t len; char d[70]; } s_8 = { 69, { 83,112,101,99,116,114,97,70,88,32,105,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,32,119,105,116,104,32,97,116,32,109,111,115,116,32,56,32,101,110,116,114,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_67));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_67));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_67 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_67 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
tn_arr * t_10 = tn_arr_new(0, sizeof(S_graph_inputs_Input), 15720251427);
v1 = t_10;
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
tn_side sv0; tn_side_enter(&sv0);
char *m_14 = tn_mark();
int64_t dr_15 = tn_del_in();
{
for (v2 = 0; v2 < t_13; v2++) { tn_release(m_14); tn_del_round(dr_15);
tn_arr * t_16 = v0->f2;
int64_t t_17 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15720251429, t_17, t_16->len);
tn_str * t_18 = ((tn_str * *)t_16->p)[t_17];
v3 = t_18;
tn_arr * t_19 = v0->f3;
int64_t t_20 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15720251430, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
v4 = t_21;
uint8_t t_22 = f_is_name_graph_inputs(v3);
uint8_t t_23 = (!t_22);
if (!t_23) {
static const struct { int32_t len; char d[5]; } s_24 = { 4, { 115,108,111,116,0 } };
S_json_tree_Tree * t_25 = f_part_json_tree(v4, ((tn_str *)&s_24));
uint8_t t_26 = f_is_plain_json_tree(t_25);
t_23 = (!t_26);
}
if (t_23) {
static const struct { int32_t len; char d[41]; } s_27 = { 40, { 105,110,118,97,108,105,100,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,100,101,99,108,97,114,97,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 39,0 } };
tn_str * t_29 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_27), v3, ((tn_str *)&s_28) }, 3);
tn_str * t_30 = tn_keep_str(t_29, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_93a359bc_67));
#else
tn_enum * t_31 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_67));
#endif
t_31->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_67 *)t_31)->f0 = t_30;
#else
((V_ea9277c9_67 *)t_31)->f0 = t_30;
#endif
tn_enum * t_32 = t_31;
tn_side_exit(&sv0);
tn_enum * t_33 = t_32;
tn_del_out(dr_15);
return t_33;
}
static const struct { int32_t len; char d[5]; } s_34 = { 4, { 115,108,111,116,0 } };
static const struct { int32_t len; char d[8]; } s_35 = { 7, { 100,101,102,97,117,108,116,0 } };
static const struct { int32_t len; char d[4]; } s_36 = { 3, { 109,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 109,97,120,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_38 = tn_arr_new(4, 8, 15720251432);
#else
tn_arr * t_38 = tn_arr_new(4, 4, 15720251432);
#endif
((tn_str * *)t_38->p)[0] = ((tn_str *)&s_34);
((tn_str * *)t_38->p)[1] = ((tn_str *)&s_35);
((tn_str * *)t_38->p)[2] = ((tn_str *)&s_36);
((tn_str * *)t_38->p)[3] = ((tn_str *)&s_37);
tn_enum * t_39 = f__one_of_graph_inputs(v4, t_38);
tn_enum * t_40 = t_39;
switch (t_40->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_2 *)t_40)->f0;
#else
v5 = ((V_ea9277c9_2 *)t_40)->f0;
#endif
static const struct { int32_t len; char d[37]; } s_41 = { 36, { 117,110,107,110,111,119,110,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,115,101,116,116,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_42 = { 1, { 46,0 } };
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 39,0 } };
tn_str * t_44 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v3, ((tn_str *)&s_42), v5, ((tn_str *)&s_43) }, 5);
tn_str * t_45 = tn_keep_str(t_44, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc_in(&sv0, sizeof(V_93a359bc_67));
#else
tn_enum * t_46 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_67));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_67 *)t_46)->f0 = t_45;
#else
((V_ea9277c9_67 *)t_46)->f0 = t_45;
#endif
tn_enum * t_47 = t_46;
tn_side_exit(&sv0);
tn_enum * t_48 = t_47;
tn_del_out(dr_15);
return t_48;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[5]; } s_49 = { 4, { 115,108,111,116,0 } };
int32_t t_50 = f_whole_of(v4, ((tn_str *)&s_49), (-1));
v6 = t_50;
uint8_t t_51 = (v6 < 0);
if (!t_51) {
t_51 = (v6 >= 8);
}
uint8_t t_52 = t_51;
if (!t_52) {
tn_arr *x_53 = v1;
int64_t n_53 = x_53->len;
S_graph_inputs_Input *p_53 = x_53->p;
uint8_t t_53 = 0;
struct c_mesh_reduce_901 c_mesh_reduce_901 = { p_53, 0, v6 };
if (tn_par(w_mesh_reduce_807, &c_mesh_reduce_901, sizeof c_mesh_reduce_901, n_53, 5, 1)) {
t_53 = tn_par_any();
} else {
for (int64_t i_53 = 0; i_53 < n_53; i_53++) {
v7 = p_53[i_53];
int32_t t_54 = v7.f0;
if ((t_54 == v6)) { t_53 = 1; break; }
}
}
t_52 = t_53;
}
if (t_52) {
static const struct { int32_t len; char d[47]; } s_55 = { 46, { 105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,115,108,111,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_56 = { 1, { 39,0 } };
tn_str * t_57 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_55), v3, ((tn_str *)&s_56) }, 3);
tn_str * t_58 = tn_keep_str(t_57, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc_in(&sv0, sizeof(V_93a359bc_67));
#else
tn_enum * t_59 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_67));
#endif
t_59->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_67 *)t_59)->f0 = t_58;
#else
((V_ea9277c9_67 *)t_59)->f0 = t_58;
#endif
tn_enum * t_60 = t_59;
tn_side_exit(&sv0);
tn_enum * t_61 = t_60;
tn_del_out(dr_15);
return t_61;
}
E_7d0a1b6a t_62 = f__input_graph_inputs(v4, v6);
E_7d0a1b6a t_63 = t_62;
switch (t_63.tag) {
case INT64_C(0):
{
v8 = t_63.v0_0;
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow_in(v1, sizeof(S_graph_inputs_Input), &sv0);
((S_graph_inputs_Input *)v1->p)[v1->len++] = v8;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[47]; } s_64 = { 46, { 105,110,118,97,108,105,100,32,114,97,110,103,101,47,100,101,102,97,117,108,116,32,102,111,114,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_65 = { 1, { 39,0 } };
tn_str * t_66 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_64), v3, ((tn_str *)&s_65) }, 3);
tn_str * t_67 = tn_keep_str(t_66, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_68 = tn_alloc_in(&sv0, sizeof(V_93a359bc_67));
#else
tn_enum * t_68 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_67));
#endif
t_68->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_67 *)t_68)->f0 = t_67;
#else
((V_ea9277c9_67 *)t_68)->f0 = t_67;
#endif
tn_enum * t_69 = t_68;
tn_side_exit(&sv0);
tn_enum * t_70 = t_69;
tn_del_out(dr_15);
return t_70;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_14); tn_del_round(dr_15);
}
tn_side_exit(&sv0); tn_del_out(dr_15);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_71 = tn_alloc(sizeof(V_caa9cd69_35));
#else
tn_enum * t_71 = tn_alloc(sizeof(V_9cbc26ad_35));
#endif
t_71->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_35 *)t_71)->f0 = v1;
#else
((V_9cbc26ad_35 *)t_71)->f0 = v1;
#endif
return t_71;
}
static E_7d0a1b6a f__input_graph_inputs(S_json_tree_Tree * v0, int32_t v1) {
float v2;
float v3;
float v4;
float v5;
float v6;
float v7;
float t_1;
static const struct { int32_t len; char d[8]; } s_2 = { 7, { 100,101,102,97,117,108,116,0 } };
E_5ad6f36e t_3 = f__number_graph_inputs(v0, ((tn_str *)&s_2), (0.0f));
E_5ad6f36e t_4 = t_3;
switch (t_4.tag) {
case INT64_C(0):
{
v2 = t_4.v0_0;
t_1 = v2;
break;
}
case INT64_C(1):
{
return ((E_7d0a1b6a){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3 = t_1;
float t_5;
static const struct { int32_t len; char d[4]; } s_6 = { 3, { 109,105,110,0 } };
E_5ad6f36e t_7 = f__number_graph_inputs(v0, ((tn_str *)&s_6), (- (10000000.0f)));
E_5ad6f36e t_8 = t_7;
switch (t_8.tag) {
case INT64_C(0):
{
v4 = t_8.v0_0;
t_5 = v4;
break;
}
case INT64_C(1):
{
return ((E_7d0a1b6a){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_5;
float t_9;
static const struct { int32_t len; char d[4]; } s_10 = { 3, { 109,97,120,0 } };
E_5ad6f36e t_11 = f__number_graph_inputs(v0, ((tn_str *)&s_10), (10000000.0f));
E_5ad6f36e t_12 = t_11;
switch (t_12.tag) {
case INT64_C(0):
{
v6 = t_12.v0_0;
t_9 = v6;
break;
}
case INT64_C(1):
{
return ((E_7d0a1b6a){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_9;
E_7d0a1b6a t_13;
uint8_t t_14 = (v5 <= v7);
if (t_14) {
t_14 = (v3 >= v5);
}
uint8_t t_15 = t_14;
if (t_15) {
t_15 = (v3 <= v7);
}
uint8_t t_16 = t_15;
switch (t_16) {
case INT64_C(1):
{
t_13 = ((E_7d0a1b6a){ .tag = 0, .v0_0 = ((S_graph_inputs_Input){ .f0 = v1, .f1 = v3, .f2 = v5, .f3 = v7 }) });
break;
}
default: {
t_13 = ((E_7d0a1b6a){ .tag = 1 });
break;
}
}
return t_13;
}
static tn_enum * f_sources_graph_inputs(S_json_tree_Tree * v0, tn_arr * v1, tn_arr * v2) {
tn_arr * v3;
int32_t v4;
tn_str * v5;
S_json_tree_Tree * v6;
int32_t v7;
tn_str * v8;
S_json_tree_Tree * v9;
S_graph_inputs_Source v10;
int32_t t_1 = v0->f0;
if ((t_1 == 0)) {
tn_arr * t_2 = tn_arr_new(0, sizeof(S_graph_inputs_Source), 15720251449);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_caa9cd69_36));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_9cbc26ad_36));
#endif
t_3->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_36 *)t_3)->f0 = t_2;
#else
((V_9cbc26ad_36 *)t_3)->f0 = t_2;
#endif
return t_3;
}
int32_t t_4 = v0->f0;
uint8_t t_5 = (t_4 != 5);
if (!t_5) {
tn_arr * t_6 = v0->f3;
int32_t t_7 = t_6->len;
t_5 = (t_7 > 8);
}
if (t_5) {
static const struct { int32_t len; char d[63]; } s_8 = { 62, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,32,109,117,115,116,32,98,101,32,97,32,109,97,112,32,119,105,116,104,32,97,116,32,109,111,115,116,32,56,32,98,105,110,100,105,110,103,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_68));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_68));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_68 *)t_9)->f0 = ((tn_str *)&s_8);
#else
((V_ea9277c9_68 *)t_9)->f0 = ((tn_str *)&s_8);
#endif
return t_9;
}
tn_arr * t_10 = tn_arr_new(0, sizeof(S_graph_inputs_Source), 15720251451);
v3 = t_10;
tn_arr * t_11 = v0->f3;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
tn_side sv0; tn_side_enter(&sv0);
char *m_14 = tn_mark();
int64_t dr_15 = tn_del_in();
{
for (v4 = 0; v4 < t_13; v4++) { tn_release(m_14); tn_del_round(dr_15);
tn_arr * t_16 = v0->f2;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15720251453, t_17, t_16->len);
tn_str * t_18 = ((tn_str * *)t_16->p)[t_17];
v5 = t_18;
tn_arr * t_19 = v0->f3;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15720251454, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
v6 = t_21;
int32_t t_22 = (int32_t)tn_index_str(v1, (int64_t)v5);
v7 = t_22;
uint8_t t_23 = (v7 < 0);
if (!t_23) {
int32_t t_24 = v6->f0;
t_23 = (t_24 != 5);
}
if (t_23) {
static const struct { int32_t len; char d[74]; } s_25 = { 73, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,117,110,107,110,111,119,110,32,105,110,115,116,97,110,99,101,32,112,97,114,97,109,101,116,101,114,32,111,114,32,105,110,118,97,108,105,100,32,98,105,110,100,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 39,0 } };
tn_str * t_27 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), v5, ((tn_str *)&s_26) }, 3);
tn_str * t_28 = tn_keep_str(t_27, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_29 = tn_alloc_in(&sv0, sizeof(V_93a359bc_68));
#else
tn_enum * t_29 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_68));
#endif
t_29->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_68 *)t_29)->f0 = t_28;
#else
((V_ea9277c9_68 *)t_29)->f0 = t_28;
#endif
tn_enum * t_30 = t_29;
tn_side_exit(&sv0);
tn_enum * t_31 = t_30;
tn_del_out(dr_15);
return t_31;
}
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 112,114,111,118,105,100,101,114,0 } };
static const struct { int32_t len; char d[8]; } s_33 = { 7, { 99,104,97,110,110,101,108,0 } };
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 115,99,97,108,101,0 } };
static const struct { int32_t len; char d[7]; } s_35 = { 6, { 111,102,102,115,101,116,0 } };
static const struct { int32_t len; char d[9]; } s_36 = { 8, { 102,97,108,108,98,97,99,107,0 } };
static const struct { int32_t len; char d[9]; } s_37 = { 8, { 114,101,113,117,105,114,101,100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_38 = tn_arr_new(6, 8, 15720251457);
#else
tn_arr * t_38 = tn_arr_new(6, 4, 15720251457);
#endif
((tn_str * *)t_38->p)[0] = ((tn_str *)&s_32);
((tn_str * *)t_38->p)[1] = ((tn_str *)&s_33);
((tn_str * *)t_38->p)[2] = ((tn_str *)&s_34);
((tn_str * *)t_38->p)[3] = ((tn_str *)&s_35);
((tn_str * *)t_38->p)[4] = ((tn_str *)&s_36);
((tn_str * *)t_38->p)[5] = ((tn_str *)&s_37);
tn_enum * t_39 = f__one_of_graph_inputs(v6, t_38);
tn_enum * t_40 = t_39;
switch (t_40->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_2 *)t_40)->f0;
#else
v8 = ((V_ea9277c9_2 *)t_40)->f0;
#endif
static const struct { int32_t len; char d[42]; } s_41 = { 41, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,117,110,107,110,111,119,110,32,102,105,101,108,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_42 = { 1, { 46,0 } };
static const struct { int32_t len; char d[2]; } s_43 = { 1, { 39,0 } };
tn_str * t_44 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v5, ((tn_str *)&s_42), v8, ((tn_str *)&s_43) }, 5);
tn_str * t_45 = tn_keep_str(t_44, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_46 = tn_alloc_in(&sv0, sizeof(V_93a359bc_68));
#else
tn_enum * t_46 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_68));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_68 *)t_46)->f0 = t_45;
#else
((V_ea9277c9_68 *)t_46)->f0 = t_45;
#endif
tn_enum * t_47 = t_46;
tn_side_exit(&sv0);
tn_enum * t_48 = t_47;
tn_del_out(dr_15);
return t_48;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[9]; } s_49 = { 8, { 112,114,111,118,105,100,101,114,0 } };
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
tn_str * t_51 = f_text_of_json_tree(v6, ((tn_str *)&s_49), ((tn_str *)&s_50));
uint8_t t_52 = f_is_name_graph_inputs(t_51);
uint8_t t_53 = (!t_52);
if (!t_53) {
static const struct { int32_t len; char d[8]; } s_54 = { 7, { 99,104,97,110,110,101,108,0 } };
static const struct { int32_t len; char d[1]; } s_55 = { 0, { 0 } };
tn_str * t_56 = f_text_of_json_tree(v6, ((tn_str *)&s_54), ((tn_str *)&s_55));
uint8_t t_57 = f_is_name_graph_inputs(t_56);
t_53 = (!t_57);
}
if (t_53) {
static const struct { int32_t len; char d[77]; } s_58 = { 76, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,112,114,111,118,105,100,101,114,47,99,104,97,110,110,101,108,32,109,117,115,116,32,98,101,32,115,97,102,101,32,110,111,110,101,109,112,116,121,32,105,100,101,110,116,105,102,105,101,114,115,0 } };
tn_str * t_59 = tn_keep_str(((tn_str *)&s_58), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_60 = tn_alloc_in(&sv0, sizeof(V_93a359bc_68));
#else
tn_enum * t_60 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_68));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_68 *)t_60)->f0 = t_59;
#else
((V_ea9277c9_68 *)t_60)->f0 = t_59;
#endif
tn_enum * t_61 = t_60;
tn_side_exit(&sv0);
tn_enum * t_62 = t_61;
tn_del_out(dr_15);
return t_62;
}
static const struct { int32_t len; char d[9]; } s_63 = { 8, { 114,101,113,117,105,114,101,100,0 } };
S_json_tree_Tree * t_64 = f_part_json_tree(v6, ((tn_str *)&s_63));
v9 = t_64;
int64_t t_65 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v2->len, 0)) tn_panic(1, 15720251460, t_65, v2->len);
S_graph_inputs_Input t_66 = ((S_graph_inputs_Input *)v2->p)[t_65];
E_2c2c7680 t_67 = f__source_graph_inputs(v6, t_66);
E_2c2c7680 t_68 = t_67;
switch (t_68.tag) {
case INT64_C(0):
{
v10 = t_68.v0_0;
static const struct { int32_t len; char d[9]; } s_69 = { 8, { 114,101,113,117,105,114,101,100,0 } };
uint8_t t_70 = f_has_name_json_tree(v6, ((tn_str *)&s_69));
uint8_t t_71 = t_70;
if (t_71) {
int32_t t_72 = v9->f0;
t_71 = (t_72 != 1);
}
if (t_71) {
static const struct { int32_t len; char d[51]; } s_73 = { 50, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,114,101,113,117,105,114,101,100,32,109,117,115,116,32,98,101,32,98,111,111,108,101,97,110,0 } };
tn_str * t_74 = tn_keep_str(((tn_str *)&s_73), &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_75 = tn_alloc_in(&sv0, sizeof(V_93a359bc_68));
#else
tn_enum * t_75 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_68));
#endif
t_75->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_68 *)t_75)->f0 = t_74;
#else
((V_ea9277c9_68 *)t_75)->f0 = t_74;
#endif
tn_enum * t_76 = t_75;
tn_side_exit(&sv0);
tn_enum * t_77 = t_76;
tn_del_out(dr_15);
return t_77;
}
float t_78 = v10.f0;
float t_79 = v10.f1;
float t_80 = v10.f2;
tn_str * t_81 = v9->f1;
static const struct { int32_t len; char d[1]; } s_82 = { 0, { 0 } };
S_graph_inputs_Source t_83 = (S_graph_inputs_Source){ .f0 = t_78, .f1 = t_79, .f2 = t_80, .f3 = ((uint8_t)!tn_streq(t_81, ((tn_str *)&s_82))) };
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow_in(v3, sizeof(S_graph_inputs_Source), &sv0);
((S_graph_inputs_Source *)v3->p)[v3->len++] = t_83;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[53]; } s_84 = { 52, { 83,112,101,99,116,114,97,70,88,32,100,97,116,97,73,110,116,101,114,102,97,99,101,115,58,32,105,110,118,97,108,105,100,32,110,117,109,101,114,105,99,32,114,97,110,103,101,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_85 = { 1, { 39,0 } };
tn_str * t_86 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_84), v5, ((tn_str *)&s_85) }, 3);
tn_str * t_87 = tn_keep_str(t_86, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_88 = tn_alloc_in(&sv0, sizeof(V_93a359bc_68));
#else
tn_enum * t_88 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_68));
#endif
t_88->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_68 *)t_88)->f0 = t_87;
#else
((V_ea9277c9_68 *)t_88)->f0 = t_87;
#endif
tn_enum * t_89 = t_88;
tn_side_exit(&sv0);
tn_enum * t_90 = t_89;
tn_del_out(dr_15);
return t_90;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_14); tn_del_round(dr_15);
}
tn_side_exit(&sv0); tn_del_out(dr_15);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_91 = tn_alloc(sizeof(V_caa9cd69_36));
#else
tn_enum * t_91 = tn_alloc(sizeof(V_9cbc26ad_36));
#endif
t_91->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_36 *)t_91)->f0 = v3;
#else
((V_9cbc26ad_36 *)t_91)->f0 = v3;
#endif
return t_91;
}
static E_2c2c7680 f__source_graph_inputs(S_json_tree_Tree * v0, S_graph_inputs_Input v1) {
float v2;
float v3;
float v4;
float v5;
float v6;
float v7;
float t_1;
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 115,99,97,108,101,0 } };
E_5ad6f36e t_3 = f__number_graph_inputs(v0, ((tn_str *)&s_2), (1.0f));
E_5ad6f36e t_4 = t_3;
switch (t_4.tag) {
case INT64_C(0):
{
v2 = t_4.v0_0;
t_1 = v2;
break;
}
case INT64_C(1):
{
return ((E_2c2c7680){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v3 = t_1;
float t_5;
static const struct { int32_t len; char d[7]; } s_6 = { 6, { 111,102,102,115,101,116,0 } };
E_5ad6f36e t_7 = f__number_graph_inputs(v0, ((tn_str *)&s_6), (0.0f));
E_5ad6f36e t_8 = t_7;
switch (t_8.tag) {
case INT64_C(0):
{
v4 = t_8.v0_0;
t_5 = v4;
break;
}
case INT64_C(1):
{
return ((E_2c2c7680){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_5;
float t_9;
static const struct { int32_t len; char d[9]; } s_10 = { 8, { 102,97,108,108,98,97,99,107,0 } };
float t_11 = v1.f1;
E_5ad6f36e t_12 = f__number_graph_inputs(v0, ((tn_str *)&s_10), t_11);
E_5ad6f36e t_13 = t_12;
switch (t_13.tag) {
case INT64_C(0):
{
v6 = t_13.v0_0;
t_9 = v6;
break;
}
case INT64_C(1):
{
return ((E_2c2c7680){ .tag = 1 });
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_9;
E_2c2c7680 t_14;
float t_15 = fabsf(v3);
uint8_t t_16 = (t_15 <= (1000.0f));
if (t_16) {
float t_17 = v1.f2;
t_16 = (v7 >= t_17);
}
uint8_t t_18 = t_16;
if (t_18) {
float t_19 = v1.f3;
t_18 = (v7 <= t_19);
}
uint8_t t_20 = t_18;
switch (t_20) {
case INT64_C(1):
{
t_14 = ((E_2c2c7680){ .tag = 0, .v0_0 = ((S_graph_inputs_Source){ .f0 = v3, .f1 = v5, .f2 = v7, .f3 = 0 }) });
break;
}
default: {
t_14 = ((E_2c2c7680){ .tag = 1 });
break;
}
}
return t_14;
}
static inline S_graph_values_Common * f_common(S_json_tree_Tree * v0, tn_arr * v1) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15753805870);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15753805870);
#endif
tn_arr * t_2 = tn_del_arr_new(0, 1, 4, 5180, 15753805870);
((int32_t *)t_2->p)[0] = 0;
S_graph_values_Common * t_3 = tn_alloc(sizeof(S_graph_values_Common));
t_3->f0 = v1;
t_3->f1 = v0;
t_3->f2 = t_1;
t_3->f3 = t_2;
return t_3;
}
static inline int32_t f__sort_of(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2;
tn_str * t_3 = v0;
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 70,108,111,97,116,0 } };
static const struct { int32_t len; char d[8]; } s_5 = { 7, { 73,110,116,101,103,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 66,111,111,108,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 86,101,99,50,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 86,101,99,51,0 } };
static const struct { int32_t len; char d[5]; } s_9 = { 4, { 86,101,99,52,0 } };
static const struct { int32_t len; char d[6]; } s_10 = { 5, { 67,111,108,111,114,0 } };
static const struct { int32_t len; char d[7]; } s_11 = { 6, { 83,116,114,105,110,103,0 } };
static const struct { int32_t len; char d[6]; } s_12 = { 5, { 82,97,110,103,101,0 } };
static const struct { int32_t len; char d[9]; } s_13 = { 8, { 71,114,97,100,105,101,110,116,0 } };
static const struct { int32_t len; char d[6]; } s_14 = { 5, { 67,117,114,118,101,0 } };
static const struct { int32_t len; char d[4]; } s_15 = { 3, { 83,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_16 = { 3, { 67,111,115,0 } };
static const struct { int32_t len; char d[4]; } s_17 = { 3, { 65,98,115,0 } };
static const struct { int32_t len; char d[7]; } s_18 = { 6, { 78,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[5]; } s_19 = { 4, { 83,113,114,116,0 } };
static const struct { int32_t len; char d[6]; } s_20 = { 5, { 70,108,111,111,114,0 } };
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 67,101,105,108,0 } };
static const struct { int32_t len; char d[9]; } s_22 = { 8, { 83,97,116,117,114,97,116,101,0 } };
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 76,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 78,111,114,109,97,108,105,122,101,0 } };
static const struct { int32_t len; char d[4]; } s_25 = { 3, { 68,111,116,0 } };
static const struct { int32_t len; char d[6]; } s_26 = { 5, { 67,114,111,115,115,0 } };
static const struct { int32_t len; char d[12]; } s_27 = { 11, { 67,111,109,112,111,115,101,86,101,99,50,0 } };
static const struct { int32_t len; char d[12]; } s_28 = { 11, { 67,111,109,112,111,115,101,86,101,99,51,0 } };
static const struct { int32_t len; char d[12]; } s_29 = { 11, { 67,111,109,112,111,115,101,86,101,99,52,0 } };
if (tn_streq(t_3, ((tn_str *)&s_4))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_5))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_6))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_7))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_8))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_9))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_10))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_11))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_12))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_13))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_14))) {
t_2 = 1;
} else
if (tn_streq(t_3, ((tn_str *)&s_15))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_16))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_17))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_18))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_19))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_20))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_21))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_22))) {
t_2 = 2;
} else
if (tn_streq(t_3, ((tn_str *)&s_23))) {
t_2 = 5;
} else
if (tn_streq(t_3, ((tn_str *)&s_24))) {
t_2 = 5;
} else
if (tn_streq(t_3, ((tn_str *)&s_25))) {
t_2 = 5;
} else
if (tn_streq(t_3, ((tn_str *)&s_26))) {
t_2 = 5;
} else
if (tn_streq(t_3, ((tn_str *)&s_27))) {
t_2 = 4;
} else
if (tn_streq(t_3, ((tn_str *)&s_28))) {
t_2 = 4;
} else
if (tn_streq(t_3, ((tn_str *)&s_29))) {
t_2 = 4;
} else
if (1) {
int32_t t_30;
static const struct { int32_t len; char d[4]; } s_31 = { 3, { 65,100,100,0 } };
static const struct { int32_t len; char d[9]; } s_32 = { 8, { 83,117,98,116,114,97,99,116,0 } };
static const struct { int32_t len; char d[9]; } s_33 = { 8, { 77,117,108,116,105,112,108,121,0 } };
static const struct { int32_t len; char d[7]; } s_34 = { 6, { 68,105,118,105,100,101,0 } };
static const struct { int32_t len; char d[4]; } s_35 = { 3, { 77,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_36 = { 3, { 77,97,120,0 } };
static const struct { int32_t len; char d[6]; } s_37 = { 5, { 67,108,97,109,112,0 } };
static const struct { int32_t len; char d[5]; } s_38 = { 4, { 76,101,114,112,0 } };
static const struct { int32_t len; char d[4]; } s_39 = { 3, { 80,111,119,0 } };
static const struct { int32_t len; char d[7]; } s_40 = { 6, { 83,101,108,101,99,116,0 } };
static const struct { int32_t len; char d[8]; } s_41 = { 7, { 71,114,101,97,116,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_42 = { 4, { 76,101,115,115,0 } };
static const struct { int32_t len; char d[6]; } s_43 = { 5, { 69,113,117,97,108,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_44 = tn_arr_new(13, 8, 15753805900);
#else
tn_arr * t_44 = tn_arr_new(13, 4, 15753805900);
#endif
((tn_str * *)t_44->p)[0] = ((tn_str *)&s_31);
((tn_str * *)t_44->p)[1] = ((tn_str *)&s_32);
((tn_str * *)t_44->p)[2] = ((tn_str *)&s_33);
((tn_str * *)t_44->p)[3] = ((tn_str *)&s_34);
((tn_str * *)t_44->p)[4] = ((tn_str *)&s_35);
((tn_str * *)t_44->p)[5] = ((tn_str *)&s_36);
((tn_str * *)t_44->p)[6] = ((tn_str *)&s_37);
((tn_str * *)t_44->p)[7] = ((tn_str *)&s_38);
((tn_str * *)t_44->p)[8] = ((tn_str *)&s_39);
((tn_str * *)t_44->p)[9] = ((tn_str *)&s_40);
((tn_str * *)t_44->p)[10] = ((tn_str *)&s_41);
((tn_str * *)t_44->p)[11] = ((tn_str *)&s_42);
((tn_str * *)t_44->p)[12] = ((tn_str *)&s_43);
uint8_t t_45 = tn_index_str(t_44, (int64_t)v0) >= 0;
uint8_t t_46 = t_45;
switch (t_46) {
case INT64_C(1):
{
t_30 = 3;
break;
}
default: {
t_30 = 0;
break;
}
}
t_2 = t_30;
} else
__builtin_unreachable();
int32_t t_47 = t_2;
tn_release(mark); tn_del_out(dr_1); return t_47;
}
static inline uint8_t f_is_value_graph_values(tn_str * v0) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = f__sort_of(v0);
uint8_t t_3 = (t_2 != 0);
if (!t_3) {
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 80,97,114,97,109,101,116,101,114,0 } };
static const struct { int32_t len; char d[14]; } s_5 = { 13, { 65,103,101,78,111,114,109,97,108,105,122,101,100,0 } };
static const struct { int32_t len; char d[13]; } s_6 = { 12, { 70,117,110,99,116,105,111,110,67,97,108,108,0 } };
static const struct { int32_t len; char d[13]; } s_7 = { 12, { 80,97,114,116,105,99,108,101,82,101,97,100,0 } };
static const struct { int32_t len; char d[18]; } s_8 = { 17, { 73,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,0 } };
static const struct { int32_t len; char d[14]; } s_9 = { 13, { 68,97,116,97,73,110,116,101,114,102,97,99,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(6, 8, 15753805905);
#else
tn_arr * t_10 = tn_arr_new(6, 4, 15753805905);
#endif
((tn_str * *)t_10->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_10->p)[1] = ((tn_str *)&s_5);
((tn_str * *)t_10->p)[2] = ((tn_str *)&s_6);
((tn_str * *)t_10->p)[3] = ((tn_str *)&s_7);
((tn_str * *)t_10->p)[4] = ((tn_str *)&s_8);
((tn_str * *)t_10->p)[5] = ((tn_str *)&s_9);
uint8_t t_11 = tn_index_str(t_10, (int64_t)v0) >= 0;
t_3 = t_11;
}
uint8_t t_12 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
static inline double f__number_graph_values(S_json_tree_Tree * v0) {
double t_1;
tn_str * t_2 = v0->f1;
uint8_t t_3 = tn_is_float(t_2, 15753805907);
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
tn_str * t_5 = v0->f1;
double t_6 = tn_parse_float(t_5, 15753805907);
t_1 = t_6;
break;
}
default: {
t_1 = ((double)INFINITY);
break;
}
}
return t_1;
}
static inline uint8_t f_bounded_graph_values(double v0) {
double t_1 = fabs(v0);
return (t_1 <= (10000000.0));
}
static inline uint8_t f__is_number_graph_values(S_json_tree_Tree * v0) {
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 == 2);
if (t_2) {
double t_3 = f__number_graph_values(v0);
uint8_t t_4 = f_bounded_graph_values(t_3);
t_2 = t_4;
}
return t_2;
}
static inline uint8_t f_is_vector(S_json_tree_Tree * v0, int32_t v1) {
S_json_tree_Tree * v2;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 == 4);
if (t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 == v1);
}
uint8_t t_5 = t_2;
if (t_5) {
tn_arr * t_6 = v0->f3;
tn_arr *x_7 = t_6;
int64_t n_7 = x_7->len;
S_json_tree_Tree * *p_7 = x_7->p;
uint8_t t_7 = 1;
struct c_mesh_reduce_907 c_mesh_reduce_907 = { p_7, 0 };
if (tn_par(w_mesh_reduce_813, &c_mesh_reduce_907, sizeof c_mesh_reduce_907, n_7, 138, 1)) {
t_7 = !tn_par_any();
} else {
for (int64_t i_7 = 0; i_7 < n_7; i_7++) {
v2 = p_7[i_7];
uint8_t t_8 = f__is_number_graph_values(v2);
if (!t_8) { t_7 = 0; break; }
}
}
t_5 = t_7;
}
return t_5;
}
static inline tn_enum * f__wrong_graph_values(S_graph_values_Graph * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_graph_values_Common * t_1 = v0->f0;
tn_arr * t_2 = t_1->f0;
static const struct { int32_t len; char d[15]; } s_3 = { 14, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,0 } };
tn_str * t_4 = tn_concat(((tn_str *)&s_3), v1);
tn_str * t_5 = tn_keep_ks(t_4, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 8, ks);
#else
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 4, ks);
#endif
((tn_str * *)t_2->p)[t_2->len++] = t_5;
return ((tn_enum *)&tags[1]);
}
static inline uint8_t f__refuse_graph_values(S_graph_values_Graph * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_graph_values_Common * t_1 = v0->f0;
tn_arr * t_2 = t_1->f0;
static const struct { int32_t len; char d[15]; } s_3 = { 14, { 118,102,120,32,103,114,97,112,104,32,118,50,58,32,0 } };
tn_str * t_4 = tn_concat(((tn_str *)&s_3), v1);
tn_str * t_5 = tn_keep_ks(t_4, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 8, ks);
#else
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 4, ks);
#endif
((tn_str * *)t_2->p)[t_2->len++] = t_5;
return 0;
}
static __attribute__((always_inline)) inline uint8_t f__same_type__6(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static __attribute__((always_inline)) inline uint8_t f__same_type__5(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type__6(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type__6(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static __attribute__((always_inline)) inline uint8_t f__same_type__4(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type__5(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type__5(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static __attribute__((always_inline)) inline uint8_t f__same_type__3(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type__4(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type__4(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static __attribute__((always_inline)) inline uint8_t f__same_type__2(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type__3(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type__3(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static __attribute__((always_inline)) inline uint8_t f__same_type__1(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type__2(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type__2(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__same_type(S_json_tree_Tree * v0, S_json_tree_Tree * v1) {
int32_t v2;
int32_t v3;
int32_t t_1 = v0->f0;
int32_t t_2 = v1->f0;
uint8_t t_3 = (t_1 != t_2);
if (!t_3) {
tn_arr * t_4 = v0->f3;
int32_t t_5 = t_4->len;
tn_arr * t_6 = v1->f3;
int32_t t_7 = t_6->len;
t_3 = (t_5 != t_7);
}
if (t_3) {
return 0;
}
tn_arr * t_8 = v0->f3;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
tn_arr *r_11 = v0->f2; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
tn_arr *r_12 = v0->f3; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_10, l_11) && tn_fits(INT64_C(0), 0, t_10, l_12), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_13;
int32_t t_14 = v0->f0;
uint8_t t_15 = (t_14 == 5);
switch (t_15) {
case INT64_C(1):
{
tn_str * t_16 = ((tn_str * *)d_11)[(int64_t)v2];
int32_t t_17 = f_place_json_tree(v1, t_16);
t_13 = t_17;
break;
}
default: {
t_13 = v2;
break;
}
}
v3 = t_13;
uint8_t t_18 = (v3 < 0);
if (!t_18) {
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)d_12)[(int64_t)v2];
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805929, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
uint8_t t_23 = f__same_type__1(t_19, t_22);
t_18 = (!t_23);
}
if (t_18) {
return 0;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) {
int32_t t_24;
int32_t t_25 = v0->f0;
uint8_t t_26 = (t_25 == 5);
switch (t_26) {
case INT64_C(1):
{
tn_arr * t_27 = v0->f2;
int64_t t_28 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753805928, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
int32_t t_30 = f_place_json_tree(v1, t_29);
t_24 = t_30;
break;
}
default: {
t_24 = v2;
break;
}
}
v3 = t_24;
uint8_t t_31 = (v3 < 0);
if (!t_31) {
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753805929, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753805929, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
uint8_t t_38 = f__same_type__1(t_34, t_37);
t_31 = (!t_38);
}
if (t_31) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f_is_id_graph_values(tn_str * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
int64_t a_3 = 0, n_3 = tn_range_len(a_3, t_2, 15753805934);
uint8_t t_3 = 1;
struct c_mesh_reduce_908 c_mesh_reduce_908 = { a_3, 0, v0 };
if (tn_par(w_mesh_reduce_814, &c_mesh_reduce_908, sizeof c_mesh_reduce_908, n_3, 33, 1)) {
t_3 = !tn_par_any();
} else {
for (int64_t i_3 = 0; i_3 < n_3; i_3++) {
v1 = a_3 + i_3;
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_4, v0->len);
int32_t t_5 = (uint8_t)v0->d[t_4];
uint8_t t_6 = (t_5 >= 97);
if (t_6) {
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_7, v0->len);
int32_t t_8 = (uint8_t)v0->d[t_7];
t_6 = (t_8 <= 122);
}
uint8_t t_9 = t_6;
if (!t_9) {
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_10, v0->len);
int32_t t_11 = (uint8_t)v0->d[t_10];
uint8_t t_12 = (t_11 >= 65);
if (t_12) {
int64_t t_13 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_13, v0->len);
int32_t t_14 = (uint8_t)v0->d[t_13];
t_12 = (t_14 <= 90);
}
t_9 = t_12;
}
uint8_t t_15 = t_9;
if (!t_15) {
int64_t t_16 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_16, v0->len);
int32_t t_17 = (uint8_t)v0->d[t_16];
uint8_t t_18 = (t_17 >= 48);
if (t_18) {
int64_t t_19 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_19, v0->len);
int32_t t_20 = (uint8_t)v0->d[t_19];
t_18 = (t_20 <= 57);
}
t_15 = t_18;
}
uint8_t t_21 = t_15;
if (!t_21) {
int64_t t_22 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_22, v0->len);
int32_t t_23 = (uint8_t)v0->d[t_22];
t_21 = (t_23 == 95);
}
uint8_t t_24 = t_21;
if (!t_24) {
int64_t t_25 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v0->len, 0)) tn_panic(1, 15753805934, t_25, v0->len);
int32_t t_26 = (uint8_t)v0->d[t_25];
t_24 = (t_26 == 45);
}
if (!t_24) { t_3 = 0; break; }
}
}
uint8_t t_27 = t_3;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
static tn_enum * f_graph_graph_values(S_json_tree_Tree * v0, S_json_tree_Tree * v1, S_json_tree_Tree * v2, S_graph_values_Common * v3) {
S_graph_values_Graph * v4;
tn_map * t_1 = tn_map_new(0);
tn_arr * t_2 = v0->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_3 = tn_arr_new(0, 8, 15753805938);
tn_arr * t_4 = tn_arr_new(0, 8, 15753805938);
#else
tn_arr * t_3 = tn_arr_new(0, 4, 15753805938);
tn_arr * t_4 = tn_arr_new(0, 4, 15753805938);
#endif
tn_arr * t_5 = tn_del_arr_new(0, 0, 1, 5187, 15753805938);
tn_arr * t_6 = tn_del_arr_new(0, 0, 1, 5187, 15753805938);
tn_arr * t_7 = tn_del_arr_new(0, 0, 4, 5180, 15753805938);
tn_arr * t_8 = tn_del_arr_new(0, 0, 1, 5187, 15753805938);
tn_map * t_9 = tn_map_new(0);
S_graph_values_Graph * t_10 = tn_alloc(sizeof(S_graph_values_Graph));
t_10->f0 = v3;
t_10->f1 = v1;
t_10->f2 = v2;
t_10->f3 = t_1;
t_10->f4 = t_2;
t_10->f5 = t_3;
t_10->f6 = t_4;
t_10->f7 = t_5;
t_10->f8 = t_6;
t_10->f9 = t_7;
t_10->f10 = t_8;
t_10->f11 = t_9;
v4 = t_10;
tn_enum * t_11;
uint8_t t_12 = f__ready_graph_values(v4, v0);
uint8_t t_13 = t_12;
switch (t_13) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_enum * t_14 = tn_alloc(sizeof(V_c372f54f));
#else
tn_enum * t_14 = tn_alloc(sizeof(V_3644da71));
#endif
t_14->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_c372f54f *)t_14)->f0 = v4;
#else
((V_3644da71 *)t_14)->f0 = v4;
#endif
t_11 = t_14;
break;
}
default: {
t_11 = ((tn_enum *)&tags[1]);
break;
}
}
return t_11;
}
static inline uint8_t f__ready_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1) {
int32_t v2;
tn_str * v3;
int32_t v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_str * v7;
tn_str * v8;
int32_t t_1 = v1->f0;
uint8_t t_2 = (t_1 != 4);
if (!t_2) {
tn_arr * t_3 = v1->f3;
int32_t t_4 = t_3->len;
t_2 = (t_4 > 256);
}
if (t_2) {
static const struct { int32_t len; char d[17]; } s_5 = { 16, { 105,110,118,97,108,105,100,32,118,50,32,110,111,100,101,115,0 } };
uint8_t t_6 = f__refuse_graph_values(v0, ((tn_str *)&s_5));
return t_6;
}
S_json_tree_Tree * t_7 = v0->f1;
int32_t t_8 = t_7->f0;
uint8_t t_9 = (t_8 != 5);
if (t_9) {
S_json_tree_Tree * t_10 = v0->f1;
int32_t t_11 = t_10->f0;
t_9 = (t_11 != 0);
}
if (t_9) {
static const struct { int32_t len; char d[29]; } s_12 = { 28, { 112,97,114,97,109,101,116,101,114,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
uint8_t t_13 = f__refuse_graph_values(v0, ((tn_str *)&s_12));
return t_13;
}
S_json_tree_Tree * t_14 = v0->f2;
int32_t t_15 = t_14->f0;
if ((t_15 != 5)) {
static const struct { int32_t len; char d[28]; } s_16 = { 27, { 111,118,101,114,114,105,100,101,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
uint8_t t_17 = f__refuse_graph_values(v0, ((tn_str *)&s_16));
return t_17;
}
S_json_tree_Tree * t_18 = v0->f2;
tn_arr * t_19 = t_18->f2;
int32_t t_20 = t_19->len;
int32_t t_21 = t_20;
tn_side sv0; tn_side_enter(&sv0);
char *m_22 = tn_mark();
int64_t dr_23 = tn_del_in();
{
for (v2 = 0; v2 < t_21; v2++) { tn_release(m_22); tn_del_round(dr_23);
S_json_tree_Tree * t_24 = v0->f2;
tn_arr * t_25 = t_24->f2;
int64_t t_26 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 15753805947, t_26, t_25->len);
tn_str * t_27 = ((tn_str * *)t_25->p)[t_26];
v3 = t_27;
S_json_tree_Tree * t_28 = v0->f1;
int32_t t_29 = f_place_json_tree(t_28, v3);
v4 = t_29;
if ((v4 < 0)) {
static const struct { int32_t len; char d[29]; } s_30 = { 28, { 117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,111,118,101,114,114,105,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_31 = { 1, { 39,0 } };
tn_str * t_32 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_30), v3, ((tn_str *)&s_31) }, 3);
tn_ks = &sv0; tn_ksd = 0;
uint8_t t_33 = f__refuse_graph_values(v0, t_32);
uint8_t t_34 = t_33;
tn_side_exit(&sv0);
uint8_t t_35 = t_34;
tn_del_out(dr_23);
return t_35;
}
S_json_tree_Tree * t_36 = v0->f1;
tn_arr * t_37 = t_36->f3;
int64_t t_38 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 15753805950, t_38, t_37->len);
S_json_tree_Tree * t_39 = ((S_json_tree_Tree * *)t_37->p)[t_38];
S_json_tree_Tree * t_40 = v0->f2;
tn_arr * t_41 = t_40->f3;
int64_t t_42 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753805950, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
uint8_t t_44 = f__same_type(t_39, t_43);
if ((!t_44)) {
static const struct { int32_t len; char d[21]; } s_45 = { 20, { 112,97,114,97,109,101,116,101,114,32,111,118,101,114,114,105,100,101,32,39,0 } };
static const struct { int32_t len; char d[23]; } s_46 = { 22, { 39,32,104,97,115,32,97,32,100,105,102,102,101,114,101,110,116,32,116,121,112,101,0 } };
tn_str * t_47 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_45), v3, ((tn_str *)&s_46) }, 3);
tn_ks = &sv0; tn_ksd = 0;
uint8_t t_48 = f__refuse_graph_values(v0, t_47);
uint8_t t_49 = t_48;
tn_side_exit(&sv0);
uint8_t t_50 = t_49;
tn_del_out(dr_23);
return t_50;
}
}
tn_release(m_22); tn_del_round(dr_23);
}
tn_side_exit(&sv0); tn_del_out(dr_23);
tn_arr * t_51 = v0->f4;
int32_t t_52 = t_51->len;
int32_t t_53 = t_52;
{
for (v5 = 0; v5 < t_53; v5++) {
tn_arr * t_54 = v0->f4;
int64_t t_55 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)t_54->len, 0)) tn_panic(1, 15753805953, t_55, t_54->len);
S_json_tree_Tree * t_56 = ((S_json_tree_Tree * *)t_54->p)[t_55];
v6 = t_56;
static const struct { int32_t len; char d[3]; } s_57 = { 2, { 105,100,0 } };
uint8_t t_58 = f_is_text_json_tree(v6, ((tn_str *)&s_57));
uint8_t t_59 = (!t_58);
if (!t_59) {
static const struct { int32_t len; char d[5]; } s_60 = { 4, { 116,121,112,101,0 } };
uint8_t t_61 = f_is_text_json_tree(v6, ((tn_str *)&s_60));
t_59 = (!t_61);
}
if (t_59) {
static const struct { int32_t len; char d[36]; } s_62 = { 35, { 118,50,32,110,111,100,101,32,114,101,113,117,105,114,101,115,32,115,116,114,105,110,103,32,105,100,32,97,110,100,32,116,121,112,101,0 } };
uint8_t t_63 = f__refuse_graph_values(v0, ((tn_str *)&s_62));
return t_63;
}
static const struct { int32_t len; char d[3]; } s_64 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_65 = { 0, { 0 } };
tn_str * t_66 = f_text_of_json_tree(v6, ((tn_str *)&s_64), ((tn_str *)&s_65));
v7 = t_66;
static const struct { int32_t len; char d[1]; } s_67 = { 0, { 0 } };
uint8_t t_68 = ((uint8_t)tn_streq(v7, ((tn_str *)&s_67)));
if (!t_68) {
int32_t t_69 = v7->len;
t_68 = (t_69 > 64);
}
if (t_68) {
static const struct { int32_t len; char d[29]; } s_70 = { 28, { 110,111,100,101,32,105,100,32,108,101,110,103,116,104,32,109,117,115,116,32,98,101,32,49,46,46,54,52,0 } };
uint8_t t_71 = f__refuse_graph_values(v0, ((tn_str *)&s_70));
return t_71;
}
uint8_t t_72 = f_is_id_graph_values(v7);
if ((!t_72)) {
static const struct { int32_t len; char d[18]; } s_73 = { 17, { 105,110,118,97,108,105,100,32,110,111,100,101,32,105,100,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_74 = { 1, { 39,0 } };
tn_str * t_75 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_73), v7, ((tn_str *)&s_74) }, 3);
uint8_t t_76 = f__refuse_graph_values(v0, t_75);
return t_76;
}
tn_map * t_77 = v0->f3;
uint8_t t_78 = tn_map_find(t_77, (int64_t)v7, 1) != 0;
if (t_78) {
static const struct { int32_t len; char d[17]; } s_79 = { 16, { 100,117,112,108,105,99,97,116,101,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_80 = { 1, { 39,0 } };
tn_str * t_81 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_79), v7, ((tn_str *)&s_80) }, 3);
uint8_t t_82 = f__refuse_graph_values(v0, t_81);
return t_82;
}
tn_map * t_83 = v0->f3;
*(int32_t *)tn_map_put(t_83, (int64_t)v7, 1) = v5;
static const struct { int32_t len; char d[5]; } s_84 = { 4, { 116,121,112,101,0 } };
static const struct { int32_t len; char d[1]; } s_85 = { 0, { 0 } };
tn_str * t_86 = f_text_of_json_tree(v6, ((tn_str *)&s_84), ((tn_str *)&s_85));
v8 = t_86;
tn_arr * t_87 = v0->f5;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_87->len == t_87->cap, 0)) tn_grow(t_87, 8);
#else
if (__builtin_expect(t_87->len == t_87->cap, 0)) tn_grow(t_87, 4);
#endif
((tn_str * *)t_87->p)[t_87->len++] = v8;
tn_arr * t_88 = v0->f6;
static const struct { int32_t len; char d[11]; } s_89 = { 10, { 112,114,111,112,101,114,116,105,101,115,0 } };
S_json_tree_Tree * t_90 = f_part_json_tree(v6, ((tn_str *)&s_89));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_88->len == t_88->cap, 0)) tn_grow(t_88, 8);
#else
if (__builtin_expect(t_88->len == t_88->cap, 0)) tn_grow(t_88, 4);
#endif
((S_json_tree_Tree * *)t_88->p)[t_88->len++] = t_90;
tn_arr * t_91 = v0->f7;
uint8_t t_92 = f_is_value_graph_values(v8);
tn_del_alive(t_91, 0, 15753805963);
if (__builtin_expect(t_91->len == t_91->cap, 0)) tn_grow(t_91, 1);
((tn_u8 *)t_91->p)[t_91->len++] = t_92;
tn_arr * t_93 = v0->f8;
tn_del_alive(t_93, 0, 15753805964);
if (__builtin_expect(t_93->len == t_93->cap, 0)) tn_grow(t_93, 1);
((tn_u8 *)t_93->p)[t_93->len++] = 0;
tn_arr * t_94 = v0->f9;
tn_del_alive(t_94, 0, 15753805965);
if (__builtin_expect(t_94->len == t_94->cap, 0)) tn_grow(t_94, 4);
((int32_t *)t_94->p)[t_94->len++] = (-1);
tn_arr * t_95 = v0->f10;
tn_del_alive(t_95, 0, 15753805966);
if (__builtin_expect(t_95->len == t_95->cap, 0)) tn_grow(t_95, 1);
((tn_u8 *)t_95->p)[t_95->len++] = 0;
}

}

return 1;
}
static inline int32_t f_value_place(S_graph_values_Graph * v0, tn_str * v1) {
int32_t v2;
int32_t t_1;
tn_map * t_2 = v0->f3;
uint8_t t_3 = tn_map_find(t_2, (int64_t)v1, 1) != 0;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(1):
{
tn_map * t_5 = v0->f3;
int32_t t_6 = *(int32_t *)tn_map_at(t_5, (int64_t)v1, 1, 15753805973);
t_1 = t_6;
break;
}
default: {
t_1 = (-1);
break;
}
}
v2 = t_1;
int32_t t_7;
uint8_t t_8 = (v2 >= 0);
if (t_8) {
tn_arr * t_9 = v0->f7;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15753805974, t_10, t_9->len);
uint8_t t_11 = ((tn_u8 *)t_9->p)[t_10];
t_8 = t_11;
}
uint8_t t_12 = t_8;
switch (t_12) {
case INT64_C(1):
{
t_7 = v2;
break;
}
default: {
t_7 = (-1);
break;
}
}
return t_7;
}
static __attribute__((always_inline)) inline uint8_t f__named_graph_values__6(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__named_graph_values__5(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values__6(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__named_graph_values__4(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values__5(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__named_graph_values__3(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values__4(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__named_graph_values__2(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values__3(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__named_graph_values__1(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values__2(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static inline uint8_t f__named_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_arr * v2, int32_t v3) {
tn_str * v4;
int32_t v5;
S_json_tree_Tree * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v3 > 40)) {
static const struct { int32_t len; char d[35]; } s_1 = { 34, { 100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,110,101,115,116,105,110,103,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f__refuse_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = v1->f0;
if ((t_3 == 5)) {
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 36,110,111,100,101,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 36,99,117,114,118,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_6 = tn_arr_new(2, 8, 15753805981);
#else
tn_arr * t_6 = tn_arr_new(2, 4, 15753805981);
#endif
((tn_str * *)t_6->p)[0] = ((tn_str *)&s_4);
((tn_str * *)t_6->p)[1] = ((tn_str *)&s_5);
tn_arr * t_7 = t_6;
tn_side sv0; tn_side_enter(&sv0);
char *m_8 = tn_mark();
int64_t dr_9 = tn_del_in();
for (int64_t it_7 = 0; it_7 < t_7->len; it_7++) { tn_release(m_8); tn_del_round(dr_9);
v4 = ((tn_str * *)t_7->p)[it_7];
int32_t t_10 = f_place_json_tree(v1, v4);
v5 = t_10;
if ((v5 < 0)) {
continue;
}
tn_arr * t_11 = v1->f3;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 15753805984, t_12, t_11->len);
S_json_tree_Tree * t_13 = ((S_json_tree_Tree * *)t_11->p)[t_12];
int32_t t_14 = t_13->f0;
if ((t_14 != 3)) {
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 32,114,101,102,101,114,101,110,99,101,32,109,117,115,116,32,98,101,32,97,32,115,116,114,105,110,103,0 } };
tn_str * t_16 = tn_concat(v4, ((tn_str *)&s_15));
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_17 = f__refuse_graph_values(v0, t_16);
uint8_t t_18 = t_17;
tn_side_exit(&sv0);
uint8_t t_19 = t_18;
tn_del_out(dr_9);
return t_19;
}
tn_arr * t_20 = v1->f3;
int64_t t_21 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 15753805985, t_21, t_20->len);
S_json_tree_Tree * t_22 = ((S_json_tree_Tree * *)t_20->p)[t_21];
tn_str * t_23 = t_22->f1;
tn_str * t_24 = tn_keep_ks(t_23, (ks ? ks : &sv0));
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 8, (ks ? ks : &sv0));
#else
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow_in(v2, 4, (ks ? ks : &sv0));
#endif
((tn_str * *)v2->p)[v2->len++] = t_24;
uint8_t t_25 = 1;
tn_side_exit(&sv0);
uint8_t t_26 = t_25;
tn_del_out(dr_9);
return t_26;
}
tn_release(m_8); tn_del_round(dr_9);
tn_side_exit(&sv0); tn_del_out(dr_9);
}
tn_arr * t_27 = v1->f3;
tn_arr * t_28 = t_27;
tn_side sv1; tn_side_enter(&sv1);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v6 = ((S_json_tree_Tree * *)t_28->p)[it_28];
tn_ks = (ks ? ks : &sv1); tn_ksd = 0;
uint8_t t_31 = f__named_graph_values__1(v0, v6, v2, (v3 + 1));
if ((!t_31)) {
uint8_t t_32 = 0;
tn_side_exit(&sv1);
uint8_t t_33 = t_32;
tn_del_out(dr_30);
return t_33;
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv1); tn_del_out(dr_30);
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__check_graph_values__6(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__check_graph_values__5(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values__6(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__check_graph_values__4(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values__5(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__check_graph_values__3(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values__4(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__check_graph_values__2(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values__3(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static __attribute__((always_inline)) inline uint8_t f__check_graph_values__1(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values__2(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static inline uint8_t f__check_graph_values(S_graph_values_Graph * v0, tn_str * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
tn_str * v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = f_value_place(v0, v1);
v3 = t_1;
if ((v3 < 0)) {
static const struct { int32_t len; char d[26]; } s_2 = { 25, { 117,110,107,110,111,119,110,32,100,97,116,97,32,100,101,112,101,110,100,101,110,99,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 39,0 } };
tn_str * t_4 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_2), v1, ((tn_str *)&s_3) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f__refuse_graph_values(v0, t_4);
return t_5;
}
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806002, t_6, v2->len);
int32_t t_7 = ((int32_t *)v2->p)[t_6];
if ((t_7 == 2)) {
return 1;
}
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806003, t_8, v2->len);
int32_t t_9 = ((int32_t *)v2->p)[t_8];
if ((t_9 == 1)) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,105,110,118,111,108,118,105,110,103,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 39,0 } };
tn_str * t_12 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), v1, ((tn_str *)&s_11) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_13 = f__refuse_graph_values(v0, t_12);
return t_13;
}
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806004, t_14, v2->len);
((int32_t *)v2->p)[t_14] = 1;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_15 = tn_arr_new(0, 8, 15753806005);
#else
tn_arr * t_15 = tn_arr_new(0, 4, 15753806005);
#endif
v4 = t_15;
tn_arr * t_16 = v0->f6;
int64_t t_17 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 15753806006, t_17, t_16->len);
S_json_tree_Tree * t_18 = ((S_json_tree_Tree * *)t_16->p)[t_17];
tn_ks = ks; tn_ksd = 0;
uint8_t t_19 = f__named_graph_values(v0, t_18, v4, 0);
if ((!t_19)) {
return 0;
}
tn_arr * t_20 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_21 = tn_mark();
int64_t dr_22 = tn_del_in();
for (int64_t it_20 = 0; it_20 < t_20->len; it_20++) { tn_release(m_21); tn_del_round(dr_22);
v5 = ((tn_str * *)t_20->p)[it_20];
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_23 = f__check_graph_values__1(v0, v5, v2);
if ((!t_23)) {
uint8_t t_24 = 0;
tn_side_exit(&sv0);
uint8_t t_25 = t_24;
tn_del_out(dr_22);
return t_25;
}
}
tn_release(m_21); tn_del_round(dr_22);
tn_side_exit(&sv0); tn_del_out(dr_22);
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 15753806010, t_26, v2->len);
((int32_t *)v2->p)[t_26] = 2;
return 1;
}
static inline uint8_t f_sound_graph_values(S_graph_values_Graph * v0) {
tn_arr * v1;
tn_arr * v2;
tn_str * v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f4;
int32_t t_2 = t_1->len;
tn_arr * t_3 = tn_del_arr_fill(t_2, &(int32_t){ 0 }, 4, 5180, 15753806016);
v1 = t_3;
tn_map * t_4 = v0->f3;
tn_arr * t_5 = tn_map_keys(t_4, 10, 15753806017);
v2 = t_5;
tn_sort(v2, 10);
tn_arr * t_6 = v2;
tn_side sv0; tn_side_enter(&sv0);
char *m_7 = tn_mark();
int64_t dr_8 = tn_del_in();
for (int64_t it_6 = 0; it_6 < t_6->len; it_6++) { tn_release(m_7); tn_del_round(dr_8);
v3 = ((tn_str * *)t_6->p)[it_6];
tn_arr * t_9 = v0->f7;
tn_map * t_10 = v0->f3;
int32_t t_11 = *(int32_t *)tn_map_at(t_10, (int64_t)v3, 1, 15753806020);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15753806020, t_12, t_9->len);
uint8_t t_13 = ((tn_u8 *)t_9->p)[t_12];
uint8_t t_14 = t_13;
if (t_14) {
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
uint8_t t_15 = f__check_graph_values(v0, v3, v1);
t_14 = (!t_15);
}
if (t_14) {
uint8_t t_16 = 0;
tn_side_exit(&sv0);
uint8_t t_17 = t_16;
tn_del_out(dr_8);
return t_17;
}
}
tn_release(m_7); tn_del_round(dr_8);
tn_side_exit(&sv0); tn_del_out(dr_8);
return 1;
}
static inline uint8_t f__step_graph_values(S_graph_values_Graph * v0) {
tn_arr * v1;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_graph_values_Common * t_1 = v0->f0;
tn_arr * t_2 = t_1->f3;
v1 = t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 15753806027, t_3, v1->len);
int32_t t_4 = ((int32_t *)v1->p)[t_3];
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 15753806027, 0, 0);
((int32_t *)v1->p)[t_3] = t_5;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 15753806028, t_6, v1->len);
int32_t t_7 = ((int32_t *)v1->p)[t_6];
if ((t_7 <= 1000000)) {
return 1;
}
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 15753806029, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
if ((t_9 == (1000000 + 1))) {
static const struct { int32_t len; char d[32]; } s_10 = { 31, { 118,97,108,117,101,32,103,114,97,112,104,32,101,118,97,108,117,97,116,105,111,110,32,101,120,99,101,101,100,115,32,0 } };
_Alignas(8) char b_11[72];
tn_str * t_12 = tn_str_int_at(b_11, 1000000);
static const struct { int32_t len; char d[61]; } s_13 = { 60, { 32,115,116,101,112,115,32,40,116,111,111,32,109,97,110,121,32,115,104,97,114,101,100,32,114,101,102,101,114,101,110,99,101,115,32,111,114,32,110,101,115,116,101,100,32,102,117,110,99,116,105,111,110,32,99,97,108,108,115,41,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_10), t_12, ((tn_str *)&s_13) }, 3);
tn_ks = ks; tn_ksd = 0;
uint8_t t_15 = f__refuse_graph_values(v0, t_14);
}
return 0;
}
static inline uint8_t f__has_age(S_graph_values_Graph * v0, tn_str * v1) {
int32_t v2;
uint8_t v3;
void *hit_1 = 0;
tn_map * t_2 = v0->f3;
uint8_t t_3 = (hit_1 = tn_map_find(t_2, (int64_t)v1, 1)) != 0;
if ((!t_3)) {
return 1;
}
tn_map * t_4 = v0->f3;
int32_t t_5 = *(int32_t *)(hit_1 ? hit_1 : tn_map_at(t_4, (int64_t)v1, 1, 15753806036));
v2 = t_5;
tn_arr * t_6 = v0->f9;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 15753806037, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
if ((t_8 >= 0)) {
tn_arr * t_9 = v0->f9;
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15753806037, t_10, t_9->len);
int32_t t_11 = ((int32_t *)t_9->p)[t_10];
return (t_11 == 1);
}
tn_arr * t_12 = v0->f5;
int64_t t_13 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 15753806038, t_13, t_12->len);
tn_str * t_14 = ((tn_str * *)t_12->p)[t_13];
static const struct { int32_t len; char d[14]; } s_15 = { 13, { 65,103,101,78,111,114,109,97,108,105,122,101,100,0 } };
uint8_t t_16 = ((uint8_t)tn_streq(t_14, ((tn_str *)&s_15)));
if (!t_16) {
tn_arr * t_17 = v0->f5;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 15753806038, t_18, t_17->len);
tn_str * t_19 = ((tn_str * *)t_17->p)[t_18];
static const struct { int32_t len; char d[13]; } s_20 = { 12, { 70,117,110,99,116,105,111,110,67,97,108,108,0 } };
t_16 = ((uint8_t)tn_streq(t_19, ((tn_str *)&s_20)));
}
if (t_16) {
tn_arr * t_21 = v0->f9;
int64_t t_22 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 15753806039, t_22, t_21->len);
((int32_t *)t_21->p)[t_22] = 1;
return 1;
}
tn_arr * t_23 = v0->f10;
int64_t t_24 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 15753806042, t_24, t_23->len);
uint8_t t_25 = ((tn_u8 *)t_23->p)[t_24];
if (t_25) {
return 1;
}
tn_arr * t_26 = v0->f10;
int64_t t_27 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 15753806043, t_27, t_26->len);
((tn_u8 *)t_26->p)[t_27] = 1;
tn_arr * t_28 = v0->f6;
int64_t t_29 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 15753806044, t_29, t_28->len);
S_json_tree_Tree * t_30 = ((S_json_tree_Tree * *)t_28->p)[t_29];
uint8_t t_31 = f__names_age(v0, t_30, 0);
v3 = t_31;
tn_arr * t_32 = v0->f10;
int64_t t_33 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 15753806045, t_33, t_32->len);
((tn_u8 *)t_32->p)[t_33] = 0;
tn_arr * t_34 = v0->f9;
int64_t t_35 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 15753806046, t_35, t_34->len);
((int32_t *)t_34->p)[t_35] = ((int32_t)(v3));
return v3;
}
static inline uint8_t f__names_age(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2) {
int32_t v3;
S_json_tree_Tree * v4;
if ((v2 > 64)) {
return 1;
}
int32_t t_1 = v1->f0;
if ((t_1 == 5)) {
static const struct { int32_t len; char d[6]; } s_2 = { 5, { 36,110,111,100,101,0 } };
int32_t t_3 = f_place_json_tree(v1, ((tn_str *)&s_2));
v3 = t_3;
if ((v3 >= 0)) {
tn_arr * t_4 = v1->f3;
int64_t t_5 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 15753806054, t_5, t_4->len);
S_json_tree_Tree * t_6 = ((S_json_tree_Tree * *)t_4->p)[t_5];
int32_t t_7 = t_6->f0;
uint8_t t_8 = (t_7 != 3);
if (!t_8) {
tn_arr * t_9 = v1->f3;
int64_t t_10 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 15753806054, t_10, t_9->len);
S_json_tree_Tree * t_11 = ((S_json_tree_Tree * *)t_9->p)[t_10];
tn_str * t_12 = t_11->f1;
uint8_t t_13 = f__has_age(v0, t_12);
t_8 = t_13;
}
return t_8;
}
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 36,99,117,114,118,101,0 } };
uint8_t t_15 = f_has_name_json_tree(v1, ((tn_str *)&s_14));
if (t_15) {
return 0;
}
}
tn_arr * t_16 = v1->f3;
uint8_t t_17 = 0;
for (int64_t i_17 = 0; i_17 < t_16->len; i_17++) {
v4 = ((S_json_tree_Tree * *)t_16->p)[i_17];
uint8_t t_18 = f__names_age(v0, v4, (v2 + 1));
if ((t_17 = t_18)) break;
}
return t_17;
}
static tn_enum * f__parameter_graph_values(S_graph_values_Graph * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_json_tree_Tree * t_1 = v0->f1;
int32_t t_2 = f_place_json_tree(t_1, v1);
v2 = t_2;
if ((v2 < 0)) {
static const struct { int32_t len; char d[20]; } s_3 = { 19, { 117,110,107,110,111,119,110,32,112,97,114,97,109,101,116,101,114,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 39,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v1, ((tn_str *)&s_4) }, 3);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_6 = f__wrong_graph_values(v0, t_5);
return t_6;
}
S_json_tree_Tree * t_7 = v0->f2;
int32_t t_8 = f_place_json_tree(t_7, v1);
v3 = t_8;
tn_enum * t_9;
uint8_t t_10 = (v3 >= 0);
switch (t_10) {
case INT64_C(1):
{
S_json_tree_Tree * t_11 = v0->f2;
tn_arr * t_12 = t_11->f3;
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 15753806064, t_13, t_12->len);
S_json_tree_Tree * t_14 = ((S_json_tree_Tree * *)t_12->p)[t_13];
#if __SIZEOF_POINTER__ == 8
tn_enum * t_15 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_15 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_15->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_15)->f0 = t_14;
#else
((V_929f09d7_2 *)t_15)->f0 = t_14;
#endif
t_9 = t_15;
break;
}
default: {
S_json_tree_Tree * t_16 = v0->f1;
tn_arr * t_17 = t_16->f3;
int64_t t_18 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 15753806064, t_18, t_17->len);
S_json_tree_Tree * t_19 = ((S_json_tree_Tree * *)t_17->p)[t_18];
#if __SIZEOF_POINTER__ == 8
tn_enum * t_20 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_20 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_20->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_20)->f0 = t_19;
#else
((V_929f09d7_2 *)t_20)->f0 = t_19;
#endif
t_9 = t_20;
break;
}
}
return t_9;
}
static __attribute__((always_inline)) inline int32_t f__common_part__6(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static __attribute__((always_inline)) inline int32_t f__common_part__5(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part__6(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static __attribute__((always_inline)) inline int32_t f__common_part__4(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part__5(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static __attribute__((always_inline)) inline int32_t f__common_part__3(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part__4(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static __attribute__((always_inline)) inline int32_t f__common_part__2(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part__3(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static __attribute__((always_inline)) inline int32_t f__common_part__1(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part__2(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int32_t f__common_part(int32_t v0, int32_t v1) {
int32_t t_1;
uint8_t t_2 = (v1 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = v0;
break;
}
default: {
if (__builtin_expect(v1 == 0, 0)) tn_panic(2, 15753806067, 0, 0);
if (__builtin_expect(v1 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806067, 0, 0);
int32_t t_3 = f__common_part__1(v1, (v0 % v1));
t_1 = t_3;
break;
}
}
return t_1;
}
static inline S_graph_values_Age f__age(int32_t v0, int32_t v1) {
int32_t v2;
int32_t t_1; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_1), 0)) tn_panic(217, 15753806071, 0, 0);
int32_t t_2 = f__common_part(v0, t_1);
v2 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_3), 0)) tn_panic(217, 15753806072, 0, 0);
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 15753806072, 0, 0);
if (__builtin_expect(v2 == -1 && t_3 == INT32_MIN, 0)) tn_panic(3, 15753806072, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow((t_3 / v2), 64, &t_4), 0)) tn_panic(217, 15753806072, 0, 0);
if (__builtin_expect(v2 == 0, 0)) tn_panic(2, 15753806072, 0, 0);
if (__builtin_expect(v2 == -1 && v0 == INT32_MIN, 0)) tn_panic(3, 15753806072, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, (v0 / v2), &t_5), 0)) tn_panic(217, 15753806072, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 15753806072, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_7), 0)) tn_panic(217, 15753806072, 0, 0);
return ((S_graph_values_Age){ .f0 = t_6, .f1 = (((double)v0) / ((double)t_7)) });
}
static tn_enum * f__curve_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2) {
S_json_tree_Tree * v3;
int32_t v4;
tn_arr * v5;
int32_t v6;
S_graph_values_Age v7;
S_json_tree_Tree * v8;
S_json_tree_Tree * v9;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 36,99,117,114,118,101,0 } };
S_json_tree_Tree * t_2 = f_part_json_tree(v1, ((tn_str *)&s_1));
v3 = t_2;
int32_t t_3 = v3->f0;
if ((t_3 != 3)) {
static const struct { int32_t len; char d[41]; } s_4 = { 40, { 36,99,117,114,118,101,32,109,117,115,116,32,114,101,102,101,114,101,110,99,101,32,97,32,115,99,97,108,97,114,32,100,97,116,97,32,110,111,100,101,0 } };
tn_enum * t_5 = f__wrong_graph_values(v0, ((tn_str *)&s_4));
return t_5;
}
static const struct { int32_t len; char d[8]; } s_6 = { 7, { 115,97,109,112,108,101,115,0 } };
int32_t t_7 = f_whole_of(v1, ((tn_str *)&s_6), 33);
v4 = t_7;
tn_arr * t_8 = v1->f3;
int32_t t_9 = t_8->len;
uint8_t t_10 = (t_9 != 1);
if (t_10) {
tn_arr * t_11 = v1->f3;
int32_t t_12 = t_11->len;
uint8_t t_13 = (t_12 == 2);
if (t_13) {
static const struct { int32_t len; char d[8]; } s_14 = { 7, { 115,97,109,112,108,101,115,0 } };
uint8_t t_15 = f_has_name_json_tree(v1, ((tn_str *)&s_14));
t_13 = t_15;
}
t_10 = (!t_13);
}
uint8_t t_16 = t_10;
if (!t_16) {
t_16 = (v4 < 2);
}
uint8_t t_17 = t_16;
if (!t_17) {
t_17 = (v4 > 64);
}
if (t_17) {
static const struct { int32_t len; char d[33]; } s_18 = { 32, { 36,99,117,114,118,101,32,115,97,109,112,108,101,115,32,109,117,115,116,32,98,101,32,105,110,32,91,50,44,54,52,93,0 } };
tn_enum * t_19 = f__wrong_graph_values(v0, ((tn_str *)&s_18));
return t_19;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_20 = tn_arr_new(0, 8, 15753806082);
#else
tn_arr * t_20 = tn_arr_new(0, 4, 15753806082);
#endif
v5 = t_20;
int32_t t_21 = v4;
{
for (v6 = 0; v6 < t_21; v6++) {
S_graph_values_Age t_22 = f__age(v6, v4);
v7 = t_22;
S_json_tree_Tree * t_23;
tn_str * t_24 = v3->f1;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_25), 0)) tn_panic(217, 15753806085, 0, 0);
tn_enum * t_26 = f_value_graph_values(v0, t_24, t_25, v7);
tn_enum * t_27 = t_26;
switch (t_27->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_27)->f0;
#else
v8 = ((V_929f09d7_2 *)t_27)->f0;
#endif
t_23 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9 = t_23;
uint8_t t_28 = f__is_number_graph_values(v9);
if ((!t_28)) {
static const struct { int32_t len; char d[46]; } s_29 = { 45, { 36,99,117,114,118,101,32,101,120,112,114,101,115,115,105,111,110,32,109,117,115,116,32,114,101,116,117,114,110,32,97,32,102,105,110,105,116,101,32,115,99,97,108,97,114,0 } };
tn_enum * t_30 = f__wrong_graph_values(v0, ((tn_str *)&s_29));
return t_30;
}
double t_31 = v7.f1;
S_json_tree_Tree * t_32 = f_decimal_json_tree(t_31);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_33 = tn_arr_new(2, 8, 15753806087);
#else
tn_arr * t_33 = tn_arr_new(2, 4, 15753806087);
#endif
((S_json_tree_Tree * *)t_33->p)[0] = t_32;
((S_json_tree_Tree * *)t_33->p)[1] = v9;
S_json_tree_Tree * t_34 = f_list_json_tree(t_33);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 8);
#else
if (__builtin_expect(v5->len == v5->cap, 0)) tn_grow(v5, 4);
#endif
((S_json_tree_Tree * *)v5->p)[v5->len++] = t_34;
}

}

S_json_tree_Tree * t_35 = f_list_json_tree(v5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_36 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_36 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_36->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_36)->f0 = t_35;
#else
((V_929f09d7_2 *)t_36)->f0 = t_35;
#endif
return t_36;
}
static tn_enum * f_resolved_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1) {
tn_enum * t_1 = f__resolved_graph_values(v0, v1, 0, ((S_graph_values_Age){ .f0 = 0, .f1 = (0.0) }));
return t_1;
}
static __attribute__((always_inline)) inline tn_enum * f__resolved_graph_values__4(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2, S_graph_values_Age v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
if ((v2 > 40)) {
static const struct { int32_t len; char d[51]; } s_1 = { 50, { 118,97,108,117,101,32,110,101,115,116,105,110,103,32,111,114,32,101,120,112,114,101,115,115,105,111,110,32,103,114,97,112,104,32,101,120,99,101,101,100,115,32,100,101,112,116,104,32,52,48,0 } };
tn_enum * t_2 = f__wrong_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
uint8_t t_3 = f__step_graph_values(v0);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v1->f0;
uint8_t t_5 = (t_4 == 2);
if (t_5) {
uint8_t t_6 = f__is_number_graph_values(v1);
t_5 = (!t_6);
}
if (t_5) {
static const struct { int32_t len; char d[39]; } s_7 = { 38, { 110,111,110,102,105,110,105,116,101,32,111,114,32,117,110,98,111,117,110,100,101,100,32,110,117,109,101,114,105,99,32,108,105,116,101,114,97,108,0 } };
tn_enum * t_8 = f__wrong_graph_values(v0, ((tn_str *)&s_7));
return t_8;
}
int32_t t_9 = v1->f0;
uint8_t t_10 = (t_9 != 5);
if (t_10) {
int32_t t_11 = v1->f0;
t_10 = (t_11 != 4);
}
if (t_10) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_12)->f0 = v1;
#else
((V_929f09d7_2 *)t_12)->f0 = v1;
#endif
return t_12;
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 36,112,97,114,97,109,0 } };
int32_t t_15 = f_place_json_tree(v1, ((tn_str *)&s_14));
v4 = t_15;
if ((v4 >= 0)) {
tn_arr * t_16 = v1->f3;
int32_t t_17 = t_16->len;
uint8_t t_18 = (t_17 != 1);
if (!t_18) {
tn_arr * t_19 = v1->f3;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15753806103, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
int32_t t_22 = t_21->f0;
t_18 = (t_22 != 3);
}
if (t_18) {
static const struct { int32_t len; char d[30]; } s_23 = { 29, { 36,112,97,114,97,109,32,101,120,112,101,99,116,115,32,111,110,101,32,115,116,114,105,110,103,32,107,101,121,0 } };
tn_enum * t_24 = f__wrong_graph_values(v0, ((tn_str *)&s_23));
return t_24;
}
tn_arr * t_25 = v1->f3;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 15753806104, t_26, t_25->len);
S_json_tree_Tree * t_27 = ((S_json_tree_Tree * *)t_25->p)[t_26];
tn_str * t_28 = t_27->f1;
tn_enum * t_29 = f__parameter_graph_values(v0, t_28);
return t_29;
}
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 36,110,111,100,101,0 } };
int32_t t_31 = f_place_json_tree(v1, ((tn_str *)&s_30));
v5 = t_31;
if ((v5 >= 0)) {
tn_arr * t_32 = v1->f3;
int32_t t_33 = t_32->len;
uint8_t t_34 = (t_33 != 1);
if (!t_34) {
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753806108, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
int32_t t_38 = t_37->f0;
t_34 = (t_38 != 3);
}
if (t_34) {
static const struct { int32_t len; char d[31]; } s_39 = { 30, { 36,110,111,100,101,32,101,120,112,101,99,116,115,32,111,110,101,32,100,97,116,97,45,110,111,100,101,32,73,68,0 } };
tn_enum * t_40 = f__wrong_graph_values(v0, ((tn_str *)&s_39));
return t_40;
}
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753806109, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
tn_str * t_44 = t_43->f1;
tn_enum * t_45 = f_value_graph_values(v0, t_44, (v2 + 1), v3);
return t_45;
}
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 36,99,117,114,118,101,0 } };
uint8_t t_47 = f_has_name_json_tree(v1, ((tn_str *)&s_46));
if (t_47) {
tn_enum * t_48 = f__curve_graph_values(v0, v1, v2);
return t_48;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(0, 8, 15753806113);
#else
tn_arr * t_49 = tn_arr_new(0, 4, 15753806113);
#endif
v6 = t_49;
tn_arr * t_50 = v1->f3;
tn_arr * t_51 = t_50;
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) {
v7 = ((S_json_tree_Tree * *)t_51->p)[it_51];
S_json_tree_Tree * t_52;
tn_enum * t_53 = f__resolved_graph_values(v0, v7, (v2 + 1), v3);
tn_enum * t_54 = t_53;
switch (t_54->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_54)->f0;
#else
v8 = ((V_929f09d7_2 *)t_54)->f0;
#endif
t_52 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((S_json_tree_Tree * *)v6->p)[v6->len++] = t_52;
}


tn_enum * t_55;
int32_t t_56 = v1->f0;
uint8_t t_57 = (t_56 == 4);
switch (t_57) {
case INT64_C(1):
{
S_json_tree_Tree * t_58 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_59->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_59)->f0 = t_58;
#else
((V_929f09d7_2 *)t_59)->f0 = t_58;
#endif
t_55 = t_59;
break;
}
default: {
tn_arr * t_60 = v1->f2;
S_json_tree_Tree * t_61 = f_object_json_tree(t_60, v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_62)->f0 = t_61;
#else
((V_929f09d7_2 *)t_62)->f0 = t_61;
#endif
t_55 = t_62;
break;
}
}
return t_55;
}
static __attribute__((always_inline)) inline tn_enum * f__resolved_graph_values__3(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2, S_graph_values_Age v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
if ((v2 > 40)) {
static const struct { int32_t len; char d[51]; } s_1 = { 50, { 118,97,108,117,101,32,110,101,115,116,105,110,103,32,111,114,32,101,120,112,114,101,115,115,105,111,110,32,103,114,97,112,104,32,101,120,99,101,101,100,115,32,100,101,112,116,104,32,52,48,0 } };
tn_enum * t_2 = f__wrong_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
uint8_t t_3 = f__step_graph_values(v0);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v1->f0;
uint8_t t_5 = (t_4 == 2);
if (t_5) {
uint8_t t_6 = f__is_number_graph_values(v1);
t_5 = (!t_6);
}
if (t_5) {
static const struct { int32_t len; char d[39]; } s_7 = { 38, { 110,111,110,102,105,110,105,116,101,32,111,114,32,117,110,98,111,117,110,100,101,100,32,110,117,109,101,114,105,99,32,108,105,116,101,114,97,108,0 } };
tn_enum * t_8 = f__wrong_graph_values(v0, ((tn_str *)&s_7));
return t_8;
}
int32_t t_9 = v1->f0;
uint8_t t_10 = (t_9 != 5);
if (t_10) {
int32_t t_11 = v1->f0;
t_10 = (t_11 != 4);
}
if (t_10) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_12)->f0 = v1;
#else
((V_929f09d7_2 *)t_12)->f0 = v1;
#endif
return t_12;
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 36,112,97,114,97,109,0 } };
int32_t t_15 = f_place_json_tree(v1, ((tn_str *)&s_14));
v4 = t_15;
if ((v4 >= 0)) {
tn_arr * t_16 = v1->f3;
int32_t t_17 = t_16->len;
uint8_t t_18 = (t_17 != 1);
if (!t_18) {
tn_arr * t_19 = v1->f3;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15753806103, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
int32_t t_22 = t_21->f0;
t_18 = (t_22 != 3);
}
if (t_18) {
static const struct { int32_t len; char d[30]; } s_23 = { 29, { 36,112,97,114,97,109,32,101,120,112,101,99,116,115,32,111,110,101,32,115,116,114,105,110,103,32,107,101,121,0 } };
tn_enum * t_24 = f__wrong_graph_values(v0, ((tn_str *)&s_23));
return t_24;
}
tn_arr * t_25 = v1->f3;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 15753806104, t_26, t_25->len);
S_json_tree_Tree * t_27 = ((S_json_tree_Tree * *)t_25->p)[t_26];
tn_str * t_28 = t_27->f1;
tn_enum * t_29 = f__parameter_graph_values(v0, t_28);
return t_29;
}
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 36,110,111,100,101,0 } };
int32_t t_31 = f_place_json_tree(v1, ((tn_str *)&s_30));
v5 = t_31;
if ((v5 >= 0)) {
tn_arr * t_32 = v1->f3;
int32_t t_33 = t_32->len;
uint8_t t_34 = (t_33 != 1);
if (!t_34) {
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753806108, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
int32_t t_38 = t_37->f0;
t_34 = (t_38 != 3);
}
if (t_34) {
static const struct { int32_t len; char d[31]; } s_39 = { 30, { 36,110,111,100,101,32,101,120,112,101,99,116,115,32,111,110,101,32,100,97,116,97,45,110,111,100,101,32,73,68,0 } };
tn_enum * t_40 = f__wrong_graph_values(v0, ((tn_str *)&s_39));
return t_40;
}
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753806109, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
tn_str * t_44 = t_43->f1;
tn_enum * t_45 = f_value_graph_values(v0, t_44, (v2 + 1), v3);
return t_45;
}
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 36,99,117,114,118,101,0 } };
uint8_t t_47 = f_has_name_json_tree(v1, ((tn_str *)&s_46));
if (t_47) {
tn_enum * t_48 = f__curve_graph_values(v0, v1, v2);
return t_48;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(0, 8, 15753806113);
#else
tn_arr * t_49 = tn_arr_new(0, 4, 15753806113);
#endif
v6 = t_49;
tn_arr * t_50 = v1->f3;
tn_arr * t_51 = t_50;
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) {
v7 = ((S_json_tree_Tree * *)t_51->p)[it_51];
S_json_tree_Tree * t_52;
tn_enum * t_53 = f__resolved_graph_values__4(v0, v7, (v2 + 1), v3);
tn_enum * t_54 = t_53;
switch (t_54->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_54)->f0;
#else
v8 = ((V_929f09d7_2 *)t_54)->f0;
#endif
t_52 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((S_json_tree_Tree * *)v6->p)[v6->len++] = t_52;
}


tn_enum * t_55;
int32_t t_56 = v1->f0;
uint8_t t_57 = (t_56 == 4);
switch (t_57) {
case INT64_C(1):
{
S_json_tree_Tree * t_58 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_59->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_59)->f0 = t_58;
#else
((V_929f09d7_2 *)t_59)->f0 = t_58;
#endif
t_55 = t_59;
break;
}
default: {
tn_arr * t_60 = v1->f2;
S_json_tree_Tree * t_61 = f_object_json_tree(t_60, v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_62)->f0 = t_61;
#else
((V_929f09d7_2 *)t_62)->f0 = t_61;
#endif
t_55 = t_62;
break;
}
}
return t_55;
}
static __attribute__((always_inline)) inline tn_enum * f__resolved_graph_values__2(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2, S_graph_values_Age v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
if ((v2 > 40)) {
static const struct { int32_t len; char d[51]; } s_1 = { 50, { 118,97,108,117,101,32,110,101,115,116,105,110,103,32,111,114,32,101,120,112,114,101,115,115,105,111,110,32,103,114,97,112,104,32,101,120,99,101,101,100,115,32,100,101,112,116,104,32,52,48,0 } };
tn_enum * t_2 = f__wrong_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
uint8_t t_3 = f__step_graph_values(v0);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v1->f0;
uint8_t t_5 = (t_4 == 2);
if (t_5) {
uint8_t t_6 = f__is_number_graph_values(v1);
t_5 = (!t_6);
}
if (t_5) {
static const struct { int32_t len; char d[39]; } s_7 = { 38, { 110,111,110,102,105,110,105,116,101,32,111,114,32,117,110,98,111,117,110,100,101,100,32,110,117,109,101,114,105,99,32,108,105,116,101,114,97,108,0 } };
tn_enum * t_8 = f__wrong_graph_values(v0, ((tn_str *)&s_7));
return t_8;
}
int32_t t_9 = v1->f0;
uint8_t t_10 = (t_9 != 5);
if (t_10) {
int32_t t_11 = v1->f0;
t_10 = (t_11 != 4);
}
if (t_10) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_12)->f0 = v1;
#else
((V_929f09d7_2 *)t_12)->f0 = v1;
#endif
return t_12;
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 36,112,97,114,97,109,0 } };
int32_t t_15 = f_place_json_tree(v1, ((tn_str *)&s_14));
v4 = t_15;
if ((v4 >= 0)) {
tn_arr * t_16 = v1->f3;
int32_t t_17 = t_16->len;
uint8_t t_18 = (t_17 != 1);
if (!t_18) {
tn_arr * t_19 = v1->f3;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15753806103, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
int32_t t_22 = t_21->f0;
t_18 = (t_22 != 3);
}
if (t_18) {
static const struct { int32_t len; char d[30]; } s_23 = { 29, { 36,112,97,114,97,109,32,101,120,112,101,99,116,115,32,111,110,101,32,115,116,114,105,110,103,32,107,101,121,0 } };
tn_enum * t_24 = f__wrong_graph_values(v0, ((tn_str *)&s_23));
return t_24;
}
tn_arr * t_25 = v1->f3;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 15753806104, t_26, t_25->len);
S_json_tree_Tree * t_27 = ((S_json_tree_Tree * *)t_25->p)[t_26];
tn_str * t_28 = t_27->f1;
tn_enum * t_29 = f__parameter_graph_values(v0, t_28);
return t_29;
}
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 36,110,111,100,101,0 } };
int32_t t_31 = f_place_json_tree(v1, ((tn_str *)&s_30));
v5 = t_31;
if ((v5 >= 0)) {
tn_arr * t_32 = v1->f3;
int32_t t_33 = t_32->len;
uint8_t t_34 = (t_33 != 1);
if (!t_34) {
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753806108, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
int32_t t_38 = t_37->f0;
t_34 = (t_38 != 3);
}
if (t_34) {
static const struct { int32_t len; char d[31]; } s_39 = { 30, { 36,110,111,100,101,32,101,120,112,101,99,116,115,32,111,110,101,32,100,97,116,97,45,110,111,100,101,32,73,68,0 } };
tn_enum * t_40 = f__wrong_graph_values(v0, ((tn_str *)&s_39));
return t_40;
}
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753806109, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
tn_str * t_44 = t_43->f1;
tn_enum * t_45 = f_value_graph_values(v0, t_44, (v2 + 1), v3);
return t_45;
}
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 36,99,117,114,118,101,0 } };
uint8_t t_47 = f_has_name_json_tree(v1, ((tn_str *)&s_46));
if (t_47) {
tn_enum * t_48 = f__curve_graph_values(v0, v1, v2);
return t_48;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(0, 8, 15753806113);
#else
tn_arr * t_49 = tn_arr_new(0, 4, 15753806113);
#endif
v6 = t_49;
tn_arr * t_50 = v1->f3;
tn_arr * t_51 = t_50;
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) {
v7 = ((S_json_tree_Tree * *)t_51->p)[it_51];
S_json_tree_Tree * t_52;
tn_enum * t_53 = f__resolved_graph_values__3(v0, v7, (v2 + 1), v3);
tn_enum * t_54 = t_53;
switch (t_54->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_54)->f0;
#else
v8 = ((V_929f09d7_2 *)t_54)->f0;
#endif
t_52 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((S_json_tree_Tree * *)v6->p)[v6->len++] = t_52;
}


tn_enum * t_55;
int32_t t_56 = v1->f0;
uint8_t t_57 = (t_56 == 4);
switch (t_57) {
case INT64_C(1):
{
S_json_tree_Tree * t_58 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_59->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_59)->f0 = t_58;
#else
((V_929f09d7_2 *)t_59)->f0 = t_58;
#endif
t_55 = t_59;
break;
}
default: {
tn_arr * t_60 = v1->f2;
S_json_tree_Tree * t_61 = f_object_json_tree(t_60, v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_62)->f0 = t_61;
#else
((V_929f09d7_2 *)t_62)->f0 = t_61;
#endif
t_55 = t_62;
break;
}
}
return t_55;
}
static __attribute__((always_inline)) inline tn_enum * f__resolved_graph_values__1(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2, S_graph_values_Age v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
if ((v2 > 40)) {
static const struct { int32_t len; char d[51]; } s_1 = { 50, { 118,97,108,117,101,32,110,101,115,116,105,110,103,32,111,114,32,101,120,112,114,101,115,115,105,111,110,32,103,114,97,112,104,32,101,120,99,101,101,100,115,32,100,101,112,116,104,32,52,48,0 } };
tn_enum * t_2 = f__wrong_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
uint8_t t_3 = f__step_graph_values(v0);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v1->f0;
uint8_t t_5 = (t_4 == 2);
if (t_5) {
uint8_t t_6 = f__is_number_graph_values(v1);
t_5 = (!t_6);
}
if (t_5) {
static const struct { int32_t len; char d[39]; } s_7 = { 38, { 110,111,110,102,105,110,105,116,101,32,111,114,32,117,110,98,111,117,110,100,101,100,32,110,117,109,101,114,105,99,32,108,105,116,101,114,97,108,0 } };
tn_enum * t_8 = f__wrong_graph_values(v0, ((tn_str *)&s_7));
return t_8;
}
int32_t t_9 = v1->f0;
uint8_t t_10 = (t_9 != 5);
if (t_10) {
int32_t t_11 = v1->f0;
t_10 = (t_11 != 4);
}
if (t_10) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_12)->f0 = v1;
#else
((V_929f09d7_2 *)t_12)->f0 = v1;
#endif
return t_12;
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 36,112,97,114,97,109,0 } };
int32_t t_15 = f_place_json_tree(v1, ((tn_str *)&s_14));
v4 = t_15;
if ((v4 >= 0)) {
tn_arr * t_16 = v1->f3;
int32_t t_17 = t_16->len;
uint8_t t_18 = (t_17 != 1);
if (!t_18) {
tn_arr * t_19 = v1->f3;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15753806103, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
int32_t t_22 = t_21->f0;
t_18 = (t_22 != 3);
}
if (t_18) {
static const struct { int32_t len; char d[30]; } s_23 = { 29, { 36,112,97,114,97,109,32,101,120,112,101,99,116,115,32,111,110,101,32,115,116,114,105,110,103,32,107,101,121,0 } };
tn_enum * t_24 = f__wrong_graph_values(v0, ((tn_str *)&s_23));
return t_24;
}
tn_arr * t_25 = v1->f3;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 15753806104, t_26, t_25->len);
S_json_tree_Tree * t_27 = ((S_json_tree_Tree * *)t_25->p)[t_26];
tn_str * t_28 = t_27->f1;
tn_enum * t_29 = f__parameter_graph_values(v0, t_28);
return t_29;
}
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 36,110,111,100,101,0 } };
int32_t t_31 = f_place_json_tree(v1, ((tn_str *)&s_30));
v5 = t_31;
if ((v5 >= 0)) {
tn_arr * t_32 = v1->f3;
int32_t t_33 = t_32->len;
uint8_t t_34 = (t_33 != 1);
if (!t_34) {
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753806108, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
int32_t t_38 = t_37->f0;
t_34 = (t_38 != 3);
}
if (t_34) {
static const struct { int32_t len; char d[31]; } s_39 = { 30, { 36,110,111,100,101,32,101,120,112,101,99,116,115,32,111,110,101,32,100,97,116,97,45,110,111,100,101,32,73,68,0 } };
tn_enum * t_40 = f__wrong_graph_values(v0, ((tn_str *)&s_39));
return t_40;
}
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753806109, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
tn_str * t_44 = t_43->f1;
tn_enum * t_45 = f_value_graph_values(v0, t_44, (v2 + 1), v3);
return t_45;
}
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 36,99,117,114,118,101,0 } };
uint8_t t_47 = f_has_name_json_tree(v1, ((tn_str *)&s_46));
if (t_47) {
tn_enum * t_48 = f__curve_graph_values(v0, v1, v2);
return t_48;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(0, 8, 15753806113);
#else
tn_arr * t_49 = tn_arr_new(0, 4, 15753806113);
#endif
v6 = t_49;
tn_arr * t_50 = v1->f3;
tn_arr * t_51 = t_50;
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) {
v7 = ((S_json_tree_Tree * *)t_51->p)[it_51];
S_json_tree_Tree * t_52;
tn_enum * t_53 = f__resolved_graph_values__2(v0, v7, (v2 + 1), v3);
tn_enum * t_54 = t_53;
switch (t_54->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_54)->f0;
#else
v8 = ((V_929f09d7_2 *)t_54)->f0;
#endif
t_52 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((S_json_tree_Tree * *)v6->p)[v6->len++] = t_52;
}


tn_enum * t_55;
int32_t t_56 = v1->f0;
uint8_t t_57 = (t_56 == 4);
switch (t_57) {
case INT64_C(1):
{
S_json_tree_Tree * t_58 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_59->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_59)->f0 = t_58;
#else
((V_929f09d7_2 *)t_59)->f0 = t_58;
#endif
t_55 = t_59;
break;
}
default: {
tn_arr * t_60 = v1->f2;
S_json_tree_Tree * t_61 = f_object_json_tree(t_60, v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_62)->f0 = t_61;
#else
((V_929f09d7_2 *)t_62)->f0 = t_61;
#endif
t_55 = t_62;
break;
}
}
return t_55;
}
static tn_enum * f__resolved_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, int32_t v2, S_graph_values_Age v3) {
int32_t v4;
int32_t v5;
tn_arr * v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
if ((v2 > 40)) {
static const struct { int32_t len; char d[51]; } s_1 = { 50, { 118,97,108,117,101,32,110,101,115,116,105,110,103,32,111,114,32,101,120,112,114,101,115,115,105,111,110,32,103,114,97,112,104,32,101,120,99,101,101,100,115,32,100,101,112,116,104,32,52,48,0 } };
tn_enum * t_2 = f__wrong_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
uint8_t t_3 = f__step_graph_values(v0);
if ((!t_3)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_4 = v1->f0;
uint8_t t_5 = (t_4 == 2);
if (t_5) {
uint8_t t_6 = f__is_number_graph_values(v1);
t_5 = (!t_6);
}
if (t_5) {
static const struct { int32_t len; char d[39]; } s_7 = { 38, { 110,111,110,102,105,110,105,116,101,32,111,114,32,117,110,98,111,117,110,100,101,100,32,110,117,109,101,114,105,99,32,108,105,116,101,114,97,108,0 } };
tn_enum * t_8 = f__wrong_graph_values(v0, ((tn_str *)&s_7));
return t_8;
}
int32_t t_9 = v1->f0;
uint8_t t_10 = (t_9 != 5);
if (t_10) {
int32_t t_11 = v1->f0;
t_10 = (t_11 != 4);
}
if (t_10) {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_12->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_12)->f0 = v1;
#else
((V_929f09d7_2 *)t_12)->f0 = v1;
#endif
return t_12;
}
int32_t t_13 = v1->f0;
if ((t_13 == 5)) {
static const struct { int32_t len; char d[7]; } s_14 = { 6, { 36,112,97,114,97,109,0 } };
int32_t t_15 = f_place_json_tree(v1, ((tn_str *)&s_14));
v4 = t_15;
if ((v4 >= 0)) {
tn_arr * t_16 = v1->f3;
int32_t t_17 = t_16->len;
uint8_t t_18 = (t_17 != 1);
if (!t_18) {
tn_arr * t_19 = v1->f3;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 15753806103, t_20, t_19->len);
S_json_tree_Tree * t_21 = ((S_json_tree_Tree * *)t_19->p)[t_20];
int32_t t_22 = t_21->f0;
t_18 = (t_22 != 3);
}
if (t_18) {
static const struct { int32_t len; char d[30]; } s_23 = { 29, { 36,112,97,114,97,109,32,101,120,112,101,99,116,115,32,111,110,101,32,115,116,114,105,110,103,32,107,101,121,0 } };
tn_enum * t_24 = f__wrong_graph_values(v0, ((tn_str *)&s_23));
return t_24;
}
tn_arr * t_25 = v1->f3;
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 15753806104, t_26, t_25->len);
S_json_tree_Tree * t_27 = ((S_json_tree_Tree * *)t_25->p)[t_26];
tn_str * t_28 = t_27->f1;
tn_enum * t_29 = f__parameter_graph_values(v0, t_28);
return t_29;
}
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 36,110,111,100,101,0 } };
int32_t t_31 = f_place_json_tree(v1, ((tn_str *)&s_30));
v5 = t_31;
if ((v5 >= 0)) {
tn_arr * t_32 = v1->f3;
int32_t t_33 = t_32->len;
uint8_t t_34 = (t_33 != 1);
if (!t_34) {
tn_arr * t_35 = v1->f3;
int64_t t_36 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 15753806108, t_36, t_35->len);
S_json_tree_Tree * t_37 = ((S_json_tree_Tree * *)t_35->p)[t_36];
int32_t t_38 = t_37->f0;
t_34 = (t_38 != 3);
}
if (t_34) {
static const struct { int32_t len; char d[31]; } s_39 = { 30, { 36,110,111,100,101,32,101,120,112,101,99,116,115,32,111,110,101,32,100,97,116,97,45,110,111,100,101,32,73,68,0 } };
tn_enum * t_40 = f__wrong_graph_values(v0, ((tn_str *)&s_39));
return t_40;
}
tn_arr * t_41 = v1->f3;
int64_t t_42 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753806109, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
tn_str * t_44 = t_43->f1;
tn_enum * t_45 = f_value_graph_values(v0, t_44, (v2 + 1), v3);
return t_45;
}
static const struct { int32_t len; char d[7]; } s_46 = { 6, { 36,99,117,114,118,101,0 } };
uint8_t t_47 = f_has_name_json_tree(v1, ((tn_str *)&s_46));
if (t_47) {
tn_enum * t_48 = f__curve_graph_values(v0, v1, v2);
return t_48;
}
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_49 = tn_arr_new(0, 8, 15753806113);
#else
tn_arr * t_49 = tn_arr_new(0, 4, 15753806113);
#endif
v6 = t_49;
tn_arr * t_50 = v1->f3;
tn_arr * t_51 = t_50;
for (int64_t it_51 = 0; it_51 < t_51->len; it_51++) {
v7 = ((S_json_tree_Tree * *)t_51->p)[it_51];
S_json_tree_Tree * t_52;
tn_enum * t_53 = f__resolved_graph_values__1(v0, v7, (v2 + 1), v3);
tn_enum * t_54 = t_53;
switch (t_54->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_54)->f0;
#else
v8 = ((V_929f09d7_2 *)t_54)->f0;
#endif
t_52 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 8);
#else
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, 4);
#endif
((S_json_tree_Tree * *)v6->p)[v6->len++] = t_52;
}


tn_enum * t_55;
int32_t t_56 = v1->f0;
uint8_t t_57 = (t_56 == 4);
switch (t_57) {
case INT64_C(1):
{
S_json_tree_Tree * t_58 = f_list_json_tree(v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_59 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_59 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_59->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_59)->f0 = t_58;
#else
((V_929f09d7_2 *)t_59)->f0 = t_58;
#endif
t_55 = t_59;
break;
}
default: {
tn_arr * t_60 = v1->f2;
S_json_tree_Tree * t_61 = f_object_json_tree(t_60, v6);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_62 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_62 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_62->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_62)->f0 = t_61;
#else
((V_929f09d7_2 *)t_62)->f0 = t_61;
#endif
t_55 = t_62;
break;
}
}
return t_55;
}
static tn_enum * f_value_graph_values(S_graph_values_Graph * v0, tn_str * v1, int32_t v2, S_graph_values_Age v3) {
int32_t v4;
int32_t v5;
S_json_tree_Tree * v6;
S_json_tree_Tree * v7;
if ((v2 > 40)) {
static const struct { int32_t len; char d[34]; } s_1 = { 33, { 118,97,108,117,101,32,101,120,112,114,101,115,115,105,111,110,32,100,101,112,116,104,32,101,120,99,101,101,100,115,32,52,48,0 } };
tn_enum * t_2 = f__wrong_graph_values(v0, ((tn_str *)&s_1));
return t_2;
}
int32_t t_3 = f_value_place(v0, v1);
v4 = t_3;
if ((v4 < 0)) {
static const struct { int32_t len; char d[20]; } s_4 = { 19, { 117,110,107,110,111,119,110,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_5 = { 1, { 39,0 } };
tn_str * t_6 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_4), v1, ((tn_str *)&s_5) }, 3);
tn_enum * t_7 = f__wrong_graph_values(v0, t_6);
return t_7;
}
uint8_t t_8 = f__step_graph_values(v0);
if ((!t_8)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v4, 8192, &t_9), 0)) tn_panic(217, 15753806124, 0, 0);
int32_t t_10;
int32_t t_11 = v3.f0;
uint8_t t_12 = (t_11 != 0);
if (t_12) {
uint8_t t_13 = f__has_age(v0, v1);
t_12 = t_13;
}
uint8_t t_14 = t_12;
switch (t_14) {
case INT64_C(1):
{
int32_t t_15 = v3.f0;
t_10 = t_15;
break;
}
default: {
t_10 = 0;
break;
}
}
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_9, t_10, &t_16), 0)) tn_panic(217, 15753806124, 0, 0);
v5 = t_16;
tn_map * t_17 = v0->f11;
uint8_t t_18 = tn_map_find(t_17, (int64_t)v5, 0) != 0;
if (t_18) {
tn_map * t_19 = v0->f11;
S_json_tree_Tree * t_20 = *(S_json_tree_Tree * *)tn_map_at(t_19, (int64_t)v5, 0, 15753806125);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_21 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_21 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_21->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_21)->f0 = t_20;
#else
((V_929f09d7_2 *)t_21)->f0 = t_20;
#endif
return t_21;
}
tn_arr * t_22 = v0->f8;
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 15753806126, t_23, t_22->len);
uint8_t t_24 = ((tn_u8 *)t_22->p)[t_23];
if (t_24) {
static const struct { int32_t len; char d[25]; } s_25 = { 24, { 99,121,99,108,101,32,105,110,32,100,97,116,97,32,103,114,97,112,104,32,97,116,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_26 = { 1, { 39,0 } };
tn_str * t_27 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_25), v1, ((tn_str *)&s_26) }, 3);
tn_enum * t_28 = f__wrong_graph_values(v0, t_27);
return t_28;
}
tn_arr * t_29 = v0->f8;
int64_t t_30 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 15753806127, t_30, t_29->len);
((tn_u8 *)t_29->p)[t_30] = 1;
S_json_tree_Tree * t_31;
tn_enum * t_32 = f__calculated(v0, v4, v1, v2, v3);
tn_enum * t_33 = t_32;
switch (t_33->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_d67427f5_2 *)t_33)->f0;
#else
v6 = ((V_929f09d7_2 *)t_33)->f0;
#endif
t_31 = v6;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_31;
tn_arr * t_34 = v0->f8;
int64_t t_35 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 15753806129, t_35, t_34->len);
((tn_u8 *)t_34->p)[t_35] = 0;
tn_map * t_36 = v0->f11;
*(S_json_tree_Tree * *)tn_map_put(t_36, (int64_t)v5, 0) = v7;
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_37->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_37)->f0 = v7;
#else
((V_929f09d7_2 *)t_37)->f0 = v7;
#endif
return t_37;
}
static tn_enum * f__calculated(S_graph_values_Graph * v0, int32_t v1, tn_str * v2, int32_t v3, S_graph_values_Age v4) {
tn_str * v5;
S_json_tree_Tree * v6;
int32_t v7;
S_json_tree_Tree * v8;
S_json_tree_Tree * v9;
S_json_tree_Tree * v10;
tn_arr * t_1 = v0->f5;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 15753806135, t_2, t_1->len);
tn_str * t_3 = ((tn_str * *)t_1->p)[t_2];
v5 = t_3;
tn_arr * t_4 = v0->f6;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 15753806136, t_5, t_4->len);
S_json_tree_Tree * t_6 = ((S_json_tree_Tree * *)t_4->p)[t_5];
v6 = t_6;
tn_str * t_7 = v5;
static const struct { int32_t len; char d[13]; } s_8 = { 12, { 70,117,110,99,116,105,111,110,67,97,108,108,0 } };
static const struct { int32_t len; char d[13]; } s_9 = { 12, { 80,97,114,116,105,99,108,101,82,101,97,100,0 } };
static const struct { int32_t len; char d[18]; } s_10 = { 17, { 73,110,115,116,97,110,99,101,80,97,114,97,109,101,116,101,114,0 } };
static const struct { int32_t len; char d[14]; } s_11 = { 13, { 68,97,116,97,73,110,116,101,114,102,97,99,101,0 } };
static const struct { int32_t len; char d[14]; } s_12 = { 13, { 65,103,101,78,111,114,109,97,108,105,122,101,100,0 } };
static const struct { int32_t len; char d[10]; } s_13 = { 9, { 80,97,114,97,109,101,116,101,114,0 } };
if (tn_streq(t_7, ((tn_str *)&s_8))) {
tn_enum * t_14 = f__call_graph_values(v0, v1, v3, v4);
return t_14;
} else
if (tn_streq(t_7, ((tn_str *)&s_9))) {
tn_str * t_15 = f__only_running(v2);
tn_enum * t_16 = f__wrong_graph_values(v0, t_15);
return t_16;
} else
if (tn_streq(t_7, ((tn_str *)&s_10))) {
tn_str * t_17 = f__only_running(v2);
tn_enum * t_18 = f__wrong_graph_values(v0, t_17);
return t_18;
} else
if (tn_streq(t_7, ((tn_str *)&s_11))) {
tn_str * t_19 = f__only_running(v2);
tn_enum * t_20 = f__wrong_graph_values(v0, t_19);
return t_20;
} else
if (tn_streq(t_7, ((tn_str *)&s_12))) {
tn_enum * t_21;
int32_t t_22 = v4.f0;
uint8_t t_23 = (t_22 == 0);
switch (t_23) {
case INT64_C(1):
{
static const struct { int32_t len; char d[46]; } s_24 = { 45, { 65,103,101,78,111,114,109,97,108,105,122,101,100,32,110,101,101,100,115,32,97,32,36,99,117,114,118,101,32,115,97,109,112,108,105,110,103,32,99,111,110,116,101,120,116,0 } };
tn_enum * t_25 = f__wrong_graph_values(v0, ((tn_str *)&s_24));
t_21 = t_25;
break;
}
default: {
double t_26 = v4.f1;
S_json_tree_Tree * t_27 = f_decimal_json_tree(t_26);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_28 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_28 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_28->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_28)->f0 = t_27;
#else
((V_929f09d7_2 *)t_28)->f0 = t_27;
#endif
t_21 = t_28;
break;
}
}
return t_21;
} else
if (tn_streq(t_7, ((tn_str *)&s_13))) {
tn_arr * t_29 = v0->f4;
int64_t t_30 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 15753806143, t_30, t_29->len);
S_json_tree_Tree * t_31 = ((S_json_tree_Tree * *)t_29->p)[t_30];
static const struct { int32_t len; char d[5]; } s_32 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 110,97,109,101,0 } };
static const struct { int32_t len; char d[1]; } s_34 = { 0, { 0 } };
tn_str * t_35 = f_text_of_json_tree(v6, ((tn_str *)&s_33), ((tn_str *)&s_34));
tn_str * t_36 = f_text_of_json_tree(t_31, ((tn_str *)&s_32), t_35);
tn_enum * t_37 = f__parameter_graph_values(v0, t_36);
return t_37;
} else
if (1) {
} else
__builtin_unreachable();
int32_t t_38 = f__sort_of(v5);
v7 = t_38;
if ((v7 == 1)) {
tn_enum * t_39 = f__literal_graph_values(v0, v5, v6, v2, v3, v4);
return t_39;
}
int32_t t_40 = v6->f0;
if ((t_40 != 5)) {
static const struct { int32_t len; char d[12]; } s_41 = { 11, { 109,97,116,104,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[19]; } s_42 = { 18, { 39,32,110,101,101,100,115,32,112,114,111,112,101,114,116,105,101,115,0 } };
tn_str * t_43 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_41), v2, ((tn_str *)&s_42) }, 3);
tn_enum * t_44 = f__wrong_graph_values(v0, t_43);
return t_44;
}
S_json_tree_Tree * t_45;
static const struct { int32_t len; char d[2]; } s_46 = { 1, { 97,0 } };
tn_enum * t_47 = f__input_graph_values(v0, v6, v2, ((tn_str *)&s_46), v3, v4);
tn_enum * t_48 = t_47;
switch (t_48->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_48)->f0;
#else
v8 = ((V_929f09d7_2 *)t_48)->f0;
#endif
t_45 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9 = t_45;
tn_enum * t_49;
int32_t t_50 = v7;
switch (t_50) {
case INT64_C(4):
{
tn_enum * t_51 = f__composed(v0, v5, v6, v2, v9, v3, v4);
t_49 = t_51;
break;
}
case INT64_C(5):
{
tn_enum * t_52 = f__of_vectors(v0, v5, v6, v2, v9, v3, v4);
t_49 = t_52;
break;
}
case INT64_C(2):
{
tn_enum * t_53 = f__of_one_graph_values(v0, v5, v2, v9);
t_49 = t_53;
break;
}
default: {
S_json_tree_Tree * t_54;
static const struct { int32_t len; char d[2]; } s_55 = { 1, { 98,0 } };
tn_enum * t_56 = f__input_graph_values(v0, v6, v2, ((tn_str *)&s_55), v3, v4);
tn_enum * t_57 = t_56;
switch (t_57->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_d67427f5_2 *)t_57)->f0;
#else
v10 = ((V_929f09d7_2 *)t_57)->f0;
#endif
t_54 = v10;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t_58 = f__of_two_graph_values(v0, v5, v6, v2, v9, t_54, v3, v4);
t_49 = t_58;
break;
}
}
return t_49;
}
static inline tn_str * f__only_running(tn_str * v0) {
static const struct { int32_t len; char d[25]; } s_1 = { 24, { 114,117,110,116,105,109,101,45,111,110,108,121,32,100,97,116,97,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[45]; } s_2 = { 44, { 39,32,114,101,113,117,105,114,101,115,32,36,114,117,110,116,105,109,101,32,105,110,32,80,97,114,116,105,99,108,101,80,114,111,103,114,97,109,77,111,100,117,108,101,0 } };
tn_str * t_3 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_1), v0, ((tn_str *)&s_2) }, 3);
return t_3;
}
static tn_enum * f__input_graph_values(S_graph_values_Graph * v0, S_json_tree_Tree * v1, tn_str * v2, tn_str * v3, int32_t v4, S_graph_values_Age v5) {
int32_t v6;
int32_t t_1 = f_place_json_tree(v1, v3);
v6 = t_1;
tn_enum * t_2;
uint8_t t_3 = (v6 < 0);
switch (t_3) {
case INT64_C(1):
{
static const struct { int32_t len; char d[10]; } s_4 = { 9, { 32,109,105,115,115,105,110,103,32,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ v2, ((tn_str *)&s_4), v3 }, 3);
tn_enum * t_6 = f__wrong_graph_values(v0, t_5);
t_2 = t_6;
break;
}
default: {
tn_arr * t_7 = v1->f3;
int64_t t_8 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 15753806162, t_8, t_7->len);
S_json_tree_Tree * t_9 = ((S_json_tree_Tree * *)t_7->p)[t_8];
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_10), 0)) tn_panic(217, 15753806162, 0, 0);
tn_enum * t_11 = f__resolved_graph_values(v0, t_9, t_10, v5);
t_2 = t_11;
break;
}
}
return t_2;
}
static inline uint8_t f__is_type(S_json_tree_Tree * v0, tn_str * v1) {
uint8_t t_1;
tn_str * t_2 = v1;
static const struct { int32_t len; char d[7]; } s_3 = { 6, { 110,117,109,98,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_4 = { 4, { 98,111,111,108,0 } };
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 115,116,114,105,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_6 = { 4, { 118,101,99,50,0 } };
static const struct { int32_t len; char d[5]; } s_7 = { 4, { 118,101,99,51,0 } };
static const struct { int32_t len; char d[5]; } s_8 = { 4, { 118,101,99,52,0 } };
if (tn_streq(t_2, ((tn_str *)&s_3))) {
int32_t t_9 = v0->f0;
t_1 = (t_9 == 2);
} else
if (tn_streq(t_2, ((tn_str *)&s_4))) {
int32_t t_10 = v0->f0;
t_1 = (t_10 == 1);
} else
if (tn_streq(t_2, ((tn_str *)&s_5))) {
int32_t t_11 = v0->f0;
t_1 = (t_11 == 3);
} else
if (tn_streq(t_2, ((tn_str *)&s_6))) {
uint8_t t_12 = f_is_vector(v0, 2);
t_1 = t_12;
} else
if (tn_streq(t_2, ((tn_str *)&s_7))) {
uint8_t t_13 = f_is_vector(v0, 3);
t_1 = t_13;
} else
if (tn_streq(t_2, ((tn_str *)&s_8))) {
uint8_t t_14 = f_is_vector(v0, 4);
t_1 = t_14;
} else
if (1) {
t_1 = 0;
} else
__builtin_unreachable();
return t_1;
}
static tn_enum * f__call_graph_values(S_graph_values_Graph * v0, int32_t v1, int32_t v2, S_graph_values_Age v3) {
S_json_tree_Tree * v4;
S_graph_values_Common * v5;
tn_str * v6;
S_json_tree_Tree * v7;
int32_t v8;
S_json_tree_Tree * v9;
S_json_tree_Tree * v10;
S_graph_values_Graph * v11;
S_graph_values_Graph * v12;
S_json_tree_Tree * v13;
S_json_tree_Tree * v14;
tn_arr * t_1 = v0->f6;
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 15753806179, t_2, t_1->len);
S_json_tree_Tree * t_3 = ((S_json_tree_Tree * *)t_1->p)[t_2];
v4 = t_3;
S_graph_values_Common * t_4 = v0->f0;
v5 = t_4;
static const struct { int32_t len; char d[9]; } s_5 = { 8, { 102,117,110,99,116,105,111,110,0 } };
tn_arr * t_6 = v0->f4;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 15753806181, t_7, t_6->len);
S_json_tree_Tree * t_8 = ((S_json_tree_Tree * *)t_6->p)[t_7];
static const struct { int32_t len; char d[9]; } s_9 = { 8, { 102,117,110,99,116,105,111,110,0 } };
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
tn_str * t_11 = f_text_of_json_tree(t_8, ((tn_str *)&s_9), ((tn_str *)&s_10));
tn_str * t_12 = f_text_of_json_tree(v4, ((tn_str *)&s_5), t_11);
v6 = t_12;
S_json_tree_Tree * t_13 = v5->f1;
int32_t t_14 = t_13->f0;
uint8_t t_15 = (t_14 != 5);
if (!t_15) {
S_json_tree_Tree * t_16 = v5->f1;
uint8_t t_17 = f_has_name_json_tree(t_16, v6);
t_15 = (!t_17);
}
if (t_15) {
static const struct { int32_t len; char d[19]; } s_18 = { 18, { 117,110,107,110,111,119,110,32,102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_19 = { 1, { 39,0 } };
tn_str * t_20 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_18), v6, ((tn_str *)&s_19) }, 3);
tn_enum * t_21 = f__wrong_graph_values(v0, t_20);
return t_21;
}
tn_arr * t_22 = v5->f2;
int32_t t_23 = t_22->len;
uint8_t t_24 = (t_23 >= 8);
if (!t_24) {
tn_arr * t_25 = v5->f2;
uint8_t t_26 = tn_index_str(t_25, (int64_t)v6) >= 0;
t_24 = t_26;
}
if (t_24) {
static const struct { int32_t len; char d[36]; } s_27 = { 35, { 114,101,99,117,114,115,105,118,101,47,101,120,99,101,115,115,105,118,101,32,102,117,110,99,116,105,111,110,32,99,97,108,108,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_28 = { 1, { 39,0 } };
tn_str * t_29 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_27), v6, ((tn_str *)&s_28) }, 3);
tn_enum * t_30 = f__wrong_graph_values(v0, t_29);
return t_30;
}
S_json_tree_Tree * t_31 = v5->f1;
S_json_tree_Tree * t_32 = f_part_json_tree(t_31, v6);
v7 = t_32;
static const struct { int32_t len; char d[10]; } s_33 = { 9, { 97,114,103,117,109,101,110,116,115,0 } };
int32_t t_34 = f_place_json_tree(v4, ((tn_str *)&s_33));
v8 = t_34;
S_json_tree_Tree * t_35;
uint8_t t_36 = (v8 < 0);
switch (t_36) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_arr * t_37 = tn_arr_new(0, 8, 15753806186);
tn_arr * t_38 = tn_arr_new(0, 8, 15753806186);
#else
tn_arr * t_37 = tn_arr_new(0, 4, 15753806186);
tn_arr * t_38 = tn_arr_new(0, 4, 15753806186);
#endif
S_json_tree_Tree * t_39 = f_object_json_tree(t_37, t_38);
t_35 = t_39;
break;
}
default: {
S_json_tree_Tree * t_40;
tn_arr * t_41 = v4->f3;
int64_t t_42 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 15753806186, t_42, t_41->len);
S_json_tree_Tree * t_43 = ((S_json_tree_Tree * *)t_41->p)[t_42];
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_44), 0)) tn_panic(217, 15753806186, 0, 0);
tn_enum * t_45 = f__resolved_graph_values(v0, t_43, t_44, v3);
tn_enum * t_46 = t_45;
switch (t_46->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_d67427f5_2 *)t_46)->f0;
#else
v9 = ((V_929f09d7_2 *)t_46)->f0;
#endif
t_40 = v9;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
t_35 = t_40;
break;
}
}
v10 = t_35;
int32_t t_47 = v10->f0;
if ((t_47 != 5)) {
static const struct { int32_t len; char d[37]; } s_48 = { 36, { 102,117,110,99,116,105,111,110,32,97,114,103,117,109,101,110,116,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
tn_enum * t_49 = f__wrong_graph_values(v0, ((tn_str *)&s_48));
return t_49;
}
tn_arr * t_50 = v5->f2;
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_50->len == t_50->cap, 0)) tn_grow(t_50, 8);
#else
if (__builtin_expect(t_50->len == t_50->cap, 0)) tn_grow(t_50, 4);
#endif
((tn_str * *)t_50->p)[t_50->len++] = v6;
S_graph_values_Graph * t_51;
static const struct { int32_t len; char d[6]; } s_52 = { 5, { 110,111,100,101,115,0 } };
S_json_tree_Tree * t_53 = f_part_json_tree(v7, ((tn_str *)&s_52));
static const struct { int32_t len; char d[11]; } s_54 = { 10, { 112,97,114,97,109,101,116,101,114,115,0 } };
S_json_tree_Tree * t_55 = f_part_json_tree(v7, ((tn_str *)&s_54));
tn_enum * t_56 = f_graph_graph_values(t_53, t_55, v10, v5);
tn_enum * t_57 = t_56;
switch (t_57->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v11 = ((V_c372f54f *)t_57)->f0;
#else
v11 = ((V_3644da71 *)t_57)->f0;
#endif
t_51 = v11;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v12 = t_51;
uint8_t t_58 = f_sound_graph_values(v12);
if ((!t_58)) {
return ((tn_enum *)&tags[1]);
}
S_json_tree_Tree * t_59;
static const struct { int32_t len; char d[7]; } s_60 = { 6, { 111,117,116,112,117,116,0 } };
static const struct { int32_t len; char d[1]; } s_61 = { 0, { 0 } };
tn_str * t_62 = f_text_of_json_tree(v7, ((tn_str *)&s_60), ((tn_str *)&s_61));
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_63), 0)) tn_panic(217, 15753806191, 0, 0);
tn_enum * t_64 = f_value_graph_values(v12, t_62, t_63, v3);
tn_enum * t_65 = t_64;
switch (t_65->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_d67427f5_2 *)t_65)->f0;
#else
v13 = ((V_929f09d7_2 *)t_65)->f0;
#endif
t_59 = v13;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v14 = t_59;
static const struct { int32_t len; char d[8]; } s_66 = { 7, { 114,101,116,117,114,110,115,0 } };
uint8_t t_67 = f_has_name_json_tree(v7, ((tn_str *)&s_66));
uint8_t t_68 = t_67;
if (t_68) {
static const struct { int32_t len; char d[8]; } s_69 = { 7, { 114,101,116,117,114,110,115,0 } };
static const struct { int32_t len; char d[1]; } s_70 = { 0, { 0 } };
tn_str * t_71 = f_text_of_json_tree(v7, ((tn_str *)&s_69), ((tn_str *)&s_70));
uint8_t t_72 = f__is_type(v14, t_71);
t_68 = (!t_72);
}
if (t_68) {
static const struct { int32_t len; char d[11]; } s_73 = { 10, { 102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[31]; } s_74 = { 30, { 39,32,114,101,116,117,114,110,101,100,32,119,114,111,110,103,32,100,101,99,108,97,114,101,100,32,116,121,112,101,0 } };
tn_str * t_75 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_73), v6, ((tn_str *)&s_74) }, 3);
tn_enum * t_76 = f__wrong_graph_values(v0, t_75);
return t_76;
}
tn_arr * t_77 = v5->f2;
if (__builtin_expect(t_77->len == 0, 0)) tn_panic(4, 15753806193, 0, 0);
tn_str * t_78 = ((tn_str * *)t_77->p)[--t_77->len];
#if __SIZEOF_POINTER__ == 8
tn_enum * t_79 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_79 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_79->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_79)->f0 = v14;
#else
((V_929f09d7_2 *)t_79)->f0 = v14;
#endif
return t_79;
}
static tn_enum * f__literal_graph_values(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, int32_t v4, S_graph_values_Age v5) {
int32_t v6;
S_json_tree_Tree * v7;
S_json_tree_Tree * v8;
tn_str * v9;
static const struct { int32_t len; char d[6]; } s_1 = { 5, { 118,97,108,117,101,0 } };
int32_t t_2 = f_place_json_tree(v2, ((tn_str *)&s_1));
v6 = t_2;
if ((v6 < 0)) {
static const struct { int32_t len; char d[15]; } s_3 = { 14, { 108,105,116,101,114,97,108,32,110,111,100,101,32,39,0 } };
static const struct { int32_t len; char d[25]; } s_4 = { 24, { 39,32,110,101,101,100,115,32,112,114,111,112,101,114,116,105,101,115,46,118,97,108,117,101,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v3, ((tn_str *)&s_4) }, 3);
tn_enum * t_6 = f__wrong_graph_values(v0, t_5);
return t_6;
}
S_json_tree_Tree * t_7;
tn_arr * t_8 = v2->f3;
int64_t t_9 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 15753806200, t_9, t_8->len);
S_json_tree_Tree * t_10 = ((S_json_tree_Tree * *)t_8->p)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_11), 0)) tn_panic(217, 15753806200, 0, 0);
tn_enum * t_12 = f__resolved_graph_values(v0, t_10, t_11, v5);
tn_enum * t_13 = t_12;
switch (t_13->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_d67427f5_2 *)t_13)->f0;
#else
v7 = ((V_929f09d7_2 *)t_13)->f0;
#endif
t_7 = v7;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v8 = t_7;
tn_str * t_14;
tn_str * t_15 = v1;
static const struct { int32_t len; char d[6]; } s_16 = { 5, { 70,108,111,97,116,0 } };
static const struct { int32_t len; char d[8]; } s_17 = { 7, { 73,110,116,101,103,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 66,111,111,108,0 } };
static const struct { int32_t len; char d[7]; } s_19 = { 6, { 83,116,114,105,110,103,0 } };
static const struct { int32_t len; char d[5]; } s_20 = { 4, { 86,101,99,50,0 } };
static const struct { int32_t len; char d[5]; } s_21 = { 4, { 86,101,99,51,0 } };
static const struct { int32_t len; char d[5]; } s_22 = { 4, { 86,101,99,52,0 } };
if (tn_streq(t_15, ((tn_str *)&s_16))) {
tn_str * t_23;
int32_t t_24 = v8->f0;
uint8_t t_25 = (t_24 == 2);
switch (t_25) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
t_23 = ((tn_str *)&s_26);
break;
}
default: {
static const struct { int32_t len; char d[23]; } s_27 = { 22, { 32,109,117,115,116,32,99,111,110,116,97,105,110,32,97,32,110,117,109,98,101,114,0 } };
t_23 = ((tn_str *)&s_27);
break;
}
}
t_14 = t_23;
} else
if (tn_streq(t_15, ((tn_str *)&s_17))) {
tn_str * t_28;
int32_t t_29 = v8->f0;
uint8_t t_30 = (t_29 != 2);
switch (t_30) {
case INT64_C(1):
{
static const struct { int32_t len; char d[23]; } s_31 = { 22, { 32,109,117,115,116,32,99,111,110,116,97,105,110,32,97,32,110,117,109,98,101,114,0 } };
t_28 = ((tn_str *)&s_31);
break;
}
default: {
tn_str * t_32;
uint8_t t_33 = f_is_plain_json_tree(v8);
uint8_t t_34 = t_33;
switch (t_34) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_35 = { 0, { 0 } };
t_32 = ((tn_str *)&s_35);
break;
}
default: {
static const struct { int32_t len; char d[33]; } s_36 = { 32, { 32,109,117,115,116,32,99,111,110,116,97,105,110,32,97,110,32,105,110,116,101,103,101,114,32,108,105,116,101,114,97,108,0 } };
t_32 = ((tn_str *)&s_36);
break;
}
}
t_28 = t_32;
break;
}
}
t_14 = t_28;
} else
if (tn_streq(t_15, ((tn_str *)&s_18))) {
tn_str * t_37;
int32_t t_38 = v8->f0;
uint8_t t_39 = (t_38 == 1);
switch (t_39) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_40 = { 0, { 0 } };
t_37 = ((tn_str *)&s_40);
break;
}
default: {
static const struct { int32_t len; char d[21]; } s_41 = { 20, { 32,109,117,115,116,32,99,111,110,116,97,105,110,32,97,32,98,111,111,108,0 } };
t_37 = ((tn_str *)&s_41);
break;
}
}
t_14 = t_37;
} else
if (tn_streq(t_15, ((tn_str *)&s_19))) {
tn_str * t_42;
int32_t t_43 = v8->f0;
uint8_t t_44 = (t_43 == 3);
switch (t_44) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_45 = { 0, { 0 } };
t_42 = ((tn_str *)&s_45);
break;
}
default: {
static const struct { int32_t len; char d[23]; } s_46 = { 22, { 32,109,117,115,116,32,99,111,110,116,97,105,110,32,97,32,115,116,114,105,110,103,0 } };
t_42 = ((tn_str *)&s_46);
break;
}
}
t_14 = t_42;
} else
if (tn_streq(t_15, ((tn_str *)&s_20))) {
tn_str * t_47;
uint8_t t_48 = f_is_vector(v8, 2);
uint8_t t_49 = t_48;
switch (t_49) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
t_47 = ((tn_str *)&s_50);
break;
}
default: {
static const struct { int32_t len; char d[29]; } s_51 = { 28, { 32,104,97,115,32,119,114,111,110,103,32,118,101,99,116,111,114,32,119,105,100,116,104,47,116,121,112,101,0 } };
t_47 = ((tn_str *)&s_51);
break;
}
}
t_14 = t_47;
} else
if (tn_streq(t_15, ((tn_str *)&s_21))) {
tn_str * t_52;
uint8_t t_53 = f_is_vector(v8, 3);
uint8_t t_54 = t_53;
switch (t_54) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_55 = { 0, { 0 } };
t_52 = ((tn_str *)&s_55);
break;
}
default: {
static const struct { int32_t len; char d[29]; } s_56 = { 28, { 32,104,97,115,32,119,114,111,110,103,32,118,101,99,116,111,114,32,119,105,100,116,104,47,116,121,112,101,0 } };
t_52 = ((tn_str *)&s_56);
break;
}
}
t_14 = t_52;
} else
if (tn_streq(t_15, ((tn_str *)&s_22))) {
tn_str * t_57;
uint8_t t_58 = f_is_vector(v8, 4);
uint8_t t_59 = t_58;
switch (t_59) {
case INT64_C(1):
{
static const struct { int32_t len; char d[1]; } s_60 = { 0, { 0 } };
t_57 = ((tn_str *)&s_60);
break;
}
default: {
static const struct { int32_t len; char d[29]; } s_61 = { 28, { 32,104,97,115,32,119,114,111,110,103,32,118,101,99,116,111,114,32,119,105,100,116,104,47,116,121,112,101,0 } };
t_57 = ((tn_str *)&s_61);
break;
}
}
t_14 = t_57;
} else
if (1) {
static const struct { int32_t len; char d[1]; } s_62 = { 0, { 0 } };
t_14 = ((tn_str *)&s_62);
} else
__builtin_unreachable();
v9 = t_14;
tn_enum * t_63;
static const struct { int32_t len; char d[1]; } s_64 = { 0, { 0 } };
uint8_t t_65 = ((uint8_t)tn_streq(v9, ((tn_str *)&s_64)));
switch (t_65) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_enum * t_66 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_66 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_66->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_66)->f0 = v8;
#else
((V_929f09d7_2 *)t_66)->f0 = v8;
#endif
t_63 = t_66;
break;
}
default: {
tn_str * t_67 = tn_concat(v3, v9);
tn_enum * t_68 = f__wrong_graph_values(v0, t_67);
t_63 = t_68;
break;
}
}
return t_63;
}
static tn_enum * f__composed(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, S_json_tree_Tree * v4, int32_t v5, S_graph_values_Age v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
tn_str * v10;
tn_str * v11;
S_json_tree_Tree * v12;
S_json_tree_Tree * v13;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 15753806215);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 15753806215);
#endif
v7 = t_1;
int32_t t_2;
static const struct { int32_t len; char d[12]; } s_3 = { 11, { 67,111,109,112,111,115,101,86,101,99,50,0 } };
uint8_t t_4 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
switch (t_4) {
case INT64_C(1):
{
t_2 = 2;
break;
}
default: {
int32_t t_5;
static const struct { int32_t len; char d[12]; } s_6 = { 11, { 67,111,109,112,111,115,101,86,101,99,51,0 } };
uint8_t t_7 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_6)));
switch (t_7) {
case INT64_C(1):
{
t_5 = 3;
break;
}
default: {
t_5 = 4;
break;
}
}
t_2 = t_5;
break;
}
}
v8 = t_2;
int32_t t_8 = v8;
{
for (v9 = 0; v9 < t_8; v9++) {
static const struct { int32_t len; char d[2]; } s_9 = { 1, { 97,0 } };
static const struct { int32_t len; char d[2]; } s_10 = { 1, { 98,0 } };
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 99,0 } };
static const struct { int32_t len; char d[2]; } s_12 = { 1, { 100,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(4, 8, 15753806218);
#else
tn_arr * t_13 = tn_arr_new(4, 4, 15753806218);
#endif
((tn_str * *)t_13->p)[0] = ((tn_str *)&s_9);
((tn_str * *)t_13->p)[1] = ((tn_str *)&s_10);
((tn_str * *)t_13->p)[2] = ((tn_str *)&s_11);
((tn_str * *)t_13->p)[3] = ((tn_str *)&s_12);
int64_t t_14 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 15753806218, t_14, t_13->len);
tn_str * t_15 = ((tn_str * *)t_13->p)[t_14];
v10 = t_15;
tn_str * t_16;
uint8_t t_17 = (v9 < 2);
switch (t_17) {
case INT64_C(1):
{
static const struct { int32_t len; char d[33]; } s_18 = { 32, { 32,110,101,101,100,115,32,110,117,109,101,114,105,99,32,118,101,99,116,111,114,32,99,111,109,112,111,110,101,110,116,115,0 } };
t_16 = ((tn_str *)&s_18);
break;
}
default: {
static const struct { int32_t len; char d[18]; } s_19 = { 17, { 32,109,105,115,115,105,110,103,32,110,117,109,101,114,105,99,32,0 } };
tn_str * t_20 = tn_concat(((tn_str *)&s_19), v10);
t_16 = t_20;
break;
}
}
v11 = t_16;
S_json_tree_Tree * t_21;
uint8_t t_22 = (v9 == 0);
switch (t_22) {
case INT64_C(1):
{
t_21 = v4;
break;
}
default: {
S_json_tree_Tree * t_23;
tn_enum * t_24 = f__input_graph_values(v0, v2, v3, v10, v5, v6);
tn_enum * t_25 = t_24;
switch (t_25->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5_2 *)t_25)->f0;
#else
v12 = ((V_929f09d7_2 *)t_25)->f0;
#endif
t_23 = v12;
break;
}
case INT64_C(1):
{
S_json_tree_Tree * t_26 = f_nothing_json_tree();
t_23 = t_26;
break;
}
default: __builtin_unreachable();
}
t_21 = t_23;
break;
}
}
v13 = t_21;
uint8_t t_27 = f__is_number_graph_values(v13);
if ((!t_27)) {
tn_str * t_28 = tn_concat(v3, v11);
tn_enum * t_29 = f__wrong_graph_values(v0, t_28);
return t_29;
}
double t_30 = f__number_graph_values(v13);
S_json_tree_Tree * t_31 = f_decimal_json_tree(t_30);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((S_json_tree_Tree * *)v7->p)[v7->len++] = t_31;
}

}

S_json_tree_Tree * t_32 = f_list_json_tree(v7);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_33 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_33->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_33)->f0 = t_32;
#else
((V_929f09d7_2 *)t_33)->f0 = t_32;
#endif
return t_33;
}
static tn_enum * f__bounded_graph_values(S_graph_values_Graph * v0, double v1, tn_str * v2) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_enum * t_1;
uint8_t t_2 = f_bounded_graph_values(v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
S_json_tree_Tree * t_4 = f_decimal_json_tree(v1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_5->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_5)->f0 = t_4;
#else
((V_929f09d7_2 *)t_5)->f0 = t_4;
#endif
t_1 = t_5;
break;
}
default: {
static const struct { int32_t len; char d[28]; } s_6 = { 27, { 32,110,111,110,102,105,110,105,116,101,47,117,110,98,111,117,110,100,101,100,32,114,101,115,117,108,116,0 } };
tn_str * t_7 = tn_concat(v2, ((tn_str *)&s_6));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_8 = f__wrong_graph_values(v0, t_7);
t_1 = t_8;
break;
}
}
return t_1;
}
static tn_enum * f__of_vectors(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, S_json_tree_Tree * v4, int32_t v5, S_graph_values_Age v6) {
uint8_t v7;
S_json_tree_Tree * v8;
S_json_tree_Tree * v9;
int32_t v10;
S_json_tree_Tree * v11;
tn_arr * v12;
S_json_tree_Tree * v13;
tn_arr * v14;
double v15;
int32_t v16;
tn_arr * v17;
int32_t v18;
double v19;
double v20;
double v21;
double v22;
static const struct { int32_t len; char d[4]; } s_1 = { 3, { 68,111,116,0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_1)));
if (!t_2) {
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 67,114,111,115,115,0 } };
t_2 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_3)));
}
v7 = t_2;
S_json_tree_Tree * t_4;
tn_enum * t_5;
uint8_t t_6 = v7;
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[2]; } s_7 = { 1, { 98,0 } };
tn_enum * t_8 = f__input_graph_values(v0, v2, v3, ((tn_str *)&s_7), v5, v6);
t_5 = t_8;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_9 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_9 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_9->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_9)->f0 = v4;
#else
((V_929f09d7_2 *)t_9)->f0 = v4;
#endif
t_5 = t_9;
break;
}
}
tn_enum * t_10 = t_5;
switch (t_10->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_10)->f0;
#else
v8 = ((V_929f09d7_2 *)t_10)->f0;
#endif
t_4 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9 = t_4;
tn_arr * t_11 = v4->f3;
int32_t t_12 = t_11->len;
v10 = t_12;
uint8_t t_13 = (v10 < 2);
if (!t_13) {
t_13 = (v10 > 4);
}
uint8_t t_14 = t_13;
if (!t_14) {
uint8_t t_15 = f_is_vector(v4, v10);
t_14 = (!t_15);
}
if (t_14) {
static const struct { int32_t len; char d[23]; } s_16 = { 22, { 32,110,101,101,100,115,32,97,32,102,105,110,105,116,101,32,118,101,99,116,111,114,0 } };
tn_str * t_17 = tn_concat(v3, ((tn_str *)&s_16));
tn_enum * t_18 = f__wrong_graph_values(v0, t_17);
return t_18;
}
uint8_t t_19 = f_is_vector(v9, v10);
uint8_t t_20 = (!t_19);
if (!t_20) {
static const struct { int32_t len; char d[6]; } s_21 = { 5, { 67,114,111,115,115,0 } };
uint8_t t_22 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_21)));
if (t_22) {
t_22 = (v10 != 3);
}
t_20 = t_22;
}
if (t_20) {
static const struct { int32_t len; char d[34]; } s_23 = { 33, { 32,104,97,115,32,105,110,99,111,109,112,97,116,105,98,108,101,32,118,101,99,116,111,114,32,111,112,101,114,97,110,100,115,0 } };
tn_str * t_24 = tn_concat(v3, ((tn_str *)&s_23));
tn_enum * t_25 = f__wrong_graph_values(v0, t_24);
return t_25;
}
tn_arr * t_26 = v4->f3;
tn_arr *x_27 = t_26;
int64_t n_27 = x_27->len;
S_json_tree_Tree * *p_27 = x_27->p;
tn_arr *t_27 = tn_arr_new(n_27, 8, 15753806235);
double *o_27 = t_27->p;
struct c_mesh_reduce_909 c_mesh_reduce_909 = { p_27, o_27 };
if (tn_par(w_mesh_reduce_815, &c_mesh_reduce_909, sizeof c_mesh_reduce_909, n_27, 118, 0)) {
} else {
for (int64_t i_27 = 0; i_27 < n_27; i_27++) {
v11 = p_27[i_27];
double t_28 = f__number_graph_values(v11);
o_27[i_27] = t_28;
}
}
v12 = t_27;
tn_arr * t_29 = v9->f3;
tn_arr *x_30 = t_29;
int64_t n_30 = x_30->len;
S_json_tree_Tree * *p_30 = x_30->p;
tn_arr *t_30 = tn_arr_new(n_30, 8, 15753806236);
double *o_30 = t_30->p;
struct c_mesh_reduce_910 c_mesh_reduce_910 = { p_30, o_30 };
if (tn_par(w_mesh_reduce_816, &c_mesh_reduce_910, sizeof c_mesh_reduce_910, n_30, 118, 0)) {
} else {
for (int64_t i_30 = 0; i_30 < n_30; i_30++) {
v13 = p_30[i_30];
double t_31 = f__number_graph_values(v13);
o_30[i_30] = t_31;
}
}
v14 = t_30;
v15 = (0.0);
int32_t t_32 = v10;
int64_t l_33 = v12->len; void *d_33 = (void *)v12->p;
int64_t l_34 = v14->len; void *d_34 = (void *)v14->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_32, l_33) && tn_fits(INT64_C(0), 0, t_32, l_34), 1), 1, 1.0)) {
for (v16 = 0; v16 < t_32; v16++) {
double t_35 = ((double *)d_33)[(int64_t)v16];
double t_36 = ((double *)d_34)[(int64_t)v16];
v15 = (v15 + (t_35 * t_36));
}
} else {
for (v16 = 0; v16 < t_32; v16++) {
int64_t t_37 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_33, 0)) tn_panic(1, 15753806238, t_37, l_33);
double t_38 = ((double *)d_33)[t_37];
int64_t t_39 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_34, 0)) tn_panic(1, 15753806238, t_39, l_34);
double t_40 = ((double *)d_34)[t_39];
v15 = (v15 + (t_38 * t_40));
}

}

tn_arr * t_41 = tn_del_arr_new(0, 0, 8, 5185, 15753806239);
v17 = t_41;
tn_str * t_42 = v1;
static const struct { int32_t len; char d[4]; } s_43 = { 3, { 68,111,116,0 } };
static const struct { int32_t len; char d[7]; } s_44 = { 6, { 76,101,110,103,116,104,0 } };
static const struct { int32_t len; char d[6]; } s_45 = { 5, { 67,114,111,115,115,0 } };
if (tn_streq(t_42, ((tn_str *)&s_43))) {
tn_enum * t_46 = f__bounded_graph_values(v0, v15, v3);
return t_46;
} else
if (tn_streq(t_42, ((tn_str *)&s_44))) {
double t_47 = sqrt(v15);
tn_enum * t_48 = f__bounded_graph_values(v0, t_47, v3);
return t_48;
} else
if (tn_streq(t_42, ((tn_str *)&s_45))) {
{
for (v18 = 0; v18 < 3; v18++) {
int32_t t_49 = (v18 + 1);
int64_t t_50 = (int64_t)(t_49 % 3);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v12->len, 0)) tn_panic(1, 15753806244, t_50, v12->len);
double t_51 = ((double *)v12->p)[t_50];
int32_t t_52 = (v18 + 2);
int64_t t_53 = (int64_t)(t_52 % 3);
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v14->len, 0)) tn_panic(1, 15753806244, t_53, v14->len);
double t_54 = ((double *)v14->p)[t_53];
int32_t t_55 = (v18 + 2);
int64_t t_56 = (int64_t)(t_55 % 3);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v12->len, 0)) tn_panic(1, 15753806244, t_56, v12->len);
double t_57 = ((double *)v12->p)[t_56];
int32_t t_58 = (v18 + 1);
int64_t t_59 = (int64_t)(t_58 % 3);
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v14->len, 0)) tn_panic(1, 15753806244, t_59, v14->len);
double t_60 = ((double *)v14->p)[t_59];
tn_del_alive(v17, 0, 15753806244);
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 8);
((double *)v17->p)[v17->len++] = ((t_51 * t_54) - (t_57 * t_60));
}

}

tn_arr *x_61 = v17;
int64_t n_61 = x_61->len;
double *p_61 = x_61->p;
uint8_t t_61 = 0;
struct c_mesh_reduce_911 c_mesh_reduce_911 = { p_61, 0 };
if (tn_par(w_mesh_reduce_817, &c_mesh_reduce_911, sizeof c_mesh_reduce_911, n_61, 12, 1)) {
t_61 = tn_par_any();
} else {
for (int64_t i_61 = 0; i_61 < n_61; i_61++) {
v19 = p_61[i_61];
uint8_t t_62 = f_bounded_graph_values(v19);
if ((!t_62)) { t_61 = 1; break; }
}
}
if (t_61) {
static const struct { int32_t len; char d[10]; } s_63 = { 9, { 32,111,118,101,114,102,108,111,119,0 } };
tn_str * t_64 = tn_concat(v3, ((tn_str *)&s_63));
tn_enum * t_65 = f__wrong_graph_values(v0, t_64);
return t_65;
}
} else
if (1) {
double t_66 = sqrt(v15);
v20 = t_66;
if ((v20 <= (1e-8))) {
static const struct { int32_t len; char d[29]; } s_67 = { 28, { 78,111,114,109,97,108,105,122,101,32,111,102,32,122,101,114,111,32,118,101,99,116,111,114,32,105,110,32,0 } };
tn_str * t_68 = tn_concat(((tn_str *)&s_67), v3);
tn_enum * t_69 = f__wrong_graph_values(v0, t_68);
return t_69;
}
tn_arr * t_70 = v12;
for (int64_t it_70 = 0; it_70 < t_70->len; it_70++) {
v21 = ((double *)t_70->p)[it_70];
tn_del_alive(v17, 0, 15753806250);
if (__builtin_expect(v17->len == v17->cap, 0)) tn_grow(v17, 8);
((double *)v17->p)[v17->len++] = (v21 / v20);
}


} else
__builtin_unreachable();
tn_arr *x_71 = v17;
int64_t n_71 = x_71->len;
double *p_71 = x_71->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_71 = tn_arr_new(n_71, 8, 15753806253);
#else
tn_arr *t_71 = tn_arr_new(n_71, 4, 15753806253);
#endif
S_json_tree_Tree * *o_71 = t_71->p;
struct c_mesh_reduce_912 c_mesh_reduce_912 = { p_71, o_71 };
if (tn_par(w_mesh_reduce_818, &c_mesh_reduce_912, sizeof c_mesh_reduce_912, n_71, 0, 2)) {
} else {
for (int64_t i_71 = 0; i_71 < n_71; i_71++) {
v22 = p_71[i_71];
S_json_tree_Tree * t_72 = f_decimal_json_tree(v22);
o_71[i_71] = t_72;
}
}
S_json_tree_Tree * t_73 = f_list_json_tree(t_71);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_74 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_74 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_74->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_74)->f0 = t_73;
#else
((V_929f09d7_2 *)t_74)->f0 = t_73;
#endif
return t_74;
}
static tn_enum * f__of_one_graph_values(S_graph_values_Graph * v0, tn_str * v1, tn_str * v2, S_json_tree_Tree * v3) {
uint8_t v4;
double v5;
double v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = f__is_number_graph_values(v3);
if ((!t_1)) {
tn_arr * t_2 = v3->f3;
int32_t t_3 = t_2->len;
uint8_t t_4 = (t_3 >= 2);
if (t_4) {
tn_arr * t_5 = v3->f3;
int32_t t_6 = t_5->len;
t_4 = (t_6 <= 4);
}
uint8_t t_7 = t_4;
if (t_7) {
tn_arr * t_8 = v3->f3;
int32_t t_9 = t_8->len;
uint8_t t_10 = f_is_vector(v3, t_9);
t_7 = t_10;
}
v4 = t_7;
tn_str * t_11;
uint8_t t_12 = v4;
switch (t_12) {
case INT64_C(1):
{
static const struct { int32_t len; char d[30]; } s_13 = { 29, { 32,105,110,99,111,109,112,97,116,105,98,108,101,32,118,101,99,116,111,114,32,111,112,101,114,97,110,100,115,0 } };
t_11 = ((tn_str *)&s_13);
break;
}
default: {
static const struct { int32_t len; char d[35]; } s_14 = { 34, { 32,101,120,112,101,99,116,115,32,97,32,102,105,110,105,116,101,32,115,99,97,108,97,114,32,111,114,32,118,101,99,116,111,114,0 } };
t_11 = ((tn_str *)&s_14);
break;
}
}
tn_str * t_15 = tn_concat(v2, t_11);
tn_ks = ks; tn_ksd = 0;
tn_enum * t_16 = f__wrong_graph_values(v0, t_15);
return t_16;
}
double t_17 = f__number_graph_values(v3);
v5 = t_17;
static const struct { int32_t len; char d[5]; } s_18 = { 4, { 83,113,114,116,0 } };
uint8_t t_19 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_18)));
if (t_19) {
t_19 = ((uint8_t)tn_lt_f64(v5, (0.0)));
}
if (t_19) {
static const struct { int32_t len; char d[22]; } s_20 = { 21, { 32,110,101,103,97,116,105,118,101,32,115,113,117,97,114,101,32,114,111,111,116,0 } };
tn_str * t_21 = tn_concat(v2, ((tn_str *)&s_20));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_22 = f__wrong_graph_values(v0, t_21);
return t_22;
}
double t_23;
tn_str * t_24 = v1;
static const struct { int32_t len; char d[4]; } s_25 = { 3, { 83,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_26 = { 3, { 67,111,115,0 } };
static const struct { int32_t len; char d[4]; } s_27 = { 3, { 65,98,115,0 } };
static const struct { int32_t len; char d[7]; } s_28 = { 6, { 78,101,103,97,116,101,0 } };
static const struct { int32_t len; char d[5]; } s_29 = { 4, { 83,113,114,116,0 } };
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 70,108,111,111,114,0 } };
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 67,101,105,108,0 } };
if (tn_streq(t_24, ((tn_str *)&s_25))) {
t_23 = (f_sin2(v5));
} else
if (tn_streq(t_24, ((tn_str *)&s_26))) {
t_23 = (f_cos2(v5));
} else
if (tn_streq(t_24, ((tn_str *)&s_27))) {
double t_32 = fabs(v5);
t_23 = t_32;
} else
if (tn_streq(t_24, ((tn_str *)&s_28))) {
t_23 = (- v5);
} else
if (tn_streq(t_24, ((tn_str *)&s_29))) {
double t_33 = sqrt(v5);
t_23 = t_33;
} else
if (tn_streq(t_24, ((tn_str *)&s_30))) {
double t_34 = floor(v5);
t_23 = t_34;
} else
if (tn_streq(t_24, ((tn_str *)&s_31))) {
t_23 = (f_ceil(v5));
} else
if (1) {
double t_35 = tn_max_f64(v5, (0.0));
double t_36 = tn_min_f64(t_35, (1.0));
t_23 = t_36;
} else
__builtin_unreachable();
v6 = t_23;
tn_ks = ks; tn_ksd = 0;
tn_enum * t_37 = f__bounded_graph_values(v0, v6, v2);
return t_37;
}
static tn_enum * f__by_parts(S_graph_values_Graph * v0, tn_str * v1, tn_str * v2, S_json_tree_Tree * v3, S_json_tree_Tree * v4) {
int32_t v5;
uint8_t v6;
tn_arr * v7;
int32_t v8;
double v9;
double v10;
double v11;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v3->f3;
int32_t t_2 = t_1->len;
v5 = t_2;
uint8_t t_3 = (v5 < 2);
if (!t_3) {
t_3 = (v5 > 4);
}
uint8_t t_4 = t_3;
if (!t_4) {
uint8_t t_5 = f_is_vector(v3, v5);
t_4 = (!t_5);
}
if (t_4) {
static const struct { int32_t len; char d[35]; } s_6 = { 34, { 32,101,120,112,101,99,116,115,32,97,32,102,105,110,105,116,101,32,115,99,97,108,97,114,32,111,114,32,118,101,99,116,111,114,0 } };
tn_str * t_7 = tn_concat(v2, ((tn_str *)&s_6));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_8 = f__wrong_graph_values(v0, t_7);
return t_8;
}
int32_t t_9 = v4->f0;
uint8_t t_10 = (t_9 == 2);
if (t_10) {
static const struct { int32_t len; char d[9]; } s_11 = { 8, { 77,117,108,116,105,112,108,121,0 } };
uint8_t t_12 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_11)));
if (!t_12) {
static const struct { int32_t len; char d[7]; } s_13 = { 6, { 68,105,118,105,100,101,0 } };
t_12 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_13)));
}
t_10 = t_12;
}
v6 = t_10;
uint8_t t_14 = (!v6);
if (t_14) {
uint8_t t_15 = f_is_vector(v4, v5);
t_14 = (!t_15);
}
if (t_14) {
static const struct { int32_t len; char d[30]; } s_16 = { 29, { 32,105,110,99,111,109,112,97,116,105,98,108,101,32,118,101,99,116,111,114,32,111,112,101,114,97,110,100,115,0 } };
tn_str * t_17 = tn_concat(v2, ((tn_str *)&s_16));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_18 = f__wrong_graph_values(v0, t_17);
return t_18;
}
#if __SIZEOF_POINTER__ == 8
tn_arr * t_19 = tn_arr_new(0, 8, 15753806282);
#else
tn_arr * t_19 = tn_arr_new(0, 4, 15753806282);
#endif
v7 = t_19;
int32_t t_20 = v5;
{
for (v8 = 0; v8 < t_20; v8++) {
tn_arr * t_21 = v3->f3;
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 15753806284, t_22, t_21->len);
S_json_tree_Tree * t_23 = ((S_json_tree_Tree * *)t_21->p)[t_22];
double t_24 = f__number_graph_values(t_23);
v9 = t_24;
S_json_tree_Tree * t_25;
uint8_t t_26 = v6;
switch (t_26) {
case INT64_C(1):
{
t_25 = v4;
break;
}
default: {
tn_arr * t_27 = v4->f3;
int64_t t_28 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 15753806285, t_28, t_27->len);
S_json_tree_Tree * t_29 = ((S_json_tree_Tree * *)t_27->p)[t_28];
t_25 = t_29;
break;
}
}
double t_30 = f__number_graph_values(t_25);
v10 = t_30;
static const struct { int32_t len; char d[7]; } s_31 = { 6, { 68,105,118,105,100,101,0 } };
uint8_t t_32 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_31)));
if (t_32) {
double t_33 = fabs(v10);
t_32 = (t_33 < (1e-12));
}
if (t_32) {
static const struct { int32_t len; char d[18]; } s_34 = { 17, { 32,100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,0 } };
tn_str * t_35 = tn_concat(v2, ((tn_str *)&s_34));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_36 = f__wrong_graph_values(v0, t_35);
return t_36;
}
static const struct { int32_t len; char d[4]; } s_37 = { 3, { 65,100,100,0 } };
static const struct { int32_t len; char d[9]; } s_38 = { 8, { 83,117,98,116,114,97,99,116,0 } };
static const struct { int32_t len; char d[9]; } s_39 = { 8, { 77,117,108,116,105,112,108,121,0 } };
static const struct { int32_t len; char d[7]; } s_40 = { 6, { 68,105,118,105,100,101,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_41 = tn_arr_new(4, 8, 15753806287);
#else
tn_arr * t_41 = tn_arr_new(4, 4, 15753806287);
#endif
((tn_str * *)t_41->p)[0] = ((tn_str *)&s_37);
((tn_str * *)t_41->p)[1] = ((tn_str *)&s_38);
((tn_str * *)t_41->p)[2] = ((tn_str *)&s_39);
((tn_str * *)t_41->p)[3] = ((tn_str *)&s_40);
uint8_t t_42 = tn_index_str(t_41, (int64_t)v1) >= 0;
if ((!t_42)) {
static const struct { int32_t len; char d[32]; } s_43 = { 31, { 32,100,111,101,115,32,110,111,116,32,115,117,112,112,111,114,116,32,118,101,99,116,111,114,32,105,110,112,117,116,115,0 } };
tn_str * t_44 = tn_concat(v2, ((tn_str *)&s_43));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_45 = f__wrong_graph_values(v0, t_44);
return t_45;
}
double t_46;
static const struct { int32_t len; char d[4]; } s_47 = { 3, { 65,100,100,0 } };
uint8_t t_48 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_47)));
switch (t_48) {
case INT64_C(1):
{
t_46 = (v9 + v10);
break;
}
default: {
double t_49;
static const struct { int32_t len; char d[9]; } s_50 = { 8, { 83,117,98,116,114,97,99,116,0 } };
uint8_t t_51 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_50)));
switch (t_51) {
case INT64_C(1):
{
t_49 = (v9 - v10);
break;
}
default: {
double t_52;
static const struct { int32_t len; char d[9]; } s_53 = { 8, { 77,117,108,116,105,112,108,121,0 } };
uint8_t t_54 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_53)));
switch (t_54) {
case INT64_C(1):
{
t_52 = (v9 * v10);
break;
}
default: {
t_52 = (v9 / v10);
break;
}
}
t_49 = t_52;
break;
}
}
t_46 = t_49;
break;
}
}
v11 = t_46;
uint8_t t_55 = f_bounded_graph_values(v11);
if ((!t_55)) {
static const struct { int32_t len; char d[17]; } s_56 = { 16, { 32,114,101,115,117,108,116,32,111,118,101,114,102,108,111,119,0 } };
tn_str * t_57 = tn_concat(v2, ((tn_str *)&s_56));
tn_ks = ks; tn_ksd = 0;
tn_enum * t_58 = f__wrong_graph_values(v0, t_57);
return t_58;
}
S_json_tree_Tree * t_59 = f_decimal_json_tree(v11);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 8);
#else
if (__builtin_expect(v7->len == v7->cap, 0)) tn_grow(v7, 4);
#endif
((S_json_tree_Tree * *)v7->p)[v7->len++] = t_59;
}

}

S_json_tree_Tree * t_60 = f_list_json_tree(v7);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_61 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_61 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_61->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_61)->f0 = t_60;
#else
((V_929f09d7_2 *)t_61)->f0 = t_60;
#endif
return t_61;
}
static tn_enum * f__of_two_graph_values(S_graph_values_Graph * v0, tn_str * v1, S_json_tree_Tree * v2, tn_str * v3, S_json_tree_Tree * v4, S_json_tree_Tree * v5, int32_t v6, S_graph_values_Age v7) {
S_json_tree_Tree * v8;
S_json_tree_Tree * v9;
double v10;
double v11;
S_json_tree_Tree * v12;
S_json_tree_Tree * v13;
S_json_tree_Tree * v14;
S_json_tree_Tree * v15;
double v16;
static const struct { int32_t len; char d[7]; } s_1 = { 6, { 83,101,108,101,99,116,0 } };
if (((uint8_t)tn_streq(v1, ((tn_str *)&s_1)))) {
int32_t t_2 = v4->f0;
if ((t_2 != 1)) {
static const struct { int32_t len; char d[24]; } s_3 = { 23, { 83,101,108,101,99,116,46,97,32,109,117,115,116,32,98,101,32,97,32,98,111,111,108,0 } };
tn_enum * t_4 = f__wrong_graph_values(v0, ((tn_str *)&s_3));
return t_4;
}
S_json_tree_Tree * t_5;
static const struct { int32_t len; char d[2]; } s_6 = { 1, { 99,0 } };
tn_enum * t_7 = f__input_graph_values(v0, v2, v3, ((tn_str *)&s_6), v6, v7);
tn_enum * t_8 = t_7;
switch (t_8->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_d67427f5_2 *)t_8)->f0;
#else
v8 = ((V_929f09d7_2 *)t_8)->f0;
#endif
t_5 = v8;
break;
}
case INT64_C(1):
{
return ((tn_enum *)&tags[1]);
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v9 = t_5;
uint8_t t_9 = f__same_type(v5, v9);
if ((!t_9)) {
static const struct { int32_t len; char d[37]; } s_10 = { 36, { 83,101,108,101,99,116,32,98,114,97,110,99,104,101,115,32,104,97,118,101,32,100,105,102,102,101,114,101,110,116,32,116,121,112,101,115,0 } };
tn_enum * t_11 = f__wrong_graph_values(v0, ((tn_str *)&s_10));
return t_11;
}
tn_enum * t_12;
tn_str * t_13 = v4->f1;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
uint8_t t_15 = ((uint8_t)!tn_streq(t_13, ((tn_str *)&s_14)));
switch (t_15) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
tn_enum * t_16 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_16 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_16->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_16)->f0 = v5;
#else
((V_929f09d7_2 *)t_16)->f0 = v5;
#endif
t_12 = t_16;
break;
}
default: {
#if __SIZEOF_POINTER__ == 8
tn_enum * t_17 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_17 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_17->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_17)->f0 = v9;
#else
((V_929f09d7_2 *)t_17)->f0 = v9;
#endif
t_12 = t_17;
break;
}
}
return t_12;
}
uint8_t t_18 = f__is_number_graph_values(v4);
if ((!t_18)) {
tn_enum * t_19 = f__by_parts(v0, v1, v3, v4, v5);
return t_19;
}
uint8_t t_20 = f__is_number_graph_values(v5);
if ((!t_20)) {
static const struct { int32_t len; char d[19]; } s_21 = { 18, { 32,101,120,112,101,99,116,115,32,110,117,109,101,114,105,99,32,98,0 } };
tn_str * t_22 = tn_concat(v3, ((tn_str *)&s_21));
tn_enum * t_23 = f__wrong_graph_values(v0, t_22);
return t_23;
}
double t_24 = f__number_graph_values(v4);
v10 = t_24;
double t_25 = f__number_graph_values(v5);
v11 = t_25;
tn_str * t_26 = v1;
static const struct { int32_t len; char d[8]; } s_27 = { 7, { 71,114,101,97,116,101,114,0 } };
static const struct { int32_t len; char d[5]; } s_28 = { 4, { 76,101,115,115,0 } };
static const struct { int32_t len; char d[6]; } s_29 = { 5, { 69,113,117,97,108,0 } };
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 67,108,97,109,112,0 } };
static const struct { int32_t len; char d[5]; } s_31 = { 4, { 76,101,114,112,0 } };
if (tn_streq(t_26, ((tn_str *)&s_27))) {
S_json_tree_Tree * t_32 = f_flag_json_tree(((uint8_t)tn_lt_f64(v11, v10)));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_33 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_33 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_33->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_33)->f0 = t_32;
#else
((V_929f09d7_2 *)t_33)->f0 = t_32;
#endif
return t_33;
} else
if (tn_streq(t_26, ((tn_str *)&s_28))) {
S_json_tree_Tree * t_34 = f_flag_json_tree(((uint8_t)tn_lt_f64(v10, v11)));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_35 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_35 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_35->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_35)->f0 = t_34;
#else
((V_929f09d7_2 *)t_35)->f0 = t_34;
#endif
return t_35;
} else
if (tn_streq(t_26, ((tn_str *)&s_29))) {
S_json_tree_Tree * t_36 = f_flag_json_tree((v10 == v11));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc(sizeof(V_d67427f5_2));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_929f09d7_2));
#endif
t_37->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5_2 *)t_37)->f0 = t_36;
#else
((V_929f09d7_2 *)t_37)->f0 = t_36;
#endif
return t_37;
} else
if (tn_streq(t_26, ((tn_str *)&s_30))) {
S_json_tree_Tree * t_38;
static const struct { int32_t len; char d[2]; } s_39 = { 1, { 99,0 } };
tn_enum * t_40 = f__input_graph_values(v0, v2, v3, ((tn_str *)&s_39), v6, v7);
tn_enum * t_41 = t_40;
switch (t_41->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_d67427f5_2 *)t_41)->f0;
#else
v12 = ((V_929f09d7_2 *)t_41)->f0;
#endif
t_38 = v12;
break;
}
case INT64_C(1):
{
S_json_tree_Tree * t_42 = f_nothing_json_tree();
t_38 = t_42;
break;
}
default: __builtin_unreachable();
}
v13 = t_38;
uint8_t t_43 = f__is_number_graph_values(v13);
uint8_t t_44 = (!t_43);
if (!t_44) {
double t_45 = f__number_graph_values(v13);
t_44 = ((uint8_t)tn_lt_f64(t_45, v11));
}
if (t_44) {
static const struct { int32_t len; char d[27]; } s_46 = { 26, { 32,67,108,97,109,112,32,114,101,113,117,105,114,101,115,32,109,105,110,32,60,61,32,109,97,120,0 } };
tn_str * t_47 = tn_concat(v3, ((tn_str *)&s_46));
tn_enum * t_48 = f__wrong_graph_values(v0, t_47);
return t_48;
}
double t_49 = tn_max_f64(v10, v11);
double t_50 = f__number_graph_values(v13);
double t_51 = tn_min_f64(t_49, t_50);
tn_enum * t_52 = f__bounded_graph_values(v0, t_51, v3);
return t_52;
} else
if (tn_streq(t_26, ((tn_str *)&s_31))) {
S_json_tree_Tree * t_53;
static const struct { int32_t len; char d[2]; } s_54 = { 1, { 116,0 } };
tn_enum * t_55 = f__input_graph_values(v0, v2, v3, ((tn_str *)&s_54), v6, v7);
tn_enum * t_56 = t_55;
switch (t_56->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_d67427f5_2 *)t_56)->f0;
#else
v14 = ((V_929f09d7_2 *)t_56)->f0;
#endif
t_53 = v14;
break;
}
case INT64_C(1):
{
S_json_tree_Tree * t_57 = f_nothing_json_tree();
t_53 = t_57;
break;
}
default: __builtin_unreachable();
}
v15 = t_53;
uint8_t t_58 = f__is_number_graph_values(v15);
if ((!t_58)) {
static const struct { int32_t len; char d[24]; } s_59 = { 23, { 32,76,101,114,112,46,116,32,109,117,115,116,32,98,101,32,110,117,109,101,114,105,99,0 } };
tn_str * t_60 = tn_concat(v3, ((tn_str *)&s_59));
tn_enum * t_61 = f__wrong_graph_values(v0, t_60);
return t_61;
}
double t_62 = f__number_graph_values(v15);
double t_63 = tn_max_f64(t_62, (0.0));
double t_64 = tn_min_f64(t_63, (1.0));
tn_enum * t_65 = f__bounded_graph_values(v0, (v10 + ((v11 - v10) * t_64)), v3);
return t_65;
} else
if (1) {
} else
__builtin_unreachable();
static const struct { int32_t len; char d[7]; } s_66 = { 6, { 68,105,118,105,100,101,0 } };
uint8_t t_67 = ((uint8_t)tn_streq(v1, ((tn_str *)&s_66)));
if (t_67) {
double t_68 = fabs(v11);
t_67 = (t_68 < (1e-12));
}
if (t_67) {
static const struct { int32_t len; char d[18]; } s_69 = { 17, { 32,100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,0 } };
tn_str * t_70 = tn_concat(v3, ((tn_str *)&s_69));
tn_enum * t_71 = f__wrong_graph_values(v0, t_70);
return t_71;
}
double t_72;
tn_str * t_73 = v1;
static const struct { int32_t len; char d[4]; } s_74 = { 3, { 65,100,100,0 } };
static const struct { int32_t len; char d[9]; } s_75 = { 8, { 83,117,98,116,114,97,99,116,0 } };
static const struct { int32_t len; char d[9]; } s_76 = { 8, { 77,117,108,116,105,112,108,121,0 } };
static const struct { int32_t len; char d[7]; } s_77 = { 6, { 68,105,118,105,100,101,0 } };
static const struct { int32_t len; char d[4]; } s_78 = { 3, { 77,105,110,0 } };
static const struct { int32_t len; char d[4]; } s_79 = { 3, { 77,97,120,0 } };
if (tn_streq(t_73, ((tn_str *)&s_74))) {
t_72 = (v10 + v11);
} else
if (tn_streq(t_73, ((tn_str *)&s_75))) {
t_72 = (v10 - v11);
} else
if (tn_streq(t_73, ((tn_str *)&s_76))) {
t_72 = (v10 * v11);
} else
if (tn_streq(t_73, ((tn_str *)&s_77))) {
t_72 = (v10 / v11);
} else
if (tn_streq(t_73, ((tn_str *)&s_78))) {
double t_80 = tn_min_f64(v10, v11);
t_72 = t_80;
} else
if (tn_streq(t_73, ((tn_str *)&s_79))) {
double t_81 = tn_max_f64(v10, v11);
t_72 = t_81;
} else
if (1) {
t_72 = (f_pow(v10, v11));
} else
__builtin_unreachable();
v16 = t_72;
tn_enum * t_82 = f__bounded_graph_values(v0, v16, v3);
return t_82;
}
static inline int32_t f_field_particle_program(tn_str * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
static const struct { int32_t len; char d[291]; } s_2 = { 290, { 32,97,103,101,32,97,103,101,78,111,114,109,97,108,105,122,101,100,32,100,116,32,117,105,100,32,112,111,115,105,116,105,111,110,46,120,32,112,111,115,105,116,105,111,110,46,121,32,112,111,115,105,116,105,111,110,46,122,32,118,101,108,111,99,105,116,121,46,120,32,118,101,108,111,99,105,116,121,46,121,32,118,101,108,111,99,105,116,121,46,122,32,115,105,122,101,32,114,111,116,97,116,105,111,110,32,116,105,110,116,46,114,32,116,105,110,116,46,103,32,116,105,110,116,46,98,32,116,105,110,116,46,97,32,97,116,116,114,105,98,117,116,101,48,32,97,116,116,114,105,98,117,116,101,49,32,97,116,116,114,105,98,117,116,101,50,32,97,116,116,114,105,98,117,116,101,51,32,97,116,116,114,105,98,117,116,101,52,32,97,116,116,114,105,98,117,116,101,53,32,97,116,116,114,105,98,117,116,101,54,32,97,116,116,114,105,98,117,116,101,55,32,112,97,114,97,109,48,32,112,97,114,97,109,49,32,112,97,114,97,109,50,32,112,97,114,97,109,51,32,112,97,114,97,109,52,32,112,97,114,97,109,53,32,112,97,114,97,109,54,32,112,97,114,97,109,55,32,98,105,114,116,104,82,97,110,100,111,109,32,0 } };
static const struct { int32_t len; char d[2]; } s_3 = { 1, { 32,0 } };
static const struct { int32_t len; char d[2]; } s_4 = { 1, { 32,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v0, ((tn_str *)&s_4) }, 3);
int32_t t_6 = tn_find(((tn_str *)&s_2), t_5);
v1 = t_6;
int32_t t_7;
uint8_t t_8 = (v1 < 0);
if (!t_8) {
static const struct { int32_t len; char d[1]; } s_9 = { 0, { 0 } };
t_8 = ((uint8_t)tn_streq(v0, ((tn_str *)&s_9)));
}
uint8_t t_10 = t_8;
if (!t_10) {
static const struct { int32_t len; char d[2]; } s_11 = { 1, { 32,0 } };
uint8_t t_12 = tn_find(v0, ((tn_str *)&s_11)) >= 0;
t_10 = t_12;
}
uint8_t t_13 = t_10;
switch (t_13) {
case INT64_C(1):
{
t_7 = 33;
break;
}
default: {
static const struct { int32_t len; char d[291]; } s_14 = { 290, { 32,97,103,101,32,97,103,101,78,111,114,109,97,108,105,122,101,100,32,100,116,32,117,105,100,32,112,111,115,105,116,105,111,110,46,120,32,112,111,115,105,116,105,111,110,46,121,32,112,111,115,105,116,105,111,110,46,122,32,118,101,108,111,99,105,116,121,46,120,32,118,101,108,111,99,105,116,121,46,121,32,118,101,108,111,99,105,116,121,46,122,32,115,105,122,101,32,114,111,116,97,116,105,111,110,32,116,105,110,116,46,114,32,116,105,110,116,46,103,32,116,105,110,116,46,98,32,116,105,110,116,46,97,32,97,116,116,114,105,98,117,116,101,48,32,97,116,116,114,105,98,117,116,101,49,32,97,116,116,114,105,98,117,116,101,50,32,97,116,116,114,105,98,117,116,101,51,32,97,116,116,114,105,98,117,116,101,52,32,97,116,116,114,105,98,117,116,101,53,32,97,116,116,114,105,98,117,116,101,54,32,97,116,116,114,105,98,117,116,101,55,32,112,97,114,97,109,48,32,112,97,114,97,109,49,32,112,97,114,97,109,50,32,112,97,114,97,109,51,32,112,97,114,97,109,52,32,112,97,114,97,109,53,32,112,97,114,97,109,54,32,112,97,114,97,109,55,32,98,105,114,116,104,82,97,110,100,111,109,32,0 } };
tn_str * t_15 = tn_slice(((tn_str *)&s_14), 0, (int64_t)v1, 15787360306);
tn_str * t_16 = t_15;
static const struct { int32_t len; char d[2]; } s_17 = { 1, { 32,0 } };
t_7 = (((int32_t)tn_split_count(t_16, ((tn_str *)&s_17), 15787360306)) - 1);
break;
}
}
int32_t t_18 = t_7;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
static inline uint8_t f_known_particle_program(tn_str * v0) {
int32_t t_1 = f_field_particle_program(v0);
return (t_1 != 33);
}
static tn_enum * f__checked_graph_library(S_json_tree_Tree * v0) {
tn_str * v1;
S_json_tree_Tree * v2;
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
S_json_tree_Tree * t_1;
S_json_tree_Tree * t_2;
static const struct { int32_t len; char d[327]; } s_3 = { 326, { 123,34,118,101,114,115,105,111,110,34,58,50,44,34,112,97,114,97,109,101,116,101,114,115,34,58,123,125,44,34,110,111,100,101,115,34,58,91,123,34,105,100,34,58,34,115,112,34,44,34,116,121,112,101,34,58,34,83,112,97,119,110,34,44,34,112,114,111,112,101,114,116,105,101,115,34,58,123,34,98,117,114,115,116,34,58,49,125,125,44,123,34,105,100,34,58,34,105,110,105,116,34,44,34,116,121,112,101,34,58,34,73,110,105,116,105,97,108,105,122,101,34,44,34,112,114,111,112,101,114,116,105,101,115,34,58,123,34,108,105,102,101,34,58,49,44,34,115,112,101,101,100,34,58,48,44,34,115,105,122,101,34,58,48,46,50,125,125,44,123,34,105,100,34,58,34,111,117,116,34,44,34,116,121,112,101,34,58,34,83,112,114,105,116,101,79,117,116,112,117,116,34,44,34,112,114,111,112,101,114,116,105,101,115,34,58,123,34,116,101,120,116,117,114,101,34,58,34,98,117,105,108,116,105,110,58,115,111,102,116,34,125,125,93,44,34,108,105,110,107,115,34,58,91,123,34,102,114,111,109,34,58,34,115,112,34,44,34,116,111,34,58,34,105,110,105,116,34,125,44,123,34,102,114,111,109,34,58,34,105,110,105,116,34,44,34,116,111,34,58,34,111,117,116,34,125,93,44,34,111,117,116,112,117,116,115,34,58,91,34,111,117,116,34,93,125,0 } };
tn_enum * t_4 = f_read_json_tree(((tn_str *)&s_3));
tn_enum * t_5 = t_4;
switch (t_5->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v2 = ((V_d67427f5 *)t_5)->f0;
#else
v2 = ((V_929f09d7 *)t_5)->f0;
#endif
t_2 = v2;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v1 = ((V_93a359bc_50 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_13));
#else
v1 = ((V_ea9277c9_50 *)t_5)->f0;
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_6)->f0 = v1;
#else
((V_ea9277c9_13 *)t_6)->f0 = v1;
#endif
return t_6;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_7 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
S_json_tree_Tree * t_8 = f_with_json_tree(t_2, ((tn_str *)&s_7), v0);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_9 = tn_arr_new(0, 8, 16693329930);
tn_arr * t_10 = tn_arr_new(0, 8, 16693329930);
#else
tn_arr * t_9 = tn_arr_new(0, 4, 16693329930);
tn_arr * t_10 = tn_arr_new(0, 4, 16693329930);
#endif
S_json_tree_Tree * t_11 = f_object_json_tree(t_9, t_10);
tn_enum * t_12 = f_effect_effect_graph(t_8, t_11);
tn_enum * t_13 = t_12;
switch (t_13->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_13)->f0;
#else
v4 = ((V_929f09d7 *)t_13)->f0;
#endif
t_1 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_50 *)t_13)->f0;
tn_enum * t_14 = tn_alloc(sizeof(V_93a359bc_13));
#else
v3 = ((V_ea9277c9_50 *)t_13)->f0;
tn_enum * t_14 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_14->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_14)->f0 = v3;
#else
((V_ea9277c9_13 *)t_14)->f0 = v3;
#endif
return t_14;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v5 = t_1;
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_check_graph_library(S_json_tree_Tree * v0) {
S_json_tree_Tree * v1;
tn_arr * v2;
tn_str * v3;
tn_arr * v4;
tn_str * v5;
tn_str * v6;
static const struct { int32_t len; char d[10]; } s_1 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
S_json_tree_Tree * t_2 = f_part_json_tree(v0, ((tn_str *)&s_1));
v1 = t_2;
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 118,101,114,115,105,111,110,0 } };
int32_t t_4 = f_whole_of(v0, ((tn_str *)&s_3), 0);
uint8_t t_5 = (t_4 != 1);
if (!t_5) {
int32_t t_6 = v1->f0;
t_5 = (t_6 != 5);
}
if (t_5) {
static const struct { int32_t len; char d[67]; } s_7 = { 66, { 83,112,101,99,116,114,97,70,88,32,102,117,110,99,116,105,111,110,32,108,105,98,114,97,114,121,32,114,101,113,117,105,114,101,115,32,118,101,114,115,105,111,110,32,49,32,97,110,100,32,102,117,110,99,116,105,111,110,115,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_8)->f0 = ((tn_str *)&s_7);
#else
((V_ea9277c9_13 *)t_8)->f0 = ((tn_str *)&s_7);
#endif
return t_8;
}
tn_arr * t_9 = v1->f3;
int32_t t_10 = t_9->len;
if ((t_10 > 32)) {
static const struct { int32_t len; char d[54]; } s_11 = { 53, { 83,112,101,99,116,114,97,70,88,32,102,117,110,99,116,105,111,110,32,108,105,98,114,97,114,121,32,104,97,115,32,109,111,114,101,32,116,104,97,110,32,51,50,32,102,117,110,99,116,105,111,110,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_12 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_12 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_12->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_12)->f0 = ((tn_str *)&s_11);
#else
((V_ea9277c9_13 *)t_12)->f0 = ((tn_str *)&s_11);
#endif
return t_12;
}
static const struct { int32_t len; char d[8]; } s_13 = { 7, { 118,101,114,115,105,111,110,0 } };
static const struct { int32_t len; char d[10]; } s_14 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
static const struct { int32_t len; char d[12]; } s_15 = { 11, { 100,101,115,99,114,105,112,116,105,111,110,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_16 = tn_arr_new(3, 8, 16693329937);
#else
tn_arr * t_16 = tn_arr_new(3, 4, 16693329937);
#endif
((tn_str * *)t_16->p)[0] = ((tn_str *)&s_13);
((tn_str * *)t_16->p)[1] = ((tn_str *)&s_14);
((tn_str * *)t_16->p)[2] = ((tn_str *)&s_15);
v2 = t_16;
tn_arr * t_17 = v0->f2;
tn_arr *x_18 = t_17;
int64_t n_18 = x_18->len;
tn_str * *p_18 = x_18->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_18 = tn_arr_new(n_18, 8, 16693329938);
#else
tn_arr *t_18 = tn_arr_new(n_18, 4, 16693329938);
#endif
tn_str * *o_18 = t_18->p;
struct c_mesh_reduce_938 c_mesh_reduce_938 = { p_18, o_18, v2 };
if (tn_par(w_mesh_reduce_844, &c_mesh_reduce_938, sizeof c_mesh_reduce_938, n_18, 0, 0)) {
#if __SIZEOF_POINTER__ == 8
t_18->len = tn_par_pack(o_18, 8);
#else
t_18->len = tn_par_pack(o_18, 4);
#endif
} else {
int64_t k_18 = 0;
for (int64_t i_18 = 0; i_18 < n_18; i_18++) {
v3 = p_18[i_18];
uint8_t t_19 = tn_index_str(v2, (int64_t)v3) >= 0;
o_18[k_18] = v3; k_18 += (!t_19);
}
t_18->len = k_18;
}
v4 = t_18;
int32_t t_20 = v4->len;
if ((t_20 > 0)) {
tn_arr *x_21 = v4;
int64_t n_21 = x_21->len;
tn_str * *p_21 = x_21->p;
#if __SIZEOF_POINTER__ == 8
tn_arr *t_21 = tn_arr_new(n_21, 8, 16693329939);
#else
tn_arr *t_21 = tn_arr_new(n_21, 4, 16693329939);
#endif
tn_str * *o_21 = t_21->p;
struct c_mesh_reduce_939 c_mesh_reduce_939 = { p_21, o_21 };
if (tn_par(w_mesh_reduce_845, &c_mesh_reduce_939, sizeof c_mesh_reduce_939, n_21, 164, 0)) {
} else {
for (int64_t i_21 = 0; i_21 < n_21; i_21++) {
v5 = p_21[i_21];
static const struct { int32_t len; char d[36]; } s_22 = { 35, { 117,110,107,110,111,119,110,32,102,117,110,99,116,105,111,110,45,108,105,98,114,97,114,121,32,114,111,111,116,32,107,101,121,32,39,0 } };
static const struct { int32_t len; char d[2]; } s_23 = { 1, { 39,0 } };
tn_str * t_24 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_22), v5, ((tn_str *)&s_23) }, 3);
o_21[i_21] = t_24;
}
}
static const struct { int32_t len; char d[2]; } s_25 = { 1, { 10,0 } };
tn_str * t_26 = tn_join(t_21, ((tn_str *)&s_25));
#if __SIZEOF_POINTER__ == 8
tn_enum * t_27 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_27 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_27->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_27)->f0 = t_26;
#else
((V_ea9277c9_13 *)t_27)->f0 = t_26;
#endif
return t_27;
}
tn_enum * t_28 = f__checked_graph_library(v1);
tn_enum * t_29 = t_28;
switch (t_29->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_29)->f0;
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_29)->f0;
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_30)->f0 = v6;
#else
((V_ea9277c9_13 *)t_30)->f0 = v6;
#endif
return t_30;
break;
}
default: __builtin_unreachable();
}
return ((tn_enum *)&tags[0]);
}
static tn_enum * f_merged_graph_library(S_json_tree_Tree * v0, S_json_tree_Tree * v1, uint8_t v2) {
tn_str * v3;
S_json_tree_Tree * v4;
S_json_tree_Tree * v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
int32_t t_1 = v0->f0;
uint8_t t_2 = (t_1 != 5);
if (!t_2) {
static const struct { int32_t len; char d[8]; } s_3 = { 7, { 118,101,114,115,105,111,110,0 } };
int32_t t_4 = f_whole_of(v0, ((tn_str *)&s_3), 0);
t_2 = (t_4 != 2);
}
if (t_2) {
static const struct { int32_t len; char d[43]; } s_5 = { 42, { 102,117,110,99,116,105,111,110,32,105,109,112,111,114,116,32,114,101,113,117,105,114,101,115,32,97,32,118,101,114,115,105,111,110,45,50,32,103,114,97,112,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_6)->f0 = ((tn_str *)&s_5);
#else
((V_ea9277c9_50 *)t_6)->f0 = ((tn_str *)&s_5);
#endif
return t_6;
}
tn_enum * t_7 = f_check_graph_library(v1);
tn_enum * t_8 = t_7;
switch (t_8->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_8)->f0;
tn_enum * t_9 = tn_alloc(sizeof(V_93a359bc_50));
#else
v3 = ((V_ea9277c9_13 *)t_8)->f0;
tn_enum * t_9 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_9->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_9)->f0 = v3;
#else
((V_ea9277c9_50 *)t_9)->f0 = v3;
#endif
return t_9;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[10]; } s_10 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
S_json_tree_Tree * t_11 = f_part_json_tree(v0, ((tn_str *)&s_10));
v4 = t_11;
int32_t t_12 = v4->f0;
if ((t_12 == 0)) {
#if __SIZEOF_POINTER__ == 8
tn_arr * t_13 = tn_arr_new(0, 8, 16693329948);
tn_arr * t_14 = tn_arr_new(0, 8, 16693329948);
#else
tn_arr * t_13 = tn_arr_new(0, 4, 16693329948);
tn_arr * t_14 = tn_arr_new(0, 4, 16693329948);
#endif
S_json_tree_Tree * t_15 = f_object_json_tree(t_13, t_14);
v4 = t_15;
}
int32_t t_16 = v4->f0;
if ((t_16 != 5)) {
static const struct { int32_t len; char d[34]; } s_17 = { 33, { 103,114,97,112,104,46,102,117,110,99,116,105,111,110,115,32,109,117,115,116,32,98,101,32,97,110,32,111,98,106,101,99,116,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_18 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_18 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_18->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_18)->f0 = ((tn_str *)&s_17);
#else
((V_ea9277c9_50 *)t_18)->f0 = ((tn_str *)&s_17);
#endif
return t_18;
}
static const struct { int32_t len; char d[10]; } s_19 = { 9, { 102,117,110,99,116,105,111,110,115,0 } };
S_json_tree_Tree * t_20 = f_part_json_tree(v1, ((tn_str *)&s_19));
v5 = t_20;
tn_arr * t_21 = v5->f3;
int32_t t_22 = t_21->len;
int32_t t_23 = t_22;
{
for (v6 = 0; v6 < t_23; v6++) {
tn_arr * t_24 = v5->f2;
int64_t t_25 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16693329952, t_25, t_24->len);
tn_str * t_26 = ((tn_str * *)t_24->p)[t_25];
v7 = t_26;
uint8_t t_27 = (!v2);
if (t_27) {
uint8_t t_28 = f_has_name_json_tree(v4, v7);
t_27 = t_28;
}
uint8_t t_29 = t_27;
if (t_29) {
S_json_tree_Tree * t_30 = f_part_json_tree(v4, v7);
tn_str * t_31 = f_write_json_tree(t_30);
tn_arr * t_32 = v5->f3;
int64_t t_33 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16693329953, t_33, t_32->len);
S_json_tree_Tree * t_34 = ((S_json_tree_Tree * *)t_32->p)[t_33];
tn_str * t_35 = f_write_json_tree(t_34);
t_29 = ((uint8_t)!tn_streq(t_31, t_35));
}
if (t_29) {
static const struct { int32_t len; char d[11]; } s_36 = { 10, { 102,117,110,99,116,105,111,110,32,39,0 } };
static const struct { int32_t len; char d[49]; } s_37 = { 48, { 39,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,32,119,105,116,104,32,97,32,100,105,102,102,101,114,101,110,116,32,115,105,103,110,97,116,117,114,101,47,98,111,100,121,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_36), v7, ((tn_str *)&s_37) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_39 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_39 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_39->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_39)->f0 = t_38;
#else
((V_ea9277c9_50 *)t_39)->f0 = t_38;
#endif
return t_39;
}
tn_arr * t_40 = v5->f3;
int64_t t_41 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16693329954, t_41, t_40->len);
S_json_tree_Tree * t_42 = ((S_json_tree_Tree * *)t_40->p)[t_41];
S_json_tree_Tree * t_43 = f_with_json_tree(v4, v7, t_42);
v4 = t_43;
}

}

tn_arr * t_44 = v4->f3;
int32_t t_45 = t_44->len;
if ((t_45 > 32)) {
static const struct { int32_t len; char d[47]; } s_46 = { 46, { 109,101,114,103,101,100,32,102,117,110,99,116,105,111,110,32,108,105,98,114,97,114,121,32,101,120,99,101,101,100,115,32,51,50,32,100,101,102,105,110,105,116,105,111,110,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_47 = tn_alloc(sizeof(V_93a359bc_50));
#else
tn_enum * t_47 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_47->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_47)->f0 = ((tn_str *)&s_46);
#else
((V_ea9277c9_50 *)t_47)->f0 = ((tn_str *)&s_46);
#endif
return t_47;
}
tn_enum * t_48 = f__checked_graph_library(v4);
tn_enum * t_49 = t_48;
switch (t_49->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_49)->f0;
tn_enum * t_50 = tn_alloc(sizeof(V_93a359bc_50));
#else
v8 = ((V_ea9277c9_13 *)t_49)->f0;
tn_enum * t_50 = tn_alloc(sizeof(V_ea9277c9_50));
#endif
t_50->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_50 *)t_50)->f0 = v8;
#else
((V_ea9277c9_50 *)t_50)->f0 = v8;
#endif
return t_50;
break;
}
default: __builtin_unreachable();
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_51 = tn_alloc(sizeof(V_d67427f5));
#else
tn_enum * t_51 = tn_alloc(sizeof(V_929f09d7));
#endif
t_51->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_d67427f5 *)t_51)->f0 = v4;
#else
((V_929f09d7 *)t_51)->f0 = v4;
#endif
return t_51;
}
static inline int64_t f__hash_kept_files(tn_arr * v0) {
uint64_t t_1 = f_hash_of(v0);
return ((int64_t)t_1);
}
static inline uint8_t f_needs_reading(tn_arr * v0) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107148, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
uint8_t t_3 = (t_2 == INT64_C(0));
if (!t_3) {
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107148, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
t_3 = (t_5 != INT64_C(0));
}
return t_3;
}
static inline uint8_t f_is_same_kept_files(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107152, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
uint8_t t_3 = (t_2 == INT64_C(0));
if (!t_3) {
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107152, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
int64_t t_6 = f__hash_kept_files(v1);
t_3 = (t_5 != t_6);
}
if (t_3) {
return 0;
}
int64_t t_7 = (int64_t)2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107153, t_7, v0->len);
((int64_t *)v0->p)[t_7] = INT64_C(0);
return 1;
}
static void f_keep_kept_files(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107158, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
((int64_t *)v0->p)[t_1] = (t_2 + INT64_C(1));
int64_t t_3 = (int64_t)1;
int64_t t_4 = f__hash_kept_files(v1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107159, t_3, v0->len);
((int64_t *)v0->p)[t_3] = t_4;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107160, t_5, v0->len);
((int64_t *)v0->p)[t_5] = INT64_C(0);
}
static inline uint8_t f_stay_kept_files(tn_arr * v0) {
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107165, t_1, v0->len);
((int64_t *)v0->p)[t_1] = INT64_C(0);
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16710107166, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
return (t_3 != INT64_C(0));
}
static inline uint8_t f__changed_program_alone(S_program_alone_Crowd * v0) {
tn_arr * t_1 = v0->f2;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16726884386, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
return 1;
}
static inline uint8_t f_is_value_program_alone(float v0) {
float t_1 = fabsf(v0);
return (t_1 <= (10000000.0f));
}
static inline uint8_t f__are_values(tn_arr * v0) {
float v1;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
float *p_1 = x_1->p;
uint8_t t_1 = 1;
struct c_mesh_reduce_940 c_mesh_reduce_940 = { p_1, 0 };
if (tn_par(w_mesh_reduce_846, &c_mesh_reduce_940, sizeof c_mesh_reduce_940, n_1, 12, 1)) {
t_1 = !tn_par_any();
} else {
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
uint8_t t_2 = f_is_value_program_alone(v1);
if (!t_2) { t_1 = 0; break; }
}
}
return t_1;
}
static void f__put_program_alone(tn_arr * v0, int32_t v1, tn_arr * v2) {
int32_t v3;
int32_t t_1 = v2->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
int64_t t_5 = v1;
int64_t t_6 = INT64_C(0) + t_5;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_6, 0, t_2) && tn_fits(t_6, 0, t_2, l_3) && tn_fits(INT64_C(0), 0, t_2, l_4), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_7 = ((int64_t)v1 + (int64_t)v3);
float t_8 = ((float *)d_4)[(int64_t)v3];
int64_t t_9 = f_bits_gpu(t_8);
if (__builtin_expect((uint32_t)t_9 != t_9, 0)) tn_panic(17, 16726884394, t_9, 5);
((uint32_t *)d_3)[t_7] = t_9;
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_10), 0)) tn_panic(217, 16726884394, 0, 0);
int64_t t_11 = (int64_t)t_10;
int64_t t_12 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_4, 0)) tn_panic(1, 16726884394, t_12, l_4);
float t_13 = ((float *)d_4)[t_12];
int64_t t_14 = f_bits_gpu(t_13);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 16726884394, t_14, 5);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16726884394, t_11, l_3);
((uint32_t *)d_3)[t_11] = t_14;
}

}

}
static inline int32_t f_create_program_alone(S_program_alone_Crowd * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
uint8_t v4;
uint8_t t_1 = f__are_values(v1);
if ((!t_1)) {
return (-1);
}
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int32_t t_4 = (t_3 / 10);
{
for (v2 = 0; v2 < t_4; v2++) {
v3 = (v2 * 10);
tn_arr * t_5 = v0->f0;
int64_t t_6 = ((int64_t)v3 + (int64_t)9);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16726884401, t_6, t_5->len);
int64_t t_7 = ((uint32_t *)t_5->p)[t_6];
if ((t_7 != INT64_C(0))) {
continue;
}
tn_arr * t_8 = v0->f0;
int64_t t_9 = ((int64_t)v3 + (int64_t)8);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16726884402, t_9, t_8->len);
int64_t t_10 = ((uint32_t *)t_8->p)[t_9];
if ((t_10 == INT64_C(4294967295))) {
tn_arr * t_11 = v0->f0;
int64_t t_12 = ((int64_t)v3 + (int64_t)9);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16726884403, t_12, t_11->len);
((uint32_t *)t_11->p)[t_12] = INT64_C(2);
continue;
}
tn_arr * t_13 = v0->f0;
int64_t t_14 = ((int64_t)v3 + (int64_t)8);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16726884406, t_14, t_13->len);
int64_t t_15 = ((uint32_t *)t_13->p)[t_14];
int64_t t_16 = (t_15 + INT64_C(1));
if (__builtin_expect((uint32_t)t_16 != t_16, 0)) tn_panic(17, 16726884406, t_16, 5);
((uint32_t *)t_13->p)[t_14] = t_16;
tn_arr * t_17 = v0->f0;
int64_t t_18 = ((int64_t)v3 + (int64_t)9);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16726884407, t_18, t_17->len);
((uint32_t *)t_17->p)[t_18] = INT64_C(1);
tn_arr * t_19 = v0->f0;
f__put_program_alone(t_19, v3, v1);
uint8_t t_20 = f__changed_program_alone(v0);
v4 = t_20;
return v2;
}

}

return (-1);
}
static inline uint8_t f_is_source(S_program_alone_Crowd * v0, int64_t v1, int64_t v2) {
int32_t v3;
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int64_t t_4 = ((int64_t)t_3);
int64_t t_5 = INT64_C(10);
t_1 = (v1 >= (t_4 / t_5));
}
if (t_1) {
return 0;
}
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884417, v1, 4);
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 10, &t_6), 0)) tn_panic(217, 16726884417, 0, 0);
v3 = t_6;
tn_arr * t_7 = v0->f0;
int64_t t_8 = ((int64_t)v3 + (int64_t)9);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16726884418, t_8, t_7->len);
int64_t t_9 = ((uint32_t *)t_7->p)[t_8];
uint8_t t_10 = (t_9 == INT64_C(1));
if (t_10) {
tn_arr * t_11 = v0->f0;
int64_t t_12 = ((int64_t)v3 + (int64_t)8);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16726884418, t_12, t_11->len);
int64_t t_13 = ((uint32_t *)t_11->p)[t_12];
t_10 = (((int64_t)t_13) == v2);
}
return t_10;
}
static inline uint8_t f_retire_program_alone(S_program_alone_Crowd * v0, int64_t v1, int64_t v2) {
uint8_t t_1 = f_is_source(v0, v1, v2);
if ((!t_1)) {
return 0;
}
tn_arr * t_2 = v0->f0;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884424, v1, 4);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 10, &t_3), 0)) tn_panic(217, 16726884424, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, 9, &t_4), 0)) tn_panic(217, 16726884424, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16726884424, t_5, t_2->len);
((uint32_t *)t_2->p)[t_5] = INT64_C(0);
uint8_t t_6 = f__changed_program_alone(v0);
return t_6;
}
static inline uint8_t f_set_program_alone(S_program_alone_Crowd * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, uint8_t v5) {
int32_t v6;
int32_t v7;
uint8_t t_1 = f_is_source(v0, v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
int32_t t_3 = v4->len;
t_2 = ((v3 + ((int64_t)t_3)) > INT64_C(8));
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f__are_values(v4);
t_4 = (!t_5);
}
if (t_4) {
return 0;
}
tn_arr * t_6 = v0->f0;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884431, v1, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 10, &t_7), 0)) tn_panic(217, 16726884431, 0, 0);
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16726884431, v3, 4);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, ((int32_t)v3), &t_8), 0)) tn_panic(217, 16726884431, 0, 0);
f__put_program_alone(t_6, t_8, v4);
if (v5) {
tn_arr * t_9 = v0->f1;
int32_t t_10 = t_9->len;
int32_t t_11 = (t_10 / 12);
{
for (v6 = 0; v6 < t_11; v6++) {
v7 = (v6 * 12);
tn_arr * t_12 = v0->f1;
int64_t t_13 = ((int64_t)v7 + (int64_t)10);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16726884435, t_13, t_12->len);
int64_t t_14 = ((uint32_t *)t_12->p)[t_13];
uint8_t t_15 = (t_14 != INT64_C(0));
if (t_15) {
tn_arr * t_16 = v0->f1;
int64_t t_17 = ((int64_t)v7 + (int64_t)8);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16726884435, t_17, t_16->len);
int64_t t_18 = ((uint32_t *)t_16->p)[t_17];
t_15 = (((int64_t)t_18) == v1);
}
uint8_t t_19 = t_15;
if (t_19) {
tn_arr * t_20 = v0->f1;
int64_t t_21 = ((int64_t)v7 + (int64_t)9);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16726884435, t_21, t_20->len);
int64_t t_22 = ((uint32_t *)t_20->p)[t_21];
t_19 = (((int64_t)t_22) == v2);
}
if (t_19) {
tn_arr * t_23 = v0->f1;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16726884435, v3, 4);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v7, ((int32_t)v3), &t_24), 0)) tn_panic(217, 16726884435, 0, 0);
f__put_program_alone(t_23, t_24, v4);
}
}

}

}
uint8_t t_25 = f__changed_program_alone(v0);
return t_25;
}
static inline uint8_t f_is_particle(S_program_alone_Crowd * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int64_t t_3 = ((int64_t)t_2);
int64_t t_4 = INT64_C(12);
uint8_t t_5 = (v1 < (t_3 / t_4));
if (t_5) {
tn_arr * t_6 = v0->f1;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884441, v1, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 12, &t_7), 0)) tn_panic(217, 16726884441, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(t_7, 10, &t_8), 0)) tn_panic(217, 16726884441, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16726884441, t_9, t_6->len);
int64_t t_10 = ((uint32_t *)t_6->p)[t_9];
t_5 = (t_10 != INT64_C(0));
}
return t_5;
}
static inline uint8_t f_settle_program_alone(S_program_alone_Crowd * v0, int64_t v1, int64_t v2, int64_t v3) {
int32_t v4;
int32_t v5;
uint8_t t_1 = f_is_source(v0, v2, v3);
uint8_t t_2 = (!t_1);
if (!t_2) {
tn_arr * t_3 = v0->f1;
int32_t t_4 = t_3->len;
int64_t t_5 = ((int64_t)t_4);
int64_t t_6 = INT64_C(12);
t_2 = (v1 >= (t_5 / t_6));
}
uint8_t t_7 = t_2;
if (!t_7) {
uint8_t t_8 = f_is_particle(v0, v1);
t_7 = t_8;
}
if (t_7) {
return 0;
}
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884445, v1, 4);
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 12, &t_9), 0)) tn_panic(217, 16726884445, 0, 0);
v4 = t_9;
int64_t t_10 = v4;
int64_t t_11 = INT64_C(0) + t_10;
tn_arr *r_12 = v0->f1; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_11, 0, 8, l_12), 1), 1, 1.0)) {
for (v5 = 0; v5 < 8; v5++) {
int64_t t_13 = ((int64_t)v4 + (int64_t)v5);
tn_arr * t_14 = v0->f0;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16726884446, v2, 4);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v2), 10, &t_15), 0)) tn_panic(217, 16726884446, 0, 0);
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(t_15, v5, &t_16), 0)) tn_panic(217, 16726884446, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16726884446, t_17, t_14->len);
int64_t t_18 = ((uint32_t *)t_14->p)[t_17];
((uint32_t *)d_12)[t_13] = t_18;
}
} else {
for (v5 = 0; v5 < 8; v5++) {
tn_arr * t_19 = v0->f1;
int64_t t_20 = ((int64_t)v4 + (int64_t)v5);
tn_arr * t_21 = v0->f0;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16726884446, v2, 4);
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v2), 10, &t_22), 0)) tn_panic(217, 16726884446, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v5, &t_23), 0)) tn_panic(217, 16726884446, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16726884446, t_24, t_21->len);
int64_t t_25 = ((uint32_t *)t_21->p)[t_24];
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16726884446, t_20, t_19->len);
((uint32_t *)t_19->p)[t_20] = t_25;
}

}

tn_arr * t_26 = v0->f1;
int64_t t_27 = ((int64_t)v4 + (int64_t)8);
if (__builtin_expect((uint32_t)v2 != v2, 0)) tn_panic(17, 16726884447, v2, 5);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16726884447, t_27, t_26->len);
((uint32_t *)t_26->p)[t_27] = v2;
tn_arr * t_28 = v0->f1;
int64_t t_29 = ((int64_t)v4 + (int64_t)9);
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 16726884448, v3, 5);
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16726884448, t_29, t_28->len);
((uint32_t *)t_28->p)[t_29] = v3;
tn_arr * t_30 = v0->f1;
int64_t t_31 = ((int64_t)v4 + (int64_t)10);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16726884449, t_31, t_30->len);
((uint32_t *)t_30->p)[t_31] = INT64_C(1);
tn_arr * t_32 = v0->f1;
int64_t t_33 = ((int64_t)v4 + (int64_t)11);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16726884450, t_33, t_32->len);
((uint32_t *)t_32->p)[t_33] = INT64_C(1);
uint8_t t_34 = f__changed_program_alone(v0);
return t_34;
}
static inline uint8_t f_born(S_program_alone_Crowd * v0, int64_t v1) {
uint8_t t_1 = f_is_particle(v0, v1);
uint8_t t_2 = (!t_1);
if (!t_2) {
tn_arr * t_3 = v0->f1;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884456, v1, 4);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 12, &t_4), 0)) tn_panic(217, 16726884456, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 11, &t_5), 0)) tn_panic(217, 16726884456, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16726884456, t_6, t_3->len);
int64_t t_7 = ((uint32_t *)t_3->p)[t_6];
t_2 = (t_7 != INT64_C(1));
}
if (t_2) {
return 0;
}
tn_arr * t_8 = v0->f1;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884457, v1, 4);
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 12, &t_9), 0)) tn_panic(217, 16726884457, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(t_9, 11, &t_10), 0)) tn_panic(217, 16726884457, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16726884457, t_11, t_8->len);
((uint32_t *)t_8->p)[t_11] = INT64_C(0);
uint8_t t_12 = f__changed_program_alone(v0);
return t_12;
}
static inline uint8_t f_kill_program_alone(S_program_alone_Crowd * v0, int64_t v1) {
int32_t v2;
uint8_t t_1 = f_is_particle(v0, v1);
if ((!t_1)) {
return 0;
}
{
for (v2 = 0; v2 < 12; v2++) {
tn_arr * t_2 = v0->f1;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884463, v1, 4);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 12, &t_3), 0)) tn_panic(217, 16726884463, 0, 0);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(t_3, v2, &t_4), 0)) tn_panic(217, 16726884463, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16726884463, t_5, t_2->len);
((uint32_t *)t_2->p)[t_5] = INT64_C(0);
}

}

uint8_t t_6 = f__changed_program_alone(v0);
return t_6;
}
static void f_clear_program_alone(S_program_alone_Crowd * v0) {
int32_t v1;
uint8_t v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f1; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v1 = 0; v1 < t_3; v1++) {
int64_t t_5 = (int64_t)v1;
((uint32_t *)d_4)[t_5] = INT64_C(0);
}
} else {
for (v1 = 0; v1 < t_3; v1++) {
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16726884468, t_7, t_6->len);
((uint32_t *)t_6->p)[t_7] = INT64_C(0);
}

}

uint8_t t_8 = f__changed_program_alone(v0);
v2 = t_8;
}
static void f_begin_program_alone(S_program_alone_Places * v0) {
int32_t v1;
int32_t v2;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
v1 = t_2;
int32_t t_3 = v1;
tn_arr *r_4 = v0->f1; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_3, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
int64_t t_5 = (int64_t)v2;
((int32_t *)d_4)[t_5] = ((v1 - 1) - v2);
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16726884492, t_7, t_6->len);
((int32_t *)t_6->p)[t_7] = ((v1 - 1) - v2);
}

}

tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16726884493, t_9, t_8->len);
((int32_t *)t_8->p)[t_9] = v1;
}
static inline int32_t f_acquire(S_program_alone_Places * v0, S_program_alone_Crowd * v1, int64_t v2, int64_t v3) {
int32_t v4;
int32_t v5;
uint8_t t_1 = f_is_source(v1, v2, v3);
if ((!t_1)) {
return (-1);
}
for (;;) {
tn_arr * t_2 = v0->f2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16726884499, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
if (!(t_4 > 0)) break;
tn_arr * t_5 = v0->f1;
tn_arr * t_6 = v0->f2;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16726884500, t_7, t_6->len);
int32_t t_8 = ((int32_t *)t_6->p)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_sub_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 16726884500, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16726884500, t_10, t_5->len);
int32_t t_11 = ((int32_t *)t_5->p)[t_10];
v4 = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_12), 0)) tn_panic(217, 16726884501, 0, 0);
v5 = t_12;
tn_arr * t_13 = v0->f0;
int64_t t_14 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16726884502, t_14, t_13->len);
int64_t t_15 = ((uint32_t *)t_13->p)[t_14];
if ((t_15 == INT64_C(4294967295))) {
tn_arr * t_16 = v0->f0;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_17), 0)) tn_panic(217, 16726884503, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16726884503, t_18, t_16->len);
((uint32_t *)t_16->p)[t_18] = INT64_C(2);
tn_arr * t_19 = v0->f2;
int64_t t_20 = (int64_t)0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16726884504, t_20, t_19->len);
int32_t t_21 = ((int32_t *)t_19->p)[t_20];
int32_t t_22; if (__builtin_expect(__builtin_sub_overflow(t_21, 1, &t_22), 0)) tn_panic(217, 16726884504, 0, 0);
((int32_t *)t_19->p)[t_20] = t_22;
continue;
}
uint8_t t_23 = f_settle_program_alone(v1, ((int64_t)v4), v2, v3);
if ((!t_23)) {
return (-1);
}
tn_arr * t_24 = v0->f2;
int64_t t_25 = (int64_t)0;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16726884508, t_25, t_24->len);
int32_t t_26 = ((int32_t *)t_24->p)[t_25];
int32_t t_27; if (__builtin_expect(__builtin_sub_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 16726884508, 0, 0);
((int32_t *)t_24->p)[t_25] = t_27;
tn_arr * t_28 = v0->f0;
int64_t t_29 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16726884509, t_29, t_28->len);
int64_t t_30 = ((uint32_t *)t_28->p)[t_29];
int64_t t_31 = (t_30 + INT64_C(1));
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16726884509, t_31, 5);
((uint32_t *)t_28->p)[t_29] = t_31;
tn_arr * t_32 = v0->f0;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_33), 0)) tn_panic(217, 16726884510, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16726884510, t_34, t_32->len);
((uint32_t *)t_32->p)[t_34] = (INT64_C(1) | INT64_C(4));
tn_arr * t_35 = v0->f2;
int64_t t_36 = (int64_t)1;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16726884511, t_36, t_35->len);
int32_t t_37 = ((int32_t *)t_35->p)[t_36];
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 16726884511, 0, 0);
((int32_t *)t_35->p)[t_36] = t_38;
tn_arr * t_39 = v0->f2;
int64_t t_40 = (int64_t)2;
tn_arr * t_41 = v0->f2;
int64_t t_42 = (int64_t)2;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16726884512, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_44), 0)) tn_panic(217, 16726884512, 0, 0);
int32_t t_45 = t_44 > t_43 ? t_44 : t_43;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16726884512, t_40, t_39->len);
((int32_t *)t_39->p)[t_40] = t_45;
return v4;
}


return (-1);
}
static inline uint8_t f_is_alive(S_program_alone_Places * v0, int64_t v1, int64_t v2) {
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
int64_t t_4 = ((int64_t)t_3);
int64_t t_5 = INT64_C(2);
t_1 = (v1 >= (t_4 / t_5));
}
if (t_1) {
return 0;
}
tn_arr * t_6 = v0->f0;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884520, v1, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 2, &t_7), 0)) tn_panic(217, 16726884520, 0, 0);
int64_t t_8 = ((int64_t)t_7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16726884520, t_8, t_6->len);
int64_t t_9 = ((uint32_t *)t_6->p)[t_8];
uint8_t t_10 = ((t_9 & INT64_C(1)) != INT64_C(0));
if (t_10) {
tn_arr * t_11 = v0->f0;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884520, v1, 4);
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 2, &t_12), 0)) tn_panic(217, 16726884520, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16726884520, t_13, t_11->len);
int64_t t_14 = ((uint32_t *)t_11->p)[t_13];
t_10 = (((int64_t)t_14) == v2);
}
return t_10;
}
static inline uint8_t f_needs_birth(S_program_alone_Places * v0, int64_t v1, int64_t v2) {
uint8_t t_1 = f_is_alive(v0, v1, v2);
uint8_t t_2 = t_1;
if (t_2) {
tn_arr * t_3 = v0->f0;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16726884523, v1, 4);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), 2, &t_4), 0)) tn_panic(217, 16726884523, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16726884523, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16726884523, t_6, t_3->len);
int64_t t_7 = ((uint32_t *)t_3->p)[t_6];
t_2 = ((t_7 & INT64_C(4)) != INT64_C(0));
}
return t_2;
}
static inline uint8_t f_birth_told(S_program_alone_Places * v0, S_program_alone_Crowd * v1, int64_t v2, int64_t v3) {
uint8_t t_1 = f_needs_birth(v0, v2, v3);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f_born(v1, v2);
t_2 = (!t_3);
}
if (t_2) {
return 0;
}
tn_arr * t_4 = v0->f0;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16726884527, v2, 4);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v2), 2, &t_5), 0)) tn_panic(217, 16726884527, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16726884527, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16726884527, t_7, t_4->len);
((uint32_t *)t_4->p)[t_7] = INT64_C(1);
return 1;
}
static inline uint8_t f_release_program_alone(S_program_alone_Places * v0, S_program_alone_Crowd * v1, int64_t v2, int64_t v3) {
uint8_t t_1 = f_is_alive(v0, v2, v3);
uint8_t t_2 = (!t_1);
if (!t_2) {
uint8_t t_3 = f_kill_program_alone(v1, v2);
t_2 = (!t_3);
}
if (t_2) {
return 0;
}
tn_arr * t_4 = v0->f0;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16726884534, v2, 4);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v2), 2, &t_5), 0)) tn_panic(217, 16726884534, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(t_5, 1, &t_6), 0)) tn_panic(217, 16726884534, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16726884534, t_7, t_4->len);
((uint32_t *)t_4->p)[t_7] = INT64_C(0);
tn_arr * t_8 = v0->f2;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16726884535, t_9, t_8->len);
int32_t t_10 = ((int32_t *)t_8->p)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_sub_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 16726884535, 0, 0);
((int32_t *)t_8->p)[t_9] = t_11;
tn_arr * t_12 = v0->f1;
tn_arr * t_13 = v0->f2;
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16726884536, t_14, t_13->len);
int32_t t_15 = ((int32_t *)t_13->p)[t_14];
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16726884536, v2, 4);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16726884536, t_16, t_12->len);
((int32_t *)t_12->p)[t_16] = ((int32_t)v2);
tn_arr * t_17 = v0->f2;
int64_t t_18 = (int64_t)0;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16726884537, t_18, t_17->len);
int32_t t_19 = ((int32_t *)t_17->p)[t_18];
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_19, 1, &t_20), 0)) tn_panic(217, 16726884537, 0, 0);
((int32_t *)t_17->p)[t_18] = t_20;
for (;;) {
tn_arr * t_21 = v0->f2;
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16726884538, t_22, t_21->len);
int32_t t_23 = ((int32_t *)t_21->p)[t_22];
uint8_t t_24 = (t_23 > 0);
if (t_24) {
tn_arr * t_25 = v0->f0;
tn_arr * t_26 = v0->f2;
int64_t t_27 = (int64_t)2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16726884538, t_27, t_26->len);
int32_t t_28 = ((int32_t *)t_26->p)[t_27];
int32_t t_29; if (__builtin_expect(__builtin_sub_overflow(t_28, 1, &t_29), 0)) tn_panic(217, 16726884538, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(t_29, 2, &t_30), 0)) tn_panic(217, 16726884538, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, 1, &t_31), 0)) tn_panic(217, 16726884538, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16726884538, t_32, t_25->len);
int64_t t_33 = ((uint32_t *)t_25->p)[t_32];
t_24 = ((t_33 & INT64_C(1)) == INT64_C(0));
}
if (!t_24) break;
tn_arr * t_34 = v0->f2;
int64_t t_35 = (int64_t)2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16726884538, t_35, t_34->len);
int32_t t_36 = ((int32_t *)t_34->p)[t_35];
int32_t t_37; if (__builtin_expect(__builtin_sub_overflow(t_36, 1, &t_37), 0)) tn_panic(217, 16726884538, 0, 0);
((int32_t *)t_34->p)[t_35] = t_37;
}


return 1;
}
static inline uint8_t f_is_ready_program_alone(tn_arr * v0) {
int32_t v1;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t a_2 = 0, n_2 = tn_range_len(a_2, 4, 16726884561);
uint8_t t_2 = 1;
struct c_mesh_reduce_941 c_mesh_reduce_941 = { a_2, 0, v0 };
if (tn_par(w_mesh_reduce_847, &c_mesh_reduce_941, sizeof c_mesh_reduce_941, n_2, 5, 1)) {
t_2 = !tn_par_any();
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v1 = a_2 + i_2;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16726884561, t_3, v0->len);
int32_t t_4 = ((int32_t *)v0->p)[t_3];
if (!(t_4 != 0)) { t_2 = 0; break; }
}
}
uint8_t t_5 = t_2;
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static void f_close_program_alone(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884564, t_1, v1->len);
int32_t t_2 = ((int32_t *)v1->p)[t_1];
if ((t_2 != 0)) {
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884564, t_3, v1->len);
int32_t t_4 = ((int32_t *)v1->p)[t_3];
f_destroy_compute(v0, t_4);
}
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, 4, l_5), 1), 1, 1.0)) {
for (v2 = 1; v2 < 4; v2++) {
int32_t t_6 = ((int32_t *)d_5)[(int64_t)v2];
if ((t_6 != 0)) {
int32_t t_7 = ((int32_t *)d_5)[(int64_t)v2];
f_destroy_buffer(v0, t_7);
}
}
} else {
for (v2 = 1; v2 < 4; v2++) {
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_5, 0)) tn_panic(1, 16726884565, t_8, l_5);
int32_t t_9 = ((int32_t *)d_5)[t_8];
if ((t_9 != 0)) {
int64_t t_10 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 16726884565, t_10, l_5);
int32_t t_11 = ((int32_t *)d_5)[t_10];
f_destroy_buffer(v0, t_11);
}
}

}

int64_t l_12 = v1->len; void *d_12 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 6, l_12), 1), 1, 1.0)) {
for (v3 = 0; v3 < 6; v3++) {
int64_t t_13 = (int64_t)v3;
((int32_t *)d_12)[t_13] = 0;
}
} else {
for (v3 = 0; v3 < 6; v3++) {
int64_t t_14 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_12, 0)) tn_panic(1, 16726884566, t_14, l_12);
((int32_t *)d_12)[t_14] = 0;
}

}

}
static inline uint8_t f__is_own(int64_t v0) {
uint8_t t_1 = (v0 >= INT64_C(16));
if (t_1) {
t_1 = (v0 < INT64_C(24));
}
return t_1;
}
static tn_str * f__refusal_program_alone(S_gpu_Gpu * v0, tn_arr * v1, int64_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
uint8_t t_1 = f_can_gpu(v0, 0);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = f_fact_gpu(v0, 0);
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
uint8_t t_5 = f_can_with(v0, 2, 9, 0);
t_4 = (!t_5);
}
t_2 = t_4;
}
if (t_2) {
static const struct { int32_t len; char d[48]; } s_6 = { 47, { 83,112,101,99,116,114,97,70,88,32,86,77,32,110,101,101,100,115,32,99,111,109,112,117,116,101,32,119,105,116,104,32,115,116,111,114,97,103,101,32,98,117,102,102,101,114,115,0 } };
return ((tn_str *)&s_6);
}
uint8_t t_7 = (v2 == INT64_C(0));
if (!t_7) {
t_7 = (v2 > INT64_C(65536));
}
uint8_t t_8 = t_7;
if (!t_8) {
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884573, t_9, v1->len);
int64_t t_10 = ((uint32_t *)v1->p)[t_9];
t_8 = (t_10 != INT64_C(1));
}
uint8_t t_11 = t_8;
if (!t_11) {
int64_t t_12 = (int64_t)1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884573, t_12, v1->len);
int64_t t_13 = ((uint32_t *)v1->p)[t_12];
t_11 = (t_13 > INT64_C(64));
}
uint8_t t_14 = t_11;
if (!t_14) {
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884573, t_15, v1->len);
int64_t t_16 = ((uint32_t *)v1->p)[t_15];
t_14 = (t_16 > INT64_C(512));
}
if (t_14) {
static const struct { int32_t len; char d[40]; } s_17 = { 39, { 105,110,118,97,108,105,100,32,83,112,101,99,116,114,97,70,88,32,71,80,85,32,86,77,32,65,66,73,32,111,114,32,98,117,100,103,101,116,115,0 } };
return ((tn_str *)&s_17);
}
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884574, t_18, v1->len);
int64_t t_19 = ((uint32_t *)v1->p)[t_18];
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 16726884574, t_19, 4);
int64_t a_20 = 0, n_20 = tn_range_len(a_20, ((int32_t)t_19), 16726884574);
uint8_t t_20 = 0;
struct c_mesh_reduce_942 c_mesh_reduce_942 = { a_20, 0, v1 };
if (tn_par(w_mesh_reduce_848, &c_mesh_reduce_942, sizeof c_mesh_reduce_942, n_20, 18, 1)) {
t_20 = tn_par_any();
} else {
for (int64_t i_20 = 0; i_20 < n_20; i_20++) {
v3 = a_20 + i_20;
int32_t t_21; if (__builtin_expect(__builtin_mul_overflow(v3, 8, &t_21), 0)) tn_panic(217, 16726884574, 0, 0);
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(4, t_21, &t_22), 0)) tn_panic(217, 16726884574, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, 2, &t_23), 0)) tn_panic(217, 16726884574, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884574, t_24, v1->len);
int64_t t_25 = ((uint32_t *)v1->p)[t_24];
uint8_t t_26 = f__is_own(t_25);
if (t_26) { t_20 = 1; break; }
}
}
if (t_20) {
static const struct { int32_t len; char d[65]; } s_27 = { 64, { 115,116,97,110,100,97,108,111,110,101,32,86,109,80,97,115,115,32,110,101,101,100,115,32,97,110,32,97,116,116,114,105,98,117,116,101,32,98,117,102,102,101,114,32,102,111,114,32,99,117,115,116,111,109,32,86,77,32,119,114,105,116,101,115,0 } };
return ((tn_str *)&s_27);
}
v4 = (4 + (64 * 8));
int64_t t_28 = (int64_t)2;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884576, t_28, v1->len);
int64_t t_29 = ((uint32_t *)v1->p)[t_28];
if (__builtin_expect((int32_t)t_29 != t_29, 0)) tn_panic(17, 16726884576, t_29, 4);
int64_t a_30 = 0, n_30 = tn_range_len(a_30, ((int32_t)t_29), 16726884576);
uint8_t t_30 = 0;
struct c_mesh_reduce_943 c_mesh_reduce_943 = { a_30, 0, v1, v4 };
if (tn_par(w_mesh_reduce_849, &c_mesh_reduce_943, sizeof c_mesh_reduce_943, n_30, 24, 1)) {
t_30 = tn_par_any();
} else {
for (int64_t i_30 = 0; i_30 < n_30; i_30++) {
v5 = a_30 + i_30;
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_31), 0)) tn_panic(217, 16726884576, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v4, t_31, &t_32), 0)) tn_panic(217, 16726884576, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884576, t_33, v1->len);
int64_t t_34 = ((uint32_t *)v1->p)[t_33];
uint8_t t_35 = (t_34 == INT64_C(1));
if (t_35) {
int32_t t_36; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_36), 0)) tn_panic(217, 16726884576, 0, 0);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v4, t_36, &t_37), 0)) tn_panic(217, 16726884576, 0, 0);
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 16726884576, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884576, t_39, v1->len);
int64_t t_40 = ((uint32_t *)v1->p)[t_39];
uint8_t t_41 = f__is_own(t_40);
t_35 = t_41;
}
if (t_35) { t_30 = 1; break; }
}
}
if (t_30) {
static const struct { int32_t len; char d[64]; } s_42 = { 63, { 115,116,97,110,100,97,108,111,110,101,32,86,109,80,97,115,115,32,110,101,101,100,115,32,97,110,32,97,116,116,114,105,98,117,116,101,32,98,117,102,102,101,114,32,102,111,114,32,99,117,115,116,111,109,32,86,77,32,114,101,97,100,115,0 } };
return ((tn_str *)&s_42);
}
uint8_t t_43 = f_can_update_shared(v0);
if ((!t_43)) {
static const struct { int32_t len; char d[50]; } s_44 = { 49, { 99,114,101,97,116,101,32,83,112,101,99,116,114,97,70,88,32,86,77,32,111,117,116,115,105,100,101,32,114,101,110,100,101,114,47,99,111,109,112,117,116,101,32,112,97,115,115,101,115,0 } };
return ((tn_str *)&s_44);
}
static const struct { int32_t len; char d[1]; } s_45 = { 0, { 0 } };
return ((tn_str *)&s_45);
}
static tn_str * f_open_program_alone(S_gpu_Gpu * v0, tn_arr * v1, void * v2, tn_arr * v3, int64_t v4) {
tn_str * v5;
tn_str * v6;
tn_str * t_1 = f__refusal_program_alone(v0, v3, v4);
v5 = t_1;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(v5, ((tn_str *)&s_2)))) {
return v5;
}
int64_t t_3 = (int64_t)0;
static const struct { int32_t len; char d[39]; } s_4 = { 38, { 83,112,101,99,116,114,97,70,88,32,101,120,112,101,114,105,109,101,110,116,97,108,32,71,80,85,32,112,97,114,116,105,99,108,101,32,86,77,0 } };
int32_t t_5 = f_create_kernel(v0, v2, 0, ((tn_str *)&s_4));
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884585, t_3, v1->len);
((int32_t *)v1->p)[t_3] = t_5;
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884586, t_6, v1->len);
int32_t t_7 = ((int32_t *)v1->p)[t_6];
if ((t_7 == 0)) {
static const struct { int32_t len; char d[26]; } s_8 = { 25, { 71,80,85,32,86,77,32,99,111,109,112,117,116,101,32,99,114,101,97,116,105,111,110,58,32,0 } };
tn_str * t_9 = f_last_error(v0);
tn_str * t_10 = tn_concat(((tn_str *)&s_8), t_9);
return t_10;
}
int64_t t_11 = (int64_t)1;
static const struct { int32_t len; char d[22]; } s_12 = { 21, { 83,112,101,99,116,114,97,70,88,32,86,77,32,98,121,116,101,99,111,100,101,0 } };
int32_t t_13 = f_create_words(v0, 2, v3, 0, ((tn_str *)&s_12));
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884587, t_11, v1->len);
((int32_t *)v1->p)[t_11] = t_13;
int64_t t_14 = (int64_t)2;
tn_arr * t_15 = tn_arr_new(1, 4, 16726884588);
((uint32_t *)t_15->p)[0] = INT64_C(0);
static const struct { int32_t len; char d[25]; } s_16 = { 24, { 83,112,101,99,116,114,97,70,88,32,86,77,32,101,114,114,111,114,32,99,111,117,110,116,0 } };
int32_t t_17 = f_create_words(v0, 2, t_15, 0, ((tn_str *)&s_16));
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884588, t_14, v1->len);
((int32_t *)v1->p)[t_14] = t_17;
int64_t t_18 = (int64_t)3;
static const struct { int32_t len; char d[37]; } s_19 = { 36, { 83,112,101,99,116,114,97,70,88,32,112,101,114,45,112,97,114,116,105,99,108,101,32,86,77,32,112,97,114,97,109,101,116,101,114,115,0 } };
int32_t t_20 = f_create_buffer(v0, 2, ((v4 * INT64_C(12)) * INT64_C(4)), 0, ((tn_str *)&s_19));
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884589, t_18, v1->len);
((int32_t *)v1->p)[t_18] = t_20;
int64_t t_21 = (int64_t)4;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16726884590, v4, 4);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884590, t_21, v1->len);
((int32_t *)v1->p)[t_21] = ((int32_t)v4);
uint8_t t_22 = f_is_ready_program_alone(v1);
if (t_22) {
static const struct { int32_t len; char d[1]; } s_23 = { 0, { 0 } };
return ((tn_str *)&s_23);
}
static const struct { int32_t len; char d[25]; } s_24 = { 24, { 71,80,85,32,86,77,32,98,117,102,102,101,114,32,99,114,101,97,116,105,111,110,58,32,0 } };
tn_str * t_25 = f_last_error(v0);
tn_str * t_26 = tn_concat(((tn_str *)&s_24), t_25);
v6 = t_26;
f_close_program_alone(v0, v1);
return v6;
}
static inline uint8_t f__differs_program_alone(int64_t v0, int64_t v1) {
uint8_t t_1 = (v0 != v1);
if (t_1) {
t_1 = (((v0 | v1) & INT64_C(2147483647)) != INT64_C(0));
}
return t_1;
}
static inline uint8_t f__is_news(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
if ((v2 >= v3)) {
return 1;
}
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v2, 12, &t_1), 0)) tn_panic(217, 16726884612, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow((v2 + 1), 12, &t_2), 0)) tn_panic(217, 16726884612, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_1, t_3, l_4) && tn_fits(INT64_C(0), t_1, t_3, l_5), 1), 1, 1.0)) {
for (v4 = t_1; v4 < t_3; v4++) {
int64_t t_6 = ((uint32_t *)d_4)[(int64_t)v4];
int64_t t_7 = ((uint32_t *)d_5)[(int64_t)v4];
uint8_t t_8 = f__differs_program_alone(t_6, t_7);
if (t_8) {
return 1;
}
}
} else {
for (v4 = t_1; v4 < t_3; v4++) {
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 16726884612, t_9, l_4);
int64_t t_10 = ((uint32_t *)d_4)[t_9];
int64_t t_11 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_5, 0)) tn_panic(1, 16726884612, t_11, l_5);
int64_t t_12 = ((uint32_t *)d_5)[t_11];
uint8_t t_13 = f__differs_program_alone(t_10, t_12);
if (t_13) {
return 1;
}
}

}

return 0;
}
static void f__tell_program_alone(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, int32_t v4) {
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)5;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884617, t_2, v1->len);
int32_t t_3 = ((int32_t *)v1->p)[t_2];
v5 = t_3;
v6 = 0;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
for (;;) { tn_release(m_5); tn_del_round(dr_6);
if (!(v6 < v4)) break;
uint8_t t_7 = f__is_news(v2, v3, v6, v5);
if ((!t_7)) {
v6 = (v6 + 1);
continue;
}
v7 = (v6 + 1);
for (;;) {
uint8_t t_8 = (v7 < v4);
if (t_8) {
uint8_t t_9 = f__is_news(v2, v3, v7, v5);
t_8 = t_9;
}
if (!t_8) break;
v7 = (v7 + 1);
}


int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 16726884626, t_10, l_4);
int32_t t_11 = ((int32_t *)d_4)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v6, 12, &t_12), 0)) tn_panic(217, 16726884626, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v7, 12, &t_13), 0)) tn_panic(217, 16726884626, 0, 0);
tn_arr * t_14 = tn_arr_slice(v2, t_12, (int64_t)t_13, 4, -1, 16726884626);
f_update_words(v0, t_11, t_14, ((((int64_t)v7) - ((int64_t)v6)) * INT64_C(12)), ((((int64_t)((int64_t)v6)) * INT64_C(12)) * INT64_C(4)));
v6 = v7;
}
tn_release(m_5); tn_del_round(dr_6);
 tn_del_out(dr_6);
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v4, 12, &t_15), 0)) tn_panic(217, 16726884629, 0, 0);
int32_t t_16 = t_15;
int64_t l_17 = v3->len; void *d_17 = (void *)v3->p;
int64_t l_18 = v2->len; void *d_18 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_16, l_17) && tn_fits(INT64_C(0), 0, t_16, l_18), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_16; v8++) {
int64_t t_19 = (int64_t)v8;
int64_t t_20 = ((uint32_t *)d_18)[(int64_t)v8];
((uint32_t *)d_17)[t_19] = t_20;
}
} else {
for (v8 = 0; v8 < t_16; v8++) {
int64_t t_21 = (int64_t)v8;
int64_t t_22 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_18, 0)) tn_panic(1, 16726884629, t_22, l_18);
int64_t t_23 = ((uint32_t *)d_18)[t_22];
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_17, 0)) tn_panic(1, 16726884629, t_21, l_17);
((uint32_t *)d_17)[t_21] = t_23;
}

}

int64_t t_24 = (int64_t)5;
int32_t t_25 = v4 > v5 ? v4 : v5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884630, t_24, v1->len);
((int32_t *)v1->p)[t_24] = t_25;
tn_release(mark); tn_del_out(dr_1);
}
static tn_str * f_run_program_alone(S_gpu_Gpu * v0, tn_arr * v1, S_program_alone_Step * v2, tn_arr * v3) {
tn_arr * v4;
int32_t v5;
uint8_t v6;
uint8_t t_1 = v2->f5;
uint8_t t_2 = t_1;
if (t_2) {
int64_t t_3 = v2->f1;
tn_arr * t_4 = v2->f6;
int32_t t_5 = t_4->len;
int64_t t_6 = ((int64_t)t_5);
int64_t t_7 = INT64_C(12);
int64_t t_8 = (int64_t)4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884635, t_8, v1->len);
int32_t t_9 = ((int32_t *)v1->p)[t_8];
int64_t t_10 = (t_6 / t_7);
int64_t t_11 = ((int64_t)t_9);
int64_t t_12 = t_11 < t_10 ? t_11 : t_10;
t_2 = (t_3 > t_12);
}
if (t_2) {
static const struct { int32_t len; char d[56]; } s_13 = { 55, { 71,80,85,32,86,77,32,115,111,117,114,99,101,32,115,110,97,112,115,104,111,116,115,32,101,120,99,101,101,100,32,97,108,108,111,99,97,116,101,100,32,112,97,114,116,105,99,108,101,32,115,108,111,116,115,0 } };
return ((tn_str *)&s_13);
}
uint8_t t_14 = f_is_ready_program_alone(v1);
uint8_t t_15 = (!t_14);
if (!t_15) {
int32_t t_16 = v2->f0;
t_15 = (t_16 == 0);
}
if (t_15) {
static const struct { int32_t len; char d[47]; } s_17 = { 46, { 71,80,85,32,86,77,32,110,111,116,32,105,110,105,116,105,97,108,105,122,101,100,32,111,114,32,115,116,97,116,101,32,98,117,102,102,101,114,32,109,105,115,115,105,110,103,0 } };
return ((tn_str *)&s_17);
}
int32_t t_18 = v2->f2;
uint8_t t_19 = (t_18 != 0);
if (t_19) {
int32_t t_20 = v2->f2;
t_19 = (t_20 != 1);
}
if (t_19) {
static const struct { int32_t len; char d[36]; } s_21 = { 35, { 71,80,85,32,86,77,32,97,99,99,101,112,116,115,32,111,110,108,121,32,83,112,97,119,110,32,111,114,32,85,112,100,97,116,101,0 } };
return ((tn_str *)&s_21);
}
float t_22 = v2->f3;
uint8_t t_23 = f_is_value_program_alone(t_22);
uint8_t t_24 = (!t_23);
if (!t_24) {
float t_25 = v2->f3;
t_24 = ((uint8_t)tn_lt_f32(t_25, (0.0f)));
}
if (t_24) {
static const struct { int32_t len; char d[43]; } s_26 = { 42, { 71,80,85,32,86,77,32,116,105,109,101,115,116,101,112,32,109,117,115,116,32,98,101,32,102,105,110,105,116,101,47,110,111,110,110,101,103,97,116,105,118,101,0 } };
return ((tn_str *)&s_26);
}
tn_arr * t_27 = v2->f4;
uint8_t t_28 = f__are_values(t_27);
if ((!t_28)) {
static const struct { int32_t len; char d[46]; } s_29 = { 45, { 71,80,85,32,86,77,32,112,97,114,97,109,101,116,101,114,32,105,115,32,110,111,110,102,105,110,105,116,101,32,111,114,32,111,117,116,32,111,102,32,114,97,110,103,101,0 } };
return ((tn_str *)&s_29);
}
uint8_t t_30 = f_healthy_gpu(v0);
uint8_t t_31 = (!t_30);
if (!t_31) {
uint8_t t_32 = f_can_update_shared(v0);
t_31 = (!t_32);
}
if (t_31) {
static const struct { int32_t len; char d[71]; } s_33 = { 70, { 71,80,85,32,86,77,32,100,105,115,112,97,116,99,104,32,114,101,113,117,105,114,101,115,32,97,32,104,101,97,108,116,104,121,32,102,114,97,109,101,32,111,117,116,115,105,100,101,32,114,101,110,100,101,114,47,99,111,109,112,117,116,101,32,112,97,115,115,101,115,0 } };
return ((tn_str *)&s_33);
}
int64_t t_34 = v2->f1;
if ((t_34 == INT64_C(0))) {
static const struct { int32_t len; char d[1]; } s_35 = { 0, { 0 } };
return ((tn_str *)&s_35);
}
uint8_t t_36 = v2->f5;
if (t_36) {
tn_arr * t_37 = v2->f6;
int64_t t_38 = v2->f1;
if (__builtin_expect((int32_t)t_38 != t_38, 0)) tn_panic(17, 16726884642, t_38, 4);
f__tell_program_alone(v0, v1, t_37, v3, ((int32_t)t_38));
}
int64_t t_39 = (int64_t)2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884643, t_39, v1->len);
int32_t t_40 = ((int32_t *)v1->p)[t_39];
tn_arr * t_41 = tn_arr_new(1, 4, 16726884643);
((uint32_t *)t_41->p)[0] = INT64_C(0);
f_update_words(v0, t_40, t_41, INT64_C(1), INT64_C(0));
int64_t t_42 = v2->f1;
if (__builtin_expect((uint32_t)t_42 != t_42, 0)) tn_panic(17, 16726884644, t_42, 5);
int32_t t_43 = v2->f2;
int64_t t_44 = ((int64_t)t_43);
if (__builtin_expect((uint32_t)t_44 != t_44, 0)) tn_panic(17, 16726884644, t_44, 5);
int64_t t_45;
uint8_t t_46 = v2->f5;
uint8_t t_47 = t_46;
switch (t_47) {
case INT64_C(1):
{
t_45 = INT64_C(1);
break;
}
default: {
t_45 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint32_t)t_45 != t_45, 0)) tn_panic(17, 16726884644, t_45, 5);
float t_48 = v2->f3;
int64_t t_49 = f_bits_gpu(t_48);
if (__builtin_expect((uint32_t)t_49 != t_49, 0)) tn_panic(17, 16726884644, t_49, 5);
tn_arr * t_50 = tn_arr_new(16, 4, 16726884644);
((uint32_t *)t_50->p)[0] = t_42;
((uint32_t *)t_50->p)[1] = t_44;
((uint32_t *)t_50->p)[2] = t_45;
((uint32_t *)t_50->p)[3] = INT64_C(0);
((uint32_t *)t_50->p)[4] = t_49;
((uint32_t *)t_50->p)[5] = INT64_C(0);
((uint32_t *)t_50->p)[6] = INT64_C(0);
((uint32_t *)t_50->p)[7] = INT64_C(0);
((uint32_t *)t_50->p)[8] = INT64_C(0);
((uint32_t *)t_50->p)[9] = INT64_C(0);
((uint32_t *)t_50->p)[10] = INT64_C(0);
((uint32_t *)t_50->p)[11] = INT64_C(0);
((uint32_t *)t_50->p)[12] = INT64_C(0);
((uint32_t *)t_50->p)[13] = INT64_C(0);
((uint32_t *)t_50->p)[14] = INT64_C(0);
((uint32_t *)t_50->p)[15] = INT64_C(0);
v4 = t_50;
tn_arr * t_51 = v2->f4;
f__put_program_alone(v4, 8, t_51);
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16726884646, t_52, v1->len);
int32_t t_53 = ((int32_t *)v1->p)[t_52];
uint8_t t_54 = f_begin_compute(v0, t_53);
if ((!t_54)) {
static const struct { int32_t len; char d[35]; } s_55 = { 34, { 71,80,85,32,86,77,32,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
return ((tn_str *)&s_55);
}
int32_t t_56 = v2->f0;
f_compute_buffer(v0, 0, t_56);
int64_t l_57 = v1->len; void *d_57 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 1, 4, l_57), 1), 1, 1.0)) {
for (v5 = 1; v5 < 4; v5++) {
int32_t t_58 = ((int32_t *)d_57)[(int64_t)v5];
f_compute_buffer(v0, v5, t_58);
}
} else {
for (v5 = 1; v5 < 4; v5++) {
int64_t t_59 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_57, 0)) tn_panic(1, 16726884648, t_59, l_57);
int32_t t_60 = ((int32_t *)d_57)[t_59];
f_compute_buffer(v0, v5, t_60);
}

}

f_compute_words(v0, v4);
int64_t t_61 = v2->f1;
uint8_t t_62 = f_dispatch_gpu(v0, t_61, INT64_C(1));
v6 = t_62;
f_end_compute(v0);
static const struct { int32_t len; char d[1]; } s_63 = { 0, { 0 } };
return ((tn_str *)&s_63);
}
static inline double f_sin2(double v0) { return x_fdg_math_sin2(v0); }
static inline double f_cos2(double v0) { return x_fdg_math_cos2(v0); }
static inline void * f_out_core(void) { return x_fdg_json_out(); }
static inline void f_text_core(void * v0, tn_str * v1, int64_t v2) { x_fdg_json_text(v0, (const char *)v1->d, v2); }
static inline tn_str * f_take_core(void * v0) { return tn_from_cstr(x_fdg_json_take(v0)); }
static inline int64_t f_plain_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_plain((const char *)v0->d, v1, v2); }
static inline uint8_t f_same_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_str * v4, int64_t v5) { return x_fdg_json_same((const char *)v0->d, v1, v2, v3, (const char *)v4->d, v5) != 0; }
static inline int64_t f_slot_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3) { return x_fdg_json_slot((const char *)v0->d, v1, v2, v3); }
static inline int64_t f_closing_core(tn_str * v0, int64_t v1, int64_t v2) { return x_fdg_json_closing((const char *)v0->d, v1, v2); }
static inline tn_str * f_unescape_core(tn_str * v0, int64_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return tn_from_cstr(x_fdg_json_unescape((const char *)v0->d, v1, v2, v3, v4->p, v5)); }
static void f_fail(S_json_Reader * v0, tn_str * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_str * t_1 = v0->f3;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_1, ((tn_str *)&s_2)))) {
return;
}
tn_str * t_3 = v0->f7;
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_3, ((tn_str *)&s_4)))) {
tn_str * t_5 = v0->f7;
static const struct { int32_t len; char d[3]; } s_6 = { 2, { 58,32,0 } };
tn_str * t_7 = tn_concat_n((tn_str *[]){ t_5, ((tn_str *)&s_6), v1 }, 3);
tn_str * t_8 = tn_keep_ks(t_7, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_8;
int32_t t_9 = v0->f2;
v0->f1 = t_9;
return;
}
v2 = 1;
v3 = 1;
int32_t t_10 = v0->f1;
int32_t t_11 = v0->f2;
int32_t t_12 = t_11 < t_10 ? t_11 : t_10;
int32_t t_13 = t_12;
if (__builtin_expect(tn_counts_in(v2, INT64_C(1), 0, t_13), 1)) {
for (v4 = 0; v4 < t_13; v4++) {
tn_str * t_14 = v0->f0;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 20250099746, t_15, t_14->len);
int32_t t_16 = (uint8_t)t_14->d[t_15];
if ((t_16 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 20250099750, 0, 0);
v3 = t_17;
}
}
} else {
for (v4 = 0; v4 < t_13; v4++) {
tn_str * t_18 = v0->f0;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 20250099746, t_19, t_18->len);
int32_t t_20 = (uint8_t)t_18->d[t_19];
if ((t_20 == 10)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_21), 0)) tn_panic(217, 20250099747, 0, 0);
v2 = t_21;
v3 = 1;
} else {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 20250099750, 0, 0);
v3 = t_22;
}
}

}

static const struct { int32_t len; char d[7]; } s_23 = { 6, { 106,115,111,110,58,32,0 } };
static const struct { int32_t len; char d[10]; } s_24 = { 9, { 32,97,116,32,108,105,110,101,32,0 } };
_Alignas(8) char b_25[72];
tn_str * t_26 = tn_str_int_at(b_25, v2);
static const struct { int32_t len; char d[10]; } s_27 = { 9, { 44,32,99,111,108,117,109,110,32,0 } };
_Alignas(8) char b_28[72];
tn_str * t_29 = tn_str_int_at(b_28, v3);
tn_str * t_30 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_23), v1, ((tn_str *)&s_24), t_26, ((tn_str *)&s_27), t_29 }, 6);
tn_str * t_31 = tn_keep_ks(t_30, ks);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(v0->f3), D); }
v0->f3 = t_31;
int32_t t_32 = v0->f2;
v0->f1 = t_32;
}
static void f_expected(S_json_Reader * v0, tn_str * v1) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1 = v0->f1;
int32_t t_2 = v0->f2;
if ((t_1 >= t_2)) {
static const struct { int32_t len; char d[10]; } s_3 = { 9, { 101,120,112,101,99,116,101,100,32,0 } };
static const struct { int32_t len; char d[16]; } s_4 = { 15, { 44,32,102,111,117,110,100,32,116,104,101,32,101,110,100,0 } };
tn_str * t_5 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_3), v1, ((tn_str *)&s_4) }, 3);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_5);
} else {
static const struct { int32_t len; char d[10]; } s_6 = { 9, { 101,120,112,101,99,116,101,100,32,0 } };
static const struct { int32_t len; char d[10]; } s_7 = { 9, { 44,32,102,111,117,110,100,32,96,0 } };
tn_str * t_8 = v0->f0;
int32_t t_9 = v0->f1;
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 20250099761, t_10, t_8->len);
int32_t t_11 = (uint8_t)t_8->d[t_10];
tn_str * t_12 = tn_chr(t_11, 20250099761);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 96,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_12, ((tn_str *)&s_13) }, 5);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_14);
}
}
static inline uint8_t f_close_core(S_json_Reader * v0) {
int32_t t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 20250099766, 0, 0);
v0->f1 = t_2;
int32_t t_3 = v0->f4;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 20250099767, 0, 0);
v0->f4 = t_4;
v0->f5 = 0;
return 0;
}
static tn_str * f_known_core(S_json_Reader * v0, int32_t v1, int32_t v2) {
tn_arr * v3;
tn_str * v4;
int64_t v5;
int32_t v6;
tn_str * v7;
tn_str * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f10;
v3 = t_1;
tn_str * t_2 = v0->f0;
v4 = t_2;
int32_t t_3 = v4->len;
v5 = ((int64_t)((int64_t)t_3));
int64_t t_4 = f_slot_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))));
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 20250099778, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 20250099779, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
v7 = t_6;
int32_t t_7 = v7->len;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_8), 0)) tn_panic(217, 20250099780, 0, 0);
uint8_t t_9 = (t_7 == t_8);
if (t_9) {
int32_t t_10 = v7->len;
uint8_t t_11 = f_same_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))), v7, ((int64_t)((int64_t)t_10)));
t_9 = t_11;
}
if (t_9) {
return v7;
}
tn_str * t_12 = tn_slice(v4, v1, (int64_t)v2, 20250099781);
v8 = t_12;
int32_t t_13 = v7->len;
if ((t_13 == 0)) {
int64_t t_14 = (int64_t)v6;
tn_str * t_15 = tn_keep_ks(v8, ks);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 20250099782, t_14, v3->len);
{ static const int32_t D[] = { 0, 1 }; tn_drop_ks(ks, ksd, (void *)(((tn_str * *)v3->p)[t_14]), D); }
((tn_str * *)v3->p)[t_14] = t_15;
}
return v8;
}
static inline int32_t f_hex4(tn_str * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 20250099787, 0, 0);
if ((t_1 > v2)) {
return (-1);
}
v3 = 0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 20250099789, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v4 = v1; v4 < t_3; v4++) {
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 20250099790, t_5, l_4);
int32_t t_6 = (uint8_t)((char *)d_4)[t_5];
v5 = t_6;
v6 = (-1);
uint8_t t_7 = (v5 >= 48);
if (t_7) {
t_7 = (v5 <= 57);
}
if (t_7) {
v6 = (v5 - 48);
} else {
uint8_t t_8 = (v5 >= 97);
if (t_8) {
t_8 = (v5 <= 102);
}
if (t_8) {
v6 = ((v5 - 97) + 10);
} else {
uint8_t t_9 = (v5 >= 65);
if (t_9) {
t_9 = (v5 <= 70);
}
if (t_9) {
v6 = ((v5 - 65) + 10);
}
}
}
if ((v6 < 0)) {
return (-1);
}
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_10), 0)) tn_panic(217, 20250099800, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 20250099800, 0, 0);
v3 = t_11;
}

}

return v3;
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
#ifndef FL_TYPE_fl_arr_u8
#define FL_TYPE_fl_arr_u8
typedef struct { uint8_t *ptr; int64_t len; } fl_arr_u8;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u8) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_u32
#define FL_TYPE_fl_arr_u32
typedef struct { uint32_t *ptr; int64_t len; } fl_arr_u32;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_u32) == FL_ALIGNOF(int64_t));
#endif
int32_t nemi_fdg_alone_create(fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, fl_arr_f32 values);
bool nemi_fdg_alone_is_source(fl_arr_u32 sources, int64_t source, int64_t generation);
bool nemi_fdg_alone_retire(fl_arr_u32 sources, fl_arr_long changes, int64_t source, int64_t generation);
bool nemi_fdg_alone_set(fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, int64_t source, int64_t generation, int64_t first, fl_arr_f32 values, bool all_of_them);
bool nemi_fdg_alone_spawn(fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, int64_t i, int64_t source, int64_t generation);
bool nemi_fdg_alone_born(fl_arr_u32 particles, fl_arr_long changes, int64_t i);
bool nemi_fdg_alone_kill(fl_arr_u32 particles, fl_arr_long changes, int64_t i);
void nemi_fdg_alone_clear(fl_arr_u32 particles, fl_arr_long changes);
void nemi_fdg_alone_begin(fl_arr_u32 places, fl_arr_int free, fl_arr_int counts);
int32_t nemi_fdg_alone_acquire(fl_arr_u32 places, fl_arr_int free, fl_arr_int counts, fl_arr_u32 sources, fl_arr_u32 particles, fl_arr_long changes, int64_t source, int64_t generation);
bool nemi_fdg_alone_is_alive(fl_arr_u32 places, int64_t i, int64_t generation, bool waits);
bool nemi_fdg_alone_told(fl_arr_u32 places, fl_arr_u32 particles, fl_arr_long changes, int64_t i, int64_t generation);
bool nemi_fdg_alone_release(fl_arr_u32 places, fl_arr_int free, fl_arr_int counts, fl_arr_u32 particles, fl_arr_long changes, int64_t i, int64_t generation);
fl_str nemi_fdg_alone_open(void *door, fl_arr_int s, void *kernel, fl_arr_u32 code, int64_t most);
void nemi_fdg_alone_close(void *door, fl_arr_int s);
fl_str nemi_fdg_alone_run(void *door, fl_arr_int s, int32_t states, int64_t count, int32_t stage, float dt, fl_arr_f32 values, bool has_own, fl_arr_u32 each, fl_arr_u32 told);
bool nemi_fdg_kept_reads(fl_arr_long row);
bool nemi_fdg_kept_same(fl_arr_long row, fl_arr_u8 bytes);
void nemi_fdg_kept_keep(fl_arr_long row, fl_arr_u8 bytes);
bool nemi_fdg_kept_stay(fl_arr_long row);
fl_str nemi_fdg_library_merge(fl_str graph, fl_str library, bool replaces);
__attribute__((visibility("default"))) int32_t nemi_fdg_alone_create(fl_arr_u32 fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, fl_arr_f32 fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		int32_t x = f_alone_create(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_is_source(fl_arr_u32 fl_a0, int64_t fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		uint8_t x = f_alone_is_source(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_retire(fl_arr_u32 fl_a0, fl_arr_long fl_a1, int64_t fl_a2, int64_t fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		uint8_t x = f_alone_retire(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_set(fl_arr_u32 fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, int64_t fl_a3, int64_t fl_a4, int64_t fl_a5, fl_arr_f32 fl_a6, bool fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		uint8_t x = f_alone_set(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_spawn(fl_arr_u32 fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, int64_t fl_a3, int64_t fl_a4, int64_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int64_t q5 = (int64_t)(fl_a5);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		uint8_t x = f_alone_spawn(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_born(fl_arr_u32 fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		uint8_t x = f_alone_born(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_kill(fl_arr_u32 fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q2 = (int64_t)(fl_a2);
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		uint8_t x = f_alone_kill(q0, q1, q2);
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
__attribute__((visibility("default"))) void nemi_fdg_alone_clear(fl_arr_u32 fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_alone_clear(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_alone_begin(fl_arr_u32 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		f_alone_begin(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_alone_acquire(fl_arr_u32 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_u32 fl_a3, fl_arr_u32 fl_a4, fl_arr_long fl_a5, int64_t fl_a6, int64_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q6 = (int64_t)(fl_a6);
		int64_t q7 = (int64_t)(fl_a7);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int64_t));
		int32_t x = f_alone_acquire(q0, q1, q2, q3, q4, q5, q6, q7);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_is_alive(fl_arr_u32 fl_a0, int64_t fl_a1, int64_t fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		int64_t q2 = (int64_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		uint8_t x = f_alone_is_alive(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_told(fl_arr_u32 fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, int64_t fl_a3, int64_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q3 = (int64_t)(fl_a3);
		int64_t q4 = (int64_t)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		uint8_t x = f_alone_told(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_alone_release(fl_arr_u32 fl_a0, fl_arr_int fl_a1, fl_arr_int fl_a2, fl_arr_u32 fl_a3, fl_arr_long fl_a4, int64_t fl_a5, int64_t fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q5 = (int64_t)(fl_a5);
		int64_t q6 = (int64_t)(fl_a6);
		int room = tn_lib_room(5);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(uint32_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		uint8_t x = f_alone_release(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_alone_open(void *fl_a0, fl_arr_int fl_a1, void *fl_a2, fl_arr_u32 fl_a3, int64_t fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		void * q2 = (void *)(fl_a2);
		int64_t q4 = (int64_t)(fl_a4);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_str * x = f_alone_open(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) void nemi_fdg_alone_close(void *fl_a0, fl_arr_int fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		f_alone_close(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) fl_str nemi_fdg_alone_run(void *fl_a0, fl_arr_int fl_a1, int32_t fl_a2, int64_t fl_a3, int32_t fl_a4, float fl_a5, fl_arr_f32 fl_a6, bool fl_a7, fl_arr_u32 fl_a8, fl_arr_u32 fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q2 = (int32_t)(fl_a2);
		int64_t q3 = (int64_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		float q5 = (float)(fl_a5);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		int room = tn_lib_room(4);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q8 = tn_lib_view_in(&room, (fl_a8).ptr, (fl_a8).len, sizeof(uint32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(uint32_t));
		tn_str * x = f_alone_run(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) bool nemi_fdg_kept_reads(fl_arr_long fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_kept_reads(&s0);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return ((x) != 0);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		bool none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t x = f_kept_reads(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_kept_same(fl_arr_long fl_a0, fl_arr_u8 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_kept_same(&s0, &s1);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return ((x) != 0);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		bool none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		uint8_t x = f_kept_same(q0, q1);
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
__attribute__((visibility("default"))) void nemi_fdg_kept_keep(fl_arr_long fl_a0, fl_arr_u8 fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_kept_keep(&s0, &s1);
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
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint8_t));
		f_kept_keep(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_kept_stay(fl_arr_long fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_kept_stay(&s0);
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return ((x) != 0);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		bool none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		uint8_t x = f_kept_stay(q0);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_library_merge(fl_str fl_a0, fl_str fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		tn_str * q1 = tn_lib_str((fl_a1).ptr, (fl_a1).len);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_str * x = f_library_merge(q0, q1, q2);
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
