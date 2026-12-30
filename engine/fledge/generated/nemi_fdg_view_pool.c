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
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_ShaderDesc S_gpu_draw_ShaderDesc;
typedef struct S_gpu_draw_Attribute S_gpu_draw_Attribute;
typedef struct S_gpu_draw_PipelineDesc S_gpu_draw_PipelineDesc;
typedef struct S_gpu_particles__Turn S_gpu_particles__Turn;
typedef struct S_particle_pool_Pool S_particle_pool_Pool;
typedef struct S_particle_pool_PoolWish S_particle_pool_PoolWish;
typedef struct S_particle_move_Moved S_particle_move_Moved;
typedef struct S_vec3 S_vec3;
typedef struct S_vec4 S_vec4;
typedef struct S_mat4 S_mat4;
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
struct S_vectors_Vec { float f0; float f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_vectors_Vec) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_vectors_Vec, f2) == 8, "layout");
_Static_assert(sizeof(struct S_vectors_Vec) == 12, "layout");
#endif
struct S_gpu_draw_Attribute { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Attribute) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f2) == 8, "layout");
_Static_assert(sizeof(struct S_gpu_draw_Attribute) == 12, "layout");
#endif
struct S_gpu_particles__Turn { float f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_particles__Turn) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Turn, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_particles__Turn, f1) == 4, "layout");
_Static_assert(sizeof(struct S_gpu_particles__Turn) == 8, "layout");
#endif
struct S_particle_move_Moved { S_vec4 f0; S_vec4 f1; float f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_particle_move_Moved) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_move_Moved, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_move_Moved, f1) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_move_Moved, f2) == 32, "layout");
_Static_assert(sizeof(struct S_particle_move_Moved) == 36, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
struct S_gpu_draw_TextureDesc { tn_arr * f9; tn_str * f10; int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; };
_Static_assert((sizeof(struct S_gpu_draw_TextureDesc) + 7) / 8 == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f9) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f10) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f2) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f3) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f6) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f7) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureDesc, f8) == 48, "layout");
#else
struct S_gpu_draw_TextureDesc { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; int32_t f7; int32_t f8; tn_arr * f9; tn_str * f10; };
#endif
struct S_gpu_draw_ShaderDesc { tn_str * f0; tn_str * f1; tn_str * f2; tn_str * f3; tn_str * f4; tn_str * f5; int32_t f6; int32_t f7; int32_t f10; uint8_t f8; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_ShaderDesc) + 7) / 8 == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f7) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f10) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f8) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_ShaderDesc, f9) == 61, "layout");
struct S_gpu_draw_PipelineDesc { tn_arr * f1; tn_arr * f17; tn_str * f18; int32_t f0; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; float f14; float f15; int32_t f16; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; };
_Static_assert((sizeof(struct S_gpu_draw_PipelineDesc) + 7) / 8 == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f17) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f18) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f4) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f6) == 44, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f14) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f15) == 52, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f16) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f7) == 60, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f8) == 61, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f9) == 62, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f10) == 63, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f11) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f12) == 65, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PipelineDesc, f13) == 66, "layout");
#else
struct S_gpu_draw_PipelineDesc { int32_t f0; tn_arr * f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; float f14; float f15; int32_t f16; tn_arr * f17; tn_str * f18; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; };
#endif
struct S_particle_pool_Pool { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; S_vectors_Vec f20; S_vectors_Vec f21; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_particle_pool_Pool) + 7) / 8 == 23, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_Pool, f21) == 172, "layout");
struct S_particle_pool_PoolWish { void * f5; int64_t f7; int32_t f0; int32_t f6; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
_Static_assert((sizeof(struct S_particle_pool_PoolWish) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f5) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f7) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f6) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f1) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f2) == 25, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f3) == 26, "layout");
_Static_assert(__builtin_offsetof(struct S_particle_pool_PoolWish, f4) == 27, "layout");
#else
struct S_particle_pool_PoolWish { int64_t f7; int32_t f0; void * f5; int32_t f6; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static inline int32_t f_pool_refusal(void * v0, int64_t v1, uint8_t v2, uint8_t v3);
static tn_str * f_pool_error(int32_t v0);
static inline int64_t f_pool_bytes(tn_arr * v0);
static void * f_particle_pool_of(void * v0, int32_t v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5, void * v6, int32_t v7, int64_t v8, void * v9, uint8_t v10);
static tn_str * f_particle_error(int32_t v0);
static inline int32_t f_particle_order(void * v0, tn_arr * v1, int64_t v2, uint8_t v3, void * v4, int32_t v5);
static void f_particle_order_drop(void * v0, tn_arr * v1);
static inline int64_t f_particle_order_bytes(tn_arr * v0);
static inline uint8_t f_particle_is_made(void * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_particle_pack(void * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_particle_sort(void * v0, tn_arr * v1, tn_arr * v2, float v3, float v4, float v5, float v6, float v7, float v8);
static inline uint8_t f_particle_is_look(tn_arr * v0);
static inline uint8_t f_particle_needs_names(tn_arr * v0);
static inline int32_t f_particle_draw_make(void * v0, tn_arr * v1, uint8_t v2, tn_str * v3, tn_str * v4, tn_str * v5);
static void f_particle_draw_drop(void * v0, tn_arr * v1);
static inline uint8_t f_particle_draw_show(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, int32_t v7);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_floats_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static inline int64_t f_bits_gpu(float v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_bytes(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_floats_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_buffer_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int32_t v4, tn_str * v5);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static void f_update_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_update_storage_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int64_t v4);
static inline int32_t f_create_kernel(S_gpu_Gpu * v0, void * v1, int32_t v2, tn_str * v3);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static inline uint8_t f_compute_image(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline S_mat4 f_same_model_draft(void);
static inline S_mat4 f_inverse_model_draft(S_mat4 v0);
static inline S_vectors_Vec f___vectors_n(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f___vectors_n_2(S_vectors_Vec v0, float v1);
static inline S_vectors_Vec f_vec_vectors(float v0, float v1, float v2);
static inline S_vectors_Vec f_up_vectors(float v0);
static inline float f_dot_vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f_cross_vectors(S_vectors_Vec v0, S_vectors_Vec v1);
static inline S_vectors_Vec f_unit_vectors(S_vectors_Vec v0);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static void f_update_rows(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5);
static inline uint8_t f_update_rows_checked(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5);
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8);
static S_gpu_draw_ShaderDesc * f_Shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5);
static inline int64_t f__shader_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_ShaderDesc * v2);
static inline int32_t f_create_shader(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1);
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1);
static S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3);
static inline int64_t f__pipeline_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2);
static inline int32_t f_create_pipeline(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1);
static void f_destroy_pipeline(S_gpu_Gpu * v0, int32_t v1);
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1);
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_draw_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static inline S_vec4 f__four_gpu_particles(tn_arr * v0, int32_t v1);
static void f__keep_gpu_particles(tn_arr * v0, int32_t v1, S_vec4 v2);
static inline int32_t f_step_gpu_particles(tn_arr * v0, tn_arr * v1, float v2, float v3, S_vec4 v4, S_vec4 v5, tn_arr * v6);
static inline int32_t f_drawn_gpu_particles(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5);
static inline float f__left_gpu_particles(S_vec4 v0, S_vec4 v1);
static void f__put_gpu_particles(S_vec4 v0, float v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5);
static inline int32_t f__far_first(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5);
static tn_str * f_error_text_particle_draw(int32_t v0);
static inline int32_t f_make_order(S_gpu_Gpu * v0, tn_arr * v1, int64_t v2, uint8_t v3, void * v4, int32_t v5);
static inline int32_t f__make_frames(S_gpu_Gpu * v0, tn_arr * v1, uint8_t v2);
static void f_drop_order(S_gpu_Gpu * v0, tn_arr * v1);
static inline int64_t f_order_bytes(tn_arr * v0);
static inline int32_t f__frame_particle_draw(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f__fits_particle_draw(tn_arr * v0, tn_arr * v1);
static inline uint8_t f_is_made(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f__finish_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3);
static inline int32_t f_pack_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2);
static inline uint8_t f__is_finite_particle_draw(S_vectors_Vec v0);
static inline int32_t f_sort_far_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, S_vectors_Vec v3, S_vectors_Vec v4);
static inline int32_t f__sort_pass(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, int64_t v6, int64_t v7, int64_t v8);
static inline uint8_t f__within_particle_draw(float v0, float v1, float v2);
static inline uint8_t f_is_look(tn_arr * v0);
static inline uint8_t f_needs_names(tn_arr * v0);
static inline int32_t f__pipeline_particle_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2, tn_str * v3);
static inline int32_t f_make_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4);
static inline int32_t f_make_crystals(S_gpu_Gpu * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4);
static void f__drop_crystals(S_gpu_Gpu * v0, tn_arr * v1);
static void f_drop_particle_draw(S_gpu_Gpu * v0, tn_arr * v1);
static tn_arr * f__spots_particle_draw(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline S_vec4 f__column_particle_draw(tn_arr * v0, int32_t v1);
static tn_arr * f__crystals(tn_arr * v0, tn_arr * v1, uint8_t v2);
static inline uint8_t f_show_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, int32_t v7);
static void f__copy_particle_pool(void * v0, void * v1, int64_t v2);
static void * f__word_particle_pool(tn_arr * v0, int64_t v1);
static void * f__number_particle_pool(tn_arr * v0, int64_t v1);
static void * f__long_particle_pool(tn_arr * v0, int64_t v1);
static tn_str * f_error_text_particle_pool(int32_t v0);
static inline int32_t f_rows_of_particle_pool(int64_t v0);
static inline int64_t f_bytes_particle_pool(tn_arr * v0);
static inline uint8_t f__is_finite_particle_pool(S_vec4 v0);
static inline uint8_t f__is_seed(S_vec4 v0, S_vec4 v1);
static inline uint8_t f__fail_particle_pool(S_particle_pool_Pool * v0, int32_t v1);
static inline int64_t f__born_particle_pool(S_particle_pool_Pool * v0);
static inline int32_t f_refusal_particle_pool(S_gpu_Gpu * v0, int64_t v1, uint8_t v2, uint8_t v3);
static S_particle_pool_Pool * f_pool_particle_pool(S_gpu_Gpu * v0, S_particle_pool_PoolWish * v1, void * v2, uint8_t v3);
static void f__put_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3);
static inline uint8_t f__plant_particle_pool(S_particle_pool_Pool * v0, void * v1);
static inline uint8_t f__allocate_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, S_particle_pool_PoolWish * v2);
static void f_close_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline uint8_t f_write_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3);
static void f__forget_particle_pool(S_particle_pool_Pool * v0, int32_t v1);
static inline uint8_t f_flush_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static void f__sort_particle_pool(tn_arr * v0, int32_t v1);
static void f__sink_particle_pool(tn_arr * v0, int32_t v1, int32_t v2);
static inline uint8_t f__send_names(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, tn_arr * v2, int32_t v3);
static inline uint8_t f__is_share_particle_pool(float v0);
static inline uint8_t f__finite_particle_pool(float v0);
static inline uint8_t f_step_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline uint8_t f__step_twin(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline uint8_t f_pack_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline int64_t f_emit_particle_pool(S_particle_pool_Pool * v0, S_vec4 v1, S_vec4 v2);
static inline int64_t f__refuse_particle_pool(S_particle_pool_Pool * v0);
static inline uint8_t f__release_particle_pool(S_particle_pool_Pool * v0, int32_t v1);
static inline uint8_t f_kill_particle_pool(S_particle_pool_Pool * v0, int64_t v1, int64_t v2);
static inline uint8_t f_step_slots(S_gpu_Gpu * v0, S_particle_pool_Pool * v1);
static inline int64_t f_operate_particle_pool(S_particle_pool_Pool * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static void f__take_particle_pool(S_particle_pool_Pool * v0, void * v1, int32_t v2);
static inline int64_t f__work_particle_pool(S_particle_pool_Pool * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5);
static void * f__of_gpu_list(void * v0);
static inline int64_t f__get_gpu_list(void * v0, int32_t v1);
static void f__set_gpu_list(void * v0, int32_t v1, int64_t v2);
static void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2);
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2);
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4);
static inline uint8_t f_texture_gpu_list(void * v0, int32_t v1, int32_t v2);
static inline uint8_t f_floats_gpu_list(void * v0, int32_t v1, tn_arr * v2);
static inline int64_t f__uniforms_gpu_list(void * v0, int32_t v1, int64_t v2);
static inline uint8_t f_is_live(S_vec4 v0, S_vec4 v1);
static inline S_particle_move_Moved f_moved_particle_move(S_vec4 v0, S_vec4 v1, float v2, float v3, S_vec4 v4, S_vec4 v5);
static inline float f_life_left(S_vec4 v0, S_vec4 v1);
static inline int64_t f_shader_x_bcu_float(float v0);
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0);
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_vec4 f_shader_new_vec4_float(float v0);
static inline S_vec3 f_shader_new_vec3_float_float_float(float v0, float v1, float v2);
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3);
static inline S_mat4 f_shader_new_mat4_float(float v0);
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0);
static inline S_vec4 f_shader_mul_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1);
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1);
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1);
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1);
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2);
static inline int64_t f_shader_cvt_u32_int(int32_t v0);
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0);
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1);
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1);
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec3 f_shader_add_vec3_vec3(S_vec3 v0, S_vec3 v1);
static inline int64_t f_particle_pool_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
struct c_mesh_reduce_893 { S_gpu_particles__Turn * p_67; float *o_67; };
static void w_mesh_reduce_799(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_893 *c = c_;
S_gpu_particles__Turn * p_67 = c->p_67; float *o_67 = c->o_67;
S_gpu_particles__Turn v9;
for (int64_t i_67 = lo; i_67 < hi; i_67++) {
v9 = p_67[i_67];
float t_68 = v9.f0;
o_67[i_67] = t_68;
}
}
static inline int32_t f_pool_refusal(void * v0, int64_t v1, uint8_t v2, uint8_t v3) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_refusal_particle_pool(t_1, v1, v2, v3);
return t_2;
}
static tn_str * f_pool_error(int32_t v0) {
tn_str * t_1 = f_error_text_particle_pool(v0);
return t_1;
}
static inline int64_t f_pool_bytes(tn_arr * v0) {
int64_t t_1 = f_bytes_particle_pool(v0);
return t_1;
}
static void * f_particle_pool_of(void * v0, int32_t v1, uint8_t v2, uint8_t v3, uint8_t v4, uint8_t v5, void * v6, int32_t v7, int64_t v8, void * v9, uint8_t v10) {
S_particle_pool_Pool * v11;
uint8_t v12;
void * v13;
int64_t v14;
int64_t v15;
void * v16;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_particle_pool_PoolWish * t_2 = tn_alloc(sizeof(S_particle_pool_PoolWish));
t_2->f0 = v1;
t_2->f1 = v2;
t_2->f2 = v3;
t_2->f3 = v4;
t_2->f4 = v5;
t_2->f5 = v6;
t_2->f6 = v7;
t_2->f7 = v8;
S_particle_pool_Pool * t_3 = f_pool_particle_pool(t_1, t_2, v9, v10);
v11 = t_3;
#if __SIZEOF_POINTER__ == 8
void * t_4 = tn_alloc(16);
#else
void * t_4 = tn_alloc(12);
#endif
*(void **)t_4 = (void *)f_particle_pool_of_lambda;
*(S_particle_pool_Pool * *)((char *)t_4 + 8) = v11;
return t_4;
}
static tn_str * f_particle_error(int32_t v0) {
tn_str * t_1 = f_error_text_particle_draw(v0);
return t_1;
}
static inline int32_t f_particle_order(void * v0, tn_arr * v1, int64_t v2, uint8_t v3, void * v4, int32_t v5) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_make_order(t_1, v1, v2, v3, v4, v5);
return t_2;
}
static void f_particle_order_drop(void * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v0;
f_drop_order(t_2, v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f_particle_order_bytes(tn_arr * v0) {
int64_t t_1 = f_order_bytes(v0);
return t_1;
}
static inline uint8_t f_particle_is_made(void * v0, tn_arr * v1, tn_arr * v2) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
uint8_t t_2 = f_is_made(t_1, v1, v2);
return t_2;
}
static inline int32_t f_particle_pack(void * v0, tn_arr * v1, tn_arr * v2) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
int32_t t_2 = f_pack_particle_draw(t_1, v1, v2);
return t_2;
}
static inline int32_t f_particle_sort(void * v0, tn_arr * v1, tn_arr * v2, float v3, float v4, float v5, float v6, float v7, float v8) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_vectors_Vec t_2 = f_vec_vectors(v3, v4, v5);
S_vectors_Vec t_3 = f_vec_vectors(v6, v7, v8);
int32_t t_4 = f_sort_far_particle_draw(t_1, v1, v2, t_2, t_3);
return t_4;
}
static inline uint8_t f_particle_is_look(tn_arr * v0) {
uint8_t t_1 = f_is_look(v0);
return t_1;
}
static inline uint8_t f_particle_needs_names(tn_arr * v0) {
uint8_t t_1 = f_needs_names(v0);
return t_1;
}
static inline int32_t f_particle_draw_make(void * v0, tn_arr * v1, uint8_t v2, tn_str * v3, tn_str * v4, tn_str * v5) {
S_gpu_Gpu * v6;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
v6 = t_1;
int32_t t_2;
uint8_t t_3 = v2;
switch (t_3) {
case INT64_C(1):
{
int32_t t_4 = f_make_crystals(v6, v1, v3, v4, v5);
t_2 = t_4;
break;
}
default: {
int32_t t_5 = f_make_particle_draw(v6, v1, v3, v4, v5);
t_2 = t_5;
break;
}
}
return t_2;
}
static void f_particle_draw_drop(void * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_gpu_Gpu * t_2 = tn_alloc(sizeof(S_gpu_Gpu));
t_2->f0 = v0;
f_drop_particle_draw(t_2, v1);
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_particle_draw_show(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, int32_t v7) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
uint8_t t_2 = f_show_particle_draw(t_1, v1, v2, v3, v4, v5, v6, v7);
return t_2;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4) { return x_nemi_gpu_row(v0, v1, v2, v3, v4->p); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_floats_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); char b5[64]; char *s5 = tn_cstr_at(v5, b5, 5); char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); char b7[64]; char *s7 = tn_cstr_at(v7, b7, 7); char b8[64]; char *s8 = tn_cstr_at(v8, b8, 8); return x_nemi_gpu_shader(v0, v1, v2->p, s3, s4, s5, s6, s7, s8); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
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
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5162, 92073361553);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_3->p)[2] = v2;
void * t_4 = f_nothing_gpu();
int64_t t_5 = f_make_gpu(t_2, 0, INT64_C(0), t_3, t_4, INT64_C(0), v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361553, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_bytes(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4) {
int64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v2->len;
v5 = ((int64_t)((int64_t)t_2));
void * t_3 = v0->f0;
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5162, 92073361558);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f_make_of(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361558, t_5, 4);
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
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5162, 92073361563);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_words(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361563, t_5, 4);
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
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5162, 92073361568);
((int64_t *)t_4->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_4->p)[1] = ((int64_t)((int64_t)v3));
((int64_t *)t_4->p)[2] = v5;
int64_t t_5 = f__make_floats_gpu(t_3, 0, INT64_C(0), t_4, v2, v5, v4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 92073361568, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline int32_t f_create_buffer_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int32_t v4, tn_str * v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5162, 92073361572);
((int64_t *)t_3->p)[0] = ((int64_t)((int64_t)v1));
((int64_t *)t_3->p)[1] = ((int64_t)((int64_t)v4));
((int64_t *)t_3->p)[2] = v3;
int64_t t_4 = f_make_gpu(t_2, 0, INT64_C(0), t_3, v2, v3, v5);
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 92073361572, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
tn_release(mark); tn_del_out(dr_1); return t_5;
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
static inline uint8_t f_update_storage_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int64_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_data_at(t_1, 3, ((int64_t)v1), v4, v2, v3);
return (t_2 != INT64_C(0));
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
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 18, v1, v2);
return (t_2 != INT64_C(0));
}
static void f_end_compute(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 20, INT64_C(0), INT64_C(0));
}
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(1), INT64_C(0));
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
static inline S_mat4 f_same_model_draft(void) {
S_mat4 t_1 = f_shader_new_mat4_float((1.0f));
return t_1;
}
static inline S_mat4 f_inverse_model_draft(S_mat4 v0) {
S_vec4 v1;
S_vec4 v2;
S_vec4 v3;
S_vec4 v4;
S_vec4 v5;
S_vec4 v6;
S_vec4 v7;
S_vec4 v8;
S_vec4 v9;
S_vec4 v10;
S_vec4 v11;
S_vec4 v12;
S_vec4 v13;
S_vec4 v14;
S_vec4 v15;
S_vec4 v16;
S_vec4 v17;
S_vec4 v18;
S_vec4 v19;
S_vec4 v20;
float v21;
float v22;
S_vec4 t_1 = v0.f0;
v1 = t_1;
S_vec4 t_2 = v0.f1;
v2 = t_2;
S_vec4 t_3 = v0.f2;
v3 = t_3;
S_vec4 t_4 = v0.f3;
v4 = t_4;
float t_5 = v2.f0;
float t_6 = v1.f0;
float t_7 = v1.f0;
float t_8 = v1.f0;
S_vec4 t_9 = f_shader_new_vec4_float_float_float_float(t_5, (- t_6), t_7, (- t_8));
v5 = t_9;
float t_10 = v2.f1;
float t_11 = v1.f1;
float t_12 = v1.f1;
float t_13 = v1.f1;
S_vec4 t_14 = f_shader_new_vec4_float_float_float_float(t_10, (- t_11), t_12, (- t_13));
v6 = t_14;
float t_15 = v2.f2;
float t_16 = v1.f2;
float t_17 = v1.f2;
float t_18 = v1.f2;
S_vec4 t_19 = f_shader_new_vec4_float_float_float_float(t_15, (- t_16), t_17, (- t_18));
v7 = t_19;
float t_20 = v2.f3;
float t_21 = v1.f3;
float t_22 = v1.f3;
float t_23 = v1.f3;
S_vec4 t_24 = f_shader_new_vec4_float_float_float_float(t_20, (- t_21), t_22, (- t_23));
v8 = t_24;
float t_25 = v3.f0;
float t_26 = v3.f0;
float t_27 = v2.f0;
float t_28 = v2.f0;
S_vec4 t_29 = f_shader_new_vec4_float_float_float_float(t_25, t_26, t_27, t_28);
v9 = t_29;
float t_30 = v3.f1;
float t_31 = v3.f1;
float t_32 = v2.f1;
float t_33 = v2.f1;
S_vec4 t_34 = f_shader_new_vec4_float_float_float_float(t_30, t_31, t_32, t_33);
v10 = t_34;
float t_35 = v3.f2;
float t_36 = v3.f2;
float t_37 = v2.f2;
float t_38 = v2.f2;
S_vec4 t_39 = f_shader_new_vec4_float_float_float_float(t_35, t_36, t_37, t_38);
v11 = t_39;
float t_40 = v3.f3;
float t_41 = v3.f3;
float t_42 = v2.f3;
float t_43 = v2.f3;
S_vec4 t_44 = f_shader_new_vec4_float_float_float_float(t_40, t_41, t_42, t_43);
v12 = t_44;
float t_45 = v4.f0;
float t_46 = v4.f0;
float t_47 = v4.f0;
float t_48 = v3.f0;
S_vec4 t_49 = f_shader_new_vec4_float_float_float_float(t_45, t_46, t_47, t_48);
v13 = t_49;
float t_50 = v4.f1;
float t_51 = v4.f1;
float t_52 = v4.f1;
float t_53 = v3.f1;
S_vec4 t_54 = f_shader_new_vec4_float_float_float_float(t_50, t_51, t_52, t_53);
v14 = t_54;
float t_55 = v4.f2;
float t_56 = v4.f2;
float t_57 = v4.f2;
float t_58 = v3.f2;
S_vec4 t_59 = f_shader_new_vec4_float_float_float_float(t_55, t_56, t_57, t_58);
v15 = t_59;
float t_60 = v4.f3;
float t_61 = v4.f3;
float t_62 = v4.f3;
float t_63 = v3.f3;
S_vec4 t_64 = f_shader_new_vec4_float_float_float_float(t_60, t_61, t_62, t_63);
v16 = t_64;
S_vec4 t_65 = f_shader_mul_vec4_vec4(v6, v11);
S_vec4 t_66 = f_shader_mul_vec4_vec4(t_65, v16);
S_vec4 t_67 = f_shader_mul_vec4_vec4(v6, v12);
S_vec4 t_68 = f_shader_mul_vec4_vec4(t_67, v15);
S_vec4 t_69 = f_shader_sub_vec4_vec4(t_66, t_68);
S_vec4 t_70 = f_shader_mul_vec4_vec4(v10, v7);
S_vec4 t_71 = f_shader_mul_vec4_vec4(t_70, v16);
S_vec4 t_72 = f_shader_sub_vec4_vec4(t_69, t_71);
S_vec4 t_73 = f_shader_mul_vec4_vec4(v10, v8);
S_vec4 t_74 = f_shader_mul_vec4_vec4(t_73, v15);
S_vec4 t_75 = f_shader_add_vec4_vec4(t_72, t_74);
S_vec4 t_76 = f_shader_mul_vec4_vec4(v14, v7);
S_vec4 t_77 = f_shader_mul_vec4_vec4(t_76, v12);
S_vec4 t_78 = f_shader_add_vec4_vec4(t_75, t_77);
S_vec4 t_79 = f_shader_mul_vec4_vec4(v14, v8);
S_vec4 t_80 = f_shader_mul_vec4_vec4(t_79, v11);
S_vec4 t_81 = f_shader_sub_vec4_vec4(t_78, t_80);
v17 = t_81;
S_vec4 t_82 = f_shader_neg_vec4(v5);
S_vec4 t_83 = f_shader_mul_vec4_vec4(t_82, v11);
S_vec4 t_84 = f_shader_mul_vec4_vec4(t_83, v16);
S_vec4 t_85 = f_shader_mul_vec4_vec4(v5, v12);
S_vec4 t_86 = f_shader_mul_vec4_vec4(t_85, v15);
S_vec4 t_87 = f_shader_add_vec4_vec4(t_84, t_86);
S_vec4 t_88 = f_shader_mul_vec4_vec4(v9, v7);
S_vec4 t_89 = f_shader_mul_vec4_vec4(t_88, v16);
S_vec4 t_90 = f_shader_add_vec4_vec4(t_87, t_89);
S_vec4 t_91 = f_shader_mul_vec4_vec4(v9, v8);
S_vec4 t_92 = f_shader_mul_vec4_vec4(t_91, v15);
S_vec4 t_93 = f_shader_sub_vec4_vec4(t_90, t_92);
S_vec4 t_94 = f_shader_mul_vec4_vec4(v13, v7);
S_vec4 t_95 = f_shader_mul_vec4_vec4(t_94, v12);
S_vec4 t_96 = f_shader_sub_vec4_vec4(t_93, t_95);
S_vec4 t_97 = f_shader_mul_vec4_vec4(v13, v8);
S_vec4 t_98 = f_shader_mul_vec4_vec4(t_97, v11);
S_vec4 t_99 = f_shader_add_vec4_vec4(t_96, t_98);
v18 = t_99;
S_vec4 t_100 = f_shader_mul_vec4_vec4(v5, v10);
S_vec4 t_101 = f_shader_mul_vec4_vec4(t_100, v16);
S_vec4 t_102 = f_shader_mul_vec4_vec4(v5, v12);
S_vec4 t_103 = f_shader_mul_vec4_vec4(t_102, v14);
S_vec4 t_104 = f_shader_sub_vec4_vec4(t_101, t_103);
S_vec4 t_105 = f_shader_mul_vec4_vec4(v9, v6);
S_vec4 t_106 = f_shader_mul_vec4_vec4(t_105, v16);
S_vec4 t_107 = f_shader_sub_vec4_vec4(t_104, t_106);
S_vec4 t_108 = f_shader_mul_vec4_vec4(v9, v8);
S_vec4 t_109 = f_shader_mul_vec4_vec4(t_108, v14);
S_vec4 t_110 = f_shader_add_vec4_vec4(t_107, t_109);
S_vec4 t_111 = f_shader_mul_vec4_vec4(v13, v6);
S_vec4 t_112 = f_shader_mul_vec4_vec4(t_111, v12);
S_vec4 t_113 = f_shader_add_vec4_vec4(t_110, t_112);
S_vec4 t_114 = f_shader_mul_vec4_vec4(v13, v8);
S_vec4 t_115 = f_shader_mul_vec4_vec4(t_114, v10);
S_vec4 t_116 = f_shader_sub_vec4_vec4(t_113, t_115);
v19 = t_116;
S_vec4 t_117 = f_shader_neg_vec4(v5);
S_vec4 t_118 = f_shader_mul_vec4_vec4(t_117, v10);
S_vec4 t_119 = f_shader_mul_vec4_vec4(t_118, v15);
S_vec4 t_120 = f_shader_mul_vec4_vec4(v5, v11);
S_vec4 t_121 = f_shader_mul_vec4_vec4(t_120, v14);
S_vec4 t_122 = f_shader_add_vec4_vec4(t_119, t_121);
S_vec4 t_123 = f_shader_mul_vec4_vec4(v9, v6);
S_vec4 t_124 = f_shader_mul_vec4_vec4(t_123, v15);
S_vec4 t_125 = f_shader_add_vec4_vec4(t_122, t_124);
S_vec4 t_126 = f_shader_mul_vec4_vec4(v9, v7);
S_vec4 t_127 = f_shader_mul_vec4_vec4(t_126, v14);
S_vec4 t_128 = f_shader_sub_vec4_vec4(t_125, t_127);
S_vec4 t_129 = f_shader_mul_vec4_vec4(v13, v6);
S_vec4 t_130 = f_shader_mul_vec4_vec4(t_129, v11);
S_vec4 t_131 = f_shader_sub_vec4_vec4(t_128, t_130);
S_vec4 t_132 = f_shader_mul_vec4_vec4(v13, v7);
S_vec4 t_133 = f_shader_mul_vec4_vec4(t_132, v10);
S_vec4 t_134 = f_shader_add_vec4_vec4(t_131, t_133);
v20 = t_134;
float t_135 = v1.f0;
float t_136 = v17.f0;
float t_137 = v1.f1;
float t_138 = v18.f0;
float t_139 = v1.f2;
float t_140 = v19.f0;
float t_141 = v1.f3;
float t_142 = v20.f0;
v21 = ((((t_135 * t_136) + (t_137 * t_138)) + (t_139 * t_140)) + (t_141 * t_142));
float t_143 = fabsf(v21);
if ((t_143 < (1e-12f))) {
S_mat4 t_144 = f_same_model_draft();
return t_144;
}
v22 = ((1.0f) / v21);
S_vec4 t_145 = f_shader_mul_vec4_float(v17, v22);
S_vec4 t_146 = f_shader_mul_vec4_float(v18, v22);
S_vec4 t_147 = f_shader_mul_vec4_float(v19, v22);
S_vec4 t_148 = f_shader_mul_vec4_float(v20, v22);
S_mat4 t_149 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_145, t_146, t_147, t_148);
return t_149;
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
static inline S_vectors_Vec f_cross_vectors(S_vectors_Vec v0, S_vectors_Vec v1) {
float t_1 = v0.f1;
float t_2 = v1.f2;
float t_3 = v0.f2;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f0;
float t_7 = v0.f0;
float t_8 = v1.f2;
float t_9 = v0.f0;
float t_10 = v1.f1;
float t_11 = v0.f1;
float t_12 = v1.f0;
S_vectors_Vec t_13 = f_vec_vectors(((t_1 * t_2) - (t_3 * t_4)), ((t_5 * t_6) - (t_7 * t_8)), ((t_9 * t_10) - (t_11 * t_12)));
return t_13;
}
static inline S_vectors_Vec f_unit_vectors(S_vectors_Vec v0) {
float v1;
float t_1 = f_dot_vectors(v0, v0);
float t_2 = sqrtf(t_1);
v1 = t_2;
S_vectors_Vec t_3;
uint8_t t_4 = (v1 > (1e-8f));
switch (t_4) {
case INT64_C(1):
{
S_vectors_Vec t_5 = f___vectors_n_2(v0, ((1.0f) / v1));
t_3 = t_5;
break;
}
default: {
S_vectors_Vec t_6 = f_up_vectors((1.0f));
t_3 = t_6;
break;
}
}
return t_3;
}
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5158, 95126814836);
S_gpu_draw_TextureDesc * t_2 = tn_alloc(sizeof(S_gpu_draw_TextureDesc));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = v3;
t_2->f4 = 1;
t_2->f5 = 1;
t_2->f6 = 1;
t_2->f7 = 0;
t_2->f8 = 1;
t_2->f9 = t_1;
t_2->f10 = v4;
return t_2;
}
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int32_t t_3 = v2->len;
tn_arr * t_4 = f__texture_cells(v1, ((int64_t)t_3));
int32_t t_5 = v2->len;
tn_str * t_6 = v1->f10;
int64_t t_7 = f_make_of(t_2, 64, INT64_C(0), t_4, v2, ((int64_t)t_5), t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 95126814840, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
tn_release(mark); tn_del_out(dr_1); return t_8;
}
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = f__texture_cells(v1, v3);
tn_str * t_4 = v1->f10;
int64_t t_5 = f_make_gpu(t_2, 64, INT64_C(0), t_3, v2, v3, t_4);
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 95126814845, t_5, 4);
int32_t t_6 = ((int32_t)t_5);
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1) {
tn_arr * v2;
int64_t v3;
int32_t v4;
int32_t t_1 = v0->f0;
int32_t t_2 = v0->f1;
int32_t t_3 = v0->f2;
int32_t t_4 = v0->f3;
int32_t t_5 = v0->f4;
int32_t t_6 = v0->f5;
int32_t t_7 = v0->f6;
int32_t t_8 = v0->f7;
int32_t t_9 = v0->f8;
tn_arr * t_10 = v0->f9;
int32_t t_11 = t_10->len;
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 5162, 95126814858);
((int64_t *)t_12->p)[0] = ((int64_t)t_1);
((int64_t *)t_12->p)[1] = ((int64_t)t_2);
((int64_t *)t_12->p)[2] = ((int64_t)t_3);
((int64_t *)t_12->p)[3] = ((int64_t)t_4);
((int64_t *)t_12->p)[4] = ((int64_t)t_5);
((int64_t *)t_12->p)[5] = ((int64_t)t_6);
((int64_t *)t_12->p)[6] = ((int64_t)t_7);
((int64_t *)t_12->p)[7] = ((int64_t)t_8);
((int64_t *)t_12->p)[8] = ((int64_t)t_9);
((int64_t *)t_12->p)[9] = ((int64_t)t_11);
v2 = t_12;
v3 = INT64_C(0);
tn_arr * t_13 = v0->f9;
tn_arr * t_14 = t_13;
for (int64_t it_14 = 0; it_14 < t_14->len; it_14++) {
v4 = ((int32_t *)t_14->p)[it_14];
tn_del_alive(v2, 0, 95126814861);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = ((int64_t)v4);
v3 = (v3 + ((int64_t)v4));
}


if (__builtin_expect(!(v3 <= v1), 0)) tn_assert_cmp(95126814864, tn_str_int(v3), tn_str_int(v1));
return v2;
}
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 66, ((int64_t)v1), INT64_C(0));
}
static void f_update_rows(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 6, 8, 5162, 95126814933);
((int64_t *)t_3->p)[0] = INT64_C(0);
((int64_t *)t_3->p)[1] = INT64_C(0);
((int64_t *)t_3->p)[2] = INT64_C(0);
((int64_t *)t_3->p)[3] = ((int64_t)v2);
((int64_t *)t_3->p)[4] = ((int64_t)v3);
((int64_t *)t_3->p)[5] = ((int64_t)v5);
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_gpu(t_2, 65, ((int64_t)v1), t_3, v4, (((int64_t)((int64_t)v3)) * ((int64_t)v5)), ((tn_str *)&s_4));
tn_release(mark); tn_del_out(dr_1);
}
static inline uint8_t f_update_rows_checked(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, void * v4, int32_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 12, 8, 5162, 95126814938);
((int64_t *)t_3->p)[0] = INT64_C(1);
((int64_t *)t_3->p)[1] = INT64_C(0);
((int64_t *)t_3->p)[2] = INT64_C(0);
((int64_t *)t_3->p)[3] = ((int64_t)v2);
((int64_t *)t_3->p)[4] = ((int64_t)v3);
((int64_t *)t_3->p)[5] = ((int64_t)v5);
((int64_t *)t_3->p)[6] = INT64_C(0);
((int64_t *)t_3->p)[7] = INT64_C(0);
((int64_t *)t_3->p)[8] = INT64_C(0);
((int64_t *)t_3->p)[9] = INT64_C(1);
((int64_t *)t_3->p)[10] = INT64_C(0);
((int64_t *)t_3->p)[11] = INT64_C(0);
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
int64_t t_5 = f_make_gpu(t_2, 65, ((int64_t)v1), t_3, v4, (((int64_t)((int64_t)v3)) * ((int64_t)v5)), ((tn_str *)&s_4));
uint8_t t_6 = (t_5 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline uint8_t f_copy_to_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4, int64_t v5, int64_t v6, uint8_t v7, int32_t v8) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int64_t t_3 = f_yes_gpu(v7);
tn_arr * t_4 = tn_del_arr_new(0, 6, 8, 5162, 95126814957);
((int64_t *)t_4->p)[0] = ((int64_t)v3);
((int64_t *)t_4->p)[1] = ((int64_t)v4);
((int64_t *)t_4->p)[2] = v5;
((int64_t *)t_4->p)[3] = v6;
((int64_t *)t_4->p)[4] = t_3;
((int64_t *)t_4->p)[5] = ((int64_t)v8);
int64_t t_5 = f_row_gpu(t_2, 68, ((int64_t)v1), ((int64_t)v2), t_4);
uint8_t t_6 = (t_5 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static inline S_gpu_draw_ShaderDesc * f_Shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5) {
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
S_gpu_draw_ShaderDesc * t_3 = tn_alloc(sizeof(S_gpu_draw_ShaderDesc));
t_3->f0 = v0;
t_3->f1 = v1;
t_3->f2 = v2;
t_3->f3 = ((tn_str *)&s_1);
t_3->f4 = ((tn_str *)&s_2);
t_3->f5 = v3;
t_3->f6 = v4;
t_3->f7 = v5;
t_3->f8 = 0;
t_3->f9 = 0;
t_3->f10 = 0;
return t_3;
}
static inline int64_t f__shader_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_ShaderDesc * v2) {
void * t_1 = v0->f0;
int32_t t_2 = v2->f6;
int32_t t_3 = v2->f7;
uint8_t t_4 = v2->f8;
int64_t t_5 = f_yes_gpu(t_4);
uint8_t t_6 = v2->f9;
int64_t t_7 = f_yes_gpu(t_6);
int32_t t_8 = v2->f10;
tn_arr * t_9 = tn_del_arr_new(0, 5, 8, 5162, 95126815054);
((int64_t *)t_9->p)[0] = ((int64_t)t_2);
((int64_t *)t_9->p)[1] = ((int64_t)t_3);
((int64_t *)t_9->p)[2] = t_5;
((int64_t *)t_9->p)[3] = t_7;
((int64_t *)t_9->p)[4] = ((int64_t)t_8);
tn_str * t_10 = v2->f5;
tn_str * t_11 = v2->f0;
tn_str * t_12 = v2->f1;
tn_str * t_13 = v2->f2;
tn_str * t_14 = v2->f3;
tn_str * t_15 = v2->f4;
int64_t t_16 = f_sources_gpu(t_1, v1, t_9, t_10, t_11, t_12, t_13, t_14, t_15);
return t_16;
}
static inline int32_t f_create_shader(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__shader_gpu_draw(v0, 75, v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 95126815059, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
static void f_destroy_shader(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 77, ((int64_t)v1), INT64_C(0));
}
static inline S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3) {
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 5158, 95126815137);
((int32_t *)t_1->p)[0] = 0;
S_gpu_draw_PipelineDesc * t_2 = tn_alloc(sizeof(S_gpu_draw_PipelineDesc));
t_2->f0 = v0;
t_2->f1 = v1;
t_2->f2 = v2;
t_2->f3 = 0;
t_2->f4 = 1;
t_2->f5 = 1;
t_2->f6 = 0;
t_2->f7 = 1;
t_2->f8 = 1;
t_2->f9 = 1;
t_2->f10 = 0;
t_2->f11 = 0;
t_2->f12 = 0;
t_2->f13 = 0;
t_2->f14 = (0.0f);
t_2->f15 = (0.0f);
t_2->f16 = 1;
t_2->f17 = t_1;
t_2->f18 = v3;
return t_2;
}
static inline int64_t f__pipeline_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2) {
tn_arr * v3;
int32_t v4;
S_gpu_draw_Attribute v5;
tn_arr * t_1 = v2->f1;
int32_t t_2 = t_1->len;
uint8_t t_3 = (t_2 <= 8);
if (t_3) {
tn_arr * t_4 = v2->f17;
int32_t t_5 = t_4->len;
t_3 = (t_5 <= 4);
}
if (__builtin_expect(!t_3, 0)) tn_panic(8, 95126815141, 0, 0);
int32_t t_6 = v2->f0;
int32_t t_7 = v2->f2;
int32_t t_8 = v2->f3;
int32_t t_9 = v2->f4;
int32_t t_10 = v2->f5;
int32_t t_11 = v2->f6;
uint8_t t_12 = v2->f7;
int64_t t_13 = f_yes_gpu(t_12);
uint8_t t_14 = v2->f8;
int64_t t_15 = f_yes_gpu(t_14);
uint8_t t_16 = v2->f9;
int64_t t_17 = f_yes_gpu(t_16);
uint8_t t_18 = v2->f10;
int64_t t_19 = f_yes_gpu(t_18);
uint8_t t_20 = v2->f11;
int64_t t_21 = f_yes_gpu(t_20);
uint8_t t_22 = v2->f12;
int64_t t_23 = f_yes_gpu(t_22);
uint8_t t_24 = v2->f13;
int64_t t_25 = f_yes_gpu(t_24);
float t_26 = v2->f14;
int64_t t_27 = f_bits_gpu(t_26);
float t_28 = v2->f15;
int64_t t_29 = f_bits_gpu(t_28);
int32_t t_30 = v2->f16;
tn_arr * t_31 = v2->f17;
int32_t t_32 = t_31->len;
tn_arr * t_33 = v2->f1;
int32_t t_34 = t_33->len;
tn_arr * t_35 = tn_del_arr_new(0, 18, 8, 5162, 95126815142);
((int64_t *)t_35->p)[0] = ((int64_t)t_6);
((int64_t *)t_35->p)[1] = ((int64_t)t_7);
((int64_t *)t_35->p)[2] = ((int64_t)t_8);
((int64_t *)t_35->p)[3] = ((int64_t)t_9);
((int64_t *)t_35->p)[4] = ((int64_t)t_10);
((int64_t *)t_35->p)[5] = ((int64_t)t_11);
((int64_t *)t_35->p)[6] = t_13;
((int64_t *)t_35->p)[7] = t_15;
((int64_t *)t_35->p)[8] = t_17;
((int64_t *)t_35->p)[9] = t_19;
((int64_t *)t_35->p)[10] = t_21;
((int64_t *)t_35->p)[11] = t_23;
((int64_t *)t_35->p)[12] = t_25;
((int64_t *)t_35->p)[13] = t_27;
((int64_t *)t_35->p)[14] = t_29;
((int64_t *)t_35->p)[15] = ((int64_t)t_30);
((int64_t *)t_35->p)[16] = ((int64_t)t_32);
((int64_t *)t_35->p)[17] = ((int64_t)t_34);
v3 = t_35;
tn_arr * t_36 = v2->f17;
tn_arr * t_37 = t_36;
for (int64_t it_37 = 0; it_37 < t_37->len; it_37++) {
v4 = ((int32_t *)t_37->p)[it_37];
tn_del_alive(v3, 0, 95126815143);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)v4);
}


tn_arr * t_38 = v2->f1;
tn_arr * t_39 = t_38;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) {
v5 = ((S_gpu_draw_Attribute *)t_39->p)[it_39];
int32_t t_40 = v5.f0;
tn_del_alive(v3, 0, 95126815145);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_40);
int32_t t_41 = v5.f1;
tn_del_alive(v3, 0, 95126815146);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_41);
int32_t t_42 = v5.f2;
tn_del_alive(v3, 0, 95126815147);
if (__builtin_expect(v3->len == v3->cap, 0)) tn_grow(v3, 8);
((int64_t *)v3->p)[v3->len++] = ((int64_t)t_42);
}


void * t_43 = v0->f0;
void * t_44 = f_nothing_gpu();
tn_str * t_45 = v2->f18;
int64_t t_46 = f_make_gpu(t_43, v1, INT64_C(0), v3, t_44, INT64_C(0), t_45);
return t_46;
}
static inline int32_t f_create_pipeline(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f__pipeline_gpu_draw(v0, 78, v1);
if (__builtin_expect((int32_t)t_2 != t_2, 0)) tn_panic(17, 95126815153, t_2, 4);
int32_t t_3 = ((int32_t)t_2);
tn_release(mark); tn_del_out(dr_1); return t_3;
}
static void f_destroy_pipeline(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 81, ((int64_t)v1), INT64_C(0));
}
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1) {
void * t_1 = v0->f0;
uint8_t t_2 = f_act_gpu_list(t_1, 0, ((int64_t)v1), INT64_C(0), INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 90, ((int64_t)v1), INT64_C(0));
}
}
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_set_gpu_list(t_1, 3, ((int64_t)v1), v2, INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 91, ((int64_t)v1), v2);
}
}
static void f_set_indices(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_set_gpu_list(t_1, 4, ((int64_t)v1), v2, INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 92, ((int64_t)v1), v2);
}
}
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_texture_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 93, ((int64_t)v1), ((int64_t)v2));
}
}
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_floats_gpu_list(t_1, v1, v2);
if ((!t_2)) {
void * t_3 = v0->f0;
int32_t t_4 = v2->len;
int64_t t_5 = f_float_uniforms(t_3, 95, v1, v2, (INT64_C(4) * ((int64_t)((int64_t)t_4))));
}
}
static void f_draw_indexed(S_gpu_Gpu * v0, int64_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(v2, v4);
uint8_t t_3 = f_act_gpu_list(t_1, 6, v1, t_2, v3);
if ((!t_3)) {
void * t_4 = v0->f0;
int64_t t_5 = f_pair_gpu(v1, v4);
int64_t t_6 = f_pair_gpu(v2, v3);
int64_t t_7 = f_ask_gpu(t_4, 97, t_5, t_6);
}
}
static inline uint8_t f_draw_gpu(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 100, ((int64_t)v1), v2);
return (t_2 != INT64_C(0));
}
static inline S_vec4 f__four_gpu_particles(tn_arr * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 15653142658, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142658, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 15653142658, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 15653142658, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142658, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 15653142658, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 15653142658, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142658, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 15653142658, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 15653142658, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142658, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(t_3, t_7, t_11, t_15);
return t_16;
}
static inline void f__keep_gpu_particles(tn_arr * v0, int32_t v1, S_vec4 v2) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 15653142661, 0, 0);
int64_t t_2 = (int64_t)t_1;
float t_3 = v2.f0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142661, t_2, v0->len);
((float *)v0->p)[t_2] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 15653142662, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 15653142662, 0, 0);
int64_t t_6 = (int64_t)t_5;
float t_7 = v2.f1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142662, t_6, v0->len);
((float *)v0->p)[t_6] = t_7;
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 15653142663, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 15653142663, 0, 0);
int64_t t_10 = (int64_t)t_9;
float t_11 = v2.f2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142663, t_10, v0->len);
((float *)v0->p)[t_10] = t_11;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 15653142664, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 15653142664, 0, 0);
int64_t t_14 = (int64_t)t_13;
float t_15 = v2.f3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 15653142664, t_14, v0->len);
((float *)v0->p)[t_14] = t_15;
}
static inline int32_t f_step_gpu_particles(tn_arr * v0, tn_arr * v1, float v2, float v3, S_vec4 v4, S_vec4 v5, tn_arr * v6) {
int32_t v7;
int32_t v8;
int32_t v9;
S_vec4 v10;
S_vec4 v11;
S_particle_move_Moved v12;
int32_t t_1 = v6->len;
v7 = t_1;
v8 = 0;
int32_t t_2 = v0->len;
int32_t t_3 = (t_2 / 4);
int64_t l_4 = v6->len; void *d_4 = (void *)v6->p;
if (__builtin_expect(tn_counts_in(v8, INT64_C(1), 0, t_3), 1)) {
for (v9 = 0; v9 < t_3; v9++) {
S_vec4 t_5 = f__four_gpu_particles(v0, v9);
v10 = t_5;
S_vec4 t_6 = f__four_gpu_particles(v1, v9);
v11 = t_6;
uint8_t t_7 = f_is_live(v10, v11);
if ((!t_7)) {
continue;
}
S_particle_move_Moved t_8 = f_moved_particle_move(v10, v11, v2, v3, v4, v5);
v12 = t_8;
S_vec4 t_9 = v12.f0;
f__keep_gpu_particles(v0, v9, t_9);
S_vec4 t_10 = v12.f1;
f__keep_gpu_particles(v1, v9, t_10);
float t_11 = v12.f2;
uint8_t t_12 = ((uint8_t)tn_lt_f32((0.0f), t_11));
if (t_12) {
t_12 = (v8 < v7);
}
if (t_12) {
int64_t t_13 = (int64_t)v8;
int64_t t_14 = f_shader_cvt_u32_int(v9);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 15653142679, t_14, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 15653142679, t_13, l_4);
((uint32_t *)d_4)[t_13] = t_14;
v8 = (v8 + 1);
}
}
} else {
for (v9 = 0; v9 < t_3; v9++) {
S_vec4 t_15 = f__four_gpu_particles(v0, v9);
v10 = t_15;
S_vec4 t_16 = f__four_gpu_particles(v1, v9);
v11 = t_16;
uint8_t t_17 = f_is_live(v10, v11);
if ((!t_17)) {
continue;
}
S_particle_move_Moved t_18 = f_moved_particle_move(v10, v11, v2, v3, v4, v5);
v12 = t_18;
S_vec4 t_19 = v12.f0;
f__keep_gpu_particles(v0, v9, t_19);
S_vec4 t_20 = v12.f1;
f__keep_gpu_particles(v1, v9, t_20);
float t_21 = v12.f2;
uint8_t t_22 = ((uint8_t)tn_lt_f32((0.0f), t_21));
if (t_22) {
t_22 = (v8 < v7);
}
if (t_22) {
int64_t t_23 = (int64_t)v8;
int64_t t_24 = f_shader_cvt_u32_int(v9);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 15653142679, t_24, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_4, 0)) tn_panic(1, 15653142679, t_23, l_4);
((uint32_t *)d_4)[t_23] = t_24;
v8 = (v8 + 1);
}
}

}

return v8;
}
static inline int32_t f_drawn_gpu_particles(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5) {
float v6;
int32_t v7;
int32_t v8;
float v9;
float t_1 = f_dot_vectors(v3, v3);
float t_2 = sqrtf(t_1);
v6 = t_2;
if ((v6 > (1e-6f))) {
S_vectors_Vec t_3 = f___vectors_n_2(v3, ((1.0f) / v6));
int32_t t_4 = f__far_first(v0, v1, v2, t_3, v4, v5);
return t_4;
}
v7 = 0;
int32_t t_5 = v0->len;
int32_t t_6 = (t_5 / 4);
if (__builtin_expect(tn_counts_in(v7, INT64_C(1), 0, t_6), 1)) {
for (v8 = 0; v8 < t_6; v8++) {
S_vec4 t_7 = f__four_gpu_particles(v0, v8);
S_vec4 t_8 = f__four_gpu_particles(v1, v8);
float t_9 = f__left_gpu_particles(t_7, t_8);
v9 = t_9;
if (((uint8_t)tn_lt_f32((0.0f), v9))) {
S_vec4 t_10 = f__four_gpu_particles(v0, v8);
f__put_gpu_particles(t_10, v9, v8, v7, v4, v5);
v7 = (v7 + 1);
}
}
} else {
for (v8 = 0; v8 < t_6; v8++) {
S_vec4 t_11 = f__four_gpu_particles(v0, v8);
S_vec4 t_12 = f__four_gpu_particles(v1, v8);
float t_13 = f__left_gpu_particles(t_11, t_12);
v9 = t_13;
if (((uint8_t)tn_lt_f32((0.0f), v9))) {
S_vec4 t_14 = f__four_gpu_particles(v0, v8);
f__put_gpu_particles(t_14, v9, v8, v7, v4, v5);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_15), 0)) tn_panic(217, 15653142698, 0, 0);
v7 = t_15;
}
}

}

return v7;
}
static inline float f__left_gpu_particles(S_vec4 v0, S_vec4 v1) {
float t_1;
uint8_t t_2 = f_is_live(v0, v1);
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
float t_4 = f_life_left(v0, v1);
t_1 = t_4;
break;
}
default: {
t_1 = (0.0f);
break;
}
}
return t_1;
}
static void f__put_gpu_particles(S_vec4 v0, float v1, int32_t v2, int32_t v3, tn_arr * v4, tn_arr * v5) {
int64_t t_1 = (int64_t)v3;
int64_t t_2 = f_shader_cvt_u32_int(v2);
if (__builtin_expect((uint32_t)t_2 != t_2, 0)) tn_panic(17, 15653142707, t_2, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v4->len, 0)) tn_panic(1, 15653142707, t_1, v4->len);
((uint32_t *)v4->p)[t_1] = t_2;
float t_3 = v0.f0;
float t_4 = v0.f1;
float t_5 = v0.f2;
S_vec4 t_6 = f_shader_new_vec4_float_float_float_float(t_3, t_4, t_5, v1);
f__keep_gpu_particles(v5, v3, t_6);
}
static inline int32_t f__far_first(tn_arr * v0, tn_arr * v1, S_vectors_Vec v2, S_vectors_Vec v3, tn_arr * v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
S_vec4 v8;
S_gpu_particles__Turn v9;
int32_t v10;
int32_t v11;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_arr_new(0, sizeof(S_gpu_particles__Turn), 15653142712);
v6 = t_2;
int32_t t_3 = v0->len;
int32_t t_4 = (t_3 / 4);
{
for (v7 = 0; v7 < t_4; v7++) {
S_vec4 t_5 = f__four_gpu_particles(v0, v7);
v8 = t_5;
S_vec4 t_6 = f__four_gpu_particles(v1, v7);
float t_7 = f__left_gpu_particles(v8, t_6);
if (((uint8_t)tn_lt_f32((0.0f), t_7))) {
float t_8 = v8.f0;
float t_9 = v8.f1;
float t_10 = v8.f2;
S_vectors_Vec t_11 = f_vec_vectors(t_8, t_9, t_10);
S_vectors_Vec t_12 = f___vectors_n(t_11, v2);
float t_13 = f_dot_vectors(t_12, v3);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow(v6, sizeof(S_gpu_particles__Turn));
((S_gpu_particles__Turn *)v6->p)[v6->len++] = ((S_gpu_particles__Turn){ .f0 = (- t_13), .f1 = v7 });
}
}

}

tn_arr *x_14 = v6;
int64_t n_14 = x_14->len;
S_gpu_particles__Turn *p_14 = x_14->p;
tn_arr *t_14 = tn_arr_new(n_14, 4, 15653142717);
float *o_14 = t_14->p;
struct c_mesh_reduce_893 c_mesh_reduce_893 = { p_14, o_14 };
if (tn_par(w_mesh_reduce_799, &c_mesh_reduce_893, sizeof c_mesh_reduce_893, n_14, 6, 0)) {
} else {
for (int64_t i_14 = 0; i_14 < n_14; i_14++) {
v9 = p_14[i_14];
float t_15 = v9.f0;
o_14[i_14] = t_15;
}
}
tn_sort_keys(x_14, sizeof(S_gpu_particles__Turn), t_14, 8);
int32_t t_16 = v6->len;
int32_t t_17 = t_16;
int64_t l_18 = v6->len; void *d_18 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_17, l_18), 1), 1, 1.0)) {
for (v10 = 0; v10 < t_17; v10++) {
int64_t t_19 = (int64_t)v10;
int32_t t_20 = ((S_gpu_particles__Turn *)d_18)[t_19].f1;
v11 = t_20;
S_vec4 t_21 = f__four_gpu_particles(v0, v11);
S_vec4 t_22 = f__four_gpu_particles(v0, v11);
S_vec4 t_23 = f__four_gpu_particles(v1, v11);
float t_24 = f__left_gpu_particles(t_22, t_23);
f__put_gpu_particles(t_21, t_24, v11, v10, v4, v5);
}
} else {
for (v10 = 0; v10 < t_17; v10++) {
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_18, 0)) tn_panic(1, 15653142719, t_25, l_18);
int32_t t_26 = ((S_gpu_particles__Turn *)d_18)[t_25].f1;
v11 = t_26;
S_vec4 t_27 = f__four_gpu_particles(v0, v11);
S_vec4 t_28 = f__four_gpu_particles(v0, v11);
S_vec4 t_29 = f__four_gpu_particles(v1, v11);
float t_30 = f__left_gpu_particles(t_28, t_29);
f__put_gpu_particles(t_27, t_30, v11, v10, v4, v5);
}

}

int32_t t_31 = v6->len;
int32_t t_32 = t_31;
tn_release(mark); tn_del_out(dr_1); return t_32;
}
static tn_str * f_error_text_particle_draw(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[60]; } s_3 = { 59, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,112,104,97,32,115,111,114,116,105,110,103,32,114,101,113,117,105,114,101,115,32,77,101,116,97,108,32,97,110,100,32,60,61,52,48,57,54,32,115,108,111,116,115,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[49]; } s_4 = { 48, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,112,104,97,32,115,111,114,116,32,102,114,97,109,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[57]; } s_5 = { 56, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,112,104,97,32,115,111,114,116,32,114,101,113,117,105,114,101,115,32,97,32,118,97,108,105,100,32,118,105,101,119,32,100,105,114,101,99,116,105,111,110,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[53]; } s_6 = { 52, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,112,104,97,32,115,111,114,116,32,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[58]; } s_7 = { 57, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,112,104,97,32,115,111,114,116,32,111,117,116,112,117,116,32,116,101,120,116,117,114,101,32,99,97,110,110,111,116,32,98,101,32,119,114,105,116,116,101,110,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[61]; } s_8 = { 60, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,105,110,100,105,114,101,99,116,32,99,111,109,112,97,99,116,105,111,110,32,114,101,113,117,105,114,101,115,32,77,101,116,97,108,32,97,110,100,32,82,71,66,65,51,50,70,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(13):
{
static const struct { int32_t len; char d[52]; } s_9 = { 51, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,111,109,112,97,99,116,105,111,110,32,114,101,115,111,117,114,99,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(14):
{
static const struct { int32_t len; char d[60]; } s_10 = { 59, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,111,109,112,97,99,116,105,111,110,32,99,97,108,108,101,100,32,105,110,32,97,32,114,101,110,100,101,114,47,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(15):
{
static const struct { int32_t len; char d[53]; } s_11 = { 52, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,111,109,112,97,99,116,105,111,110,32,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(16):
{
static const struct { int32_t len; char d[58]; } s_12 = { 57, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,111,109,112,97,99,116,105,111,110,32,111,117,116,112,117,116,32,116,101,120,116,117,114,101,32,99,97,110,110,111,116,32,98,101,32,119,114,105,116,116,101,110,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(21):
{
static const struct { int32_t len; char d[55]; } s_13 = { 54, { 83,112,101,99,116,114,97,70,88,32,98,105,108,108,98,111,97,114,100,115,32,110,101,101,100,32,82,71,66,65,51,50,70,32,118,101,114,116,101,120,32,116,101,120,116,117,114,101,32,102,101,116,99,104,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(22):
{
static const struct { int32_t len; char d[50]; } s_14 = { 49, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,100,114,97,119,32,98,117,102,102,101,114,115,47,112,105,112,101,108,105,110,101,32,117,110,97,118,97,105,108,97,98,108,101,58,32,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(23):
{
static const struct { int32_t len; char d[41]; } s_15 = { 40, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,112,105,112,101,108,105,110,101,32,117,110,97,118,97,105,108,97,98,108,101,58,32,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_16 = { 0, { 0 } };
t_1 = ((tn_str *)&s_16);
break;
}
}
return t_1;
}
static inline int32_t f_make_order(S_gpu_Gpu * v0, tn_arr * v1, int64_t v2, uint8_t v3, void * v4, int32_t v5) {
int32_t v6;
int64_t t_1 = f_fact_gpu(v0, 0);
uint8_t t_2 = (t_1 != INT64_C(0));
if (!t_2) {
uint8_t t_3 = f_can_gpu(v0, 0);
t_2 = (!t_3);
}
uint8_t t_4 = t_2;
if (!t_4) {
int64_t t_5 = f_frame_gpu(v0);
t_4 = (t_5 == INT64_C(0));
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f_can_with(v0, 10, 3, 0);
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
t_8 = (v2 < INT64_C(1));
}
uint8_t t_9 = t_8;
if (!t_9) {
int64_t t_10;
uint8_t t_11 = v3;
switch (t_11) {
case INT64_C(1):
{
t_10 = INT64_C(4096);
break;
}
default: {
t_10 = INT64_C(65536);
break;
}
}
t_9 = (v2 > t_10);
}
if (t_9) {
int32_t t_12;
uint8_t t_13 = v3;
switch (t_13) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 11;
break;
}
}
return t_12;
}
int64_t t_14 = (int64_t)0;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226186, t_14, v1->len);
((int64_t *)v1->p)[t_14] = v2;
if (v3) {
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226188, t_15, v1->len);
((int64_t *)v1->p)[t_15] = INT64_C(1);
int64_t l_16 = v1->len; void *d_16 = (void *)v1->p;
for (;;) {
int64_t t_17 = (int64_t)1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_16, 0)) tn_panic(1, 16475226189, t_17, l_16);
int64_t t_18 = ((int64_t *)d_16)[t_17];
if (!(t_18 < v2)) break;
int64_t t_19 = (int64_t)1;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_16, 0)) tn_panic(1, 16475226189, t_19, l_16);
int64_t t_20 = ((int64_t *)d_16)[t_19];
((int64_t *)d_16)[t_19] = (t_20 * INT64_C(2));
}


}
int64_t t_21 = (int64_t)3;
int64_t t_22 = f_yes_gpu((v5 == 0));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226191, t_21, v1->len);
((int64_t *)v1->p)[t_21] = t_22;
int64_t t_23 = (int64_t)2;
int64_t t_24;
uint8_t t_25 = (v5 != 0);
switch (t_25) {
case INT64_C(1):
{
t_24 = ((int64_t)v5);
break;
}
default: {
tn_str * t_26;
uint8_t t_27 = v3;
switch (t_27) {
case INT64_C(1):
{
static const struct { int32_t len; char d[38]; } s_28 = { 37, { 83,112,101,99,116,114,97,70,88,32,98,105,116,111,110,105,99,32,97,108,112,104,97,32,100,101,112,116,104,32,115,111,114,116,105,110,103,0 } };
t_26 = ((tn_str *)&s_28);
break;
}
default: {
static const struct { int32_t len; char d[32]; } s_29 = { 31, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,108,105,118,101,45,115,108,111,116,32,99,111,109,112,97,99,116,0 } };
t_26 = ((tn_str *)&s_29);
break;
}
}
int32_t t_30 = f_create_kernel(v0, v4, 0, t_26);
t_24 = ((int64_t)t_30);
break;
}
}
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226192, t_23, v1->len);
((int64_t *)v1->p)[t_23] = t_24;
int32_t t_31;
int64_t t_32 = (int64_t)2;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226193, t_32, v1->len);
int64_t t_33 = ((int64_t *)v1->p)[t_32];
uint8_t t_34 = (t_33 == INT64_C(0));
switch (t_34) {
case INT64_C(1):
{
t_31 = 2;
break;
}
default: {
int32_t t_35 = f__make_frames(v0, v1, v3);
t_31 = t_35;
break;
}
}
v6 = t_31;
if ((v6 != 0)) {
f_drop_order(v0, v1);
}
return v6;
}
static inline int32_t f__make_frames(S_gpu_Gpu * v0, tn_arr * v1, uint8_t v2) {
S_gpu_draw_TextureDesc * v3;
int32_t v4;
int32_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226199, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
int32_t t_4 = f_rows_of_particle_pool(t_3);
tn_str * t_5;
uint8_t t_6 = v2;
switch (t_6) {
case INT64_C(1):
{
static const struct { int32_t len; char d[35]; } s_7 = { 34, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,111,114,116,101,100,32,97,108,112,104,97,32,105,110,100,105,99,101,115,0 } };
t_5 = ((tn_str *)&s_7);
break;
}
default: {
static const struct { int32_t len; char d[34]; } s_8 = { 33, { 83,112,101,99,116,114,97,70,88,32,112,97,99,107,101,100,32,112,97,114,116,105,99,108,101,32,105,110,100,105,99,101,115,0 } };
t_5 = ((tn_str *)&s_8);
break;
}
}
S_gpu_draw_TextureDesc * t_9 = f_texture_desc(256, t_4, 3, 32, t_5);
v3 = t_9;
int64_t l_10 = v1->len; void *d_10 = (void *)v1->p;
char *m_11 = tn_mark();
int64_t dr_12 = tn_del_in();
{
for (v4 = 0; v4 < 3; v4++) { tn_release(m_11); tn_del_round(dr_12);
v5 = (4 + (v4 * 5));
if (v2) {
int64_t t_13 = ((int64_t)v5 + (int64_t)1);
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226204, t_14, l_10);
int64_t t_15 = ((int64_t *)d_10)[t_14];
static const struct { int32_t len; char d[39]; } s_16 = { 38, { 83,112,101,99,116,114,97,70,88,32,112,101,114,45,102,114,97,109,101,32,97,108,112,104,97,32,115,111,114,116,32,114,101,99,111,114,100,115,0 } };
int32_t t_17 = f_create_buffer(v0, 2, (t_15 * INT64_C(8)), 0, ((tn_str *)&s_16));
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226204, t_13, l_10);
((int64_t *)d_10)[t_13] = ((int64_t)t_17);
int64_t t_18 = ((int64_t)v5 + (int64_t)0);
tn_arr * t_19 = tn_del_arr_new(0, 0, 1, 5153, 16475226205);
int32_t t_20 = f_create_texture(v0, v3, t_19);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226205, t_18, l_10);
((int64_t *)d_10)[t_18] = ((int64_t)t_20);
} else {
int64_t t_21 = ((int64_t)v5 + (int64_t)0);
tn_arr * t_22 = tn_del_arr_new(0, 0, 1, 5153, 16475226207);
int32_t t_23 = f_create_texture(v0, v3, t_22);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226207, t_21, l_10);
((int64_t *)d_10)[t_21] = ((int64_t)t_23);
int64_t t_24 = ((int64_t)v5 + (int64_t)1);
tn_arr * t_25 = tn_arr_new(1, 4, 16475226208);
((uint32_t *)t_25->p)[0] = INT64_C(0);
static const struct { int32_t len; char d[30]; } s_26 = { 29, { 83,112,101,99,116,114,97,70,88,32,108,105,118,101,32,112,97,114,116,105,99,108,101,32,99,111,117,110,116,0 } };
int32_t t_27 = f_create_words(v0, 2, t_25, 1, ((tn_str *)&s_26));
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226208, t_24, l_10);
((int64_t *)d_10)[t_24] = ((int64_t)t_27);
int64_t t_28 = ((int64_t)v5 + (int64_t)2);
tn_arr * t_29 = tn_arr_new(5, 4, 16475226209);
((uint32_t *)t_29->p)[0] = INT64_C(6);
((uint32_t *)t_29->p)[1] = INT64_C(0);
((uint32_t *)t_29->p)[2] = INT64_C(0);
((uint32_t *)t_29->p)[3] = INT64_C(0);
((uint32_t *)t_29->p)[4] = INT64_C(0);
static const struct { int32_t len; char d[33]; } s_30 = { 32, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,105,110,100,105,114,101,99,116,32,97,114,103,117,109,101,110,116,115,0 } };
int32_t t_31 = f_create_words(v0, 2, t_29, 0, ((tn_str *)&s_30));
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226209, t_28, l_10);
((int64_t *)d_10)[t_28] = ((int64_t)t_31);
int64_t t_32 = ((int64_t)v5 + (int64_t)2);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226210, t_32, l_10);
int64_t t_33 = ((int64_t *)d_10)[t_32];
if ((t_33 == INT64_C(0))) {
int32_t t_34 = 13;
tn_release(mark); tn_del_out(dr_1); return t_34;
}
}
int64_t t_35 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226212, t_35, l_10);
int64_t t_36 = ((int64_t *)d_10)[t_35];
uint8_t t_37 = (t_36 == INT64_C(0));
if (!t_37) {
int64_t t_38 = ((int64_t)v5 + (int64_t)0);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226212, t_38, l_10);
int64_t t_39 = ((int64_t *)d_10)[t_38];
t_37 = (t_39 == INT64_C(0));
}
if (t_37) {
int32_t t_40;
uint8_t t_41 = v2;
switch (t_41) {
case INT64_C(1):
{
t_40 = 3;
break;
}
default: {
t_40 = 13;
break;
}
}
int32_t t_42 = t_40;
tn_release(mark); tn_del_out(dr_1); return t_42;
}
}
tn_release(m_11); tn_del_round(dr_12);
}
 tn_del_out(dr_12);
int32_t t_43 = 0;
tn_release(mark); tn_del_out(dr_1); return t_43;
}
static void f_drop_order(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
{
for (v2 = 0; v2 < 3; v2++) {
v3 = (4 + (v2 * 5));
int64_t t_2 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226220, t_2, l_1);
int64_t t_3 = ((int64_t *)d_1)[t_2];
if ((t_3 != INT64_C(0))) {
int64_t t_4 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226220, t_4, l_1);
int64_t t_5 = ((int64_t *)d_1)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16475226220, t_5, 4);
f_destroy_texture(v0, ((int32_t)t_5));
}
int64_t t_6 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226221, t_6, l_1);
int64_t t_7 = ((int64_t *)d_1)[t_6];
if ((t_7 != INT64_C(0))) {
int64_t t_8 = ((int64_t)v3 + (int64_t)1);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226221, t_8, l_1);
int64_t t_9 = ((int64_t *)d_1)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16475226221, t_9, 4);
f_destroy_buffer(v0, ((int32_t)t_9));
}
int64_t t_10 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226222, t_10, l_1);
int64_t t_11 = ((int64_t *)d_1)[t_10];
if ((t_11 != INT64_C(0))) {
int64_t t_12 = ((int64_t)v3 + (int64_t)2);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226222, t_12, l_1);
int64_t t_13 = ((int64_t *)d_1)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16475226222, t_13, 4);
f_destroy_buffer(v0, ((int32_t)t_13));
}
}

}

int64_t t_14 = (int64_t)3;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226224, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
uint8_t t_16 = (t_15 != INT64_C(0));
if (t_16) {
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226224, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
t_16 = (t_18 != INT64_C(0));
}
if (t_16) {
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226224, t_19, v1->len);
int64_t t_20 = ((int64_t *)v1->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16475226224, t_20, 4);
f_destroy_compute(v0, ((int32_t)t_20));
}
int64_t l_21 = v1->len; void *d_21 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 19, l_21), 1), 1, 1.0)) {
for (v4 = 0; v4 < 19; v4++) {
int64_t t_22 = (int64_t)v4;
((int64_t *)d_21)[t_22] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 19; v4++) {
int64_t t_23 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_21, 0)) tn_panic(1, 16475226225, t_23, l_21);
((int64_t *)d_21)[t_23] = INT64_C(0);
}

}

}
static inline int64_t f_order_bytes(tn_arr * v0) {
int64_t v1;
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226229, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if ((t_2 == INT64_C(0))) {
return INT64_C(0);
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226230, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int32_t t_5 = f_rows_of_particle_pool(t_4);
v1 = ((((int64_t)INT64_C(256)) * ((int64_t)t_5)) * INT64_C(16));
int64_t t_6;
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226231, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
uint8_t t_9 = (t_8 != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226231, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
t_6 = (t_11 * INT64_C(8));
break;
}
default: {
t_6 = (INT64_C(4) + INT64_C(20));
break;
}
}
return (INT64_C(3) * (v1 + t_6));
}
static inline int32_t f__frame_particle_draw(S_gpu_Gpu * v0, tn_arr * v1) {
int64_t v2;
int64_t t_1 = f_frame_gpu(v0);
v2 = t_1;
int32_t t_2;
uint8_t t_3 = (v2 == INT64_C(0));
switch (t_3) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
int64_t t_4 = INT64_C(3);
t_2 = (4 + (((int32_t)(v2 % t_4)) * 5));
break;
}
}
return t_2;
}
static inline uint8_t f__fits_particle_draw(tn_arr * v0, tn_arr * v1) {
int64_t t_1 = (int64_t)2;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226240, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
uint8_t t_3 = (t_2 != INT64_C(0));
if (t_3) {
int64_t t_4 = (int64_t)31;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226240, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
t_3 = (t_5 != INT64_C(0));
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226240, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226240, t_9, v0->len);
int64_t t_10 = ((int64_t *)v0->p)[t_9];
t_6 = (t_8 == t_10);
}
return t_6;
}
static inline uint8_t f_is_made(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
uint8_t t_1 = f__fits_particle_draw(v1, v2);
if ((!t_1)) {
return 0;
}
int32_t t_2 = f__frame_particle_draw(v0, v1);
v3 = t_2;
uint8_t t_3 = (v3 != 0);
if (t_3) {
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_4), 0)) tn_panic(217, 16475226246, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226246, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
int64_t t_7 = f_frame_gpu(v0);
t_3 = (t_6 == t_7);
}
uint8_t t_8 = t_3;
if (t_8) {
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_9), 0)) tn_panic(217, 16475226246, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226246, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)2;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226246, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
t_8 = (t_11 == t_13);
}
return t_8;
}
static inline int32_t f__finish_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3) {
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_1), 0)) tn_panic(217, 16475226250, 0, 0);
int64_t t_2 = (int64_t)t_1;
int64_t t_3 = f_frame_gpu(v0);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226250, t_2, v1->len);
((int64_t *)v1->p)[t_2] = t_3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_4), 0)) tn_panic(217, 16475226251, 0, 0);
int64_t t_5 = (int64_t)t_4;
int64_t t_6 = (int64_t)2;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226251, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226251, t_5, v1->len);
((int64_t *)v1->p)[t_5] = t_7;
return 0;
}
static inline int32_t f_pack_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2) {
int32_t v3;
tn_arr * v4;
int32_t v5;
uint8_t v6;
uint8_t t_1 = f__fits_particle_draw(v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = f_frame_gpu(v0);
t_2 = (t_3 == INT64_C(0));
}
if (t_2) {
return (-1);
}
int32_t t_4 = f__frame_particle_draw(v0, v1);
v3 = t_4;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 3, &t_5), 0)) tn_panic(217, 16475226259, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226259, t_6, v1->len);
((int64_t *)v1->p)[t_6] = INT64_C(0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v3, 4, &t_7), 0)) tn_panic(217, 16475226260, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226260, t_8, v1->len);
((int64_t *)v1->p)[t_8] = INT64_C(0);
uint8_t t_9 = f_can_update_shared(v0);
if ((!t_9)) {
return 14;
}
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_10), 0)) tn_panic(217, 16475226262, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226262, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16475226262, t_12, 4);
tn_arr * t_13 = tn_arr_new(1, 4, 16475226262);
((uint32_t *)t_13->p)[0] = INT64_C(0);
f_update_words(v0, ((int32_t)t_12), t_13, INT64_C(1), INT64_C(0));
tn_arr * t_14 = tn_arr_fill(4, &(uint32_t){ INT64_C(0) }, 4, 16475226263);
v4 = t_14;
int64_t t_15 = (int64_t)0;
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226264, t_16, v1->len);
int64_t t_17 = ((int64_t *)v1->p)[t_16];
if (__builtin_expect((uint32_t)t_17 != t_17, 0)) tn_panic(17, 16475226264, t_17, 5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226264, t_15, v4->len);
((uint32_t *)v4->p)[t_15] = t_17;
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226265, t_18, v4->len);
((uint32_t *)v4->p)[t_18] = INT64_C(256);
int64_t l_19 = v4->len; void *d_19 = (void *)v4->p;
int64_t l_20 = v1->len; void *d_20 = (void *)v1->p;
int64_t l_21 = v2->len; void *d_21 = (void *)v2->p;
{
for (v5 = 0; v5 < 2; v5++) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226267, t_22, l_19);
((uint32_t *)d_19)[t_22] = ((int64_t)v5);
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_20, 0)) tn_panic(1, 16475226268, t_23, l_20);
int64_t t_24 = ((int64_t *)d_20)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16475226268, t_24, 4);
uint8_t t_25 = f_begin_compute(v0, ((int32_t)t_24));
if ((!t_25)) {
return 15;
}
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_26), 0)) tn_panic(217, 16475226269, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_20, 0)) tn_panic(1, 16475226269, t_27, l_20);
int64_t t_28 = ((int64_t *)d_20)[t_27];
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 16475226269, t_28, 4);
f_compute_buffer(v0, 0, ((int32_t)t_28));
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_29), 0)) tn_panic(217, 16475226270, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_20, 0)) tn_panic(1, 16475226270, t_30, l_20);
int64_t t_31 = ((int64_t *)d_20)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 16475226270, t_31, 4);
f_compute_buffer(v0, 1, ((int32_t)t_31));
int64_t t_32 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_20, 0)) tn_panic(1, 16475226271, t_32, l_20);
int64_t t_33 = ((int64_t *)d_20)[t_32];
if (__builtin_expect((int32_t)t_33 != t_33, 0)) tn_panic(17, 16475226271, t_33, 4);
uint8_t t_34 = f_compute_image(v0, 0, ((int32_t)t_33));
v6 = t_34;
int64_t t_35 = (int64_t)2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_21, 0)) tn_panic(1, 16475226272, t_35, l_21);
int64_t t_36 = ((int64_t *)d_21)[t_35];
if (__builtin_expect((int32_t)t_36 != t_36, 0)) tn_panic(17, 16475226272, t_36, 4);
f_compute_texture(v0, 1, ((int32_t)t_36));
f_compute_words(v0, v4);
if (v6) {
int64_t t_37;
uint8_t t_38 = (v5 == 0);
switch (t_38) {
case INT64_C(1):
{
int64_t t_39 = (int64_t)0;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_20, 0)) tn_panic(1, 16475226274, t_39, l_20);
int64_t t_40 = ((int64_t *)d_20)[t_39];
t_37 = t_40;
break;
}
default: {
t_37 = INT64_C(1);
break;
}
}
uint8_t t_41 = f_dispatch_gpu(v0, t_37, INT64_C(1));
}
f_end_compute(v0);
if ((!v6)) {
return 16;
}
}

}

int32_t t_42 = f__finish_particle_draw(v0, v1, v2, v3);
return t_42;
}
static inline uint8_t f__is_finite_particle_draw(S_vectors_Vec v0) {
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
static inline int32_t f_sort_far_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, S_vectors_Vec v3, S_vectors_Vec v4) {
int32_t v5;
float v6;
S_vectors_Vec v7;
tn_arr * v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int64_t v12;
int64_t v13;
uint8_t t_1 = f__fits_particle_draw(v1, v2);
uint8_t t_2 = (!t_1);
if (!t_2) {
int64_t t_3 = f_frame_gpu(v0);
t_2 = (t_3 == INT64_C(0));
}
uint8_t t_4 = t_2;
if (!t_4) {
uint8_t t_5 = f_can_update_shared(v0);
t_4 = (!t_5);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = f__is_finite_particle_draw(v3);
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
uint8_t t_9 = f__is_finite_particle_draw(v4);
t_8 = (!t_9);
}
if (t_8) {
return (-1);
}
int32_t t_10 = f__frame_particle_draw(v0, v1);
v5 = t_10;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_11), 0)) tn_panic(217, 16475226287, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226287, t_12, v1->len);
((int64_t *)v1->p)[t_12] = INT64_C(0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 4, &t_13), 0)) tn_panic(217, 16475226288, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226288, t_14, v1->len);
((int64_t *)v1->p)[t_14] = INT64_C(0);
float t_15 = f_dot_vectors(v4, v4);
float t_16 = sqrtf(t_15);
v6 = t_16;
uint8_t t_17 = (!(v6 > (1e-6f)));
if (!t_17) {
t_17 = ((v6 - v6) != (0.0f));
}
if (t_17) {
return 4;
}
S_vectors_Vec t_18 = f___vectors_n_2(v4, ((1.0f) / v6));
v7 = t_18;
tn_arr * t_19 = tn_arr_fill(16, &(uint32_t){ INT64_C(0) }, 4, 16475226292);
v8 = t_19;
float t_20 = v3.f0;
float t_21 = v3.f1;
float t_22 = v3.f2;
float t_23 = v7.f0;
float t_24 = v7.f1;
float t_25 = v7.f2;
tn_arr * t_26 = tn_del_arr_new(0, 8, 4, 5161, 16475226293);
((float *)t_26->p)[0] = t_20;
((float *)t_26->p)[1] = t_21;
((float *)t_26->p)[2] = t_22;
((float *)t_26->p)[3] = (0.0f);
((float *)t_26->p)[4] = t_23;
((float *)t_26->p)[5] = t_24;
((float *)t_26->p)[6] = t_25;
((float *)t_26->p)[7] = (0.0f);
v9 = t_26;
int64_t l_27 = v8->len; void *d_27 = (void *)v8->p;
int64_t l_28 = v9->len; void *d_28 = (void *)v9->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 8, l_27) && tn_fits(INT64_C(0), 0, 8, l_28), 1), 1, 1.0)) {
for (v10 = 0; v10 < 8; v10++) {
int64_t t_29 = (int64_t)v10;
float t_30 = ((float *)d_28)[(int64_t)v10];
int64_t t_31 = f_shader_x_bcu_float(t_30);
if (__builtin_expect((uint32_t)t_31 != t_31, 0)) tn_panic(17, 16475226294, t_31, 5);
((uint32_t *)d_27)[t_29] = t_31;
}
} else {
for (v10 = 0; v10 < 8; v10++) {
int64_t t_32 = (int64_t)v10;
int64_t t_33 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_28, 0)) tn_panic(1, 16475226294, t_33, l_28);
float t_34 = ((float *)d_28)[t_33];
int64_t t_35 = f_shader_x_bcu_float(t_34);
if (__builtin_expect((uint32_t)t_35 != t_35, 0)) tn_panic(17, 16475226294, t_35, 5);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_27, 0)) tn_panic(1, 16475226294, t_32, l_27);
((uint32_t *)d_27)[t_32] = t_35;
}

}

int64_t t_36 = (int64_t)8;
int64_t t_37 = (int64_t)0;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226295, t_37, v1->len);
int64_t t_38 = ((int64_t *)v1->p)[t_37];
if (__builtin_expect((uint32_t)t_38 != t_38, 0)) tn_panic(17, 16475226295, t_38, 5);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v8->len, 0)) tn_panic(1, 16475226295, t_36, v8->len);
((uint32_t *)v8->p)[t_36] = t_38;
int64_t t_39 = (int64_t)9;
int64_t t_40 = (int64_t)1;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226296, t_40, v1->len);
int64_t t_41 = ((int64_t *)v1->p)[t_40];
if (__builtin_expect((uint32_t)t_41 != t_41, 0)) tn_panic(17, 16475226296, t_41, 5);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v8->len, 0)) tn_panic(1, 16475226296, t_39, v8->len);
((uint32_t *)v8->p)[t_39] = t_41;
int64_t t_42 = (int64_t)10;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v8->len, 0)) tn_panic(1, 16475226297, t_42, v8->len);
((uint32_t *)v8->p)[t_42] = INT64_C(256);
int64_t t_43 = (int64_t)1;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226298, t_43, v1->len);
int64_t t_44 = ((int64_t *)v1->p)[t_43];
int32_t t_45 = f__sort_pass(v0, v1, v2, v5, v8, 0, INT64_C(0), INT64_C(0), t_44);
v11 = t_45;
v12 = INT64_C(2);
int64_t l_46 = v1->len; void *d_46 = (void *)v1->p;
for (;;) {
uint8_t t_47 = (v11 == 0);
if (t_47) {
int64_t t_48 = (int64_t)1;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_46, 0)) tn_panic(1, 16475226300, t_48, l_46);
int64_t t_49 = ((int64_t *)d_46)[t_48];
t_47 = (v12 <= t_49);
}
if (!t_47) break;
int64_t t_50 = INT64_C(2);
v13 = (v12 / t_50);
for (;;) {
uint8_t t_51 = (v11 == 0);
if (t_51) {
t_51 = (v13 > INT64_C(0));
}
if (!t_51) break;
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_46, 0)) tn_panic(1, 16475226303, t_52, l_46);
int64_t t_53 = ((int64_t *)d_46)[t_52];
int64_t t_54 = INT64_C(2);
int32_t t_55 = f__sort_pass(v0, v1, v2, v5, v8, 1, v12, v13, (t_53 / t_54));
v11 = t_55;
int64_t t_56 = INT64_C(2);
v13 = (v13 / t_56);
}


v12 = (v12 * INT64_C(2));
}


if ((v11 == 0)) {
int64_t t_57 = (int64_t)0;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226308, t_57, v1->len);
int64_t t_58 = ((int64_t *)v1->p)[t_57];
int32_t t_59 = f__sort_pass(v0, v1, v2, v5, v8, 2, INT64_C(0), INT64_C(0), t_58);
v11 = t_59;
}
int32_t t_60;
uint8_t t_61 = (v11 != 0);
switch (t_61) {
case INT64_C(1):
{
t_60 = v11;
break;
}
default: {
int32_t t_62 = f__finish_particle_draw(v0, v1, v2, v5);
t_60 = t_62;
break;
}
}
return t_60;
}
static inline int32_t f__sort_pass(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, int32_t v3, tn_arr * v4, int32_t v5, int64_t v6, int64_t v7, int64_t v8) {
uint8_t v9;
int64_t t_1 = (int64_t)11;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16475226313, v6, 5);
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226313, t_1, v4->len);
((uint32_t *)v4->p)[t_1] = v6;
int64_t t_2 = (int64_t)12;
if (__builtin_expect((uint32_t)v7 != v7, 0)) tn_panic(17, 16475226314, v7, 5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226314, t_2, v4->len);
((uint32_t *)v4->p)[t_2] = v7;
int64_t t_3 = (int64_t)13;
int64_t t_4 = ((int64_t)v5);
if (__builtin_expect((uint32_t)t_4 != t_4, 0)) tn_panic(17, 16475226315, t_4, 5);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226315, t_3, v4->len);
((uint32_t *)v4->p)[t_3] = t_4;
int64_t t_5 = (int64_t)2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226316, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16475226316, t_6, 4);
uint8_t t_7 = f_begin_compute(v0, ((int32_t)t_6));
if ((!t_7)) {
return 5;
}
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_8), 0)) tn_panic(217, 16475226317, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226317, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 16475226317, t_10, 4);
f_compute_buffer(v0, 0, ((int32_t)t_10));
int64_t t_11 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226318, t_11, v1->len);
int64_t t_12 = ((int64_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16475226318, t_12, 4);
uint8_t t_13 = f_compute_image(v0, 0, ((int32_t)t_12));
v9 = t_13;
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226319, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16475226319, t_15, 4);
f_compute_texture(v0, 1, ((int32_t)t_15));
f_compute_words(v0, v4);
if (v9) {
uint8_t t_16 = f_dispatch_gpu(v0, v8, INT64_C(1));
}
f_end_compute(v0);
int32_t t_17;
uint8_t t_18 = v9;
switch (t_18) {
case INT64_C(1):
{
t_17 = 0;
break;
}
default: {
t_17 = 6;
break;
}
}
return t_17;
}
static inline uint8_t f__within_particle_draw(float v0, float v1, float v2) {
uint8_t t_1 = (v0 >= v1);
if (t_1) {
t_1 = (v0 <= v2);
}
return t_1;
}
static inline uint8_t f_is_look(tn_arr * v0) {
int32_t v1;
S_vectors_Vec v2;
int64_t l_1 = v0->len; void *d_1 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 14, l_1), 1), 1, 1.0)) {
for (v1 = 0; v1 < 14; v1++) {
float t_2 = ((float *)d_1)[(int64_t)v1];
float t_3 = ((float *)d_1)[(int64_t)v1];
if (((t_2 - t_3) != (0.0f))) {
return 0;
}
}
} else {
for (v1 = 0; v1 < 14; v1++) {
int64_t t_4 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226350, t_4, l_1);
float t_5 = ((float *)d_1)[t_4];
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_1, 0)) tn_panic(1, 16475226350, t_6, l_1);
float t_7 = ((float *)d_1)[t_6];
if (((t_5 - t_7) != (0.0f))) {
return 0;
}
}

}

int64_t t_8 = (int64_t)7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226352, t_8, v0->len);
float t_9 = ((float *)v0->p)[t_8];
int64_t t_10 = ((int64_t)7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226352, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int64_t t_12 = ((int64_t)7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226352, t_12, v0->len);
float t_13 = ((float *)v0->p)[t_12];
S_vectors_Vec t_14 = f_vec_vectors(t_9, t_11, t_13);
v2 = t_14;
int64_t t_15 = (int64_t)3;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226353, t_15, v0->len);
float t_16 = ((float *)v0->p)[t_15];
uint8_t t_17 = ((uint8_t)tn_lt_f32((0.0f), t_16));
if (t_17) {
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226353, t_18, v0->len);
float t_19 = ((float *)v0->p)[t_18];
t_17 = (t_19 <= (1000.0f));
}
uint8_t t_20 = t_17;
if (t_20) {
int64_t t_21 = (int64_t)5;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226353, t_21, v0->len);
float t_22 = ((float *)v0->p)[t_21];
uint8_t t_23 = (t_22 == (0.0f));
if (!t_23) {
int64_t t_24 = (int64_t)5;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226353, t_24, v0->len);
float t_25 = ((float *)v0->p)[t_24];
t_23 = (t_25 == (8.0f));
}
uint8_t t_26 = t_23;
if (!t_26) {
int64_t t_27 = (int64_t)5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226353, t_27, v0->len);
float t_28 = ((float *)v0->p)[t_27];
t_26 = (t_28 == (9.0f));
}
t_20 = t_26;
}
uint8_t t_29 = t_20;
if (t_29) {
int64_t t_30 = (int64_t)6;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226353, t_30, v0->len);
float t_31 = ((float *)v0->p)[t_30];
uint8_t t_32 = f__within_particle_draw(t_31, (0.01f), (1.0f));
t_29 = t_32;
}
uint8_t t_33 = t_29;
if (t_33) {
int64_t t_34 = (int64_t)10;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226354, t_34, v0->len);
float t_35 = ((float *)v0->p)[t_34];
uint8_t t_36 = f__within_particle_draw(t_35, (0.0f), (1.0f));
t_33 = t_36;
}
uint8_t t_37 = t_33;
if (t_37) {
int64_t t_38 = (int64_t)11;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226354, t_38, v0->len);
float t_39 = ((float *)v0->p)[t_38];
uint8_t t_40 = f__within_particle_draw(t_39, (0.0f), (8.0f));
t_37 = t_40;
}
uint8_t t_41 = t_37;
if (t_41) {
int64_t t_42 = (int64_t)13;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226354, t_42, v0->len);
float t_43 = ((float *)v0->p)[t_42];
t_41 = (t_43 <= (16777215.0f));
}
uint8_t t_44 = t_41;
if (t_44) {
float t_45 = f_dot_vectors(v2, v2);
uint8_t t_46 = f__within_particle_draw(t_45, (1e-8f), (100000000.0f));
t_44 = t_46;
}
return t_44;
}
static inline uint8_t f_needs_names(tn_arr * v0) {
int64_t t_1 = (int64_t)5;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226358, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
uint8_t t_3 = (t_2 != (0.0f));
if (t_3) {
int64_t t_4 = (int64_t)10;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226358, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
uint8_t t_6 = ((uint8_t)tn_lt_f32((0.0f), t_5));
if (!t_6) {
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226358, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
t_6 = ((uint8_t)tn_lt_f32((0.0f), t_8));
}
t_3 = t_6;
}
return t_3;
}
static inline int32_t f__pipeline_particle_draw(S_gpu_Gpu * v0, int32_t v1, int32_t v2, tn_str * v3) {
S_gpu_draw_PipelineDesc * v4;
tn_arr * t_1 = tn_arr_new(1, sizeof(S_gpu_draw_Attribute), 16475226374);
((S_gpu_draw_Attribute *)t_1->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 0, .f2 = 0 });
S_gpu_draw_PipelineDesc * t_2 = f_pipeline_desc(v1, t_1, 8, v3);
v4 = t_2;
v4->f5 = 0;
v4->f8 = 0;
v4->f6 = v2;
int32_t t_3 = f_create_pipeline(v0, v4);
return t_3;
}
static inline int32_t f_make_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
uint8_t t_2 = f_can_with(v0, 10, 3, 0);
if ((!t_2)) {
int32_t t_3 = 21;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
int64_t t_4 = (int64_t)2;
static const struct { int32_t len; char d[25]; } s_5 = { 24, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,98,105,108,108,98,111,97,114,100,115,0 } };
S_gpu_draw_ShaderDesc * t_6 = f_Shader_desc(v2, v3, v4, ((tn_str *)&s_5), 3, 1);
int32_t t_7 = f_create_shader(v0, t_6);
int64_t t_8 = ((int64_t)t_7);
if (__builtin_expect((uint32_t)t_8 != t_8, 0)) tn_panic(17, 16475226384, t_8, 5);
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226384, t_4, v1->len);
((uint32_t *)v1->p)[t_4] = t_8;
int64_t t_9 = (int64_t)2;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226385, t_9, v1->len);
int64_t t_10 = ((uint32_t *)v1->p)[t_9];
if ((t_10 == INT64_C(0))) {
int32_t t_11 = 2;
tn_release(mark); tn_del_out(dr_1); return t_11;
}
int64_t t_12 = (int64_t)0;
tn_arr * t_13 = tn_del_arr_new(0, 8, 4, 5161, 16475226386);
((float *)t_13->p)[0] = (-1.0f);
((float *)t_13->p)[1] = (-1.0f);
((float *)t_13->p)[2] = (1.0f);
((float *)t_13->p)[3] = (-1.0f);
((float *)t_13->p)[4] = (1.0f);
((float *)t_13->p)[5] = (1.0f);
((float *)t_13->p)[6] = (-1.0f);
((float *)t_13->p)[7] = (1.0f);
static const struct { int32_t len; char d[19]; } s_14 = { 18, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,113,117,97,100,0 } };
int32_t t_15 = f_create_floats_gpu(v0, 0, t_13, 0, ((tn_str *)&s_14));
int64_t t_16 = ((int64_t)t_15);
if (__builtin_expect((uint32_t)t_16 != t_16, 0)) tn_panic(17, 16475226386, t_16, 5);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226386, t_12, v1->len);
((uint32_t *)v1->p)[t_12] = t_16;
int64_t t_17 = (int64_t)1;
tn_arr * t_18 = tn_del_arr_new(0, 12, 1, 5153, 16475226387);
((tn_u8 *)t_18->p)[0] = 0;
((tn_u8 *)t_18->p)[1] = 0;
((tn_u8 *)t_18->p)[2] = 1;
((tn_u8 *)t_18->p)[3] = 0;
((tn_u8 *)t_18->p)[4] = 2;
((tn_u8 *)t_18->p)[5] = 0;
((tn_u8 *)t_18->p)[6] = 0;
((tn_u8 *)t_18->p)[7] = 0;
((tn_u8 *)t_18->p)[8] = 2;
((tn_u8 *)t_18->p)[9] = 0;
((tn_u8 *)t_18->p)[10] = 3;
((tn_u8 *)t_18->p)[11] = 0;
static const struct { int32_t len; char d[22]; } s_19 = { 21, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,105,110,100,105,99,101,115,0 } };
int32_t t_20 = f_create_bytes(v0, 1, t_18, 0, ((tn_str *)&s_19));
int64_t t_21 = ((int64_t)t_20);
if (__builtin_expect((uint32_t)t_21 != t_21, 0)) tn_panic(17, 16475226387, t_21, 5);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226387, t_17, v1->len);
((uint32_t *)v1->p)[t_17] = t_21;
int64_t t_22 = (int64_t)3;
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226388, t_23, v1->len);
int64_t t_24 = ((uint32_t *)v1->p)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16475226388, t_24, 4);
static const struct { int32_t len; char d[26]; } s_25 = { 25, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,112,104,97,32,113,117,97,100,115,0 } };
int32_t t_26 = f__pipeline_particle_draw(v0, ((int32_t)t_24), 1, ((tn_str *)&s_25));
int64_t t_27 = ((int64_t)t_26);
if (__builtin_expect((uint32_t)t_27 != t_27, 0)) tn_panic(17, 16475226388, t_27, 5);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226388, t_22, v1->len);
((uint32_t *)v1->p)[t_22] = t_27;
int64_t t_28 = (int64_t)4;
int64_t t_29 = (int64_t)2;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226389, t_29, v1->len);
int64_t t_30 = ((uint32_t *)v1->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16475226389, t_30, 4);
static const struct { int32_t len; char d[29]; } s_31 = { 28, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,100,100,105,116,105,118,101,32,113,117,97,100,115,0 } };
int32_t t_32 = f__pipeline_particle_draw(v0, ((int32_t)t_30), 2, ((tn_str *)&s_31));
int64_t t_33 = ((int64_t)t_32);
if (__builtin_expect((uint32_t)t_33 != t_33, 0)) tn_panic(17, 16475226389, t_33, 5);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226389, t_28, v1->len);
((uint32_t *)v1->p)[t_28] = t_33;
int64_t t_34 = (int64_t)0;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226390, t_34, v1->len);
int64_t t_35 = ((uint32_t *)v1->p)[t_34];
uint8_t t_36 = (t_35 != INT64_C(0));
if (t_36) {
int64_t t_37 = (int64_t)1;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226390, t_37, v1->len);
int64_t t_38 = ((uint32_t *)v1->p)[t_37];
t_36 = (t_38 != INT64_C(0));
}
uint8_t t_39 = t_36;
if (t_39) {
int64_t t_40 = (int64_t)3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226390, t_40, v1->len);
int64_t t_41 = ((uint32_t *)v1->p)[t_40];
t_39 = (t_41 != INT64_C(0));
}
uint8_t t_42 = t_39;
if (t_42) {
int64_t t_43 = (int64_t)4;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226390, t_43, v1->len);
int64_t t_44 = ((uint32_t *)v1->p)[t_43];
t_42 = (t_44 != INT64_C(0));
}
if (t_42) {
int32_t t_45 = 0;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
f_drop_particle_draw(v0, v1);
int32_t t_46 = 22;
tn_release(mark); tn_del_out(dr_1); return t_46;
}
static inline int32_t f_make_crystals(S_gpu_Gpu * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)5;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226397, t_2, v1->len);
int64_t t_3 = ((uint32_t *)v1->p)[t_2];
if ((t_3 != INT64_C(0))) {
int32_t t_4 = 0;
tn_release(mark); tn_del_out(dr_1); return t_4;
}
int64_t t_5 = (int64_t)5;
static const struct { int32_t len; char d[28]; } s_6 = { 27, { 83,112,101,99,116,114,97,70,88,32,97,110,97,108,121,116,105,99,32,99,114,121,115,116,97,108,115,0 } };
S_gpu_draw_ShaderDesc * t_7 = f_Shader_desc(v2, v3, v4, ((tn_str *)&s_6), 3, 1);
int32_t t_8 = f_create_shader(v0, t_7);
int64_t t_9 = ((int64_t)t_8);
if (__builtin_expect((uint32_t)t_9 != t_9, 0)) tn_panic(17, 16475226398, t_9, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226398, t_5, v1->len);
((uint32_t *)v1->p)[t_5] = t_9;
int64_t t_10 = (int64_t)5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226399, t_10, v1->len);
int64_t t_11 = ((uint32_t *)v1->p)[t_10];
if ((t_11 == INT64_C(0))) {
int32_t t_12 = 2;
tn_release(mark); tn_del_out(dr_1); return t_12;
}
int64_t t_13 = (int64_t)6;
int64_t t_14 = (int64_t)5;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226400, t_14, v1->len);
int64_t t_15 = ((uint32_t *)v1->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16475226400, t_15, 4);
static const struct { int32_t len; char d[34]; } s_16 = { 33, { 83,112,101,99,116,114,97,70,88,32,97,110,97,108,121,116,105,99,32,97,108,112,104,97,32,99,114,121,115,116,97,108,115,0 } };
int32_t t_17 = f__pipeline_particle_draw(v0, ((int32_t)t_15), 1, ((tn_str *)&s_16));
int64_t t_18 = ((int64_t)t_17);
if (__builtin_expect((uint32_t)t_18 != t_18, 0)) tn_panic(17, 16475226400, t_18, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226400, t_13, v1->len);
((uint32_t *)v1->p)[t_13] = t_18;
int64_t t_19 = (int64_t)7;
int64_t t_20 = (int64_t)5;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226401, t_20, v1->len);
int64_t t_21 = ((uint32_t *)v1->p)[t_20];
if (__builtin_expect((int32_t)t_21 != t_21, 0)) tn_panic(17, 16475226401, t_21, 4);
static const struct { int32_t len; char d[37]; } s_22 = { 36, { 83,112,101,99,116,114,97,70,88,32,97,110,97,108,121,116,105,99,32,97,100,100,105,116,105,118,101,32,99,114,121,115,116,97,108,115,0 } };
int32_t t_23 = f__pipeline_particle_draw(v0, ((int32_t)t_21), 2, ((tn_str *)&s_22));
int64_t t_24 = ((int64_t)t_23);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 16475226401, t_24, 5);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226401, t_19, v1->len);
((uint32_t *)v1->p)[t_19] = t_24;
int64_t t_25 = (int64_t)6;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226402, t_25, v1->len);
int64_t t_26 = ((uint32_t *)v1->p)[t_25];
uint8_t t_27 = (t_26 != INT64_C(0));
if (t_27) {
int64_t t_28 = (int64_t)7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226402, t_28, v1->len);
int64_t t_29 = ((uint32_t *)v1->p)[t_28];
t_27 = (t_29 != INT64_C(0));
}
if (t_27) {
int32_t t_30 = 0;
tn_release(mark); tn_del_out(dr_1); return t_30;
}
f__drop_crystals(v0, v1);
int32_t t_31 = 23;
tn_release(mark); tn_del_out(dr_1); return t_31;
}
static void f__drop_crystals(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226408, t_1, v1->len);
int64_t t_2 = ((uint32_t *)v1->p)[t_1];
if ((t_2 != INT64_C(0))) {
int64_t t_3 = (int64_t)6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226408, t_3, v1->len);
int64_t t_4 = ((uint32_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16475226408, t_4, 4);
f_destroy_pipeline(v0, ((int32_t)t_4));
}
int64_t t_5 = (int64_t)7;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226409, t_5, v1->len);
int64_t t_6 = ((uint32_t *)v1->p)[t_5];
if ((t_6 != INT64_C(0))) {
int64_t t_7 = (int64_t)7;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226409, t_7, v1->len);
int64_t t_8 = ((uint32_t *)v1->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 16475226409, t_8, 4);
f_destroy_pipeline(v0, ((int32_t)t_8));
}
int64_t t_9 = (int64_t)5;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226410, t_9, v1->len);
int64_t t_10 = ((uint32_t *)v1->p)[t_9];
if ((t_10 != INT64_C(0))) {
int64_t t_11 = (int64_t)5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226410, t_11, v1->len);
int64_t t_12 = ((uint32_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16475226410, t_12, 4);
f_destroy_shader(v0, ((int32_t)t_12));
}
int64_t l_13 = v1->len; void *d_13 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 5, 8, l_13), 1), 1, 1.0)) {
for (v2 = 5; v2 < 8; v2++) {
int64_t t_14 = (int64_t)v2;
((uint32_t *)d_13)[t_14] = INT64_C(0);
}
} else {
for (v2 = 5; v2 < 8; v2++) {
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 16475226411, t_15, l_13);
((uint32_t *)d_13)[t_15] = INT64_C(0);
}

}

}
static void f_drop_particle_draw(S_gpu_Gpu * v0, tn_arr * v1) {
int32_t v2;
f__drop_crystals(v0, v1);
int64_t t_1 = (int64_t)3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226416, t_1, v1->len);
int64_t t_2 = ((uint32_t *)v1->p)[t_1];
if ((t_2 != INT64_C(0))) {
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226416, t_3, v1->len);
int64_t t_4 = ((uint32_t *)v1->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16475226416, t_4, 4);
f_destroy_pipeline(v0, ((int32_t)t_4));
}
int64_t t_5 = (int64_t)4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226417, t_5, v1->len);
int64_t t_6 = ((uint32_t *)v1->p)[t_5];
if ((t_6 != INT64_C(0))) {
int64_t t_7 = (int64_t)4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226417, t_7, v1->len);
int64_t t_8 = ((uint32_t *)v1->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 16475226417, t_8, 4);
f_destroy_pipeline(v0, ((int32_t)t_8));
}
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226418, t_9, v1->len);
int64_t t_10 = ((uint32_t *)v1->p)[t_9];
if ((t_10 != INT64_C(0))) {
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226418, t_11, v1->len);
int64_t t_12 = ((uint32_t *)v1->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16475226418, t_12, 4);
f_destroy_buffer(v0, ((int32_t)t_12));
}
int64_t t_13 = (int64_t)1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226419, t_13, v1->len);
int64_t t_14 = ((uint32_t *)v1->p)[t_13];
if ((t_14 != INT64_C(0))) {
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226419, t_15, v1->len);
int64_t t_16 = ((uint32_t *)v1->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16475226419, t_16, 4);
f_destroy_buffer(v0, ((int32_t)t_16));
}
int64_t t_17 = (int64_t)2;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226420, t_17, v1->len);
int64_t t_18 = ((uint32_t *)v1->p)[t_17];
if ((t_18 != INT64_C(0))) {
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226420, t_19, v1->len);
int64_t t_20 = ((uint32_t *)v1->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16475226420, t_20, 4);
f_destroy_shader(v0, ((int32_t)t_20));
}
int64_t l_21 = v1->len; void *d_21 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 8, l_21), 1), 1, 1.0)) {
for (v2 = 0; v2 < 8; v2++) {
int64_t t_22 = (int64_t)v2;
((uint32_t *)d_21)[t_22] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 8; v2++) {
int64_t t_23 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_21, 0)) tn_panic(1, 16475226421, t_23, l_21);
((uint32_t *)d_21)[t_23] = INT64_C(0);
}

}

}
static tn_arr * f__spots_particle_draw(tn_arr * v0, tn_arr * v1, uint8_t v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = tn_del_arr_fill(32, &(float){ (0.0f) }, 4, 5161, 16475226432);
v3 = t_1;
int64_t l_2 = v3->len; void *d_2 = (void *)v3->p;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_2) && tn_fits(INT64_C(0), 0, 16, l_3), 1), 1, 1.0)) {
for (v4 = 0; v4 < 16; v4++) {
int64_t t_4 = (int64_t)v4;
float t_5 = ((float *)d_3)[(int64_t)v4];
((float *)d_2)[t_4] = t_5;
}
} else {
for (v4 = 0; v4 < 16; v4++) {
int64_t t_6 = (int64_t)v4;
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16475226433, t_7, l_3);
float t_8 = ((float *)d_3)[t_7];
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_2, 0)) tn_panic(1, 16475226433, t_6, l_2);
((float *)d_2)[t_6] = t_8;
}

}

int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
int64_t l_10 = v0->len; void *d_10 = (void *)v0->p;
int64_t t_11 = 16;
int64_t t_12 = INT64_C(0) + t_11;
int64_t t_13 = 16;
int64_t t_14 = INT64_C(0) + t_13;
int64_t t_15 = 20;
int64_t t_16 = INT64_C(0) + t_15;
int64_t t_17 = 19;
int64_t t_18 = INT64_C(0) + t_17;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_12, 0, 3, l_9) && tn_fits(t_14, 0, 3, l_10) && tn_fits(t_16, 0, 3, l_9) && tn_fits(t_18, 0, 3, l_10), 1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_19 = ((int64_t)16 + (int64_t)v5);
float t_20 = ((float *)d_10)[((int64_t)16 + (int64_t)v5)];
((float *)d_9)[t_19] = t_20;
int64_t t_21 = ((int64_t)20 + (int64_t)v5);
float t_22 = ((float *)d_10)[((int64_t)19 + (int64_t)v5)];
((float *)d_9)[t_21] = t_22;
}
} else {
for (v5 = 0; v5 < 3; v5++) {
int64_t t_23 = ((int64_t)16 + (int64_t)v5);
int64_t t_24 = ((int64_t)16 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226435, t_24, l_10);
float t_25 = ((float *)d_10)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_9, 0)) tn_panic(1, 16475226435, t_23, l_9);
((float *)d_9)[t_23] = t_25;
int64_t t_26 = ((int64_t)20 + (int64_t)v5);
int64_t t_27 = ((int64_t)19 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_10, 0)) tn_panic(1, 16475226436, t_27, l_10);
float t_28 = ((float *)d_10)[t_27];
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_9, 0)) tn_panic(1, 16475226436, t_26, l_9);
((float *)d_9)[t_26] = t_28;
}

}

int64_t l_29 = v3->len; void *d_29 = (void *)v3->p;
int64_t l_30 = v1->len; void *d_30 = (void *)v1->p;
int64_t t_31 = 24;
int64_t t_32 = INT64_C(0) + t_31;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_32, 0, 4, l_29) && tn_fits(INT64_C(0), 0, 4, l_30), 1), 1, 1.0)) {
for (v6 = 0; v6 < 4; v6++) {
int64_t t_33 = ((int64_t)24 + (int64_t)v6);
float t_34 = ((float *)d_30)[(int64_t)v6];
((float *)d_29)[t_33] = t_34;
}
} else {
for (v6 = 0; v6 < 4; v6++) {
int64_t t_35 = ((int64_t)24 + (int64_t)v6);
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_30, 0)) tn_panic(1, 16475226438, t_36, l_30);
float t_37 = ((float *)d_30)[t_36];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_29, 0)) tn_panic(1, 16475226438, t_35, l_29);
((float *)d_29)[t_35] = t_37;
}

}

int64_t t_38 = (int64_t)28;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226439, t_38, v3->len);
((float *)v3->p)[t_38] = ((float)256);
int64_t t_39 = (int64_t)30;
int64_t t_40 = (int64_t)22;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226440, t_40, v0->len);
float t_41 = ((float *)v0->p)[t_40];
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226440, t_39, v3->len);
((float *)v3->p)[t_39] = t_41;
int64_t t_42 = (int64_t)31;
float t_43;
uint8_t t_44 = v2;
switch (t_44) {
case INT64_C(1):
{
t_43 = (1.0f);
break;
}
default: {
t_43 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226441, t_42, v3->len);
((float *)v3->p)[t_42] = t_43;
return v3;
}
static inline S_vec4 f__column_particle_draw(tn_arr * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 16475226445, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226445, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 16475226445, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16475226445, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226445, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 16475226445, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 16475226445, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226445, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 16475226445, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 16475226445, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16475226445, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(t_3, t_7, t_11, t_15);
return t_16;
}
static tn_arr * f__crystals(tn_arr * v0, tn_arr * v1, uint8_t v2) {
tn_arr * v3;
S_mat4 v4;
S_mat4 v5;
S_mat4 v6;
int32_t v7;
int32_t v8;
float v9;
int32_t v10;
S_vectors_Vec v11;
S_vectors_Vec v12;
S_vectors_Vec v13;
tn_arr * v14;
int32_t v15;
tn_arr * t_1 = tn_del_arr_fill(56, &(float){ (0.0f) }, 4, 5161, 16475226448);
v3 = t_1;
S_vec4 t_2 = f__column_particle_draw(v0, 0);
S_vec4 t_3 = f__column_particle_draw(v0, 1);
S_vec4 t_4 = f__column_particle_draw(v0, 2);
S_vec4 t_5 = f__column_particle_draw(v0, 3);
S_mat4 t_6 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_2, t_3, t_4, t_5);
v4 = t_6;
S_mat4 t_7 = f_inverse_model_draft(v4);
v5 = t_7;
S_mat4 t_8 = f_shader_mul_mat4_mat4(v4, v5);
v6 = t_8;
int64_t l_9 = v3->len; void *d_9 = (void *)v3->p;
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v7 = 0; v7 < 4; v7++) { tn_release(m_10); tn_del_round(dr_11);
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
int64_t t_14 = v7;
int64_t t_15 = 4;
int64_t t_16 = t_14 * t_15;
int64_t t_17 = INT64_C(0) + t_16;
int64_t t_18 = 16;
int64_t t_19 = v7;
int64_t t_20 = 4;
int64_t t_21 = t_19 * t_20;
int64_t t_22 = t_18 + t_21;
int64_t t_23 = INT64_C(0) + t_22;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_17, 0, 4, l_9) && tn_fits(t_23, 0, 4, l_9), 1), 1, 1.0)) {
for (v8 = 0; v8 < 4; v8++) { tn_release(m_12); tn_del_round(dr_13);
float t_24;
uint8_t t_25 = (v7 == v8);
switch (t_25) {
case INT64_C(1):
{
t_24 = (1.0f);
break;
}
default: {
t_24 = (0.0f);
break;
}
}
v9 = t_24;
static const struct { int32_t len; char d[5]; } s_26 = { 4, { 0,1,2,3,0 } };
int64_t t_27 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)((tn_str *)&s_26)->len, 0)) tn_panic(1, 16475226455, t_27, ((tn_str *)&s_26)->len);
int32_t t_28 = (uint8_t)((tn_str *)&s_26)->d[t_27];
S_vec4 t_29 = f_shader_at_mat4(v6, t_28);
static const struct { int32_t len; char d[5]; } s_30 = { 4, { 0,1,2,3,0 } };
int64_t t_31 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)((tn_str *)&s_30)->len, 0)) tn_panic(1, 16475226455, t_31, ((tn_str *)&s_30)->len);
int32_t t_32 = (uint8_t)((tn_str *)&s_30)->d[t_31];
float t_33 = f_shader_at_vec4(t_29, t_32);
float t_34 = (t_33 - v9);
float t_35 = fabsf(t_34);
uint8_t t_36 = (!(t_35 <= (0.02f)));
if (!t_36) {
static const struct { int32_t len; char d[5]; } s_37 = { 4, { 0,1,2,3,0 } };
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)((tn_str *)&s_37)->len, 0)) tn_panic(1, 16475226455, t_38, ((tn_str *)&s_37)->len);
int32_t t_39 = (uint8_t)((tn_str *)&s_37)->d[t_38];
S_vec4 t_40 = f_shader_at_mat4(v5, t_39);
static const struct { int32_t len; char d[5]; } s_41 = { 4, { 0,1,2,3,0 } };
int64_t t_42 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)((tn_str *)&s_41)->len, 0)) tn_panic(1, 16475226455, t_42, ((tn_str *)&s_41)->len);
int32_t t_43 = (uint8_t)((tn_str *)&s_41)->d[t_42];
float t_44 = f_shader_at_vec4(t_40, t_43);
static const struct { int32_t len; char d[5]; } s_45 = { 4, { 0,1,2,3,0 } };
int64_t t_46 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)((tn_str *)&s_45)->len, 0)) tn_panic(1, 16475226455, t_46, ((tn_str *)&s_45)->len);
int32_t t_47 = (uint8_t)((tn_str *)&s_45)->d[t_46];
S_vec4 t_48 = f_shader_at_mat4(v5, t_47);
static const struct { int32_t len; char d[5]; } s_49 = { 4, { 0,1,2,3,0 } };
int64_t t_50 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)((tn_str *)&s_49)->len, 0)) tn_panic(1, 16475226455, t_50, ((tn_str *)&s_49)->len);
int32_t t_51 = (uint8_t)((tn_str *)&s_49)->d[t_50];
float t_52 = f_shader_at_vec4(t_48, t_51);
t_36 = ((t_44 - t_52) != (0.0f));
}
uint8_t t_53 = t_36;
if (!t_53) {
static const struct { int32_t len; char d[5]; } s_54 = { 4, { 0,1,2,3,0 } };
int64_t t_55 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)((tn_str *)&s_54)->len, 0)) tn_panic(1, 16475226455, t_55, ((tn_str *)&s_54)->len);
int32_t t_56 = (uint8_t)((tn_str *)&s_54)->d[t_55];
S_vec4 t_57 = f_shader_at_mat4(v4, t_56);
static const struct { int32_t len; char d[5]; } s_58 = { 4, { 0,1,2,3,0 } };
int64_t t_59 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)((tn_str *)&s_58)->len, 0)) tn_panic(1, 16475226455, t_59, ((tn_str *)&s_58)->len);
int32_t t_60 = (uint8_t)((tn_str *)&s_58)->d[t_59];
float t_61 = f_shader_at_vec4(t_57, t_60);
static const struct { int32_t len; char d[5]; } s_62 = { 4, { 0,1,2,3,0 } };
int64_t t_63 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)((tn_str *)&s_62)->len, 0)) tn_panic(1, 16475226455, t_63, ((tn_str *)&s_62)->len);
int32_t t_64 = (uint8_t)((tn_str *)&s_62)->d[t_63];
S_vec4 t_65 = f_shader_at_mat4(v4, t_64);
static const struct { int32_t len; char d[5]; } s_66 = { 4, { 0,1,2,3,0 } };
int64_t t_67 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)((tn_str *)&s_66)->len, 0)) tn_panic(1, 16475226455, t_67, ((tn_str *)&s_66)->len);
int32_t t_68 = (uint8_t)((tn_str *)&s_66)->d[t_67];
float t_69 = f_shader_at_vec4(t_65, t_68);
t_53 = ((t_61 - t_69) != (0.0f));
}
if (t_53) {
tn_arr * t_70 = tn_del_arr_new(0, 0, 4, 5161, 16475226455);
tn_arr * t_71 = t_70;
tn_del_out(dr_11);
return t_71;
}
int64_t t_72 = (((int64_t)v7 * (int64_t)4) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_73 = { 4, { 0,1,2,3,0 } };
int64_t t_74 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)((tn_str *)&s_73)->len, 0)) tn_panic(1, 16475226456, t_74, ((tn_str *)&s_73)->len);
int32_t t_75 = (uint8_t)((tn_str *)&s_73)->d[t_74];
S_vec4 t_76 = f_shader_at_mat4(v4, t_75);
static const struct { int32_t len; char d[5]; } s_77 = { 4, { 0,1,2,3,0 } };
int64_t t_78 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)((tn_str *)&s_77)->len, 0)) tn_panic(1, 16475226456, t_78, ((tn_str *)&s_77)->len);
int32_t t_79 = (uint8_t)((tn_str *)&s_77)->d[t_78];
float t_80 = f_shader_at_vec4(t_76, t_79);
((float *)d_9)[t_72] = t_80;
int64_t t_81 = (((int64_t)16 + ((int64_t)v7 * (int64_t)4)) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_82 = { 4, { 0,1,2,3,0 } };
int64_t t_83 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)((tn_str *)&s_82)->len, 0)) tn_panic(1, 16475226457, t_83, ((tn_str *)&s_82)->len);
int32_t t_84 = (uint8_t)((tn_str *)&s_82)->d[t_83];
S_vec4 t_85 = f_shader_at_mat4(v5, t_84);
static const struct { int32_t len; char d[5]; } s_86 = { 4, { 0,1,2,3,0 } };
int64_t t_87 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)((tn_str *)&s_86)->len, 0)) tn_panic(1, 16475226457, t_87, ((tn_str *)&s_86)->len);
int32_t t_88 = (uint8_t)((tn_str *)&s_86)->d[t_87];
float t_89 = f_shader_at_vec4(t_85, t_88);
((float *)d_9)[t_81] = t_89;
}
} else {
for (v8 = 0; v8 < 4; v8++) { tn_release(m_12); tn_del_round(dr_13);
float t_90;
uint8_t t_91 = (v7 == v8);
switch (t_91) {
case INT64_C(1):
{
t_90 = (1.0f);
break;
}
default: {
t_90 = (0.0f);
break;
}
}
v9 = t_90;
static const struct { int32_t len; char d[5]; } s_92 = { 4, { 0,1,2,3,0 } };
int64_t t_93 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)((tn_str *)&s_92)->len, 0)) tn_panic(1, 16475226455, t_93, ((tn_str *)&s_92)->len);
int32_t t_94 = (uint8_t)((tn_str *)&s_92)->d[t_93];
S_vec4 t_95 = f_shader_at_mat4(v6, t_94);
static const struct { int32_t len; char d[5]; } s_96 = { 4, { 0,1,2,3,0 } };
int64_t t_97 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)((tn_str *)&s_96)->len, 0)) tn_panic(1, 16475226455, t_97, ((tn_str *)&s_96)->len);
int32_t t_98 = (uint8_t)((tn_str *)&s_96)->d[t_97];
float t_99 = f_shader_at_vec4(t_95, t_98);
float t_100 = (t_99 - v9);
float t_101 = fabsf(t_100);
uint8_t t_102 = (!(t_101 <= (0.02f)));
if (!t_102) {
static const struct { int32_t len; char d[5]; } s_103 = { 4, { 0,1,2,3,0 } };
int64_t t_104 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)((tn_str *)&s_103)->len, 0)) tn_panic(1, 16475226455, t_104, ((tn_str *)&s_103)->len);
int32_t t_105 = (uint8_t)((tn_str *)&s_103)->d[t_104];
S_vec4 t_106 = f_shader_at_mat4(v5, t_105);
static const struct { int32_t len; char d[5]; } s_107 = { 4, { 0,1,2,3,0 } };
int64_t t_108 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)((tn_str *)&s_107)->len, 0)) tn_panic(1, 16475226455, t_108, ((tn_str *)&s_107)->len);
int32_t t_109 = (uint8_t)((tn_str *)&s_107)->d[t_108];
float t_110 = f_shader_at_vec4(t_106, t_109);
static const struct { int32_t len; char d[5]; } s_111 = { 4, { 0,1,2,3,0 } };
int64_t t_112 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)((tn_str *)&s_111)->len, 0)) tn_panic(1, 16475226455, t_112, ((tn_str *)&s_111)->len);
int32_t t_113 = (uint8_t)((tn_str *)&s_111)->d[t_112];
S_vec4 t_114 = f_shader_at_mat4(v5, t_113);
static const struct { int32_t len; char d[5]; } s_115 = { 4, { 0,1,2,3,0 } };
int64_t t_116 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)((tn_str *)&s_115)->len, 0)) tn_panic(1, 16475226455, t_116, ((tn_str *)&s_115)->len);
int32_t t_117 = (uint8_t)((tn_str *)&s_115)->d[t_116];
float t_118 = f_shader_at_vec4(t_114, t_117);
t_102 = ((t_110 - t_118) != (0.0f));
}
uint8_t t_119 = t_102;
if (!t_119) {
static const struct { int32_t len; char d[5]; } s_120 = { 4, { 0,1,2,3,0 } };
int64_t t_121 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)((tn_str *)&s_120)->len, 0)) tn_panic(1, 16475226455, t_121, ((tn_str *)&s_120)->len);
int32_t t_122 = (uint8_t)((tn_str *)&s_120)->d[t_121];
S_vec4 t_123 = f_shader_at_mat4(v4, t_122);
static const struct { int32_t len; char d[5]; } s_124 = { 4, { 0,1,2,3,0 } };
int64_t t_125 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)((tn_str *)&s_124)->len, 0)) tn_panic(1, 16475226455, t_125, ((tn_str *)&s_124)->len);
int32_t t_126 = (uint8_t)((tn_str *)&s_124)->d[t_125];
float t_127 = f_shader_at_vec4(t_123, t_126);
static const struct { int32_t len; char d[5]; } s_128 = { 4, { 0,1,2,3,0 } };
int64_t t_129 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)((tn_str *)&s_128)->len, 0)) tn_panic(1, 16475226455, t_129, ((tn_str *)&s_128)->len);
int32_t t_130 = (uint8_t)((tn_str *)&s_128)->d[t_129];
S_vec4 t_131 = f_shader_at_mat4(v4, t_130);
static const struct { int32_t len; char d[5]; } s_132 = { 4, { 0,1,2,3,0 } };
int64_t t_133 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)((tn_str *)&s_132)->len, 0)) tn_panic(1, 16475226455, t_133, ((tn_str *)&s_132)->len);
int32_t t_134 = (uint8_t)((tn_str *)&s_132)->d[t_133];
float t_135 = f_shader_at_vec4(t_131, t_134);
t_119 = ((t_127 - t_135) != (0.0f));
}
if (t_119) {
tn_arr * t_136 = tn_del_arr_new(0, 0, 4, 5161, 16475226455);
tn_arr * t_137 = t_136;
tn_del_out(dr_11);
return t_137;
}
int64_t t_138 = (((int64_t)v7 * (int64_t)4) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_139 = { 4, { 0,1,2,3,0 } };
int64_t t_140 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)((tn_str *)&s_139)->len, 0)) tn_panic(1, 16475226456, t_140, ((tn_str *)&s_139)->len);
int32_t t_141 = (uint8_t)((tn_str *)&s_139)->d[t_140];
S_vec4 t_142 = f_shader_at_mat4(v4, t_141);
static const struct { int32_t len; char d[5]; } s_143 = { 4, { 0,1,2,3,0 } };
int64_t t_144 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_144 >= (uint64_t)((tn_str *)&s_143)->len, 0)) tn_panic(1, 16475226456, t_144, ((tn_str *)&s_143)->len);
int32_t t_145 = (uint8_t)((tn_str *)&s_143)->d[t_144];
float t_146 = f_shader_at_vec4(t_142, t_145);
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)l_9, 0)) tn_panic(1, 16475226456, t_138, l_9);
((float *)d_9)[t_138] = t_146;
int64_t t_147 = (((int64_t)16 + ((int64_t)v7 * (int64_t)4)) + (int64_t)v8);
static const struct { int32_t len; char d[5]; } s_148 = { 4, { 0,1,2,3,0 } };
int64_t t_149 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)((tn_str *)&s_148)->len, 0)) tn_panic(1, 16475226457, t_149, ((tn_str *)&s_148)->len);
int32_t t_150 = (uint8_t)((tn_str *)&s_148)->d[t_149];
S_vec4 t_151 = f_shader_at_mat4(v5, t_150);
static const struct { int32_t len; char d[5]; } s_152 = { 4, { 0,1,2,3,0 } };
int64_t t_153 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)((tn_str *)&s_152)->len, 0)) tn_panic(1, 16475226457, t_153, ((tn_str *)&s_152)->len);
int32_t t_154 = (uint8_t)((tn_str *)&s_152)->d[t_153];
float t_155 = f_shader_at_vec4(t_151, t_154);
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)l_9, 0)) tn_panic(1, 16475226457, t_147, l_9);
((float *)d_9)[t_147] = t_155;
}
tn_release(m_12); tn_del_round(dr_13);
}
 tn_del_out(dr_13);
}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
int64_t l_156 = v3->len; void *d_156 = (void *)v3->p;
int64_t l_157 = v1->len; void *d_157 = (void *)v1->p;
int64_t t_158 = 32;
int64_t t_159 = INT64_C(0) + t_158;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_159, 0, 4, l_156) && tn_fits(INT64_C(0), 0, 4, l_157), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_160 = ((int64_t)32 + (int64_t)v10);
float t_161 = ((float *)d_157)[(int64_t)v10];
((float *)d_156)[t_160] = t_161;
}
} else {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_162 = ((int64_t)32 + (int64_t)v10);
int64_t t_163 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_157, 0)) tn_panic(1, 16475226460, t_163, l_157);
float t_164 = ((float *)d_157)[t_163];
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)l_156, 0)) tn_panic(1, 16475226460, t_162, l_156);
((float *)d_156)[t_162] = t_164;
}

}

int64_t t_165 = (int64_t)36;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226461, t_165, v3->len);
((float *)v3->p)[t_165] = ((float)256);
int64_t t_166 = (int64_t)38;
int64_t t_167 = (int64_t)5;
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226462, t_167, v1->len);
float t_168 = ((float *)v1->p)[t_167];
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226462, t_166, v3->len);
((float *)v3->p)[t_166] = t_168;
int64_t t_169 = (int64_t)39;
float t_170;
uint8_t t_171 = v2;
switch (t_171) {
case INT64_C(1):
{
t_170 = (1.0f);
break;
}
default: {
t_170 = (0.0f);
break;
}
}
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226463, t_169, v3->len);
((float *)v3->p)[t_169] = t_170;
int64_t t_172 = (int64_t)7;
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226464, t_172, v1->len);
float t_173 = ((float *)v1->p)[t_172];
int64_t t_174 = ((int64_t)7 + (int64_t)1);
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226464, t_174, v1->len);
float t_175 = ((float *)v1->p)[t_174];
int64_t t_176 = ((int64_t)7 + (int64_t)2);
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226464, t_176, v1->len);
float t_177 = ((float *)v1->p)[t_176];
S_vectors_Vec t_178 = f_vec_vectors(t_173, t_175, t_177);
S_vectors_Vec t_179 = f_unit_vectors(t_178);
v11 = t_179;
S_vectors_Vec t_180;
float t_181 = v11.f1;
float t_182 = fabsf(t_181);
uint8_t t_183 = (t_182 < (0.99f));
switch (t_183) {
case INT64_C(1):
{
S_vectors_Vec t_184 = f_up_vectors((1.0f));
t_180 = t_184;
break;
}
default: {
S_vectors_Vec t_185 = f_vec_vectors((0.0f), (0.0f), (1.0f));
t_180 = t_185;
break;
}
}
S_vectors_Vec t_186 = f_cross_vectors(t_180, v11);
S_vectors_Vec t_187 = f_unit_vectors(t_186);
v12 = t_187;
S_vectors_Vec t_188 = f_cross_vectors(v11, v12);
v13 = t_188;
float t_189 = v12.f0;
float t_190 = v12.f1;
float t_191 = v12.f2;
float t_192 = v13.f0;
float t_193 = v13.f1;
float t_194 = v13.f2;
float t_195 = v11.f0;
float t_196 = v11.f1;
float t_197 = v11.f2;
int64_t t_198 = (int64_t)6;
if (__builtin_expect((uint64_t)t_198 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226468, t_198, v1->len);
float t_199 = ((float *)v1->p)[t_198];
int64_t t_200 = (int64_t)10;
if (__builtin_expect((uint64_t)t_200 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226468, t_200, v1->len);
float t_201 = ((float *)v1->p)[t_200];
int64_t t_202 = (int64_t)11;
if (__builtin_expect((uint64_t)t_202 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226468, t_202, v1->len);
float t_203 = ((float *)v1->p)[t_202];
int64_t t_204 = (int64_t)12;
if (__builtin_expect((uint64_t)t_204 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226468, t_204, v1->len);
float t_205 = ((float *)v1->p)[t_204];
int64_t t_206 = (int64_t)13;
if (__builtin_expect((uint64_t)t_206 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226468, t_206, v1->len);
float t_207 = ((float *)v1->p)[t_206];
tn_arr * t_208 = tn_del_arr_new(0, 16, 4, 5161, 16475226468);
((float *)t_208->p)[0] = t_189;
((float *)t_208->p)[1] = t_190;
((float *)t_208->p)[2] = t_191;
((float *)t_208->p)[3] = (0.87f);
((float *)t_208->p)[4] = t_192;
((float *)t_208->p)[5] = t_193;
((float *)t_208->p)[6] = t_194;
((float *)t_208->p)[7] = (0.3f);
((float *)t_208->p)[8] = t_195;
((float *)t_208->p)[9] = t_196;
((float *)t_208->p)[10] = t_197;
((float *)t_208->p)[11] = t_199;
((float *)t_208->p)[12] = t_201;
((float *)t_208->p)[13] = t_203;
((float *)t_208->p)[14] = t_205;
((float *)t_208->p)[15] = t_207;
v14 = t_208;
int64_t l_209 = v3->len; void *d_209 = (void *)v3->p;
int64_t l_210 = v14->len; void *d_210 = (void *)v14->p;
int64_t t_211 = 40;
int64_t t_212 = INT64_C(0) + t_211;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_212, 0, 16, l_209) && tn_fits(INT64_C(0), 0, 16, l_210), 1), 1, 1.0)) {
for (v15 = 0; v15 < 16; v15++) {
int64_t t_213 = ((int64_t)40 + (int64_t)v15);
float t_214 = ((float *)d_210)[(int64_t)v15];
((float *)d_209)[t_213] = t_214;
}
} else {
for (v15 = 0; v15 < 16; v15++) {
int64_t t_215 = ((int64_t)40 + (int64_t)v15);
int64_t t_216 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_216 >= (uint64_t)l_210, 0)) tn_panic(1, 16475226469, t_216, l_210);
float t_217 = ((float *)d_210)[t_216];
if (__builtin_expect((uint64_t)t_215 >= (uint64_t)l_209, 0)) tn_panic(1, 16475226469, t_215, l_209);
((float *)d_209)[t_215] = t_217;
}

}

return v3;
}
static inline uint8_t f_show_particle_draw(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, int32_t v7) {
uint8_t v8;
int32_t v9;
uint8_t v10;
uint8_t v11;
uint8_t v12;
uint8_t v13;
tn_arr * v14;
int32_t v15;
int32_t v16;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226476, t_2, v1->len);
int64_t t_3 = ((uint32_t *)v1->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)31;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226476, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
t_4 = (t_6 == INT64_C(0));
}
uint8_t t_7 = t_4;
if (!t_7) {
int64_t t_8 = (int64_t)0;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226476, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
t_7 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226476, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
t_10 = (t_12 == INT64_C(0));
}
if (t_10) {
uint8_t t_13 = 0;
tn_release(mark); tn_del_out(dr_1); return t_13;
}
int64_t t_14 = (int64_t)9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226477, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
v8 = (t_15 != INT64_C(0));
int64_t t_16 = (int64_t)1;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226478, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
if ((t_17 == INT64_C(0))) {
uint8_t t_18 = 1;
tn_release(mark); tn_del_out(dr_1); return t_18;
}
int64_t l_19 = v5->len; void *d_19 = (void *)v5->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 16, 23, l_19), 1), 1, 1.0)) {
for (v9 = 16; v9 < 23; v9++) {
float t_20 = ((float *)d_19)[(int64_t)v9];
float t_21 = ((float *)d_19)[(int64_t)v9];
if (((t_20 - t_21) != (0.0f))) {
uint8_t t_22 = 0;
tn_release(mark); tn_del_out(dr_1); return t_22;
}
}
} else {
for (v9 = 16; v9 < 23; v9++) {
int64_t t_23 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226480, t_23, l_19);
float t_24 = ((float *)d_19)[t_23];
int64_t t_25 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_19, 0)) tn_panic(1, 16475226480, t_25, l_19);
float t_26 = ((float *)d_19)[t_25];
if (((t_24 - t_26) != (0.0f))) {
uint8_t t_27 = 0;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
}

}

uint8_t t_28 = f_is_look(v6);
uint8_t t_29 = (!t_28);
if (!t_29) {
int64_t t_30 = (int64_t)22;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 16475226482, t_30, v5->len);
float t_31 = ((float *)v5->p)[t_30];
uint8_t t_32 = f__within_particle_draw(t_31, (0.0f), (1.0f));
t_29 = (!t_32);
}
if (t_29) {
uint8_t t_33 = 0;
tn_release(mark); tn_del_out(dr_1); return t_33;
}
int64_t t_34 = (int64_t)5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v6->len, 0)) tn_panic(1, 16475226483, t_34, v6->len);
float t_35 = ((float *)v6->p)[t_34];
v10 = (t_35 != (0.0f));
uint8_t t_36 = v10;
if (t_36) {
int64_t t_37 = (int64_t)22;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v5->len, 0)) tn_panic(1, 16475226484, t_37, v5->len);
float t_38 = ((float *)v5->p)[t_37];
uint8_t t_39 = (t_38 != (1.0f));
if (!t_39) {
t_39 = (v7 != 0);
}
uint8_t t_40 = t_39;
if (!t_40) {
int64_t t_41 = (int64_t)5;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226484, t_41, v1->len);
int64_t t_42 = ((uint32_t *)v1->p)[t_41];
t_40 = (t_42 == INT64_C(0));
}
t_36 = t_40;
}
uint8_t t_43 = t_36;
if (!t_43) {
uint8_t t_44 = (v7 != 0);
if (t_44) {
t_44 = v8;
}
t_43 = t_44;
}
if (t_43) {
uint8_t t_45 = 0;
tn_release(mark); tn_del_out(dr_1); return t_45;
}
uint8_t t_46 = f_needs_names(v6);
v11 = t_46;
uint8_t t_47 = v11;
if (t_47) {
int64_t t_48 = (int64_t)11;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226486, t_48, v2->len);
int64_t t_49 = ((int64_t *)v2->p)[t_48];
uint8_t t_50 = (t_49 == INT64_C(0));
if (!t_50) {
int64_t t_51 = (int64_t)12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226486, t_51, v2->len);
int64_t t_52 = ((int64_t *)v2->p)[t_51];
t_50 = (t_52 == INT64_C(0));
}
t_47 = t_50;
}
if (t_47) {
uint8_t t_53 = 0;
tn_release(mark); tn_del_out(dr_1); return t_53;
}
uint8_t t_54 = (!v8);
if (t_54) {
int32_t t_55 = v3->len;
t_54 = (t_55 > 0);
}
uint8_t t_56 = t_54;
if (t_56) {
uint8_t t_57 = f_is_made(v0, v3, v2);
t_56 = t_57;
}
v12 = t_56;
uint8_t t_58 = (!v8);
if (t_58) {
t_58 = (!v12);
}
uint8_t t_59 = t_58;
if (t_59) {
int32_t t_60 = v4->len;
t_59 = (t_60 > 0);
}
uint8_t t_61 = t_59;
if (t_61) {
uint8_t t_62 = f_is_made(v0, v4, v2);
t_61 = t_62;
}
v13 = t_61;
tn_arr * t_63;
uint8_t t_64 = v10;
switch (t_64) {
case INT64_C(1):
{
int64_t t_65 = f_fact_gpu(v0, 1);
tn_arr * t_66 = f__crystals(v5, v6, (t_65 != INT64_C(0)));
t_63 = t_66;
break;
}
default: {
tn_arr * t_67 = f__spots_particle_draw(v5, v6, (v7 != 0));
t_63 = t_67;
break;
}
}
v14 = t_63;
int32_t t_68 = v14->len;
if ((t_68 == 0)) {
uint8_t t_69 = 0;
tn_release(mark); tn_del_out(dr_1); return t_69;
}
int32_t t_70;
uint8_t t_71 = v10;
switch (t_71) {
case INT64_C(1):
{
t_70 = 37;
break;
}
default: {
t_70 = 29;
break;
}
}
v15 = t_70;
uint8_t t_72 = v12;
if (!t_72) {
t_72 = v13;
}
if (t_72) {
int64_t t_73 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)v14->len, 0)) tn_panic(1, 16475226493, t_73, v14->len);
((float *)v14->p)[t_73] = (1.0f);
}
int64_t t_74 = (int64_t)2;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226494, t_74, v2->len);
int64_t t_75 = ((int64_t *)v2->p)[t_74];
if (__builtin_expect((int32_t)t_75 != t_75, 0)) tn_panic(17, 16475226494, t_75, 4);
v16 = ((int32_t)t_75);
int32_t t_76;
uint8_t t_77 = v10;
switch (t_77) {
case INT64_C(1):
{
t_76 = 6;
break;
}
default: {
t_76 = 3;
break;
}
}
int32_t t_78;
int64_t t_79 = (int64_t)4;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)v6->len, 0)) tn_panic(1, 16475226495, t_79, v6->len);
float t_80 = ((float *)v6->p)[t_79];
uint8_t t_81 = (t_80 != (0.0f));
switch (t_81) {
case INT64_C(1):
{
t_78 = 1;
break;
}
default: {
t_78 = 0;
break;
}
}
int32_t t_82; if (__builtin_expect(__builtin_add_overflow(t_76, t_78, &t_82), 0)) tn_panic(217, 16475226495, 0, 0);
int64_t t_83 = (int64_t)t_82;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226495, t_83, v1->len);
int64_t t_84 = ((uint32_t *)v1->p)[t_83];
if (__builtin_expect((int32_t)t_84 != t_84, 0)) tn_panic(17, 16475226495, t_84, 4);
f_set_pipeline(v0, ((int32_t)t_84));
int64_t t_85 = (int64_t)0;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226496, t_85, v1->len);
int64_t t_86 = ((uint32_t *)v1->p)[t_85];
if (__builtin_expect((int32_t)t_86 != t_86, 0)) tn_panic(17, 16475226496, t_86, 4);
f_set_vertices(v0, ((int32_t)t_86), INT64_C(0));
int64_t t_87 = (int64_t)1;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v1->len, 0)) tn_panic(1, 16475226497, t_87, v1->len);
int64_t t_88 = ((uint32_t *)v1->p)[t_87];
if (__builtin_expect((int32_t)t_88 != t_88, 0)) tn_panic(17, 16475226497, t_88, 4);
f_set_indices(v0, ((int32_t)t_88), INT64_C(0));
f_set_texture(v0, 0, v16);
int32_t t_89;
uint8_t t_90 = v12;
switch (t_90) {
case INT64_C(1):
{
int32_t t_91 = f__frame_particle_draw(v0, v3);
int64_t t_92 = ((int64_t)t_91 + (int64_t)0);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16475226500, t_92, v3->len);
int64_t t_93 = ((int64_t *)v3->p)[t_92];
if (__builtin_expect((int32_t)t_93 != t_93, 0)) tn_panic(17, 16475226500, t_93, 4);
t_89 = ((int32_t)t_93);
break;
}
default: {
int32_t t_94;
uint8_t t_95 = v13;
switch (t_95) {
case INT64_C(1):
{
int32_t t_96 = f__frame_particle_draw(v0, v4);
int64_t t_97 = ((int64_t)t_96 + (int64_t)0);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226500, t_97, v4->len);
int64_t t_98 = ((int64_t *)v4->p)[t_97];
if (__builtin_expect((int32_t)t_98 != t_98, 0)) tn_panic(17, 16475226500, t_98, 4);
t_94 = ((int32_t)t_98);
break;
}
default: {
t_94 = v16;
break;
}
}
t_89 = t_94;
break;
}
}
f_set_texture(v0, 1, t_89);
int32_t t_99;
uint8_t t_100 = v11;
switch (t_100) {
case INT64_C(1):
{
int64_t t_101 = (int64_t)11;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226501, t_101, v2->len);
int64_t t_102 = ((int64_t *)v2->p)[t_101];
if (__builtin_expect((int32_t)t_102 != t_102, 0)) tn_panic(17, 16475226501, t_102, 4);
t_99 = ((int32_t)t_102);
break;
}
default: {
int32_t t_103;
uint8_t t_104 = (v7 != 0);
switch (t_104) {
case INT64_C(1):
{
t_103 = v7;
break;
}
default: {
t_103 = v16;
break;
}
}
t_99 = t_103;
break;
}
}
f_set_texture(v0, 2, t_99);
f_set_floats(v0, 0, v14);
if (v13) {
int32_t t_105 = f__frame_particle_draw(v0, v4);
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(t_105, 2, &t_106), 0)) tn_panic(217, 16475226504, 0, 0);
int64_t t_107 = (int64_t)t_106;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v4->len, 0)) tn_panic(1, 16475226504, t_107, v4->len);
int64_t t_108 = ((int64_t *)v4->p)[t_107];
if (__builtin_expect((int32_t)t_108 != t_108, 0)) tn_panic(17, 16475226504, t_108, 4);
uint8_t t_109 = f_draw_gpu(v0, ((int32_t)t_108), INT64_C(0));
if (t_109) {
uint8_t t_110 = 1;
tn_release(mark); tn_del_out(dr_1); return t_110;
}
int64_t t_111 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v14->len, 0)) tn_panic(1, 16475226505, t_111, v14->len);
((float *)v14->p)[t_111] = (0.0f);
f_set_texture(v0, 1, v16);
f_set_floats(v0, 0, v14);
}
int64_t t_112 = (int64_t)1;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v2->len, 0)) tn_panic(1, 16475226509, t_112, v2->len);
int64_t t_113 = ((int64_t *)v2->p)[t_112];
f_draw_indexed(v0, INT64_C(6), INT64_C(0), INT64_C(0), t_113);
uint8_t t_114 = 1;
tn_release(mark); tn_del_out(dr_1); return t_114;
}
static inline void f__copy_particle_pool(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__word_particle_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__number_particle_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_particle_pool(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f_error_text_particle_pool(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
static const struct { int32_t len; char d[40]; } s_3 = { 39, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,97,112,97,99,105,116,121,32,109,117,115,116,32,98,101,32,49,46,46,54,53,53,51,54,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[52]; } s_4 = { 51, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,111,109,112,117,116,101,32,117,110,115,117,112,112,111,114,116,101,100,59,32,117,115,101,32,116,104,101,32,67,80,85,32,116,119,105,110,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[66]; } s_5 = { 65, { 86,117,108,107,97,110,32,101,118,111,108,117,116,105,111,110,32,114,101,113,117,105,114,101,115,32,119,114,105,116,97,98,108,101,32,82,71,66,65,51,50,70,32,97,110,100,32,110,111,32,105,109,112,97,99,116,32,114,101,97,100,98,97,99,107,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[46]; } s_6 = { 45, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,97,114,116,105,99,108,101,32,99,111,117,110,116,32,109,117,115,116,32,98,101,32,49,46,46,54,53,53,51,54,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[38]; } s_7 = { 37, { 83,112,101,99,116,114,97,70,88,32,82,71,66,65,51,50,70,32,116,101,120,116,117,114,101,32,117,110,115,117,112,112,111,114,116,101,100,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[56]; } s_8 = { 55, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,101,101,100,115,32,109,117,115,116,32,98,101,32,102,105,110,105,116,101,32,119,105,116,104,32,118,97,108,105,100,32,108,105,102,101,116,105,109,101,115,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[48]; } s_9 = { 47, { 83,112,101,99,116,114,97,70,88,32,71,76,69,83,32,114,101,110,100,101,114,32,98,117,102,102,101,114,32,108,97,121,111,117,116,32,117,110,115,117,112,112,111,114,116,101,100,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(8):
{
static const struct { int32_t len; char d[36]; } s_10 = { 35, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,116,97,103,101,32,110,111,116,32,105,110,105,116,105,97,108,105,122,101,100,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(9):
{
static const struct { int32_t len; char d[56]; } s_11 = { 55, { 71,80,85,32,105,109,112,97,99,116,32,102,101,101,100,98,97,99,107,32,119,97,115,32,110,111,116,32,97,108,108,111,99,97,116,101,100,32,97,116,32,105,110,105,116,105,97,108,105,122,97,116,105,111,110,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(10):
{
static const struct { int32_t len; char d[43]; } s_12 = { 42, { 83,112,101,99,116,114,97,70,88,32,105,110,118,97,108,105,100,32,71,80,85,32,101,118,111,108,117,116,105,111,110,32,112,97,114,97,109,101,116,101,114,115,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[56]; } s_13 = { 55, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,105,100,101,110,116,105,116,121,32,117,112,100,97,116,101,32,114,101,113,117,105,114,101,115,32,97,32,115,97,102,101,32,112,111,105,110,116,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(12):
{
static const struct { int32_t len; char d[49]; } s_14 = { 48, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,108,111,116,32,119,114,105,116,101,115,32,99,97,110,110,111,116,32,98,101,32,117,112,108,111,97,100,101,100,32,121,101,116,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(13):
{
static const struct { int32_t len; char d[61]; } s_15 = { 60, { 83,112,101,99,116,114,97,70,88,32,99,111,109,112,117,116,101,32,109,117,115,116,32,114,117,110,32,105,110,115,105,100,101,32,102,114,97,109,101,44,32,111,117,116,115,105,100,101,32,114,101,110,100,101,114,32,112,97,115,115,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
case INT64_C(21):
{
static const struct { int32_t len; char d[55]; } s_16 = { 54, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,105,100,101,110,116,105,116,121,32,116,101,120,116,117,114,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_16);
break;
}
case INT64_C(22):
{
static const struct { int32_t len; char d[47]; } s_17 = { 46, { 83,112,101,99,116,114,97,70,88,32,67,80,85,32,116,119,105,110,32,116,101,120,116,117,114,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_17);
break;
}
case INT64_C(23):
{
static const struct { int32_t len; char d[49]; } s_18 = { 48, { 83,112,101,99,116,114,97,70,88,32,71,76,69,83,32,114,101,110,100,101,114,32,98,117,102,102,101,114,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_18);
break;
}
case INT64_C(24):
{
static const struct { int32_t len; char d[49]; } s_19 = { 48, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,98,117,102,102,101,114,47,116,101,120,116,117,114,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_19);
break;
}
case INT64_C(25):
{
static const struct { int32_t len; char d[43]; } s_20 = { 42, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,105,100,101,110,116,105,116,121,32,117,112,108,111,97,100,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_20);
break;
}
case INT64_C(26):
{
static const struct { int32_t len; char d[38]; } s_21 = { 37, { 83,112,101,99,116,114,97,70,88,32,101,118,111,108,117,116,105,111,110,32,100,105,115,112,97,116,99,104,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_21);
break;
}
case INT64_C(27):
{
static const struct { int32_t len; char d[38]; } s_22 = { 37, { 83,112,101,99,116,114,97,70,88,32,71,76,69,83,32,112,111,115,105,116,105,111,110,32,99,111,112,121,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_22);
break;
}
case INT64_C(28):
{
static const struct { int32_t len; char d[44]; } s_23 = { 43, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,116,119,105,110,32,112,117,98,108,105,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_23);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_24 = { 0, { 0 } };
t_1 = ((tn_str *)&s_24);
break;
}
}
return t_1;
}
static inline int32_t f_rows_of_particle_pool(int64_t v0) {
int64_t t_1 = ((v0 + INT64_C(256)) - INT64_C(1));
int64_t t_2 = INT64_C(256);
int64_t t_3 = (t_1 / t_2);
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16492003447, t_3, 4);
return ((int32_t)t_3);
}
static inline int64_t f_bytes_particle_pool(tn_arr * v0) {
int64_t v1;
int64_t v2;
int64_t t_1 = (int64_t)31;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003451, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
if ((t_2 == INT64_C(0))) {
return INT64_C(0);
}
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003452, t_3, v0->len);
int64_t t_4 = ((int64_t *)v0->p)[t_3];
int32_t t_5 = f_rows_of_particle_pool(t_4);
v1 = (((int64_t)INT64_C(256)) * ((int64_t)t_5));
int64_t t_6;
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003453, t_7, v0->len);
int64_t t_8 = ((int64_t *)v0->p)[t_7];
uint8_t t_9 = (t_8 != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
t_6 = (v1 * INT64_C(4));
break;
}
default: {
t_6 = INT64_C(0);
break;
}
}
v2 = t_6;
int64_t t_10 = (int64_t)9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003454, t_10, v0->len);
int64_t t_11 = ((int64_t *)v0->p)[t_10];
if ((t_11 != INT64_C(0))) {
return (((INT64_C(3) * v1) * INT64_C(16)) + v2);
}
int64_t t_12;
int64_t t_13 = (int64_t)6;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003455, t_13, v0->len);
int64_t t_14 = ((int64_t *)v0->p)[t_13];
uint8_t t_15 = (t_14 != INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
t_12 = (v1 * INT64_C(16));
break;
}
default: {
t_12 = INT64_C(0);
break;
}
}
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003455, t_16, v0->len);
int64_t t_17 = ((int64_t *)v0->p)[t_16];
int64_t t_18;
int64_t t_19 = (int64_t)10;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003455, t_19, v0->len);
int64_t t_20 = ((int64_t *)v0->p)[t_19];
uint8_t t_21 = (t_20 != INT64_C(0));
switch (t_21) {
case INT64_C(1):
{
int64_t t_22 = (int64_t)0;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003455, t_22, v0->len);
int64_t t_23 = ((int64_t *)v0->p)[t_22];
t_18 = t_23;
break;
}
default: {
t_18 = INT64_C(1);
break;
}
}
return ((v2 + t_12) + ((((INT64_C(2) * t_17) + t_18) + v1) * INT64_C(16)));
}
static inline uint8_t f__is_finite_particle_pool(S_vec4 v0) {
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
uint8_t t_9 = t_6;
if (t_9) {
float t_10 = v0.f3;
float t_11 = v0.f3;
t_9 = ((t_10 - t_11) == (0.0f));
}
return t_9;
}
static inline uint8_t f__is_seed(S_vec4 v0, S_vec4 v1) {
uint8_t t_1 = f__is_finite_particle_pool(v0);
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = f__is_finite_particle_pool(v1);
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
float t_5 = v0.f3;
t_4 = (t_5 >= (0.0f));
}
uint8_t t_6 = t_4;
if (t_6) {
float t_7 = v1.f3;
t_6 = (t_7 >= (0.0f));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v0.f3;
float t_10 = v1.f3;
t_8 = (t_9 <= t_10);
}
return t_8;
}
static inline uint8_t f__fail_particle_pool(S_particle_pool_Pool * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)19;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16492003464, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = ((int64_t)v1);
return 0;
}
static inline int64_t f__born_particle_pool(S_particle_pool_Pool * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)14;
int64_t t_3;
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)14;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16492003469, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
uint8_t t_7 = ((t_6 & INT64_C(4294967295)) == INT64_C(4294967295));
switch (t_7) {
case INT64_C(1):
{
t_3 = INT64_C(1);
break;
}
default: {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)14;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16492003469, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
t_3 = (t_10 + INT64_C(1));
break;
}
}
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16492003469, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = t_3;
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)14;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16492003470, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
int64_t t_14 = f_shader_cvt_u32_i64(((tn_i128)t_13));
return t_14;
}
static inline int32_t f_refusal_particle_pool(S_gpu_Gpu * v0, int64_t v1, uint8_t v2, uint8_t v3) {
uint8_t t_1 = (!v3);
if (t_1) {
uint8_t t_2 = f_can_gpu(v0, 0);
t_1 = (!t_2);
}
if (t_1) {
return 2;
}
uint8_t t_3 = (!v3);
if (t_3) {
int64_t t_4 = f_fact_gpu(v0, 0);
t_3 = (t_4 == INT64_C(3));
}
uint8_t t_5 = t_3;
if (t_5) {
uint8_t t_6 = v2;
if (!t_6) {
uint8_t t_7 = f_can_with(v0, 12, 3, 1);
t_6 = (!t_7);
}
t_5 = t_6;
}
if (t_5) {
return 3;
}
uint8_t t_8 = (v1 < INT64_C(1));
if (!t_8) {
t_8 = (v1 > INT64_C(65536));
}
if (t_8) {
return 4;
}
int32_t t_9;
uint8_t t_10 = f_can_with(v0, 10, 3, 0);
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = 0;
break;
}
default: {
t_9 = 5;
break;
}
}
return t_9;
}
static S_particle_pool_Pool * f_pool_particle_pool(S_gpu_Gpu * v0, S_particle_pool_PoolWish * v1, void * v2, uint8_t v3) {
int32_t v4;
int32_t v5;
S_particle_pool_Pool * v6;
tn_arr * v7;
int32_t v8;
int32_t t_1 = v1->f0;
v4 = t_1;
int32_t t_2 = f_rows_of_particle_pool(((int64_t)v4));
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(256, t_2, &t_3), 0)) tn_panic(217, 16492003486, 0, 0);
v5 = t_3;
tn_arr * t_4 = tn_del_arr_fill(32, &(int64_t){ INT64_C(0) }, 8, 5162, 16492003488);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_5), 0)) tn_panic(217, 16492003488, 0, 0);
tn_arr * t_6 = tn_del_arr_fill(t_5, &(float){ (0.0f) }, 4, 5161, 16492003488);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_7), 0)) tn_panic(217, 16492003488, 0, 0);
tn_arr * t_8 = tn_del_arr_fill(t_7, &(float){ (0.0f) }, 4, 5161, 16492003488);
int32_t t_9;
uint8_t t_10 = v1->f4;
uint8_t t_11 = t_10;
switch (t_11) {
case INT64_C(1):
{
t_9 = v4;
break;
}
default: {
t_9 = 0;
break;
}
}
tn_arr * t_12 = tn_arr_fill(t_9, &(uint32_t){ INT64_C(0) }, 4, 16492003489);
int32_t t_13;
uint8_t t_14 = v1->f4;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = v4;
break;
}
default: {
t_13 = 0;
break;
}
}
tn_arr * t_16 = tn_del_arr_fill(t_13, &(float){ (0.0f) }, 4, 5161, 16492003489);
int32_t t_17;
uint8_t t_18 = v1->f4;
uint8_t t_19 = t_18;
switch (t_19) {
case INT64_C(1):
{
t_17 = v4;
break;
}
default: {
t_17 = 0;
break;
}
}
tn_arr * t_20 = tn_del_arr_fill(t_17, &(float){ (0.0f) }, 4, 5161, 16492003489);
int32_t t_21;
uint8_t t_22 = v1->f4;
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
t_21 = v4;
break;
}
default: {
t_21 = 0;
break;
}
}
tn_arr * t_24 = tn_del_arr_fill(t_21, &(int32_t){ 0 }, 4, 5158, 16492003489);
int32_t t_25;
uint8_t t_26 = v1->f2;
uint8_t t_27 = t_26;
switch (t_27) {
case INT64_C(1):
{
t_25 = 0;
break;
}
default: {
t_25 = v4;
break;
}
}
tn_arr * t_28 = tn_del_arr_fill(t_25, &(int32_t){ 0 }, 4, 5158, 16492003490);
int32_t t_29;
uint8_t t_30 = v1->f2;
uint8_t t_31 = t_30;
switch (t_31) {
case INT64_C(1):
{
t_29 = 0;
break;
}
default: {
t_29 = v4;
break;
}
}
tn_arr * t_32 = tn_del_arr_fill(t_29, &(uint8_t){ 0 }, 1, 5153, 16492003490);
int32_t t_33;
uint8_t t_34 = v1->f3;
uint8_t t_35 = t_34;
switch (t_35) {
case INT64_C(1):
{
t_33 = v5;
break;
}
default: {
t_33 = 0;
break;
}
}
tn_arr * t_36 = tn_arr_fill(t_33, &(uint32_t){ INT64_C(0) }, 4, 16492003490);
int32_t t_37;
uint8_t t_38 = v1->f3;
uint8_t t_39 = t_38;
if (t_39) {
uint8_t t_40 = v1->f2;
t_39 = t_40;
}
uint8_t t_41 = t_39;
switch (t_41) {
case INT64_C(1):
{
t_37 = v5;
break;
}
default: {
t_37 = 0;
break;
}
}
tn_arr * t_42 = tn_arr_fill(t_37, &(uint32_t){ INT64_C(0) }, 4, 16492003490);
int32_t t_43;
uint8_t t_44 = v1->f2;
uint8_t t_45 = t_44;
switch (t_45) {
case INT64_C(1):
{
t_43 = v4;
break;
}
default: {
t_43 = 0;
break;
}
}
tn_arr * t_46 = tn_arr_fill(t_43, &(uint32_t){ INT64_C(0) }, 4, 16492003491);
int32_t t_47;
uint8_t t_48 = v1->f2;
uint8_t t_49 = t_48;
if (t_49) {
uint8_t t_50 = v1->f1;
t_49 = t_50;
}
uint8_t t_51 = t_49;
switch (t_51) {
case INT64_C(1):
{
t_47 = 512;
break;
}
default: {
t_47 = 0;
break;
}
}
tn_arr * t_52 = tn_arr_fill(t_47, &(uint32_t){ INT64_C(0) }, 4, 16492003491);
int32_t t_53;
uint8_t t_54 = v1->f2;
uint8_t t_55 = t_54;
if (t_55) {
uint8_t t_56 = v1->f1;
t_55 = t_56;
}
uint8_t t_57 = t_55;
switch (t_57) {
case INT64_C(1):
{
t_53 = (512 * 4);
break;
}
default: {
t_53 = 0;
break;
}
}
tn_arr * t_58 = tn_arr_fill(t_53, &(uint32_t){ INT64_C(0) }, 4, 16492003491);
int32_t t_59;
uint8_t t_60 = v1->f2;
uint8_t t_61 = t_60;
switch (t_61) {
case INT64_C(1):
{
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(v5, 4, &t_62), 0)) tn_panic(217, 16492003492, 0, 0);
t_59 = t_62;
break;
}
default: {
t_59 = 0;
break;
}
}
tn_arr * t_63 = tn_del_arr_fill(t_59, &(float){ (0.0f) }, 4, 5161, 16492003492);
int32_t t_64;
uint8_t t_65 = v1->f3;
uint8_t t_66 = t_65;
if (t_66) {
uint8_t t_67 = v1->f2;
t_66 = t_67;
}
uint8_t t_68 = t_66;
switch (t_68) {
case INT64_C(1):
{
int32_t t_69; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_69), 0)) tn_panic(217, 16492003492, 0, 0);
t_64 = t_69;
break;
}
default: {
t_64 = 0;
break;
}
}
tn_arr * t_70 = tn_del_arr_fill(t_64, &(float){ (0.0f) }, 4, 5161, 16492003492);
int32_t t_71;
uint8_t t_72 = v1->f3;
uint8_t t_73 = t_72;
if (t_73) {
uint8_t t_74 = v1->f2;
t_73 = t_74;
}
uint8_t t_75 = t_73;
switch (t_75) {
case INT64_C(1):
{
int32_t t_76; if (__builtin_expect(__builtin_mul_overflow(v4, 4, &t_76), 0)) tn_panic(217, 16492003492, 0, 0);
t_71 = t_76;
break;
}
default: {
t_71 = 0;
break;
}
}
tn_arr * t_77 = tn_del_arr_fill(t_71, &(float){ (0.0f) }, 4, 5161, 16492003492);
tn_arr * t_78 = tn_del_arr_fill(3, &(int32_t){ 0 }, 4, 5158, 16492003493);
tn_arr * t_79 = tn_del_arr_fill(10, &(float){ (0.0f) }, 4, 5161, 16492003493);
tn_arr * t_80 = tn_arr_fill(12, &(uint32_t){ INT64_C(0) }, 4, 16492003493);
S_vectors_Vec t_81 = f_up_vectors((0.0f));
S_vectors_Vec t_82 = f_up_vectors((0.0f));
S_particle_pool_Pool * t_83 = tn_alloc(sizeof(S_particle_pool_Pool));
t_83->f0 = t_4;
t_83->f1 = t_6;
t_83->f2 = t_8;
t_83->f3 = t_12;
t_83->f4 = t_16;
t_83->f5 = t_20;
t_83->f6 = t_24;
t_83->f7 = t_28;
t_83->f8 = t_32;
t_83->f9 = t_36;
t_83->f10 = t_42;
t_83->f11 = t_46;
t_83->f12 = t_52;
t_83->f13 = t_58;
t_83->f14 = t_63;
t_83->f15 = t_70;
t_83->f16 = t_77;
t_83->f17 = t_78;
t_83->f18 = t_79;
t_83->f19 = t_80;
t_83->f20 = t_81;
t_83->f21 = t_82;
v6 = t_83;
tn_arr * t_84 = v6->f0;
v7 = t_84;
int64_t t_85 = (int64_t)27;
tn_arr * t_86 = v6->f3;
void * t_87 = f__word_particle_pool(t_86, INT64_C(0));
int64_t t_88 = f_address_gpu(t_87);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003496, t_85, v7->len);
((int64_t *)v7->p)[t_85] = t_88;
int64_t t_89 = (int64_t)28;
tn_arr * t_90 = v6->f1;
void * t_91 = f__number_particle_pool(t_90, INT64_C(0));
int64_t t_92 = f_address_gpu(t_91);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003497, t_89, v7->len);
((int64_t *)v7->p)[t_89] = t_92;
int64_t t_93 = (int64_t)29;
tn_arr * t_94 = v6->f2;
void * t_95 = f__number_particle_pool(t_94, INT64_C(0));
int64_t t_96 = f_address_gpu(t_95);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003498, t_93, v7->len);
((int64_t *)v7->p)[t_93] = t_96;
int64_t t_97 = (int64_t)30;
tn_arr * t_98 = v6->f13;
void * t_99 = f__word_particle_pool(t_98, INT64_C(0));
int64_t t_100 = f_address_gpu(t_99);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003499, t_97, v7->len);
((int64_t *)v7->p)[t_97] = t_100;
int64_t t_101 = (int64_t)22;
int64_t t_102 = v1->f7;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003500, t_101, v7->len);
((int64_t *)v7->p)[t_101] = t_102;
tn_arr * t_103 = v6->f6;
int32_t t_104 = t_103->len;
int32_t t_105 = t_104;
tn_arr *r_106 = v6->f6; int64_t l_106 = r_106 ? r_106->len : 0; void *d_106 = r_106 ? r_106->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_105, l_106), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_105; v8++) {
int64_t t_107 = (int64_t)v8;
int32_t t_108; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_108), 0)) tn_panic(217, 16492003501, 0, 0);
int32_t t_109; if (__builtin_expect(__builtin_sub_overflow(t_108, v8, &t_109), 0)) tn_panic(217, 16492003501, 0, 0);
((int32_t *)d_106)[t_107] = t_109;
}
} else {
for (v8 = 0; v8 < t_105; v8++) {
tn_arr * t_110 = v6->f6;
int64_t t_111 = (int64_t)v8;
int32_t t_112; if (__builtin_expect(__builtin_sub_overflow(v4, 1, &t_112), 0)) tn_panic(217, 16492003501, 0, 0);
int32_t t_113; if (__builtin_expect(__builtin_sub_overflow(t_112, v8, &t_113), 0)) tn_panic(217, 16492003501, 0, 0);
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)t_110->len, 0)) tn_panic(1, 16492003501, t_111, t_110->len);
((int32_t *)t_110->p)[t_111] = t_113;
}

}

int64_t t_114 = (int64_t)21;
tn_arr * t_115 = v6->f6;
int32_t t_116 = t_115->len;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003502, t_114, v7->len);
((int64_t *)v7->p)[t_114] = ((int64_t)t_116);
uint8_t t_117 = v3;
if (t_117) {
uint8_t t_118 = f__plant_particle_pool(v6, v2);
t_117 = (!t_118);
}
if (t_117) {
return v6;
}
int64_t t_119 = (int64_t)0;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003504, t_119, v7->len);
((int64_t *)v7->p)[t_119] = ((int64_t)v4);
int64_t t_120 = (int64_t)10;
uint8_t t_121 = v1->f1;
int64_t t_122 = f_yes_gpu(t_121);
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003505, t_120, v7->len);
((int64_t *)v7->p)[t_120] = t_122;
int64_t t_123 = (int64_t)9;
uint8_t t_124 = v1->f2;
int64_t t_125 = f_yes_gpu(t_124);
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003506, t_123, v7->len);
((int64_t *)v7->p)[t_123] = t_125;
uint8_t t_126 = f__allocate_particle_pool(v0, v6, v1);
if (t_126) {
int64_t t_127 = (int64_t)31;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v7->len, 0)) tn_panic(1, 16492003507, t_127, v7->len);
((int64_t *)v7->p)[t_127] = INT64_C(1);
} else {
f_close_particle_pool(v0, v6);
}
return v6;
}
static void f__put_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3) {
int32_t v4;
int64_t t_1 = v1;
int64_t t_2 = 4;
int64_t t_3 = t_1 * t_2;
int64_t t_4 = INT64_C(0) + t_3;
tn_arr *r_5 = v0->f1; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
int64_t t_6 = v1;
int64_t t_7 = 4;
int64_t t_8 = t_6 * t_7;
int64_t t_9 = INT64_C(0) + t_8;
tn_arr *r_10 = v0->f2; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_3 == (int32_t)t_3 && tn_fits_int(t_4, 0, 3) && tn_fits(t_4, 0, 3, l_5) && t_8 == (int32_t)t_8 && tn_fits_int(t_9, 0, 3) && tn_fits(t_9, 0, 3, l_10), 1), 1, 1.0)) {
for (v4 = 0; v4 < 3; v4++) {
int64_t t_11 = (((int64_t)v1 * (int64_t)4) + (int64_t)v4);
static const struct { int32_t len; char d[5]; } s_12 = { 4, { 0,1,2,3,0 } };
int64_t t_13 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)((tn_str *)&s_12)->len, 0)) tn_panic(1, 16492003513, t_13, ((tn_str *)&s_12)->len);
int32_t t_14 = (uint8_t)((tn_str *)&s_12)->d[t_13];
float t_15 = f_shader_at_vec4(v2, t_14);
((float *)d_5)[t_11] = t_15;
int64_t t_16 = (((int64_t)v1 * (int64_t)4) + (int64_t)v4);
static const struct { int32_t len; char d[5]; } s_17 = { 4, { 0,1,2,3,0 } };
int64_t t_18 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)((tn_str *)&s_17)->len, 0)) tn_panic(1, 16492003514, t_18, ((tn_str *)&s_17)->len);
int32_t t_19 = (uint8_t)((tn_str *)&s_17)->d[t_18];
float t_20 = f_shader_at_vec4(v3, t_19);
((float *)d_10)[t_16] = t_20;
}
} else {
for (v4 = 0; v4 < 3; v4++) {
tn_arr * t_21 = v0->f1;
int32_t t_22; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_22), 0)) tn_panic(217, 16492003513, 0, 0);
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(t_22, v4, &t_23), 0)) tn_panic(217, 16492003513, 0, 0);
int64_t t_24 = (int64_t)t_23;
static const struct { int32_t len; char d[5]; } s_25 = { 4, { 0,1,2,3,0 } };
int64_t t_26 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)((tn_str *)&s_25)->len, 0)) tn_panic(1, 16492003513, t_26, ((tn_str *)&s_25)->len);
int32_t t_27 = (uint8_t)((tn_str *)&s_25)->d[t_26];
float t_28 = f_shader_at_vec4(v2, t_27);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16492003513, t_24, t_21->len);
((float *)t_21->p)[t_24] = t_28;
tn_arr * t_29 = v0->f2;
int32_t t_30; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_30), 0)) tn_panic(217, 16492003514, 0, 0);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_30, v4, &t_31), 0)) tn_panic(217, 16492003514, 0, 0);
int64_t t_32 = (int64_t)t_31;
static const struct { int32_t len; char d[5]; } s_33 = { 4, { 0,1,2,3,0 } };
int64_t t_34 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)((tn_str *)&s_33)->len, 0)) tn_panic(1, 16492003514, t_34, ((tn_str *)&s_33)->len);
int32_t t_35 = (uint8_t)((tn_str *)&s_33)->d[t_34];
float t_36 = f_shader_at_vec4(v3, t_35);
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16492003514, t_32, t_29->len);
((float *)t_29->p)[t_32] = t_36;
}

}

tn_arr * t_37 = v0->f1;
int32_t t_38; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_38), 0)) tn_panic(217, 16492003516, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, 3, &t_39), 0)) tn_panic(217, 16492003516, 0, 0);
int64_t t_40 = (int64_t)t_39;
float t_41 = v2.f3;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16492003516, t_40, t_37->len);
((float *)t_37->p)[t_40] = t_41;
tn_arr * t_42 = v0->f2;
int32_t t_43; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_43), 0)) tn_panic(217, 16492003517, 0, 0);
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(t_43, 3, &t_44), 0)) tn_panic(217, 16492003517, 0, 0);
int64_t t_45 = (int64_t)t_44;
float t_46 = v3.f3;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)t_42->len, 0)) tn_panic(1, 16492003517, t_45, t_42->len);
((float *)t_42->p)[t_45] = t_46;
}
static inline uint8_t f__plant_particle_pool(S_particle_pool_Pool * v0, void * v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
S_vec4 v6;
S_vec4 v7;
tn_arr * t_1 = v0->f1;
int32_t t_2 = t_1->len;
v2 = (t_2 / 4);
int32_t t_3; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_3), 0)) tn_panic(217, 16492003522, 0, 0);
tn_arr * t_4 = tn_del_arr_fill(t_3, &(float){ (0.0f) }, 4, 5161, 16492003522);
v3 = t_4;
void * t_5 = f__number_particle_pool(v3, INT64_C(0));
int32_t t_6 = v3->len;
f__copy_particle_pool(t_5, v1, (INT64_C(4) * ((int64_t)((int64_t)t_6))));
int32_t t_7 = v2;
int64_t l_8 = v3->len; void *d_8 = (void *)v3->p;
{
for (v4 = 0; v4 < t_7; v4++) {
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v4, 8, &t_9), 0)) tn_panic(217, 16492003525, 0, 0);
v5 = t_9;
int64_t t_10 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003526, t_10, l_8);
float t_11 = ((float *)d_8)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_12), 0)) tn_panic(217, 16492003526, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003526, t_13, l_8);
float t_14 = ((float *)d_8)[t_13];
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_15), 0)) tn_panic(217, 16492003526, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003526, t_16, l_8);
float t_17 = ((float *)d_8)[t_16];
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v5, 6, &t_18), 0)) tn_panic(217, 16492003526, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003526, t_19, l_8);
float t_20 = ((float *)d_8)[t_19];
S_vec4 t_21 = f_shader_new_vec4_float_float_float_float(t_11, t_14, t_17, t_20);
v6 = t_21;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v5, 3, &t_22), 0)) tn_panic(217, 16492003527, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003527, t_23, l_8);
float t_24 = ((float *)d_8)[t_23];
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v5, 4, &t_25), 0)) tn_panic(217, 16492003527, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003527, t_26, l_8);
float t_27 = ((float *)d_8)[t_26];
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v5, 5, &t_28), 0)) tn_panic(217, 16492003527, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003527, t_29, l_8);
float t_30 = ((float *)d_8)[t_29];
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v5, 7, &t_31), 0)) tn_panic(217, 16492003527, 0, 0);
int64_t t_32 = (int64_t)t_31;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_8, 0)) tn_panic(1, 16492003527, t_32, l_8);
float t_33 = ((float *)d_8)[t_32];
S_vec4 t_34 = f_shader_new_vec4_float_float_float_float(t_24, t_27, t_30, t_33);
v7 = t_34;
uint8_t t_35 = f__is_seed(v6, v7);
if ((!t_35)) {
uint8_t t_36 = f__fail_particle_pool(v0, 6);
return t_36;
}
f__put_particle_pool(v0, v4, v6, v7);
}

}

return 1;
}
static inline uint8_t f__allocate_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, S_particle_pool_PoolWish * v2) {
tn_arr * v3;
int32_t v4;
int32_t v5;
int64_t v6;
int32_t v7;
int32_t v8;
int64_t v9;
uint8_t v10;
int32_t v11;
tn_arr * t_1 = v1->f0;
v3 = t_1;
int32_t t_2 = v2->f0;
v4 = t_2;
int32_t t_3 = f_rows_of_particle_pool(((int64_t)v4));
v5 = t_3;
v6 = (((int64_t)INT64_C(256)) * ((int64_t)v5));
uint8_t t_4 = v2->f3;
if (t_4) {
int32_t t_5 = v4;
int64_t t_6 = INT64_C(0) * 4;
int64_t t_7 = 3;
int64_t t_8 = t_6 + t_7;
int64_t t_9 = INT64_C(0) * 4;
int64_t t_10 = 3;
int64_t t_11 = t_9 + t_10;
{
for (v7 = 0; v7 < t_5; v7++) {
tn_arr * t_12 = v1->f2;
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_13), 0)) tn_panic(217, 16492003541, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 3, &t_14), 0)) tn_panic(217, 16492003541, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16492003541, t_15, t_12->len);
float t_16 = ((float *)t_12->p)[t_15];
tn_arr * t_17 = v1->f1;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_18), 0)) tn_panic(217, 16492003541, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 3, &t_19), 0)) tn_panic(217, 16492003541, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16492003541, t_20, t_17->len);
float t_21 = ((float *)t_17->p)[t_20];
if (((uint8_t)tn_lt_f32(t_21, t_16))) {
tn_arr * t_22 = v1->f9;
int64_t t_23 = (int64_t)v7;
int64_t t_24 = f__born_particle_pool(v1);
if (__builtin_expect((uint32_t)t_24 != t_24, 0)) tn_panic(17, 16492003541, t_24, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16492003541, t_23, t_22->len);
((uint32_t *)t_22->p)[t_23] = t_24;
}
}

}

int64_t t_25 = (int64_t)11;
static const struct { int32_t len; char d[33]; } s_26 = { 32, { 83,112,101,99,116,114,97,70,88,32,99,114,121,115,116,97,108,32,98,105,114,116,104,32,105,100,101,110,116,105,116,121,0 } };
S_gpu_draw_TextureDesc * t_27 = f_texture_desc(256, v5, 0, 0, ((tn_str *)&s_26));
tn_arr * t_28 = v1->f9;
void * t_29 = f__word_particle_pool(t_28, INT64_C(0));
int32_t t_30 = f_create_texture_at(v0, t_27, t_29, (v6 * INT64_C(4)));
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003543, t_25, v3->len);
((int64_t *)v3->p)[t_25] = ((int64_t)t_30);
int64_t t_31 = (int64_t)11;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003544, t_31, v3->len);
int64_t t_32 = ((int64_t *)v3->p)[t_31];
if ((t_32 == INT64_C(0))) {
uint8_t t_33 = f__fail_particle_pool(v1, 21);
return t_33;
}
int64_t t_34 = (int64_t)13;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003545, t_34, v3->len);
((int64_t *)v3->p)[t_34] = INT64_C(1);
}
uint8_t t_35 = v2->f2;
if (t_35) {
char *m_36 = tn_mark();
int64_t dr_37 = tn_del_in();
{
for (v8 = 0; v8 < 3; v8++) { tn_release(m_36); tn_del_round(dr_37);
tn_arr * t_38 = v1->f17;
int64_t t_39 = (int64_t)v8;
static const struct { int32_t len; char d[36]; } s_40 = { 35, { 83,112,101,99,116,114,97,70,88,32,67,80,85,32,116,119,105,110,32,112,111,115,105,116,105,111,110,32,116,101,120,116,117,114,101,0 } };
S_gpu_draw_TextureDesc * t_41 = f_texture_desc(256, v5, 3, 0, ((tn_str *)&s_40));
tn_arr * t_42 = v1->f14;
void * t_43 = f__number_particle_pool(t_42, INT64_C(0));
int32_t t_44 = f_create_texture_at(v0, t_41, t_43, (v6 * INT64_C(16)));
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16492003549, t_39, t_38->len);
((int32_t *)t_38->p)[t_39] = t_44;
tn_arr * t_45 = v1->f17;
int64_t t_46 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16492003550, t_46, t_45->len);
int32_t t_47 = ((int32_t *)t_45->p)[t_46];
if ((t_47 == 0)) {
uint8_t t_48 = f__fail_particle_pool(v1, 22);
uint8_t t_49 = t_48;
tn_del_out(dr_37);
return t_49;
}
}
tn_release(m_36); tn_del_round(dr_37);
}
 tn_del_out(dr_37);
int64_t t_50 = (int64_t)2;
tn_arr * t_51 = v1->f17;
int64_t t_52 = (int64_t)0;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16492003552, t_52, t_51->len);
int32_t t_53 = ((int32_t *)t_51->p)[t_52];
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003552, t_50, v3->len);
((int64_t *)v3->p)[t_50] = ((int64_t)t_53);
return 1;
}
int64_t t_54 = f_fact_gpu(v0, 0);
v9 = t_54;
v10 = (v9 == INT64_C(1));
int64_t t_55 = (int64_t)8;
uint8_t t_56 = v10;
if (!t_56) {
int32_t t_57 = v2->f6;
t_56 = (t_57 == 0);
}
int64_t t_58 = f_yes_gpu(t_56);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003557, t_55, v3->len);
((int64_t *)v3->p)[t_55] = t_58;
int64_t t_59 = (int64_t)7;
int64_t t_60;
int64_t t_61 = (int64_t)8;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003558, t_61, v3->len);
int64_t t_62 = ((int64_t *)v3->p)[t_61];
uint8_t t_63 = (t_62 == INT64_C(0));
switch (t_63) {
case INT64_C(1):
{
int32_t t_64 = v2->f6;
t_60 = ((int64_t)t_64);
break;
}
default: {
void * t_65 = v2->f5;
tn_str * t_66;
uint8_t t_67 = v10;
switch (t_67) {
case INT64_C(1):
{
static const struct { int32_t len; char d[31]; } s_68 = { 30, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,101,118,111,108,117,116,105,111,110,32,40,71,76,69,83,41,0 } };
t_66 = ((tn_str *)&s_68);
break;
}
default: {
static const struct { int32_t len; char d[24]; } s_69 = { 23, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,101,118,111,108,117,116,105,111,110,0 } };
t_66 = ((tn_str *)&s_69);
break;
}
}
int32_t t_70 = f_create_kernel(v0, t_65, 0, t_66);
t_60 = ((int64_t)t_70);
break;
}
}
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003558, t_59, v3->len);
((int64_t *)v3->p)[t_59] = t_60;
int64_t t_71 = (int64_t)7;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003559, t_71, v3->len);
int64_t t_72 = ((int64_t *)v3->p)[t_71];
if ((t_72 == INT64_C(0))) {
uint8_t t_73 = f__fail_particle_pool(v1, 20);
return t_73;
}
int32_t t_74;
uint8_t t_75 = (v9 == INT64_C(3));
switch (t_75) {
case INT64_C(1):
{
t_74 = 0;
break;
}
default: {
t_74 = 1;
break;
}
}
v11 = t_74;
int64_t t_76 = (int64_t)3;
tn_arr * t_77 = v1->f1;
void * t_78 = f__number_particle_pool(t_77, INT64_C(0));
static const struct { int32_t len; char d[20]; } s_79 = { 19, { 83,112,101,99,116,114,97,70,88,32,112,111,115,105,116,105,111,110,115,0 } };
int32_t t_80 = f_create_buffer_at(v0, 2, t_78, (((int64_t)((int64_t)v4)) * INT64_C(16)), v11, ((tn_str *)&s_79));
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003561, t_76, v3->len);
((int64_t *)v3->p)[t_76] = ((int64_t)t_80);
int64_t t_81 = (int64_t)4;
tn_arr * t_82 = v1->f2;
void * t_83 = f__number_particle_pool(t_82, INT64_C(0));
static const struct { int32_t len; char d[21]; } s_84 = { 20, { 83,112,101,99,116,114,97,70,88,32,118,101,108,111,99,105,116,105,101,115,0 } };
int32_t t_85 = f_create_buffer_at(v0, 2, t_83, (((int64_t)((int64_t)v4)) * INT64_C(16)), v11, ((tn_str *)&s_84));
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003562, t_81, v3->len);
((int64_t *)v3->p)[t_81] = ((int64_t)t_85);
int64_t t_86 = (int64_t)5;
int64_t t_87;
uint8_t t_88 = v2->f1;
uint8_t t_89 = t_88;
switch (t_89) {
case INT64_C(1):
{
t_87 = ((int64_t)v4);
break;
}
default: {
t_87 = INT64_C(1);
break;
}
}
static const struct { int32_t len; char d[24]; } s_90 = { 23, { 83,112,101,99,116,114,97,70,88,32,105,109,112,97,99,116,32,101,118,101,110,116,115,0 } };
int32_t t_91 = f_create_buffer(v0, 2, (((int64_t)t_87) * INT64_C(16)), 0, ((tn_str *)&s_90));
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003564, t_86, v3->len);
((int64_t *)v3->p)[t_86] = ((int64_t)t_91);
int64_t t_92 = (int64_t)2;
int32_t t_93;
uint8_t t_94 = v10;
switch (t_94) {
case INT64_C(1):
{
t_93 = 0;
break;
}
default: {
t_93 = 32;
break;
}
}
static const struct { int32_t len; char d[31]; } s_95 = { 30, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,111,115,105,116,105,111,110,32,116,101,120,116,117,114,101,0 } };
S_gpu_draw_TextureDesc * t_96 = f_texture_desc(256, v5, 3, t_93, ((tn_str *)&s_95));
tn_arr * t_97 = tn_del_arr_new(0, 0, 1, 5153, 16492003565);
int32_t t_98 = f_create_texture(v0, t_96, t_97);
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003565, t_92, v3->len);
((int64_t *)v3->p)[t_92] = ((int64_t)t_98);
if (v10) {
int64_t t_99 = (int64_t)6;
static const struct { int32_t len; char d[32]; } s_100 = { 31, { 83,112,101,99,116,114,97,70,88,32,71,76,69,83,32,114,101,110,100,101,114,32,112,111,115,105,116,105,111,110,115,0 } };
int32_t t_101 = f_create_buffer(v0, 2, (v6 * INT64_C(16)), 0, ((tn_str *)&s_100));
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003567, t_99, v3->len);
((int64_t *)v3->p)[t_99] = ((int64_t)t_101);
int64_t t_102 = (int64_t)6;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003568, t_102, v3->len);
int64_t t_103 = ((int64_t *)v3->p)[t_102];
if ((t_103 == INT64_C(0))) {
uint8_t t_104 = f__fail_particle_pool(v1, 23);
return t_104;
}
}
int64_t t_105 = (int64_t)3;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003570, t_105, v3->len);
int64_t t_106 = ((int64_t *)v3->p)[t_105];
uint8_t t_107 = (t_106 == INT64_C(0));
if (!t_107) {
int64_t t_108 = (int64_t)4;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003570, t_108, v3->len);
int64_t t_109 = ((int64_t *)v3->p)[t_108];
t_107 = (t_109 == INT64_C(0));
}
uint8_t t_110 = t_107;
if (!t_110) {
int64_t t_111 = (int64_t)5;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003570, t_111, v3->len);
int64_t t_112 = ((int64_t *)v3->p)[t_111];
t_110 = (t_112 == INT64_C(0));
}
uint8_t t_113 = t_110;
if (!t_113) {
int64_t t_114 = (int64_t)2;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003570, t_114, v3->len);
int64_t t_115 = ((int64_t *)v3->p)[t_114];
t_113 = (t_115 == INT64_C(0));
}
if (t_113) {
uint8_t t_116 = f__fail_particle_pool(v1, 24);
return t_116;
}
int64_t t_117 = (int64_t)1;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003571, t_117, v3->len);
((int64_t *)v3->p)[t_117] = ((int64_t)v4);
return 1;
}
static void f_close_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)11;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003577, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
if ((t_3 != INT64_C(0))) {
int64_t t_4 = (int64_t)11;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003577, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
if (__builtin_expect((int32_t)t_5 != t_5, 0)) tn_panic(17, 16492003577, t_5, 4);
f_destroy_texture(v0, ((int32_t)t_5));
}
int64_t t_6 = (int64_t)5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003578, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 != INT64_C(0))) {
int64_t t_8 = (int64_t)5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003578, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16492003578, t_9, 4);
f_destroy_buffer(v0, ((int32_t)t_9));
}
int64_t t_10 = (int64_t)6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003579, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
if ((t_11 != INT64_C(0))) {
int64_t t_12 = (int64_t)6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003579, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16492003579, t_13, 4);
f_destroy_buffer(v0, ((int32_t)t_13));
}
int64_t t_14 = (int64_t)9;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003580, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
if ((t_15 != INT64_C(0))) {
tn_arr * t_16 = v1->f17;
tn_arr * t_17 = t_16;
int32_t t_18 = t_17->len;
for (int64_t it_17 = 0; it_17 < t_18; it_17++) {
v3 = ((int32_t *)t_17->p)[it_17];
if ((v3 != 0)) {
f_destroy_texture(v0, v3);
}
}


} else {
int64_t t_19 = (int64_t)2;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003584, t_19, v2->len);
int64_t t_20 = ((int64_t *)v2->p)[t_19];
if ((t_20 != INT64_C(0))) {
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003584, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
if (__builtin_expect((int32_t)t_22 != t_22, 0)) tn_panic(17, 16492003584, t_22, 4);
f_destroy_texture(v0, ((int32_t)t_22));
}
}
int64_t t_23 = (int64_t)3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003585, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
if ((t_24 != INT64_C(0))) {
int64_t t_25 = (int64_t)3;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003585, t_25, v2->len);
int64_t t_26 = ((int64_t *)v2->p)[t_25];
if (__builtin_expect((int32_t)t_26 != t_26, 0)) tn_panic(17, 16492003585, t_26, 4);
f_destroy_buffer(v0, ((int32_t)t_26));
}
int64_t t_27 = (int64_t)4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003586, t_27, v2->len);
int64_t t_28 = ((int64_t *)v2->p)[t_27];
if ((t_28 != INT64_C(0))) {
int64_t t_29 = (int64_t)4;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003586, t_29, v2->len);
int64_t t_30 = ((int64_t *)v2->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16492003586, t_30, 4);
f_destroy_buffer(v0, ((int32_t)t_30));
}
int64_t t_31 = (int64_t)8;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003587, t_31, v2->len);
int64_t t_32 = ((int64_t *)v2->p)[t_31];
uint8_t t_33 = (t_32 != INT64_C(0));
if (t_33) {
int64_t t_34 = (int64_t)7;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003587, t_34, v2->len);
int64_t t_35 = ((int64_t *)v2->p)[t_34];
t_33 = (t_35 != INT64_C(0));
}
if (t_33) {
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003587, t_36, v2->len);
int64_t t_37 = ((int64_t *)v2->p)[t_36];
if (__builtin_expect((int32_t)t_37 != t_37, 0)) tn_panic(17, 16492003587, t_37, 4);
f_destroy_compute(v0, ((int32_t)t_37));
}
int64_t l_38 = v2->len; void *d_38 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 18, l_38), 1), 1, 1.0)) {
for (v4 = 0; v4 < 18; v4++) {
int64_t t_39 = (int64_t)v4;
((int64_t *)d_38)[t_39] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 18; v4++) {
int64_t t_40 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_38, 0)) tn_panic(1, 16492003588, t_40, l_38);
((int64_t *)d_38)[t_40] = INT64_C(0);
}

}

int64_t t_41 = (int64_t)20;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003589, t_41, v2->len);
((int64_t *)v2->p)[t_41] = INT64_C(0);
int64_t t_42 = (int64_t)31;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003590, t_42, v2->len);
((int64_t *)v2->p)[t_42] = INT64_C(0);
}
static inline uint8_t f_write_particle_pool(S_particle_pool_Pool * v0, int32_t v1, S_vec4 v2, S_vec4 v3) {
tn_arr * v4;
tn_arr * t_1 = v0->f0;
v4 = t_1;
int64_t t_2 = (int64_t)31;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003598, t_2, v4->len);
int64_t t_3 = ((int64_t *)v4->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
t_4 = (v1 < 0);
}
uint8_t t_5 = t_4;
if (!t_5) {
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003598, t_6, v4->len);
int64_t t_7 = ((int64_t *)v4->p)[t_6];
t_5 = (((int64_t)v1) >= t_7);
}
uint8_t t_8 = t_5;
if (!t_8) {
uint8_t t_9 = f__is_seed(v2, v3);
t_8 = (!t_9);
}
if (t_8) {
return 0;
}
int64_t t_10 = (int64_t)11;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003599, t_10, v4->len);
int64_t t_11 = ((int64_t *)v4->p)[t_10];
if ((t_11 != INT64_C(0))) {
tn_arr * t_12 = v0->f9;
int64_t t_13 = (int64_t)v1;
int64_t t_14;
float t_15 = v3.f3;
float t_16 = v2.f3;
uint8_t t_17 = ((uint8_t)tn_lt_f32(t_16, t_15));
switch (t_17) {
case INT64_C(1):
{
int64_t t_18 = f__born_particle_pool(v0);
t_14 = t_18;
break;
}
default: {
t_14 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 16492003600, t_14, 5);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16492003600, t_13, t_12->len);
((uint32_t *)t_12->p)[t_13] = t_14;
int64_t t_19 = (int64_t)13;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003601, t_19, v4->len);
((int64_t *)v4->p)[t_19] = INT64_C(1);
}
f__put_particle_pool(v0, v1, v2, v3);
int64_t t_20 = (int64_t)9;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003604, t_20, v4->len);
int64_t t_21 = ((int64_t *)v4->p)[t_20];
uint8_t t_22 = (t_21 != INT64_C(0));
if (!t_22) {
tn_arr * t_23 = v0->f8;
int64_t t_24 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16492003604, t_24, t_23->len);
int32_t t_25 = ((tn_u8 *)t_23->p)[t_24];
t_22 = (t_25 != 0);
}
if (t_22) {
return 1;
}
tn_arr * t_26 = v0->f8;
int64_t t_27 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16492003605, t_27, t_26->len);
((tn_u8 *)t_26->p)[t_27] = 1;
tn_arr * t_28 = v0->f7;
int64_t t_29 = (int64_t)15;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003606, t_29, v4->len);
int64_t t_30 = ((int64_t *)v4->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16492003606, t_30, 4);
int64_t t_31 = (int64_t)((int32_t)t_30);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16492003606, t_31, t_28->len);
((int32_t *)t_28->p)[t_31] = v1;
int64_t t_32 = (int64_t)15;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v4->len, 0)) tn_panic(1, 16492003607, t_32, v4->len);
int64_t t_33 = ((int64_t *)v4->p)[t_32];
((int64_t *)v4->p)[t_32] = (t_33 + INT64_C(1));
return 1;
}
static void f__forget_particle_pool(S_particle_pool_Pool * v0, int32_t v1) {
int32_t v2;
int32_t t_1 = v1;
tn_arr *r_2 = v0->f7; int64_t l_2 = r_2 ? r_2->len : 0; void *d_2 = r_2 ? r_2->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_1; v2++) {
tn_arr * t_3 = v0->f8;
int32_t t_4 = ((int32_t *)d_2)[(int64_t)v2];
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16492003612, t_5, t_3->len);
((tn_u8 *)t_3->p)[t_5] = 0;
}
} else {
for (v2 = 0; v2 < t_1; v2++) {
tn_arr * t_6 = v0->f8;
tn_arr * t_7 = v0->f7;
int64_t t_8 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16492003612, t_8, t_7->len);
int32_t t_9 = ((int32_t *)t_7->p)[t_8];
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16492003612, t_10, t_6->len);
((tn_u8 *)t_6->p)[t_10] = 0;
}

}

tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)15;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16492003613, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = INT64_C(0);
}
static inline uint8_t f_flush_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
int32_t v3;
uint8_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int64_t v9;
int64_t v10;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)15;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003619, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16492003619, t_3, 4);
v3 = ((int32_t)t_3);
if ((v3 == 0)) {
return 1;
}
int64_t t_4 = (int64_t)31;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003621, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
uint8_t t_6 = (t_5 == INT64_C(0));
if (!t_6) {
uint8_t t_7 = f_can_update_shared(v0);
t_6 = (!t_7);
}
if (t_6) {
return 0;
}
int64_t t_8 = (int64_t)11;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003623, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
uint8_t t_10 = (t_9 != INT64_C(0));
if (!t_10) {
int64_t t_11 = f_fact_gpu(v0, 0);
t_10 = (t_11 == INT64_C(3));
}
v4 = t_10;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v3, 8, &t_12), 0)) tn_panic(217, 16492003624, 0, 0);
tn_arr * t_13 = v1->f8;
int32_t t_14 = t_13->len;
if ((t_12 < t_14)) {
tn_arr * t_15 = v1->f7;
f__sort_particle_pool(t_15, v3);
} else {
v5 = 0;
tn_arr * t_16 = v1->f8;
int32_t t_17 = t_16->len;
int32_t t_18 = t_17;
tn_arr *r_19 = v1->f8; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_18, l_19) && tn_counts_in(v5, INT64_C(1), 0, t_18), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_18; v6++) {
int32_t t_20 = ((tn_u8 *)d_19)[(int64_t)v6];
if ((t_20 != 0)) {
tn_arr * t_21 = v1->f7;
int64_t t_22 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16492003628, t_22, t_21->len);
((int32_t *)t_21->p)[t_22] = v6;
v5 = (v5 + 1);
}
}
} else {
for (v6 = 0; v6 < t_18; v6++) {
tn_arr * t_23 = v1->f8;
int64_t t_24 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16492003627, t_24, t_23->len);
int32_t t_25 = ((tn_u8 *)t_23->p)[t_24];
if ((t_25 != 0)) {
tn_arr * t_26 = v1->f7;
int64_t t_27 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16492003628, t_27, t_26->len);
((int32_t *)t_26->p)[t_27] = v6;
int32_t t_28; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_28), 0)) tn_panic(217, 16492003629, 0, 0);
v5 = t_28;
}
}

}

}
v7 = 0;
int64_t l_29 = v2->len; void *d_29 = (void *)v2->p;
for (;;) {
if (!(v7 < v3)) break;
v8 = (v7 + 1);
for (;;) {
uint8_t t_30 = (v8 < v3);
if (t_30) {
tn_arr * t_31 = v1->f7;
int64_t t_32 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16492003636, t_32, t_31->len);
int32_t t_33 = ((int32_t *)t_31->p)[t_32];
tn_arr * t_34 = v1->f7;
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v8, 1, &t_35), 0)) tn_panic(217, 16492003636, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16492003636, t_36, t_34->len);
int32_t t_37 = ((int32_t *)t_34->p)[t_36];
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(t_37, 1, &t_38), 0)) tn_panic(217, 16492003636, 0, 0);
t_30 = (t_33 == t_38);
}
if (!t_30) break;
v8 = (v8 + 1);
}


tn_arr * t_39 = v1->f7;
int64_t t_40 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16492003637, t_40, t_39->len);
int32_t t_41 = ((int32_t *)t_39->p)[t_40];
v9 = ((int64_t)((int64_t)t_41));
v10 = (((int64_t)(((int64_t)v8) - ((int64_t)v7))) * INT64_C(16));
if (v4) {
int64_t t_42 = (int64_t)3;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_29, 0)) tn_panic(1, 16492003640, t_42, l_29);
int64_t t_43 = ((int64_t *)d_29)[t_42];
if (__builtin_expect((int32_t)t_43 != t_43, 0)) tn_panic(17, 16492003640, t_43, 4);
tn_arr * t_44 = v1->f1;
void * t_45 = f__number_particle_pool(t_44, (v9 * INT64_C(16)));
uint8_t t_46 = f_update_storage_at(v0, ((int32_t)t_43), t_45, v10, (v9 * INT64_C(16)));
if ((!t_46)) {
return 0;
}
int64_t t_47 = (int64_t)4;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_29, 0)) tn_panic(1, 16492003641, t_47, l_29);
int64_t t_48 = ((int64_t *)d_29)[t_47];
if (__builtin_expect((int32_t)t_48 != t_48, 0)) tn_panic(17, 16492003641, t_48, 4);
tn_arr * t_49 = v1->f2;
void * t_50 = f__number_particle_pool(t_49, (v9 * INT64_C(16)));
uint8_t t_51 = f_update_storage_at(v0, ((int32_t)t_48), t_50, v10, (v9 * INT64_C(16)));
if ((!t_51)) {
return 0;
}
} else {
void * t_52 = v0->f0;
int64_t t_53 = (int64_t)3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_29, 0)) tn_panic(1, 16492003643, t_53, l_29);
int64_t t_54 = ((int64_t *)d_29)[t_53];
tn_arr * t_55 = v1->f1;
void * t_56 = f__number_particle_pool(t_55, (v9 * INT64_C(16)));
int64_t t_57 = f_data_at(t_52, 1, t_54, (v9 * INT64_C(16)), t_56, v10);
void * t_58 = v0->f0;
int64_t t_59 = (int64_t)4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_29, 0)) tn_panic(1, 16492003644, t_59, l_29);
int64_t t_60 = ((int64_t *)d_29)[t_59];
tn_arr * t_61 = v1->f2;
void * t_62 = f__number_particle_pool(t_61, (v9 * INT64_C(16)));
int64_t t_63 = f_data_at(t_58, 1, t_60, (v9 * INT64_C(16)), t_62, v10);
}
int64_t t_64 = (int64_t)16;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)l_29, 0)) tn_panic(1, 16492003646, t_64, l_29);
int64_t t_65 = ((int64_t *)d_29)[t_64];
((int64_t *)d_29)[t_64] = (t_65 + INT64_C(1));
v7 = v8;
}


f__forget_particle_pool(v1, v3);
return 1;
}
static void f__sort_particle_pool(tn_arr * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t t_1 = (v1 / 2);
{
for (v2 = 0; v2 < t_1; v2++) {
f__sink_particle_pool(v0, (((v1 / 2) - 1) - v2), v1);
}

}

int32_t t_2 = v1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
{
for (v3 = 1; v3 < t_2; v3++) {
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(v1, v3, &t_4), 0)) tn_panic(217, 16492003657, 0, 0);
v4 = t_4;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003658, t_5, l_3);
int32_t t_6 = ((int32_t *)d_3)[t_5];
v5 = t_6;
int64_t t_7 = (int64_t)0;
int64_t t_8 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003659, t_8, l_3);
int32_t t_9 = ((int32_t *)d_3)[t_8];
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003659, t_7, l_3);
((int32_t *)d_3)[t_7] = t_9;
int64_t t_10 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003660, t_10, l_3);
((int32_t *)d_3)[t_10] = v5;
f__sink_particle_pool(v0, 0, v4);
}

}

}
static void f__sink_particle_pool(tn_arr * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
v3 = v1;
int64_t t_1 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003667, t_1, v0->len);
int32_t t_2 = ((int32_t *)v0->p)[t_1];
v4 = t_2;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
for (;;) {
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(2, v3, &t_4), 0)) tn_panic(217, 16492003668, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16492003668, 0, 0);
if (!(t_5 < v2)) break;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(2, v3, &t_6), 0)) tn_panic(217, 16492003669, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(t_6, 1, &t_7), 0)) tn_panic(217, 16492003669, 0, 0);
v5 = t_7;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_8), 0)) tn_panic(217, 16492003670, 0, 0);
uint8_t t_9 = (t_8 < v2);
if (t_9) {
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_10), 0)) tn_panic(217, 16492003670, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003670, t_11, l_3);
int32_t t_12 = ((int32_t *)d_3)[t_11];
int64_t t_13 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003670, t_13, l_3);
int32_t t_14 = ((int32_t *)d_3)[t_13];
t_9 = (t_12 > t_14);
}
if (t_9) {
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_15), 0)) tn_panic(217, 16492003670, 0, 0);
v5 = t_15;
}
int64_t t_16 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003671, t_16, l_3);
int32_t t_17 = ((int32_t *)d_3)[t_16];
if ((t_17 <= v4)) {
break;
}
int64_t t_18 = (int64_t)v3;
int64_t t_19 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003672, t_19, l_3);
int32_t t_20 = ((int32_t *)d_3)[t_19];
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_3, 0)) tn_panic(1, 16492003672, t_18, l_3);
((int32_t *)d_3)[t_18] = t_20;
v3 = v5;
}


int64_t t_21 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v0->len, 0)) tn_panic(1, 16492003675, t_21, v0->len);
((int32_t *)v0->p)[t_21] = v4;
}
static inline uint8_t f__send_names(S_gpu_Gpu * v0, S_particle_pool_Pool * v1, tn_arr * v2, int32_t v3) {
uint8_t t_1 = (v3 > 0);
if (t_1) {
uint8_t t_2 = f_can_update_shared(v0);
t_1 = t_2;
}
uint8_t t_3 = t_1;
if (t_3) {
tn_arr * t_4 = v1->f0;
int64_t t_5 = (int64_t)11;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16492003679, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16492003679, t_6, 4);
void * t_7 = f__word_particle_pool(v2, INT64_C(0));
uint8_t t_8 = f_update_rows_checked(v0, ((int32_t)t_6), 256, v3, t_7, (256 * 4));
t_3 = t_8;
}
return t_3;
}
static inline uint8_t f__is_share_particle_pool(float v0) {
uint8_t t_1 = (v0 >= (0.0f));
if (t_1) {
t_1 = (v0 <= (1.0f));
}
return t_1;
}
static inline uint8_t f__finite_particle_pool(float v0) {
return ((v0 - v0) == (0.0f));
}
static inline uint8_t f_step_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
tn_arr * v3;
int32_t v4;
uint8_t v5;
uint8_t v6;
int32_t v7;
int32_t v8;
uint8_t v9;
tn_arr * t_1 = v1->f0;
v2 = t_1;
tn_arr * t_2 = v1->f18;
v3 = t_2;
int64_t t_3 = (int64_t)31;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003690, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
if ((t_4 == INT64_C(0))) {
uint8_t t_5 = f__fail_particle_pool(v1, 8);
return t_5;
}
int64_t t_6 = (int64_t)9;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003691, t_6, v3->len);
float t_7 = ((float *)v3->p)[t_6];
uint8_t t_8 = (t_7 != (0.0f));
if (t_8) {
int64_t t_9 = (int64_t)10;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003691, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
t_8 = (t_10 == INT64_C(0));
}
if (t_8) {
uint8_t t_11 = f__fail_particle_pool(v1, 9);
return t_11;
}
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_12, v3->len);
float t_13 = ((float *)v3->p)[t_12];
uint8_t t_14 = (t_13 >= (0.0f));
if (t_14) {
int64_t t_15 = (int64_t)0;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_15, v3->len);
float t_16 = ((float *)v3->p)[t_15];
t_14 = (t_16 <= (0.1f));
}
uint8_t t_17 = (!t_14);
if (!t_17) {
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_18, v3->len);
float t_19 = ((float *)v3->p)[t_18];
uint8_t t_20 = f__finite_particle_pool(t_19);
t_17 = (!t_20);
}
uint8_t t_21 = t_17;
if (!t_21) {
int64_t t_22 = (int64_t)2;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_22, v3->len);
float t_23 = ((float *)v3->p)[t_22];
uint8_t t_24 = f__finite_particle_pool(t_23);
t_21 = (!t_24);
}
uint8_t t_25 = t_21;
if (!t_25) {
int64_t t_26 = (int64_t)3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_26, v3->len);
float t_27 = ((float *)v3->p)[t_26];
uint8_t t_28 = f__finite_particle_pool(t_27);
t_25 = (!t_28);
}
uint8_t t_29 = t_25;
if (!t_29) {
int64_t t_30 = (int64_t)4;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_30, v3->len);
float t_31 = ((float *)v3->p)[t_30];
uint8_t t_32 = f__is_share_particle_pool(t_31);
t_29 = (!t_32);
}
uint8_t t_33 = t_29;
if (!t_33) {
int64_t t_34 = (int64_t)5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_34, v3->len);
float t_35 = ((float *)v3->p)[t_34];
uint8_t t_36 = f__finite_particle_pool(t_35);
t_33 = (!t_36);
}
uint8_t t_37 = t_33;
if (!t_37) {
int64_t t_38 = (int64_t)6;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_38, v3->len);
float t_39 = ((float *)v3->p)[t_38];
uint8_t t_40 = f__is_share_particle_pool(t_39);
t_37 = (!t_40);
}
uint8_t t_41 = t_37;
if (!t_41) {
int64_t t_42 = (int64_t)7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003692, t_42, v3->len);
float t_43 = ((float *)v3->p)[t_42];
uint8_t t_44 = f__is_share_particle_pool(t_43);
t_41 = (!t_44);
}
if (t_41) {
uint8_t t_45 = f__fail_particle_pool(v1, 10);
return t_45;
}
int64_t t_46 = (int64_t)9;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003695, t_46, v2->len);
int64_t t_47 = ((int64_t *)v2->p)[t_46];
if ((t_47 != INT64_C(0))) {
uint8_t t_48 = f__step_twin(v0, v1);
return t_48;
}
int64_t t_49 = (int64_t)11;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003696, t_49, v2->len);
int64_t t_50 = ((int64_t *)v2->p)[t_49];
if ((t_50 != INT64_C(0))) {
int64_t t_51 = (int64_t)12;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003697, t_51, v2->len);
((int64_t *)v2->p)[t_51] = INT64_C(0);
uint8_t t_52 = f_can_update_shared(v0);
if ((!t_52)) {
uint8_t t_53 = f__fail_particle_pool(v1, 11);
return t_53;
}
}
uint8_t t_54 = f_flush_particle_pool(v0, v1);
if ((!t_54)) {
uint8_t t_55 = f__fail_particle_pool(v1, 12);
return t_55;
}
int64_t t_56 = (int64_t)0;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003701, t_56, v2->len);
int64_t t_57 = ((int64_t *)v2->p)[t_56];
int32_t t_58 = f_rows_of_particle_pool(t_57);
v4 = t_58;
int64_t t_59 = (int64_t)11;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003702, t_59, v2->len);
int64_t t_60 = ((int64_t *)v2->p)[t_59];
uint8_t t_61 = (t_60 != INT64_C(0));
if (t_61) {
int64_t t_62 = (int64_t)13;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003702, t_62, v2->len);
int64_t t_63 = ((int64_t *)v2->p)[t_62];
t_61 = (t_63 != INT64_C(0));
}
if (t_61) {
tn_arr * t_64 = v1->f9;
uint8_t t_65 = f__send_names(v0, v1, t_64, v4);
if ((!t_65)) {
uint8_t t_66 = f__fail_particle_pool(v1, 25);
return t_66;
}
int64_t t_67 = (int64_t)13;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003704, t_67, v2->len);
((int64_t *)v2->p)[t_67] = INT64_C(0);
}
int64_t t_68 = (int64_t)7;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003706, t_68, v2->len);
int64_t t_69 = ((int64_t *)v2->p)[t_68];
if (__builtin_expect((int32_t)t_69 != t_69, 0)) tn_panic(17, 16492003706, t_69, 4);
uint8_t t_70 = f_begin_compute(v0, ((int32_t)t_69));
if ((!t_70)) {
uint8_t t_71 = f__fail_particle_pool(v1, 13);
return t_71;
}
int64_t t_72 = (int64_t)3;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003707, t_72, v2->len);
int64_t t_73 = ((int64_t *)v2->p)[t_72];
if (__builtin_expect((int32_t)t_73 != t_73, 0)) tn_panic(17, 16492003707, t_73, 4);
f_compute_buffer(v0, 0, ((int32_t)t_73));
int64_t t_74 = (int64_t)4;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003708, t_74, v2->len);
int64_t t_75 = ((int64_t *)v2->p)[t_74];
if (__builtin_expect((int32_t)t_75 != t_75, 0)) tn_panic(17, 16492003708, t_75, 4);
f_compute_buffer(v0, 1, ((int32_t)t_75));
int64_t t_76 = (int64_t)5;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003709, t_76, v2->len);
int64_t t_77 = ((int64_t *)v2->p)[t_76];
if (__builtin_expect((int32_t)t_77 != t_77, 0)) tn_panic(17, 16492003709, t_77, 4);
f_compute_buffer(v0, 2, ((int32_t)t_77));
int64_t t_78 = (int64_t)6;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003710, t_78, v2->len);
int64_t t_79 = ((int64_t *)v2->p)[t_78];
v5 = (t_79 != INT64_C(0));
v6 = 1;
if (v5) {
int64_t t_80 = (int64_t)6;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003712, t_80, v2->len);
int64_t t_81 = ((int64_t *)v2->p)[t_80];
if (__builtin_expect((int32_t)t_81 != t_81, 0)) tn_panic(17, 16492003712, t_81, 4);
f_compute_buffer(v0, 3, ((int32_t)t_81));
} else {
int64_t t_82 = (int64_t)2;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003712, t_82, v2->len);
int64_t t_83 = ((int64_t *)v2->p)[t_82];
if (__builtin_expect((int32_t)t_83 != t_83, 0)) tn_panic(17, 16492003712, t_83, 4);
uint8_t t_84 = f_compute_image(v0, 0, ((int32_t)t_83));
v6 = t_84;
}
tn_arr * t_85 = v1->f19;
int64_t t_86 = (int64_t)0;
int64_t t_87 = (int64_t)0;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003713, t_87, v2->len);
int64_t t_88 = ((int64_t *)v2->p)[t_87];
int64_t t_89 = f_shader_cvt_u32_i64(((tn_i128)t_88));
if (__builtin_expect((uint32_t)t_89 != t_89, 0)) tn_panic(17, 16492003713, t_89, 5);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16492003713, t_86, t_85->len);
((uint32_t *)t_85->p)[t_86] = t_89;
tn_arr * t_90 = v1->f19;
int64_t t_91 = (int64_t)1;
int64_t t_92 = (int64_t)0;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003714, t_92, v3->len);
float t_93 = ((float *)v3->p)[t_92];
int64_t t_94 = f_shader_x_bcu_float(t_93);
if (__builtin_expect((uint32_t)t_94 != t_94, 0)) tn_panic(17, 16492003714, t_94, 5);
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16492003714, t_91, t_90->len);
((uint32_t *)t_90->p)[t_91] = t_94;
tn_arr * t_95 = v1->f19;
int64_t t_96 = (int64_t)2;
int64_t t_97 = (int64_t)4;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003715, t_97, v3->len);
float t_98 = ((float *)v3->p)[t_97];
int64_t t_99 = f_shader_x_bcu_float(t_98);
if (__builtin_expect((uint32_t)t_99 != t_99, 0)) tn_panic(17, 16492003715, t_99, 5);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)t_95->len, 0)) tn_panic(1, 16492003715, t_96, t_95->len);
((uint32_t *)t_95->p)[t_96] = t_99;
tn_arr * t_100 = v1->f19;
int64_t t_101 = (int64_t)3;
int64_t t_102 = (int64_t)9;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003716, t_102, v3->len);
float t_103 = ((float *)v3->p)[t_102];
int64_t t_104 = f_shader_x_bcu_float(t_103);
if (__builtin_expect((uint32_t)t_104 != t_104, 0)) tn_panic(17, 16492003716, t_104, 5);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 16492003716, t_101, t_100->len);
((uint32_t *)t_100->p)[t_101] = t_104;
int64_t l_105 = v3->len; void *d_105 = (void *)v3->p;
int64_t t_106 = 4;
int64_t t_107 = INT64_C(0) + t_106;
tn_arr *r_108 = v1->f19; int64_t l_108 = r_108 ? r_108->len : 0; void *d_108 = r_108 ? r_108->p : 0;
int64_t t_109 = 1;
int64_t t_110 = INT64_C(0) + t_109;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_107, 0, 3, l_108) && tn_fits(t_110, 0, 3, l_105), 1), 1, 1.0)) {
for (v7 = 0; v7 < 3; v7++) {
int64_t t_111 = ((int64_t)4 + (int64_t)v7);
float t_112 = ((float *)d_105)[((int64_t)1 + (int64_t)v7)];
int64_t t_113 = f_shader_x_bcu_float(t_112);
if (__builtin_expect((uint32_t)t_113 != t_113, 0)) tn_panic(17, 16492003717, t_113, 5);
((uint32_t *)d_108)[t_111] = t_113;
}
} else {
for (v7 = 0; v7 < 3; v7++) {
tn_arr * t_114 = v1->f19;
int64_t t_115 = ((int64_t)4 + (int64_t)v7);
int64_t t_116 = ((int64_t)1 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_105, 0)) tn_panic(1, 16492003717, t_116, l_105);
float t_117 = ((float *)d_105)[t_116];
int64_t t_118 = f_shader_x_bcu_float(t_117);
if (__builtin_expect((uint32_t)t_118 != t_118, 0)) tn_panic(17, 16492003717, t_118, 5);
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)t_114->len, 0)) tn_panic(1, 16492003717, t_115, t_114->len);
((uint32_t *)t_114->p)[t_115] = t_118;
}

}

int64_t l_119 = v3->len; void *d_119 = (void *)v3->p;
int64_t t_120 = 8;
int64_t t_121 = INT64_C(0) + t_120;
tn_arr *r_122 = v1->f19; int64_t l_122 = r_122 ? r_122->len : 0; void *d_122 = r_122 ? r_122->p : 0;
int64_t t_123 = 5;
int64_t t_124 = INT64_C(0) + t_123;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_121, 0, 4, l_122) && tn_fits(t_124, 0, 4, l_119), 1), 1, 1.0)) {
for (v8 = 0; v8 < 4; v8++) {
int64_t t_125 = ((int64_t)8 + (int64_t)v8);
float t_126 = ((float *)d_119)[((int64_t)5 + (int64_t)v8)];
int64_t t_127 = f_shader_x_bcu_float(t_126);
if (__builtin_expect((uint32_t)t_127 != t_127, 0)) tn_panic(17, 16492003718, t_127, 5);
((uint32_t *)d_122)[t_125] = t_127;
}
} else {
for (v8 = 0; v8 < 4; v8++) {
tn_arr * t_128 = v1->f19;
int64_t t_129 = ((int64_t)8 + (int64_t)v8);
int64_t t_130 = ((int64_t)5 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_119, 0)) tn_panic(1, 16492003718, t_130, l_119);
float t_131 = ((float *)d_119)[t_130];
int64_t t_132 = f_shader_x_bcu_float(t_131);
if (__builtin_expect((uint32_t)t_132 != t_132, 0)) tn_panic(17, 16492003718, t_132, 5);
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)t_128->len, 0)) tn_panic(1, 16492003718, t_129, t_128->len);
((uint32_t *)t_128->p)[t_129] = t_132;
}

}

tn_arr * t_133 = v1->f19;
f_compute_words(v0, t_133);
uint8_t t_134 = v6;
if (t_134) {
int64_t t_135 = (int64_t)0;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003720, t_135, v2->len);
int64_t t_136 = ((int64_t *)v2->p)[t_135];
uint8_t t_137 = f_dispatch_gpu(v0, t_136, INT64_C(1));
t_134 = t_137;
}
v9 = t_134;
f_end_compute(v0);
if ((!v9)) {
uint8_t t_138 = f__fail_particle_pool(v1, 26);
return t_138;
}
uint8_t t_139 = v5;
if (t_139) {
int64_t t_140 = (int64_t)6;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003723, t_140, v2->len);
int64_t t_141 = ((int64_t *)v2->p)[t_140];
if (__builtin_expect((int32_t)t_141 != t_141, 0)) tn_panic(17, 16492003723, t_141, 4);
int64_t t_142 = (int64_t)2;
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003723, t_142, v2->len);
int64_t t_143 = ((int64_t *)v2->p)[t_142];
if (__builtin_expect((int32_t)t_143 != t_143, 0)) tn_panic(17, 16492003723, t_143, 4);
uint8_t t_144 = f_copy_to_texture(v0, ((int32_t)t_141), ((int32_t)t_143), 256, v4, INT64_C(0), (INT64_C(256) * INT64_C(16)), 0, 16);
t_139 = (!t_144);
}
if (t_139) {
uint8_t t_145 = f__fail_particle_pool(v1, 27);
return t_145;
}
int64_t t_146 = (int64_t)11;
if (__builtin_expect((uint64_t)t_146 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003724, t_146, v2->len);
int64_t t_147 = ((int64_t *)v2->p)[t_146];
if ((t_147 != INT64_C(0))) {
int64_t t_148 = (int64_t)12;
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003724, t_148, v2->len);
((int64_t *)v2->p)[t_148] = INT64_C(1);
}
return 1;
}
static inline uint8_t f__step_twin(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
tn_arr * v3;
int64_t v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v1->f0;
v2 = t_2;
tn_arr * t_3 = v1->f18;
v3 = t_3;
tn_arr * t_4 = v1->f1;
int32_t t_5 = t_4->len;
v4 = (((int64_t)((int64_t)t_5)) * INT64_C(4));
int64_t t_6 = (int64_t)11;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003734, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if ((t_7 != INT64_C(0))) {
uint8_t t_8 = f_can_update_shared(v0);
if ((!t_8)) {
uint8_t t_9 = 0;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
tn_arr * t_10 = v1->f15;
void * t_11 = f__number_particle_pool(t_10, INT64_C(0));
tn_arr * t_12 = v1->f1;
void * t_13 = f__number_particle_pool(t_12, INT64_C(0));
f__copy_particle_pool(t_11, t_13, v4);
tn_arr * t_14 = v1->f16;
void * t_15 = f__number_particle_pool(t_14, INT64_C(0));
tn_arr * t_16 = v1->f2;
void * t_17 = f__number_particle_pool(t_16, INT64_C(0));
f__copy_particle_pool(t_15, t_17, v4);
}
tn_arr * t_18 = tn_arr_new(0, 4, 16492003739);
v5 = t_18;
tn_arr * t_19 = v1->f1;
tn_arr * t_20 = v1->f2;
int64_t t_21 = (int64_t)0;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_21, v3->len);
float t_22 = ((float *)v3->p)[t_21];
int64_t t_23 = (int64_t)4;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_23, v3->len);
float t_24 = ((float *)v3->p)[t_23];
int64_t t_25 = (int64_t)1;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_25, v3->len);
float t_26 = ((float *)v3->p)[t_25];
int64_t t_27 = (int64_t)2;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_27, v3->len);
float t_28 = ((float *)v3->p)[t_27];
int64_t t_29 = (int64_t)3;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_29, v3->len);
float t_30 = ((float *)v3->p)[t_29];
S_vec4 t_31 = f_shader_new_vec4_float_float_float_float(t_26, t_28, t_30, (0.0f));
int64_t t_32 = (int64_t)5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_32, v3->len);
float t_33 = ((float *)v3->p)[t_32];
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_34, v3->len);
float t_35 = ((float *)v3->p)[t_34];
int64_t t_36 = (int64_t)7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_36, v3->len);
float t_37 = ((float *)v3->p)[t_36];
int64_t t_38 = (int64_t)8;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_38, v3->len);
float t_39 = ((float *)v3->p)[t_38];
S_vec4 t_40 = f_shader_new_vec4_float_float_float_float(t_33, t_35, t_37, t_39);
tn_arr * t_41;
int64_t t_42 = (int64_t)9;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003740, t_42, v3->len);
float t_43 = ((float *)v3->p)[t_42];
uint8_t t_44 = (t_43 != (0.0f));
switch (t_44) {
case INT64_C(1):
{
tn_arr * t_45 = v1->f12;
t_41 = t_45;
break;
}
default: {
t_41 = v5;
break;
}
}
int32_t t_46 = f_step_gpu_particles(t_19, t_20, t_22, t_24, t_31, t_40, t_41);
v6 = t_46;
int32_t t_47 = v6;
{
for (v7 = 0; v7 < t_47; v7++) {
tn_arr * t_48 = v1->f13;
int32_t t_49; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_49), 0)) tn_panic(217, 16492003742, 0, 0);
int64_t t_50 = (int64_t)t_49;
tn_arr * t_51 = v1->f12;
int64_t t_52 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16492003742, t_52, t_51->len);
int64_t t_53 = ((uint32_t *)t_51->p)[t_52];
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16492003742, t_50, t_48->len);
((uint32_t *)t_48->p)[t_50] = t_53;
int64_t t_54 = v7;
int64_t t_55 = 4;
int64_t t_56 = t_54 * t_55;
int64_t t_57 = 1;
int64_t t_58 = t_56 + t_57;
int64_t t_59 = INT64_C(0) + t_58;
tn_arr *r_60 = v1->f13; int64_t l_60 = r_60 ? r_60->len : 0; void *d_60 = r_60 ? r_60->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_56 == (int32_t)t_56 && t_58 == (int32_t)t_58 && tn_fits_int(t_59, 0, 3) && tn_fits(t_59, 0, 3, l_60), 1), 1, 1.0)) {
for (v8 = 0; v8 < 3; v8++) {
int64_t t_61 = ((((int64_t)v7 * (int64_t)4) + (int64_t)1) + (int64_t)v8);
tn_arr * t_62 = v1->f1;
tn_arr * t_63 = v1->f12;
int64_t t_64 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 16492003743, t_64, t_63->len);
int64_t t_65 = ((uint32_t *)t_63->p)[t_64];
if (__builtin_expect((int32_t)t_65 != t_65, 0)) tn_panic(17, 16492003743, t_65, 4);
int32_t t_66; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_65), 4, &t_66), 0)) tn_panic(217, 16492003743, 0, 0);
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_66, v8, &t_67), 0)) tn_panic(217, 16492003743, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16492003743, t_68, t_62->len);
float t_69 = ((float *)t_62->p)[t_68];
int64_t t_70 = f_shader_x_bcu_float(t_69);
if (__builtin_expect((uint32_t)t_70 != t_70, 0)) tn_panic(17, 16492003743, t_70, 5);
((uint32_t *)d_60)[t_61] = t_70;
}
} else {
for (v8 = 0; v8 < 3; v8++) {
tn_arr * t_71 = v1->f13;
int32_t t_72; if (__builtin_expect(__builtin_mul_overflow(v7, 4, &t_72), 0)) tn_panic(217, 16492003743, 0, 0);
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(t_72, 1, &t_73), 0)) tn_panic(217, 16492003743, 0, 0);
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(t_73, v8, &t_74), 0)) tn_panic(217, 16492003743, 0, 0);
int64_t t_75 = (int64_t)t_74;
tn_arr * t_76 = v1->f1;
tn_arr * t_77 = v1->f12;
int64_t t_78 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16492003743, t_78, t_77->len);
int64_t t_79 = ((uint32_t *)t_77->p)[t_78];
if (__builtin_expect((int32_t)t_79 != t_79, 0)) tn_panic(17, 16492003743, t_79, 4);
int32_t t_80; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_79), 4, &t_80), 0)) tn_panic(217, 16492003743, 0, 0);
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(t_80, v8, &t_81), 0)) tn_panic(217, 16492003743, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_76->len, 0)) tn_panic(1, 16492003743, t_82, t_76->len);
float t_83 = ((float *)t_76->p)[t_82];
int64_t t_84 = f_shader_x_bcu_float(t_83);
if (__builtin_expect((uint32_t)t_84 != t_84, 0)) tn_panic(17, 16492003743, t_84, 5);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16492003743, t_75, t_71->len);
((uint32_t *)t_71->p)[t_75] = t_84;
}

}

}

}

int64_t t_85 = (int64_t)17;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003745, t_85, v2->len);
((int64_t *)v2->p)[t_85] = ((int64_t)v6);
uint8_t t_86 = f_pack_particle_pool(v0, v1);
if (t_86) {
uint8_t t_87 = 1;
tn_release(mark); tn_del_out(dr_1); return t_87;
}
int64_t t_88 = (int64_t)11;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003747, t_88, v2->len);
int64_t t_89 = ((int64_t *)v2->p)[t_88];
if ((t_89 != INT64_C(0))) {
tn_arr * t_90 = v1->f1;
void * t_91 = f__number_particle_pool(t_90, INT64_C(0));
tn_arr * t_92 = v1->f15;
void * t_93 = f__number_particle_pool(t_92, INT64_C(0));
f__copy_particle_pool(t_91, t_93, v4);
tn_arr * t_94 = v1->f2;
void * t_95 = f__number_particle_pool(t_94, INT64_C(0));
tn_arr * t_96 = v1->f16;
void * t_97 = f__number_particle_pool(t_96, INT64_C(0));
f__copy_particle_pool(t_95, t_97, v4);
int64_t t_98 = (int64_t)17;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003751, t_98, v2->len);
((int64_t *)v2->p)[t_98] = INT64_C(0);
}
uint8_t t_99 = 0;
tn_release(mark); tn_del_out(dr_1); return t_99;
}
static inline uint8_t f_pack_particle_pool(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v1->f0;
v2 = t_1;
int64_t t_2 = (int64_t)9;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003759, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
int64_t t_5 = (int64_t)31;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003759, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
t_4 = (t_6 == INT64_C(0));
}
if (t_4) {
return 0;
}
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003760, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if ((t_8 != INT64_C(0))) {
int64_t t_9 = (int64_t)12;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003761, t_9, v2->len);
((int64_t *)v2->p)[t_9] = INT64_C(0);
uint8_t t_10 = f_can_update_shared(v0);
if ((!t_10)) {
return 0;
}
}
tn_arr * t_11 = v1->f1;
tn_arr * t_12 = v1->f2;
S_vectors_Vec t_13 = v1->f20;
S_vectors_Vec t_14 = v1->f21;
tn_arr * t_15 = v1->f11;
tn_arr * t_16 = v1->f14;
int32_t t_17 = f_drawn_gpu_particles(t_11, t_12, t_13, t_14, t_15, t_16);
v3 = t_17;
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003765, t_18, v2->len);
((int64_t *)v2->p)[t_18] = ((int64_t)v3);
if ((v3 > 0)) {
int64_t t_19 = (int64_t)18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003767, t_19, v2->len);
int64_t t_20 = ((int64_t *)v2->p)[t_19];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16492003767, t_20, 4);
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(((int32_t)t_20), 1, &t_21), 0)) tn_panic(217, 16492003767, 0, 0);
v4 = (t_21 % 3);
int32_t t_22 = f_rows_of_particle_pool(((int64_t)v3));
v5 = t_22;
int64_t t_23 = (int64_t)11;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003769, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
if ((t_24 != INT64_C(0))) {
int32_t t_25 = v3;
tn_arr *r_26 = v1->f10; int64_t l_26 = r_26 ? r_26->len : 0; void *d_26 = r_26 ? r_26->p : 0;
tn_arr *r_27 = v1->f11; int64_t l_27 = r_27 ? r_27->len : 0; void *d_27 = r_27 ? r_27->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_25, l_26) && tn_fits(INT64_C(0), 0, t_25, l_27), 1), 1, 1.0)) {
for (v6 = 0; v6 < t_25; v6++) {
int64_t t_28 = (int64_t)v6;
tn_arr * t_29 = v1->f9;
int64_t t_30 = ((uint32_t *)d_27)[(int64_t)v6];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16492003770, t_30, 4);
int64_t t_31 = (int64_t)((int32_t)t_30);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16492003770, t_31, t_29->len);
int64_t t_32 = ((uint32_t *)t_29->p)[t_31];
((uint32_t *)d_26)[t_28] = t_32;
}
} else {
for (v6 = 0; v6 < t_25; v6++) {
tn_arr * t_33 = v1->f10;
int64_t t_34 = (int64_t)v6;
tn_arr * t_35 = v1->f9;
tn_arr * t_36 = v1->f11;
int64_t t_37 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16492003770, t_37, t_36->len);
int64_t t_38 = ((uint32_t *)t_36->p)[t_37];
if (__builtin_expect((int32_t)t_38 != t_38, 0)) tn_panic(17, 16492003770, t_38, 4);
int64_t t_39 = (int64_t)((int32_t)t_38);
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16492003770, t_39, t_35->len);
int64_t t_40 = ((uint32_t *)t_35->p)[t_39];
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 16492003770, t_34, t_33->len);
((uint32_t *)t_33->p)[t_34] = t_40;
}

}

tn_arr * t_41 = v1->f17;
int64_t t_42 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16492003772, t_42, t_41->len);
int32_t t_43 = ((int32_t *)t_41->p)[t_42];
tn_arr * t_44 = v1->f14;
void * t_45 = f__number_particle_pool(t_44, INT64_C(0));
uint8_t t_46 = f_update_rows_checked(v0, t_43, 256, v5, t_45, (256 * 16));
uint8_t t_47 = (!t_46);
if (!t_47) {
tn_arr * t_48 = v1->f10;
uint8_t t_49 = f__send_names(v0, v1, t_48, v5);
t_47 = (!t_49);
}
if (t_47) {
uint8_t t_50 = f__fail_particle_pool(v1, 28);
return t_50;
}
} else {
tn_arr * t_51 = v1->f17;
int64_t t_52 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16492003773, t_52, t_51->len);
int32_t t_53 = ((int32_t *)t_51->p)[t_52];
tn_arr * t_54 = v1->f14;
void * t_55 = f__number_particle_pool(t_54, INT64_C(0));
f_update_rows(v0, t_53, 256, v5, t_55, (256 * 16));
}
int64_t t_56 = (int64_t)18;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003774, t_56, v2->len);
((int64_t *)v2->p)[t_56] = ((int64_t)v4);
int64_t t_57 = (int64_t)2;
tn_arr * t_58 = v1->f17;
int64_t t_59 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_58->len, 0)) tn_panic(1, 16492003775, t_59, t_58->len);
int32_t t_60 = ((int32_t *)t_58->p)[t_59];
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003775, t_57, v2->len);
((int64_t *)v2->p)[t_57] = ((int64_t)t_60);
}
int64_t t_61 = (int64_t)11;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003777, t_61, v2->len);
int64_t t_62 = ((int64_t *)v2->p)[t_61];
if ((t_62 != INT64_C(0))) {
int64_t t_63 = (int64_t)12;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v2->len, 0)) tn_panic(1, 16492003777, t_63, v2->len);
((int64_t *)v2->p)[t_63] = INT64_C(1);
}
return 1;
}
static inline int64_t f_emit_particle_pool(S_particle_pool_Pool * v0, S_vec4 v1, S_vec4 v2) {
tn_arr * v3;
int32_t v4;
tn_arr * t_1 = v0->f0;
v3 = t_1;
int64_t t_2 = (int64_t)21;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003786, t_2, v3->len);
int64_t t_3 = ((int64_t *)v3->p)[t_2];
uint8_t t_4 = (t_3 == INT64_C(0));
if (!t_4) {
float t_5 = v1.f3;
uint8_t t_6 = (t_5 >= (0.0f));
if (t_6) {
float t_7 = v2.f3;
t_6 = ((uint8_t)tn_lt_f32((0.0f), t_7));
}
uint8_t t_8 = t_6;
if (t_8) {
float t_9 = v1.f3;
float t_10 = v2.f3;
t_8 = ((uint8_t)tn_lt_f32(t_9, t_10));
}
uint8_t t_11 = t_8;
if (t_11) {
float t_12 = v2.f3;
float t_13 = v2.f3;
t_11 = ((t_12 - t_13) == (0.0f));
}
t_4 = (!t_11);
}
if (t_4) {
int64_t t_14 = f__refuse_particle_pool(v0);
return t_14;
}
tn_arr * t_15 = v0->f6;
int64_t t_16 = (int64_t)21;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003787, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
int64_t t_18 = (t_17 - INT64_C(1));
if (__builtin_expect((int32_t)t_18 != t_18, 0)) tn_panic(17, 16492003787, t_18, 4);
int64_t t_19 = (int64_t)((int32_t)t_18);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16492003787, t_19, t_15->len);
int32_t t_20 = ((int32_t *)t_15->p)[t_19];
v4 = t_20;
uint8_t t_21 = f_write_particle_pool(v0, v4, v1, v2);
if ((!t_21)) {
int64_t t_22 = f__refuse_particle_pool(v0);
return t_22;
}
int64_t t_23 = (int64_t)21;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003789, t_23, v3->len);
int64_t t_24 = ((int64_t *)v3->p)[t_23];
((int64_t *)v3->p)[t_23] = (t_24 - INT64_C(1));
int64_t t_25 = (int64_t)22;
int64_t t_26;
int64_t t_27 = (int64_t)22;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003791, t_27, v3->len);
int64_t t_28 = ((int64_t *)v3->p)[t_27];
uint8_t t_29 = (t_28 == INT64_C(4294967295));
switch (t_29) {
case INT64_C(1):
{
t_26 = INT64_C(1);
break;
}
default: {
int64_t t_30 = (int64_t)22;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003791, t_30, v3->len);
int64_t t_31 = ((int64_t *)v3->p)[t_30];
t_26 = (t_31 + INT64_C(1));
break;
}
}
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003791, t_25, v3->len);
((int64_t *)v3->p)[t_25] = t_26;
tn_arr * t_32 = v0->f3;
int64_t t_33 = (int64_t)v4;
int64_t t_34 = (int64_t)22;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003792, t_34, v3->len);
int64_t t_35 = ((int64_t *)v3->p)[t_34];
int64_t t_36 = f_shader_cvt_u32_i64(((tn_i128)t_35));
if (__builtin_expect((uint32_t)t_36 != t_36, 0)) tn_panic(17, 16492003792, t_36, 5);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16492003792, t_33, t_32->len);
((uint32_t *)t_32->p)[t_33] = t_36;
tn_arr * t_37 = v0->f4;
int64_t t_38 = (int64_t)v4;
float t_39 = v1.f3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16492003793, t_38, t_37->len);
((float *)t_37->p)[t_38] = t_39;
tn_arr * t_40 = v0->f5;
int64_t t_41 = (int64_t)v4;
float t_42 = v2.f3;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16492003794, t_41, t_40->len);
((float *)t_40->p)[t_41] = t_42;
int64_t t_43 = (int64_t)20;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003795, t_43, v3->len);
int64_t t_44 = ((int64_t *)v3->p)[t_43];
((int64_t *)v3->p)[t_43] = (t_44 + INT64_C(1));
int64_t t_45 = (int64_t)23;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003796, t_45, v3->len);
int64_t t_46 = ((int64_t *)v3->p)[t_45];
((int64_t *)v3->p)[t_45] = (t_46 + INT64_C(1));
int64_t t_47 = (int64_t)22;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v3->len, 0)) tn_panic(1, 16492003797, t_47, v3->len);
int64_t t_48 = ((int64_t *)v3->p)[t_47];
return (((int64_t)((uint64_t)((int64_t)((int64_t)v4)) << (32 & 63))) | t_48);
}
static inline int64_t f__refuse_particle_pool(S_particle_pool_Pool * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)26;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16492003801, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
return INT64_C(0);
}
static inline uint8_t f__release_particle_pool(S_particle_pool_Pool * v0, int32_t v1) {
S_vec4 t_1 = f_shader_new_vec4_float((0.0f));
S_vec4 t_2 = f_shader_new_vec4_float((0.0f));
uint8_t t_3 = f_write_particle_pool(v0, v1, t_1, t_2);
if ((!t_3)) {
return 0;
}
tn_arr * t_4 = v0->f3;
int64_t t_5 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16492003807, t_5, t_4->len);
((uint32_t *)t_4->p)[t_5] = INT64_C(0);
tn_arr * t_6 = v0->f6;
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)21;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16492003808, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16492003808, t_9, 4);
int64_t t_10 = (int64_t)((int32_t)t_9);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16492003808, t_10, t_6->len);
((int32_t *)t_6->p)[t_10] = v1;
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)21;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16492003809, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
((int64_t *)t_11->p)[t_12] = (t_13 + INT64_C(1));
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)20;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16492003810, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
((int64_t *)t_14->p)[t_15] = (t_16 - INT64_C(1));
return 1;
}
static inline uint8_t f_kill_particle_pool(S_particle_pool_Pool * v0, int64_t v1, int64_t v2) {
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
t_1 = (v1 < INT64_C(0));
}
uint8_t t_2 = t_1;
if (!t_2) {
tn_arr * t_3 = v0->f3;
int32_t t_4 = t_3->len;
t_2 = (v1 >= ((int64_t)t_4));
}
uint8_t t_5 = t_2;
if (!t_5) {
tn_arr * t_6 = v0->f3;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16492003815, v1, 4);
int64_t t_7 = (int64_t)((int32_t)v1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16492003815, t_7, t_6->len);
int64_t t_8 = ((uint32_t *)t_6->p)[t_7];
t_5 = (((int64_t)t_8) != v2);
}
uint8_t t_9 = t_5;
if (!t_9) {
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16492003815, v1, 4);
uint8_t t_10 = f__release_particle_pool(v0, ((int32_t)v1));
t_9 = (!t_10);
}
if (t_9) {
return 0;
}
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)24;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16492003816, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
((int64_t *)t_11->p)[t_12] = (t_13 + INT64_C(1));
return 1;
}
static inline uint8_t f_step_slots(S_gpu_Gpu * v0, S_particle_pool_Pool * v1) {
float v2;
int32_t v3;
tn_arr * t_1 = v1->f18;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16492003822, t_2, t_1->len);
float t_3 = ((float *)t_1->p)[t_2];
v2 = t_3;
tn_arr * t_4 = v1->f0;
int64_t t_5 = (int64_t)31;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16492003823, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
uint8_t t_7 = (t_6 == INT64_C(0));
if (!t_7) {
uint8_t t_8 = (v2 >= (0.0f));
if (t_8) {
t_8 = (v2 <= (0.1f));
}
t_7 = (!t_8);
}
uint8_t t_9 = t_7;
if (!t_9) {
uint8_t t_10 = f_step_particle_pool(v0, v1);
t_9 = (!t_10);
}
if (t_9) {
return 0;
}
tn_arr * t_11 = v1->f0;
int64_t t_12 = (int64_t)20;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16492003824, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
if ((t_13 == INT64_C(0))) {
return 1;
}
tn_arr * t_14 = v1->f3;
int32_t t_15 = t_14->len;
int32_t t_16 = t_15;
{
for (v3 = 0; v3 < t_16; v3++) {
tn_arr * t_17 = v1->f3;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16492003826, t_18, t_17->len);
int64_t t_19 = ((uint32_t *)t_17->p)[t_18];
if ((t_19 == INT64_C(0))) {
continue;
}
tn_arr * t_20 = v1->f4;
int64_t t_21 = (int64_t)v3;
tn_arr * t_22 = v1->f5;
int64_t t_23 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16492003827, t_23, t_22->len);
float t_24 = ((float *)t_22->p)[t_23];
tn_arr * t_25 = v1->f4;
int64_t t_26 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16492003827, t_26, t_25->len);
float t_27 = ((float *)t_25->p)[t_26];
float t_28 = tn_min_f32(t_24, (t_27 + v2));
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16492003827, t_21, t_20->len);
((float *)t_20->p)[t_21] = t_28;
tn_arr * t_29 = v1->f4;
int64_t t_30 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16492003828, t_30, t_29->len);
float t_31 = ((float *)t_29->p)[t_30];
tn_arr * t_32 = v1->f5;
int64_t t_33 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16492003828, t_33, t_32->len);
float t_34 = ((float *)t_32->p)[t_33];
uint8_t t_35 = (t_31 >= t_34);
if (t_35) {
uint8_t t_36 = f__release_particle_pool(v1, v3);
t_35 = t_36;
}
if (t_35) {
tn_arr * t_37 = v1->f0;
int64_t t_38 = (int64_t)25;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16492003828, t_38, t_37->len);
int64_t t_39 = ((int64_t *)t_37->p)[t_38];
((int64_t *)t_37->p)[t_38] = (t_39 + INT64_C(1));
}
}

}

return 1;
}
static inline int64_t f_operate_particle_pool(S_particle_pool_Pool * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
int64_t v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
if ((v1 == 9)) {
tn_arr * t_1 = v0->f0;
void * t_2 = f__long_particle_pool(t_1, INT64_C(0));
int64_t t_3 = f_address_gpu(t_2);
return t_3;
}
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)19;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16492003836, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = INT64_C(0);
v6 = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_6 = tn_mark();
int64_t dr_7 = tn_del_in();
{
for (v7 = 0; v7 < 1; v7++) { tn_release(m_6); tn_del_round(dr_7);
S_gpu_Gpu * t_8 = tn_alloc(sizeof(S_gpu_Gpu));
t_8->f0 = v2;
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_9 = f__work_particle_pool(v0, v1, t_8, v3, v4, v5);
v6 = t_9;
}
tn_release(m_6); tn_del_round(dr_7);
}
tn_side_exit(&sv0); tn_del_out(dr_7);
return v6;
}
static void f__take_particle_pool(S_particle_pool_Pool * v0, void * v1, int32_t v2) {
tn_arr * t_1 = v0->f18;
void * t_2 = f__number_particle_pool(t_1, INT64_C(0));
f__copy_particle_pool(t_2, v1, (INT64_C(4) * ((int64_t)v2)));
}
static inline int64_t f__work_particle_pool(S_particle_pool_Pool * v0, uint8_t v1, S_gpu_Gpu * v2, int64_t v3, int64_t v4, void * v5) {
tn_arr * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f18;
v6 = t_1;
uint8_t t_2 = v1;
switch (t_2) {
case INT64_C(9):
{
break;
}
case INT64_C(0):
{
f__take_particle_pool(v0, v5, 10);
uint8_t t_3 = f_step_particle_pool(v2, v0);
int64_t t_4 = f_yes_gpu(t_3);
return t_4;
break;
}
case INT64_C(7):
{
f__take_particle_pool(v0, v5, 10);
uint8_t t_5 = f_step_slots(v2, v0);
int64_t t_6 = f_yes_gpu(t_5);
return t_6;
break;
}
case INT64_C(1):
{
f__take_particle_pool(v0, v5, 8);
int64_t t_7 = INT64_C(65536);
int64_t t_8 = t_7 < v3 ? t_7 : v3;
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 16492003860, t_8, 4);
int64_t t_9 = (int64_t)0;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_9, v6->len);
float t_10 = ((float *)v6->p)[t_9];
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_11, v6->len);
float t_12 = ((float *)v6->p)[t_11];
int64_t t_13 = (int64_t)2;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_13, v6->len);
float t_14 = ((float *)v6->p)[t_13];
int64_t t_15 = (int64_t)6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_15, v6->len);
float t_16 = ((float *)v6->p)[t_15];
S_vec4 t_17 = f_shader_new_vec4_float_float_float_float(t_10, t_12, t_14, t_16);
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_18, v6->len);
float t_19 = ((float *)v6->p)[t_18];
int64_t t_20 = (int64_t)4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_20, v6->len);
float t_21 = ((float *)v6->p)[t_20];
int64_t t_22 = (int64_t)5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_22, v6->len);
float t_23 = ((float *)v6->p)[t_22];
int64_t t_24 = (int64_t)7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003860, t_24, v6->len);
float t_25 = ((float *)v6->p)[t_24];
S_vec4 t_26 = f_shader_new_vec4_float_float_float_float(t_19, t_21, t_23, t_25);
uint8_t t_27 = f_write_particle_pool(v0, ((int32_t)t_8), t_17, t_26);
int64_t t_28 = f_yes_gpu(t_27);
return t_28;
break;
}
case INT64_C(5):
{
f__take_particle_pool(v0, v5, 8);
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_29, v6->len);
float t_30 = ((float *)v6->p)[t_29];
int64_t t_31 = (int64_t)1;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_31, v6->len);
float t_32 = ((float *)v6->p)[t_31];
int64_t t_33 = (int64_t)2;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_33, v6->len);
float t_34 = ((float *)v6->p)[t_33];
int64_t t_35 = (int64_t)6;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_35, v6->len);
float t_36 = ((float *)v6->p)[t_35];
S_vec4 t_37 = f_shader_new_vec4_float_float_float_float(t_30, t_32, t_34, t_36);
int64_t t_38 = (int64_t)3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_38, v6->len);
float t_39 = ((float *)v6->p)[t_38];
int64_t t_40 = (int64_t)4;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_40, v6->len);
float t_41 = ((float *)v6->p)[t_40];
int64_t t_42 = (int64_t)5;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_42, v6->len);
float t_43 = ((float *)v6->p)[t_42];
int64_t t_44 = (int64_t)7;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003864, t_44, v6->len);
float t_45 = ((float *)v6->p)[t_44];
S_vec4 t_46 = f_shader_new_vec4_float_float_float_float(t_39, t_41, t_43, t_45);
int64_t t_47 = f_emit_particle_pool(v0, t_37, t_46);
return t_47;
break;
}
case INT64_C(3):
{
f__take_particle_pool(v0, v5, 6);
int64_t t_48 = (int64_t)0;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003868, t_48, v6->len);
float t_49 = ((float *)v6->p)[t_48];
int64_t t_50 = (int64_t)1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003868, t_50, v6->len);
float t_51 = ((float *)v6->p)[t_50];
int64_t t_52 = (int64_t)2;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003868, t_52, v6->len);
float t_53 = ((float *)v6->p)[t_52];
S_vectors_Vec t_54 = f_vec_vectors(t_49, t_51, t_53);
v0->f20 = t_54;
int64_t t_55 = (int64_t)3;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003869, t_55, v6->len);
float t_56 = ((float *)v6->p)[t_55];
int64_t t_57 = (int64_t)4;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003869, t_57, v6->len);
float t_58 = ((float *)v6->p)[t_57];
int64_t t_59 = (int64_t)5;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v6->len, 0)) tn_panic(1, 16492003869, t_59, v6->len);
float t_60 = ((float *)v6->p)[t_59];
S_vectors_Vec t_61 = f_vec_vectors(t_56, t_58, t_60);
v0->f21 = t_61;
return INT64_C(1);
break;
}
case INT64_C(6):
{
uint8_t t_62 = f_kill_particle_pool(v0, v3, v4);
int64_t t_63 = f_yes_gpu(t_62);
return t_63;
break;
}
case INT64_C(2):
{
uint8_t t_64 = f_flush_particle_pool(v2, v0);
int64_t t_65 = f_yes_gpu(t_64);
return t_65;
break;
}
case INT64_C(4):
{
uint8_t t_66 = f_pack_particle_pool(v2, v0);
int64_t t_67 = f_yes_gpu(t_66);
return t_67;
break;
}
case INT64_C(8):
{
f_close_particle_pool(v2, v0);
return INT64_C(1);
break;
}
default: __builtin_unreachable();
}
return INT64_C(0);
}
static inline void * f__of_gpu_list(void * v0) { return x_nemi_gpu_list(v0); }
static inline int64_t f__get_gpu_list(void * v0, int32_t v1) { return x_nemi_gpu_get(v0, v1); }
static inline void f__set_gpu_list(void * v0, int32_t v1, int64_t v2) { x_nemi_gpu_set(v0, v1, v2); }
static inline void f__fill_floats(int64_t v0, tn_arr * v1, int64_t v2) { x_nemi_gpu_fill(v0, v1->p, v2); }
static inline uint8_t f__open_gpu_list(void * v0, int64_t v1, int32_t v2) {
uint8_t t_1 = (v1 < INT64_C(256));
if (t_1) {
int64_t t_2 = f__get_gpu_list(v0, 7);
t_1 = (((t_2 >> (v2 & 63)) & INT64_C(1)) != INT64_C(0));
}
return t_1;
}
static void f__write_gpu_list(void * v0, int64_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5) {
int32_t v6;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 20468203556, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 20468203556, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 20468203556, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 20468203558, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 20468203559, 0, 0);
f__set_gpu_list(v0, t_4, v5);
f__set_gpu_list(v0, 0, (v1 + INT64_C(1)));
}
static inline uint8_t f_set_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * v5;
int64_t v6;
void * t_1 = f__of_gpu_list(v0);
v5 = t_1;
int64_t t_2 = f__get_gpu_list(v5, 0);
v6 = t_2;
uint8_t t_3 = f__open_gpu_list(v5, v6, v1);
if ((!t_3)) {
return 0;
}
f__write_gpu_list(v5, v6, v1, v2, v3, v4);
return 1;
}
static inline uint8_t f_act_gpu_list(void * v0, int32_t v1, int64_t v2, int64_t v3, int64_t v4) {
void * v5;
int64_t v6;
void * t_1 = f__of_gpu_list(v0);
v5 = t_1;
int64_t t_2 = f__get_gpu_list(v5, 0);
v6 = t_2;
uint8_t t_3 = f__open_gpu_list(v5, v6, v1);
if ((!t_3)) {
return 0;
}
f__write_gpu_list(v5, v6, v1, v2, v3, v4);
int64_t t_4 = f__get_gpu_list(v5, 2);
f__set_gpu_list(v5, 3, ((t_4 + v6) + INT64_C(1)));
return 1;
}
static inline uint8_t f_texture_gpu_list(void * v0, int32_t v1, int32_t v2) {
void * v3;
int64_t v4;
int64_t v5;
uint8_t t_1 = (v1 < 0);
if (!t_1) {
t_1 = (v1 >= 64);
}
if (t_1) {
return 0;
}
void * t_2 = f__of_gpu_list(v0);
v3 = t_2;
int64_t t_3 = f__get_gpu_list(v3, (776 + v1));
v4 = t_3;
int64_t t_4 = f__get_gpu_list(v3, 3);
if ((v4 > t_4)) {
int64_t t_5 = f__get_gpu_list(v3, 2);
int64_t t_6 = ((v4 - INT64_C(1)) - t_5);
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 20468203587, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_6), &t_7), 0)) tn_panic(217, 20468203587, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(8, t_7, &t_8), 0)) tn_panic(217, 20468203587, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 20468203587, 0, 0);
f__set_gpu_list(v3, t_9, (((int64_t)((int64_t)v2)) & INT64_C(4294967295)));
return 1;
}
int64_t t_10 = f__get_gpu_list(v3, 0);
v5 = t_10;
uint8_t t_11 = f__open_gpu_list(v3, v5, 1);
if ((!t_11)) {
return 0;
}
f__write_gpu_list(v3, v5, 1, ((int64_t)v1), (((int64_t)((int64_t)v2)) & INT64_C(4294967295)), INT64_C(0));
int64_t t_12 = f__get_gpu_list(v3, 2);
f__set_gpu_list(v3, (776 + v1), ((t_12 + v5) + INT64_C(1)));
return 1;
}
static inline uint8_t f_floats_gpu_list(void * v0, int32_t v1, tn_arr * v2) {
int64_t v3;
int64_t v4;
int32_t t_1 = v2->len;
v3 = (INT64_C(4) * ((int64_t)((int64_t)t_1)));
void * t_2 = f__of_gpu_list(v0);
int64_t t_3 = f__uniforms_gpu_list(t_2, v1, v3);
v4 = t_3;
if ((v4 == INT64_C(0))) {
return 0;
}
f__fill_floats(v4, v2, v3);
return 1;
}
static inline int64_t f__uniforms_gpu_list(void * v0, int32_t v1, int64_t v2) {
int64_t v3;
int64_t v4;
int32_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
uint8_t t_1 = (v2 == INT64_C(0));
if (!t_1) {
t_1 = (v2 > INT64_C(4096));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 < 0);
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v1 >= 64);
}
if (t_3) {
return INT64_C(0);
}
v3 = ((v2 + INT64_C(7)) & INT64_C(-8));
int64_t t_4 = f__get_gpu_list(v0, ((776 + 64) + v1));
v4 = t_4;
int64_t t_5 = f__get_gpu_list(v0, 3);
if ((v4 > t_5)) {
int64_t t_6 = f__get_gpu_list(v0, 2);
int64_t t_7 = ((v4 - INT64_C(1)) - t_6);
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 20468203619, t_7, 4);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_7), &t_8), 0)) tn_panic(217, 20468203619, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(8, t_8, &t_9), 0)) tn_panic(217, 20468203619, 0, 0);
v5 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_10), 0)) tn_panic(217, 20468203620, 0, 0);
int64_t t_11 = f__get_gpu_list(v0, t_10);
if ((((t_11 + INT64_C(7)) & INT64_C(-8)) == v3)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_12), 0)) tn_panic(217, 20468203621, 0, 0);
f__set_gpu_list(v0, t_12, v2);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 20468203622, 0, 0);
int64_t t_14 = f__get_gpu_list(v0, t_13);
return t_14;
}
}
int64_t t_15 = f__get_gpu_list(v0, 0);
v6 = t_15;
int64_t t_16 = f__get_gpu_list(v0, 1);
v7 = t_16;
uint8_t t_17 = f__open_gpu_list(v0, v6, 2);
uint8_t t_18 = (!t_17);
if (!t_18) {
int64_t t_19 = f__get_gpu_list(v0, 6);
t_18 = ((v7 + v3) > t_19);
}
if (t_18) {
return INT64_C(0);
}
int64_t t_20 = f__get_gpu_list(v0, 5);
v8 = (t_20 + v7);
f__write_gpu_list(v0, v6, 2, ((int64_t)v1), v8, v2);
f__set_gpu_list(v0, 1, (v7 + v3));
int64_t t_21 = f__get_gpu_list(v0, 2);
f__set_gpu_list(v0, ((776 + 64) + v1), ((t_21 + v6) + INT64_C(1)));
return v8;
}
static inline uint8_t f_is_live(S_vec4 v0, S_vec4 v1) {
float t_1 = v1.f3;
uint8_t t_2 = ((uint8_t)tn_lt_f32((0.0f), t_1));
if (t_2) {
float t_3 = v0.f3;
float t_4 = v1.f3;
t_2 = ((uint8_t)tn_lt_f32(t_3, t_4));
}
return t_2;
}
static inline S_particle_move_Moved f_moved_particle_move(S_vec4 v0, S_vec4 v1, float v2, float v3, S_vec4 v4, S_vec4 v5) {
S_vec3 v6;
S_vec4 v7;
float v8;
S_vec3 t_1 = f_shader_swz_vec4_xyz(v1);
S_vec3 t_2 = f_shader_swz_vec4_xyz(v4);
S_vec3 t_3 = f_shader_mul_vec3_float(t_2, v2);
S_vec3 t_4 = f_shader_add_vec3_vec3(t_1, t_3);
S_vec3 t_5 = f_shader_mul_vec3_float(t_4, v3);
v6 = t_5;
S_vec3 t_6 = f_shader_swz_vec4_xyz(v0);
S_vec3 t_7 = f_shader_mul_vec3_float(v6, v2);
S_vec3 t_8 = f_shader_add_vec3_vec3(t_6, t_7);
float t_9 = v0.f3;
float t_10 = v1.f3;
float t_11 = tn_min_f32((t_9 + v2), t_10);
S_vec4 t_12 = f_shader_new_vec4_vec3_float(t_8, t_11);
v7 = t_12;
v8 = (0.0f);
float t_13 = v5.f3;
uint8_t t_14 = (t_13 > (0.5f));
if (t_14) {
float t_15 = v7.f1;
float t_16 = v5.f0;
t_14 = ((uint8_t)tn_lt_f32(t_15, t_16));
}
if (t_14) {
float t_17 = v5.f0;
v7.f1 = t_17;
float t_18 = v6.f1;
if (((uint8_t)tn_lt_f32(t_18, (0.0f)))) {
v8 = (1.0f);
float t_19 = v6.f0;
float t_20 = v5.f2;
float t_21 = v6.f1;
float t_22 = v5.f1;
float t_23 = v6.f2;
float t_24 = v5.f2;
S_vec3 t_25 = f_shader_new_vec3_float_float_float((t_19 * t_20), ((- t_21) * t_22), (t_23 * t_24));
v6 = t_25;
}
}
float t_26 = v1.f3;
S_vec4 t_27 = f_shader_new_vec4_vec3_float(v6, t_26);
return ((S_particle_move_Moved){ .f0 = v7, .f1 = t_27, .f2 = v8 });
}
static inline float f_life_left(S_vec4 v0, S_vec4 v1) {
float t_1 = v1.f3;
if ((t_1 <= (0.0f))) {
return (0.0f);
}
float t_2 = v1.f3;
float t_3 = v0.f3;
float t_4 = v1.f3;
float t_5 = f_shader_fn_clamp_float_float_float(((t_2 - t_3) / t_4), (0.0f), (1.0f));
return t_5;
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
static inline S_vec3 f_shader_swz_vec4_xyz(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = t_1, .f1 = t_2, .f2 = t_3 });
}
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 - t_2), .f1 = (t_3 - t_4), .f2 = (t_5 - t_6), .f3 = (t_7 - t_8) });
}
static inline S_vec4 f_shader_new_vec4_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec4){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = v1 });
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
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3) {
return ((S_mat4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
}
static inline S_mat4 f_shader_new_mat4_float(float v0) {
S_mat4 t_1 = (S_mat4){ .f0 = ((S_vec4){ .f0 = v0, .f1 = (0.0f), .f2 = (0.0f), .f3 = (0.0f) }), .f1 = ((S_vec4){ .f0 = (0.0f), .f1 = v0, .f2 = (0.0f), .f3 = (0.0f) }), .f2 = ((S_vec4){ .f0 = (0.0f), .f1 = (0.0f), .f2 = v0, .f3 = (0.0f) }), .f3 = ((S_vec4){ .f0 = (0.0f), .f1 = (0.0f), .f2 = (0.0f), .f3 = v0 }) };
return t_1;
}
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (- t_1), .f1 = (- t_2), .f2 = (- t_3), .f3 = (- t_4) });
}
static inline S_vec4 f_shader_mul_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 * t_2), .f1 = (t_3 * t_4), .f2 = (t_5 * t_6), .f3 = (t_7 * t_8) });
}
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
float t_4 = v0.f3;
return ((S_vec4){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1), .f3 = (t_4 * v1) });
}
static inline S_vec3 f_shader_mul_vec3_float(S_vec3 v0, float v1) {
float t_1 = v0.f0;
float t_2 = v0.f1;
float t_3 = v0.f2;
return ((S_vec3){ .f0 = (t_1 * v1), .f1 = (t_2 * v1), .f2 = (t_3 * v1) });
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
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1) {
S_vec4 t_1 = v1.f0;
S_vec4 t_2 = f_shader_mul_mat4_vec4(v0, t_1);
S_vec4 t_3 = v1.f1;
S_vec4 t_4 = f_shader_mul_mat4_vec4(v0, t_3);
S_vec4 t_5 = v1.f2;
S_vec4 t_6 = f_shader_mul_mat4_vec4(v0, t_5);
S_vec4 t_7 = v1.f3;
S_vec4 t_8 = f_shader_mul_mat4_vec4(v0, t_7);
return ((S_mat4){ .f0 = t_2, .f1 = t_4, .f2 = t_6, .f3 = t_8 });
}
static inline float f_shader_fn_clamp_float_float_float(float v0, float v1, float v2) {
float t_1 = tn_max_f32(v0, v1);
float t_2 = tn_min_f32(t_1, v2);
return t_2;
}
static inline int64_t f_shader_cvt_u32_int(int32_t v0) {
return (((int64_t)((int64_t)v0)) & INT64_C(4294967295));
}
static inline int64_t f_shader_cvt_u32_i64(tn_i128 v0) {
tn_i128 t_1 = (((tn_i128)v0) & ((tn_i128)((tn_u128)UINT64_C(0) << 64 | UINT64_C(4294967295))));
if (__builtin_expect((tn_u128)(int64_t)t_1 != (tn_u128)t_1, 0)) tn_no_fit(t_1, t_1 < 0, 6, 16777217);
return ((int64_t)t_1);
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
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1) {
if ((v1 == 0)) {
S_vec4 t_1 = v0.f0;
return t_1;
}
if ((v1 == 1)) {
S_vec4 t_2 = v0.f1;
return t_2;
}
if ((v1 == 2)) {
S_vec4 t_3 = v0.f2;
return t_3;
}
S_vec4 t_4 = v0.f3;
return t_4;
}
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1) {
float t_1 = v0.f0;
float t_2 = v1.f0;
float t_3 = v0.f1;
float t_4 = v1.f1;
float t_5 = v0.f2;
float t_6 = v1.f2;
float t_7 = v0.f3;
float t_8 = v1.f3;
return ((S_vec4){ .f0 = (t_1 + t_2), .f1 = (t_3 + t_4), .f2 = (t_5 + t_6), .f3 = (t_7 + t_8) });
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
static inline int64_t f_particle_pool_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_particle_pool_Pool * t_1 = *(S_particle_pool_Pool * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_particle_pool(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t PoolDo;
enum { PoolDo_STEP = 0, PoolDo_WRITE = 1, PoolDo_FLUSH = 2, PoolDo_VIEW = 3, PoolDo_PACK = 4, PoolDo_EMIT = 5, PoolDo_KILL = 6, PoolDo_STEP_SLOTS = 7, PoolDo_CLOSE = 8, PoolDo_FACTS = 9 };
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
#ifndef FL_TYPE_fl_fn_PoolDo_ptr_long_long_ptr__long
#define FL_TYPE_fl_fn_PoolDo_ptr_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, PoolDo, void *, int64_t, int64_t, void *); void *ctx; } fl_fn_PoolDo_ptr_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_PoolDo_ptr_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
int32_t nemi_fdg_pool_refusal(void *door, int64_t count, bool feedback, bool twin);
fl_str nemi_fdg_pool_error(int32_t code);
int64_t nemi_fdg_pool_bytes(fl_arr_long now);
fl_fn_PoolDo_ptr_long_long_ptr__long nemi_fdg_particle_pool(void *door, int32_t count, bool feedback, bool twin, bool names, bool slots, void *kernel, int32_t shared, int64_t generation, void *seeds, bool has_seeds);
fl_str nemi_fdg_particle_error(int32_t code);
int32_t nemi_fdg_particle_order(void *door, fl_arr_long order, int64_t count, bool sorts, void *kernel, int32_t shared);
void nemi_fdg_particle_order_drop(void *door, fl_arr_long order);
int64_t nemi_fdg_particle_order_bytes(fl_arr_long order);
bool nemi_fdg_particle_is_made(void *door, fl_arr_long order, fl_arr_long now);
int32_t nemi_fdg_particle_pack(void *door, fl_arr_long order, fl_arr_long now);
int32_t nemi_fdg_particle_sort(void *door, fl_arr_long order, fl_arr_long now, float x, float y, float z, float ahead_x, float ahead_y, float ahead_z);
bool nemi_fdg_particle_is_look(fl_arr_f32 look);
bool nemi_fdg_particle_needs_names(fl_arr_f32 look);
int32_t nemi_fdg_particle_draw_make(void *door, fl_arr_u32 with, bool crystals, fl_str vertex, fl_str fragment, fl_str metal);
void nemi_fdg_particle_draw_drop(void *door, fl_arr_u32 with);
bool nemi_fdg_particle_draw(void *door, fl_arr_u32 with, fl_arr_long now, fl_arr_long sorted, fl_arr_long packed, fl_arr_f32 view, fl_arr_f32 look, int32_t tints);
static int64_t fl_shim_3ba638e5(void *ctx, PoolDo a0, void * a1, int64_t a2, int64_t a3, void * a4) {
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
__attribute__((visibility("default"))) int32_t nemi_fdg_pool_refusal(void *fl_a0, int64_t fl_a1, bool fl_a2, bool fl_a3) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q1 = (int64_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		int32_t x = f_pool_refusal(q0, q1, q2, q3);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_pool_error(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_pool_error(q0);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_pool_bytes(fl_arr_long fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int64_t x = f_pool_bytes(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int64_t x = f_pool_bytes(q0);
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
__attribute__((visibility("default"))) fl_fn_PoolDo_ptr_long_long_ptr__long nemi_fdg_particle_pool(void *fl_a0, int32_t fl_a1, bool fl_a2, bool fl_a3, bool fl_a4, bool fl_a5, void *fl_a6, int32_t fl_a7, int64_t fl_a8, void *fl_a9, bool fl_a10) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		void * q6 = (void *)(fl_a6);
		int32_t q7 = (int32_t)(fl_a7);
		int64_t q8 = (int64_t)(fl_a8);
		void * q9 = (void *)(fl_a9);
		uint8_t q10 = (uint8_t)((fl_a10) != 0);
		void * x = f_particle_pool_of(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10);
		tn_lib_ok();
		fl_fn_PoolDo_ptr_long_long_ptr__long r = (fl_fn_PoolDo_ptr_long_long_ptr__long){ fl_shim_3ba638e5, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_PoolDo_ptr_long_long_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) fl_str nemi_fdg_particle_error(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_particle_error(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_particle_order(void *fl_a0, fl_arr_long fl_a1, int64_t fl_a2, bool fl_a3, void *fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q2 = (int64_t)(fl_a2);
		uint8_t q3 = (uint8_t)((fl_a3) != 0);
		void * q4 = (void *)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int32_t x = f_particle_order(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) void nemi_fdg_particle_order_drop(void *fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_particle_order_drop(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_particle_order_bytes(fl_arr_long fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int64_t x = f_particle_order_bytes(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		int64_t x = f_particle_order_bytes(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_particle_is_made(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		uint8_t x = f_particle_is_made(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_particle_pack(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		int32_t x = f_particle_pack(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_particle_sort(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, float fl_a3, float fl_a4, float fl_a5, float fl_a6, float fl_a7, float fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		float q3 = (float)(fl_a3);
		float q4 = (float)(fl_a4);
		float q5 = (float)(fl_a5);
		float q6 = (float)(fl_a6);
		float q7 = (float)(fl_a7);
		float q8 = (float)(fl_a8);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		int32_t x = f_particle_sort(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) bool nemi_fdg_particle_is_look(fl_arr_f32 fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_particle_is_look(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		uint8_t x = f_particle_is_look(q0);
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
__attribute__((visibility("default"))) bool nemi_fdg_particle_needs_names(fl_arr_f32 fl_a0) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_particle_needs_names(&s0);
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
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(float));
		uint8_t x = f_particle_needs_names(q0);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_particle_draw_make(void *fl_a0, fl_arr_u32 fl_a1, bool fl_a2, fl_str fl_a3, fl_str fl_a4, fl_str fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_str * q4 = tn_lib_str((fl_a4).ptr, (fl_a4).len);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		int32_t x = f_particle_draw_make(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) void nemi_fdg_particle_draw_drop(void *fl_a0, fl_arr_u32 fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		f_particle_draw_drop(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_particle_draw(void *fl_a0, fl_arr_u32 fl_a1, fl_arr_long fl_a2, fl_arr_long fl_a3, fl_arr_long fl_a4, fl_arr_f32 fl_a5, fl_arr_f32 fl_a6, int32_t fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q7 = (int32_t)(fl_a7);
		int room = tn_lib_room(6);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		uint8_t x = f_particle_draw_show(q0, q1, q2, q3, q4, q5, q6, q7);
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
