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
typedef struct S_gpu_BufferInfo S_gpu_BufferInfo;
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_TextureInfo S_gpu_draw_TextureInfo;
typedef struct S_gpu_draw_ShaderDesc S_gpu_draw_ShaderDesc;
typedef struct S_gpu_draw_Attribute S_gpu_draw_Attribute;
typedef struct S_gpu_draw_PipelineDesc S_gpu_draw_PipelineDesc;
typedef struct S_graph_cloud_Cloud S_graph_cloud_Cloud;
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
struct S_gpu_BufferInfo { int64_t f0; int64_t f1; uint8_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_BufferInfo) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_BufferInfo, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_BufferInfo, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_BufferInfo, f2) == 16, "layout");
_Static_assert(sizeof(struct S_gpu_BufferInfo) == 24, "layout");
#endif
struct S_gpu_draw_TextureInfo { int32_t f0; int32_t f1; int32_t f2; int32_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_TextureInfo) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureInfo, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureInfo, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureInfo, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureInfo, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_TextureInfo, f4) == 16, "layout");
_Static_assert(sizeof(struct S_gpu_draw_TextureInfo) == 20, "layout");
#endif
struct S_gpu_draw_Attribute { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Attribute) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f2) == 8, "layout");
_Static_assert(sizeof(struct S_gpu_draw_Attribute) == 12, "layout");
#endif
typedef struct { int32_t tag; S_gpu_BufferInfo v0_0; } E_c6174886;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_c6174886) == 32, "layout");
_Static_assert(__builtin_offsetof(E_c6174886, v0_0) == 8, "layout");
#endif
typedef struct { int32_t tag; S_gpu_draw_TextureInfo v0_0; } E_5baa3b28;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_5baa3b28) == 24, "layout");
_Static_assert(__builtin_offsetof(E_5baa3b28, v0_0) == 4, "layout");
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
struct S_graph_cloud_Cloud { tn_arr * f0; tn_arr * f1; S_gpu_Gpu * f2; void * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; int64_t f9; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; double f26; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; int32_t f25; uint8_t f33; uint8_t f34; };
_Static_assert((sizeof(struct S_graph_cloud_Cloud) + 7) / 8 == 33, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f5) == 40, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f6) == 48, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f7) == 56, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f8) == 64, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f9) == 72, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f10) == 80, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f11) == 88, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f12) == 96, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f13) == 104, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f14) == 112, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f15) == 120, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f16) == 128, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f17) == 136, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f18) == 144, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f19) == 152, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f20) == 160, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f21) == 168, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f22) == 176, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f23) == 184, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f24) == 192, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f26) == 200, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f27) == 208, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f28) == 216, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f29) == 224, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f30) == 232, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f31) == 240, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f32) == 248, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f25) == 256, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f33) == 260, "layout");
_Static_assert(__builtin_offsetof(struct S_graph_cloud_Cloud, f34) == 261, "layout");
#else
struct S_gpu_draw_PipelineDesc { int32_t f0; tn_arr * f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; int32_t f6; float f14; float f15; int32_t f16; tn_arr * f17; tn_str * f18; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; };
struct S_graph_cloud_Cloud { int64_t f9; double f26; tn_arr * f0; tn_arr * f1; S_gpu_Gpu * f2; void * f3; tn_arr * f4; tn_arr * f5; tn_arr * f6; tn_arr * f7; tn_arr * f8; tn_arr * f10; tn_arr * f11; tn_arr * f12; tn_arr * f13; tn_arr * f14; tn_arr * f15; tn_arr * f16; tn_arr * f17; tn_arr * f18; tn_arr * f19; tn_arr * f20; tn_arr * f21; tn_arr * f22; tn_arr * f23; tn_arr * f24; int32_t f25; tn_arr * f27; tn_arr * f28; tn_arr * f29; tn_arr * f30; tn_arr * f31; tn_arr * f32; uint8_t f33; uint8_t f34; };
#endif
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
extern void * x_memcpy(void *, void *, size_t) __asm__(TN_S1(__USER_LABEL_PREFIX__) "memcpy");
#define x_fdg_c_offset fdg_c_offset
#define x_expf expf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static tn_str * f_cloud_text_view_cloud(int32_t v0);
static inline int64_t f_cloud_room(int64_t v0, int64_t v1, int64_t v2);
static void * f_graph_cloud_of(void * v0, tn_arr * v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, void * v6);
static void f_cloud_weave(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_cloud_weave_owned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline float f_expf_math(float v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5);
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f__make_floats_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static inline int64_t f_bits_gpu(float v0);
static inline int64_t f_address_gpu(void * v0);
static void * f_nothing_gpu(void);
static void * f_pointer_gpu(int64_t v0);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_words(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_floats_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_buffer_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int32_t v4, tn_str * v5);
static void f_destroy_buffer(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4);
static inline uint8_t f_update_storage_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int64_t v4);
static inline uint8_t f_copy_storage(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5);
static E_c6174886 f_buffer_info(S_gpu_Gpu * v0, int32_t v1);
static void f_destroy_compute(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_begin_compute(S_gpu_Gpu * v0, int32_t v1);
static void f_compute_buffer(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_compute_words(S_gpu_Gpu * v0, tn_arr * v1);
static inline uint8_t f_dispatch_gpu(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
static inline uint8_t f_dispatch_indirect(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_end_compute(S_gpu_Gpu * v0);
static inline uint8_t f_now_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_frame_gpu(S_gpu_Gpu * v0);
static inline int64_t f_done_frame(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline uint8_t f_can_update_shared(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
static inline int64_t f_fact_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline S_mat4 f_same_model_draft(void);
static inline S_mat4 f_inverse_model_draft(S_mat4 v0);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static inline int32_t f_create_texture_at(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, void * v2, int64_t v3);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1);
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
static void f__copy_graph_cloud(void * v0, void * v1, int64_t v2);
static void * f__word_graph_cloud(tn_arr * v0, int64_t v1);
static void * f__number_graph_cloud(tn_arr * v0, int64_t v1);
static void * f__long_graph_cloud(tn_arr * v0, int64_t v1);
static tn_str * f_cloud_text_graph_cloud(int32_t v0);
static inline uint8_t f__fail_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1);
static void f__dark_graph_cloud(S_graph_cloud_Cloud * v0);
static void f__lose_graph_cloud(S_graph_cloud_Cloud * v0);
static void f__set_graph_cloud(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3);
static inline int64_t f_first_room(int64_t v0);
static inline int64_t f_next_room(int64_t v0, int64_t v1, int64_t v2);
static inline int64_t f__corner_bytes(tn_arr * v0);
static inline uint8_t f__is_wide(tn_arr * v0);
static inline int64_t f__charge(S_graph_cloud_Cloud * v0, int64_t v1);
static inline int64_t f__later_graph_cloud(int64_t v0, int64_t v1);
static void f__mark_graph_cloud(S_graph_cloud_Cloud * v0);
static void f__retire_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1, int64_t v2);
static tn_str * f__label_graph_cloud(int32_t v0);
static inline int32_t f__kernel_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1);
static inline int64_t f__storage_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1, tn_str * v2);
static inline int64_t f__words_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_str * v2);
static tn_arr * f__dead_graph_cloud(int64_t v0);
static tn_arr * f__all_free(int64_t v0);
static inline int64_t f__indices(S_graph_cloud_Cloud * v0, int64_t v1, tn_str * v2);
static inline int64_t f__soft_spot(S_gpu_Gpu * v0);
static tn_arr * f__first_view(void);
static S_graph_cloud_Cloud * f_cloud_graph_cloud(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, void * v6);
static inline uint8_t f__make_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4);
static inline uint8_t f__make_picture(S_graph_cloud_Cloud * v0, tn_arr * v1);
static inline uint8_t f__make_pipeline(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4);
static void f_close_graph_cloud(S_graph_cloud_Cloud * v0);
static void f__room_for_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1);
static inline uint8_t f_burst_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, int64_t v2);
static void f__parameter_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, float v2, uint8_t v3);
static void f__move_birth(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2);
static void f__drop_births(S_graph_cloud_Cloud * v0, int64_t v1);
static inline uint8_t f_kill_of(S_graph_cloud_Cloud * v0, int64_t v1);
static void f__end_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1);
static void f__give_back(S_graph_cloud_Cloud * v0, int32_t v1);
static inline uint8_t f_clear_graph_cloud(S_graph_cloud_Cloud * v0);
static inline uint8_t f__send_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2);
static inline uint8_t f_shuffle_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1);
static inline uint8_t f__differs_graph_cloud(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3);
static inline uint8_t f__same_bits(tn_arr * v0, tn_arr * v1, int32_t v2);
static void f_look_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1);
static inline uint8_t f_depth_of_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int64_t v2, tn_arr * v3);
static void f__put_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, float v2);
static void f__frame_graph_cloud(S_graph_cloud_Cloud * v0, float v1);
static inline uint8_t f__begin_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f__end_step(S_graph_cloud_Cloud * v0, uint8_t v1);
static inline uint8_t f__run_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2, tn_arr * v3, int64_t v4);
static inline uint8_t f__step_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline uint8_t f__step_list(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline uint8_t f__command_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1);
static inline uint8_t f__birth_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int64_t v2);
static tn_arr * f__corners_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1);
static tn_arr * f__movers(S_graph_cloud_Cloud * v0, int32_t v1);
static inline uint8_t f__clear_errors(S_graph_cloud_Cloud * v0);
static inline int64_t f_step_graph_cloud(S_graph_cloud_Cloud * v0, float v1);
static inline int64_t f__unsent(S_graph_cloud_Cloud * v0, int64_t v1);
static inline uint8_t f__send_at(S_graph_cloud_Cloud * v0, int32_t v1, void * v2, int64_t v3, int64_t v4);
static inline int64_t f__step_here(S_graph_cloud_Cloud * v0, float v1);
static inline int64_t f__done_graph_cloud(S_graph_cloud_Cloud * v0, float v1);
static void f__forget_guesses(S_graph_cloud_Cloud * v0);
static void f__guess_graph_cloud(S_graph_cloud_Cloud * v0, double v1, int64_t v2);
static void f__pass_time(S_graph_cloud_Cloud * v0, float v1);
static inline uint8_t f__replace(S_graph_cloud_Cloud * v0, int64_t v1, uint8_t v2, uint8_t v3);
static inline uint8_t f__discard_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, int64_t v2, int64_t v3, uint8_t v4);
static inline uint8_t f__shrink_graph_cloud(S_graph_cloud_Cloud * v0);
static void f__rest_graph_cloud(S_graph_cloud_Cloud * v0);
static void f_observed(S_graph_cloud_Cloud * v0, int64_t v1, int64_t v2, int64_t v3, uint8_t v4);
static inline int64_t f__refused_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1);
static inline int64_t f__step_owned(S_graph_cloud_Cloud * v0, float v1);
static inline uint8_t f__cull(S_graph_cloud_Cloud * v0);
static inline uint8_t f_drag_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2, int64_t v3, tn_arr * v4);
static void f_broke(S_graph_cloud_Cloud * v0);
static inline uint8_t f_sort_far_graph_cloud(S_graph_cloud_Cloud * v0);
static inline uint8_t f__order_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5);
static void f__four_graph_cloud(tn_arr * v0, int32_t v1, float v2, float v3, float v4, float v5);
static inline uint8_t f_show_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, int32_t v2, uint8_t v3, int32_t v4);
static inline uint8_t f__is_behind(S_graph_cloud_Cloud * v0, int32_t v1);
static void f__volume_numbers(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_arr * v2);
static inline S_vec4 f__column_graph_cloud(tn_arr * v0, int32_t v1);
static inline uint8_t f_audit_graph_cloud(S_graph_cloud_Cloud * v0, void * v1);
static inline uint8_t f_is_split(tn_arr * v0, int64_t v1);
static inline uint8_t f__each_once(tn_arr * v0, tn_arr * v1, int32_t v2);
static void f_weave(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static inline uint8_t f_weave_owned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6);
static inline uint8_t f__finite_graph_cloud(float v0);
static tn_arr * f__numbers_graph_cloud(int64_t v0, int64_t v1);
static tn_arr * f__wholes_graph_cloud(int64_t v0, int64_t v1);
static inline uint8_t f_restore(S_graph_cloud_Cloud * v0, tn_arr * v1);
static inline int64_t f_operate_graph_cloud(S_graph_cloud_Cloud * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static tn_arr * f__given_graph_cloud(void * v0, int32_t v1);
static inline int64_t f__work_graph_cloud(S_graph_cloud_Cloud * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4);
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
static inline int64_t f_shader_x_bcu_float(float v0);
static inline S_vec4 f_shader_sub_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3);
static inline S_mat4 f_shader_new_mat4_vec4_vec4_vec4_vec4(S_vec4 v0, S_vec4 v1, S_vec4 v2, S_vec4 v3);
static inline S_mat4 f_shader_new_mat4_float(float v0);
static inline S_vec4 f_shader_neg_vec4(S_vec4 v0);
static inline S_vec4 f_shader_mul_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline S_vec4 f_shader_mul_vec4_float(S_vec4 v0, float v1);
static inline S_vec4 f_shader_mul_mat4_vec4(S_mat4 v0, S_vec4 v1);
static inline S_mat4 f_shader_mul_mat4_mat4(S_mat4 v0, S_mat4 v1);
static inline float f_shader_at_vec4(S_vec4 v0, int32_t v1);
static inline S_vec4 f_shader_at_mat4(S_mat4 v0, int32_t v1);
static inline S_vec4 f_shader_add_vec4_vec4(S_vec4 v0, S_vec4 v1);
static inline int64_t f_graph_cloud_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5);
static tn_str * f_cloud_text_view_cloud(int32_t v0) {
tn_str * t_1 = f_cloud_text_graph_cloud(v0);
return t_1;
}
static inline int64_t f_cloud_room(int64_t v0, int64_t v1, int64_t v2) {
int64_t t_1 = f_next_room(v0, v1, v2);
return t_1;
}
static void * f_graph_cloud_of(void * v0, tn_arr * v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, void * v6) {
S_graph_cloud_Cloud * v7;
uint8_t v8;
void * v9;
int64_t v10;
int64_t v11;
void * v12;
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_graph_cloud_Cloud * t_2 = f_cloud_graph_cloud(t_1, v1, v2, v3, v4, v5, v6);
v7 = t_2;
#if __SIZEOF_POINTER__ == 8
void * t_3 = tn_alloc(16);
#else
void * t_3 = tn_alloc(12);
#endif
*(void **)t_3 = (void *)f_graph_cloud_of_lambda;
*(S_graph_cloud_Cloud * *)((char *)t_3 + 8) = v7;
return t_3;
}
static void f_cloud_weave(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
f_weave(v0, v1, v2, v3);
}
static inline uint8_t f_cloud_weave_owned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
uint8_t t_1 = f_weave_owned(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline float f_expf_math(float v0) { return x_expf(v0); }
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4) { return x_nemi_gpu_row(v0, v1, v2, v3, v4->p); }
static inline int64_t f__words_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_data_at(void * v0, int32_t v1, int64_t v2, int64_t v3, void * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4, v5); }
static inline int64_t f_word_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_words(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f__make_floats_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); char b5[64]; char *s5 = tn_cstr_at(v5, b5, 5); char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); char b7[64]; char *s7 = tn_cstr_at(v7, b7, 7); char b8[64]; char *s8 = tn_cstr_at(v8, b8, 8); return x_nemi_gpu_shader(v0, v1, v2->p, s3, s4, s5, s6, s7, s8); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
static inline int64_t f_address_gpu(void * v0) { return x_nemi_gpu_address(v0); }
static inline void * f_nothing_gpu(void) { return x_nemi_gpu_none(); }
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
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1) {
return ((v0 & INT64_C(4294967295)) | ((int64_t)((uint64_t)v1 << (32 & 63))));
}
static inline int32_t f_create_buffer(S_gpu_Gpu * v0, int32_t v1, int64_t v2, int32_t v3, tn_str * v4) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5158, 92073361553);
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
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5158, 92073361563);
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
tn_arr * t_4 = tn_del_arr_new(0, 3, 8, 5158, 92073361568);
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
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5158, 92073361572);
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
static inline uint8_t f_update_storage(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4) {
int32_t t_1 = v2->len;
int64_t t_2 = ((int64_t)((int64_t)t_1));
if (__builtin_expect(!(v3 <= t_2), 0)) tn_assert_cmp(92073361607, tn_str_int(v3), tn_str_int(t_2));
void * t_3 = v0->f0;
int64_t t_4 = f__words_gpu(t_3, 3, ((int64_t)v1), v4, v2, (INT64_C(4) * v3));
return (t_4 != INT64_C(0));
}
static inline uint8_t f_update_storage_at(S_gpu_Gpu * v0, int32_t v1, void * v2, int64_t v3, int64_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_data_at(t_1, 3, ((int64_t)v1), v4, v2, v3);
return (t_2 != INT64_C(0));
}
static inline uint8_t f_copy_storage(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int64_t v3, int64_t v4, int64_t v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
tn_arr * t_3 = tn_del_arr_new(0, 3, 8, 5158, 92073361621);
((int64_t *)t_3->p)[0] = v3;
((int64_t *)t_3->p)[1] = v4;
((int64_t *)t_3->p)[2] = v5;
int64_t t_4 = f_row_gpu(t_2, 4, ((int64_t)v1), ((int64_t)v2), t_3);
uint8_t t_5 = (t_4 != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static E_c6174886 f_buffer_info(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_new(0, 3, 8, 5158, 92073361625);
((int64_t *)t_2->p)[0] = INT64_C(0);
((int64_t *)t_2->p)[1] = INT64_C(0);
((int64_t *)t_2->p)[2] = INT64_C(0);
v2 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 6, ((int64_t)v1), INT64_C(0), v2, INT64_C(24));
if ((t_4 == INT64_C(0))) {
E_c6174886 t_5 = ((E_c6174886){ .tag = 1 });
tn_release(mark); tn_del_out(dr_1); return t_5;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361627, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361627, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 92073361627, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
E_c6174886 t_12 = ((E_c6174886){ .tag = 0, .v0_0 = ((S_gpu_BufferInfo){ .f0 = t_7, .f1 = t_9, .f2 = (t_11 != INT64_C(0)) }) });
tn_release(mark); tn_del_out(dr_1); return t_12;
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
static inline uint8_t f_dispatch_indirect(S_gpu_Gpu * v0, int32_t v1, int64_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 19, ((int64_t)v1), v2);
return (t_2 != INT64_C(0));
}
static void f_end_compute(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 20, INT64_C(0), INT64_C(0));
}
static inline uint8_t f_now_gpu(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2) {
void * t_1 = v0->f0;
int32_t t_2 = v2->len;
int64_t t_3 = f__words_gpu(t_1, 23, ((int64_t)v1), INT64_C(0), v2, (INT64_C(4) * ((int64_t)((int64_t)t_2))));
return (t_3 != INT64_C(0));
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
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 5154, 95126814836);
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
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 5158, 95126814858);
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
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1) {
tn_arr * v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 5158, 95126814950);
v2 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 67, ((int64_t)v1), INT64_C(0), v2, INT64_C(40));
if ((t_4 == INT64_C(0))) {
E_5baa3b28 t_5 = ((E_5baa3b28){ .tag = 1 });
tn_release(mark); tn_del_out(dr_1); return t_5;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 95126814952, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 95126814952, t_7, 4);
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 95126814952, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 95126814952, t_9, 4);
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 95126814952, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 95126814952, t_11, 4);
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 95126814952, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 95126814952, t_13, 4);
int64_t t_14 = (int64_t)4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 95126814952, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
S_gpu_draw_TextureInfo t_16 = (S_gpu_draw_TextureInfo){ .f0 = ((int32_t)t_7), .f1 = ((int32_t)t_9), .f2 = ((int32_t)t_11), .f3 = ((int32_t)t_13), .f4 = (t_15 != INT64_C(0)) };
E_5baa3b28 t_17 = ((E_5baa3b28){ .tag = 0, .v0_0 = t_16 });
tn_release(mark); tn_del_out(dr_1); return t_17;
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
tn_arr * t_9 = tn_del_arr_new(0, 5, 8, 5158, 95126815054);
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
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 5154, 95126815137);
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
tn_arr * t_35 = tn_del_arr_new(0, 18, 8, 5158, 95126815142);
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
static inline void f__copy_graph_cloud(void * v0, void * v1, int64_t v2) { x_memcpy(v0, v1, v2); }
static inline void * f__word_graph_cloud(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__number_graph_cloud(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static inline void * f__long_graph_cloud(tn_arr * v0, int64_t v1) { return x_fdg_c_offset(v0->p, v1); }
static tn_str * f_cloud_text_graph_cloud(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(2):
{
static const struct { int32_t len; char d[52]; } s_3 = { 51, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,114,101,115,101,116,32,105,110,99,111,109,112,108,101,116,101,59,32,114,101,116,114,121,32,99,104,101,99,107,101,100,32,114,101,115,101,116,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[27]; } s_4 = { 26, { 71,80,85,32,115,111,117,114,99,101,32,107,105,108,108,32,113,117,101,117,101,32,102,117,108,108,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[50]; } s_5 = { 49, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,116,101,112,32,109,117,115,116,32,98,101,32,98,101,102,111,114,101,32,116,104,101,32,114,101,110,100,101,114,32,112,97,115,115,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[62]; } s_6 = { 61, { 83,112,101,99,116,114,97,70,88,32,112,97,99,107,101,100,32,83,68,70,32,117,112,108,111,97,100,32,114,101,106,101,99,116,101,100,59,32,114,101,116,114,121,32,98,101,102,111,114,101,32,115,105,109,117,108,97,116,105,111,110,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[94]; } s_7 = { 93, { 77,101,116,97,108,32,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,32,97,102,116,101,114,32,99,104,101,99,107,101,100,32,115,116,97,103,105,110,103,59,32,114,101,116,114,121,32,105,110,112,117,116,32,117,112,108,111,97,100,115,32,98,101,102,111,114,101,32,114,101,110,100,101,114,105,110,103,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[46]; } s_8 = { 45, { 71,80,85,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,59,32,99,104,101,99,107,101,100,32,114,101,115,101,116,32,114,101,113,117,105,114,101,100,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(8):
{
static const struct { int32_t len; char d[63]; } s_9 = { 62, { 71,80,85,32,112,104,121,115,105,99,97,108,32,99,97,112,97,99,105,116,121,32,103,114,111,119,116,104,32,114,101,106,101,99,116,101,100,59,32,112,101,110,100,105,110,103,32,98,105,114,116,104,115,32,114,101,116,97,105,110,101,100,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(9):
{
static const struct { int32_t len; char d[41]; } s_10 = { 40, { 71,80,85,32,97,108,108,111,99,97,116,111,114,32,86,77,32,99,111,117,110,116,101,114,32,117,112,108,111,97,100,32,114,101,106,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(10):
{
static const struct { int32_t len; char d[36]; } s_11 = { 35, { 71,80,85,32,97,108,108,111,99,97,116,111,114,32,98,105,114,116,104,32,117,112,108,111,97,100,32,114,101,106,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[37]; } s_12 = { 36, { 71,80,85,32,97,108,108,111,99,97,116,111,114,32,99,111,109,112,117,116,101,32,98,101,103,105,110,32,114,101,106,101,99,116,101,100,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(12):
{
static const struct { int32_t len; char d[57]; } s_13 = { 56, { 71,80,85,32,97,108,105,118,101,45,108,105,115,116,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,59,32,99,104,101,99,107,101,100,32,114,101,115,101,116,32,114,101,113,117,105,114,101,100,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(13):
{
static const struct { int32_t len; char d[73]; } s_14 = { 72, { 86,111,108,117,109,101,32,115,111,114,116,32,114,101,113,117,105,114,101,115,32,112,117,98,108,105,115,104,101,100,32,99,111,109,112,97,99,116,32,114,101,99,111,114,100,115,32,97,110,100,32,97,110,32,111,112,101,110,32,112,114,101,112,97,115,115,32,102,114,97,109,101,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(14):
{
static const struct { int32_t len; char d[31]; } s_15 = { 30, { 86,111,108,117,109,101,32,115,111,114,116,32,115,104,97,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
case INT64_C(15):
{
static const struct { int32_t len; char d[29]; } s_16 = { 28, { 86,111,108,117,109,101,32,115,111,114,116,32,98,117,100,103,101,116,32,101,120,104,97,117,115,116,101,100,0 } };
t_1 = ((tn_str *)&s_16);
break;
}
case INT64_C(16):
{
static const struct { int32_t len; char d[30]; } s_17 = { 29, { 86,111,108,117,109,101,32,115,111,114,116,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_17);
break;
}
case INT64_C(17):
{
static const struct { int32_t len; char d[47]; } s_18 = { 46, { 86,111,108,117,109,101,32,115,111,114,116,32,100,105,115,112,97,116,99,104,32,114,101,106,101,99,116,101,100,59,32,100,114,97,119,32,115,117,112,112,114,101,115,115,101,100,0 } };
t_1 = ((tn_str *)&s_18);
break;
}
case INT64_C(18):
{
static const struct { int32_t len; char d[55]; } s_19 = { 54, { 68,101,112,116,104,45,97,119,97,114,101,32,118,111,108,117,109,101,32,100,114,97,119,32,114,101,113,117,105,114,101,115,32,100,101,116,97,99,104,101,100,32,111,112,97,113,117,101,32,100,101,112,116,104,0 } };
t_1 = ((tn_str *)&s_19);
break;
}
case INT64_C(19):
{
static const struct { int32_t len; char d[39]; } s_20 = { 38, { 86,111,108,117,109,101,32,115,111,114,116,32,110,111,116,32,112,114,101,112,97,114,101,100,32,102,111,114,32,116,104,105,115,32,118,105,101,119,0 } };
t_1 = ((tn_str *)&s_20);
break;
}
case INT64_C(20):
{
static const struct { int32_t len; char d[57]; } s_21 = { 56, { 83,112,101,99,116,114,97,70,88,32,71,80,85,45,97,117,116,104,111,114,101,100,32,105,110,100,105,114,101,99,116,32,100,114,97,119,32,119,97,115,32,114,101,106,101,99,116,101,100,32,98,121,32,82,72,73,0 } };
t_1 = ((tn_str *)&s_21);
break;
}
case INT64_C(21):
{
static const struct { int32_t len; char d[57]; } s_22 = { 56, { 67,104,101,99,107,112,111,105,110,116,32,114,101,115,116,111,114,101,32,117,112,108,111,97,100,32,102,97,105,108,101,100,59,32,99,104,101,99,107,101,100,32,114,101,115,101,116,32,114,101,113,117,105,114,101,100,0 } };
t_1 = ((tn_str *)&s_22);
break;
}
case INT64_C(22):
{
static const struct { int32_t len; char d[67]; } s_23 = { 66, { 71,80,85,45,111,119,110,101,100,32,99,104,101,99,107,112,111,105,110,116,32,114,101,115,116,111,114,101,32,117,112,108,111,97,100,32,102,97,105,108,101,100,59,32,99,104,101,99,107,101,100,32,114,101,115,101,116,32,114,101,113,117,105,114,101,100,0 } };
t_1 = ((tn_str *)&s_23);
break;
}
case INT64_C(23):
{
static const struct { int32_t len; char d[110]; } s_24 = { 109, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,114,101,115,101,116,32,114,101,113,117,105,114,101,115,32,104,101,97,108,116,104,121,32,100,101,118,105,99,101,44,32,111,112,101,110,32,103,114,97,112,104,105,99,115,32,102,114,97,109,101,32,97,110,100,32,110,111,32,97,99,116,105,118,101,32,114,101,110,100,101,114,47,99,111,109,112,117,116,101,32,101,110,99,111,100,101,114,0 } };
t_1 = ((tn_str *)&s_24);
break;
}
case INT64_C(24):
{
static const struct { int32_t len; char d[35]; } s_25 = { 34, { 86,111,108,117,109,101,32,99,111,117,112,108,105,110,103,32,115,104,97,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_25);
break;
}
case INT64_C(25):
{
static const struct { int32_t len; char d[36]; } s_26 = { 35, { 86,111,108,117,109,101,32,99,111,117,112,108,105,110,103,32,101,110,99,111,100,101,114,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_26);
break;
}
case INT64_C(26):
{
static const struct { int32_t len; char d[57]; } s_27 = { 56, { 86,111,108,117,109,101,32,99,111,117,112,108,105,110,103,32,102,114,97,109,101,32,105,110,99,111,109,112,108,101,116,101,59,32,99,104,101,99,107,101,100,32,114,101,115,101,116,32,114,101,113,117,105,114,101,100,0 } };
t_1 = ((tn_str *)&s_27);
break;
}
case INT64_C(27):
{
static const struct { int32_t len; char d[51]; } s_28 = { 50, { 71,80,85,45,111,119,110,101,100,32,97,108,108,111,99,97,116,105,111,110,32,114,101,113,117,105,114,101,115,32,71,80,85,32,105,110,100,105,114,101,99,116,32,100,114,97,119,105,110,103,0 } };
t_1 = ((tn_str *)&s_28);
break;
}
case INT64_C(28):
{
static const struct { int32_t len; char d[61]; } s_29 = { 60, { 71,80,85,32,97,108,108,111,99,97,116,105,111,110,32,98,117,100,103,101,116,32,99,111,110,102,108,105,99,116,115,32,119,105,116,104,32,99,97,110,111,110,105,99,97,108,32,68,101,118,105,99,101,32,108,101,100,103,101,114,0 } };
t_1 = ((tn_str *)&s_29);
break;
}
case INT64_C(29):
{
static const struct { int32_t len; char d[51]; } s_30 = { 50, { 83,112,101,99,116,114,97,70,88,32,112,104,121,115,105,99,97,108,32,71,80,85,32,97,108,108,111,99,97,116,105,111,110,32,98,117,100,103,101,116,32,101,120,104,97,117,115,116,101,100,0 } };
t_1 = ((tn_str *)&s_30);
break;
}
case INT64_C(30):
{
static const struct { int32_t len; char d[38]; } s_31 = { 37, { 83,112,101,99,116,114,97,70,88,32,115,104,97,114,101,100,32,83,68,70,32,97,100,109,105,115,115,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_31);
break;
}
case INT64_C(31):
{
static const struct { int32_t len; char d[31]; } s_32 = { 30, { 78,97,116,105,118,101,32,51,68,32,116,101,120,116,117,114,101,115,32,117,110,97,118,97,105,108,97,98,108,101,0 } };
t_1 = ((tn_str *)&s_32);
break;
}
case INT64_C(32):
{
static const struct { int32_t len; char d[41]; } s_33 = { 40, { 80,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,116,101,120,116,117,114,101,32,98,117,100,103,101,116,32,101,120,104,97,117,115,116,101,100,0 } };
t_1 = ((tn_str *)&s_33);
break;
}
case INT64_C(33):
{
static const struct { int32_t len; char d[45]; } s_34 = { 44, { 83,112,97,114,115,101,32,112,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,109,97,112,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_34);
break;
}
case INT64_C(34):
{
static const struct { int32_t len; char d[42]; } s_35 = { 41, { 80,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,116,101,120,116,117,114,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,0 } };
t_1 = ((tn_str *)&s_35);
break;
}
case INT64_C(35):
{
static const struct { int32_t len; char d[41]; } s_36 = { 40, { 71,80,85,45,111,119,110,101,100,32,115,108,111,116,32,111,114,100,101,114,32,105,115,32,110,111,110,100,101,116,101,114,109,105,110,105,115,116,105,99,0 } };
t_1 = ((tn_str *)&s_36);
break;
}
case INT64_C(36):
{
static const struct { int32_t len; char d[58]; } s_37 = { 57, { 86,111,108,117,109,101,32,100,101,112,116,104,32,100,114,97,119,32,114,101,113,117,105,114,101,115,32,109,97,116,99,104,105,110,103,32,100,101,116,97,99,104,101,100,32,111,112,97,113,117,101,32,100,101,112,116,104,0 } };
t_1 = ((tn_str *)&s_37);
break;
}
case INT64_C(37):
{
static const struct { int32_t len; char d[32]; } s_38 = { 31, { 73,110,118,97,108,105,100,32,118,111,108,117,109,101,32,100,101,112,116,104,32,112,114,111,106,101,99,116,105,111,110,0 } };
t_1 = ((tn_str *)&s_38);
break;
}
case INT64_C(100):
{
static const struct { int32_t len; char d[1]; } s_39 = { 0, { 0 } };
t_1 = ((tn_str *)&s_39);
break;
}
case INT64_C(101):
{
static const struct { int32_t len; char d[42]; } s_40 = { 41, { 71,80,85,32,114,101,115,111,117,114,99,101,47,112,105,112,101,108,105,110,101,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_40);
break;
}
case INT64_C(102):
{
static const struct { int32_t len; char d[111]; } s_41 = { 110, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,114,101,115,101,116,32,114,101,106,101,99,116,101,100,59,32,112,114,101,118,105,111,117,115,32,115,108,111,116,32,111,119,110,101,114,115,104,105,112,32,114,101,116,97,105,110,101,100,59,32,114,101,116,114,121,32,114,101,115,101,116,32,98,101,102,111,114,101,32,97,110,121,32,110,101,119,32,71,80,85,32,102,114,97,109,101,58,32,0 } };
t_1 = ((tn_str *)&s_41);
break;
}
case INT64_C(103):
{
static const struct { int32_t len; char d[43]; } s_42 = { 42, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,107,105,108,108,45,105,110,100,101,120,32,117,112,108,111,97,100,32,114,101,106,101,99,116,101,100,58,32,0 } };
t_1 = ((tn_str *)&s_42);
break;
}
case INT64_C(104):
{
static const struct { int32_t len; char d[60]; } s_43 = { 59, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,86,77,32,101,114,114,111,114,32,99,111,117,110,116,101,114,41,58,32,0 } };
t_1 = ((tn_str *)&s_43);
break;
}
case INT64_C(105):
{
static const struct { int32_t len; char d[62]; } s_44 = { 61, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,108,105,118,101,32,86,77,32,112,97,114,97,109,101,116,101,114,115,41,58,32,0 } };
t_1 = ((tn_str *)&s_44);
break;
}
case INT64_C(106):
{
static const struct { int32_t len; char d[55]; } s_45 = { 54, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,115,112,97,119,110,32,115,116,97,116,101,41,58,32,0 } };
t_1 = ((tn_str *)&s_45);
break;
}
case INT64_C(107):
{
static const struct { int32_t len; char d[58]; } s_46 = { 57, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,115,112,97,119,110,32,115,108,111,116,32,73,68,115,41,58,32,0 } };
t_1 = ((tn_str *)&s_46);
break;
}
case INT64_C(108):
{
static const struct { int32_t len; char d[63]; } s_47 = { 62, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,115,112,97,119,110,32,86,77,32,112,97,114,97,109,101,116,101,114,115,41,58,32,0 } };
t_1 = ((tn_str *)&s_47);
break;
}
case INT64_C(109):
{
static const struct { int32_t len; char d[68]; } s_48 = { 67, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,104,111,115,116,32,115,111,117,114,99,101,32,111,119,110,101,114,32,116,111,107,101,110,115,41,58,32,0 } };
t_1 = ((tn_str *)&s_48);
break;
}
case INT64_C(110):
{
static const struct { int32_t len; char d[64]; } s_49 = { 63, { 83,112,101,99,116,114,97,70,88,32,99,104,101,99,107,101,100,32,71,80,85,32,115,116,97,103,105,110,103,32,114,101,106,101,99,116,101,100,32,40,108,105,118,101,32,103,97,116,104,101,114,32,115,108,111,116,32,73,68,115,41,58,32,0 } };
t_1 = ((tn_str *)&s_49);
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_50 = { 0, { 0 } };
t_1 = ((tn_str *)&s_50);
break;
}
}
return t_1;
}
static inline uint8_t f__fail_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)43;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508780882, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = v1;
return 0;
}
static inline void f__dark_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)11;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508780888, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(0);
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)10;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 16508780889, t_4, t_3->len);
((int64_t *)t_3->p)[t_4] = INT64_C(0);
tn_arr * t_5 = v0->f1;
int64_t t_6 = (int64_t)10;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508780890, t_6, t_5->len);
((int64_t *)t_5->p)[t_6] = INT64_C(0);
}
static inline void f__lose_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)17;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508780894, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)52;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508780895, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
((int64_t *)t_4->p)[t_5] = (t_6 + INT64_C(1));
}
static void f__set_graph_cloud(tn_arr * v0, int32_t v1, int32_t v2, int64_t v3) {
int32_t v4;
int32_t t_1 = v2;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v1, t_1, l_2), 1), 1, 1.0)) {
for (v4 = v1; v4 < t_1; v4++) {
int64_t t_3 = (int64_t)v4;
((int64_t *)d_2)[t_3] = v3;
}
} else {
for (v4 = v1; v4 < t_1; v4++) {
int64_t t_4 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)l_2, 0)) tn_panic(1, 16508780899, t_4, l_2);
((int64_t *)d_2)[t_4] = v3;
}

}

}
static inline int64_t f_first_room(int64_t v0) {
int64_t t_1 = INT64_C(256);
int64_t t_2 = t_1 < v0 ? t_1 : v0;
return t_2;
}
static inline int64_t f_next_room(int64_t v0, int64_t v1, int64_t v2) {
int64_t v3;
uint8_t t_1 = (v0 <= INT64_C(0));
if (!t_1) {
t_1 = (v0 > v2);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v1 > v2);
}
if (t_2) {
return INT64_C(0);
}
v3 = v0;
for (;;) {
if (!(v3 < v1)) break;
int64_t t_3;
int64_t t_4 = INT64_C(2);
uint8_t t_5 = (v3 > (v2 / t_4));
switch (t_5) {
case INT64_C(1):
{
t_3 = v2;
break;
}
default: {
t_3 = (v3 * INT64_C(2));
break;
}
}
v3 = t_3;
}


return v3;
}
static inline int64_t f__corner_bytes(tn_arr * v0) {
int64_t t_1;
int64_t t_2 = (int64_t)9;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780914, t_2, v0->len);
int64_t t_3 = ((int64_t *)v0->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
switch (t_4) {
case INT64_C(1):
{
t_1 = INT64_C(56);
break;
}
default: {
t_1 = INT64_C(40);
break;
}
}
return t_1;
}
static inline uint8_t f__is_wide(tn_arr * v0) {
int64_t t_1 = (int64_t)6;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780916, t_1, v0->len);
int64_t t_2 = ((int64_t *)v0->p)[t_1];
uint8_t t_3 = (t_2 == INT64_C(0));
if (t_3) {
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508780916, t_4, v0->len);
int64_t t_5 = ((int64_t *)v0->p)[t_4];
t_3 = (t_5 > INT64_C(16384));
}
return t_3;
}
static inline int64_t f__charge(S_graph_cloud_Cloud * v0, int64_t v1) {
tn_arr * v2;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int64_t t_2;
int64_t t_3 = (int64_t)6;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780921, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
uint8_t t_5 = (t_4 != INT64_C(0));
switch (t_5) {
case INT64_C(1):
{
t_2 = INT64_C(384);
break;
}
default: {
t_2 = INT64_C(512);
break;
}
}
int64_t t_6;
int64_t t_7 = (int64_t)9;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780921, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
uint8_t t_9 = (t_8 != INT64_C(0));
switch (t_9) {
case INT64_C(1):
{
t_6 = (v1 * INT64_C(64));
break;
}
default: {
t_6 = INT64_C(0);
break;
}
}
int64_t t_10;
int64_t t_11 = (int64_t)8;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508780921, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
uint8_t t_13 = (t_12 != INT64_C(0));
switch (t_13) {
case INT64_C(1):
{
t_10 = (v1 * INT64_C(8));
break;
}
default: {
t_10 = INT64_C(0);
break;
}
}
int64_t t_14 = v0->f9;
return (((((v1 * t_2) + INT64_C(65536)) + t_6) + t_10) + t_14);
}
static inline int64_t f__later_graph_cloud(int64_t v0, int64_t v1) {
int64_t t_1;
uint8_t t_2 = (v1 == INT64_C(0));
if (!t_2) {
t_2 = (v0 == INT64_C(-1));
}
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = INT64_C(-1);
break;
}
default: {
int64_t t_4 = v1 > v0 ? v1 : v0;
t_1 = t_4;
break;
}
}
return t_1;
}
static void f__mark_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)24;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508780927, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 != INT64_C(0))) {
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)25;
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)25;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508780927, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
S_gpu_Gpu * t_9 = v0->f2;
int64_t t_10 = f_fence_gpu(t_9);
int64_t t_11 = f__later_graph_cloud(t_8, t_10);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508780927, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = t_11;
}
}
static void f__retire_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1, int64_t v2) {
if ((v1 != INT64_C(0))) {
void * t_1 = v0->f3;
int64_t t_2 = f_ask_gpu(t_1, 2, v1, v2);
}
}
static tn_str * f__label_graph_cloud(int32_t v0) {
tn_str * t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(0):
{
static const struct { int32_t len; char d[33]; } s_3 = { 32, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,97,100,109,105,116,32,98,105,114,116,104,115,0 } };
t_1 = ((tn_str *)&s_3);
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[37]; } s_4 = { 36, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,112,108,97,99,101,115,32,111,102,32,98,105,114,116,104,115,0 } };
t_1 = ((tn_str *)&s_4);
break;
}
case INT64_C(2):
{
static const struct { int32_t len; char d[26]; } s_5 = { 25, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,98,105,114,116,104,0 } };
t_1 = ((tn_str *)&s_5);
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[25]; } s_6 = { 24, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,115,116,101,112,0 } };
t_1 = ((tn_str *)&s_6);
break;
}
case INT64_C(4):
{
static const struct { int32_t len; char d[35]; } s_7 = { 34, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,108,105,115,116,32,111,102,32,108,105,118,105,110,103,0 } };
t_1 = ((tn_str *)&s_7);
break;
}
case INT64_C(5):
{
static const struct { int32_t len; char d[25]; } s_8 = { 24, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,107,105,108,108,0 } };
t_1 = ((tn_str *)&s_8);
break;
}
case INT64_C(6):
{
static const struct { int32_t len; char d[34]; } s_9 = { 33, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,107,105,108,108,32,97,32,115,111,117,114,99,101,0 } };
t_1 = ((tn_str *)&s_9);
break;
}
case INT64_C(7):
{
static const struct { int32_t len; char d[30]; } s_10 = { 29, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,109,111,114,101,32,114,111,111,109,0 } };
t_1 = ((tn_str *)&s_10);
break;
}
case INT64_C(8):
{
static const struct { int32_t len; char d[33]; } s_11 = { 32, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,100,114,97,119,32,99,111,109,109,97,110,100,0 } };
t_1 = ((tn_str *)&s_11);
break;
}
case INT64_C(9):
{
static const struct { int32_t len; char d[29]; } s_12 = { 28, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,118,101,114,116,105,99,101,115,0 } };
t_1 = ((tn_str *)&s_12);
break;
}
case INT64_C(10):
{
static const struct { int32_t len; char d[25]; } s_13 = { 24, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,112,97,99,107,0 } };
t_1 = ((tn_str *)&s_13);
break;
}
case INT64_C(11):
{
static const struct { int32_t len; char d[31]; } s_14 = { 30, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,115,32,112,97,99,107,32,108,105,115,116,115,0 } };
t_1 = ((tn_str *)&s_14);
break;
}
case INT64_C(12):
{
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,32,103,97,115,32,100,114,97,103,0 } };
t_1 = ((tn_str *)&s_15);
break;
}
default: {
static const struct { int32_t len; char d[35]; } s_16 = { 34, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,99,101,110,116,114,101,32,100,101,112,116,104,32,115,111,114,116,0 } };
t_1 = ((tn_str *)&s_16);
break;
}
}
return t_1;
}
static inline int32_t f__kernel_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f5;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508780956, t_3, t_2->len);
int32_t t_4 = ((int32_t *)t_2->p)[t_3];
if ((t_4 == 0)) {
tn_arr * t_5 = v0->f5;
int64_t t_6 = (int64_t)v1;
S_gpu_Gpu * t_7 = v0->f2;
void * t_8 = t_7->f0;
tn_arr * t_9 = v0->f4;
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16508780956, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
tn_arr * t_12 = tn_del_arr_new(0, 1, 8, 5158, 16508780956);
((int64_t *)t_12->p)[0] = ((int64_t)INT64_C(0));
void * t_13 = f_nothing_gpu();
tn_str * t_14 = f__label_graph_cloud(v1);
int64_t t_15 = f_make_gpu(t_8, 9, t_11, t_12, t_13, INT64_C(0), t_14);
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16508780956, t_15, 4);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508780956, t_6, t_5->len);
((int32_t *)t_5->p)[t_6] = ((int32_t)t_15);
}
tn_arr * t_16 = v0->f5;
int64_t t_17 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16508780957, t_17, t_16->len);
int32_t t_18 = ((int32_t *)t_16->p)[t_17];
int32_t t_19 = t_18;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static inline int64_t f__storage_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1, tn_str * v2) {
S_gpu_Gpu * t_1 = v0->f2;
int32_t t_2 = f_create_buffer(t_1, 2, v1, 0, v2);
return ((int64_t)t_2);
}
static inline int64_t f__words_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_str * v2) {
S_gpu_Gpu * t_1 = v0->f2;
int32_t t_2 = f_create_words(t_1, 2, v1, 0, v2);
return ((int64_t)t_2);
}
static tn_arr * f__dead_graph_cloud(int64_t v0) {
tn_arr * v1;
int32_t v2;
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 16508780965, v0, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v0), 16, &t_1), 0)) tn_panic(217, 16508780965, 0, 0);
tn_arr * t_2 = tn_del_arr_fill(t_1, &(float){ (0.0f) }, 4, 5157, 16508780965);
v1 = t_2;
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 16508780966, v0, 4);
int32_t t_3 = ((int32_t)v0);
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t t_5 = INT64_C(0) * 16;
int64_t t_6 = 3;
int64_t t_7 = t_5 + t_6;
int64_t t_8 = INT64_C(0) * 16;
int64_t t_9 = 7;
int64_t t_10 = t_8 + t_9;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_5, (int64_t)(0) * 16, ((int64_t)(t_3) - 1) * 16 + 1) && tn_fits_int(t_7, (int64_t)(0) * 16, ((int64_t)(t_3) - 1) * 16 + 1) && tn_fits(t_7, (int64_t)(0) * 16, ((int64_t)(t_3) - 1) * 16 + 1, l_4) && tn_fits_int(t_8, (int64_t)(0) * 16, ((int64_t)(t_3) - 1) * 16 + 1) && tn_fits_int(t_10, (int64_t)(0) * 16, ((int64_t)(t_3) - 1) * 16 + 1) && tn_fits(t_10, (int64_t)(0) * 16, ((int64_t)(t_3) - 1) * 16 + 1, l_4), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_3; v2++) {
int64_t t_11 = (((int64_t)v2 * (int64_t)16) + (int64_t)3);
((float *)d_4)[t_11] = (-1.0f);
int64_t t_12 = (((int64_t)v2 * (int64_t)16) + (int64_t)7);
((float *)d_4)[t_12] = (1.0f);
}
} else {
for (v2 = 0; v2 < t_3; v2++) {
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(v2, 16, &t_13), 0)) tn_panic(217, 16508780967, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_13, 3, &t_14), 0)) tn_panic(217, 16508780967, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_4, 0)) tn_panic(1, 16508780967, t_15, l_4);
((float *)d_4)[t_15] = (-1.0f);
int32_t t_16; if (__builtin_expect(__builtin_mul_overflow(v2, 16, &t_16), 0)) tn_panic(217, 16508780968, 0, 0);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_16, 7, &t_17), 0)) tn_panic(217, 16508780968, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_4, 0)) tn_panic(1, 16508780968, t_18, l_4);
((float *)d_4)[t_18] = (1.0f);
}

}

return v1;
}
static tn_arr * f__all_free(int64_t v0) {
tn_arr * v1;
int32_t v2;
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 16508780975, v0, 4);
tn_arr * t_1 = tn_arr_fill(((int32_t)v0), &(uint32_t){ INT64_C(0) }, 4, 16508780975);
v1 = t_1;
if (__builtin_expect((int32_t)v0 != v0, 0)) tn_panic(17, 16508780976, v0, 4);
int32_t t_2 = ((int32_t)v0);
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_4 = (int64_t)v2;
int64_t t_5 = ((v0 - INT64_C(1)) - ((int64_t)v2));
if (__builtin_expect((uint32_t)t_5 != t_5, 0)) tn_panic(17, 16508780976, t_5, 5);
((uint32_t *)d_3)[t_4] = t_5;
}
} else {
for (v2 = 0; v2 < t_2; v2++) {
int64_t t_6 = (int64_t)v2;
int64_t t_7 = ((v0 - INT64_C(1)) - ((int64_t)v2));
if (__builtin_expect((uint32_t)t_7 != t_7, 0)) tn_panic(17, 16508780976, t_7, 5);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_3, 0)) tn_panic(1, 16508780976, t_6, l_3);
((uint32_t *)d_3)[t_6] = t_7;
}

}

return v1;
}
static inline int64_t f__indices(S_graph_cloud_Cloud * v0, int64_t v1, tn_str * v2) {
uint8_t v3;
tn_arr * v4;
int32_t v5;
int64_t v6;
int32_t v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f0;
uint8_t t_3 = f__is_wide(t_2);
v3 = t_3;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16508780983, v1, 4);
int32_t t_4;
uint8_t t_5 = v3;
switch (t_5) {
case INT64_C(1):
{
t_4 = 6;
break;
}
default: {
t_4 = 3;
break;
}
}
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v1), t_4, &t_6), 0)) tn_panic(217, 16508780983, 0, 0);
tn_arr * t_7 = tn_arr_fill(t_6, &(uint32_t){ INT64_C(0) }, 4, 16508780983);
v4 = t_7;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16508780984, v1, 4);
int32_t t_8 = ((int32_t)v1);
int64_t l_9 = v4->len; void *d_9 = (void *)v4->p;
int64_t t_10 = INT64_C(0) * 3;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_10, (int64_t)(0) * 3, ((int64_t)(t_8) - 1) * 3 + 1) && tn_fits(t_10, (int64_t)(0) * 3, ((int64_t)(t_8) - 1) * 3 + 1, l_9), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_8; v5++) {
v6 = (((int64_t)((int64_t)v5)) * INT64_C(4));
if (v3) {
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v5, 6, &t_11), 0)) tn_panic(217, 16508780987, 0, 0);
v7 = t_11;
int64_t t_12 = (int64_t)v7;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508780988, v6, 5);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780988, t_12, l_9);
((uint32_t *)d_9)[t_12] = v6;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_13), 0)) tn_panic(217, 16508780989, 0, 0);
int64_t t_14 = (int64_t)t_13;
int64_t t_15 = (v6 + INT64_C(1));
if (__builtin_expect((uint32_t)t_15 != t_15, 0)) tn_panic(17, 16508780989, t_15, 5);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780989, t_14, l_9);
((uint32_t *)d_9)[t_14] = t_15;
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_16), 0)) tn_panic(217, 16508780990, 0, 0);
int64_t t_17 = (int64_t)t_16;
int64_t t_18 = (v6 + INT64_C(2));
if (__builtin_expect((uint32_t)t_18 != t_18, 0)) tn_panic(17, 16508780990, t_18, 5);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780990, t_17, l_9);
((uint32_t *)d_9)[t_17] = t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_19), 0)) tn_panic(217, 16508780991, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508780991, v6, 5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780991, t_20, l_9);
((uint32_t *)d_9)[t_20] = v6;
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v7, 4, &t_21), 0)) tn_panic(217, 16508780992, 0, 0);
int64_t t_22 = (int64_t)t_21;
int64_t t_23 = (v6 + INT64_C(2));
if (__builtin_expect((uint32_t)t_23 != t_23, 0)) tn_panic(17, 16508780992, t_23, 5);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780992, t_22, l_9);
((uint32_t *)d_9)[t_22] = t_23;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v7, 5, &t_24), 0)) tn_panic(217, 16508780993, 0, 0);
int64_t t_25 = (int64_t)t_24;
int64_t t_26 = (v6 + INT64_C(3));
if (__builtin_expect((uint32_t)t_26 != t_26, 0)) tn_panic(17, 16508780993, t_26, 5);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780993, t_25, l_9);
((uint32_t *)d_9)[t_25] = t_26;
} else {
int64_t t_27 = ((int64_t)v5 * (int64_t)3);
int64_t t_28 = (v6 | ((int64_t)((uint64_t)(v6 + INT64_C(1)) << (16 & 63))));
if (__builtin_expect((uint32_t)t_28 != t_28, 0)) tn_panic(17, 16508780995, t_28, 5);
((uint32_t *)d_9)[t_27] = t_28;
int32_t t_29; if (__builtin_expect(__builtin_mul_overflow(v5, 3, &t_29), 0)) tn_panic(217, 16508780996, 0, 0);
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(t_29, 1, &t_30), 0)) tn_panic(217, 16508780996, 0, 0);
int64_t t_31 = (int64_t)t_30;
int64_t t_32 = ((v6 + INT64_C(2)) | ((int64_t)((uint64_t)v6 << (16 & 63))));
if (__builtin_expect((uint32_t)t_32 != t_32, 0)) tn_panic(17, 16508780996, t_32, 5);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780996, t_31, l_9);
((uint32_t *)d_9)[t_31] = t_32;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(v5, 3, &t_33), 0)) tn_panic(217, 16508780997, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, 2, &t_34), 0)) tn_panic(217, 16508780997, 0, 0);
int64_t t_35 = (int64_t)t_34;
int64_t t_36 = ((v6 + INT64_C(2)) | ((int64_t)((uint64_t)(v6 + INT64_C(3)) << (16 & 63))));
if (__builtin_expect((uint32_t)t_36 != t_36, 0)) tn_panic(17, 16508780997, t_36, 5);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780997, t_35, l_9);
((uint32_t *)d_9)[t_35] = t_36;
}
}
} else {
for (v5 = 0; v5 < t_8; v5++) {
v6 = (((int64_t)((int64_t)v5)) * INT64_C(4));
if (v3) {
int32_t t_37; if (__builtin_expect(__builtin_mul_overflow(v5, 6, &t_37), 0)) tn_panic(217, 16508780987, 0, 0);
v7 = t_37;
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508780988, v6, 5);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780988, t_38, l_9);
((uint32_t *)d_9)[t_38] = v6;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_39), 0)) tn_panic(217, 16508780989, 0, 0);
int64_t t_40 = (int64_t)t_39;
int64_t t_41 = (v6 + INT64_C(1));
if (__builtin_expect((uint32_t)t_41 != t_41, 0)) tn_panic(17, 16508780989, t_41, 5);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780989, t_40, l_9);
((uint32_t *)d_9)[t_40] = t_41;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_42), 0)) tn_panic(217, 16508780990, 0, 0);
int64_t t_43 = (int64_t)t_42;
int64_t t_44 = (v6 + INT64_C(2));
if (__builtin_expect((uint32_t)t_44 != t_44, 0)) tn_panic(17, 16508780990, t_44, 5);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780990, t_43, l_9);
((uint32_t *)d_9)[t_43] = t_44;
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_45), 0)) tn_panic(217, 16508780991, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508780991, v6, 5);
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780991, t_46, l_9);
((uint32_t *)d_9)[t_46] = v6;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v7, 4, &t_47), 0)) tn_panic(217, 16508780992, 0, 0);
int64_t t_48 = (int64_t)t_47;
int64_t t_49 = (v6 + INT64_C(2));
if (__builtin_expect((uint32_t)t_49 != t_49, 0)) tn_panic(17, 16508780992, t_49, 5);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780992, t_48, l_9);
((uint32_t *)d_9)[t_48] = t_49;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v7, 5, &t_50), 0)) tn_panic(217, 16508780993, 0, 0);
int64_t t_51 = (int64_t)t_50;
int64_t t_52 = (v6 + INT64_C(3));
if (__builtin_expect((uint32_t)t_52 != t_52, 0)) tn_panic(17, 16508780993, t_52, 5);
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780993, t_51, l_9);
((uint32_t *)d_9)[t_51] = t_52;
} else {
int32_t t_53; if (__builtin_expect(__builtin_mul_overflow(v5, 3, &t_53), 0)) tn_panic(217, 16508780995, 0, 0);
int64_t t_54 = (int64_t)t_53;
int64_t t_55 = (v6 | ((int64_t)((uint64_t)(v6 + INT64_C(1)) << (16 & 63))));
if (__builtin_expect((uint32_t)t_55 != t_55, 0)) tn_panic(17, 16508780995, t_55, 5);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780995, t_54, l_9);
((uint32_t *)d_9)[t_54] = t_55;
int32_t t_56; if (__builtin_expect(__builtin_mul_overflow(v5, 3, &t_56), 0)) tn_panic(217, 16508780996, 0, 0);
int32_t t_57; if (__builtin_expect(__builtin_add_overflow(t_56, 1, &t_57), 0)) tn_panic(217, 16508780996, 0, 0);
int64_t t_58 = (int64_t)t_57;
int64_t t_59 = ((v6 + INT64_C(2)) | ((int64_t)((uint64_t)v6 << (16 & 63))));
if (__builtin_expect((uint32_t)t_59 != t_59, 0)) tn_panic(17, 16508780996, t_59, 5);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780996, t_58, l_9);
((uint32_t *)d_9)[t_58] = t_59;
int32_t t_60; if (__builtin_expect(__builtin_mul_overflow(v5, 3, &t_60), 0)) tn_panic(217, 16508780997, 0, 0);
int32_t t_61; if (__builtin_expect(__builtin_add_overflow(t_60, 2, &t_61), 0)) tn_panic(217, 16508780997, 0, 0);
int64_t t_62 = (int64_t)t_61;
int64_t t_63 = ((v6 + INT64_C(2)) | ((int64_t)((uint64_t)(v6 + INT64_C(3)) << (16 & 63))));
if (__builtin_expect((uint32_t)t_63 != t_63, 0)) tn_panic(17, 16508780997, t_63, 5);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_9, 0)) tn_panic(1, 16508780997, t_62, l_9);
((uint32_t *)d_9)[t_62] = t_63;
}
}

}

S_gpu_Gpu * t_64 = v0->f2;
int32_t t_65 = f_create_words(t_64, 1, v4, 0, v2);
int64_t t_66 = ((int64_t)t_65);
tn_release(mark); tn_del_out(dr_1); return t_66;
}
static inline int64_t f__soft_spot(S_gpu_Gpu * v0) {
tn_arr * v1;
int32_t v2;
int32_t v3;
float v4;
float v5;
float v6;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_fill(((32 * 32) * 4), &(uint8_t){ 255 }, 1, 5149, 16508781004);
v1 = t_2;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
{
for (v2 = 0; v2 < 32; v2++) {
int64_t t_4 = v2;
int64_t t_5 = 32;
int64_t t_6 = t_4 * t_5;
int64_t t_7 = INT64_C(0) + t_6;
int64_t t_8 = t_7 * 4;
int64_t t_9 = 3;
int64_t t_10 = t_8 + t_9;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_10, (int64_t)(0) * 4, ((int64_t)(32) - 1) * 4 + 1, l_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < 32; v3++) {
v4 = (((((float)v3) + (0.5f)) - (16.0f)) / (16.0f));
v5 = (((((float)v2) + (0.5f)) - (16.0f)) / (16.0f));
float t_11 = sqrtf(((v4 * v4) + (v5 * v5)));
float t_12 = tn_max_f32((((1.0f) - t_11) * (2.0f)), (0.0f));
float t_13 = tn_min_f32(t_12, (1.0f));
v6 = t_13;
int64_t t_14 = (((((int64_t)v2 * (int64_t)32) + (int64_t)v3) * (int64_t)4) + (int64_t)3);
double t_15 = floor((((double)(v6 * (255.0f))) + (0.5)));
int32_t t_16 = tn_f2i32(t_15);
if (__builtin_expect((uint8_t)t_16 != t_16, 0)) tn_panic(17, 16508781010, t_16, 1);
((tn_u8 *)d_3)[t_14] = t_16;
}
} else {
for (v3 = 0; v3 < 32; v3++) {
v4 = (((((float)v3) + (0.5f)) - (16.0f)) / (16.0f));
v5 = (((((float)v2) + (0.5f)) - (16.0f)) / (16.0f));
float t_17 = sqrtf(((v4 * v4) + (v5 * v5)));
float t_18 = tn_max_f32((((1.0f) - t_17) * (2.0f)), (0.0f));
float t_19 = tn_min_f32(t_18, (1.0f));
v6 = t_19;
int64_t t_20 = (((((int64_t)v2 * (int64_t)32) + (int64_t)v3) * (int64_t)4) + (int64_t)3);
double t_21 = floor((((double)(v6 * (255.0f))) + (0.5)));
int32_t t_22 = tn_f2i32(t_21);
if (__builtin_expect((uint8_t)t_22 != t_22, 0)) tn_panic(17, 16508781010, t_22, 1);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_3, 0)) tn_panic(1, 16508781010, t_20, l_3);
((tn_u8 *)d_3)[t_20] = t_22;
}

}

}

}

static const struct { int32_t len; char d[26]; } s_23 = { 25, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,111,102,116,32,115,112,114,105,116,101,0 } };
S_gpu_draw_TextureDesc * t_24 = f_texture_desc(32, 32, 0, 1, ((tn_str *)&s_23));
int32_t t_25 = f_create_texture(v0, t_24, v1);
int64_t t_26 = ((int64_t)t_25);
tn_release(mark); tn_del_out(dr_1); return t_26;
}
static inline tn_arr * f__first_view(void) {
tn_arr * v0;
tn_arr * t_1 = tn_del_arr_fill(28, &(float){ (0.0f) }, 4, 5157, 16508781017);
v0 = t_1;
int64_t t_2 = (int64_t)19;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508781018, t_2, v0->len);
((float *)v0->p)[t_2] = (1.0f);
int64_t t_3 = ((int64_t)22 + (int64_t)1);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508781019, t_3, v0->len);
((float *)v0->p)[t_3] = (1.0f);
int64_t t_4 = (int64_t)25;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508781020, t_4, v0->len);
((float *)v0->p)[t_4] = (1.0f);
int64_t t_5 = ((int64_t)25 + (int64_t)1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508781021, t_5, v0->len);
((float *)v0->p)[t_5] = (1.0f);
return v0;
}
static S_graph_cloud_Cloud * f_cloud_graph_cloud(S_gpu_Gpu * v0, tn_arr * v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, void * v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
S_graph_cloud_Cloud * v12;
tn_arr * v13;
int32_t v14;
tn_arr * t_1 = tn_del_arr_fill(14, &(int64_t){ INT64_C(0) }, 8, 5158, 16508781027);
v7 = t_1;
void * t_2 = f__long_graph_cloud(v7, INT64_C(0));
int64_t t_3 = (int64_t)10;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781028, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
void * t_5 = f_pointer_gpu(t_4);
f__copy_graph_cloud(t_2, t_5, (INT64_C(14) * INT64_C(8)));
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781029, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16508781029, t_7, 4);
v8 = ((int32_t)t_7);
int32_t t_8;
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781030, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
uint8_t t_11 = (t_10 == INT64_C(0));
switch (t_11) {
case INT64_C(1):
{
t_8 = v8;
break;
}
default: {
t_8 = 0;
break;
}
}
v9 = t_8;
tn_arr * t_12 = tn_del_arr_fill(42, &(float){ (0.0f) }, 4, 5157, 16508781031);
v10 = t_12;
int64_t l_13 = v10->len; void *d_13 = (void *)v10->p;
int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 42, l_13) && tn_fits(INT64_C(0), 0, 42, l_14), 1), 1, 1.0)) {
for (v11 = 0; v11 < 42; v11++) {
int64_t t_15 = (int64_t)v11;
float t_16 = ((float *)d_14)[(int64_t)v11];
((float *)d_13)[t_15] = t_16;
}
} else {
for (v11 = 0; v11 < 42; v11++) {
int64_t t_17 = (int64_t)v11;
int64_t t_18 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_14, 0)) tn_panic(1, 16508781032, t_18, l_14);
float t_19 = ((float *)d_14)[t_18];
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_13, 0)) tn_panic(1, 16508781032, t_17, l_13);
((float *)d_13)[t_17] = t_19;
}

}

tn_arr * t_20 = tn_del_arr_fill(82, &(int64_t){ INT64_C(0) }, 8, 5158, 16508781034);
tn_arr * t_21 = tn_del_arr_fill(51, &(int64_t){ INT64_C(0) }, 8, 5158, 16508781034);
tn_arr * t_22 = tn_del_arr_fill(14, &(int32_t){ 0 }, 4, 5154, 16508781034);
tn_arr * t_23 = tn_del_arr_fill(8, &(float){ (0.0f) }, 4, 5157, 16508781034);
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(v9, 8, &t_24), 0)) tn_panic(217, 16508781034, 0, 0);
tn_arr * t_25 = tn_del_arr_fill(t_24, &(float){ (0.0f) }, 4, 5157, 16508781034);
int64_t t_26;
int64_t t_27 = (int64_t)8;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781035, t_27, v1->len);
int64_t t_28 = ((int64_t *)v1->p)[t_27];
uint8_t t_29 = (t_28 != INT64_C(0));
switch (t_29) {
case INT64_C(1):
{
t_26 = INT64_C(0);
break;
}
default: {
int64_t t_30 = ((int64_t)13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781035, t_30, v1->len);
int64_t t_31 = ((int64_t *)v1->p)[t_30];
t_26 = ((t_31 - INT64_C(4)) * INT64_C(4));
break;
}
}
int64_t t_32;
int64_t t_33 = (int64_t)13;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781035, t_33, v2->len);
float t_34 = ((float *)v2->p)[t_33];
uint8_t t_35 = (t_34 != (0.0f));
switch (t_35) {
case INT64_C(1):
{
t_32 = (INT64_C(2056) - INT64_C(4));
break;
}
default: {
t_32 = INT64_C(0);
break;
}
}
tn_arr * t_36 = tn_del_arr_fill(v9, &(float){ (-1.0f) }, 4, 5157, 16508781036);
int32_t t_37; if (__builtin_expect(__builtin_add_overflow(v9, 64, &t_37), 0)) tn_panic(217, 16508781036, 0, 0);
int32_t t_38 = (t_37 - 1);
tn_arr * t_39 = tn_del_arr_fill((t_38 / 64), &(int32_t){ 0 }, 4, 5154, 16508781036);
tn_arr * t_40 = tn_del_arr_fill(v9, &(int64_t){ INT64_C(0) }, 8, 5158, 16508781036);
tn_arr * t_41 = tn_arr_fill(v9, &(uint32_t){ INT64_C(0) }, 4, 16508781036);
tn_arr * t_42 = tn_arr_fill(v9, &(uint32_t){ INT64_C(0) }, 4, 16508781036);
tn_arr * t_43 = tn_arr_fill(v9, &(uint32_t){ INT64_C(0) }, 4, 16508781036);
tn_arr * t_44 = tn_arr_fill(v9, &(uint32_t){ INT64_C(0) }, 4, 16508781037);
tn_arr * t_45 = tn_del_arr_fill(v9, &(int64_t){ INT64_C(0) }, 8, 5158, 16508781037);
tn_arr * t_46 = tn_del_arr_new(0, 0, 4, 5157, 16508781037);
tn_arr * t_47 = tn_del_arr_new(0, 0, 4, 5157, 16508781037);
tn_arr * t_48 = tn_arr_new(0, 4, 16508781037);
tn_arr * t_49 = tn_del_arr_new(0, 0, 8, 5158, 16508781037);
tn_arr * t_50 = tn_del_arr_fill(256, &(int64_t){ INT64_C(0) }, 8, 5158, 16508781037);
tn_arr * t_51 = tn_del_arr_new(0, 0, 8, 5159, 16508781038);
tn_arr * t_52 = tn_del_arr_new(0, 0, 8, 5158, 16508781038);
tn_arr * t_53 = f__first_view();
tn_arr * t_54 = tn_del_arr_fill(38, &(float){ (0.0f) }, 4, 5157, 16508781038);
tn_arr * t_55 = tn_del_arr_new(0, 6, 4, 5157, 16508781038);
((float *)t_55->p)[0] = (0.0f);
((float *)t_55->p)[1] = (1.0f);
((float *)t_55->p)[2] = (0.0f);
((float *)t_55->p)[3] = (1.0f);
((float *)t_55->p)[4] = (1.0f);
((float *)t_55->p)[5] = (1.0f);
tn_arr * t_56 = tn_del_arr_fill(4, &(float){ (0.0f) }, 4, 5157, 16508781038);
tn_arr * t_57 = tn_arr_fill(92, &(uint32_t){ INT64_C(0) }, 4, 16508781039);
tn_arr * t_58 = tn_del_arr_new(0, 0, 8, 5158, 16508781039);
S_graph_cloud_Cloud * t_59 = tn_alloc(sizeof(S_graph_cloud_Cloud));
t_59->f0 = t_20;
t_59->f1 = t_21;
t_59->f2 = v0;
t_59->f3 = v6;
t_59->f4 = v7;
t_59->f5 = t_22;
t_59->f6 = v10;
t_59->f7 = t_23;
t_59->f8 = t_25;
t_59->f9 = (t_26 + t_32);
t_59->f10 = t_36;
t_59->f11 = t_39;
t_59->f12 = t_40;
t_59->f13 = t_41;
t_59->f14 = t_42;
t_59->f15 = t_43;
t_59->f16 = t_44;
t_59->f17 = t_45;
t_59->f18 = t_46;
t_59->f19 = t_47;
t_59->f20 = t_48;
t_59->f21 = t_49;
t_59->f22 = t_50;
t_59->f23 = t_51;
t_59->f24 = t_52;
t_59->f25 = 0;
t_59->f26 = (0.0);
t_59->f27 = t_53;
t_59->f28 = t_54;
t_59->f29 = t_55;
t_59->f30 = t_56;
t_59->f31 = t_57;
t_59->f32 = t_58;
t_59->f33 = 0;
t_59->f34 = 0;
v12 = t_59;
tn_arr * t_60 = v12->f0;
v13 = t_60;
int64_t t_61 = (int64_t)2;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781042, t_61, v13->len);
((int64_t *)v13->p)[t_61] = ((int64_t)v8);
int64_t t_62 = (int64_t)9;
int64_t t_63 = (int64_t)5;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781043, t_63, v1->len);
int64_t t_64 = ((int64_t *)v1->p)[t_63];
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781043, t_62, v13->len);
((int64_t *)v13->p)[t_62] = t_64;
int64_t t_65 = (int64_t)6;
int64_t t_66 = (int64_t)3;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781044, t_66, v1->len);
int64_t t_67 = ((int64_t *)v1->p)[t_66];
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781044, t_65, v13->len);
((int64_t *)v13->p)[t_65] = t_67;
int64_t t_68 = (int64_t)7;
int64_t t_69 = (int64_t)4;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781045, t_69, v1->len);
int64_t t_70 = ((int64_t *)v1->p)[t_69];
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781045, t_68, v13->len);
((int64_t *)v13->p)[t_68] = t_70;
int64_t t_71 = (int64_t)80;
int64_t t_72 = (int64_t)7;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781046, t_72, v1->len);
int64_t t_73 = ((int64_t *)v1->p)[t_72];
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781046, t_71, v13->len);
((int64_t *)v13->p)[t_71] = t_73;
int64_t t_74 = (int64_t)79;
int64_t t_75 = (int64_t)7;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781047, t_75, v1->len);
int64_t t_76 = ((int64_t *)v1->p)[t_75];
uint8_t t_77 = (t_76 != INT64_C(0));
if (t_77) {
int64_t t_78 = ((int64_t)20 + (int64_t)14);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781047, t_78, v2->len);
float t_79 = ((float *)v2->p)[t_78];
t_77 = (t_79 != (0.0f));
}
int64_t t_80 = f_yes_gpu(t_77);
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781047, t_74, v13->len);
((int64_t *)v13->p)[t_74] = t_80;
int64_t t_81 = (int64_t)81;
int64_t t_82 = (int64_t)7;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781048, t_82, v1->len);
int64_t t_83 = ((int64_t *)v1->p)[t_82];
uint8_t t_84 = (t_83 != INT64_C(0));
if (t_84) {
int64_t t_85 = ((int64_t)20 + (int64_t)15);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781048, t_85, v2->len);
float t_86 = ((float *)v2->p)[t_85];
t_84 = (t_86 != (0.0f));
}
int64_t t_87 = f_yes_gpu(t_84);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781048, t_81, v13->len);
((int64_t *)v13->p)[t_81] = t_87;
int64_t t_88 = (int64_t)34;
int64_t t_89 = (int64_t)17;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781049, t_89, v2->len);
float t_90 = ((float *)v2->p)[t_89];
int64_t t_91 = f_yes_gpu((t_90 != (0.0f)));
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781049, t_88, v13->len);
((int64_t *)v13->p)[t_88] = t_91;
int64_t t_92 = (int64_t)35;
int64_t t_93 = (int64_t)9;
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781050, t_93, v1->len);
int64_t t_94 = ((int64_t *)v1->p)[t_93];
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781050, t_92, v13->len);
((int64_t *)v13->p)[t_92] = t_94;
int64_t t_95 = (int64_t)43;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781051, t_95, v13->len);
((int64_t *)v13->p)[t_95] = INT64_C(1);
int64_t t_96 = (int64_t)47;
tn_arr * t_97 = v12->f10;
void * t_98 = f__number_graph_cloud(t_97, INT64_C(0));
int64_t t_99 = f_address_gpu(t_98);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781052, t_96, v13->len);
((int64_t *)v13->p)[t_96] = t_99;
int64_t t_100 = (int64_t)48;
tn_arr * t_101 = v12->f13;
void * t_102 = f__word_graph_cloud(t_101, INT64_C(0));
int64_t t_103 = f_address_gpu(t_102);
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781053, t_100, v13->len);
((int64_t *)v13->p)[t_100] = t_103;
int64_t t_104 = (int64_t)49;
tn_arr * t_105 = v12->f12;
void * t_106 = f__long_graph_cloud(t_105, INT64_C(0));
int64_t t_107 = f_address_gpu(t_106);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781054, t_104, v13->len);
((int64_t *)v13->p)[t_104] = t_107;
int64_t l_108 = v13->len; void *d_108 = (void *)v13->p;
char *m_109 = tn_mark();
int64_t dr_110 = tn_del_in();
{
for (v14 = 0; v14 < 1; v14++) { tn_release(m_109); tn_del_round(dr_110);
uint8_t t_111 = f__make_graph_cloud(v12, v1, v3, v4, v5);
if (t_111) {
int64_t t_112 = (int64_t)0;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)l_108, 0)) tn_panic(1, 16508781056, t_112, l_108);
((int64_t *)d_108)[t_112] = INT64_C(1);
}
}
tn_release(m_109); tn_del_round(dr_110);
}
 tn_del_out(dr_110);
return v12;
}
static inline uint8_t f__make_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4) {
tn_arr * v5;
S_gpu_Gpu * v6;
uint8_t v7;
int64_t v8;
int64_t v9;
tn_arr * v10;
int32_t v11;
tn_arr * v12;
tn_arr * v13;
tn_arr * v14;
uint8_t v15;
int32_t v16;
tn_arr * t_1 = v0->f0;
v5 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v6 = t_2;
int64_t t_3 = (int64_t)5;
int64_t t_4 = (int64_t)2;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781066, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
uint8_t t_6 = (t_5 != INT64_C(0));
if (t_6) {
uint8_t t_7 = f_can_gpu(v6, 19);
t_6 = t_7;
}
int64_t t_8 = f_yes_gpu(t_6);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781066, t_3, v5->len);
((int64_t *)v5->p)[t_3] = t_8;
int64_t t_9 = (int64_t)3;
int64_t t_10 = (int64_t)1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781067, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
uint8_t t_12 = (t_11 != INT64_C(0));
if (t_12) {
int64_t t_13 = (int64_t)5;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781067, t_13, v5->len);
int64_t t_14 = ((int64_t *)v5->p)[t_13];
t_12 = (t_14 != INT64_C(0));
}
int64_t t_15 = f_yes_gpu(t_12);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781067, t_9, v5->len);
((int64_t *)v5->p)[t_9] = t_15;
int64_t t_16 = (int64_t)3;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781068, t_16, v5->len);
int64_t t_17 = ((int64_t *)v5->p)[t_16];
v7 = (t_17 != INT64_C(0));
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781069, t_18, v1->len);
int64_t t_19 = ((int64_t *)v1->p)[t_18];
uint8_t t_20 = (t_19 != INT64_C(0));
if (t_20) {
t_20 = (!v7);
}
if (t_20) {
uint8_t t_21 = f__fail_graph_cloud(v0, INT64_C(27));
return t_21;
}
tn_arr * t_22 = v0->f1;
int64_t t_23 = (int64_t)4;
int64_t t_24 = (int64_t)3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781070, t_24, v5->len);
int64_t t_25 = ((int64_t *)v5->p)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16508781070, t_23, t_22->len);
((int64_t *)t_22->p)[t_23] = t_25;
int64_t t_26 = (int64_t)4;
uint8_t t_27 = v7;
if (t_27) {
uint8_t t_28 = f_can_gpu(v6, 7);
t_27 = t_28;
}
int64_t t_29 = f_yes_gpu(t_27);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781071, t_26, v5->len);
((int64_t *)v5->p)[t_26] = t_29;
int64_t t_30 = (int64_t)8;
int64_t t_31 = (int64_t)6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781072, t_31, v1->len);
int64_t t_32 = ((int64_t *)v1->p)[t_31];
uint8_t t_33 = (t_32 != INT64_C(0));
if (t_33) {
t_33 = (!v7);
}
uint8_t t_34 = t_33;
if (t_34) {
int64_t t_35 = (int64_t)7;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781072, t_35, v1->len);
int64_t t_36 = ((int64_t *)v1->p)[t_35];
t_34 = (t_36 == INT64_C(0));
}
int64_t t_37 = f_yes_gpu(t_34);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781072, t_30, v5->len);
((int64_t *)v5->p)[t_30] = t_37;
int64_t t_38 = (int64_t)38;
int64_t t_39 = (int64_t)8;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781073, t_39, v5->len);
int64_t t_40 = ((int64_t *)v5->p)[t_39];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781073, t_38, v5->len);
((int64_t *)v5->p)[t_38] = t_40;
int64_t t_41 = (int64_t)1;
int64_t t_42;
int64_t t_43 = (int64_t)4;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781074, t_43, v5->len);
int64_t t_44 = ((int64_t *)v5->p)[t_43];
uint8_t t_45 = (t_44 != INT64_C(0));
switch (t_45) {
case INT64_C(1):
{
int64_t t_46 = (int64_t)2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781074, t_46, v5->len);
int64_t t_47 = ((int64_t *)v5->p)[t_46];
int64_t t_48 = f_first_room(t_47);
t_42 = t_48;
break;
}
default: {
int64_t t_49 = (int64_t)2;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781074, t_49, v5->len);
int64_t t_50 = ((int64_t *)v5->p)[t_49];
t_42 = t_50;
break;
}
}
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781074, t_41, v5->len);
((int64_t *)v5->p)[t_41] = t_42;
int64_t t_51 = (int64_t)1;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781075, t_51, v5->len);
int64_t t_52 = ((int64_t *)v5->p)[t_51];
v8 = t_52;
void * t_53 = v0->f3;
int64_t t_54 = f_ask_gpu(t_53, 0, INT64_C(0), INT64_C(0));
if ((t_54 == INT64_C(0))) {
uint8_t t_55 = f__fail_graph_cloud(v0, INT64_C(28));
return t_55;
}
int64_t t_56 = f__charge(v0, v8);
v9 = t_56;
void * t_57 = v0->f3;
int64_t t_58 = f_ask_gpu(t_57, 1, v9, INT64_C(1));
if ((t_58 == INT64_C(0))) {
tn_arr * t_59 = v0->f1;
int64_t t_60 = (int64_t)47;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 16508781079, t_60, t_59->len);
int64_t t_61 = ((int64_t *)t_59->p)[t_60];
((int64_t *)t_59->p)[t_60] = (t_61 + INT64_C(1));
uint8_t t_62 = f__fail_graph_cloud(v0, INT64_C(29));
return t_62;
}
int64_t t_63 = (int64_t)24;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781082, t_63, v5->len);
((int64_t *)v5->p)[t_63] = v9;
int64_t t_64 = (int64_t)8;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781084, t_64, v1->len);
int64_t t_65 = ((int64_t *)v1->p)[t_64];
if ((t_65 != INT64_C(0))) {
int64_t t_66 = (int64_t)67;
void * t_67 = v0->f3;
int64_t t_68 = f_ask_gpu(t_67, 3, INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781085, t_66, v5->len);
((int64_t *)v5->p)[t_66] = t_68;
int64_t t_69 = (int64_t)67;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781086, t_69, v5->len);
int64_t t_70 = ((int64_t *)v5->p)[t_69];
if ((t_70 == INT64_C(0))) {
tn_arr * t_71 = v0->f1;
int64_t t_72 = (int64_t)47;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16508781087, t_72, t_71->len);
int64_t t_73 = ((int64_t *)t_71->p)[t_72];
((int64_t *)t_71->p)[t_72] = (t_73 + INT64_C(1));
uint8_t t_74 = f__fail_graph_cloud(v0, INT64_C(30));
return t_74;
}
int64_t t_75 = (int64_t)45;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781090, t_75, v5->len);
((int64_t *)v5->p)[t_75] = INT64_C(1);
int64_t t_76 = (int64_t)46;
void * t_77 = v0->f3;
int64_t t_78 = f_ask_gpu(t_77, 4, INT64_C(0), INT64_C(0));
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781091, t_76, v5->len);
((int64_t *)v5->p)[t_76] = t_78;
}
tn_arr * t_79 = tn_del_arr_new(0, 7, 4, 5154, 16508781093);
((int32_t *)t_79->p)[0] = 0;
((int32_t *)t_79->p)[1] = 1;
((int32_t *)t_79->p)[2] = 2;
((int32_t *)t_79->p)[3] = 3;
((int32_t *)t_79->p)[4] = 4;
((int32_t *)t_79->p)[5] = 9;
((int32_t *)t_79->p)[6] = 8;
v10 = t_79;
tn_arr * t_80 = v10;
int32_t t_81 = t_80->len;
for (int64_t it_80 = 0; it_80 < t_81; it_80++) {
v11 = ((int32_t *)t_80->p)[it_80];
uint8_t t_82 = (!v7);
if (t_82) {
uint8_t t_83 = (v11 == 0);
if (!t_83) {
t_83 = (v11 == 1);
}
uint8_t t_84 = t_83;
if (!t_84) {
t_84 = (v11 == 4);
}
t_82 = t_84;
}
if (t_82) {
continue;
}
int32_t t_85 = f__kernel_graph_cloud(v0, v11);
if ((t_85 == 0)) {
uint8_t t_86 = f__fail_graph_cloud(v0, INT64_C(100));
return t_86;
}
}


int64_t t_87 = (int64_t)53;
tn_arr * t_88 = f__dead_graph_cloud(v8);
static const struct { int32_t len; char d[30]; } s_89 = { 29, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,97,114,116,105,99,108,101,32,115,116,97,116,101,115,0 } };
int32_t t_90 = f_create_floats_gpu(v6, 2, t_88, 0, ((tn_str *)&s_89));
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781098, t_87, v5->len);
((int64_t *)v5->p)[t_87] = ((int64_t)t_90);
int64_t t_91 = (int64_t)54;
static const struct { int32_t len; char d[35]; } s_92 = { 34, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,97,114,116,105,99,108,101,32,115,112,97,119,110,32,113,117,101,117,101,0 } };
int64_t t_93 = f__storage_graph_cloud(v0, (v8 * INT64_C(64)), ((tn_str *)&s_92));
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781099, t_91, v5->len);
((int64_t *)v5->p)[t_91] = t_93;
int64_t t_94 = (int64_t)55;
int64_t t_95;
int64_t t_96 = (int64_t)8;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781100, t_96, v5->len);
int64_t t_97 = ((int64_t *)v5->p)[t_96];
uint8_t t_98 = (t_97 != INT64_C(0));
switch (t_98) {
case INT64_C(1):
{
t_95 = INT64_C(12);
break;
}
default: {
int64_t t_99;
uint8_t t_100 = v7;
switch (t_100) {
case INT64_C(1):
{
t_99 = INT64_C(8);
break;
}
default: {
t_99 = INT64_C(4);
break;
}
}
t_95 = t_99;
break;
}
}
static const struct { int32_t len; char d[26]; } s_101 = { 25, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,115,112,97,119,110,32,115,108,111,116,115,0 } };
int64_t t_102 = f__storage_graph_cloud(v0, (v8 * t_95), ((tn_str *)&s_101));
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781100, t_94, v5->len);
((int64_t *)v5->p)[t_94] = t_102;
if (v7) {
int64_t t_103 = (int64_t)56;
static const struct { int32_t len; char d[37]; } s_104 = { 36, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,104,121,115,105,99,97,108,32,115,111,117,114,99,101,32,111,119,110,101,114,115,0 } };
int64_t t_105 = f__storage_graph_cloud(v0, (v8 * INT64_C(8)), ((tn_str *)&s_104));
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781101, t_103, v5->len);
((int64_t *)v5->p)[t_103] = t_105;
}
int64_t t_106 = (int64_t)60;
static const struct { int32_t len; char d[27]; } s_107 = { 26, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,107,105,108,108,32,105,110,100,105,99,101,115,0 } };
int64_t t_108 = f__storage_graph_cloud(v0, (v8 * INT64_C(4)), ((tn_str *)&s_107));
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781102, t_106, v5->len);
((int64_t *)v5->p)[t_106] = t_108;
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 16508781103, v8, 4);
int32_t t_109; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v8), 8, &t_109), 0)) tn_panic(217, 16508781103, 0, 0);
tn_arr * t_110 = tn_del_arr_fill(t_109, &(float){ (0.0f) }, 4, 5157, 16508781103);
v12 = t_110;
int64_t t_111 = (int64_t)64;
static const struct { int32_t len; char d[34]; } s_112 = { 33, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,86,77,32,115,112,97,119,110,32,112,97,114,97,109,101,116,101,114,115,0 } };
int64_t t_113 = f__storage_graph_cloud(v0, (v8 * INT64_C(32)), ((tn_str *)&s_112));
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781104, t_111, v5->len);
((int64_t *)v5->p)[t_111] = t_113;
int64_t t_114 = (int64_t)65;
static const struct { int32_t len; char d[33]; } s_115 = { 32, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,86,77,32,108,105,118,101,32,112,97,114,97,109,101,116,101,114,115,0 } };
int32_t t_116 = f_create_floats_gpu(v6, 2, v12, 0, ((tn_str *)&s_115));
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781105, t_114, v5->len);
((int64_t *)v5->p)[t_114] = ((int64_t)t_116);
int64_t t_117 = (int64_t)66;
int64_t t_118 = (int64_t)11;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781106, t_118, v1->len);
int64_t t_119 = ((int64_t *)v1->p)[t_118];
void * t_120 = f_pointer_gpu(t_119);
int64_t t_121 = ((int64_t)11 + (int64_t)1);
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781106, t_121, v1->len);
int64_t t_122 = ((int64_t *)v1->p)[t_121];
static const struct { int32_t len; char d[35]; } s_123 = { 34, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,86,77,32,118,97,108,105,100,97,116,101,100,32,112,114,111,103,114,97,109,0 } };
int32_t t_124 = f_create_buffer_at(v6, 2, t_120, t_122, 0, ((tn_str *)&s_123));
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781106, t_117, v5->len);
((int64_t *)v5->p)[t_117] = ((int64_t)t_124);
int64_t t_125 = (int64_t)69;
static const struct { int32_t len; char d[44]; } s_126 = { 43, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,86,77,32,112,97,114,116,105,99,108,101,32,99,117,115,116,111,109,32,97,116,116,114,105,98,117,116,101,115,0 } };
int32_t t_127 = f_create_floats_gpu(v6, 2, v12, 0, ((tn_str *)&s_126));
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781107, t_125, v5->len);
((int64_t *)v5->p)[t_125] = ((int64_t)t_127);
int64_t t_128 = (int64_t)61;
int64_t t_129;
uint8_t t_130 = v7;
switch (t_130) {
case INT64_C(1):
{
tn_arr * t_131 = f__all_free(v8);
static const struct { int32_t len; char d[36]; } s_132 = { 35, { 83,112,101,99,116,114,97,70,88,32,112,101,114,115,105,115,116,101,110,116,32,71,80,85,32,102,114,101,101,32,115,116,97,99,107,0 } };
int64_t t_133 = f__words_graph_cloud(v0, t_131, ((tn_str *)&s_132));
t_129 = t_133;
break;
}
default: {
static const struct { int32_t len; char d[35]; } s_134 = { 34, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,108,105,118,101,45,115,108,111,116,32,103,97,116,104,101,114,32,109,97,112,0 } };
int64_t t_135 = f__storage_graph_cloud(v0, (v8 * INT64_C(4)), ((tn_str *)&s_134));
t_129 = t_135;
break;
}
}
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781108, t_128, v5->len);
((int64_t *)v5->p)[t_128] = t_129;
int64_t t_136 = (int64_t)45;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781109, t_136, v5->len);
int64_t t_137 = ((int64_t *)v5->p)[t_136];
if ((t_137 == INT64_C(0))) {
int64_t t_138 = (int64_t)67;
int64_t t_139 = (int64_t)13;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781110, t_139, v1->len);
int64_t t_140 = ((int64_t *)v1->p)[t_139];
void * t_141 = f_pointer_gpu(t_140);
int64_t t_142 = ((int64_t)13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781110, t_142, v1->len);
int64_t t_143 = ((int64_t *)v1->p)[t_142];
static const struct { int32_t len; char d[45]; } s_144 = { 44, { 83,112,101,99,116,114,97,70,88,32,105,109,109,117,116,97,98,108,101,32,109,97,116,101,114,105,97,108,32,97,110,100,32,83,68,70,32,115,111,117,114,99,101,115,0 } };
int32_t t_145 = f_create_buffer_at(v6, 2, t_141, (t_143 * INT64_C(4)), 0, ((tn_str *)&s_144));
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781110, t_138, v5->len);
((int64_t *)v5->p)[t_138] = ((int64_t)t_145);
}
if (v7) {
int64_t t_146 = (int64_t)57;
static const struct { int32_t len; char d[27]; } s_147 = { 26, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,105,118,101,32,108,105,115,116,32,65,0 } };
int64_t t_148 = f__storage_graph_cloud(v0, (v8 * INT64_C(4)), ((tn_str *)&s_147));
if (__builtin_expect((uint64_t)t_146 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781113, t_146, v5->len);
((int64_t *)v5->p)[t_146] = t_148;
int64_t t_149 = (int64_t)58;
static const struct { int32_t len; char d[27]; } s_150 = { 26, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,108,105,118,101,32,108,105,115,116,32,66,0 } };
int64_t t_151 = f__storage_graph_cloud(v0, (v8 * INT64_C(4)), ((tn_str *)&s_150));
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781114, t_149, v5->len);
((int64_t *)v5->p)[t_149] = t_151;
int64_t t_152 = (int64_t)59;
tn_arr * t_153 = tn_arr_new(3, 4, 16508781115);
((uint32_t *)t_153->p)[0] = INT64_C(1);
((uint32_t *)t_153->p)[1] = INT64_C(1);
((uint32_t *)t_153->p)[2] = INT64_C(1);
static const struct { int32_t len; char d[41]; } s_154 = { 40, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,99,111,109,112,117,116,101,32,100,105,115,112,97,116,99,104,32,97,114,103,117,109,101,110,116,115,0 } };
int64_t t_155 = f__words_graph_cloud(v0, t_153, ((tn_str *)&s_154));
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781115, t_152, v5->len);
((int64_t *)v5->p)[t_152] = t_155;
}
int32_t t_156;
uint8_t t_157 = v7;
switch (t_157) {
case INT64_C(1):
{
t_156 = 8;
break;
}
default: {
t_156 = 1;
break;
}
}
tn_arr * t_158 = tn_arr_fill(t_156, &(uint32_t){ INT64_C(0) }, 4, 16508781117);
v13 = t_158;
if (v7) {
int64_t t_159 = (int64_t)1;
if (__builtin_expect((uint32_t)v8 != v8, 0)) tn_panic(17, 16508781118, v8, 5);
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)v13->len, 0)) tn_panic(1, 16508781118, t_159, v13->len);
((uint32_t *)v13->p)[t_159] = v8;
}
int64_t t_160 = (int64_t)62;
static const struct { int32_t len; char d[33]; } s_161 = { 32, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,116,111,109,105,99,32,97,108,105,118,101,32,99,111,117,110,116,0 } };
int64_t t_162 = f__words_graph_cloud(v0, v13, ((tn_str *)&s_161));
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781119, t_160, v5->len);
((int64_t *)v5->p)[t_160] = t_162;
int32_t t_163;
tn_arr * t_164 = v0->f6;
int64_t t_165 = (int64_t)13;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)t_164->len, 0)) tn_panic(1, 16508781120, t_165, t_164->len);
float t_166 = ((float *)t_164->p)[t_165];
uint8_t t_167 = (t_166 != (0.0f));
switch (t_167) {
case INT64_C(1):
{
t_163 = (2056 / 4);
break;
}
default: {
t_163 = 1;
break;
}
}
tn_arr * t_168 = tn_arr_fill(t_163, &(uint32_t){ INT64_C(0) }, 4, 16508781120);
v14 = t_168;
int64_t t_169 = (int64_t)68;
static const struct { int32_t len; char d[47]; } s_170 = { 46, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,100,105,97,103,110,111,115,116,105,99,115,32,97,110,100,32,99,111,108,108,105,115,105,111,110,32,101,118,101,110,116,115,0 } };
int64_t t_171 = f__words_graph_cloud(v0, v14, ((tn_str *)&s_170));
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781121, t_169, v5->len);
((int64_t *)v5->p)[t_169] = t_171;
int64_t t_172 = (int64_t)63;
tn_arr * t_173 = tn_arr_new(5, 4, 16508781122);
((uint32_t *)t_173->p)[0] = INT64_C(0);
((uint32_t *)t_173->p)[1] = INT64_C(1);
((uint32_t *)t_173->p)[2] = INT64_C(0);
((uint32_t *)t_173->p)[3] = INT64_C(0);
((uint32_t *)t_173->p)[4] = INT64_C(0);
static const struct { int32_t len; char d[33]; } s_174 = { 32, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,117,116,104,111,114,101,100,32,100,114,97,119,32,97,114,103,115,0 } };
int64_t t_175 = f__words_graph_cloud(v0, t_173, ((tn_str *)&s_174));
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781122, t_172, v5->len);
((int64_t *)v5->p)[t_172] = t_175;
int64_t t_176 = (int64_t)6;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781123, t_176, v5->len);
int64_t t_177 = ((int64_t *)v5->p)[t_176];
v15 = (t_177 != INT64_C(0));
int64_t t_178 = (int64_t)70;
int64_t t_179;
uint8_t t_180 = v15;
switch (t_180) {
case INT64_C(1):
{
t_179 = INT64_C(1);
break;
}
default: {
t_179 = INT64_C(4);
break;
}
}
int64_t t_181 = f__corner_bytes(v5);
tn_str * t_182;
uint8_t t_183 = v15;
switch (t_183) {
case INT64_C(1):
{
static const struct { int32_t len; char d[36]; } s_184 = { 35, { 83,112,101,99,116,114,97,70,88,32,99,111,109,112,97,99,116,32,98,105,108,108,98,111,97,114,100,32,114,101,99,111,114,100,115,0 } };
t_182 = ((tn_str *)&s_184);
break;
}
default: {
static const struct { int32_t len; char d[28]; } s_185 = { 27, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,113,117,97,100,32,118,101,114,116,105,99,101,115,0 } };
t_182 = ((tn_str *)&s_185);
break;
}
}
int64_t t_186 = f__storage_graph_cloud(v0, ((v8 * t_179) * t_181), t_182);
if (__builtin_expect((uint64_t)t_178 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781124, t_178, v5->len);
((int64_t *)v5->p)[t_178] = t_186;
int64_t t_187 = (int64_t)71;
int64_t t_188;
uint8_t t_189 = v15;
switch (t_189) {
case INT64_C(1):
{
t_188 = INT64_C(1);
break;
}
default: {
t_188 = v8;
break;
}
}
static const struct { int32_t len; char d[32]; } s_190 = { 31, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,98,105,108,108,98,111,97,114,100,32,105,110,100,105,99,101,115,0 } };
int64_t t_191 = f__indices(v0, t_188, ((tn_str *)&s_190));
if (__builtin_expect((uint64_t)t_187 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781125, t_187, v5->len);
((int64_t *)v5->p)[t_187] = t_191;
int64_t t_192 = (int64_t)74;
int64_t t_193 = f__soft_spot(v6);
if (__builtin_expect((uint64_t)t_192 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781126, t_192, v5->len);
((int64_t *)v5->p)[t_192] = t_193;
uint8_t t_194 = f__make_picture(v0, v1);
uint8_t t_195 = (!t_194);
if (!t_195) {
uint8_t t_196 = f__make_pipeline(v0, v1, v2, v3, v4);
t_195 = (!t_196);
}
if (t_195) {
return 0;
}
tn_arr * t_197 = v0->f13;
int32_t t_198 = t_197->len;
int32_t t_199 = t_198;
tn_arr *r_200 = v0->f13; int64_t l_200 = r_200 ? r_200->len : 0; void *d_200 = r_200 ? r_200->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_199, l_200), 1), 1, 1.0)) {
for (v16 = 0; v16 < t_199; v16++) {
int64_t t_201 = (int64_t)v16;
int64_t t_202 = ((v8 - INT64_C(1)) - ((int64_t)v16));
if (__builtin_expect((uint32_t)t_202 != t_202, 0)) tn_panic(17, 16508781128, t_202, 5);
((uint32_t *)d_200)[t_201] = t_202;
}
} else {
for (v16 = 0; v16 < t_199; v16++) {
tn_arr * t_203 = v0->f13;
int64_t t_204 = (int64_t)v16;
int64_t t_205 = ((v8 - INT64_C(1)) - ((int64_t)v16));
if (__builtin_expect((uint32_t)t_205 != t_205, 0)) tn_panic(17, 16508781128, t_205, 5);
if (__builtin_expect((uint64_t)t_204 >= (uint64_t)t_203->len, 0)) tn_panic(1, 16508781128, t_204, t_203->len);
((uint32_t *)t_203->p)[t_204] = t_205;
}

}

int64_t t_206 = (int64_t)22;
tn_arr * t_207 = v0->f13;
int32_t t_208 = t_207->len;
if (__builtin_expect((uint64_t)t_206 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781129, t_206, v5->len);
((int64_t *)v5->p)[t_206] = ((int64_t)t_208);
tn_arr * t_209 = v0->f1;
int64_t t_210 = (int64_t)36;
int64_t t_211;
uint8_t t_212 = v15;
switch (t_212) {
case INT64_C(1):
{
t_211 = ((v8 * INT64_C(40)) + INT64_C(12));
break;
}
default: {
int64_t t_213;
uint8_t t_214 = f__is_wide(v5);
uint8_t t_215 = t_214;
switch (t_215) {
case INT64_C(1):
{
t_213 = INT64_C(4);
break;
}
default: {
t_213 = INT64_C(2);
break;
}
}
t_211 = (v8 * (INT64_C(160) + (INT64_C(6) * t_213)));
break;
}
}
int32_t t_216 = v14->len;
int64_t t_217 = ((((v8 * INT64_C(140)) + t_211) + ((INT64_C(32) * INT64_C(32)) * INT64_C(4))) + INT64_C(4)) + (INT64_C(4) * ((int64_t)((int64_t)t_216)));
int64_t t_218 = ((int64_t)11 + (int64_t)1);
if (__builtin_expect((uint64_t)t_218 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781130, t_218, v1->len);
int64_t t_219 = ((int64_t *)v1->p)[t_218];
int64_t t_220;
int64_t t_221 = (int64_t)45;
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781131, t_221, v5->len);
int64_t t_222 = ((int64_t *)v5->p)[t_221];
uint8_t t_223 = (t_222 != INT64_C(0));
switch (t_223) {
case INT64_C(1):
{
t_220 = INT64_C(0);
break;
}
default: {
int64_t t_224 = ((int64_t)13 + (int64_t)1);
if (__builtin_expect((uint64_t)t_224 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781131, t_224, v1->len);
int64_t t_225 = ((int64_t *)v1->p)[t_224];
t_220 = (t_225 * INT64_C(4));
break;
}
}
int64_t t_226;
uint8_t t_227 = v7;
switch (t_227) {
case INT64_C(1):
{
t_226 = ((v8 * INT64_C(20)) + INT64_C(40));
break;
}
default: {
t_226 = INT64_C(0);
break;
}
}
int64_t t_228;
int64_t t_229 = (int64_t)8;
if (__builtin_expect((uint64_t)t_229 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781131, t_229, v5->len);
int64_t t_230 = ((int64_t *)v5->p)[t_229];
uint8_t t_231 = (t_230 != INT64_C(0));
switch (t_231) {
case INT64_C(1):
{
t_228 = (v8 * INT64_C(8));
break;
}
default: {
t_228 = INT64_C(0);
break;
}
}
int64_t t_232;
int64_t t_233 = (int64_t)9;
if (__builtin_expect((uint64_t)t_233 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781131, t_233, v5->len);
int64_t t_234 = ((int64_t *)v5->p)[t_233];
uint8_t t_235 = (t_234 != INT64_C(0));
switch (t_235) {
case INT64_C(1):
{
t_232 = (v8 * INT64_C(64));
break;
}
default: {
t_232 = INT64_C(0);
break;
}
}
int64_t t_236 = (((((((t_217 + INT64_C(20)) + (v8 * INT64_C(64))) + t_219) + (v8 * INT64_C(32))) + t_220) + t_226) + t_228) + t_232;
if (__builtin_expect((uint64_t)t_210 >= (uint64_t)t_209->len, 0)) tn_panic(1, 16508781130, t_210, t_209->len);
((int64_t *)t_209->p)[t_210] = t_236;
return 1;
}
static inline uint8_t f__make_picture(S_graph_cloud_Cloud * v0, tn_arr * v1) {
S_gpu_Gpu * v2;
tn_arr * v3;
S_gpu_draw_TextureDesc * v4;
int64_t v5;
S_gpu_draw_TextureDesc * v6;
int32_t v7;
S_gpu_draw_TextureDesc * v8;
int64_t t_1 = (int64_t)7;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781136, t_1, v1->len);
int64_t t_2 = ((int64_t *)v1->p)[t_1];
if ((t_2 == INT64_C(0))) {
return 1;
}
S_gpu_Gpu * t_3 = v0->f2;
v2 = t_3;
tn_arr * t_4 = v0->f0;
v3 = t_4;
int64_t t_5 = (int64_t)16;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781139, t_5, v1->len);
int64_t t_6 = ((int64_t *)v1->p)[t_5];
if ((t_6 == INT64_C(0))) {
static const struct { int32_t len; char d[44]; } s_7 = { 43, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,119,105,116,104,111,117,116,32,97,32,116,101,120,116,117,114,101,0 } };
S_gpu_draw_TextureDesc * t_8 = f_texture_desc(1, 1, 1, 1, ((tn_str *)&s_7));
v4 = t_8;
v4->f5 = 2;
v4->f4 = 2;
int64_t t_9 = (int64_t)75;
tn_arr * t_10 = tn_del_arr_new(0, 2, 1, 5149, 16508781144);
((tn_u8 *)t_10->p)[0] = 255;
((tn_u8 *)t_10->p)[1] = 255;
int32_t t_11 = f_create_texture(v2, v4, t_10);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781144, t_9, v3->len);
((int64_t *)v3->p)[t_9] = ((int64_t)t_11);
int64_t t_12 = (int64_t)75;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781145, t_12, v3->len);
int64_t t_13 = ((int64_t *)v3->p)[t_12];
uint8_t t_14 = (t_13 != INT64_C(0));
if (!t_14) {
uint8_t t_15 = f__fail_graph_cloud(v0, INT64_C(31));
t_14 = t_15;
}
return t_14;
}
uint8_t t_16 = f_can_with(v2, 11, 2, 0);
if ((!t_16)) {
uint8_t t_17 = f__fail_graph_cloud(v0, INT64_C(31));
return t_17;
}
int64_t t_18 = ((int64_t)16 + (int64_t)4);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781148, t_18, v1->len);
int64_t t_19 = ((int64_t *)v1->p)[t_18];
int64_t t_20 = ((int64_t)21 + (int64_t)3);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781148, t_20, v1->len);
int64_t t_21 = ((int64_t *)v1->p)[t_20];
v5 = (t_19 + t_21);
void * t_22 = v0->f3;
int64_t t_23 = f_ask_gpu(t_22, 1, v5, INT64_C(0));
if ((t_23 == INT64_C(0))) {
uint8_t t_24 = f__fail_graph_cloud(v0, INT64_C(32));
return t_24;
}
int64_t t_25 = (int64_t)26;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781150, t_25, v3->len);
((int64_t *)v3->p)[t_25] = v5;
int64_t t_26 = (int64_t)21;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781151, t_26, v1->len);
int64_t t_27 = ((int64_t *)v1->p)[t_26];
if ((t_27 != INT64_C(0))) {
int64_t t_28 = ((int64_t)21 + (int64_t)1);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781152, t_28, v1->len);
int64_t t_29 = ((int64_t *)v1->p)[t_28];
if (__builtin_expect((int32_t)t_29 != t_29, 0)) tn_panic(17, 16508781152, t_29, 4);
int64_t t_30 = ((int64_t)21 + (int64_t)2);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781152, t_30, v1->len);
int64_t t_31 = ((int64_t *)v1->p)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 16508781152, t_31, 4);
static const struct { int32_t len; char d[42]; } s_32 = { 41, { 83,112,101,99,116,114,97,70,88,32,115,112,97,114,115,101,32,118,111,108,117,109,101,32,98,114,105,99,107,32,105,110,100,105,114,101,99,116,105,111,110,0 } };
S_gpu_draw_TextureDesc * t_33 = f_texture_desc(((int32_t)t_29), ((int32_t)t_31), 0, 0, ((tn_str *)&s_32));
v6 = t_33;
int64_t t_34 = (int64_t)76;
int64_t t_35 = (int64_t)21;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781153, t_35, v1->len);
int64_t t_36 = ((int64_t *)v1->p)[t_35];
void * t_37 = f_pointer_gpu(t_36);
int64_t t_38 = ((int64_t)21 + (int64_t)3);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781153, t_38, v1->len);
int64_t t_39 = ((int64_t *)v1->p)[t_38];
int32_t t_40 = f_create_texture_at(v2, v6, t_37, t_39);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781153, t_34, v3->len);
((int64_t *)v3->p)[t_34] = ((int64_t)t_40);
int64_t t_41 = (int64_t)76;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781154, t_41, v3->len);
int64_t t_42 = ((int64_t *)v3->p)[t_41];
if ((t_42 == INT64_C(0))) {
uint8_t t_43 = f__fail_graph_cloud(v0, INT64_C(33));
return t_43;
}
int64_t l_44 = v1->len; void *d_44 = (void *)v1->p;
tn_arr *r_45 = v0->f30; int64_t l_45 = r_45 ? r_45->len : 0; void *d_45 = r_45 ? r_45->p : 0;
int64_t t_46 = 25;
int64_t t_47 = INT64_C(0) + t_46;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_45) && tn_fits(t_47, 0, 4, l_44), 1), 1, 1.0)) {
for (v7 = 0; v7 < 4; v7++) {
int64_t t_48 = (int64_t)v7;
int64_t t_49 = ((int64_t *)d_44)[((int64_t)25 + (int64_t)v7)];
((float *)d_45)[t_48] = ((float)t_49);
}
} else {
for (v7 = 0; v7 < 4; v7++) {
tn_arr * t_50 = v0->f30;
int64_t t_51 = (int64_t)v7;
int64_t t_52 = ((int64_t)25 + (int64_t)v7);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)l_44, 0)) tn_panic(1, 16508781155, t_52, l_44);
int64_t t_53 = ((int64_t *)d_44)[t_52];
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16508781155, t_51, t_50->len);
((float *)t_50->p)[t_51] = ((float)t_53);
}

}

}
int64_t t_54 = ((int64_t)16 + (int64_t)1);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781157, t_54, v1->len);
int64_t t_55 = ((int64_t *)v1->p)[t_54];
if (__builtin_expect((int32_t)t_55 != t_55, 0)) tn_panic(17, 16508781157, t_55, 4);
int64_t t_56 = ((int64_t)16 + (int64_t)2);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781157, t_56, v1->len);
int64_t t_57 = ((int64_t *)v1->p)[t_56];
if (__builtin_expect((int32_t)t_57 != t_57, 0)) tn_panic(17, 16508781157, t_57, 4);
static const struct { int32_t len; char d[44]; } s_58 = { 43, { 83,112,101,99,116,114,97,70,88,32,112,97,114,116,105,99,108,101,32,118,111,108,117,109,101,32,100,101,110,115,105,116,121,32,97,110,105,109,97,116,105,111,110,0 } };
S_gpu_draw_TextureDesc * t_59 = f_texture_desc(((int32_t)t_55), ((int32_t)t_57), 1, 1, ((tn_str *)&s_58));
v8 = t_59;
int64_t t_60 = ((int64_t)16 + (int64_t)3);
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781158, t_60, v1->len);
int64_t t_61 = ((int64_t *)v1->p)[t_60];
if (__builtin_expect((int32_t)t_61 != t_61, 0)) tn_panic(17, 16508781158, t_61, 4);
v8->f5 = ((int32_t)t_61);
v8->f4 = 2;
int64_t t_62 = (int64_t)75;
int64_t t_63 = (int64_t)16;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781160, t_63, v1->len);
int64_t t_64 = ((int64_t *)v1->p)[t_63];
void * t_65 = f_pointer_gpu(t_64);
int64_t t_66 = ((int64_t)16 + (int64_t)4);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781160, t_66, v1->len);
int64_t t_67 = ((int64_t *)v1->p)[t_66];
int32_t t_68 = f_create_texture_at(v2, v8, t_65, t_67);
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781160, t_62, v3->len);
((int64_t *)v3->p)[t_62] = ((int64_t)t_68);
int64_t t_69 = (int64_t)75;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781161, t_69, v3->len);
int64_t t_70 = ((int64_t *)v3->p)[t_69];
uint8_t t_71 = (t_70 != INT64_C(0));
if (!t_71) {
uint8_t t_72 = f__fail_graph_cloud(v0, INT64_C(34));
t_71 = t_72;
}
return t_71;
}
static inline uint8_t f__make_pipeline(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_str * v2, tn_str * v3, tn_str * v4) {
S_gpu_Gpu * v5;
tn_arr * v6;
uint8_t v7;
uint8_t v8;
uint8_t v9;
tn_str * v10;
tn_arr * v11;
S_gpu_draw_PipelineDesc * v12;
int32_t v13;
S_gpu_Gpu * t_1 = v0->f2;
v5 = t_1;
tn_arr * t_2 = v0->f0;
v6 = t_2;
int64_t t_3 = (int64_t)80;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781167, t_3, v6->len);
int64_t t_4 = ((int64_t *)v6->p)[t_3];
v7 = (t_4 != INT64_C(0));
int64_t t_5 = (int64_t)7;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781168, t_5, v6->len);
int64_t t_6 = ((int64_t *)v6->p)[t_5];
v8 = (t_6 != INT64_C(0));
int64_t t_7 = (int64_t)9;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781169, t_7, v6->len);
int64_t t_8 = ((int64_t *)v6->p)[t_7];
v9 = (t_8 != INT64_C(0));
tn_str * t_9;
uint8_t t_10 = v8;
switch (t_10) {
case INT64_C(1):
{
static const struct { int32_t len; char d[32]; } s_11 = { 31, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,112,97,114,116,105,99,108,101,32,109,97,116,101,114,105,97,108,0 } };
t_9 = ((tn_str *)&s_11);
break;
}
default: {
static const struct { int32_t len; char d[24]; } s_12 = { 23, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,98,105,108,108,98,111,97,114,100,0 } };
t_9 = ((tn_str *)&s_12);
break;
}
}
v10 = t_9;
int64_t t_13 = (int64_t)77;
int64_t t_14 = (int64_t)15;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781171, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 16508781171, t_15, 4);
S_gpu_draw_ShaderDesc * t_16 = f_Shader_desc(v2, v3, v4, v10, ((int32_t)t_15), 1);
int32_t t_17 = f_create_shader(v5, t_16);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781171, t_13, v6->len);
((int64_t *)v6->p)[t_13] = ((int64_t)t_17);
int64_t t_18 = (int64_t)77;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781172, t_18, v6->len);
int64_t t_19 = ((int64_t *)v6->p)[t_18];
if ((t_19 != INT64_C(0))) {
tn_arr * t_20 = tn_arr_new(3, sizeof(S_gpu_draw_Attribute), 16508781173);
((S_gpu_draw_Attribute *)t_20->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 1, .f2 = 0 });
((S_gpu_draw_Attribute *)t_20->p)[1] = ((S_gpu_draw_Attribute){ .f0 = 1, .f1 = 0, .f2 = 12 });
((S_gpu_draw_Attribute *)t_20->p)[2] = ((S_gpu_draw_Attribute){ .f0 = 2, .f1 = 3, .f2 = 20 });
v11 = t_20;
uint8_t t_21 = v8;
if (!t_21) {
t_21 = v9;
}
uint8_t t_22 = t_21;
if (!t_22) {
int64_t t_23 = (int64_t)6;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781174, t_23, v6->len);
int64_t t_24 = ((int64_t *)v6->p)[t_23];
uint8_t t_25 = (t_24 != INT64_C(0));
if (t_25) {
t_25 = (!v7);
}
t_22 = t_25;
}
if (t_22) {
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, sizeof(S_gpu_draw_Attribute));
((S_gpu_draw_Attribute *)v11->p)[v11->len++] = ((S_gpu_draw_Attribute){ .f0 = 3, .f1 = 2, .f2 = 24 });
}
uint8_t t_26 = v9;
if (!t_26) {
t_26 = v8;
}
if (t_26) {
int32_t t_27;
uint8_t t_28 = v9;
switch (t_28) {
case INT64_C(1):
{
t_27 = 40;
break;
}
default: {
t_27 = 24;
break;
}
}
if (__builtin_expect(v11->len == v11->cap, 0)) tn_grow(v11, sizeof(S_gpu_draw_Attribute));
((S_gpu_draw_Attribute *)v11->p)[v11->len++] = ((S_gpu_draw_Attribute){ .f0 = 4, .f1 = 2, .f2 = t_27 });
}
int64_t t_29 = (int64_t)77;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781177, t_29, v6->len);
int64_t t_30 = ((int64_t *)v6->p)[t_29];
if (__builtin_expect((int32_t)t_30 != t_30, 0)) tn_panic(17, 16508781177, t_30, 4);
int64_t t_31 = f__corner_bytes(v6);
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 16508781177, t_31, 4);
static const struct { int32_t len; char d[23]; } s_32 = { 22, { 83,112,101,99,116,114,97,70,88,32,71,80,85,32,97,100,100,105,116,105,118,101,0 } };
S_gpu_draw_PipelineDesc * t_33 = f_pipeline_desc(((int32_t)t_30), v11, ((int32_t)t_31), ((tn_str *)&s_32));
v12 = t_33;
int64_t t_34 = (int64_t)6;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781178, t_34, v6->len);
int64_t t_35 = ((int64_t *)v6->p)[t_34];
v12->f13 = (t_35 != INT64_C(0));
int32_t t_36;
uint8_t t_37 = f__is_wide(v6);
uint8_t t_38 = t_37;
switch (t_38) {
case INT64_C(1):
{
t_36 = 2;
break;
}
default: {
t_36 = 1;
break;
}
}
v12->f4 = t_36;
v12->f5 = 0;
int32_t t_39;
uint8_t t_40 = v7;
switch (t_40) {
case INT64_C(1):
{
t_39 = 3;
break;
}
default: {
t_39 = 2;
break;
}
}
v12->f6 = t_39;
int64_t t_41 = (int64_t)81;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781182, t_41, v6->len);
int64_t t_42 = ((int64_t *)v6->p)[t_41];
v12->f7 = (t_42 == INT64_C(0));
v12->f8 = 0;
int64_t t_43 = (int64_t)78;
int32_t t_44 = f_create_pipeline(v5, v12);
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781184, t_43, v6->len);
((int64_t *)v6->p)[t_43] = ((int64_t)t_44);
}
int64_t l_45 = v6->len; void *d_45 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 53, 72, l_45), 1), 1, 1.0)) {
for (v13 = 53; v13 < 72; v13++) {
int64_t t_46 = ((int64_t *)d_45)[(int64_t)v13];
uint8_t t_47 = (t_46 == INT64_C(0));
if (t_47) {
int64_t t_48 = (int64_t)3;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_45, 0)) tn_panic(1, 16508781187, t_48, l_45);
int64_t t_49 = ((int64_t *)d_45)[t_48];
uint8_t t_50 = (t_49 != INT64_C(0));
if (!t_50) {
t_50 = (v13 < 56);
}
uint8_t t_51 = t_50;
if (!t_51) {
t_51 = (v13 > 59);
}
t_47 = t_51;
}
if (t_47) {
uint8_t t_52 = f__fail_graph_cloud(v0, INT64_C(101));
return t_52;
}
}
} else {
for (v13 = 53; v13 < 72; v13++) {
int64_t t_53 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)l_45, 0)) tn_panic(1, 16508781187, t_53, l_45);
int64_t t_54 = ((int64_t *)d_45)[t_53];
uint8_t t_55 = (t_54 == INT64_C(0));
if (t_55) {
int64_t t_56 = (int64_t)3;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_45, 0)) tn_panic(1, 16508781187, t_56, l_45);
int64_t t_57 = ((int64_t *)d_45)[t_56];
uint8_t t_58 = (t_57 != INT64_C(0));
if (!t_58) {
t_58 = (v13 < 56);
}
uint8_t t_59 = t_58;
if (!t_59) {
t_59 = (v13 > 59);
}
t_55 = t_59;
}
if (t_55) {
uint8_t t_60 = f__fail_graph_cloud(v0, INT64_C(101));
return t_60;
}
}

}

int64_t t_61 = (int64_t)74;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781189, t_61, v6->len);
int64_t t_62 = ((int64_t *)v6->p)[t_61];
uint8_t t_63 = (t_62 != INT64_C(0));
if (t_63) {
int64_t t_64 = (int64_t)77;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781189, t_64, v6->len);
int64_t t_65 = ((int64_t *)v6->p)[t_64];
t_63 = (t_65 != INT64_C(0));
}
uint8_t t_66 = t_63;
if (t_66) {
int64_t t_67 = (int64_t)78;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508781189, t_67, v6->len);
int64_t t_68 = ((int64_t *)v6->p)[t_67];
t_66 = (t_68 != INT64_C(0));
}
uint8_t t_69 = t_66;
if (!t_69) {
uint8_t t_70 = f__fail_graph_cloud(v0, INT64_C(101));
t_69 = t_70;
}
return t_69;
}
static void f_close_graph_cloud(S_graph_cloud_Cloud * v0) {
S_gpu_Gpu * v1;
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
S_gpu_Gpu * t_1 = v0->f2;
v1 = t_1;
tn_arr * t_2 = v0->f0;
v2 = t_2;
int64_t t_3 = (int64_t)78;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781195, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
if ((t_4 != INT64_C(0))) {
int64_t t_5 = (int64_t)78;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781195, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16508781195, t_6, 4);
f_destroy_pipeline(v1, ((int32_t)t_6));
}
int64_t t_7 = (int64_t)77;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781196, t_7, v2->len);
int64_t t_8 = ((int64_t *)v2->p)[t_7];
if ((t_8 != INT64_C(0))) {
int64_t t_9 = (int64_t)77;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781196, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 16508781196, t_10, 4);
f_destroy_shader(v1, ((int32_t)t_10));
}
tn_arr * t_11 = v0->f5;
tn_arr * t_12 = t_11;
int32_t t_13 = t_12->len;
for (int64_t it_12 = 0; it_12 < t_13; it_12++) {
v3 = ((int32_t *)t_12->p)[it_12];
if ((v3 != 0)) {
f_destroy_compute(v1, v3);
}
}


int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 53, 74, l_14), 1), 1, 1.0)) {
for (v4 = 53; v4 < 74; v4++) {
int64_t t_15 = ((int64_t *)d_14)[(int64_t)v4];
uint8_t t_16 = (t_15 != INT64_C(0));
if (t_16) {
uint8_t t_17 = (v4 == 67);
if (t_17) {
int64_t t_18 = (int64_t)45;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_14, 0)) tn_panic(1, 16508781201, t_18, l_14);
int64_t t_19 = ((int64_t *)d_14)[t_18];
t_17 = (t_19 != INT64_C(0));
}
t_16 = (!t_17);
}
if (t_16) {
int64_t t_20 = ((int64_t *)d_14)[(int64_t)v4];
if (__builtin_expect((int32_t)t_20 != t_20, 0)) tn_panic(17, 16508781201, t_20, 4);
f_destroy_buffer(v1, ((int32_t)t_20));
}
}
} else {
for (v4 = 53; v4 < 74; v4++) {
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_14, 0)) tn_panic(1, 16508781201, t_21, l_14);
int64_t t_22 = ((int64_t *)d_14)[t_21];
uint8_t t_23 = (t_22 != INT64_C(0));
if (t_23) {
uint8_t t_24 = (v4 == 67);
if (t_24) {
int64_t t_25 = (int64_t)45;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_14, 0)) tn_panic(1, 16508781201, t_25, l_14);
int64_t t_26 = ((int64_t *)d_14)[t_25];
t_24 = (t_26 != INT64_C(0));
}
t_23 = (!t_24);
}
if (t_23) {
int64_t t_27 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_14, 0)) tn_panic(1, 16508781201, t_27, l_14);
int64_t t_28 = ((int64_t *)d_14)[t_27];
if (__builtin_expect((int32_t)t_28 != t_28, 0)) tn_panic(17, 16508781201, t_28, 4);
f_destroy_buffer(v1, ((int32_t)t_28));
}
}

}

int64_t l_29 = v2->len; void *d_29 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 74, 77, l_29), 1), 1, 1.0)) {
for (v5 = 74; v5 < 77; v5++) {
int64_t t_30 = ((int64_t *)d_29)[(int64_t)v5];
if ((t_30 != INT64_C(0))) {
int64_t t_31 = ((int64_t *)d_29)[(int64_t)v5];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 16508781204, t_31, 4);
f_destroy_texture(v1, ((int32_t)t_31));
}
}
} else {
for (v5 = 74; v5 < 77; v5++) {
int64_t t_32 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_29, 0)) tn_panic(1, 16508781204, t_32, l_29);
int64_t t_33 = ((int64_t *)d_29)[t_32];
if ((t_33 != INT64_C(0))) {
int64_t t_34 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)l_29, 0)) tn_panic(1, 16508781204, t_34, l_29);
int64_t t_35 = ((int64_t *)d_29)[t_34];
if (__builtin_expect((int32_t)t_35 != t_35, 0)) tn_panic(17, 16508781204, t_35, 4);
f_destroy_texture(v1, ((int32_t)t_35));
}
}

}

int64_t t_36 = (int64_t)24;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781206, t_36, v2->len);
int64_t t_37 = ((int64_t *)v2->p)[t_36];
int64_t t_38 = (int64_t)25;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781206, t_38, v2->len);
int64_t t_39 = ((int64_t *)v2->p)[t_38];
f__retire_graph_cloud(v0, t_37, t_39);
int64_t t_40 = (int64_t)26;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781207, t_40, v2->len);
int64_t t_41 = ((int64_t *)v2->p)[t_40];
int64_t t_42 = (int64_t)27;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781207, t_42, v2->len);
int64_t t_43 = ((int64_t *)v2->p)[t_42];
f__retire_graph_cloud(v0, t_41, t_43);
int64_t t_44 = (int64_t)28;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781208, t_44, v2->len);
int64_t t_45 = ((int64_t *)v2->p)[t_44];
int64_t t_46 = (int64_t)29;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781208, t_46, v2->len);
int64_t t_47 = ((int64_t *)v2->p)[t_46];
f__retire_graph_cloud(v0, t_45, t_47);
f__set_graph_cloud(v2, 0, 82, INT64_C(0));
}
static void f__room_for_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1) {
int32_t v2;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 16, &t_1), 0)) tn_panic(217, 16508781215, 0, 0);
tn_arr * t_2 = v0->f18;
int32_t t_3 = t_2->len;
if ((t_1 <= t_3)) {
return;
}
tn_arr * t_4 = v0->f18;
int32_t t_5 = t_4->len;
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(2, t_5, &t_6), 0)) tn_panic(217, 16508781216, 0, 0);
int32_t t_7 = (t_6 / 16);
int32_t t_8 = t_7 > v1 ? t_7 : v1;
v2 = t_8;
for (;;) {
tn_arr * t_9 = v0->f18;
int32_t t_10 = t_9->len;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(v2, 16, &t_11), 0)) tn_panic(217, 16508781217, 0, 0);
if (!(t_10 < t_11)) break;
tn_arr * t_12 = v0->f18;
tn_del_alive(t_12, 0, 16508781217);
if (__builtin_expect(t_12->len == t_12->cap, 0)) tn_grow_in(t_12, 4, ks);
((float *)t_12->p)[t_12->len++] = (0.0f);
}


for (;;) {
tn_arr * t_13 = v0->f19;
int32_t t_14 = t_13->len;
int32_t t_15; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_15), 0)) tn_panic(217, 16508781218, 0, 0);
if (!(t_14 < t_15)) break;
tn_arr * t_16 = v0->f19;
tn_del_alive(t_16, 0, 16508781218);
if (__builtin_expect(t_16->len == t_16->cap, 0)) tn_grow_in(t_16, 4, ks);
((float *)t_16->p)[t_16->len++] = (0.0f);
}


for (;;) {
tn_arr * t_17 = v0->f20;
int32_t t_18 = t_17->len;
int32_t t_19; if (__builtin_expect(__builtin_mul_overflow(v2, 2, &t_19), 0)) tn_panic(217, 16508781219, 0, 0);
if (!(t_18 < t_19)) break;
tn_arr * t_20 = v0->f20;
if (__builtin_expect(t_20->len == t_20->cap, 0)) tn_grow_in(t_20, 4, ks);
((uint32_t *)t_20->p)[t_20->len++] = INT64_C(0);
}


for (;;) {
tn_arr * t_21 = v0->f21;
int32_t t_22 = t_21->len;
if (!(t_22 < v2)) break;
tn_arr * t_23 = v0->f21;
tn_del_alive(t_23, 0, 16508781220);
if (__builtin_expect(t_23->len == t_23->cap, 0)) tn_grow_in(t_23, 8, ks);
((int64_t *)t_23->p)[t_23->len++] = INT64_C(0);
}


}
static inline uint8_t f_burst_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, int64_t v2) {
tn_arr * v3;
int32_t v4;
uint8_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v3 = t_1;
tn_arr * t_2 = v0->f6;
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781226, t_3, t_2->len);
float t_4 = ((float *)t_2->p)[t_3];
int32_t t_5 = tn_f2i32(t_4);
v4 = t_5;
int64_t t_6 = (int64_t)12;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781227, t_6, v3->len);
int64_t t_7 = ((int64_t *)v3->p)[t_6];
if ((t_7 != INT64_C(0))) {
uint8_t t_8 = f__fail_graph_cloud(v0, INT64_C(2));
return t_8;
}
int64_t t_9 = (int64_t)3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781228, t_9, v3->len);
int64_t t_10 = ((int64_t *)v3->p)[t_9];
v5 = (t_10 != INT64_C(0));
uint8_t t_11;
uint8_t t_12 = v5;
switch (t_12) {
case INT64_C(1):
{
int64_t t_13 = (int64_t)18;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781229, t_13, v3->len);
int64_t t_14 = ((int64_t *)v3->p)[t_13];
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781229, t_15, v3->len);
int64_t t_16 = ((int64_t *)v3->p)[t_15];
t_11 = ((t_14 + ((int64_t)v4)) > t_16);
break;
}
default: {
int64_t t_17 = (int64_t)22;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781229, t_17, v3->len);
int64_t t_18 = ((int64_t *)v3->p)[t_17];
t_11 = (t_18 < ((int64_t)v4));
break;
}
}
if (t_11) {
tn_arr * t_19 = v0->f1;
int64_t t_20 = (int64_t)1;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16508781230, t_20, t_19->len);
int64_t t_21 = ((int64_t *)t_19->p)[t_20];
((int64_t *)t_19->p)[t_20] = (t_21 + ((int64_t)v4));
return 0;
}
int64_t t_22 = (int64_t)18;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781233, t_22, v3->len);
int64_t t_23 = ((int64_t *)v3->p)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 16508781233, t_23, 4);
v6 = ((int32_t)t_23);
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v6, v4, &t_24), 0)) tn_panic(217, 16508781234, 0, 0);
tn_ks = ks; tn_ksd = 0;
f__room_for_graph_cloud(v0, t_24);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v6, v4, &t_25), 0)) tn_panic(217, 16508781235, 0, 0);
int32_t t_26 = t_25;
int64_t l_27 = v3->len; void *d_27 = (void *)v3->p;
int64_t l_28 = v1->len; void *d_28 = (void *)v1->p;
{
for (v7 = v6; v7 < t_26; v7++) {
if ((!v5)) {
int64_t t_29 = (int64_t)22;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781237, t_29, l_27);
int64_t t_30 = ((int64_t *)d_27)[t_29];
((int64_t *)d_27)[t_29] = (t_30 - INT64_C(1));
tn_arr * t_31 = v0->f13;
int64_t t_32 = (int64_t)22;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781238, t_32, l_27);
int64_t t_33 = ((int64_t *)d_27)[t_32];
if (__builtin_expect((int32_t)t_33 != t_33, 0)) tn_panic(17, 16508781238, t_33, 4);
int64_t t_34 = (int64_t)((int32_t)t_33);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_31->len, 0)) tn_panic(1, 16508781238, t_34, t_31->len);
int64_t t_35 = ((uint32_t *)t_31->p)[t_34];
if (__builtin_expect((int32_t)t_35 != t_35, 0)) tn_panic(17, 16508781238, t_35, 4);
v8 = ((int32_t)t_35);
tn_arr * t_36 = v0->f10;
int64_t t_37 = (int64_t)v8;
int64_t t_38 = (int64_t)10;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781239, t_38, l_28);
float t_39 = ((float *)d_28)[t_38];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16508781239, t_37, t_36->len);
((float *)t_36->p)[t_37] = t_39;
tn_arr * t_40 = v0->f11;
int64_t t_41 = (int64_t)(v8 / 64);
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16508781240, t_41, t_40->len);
int32_t t_42 = ((int32_t *)t_40->p)[t_41];
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 1, &t_43), 0)) tn_panic(217, 16508781240, 0, 0);
((int32_t *)t_40->p)[t_41] = t_43;
int64_t t_44 = (int64_t)8;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781241, t_44, l_27);
int64_t t_45 = ((int64_t *)d_27)[t_44];
uint8_t t_46 = (t_45 != INT64_C(0));
if (t_46) {
tn_arr * t_47 = v0->f12;
int64_t t_48 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16508781241, t_48, t_47->len);
int64_t t_49 = ((int64_t *)t_47->p)[t_48];
t_46 = (t_49 != v2);
}
if (t_46) {
int64_t t_50 = (int64_t)38;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781241, t_50, l_27);
((int64_t *)d_27)[t_50] = INT64_C(1);
}
tn_arr * t_51 = v0->f12;
int64_t t_52 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_51->len, 0)) tn_panic(1, 16508781242, t_52, t_51->len);
((int64_t *)t_51->p)[t_52] = v2;
int64_t t_53 = v8;
int64_t t_54 = 8;
int64_t t_55 = t_53 * t_54;
int64_t t_56 = INT64_C(0) + t_55;
tn_arr *r_57 = v0->f8; int64_t l_57 = r_57 ? r_57->len : 0; void *d_57 = r_57 ? r_57->p : 0;
int64_t t_58 = 12;
int64_t t_59 = INT64_C(0) + t_58;
if (__builtin_expect_with_probability(__builtin_expect(t_55 == (int32_t)t_55 && tn_fits_int(t_56, 0, 8) && tn_fits(t_56, 0, 8, l_57) && tn_fits(t_59, 0, 8, l_28), 1), 1, 1.0)) {
for (v9 = 0; v9 < 8; v9++) {
int64_t t_60 = (((int64_t)v8 * (int64_t)8) + (int64_t)v9);
float t_61 = ((float *)d_28)[((int64_t)12 + (int64_t)v9)];
((float *)d_57)[t_60] = t_61;
}
} else {
for (v9 = 0; v9 < 8; v9++) {
tn_arr * t_62 = v0->f8;
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(v8, 8, &t_63), 0)) tn_panic(217, 16508781243, 0, 0);
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(t_63, v9, &t_64), 0)) tn_panic(217, 16508781243, 0, 0);
int64_t t_65 = (int64_t)t_64;
int64_t t_66 = ((int64_t)12 + (int64_t)v9);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781243, t_66, l_28);
float t_67 = ((float *)d_28)[t_66];
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16508781243, t_65, t_62->len);
((float *)t_62->p)[t_65] = t_67;
}

}

tn_arr * t_68 = v0->f20;
int64_t t_69 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 16508781244, t_69, t_68->len);
((uint32_t *)t_68->p)[t_69] = ((int64_t)v8);
}
tn_arr * t_70 = v0->f21;
int64_t t_71 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_70->len, 0)) tn_panic(1, 16508781246, t_71, t_70->len);
((int64_t *)t_70->p)[t_71] = v2;
tn_arr * t_72 = v0->f18;
v10 = t_72;
int32_t t_73; if (__builtin_expect(__builtin_mul_overflow(v7, 16, &t_73), 0)) tn_panic(217, 16508781248, 0, 0);
v11 = t_73;
int64_t l_74 = v10->len; void *d_74 = (void *)v10->p;
int64_t t_75 = v11;
int64_t t_76 = INT64_C(0) + t_75;
int64_t t_77 = v11;
int64_t t_78 = 4;
int64_t t_79 = t_77 + t_78;
int64_t t_80 = INT64_C(0) + t_79;
int64_t t_81 = 3;
int64_t t_82 = INT64_C(0) + t_81;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_76, 0, 3) && tn_fits(t_76, 0, 3, l_74) && tn_fits(INT64_C(0), 0, 3, l_28) && t_79 == (int32_t)t_79 && tn_fits_int(t_80, 0, 3) && tn_fits(t_80, 0, 3, l_74) && tn_fits(t_82, 0, 3, l_28), 1), 1, 1.0)) {
for (v12 = 0; v12 < 3; v12++) {
int64_t t_83 = ((int64_t)v11 + (int64_t)v12);
float t_84 = ((float *)d_28)[(int64_t)v12];
((float *)d_74)[t_83] = t_84;
int64_t t_85 = (((int64_t)v11 + (int64_t)4) + (int64_t)v12);
float t_86 = ((float *)d_28)[((int64_t)3 + (int64_t)v12)];
int64_t t_87 = (int64_t)11;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781251, t_87, l_28);
float t_88 = ((float *)d_28)[t_87];
((float *)d_74)[t_85] = (t_86 * t_88);
}
} else {
for (v12 = 0; v12 < 3; v12++) {
int32_t t_89; if (__builtin_expect(__builtin_add_overflow(v11, v12, &t_89), 0)) tn_panic(217, 16508781250, 0, 0);
int64_t t_90 = (int64_t)t_89;
int64_t t_91 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781250, t_91, l_28);
float t_92 = ((float *)d_28)[t_91];
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)l_74, 0)) tn_panic(1, 16508781250, t_90, l_74);
((float *)d_74)[t_90] = t_92;
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_93), 0)) tn_panic(217, 16508781251, 0, 0);
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(t_93, v12, &t_94), 0)) tn_panic(217, 16508781251, 0, 0);
int64_t t_95 = (int64_t)t_94;
int64_t t_96 = ((int64_t)3 + (int64_t)v12);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781251, t_96, l_28);
float t_97 = ((float *)d_28)[t_96];
int64_t t_98 = (int64_t)11;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781251, t_98, l_28);
float t_99 = ((float *)d_28)[t_98];
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)l_74, 0)) tn_panic(1, 16508781251, t_95, l_74);
((float *)d_74)[t_95] = (t_97 * t_99);
}

}

int32_t t_100; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_100), 0)) tn_panic(217, 16508781253, 0, 0);
int64_t t_101 = (int64_t)t_100;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781253, t_101, v10->len);
((float *)v10->p)[t_101] = (0.0f);
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(v11, 7, &t_102), 0)) tn_panic(217, 16508781254, 0, 0);
int64_t t_103 = (int64_t)t_102;
int64_t t_104 = (int64_t)10;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781254, t_104, l_28);
float t_105 = ((float *)d_28)[t_104];
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781254, t_103, v10->len);
((float *)v10->p)[t_103] = t_105;
int64_t l_106 = v10->len; void *d_106 = (void *)v10->p;
int64_t t_107 = v11;
int64_t t_108 = 8;
int64_t t_109 = t_107 + t_108;
int64_t t_110 = INT64_C(0) + t_109;
int64_t t_111 = 6;
int64_t t_112 = INT64_C(0) + t_111;
if (__builtin_expect_with_probability(__builtin_expect(t_109 == (int32_t)t_109 && tn_fits_int(t_110, 0, 4) && tn_fits(t_110, 0, 4, l_106) && tn_fits(t_112, 0, 4, l_28), 1), 1, 1.0)) {
for (v13 = 0; v13 < 4; v13++) {
int64_t t_113 = (((int64_t)v11 + (int64_t)8) + (int64_t)v13);
float t_114 = ((float *)d_28)[((int64_t)6 + (int64_t)v13)];
((float *)d_106)[t_113] = t_114;
}
} else {
for (v13 = 0; v13 < 4; v13++) {
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(v11, 8, &t_115), 0)) tn_panic(217, 16508781255, 0, 0);
int32_t t_116; if (__builtin_expect(__builtin_add_overflow(t_115, v13, &t_116), 0)) tn_panic(217, 16508781255, 0, 0);
int64_t t_117 = (int64_t)t_116;
int64_t t_118 = ((int64_t)6 + (int64_t)v13);
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781255, t_118, l_28);
float t_119 = ((float *)d_28)[t_118];
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_106, 0)) tn_panic(1, 16508781255, t_117, l_106);
((float *)d_106)[t_117] = t_119;
}

}

int32_t t_120; if (__builtin_expect(__builtin_add_overflow(v11, 12, &t_120), 0)) tn_panic(217, 16508781256, 0, 0);
int64_t t_121 = (int64_t)t_120;
tn_arr * t_122 = v0->f6;
int64_t t_123 = (int64_t)2;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)t_122->len, 0)) tn_panic(1, 16508781256, t_123, t_122->len);
float t_124 = ((float *)t_122->p)[t_123];
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781256, t_121, v10->len);
((float *)v10->p)[t_121] = t_124;
int32_t t_125; if (__builtin_expect(__builtin_add_overflow(v11, 13, &t_125), 0)) tn_panic(217, 16508781257, 0, 0);
int64_t t_126 = (int64_t)t_125;
if (__builtin_expect((uint64_t)t_126 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781257, t_126, v10->len);
((float *)v10->p)[t_126] = (0.0f);
int32_t t_127; if (__builtin_expect(__builtin_add_overflow(v11, 14, &t_127), 0)) tn_panic(217, 16508781258, 0, 0);
int64_t t_128 = (int64_t)t_127;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781258, t_128, v10->len);
((float *)v10->p)[t_128] = (0.0f);
int32_t t_129; if (__builtin_expect(__builtin_add_overflow(v11, 15, &t_129), 0)) tn_panic(217, 16508781259, 0, 0);
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781259, t_130, v10->len);
((float *)v10->p)[t_130] = (0.0f);
int64_t t_131 = (int64_t)34;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781260, t_131, l_27);
int64_t t_132 = ((int64_t *)d_27)[t_131];
if ((t_132 != INT64_C(0))) {
int32_t t_133; if (__builtin_expect(__builtin_add_overflow(v11, 13, &t_133), 0)) tn_panic(217, 16508781262, 0, 0);
int64_t t_134 = (int64_t)t_133;
int64_t t_135 = (int64_t)35;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781262, t_135, l_27);
int64_t t_136 = ((int64_t *)d_27)[t_135];
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781262, t_134, v10->len);
((float *)v10->p)[t_134] = ((float)(t_136 & INT64_C(65535)));
int32_t t_137; if (__builtin_expect(__builtin_add_overflow(v11, 14, &t_137), 0)) tn_panic(217, 16508781263, 0, 0);
int64_t t_138 = (int64_t)t_137;
int64_t t_139 = (int64_t)35;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781263, t_139, l_27);
int64_t t_140 = ((int64_t *)d_27)[t_139];
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781263, t_138, v10->len);
((float *)v10->p)[t_138] = ((float)(t_140 >> (16 & 63)));
int32_t t_141; if (__builtin_expect(__builtin_add_overflow(v11, 15, &t_141), 0)) tn_panic(217, 16508781264, 0, 0);
int64_t t_142 = (int64_t)t_141;
int64_t t_143 = (int64_t)36;
if (__builtin_expect((uint64_t)t_143 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781264, t_143, l_27);
int64_t t_144 = ((int64_t *)d_27)[t_143];
if (__builtin_expect((uint64_t)t_142 >= (uint64_t)v10->len, 0)) tn_panic(1, 16508781264, t_142, v10->len);
((float *)v10->p)[t_142] = ((float)(t_144 & INT64_C(16777215)));
int64_t t_145 = (int64_t)36;
int64_t t_146 = (int64_t)36;
if (__builtin_expect((uint64_t)t_146 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781265, t_146, l_27);
int64_t t_147 = ((int64_t *)d_27)[t_146];
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)l_27, 0)) tn_panic(1, 16508781265, t_145, l_27);
((int64_t *)d_27)[t_145] = ((t_147 + INT64_C(1)) & INT64_C(4294967295));
}
int64_t t_148 = v7;
int64_t t_149 = 8;
int64_t t_150 = t_148 * t_149;
int64_t t_151 = INT64_C(0) + t_150;
tn_arr *r_152 = v0->f19; int64_t l_152 = r_152 ? r_152->len : 0; void *d_152 = r_152 ? r_152->p : 0;
int64_t t_153 = 12;
int64_t t_154 = INT64_C(0) + t_153;
if (__builtin_expect_with_probability(__builtin_expect(t_150 == (int32_t)t_150 && tn_fits_int(t_151, 0, 8) && tn_fits(t_151, 0, 8, l_152) && tn_fits(t_154, 0, 8, l_28), 1), 1, 1.0)) {
for (v14 = 0; v14 < 8; v14++) {
int64_t t_155 = (((int64_t)v7 * (int64_t)8) + (int64_t)v14);
float t_156 = ((float *)d_28)[((int64_t)12 + (int64_t)v14)];
((float *)d_152)[t_155] = t_156;
}
} else {
for (v14 = 0; v14 < 8; v14++) {
tn_arr * t_157 = v0->f19;
int32_t t_158; if (__builtin_expect(__builtin_mul_overflow(v7, 8, &t_158), 0)) tn_panic(217, 16508781267, 0, 0);
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(t_158, v14, &t_159), 0)) tn_panic(217, 16508781267, 0, 0);
int64_t t_160 = (int64_t)t_159;
int64_t t_161 = ((int64_t)12 + (int64_t)v14);
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_28, 0)) tn_panic(1, 16508781267, t_161, l_28);
float t_162 = ((float *)d_28)[t_161];
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)t_157->len, 0)) tn_panic(1, 16508781267, t_160, t_157->len);
((float *)t_157->p)[t_160] = t_162;
}

}

}

}

int64_t t_163 = (int64_t)18;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781269, t_163, v3->len);
((int64_t *)v3->p)[t_163] = (((int64_t)v6) + ((int64_t)v4));
if ((!v5)) {
tn_arr * t_164 = v0->f1;
int64_t t_165 = (int64_t)0;
int64_t t_166 = (int64_t)2;
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781270, t_166, v3->len);
int64_t t_167 = ((int64_t *)v3->p)[t_166];
int64_t t_168 = (int64_t)22;
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781270, t_168, v3->len);
int64_t t_169 = ((int64_t *)v3->p)[t_168];
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)t_164->len, 0)) tn_panic(1, 16508781270, t_165, t_164->len);
((int64_t *)t_164->p)[t_165] = (t_167 - t_169);
}
return 1;
}
static void f__parameter_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, float v2, uint8_t v3) {
int32_t v4;
int32_t v5;
if ((!v3)) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)17;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781277, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
return;
}
tn_arr * t_4 = v0->f10;
int32_t t_5 = t_4->len;
int32_t t_6 = t_5;
tn_arr *r_7 = v0->f10; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
int64_t t_8 = INT64_C(0) * 8;
int64_t t_9 = v1;
int64_t t_10 = t_8 + t_9;
tn_arr *r_11 = v0->f8; int64_t l_11 = r_11 ? r_11->len : 0; void *d_11 = r_11 ? r_11->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7) && tn_fits_int(t_8, (int64_t)(0) * 8, ((int64_t)(t_6) - 1) * 8 + 1) && tn_fits_int(t_10, (int64_t)(0) * 8, ((int64_t)(t_6) - 1) * 8 + 1) && tn_fits(t_10, (int64_t)(0) * 8, ((int64_t)(t_6) - 1) * 8 + 1, l_11), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_6; v4++) {
float t_12 = ((float *)d_7)[(int64_t)v4];
if (((uint8_t)tn_lt_f32((0.0f), t_12))) {
int64_t t_13 = (((int64_t)v4 * (int64_t)8) + (int64_t)v1);
((float *)d_11)[t_13] = v2;
}
}
} else {
for (v4 = 0; v4 < t_6; v4++) {
tn_arr * t_14 = v0->f10;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781281, t_15, t_14->len);
float t_16 = ((float *)t_14->p)[t_15];
if (((uint8_t)tn_lt_f32((0.0f), t_16))) {
tn_arr * t_17 = v0->f8;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(v4, 8, &t_18), 0)) tn_panic(217, 16508781281, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, v1, &t_19), 0)) tn_panic(217, 16508781281, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508781281, t_20, t_17->len);
((float *)t_17->p)[t_20] = v2;
}
}

}

tn_arr * t_21 = v0->f0;
int64_t t_22 = (int64_t)18;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16508781283, t_22, t_21->len);
int64_t t_23 = ((int64_t *)t_21->p)[t_22];
if (__builtin_expect((int32_t)t_23 != t_23, 0)) tn_panic(17, 16508781283, t_23, 4);
int32_t t_24 = ((int32_t)t_23);
int64_t t_25 = INT64_C(0) * 8;
int64_t t_26 = v1;
int64_t t_27 = t_25 + t_26;
tn_arr *r_28 = v0->f19; int64_t l_28 = r_28 ? r_28->len : 0; void *d_28 = r_28 ? r_28->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_25, (int64_t)(0) * 8, ((int64_t)(t_24) - 1) * 8 + 1) && tn_fits_int(t_27, (int64_t)(0) * 8, ((int64_t)(t_24) - 1) * 8 + 1) && tn_fits(t_27, (int64_t)(0) * 8, ((int64_t)(t_24) - 1) * 8 + 1, l_28), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_24; v5++) {
int64_t t_29 = (((int64_t)v5 * (int64_t)8) + (int64_t)v1);
((float *)d_28)[t_29] = v2;
}
} else {
for (v5 = 0; v5 < t_24; v5++) {
tn_arr * t_30 = v0->f19;
int32_t t_31; if (__builtin_expect(__builtin_mul_overflow(v5, 8, &t_31), 0)) tn_panic(217, 16508781283, 0, 0);
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, v1, &t_32), 0)) tn_panic(217, 16508781283, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16508781283, t_33, t_30->len);
((float *)t_30->p)[t_33] = v2;
}

}

tn_arr * t_34 = v0->f0;
int64_t t_35 = (int64_t)37;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16508781284, t_35, t_34->len);
((int64_t *)t_34->p)[t_35] = INT64_C(1);
}
static void f__move_birth(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
if ((v1 == v2)) {
return;
}
int64_t t_1 = v1;
int64_t t_2 = 16;
int64_t t_3 = t_1 * t_2;
int64_t t_4 = INT64_C(0) + t_3;
tn_arr *r_5 = v0->f18; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
int64_t t_6 = v2;
int64_t t_7 = 16;
int64_t t_8 = t_6 * t_7;
int64_t t_9 = INT64_C(0) + t_8;
tn_arr *r_10 = v0->f18; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_3 == (int32_t)t_3 && tn_fits_int(t_4, 0, 16) && tn_fits(t_4, 0, 16, l_5) && t_8 == (int32_t)t_8 && tn_fits_int(t_9, 0, 16) && tn_fits(t_9, 0, 16, l_10), 1), 1, 1.0)) {
for (v3 = 0; v3 < 16; v3++) {
int64_t t_11 = (((int64_t)v1 * (int64_t)16) + (int64_t)v3);
float t_12 = ((float *)d_10)[(((int64_t)v2 * (int64_t)16) + (int64_t)v3)];
((float *)d_5)[t_11] = t_12;
}
} else {
for (v3 = 0; v3 < 16; v3++) {
tn_arr * t_13 = v0->f18;
int32_t t_14; if (__builtin_expect(__builtin_mul_overflow(v1, 16, &t_14), 0)) tn_panic(217, 16508781290, 0, 0);
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(t_14, v3, &t_15), 0)) tn_panic(217, 16508781290, 0, 0);
int64_t t_16 = (int64_t)t_15;
tn_arr * t_17 = v0->f18;
int32_t t_18; if (__builtin_expect(__builtin_mul_overflow(v2, 16, &t_18), 0)) tn_panic(217, 16508781290, 0, 0);
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, v3, &t_19), 0)) tn_panic(217, 16508781290, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508781290, t_20, t_17->len);
float t_21 = ((float *)t_17->p)[t_20];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16508781290, t_16, t_13->len);
((float *)t_13->p)[t_16] = t_21;
}

}

int64_t t_22 = v1;
int64_t t_23 = 8;
int64_t t_24 = t_22 * t_23;
int64_t t_25 = INT64_C(0) + t_24;
tn_arr *r_26 = v0->f19; int64_t l_26 = r_26 ? r_26->len : 0; void *d_26 = r_26 ? r_26->p : 0;
int64_t t_27 = v2;
int64_t t_28 = 8;
int64_t t_29 = t_27 * t_28;
int64_t t_30 = INT64_C(0) + t_29;
tn_arr *r_31 = v0->f19; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(t_24 == (int32_t)t_24 && tn_fits_int(t_25, 0, 8) && tn_fits(t_25, 0, 8, l_26) && t_29 == (int32_t)t_29 && tn_fits_int(t_30, 0, 8) && tn_fits(t_30, 0, 8, l_31), 1), 1, 1.0)) {
for (v4 = 0; v4 < 8; v4++) {
int64_t t_32 = (((int64_t)v1 * (int64_t)8) + (int64_t)v4);
float t_33 = ((float *)d_31)[(((int64_t)v2 * (int64_t)8) + (int64_t)v4)];
((float *)d_26)[t_32] = t_33;
}
} else {
for (v4 = 0; v4 < 8; v4++) {
tn_arr * t_34 = v0->f19;
int32_t t_35; if (__builtin_expect(__builtin_mul_overflow(v1, 8, &t_35), 0)) tn_panic(217, 16508781291, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, v4, &t_36), 0)) tn_panic(217, 16508781291, 0, 0);
int64_t t_37 = (int64_t)t_36;
tn_arr * t_38 = v0->f19;
int32_t t_39; if (__builtin_expect(__builtin_mul_overflow(v2, 8, &t_39), 0)) tn_panic(217, 16508781291, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(t_39, v4, &t_40), 0)) tn_panic(217, 16508781291, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16508781291, t_41, t_38->len);
float t_42 = ((float *)t_38->p)[t_41];
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16508781291, t_37, t_34->len);
((float *)t_34->p)[t_37] = t_42;
}

}

tn_arr * t_43 = v0->f21;
int64_t t_44 = (int64_t)v1;
tn_arr * t_45 = v0->f21;
int64_t t_46 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16508781292, t_46, t_45->len);
int64_t t_47 = ((int64_t *)t_45->p)[t_46];
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16508781292, t_44, t_43->len);
((int64_t *)t_43->p)[t_44] = t_47;
tn_arr * t_48 = v0->f20;
int64_t t_49 = (int64_t)v1;
tn_arr * t_50 = v0->f20;
int64_t t_51 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_50->len, 0)) tn_panic(1, 16508781293, t_51, t_50->len);
int64_t t_52 = ((uint32_t *)t_50->p)[t_51];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16508781293, t_49, t_48->len);
((uint32_t *)t_48->p)[t_49] = t_52;
}
static void f__drop_births(S_graph_cloud_Cloud * v0, int64_t v1) {
int32_t v2;
int32_t v3;
v2 = 0;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)18;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781298, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 16508781298, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
if (__builtin_expect(tn_counts_in(v2, INT64_C(1), 0, t_4), 1)) {
for (v3 = 0; v3 < t_4; v3++) {
tn_arr * t_5 = v0->f21;
int64_t t_6 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508781299, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
if ((t_7 == v1)) {
continue;
}
f__move_birth(v0, v2, v3);
v2 = (v2 + 1);
}
} else {
for (v3 = 0; v3 < t_4; v3++) {
tn_arr * t_8 = v0->f21;
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16508781299, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
if ((t_10 == v1)) {
continue;
}
f__move_birth(v0, v2, v3);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_11), 0)) tn_panic(217, 16508781301, 0, 0);
v2 = t_11;
}

}

tn_arr * t_12 = v0->f0;
int64_t t_13 = (int64_t)18;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508781303, t_13, t_12->len);
((int64_t *)t_12->p)[t_13] = ((int64_t)v2);
}
static inline uint8_t f_kill_of(S_graph_cloud_Cloud * v0, int64_t v1) {
tn_arr * v2;
uint8_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_arr * t_1 = v0->f0;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
uint8_t t_3 = f_healthy_gpu(t_2);
uint8_t t_4 = (!t_3);
if (!t_4) {
int64_t t_5 = (int64_t)12;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781309, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
t_4 = (t_6 != INT64_C(0));
}
uint8_t t_7 = t_4;
if (!t_7) {
S_gpu_Gpu * t_8 = v0->f2;
uint8_t t_9 = f_can_update_shared(t_8);
t_7 = (!t_9);
}
if (t_7) {
return 0;
}
int64_t t_10 = (int64_t)3;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781310, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
if ((t_11 != INT64_C(0))) {
int64_t t_12 = (int64_t)20;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781311, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if ((t_13 >= INT64_C(256))) {
uint8_t t_14 = f__fail_graph_cloud(v0, INT64_C(3));
return t_14;
}
v3 = 0;
int64_t t_15 = (int64_t)20;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781313, t_15, v2->len);
int64_t t_16 = ((int64_t *)v2->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16508781313, t_16, 4);
int32_t t_17 = ((int32_t)t_16);
tn_arr *r_18 = v0->f22; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_17, l_18), 1), 1, 1.0)) {
for (v4 = 0; v4 < t_17; v4++) {
int64_t t_19 = ((int64_t *)d_18)[(int64_t)v4];
if ((t_19 == v1)) {
v3 = 1;
}
}
} else {
for (v4 = 0; v4 < t_17; v4++) {
tn_arr * t_20 = v0->f22;
int64_t t_21 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16508781314, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
if ((t_22 == v1)) {
v3 = 1;
}
}

}

if ((!v3)) {
tn_arr * t_23 = v0->f22;
int64_t t_24 = (int64_t)20;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781317, t_24, v2->len);
int64_t t_25 = ((int64_t *)v2->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 16508781317, t_25, 4);
int64_t t_26 = (int64_t)((int32_t)t_25);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16508781317, t_26, t_23->len);
((int64_t *)t_23->p)[t_26] = v1;
int64_t t_27 = (int64_t)20;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781318, t_27, v2->len);
int64_t t_28 = ((int64_t *)v2->p)[t_27];
((int64_t *)v2->p)[t_27] = (t_28 + INT64_C(1));
}
f__drop_births(v0, v1);
int64_t t_29 = (int64_t)11;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781321, t_29, v2->len);
((int64_t *)v2->p)[t_29] = INT64_C(0);
return 1;
}
int64_t t_30 = (int64_t)18;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781324, t_30, v2->len);
int64_t t_31 = ((int64_t *)v2->p)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 16508781324, t_31, 4);
v5 = ((int32_t)t_31);
int32_t t_32 = v5;
{
for (v6 = 0; v6 < t_32; v6++) {
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_33), 0)) tn_panic(217, 16508781326, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_sub_overflow(t_33, v6, &t_34), 0)) tn_panic(217, 16508781326, 0, 0);
v7 = t_34;
tn_arr * t_35 = v0->f21;
int64_t t_36 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16508781327, t_36, t_35->len);
int64_t t_37 = ((int64_t *)t_35->p)[t_36];
if ((t_37 != v1)) {
continue;
}
tn_arr * t_38 = v0->f20;
int64_t t_39 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 16508781328, t_39, t_38->len);
int64_t t_40 = ((uint32_t *)t_38->p)[t_39];
if (__builtin_expect((int32_t)t_40 != t_40, 0)) tn_panic(17, 16508781328, t_40, 4);
v8 = ((int32_t)t_40);
f__end_graph_cloud(v0, v8);
f__give_back(v0, v8);
tn_arr * t_41 = v0->f1;
int64_t t_42 = (int64_t)20;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16508781331, t_42, t_41->len);
int64_t t_43 = ((int64_t *)t_41->p)[t_42];
((int64_t *)t_41->p)[t_42] = (t_43 + INT64_C(1));
}

}

f__drop_births(v0, v1);
tn_arr * t_44 = v0->f10;
int32_t t_45 = t_44->len;
int32_t t_46 = t_45;
int64_t l_47 = v2->len; void *d_47 = (void *)v2->p;
{
for (v9 = 0; v9 < t_46; v9++) {
tn_arr * t_48 = v0->f10;
int64_t t_49 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16508781335, t_49, t_48->len);
float t_50 = ((float *)t_48->p)[t_49];
uint8_t t_51 = (t_50 <= (0.0f));
if (!t_51) {
tn_arr * t_52 = v0->f12;
int64_t t_53 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16508781335, t_53, t_52->len);
int64_t t_54 = ((int64_t *)t_52->p)[t_53];
t_51 = (t_54 != v1);
}
if (t_51) {
continue;
}
f__end_graph_cloud(v0, v9);
tn_arr * t_55 = v0->f15;
int64_t t_56 = (int64_t)19;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_47, 0)) tn_panic(1, 16508781337, t_56, l_47);
int64_t t_57 = ((int64_t *)d_47)[t_56];
if (__builtin_expect((int32_t)t_57 != t_57, 0)) tn_panic(17, 16508781337, t_57, 4);
int64_t t_58 = (int64_t)((int32_t)t_57);
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_55->len, 0)) tn_panic(1, 16508781337, t_58, t_55->len);
((uint32_t *)t_55->p)[t_58] = ((int64_t)v9);
int64_t t_59 = (int64_t)19;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_47, 0)) tn_panic(1, 16508781338, t_59, l_47);
int64_t t_60 = ((int64_t *)d_47)[t_59];
((int64_t *)d_47)[t_59] = (t_60 + INT64_C(1));
tn_arr * t_61 = v0->f1;
int64_t t_62 = (int64_t)20;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)t_61->len, 0)) tn_panic(1, 16508781339, t_62, t_61->len);
int64_t t_63 = ((int64_t *)t_61->p)[t_62];
((int64_t *)t_61->p)[t_62] = (t_63 + INT64_C(1));
}

}

tn_arr * t_64 = v0->f1;
int64_t t_65 = (int64_t)0;
tn_arr * t_66 = v0->f10;
int32_t t_67 = t_66->len;
int64_t t_68 = (int64_t)22;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781341, t_68, v2->len);
int64_t t_69 = ((int64_t *)v2->p)[t_68];
int64_t t_70 = (int64_t)19;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781341, t_70, v2->len);
int64_t t_71 = ((int64_t *)v2->p)[t_70];
int64_t t_72 = (int64_t)21;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781341, t_72, v2->len);
int64_t t_73 = ((int64_t *)v2->p)[t_72];
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 16508781341, t_65, t_64->len);
((int64_t *)t_64->p)[t_65] = (((((int64_t)t_67) - t_69) - t_71) - t_73);
int64_t t_74 = (int64_t)11;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781342, t_74, v2->len);
((int64_t *)v2->p)[t_74] = INT64_C(0);
return 1;
}
static inline void f__end_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)8;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781347, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f12;
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508781347, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(0));
}
if (t_4) {
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)38;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16508781347, t_9, t_8->len);
((int64_t *)t_8->p)[t_9] = INT64_C(1);
}
tn_arr * t_10 = v0->f12;
int64_t t_11 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16508781348, t_11, t_10->len);
((int64_t *)t_10->p)[t_11] = INT64_C(0);
tn_arr * t_12 = v0->f10;
int64_t t_13 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508781349, t_13, t_12->len);
((float *)t_12->p)[t_13] = (-1.0f);
tn_arr * t_14 = v0->f11;
int64_t t_15 = (int64_t)(v1 / 64);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781350, t_15, t_14->len);
int32_t t_16 = ((int32_t *)t_14->p)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_sub_overflow(t_16, 1, &t_17), 0)) tn_panic(217, 16508781350, 0, 0);
((int32_t *)t_14->p)[t_15] = t_17;
}
static inline void f__give_back(S_graph_cloud_Cloud * v0, int32_t v1) {
tn_arr * t_1 = v0->f13;
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)22;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781354, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16508781354, t_4, 4);
int64_t t_5 = (int64_t)((int32_t)t_4);
int64_t t_6 = ((int64_t)v1);
if (__builtin_expect((uint32_t)t_6 != t_6, 0)) tn_panic(17, 16508781354, t_6, 5);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781354, t_5, t_1->len);
((uint32_t *)t_1->p)[t_5] = t_6;
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)22;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16508781355, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
((int64_t *)t_7->p)[t_8] = (t_9 + INT64_C(1));
}
static inline uint8_t f_clear_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * v1;
S_gpu_Gpu * v2;
int64_t v3;
tn_arr * v4;
tn_arr * v5;
uint8_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v1 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v2 = t_2;
int64_t t_3 = (int64_t)40;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781363, t_3, v1->len);
((int64_t *)v1->p)[t_3] = INT64_C(0);
int64_t t_4 = (int64_t)39;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781364, t_4, v1->len);
((int64_t *)v1->p)[t_4] = INT64_C(0);
uint8_t t_5 = f_healthy_gpu(v2);
uint8_t t_6 = (!t_5);
if (!t_6) {
uint8_t t_7 = f_can_update_shared(v2);
t_6 = (!t_7);
}
if (t_6) {
tn_arr * t_8 = v0->f1;
int64_t t_9 = (int64_t)27;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16508781366, t_9, t_8->len);
int64_t t_10 = ((int64_t *)t_8->p)[t_9];
((int64_t *)t_8->p)[t_9] = (t_10 + INT64_C(1));
uint8_t t_11 = f__fail_graph_cloud(v0, INT64_C(23));
return t_11;
}
f__mark_graph_cloud(v0);
int64_t t_12 = (int64_t)12;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781371, t_12, v1->len);
((int64_t *)v1->p)[t_12] = INT64_C(1);
int64_t t_13 = (int64_t)23;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781372, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
((int64_t *)v1->p)[t_13] = (t_14 + INT64_C(1));
int64_t t_15 = (int64_t)16;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781373, t_15, v1->len);
((int64_t *)v1->p)[t_15] = INT64_C(0);
int64_t t_16 = (int64_t)31;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781374, t_16, v1->len);
((int64_t *)v1->p)[t_16] = INT64_C(0);
int64_t t_17 = (int64_t)32;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781375, t_17, v1->len);
((int64_t *)v1->p)[t_17] = INT64_C(0);
f__dark_graph_cloud(v0);
f__lose_graph_cloud(v0);
int64_t t_18 = (int64_t)1;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781378, t_18, v1->len);
int64_t t_19 = ((int64_t *)v1->p)[t_18];
v3 = t_19;
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16508781379, v3, 4);
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v3), 8, &t_20), 0)) tn_panic(217, 16508781379, 0, 0);
tn_arr * t_21 = tn_del_arr_fill(t_20, &(float){ (0.0f) }, 4, 5157, 16508781379);
v4 = t_21;
tn_arr * t_22 = f__dead_graph_cloud(v3);
v5 = t_22;
int64_t t_23 = (int64_t)53;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781381, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16508781381, t_24, 4);
void * t_25 = f__number_graph_cloud(v5, INT64_C(0));
uint8_t t_26 = f_update_storage_at(v2, ((int32_t)t_24), t_25, (v3 * INT64_C(64)), INT64_C(0));
uint8_t t_27 = t_26;
if (t_27) {
int64_t t_28 = (int64_t)65;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781381, t_28, v1->len);
int64_t t_29 = ((int64_t *)v1->p)[t_28];
if (__builtin_expect((int32_t)t_29 != t_29, 0)) tn_panic(17, 16508781381, t_29, 4);
void * t_30 = f__number_graph_cloud(v4, INT64_C(0));
uint8_t t_31 = f_update_storage_at(v2, ((int32_t)t_29), t_30, (v3 * INT64_C(32)), INT64_C(0));
t_27 = t_31;
}
uint8_t t_32 = t_27;
if (t_32) {
int64_t t_33 = (int64_t)69;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781382, t_33, v1->len);
int64_t t_34 = ((int64_t *)v1->p)[t_33];
if (__builtin_expect((int32_t)t_34 != t_34, 0)) tn_panic(17, 16508781382, t_34, 4);
void * t_35 = f__number_graph_cloud(v4, INT64_C(0));
uint8_t t_36 = f_update_storage_at(v2, ((int32_t)t_34), t_35, (v3 * INT64_C(32)), INT64_C(0));
t_32 = t_36;
}
v6 = t_32;
uint8_t t_37 = v6;
if (t_37) {
int64_t t_38 = (int64_t)3;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781383, t_38, v1->len);
int64_t t_39 = ((int64_t *)v1->p)[t_38];
t_37 = (t_39 != INT64_C(0));
}
if (t_37) {
tn_arr * t_40 = f__all_free(v3);
uint8_t t_41 = f__send_graph_cloud(v0, 61, t_40);
uint8_t t_42 = t_41;
if (t_42) {
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 16508781384, v3, 5);
tn_arr * t_43 = tn_arr_new(8, 4, 16508781384);
((uint32_t *)t_43->p)[0] = INT64_C(0);
((uint32_t *)t_43->p)[1] = v3;
((uint32_t *)t_43->p)[2] = INT64_C(0);
((uint32_t *)t_43->p)[3] = INT64_C(0);
((uint32_t *)t_43->p)[4] = INT64_C(0);
((uint32_t *)t_43->p)[5] = INT64_C(0);
((uint32_t *)t_43->p)[6] = INT64_C(0);
((uint32_t *)t_43->p)[7] = INT64_C(0);
uint8_t t_44 = f__send_graph_cloud(v0, 62, t_43);
t_42 = t_44;
}
uint8_t t_45 = t_42;
if (t_45) {
tn_arr * t_46 = tn_arr_new(3, 4, 16508781384);
((uint32_t *)t_46->p)[0] = INT64_C(1);
((uint32_t *)t_46->p)[1] = INT64_C(1);
((uint32_t *)t_46->p)[2] = INT64_C(1);
uint8_t t_47 = f__send_graph_cloud(v0, 59, t_46);
t_45 = t_47;
}
v6 = t_45;
}
if ((!v6)) {
tn_arr * t_48 = v0->f1;
int64_t t_49 = (int64_t)27;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 16508781387, t_49, t_48->len);
int64_t t_50 = ((int64_t *)t_48->p)[t_49];
((int64_t *)t_48->p)[t_49] = (t_50 + INT64_C(1));
uint8_t t_51 = f__fail_graph_cloud(v0, INT64_C(102));
return t_51;
}
tn_ks = ks; tn_ksd = 0;
f__forget_guesses(v0);
int64_t t_52 = (int64_t)15;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781391, t_52, v1->len);
((int64_t *)v1->p)[t_52] = INT64_C(0);
int64_t t_53 = (int64_t)18;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781392, t_53, v1->len);
((int64_t *)v1->p)[t_53] = INT64_C(0);
int64_t t_54 = (int64_t)19;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781393, t_54, v1->len);
((int64_t *)v1->p)[t_54] = INT64_C(0);
int64_t t_55 = (int64_t)20;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781394, t_55, v1->len);
((int64_t *)v1->p)[t_55] = INT64_C(0);
int64_t t_56 = (int64_t)21;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781395, t_56, v1->len);
((int64_t *)v1->p)[t_56] = INT64_C(0);
tn_arr * t_57 = v0->f10;
int32_t t_58 = t_57->len;
int32_t t_59 = t_58;
tn_arr *r_60 = v0->f10; int64_t l_60 = r_60 ? r_60->len : 0; void *d_60 = r_60 ? r_60->p : 0;
tn_arr *r_61 = v0->f12; int64_t l_61 = r_61 ? r_61->len : 0; void *d_61 = r_61 ? r_61->p : 0;
tn_arr *r_62 = v0->f13; int64_t l_62 = r_62 ? r_62->len : 0; void *d_62 = r_62 ? r_62->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_59, l_60) && tn_fits(INT64_C(0), 0, t_59, l_61) && tn_fits(INT64_C(0), 0, t_59, l_62), 1), 1, 1.0)) {
for (v7 = 0; v7 < t_59; v7++) {
int64_t t_63 = (int64_t)v7;
((float *)d_60)[t_63] = (-1.0f);
int64_t t_64 = (int64_t)v7;
((int64_t *)d_61)[t_64] = INT64_C(0);
int64_t t_65 = (int64_t)v7;
tn_arr * t_66 = v0->f10;
int32_t t_67 = t_66->len;
int64_t t_68 = ((((int64_t)t_67) - INT64_C(1)) - ((int64_t)v7));
if (__builtin_expect((uint32_t)t_68 != t_68, 0)) tn_panic(17, 16508781399, t_68, 5);
((uint32_t *)d_62)[t_65] = t_68;
}
} else {
for (v7 = 0; v7 < t_59; v7++) {
tn_arr * t_69 = v0->f10;
int64_t t_70 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_69->len, 0)) tn_panic(1, 16508781397, t_70, t_69->len);
((float *)t_69->p)[t_70] = (-1.0f);
tn_arr * t_71 = v0->f12;
int64_t t_72 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16508781398, t_72, t_71->len);
((int64_t *)t_71->p)[t_72] = INT64_C(0);
tn_arr * t_73 = v0->f13;
int64_t t_74 = (int64_t)v7;
tn_arr * t_75 = v0->f10;
int32_t t_76 = t_75->len;
int64_t t_77 = ((((int64_t)t_76) - INT64_C(1)) - ((int64_t)v7));
if (__builtin_expect((uint32_t)t_77 != t_77, 0)) tn_panic(17, 16508781399, t_77, 5);
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)t_73->len, 0)) tn_panic(1, 16508781399, t_74, t_73->len);
((uint32_t *)t_73->p)[t_74] = t_77;
}

}

tn_arr * t_78 = v0->f11;
int32_t t_79 = t_78->len;
int32_t t_80 = t_79;
tn_arr *r_81 = v0->f11; int64_t l_81 = r_81 ? r_81->len : 0; void *d_81 = r_81 ? r_81->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_80, l_81), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_80; v8++) {
int64_t t_82 = (int64_t)v8;
((int32_t *)d_81)[t_82] = 0;
}
} else {
for (v8 = 0; v8 < t_80; v8++) {
tn_arr * t_83 = v0->f11;
int64_t t_84 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)t_83->len, 0)) tn_panic(1, 16508781401, t_84, t_83->len);
((int32_t *)t_83->p)[t_84] = 0;
}

}

tn_arr * t_85 = v0->f8;
int32_t t_86 = t_85->len;
int32_t t_87 = t_86;
tn_arr *r_88 = v0->f8; int64_t l_88 = r_88 ? r_88->len : 0; void *d_88 = r_88 ? r_88->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_87, l_88), 1), 1, 1.0)) {
for (v9 = 0; v9 < t_87; v9++) {
int64_t t_89 = (int64_t)v9;
((float *)d_88)[t_89] = (0.0f);
}
} else {
for (v9 = 0; v9 < t_87; v9++) {
tn_arr * t_90 = v0->f8;
int64_t t_91 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 16508781402, t_91, t_90->len);
((float *)t_90->p)[t_91] = (0.0f);
}

}

int64_t t_92 = (int64_t)22;
tn_arr * t_93 = v0->f13;
int32_t t_94 = t_93->len;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781403, t_92, v1->len);
((int64_t *)v1->p)[t_92] = ((int64_t)t_94);
int64_t t_95 = (int64_t)38;
int64_t t_96 = (int64_t)8;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781404, t_96, v1->len);
int64_t t_97 = ((int64_t *)v1->p)[t_96];
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781404, t_95, v1->len);
((int64_t *)v1->p)[t_95] = t_97;
int64_t t_98 = (int64_t)37;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781405, t_98, v1->len);
((int64_t *)v1->p)[t_98] = INT64_C(0);
tn_arr * t_99 = v0->f1;
int64_t t_100 = (int64_t)0;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 16508781406, t_100, t_99->len);
((int64_t *)t_99->p)[t_100] = INT64_C(0);
tn_arr * t_101 = v0->f1;
int64_t t_102 = (int64_t)30;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)t_101->len, 0)) tn_panic(1, 16508781407, t_102, t_101->len);
((int64_t *)t_101->p)[t_102] = INT64_C(0);
tn_arr * t_103 = v0->f1;
int64_t t_104 = (int64_t)35;
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16508781408, t_104, t_103->len);
((int64_t *)t_103->p)[t_104] = INT64_C(0);
int64_t t_105 = (int64_t)12;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781409, t_105, v1->len);
((int64_t *)v1->p)[t_105] = INT64_C(0);
int64_t t_106 = (int64_t)13;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781410, t_106, v1->len);
((int64_t *)v1->p)[t_106] = INT64_C(0);
int64_t t_107 = (int64_t)4;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781412, t_107, v1->len);
int64_t t_108 = ((int64_t *)v1->p)[t_107];
if ((t_108 != INT64_C(0))) {
int64_t t_109 = (int64_t)16;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781413, t_109, v1->len);
((int64_t *)v1->p)[t_109] = INT64_C(1);
uint8_t t_110 = f__shrink_graph_cloud(v0);
}
int64_t t_111 = (int64_t)43;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781416, t_111, v1->len);
((int64_t *)v1->p)[t_111] = INT64_C(1);
return 1;
}
static inline uint8_t f__send_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2) {
S_gpu_Gpu * t_1 = v0->f2;
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781420, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16508781420, t_4, 4);
int32_t t_5 = v2->len;
uint8_t t_6 = f_update_storage(t_1, ((int32_t)t_4), v2, ((int64_t)t_5), INT64_C(0));
return t_6;
}
static inline uint8_t f_shuffle_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1) {
int64_t v2;
int32_t v3;
int32_t v4;
int64_t v5;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)3;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781424, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 != INT64_C(0))) {
uint8_t t_4 = f__fail_graph_cloud(v0, INT64_C(35));
return t_4;
}
tn_ks = ks; tn_ksd = 0;
uint8_t t_5 = f_clear_graph_cloud(v0);
if ((!t_5)) {
return 0;
}
int64_t t_6;
uint8_t t_7 = (v1 == INT64_C(0));
switch (t_7) {
case INT64_C(1):
{
t_6 = INT64_C(2654435769);
break;
}
default: {
t_6 = v1;
break;
}
}
v2 = t_6;
tn_arr * t_8 = v0->f13;
int32_t t_9 = t_8->len;
v3 = t_9;
for (;;) {
if (!(v3 > 1)) break;
v2 = ((v2 ^ ((int64_t)((uint64_t)v2 << (13 & 63)))) & INT64_C(4294967295));
v2 = (v2 ^ (v2 >> (17 & 63)));
v2 = ((v2 ^ ((int64_t)((uint64_t)v2 << (5 & 63)))) & INT64_C(4294967295));
int64_t t_10 = ((int64_t)v3);
v4 = ((int32_t)(v2 % t_10));
tn_arr * t_11 = v0->f13;
int64_t t_12 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508781433, t_12, t_11->len);
int64_t t_13 = ((uint32_t *)t_11->p)[t_12];
v5 = t_13;
tn_arr * t_14 = v0->f13;
int64_t t_15 = ((int64_t)v3 - (int64_t)1);
tn_arr * t_16 = v0->f13;
int64_t t_17 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16508781434, t_17, t_16->len);
int64_t t_18 = ((uint32_t *)t_16->p)[t_17];
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781434, t_15, t_14->len);
((uint32_t *)t_14->p)[t_15] = t_18;
tn_arr * t_19 = v0->f13;
int64_t t_20 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16508781435, t_20, t_19->len);
((uint32_t *)t_19->p)[t_20] = v5;
v3 = (v3 - 1);
}


return 1;
}
static inline uint8_t f__differs_graph_cloud(tn_arr * v0, tn_arr * v1, int32_t v2, int32_t v3) {
int32_t v4;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_1), 0)) tn_panic(217, 16508781444, 0, 0);
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), v2, t_2, l_3) && tn_fits(INT64_C(0), v2, t_2, l_4), 1), 1, 1.0)) {
for (v4 = v2; v4 < t_2; v4++) {
float t_5 = ((float *)d_3)[(int64_t)v4];
float t_6 = ((float *)d_4)[(int64_t)v4];
if ((t_5 != t_6)) {
return 1;
}
}
} else {
for (v4 = v2; v4 < t_2; v4++) {
int64_t t_7 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 16508781445, t_7, l_3);
float t_8 = ((float *)d_3)[t_7];
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_4, 0)) tn_panic(1, 16508781445, t_9, l_4);
float t_10 = ((float *)d_4)[t_9];
if ((t_8 != t_10)) {
return 1;
}
}

}

return 0;
}
static inline uint8_t f__same_bits(tn_arr * v0, tn_arr * v1, int32_t v2) {
int32_t v3;
int32_t t_1 = v2;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_1, l_2) && tn_fits(INT64_C(0), 0, t_1, l_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_1; v3++) {
float t_4 = ((float *)d_2)[(int64_t)v3];
int64_t t_5 = f_shader_x_bcu_float(t_4);
float t_6 = ((float *)d_3)[(int64_t)v3];
int64_t t_7 = f_shader_x_bcu_float(t_6);
if ((t_5 != t_7)) {
return 0;
}
}
} else {
for (v3 = 0; v3 < t_1; v3++) {
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)l_2, 0)) tn_panic(1, 16508781452, t_8, l_2);
float t_9 = ((float *)d_2)[t_8];
int64_t t_10 = f_shader_x_bcu_float(t_9);
int64_t t_11 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 16508781452, t_11, l_3);
float t_12 = ((float *)d_3)[t_11];
int64_t t_13 = f_shader_x_bcu_float(t_12);
if ((t_10 != t_13)) {
return 0;
}
}

}

return 1;
}
static void f_look_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1) {
tn_arr * v2;
uint8_t v3;
int32_t v4;
tn_arr * t_1 = v0->f0;
v2 = t_1;
tn_arr * t_2 = v0->f27;
uint8_t t_3 = f__same_bits(t_2, v1, 16);
v3 = t_3;
int64_t t_4 = (int64_t)27;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781460, t_4, v1->len);
float t_5 = ((float *)v1->p)[t_4];
uint8_t t_6 = (t_5 == (0.0f));
if (!t_6) {
t_6 = (!v3);
}
if (t_6) {
int64_t t_7 = (int64_t)14;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781460, t_7, v2->len);
((int64_t *)v2->p)[t_7] = INT64_C(0);
}
int64_t t_8 = (int64_t)42;
int64_t t_9 = (int64_t)27;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781461, t_9, v1->len);
float t_10 = ((float *)v1->p)[t_9];
int64_t t_11 = f_yes_gpu((t_10 != (0.0f)));
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781461, t_8, v2->len);
((int64_t *)v2->p)[t_8] = t_11;
int64_t t_12 = (int64_t)42;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781462, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if ((t_13 == INT64_C(0))) {
return;
}
int64_t t_14 = (int64_t)33;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781464, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
uint8_t t_16 = (t_15 != INT64_C(0));
if (t_16) {
uint8_t t_17 = (!v3);
if (!t_17) {
tn_arr * t_18 = v0->f27;
uint8_t t_19 = f__differs_graph_cloud(t_18, v1, 19, 6);
t_17 = t_19;
}
uint8_t t_20 = t_17;
if (!t_20) {
tn_arr * t_21 = v0->f6;
int64_t t_22 = (int64_t)15;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16508781464, t_22, t_21->len);
float t_23 = ((float *)t_21->p)[t_22];
uint8_t t_24 = (t_23 != (0.0f));
if (t_24) {
tn_arr * t_25 = v0->f27;
uint8_t t_26 = f__differs_graph_cloud(t_25, v1, 16, 3);
uint8_t t_27 = t_26;
if (!t_27) {
tn_arr * t_28 = v0->f27;
uint8_t t_29 = f__differs_graph_cloud(t_28, v1, 25, 2);
t_27 = t_29;
}
t_24 = t_27;
}
t_20 = t_24;
}
t_16 = t_20;
}
if (t_16) {
int64_t t_30 = (int64_t)11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781464, t_30, v2->len);
((int64_t *)v2->p)[t_30] = INT64_C(0);
}
int64_t l_31 = v1->len; void *d_31 = (void *)v1->p;
tn_arr *r_32 = v0->f27; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 28, l_32) && tn_fits(INT64_C(0), 0, 28, l_31), 1), 1, 1.0)) {
for (v4 = 0; v4 < 28; v4++) {
int64_t t_33 = (int64_t)v4;
float t_34 = ((float *)d_31)[(int64_t)v4];
((float *)d_32)[t_33] = t_34;
}
} else {
for (v4 = 0; v4 < 28; v4++) {
tn_arr * t_35 = v0->f27;
int64_t t_36 = (int64_t)v4;
int64_t t_37 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_31, 0)) tn_panic(1, 16508781465, t_37, l_31);
float t_38 = ((float *)d_31)[t_37];
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16508781465, t_36, t_35->len);
((float *)t_35->p)[t_36] = t_38;
}

}

}
static inline uint8_t f_depth_of_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int64_t v2, tn_arr * v3) {
S_gpu_Gpu * v4;
int64_t v5;
S_gpu_BufferInfo v6;
int32_t v7;
S_gpu_Gpu * t_1 = v0->f2;
v4 = t_1;
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)39;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781471, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = INT64_C(0);
uint8_t t_4 = f_healthy_gpu(v4);
uint8_t t_5 = (!t_4);
if (!t_5) {
uint8_t t_6 = f_can_update_shared(v4);
t_5 = (!t_6);
}
if (t_5) {
return 0;
}
int64_t t_7 = f_fence_gpu(v4);
v5 = t_7;
uint8_t t_8 = (v5 == INT64_C(0));
if (!t_8) {
t_8 = (v2 == INT64_C(0));
}
uint8_t t_9 = t_8;
if (!t_9) {
t_9 = (v2 >= v5);
}
uint8_t t_10 = t_9;
if (!t_10) {
t_10 = ((v5 - v2) > INT64_C(2));
}
if (t_10) {
return 0;
}
E_c6174886 t_11 = f_buffer_info(v4, v1);
E_c6174886 t_12 = t_11;
switch (t_12.tag) {
case INT64_C(0):
{
v6 = t_12.v0_0;
int64_t t_13 = v6.f0;
if ((t_13 != ((INT64_C(64) * INT64_C(64)) * INT64_C(4)))) {
return 0;
}
break;
}
case INT64_C(1):
{
return 0;
break;
}
default: __builtin_unreachable();
}
tn_arr * t_14 = v0->f0;
int64_t t_15 = (int64_t)67;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781478, t_15, t_14->len);
int64_t t_16 = ((int64_t *)t_14->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16508781478, t_16, 4);
uint8_t t_17 = f_copy_storage(v4, v1, ((int32_t)t_16), ((INT64_C(64) * INT64_C(64)) * INT64_C(4)), INT64_C(0), INT64_C(16));
if ((!t_17)) {
return 0;
}
int64_t l_18 = v3->len; void *d_18 = (void *)v3->p;
tn_arr *r_19 = v0->f28; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 38, l_19) && tn_fits(INT64_C(0), 0, 38, l_18), 1), 1, 1.0)) {
for (v7 = 0; v7 < 38; v7++) {
int64_t t_20 = (int64_t)v7;
float t_21 = ((float *)d_18)[(int64_t)v7];
((float *)d_19)[t_20] = t_21;
}
} else {
for (v7 = 0; v7 < 38; v7++) {
tn_arr * t_22 = v0->f28;
int64_t t_23 = (int64_t)v7;
int64_t t_24 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_18, 0)) tn_panic(1, 16508781479, t_24, l_18);
float t_25 = ((float *)d_18)[t_24];
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16508781479, t_23, t_22->len);
((float *)t_22->p)[t_23] = t_25;
}

}

tn_arr * t_26 = v0->f0;
int64_t t_27 = (int64_t)39;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16508781480, t_27, t_26->len);
((int64_t *)t_26->p)[t_27] = v2;
return 1;
}
static void f__put_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, float v2) {
tn_arr * t_1 = v0->f31;
int64_t t_2 = (int64_t)v1;
int64_t t_3 = f_shader_x_bcu_float(v2);
if (__builtin_expect((uint32_t)t_3 != t_3, 0)) tn_panic(17, 16508781486, t_3, 5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781486, t_2, t_1->len);
((uint32_t *)t_1->p)[t_2] = t_3;
}
static void f__frame_graph_cloud(S_graph_cloud_Cloud * v0, float v1) {
tn_arr * v2;
tn_arr * v3;
int32_t v4;
int32_t v5;
int64_t v6;
int32_t v7;
int32_t v8;
tn_arr * t_1 = v0->f6;
v2 = t_1;
tn_arr * t_2 = v0->f0;
v3 = t_2;
tn_arr *r_3 = v0->f31; int64_t l_3 = r_3 ? r_3->len : 0; void *d_3 = r_3 ? r_3->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 92, l_3), 1), 1, 1.0)) {
for (v4 = 0; v4 < 92; v4++) {
int64_t t_4 = (int64_t)v4;
((uint32_t *)d_3)[t_4] = INT64_C(0);
}
} else {
for (v4 = 0; v4 < 92; v4++) {
tn_arr * t_5 = v0->f31;
int64_t t_6 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508781493, t_6, t_5->len);
((uint32_t *)t_5->p)[t_6] = INT64_C(0);
}

}

int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781494, t_7, v2->len);
float t_8 = ((float *)v2->p)[t_7];
f__put_graph_cloud(v0, 0, t_8);
f__put_graph_cloud(v0, 1, v1);
int64_t t_9 = (int64_t)1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781496, t_9, v2->len);
float t_10 = ((float *)v2->p)[t_9];
f__put_graph_cloud(v0, 2, t_10);
float t_11;
int64_t t_12 = (int64_t)6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781497, t_12, v3->len);
int64_t t_13 = ((int64_t *)v3->p)[t_12];
uint8_t t_14 = (t_13 != INT64_C(0));
switch (t_14) {
case INT64_C(1):
{
t_11 = (1.0f);
break;
}
default: {
t_11 = (0.0f);
break;
}
}
f__put_graph_cloud(v0, 3, t_11);
int64_t l_15 = v2->len; void *d_15 = (void *)v2->p;
int64_t t_16 = 19;
int64_t t_17 = INT64_C(0) + t_16;
int64_t t_18 = 22;
int64_t t_19 = INT64_C(0) + t_18;
int64_t t_20 = 4;
int64_t t_21 = INT64_C(0) + t_20;
int64_t t_22 = 8;
int64_t t_23 = INT64_C(0) + t_22;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_21, 0, 3, l_15) && tn_fits(t_23, 0, 3, l_15), 1), 1, 1.0)) {
for (v5 = 0; v5 < 3; v5++) {
tn_arr * t_24 = v0->f27;
int64_t t_25 = ((int64_t)19 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_24->len, 0)) tn_panic(1, 16508781499, t_25, t_24->len);
float t_26 = ((float *)t_24->p)[t_25];
f__put_graph_cloud(v0, (4 + v5), t_26);
tn_arr * t_27 = v0->f27;
int64_t t_28 = ((int64_t)22 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16508781500, t_28, t_27->len);
float t_29 = ((float *)t_27->p)[t_28];
f__put_graph_cloud(v0, (8 + v5), t_29);
float t_30 = ((float *)d_15)[((int64_t)4 + (int64_t)v5)];
f__put_graph_cloud(v0, (40 + v5), t_30);
float t_31 = ((float *)d_15)[((int64_t)8 + (int64_t)v5)];
f__put_graph_cloud(v0, (44 + v5), t_31);
}
} else {
for (v5 = 0; v5 < 3; v5++) {
tn_arr * t_32 = v0->f27;
int64_t t_33 = ((int64_t)19 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16508781499, t_33, t_32->len);
float t_34 = ((float *)t_32->p)[t_33];
f__put_graph_cloud(v0, (4 + v5), t_34);
tn_arr * t_35 = v0->f27;
int64_t t_36 = ((int64_t)22 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16508781500, t_36, t_35->len);
float t_37 = ((float *)t_35->p)[t_36];
f__put_graph_cloud(v0, (8 + v5), t_37);
int64_t t_38 = ((int64_t)4 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_15, 0)) tn_panic(1, 16508781501, t_38, l_15);
float t_39 = ((float *)d_15)[t_38];
f__put_graph_cloud(v0, (40 + v5), t_39);
int64_t t_40 = ((int64_t)8 + (int64_t)v5);
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_15, 0)) tn_panic(1, 16508781502, t_40, l_15);
float t_41 = ((float *)d_15)[t_40];
f__put_graph_cloud(v0, (44 + v5), t_41);
}

}

int64_t t_42 = (int64_t)2;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781504, t_42, v2->len);
float t_43 = ((float *)v2->p)[t_42];
f__put_graph_cloud(v0, 7, t_43);
int64_t t_44 = (int64_t)7;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781505, t_44, v2->len);
float t_45 = ((float *)v2->p)[t_44];
f__put_graph_cloud(v0, 43, t_45);
float t_46;
int64_t t_47 = (int64_t)11;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781506, t_47, v2->len);
float t_48 = ((float *)v2->p)[t_47];
uint8_t t_49 = (t_48 != (0.0f));
switch (t_49) {
case INT64_C(1):
{
int64_t t_50 = (int64_t)46;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781506, t_50, v3->len);
int64_t t_51 = ((int64_t *)v3->p)[t_50];
t_46 = ((float)(INT64_C(1) + t_51));
break;
}
default: {
t_46 = (0.0f);
break;
}
}
f__put_graph_cloud(v0, 47, t_46);
int64_t t_52 = (int64_t)12;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781507, t_52, v2->len);
float t_53 = ((float *)v2->p)[t_52];
uint8_t t_54 = (t_53 != (0.0f));
if (t_54) {
int64_t t_55 = (int64_t)39;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781507, t_55, v3->len);
int64_t t_56 = ((int64_t *)v3->p)[t_55];
t_54 = (t_56 != INT64_C(0));
}
if (t_54) {
S_gpu_Gpu * t_57 = v0->f2;
int64_t t_58 = f_fence_gpu(t_57);
int64_t t_59 = (int64_t)39;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781508, t_59, v3->len);
int64_t t_60 = ((int64_t *)v3->p)[t_59];
v6 = (t_58 - t_60);
uint8_t t_61 = (v6 > INT64_C(0));
if (t_61) {
t_61 = (v6 <= INT64_C(2));
}
if (t_61) {
{
for (v7 = 0; v7 < 32; v7++) {
tn_arr * t_62 = v0->f28;
int64_t t_63 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16508781510, t_63, t_62->len);
float t_64 = ((float *)t_62->p)[t_63];
f__put_graph_cloud(v0, (48 + v7), t_64);
}

}

f__put_graph_cloud(v0, 80, (1.0f));
int64_t t_65 = 32;
int64_t t_66 = INT64_C(0) + t_65;
int64_t t_67 = 35;
int64_t t_68 = INT64_C(0) + t_67;
{
for (v8 = 0; v8 < 3; v8++) {
tn_arr * t_69 = v0->f28;
int64_t t_70 = ((int64_t)32 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_69->len, 0)) tn_panic(1, 16508781513, t_70, t_69->len);
float t_71 = ((float *)t_69->p)[t_70];
f__put_graph_cloud(v0, (81 + v8), t_71);
tn_arr * t_72 = v0->f28;
int64_t t_73 = ((int64_t)35 + (int64_t)v8);
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)t_72->len, 0)) tn_panic(1, 16508781514, t_73, t_72->len);
float t_74 = ((float *)t_72->p)[t_73];
f__put_graph_cloud(v0, (84 + v8), t_74);
}

}

}
int64_t t_75 = (int64_t)39;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781517, t_75, v3->len);
((int64_t *)v3->p)[t_75] = INT64_C(0);
}
float t_76;
int64_t t_77 = (int64_t)13;
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781519, t_77, v2->len);
float t_78 = ((float *)v2->p)[t_77];
uint8_t t_79 = (t_78 != (0.0f));
switch (t_79) {
case INT64_C(1):
{
t_76 = (1.0f);
break;
}
default: {
t_76 = (0.0f);
break;
}
}
f__put_graph_cloud(v0, 87, t_76);
tn_arr * t_80 = v0->f31;
int64_t t_81 = (int64_t)88;
int64_t t_82 = (int64_t)14;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781520, t_82, v2->len);
float t_83 = ((float *)v2->p)[t_82];
int32_t t_84 = tn_f2i32(t_83);
int64_t t_85 = ((int64_t)t_84);
if (__builtin_expect((uint32_t)t_85 != t_85, 0)) tn_panic(17, 16508781520, t_85, 5);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16508781520, t_81, t_80->len);
((uint32_t *)t_80->p)[t_81] = t_85;
tn_arr * t_86 = v0->f31;
int64_t t_87 = (int64_t)89;
int64_t t_88;
int64_t t_89 = (int64_t)3;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781521, t_89, v3->len);
int64_t t_90 = ((int64_t *)v3->p)[t_89];
uint8_t t_91 = (t_90 != INT64_C(0));
if (!t_91) {
int64_t t_92 = (int64_t)8;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781521, t_92, v3->len);
int64_t t_93 = ((int64_t *)v3->p)[t_92];
t_91 = (t_93 != INT64_C(0));
}
uint8_t t_94 = t_91;
switch (t_94) {
case INT64_C(1):
{
t_88 = INT64_C(1);
break;
}
default: {
t_88 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint32_t)t_88 != t_88, 0)) tn_panic(17, 16508781521, t_88, 5);
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_86->len, 0)) tn_panic(1, 16508781521, t_87, t_86->len);
((uint32_t *)t_86->p)[t_87] = t_88;
tn_arr * t_95 = v0->f31;
int64_t t_96 = (int64_t)90;
int64_t t_97;
int64_t t_98 = (int64_t)3;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781522, t_98, v3->len);
int64_t t_99 = ((int64_t *)v3->p)[t_98];
uint8_t t_100 = (t_99 != INT64_C(0));
switch (t_100) {
case INT64_C(1):
{
t_97 = INT64_C(0);
break;
}
default: {
int64_t t_101 = (int64_t)2;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781522, t_101, v3->len);
int64_t t_102 = ((int64_t *)v3->p)[t_101];
t_97 = t_102;
break;
}
}
if (__builtin_expect((uint32_t)t_97 != t_97, 0)) tn_panic(17, 16508781522, t_97, 5);
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)t_95->len, 0)) tn_panic(1, 16508781522, t_96, t_95->len);
((uint32_t *)t_95->p)[t_96] = t_97;
tn_arr * t_103 = v0->f31;
int64_t t_104 = (int64_t)91;
int64_t t_105 = f__corner_bytes(v3);
int64_t t_106 = INT64_C(4);
int64_t t_107 = (t_105 / t_106);
if (__builtin_expect((uint32_t)t_107 != t_107, 0)) tn_panic(17, 16508781523, t_107, 5);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)t_103->len, 0)) tn_panic(1, 16508781523, t_104, t_103->len);
((uint32_t *)t_103->p)[t_104] = t_107;
}
static inline uint8_t f__begin_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t t_1 = f__kernel_graph_cloud(v0, v1);
v4 = t_1;
uint8_t t_2 = (v4 == 0);
if (!t_2) {
S_gpu_Gpu * t_3 = v0->f2;
uint8_t t_4 = f_begin_compute(t_3, v4);
t_2 = (!t_4);
}
if (t_2) {
return 0;
}
v0->f33 = 1;
int32_t t_5 = v2->len;
int32_t t_6 = t_5;
int64_t l_7 = v2->len; void *d_7 = (void *)v2->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_6, l_7), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_6; v5++) {
S_gpu_Gpu * t_8 = v0->f2;
int64_t t_9 = ((int64_t *)d_7)[(int64_t)v5];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16508781530, t_9, 4);
f_compute_buffer(t_8, v5, ((int32_t)t_9));
}
} else {
for (v5 = 0; v5 < t_6; v5++) {
S_gpu_Gpu * t_10 = v0->f2;
int64_t t_11 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_7, 0)) tn_panic(1, 16508781530, t_11, l_7);
int64_t t_12 = ((int64_t *)d_7)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16508781530, t_12, 4);
f_compute_buffer(t_10, v5, ((int32_t)t_12));
}

}

S_gpu_Gpu * t_13 = v0->f2;
f_compute_words(t_13, v3);
return 1;
}
static inline uint8_t f__end_step(S_graph_cloud_Cloud * v0, uint8_t v1) {
S_gpu_Gpu * t_1 = v0->f2;
f_end_compute(t_1);
if (v1) {
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781537, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
((int64_t *)t_2->p)[t_3] = (t_4 + INT64_C(1));
}
return v1;
}
static inline uint8_t f__run_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2, tn_arr * v3, int64_t v4) {
uint8_t t_1 = f__begin_graph_cloud(v0, v1, v2, v3);
uint8_t t_2 = t_1;
if (t_2) {
S_gpu_Gpu * t_3 = v0->f2;
uint8_t t_4 = f_dispatch_gpu(t_3, v4, INT64_C(1));
uint8_t t_5 = f__end_step(v0, t_4);
t_2 = t_5;
}
return t_2;
}
static inline uint8_t f__step_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) {
tn_arr * t_1 = v0->f31;
int64_t t_2 = (int64_t)12;
int64_t t_3 = ((int64_t)v2);
if (__builtin_expect((uint32_t)t_3 != t_3, 0)) tn_panic(17, 16508781546, t_3, 5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781546, t_2, t_1->len);
((uint32_t *)t_1->p)[t_2] = t_3;
tn_arr * t_4 = v0->f31;
uint8_t t_5 = f__run_graph_cloud(v0, v1, v3, t_4, v4);
return t_5;
}
static inline uint8_t f__step_list(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) {
tn_arr * t_1 = v0->f31;
int64_t t_2 = (int64_t)12;
int64_t t_3 = ((int64_t)v2);
if (__builtin_expect((uint32_t)t_3 != t_3, 0)) tn_panic(17, 16508781552, t_3, 5);
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781552, t_2, t_1->len);
((uint32_t *)t_1->p)[t_2] = t_3;
S_gpu_Gpu * t_4 = v0->f2;
uint8_t t_5 = f_can_gpu(t_4, 5);
if ((!t_5)) {
tn_arr * t_6 = v0->f31;
uint8_t t_7 = f__run_graph_cloud(v0, v1, v3, t_6, v4);
return t_7;
}
tn_arr * t_8 = v0->f31;
uint8_t t_9 = f__begin_graph_cloud(v0, v1, v3, t_8);
uint8_t t_10 = (!t_9);
if (!t_10) {
S_gpu_Gpu * t_11 = v0->f2;
tn_arr * t_12 = v0->f0;
int64_t t_13 = (int64_t)59;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508781554, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 16508781554, t_14, 4);
uint8_t t_15 = f_dispatch_indirect(t_11, ((int32_t)t_14), INT64_C(0));
uint8_t t_16 = f__end_step(v0, t_15);
t_10 = (!t_16);
}
if (t_10) {
return 0;
}
tn_arr * t_17 = v0->f1;
int64_t t_18 = (int64_t)7;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508781555, t_18, t_17->len);
int64_t t_19 = ((int64_t *)t_17->p)[t_18];
((int64_t *)t_17->p)[t_18] = (t_19 + INT64_C(1));
return 1;
}
static inline uint8_t f__command_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)62;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781559, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)63;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508781559, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
tn_arr * t_7 = tn_del_arr_new(0, 2, 8, 5158, 16508781559);
((int64_t *)t_7->p)[0] = t_3;
((int64_t *)t_7->p)[1] = t_6;
uint8_t t_8 = f__step_graph_cloud(v0, 8, v1, t_7, INT64_C(1));
return t_8;
}
static inline uint8_t f__birth_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int64_t v2) {
tn_arr * v3;
tn_arr * t_1 = v0->f0;
v3 = t_1;
int64_t t_2 = (int64_t)53;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_2, v3->len);
int64_t t_3 = ((int64_t *)v3->p)[t_2];
int64_t t_4 = (int64_t)54;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_4, v3->len);
int64_t t_5 = ((int64_t *)v3->p)[t_4];
int64_t t_6 = (int64_t)55;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_6, v3->len);
int64_t t_7 = ((int64_t *)v3->p)[t_6];
int64_t t_8 = (int64_t)64;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_8, v3->len);
int64_t t_9 = ((int64_t *)v3->p)[t_8];
int64_t t_10 = (int64_t)65;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_10, v3->len);
int64_t t_11 = ((int64_t *)v3->p)[t_10];
int64_t t_12 = (int64_t)69;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_12, v3->len);
int64_t t_13 = ((int64_t *)v3->p)[t_12];
int64_t t_14 = (int64_t)66;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_14, v3->len);
int64_t t_15 = ((int64_t *)v3->p)[t_14];
int64_t t_16 = (int64_t)68;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v3->len, 0)) tn_panic(1, 16508781563, t_16, v3->len);
int64_t t_17 = ((int64_t *)v3->p)[t_16];
tn_arr * t_18 = tn_del_arr_new(0, 8, 8, 5158, 16508781563);
((int64_t *)t_18->p)[0] = t_3;
((int64_t *)t_18->p)[1] = t_5;
((int64_t *)t_18->p)[2] = t_7;
((int64_t *)t_18->p)[3] = t_9;
((int64_t *)t_18->p)[4] = t_11;
((int64_t *)t_18->p)[5] = t_13;
((int64_t *)t_18->p)[6] = t_15;
((int64_t *)t_18->p)[7] = t_17;
uint8_t t_19 = f__step_graph_cloud(v0, 2, v1, t_18, v2);
return t_19;
}
static tn_arr * f__corners_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int64_t t_2 = (int64_t)53;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
int64_t t_4 = (int64_t)65;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
int64_t t_6 = (int64_t)69;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
int64_t t_8 = (int64_t)67;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
int64_t t_12;
int64_t t_13 = (int64_t)3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_13, v2->len);
int64_t t_14 = ((int64_t *)v2->p)[t_13];
uint8_t t_15 = (t_14 != INT64_C(0));
switch (t_15) {
case INT64_C(1):
{
int64_t t_16 = (int64_t)56;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
t_12 = t_17;
break;
}
default: {
int64_t t_18 = (int64_t)55;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_18, v2->len);
int64_t t_19 = ((int64_t *)v2->p)[t_18];
t_12 = t_19;
break;
}
}
int64_t t_20 = (int64_t)62;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
int64_t t_22 = (int64_t)70;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781568, t_22, v2->len);
int64_t t_23 = ((int64_t *)v2->p)[t_22];
tn_arr * t_24 = tn_del_arr_new(0, 8, 8, 5158, 16508781568);
((int64_t *)t_24->p)[0] = t_3;
((int64_t *)t_24->p)[1] = t_5;
((int64_t *)t_24->p)[2] = t_7;
((int64_t *)t_24->p)[3] = t_9;
((int64_t *)t_24->p)[4] = t_11;
((int64_t *)t_24->p)[5] = t_12;
((int64_t *)t_24->p)[6] = t_21;
((int64_t *)t_24->p)[7] = t_23;
return t_24;
}
static inline tn_arr * f__movers(S_graph_cloud_Cloud * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int64_t t_2 = (int64_t)53;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_2, v2->len);
int64_t t_3 = ((int64_t *)v2->p)[t_2];
int64_t t_4 = (int64_t)65;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_4, v2->len);
int64_t t_5 = ((int64_t *)v2->p)[t_4];
int64_t t_6 = (int64_t)69;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
int64_t t_8 = (int64_t)66;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
int64_t t_10 = (int64_t)68;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
int64_t t_12 = (int64_t)67;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
int64_t t_14 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
int64_t t_16 = (int64_t)62;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781573, t_16, v2->len);
int64_t t_17 = ((int64_t *)v2->p)[t_16];
tn_arr * t_18 = tn_del_arr_new(0, 8, 8, 5158, 16508781573);
((int64_t *)t_18->p)[0] = t_3;
((int64_t *)t_18->p)[1] = t_5;
((int64_t *)t_18->p)[2] = t_7;
((int64_t *)t_18->p)[3] = t_9;
((int64_t *)t_18->p)[4] = t_11;
((int64_t *)t_18->p)[5] = t_13;
((int64_t *)t_18->p)[6] = t_15;
((int64_t *)t_18->p)[7] = t_17;
return t_18;
}
static inline uint8_t f__clear_errors(S_graph_cloud_Cloud * v0) {
tn_arr * t_1;
tn_arr * t_2 = v0->f6;
int64_t t_3 = (int64_t)13;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781576, t_3, t_2->len);
float t_4 = ((float *)t_2->p)[t_3];
uint8_t t_5 = (t_4 != (0.0f));
switch (t_5) {
case INT64_C(1):
{
tn_arr * t_6 = tn_arr_new(2, 4, 16508781576);
((uint32_t *)t_6->p)[0] = INT64_C(0);
((uint32_t *)t_6->p)[1] = INT64_C(0);
t_1 = t_6;
break;
}
default: {
tn_arr * t_7 = tn_arr_new(1, 4, 16508781576);
((uint32_t *)t_7->p)[0] = INT64_C(0);
t_1 = t_7;
break;
}
}
uint8_t t_8 = f__send_graph_cloud(v0, 68, t_1);
return t_8;
}
static inline int64_t f_step_graph_cloud(S_graph_cloud_Cloud * v0, float v1) {
tn_arr * v2;
S_gpu_Gpu * v3;
float v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v3 = t_2;
int64_t t_3 = (int64_t)40;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781583, t_3, v2->len);
((int64_t *)v2->p)[t_3] = INT64_C(0);
int64_t t_4 = (int64_t)14;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781584, t_4, v2->len);
((int64_t *)v2->p)[t_4] = INT64_C(0);
uint8_t t_5 = f__finite_graph_cloud(v1);
uint8_t t_6 = (!t_5);
if (!t_6) {
t_6 = ((uint8_t)tn_lt_f32(v1, (0.0f)));
}
if (t_6) {
return INT64_C(0);
}
float t_7 = tn_min_f32(v1, (0.1f));
v4 = t_7;
int64_t t_8 = (int64_t)12;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781587, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if ((t_9 != INT64_C(0))) {
f__dark_graph_cloud(v0);
uint8_t t_10 = f__fail_graph_cloud(v0, INT64_C(2));
return INT64_C(0);
}
uint8_t t_11 = f_healthy_gpu(v3);
if ((!t_11)) {
tn_arr * t_12 = v0->f1;
int64_t t_13 = (int64_t)22;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508781593, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
((int64_t *)t_12->p)[t_13] = (t_14 + INT64_C(1));
return INT64_C(2);
}
uint8_t t_15 = f_can_update_shared(v3);
if ((!t_15)) {
tn_arr * t_16 = v0->f1;
int64_t t_17 = (int64_t)26;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16508781597, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
((int64_t *)t_16->p)[t_17] = (t_18 + INT64_C(1));
f__dark_graph_cloud(v0);
uint8_t t_19 = f__fail_graph_cloud(v0, INT64_C(4));
return INT64_C(0);
}
int64_t t_20 = (int64_t)45;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781602, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
uint8_t t_22 = (t_21 != INT64_C(0));
if (t_22) {
void * t_23 = v0->f3;
int64_t t_24 = f_ask_gpu(t_23, 5, INT64_C(0), INT64_C(0));
t_22 = (t_24 == INT64_C(0));
}
if (t_22) {
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)24;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16508781603, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
((int64_t *)t_25->p)[t_26] = (t_27 + INT64_C(1));
f__dark_graph_cloud(v0);
uint8_t t_28 = f__fail_graph_cloud(v0, INT64_C(5));
return INT64_C(0);
}
f__mark_graph_cloud(v0);
int64_t t_29;
int64_t t_30 = (int64_t)3;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781609, t_30, v2->len);
int64_t t_31 = ((int64_t *)v2->p)[t_30];
uint8_t t_32 = (t_31 != INT64_C(0));
switch (t_32) {
case INT64_C(1):
{
tn_ks = ks; tn_ksd = 0;
int64_t t_33 = f__step_owned(v0, v4);
t_29 = t_33;
break;
}
default: {
int64_t t_34 = f__step_here(v0, v4);
t_29 = t_34;
break;
}
}
return t_29;
}
static inline int64_t f__unsent(S_graph_cloud_Cloud * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)24;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508781613, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)13;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508781614, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = INT64_C(1);
f__lose_graph_cloud(v0);
f__dark_graph_cloud(v0);
uint8_t t_6 = f__fail_graph_cloud(v0, v1);
return INT64_C(0);
}
static inline uint8_t f__send_at(S_graph_cloud_Cloud * v0, int32_t v1, void * v2, int64_t v3, int64_t v4) {
S_gpu_Gpu * t_1 = v0->f2;
tn_arr * t_2 = v0->f0;
int64_t t_3 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 16508781622, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16508781622, t_4, 4);
uint8_t t_5 = f_update_storage_at(t_1, ((int32_t)t_4), v2, v3, v4);
if ((!t_5)) {
return 0;
}
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)37;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508781623, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
((int64_t *)t_6->p)[t_7] = (t_8 + v3);
return 1;
}
static inline int64_t f__step_here(S_graph_cloud_Cloud * v0, float v1) {
tn_arr * v2;
S_gpu_Gpu * v3;
tn_arr * v4;
int64_t v5;
int32_t v6;
int32_t v7;
int64_t v8;
int64_t v9;
int64_t v10;
int64_t v11;
int64_t v12;
int32_t v13;
int32_t v14;
int64_t v15;
uint8_t v16;
uint8_t v17;
uint8_t v18;
uint8_t v19;
int64_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
tn_arr * t_1 = v0->f0;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v3 = t_2;
tn_arr * t_3 = v0->f1;
v4 = t_3;
int64_t t_4 = f_done_frame(v3);
v5 = t_4;
if ((v5 != INT64_C(0))) {
v6 = 0;
int64_t t_5 = (int64_t)21;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781635, t_5, v2->len);
int64_t t_6 = ((int64_t *)v2->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 16508781635, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
int64_t l_8 = v4->len; void *d_8 = (void *)v4->p;
if (__builtin_expect(tn_counts_in(v6, INT64_C(1), 0, t_7), 1)) {
for (v7 = 0; v7 < t_7; v7++) {
tn_arr * t_9 = v0->f17;
int64_t t_10 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16508781636, t_10, t_9->len);
int64_t t_11 = ((int64_t *)t_9->p)[t_10];
if ((t_11 > v5)) {
tn_arr * t_12 = v0->f16;
int64_t t_13 = (int64_t)v6;
tn_arr * t_14 = v0->f16;
int64_t t_15 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781637, t_15, t_14->len);
int64_t t_16 = ((uint32_t *)t_14->p)[t_15];
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 16508781637, t_13, t_12->len);
((uint32_t *)t_12->p)[t_13] = t_16;
tn_arr * t_17 = v0->f17;
int64_t t_18 = (int64_t)v6;
tn_arr * t_19 = v0->f17;
int64_t t_20 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_19->len, 0)) tn_panic(1, 16508781638, t_20, t_19->len);
int64_t t_21 = ((int64_t *)t_19->p)[t_20];
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508781638, t_18, t_17->len);
((int64_t *)t_17->p)[t_18] = t_21;
v6 = (v6 + 1);
} else {
tn_arr * t_22 = v0->f16;
int64_t t_23 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16508781641, t_23, t_22->len);
int64_t t_24 = ((uint32_t *)t_22->p)[t_23];
if (__builtin_expect((int32_t)t_24 != t_24, 0)) tn_panic(17, 16508781641, t_24, 4);
f__give_back(v0, ((int32_t)t_24));
int64_t t_25 = (int64_t)21;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_8, 0)) tn_panic(1, 16508781642, t_25, l_8);
int64_t t_26 = ((int64_t *)d_8)[t_25];
((int64_t *)d_8)[t_25] = (t_26 + INT64_C(1));
}
}
} else {
for (v7 = 0; v7 < t_7; v7++) {
tn_arr * t_27 = v0->f17;
int64_t t_28 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 16508781636, t_28, t_27->len);
int64_t t_29 = ((int64_t *)t_27->p)[t_28];
if ((t_29 > v5)) {
tn_arr * t_30 = v0->f16;
int64_t t_31 = (int64_t)v6;
tn_arr * t_32 = v0->f16;
int64_t t_33 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 16508781637, t_33, t_32->len);
int64_t t_34 = ((uint32_t *)t_32->p)[t_33];
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16508781637, t_31, t_30->len);
((uint32_t *)t_30->p)[t_31] = t_34;
tn_arr * t_35 = v0->f17;
int64_t t_36 = (int64_t)v6;
tn_arr * t_37 = v0->f17;
int64_t t_38 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)t_37->len, 0)) tn_panic(1, 16508781638, t_38, t_37->len);
int64_t t_39 = ((int64_t *)t_37->p)[t_38];
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16508781638, t_36, t_35->len);
((int64_t *)t_35->p)[t_36] = t_39;
int32_t t_40; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_40), 0)) tn_panic(217, 16508781639, 0, 0);
v6 = t_40;
} else {
tn_arr * t_41 = v0->f16;
int64_t t_42 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16508781641, t_42, t_41->len);
int64_t t_43 = ((uint32_t *)t_41->p)[t_42];
if (__builtin_expect((int32_t)t_43 != t_43, 0)) tn_panic(17, 16508781641, t_43, 4);
f__give_back(v0, ((int32_t)t_43));
int64_t t_44 = (int64_t)21;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)l_8, 0)) tn_panic(1, 16508781642, t_44, l_8);
int64_t t_45 = ((int64_t *)d_8)[t_44];
((int64_t *)d_8)[t_44] = (t_45 + INT64_C(1));
}
}

}

int64_t t_46 = (int64_t)21;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781645, t_46, v2->len);
((int64_t *)v2->p)[t_46] = ((int64_t)v6);
}
int64_t t_47 = (int64_t)30;
int64_t t_48 = (int64_t)21;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781647, t_48, v2->len);
int64_t t_49 = ((int64_t *)v2->p)[t_48];
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781647, t_47, v4->len);
((int64_t *)v4->p)[t_47] = t_49;
int64_t t_50 = (int64_t)18;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781648, t_50, v2->len);
int64_t t_51 = ((int64_t *)v2->p)[t_50];
v8 = t_51;
int64_t t_52 = (int64_t)35;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781649, t_52, v4->len);
((int64_t *)v4->p)[t_52] = INT64_C(0);
v9 = INT64_C(0);
v10 = INT64_C(0);
v11 = INT64_C(0);
v12 = INT64_C(0);
tn_arr * t_53 = v0->f11;
int32_t t_54 = t_53->len;
int32_t t_55 = t_54;
{
for (v13 = 0; v13 < t_55; v13++) {
tn_arr * t_56 = v0->f11;
int64_t t_57 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_56->len, 0)) tn_panic(1, 16508781655, t_57, t_56->len);
int32_t t_58 = ((int32_t *)t_56->p)[t_57];
if ((t_58 == 0)) {
continue;
}
v12 = (v12 + INT64_C(1));
tn_arr * t_59 = v0->f11;
int64_t t_60 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)t_59->len, 0)) tn_panic(1, 16508781657, t_60, t_59->len);
int32_t t_61 = ((int32_t *)t_59->p)[t_60];
v11 = (v11 + ((int64_t)t_61));
int32_t t_62; if (__builtin_expect(__builtin_mul_overflow(v13, 64, &t_62), 0)) tn_panic(217, 16508781658, 0, 0);
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow((v13 + 1), 64, &t_63), 0)) tn_panic(217, 16508781658, 0, 0);
tn_arr * t_64 = v0->f10;
int32_t t_65 = t_64->len;
int32_t t_66 = t_65 < t_63 ? t_65 : t_63;
int32_t t_67 = t_66;
tn_arr *r_68 = v0->f10; int64_t l_68 = r_68 ? r_68->len : 0; void *d_68 = r_68 ? r_68->p : 0;
tn_arr *r_69 = v0->f10; int64_t l_69 = r_69 ? r_69->len : 0; void *d_69 = r_69 ? r_69->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), t_62, t_67, l_68) && tn_fits(INT64_C(0), t_62, t_67, l_69), 1), 1, 1.0)) {
for (v14 = t_62; v14 < t_67; v14++) {
float t_70 = ((float *)d_68)[(int64_t)v14];
if ((t_70 <= (0.0f))) {
continue;
}
v9 = (((int64_t)v14) + INT64_C(1));
float t_71 = ((float *)d_69)[(int64_t)v14];
if (((uint8_t)tn_lt_f32(v1, t_71))) {
tn_arr * t_72 = v0->f14;
if (__builtin_expect((int32_t)v10 != v10, 0)) tn_panic(17, 16508781662, v10, 4);
int64_t t_73 = (int64_t)((int32_t)v10);
if (__builtin_expect((uint64_t)t_73 >= (uint64_t)t_72->len, 0)) tn_panic(1, 16508781662, t_73, t_72->len);
((uint32_t *)t_72->p)[t_73] = ((int64_t)v14);
v10 = (v10 + INT64_C(1));
}
}
} else {
for (v14 = t_62; v14 < t_67; v14++) {
tn_arr * t_74 = v0->f10;
int64_t t_75 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 16508781659, t_75, t_74->len);
float t_76 = ((float *)t_74->p)[t_75];
if ((t_76 <= (0.0f))) {
continue;
}
v9 = (((int64_t)v14) + INT64_C(1));
tn_arr * t_77 = v0->f10;
int64_t t_78 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)t_77->len, 0)) tn_panic(1, 16508781661, t_78, t_77->len);
float t_79 = ((float *)t_77->p)[t_78];
if (((uint8_t)tn_lt_f32(v1, t_79))) {
tn_arr * t_80 = v0->f14;
if (__builtin_expect((int32_t)v10 != v10, 0)) tn_panic(17, 16508781662, v10, 4);
int64_t t_81 = (int64_t)((int32_t)v10);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_80->len, 0)) tn_panic(1, 16508781662, t_81, t_80->len);
((uint32_t *)t_80->p)[t_81] = ((int64_t)v14);
v10 = (v10 + INT64_C(1));
}
}

}

}

}

int64_t t_82 = (int64_t)8;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781667, t_82, v4->len);
((int64_t *)v4->p)[t_82] = v11;
int64_t t_83 = (int64_t)9;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781668, t_83, v4->len);
((int64_t *)v4->p)[t_83] = v12;
int64_t t_84 = (int64_t)19;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781669, t_84, v2->len);
int64_t t_85 = ((int64_t *)v2->p)[t_84];
v15 = t_85;
int64_t t_86 = (int64_t)13;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781670, t_86, v2->len);
int64_t t_87 = ((int64_t *)v2->p)[t_86];
v16 = (t_87 != INT64_C(0));
uint8_t t_88 = (v9 == INT64_C(0));
if (t_88) {
t_88 = (v8 == INT64_C(0));
}
uint8_t t_89 = t_88;
if (t_89) {
t_89 = (v15 == INT64_C(0));
}
uint8_t t_90 = t_89;
if (t_90) {
t_90 = (!v16);
}
uint8_t t_91 = t_90;
if (t_91) {
int64_t t_92 = (int64_t)37;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781671, t_92, v2->len);
int64_t t_93 = ((int64_t *)v2->p)[t_92];
t_91 = (t_93 == INT64_C(0));
}
if (t_91) {
int64_t t_94 = (int64_t)10;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781672, t_94, v2->len);
((int64_t *)v2->p)[t_94] = INT64_C(0);
int64_t t_95 = (int64_t)10;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781673, t_95, v4->len);
((int64_t *)v4->p)[t_95] = INT64_C(0);
int64_t t_96 = (int64_t)0;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781674, t_96, v4->len);
((int64_t *)v4->p)[t_96] = INT64_C(0);
int64_t t_97 = (int64_t)11;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781675, t_97, v2->len);
((int64_t *)v2->p)[t_97] = INT64_C(1);
int64_t t_98 = (int64_t)43;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781676, t_98, v2->len);
((int64_t *)v2->p)[t_98] = INT64_C(1);
return INT64_C(1);
}
uint8_t t_99 = ((uint8_t)tn_lt_f32((0.0f), v1));
if (!t_99) {
t_99 = (v8 > INT64_C(0));
}
uint8_t t_100 = t_99;
if (!t_100) {
t_100 = (v15 > INT64_C(0));
}
uint8_t t_101 = t_100;
if (!t_101) {
int64_t t_102 = (int64_t)37;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781680, t_102, v2->len);
int64_t t_103 = ((int64_t *)v2->p)[t_102];
t_101 = (t_103 != INT64_C(0));
}
uint8_t t_104 = t_101;
if (!t_104) {
t_104 = v16;
}
v17 = t_104;
if ((v15 > INT64_C(0))) {
int64_t t_105 = (int64_t)60;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781682, t_105, v2->len);
int64_t t_106 = ((int64_t *)v2->p)[t_105];
if (__builtin_expect((int32_t)t_106 != t_106, 0)) tn_panic(17, 16508781682, t_106, 4);
tn_arr * t_107 = v0->f15;
void * t_108 = f__word_graph_cloud(t_107, INT64_C(0));
uint8_t t_109 = f_update_storage_at(v3, ((int32_t)t_106), t_108, (v15 * INT64_C(4)), INT64_C(0));
if ((!t_109)) {
int64_t t_110 = (int64_t)23;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781683, t_110, v4->len);
int64_t t_111 = ((int64_t *)v4->p)[t_110];
((int64_t *)v4->p)[t_110] = (t_111 + INT64_C(1));
f__dark_graph_cloud(v0);
uint8_t t_112 = f__fail_graph_cloud(v0, INT64_C(103));
return INT64_C(0);
}
int64_t t_113 = (int64_t)29;
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781688, t_113, v4->len);
int64_t t_114 = ((int64_t *)v4->p)[t_113];
((int64_t *)v4->p)[t_113] = (t_114 + (v15 * INT64_C(4)));
}
uint8_t t_115 = f__clear_errors(v0);
if ((!t_115)) {
int64_t t_116 = f__unsent(v0, INT64_C(104));
return t_116;
}
int64_t t_117 = (int64_t)37;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781692, t_117, v2->len);
int64_t t_118 = ((int64_t *)v2->p)[t_117];
uint8_t t_119 = (t_118 != INT64_C(0));
if (!t_119) {
t_119 = v16;
}
uint8_t t_120 = t_119;
if (t_120) {
tn_arr * t_121 = v0->f8;
void * t_122 = f__number_graph_cloud(t_121, INT64_C(0));
tn_arr * t_123 = v0->f8;
int32_t t_124 = t_123->len;
uint8_t t_125 = f__send_at(v0, 65, t_122, (INT64_C(4) * ((int64_t)((int64_t)t_124))), INT64_C(0));
t_120 = (!t_125);
}
if (t_120) {
int64_t t_126 = f__unsent(v0, INT64_C(105));
return t_126;
}
if ((v8 > INT64_C(0))) {
int64_t t_127 = (int64_t)54;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781694, t_127, v2->len);
int64_t t_128 = ((int64_t *)v2->p)[t_127];
if (__builtin_expect((int32_t)t_128 != t_128, 0)) tn_panic(17, 16508781694, t_128, 4);
tn_arr * t_129 = v0->f18;
void * t_130 = f__number_graph_cloud(t_129, INT64_C(0));
uint8_t t_131 = f_update_storage_at(v3, ((int32_t)t_128), t_130, (v8 * INT64_C(64)), INT64_C(0));
if ((!t_131)) {
int64_t t_132 = f__unsent(v0, INT64_C(106));
return t_132;
}
int64_t t_133 = (int64_t)55;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781695, t_133, v2->len);
int64_t t_134 = ((int64_t *)v2->p)[t_133];
if (__builtin_expect((int32_t)t_134 != t_134, 0)) tn_panic(17, 16508781695, t_134, 4);
tn_arr * t_135 = v0->f20;
void * t_136 = f__word_graph_cloud(t_135, INT64_C(0));
uint8_t t_137 = f_update_storage_at(v3, ((int32_t)t_134), t_136, (v8 * INT64_C(4)), INT64_C(0));
if ((!t_137)) {
int64_t t_138 = f__unsent(v0, INT64_C(107));
return t_138;
}
int64_t t_139 = (int64_t)64;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781696, t_139, v2->len);
int64_t t_140 = ((int64_t *)v2->p)[t_139];
if (__builtin_expect((int32_t)t_140 != t_140, 0)) tn_panic(17, 16508781696, t_140, 4);
tn_arr * t_141 = v0->f19;
void * t_142 = f__number_graph_cloud(t_141, INT64_C(0));
uint8_t t_143 = f_update_storage_at(v3, ((int32_t)t_140), t_142, (v8 * INT64_C(32)), INT64_C(0));
if ((!t_143)) {
int64_t t_144 = f__unsent(v0, INT64_C(108));
return t_144;
}
int64_t t_145 = (int64_t)37;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781697, t_145, v4->len);
int64_t t_146 = ((int64_t *)v4->p)[t_145];
((int64_t *)v4->p)[t_145] = (t_146 + (v8 * INT64_C(100)));
}
int64_t t_147 = (int64_t)8;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781700, t_147, v2->len);
int64_t t_148 = ((int64_t *)v2->p)[t_147];
uint8_t t_149 = (t_148 != INT64_C(0));
if (t_149) {
int64_t t_150 = (int64_t)38;
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781700, t_150, v2->len);
int64_t t_151 = ((int64_t *)v2->p)[t_150];
uint8_t t_152 = (t_151 != INT64_C(0));
if (!t_152) {
t_152 = v16;
}
t_149 = t_152;
}
uint8_t t_153 = t_149;
if (t_153) {
tn_arr * t_154 = v0->f12;
void * t_155 = f__long_graph_cloud(t_154, INT64_C(0));
tn_arr * t_156 = v0->f12;
int32_t t_157 = t_156->len;
int64_t t_158 = (int64_t)2;
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781700, t_158, v2->len);
int64_t t_159 = ((int64_t *)v2->p)[t_158];
uint8_t t_160 = f__send_at(v0, 55, t_155, (INT64_C(8) * ((int64_t)((int64_t)t_157))), (t_159 * INT64_C(4)));
t_153 = (!t_160);
}
if (t_153) {
int64_t t_161 = f__unsent(v0, INT64_C(109));
return t_161;
}
int64_t t_162 = (int64_t)5;
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781701, t_162, v2->len);
int64_t t_163 = ((int64_t *)v2->p)[t_162];
v18 = (t_163 != INT64_C(0));
uint8_t t_164 = (v10 > INT64_C(0));
if (t_164) {
t_164 = (!v18);
}
uint8_t t_165 = t_164;
if (t_165) {
tn_arr * t_166 = v0->f14;
void * t_167 = f__word_graph_cloud(t_166, INT64_C(0));
uint8_t t_168 = f__send_at(v0, 61, t_167, (v10 * INT64_C(4)), INT64_C(0));
t_165 = (!t_168);
}
if (t_165) {
int64_t t_169 = f__unsent(v0, INT64_C(110));
return t_169;
}
f__frame_graph_cloud(v0, v1);
tn_arr * t_170 = v0->f31;
int64_t t_171 = ((int64_t)12 + (int64_t)1);
int64_t t_172 = (int64_t)2;
if (__builtin_expect((uint64_t)t_172 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781704, t_172, v2->len);
int64_t t_173 = ((int64_t *)v2->p)[t_172];
if (__builtin_expect((uint32_t)t_173 != t_173, 0)) tn_panic(17, 16508781704, t_173, 5);
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)t_170->len, 0)) tn_panic(1, 16508781704, t_171, t_170->len);
((uint32_t *)t_170->p)[t_171] = t_173;
tn_arr * t_174 = v0->f31;
int64_t t_175 = ((int64_t)12 + (int64_t)2);
if (__builtin_expect((uint32_t)v8 != v8, 0)) tn_panic(17, 16508781705, v8, 5);
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)t_174->len, 0)) tn_panic(1, 16508781705, t_175, t_174->len);
((uint32_t *)t_174->p)[t_175] = v8;
tn_arr * t_176 = v0->f31;
int64_t t_177 = ((int64_t)12 + (int64_t)3);
if (__builtin_expect((uint32_t)v10 != v10, 0)) tn_panic(17, 16508781706, v10, 5);
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)t_176->len, 0)) tn_panic(1, 16508781706, t_177, t_176->len);
((uint32_t *)t_176->p)[t_177] = v10;
v0->f33 = 0;
v19 = 1;
if ((v15 > INT64_C(0))) {
tn_arr * t_178 = v0->f31;
int64_t t_179 = ((int64_t)12 + (int64_t)2);
if (__builtin_expect((uint32_t)v15 != v15, 0)) tn_panic(17, 16508781710, v15, 5);
if (__builtin_expect((uint64_t)t_179 >= (uint64_t)t_178->len, 0)) tn_panic(1, 16508781710, t_179, t_178->len);
((uint32_t *)t_178->p)[t_179] = v15;
int64_t t_180 = (int64_t)53;
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781711, t_180, v2->len);
int64_t t_181 = ((int64_t *)v2->p)[t_180];
int64_t t_182 = (int64_t)60;
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781711, t_182, v2->len);
int64_t t_183 = ((int64_t *)v2->p)[t_182];
tn_arr * t_184 = tn_del_arr_new(0, 2, 8, 5158, 16508781711);
((int64_t *)t_184->p)[0] = t_181;
((int64_t *)t_184->p)[1] = t_183;
tn_arr * t_185 = v0->f31;
uint8_t t_186 = f__run_graph_cloud(v0, 5, t_184, t_185, v15);
v19 = t_186;
if (v19) {
int64_t t_187 = (int64_t)28;
if (__builtin_expect((uint64_t)t_187 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781712, t_187, v4->len);
int64_t t_188 = ((int64_t *)v4->p)[t_187];
((int64_t *)v4->p)[t_187] = (t_188 + INT64_C(1));
}
tn_arr * t_189 = v0->f31;
int64_t t_190 = ((int64_t)12 + (int64_t)2);
if (__builtin_expect((uint32_t)v8 != v8, 0)) tn_panic(17, 16508781713, v8, 5);
if (__builtin_expect((uint64_t)t_190 >= (uint64_t)t_189->len, 0)) tn_panic(1, 16508781713, t_190, t_189->len);
((uint32_t *)t_189->p)[t_190] = v8;
}
uint8_t t_191 = v19;
if (t_191) {
uint8_t t_192 = (!v18);
if (!t_192) {
uint8_t t_193 = f__command_graph_cloud(v0, 0);
t_192 = t_193;
}
t_191 = t_192;
}
uint8_t t_194 = t_191;
if (t_194) {
uint8_t t_195 = (v8 == INT64_C(0));
if (!t_195) {
uint8_t t_196 = f__birth_graph_cloud(v0, 1, v8);
t_195 = t_196;
}
t_194 = t_195;
}
uint8_t t_197 = t_194;
if (t_197) {
uint8_t t_198 = (v9 == INT64_C(0));
if (!t_198) {
t_198 = (!v17);
}
uint8_t t_199 = t_198;
if (!t_199) {
tn_arr * t_200 = f__movers(v0, 61);
uint8_t t_201 = f__step_graph_cloud(v0, 3, 0, t_200, v9);
t_199 = t_201;
}
t_197 = t_199;
}
v19 = t_197;
if (v18) {
uint8_t t_202 = v19;
if (t_202) {
t_202 = (v9 > INT64_C(0));
}
if (t_202) {
tn_arr * t_203 = f__corners_graph_cloud(v0, 61);
uint8_t t_204 = f__step_graph_cloud(v0, 9, 1, t_203, v9);
v19 = t_204;
if (v19) {
int64_t t_205 = (int64_t)32;
if (__builtin_expect((uint64_t)t_205 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781719, t_205, v4->len);
int64_t t_206 = ((int64_t *)v4->p)[t_205];
((int64_t *)v4->p)[t_205] = (t_206 + INT64_C(1));
}
}
uint8_t t_207 = v19;
if (t_207) {
uint8_t t_208 = f__command_graph_cloud(v0, 1);
t_207 = t_208;
}
v19 = t_207;
} else {
if ((v10 > INT64_C(0))) {
uint8_t t_209 = v19;
if (t_209) {
tn_arr * t_210 = f__corners_graph_cloud(v0, 61);
uint8_t t_211 = f__step_graph_cloud(v0, 9, 0, t_210, v10);
t_209 = t_211;
}
v19 = t_209;
}
}
uint8_t t_212 = (!v19);
if (t_212) {
uint8_t t_213 = v0->f33;
t_212 = (!t_213);
}
if (t_212) {
int64_t t_214 = (int64_t)25;
if (__builtin_expect((uint64_t)t_214 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781724, t_214, v4->len);
int64_t t_215 = ((int64_t *)v4->p)[t_214];
((int64_t *)v4->p)[t_214] = (t_215 + INT64_C(1));
int64_t t_216 = (int64_t)13;
if (__builtin_expect((uint64_t)t_216 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781725, t_216, v2->len);
((int64_t *)v2->p)[t_216] = INT64_C(1);
f__lose_graph_cloud(v0);
f__dark_graph_cloud(v0);
uint8_t t_217 = f__fail_graph_cloud(v0, INT64_C(6));
return INT64_C(0);
}
if ((!v19)) {
int64_t t_218 = (int64_t)12;
if (__builtin_expect((uint64_t)t_218 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781732, t_218, v2->len);
((int64_t *)v2->p)[t_218] = INT64_C(1);
f__dark_graph_cloud(v0);
uint8_t t_219 = f__fail_graph_cloud(v0, INT64_C(7));
return INT64_C(0);
}
int64_t t_220 = (int64_t)13;
if (__builtin_expect((uint64_t)t_220 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781737, t_220, v2->len);
((int64_t *)v2->p)[t_220] = INT64_C(0);
int64_t t_221 = (int64_t)37;
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781738, t_221, v2->len);
((int64_t *)v2->p)[t_221] = INT64_C(0);
int64_t t_222 = (int64_t)38;
if (__builtin_expect((uint64_t)t_222 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781739, t_222, v2->len);
((int64_t *)v2->p)[t_222] = INT64_C(0);
if (v17) {
int64_t t_223 = (int64_t)17;
if (__builtin_expect((uint64_t)t_223 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781740, t_223, v2->len);
int64_t t_224 = ((int64_t *)v2->p)[t_223];
((int64_t *)v2->p)[t_223] = (t_224 + INT64_C(1));
}
int64_t t_225 = (int64_t)18;
if (__builtin_expect((uint64_t)t_225 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781741, t_225, v2->len);
((int64_t *)v2->p)[t_225] = INT64_C(0);
int64_t t_226 = f_frame_gpu(v3);
v20 = t_226;
if (__builtin_expect((int32_t)v15 != v15, 0)) tn_panic(17, 16508781743, v15, 4);
int32_t t_227 = ((int32_t)v15);
int64_t l_228 = v2->len; void *d_228 = (void *)v2->p;
tn_arr *r_229 = v0->f15; int64_t l_229 = r_229 ? r_229->len : 0; void *d_229 = r_229 ? r_229->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_227, l_229), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_227; v21++) {
tn_arr * t_230 = v0->f16;
int64_t t_231 = (int64_t)21;
if (__builtin_expect((uint64_t)t_231 >= (uint64_t)l_228, 0)) tn_panic(1, 16508781744, t_231, l_228);
int64_t t_232 = ((int64_t *)d_228)[t_231];
if (__builtin_expect((int32_t)t_232 != t_232, 0)) tn_panic(17, 16508781744, t_232, 4);
int64_t t_233 = (int64_t)((int32_t)t_232);
int64_t t_234 = ((uint32_t *)d_229)[(int64_t)v21];
if (__builtin_expect((uint64_t)t_233 >= (uint64_t)t_230->len, 0)) tn_panic(1, 16508781744, t_233, t_230->len);
((uint32_t *)t_230->p)[t_233] = t_234;
tn_arr * t_235 = v0->f17;
int64_t t_236 = (int64_t)21;
if (__builtin_expect((uint64_t)t_236 >= (uint64_t)l_228, 0)) tn_panic(1, 16508781745, t_236, l_228);
int64_t t_237 = ((int64_t *)d_228)[t_236];
if (__builtin_expect((int32_t)t_237 != t_237, 0)) tn_panic(17, 16508781745, t_237, 4);
int64_t t_238 = (int64_t)((int32_t)t_237);
if (__builtin_expect((uint64_t)t_238 >= (uint64_t)t_235->len, 0)) tn_panic(1, 16508781745, t_238, t_235->len);
((int64_t *)t_235->p)[t_238] = v20;
int64_t t_239 = (int64_t)21;
if (__builtin_expect((uint64_t)t_239 >= (uint64_t)l_228, 0)) tn_panic(1, 16508781746, t_239, l_228);
int64_t t_240 = ((int64_t *)d_228)[t_239];
((int64_t *)d_228)[t_239] = (t_240 + INT64_C(1));
}
} else {
for (v21 = 0; v21 < t_227; v21++) {
tn_arr * t_241 = v0->f16;
int64_t t_242 = (int64_t)21;
if (__builtin_expect((uint64_t)t_242 >= (uint64_t)l_228, 0)) tn_panic(1, 16508781744, t_242, l_228);
int64_t t_243 = ((int64_t *)d_228)[t_242];
if (__builtin_expect((int32_t)t_243 != t_243, 0)) tn_panic(17, 16508781744, t_243, 4);
int64_t t_244 = (int64_t)((int32_t)t_243);
tn_arr * t_245 = v0->f15;
int64_t t_246 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_246 >= (uint64_t)t_245->len, 0)) tn_panic(1, 16508781744, t_246, t_245->len);
int64_t t_247 = ((uint32_t *)t_245->p)[t_246];
if (__builtin_expect((uint64_t)t_244 >= (uint64_t)t_241->len, 0)) tn_panic(1, 16508781744, t_244, t_241->len);
((uint32_t *)t_241->p)[t_244] = t_247;
tn_arr * t_248 = v0->f17;
int64_t t_249 = (int64_t)21;
if (__builtin_expect((uint64_t)t_249 >= (uint64_t)l_228, 0)) tn_panic(1, 16508781745, t_249, l_228);
int64_t t_250 = ((int64_t *)d_228)[t_249];
if (__builtin_expect((int32_t)t_250 != t_250, 0)) tn_panic(17, 16508781745, t_250, 4);
int64_t t_251 = (int64_t)((int32_t)t_250);
if (__builtin_expect((uint64_t)t_251 >= (uint64_t)t_248->len, 0)) tn_panic(1, 16508781745, t_251, t_248->len);
((int64_t *)t_248->p)[t_251] = v20;
int64_t t_252 = (int64_t)21;
if (__builtin_expect((uint64_t)t_252 >= (uint64_t)l_228, 0)) tn_panic(1, 16508781746, t_252, l_228);
int64_t t_253 = ((int64_t *)d_228)[t_252];
((int64_t *)d_228)[t_252] = (t_253 + INT64_C(1));
}

}

int64_t t_254 = (int64_t)19;
if (__builtin_expect((uint64_t)t_254 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781748, t_254, v2->len);
((int64_t *)v2->p)[t_254] = INT64_C(0);
int64_t t_255 = (int64_t)30;
int64_t t_256 = (int64_t)21;
if (__builtin_expect((uint64_t)t_256 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781749, t_256, v2->len);
int64_t t_257 = ((int64_t *)v2->p)[t_256];
if (__builtin_expect((uint64_t)t_255 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781749, t_255, v4->len);
((int64_t *)v4->p)[t_255] = t_257;
tn_arr * t_258 = v0->f11;
int32_t t_259 = t_258->len;
int32_t t_260 = t_259;
int64_t l_261 = v4->len; void *d_261 = (void *)v4->p;
{
for (v22 = 0; v22 < t_260; v22++) {
tn_arr * t_262 = v0->f11;
int64_t t_263 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_263 >= (uint64_t)t_262->len, 0)) tn_panic(1, 16508781752, t_263, t_262->len);
int32_t t_264 = ((int32_t *)t_262->p)[t_263];
if ((t_264 == 0)) {
continue;
}
int64_t t_265 = (int64_t)8;
if (__builtin_expect((uint64_t)t_265 >= (uint64_t)l_261, 0)) tn_panic(1, 16508781753, t_265, l_261);
int64_t t_266 = ((int64_t *)d_261)[t_265];
tn_arr * t_267 = v0->f11;
int64_t t_268 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_268 >= (uint64_t)t_267->len, 0)) tn_panic(1, 16508781753, t_268, t_267->len);
int32_t t_269 = ((int32_t *)t_267->p)[t_268];
((int64_t *)d_261)[t_265] = (t_266 + ((int64_t)t_269));
int32_t t_270; if (__builtin_expect(__builtin_mul_overflow(v22, 64, &t_270), 0)) tn_panic(217, 16508781754, 0, 0);
int32_t t_271; if (__builtin_expect(__builtin_mul_overflow((v22 + 1), 64, &t_271), 0)) tn_panic(217, 16508781754, 0, 0);
tn_arr * t_272 = v0->f10;
int32_t t_273 = t_272->len;
int32_t t_274 = t_273 < t_271 ? t_273 : t_271;
int32_t t_275 = t_274;
{
for (v23 = t_270; v23 < t_275; v23++) {
tn_arr * t_276 = v0->f10;
int64_t t_277 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_277 >= (uint64_t)t_276->len, 0)) tn_panic(1, 16508781755, t_277, t_276->len);
float t_278 = ((float *)t_276->p)[t_277];
if ((t_278 <= (0.0f))) {
continue;
}
tn_arr * t_279 = v0->f10;
int64_t t_280 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_280 >= (uint64_t)t_279->len, 0)) tn_panic(1, 16508781756, t_280, t_279->len);
float t_281 = ((float *)t_279->p)[t_280];
((float *)t_279->p)[t_280] = (t_281 - v1);
tn_arr * t_282 = v0->f10;
int64_t t_283 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_283 >= (uint64_t)t_282->len, 0)) tn_panic(1, 16508781757, t_283, t_282->len);
float t_284 = ((float *)t_282->p)[t_283];
if ((t_284 <= (0.0f))) {
f__end_graph_cloud(v0, v23);
f__give_back(v0, v23);
}
}

}

}

}

int64_t t_285 = (int64_t)0;
if (__builtin_expect((uint64_t)t_285 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781763, t_285, v4->len);
((int64_t *)v4->p)[t_285] = v10;
int64_t t_286 = (int64_t)10;
if (__builtin_expect((uint64_t)t_286 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781764, t_286, v2->len);
((int64_t *)v2->p)[t_286] = v10;
int64_t t_287 = (int64_t)10;
if (__builtin_expect((uint64_t)t_287 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781765, t_287, v4->len);
((int64_t *)v4->p)[t_287] = v10;
int64_t t_288 = f__done_graph_cloud(v0, v1);
return t_288;
}
static inline int64_t f__done_graph_cloud(S_graph_cloud_Cloud * v0, float v1) {
tn_arr * v2;
tn_arr * t_1 = v0->f0;
v2 = t_1;
int64_t t_2 = (int64_t)11;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781771, t_2, v2->len);
((int64_t *)v2->p)[t_2] = INT64_C(1);
int64_t t_3 = (int64_t)40;
tn_arr * t_4 = v0->f6;
int64_t t_5 = (int64_t)13;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508781772, t_5, t_4->len);
float t_6 = ((float *)t_4->p)[t_5];
uint8_t t_7 = (t_6 != (0.0f));
if (t_7) {
t_7 = ((uint8_t)tn_lt_f32((0.0f), v1));
}
int64_t t_8 = f_yes_gpu(t_7);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781772, t_3, v2->len);
((int64_t *)v2->p)[t_3] = t_8;
int64_t t_9 = (int64_t)41;
S_gpu_Gpu * t_10 = v0->f2;
int64_t t_11 = f_frame_gpu(t_10);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781773, t_9, v2->len);
((int64_t *)v2->p)[t_9] = t_11;
int64_t t_12 = (int64_t)43;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508781774, t_12, v2->len);
((int64_t *)v2->p)[t_12] = INT64_C(1);
return INT64_C(3);
}
static inline void f__forget_guesses(S_graph_cloud_Cloud * v0) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f23;
tn_del_arr(t_1, 8, 5159, 16508781781);
tn_arr * t_2 = v0->f24;
tn_del_arr(t_2, 8, 5158, 16508781782);
tn_arr * t_3 = tn_del_arr_new(ks, 0, 8, 5159, 16508781783);
v0->f23 = t_3;
tn_arr * t_4 = tn_del_arr_new(ks, 0, 8, 5158, 16508781784);
v0->f24 = t_4;
v0->f25 = 0;
v0->f26 = (0.0);
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)44;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508781787, t_6, t_5->len);
((int64_t *)t_5->p)[t_6] = INT64_C(0);
}
static void f__guess_graph_cloud(S_graph_cloud_Cloud * v0, double v1, int64_t v2) {
int32_t v3;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f23;
tn_del_alive(t_1, 0, 16508781792);
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
((double *)t_1->p)[t_1->len++] = v1;
tn_arr * t_2 = v0->f24;
tn_del_alive(t_2, 0, 16508781793);
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 8, ks);
((int64_t *)t_2->p)[t_2->len++] = v2;
tn_arr * t_3 = v0->f23;
int32_t t_4 = t_3->len;
v3 = (t_4 - 1);
for (;;) {
int32_t t_5 = v0->f25;
uint8_t t_6 = (v3 > t_5);
if (t_6) {
tn_arr * t_7 = v0->f23;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v3, 1, &t_8), 0)) tn_panic(217, 16508781795, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16508781795, t_9, t_7->len);
double t_10 = ((double *)t_7->p)[t_9];
t_6 = ((uint8_t)tn_lt_f64(v1, t_10));
}
if (!t_6) break;
tn_arr * t_11 = v0->f23;
int64_t t_12 = (int64_t)v3;
tn_arr * t_13 = v0->f23;
int64_t t_14 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_13->len, 0)) tn_panic(1, 16508781796, t_14, t_13->len);
double t_15 = ((double *)t_13->p)[t_14];
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508781796, t_12, t_11->len);
((double *)t_11->p)[t_12] = t_15;
tn_arr * t_16 = v0->f24;
int64_t t_17 = (int64_t)v3;
tn_arr * t_18 = v0->f24;
int64_t t_19 = ((int64_t)v3 - (int64_t)1);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16508781797, t_19, t_18->len);
int64_t t_20 = ((int64_t *)t_18->p)[t_19];
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16508781797, t_17, t_16->len);
((int64_t *)t_16->p)[t_17] = t_20;
v3 = (v3 - 1);
}


tn_arr * t_21 = v0->f23;
int64_t t_22 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 16508781800, t_22, t_21->len);
((double *)t_21->p)[t_22] = v1;
tn_arr * t_23 = v0->f24;
int64_t t_24 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16508781801, t_24, t_23->len);
((int64_t *)t_23->p)[t_24] = v2;
tn_arr * t_25 = v0->f0;
int64_t t_26 = (int64_t)44;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16508781802, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
((int64_t *)t_25->p)[t_26] = (t_27 + v2);
}
static void f__pass_time(S_graph_cloud_Cloud * v0, float v1) {
int32_t v2;
int32_t v3;
double t_1 = v0->f26;
v0->f26 = (t_1 + ((double)v1));
for (;;) {
int32_t t_2 = v0->f25;
tn_arr * t_3 = v0->f23;
int32_t t_4 = t_3->len;
uint8_t t_5 = (t_2 < t_4);
if (t_5) {
tn_arr * t_6 = v0->f23;
int32_t t_7 = v0->f25;
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508781807, t_8, t_6->len);
double t_9 = ((double *)t_6->p)[t_8];
double t_10 = v0->f26;
t_5 = (t_9 <= t_10);
}
if (!t_5) break;
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)44;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508781808, t_12, t_11->len);
int64_t t_13 = ((int64_t *)t_11->p)[t_12];
tn_arr * t_14 = v0->f24;
int32_t t_15 = v0->f25;
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508781808, t_16, t_14->len);
int64_t t_17 = ((int64_t *)t_14->p)[t_16];
((int64_t *)t_11->p)[t_12] = (t_13 - t_17);
int32_t t_18 = v0->f25;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 16508781809, 0, 0);
v0->f25 = t_19;
}


int32_t t_20 = v0->f25;
uint8_t t_21 = (t_20 < 64);
if (!t_21) {
int32_t t_22 = v0->f25;
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(t_22, 2, &t_23), 0)) tn_panic(217, 16508781811, 0, 0);
tn_arr * t_24 = v0->f23;
int32_t t_25 = t_24->len;
t_21 = (t_23 < t_25);
}
if (t_21) {
return;
}
tn_arr * t_26 = v0->f23;
int32_t t_27 = t_26->len;
int32_t t_28 = v0->f25;
int32_t t_29; if (__builtin_expect(__builtin_sub_overflow(t_27, t_28, &t_29), 0)) tn_panic(217, 16508781812, 0, 0);
v2 = t_29;
int32_t t_30 = v2;
tn_arr *r_31 = v0->f23; int64_t l_31 = r_31 ? r_31->len : 0; void *d_31 = r_31 ? r_31->p : 0;
tn_arr *r_32 = v0->f24; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_30, l_31) && tn_fits(INT64_C(0), 0, t_30, l_32), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_30; v3++) {
int64_t t_33 = (int64_t)v3;
tn_arr * t_34 = v0->f23;
int32_t t_35 = v0->f25;
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(t_35, v3, &t_36), 0)) tn_panic(217, 16508781814, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16508781814, t_37, t_34->len);
double t_38 = ((double *)t_34->p)[t_37];
((double *)d_31)[t_33] = t_38;
int64_t t_39 = (int64_t)v3;
tn_arr * t_40 = v0->f24;
int32_t t_41 = v0->f25;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_41, v3, &t_42), 0)) tn_panic(217, 16508781815, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_40->len, 0)) tn_panic(1, 16508781815, t_43, t_40->len);
int64_t t_44 = ((int64_t *)t_40->p)[t_43];
((int64_t *)d_32)[t_39] = t_44;
}
} else {
for (v3 = 0; v3 < t_30; v3++) {
tn_arr * t_45 = v0->f23;
int64_t t_46 = (int64_t)v3;
tn_arr * t_47 = v0->f23;
int32_t t_48 = v0->f25;
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(t_48, v3, &t_49), 0)) tn_panic(217, 16508781814, 0, 0);
int64_t t_50 = (int64_t)t_49;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_47->len, 0)) tn_panic(1, 16508781814, t_50, t_47->len);
double t_51 = ((double *)t_47->p)[t_50];
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_45->len, 0)) tn_panic(1, 16508781814, t_46, t_45->len);
((double *)t_45->p)[t_46] = t_51;
tn_arr * t_52 = v0->f24;
int64_t t_53 = (int64_t)v3;
tn_arr * t_54 = v0->f24;
int32_t t_55 = v0->f25;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(t_55, v3, &t_56), 0)) tn_panic(217, 16508781815, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_54->len, 0)) tn_panic(1, 16508781815, t_57, t_54->len);
int64_t t_58 = ((int64_t *)t_54->p)[t_57];
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16508781815, t_53, t_52->len);
((int64_t *)t_52->p)[t_53] = t_58;
}

}

for (;;) {
tn_arr * t_59 = v0->f23;
int32_t t_60 = t_59->len;
if (!(t_60 > v2)) break;
tn_arr * t_61 = v0->f23;
if (__builtin_expect(t_61->len == 0, 0)) tn_panic(4, 16508781818, 0, 0);
double t_62 = ((double *)t_61->p)[--t_61->len];
tn_arr * t_63 = v0->f24;
if (__builtin_expect(t_63->len == 0, 0)) tn_panic(4, 16508781819, 0, 0);
int64_t t_64 = ((int64_t *)t_63->p)[--t_63->len];
}


v0->f25 = 0;
}
static inline uint8_t f__replace(S_graph_cloud_Cloud * v0, int64_t v1, uint8_t v2, uint8_t v3) {
tn_arr * v4;
S_gpu_Gpu * v5;
int64_t v6;
uint8_t v7;
int64_t v8;
uint8_t v9;
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
tn_arr * v13;
tn_arr * v14;
uint8_t v15;
int32_t v16;
tn_str * v17;
int64_t v18;
int64_t v19;
tn_arr * v20;
int32_t v21;
int32_t v22;
int32_t v23;
int64_t v24;
int32_t v25;
tn_arr * t_1 = v0->f0;
v4 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v5 = t_2;
int64_t t_3 = (int64_t)1;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781836, t_3, v4->len);
int64_t t_4 = ((int64_t *)v4->p)[t_3];
v6 = t_4;
uint8_t t_5 = v2;
if (!t_5) {
t_5 = v3;
}
v7 = t_5;
int64_t t_6 = (int64_t)4;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781838, t_6, v4->len);
int64_t t_7 = ((int64_t *)v4->p)[t_6];
uint8_t t_8 = (t_7 == INT64_C(0));
if (!t_8) {
uint8_t t_9 = f_healthy_gpu(v5);
t_8 = (!t_9);
}
uint8_t t_10 = t_8;
if (!t_10) {
uint8_t t_11 = f_can_update_shared(v5);
t_10 = (!t_11);
}
uint8_t t_12 = t_10;
if (!t_12) {
t_12 = (v1 <= INT64_C(0));
}
uint8_t t_13 = t_12;
if (!t_13) {
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781838, t_14, v4->len);
int64_t t_15 = ((int64_t *)v4->p)[t_14];
t_13 = (v1 > t_15);
}
uint8_t t_16 = t_13;
if (!t_16) {
uint8_t t_17;
uint8_t t_18 = v7;
switch (t_18) {
case INT64_C(1):
{
t_17 = (v1 >= v6);
break;
}
default: {
t_17 = (v1 <= v6);
break;
}
}
t_16 = t_17;
}
if (t_16) {
return 0;
}
int64_t t_19 = f__charge(v0, v1);
v8 = t_19;
void * t_20 = v0->f3;
int64_t t_21 = f_ask_gpu(t_20, 1, v8, INT64_C(1));
if ((t_21 == INT64_C(0))) {
tn_arr * t_22 = v0->f1;
int64_t t_23 = (int64_t)47;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_22->len, 0)) tn_panic(1, 16508781842, t_23, t_22->len);
int64_t t_24 = ((int64_t *)t_22->p)[t_23];
((int64_t *)t_22->p)[t_23] = (t_24 + INT64_C(1));
if (v7) {
tn_arr * t_25 = v0->f1;
int64_t t_26 = (int64_t)44;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_25->len, 0)) tn_panic(1, 16508781843, t_26, t_25->len);
int64_t t_27 = ((int64_t *)t_25->p)[t_26];
((int64_t *)t_25->p)[t_26] = (t_27 + INT64_C(1));
} else {
tn_arr * t_28 = v0->f1;
int64_t t_29 = (int64_t)42;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 16508781844, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
((int64_t *)t_28->p)[t_29] = (t_30 + INT64_C(1));
v0->f34 = 1;
}
return 0;
}
int64_t t_31 = (int64_t)6;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781849, t_31, v4->len);
int64_t t_32 = ((int64_t *)v4->p)[t_31];
v9 = (t_32 != INT64_C(0));
tn_arr * t_33 = tn_del_arr_new(0, 12, 4, 5154, 16508781850);
((int32_t *)t_33->p)[0] = 53;
((int32_t *)t_33->p)[1] = 54;
((int32_t *)t_33->p)[2] = 55;
((int32_t *)t_33->p)[3] = 56;
((int32_t *)t_33->p)[4] = 60;
((int32_t *)t_33->p)[5] = 64;
((int32_t *)t_33->p)[6] = 65;
((int32_t *)t_33->p)[7] = 69;
((int32_t *)t_33->p)[8] = 61;
((int32_t *)t_33->p)[9] = 57;
((int32_t *)t_33->p)[10] = 58;
((int32_t *)t_33->p)[11] = 70;
v10 = t_33;
int64_t t_34 = f__corner_bytes(v4);
int64_t t_35;
uint8_t t_36 = v9;
switch (t_36) {
case INT64_C(1):
{
t_35 = INT64_C(1);
break;
}
default: {
t_35 = INT64_C(4);
break;
}
}
tn_arr * t_37 = tn_del_arr_new(0, 12, 8, 5158, 16508781851);
((int64_t *)t_37->p)[0] = INT64_C(64);
((int64_t *)t_37->p)[1] = INT64_C(64);
((int64_t *)t_37->p)[2] = INT64_C(8);
((int64_t *)t_37->p)[3] = INT64_C(8);
((int64_t *)t_37->p)[4] = INT64_C(4);
((int64_t *)t_37->p)[5] = INT64_C(32);
((int64_t *)t_37->p)[6] = INT64_C(32);
((int64_t *)t_37->p)[7] = INT64_C(32);
((int64_t *)t_37->p)[8] = INT64_C(4);
((int64_t *)t_37->p)[9] = INT64_C(4);
((int64_t *)t_37->p)[10] = INT64_C(4);
((int64_t *)t_37->p)[11] = (t_34 * t_35);
v11 = t_37;
tn_arr * t_38 = tn_del_arr_new(0, 12, 1, 5161, 16508781852);
((tn_u8 *)t_38->p)[0] = 1;
((tn_u8 *)t_38->p)[1] = 0;
((tn_u8 *)t_38->p)[2] = 0;
((tn_u8 *)t_38->p)[3] = 1;
((tn_u8 *)t_38->p)[4] = 0;
((tn_u8 *)t_38->p)[5] = 0;
((tn_u8 *)t_38->p)[6] = 1;
((tn_u8 *)t_38->p)[7] = 1;
((tn_u8 *)t_38->p)[8] = 1;
((tn_u8 *)t_38->p)[9] = 1;
((tn_u8 *)t_38->p)[10] = 0;
((tn_u8 *)t_38->p)[11] = 0;
v12 = t_38;
static const struct { int32_t len; char d[23]; } s_39 = { 22, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,115,116,97,116,101,115,0 } };
static const struct { int32_t len; char d[28]; } s_40 = { 27, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,115,112,97,119,110,32,113,117,101,117,101,0 } };
static const struct { int32_t len; char d[29]; } s_41 = { 28, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,115,112,97,119,110,32,111,119,110,101,114,115,0 } };
static const struct { int32_t len; char d[32]; } s_42 = { 31, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,112,104,121,115,105,99,97,108,32,111,119,110,101,114,115,0 } };
static const struct { int32_t len; char d[29]; } s_43 = { 28, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,107,105,108,108,32,105,110,100,105,99,101,115,0 } };
static const struct { int32_t len; char d[28]; } s_44 = { 27, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,115,101,101,100,32,112,97,114,97,109,115,0 } };
static const struct { int32_t len; char d[29]; } s_45 = { 28, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,115,116,97,116,101,32,112,97,114,97,109,115,0 } };
static const struct { int32_t len; char d[27]; } s_46 = { 26, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,97,116,116,114,105,98,117,116,101,115,0 } };
static const struct { int32_t len; char d[27]; } s_47 = { 26, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,102,114,101,101,32,115,116,97,99,107,0 } };
static const struct { int32_t len; char d[30]; } s_48 = { 29, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,99,117,114,114,101,110,116,32,97,108,105,118,101,0 } };
static const struct { int32_t len; char d[27]; } s_49 = { 26, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,110,101,120,116,32,97,108,105,118,101,0 } };
static const struct { int32_t len; char d[25]; } s_50 = { 24, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,103,101,111,109,101,116,114,121,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_51 = tn_arr_new(12, 8, 16508781853);
#else
tn_arr * t_51 = tn_arr_new(12, 4, 16508781853);
#endif
((tn_str * *)t_51->p)[0] = ((tn_str *)&s_39);
((tn_str * *)t_51->p)[1] = ((tn_str *)&s_40);
((tn_str * *)t_51->p)[2] = ((tn_str *)&s_41);
((tn_str * *)t_51->p)[3] = ((tn_str *)&s_42);
((tn_str * *)t_51->p)[4] = ((tn_str *)&s_43);
((tn_str * *)t_51->p)[5] = ((tn_str *)&s_44);
((tn_str * *)t_51->p)[6] = ((tn_str *)&s_45);
((tn_str * *)t_51->p)[7] = ((tn_str *)&s_46);
((tn_str * *)t_51->p)[8] = ((tn_str *)&s_47);
((tn_str * *)t_51->p)[9] = ((tn_str *)&s_48);
((tn_str * *)t_51->p)[10] = ((tn_str *)&s_49);
((tn_str * *)t_51->p)[11] = ((tn_str *)&s_50);
v13 = t_51;
tn_arr * t_52 = tn_del_arr_fill((12 + 2), &(int64_t){ INT64_C(0) }, 8, 5158, 16508781856);
v14 = t_52;
v15 = 1;
int64_t l_53 = v14->len; void *d_53 = (void *)v14->p;
int64_t l_54 = v13->len; void *d_54 = (void *)v13->p;
int64_t l_55 = v11->len; void *d_55 = (void *)v11->p;
char *m_56 = tn_mark();
int64_t dr_57 = tn_del_in();
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 12, l_53) && tn_fits(INT64_C(0), 0, 12, l_54) && tn_fits(INT64_C(0), 0, 12, l_55), 1), 1, 1.0)) {
for (v16 = 0; v16 < 12; v16++) { tn_release(m_56); tn_del_round(dr_57);
int64_t t_58 = (int64_t)v16;
int64_t t_59;
uint8_t t_60 = v2;
if (t_60) {
t_60 = (v16 == 8);
}
uint8_t t_61 = t_60;
switch (t_61) {
case INT64_C(1):
{
tn_arr * t_62 = f__all_free(v1);
tn_str * t_63 = ((tn_str * *)d_54)[(int64_t)v16];
int64_t t_64 = f__words_graph_cloud(v0, t_62, t_63);
t_59 = t_64;
break;
}
default: {
int64_t t_65 = ((int64_t *)d_55)[(int64_t)v16];
tn_str * t_66 = ((tn_str * *)d_54)[(int64_t)v16];
int64_t t_67 = f__storage_graph_cloud(v0, (v1 * t_65), t_66);
t_59 = t_67;
break;
}
}
((int64_t *)d_53)[t_58] = t_59;
int64_t t_68 = ((int64_t *)d_53)[(int64_t)v16];
if ((t_68 == INT64_C(0))) {
uint8_t t_69 = f__discard_graph_cloud(v0, v14, v8, INT64_C(0), v7);
uint8_t t_70 = t_69;
tn_del_out(dr_57);
return t_70;
}
}
} else {
for (v16 = 0; v16 < 12; v16++) { tn_release(m_56); tn_del_round(dr_57);
int64_t t_71 = (int64_t)v16;
int64_t t_72;
uint8_t t_73 = v2;
if (t_73) {
t_73 = (v16 == 8);
}
uint8_t t_74 = t_73;
switch (t_74) {
case INT64_C(1):
{
tn_arr * t_75 = f__all_free(v1);
int64_t t_76 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_54, 0)) tn_panic(1, 16508781859, t_76, l_54);
tn_str * t_77 = ((tn_str * *)d_54)[t_76];
int64_t t_78 = f__words_graph_cloud(v0, t_75, t_77);
t_72 = t_78;
break;
}
default: {
int64_t t_79 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)l_55, 0)) tn_panic(1, 16508781859, t_79, l_55);
int64_t t_80 = ((int64_t *)d_55)[t_79];
int64_t t_81 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_54, 0)) tn_panic(1, 16508781859, t_81, l_54);
tn_str * t_82 = ((tn_str * *)d_54)[t_81];
int64_t t_83 = f__storage_graph_cloud(v0, (v1 * t_80), t_82);
t_72 = t_83;
break;
}
}
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_53, 0)) tn_panic(1, 16508781859, t_71, l_53);
((int64_t *)d_53)[t_71] = t_72;
int64_t t_84 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_53, 0)) tn_panic(1, 16508781860, t_84, l_53);
int64_t t_85 = ((int64_t *)d_53)[t_84];
if ((t_85 == INT64_C(0))) {
uint8_t t_86 = f__discard_graph_cloud(v0, v14, v8, INT64_C(0), v7);
uint8_t t_87 = t_86;
tn_del_out(dr_57);
return t_87;
}
}
tn_release(m_56); tn_del_round(dr_57);
}
 tn_del_out(dr_57);
static const struct { int32_t len; char d[41]; } s_88 = { 40, { 83,112,101,99,116,114,97,70,88,32,114,101,112,108,97,99,101,109,101,110,116,32,97,108,108,111,99,97,116,111,114,32,99,111,117,110,116,101,114,115,0 } };
v17 = ((tn_str *)&s_88);
int64_t t_89 = (int64_t)12;
int64_t t_90;
uint8_t t_91 = v2;
switch (t_91) {
case INT64_C(1):
{
if (__builtin_expect((uint32_t)v1 != v1, 0)) tn_panic(17, 16508781863, v1, 5);
tn_arr * t_92 = tn_arr_new(8, 4, 16508781863);
((uint32_t *)t_92->p)[0] = INT64_C(0);
((uint32_t *)t_92->p)[1] = v1;
((uint32_t *)t_92->p)[2] = INT64_C(0);
((uint32_t *)t_92->p)[3] = INT64_C(0);
((uint32_t *)t_92->p)[4] = INT64_C(0);
((uint32_t *)t_92->p)[5] = INT64_C(0);
((uint32_t *)t_92->p)[6] = INT64_C(0);
((uint32_t *)t_92->p)[7] = INT64_C(0);
int64_t t_93 = f__words_graph_cloud(v0, t_92, v17);
t_90 = t_93;
break;
}
default: {
int64_t t_94 = f__storage_graph_cloud(v0, INT64_C(32), v17);
t_90 = t_94;
break;
}
}
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781863, t_89, v14->len);
((int64_t *)v14->p)[t_89] = t_90;
int64_t t_95 = (int64_t)12;
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781864, t_95, v14->len);
int64_t t_96 = ((int64_t *)v14->p)[t_95];
if ((t_96 == INT64_C(0))) {
uint8_t t_97 = f__discard_graph_cloud(v0, v14, v8, INT64_C(0), v7);
return t_97;
}
if ((!v9)) {
int64_t t_98 = ((int64_t)12 + (int64_t)1);
static const struct { int32_t len; char d[34]; } s_99 = { 33, { 83,112,101,99,116,114,97,70,88,32,103,114,111,119,110,32,98,105,108,108,98,111,97,114,100,32,105,110,100,105,99,101,115,0 } };
int64_t t_100 = f__indices(v0, v1, ((tn_str *)&s_99));
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781866, t_98, v14->len);
((int64_t *)v14->p)[t_98] = t_100;
int64_t t_101 = ((int64_t)12 + (int64_t)1);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781867, t_101, v14->len);
int64_t t_102 = ((int64_t *)v14->p)[t_101];
if ((t_102 == INT64_C(0))) {
uint8_t t_103 = f__discard_graph_cloud(v0, v14, v8, INT64_C(0), v7);
return t_103;
}
}
v18 = INT64_C(0);
v19 = INT64_C(0);
if ((!v2)) {
int64_t t_104 = f_fence_gpu(v5);
int64_t t_105 = f__later_graph_cloud(INT64_C(0), t_104);
v19 = t_105;
f__mark_graph_cloud(v0);
}
if (v3) {
tn_arr * t_106 = tn_del_arr_new(0, 4, 4, 5154, 16508781877);
((int32_t *)t_106->p)[0] = 0;
((int32_t *)t_106->p)[1] = 6;
((int32_t *)t_106->p)[2] = 7;
((int32_t *)t_106->p)[3] = 3;
v20 = t_106;
tn_arr * t_107 = v20;
int32_t t_108 = t_107->len;
int64_t l_109 = v10->len; void *d_109 = (void *)v10->p;
int64_t l_110 = v4->len; void *d_110 = (void *)v4->p;
int64_t l_111 = v14->len; void *d_111 = (void *)v14->p;
int64_t l_112 = v11->len; void *d_112 = (void *)v11->p;
char *m_113 = tn_mark();
int64_t dr_114 = tn_del_in();
for (int64_t it_107 = 0; it_107 < t_108; it_107++) { tn_release(m_113); tn_del_round(dr_114);
v21 = ((int32_t *)t_107->p)[it_107];
uint8_t t_115 = v15;
if (t_115) {
int64_t t_116 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_109, 0)) tn_panic(1, 16508781879, t_116, l_109);
int32_t t_117 = ((int32_t *)d_109)[t_116];
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)l_110, 0)) tn_panic(1, 16508781879, t_118, l_110);
int64_t t_119 = ((int64_t *)d_110)[t_118];
int64_t t_120 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_111, 0)) tn_panic(1, 16508781879, t_120, l_111);
int64_t t_121 = ((int64_t *)d_111)[t_120];
int64_t t_122 = (int64_t)57;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)l_110, 0)) tn_panic(1, 16508781879, t_122, l_110);
int64_t t_123 = ((int64_t *)d_110)[t_122];
int64_t t_124 = (int64_t)62;
if (__builtin_expect((uint64_t)t_124 >= (uint64_t)l_110, 0)) tn_panic(1, 16508781879, t_124, l_110);
int64_t t_125 = ((int64_t *)d_110)[t_124];
tn_arr * t_126 = tn_del_arr_new(0, 4, 8, 5158, 16508781879);
((int64_t *)t_126->p)[0] = t_119;
((int64_t *)t_126->p)[1] = t_121;
((int64_t *)t_126->p)[2] = t_123;
((int64_t *)t_126->p)[3] = t_125;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508781879, v6, 5);
if (__builtin_expect((uint32_t)v1 != v1, 0)) tn_panic(17, 16508781879, v1, 5);
int64_t t_127 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)l_112, 0)) tn_panic(1, 16508781879, t_127, l_112);
int64_t t_128 = ((int64_t *)d_112)[t_127];
int64_t t_129 = INT64_C(4);
int64_t t_130 = (t_128 / t_129);
if (__builtin_expect((uint32_t)t_130 != t_130, 0)) tn_panic(17, 16508781879, t_130, 5);
tn_arr * t_131 = tn_arr_new(4, 4, 16508781879);
((uint32_t *)t_131->p)[0] = v6;
((uint32_t *)t_131->p)[1] = v1;
((uint32_t *)t_131->p)[2] = t_130;
((uint32_t *)t_131->p)[3] = INT64_C(0);
uint8_t t_132 = f__run_graph_cloud(v0, 10, t_126, t_131, v1);
t_115 = t_132;
}
v15 = t_115;
}
tn_release(m_113); tn_del_round(dr_114);
 tn_del_out(dr_114);
uint8_t t_133 = v15;
if (t_133) {
int64_t t_134 = (int64_t)62;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781881, t_134, v4->len);
int64_t t_135 = ((int64_t *)v4->p)[t_134];
int64_t t_136 = (int64_t)9;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781881, t_136, v14->len);
int64_t t_137 = ((int64_t *)v14->p)[t_136];
int64_t t_138 = (int64_t)8;
if (__builtin_expect((uint64_t)t_138 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781881, t_138, v14->len);
int64_t t_139 = ((int64_t *)v14->p)[t_138];
int64_t t_140 = (int64_t)12;
if (__builtin_expect((uint64_t)t_140 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781881, t_140, v14->len);
int64_t t_141 = ((int64_t *)v14->p)[t_140];
tn_arr * t_142 = tn_del_arr_new(0, 4, 8, 5158, 16508781881);
((int64_t *)t_142->p)[0] = t_135;
((int64_t *)t_142->p)[1] = t_137;
((int64_t *)t_142->p)[2] = t_139;
((int64_t *)t_142->p)[3] = t_141;
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508781881, v6, 5);
if (__builtin_expect((uint32_t)v1 != v1, 0)) tn_panic(17, 16508781881, v1, 5);
tn_arr * t_143 = tn_arr_new(4, 4, 16508781881);
((uint32_t *)t_143->p)[0] = v6;
((uint32_t *)t_143->p)[1] = v1;
((uint32_t *)t_143->p)[2] = INT64_C(0);
((uint32_t *)t_143->p)[3] = INT64_C(0);
uint8_t t_144 = f__run_graph_cloud(v0, 11, t_142, t_143, v1);
t_133 = t_144;
}
v15 = t_133;
} else {
if ((!v2)) {
v18 = INT64_C(32);
int64_t l_145 = v12->len; void *d_145 = (void *)v12->p;
int64_t l_146 = v10->len; void *d_146 = (void *)v10->p;
int64_t l_147 = v4->len; void *d_147 = (void *)v4->p;
int64_t l_148 = v14->len; void *d_148 = (void *)v14->p;
int64_t l_149 = v11->len; void *d_149 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 12, l_145) && tn_fits(INT64_C(0), 0, 12, l_146) && tn_fits(INT64_C(0), 0, 12, l_148) && tn_fits(INT64_C(0), 0, 12, l_149), 1), 1, 1.0)) {
for (v22 = 0; v22 < 12; v22++) {
uint8_t t_150 = ((tn_u8 *)d_145)[(int64_t)v22];
if ((!t_150)) {
continue;
}
int32_t t_151 = ((int32_t *)d_146)[(int64_t)v22];
int64_t t_152 = (int64_t)t_151;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_147, 0)) tn_panic(1, 16508781886, t_152, l_147);
int64_t t_153 = ((int64_t *)d_147)[t_152];
if (__builtin_expect((int32_t)t_153 != t_153, 0)) tn_panic(17, 16508781886, t_153, 4);
int64_t t_154 = ((int64_t *)d_148)[(int64_t)v22];
if (__builtin_expect((int32_t)t_154 != t_154, 0)) tn_panic(17, 16508781886, t_154, 4);
int64_t t_155 = ((int64_t *)d_149)[(int64_t)v22];
uint8_t t_156 = f_copy_storage(v5, ((int32_t)t_153), ((int32_t)t_154), (v6 * t_155), INT64_C(0), INT64_C(0));
if ((!t_156)) {
uint8_t t_157 = f__discard_graph_cloud(v0, v14, v8, v19, v7);
return t_157;
}
int64_t t_158 = ((int64_t *)d_149)[(int64_t)v22];
v18 = (v18 + (v6 * t_158));
}
} else {
for (v22 = 0; v22 < 12; v22++) {
int64_t t_159 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)l_145, 0)) tn_panic(1, 16508781885, t_159, l_145);
uint8_t t_160 = ((tn_u8 *)d_145)[t_159];
if ((!t_160)) {
continue;
}
int64_t t_161 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_146, 0)) tn_panic(1, 16508781886, t_161, l_146);
int32_t t_162 = ((int32_t *)d_146)[t_161];
int64_t t_163 = (int64_t)t_162;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)l_147, 0)) tn_panic(1, 16508781886, t_163, l_147);
int64_t t_164 = ((int64_t *)d_147)[t_163];
if (__builtin_expect((int32_t)t_164 != t_164, 0)) tn_panic(17, 16508781886, t_164, 4);
int64_t t_165 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)l_148, 0)) tn_panic(1, 16508781886, t_165, l_148);
int64_t t_166 = ((int64_t *)d_148)[t_165];
if (__builtin_expect((int32_t)t_166 != t_166, 0)) tn_panic(17, 16508781886, t_166, 4);
int64_t t_167 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_167 >= (uint64_t)l_149, 0)) tn_panic(1, 16508781886, t_167, l_149);
int64_t t_168 = ((int64_t *)d_149)[t_167];
uint8_t t_169 = f_copy_storage(v5, ((int32_t)t_164), ((int32_t)t_166), (v6 * t_168), INT64_C(0), INT64_C(0));
if ((!t_169)) {
uint8_t t_170 = f__discard_graph_cloud(v0, v14, v8, v19, v7);
return t_170;
}
int64_t t_171 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)l_149, 0)) tn_panic(1, 16508781887, t_171, l_149);
int64_t t_172 = ((int64_t *)d_149)[t_171];
v18 = (v18 + (v6 * t_172));
}

}

int64_t t_173 = (int64_t)62;
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781889, t_173, v4->len);
int64_t t_174 = ((int64_t *)v4->p)[t_173];
if (__builtin_expect((int32_t)t_174 != t_174, 0)) tn_panic(17, 16508781889, t_174, 4);
int64_t t_175 = (int64_t)12;
if (__builtin_expect((uint64_t)t_175 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781889, t_175, v14->len);
int64_t t_176 = ((int64_t *)v14->p)[t_175];
if (__builtin_expect((int32_t)t_176 != t_176, 0)) tn_panic(17, 16508781889, t_176, 4);
uint8_t t_177 = f_copy_storage(v5, ((int32_t)t_174), ((int32_t)t_176), INT64_C(32), INT64_C(0), INT64_C(0));
if ((!t_177)) {
uint8_t t_178 = f__discard_graph_cloud(v0, v14, v8, v19, v7);
return t_178;
}
tn_arr *r_179 = v0->f31; int64_t l_179 = r_179 ? r_179->len : 0; void *d_179 = r_179 ? r_179->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 92, l_179), 1), 1, 1.0)) {
for (v23 = 0; v23 < 92; v23++) {
int64_t t_180 = (int64_t)v23;
((uint32_t *)d_179)[t_180] = INT64_C(0);
}
} else {
for (v23 = 0; v23 < 92; v23++) {
tn_arr * t_181 = v0->f31;
int64_t t_182 = (int64_t)v23;
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)t_181->len, 0)) tn_panic(1, 16508781891, t_182, t_181->len);
((uint32_t *)t_181->p)[t_182] = INT64_C(0);
}

}

tn_arr * t_183 = v0->f31;
int64_t t_184 = ((int64_t)12 + (int64_t)1);
if (__builtin_expect((uint32_t)v1 != v1, 0)) tn_panic(17, 16508781892, v1, 5);
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)t_183->len, 0)) tn_panic(1, 16508781892, t_184, t_183->len);
((uint32_t *)t_183->p)[t_184] = v1;
tn_arr * t_185 = v0->f31;
int64_t t_186 = ((int64_t)12 + (int64_t)2);
if (__builtin_expect((uint32_t)v6 != v6, 0)) tn_panic(17, 16508781893, v6, 5);
if (__builtin_expect((uint64_t)t_186 >= (uint64_t)t_185->len, 0)) tn_panic(1, 16508781893, t_186, t_185->len);
((uint32_t *)t_185->p)[t_186] = v6;
int64_t t_187 = (int64_t)12;
if (__builtin_expect((uint64_t)t_187 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781894, t_187, v14->len);
int64_t t_188 = ((int64_t *)v14->p)[t_187];
int64_t t_189 = (int64_t)8;
if (__builtin_expect((uint64_t)t_189 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781894, t_189, v14->len);
int64_t t_190 = ((int64_t *)v14->p)[t_189];
tn_arr * t_191 = tn_del_arr_new(0, 2, 8, 5158, 16508781894);
((int64_t *)t_191->p)[0] = t_188;
((int64_t *)t_191->p)[1] = t_190;
uint8_t t_192 = f__step_graph_cloud(v0, 7, 0, t_191, (v1 - v6));
uint8_t t_193 = t_192;
if (t_193) {
int64_t t_194 = (int64_t)12;
if (__builtin_expect((uint64_t)t_194 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781894, t_194, v14->len);
int64_t t_195 = ((int64_t *)v14->p)[t_194];
int64_t t_196 = (int64_t)8;
if (__builtin_expect((uint64_t)t_196 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781894, t_196, v14->len);
int64_t t_197 = ((int64_t *)v14->p)[t_196];
tn_arr * t_198 = tn_del_arr_new(0, 2, 8, 5158, 16508781894);
((int64_t *)t_198->p)[0] = t_195;
((int64_t *)t_198->p)[1] = t_197;
uint8_t t_199 = f__step_graph_cloud(v0, 7, 1, t_198, INT64_C(1));
t_193 = t_199;
}
v15 = t_193;
}
}
if ((!v15)) {
uint8_t t_200 = f__discard_graph_cloud(v0, v14, v8, v19, v7);
return t_200;
}
int64_t t_201;
uint8_t t_202 = v9;
switch (t_202) {
case INT64_C(1):
{
t_201 = INT64_C(0);
break;
}
default: {
int64_t t_203;
uint8_t t_204 = f__is_wide(v4);
uint8_t t_205 = t_204;
switch (t_205) {
case INT64_C(1):
{
t_203 = INT64_C(24);
break;
}
default: {
t_203 = INT64_C(12);
break;
}
}
t_201 = t_203;
break;
}
}
v24 = t_201;
int64_t l_206 = v10->len; void *d_206 = (void *)v10->p;
int64_t l_207 = v4->len; void *d_207 = (void *)v4->p;
int64_t l_208 = v14->len; void *d_208 = (void *)v14->p;
int64_t l_209 = v11->len; void *d_209 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 12, l_206) && tn_fits(INT64_C(0), 0, 12, l_208) && tn_fits(INT64_C(0), 0, 12, l_209), 1), 1, 1.0)) {
for (v25 = 0; v25 < 12; v25++) {
int32_t t_210 = ((int32_t *)d_206)[(int64_t)v25];
int64_t t_211 = (int64_t)t_210;
if (__builtin_expect((uint64_t)t_211 >= (uint64_t)l_207, 0)) tn_panic(1, 16508781899, t_211, l_207);
int64_t t_212 = ((int64_t *)d_207)[t_211];
if (__builtin_expect((int32_t)t_212 != t_212, 0)) tn_panic(17, 16508781899, t_212, 4);
f_destroy_buffer(v5, ((int32_t)t_212));
int32_t t_213 = ((int32_t *)d_206)[(int64_t)v25];
int64_t t_214 = (int64_t)t_213;
int64_t t_215 = ((int64_t *)d_208)[(int64_t)v25];
if (__builtin_expect((uint64_t)t_214 >= (uint64_t)l_207, 0)) tn_panic(1, 16508781900, t_214, l_207);
((int64_t *)d_207)[t_214] = t_215;
int64_t t_216 = ((int64_t *)d_209)[(int64_t)v25];
v24 = (v24 + t_216);
}
} else {
for (v25 = 0; v25 < 12; v25++) {
int64_t t_217 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_217 >= (uint64_t)l_206, 0)) tn_panic(1, 16508781899, t_217, l_206);
int32_t t_218 = ((int32_t *)d_206)[t_217];
int64_t t_219 = (int64_t)t_218;
if (__builtin_expect((uint64_t)t_219 >= (uint64_t)l_207, 0)) tn_panic(1, 16508781899, t_219, l_207);
int64_t t_220 = ((int64_t *)d_207)[t_219];
if (__builtin_expect((int32_t)t_220 != t_220, 0)) tn_panic(17, 16508781899, t_220, 4);
f_destroy_buffer(v5, ((int32_t)t_220));
int64_t t_221 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)l_206, 0)) tn_panic(1, 16508781900, t_221, l_206);
int32_t t_222 = ((int32_t *)d_206)[t_221];
int64_t t_223 = (int64_t)t_222;
int64_t t_224 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_224 >= (uint64_t)l_208, 0)) tn_panic(1, 16508781900, t_224, l_208);
int64_t t_225 = ((int64_t *)d_208)[t_224];
if (__builtin_expect((uint64_t)t_223 >= (uint64_t)l_207, 0)) tn_panic(1, 16508781900, t_223, l_207);
((int64_t *)d_207)[t_223] = t_225;
int64_t t_226 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_226 >= (uint64_t)l_209, 0)) tn_panic(1, 16508781901, t_226, l_209);
int64_t t_227 = ((int64_t *)d_209)[t_226];
v24 = (v24 + t_227);
}

}

int64_t t_228 = (int64_t)62;
if (__builtin_expect((uint64_t)t_228 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781903, t_228, v4->len);
int64_t t_229 = ((int64_t *)v4->p)[t_228];
if (__builtin_expect((int32_t)t_229 != t_229, 0)) tn_panic(17, 16508781903, t_229, 4);
f_destroy_buffer(v5, ((int32_t)t_229));
int64_t t_230 = (int64_t)62;
int64_t t_231 = (int64_t)12;
if (__builtin_expect((uint64_t)t_231 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781904, t_231, v14->len);
int64_t t_232 = ((int64_t *)v14->p)[t_231];
if (__builtin_expect((uint64_t)t_230 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781904, t_230, v4->len);
((int64_t *)v4->p)[t_230] = t_232;
if ((!v9)) {
int64_t t_233 = (int64_t)71;
if (__builtin_expect((uint64_t)t_233 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781906, t_233, v4->len);
int64_t t_234 = ((int64_t *)v4->p)[t_233];
if (__builtin_expect((int32_t)t_234 != t_234, 0)) tn_panic(17, 16508781906, t_234, 4);
f_destroy_buffer(v5, ((int32_t)t_234));
int64_t t_235 = (int64_t)71;
int64_t t_236 = ((int64_t)12 + (int64_t)1);
if (__builtin_expect((uint64_t)t_236 >= (uint64_t)v14->len, 0)) tn_panic(1, 16508781907, t_236, v14->len);
int64_t t_237 = ((int64_t *)v14->p)[t_236];
if (__builtin_expect((uint64_t)t_235 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781907, t_235, v4->len);
((int64_t *)v4->p)[t_235] = t_237;
}
tn_arr * t_238 = v0->f1;
int64_t t_239 = (int64_t)36;
if (__builtin_expect((uint64_t)t_239 >= (uint64_t)t_238->len, 0)) tn_panic(1, 16508781909, t_239, t_238->len);
int64_t t_240 = ((int64_t *)t_238->p)[t_239];
((int64_t *)t_238->p)[t_239] = (t_240 + ((v1 - v6) * v24));
if (v7) {
if (v3) {
tn_arr * t_241 = v0->f1;
int64_t t_242 = (int64_t)46;
if (__builtin_expect((uint64_t)t_242 >= (uint64_t)t_241->len, 0)) tn_panic(1, 16508781911, t_242, t_241->len);
int64_t t_243 = ((int64_t *)t_241->p)[t_242];
((int64_t *)t_241->p)[t_242] = (t_243 + INT64_C(1));
}
tn_arr * t_244 = v0->f1;
int64_t t_245 = (int64_t)49;
if (__builtin_expect((uint64_t)t_245 >= (uint64_t)t_244->len, 0)) tn_panic(1, 16508781912, t_245, t_244->len);
int64_t t_246 = ((int64_t *)t_244->p)[t_245];
((int64_t *)t_244->p)[t_245] = (t_246 + ((v6 - v1) * v24));
tn_arr * t_247 = v0->f1;
int64_t t_248 = (int64_t)43;
if (__builtin_expect((uint64_t)t_248 >= (uint64_t)t_247->len, 0)) tn_panic(1, 16508781913, t_248, t_247->len);
int64_t t_249 = ((int64_t *)t_247->p)[t_248];
((int64_t *)t_247->p)[t_248] = (t_249 + INT64_C(1));
} else {
tn_arr * t_250 = v0->f1;
int64_t t_251 = (int64_t)50;
if (__builtin_expect((uint64_t)t_251 >= (uint64_t)t_250->len, 0)) tn_panic(1, 16508781915, t_251, t_250->len);
int64_t t_252 = ((int64_t *)t_250->p)[t_251];
((int64_t *)t_250->p)[t_251] = (t_252 + v18);
tn_arr * t_253 = v0->f1;
int64_t t_254 = (int64_t)41;
if (__builtin_expect((uint64_t)t_254 >= (uint64_t)t_253->len, 0)) tn_panic(1, 16508781916, t_254, t_253->len);
int64_t t_255 = ((int64_t *)t_253->p)[t_254];
((int64_t *)t_253->p)[t_254] = (t_255 + INT64_C(1));
}
int64_t t_256 = (int64_t)24;
if (__builtin_expect((uint64_t)t_256 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781918, t_256, v4->len);
int64_t t_257 = ((int64_t *)v4->p)[t_256];
int64_t t_258 = (int64_t)25;
if (__builtin_expect((uint64_t)t_258 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781918, t_258, v4->len);
int64_t t_259 = ((int64_t *)v4->p)[t_258];
f__retire_graph_cloud(v0, t_257, t_259);
int64_t t_260 = (int64_t)24;
if (__builtin_expect((uint64_t)t_260 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781919, t_260, v4->len);
((int64_t *)v4->p)[t_260] = v8;
int64_t t_261 = (int64_t)25;
if (__builtin_expect((uint64_t)t_261 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781920, t_261, v4->len);
((int64_t *)v4->p)[t_261] = v19;
int64_t t_262 = (int64_t)1;
if (__builtin_expect((uint64_t)t_262 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781921, t_262, v4->len);
((int64_t *)v4->p)[t_262] = v1;
int64_t t_263 = (int64_t)17;
if (__builtin_expect((uint64_t)t_263 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781922, t_263, v4->len);
int64_t t_264 = ((int64_t *)v4->p)[t_263];
((int64_t *)v4->p)[t_263] = (t_264 + INT64_C(1));
int64_t t_265 = (int64_t)11;
if (__builtin_expect((uint64_t)t_265 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508781923, t_265, v4->len);
((int64_t *)v4->p)[t_265] = INT64_C(0);
return 1;
}
static inline uint8_t f__discard_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, int64_t v2, int64_t v3, uint8_t v4) {
int64_t v5;
tn_arr * t_1 = v1;
int32_t t_2 = t_1->len;
for (int64_t it_1 = 0; it_1 < t_2; it_1++) {
v5 = ((int64_t *)t_1->p)[it_1];
if ((v5 != INT64_C(0))) {
S_gpu_Gpu * t_3 = v0->f2;
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 16508781929, v5, 4);
f_destroy_buffer(t_3, ((int32_t)v5));
}
}


f__retire_graph_cloud(v0, v2, v3);
tn_arr * t_4 = v0->f1;
int32_t t_5;
uint8_t t_6 = v4;
switch (t_6) {
case INT64_C(1):
{
t_5 = 44;
break;
}
default: {
t_5 = 42;
break;
}
}
int64_t t_7 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508781932, t_7, t_4->len);
int64_t t_8 = ((int64_t *)t_4->p)[t_7];
((int64_t *)t_4->p)[t_7] = (t_8 + INT64_C(1));
return 0;
}
static inline uint8_t f__shrink_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * v1;
int64_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f0;
v1 = t_2;
int64_t t_3 = (int64_t)4;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781938, t_3, v1->len);
int64_t t_4 = ((int64_t *)v1->p)[t_3];
uint8_t t_5 = (t_4 == INT64_C(0));
if (!t_5) {
int64_t t_6 = (int64_t)16;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781938, t_6, v1->len);
int64_t t_7 = ((int64_t *)v1->p)[t_6];
t_5 = (t_7 == INT64_C(0));
}
uint8_t t_8 = t_5;
if (!t_8) {
int64_t t_9 = (int64_t)12;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781938, t_9, v1->len);
int64_t t_10 = ((int64_t *)v1->p)[t_9];
t_8 = (t_10 != INT64_C(0));
}
uint8_t t_11 = t_8;
if (!t_11) {
int64_t t_12 = (int64_t)13;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781938, t_12, v1->len);
int64_t t_13 = ((int64_t *)v1->p)[t_12];
t_11 = (t_13 != INT64_C(0));
}
uint8_t t_14 = t_11;
if (!t_14) {
int64_t t_15 = (int64_t)18;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781938, t_15, v1->len);
int64_t t_16 = ((int64_t *)v1->p)[t_15];
t_14 = (t_16 != INT64_C(0));
}
uint8_t t_17 = t_14;
if (!t_17) {
int64_t t_18 = (int64_t)20;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781938, t_18, v1->len);
int64_t t_19 = ((int64_t *)v1->p)[t_18];
t_17 = (t_19 != INT64_C(0));
}
if (t_17) {
uint8_t t_20 = 0;
tn_release(mark); tn_del_out(dr_1); return t_20;
}
int64_t t_21 = (int64_t)2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781939, t_21, v1->len);
int64_t t_22 = ((int64_t *)v1->p)[t_21];
int64_t t_23 = f_first_room(t_22);
v2 = t_23;
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781940, t_24, v1->len);
int64_t t_25 = ((int64_t *)v1->p)[t_24];
uint8_t t_26 = (t_25 <= v2);
if (!t_26) {
uint8_t t_27 = f__replace(v0, v2, 1, 0);
t_26 = t_27;
}
uint8_t t_28 = t_26;
tn_release(mark); tn_del_out(dr_1); return t_28;
}
static void f__rest_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * v1;
int64_t v2;
double v3;
int64_t v4;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v1 = t_1;
int64_t t_2 = (int64_t)4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781946, t_2, v1->len);
int64_t t_3 = ((int64_t *)v1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return;
}
int64_t t_4 = (int64_t)18;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781947, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
uint8_t t_6 = (t_5 != INT64_C(0));
if (!t_6) {
int64_t t_7 = (int64_t)20;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781947, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
t_6 = (t_8 != INT64_C(0));
}
if (t_6) {
int64_t t_9 = (int64_t)31;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781948, t_9, v1->len);
((int64_t *)v1->p)[t_9] = INT64_C(0);
int64_t t_10 = (int64_t)18;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781949, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
if ((t_11 != INT64_C(0))) {
int64_t t_12 = (int64_t)16;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781950, t_12, v1->len);
((int64_t *)v1->p)[t_12] = INT64_C(0);
int64_t t_13 = (int64_t)32;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781951, t_13, v1->len);
((int64_t *)v1->p)[t_13] = INT64_C(0);
}
return;
}
int64_t t_14 = (int64_t)2;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781955, t_14, v1->len);
int64_t t_15 = ((int64_t *)v1->p)[t_14];
int64_t t_16 = f_first_room(t_15);
v2 = t_16;
int64_t t_17 = (int64_t)16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781956, t_17, v1->len);
int64_t t_18 = ((int64_t *)v1->p)[t_17];
if ((t_18 != INT64_C(0))) {
int64_t t_19 = (int64_t)15;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781957, t_19, v1->len);
((int64_t *)v1->p)[t_19] = INT64_C(0);
double t_20 = v0->f26;
v3 = t_20;
tn_ks = ks; tn_ksd = 0;
f__forget_guesses(v0);
v0->f26 = v3;
int64_t t_21 = (int64_t)1;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781961, t_21, v1->len);
int64_t t_22 = ((int64_t *)v1->p)[t_21];
if ((t_22 > v2)) {
int64_t t_23 = (int64_t)31;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781962, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
((int64_t *)v1->p)[t_23] = (t_24 + INT64_C(1));
int64_t t_25 = (int64_t)31;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781963, t_25, v1->len);
int64_t t_26 = ((int64_t *)v1->p)[t_25];
if ((t_26 >= INT64_C(120))) {
int64_t t_27 = (int64_t)31;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781964, t_27, v1->len);
((int64_t *)v1->p)[t_27] = INT64_C(0);
uint8_t t_28 = f__shrink_graph_cloud(v0);
}
}
return;
}
int64_t t_29 = (int64_t)32;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781970, t_29, v1->len);
int64_t t_30 = ((int64_t *)v1->p)[t_29];
if ((t_30 != INT64_C(0))) {
int64_t t_31 = (int64_t)32;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781971, t_31, v1->len);
int64_t t_32 = ((int64_t *)v1->p)[t_31];
v4 = t_32;
int64_t t_33 = (int64_t)32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781972, t_33, v1->len);
((int64_t *)v1->p)[t_33] = INT64_C(0);
int64_t t_34 = (int64_t)31;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781973, t_34, v1->len);
((int64_t *)v1->p)[t_34] = INT64_C(0);
int64_t t_35 = (int64_t)1;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781974, t_35, v1->len);
int64_t t_36 = ((int64_t *)v1->p)[t_35];
uint8_t t_37 = (v4 < t_36);
if (t_37) {
int64_t t_38 = (int64_t)12;
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781974, t_38, v1->len);
int64_t t_39 = ((int64_t *)v1->p)[t_38];
t_37 = (t_39 == INT64_C(0));
}
uint8_t t_40 = t_37;
if (t_40) {
int64_t t_41 = (int64_t)13;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781974, t_41, v1->len);
int64_t t_42 = ((int64_t *)v1->p)[t_41];
t_40 = (t_42 == INT64_C(0));
}
if (t_40) {
uint8_t t_43 = f__replace(v0, v4, 0, 1);
}
return;
}
int64_t t_44 = (int64_t)15;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781977, t_44, v1->len);
int64_t t_45 = ((int64_t *)v1->p)[t_44];
uint8_t t_46 = (t_45 == INT64_C(0));
if (!t_46) {
int64_t t_47 = (int64_t)44;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781977, t_47, v1->len);
int64_t t_48 = ((int64_t *)v1->p)[t_47];
uint8_t t_49 = (t_48 != INT64_C(0));
if (t_49) {
int64_t t_50 = (int64_t)1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781977, t_50, v1->len);
int64_t t_51 = ((int64_t *)v1->p)[t_50];
t_49 = (t_51 <= v2);
}
t_46 = t_49;
}
if (t_46) {
int64_t t_52 = (int64_t)31;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781978, t_52, v1->len);
((int64_t *)v1->p)[t_52] = INT64_C(0);
return;
}
int64_t t_53 = (int64_t)31;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781981, t_53, v1->len);
int64_t t_54 = ((int64_t *)v1->p)[t_53];
((int64_t *)v1->p)[t_53] = (t_54 + INT64_C(1));
int64_t t_55 = (int64_t)31;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781982, t_55, v1->len);
int64_t t_56 = ((int64_t *)v1->p)[t_55];
if ((t_56 < INT64_C(120))) {
return;
}
int64_t t_57 = (int64_t)31;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781983, t_57, v1->len);
((int64_t *)v1->p)[t_57] = INT64_C(0);
void * t_58 = v0->f3;
int64_t t_59 = (int64_t)23;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508781984, t_59, v1->len);
int64_t t_60 = ((int64_t *)v1->p)[t_59];
int64_t t_61 = f_ask_gpu(t_58, 6, t_60, INT64_C(0));
if ((t_61 != INT64_C(0))) {
tn_arr * t_62 = v0->f1;
int64_t t_63 = (int64_t)45;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16508781984, t_63, t_62->len);
int64_t t_64 = ((int64_t *)t_62->p)[t_63];
((int64_t *)t_62->p)[t_63] = (t_64 + INT64_C(1));
}
}
static void f_observed(S_graph_cloud_Cloud * v0, int64_t v1, int64_t v2, int64_t v3, uint8_t v4) {
tn_arr * v5;
int64_t v6;
tn_arr * t_1 = v0->f0;
v5 = t_1;
int64_t t_2 = (int64_t)23;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781990, t_2, v5->len);
int64_t t_3 = ((int64_t *)v5->p)[t_2];
uint8_t t_4 = (v1 != t_3);
if (!t_4) {
int64_t t_5 = (int64_t)12;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781990, t_5, v5->len);
int64_t t_6 = ((int64_t *)v5->p)[t_5];
t_4 = (t_6 != INT64_C(0));
}
uint8_t t_7 = t_4;
if (!t_7) {
int64_t t_8 = (int64_t)13;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781990, t_8, v5->len);
int64_t t_9 = ((int64_t *)v5->p)[t_8];
t_7 = (t_9 != INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)1;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781990, t_11, v5->len);
int64_t t_12 = ((int64_t *)v5->p)[t_11];
t_10 = (v2 > t_12);
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781990, t_14, v5->len);
int64_t t_15 = ((int64_t *)v5->p)[t_14];
t_13 = (v3 != (t_15 - v2));
}
if (t_13) {
return;
}
if (v4) {
uint8_t t_16 = (v2 == INT64_C(0));
if (t_16) {
int64_t t_17 = (int64_t)18;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781992, t_17, v5->len);
int64_t t_18 = ((int64_t *)v5->p)[t_17];
t_16 = (t_18 == INT64_C(0));
}
uint8_t t_19 = t_16;
if (t_19) {
int64_t t_20 = (int64_t)20;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781992, t_20, v5->len);
int64_t t_21 = ((int64_t *)v5->p)[t_20];
t_19 = (t_21 == INT64_C(0));
}
if (t_19) {
int64_t t_22 = (int64_t)16;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781992, t_22, v5->len);
((int64_t *)v5->p)[t_22] = INT64_C(1);
}
return;
}
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781995, t_23, v5->len);
int64_t t_24 = ((int64_t *)v5->p)[t_23];
int64_t t_25 = f_first_room(t_24);
v6 = t_25;
if ((v2 == INT64_C(0))) {
int64_t t_26 = (int64_t)16;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781997, t_26, v5->len);
((int64_t *)v5->p)[t_26] = INT64_C(1);
int64_t t_27 = (int64_t)31;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781998, t_27, v5->len);
((int64_t *)v5->p)[t_27] = (INT64_C(120) - INT64_C(1));
} else {
int64_t t_28 = (int64_t)1;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781999, t_28, v5->len);
int64_t t_29 = ((int64_t *)v5->p)[t_28];
uint8_t t_30 = (t_29 > v6);
if (t_30) {
int64_t t_31 = (int64_t)1;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781999, t_31, v5->len);
int64_t t_32 = ((int64_t *)v5->p)[t_31];
int64_t t_33 = INT64_C(4);
t_30 = (v2 <= (t_32 / t_33));
}
if (t_30) {
int64_t t_34 = (int64_t)32;
int64_t t_35 = (int64_t)2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781999, t_35, v5->len);
int64_t t_36 = ((int64_t *)v5->p)[t_35];
int64_t t_37 = f_next_room(v6, (v2 * INT64_C(2)), t_36);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508781999, t_34, v5->len);
((int64_t *)v5->p)[t_34] = t_37;
}
}
}
static inline int64_t f__refused_graph_cloud(S_graph_cloud_Cloud * v0, int64_t v1) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)24;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508782003, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
tn_arr * t_4 = v0->f0;
int64_t t_5 = (int64_t)13;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 16508782004, t_5, t_4->len);
((int64_t *)t_4->p)[t_5] = INT64_C(1);
tn_arr * t_6 = v0->f0;
int64_t t_7 = (int64_t)11;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 16508782005, t_7, t_6->len);
((int64_t *)t_6->p)[t_7] = INT64_C(0);
tn_arr * t_8 = v0->f0;
int64_t t_9 = (int64_t)10;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16508782006, t_9, t_8->len);
((int64_t *)t_8->p)[t_9] = INT64_C(0);
uint8_t t_10 = f__fail_graph_cloud(v0, v1);
return INT64_C(0);
}
static inline int64_t f__step_owned(S_graph_cloud_Cloud * v0, float v1) {
tn_arr * v2;
S_gpu_Gpu * v3;
tn_arr * v4;
int64_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
uint8_t v9;
uint8_t v10;
uint8_t v11;
int32_t v12;
int64_t v13;
float v14;
int32_t v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v3 = t_2;
tn_arr * t_3 = v0->f1;
v4 = t_3;
int64_t t_4 = (int64_t)8;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782015, t_4, v4->len);
((int64_t *)v4->p)[t_4] = INT64_C(0);
int64_t t_5 = (int64_t)9;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782016, t_5, v4->len);
((int64_t *)v4->p)[t_5] = INT64_C(0);
tn_ks = ks; tn_ksd = 0;
f__rest_graph_cloud(v0);
int64_t t_6 = (int64_t)15;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782018, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
uint8_t t_8 = (t_7 == INT64_C(0));
if (t_8) {
int64_t t_9 = (int64_t)18;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782018, t_9, v2->len);
int64_t t_10 = ((int64_t *)v2->p)[t_9];
t_8 = (t_10 == INT64_C(0));
}
uint8_t t_11 = t_8;
if (t_11) {
int64_t t_12 = (int64_t)20;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782018, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
t_11 = (t_13 == INT64_C(0));
}
if (t_11) {
int64_t t_14 = (int64_t)10;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782019, t_14, v2->len);
((int64_t *)v2->p)[t_14] = INT64_C(0);
int64_t t_15 = (int64_t)11;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782020, t_15, v2->len);
((int64_t *)v2->p)[t_15] = INT64_C(1);
int64_t t_16 = (int64_t)0;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782021, t_16, v4->len);
((int64_t *)v4->p)[t_16] = INT64_C(0);
int64_t t_17 = (int64_t)10;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782022, t_17, v4->len);
((int64_t *)v4->p)[t_17] = INT64_C(0);
return INT64_C(1);
}
int64_t t_18 = (int64_t)18;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782025, t_18, v2->len);
int64_t t_19 = ((int64_t *)v2->p)[t_18];
uint8_t t_20 = (t_19 != INT64_C(0));
if (t_20) {
int64_t t_21 = (int64_t)4;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782025, t_21, v2->len);
int64_t t_22 = ((int64_t *)v2->p)[t_21];
t_20 = (t_22 != INT64_C(0));
}
if (t_20) {
int64_t t_23 = (int64_t)2;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782026, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
int64_t t_25 = (int64_t)44;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782026, t_25, v2->len);
int64_t t_26 = ((int64_t *)v2->p)[t_25];
int64_t t_27 = (int64_t)18;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782026, t_27, v2->len);
int64_t t_28 = ((int64_t *)v2->p)[t_27];
int64_t t_29 = (t_26 + t_28);
int64_t t_30 = t_29 < t_24 ? t_29 : t_24;
v5 = t_30;
v0->f34 = 0;
int64_t t_31 = (int64_t)1;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782028, t_31, v2->len);
int64_t t_32 = ((int64_t *)v2->p)[t_31];
uint8_t t_33 = (v5 > t_32);
if (t_33) {
int64_t t_34 = (int64_t)1;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782028, t_34, v2->len);
int64_t t_35 = ((int64_t *)v2->p)[t_34];
int64_t t_36 = (int64_t)2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782028, t_36, v2->len);
int64_t t_37 = ((int64_t *)v2->p)[t_36];
int64_t t_38 = f_next_room(t_35, v5, t_37);
uint8_t t_39 = f__replace(v0, t_38, 0, 0);
t_33 = (!t_39);
}
if (t_33) {
uint8_t t_40 = v0->f34;
if ((!t_40)) {
f__dark_graph_cloud(v0);
uint8_t t_41 = f__fail_graph_cloud(v0, INT64_C(8));
return INT64_C(0);
}
int64_t t_42 = (int64_t)18;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782035, t_42, v2->len);
int64_t t_43 = ((int64_t *)v2->p)[t_42];
int64_t t_44 = (int64_t)1;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782035, t_44, v2->len);
int64_t t_45 = ((int64_t *)v2->p)[t_44];
int64_t t_46 = t_45 < t_43 ? t_45 : t_43;
v6 = t_46;
int64_t t_47 = (int64_t)48;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782036, t_47, v4->len);
int64_t t_48 = ((int64_t *)v4->p)[t_47];
int64_t t_49 = (int64_t)18;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782036, t_49, v2->len);
int64_t t_50 = ((int64_t *)v2->p)[t_49];
((int64_t *)v4->p)[t_47] = (t_48 + (t_50 - v6));
int64_t t_51 = (int64_t)1;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782037, t_51, v4->len);
int64_t t_52 = ((int64_t *)v4->p)[t_51];
int64_t t_53 = (int64_t)18;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782037, t_53, v2->len);
int64_t t_54 = ((int64_t *)v2->p)[t_53];
((int64_t *)v4->p)[t_51] = (t_52 + (t_54 - v6));
int64_t t_55 = (int64_t)18;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782038, t_55, v2->len);
((int64_t *)v2->p)[t_55] = v6;
}
}
int64_t t_56 = (int64_t)18;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782041, t_56, v2->len);
int64_t t_57 = ((int64_t *)v2->p)[t_56];
v7 = t_57;
f__mark_graph_cloud(v0);
int64_t t_58 = (int64_t)1;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782043, t_58, v2->len);
int64_t t_59 = ((int64_t *)v2->p)[t_58];
v8 = t_59;
uint8_t t_60 = f__clear_errors(v0);
if ((!t_60)) {
int64_t t_61 = f__refused_graph_cloud(v0, INT64_C(9));
return t_61;
}
if ((v7 > INT64_C(0))) {
int64_t t_62 = (int64_t)54;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782046, t_62, v2->len);
int64_t t_63 = ((int64_t *)v2->p)[t_62];
if (__builtin_expect((int32_t)t_63 != t_63, 0)) tn_panic(17, 16508782046, t_63, 4);
tn_arr * t_64 = v0->f18;
void * t_65 = f__number_graph_cloud(t_64, INT64_C(0));
uint8_t t_66 = f_update_storage_at(v3, ((int32_t)t_63), t_65, (v7 * INT64_C(64)), INT64_C(0));
uint8_t t_67 = (!t_66);
if (!t_67) {
int64_t t_68 = (int64_t)55;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782046, t_68, v2->len);
int64_t t_69 = ((int64_t *)v2->p)[t_68];
if (__builtin_expect((int32_t)t_69 != t_69, 0)) tn_panic(17, 16508782046, t_69, 4);
tn_arr * t_70 = v0->f21;
void * t_71 = f__long_graph_cloud(t_70, INT64_C(0));
uint8_t t_72 = f_update_storage_at(v3, ((int32_t)t_69), t_71, (v7 * INT64_C(8)), INT64_C(0));
t_67 = (!t_72);
}
uint8_t t_73 = t_67;
if (!t_73) {
int64_t t_74 = (int64_t)64;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782047, t_74, v2->len);
int64_t t_75 = ((int64_t *)v2->p)[t_74];
if (__builtin_expect((int32_t)t_75 != t_75, 0)) tn_panic(17, 16508782047, t_75, 4);
tn_arr * t_76 = v0->f19;
void * t_77 = f__number_graph_cloud(t_76, INT64_C(0));
uint8_t t_78 = f_update_storage_at(v3, ((int32_t)t_75), t_77, (v7 * INT64_C(32)), INT64_C(0));
t_73 = (!t_78);
}
if (t_73) {
int64_t t_79 = f__refused_graph_cloud(v0, INT64_C(10));
return t_79;
}
int64_t t_80 = (int64_t)37;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782048, t_80, v4->len);
int64_t t_81 = ((int64_t *)v4->p)[t_80];
((int64_t *)v4->p)[t_80] = (t_81 + (v7 * INT64_C(104)));
}
f__frame_graph_cloud(v0, v1);
uint8_t t_82 = ((uint8_t)tn_lt_f32((0.0f), v1));
if (!t_82) {
t_82 = (v7 > INT64_C(0));
}
v9 = t_82;
float t_83;
uint8_t t_84 = v9;
switch (t_84) {
case INT64_C(1):
{
t_83 = (1.0f);
break;
}
default: {
t_83 = (0.0f);
break;
}
}
f__put_graph_cloud(v0, 11, t_83);
tn_arr * t_85 = v0->f31;
int64_t t_86 = ((int64_t)12 + (int64_t)1);
if (__builtin_expect((uint32_t)v8 != v8, 0)) tn_panic(17, 16508782053, v8, 5);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_85->len, 0)) tn_panic(1, 16508782053, t_86, t_85->len);
((uint32_t *)t_85->p)[t_86] = v8;
uint8_t t_87 = f__cull(v0);
v10 = t_87;
v0->f33 = 0;
v11 = 1;
int64_t t_88 = (int64_t)20;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782057, t_88, v2->len);
int64_t t_89 = ((int64_t *)v2->p)[t_88];
if (__builtin_expect((int32_t)t_89 != t_89, 0)) tn_panic(17, 16508782057, t_89, 4);
int32_t t_90 = ((int32_t)t_89);
int64_t l_91 = v2->len; void *d_91 = (void *)v2->p;
char *m_92 = tn_mark();
int64_t dr_93 = tn_del_in();
{
for (v12 = 0; v12 < t_90; v12++) { tn_release(m_92); tn_del_round(dr_93);
tn_arr * t_94 = v0->f31;
int64_t t_95 = ((int64_t)12 + (int64_t)2);
tn_arr * t_96 = v0->f22;
int64_t t_97 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)t_96->len, 0)) tn_panic(1, 16508782058, t_97, t_96->len);
int64_t t_98 = ((int64_t *)t_96->p)[t_97];
if (__builtin_expect((uint64_t)t_95 >= (uint64_t)t_94->len, 0)) tn_panic(1, 16508782058, t_95, t_94->len);
((uint32_t *)t_94->p)[t_95] = (t_98 & INT64_C(4294967295));
tn_arr * t_99 = v0->f31;
int64_t t_100 = ((int64_t)12 + (int64_t)3);
tn_arr * t_101 = v0->f22;
int64_t t_102 = (int64_t)v12;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)t_101->len, 0)) tn_panic(1, 16508782059, t_102, t_101->len);
int64_t t_103 = ((int64_t *)t_101->p)[t_102];
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)t_99->len, 0)) tn_panic(1, 16508782059, t_100, t_99->len);
((uint32_t *)t_99->p)[t_100] = ((t_103 >> (32 & 63)) & INT64_C(4294967295));
uint8_t t_104 = v11;
if (t_104) {
int64_t t_105 = (int64_t)53;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782060, t_105, l_91);
int64_t t_106 = ((int64_t *)d_91)[t_105];
int64_t t_107 = (int64_t)57;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782060, t_107, l_91);
int64_t t_108 = ((int64_t *)d_91)[t_107];
int64_t t_109 = (int64_t)62;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782060, t_109, l_91);
int64_t t_110 = ((int64_t *)d_91)[t_109];
int64_t t_111 = (int64_t)56;
if (__builtin_expect((uint64_t)t_111 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782060, t_111, l_91);
int64_t t_112 = ((int64_t *)d_91)[t_111];
tn_arr * t_113 = tn_del_arr_new(0, 4, 8, 5158, 16508782060);
((int64_t *)t_113->p)[0] = t_106;
((int64_t *)t_113->p)[1] = t_108;
((int64_t *)t_113->p)[2] = t_110;
((int64_t *)t_113->p)[3] = t_112;
uint8_t t_114 = f__step_list(v0, 6, 0, t_113, v8);
t_104 = t_114;
}
v11 = t_104;
}
tn_release(m_92); tn_del_round(dr_93);
}
 tn_del_out(dr_93);
tn_arr * t_115 = v0->f31;
int64_t t_116 = ((int64_t)12 + (int64_t)2);
if (__builtin_expect((uint32_t)v7 != v7, 0)) tn_panic(17, 16508782062, v7, 5);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)t_115->len, 0)) tn_panic(1, 16508782062, t_116, t_115->len);
((uint32_t *)t_115->p)[t_116] = v7;
tn_arr * t_117 = v0->f31;
int64_t t_118 = ((int64_t)12 + (int64_t)3);
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)t_117->len, 0)) tn_panic(1, 16508782063, t_118, t_117->len);
((uint32_t *)t_117->p)[t_118] = INT64_C(0);
if (v11) {
int64_t t_119 = (int64_t)62;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782065, t_119, v2->len);
int64_t t_120 = ((int64_t *)v2->p)[t_119];
int64_t t_121 = (int64_t)59;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782065, t_121, v2->len);
int64_t t_122 = ((int64_t *)v2->p)[t_121];
tn_arr * t_123 = tn_del_arr_new(0, 2, 8, 5158, 16508782065);
((int64_t *)t_123->p)[0] = t_120;
((int64_t *)t_123->p)[1] = t_122;
uint8_t t_124 = f__step_graph_cloud(v0, 0, 0, t_123, INT64_C(1));
v11 = t_124;
if (v11) {
int64_t t_125 = (int64_t)6;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782066, t_125, v4->len);
int64_t t_126 = ((int64_t *)v4->p)[t_125];
((int64_t *)v4->p)[t_125] = (t_126 + INT64_C(1));
}
}
if ((v7 > INT64_C(0))) {
uint8_t t_127 = v11;
if (t_127) {
int64_t t_128 = (int64_t)62;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782068, t_128, v2->len);
int64_t t_129 = ((int64_t *)v2->p)[t_128];
int64_t t_130 = (int64_t)61;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782068, t_130, v2->len);
int64_t t_131 = ((int64_t *)v2->p)[t_130];
int64_t t_132 = (int64_t)55;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782068, t_132, v2->len);
int64_t t_133 = ((int64_t *)v2->p)[t_132];
int64_t t_134 = (int64_t)56;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782068, t_134, v2->len);
int64_t t_135 = ((int64_t *)v2->p)[t_134];
int64_t t_136 = (int64_t)57;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782068, t_136, v2->len);
int64_t t_137 = ((int64_t *)v2->p)[t_136];
tn_arr * t_138 = tn_del_arr_new(0, 5, 8, 5158, 16508782068);
((int64_t *)t_138->p)[0] = t_129;
((int64_t *)t_138->p)[1] = t_131;
((int64_t *)t_138->p)[2] = t_133;
((int64_t *)t_138->p)[3] = t_135;
((int64_t *)t_138->p)[4] = t_137;
uint8_t t_139 = f__step_graph_cloud(v0, 1, 0, t_138, v7);
t_127 = t_139;
}
uint8_t t_140 = t_127;
if (t_140) {
uint8_t t_141 = f__birth_graph_cloud(v0, 2, v7);
t_140 = t_141;
}
v11 = t_140;
}
if (v9) {
uint8_t t_142 = v11;
if (t_142) {
tn_arr * t_143 = f__movers(v0, 57);
uint8_t t_144 = f__step_list(v0, 3, 1, t_143, v8);
t_142 = t_144;
}
v11 = t_142;
}
if (v11) {
int64_t t_145 = (int64_t)53;
if (__builtin_expect((uint64_t)t_145 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_145, v2->len);
int64_t t_146 = ((int64_t *)v2->p)[t_145];
int64_t t_147 = (int64_t)62;
if (__builtin_expect((uint64_t)t_147 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_147, v2->len);
int64_t t_148 = ((int64_t *)v2->p)[t_147];
int64_t t_149 = (int64_t)57;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_149, v2->len);
int64_t t_150 = ((int64_t *)v2->p)[t_149];
int64_t t_151 = (int64_t)58;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_151, v2->len);
int64_t t_152 = ((int64_t *)v2->p)[t_151];
int64_t t_153 = (int64_t)61;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_153, v2->len);
int64_t t_154 = ((int64_t *)v2->p)[t_153];
int64_t t_155 = (int64_t)56;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_155, v2->len);
int64_t t_156 = ((int64_t *)v2->p)[t_155];
int64_t t_157 = (int64_t)68;
if (__builtin_expect((uint64_t)t_157 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782071, t_157, v2->len);
int64_t t_158 = ((int64_t *)v2->p)[t_157];
tn_arr * t_159 = tn_del_arr_new(0, 7, 8, 5158, 16508782071);
((int64_t *)t_159->p)[0] = t_146;
((int64_t *)t_159->p)[1] = t_148;
((int64_t *)t_159->p)[2] = t_150;
((int64_t *)t_159->p)[3] = t_152;
((int64_t *)t_159->p)[4] = t_154;
((int64_t *)t_159->p)[5] = t_156;
((int64_t *)t_159->p)[6] = t_158;
uint8_t t_160 = f__step_list(v0, 4, 0, t_159, v8);
v11 = t_160;
if (v11) {
int64_t t_161 = (int64_t)32;
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782072, t_161, v4->len);
int64_t t_162 = ((int64_t *)v4->p)[t_161];
((int64_t *)v4->p)[t_161] = (t_162 + INT64_C(1));
}
}
uint8_t t_163 = v11;
if (t_163) {
int64_t t_164 = (int64_t)62;
if (__builtin_expect((uint64_t)t_164 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782074, t_164, v2->len);
int64_t t_165 = ((int64_t *)v2->p)[t_164];
int64_t t_166 = (int64_t)59;
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782074, t_166, v2->len);
int64_t t_167 = ((int64_t *)v2->p)[t_166];
tn_arr * t_168 = tn_del_arr_new(0, 2, 8, 5158, 16508782074);
((int64_t *)t_168->p)[0] = t_165;
((int64_t *)t_168->p)[1] = t_167;
uint8_t t_169 = f__step_graph_cloud(v0, 0, 1, t_168, INT64_C(1));
t_163 = t_169;
}
uint8_t t_170 = t_163;
if (t_170) {
tn_arr * t_171 = f__corners_graph_cloud(v0, 58);
uint8_t t_172 = f__step_list(v0, 9, 2, t_171, v8);
t_170 = t_172;
}
uint8_t t_173 = t_170;
if (t_173) {
uint8_t t_174 = f__command_graph_cloud(v0, 2);
t_173 = t_174;
}
v11 = t_173;
uint8_t t_175 = (!v11);
if (t_175) {
uint8_t t_176 = v0->f33;
t_175 = (!t_176);
}
if (t_175) {
int64_t t_177 = f__refused_graph_cloud(v0, INT64_C(11));
return t_177;
}
if ((!v11)) {
int64_t t_178 = (int64_t)12;
if (__builtin_expect((uint64_t)t_178 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782077, t_178, v2->len);
((int64_t *)v2->p)[t_178] = INT64_C(1);
f__dark_graph_cloud(v0);
uint8_t t_179 = f__fail_graph_cloud(v0, INT64_C(12));
return INT64_C(0);
}
int64_t t_180 = (int64_t)57;
if (__builtin_expect((uint64_t)t_180 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782082, t_180, v2->len);
int64_t t_181 = ((int64_t *)v2->p)[t_180];
v13 = t_181;
int64_t t_182 = (int64_t)57;
int64_t t_183 = (int64_t)58;
if (__builtin_expect((uint64_t)t_183 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782083, t_183, v2->len);
int64_t t_184 = ((int64_t *)v2->p)[t_183];
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782083, t_182, v2->len);
((int64_t *)v2->p)[t_182] = t_184;
int64_t t_185 = (int64_t)58;
if (__builtin_expect((uint64_t)t_185 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782084, t_185, v2->len);
((int64_t *)v2->p)[t_185] = v13;
int64_t t_186 = (int64_t)33;
int64_t t_187 = f_yes_gpu(v10);
if (__builtin_expect((uint64_t)t_186 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782085, t_186, v2->len);
((int64_t *)v2->p)[t_186] = t_187;
if ((v7 > INT64_C(0))) {
int64_t t_188 = (int64_t)15;
if (__builtin_expect((uint64_t)t_188 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782087, t_188, v2->len);
((int64_t *)v2->p)[t_188] = INT64_C(1);
int64_t t_189 = (int64_t)23;
if (__builtin_expect((uint64_t)t_189 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782088, t_189, v2->len);
int64_t t_190 = ((int64_t *)v2->p)[t_189];
((int64_t *)v2->p)[t_189] = (t_190 + INT64_C(1));
int64_t t_191 = (int64_t)16;
if (__builtin_expect((uint64_t)t_191 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782089, t_191, v2->len);
((int64_t *)v2->p)[t_191] = INT64_C(0);
int64_t t_192 = (int64_t)31;
if (__builtin_expect((uint64_t)t_192 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782090, t_192, v2->len);
((int64_t *)v2->p)[t_192] = INT64_C(0);
int64_t t_193 = (int64_t)32;
if (__builtin_expect((uint64_t)t_193 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782091, t_193, v2->len);
((int64_t *)v2->p)[t_193] = INT64_C(0);
v14 = (0.0f);
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 16508782093, v7, 4);
int32_t t_194 = ((int32_t)v7);
int64_t t_195 = INT64_C(0) * 16;
int64_t t_196 = 7;
int64_t t_197 = t_195 + t_196;
tn_arr *r_198 = v0->f18; int64_t l_198 = r_198 ? r_198->len : 0; void *d_198 = r_198 ? r_198->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_195, (int64_t)(0) * 16, ((int64_t)(t_194) - 1) * 16 + 1) && tn_fits_int(t_197, (int64_t)(0) * 16, ((int64_t)(t_194) - 1) * 16 + 1) && tn_fits(t_197, (int64_t)(0) * 16, ((int64_t)(t_194) - 1) * 16 + 1, l_198), 1), 1, 1.0)) {
for (v15 = 0; v15 < t_194; v15++) {
float t_199 = ((float *)d_198)[(((int64_t)v15 * (int64_t)16) + (int64_t)7)];
float t_200 = tn_max_f32(v14, t_199);
v14 = t_200;
}
} else {
for (v15 = 0; v15 < t_194; v15++) {
tn_arr * t_201 = v0->f18;
int32_t t_202; if (__builtin_expect(__builtin_mul_overflow(v15, 16, &t_202), 0)) tn_panic(217, 16508782093, 0, 0);
int32_t t_203; if (__builtin_expect(__builtin_add_overflow(t_202, 7, &t_203), 0)) tn_panic(217, 16508782093, 0, 0);
int64_t t_204 = (int64_t)t_203;
if (__builtin_expect((uint64_t)t_204 >= (uint64_t)t_201->len, 0)) tn_panic(1, 16508782093, t_204, t_201->len);
float t_205 = ((float *)t_201->p)[t_204];
float t_206 = tn_max_f32(v14, t_205);
v14 = t_206;
}

}

double t_207 = v0->f26;
tn_ks = ks; tn_ksd = 0;
f__guess_graph_cloud(v0, (t_207 + ((double)v14)), v7);
int64_t t_208 = (int64_t)5;
if (__builtin_expect((uint64_t)t_208 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782095, t_208, v4->len);
int64_t t_209 = ((int64_t *)v4->p)[t_208];
((int64_t *)v4->p)[t_208] = (t_209 + v7);
}
f__pass_time(v0, v1);
uint8_t t_210 = v9;
if (!t_210) {
int64_t t_211 = (int64_t)20;
if (__builtin_expect((uint64_t)t_211 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782098, t_211, v2->len);
int64_t t_212 = ((int64_t *)v2->p)[t_211];
t_210 = (t_212 != INT64_C(0));
}
if (t_210) {
int64_t t_213 = (int64_t)17;
if (__builtin_expect((uint64_t)t_213 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782098, t_213, v2->len);
int64_t t_214 = ((int64_t *)v2->p)[t_213];
((int64_t *)v2->p)[t_213] = (t_214 + INT64_C(1));
}
int64_t t_215 = (int64_t)18;
if (__builtin_expect((uint64_t)t_215 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782099, t_215, v2->len);
((int64_t *)v2->p)[t_215] = INT64_C(0);
int64_t t_216 = (int64_t)20;
if (__builtin_expect((uint64_t)t_216 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782100, t_216, v2->len);
((int64_t *)v2->p)[t_216] = INT64_C(0);
int64_t t_217 = (int64_t)13;
if (__builtin_expect((uint64_t)t_217 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782101, t_217, v2->len);
((int64_t *)v2->p)[t_217] = INT64_C(0);
int64_t t_218 = (int64_t)35;
if (__builtin_expect((uint64_t)t_218 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782102, t_218, v4->len);
((int64_t *)v4->p)[t_218] = INT64_C(0);
int64_t t_219 = (int64_t)0;
int64_t t_220 = (int64_t)44;
if (__builtin_expect((uint64_t)t_220 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782103, t_220, v2->len);
int64_t t_221 = ((int64_t *)v2->p)[t_220];
int64_t t_222 = t_221 < v8 ? t_221 : v8;
if (__builtin_expect((uint64_t)t_219 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782103, t_219, v4->len);
((int64_t *)v4->p)[t_219] = t_222;
int64_t t_223 = (int64_t)10;
int64_t t_224 = (int64_t)0;
if (__builtin_expect((uint64_t)t_224 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782104, t_224, v4->len);
int64_t t_225 = ((int64_t *)v4->p)[t_224];
if (__builtin_expect((uint64_t)t_223 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782104, t_223, v4->len);
((int64_t *)v4->p)[t_223] = t_225;
int64_t t_226 = (int64_t)10;
int64_t t_227;
int64_t t_228 = (int64_t)15;
if (__builtin_expect((uint64_t)t_228 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782105, t_228, v2->len);
int64_t t_229 = ((int64_t *)v2->p)[t_228];
uint8_t t_230 = (t_229 != INT64_C(0));
switch (t_230) {
case INT64_C(1):
{
t_227 = v8;
break;
}
default: {
t_227 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_226 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782105, t_226, v2->len);
((int64_t *)v2->p)[t_226] = t_227;
int64_t t_231 = f__done_graph_cloud(v0, v1);
return t_231;
}
static inline uint8_t f__cull(S_graph_cloud_Cloud * v0) {
int32_t v1;
int32_t v2;
float v3;
int32_t v4;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)42;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508782111, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if ((t_3 == INT64_C(0))) {
return 0;
}
tn_arr *r_4 = v0->f27; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
tn_arr *r_5 = v0->f27; int64_t l_5 = r_5 ? r_5->len : 0; void *d_5 = r_5 ? r_5->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_4) && tn_fits(INT64_C(0), 0, 16, l_5), 1), 1, 1.0)) {
for (v1 = 0; v1 < 16; v1++) {
float t_6 = ((float *)d_4)[(int64_t)v1];
float t_7 = ((float *)d_5)[(int64_t)v1];
if (((t_6 - t_7) != (0.0f))) {
return 0;
}
}
} else {
for (v1 = 0; v1 < 16; v1++) {
tn_arr * t_8 = v0->f27;
int64_t t_9 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16508782113, t_9, t_8->len);
float t_10 = ((float *)t_8->p)[t_9];
tn_arr * t_11 = v0->f27;
int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508782113, t_12, t_11->len);
float t_13 = ((float *)t_11->p)[t_12];
if (((t_10 - t_13) != (0.0f))) {
return 0;
}
}

}

{
for (v2 = 0; v2 < 16; v2++) {
tn_arr * t_14 = v0->f27;
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16508782115, t_15, t_14->len);
float t_16 = ((float *)t_14->p)[t_15];
f__put_graph_cloud(v0, (16 + v2), t_16);
}

}

f__put_graph_cloud(v0, 32, (1.0f));
tn_arr * t_17 = v0->f27;
int64_t t_18 = (int64_t)25;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 16508782117, t_18, t_17->len);
float t_19 = ((float *)t_17->p)[t_18];
f__put_graph_cloud(v0, 33, t_19);
tn_arr * t_20 = v0->f27;
int64_t t_21 = ((int64_t)25 + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16508782118, t_21, t_20->len);
float t_22 = ((float *)t_20->p)[t_21];
f__put_graph_cloud(v0, 34, t_22);
tn_arr * t_23 = v0->f6;
int64_t t_24 = (int64_t)15;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_23->len, 0)) tn_panic(1, 16508782119, t_24, t_23->len);
float t_25 = ((float *)t_23->p)[t_24];
v3 = t_25;
tn_arr * t_26 = v0->f0;
int64_t t_27 = (int64_t)80;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 16508782120, t_27, t_26->len);
int64_t t_28 = ((int64_t *)t_26->p)[t_27];
if ((t_28 != INT64_C(0))) {
f__put_graph_cloud(v0, 32, (2.0f));
tn_arr * t_29 = v0->f6;
int64_t t_30 = (int64_t)16;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 16508782122, t_30, t_29->len);
float t_31 = ((float *)t_29->p)[t_30];
f__put_graph_cloud(v0, 39, t_31);
} else {
if ((v3 != (0.0f))) {
f__put_graph_cloud(v0, 35, v3);
int64_t t_32 = 16;
int64_t t_33 = INT64_C(0) + t_32;
{
for (v4 = 0; v4 < 3; v4++) {
tn_arr * t_34 = v0->f27;
int64_t t_35 = ((int64_t)16 + (int64_t)v4);
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 16508782125, t_35, t_34->len);
float t_36 = ((float *)t_34->p)[t_35];
f__put_graph_cloud(v0, (36 + v4), t_36);
}

}

f__put_graph_cloud(v0, 39, (v3 * (0.25f)));
}
}
return 1;
}
static inline uint8_t f_drag_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, int32_t v2, int64_t v3, tn_arr * v4) {
S_gpu_Gpu * v5;
tn_arr * v6;
int32_t v7;
tn_arr * v8;
int32_t v9;
float v10;
S_gpu_Gpu * t_1 = v0->f2;
v5 = t_1;
tn_arr * t_2 = v0->f0;
v6 = t_2;
int32_t t_3 = f__kernel_graph_cloud(v0, 12);
v7 = t_3;
if ((v7 == 0)) {
uint8_t t_4 = f__fail_graph_cloud(v0, INT64_C(24));
return t_4;
}
tn_arr * t_5 = tn_arr_fill(12, &(uint32_t){ INT64_C(0) }, 4, 16508782137);
v8 = t_5;
int64_t l_6 = v8->len; void *d_6 = (void *)v8->p;
int64_t l_7 = v4->len; void *d_7 = (void *)v4->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 4, l_6) && tn_fits(INT64_C(0), 0, 4, l_7), 1), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_8 = (int64_t)v9;
float t_9 = ((float *)d_7)[(int64_t)v9];
int64_t t_10 = f_shader_x_bcu_float(t_9);
if (__builtin_expect((uint32_t)t_10 != t_10, 0)) tn_panic(17, 16508782138, t_10, 5);
((uint32_t *)d_6)[t_8] = t_10;
}
} else {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_11 = (int64_t)v9;
int64_t t_12 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_7, 0)) tn_panic(1, 16508782138, t_12, l_7);
float t_13 = ((float *)d_7)[t_12];
int64_t t_14 = f_shader_x_bcu_float(t_13);
if (__builtin_expect((uint32_t)t_14 != t_14, 0)) tn_panic(17, 16508782138, t_14, 5);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_6, 0)) tn_panic(1, 16508782138, t_11, l_6);
((uint32_t *)d_6)[t_11] = t_14;
}

}

int64_t t_15 = (int64_t)4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782139, t_15, v4->len);
float t_16 = ((float *)v4->p)[t_15];
int64_t t_17 = (int64_t)5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782139, t_17, v4->len);
float t_18 = ((float *)v4->p)[t_17];
float t_19 = tn_min_f32(t_18, (0.1f));
v10 = ((1.0f) - (f_expf_math(((- t_16) * t_19))));
int64_t t_20 = (int64_t)4;
int64_t t_21 = f_shader_x_bcu_float(v10);
if (__builtin_expect((uint32_t)t_21 != t_21, 0)) tn_panic(17, 16508782140, t_21, 5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v8->len, 0)) tn_panic(1, 16508782140, t_20, v8->len);
((uint32_t *)v8->p)[t_20] = t_21;
int64_t t_22 = (int64_t)9;
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 16508782141, v3, 5);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v8->len, 0)) tn_panic(1, 16508782141, t_22, v8->len);
((uint32_t *)v8->p)[t_22] = v3;
int64_t t_23 = (int64_t)10;
int64_t t_24 = (int64_t)1;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782142, t_24, v6->len);
int64_t t_25 = ((int64_t *)v6->p)[t_24];
if (__builtin_expect((uint32_t)t_25 != t_25, 0)) tn_panic(17, 16508782142, t_25, 5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v8->len, 0)) tn_panic(1, 16508782142, t_23, v8->len);
((uint32_t *)v8->p)[t_23] = t_25;
uint8_t t_26 = f_begin_compute(v5, v7);
if ((!t_26)) {
uint8_t t_27 = f__fail_graph_cloud(v0, INT64_C(25));
return t_27;
}
f__mark_graph_cloud(v0);
int64_t t_28 = (int64_t)53;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782145, t_28, v6->len);
int64_t t_29 = ((int64_t *)v6->p)[t_28];
if (__builtin_expect((int32_t)t_29 != t_29, 0)) tn_panic(17, 16508782145, t_29, 4);
f_compute_buffer(v5, 0, ((int32_t)t_29));
f_compute_buffer(v5, 1, v1);
f_compute_buffer(v5, 2, v2);
f_compute_words(v5, v8);
int64_t t_30 = (int64_t)1;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782149, t_30, v6->len);
int64_t t_31 = ((int64_t *)v6->p)[t_30];
uint8_t t_32 = f_dispatch_gpu(v5, t_31, INT64_C(1));
uint8_t t_33 = f__end_step(v0, t_32);
if (t_33) {
return 1;
}
f_broke(v0);
return 0;
}
static void f_broke(S_graph_cloud_Cloud * v0) {
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)12;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508782156, t_2, t_1->len);
((int64_t *)t_1->p)[t_2] = INT64_C(1);
f__dark_graph_cloud(v0);
f__lose_graph_cloud(v0);
uint8_t t_3 = f__fail_graph_cloud(v0, INT64_C(26));
}
static inline uint8_t f_sort_far_graph_cloud(S_graph_cloud_Cloud * v0) {
tn_arr * v1;
S_gpu_Gpu * v2;
int64_t v3;
int64_t v4;
int32_t v5;
int64_t v6;
int64_t v7;
int64_t v8;
tn_arr * v9;
int32_t v10;
uint8_t v11;
int64_t v12;
int64_t v13;
tn_arr * t_1 = v0->f0;
v1 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v2 = t_2;
int64_t t_3 = (int64_t)14;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782168, t_3, v1->len);
((int64_t *)v1->p)[t_3] = INT64_C(0);
int64_t t_4 = (int64_t)79;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782169, t_4, v1->len);
int64_t t_5 = ((int64_t *)v1->p)[t_4];
uint8_t t_6 = (t_5 == INT64_C(0));
if (!t_6) {
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782169, t_7, v1->len);
int64_t t_8 = ((int64_t *)v1->p)[t_7];
t_6 = (t_8 == INT64_C(0));
}
uint8_t t_9 = t_6;
if (!t_9) {
int64_t t_10 = (int64_t)42;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782169, t_10, v1->len);
int64_t t_11 = ((int64_t *)v1->p)[t_10];
t_9 = (t_11 == INT64_C(0));
}
uint8_t t_12 = t_9;
if (!t_12) {
int64_t t_13 = (int64_t)11;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782169, t_13, v1->len);
int64_t t_14 = ((int64_t *)v1->p)[t_13];
t_12 = (t_14 == INT64_C(0));
}
uint8_t t_15 = t_12;
if (!t_15) {
int64_t t_16 = (int64_t)12;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782169, t_16, v1->len);
int64_t t_17 = ((int64_t *)v1->p)[t_16];
t_15 = (t_17 != INT64_C(0));
}
uint8_t t_18 = t_15;
if (!t_18) {
uint8_t t_19 = f_can_update_shared(v2);
t_18 = (!t_19);
}
uint8_t t_20 = t_18;
if (!t_20) {
int64_t t_21 = f_fence_gpu(v2);
t_20 = (t_21 == INT64_C(0));
}
if (t_20) {
uint8_t t_22 = f__fail_graph_cloud(v0, INT64_C(13));
return t_22;
}
int64_t t_23 = (int64_t)10;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782170, t_23, v1->len);
int64_t t_24 = ((int64_t *)v1->p)[t_23];
if ((t_24 == INT64_C(0))) {
int64_t t_25 = (int64_t)14;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782171, t_25, v1->len);
((int64_t *)v1->p)[t_25] = INT64_C(1);
return 1;
}
int64_t t_26;
int64_t t_27 = (int64_t)5;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782174, t_27, v1->len);
int64_t t_28 = ((int64_t *)v1->p)[t_27];
uint8_t t_29 = (t_28 != INT64_C(0));
switch (t_29) {
case INT64_C(1):
{
int64_t t_30 = (int64_t)1;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782174, t_30, v1->len);
int64_t t_31 = ((int64_t *)v1->p)[t_30];
t_26 = t_31;
break;
}
default: {
int64_t t_32 = (int64_t)1;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782174, t_32, v1->len);
int64_t t_33 = ((int64_t *)v1->p)[t_32];
int64_t t_34 = (int64_t)10;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782174, t_34, v1->len);
int64_t t_35 = ((int64_t *)v1->p)[t_34];
int64_t t_36 = t_35 < t_33 ? t_35 : t_33;
t_26 = t_36;
break;
}
}
v3 = t_26;
v4 = INT64_C(1);
for (;;) {
if (!(v4 < v3)) break;
v4 = (v4 * INT64_C(2));
}


int32_t t_37 = f__kernel_graph_cloud(v0, 13);
v5 = t_37;
if ((v5 == 0)) {
uint8_t t_38 = f__fail_graph_cloud(v0, INT64_C(14));
return t_38;
}
int64_t t_39 = (int64_t)30;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782179, t_39, v1->len);
int64_t t_40 = ((int64_t *)v1->p)[t_39];
if ((t_40 < v4)) {
v6 = (v4 * INT64_C(48));
void * t_41 = v0->f3;
int64_t t_42 = f_ask_gpu(t_41, 1, v6, INT64_C(0));
if ((t_42 == INT64_C(0))) {
uint8_t t_43 = f__fail_graph_cloud(v0, INT64_C(15));
return t_43;
}
static const struct { int32_t len; char d[27]; } s_44 = { 26, { 83,112,101,99,116,114,97,70,88,32,118,111,108,117,109,101,32,115,111,114,116,32,107,101,121,115,0 } };
int64_t t_45 = f__storage_graph_cloud(v0, (v4 * INT64_C(8)), ((tn_str *)&s_44));
v7 = t_45;
static const struct { int32_t len; char d[32]; } s_46 = { 31, { 83,112,101,99,116,114,97,70,88,32,115,111,114,116,101,100,32,118,111,108,117,109,101,32,114,101,99,111,114,100,115,0 } };
int64_t t_47 = f__storage_graph_cloud(v0, (v4 * INT64_C(40)), ((tn_str *)&s_46));
v8 = t_47;
uint8_t t_48 = (v7 == INT64_C(0));
if (!t_48) {
t_48 = (v8 == INT64_C(0));
}
if (t_48) {
if ((v7 != INT64_C(0))) {
if (__builtin_expect((int32_t)v7 != v7, 0)) tn_panic(17, 16508782185, v7, 4);
f_destroy_buffer(v2, ((int32_t)v7));
}
if ((v8 != INT64_C(0))) {
if (__builtin_expect((int32_t)v8 != v8, 0)) tn_panic(17, 16508782186, v8, 4);
f_destroy_buffer(v2, ((int32_t)v8));
}
f__retire_graph_cloud(v0, v6, INT64_C(0));
uint8_t t_49 = f__fail_graph_cloud(v0, INT64_C(16));
return t_49;
}
int64_t t_50 = (int64_t)72;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782190, t_50, v1->len);
int64_t t_51 = ((int64_t *)v1->p)[t_50];
if ((t_51 != INT64_C(0))) {
int64_t t_52 = (int64_t)72;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782190, t_52, v1->len);
int64_t t_53 = ((int64_t *)v1->p)[t_52];
if (__builtin_expect((int32_t)t_53 != t_53, 0)) tn_panic(17, 16508782190, t_53, 4);
f_destroy_buffer(v2, ((int32_t)t_53));
}
int64_t t_54 = (int64_t)73;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782191, t_54, v1->len);
int64_t t_55 = ((int64_t *)v1->p)[t_54];
if ((t_55 != INT64_C(0))) {
int64_t t_56 = (int64_t)73;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782191, t_56, v1->len);
int64_t t_57 = ((int64_t *)v1->p)[t_56];
if (__builtin_expect((int32_t)t_57 != t_57, 0)) tn_panic(17, 16508782191, t_57, 4);
f_destroy_buffer(v2, ((int32_t)t_57));
}
int64_t t_58 = (int64_t)28;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782192, t_58, v1->len);
int64_t t_59 = ((int64_t *)v1->p)[t_58];
int64_t t_60 = (int64_t)29;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782192, t_60, v1->len);
int64_t t_61 = ((int64_t *)v1->p)[t_60];
f__retire_graph_cloud(v0, t_59, t_61);
tn_arr * t_62 = v0->f1;
int64_t t_63 = (int64_t)36;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)t_62->len, 0)) tn_panic(1, 16508782193, t_63, t_62->len);
int64_t t_64 = ((int64_t *)t_62->p)[t_63];
int64_t t_65 = (int64_t)28;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782193, t_65, v1->len);
int64_t t_66 = ((int64_t *)v1->p)[t_65];
((int64_t *)t_62->p)[t_63] = (t_64 + (v6 - t_66));
int64_t t_67 = (int64_t)28;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782194, t_67, v1->len);
((int64_t *)v1->p)[t_67] = v6;
int64_t t_68 = (int64_t)30;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782195, t_68, v1->len);
((int64_t *)v1->p)[t_68] = v4;
int64_t t_69 = (int64_t)29;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782196, t_69, v1->len);
((int64_t *)v1->p)[t_69] = INT64_C(0);
int64_t t_70 = (int64_t)72;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782197, t_70, v1->len);
((int64_t *)v1->p)[t_70] = v7;
int64_t t_71 = (int64_t)73;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782198, t_71, v1->len);
((int64_t *)v1->p)[t_71] = v8;
}
tn_arr * t_72 = tn_arr_fill(24, &(uint32_t){ INT64_C(0) }, 4, 16508782200);
v9 = t_72;
int64_t l_73 = v9->len; void *d_73 = (void *)v9->p;
tn_arr *r_74 = v0->f27; int64_t l_74 = r_74 ? r_74->len : 0; void *d_74 = r_74 ? r_74->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_73) && tn_fits(INT64_C(0), 0, 16, l_74), 1), 1, 1.0)) {
for (v10 = 0; v10 < 16; v10++) {
int64_t t_75 = (int64_t)v10;
float t_76 = ((float *)d_74)[(int64_t)v10];
int64_t t_77 = f_shader_x_bcu_float(t_76);
if (__builtin_expect((uint32_t)t_77 != t_77, 0)) tn_panic(17, 16508782201, t_77, 5);
((uint32_t *)d_73)[t_75] = t_77;
}
} else {
for (v10 = 0; v10 < 16; v10++) {
int64_t t_78 = (int64_t)v10;
tn_arr * t_79 = v0->f27;
int64_t t_80 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16508782201, t_80, t_79->len);
float t_81 = ((float *)t_79->p)[t_80];
int64_t t_82 = f_shader_x_bcu_float(t_81);
if (__builtin_expect((uint32_t)t_82 != t_82, 0)) tn_panic(17, 16508782201, t_82, 5);
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_73, 0)) tn_panic(1, 16508782201, t_78, l_73);
((uint32_t *)d_73)[t_78] = t_82;
}

}

int64_t t_83 = (int64_t)17;
if (__builtin_expect((uint32_t)v4 != v4, 0)) tn_panic(17, 16508782202, v4, 5);
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782202, t_83, v9->len);
((uint32_t *)v9->p)[t_83] = v4;
int64_t t_84 = (int64_t)20;
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 16508782203, v3, 5);
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782203, t_84, v9->len);
((uint32_t *)v9->p)[t_84] = v3;
int64_t t_85 = (int64_t)21;
int64_t t_86;
int64_t t_87 = (int64_t)5;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782204, t_87, v1->len);
int64_t t_88 = ((int64_t *)v1->p)[t_87];
uint8_t t_89 = (t_88 != INT64_C(0));
switch (t_89) {
case INT64_C(1):
{
t_86 = INT64_C(1);
break;
}
default: {
t_86 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint32_t)t_86 != t_86, 0)) tn_panic(17, 16508782204, t_86, 5);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782204, t_85, v9->len);
((uint32_t *)v9->p)[t_85] = t_86;
int64_t t_90 = (int64_t)22;
int64_t t_91 = (int64_t)10;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782205, t_91, v1->len);
int64_t t_92 = ((int64_t *)v1->p)[t_91];
if (__builtin_expect((uint32_t)t_92 != t_92, 0)) tn_panic(17, 16508782205, t_92, 5);
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782205, t_90, v9->len);
((uint32_t *)v9->p)[t_90] = t_92;
uint8_t t_93 = f__order_graph_cloud(v0, v5, v9, INT64_C(0), INT64_C(0), INT64_C(0));
v11 = t_93;
v12 = INT64_C(2);
for (;;) {
uint8_t t_94 = v11;
if (t_94) {
t_94 = (v12 <= v4);
}
if (!t_94) break;
int64_t t_95 = INT64_C(2);
v13 = (v12 / t_95);
for (;;) {
uint8_t t_96 = v11;
if (t_96) {
t_96 = (v13 > INT64_C(0));
}
if (!t_96) break;
uint8_t t_97 = f__order_graph_cloud(v0, v5, v9, INT64_C(1), v12, v13);
v11 = t_97;
int64_t t_98 = INT64_C(2);
v13 = (v13 / t_98);
}


v12 = (v12 * INT64_C(2));
}


uint8_t t_99 = v11;
if (t_99) {
uint8_t t_100 = f__order_graph_cloud(v0, v5, v9, INT64_C(2), INT64_C(0), INT64_C(0));
t_99 = t_100;
}
v11 = t_99;
int64_t t_101 = (int64_t)14;
int64_t t_102 = f_yes_gpu(v11);
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782217, t_101, v1->len);
((int64_t *)v1->p)[t_101] = t_102;
uint8_t t_103 = v11;
if (!t_103) {
uint8_t t_104 = f__fail_graph_cloud(v0, INT64_C(17));
t_103 = t_104;
}
return t_103;
}
static inline uint8_t f__order_graph_cloud(S_graph_cloud_Cloud * v0, int32_t v1, tn_arr * v2, int64_t v3, int64_t v4, int64_t v5) {
S_gpu_Gpu * v6;
tn_arr * v7;
S_gpu_Gpu * t_1 = v0->f2;
v6 = t_1;
tn_arr * t_2 = v0->f0;
v7 = t_2;
uint8_t t_3 = f_begin_compute(v6, v1);
if ((!t_3)) {
return 0;
}
f__mark_graph_cloud(v0);
int64_t t_4 = (int64_t)29;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782226, t_4, v7->len);
int64_t t_5 = ((int64_t *)v7->p)[t_4];
if ((t_5 != INT64_C(-1))) {
int64_t t_6 = (int64_t)29;
int64_t t_7 = (int64_t)29;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782226, t_7, v7->len);
int64_t t_8 = ((int64_t *)v7->p)[t_7];
int64_t t_9 = f_fence_gpu(v6);
int64_t t_10 = t_9 > t_8 ? t_9 : t_8;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782226, t_6, v7->len);
((int64_t *)v7->p)[t_6] = t_10;
}
int64_t t_11 = (int64_t)70;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782227, t_11, v7->len);
int64_t t_12 = ((int64_t *)v7->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 16508782227, t_12, 4);
f_compute_buffer(v6, 0, ((int32_t)t_12));
int64_t t_13 = (int64_t)72;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782228, t_13, v7->len);
int64_t t_14 = ((int64_t *)v7->p)[t_13];
if (__builtin_expect((int32_t)t_14 != t_14, 0)) tn_panic(17, 16508782228, t_14, 4);
f_compute_buffer(v6, 1, ((int32_t)t_14));
int64_t t_15 = (int64_t)73;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782229, t_15, v7->len);
int64_t t_16 = ((int64_t *)v7->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 16508782229, t_16, 4);
f_compute_buffer(v6, 2, ((int32_t)t_16));
int64_t t_17 = (int64_t)63;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782230, t_17, v7->len);
int64_t t_18 = ((int64_t *)v7->p)[t_17];
if (__builtin_expect((int32_t)t_18 != t_18, 0)) tn_panic(17, 16508782230, t_18, 4);
f_compute_buffer(v6, 3, ((int32_t)t_18));
int64_t t_19 = (int64_t)16;
if (__builtin_expect((uint32_t)v3 != v3, 0)) tn_panic(17, 16508782231, v3, 5);
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782231, t_19, v2->len);
((uint32_t *)v2->p)[t_19] = v3;
int64_t t_20 = (int64_t)18;
if (__builtin_expect((uint32_t)v4 != v4, 0)) tn_panic(17, 16508782232, v4, 5);
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782232, t_20, v2->len);
((uint32_t *)v2->p)[t_20] = v4;
int64_t t_21 = (int64_t)19;
if (__builtin_expect((uint32_t)v5 != v5, 0)) tn_panic(17, 16508782233, v5, 5);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782233, t_21, v2->len);
((uint32_t *)v2->p)[t_21] = v5;
f_compute_words(v6, v2);
int64_t t_22 = (int64_t)17;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782235, t_22, v2->len);
int64_t t_23 = ((uint32_t *)v2->p)[t_22];
uint8_t t_24 = f_dispatch_gpu(v6, t_23, INT64_C(1));
uint8_t t_25 = f__end_step(v0, t_24);
return t_25;
}
static inline void f__four_graph_cloud(tn_arr * v0, int32_t v1, float v2, float v3, float v4, float v5) {
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782241, t_1, v0->len);
((float *)v0->p)[t_1] = v2;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_2), 0)) tn_panic(217, 16508782242, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782242, t_3, v0->len);
((float *)v0->p)[t_3] = v3;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_4), 0)) tn_panic(217, 16508782243, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782243, t_5, v0->len);
((float *)v0->p)[t_5] = v4;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_6), 0)) tn_panic(217, 16508782244, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782244, t_7, v0->len);
((float *)v0->p)[t_7] = v5;
}
static inline uint8_t f_show_graph_cloud(S_graph_cloud_Cloud * v0, tn_arr * v1, int32_t v2, uint8_t v3, int32_t v4) {
tn_arr * v5;
S_gpu_Gpu * v6;
uint8_t v7;
uint8_t v8;
tn_arr * v9;
int32_t v10;
int32_t v11;
int32_t v12;
uint8_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
tn_arr * t_1 = v0->f0;
v5 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v6 = t_2;
int64_t t_3 = (int64_t)12;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782251, t_3, v5->len);
int64_t t_4 = ((int64_t *)v5->p)[t_3];
uint8_t t_5 = (t_4 != INT64_C(0));
if (!t_5) {
int64_t t_6 = (int64_t)11;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782251, t_6, v5->len);
int64_t t_7 = ((int64_t *)v5->p)[t_6];
t_5 = (t_7 == INT64_C(0));
}
uint8_t t_8 = t_5;
if (!t_8) {
int64_t t_9 = (int64_t)10;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782251, t_9, v5->len);
int64_t t_10 = ((int64_t *)v5->p)[t_9];
t_8 = (t_10 == INT64_C(0));
}
if (t_8) {
return 0;
}
int64_t t_11 = (int64_t)80;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782252, t_11, v5->len);
int64_t t_12 = ((int64_t *)v5->p)[t_11];
v7 = (t_12 != INT64_C(0));
int64_t t_13 = (int64_t)81;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782253, t_13, v5->len);
int64_t t_14 = ((int64_t *)v5->p)[t_13];
uint8_t t_15 = (t_14 != INT64_C(0));
if (t_15) {
t_15 = (v4 == 0);
}
if (t_15) {
uint8_t t_16 = f__fail_graph_cloud(v0, INT64_C(18));
return t_16;
}
f__mark_graph_cloud(v0);
uint8_t t_17 = (!v7);
if (t_17) {
int64_t t_18 = (int64_t)6;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782255, t_18, v5->len);
int64_t t_19 = ((int64_t *)v5->p)[t_18];
uint8_t t_20 = (t_19 != INT64_C(0));
if (!t_20) {
int64_t t_21 = (int64_t)9;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782255, t_21, v5->len);
int64_t t_22 = ((int64_t *)v5->p)[t_21];
t_20 = (t_22 != INT64_C(0));
}
uint8_t t_23 = t_20;
if (!t_23) {
int64_t t_24 = (int64_t)7;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782255, t_24, v5->len);
int64_t t_25 = ((int64_t *)v5->p)[t_24];
t_23 = (t_25 != INT64_C(0));
}
t_17 = t_23;
}
v8 = t_17;
int32_t t_26;
uint8_t t_27 = v7;
switch (t_27) {
case INT64_C(1):
{
t_26 = (36 + 44);
break;
}
default: {
int32_t t_28;
uint8_t t_29 = v8;
switch (t_29) {
case INT64_C(1):
{
t_28 = (36 + (16 * 8));
break;
}
default: {
t_28 = 36;
break;
}
}
t_26 = t_28;
break;
}
}
tn_arr * t_30 = tn_del_arr_fill(t_26, &(float){ (0.0f) }, 4, 5157, 16508782256);
v9 = t_30;
int64_t l_31 = v9->len; void *d_31 = (void *)v9->p;
tn_arr *r_32 = v0->f27; int64_t l_32 = r_32 ? r_32->len : 0; void *d_32 = r_32 ? r_32->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 16, l_31) && tn_fits(INT64_C(0), 0, 16, l_32), 1), 1, 1.0)) {
for (v10 = 0; v10 < 16; v10++) {
int64_t t_33 = (int64_t)v10;
float t_34 = ((float *)d_32)[(int64_t)v10];
((float *)d_31)[t_33] = t_34;
}
} else {
for (v10 = 0; v10 < 16; v10++) {
int64_t t_35 = (int64_t)v10;
tn_arr * t_36 = v0->f27;
int64_t t_37 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 16508782257, t_37, t_36->len);
float t_38 = ((float *)t_36->p)[t_37];
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 16508782257, t_35, l_31);
((float *)d_31)[t_35] = t_38;
}

}

int64_t l_39 = v9->len; void *d_39 = (void *)v9->p;
int64_t l_40 = v1->len; void *d_40 = (void *)v1->p;
int64_t t_41 = 16;
int64_t t_42 = INT64_C(0) + t_41;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_42, 0, 4, l_39) && tn_fits(INT64_C(0), 0, 4, l_40), 1), 1, 1.0)) {
for (v11 = 0; v11 < 4; v11++) {
int64_t t_43 = ((int64_t)16 + (int64_t)v11);
float t_44 = ((float *)d_40)[(int64_t)v11];
((float *)d_39)[t_43] = t_44;
}
} else {
for (v11 = 0; v11 < 4; v11++) {
int64_t t_45 = ((int64_t)16 + (int64_t)v11);
int64_t t_46 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_40, 0)) tn_panic(1, 16508782258, t_46, l_40);
float t_47 = ((float *)d_40)[t_46];
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_39, 0)) tn_panic(1, 16508782258, t_45, l_39);
((float *)d_39)[t_45] = t_47;
}

}

int64_t l_48 = v9->len; void *d_48 = (void *)v9->p;
int64_t t_49 = 20;
int64_t t_50 = INT64_C(0) + t_49;
int64_t t_51 = 16;
int64_t t_52 = INT64_C(0) + t_51;
tn_arr *r_53 = v0->f27; int64_t l_53 = r_53 ? r_53->len : 0; void *d_53 = r_53 ? r_53->p : 0;
int64_t t_54 = 28;
int64_t t_55 = INT64_C(0) + t_54;
int64_t t_56 = 19;
int64_t t_57 = INT64_C(0) + t_56;
tn_arr *r_58 = v0->f27; int64_t l_58 = r_58 ? r_58->len : 0; void *d_58 = r_58 ? r_58->p : 0;
int64_t t_59 = 32;
int64_t t_60 = INT64_C(0) + t_59;
int64_t t_61 = 22;
int64_t t_62 = INT64_C(0) + t_61;
tn_arr *r_63 = v0->f27; int64_t l_63 = r_63 ? r_63->len : 0; void *d_63 = r_63 ? r_63->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_50, 0, 3, l_48) && tn_fits(t_52, 0, 3, l_53) && tn_fits(t_55, 0, 3, l_48) && tn_fits(t_57, 0, 3, l_58) && tn_fits(t_60, 0, 3, l_48) && tn_fits(t_62, 0, 3, l_63), 1), 1, 1.0)) {
for (v12 = 0; v12 < 3; v12++) {
int64_t t_64 = ((int64_t)20 + (int64_t)v12);
float t_65 = ((float *)d_53)[((int64_t)16 + (int64_t)v12)];
((float *)d_48)[t_64] = t_65;
int64_t t_66 = ((int64_t)28 + (int64_t)v12);
float t_67 = ((float *)d_58)[((int64_t)19 + (int64_t)v12)];
((float *)d_48)[t_66] = t_67;
int64_t t_68 = ((int64_t)32 + (int64_t)v12);
float t_69 = ((float *)d_63)[((int64_t)22 + (int64_t)v12)];
((float *)d_48)[t_68] = t_69;
}
} else {
for (v12 = 0; v12 < 3; v12++) {
int64_t t_70 = ((int64_t)20 + (int64_t)v12);
tn_arr * t_71 = v0->f27;
int64_t t_72 = ((int64_t)16 + (int64_t)v12);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 16508782260, t_72, t_71->len);
float t_73 = ((float *)t_71->p)[t_72];
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)l_48, 0)) tn_panic(1, 16508782260, t_70, l_48);
((float *)d_48)[t_70] = t_73;
int64_t t_74 = ((int64_t)28 + (int64_t)v12);
tn_arr * t_75 = v0->f27;
int64_t t_76 = ((int64_t)19 + (int64_t)v12);
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_75->len, 0)) tn_panic(1, 16508782261, t_76, t_75->len);
float t_77 = ((float *)t_75->p)[t_76];
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)l_48, 0)) tn_panic(1, 16508782261, t_74, l_48);
((float *)d_48)[t_74] = t_77;
int64_t t_78 = ((int64_t)32 + (int64_t)v12);
tn_arr * t_79 = v0->f27;
int64_t t_80 = ((int64_t)22 + (int64_t)v12);
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)t_79->len, 0)) tn_panic(1, 16508782262, t_80, t_79->len);
float t_81 = ((float *)t_79->p)[t_80];
if (__builtin_expect((uint64_t)t_78 >= (uint64_t)l_48, 0)) tn_panic(1, 16508782262, t_78, l_48);
((float *)d_48)[t_78] = t_81;
}

}

int64_t t_82 = (int64_t)23;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782264, t_82, v9->len);
((float *)v9->p)[t_82] = (1.0f);
int64_t t_83 = (int64_t)24;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782265, t_83, v9->len);
((float *)v9->p)[t_83] = (1.0f);
int64_t t_84 = (int64_t)79;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782266, t_84, v5->len);
int64_t t_85 = ((int64_t *)v5->p)[t_84];
v13 = (t_85 != INT64_C(0));
int64_t t_86 = (int64_t)78;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782267, t_86, v5->len);
int64_t t_87 = ((int64_t *)v5->p)[t_86];
if (__builtin_expect((int32_t)t_87 != t_87, 0)) tn_panic(17, 16508782267, t_87, 4);
f_set_pipeline(v6, ((int32_t)t_87));
if (v13) {
int64_t t_88 = (int64_t)14;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782269, t_88, v5->len);
int64_t t_89 = ((int64_t *)v5->p)[t_88];
if ((t_89 == INT64_C(0))) {
uint8_t t_90 = f__fail_graph_cloud(v0, INT64_C(19));
return t_90;
}
int64_t t_91 = (int64_t)29;
int64_t t_92 = (int64_t)29;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782270, t_92, v5->len);
int64_t t_93 = ((int64_t *)v5->p)[t_92];
int64_t t_94 = f_fence_gpu(v6);
int64_t t_95 = f__later_graph_cloud(t_93, t_94);
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782270, t_91, v5->len);
((int64_t *)v5->p)[t_91] = t_95;
}
int32_t t_96;
uint8_t t_97 = v13;
switch (t_97) {
case INT64_C(1):
{
t_96 = 73;
break;
}
default: {
t_96 = 70;
break;
}
}
int64_t t_98 = (int64_t)t_96;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782272, t_98, v5->len);
int64_t t_99 = ((int64_t *)v5->p)[t_98];
if (__builtin_expect((int32_t)t_99 != t_99, 0)) tn_panic(17, 16508782272, t_99, 4);
f_set_vertices(v6, ((int32_t)t_99), INT64_C(0));
int64_t t_100 = (int64_t)71;
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782273, t_100, v5->len);
int64_t t_101 = ((int64_t *)v5->p)[t_100];
if (__builtin_expect((int32_t)t_101 != t_101, 0)) tn_panic(17, 16508782273, t_101, 4);
f_set_indices(v6, ((int32_t)t_101), INT64_C(0));
int64_t t_102 = (int64_t)74;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782274, t_102, v5->len);
int64_t t_103 = ((int64_t *)v5->p)[t_102];
if (__builtin_expect((int32_t)t_103 != t_103, 0)) tn_panic(17, 16508782274, t_103, 4);
v14 = ((int32_t)t_103);
if (v7) {
f__volume_numbers(v0, v1, v9);
f_set_floats(v6, 0, v9);
int64_t t_104 = (int64_t)27;
int64_t t_105 = (int64_t)27;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782278, t_105, v5->len);
int64_t t_106 = ((int64_t *)v5->p)[t_105];
int64_t t_107 = f_fence_gpu(v6);
int64_t t_108 = f__later_graph_cloud(t_106, t_107);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782278, t_104, v5->len);
((int64_t *)v5->p)[t_104] = t_108;
int64_t t_109 = (int64_t)75;
if (__builtin_expect((uint64_t)t_109 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782279, t_109, v5->len);
int64_t t_110 = ((int64_t *)v5->p)[t_109];
if (__builtin_expect((int32_t)t_110 != t_110, 0)) tn_panic(17, 16508782279, t_110, 4);
f_set_texture(v6, 0, ((int32_t)t_110));
int32_t t_111;
int64_t t_112 = (int64_t)81;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782280, t_112, v5->len);
int64_t t_113 = ((int64_t *)v5->p)[t_112];
uint8_t t_114 = (t_113 != INT64_C(0));
switch (t_114) {
case INT64_C(1):
{
t_111 = v4;
break;
}
default: {
t_111 = v14;
break;
}
}
f_set_texture(v6, 1, t_111);
int32_t t_115;
int64_t t_116 = (int64_t)76;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782281, t_116, v5->len);
int64_t t_117 = ((int64_t *)v5->p)[t_116];
uint8_t t_118 = (t_117 != INT64_C(0));
switch (t_118) {
case INT64_C(1):
{
int64_t t_119 = (int64_t)76;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782281, t_119, v5->len);
int64_t t_120 = ((int64_t *)v5->p)[t_119];
if (__builtin_expect((int32_t)t_120 != t_120, 0)) tn_panic(17, 16508782281, t_120, 4);
t_115 = ((int32_t)t_120);
break;
}
default: {
t_115 = v14;
break;
}
}
f_set_texture(v6, 2, t_115);
} else {
if (v8) {
int64_t t_121 = (int64_t)27;
float t_122;
uint8_t t_123 = v3;
switch (t_123) {
case INT64_C(1):
{
t_122 = (-1.0f);
break;
}
default: {
t_122 = ((float)v2);
break;
}
}
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v9->len, 0)) tn_panic(1, 16508782285, t_121, v9->len);
((float *)v9->p)[t_121] = t_122;
int32_t t_124 = (16 * 8);
int64_t l_125 = v9->len; void *d_125 = (void *)v9->p;
int64_t l_126 = v1->len; void *d_126 = (void *)v1->p;
int64_t t_127 = 36;
int64_t t_128 = INT64_C(0) + t_127;
int64_t t_129 = 8;
int64_t t_130 = INT64_C(0) + t_129;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_128, 0, t_124, l_125) && tn_fits(t_130, 0, t_124, l_126), 1), 1, 1.0)) {
for (v15 = 0; v15 < t_124; v15++) {
int64_t t_131 = ((int64_t)36 + (int64_t)v15);
float t_132 = ((float *)d_126)[((int64_t)8 + (int64_t)v15)];
((float *)d_125)[t_131] = t_132;
}
} else {
for (v15 = 0; v15 < t_124; v15++) {
int64_t t_133 = ((int64_t)36 + (int64_t)v15);
int64_t t_134 = ((int64_t)8 + (int64_t)v15);
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)l_126, 0)) tn_panic(1, 16508782286, t_134, l_126);
float t_135 = ((float *)d_126)[t_134];
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)l_125, 0)) tn_panic(1, 16508782286, t_133, l_125);
((float *)d_125)[t_133] = t_135;
}

}

if (v3) {
int64_t l_136 = v9->len; void *d_136 = (void *)v9->p;
int64_t l_137 = v1->len; void *d_137 = (void *)v1->p;
int64_t t_138 = 36;
int64_t t_139 = 16;
int64_t t_140 = 4;
int64_t t_141 = t_139 * t_140;
int64_t t_142 = t_138 + t_141;
int64_t t_143 = INT64_C(0) + t_142;
int64_t t_144 = 4;
int64_t t_145 = INT64_C(0) + t_144;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_143, 0, 4, l_136) && tn_fits(t_145, 0, 4, l_137), 1), 1, 1.0)) {
for (v16 = 0; v16 < 4; v16++) {
int64_t t_146 = (((int64_t)36 + ((int64_t)16 * (int64_t)4)) + (int64_t)v16);
float t_147 = ((float *)d_137)[((int64_t)4 + (int64_t)v16)];
((float *)d_136)[t_146] = t_147;
}
} else {
for (v16 = 0; v16 < 4; v16++) {
int64_t t_148 = (((int64_t)36 + ((int64_t)16 * (int64_t)4)) + (int64_t)v16);
int64_t t_149 = ((int64_t)4 + (int64_t)v16);
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)l_137, 0)) tn_panic(1, 16508782288, t_149, l_137);
float t_150 = ((float *)d_137)[t_149];
if (__builtin_expect((uint64_t)t_148 >= (uint64_t)l_136, 0)) tn_panic(1, 16508782288, t_148, l_136);
((float *)d_136)[t_148] = t_150;
}

}

}
}
f_set_floats(v6, 0, v9);
f_set_texture(v6, 0, v14);
int64_t t_151 = (int64_t)7;
if (__builtin_expect((uint64_t)t_151 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782294, t_151, v5->len);
int64_t t_152 = ((int64_t *)v5->p)[t_151];
if ((t_152 != INT64_C(0))) {
{
for (v17 = 1; v17 < 5; v17++) {
f_set_texture(v6, v17, v14);
}

}

}
}
int64_t t_153 = (int64_t)5;
if (__builtin_expect((uint64_t)t_153 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782298, t_153, v5->len);
int64_t t_154 = ((int64_t *)v5->p)[t_153];
if ((t_154 != INT64_C(0))) {
int64_t t_155 = (int64_t)63;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782300, t_155, v5->len);
int64_t t_156 = ((int64_t *)v5->p)[t_155];
if (__builtin_expect((int32_t)t_156 != t_156, 0)) tn_panic(17, 16508782300, t_156, 4);
uint8_t t_157 = f_draw_gpu(v6, ((int32_t)t_156), INT64_C(0));
if ((!t_157)) {
uint8_t t_158 = f__fail_graph_cloud(v0, INT64_C(20));
return t_158;
}
tn_arr * t_159 = v0->f1;
int64_t t_160 = (int64_t)33;
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)t_159->len, 0)) tn_panic(1, 16508782301, t_160, t_159->len);
int64_t t_161 = ((int64_t *)t_159->p)[t_160];
((int64_t *)t_159->p)[t_160] = (t_161 + INT64_C(1));
} else {
int64_t t_162 = (int64_t)6;
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782302, t_162, v5->len);
int64_t t_163 = ((int64_t *)v5->p)[t_162];
if ((t_163 != INT64_C(0))) {
int64_t t_164 = (int64_t)10;
if (__builtin_expect((uint64_t)t_164 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782302, t_164, v5->len);
int64_t t_165 = ((int64_t *)v5->p)[t_164];
f_draw_indexed(v6, INT64_C(6), INT64_C(0), INT64_C(0), t_165);
} else {
int64_t t_166 = (int64_t)10;
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782302, t_166, v5->len);
int64_t t_167 = ((int64_t *)v5->p)[t_166];
f_draw_indexed(v6, (t_167 * INT64_C(6)), INT64_C(0), INT64_C(0), INT64_C(1));
}
}
tn_arr * t_168 = v0->f1;
int64_t t_169 = (int64_t)3;
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)t_168->len, 0)) tn_panic(1, 16508782303, t_169, t_168->len);
((int64_t *)t_168->p)[t_169] = INT64_C(1);
return 1;
}
static inline uint8_t f__is_behind(S_graph_cloud_Cloud * v0, int32_t v1) {
uint8_t v2;
S_gpu_draw_TextureInfo v3;
S_mat4 v4;
S_mat4 v5;
int32_t v6;
int32_t v7;
float v8;
v2 = 0;
tn_arr * t_1 = v0->f0;
int64_t t_2 = (int64_t)42;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 16508782310, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
uint8_t t_4 = (t_3 != INT64_C(0));
if (t_4) {
tn_arr * t_5 = v0->f0;
int64_t t_6 = (int64_t)81;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 16508782310, t_6, t_5->len);
int64_t t_7 = ((int64_t *)t_5->p)[t_6];
t_4 = (t_7 != INT64_C(0));
}
uint8_t t_8 = t_4;
if (t_8) {
t_8 = (v1 != 0);
}
if (t_8) {
S_gpu_Gpu * t_9 = v0->f2;
E_5baa3b28 t_10 = f_texture_info(t_9, v1);
E_5baa3b28 t_11 = t_10;
switch (t_11.tag) {
case INT64_C(0):
{
v3 = t_11.v0_0;
int32_t t_12 = v3.f2;
uint8_t t_13 = (t_12 == 2);
if (t_13) {
int32_t t_14 = v3.f0;
tn_arr * t_15 = v0->f27;
int64_t t_16 = (int64_t)25;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 16508782311, t_16, t_15->len);
float t_17 = ((float *)t_15->p)[t_16];
t_13 = (((float)t_14) == t_17);
}
uint8_t t_18 = t_13;
if (t_18) {
int32_t t_19 = v3.f1;
tn_arr * t_20 = v0->f27;
int64_t t_21 = ((int64_t)25 + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 16508782311, t_21, t_20->len);
float t_22 = ((float *)t_20->p)[t_21];
t_18 = (((float)t_19) == t_22);
}
v2 = t_18;
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
}
if ((!v2)) {
uint8_t t_23 = f__fail_graph_cloud(v0, INT64_C(36));
return t_23;
}
tn_arr * t_24 = v0->f27;
S_vec4 t_25 = f__column_graph_cloud(t_24, 0);
tn_arr * t_26 = v0->f27;
S_vec4 t_27 = f__column_graph_cloud(t_26, 1);
tn_arr * t_28 = v0->f27;
S_vec4 t_29 = f__column_graph_cloud(t_28, 2);
tn_arr * t_30 = v0->f27;
S_vec4 t_31 = f__column_graph_cloud(t_30, 3);
S_mat4 t_32 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_25, t_27, t_29, t_31);
v4 = t_32;
S_mat4 t_33 = f_inverse_model_draft(v4);
S_mat4 t_34 = f_shader_mul_mat4_mat4(v4, t_33);
v5 = t_34;
{
for (v6 = 0; v6 < 4; v6++) {
{
for (v7 = 0; v7 < 4; v7++) {
static const struct { int32_t len; char d[5]; } s_35 = { 4, { 0,1,2,3,0 } };
int64_t t_36 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)((tn_str *)&s_35)->len, 0)) tn_panic(1, 16508782318, t_36, ((tn_str *)&s_35)->len);
int32_t t_37 = (uint8_t)((tn_str *)&s_35)->d[t_36];
S_vec4 t_38 = f_shader_at_mat4(v5, t_37);
static const struct { int32_t len; char d[5]; } s_39 = { 4, { 0,1,2,3,0 } };
int64_t t_40 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)((tn_str *)&s_39)->len, 0)) tn_panic(1, 16508782318, t_40, ((tn_str *)&s_39)->len);
int32_t t_41 = (uint8_t)((tn_str *)&s_39)->d[t_40];
float t_42 = f_shader_at_vec4(t_38, t_41);
v8 = t_42;
uint8_t t_43 = f__finite_graph_cloud(v8);
uint8_t t_44 = (!t_43);
if (!t_44) {
float t_45;
uint8_t t_46 = (v7 == v6);
switch (t_46) {
case INT64_C(1):
{
t_45 = (1.0f);
break;
}
default: {
t_45 = (0.0f);
break;
}
}
float t_47 = (v8 - t_45);
float t_48 = fabsf(t_47);
t_44 = (t_48 > (0.02f));
}
if (t_44) {
uint8_t t_49 = f__fail_graph_cloud(v0, INT64_C(37));
return t_49;
}
}

}

}

}

return 1;
}
static void f__volume_numbers(S_graph_cloud_Cloud * v0, tn_arr * v1, tn_arr * v2) {
S_gpu_Gpu * v3;
tn_arr * v4;
int32_t v5;
int32_t v6;
S_mat4 v7;
int32_t v8;
int32_t v9;
int32_t v10;
S_gpu_Gpu * t_1 = v0->f2;
v3 = t_1;
tn_arr * t_2 = v0->f6;
v4 = t_2;
v5 = 20;
int64_t t_3 = ((int64_t)v5 + (int64_t)0);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782329, t_3, v4->len);
float t_4 = ((float *)v4->p)[t_3];
int64_t t_5 = ((int64_t)v5 + (int64_t)1);
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782329, t_5, v4->len);
float t_6 = ((float *)v4->p)[t_5];
int64_t t_7 = ((int64_t)v5 + (int64_t)2);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782329, t_7, v4->len);
float t_8 = ((float *)v4->p)[t_7];
int64_t t_9 = ((int64_t)v5 + (int64_t)3);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782329, t_9, v4->len);
float t_10 = ((float *)v4->p)[t_9];
f__four_graph_cloud(v2, 24, t_4, t_6, t_8, t_10);
int64_t l_11 = v2->len; void *d_11 = (void *)v2->p;
int64_t l_12 = v4->len; void *d_12 = (void *)v4->p;
int64_t t_13 = 28;
int64_t t_14 = INT64_C(0) + t_13;
int64_t t_15 = v5;
int64_t t_16 = 4;
int64_t t_17 = t_15 + t_16;
int64_t t_18 = INT64_C(0) + t_17;
int64_t t_19 = 32;
int64_t t_20 = INT64_C(0) + t_19;
int64_t t_21 = v5;
int64_t t_22 = 7;
int64_t t_23 = t_21 + t_22;
int64_t t_24 = INT64_C(0) + t_23;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_14, 0, 3, l_11) && tn_fits(t_18, 0, 3, l_12) && tn_fits(t_20, 0, 3, l_11) && tn_fits(t_24, 0, 3, l_12), 1), 1, 1.0)) {
for (v6 = 0; v6 < 3; v6++) {
int64_t t_25 = ((int64_t)28 + (int64_t)v6);
float t_26 = ((float *)d_12)[(((int64_t)v5 + (int64_t)4) + (int64_t)v6)];
((float *)d_11)[t_25] = t_26;
int64_t t_27 = ((int64_t)32 + (int64_t)v6);
float t_28 = ((float *)d_12)[(((int64_t)v5 + (int64_t)7) + (int64_t)v6)];
((float *)d_11)[t_27] = t_28;
}
} else {
for (v6 = 0; v6 < 3; v6++) {
int64_t t_29 = ((int64_t)28 + (int64_t)v6);
int64_t t_30 = (((int64_t)v5 + (int64_t)4) + (int64_t)v6);
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)l_12, 0)) tn_panic(1, 16508782331, t_30, l_12);
float t_31 = ((float *)d_12)[t_30];
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_11, 0)) tn_panic(1, 16508782331, t_29, l_11);
((float *)d_11)[t_29] = t_31;
int64_t t_32 = ((int64_t)32 + (int64_t)v6);
int64_t t_33 = (((int64_t)v5 + (int64_t)7) + (int64_t)v6);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_12, 0)) tn_panic(1, 16508782332, t_33, l_12);
float t_34 = ((float *)d_12)[t_33];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_11, 0)) tn_panic(1, 16508782332, t_32, l_11);
((float *)d_11)[t_32] = t_34;
}

}

tn_arr * t_35 = v0->f6;
int64_t t_36 = (int64_t)19;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_35->len, 0)) tn_panic(1, 16508782334, t_36, t_35->len);
float t_37 = ((float *)t_35->p)[t_36];
if ((t_37 != (0.0f))) {
int64_t t_38 = (int64_t)31;
tn_arr * t_39 = v0->f6;
int64_t t_40 = (int64_t)19;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_39->len, 0)) tn_panic(1, 16508782335, t_40, t_39->len);
float t_41 = ((float *)t_39->p)[t_40];
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782335, t_38, v2->len);
((float *)v2->p)[t_38] = t_41;
int64_t t_42 = (int64_t)23;
tn_arr * t_43 = v0->f6;
int64_t t_44 = (int64_t)18;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 16508782336, t_44, t_43->len);
float t_45 = ((float *)t_43->p)[t_44];
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782336, t_42, v2->len);
((float *)v2->p)[t_42] = t_45;
}
tn_arr * t_46 = v0->f29;
int64_t t_47 = (int64_t)0;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)t_46->len, 0)) tn_panic(1, 16508782338, t_47, t_46->len);
float t_48 = ((float *)t_46->p)[t_47];
tn_arr * t_49 = v0->f29;
int64_t t_50 = (int64_t)1;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)t_49->len, 0)) tn_panic(1, 16508782338, t_50, t_49->len);
float t_51 = ((float *)t_49->p)[t_50];
tn_arr * t_52 = v0->f29;
int64_t t_53 = (int64_t)2;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)t_52->len, 0)) tn_panic(1, 16508782338, t_53, t_52->len);
float t_54 = ((float *)t_52->p)[t_53];
int64_t t_55 = ((int64_t)v5 + (int64_t)20);
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782338, t_55, v4->len);
float t_56 = ((float *)v4->p)[t_55];
f__four_graph_cloud(v2, 36, t_48, t_51, t_54, t_56);
tn_arr * t_57 = v0->f29;
int64_t t_58 = (int64_t)3;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)t_57->len, 0)) tn_panic(1, 16508782339, t_58, t_57->len);
float t_59 = ((float *)t_57->p)[t_58];
tn_arr * t_60 = v0->f29;
int64_t t_61 = (int64_t)4;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_60->len, 0)) tn_panic(1, 16508782339, t_61, t_60->len);
float t_62 = ((float *)t_60->p)[t_61];
tn_arr * t_63 = v0->f29;
int64_t t_64 = (int64_t)5;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 16508782339, t_64, t_63->len);
float t_65 = ((float *)t_63->p)[t_64];
int64_t t_66 = ((int64_t)v5 + (int64_t)19);
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782339, t_66, v4->len);
float t_67 = ((float *)v4->p)[t_66];
f__four_graph_cloud(v2, (36 + 4), t_59, t_62, t_65, t_67);
int64_t t_68 = ((int64_t)v5 + (int64_t)16);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782340, t_68, v4->len);
float t_69 = ((float *)v4->p)[t_68];
int64_t t_70 = ((int64_t)v5 + (int64_t)17);
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782340, t_70, v4->len);
float t_71 = ((float *)v4->p)[t_70];
int64_t t_72 = ((int64_t)v5 + (int64_t)18);
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782340, t_72, v4->len);
float t_73 = ((float *)v4->p)[t_72];
float t_74;
int64_t t_75 = ((int64_t)v5 + (int64_t)15);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782340, t_75, v4->len);
float t_76 = ((float *)v4->p)[t_75];
uint8_t t_77 = (t_76 != (0.0f));
switch (t_77) {
case INT64_C(1):
{
t_74 = (1.0f);
break;
}
default: {
t_74 = (0.0f);
break;
}
}
f__four_graph_cloud(v2, (36 + 8), t_69, t_71, t_73, t_74);
tn_arr * t_78 = v0->f27;
S_vec4 t_79 = f__column_graph_cloud(t_78, 0);
tn_arr * t_80 = v0->f27;
S_vec4 t_81 = f__column_graph_cloud(t_80, 1);
tn_arr * t_82 = v0->f27;
S_vec4 t_83 = f__column_graph_cloud(t_82, 2);
tn_arr * t_84 = v0->f27;
S_vec4 t_85 = f__column_graph_cloud(t_84, 3);
S_mat4 t_86 = f_shader_new_mat4_vec4_vec4_vec4_vec4(t_79, t_81, t_83, t_85);
S_mat4 t_87 = f_inverse_model_draft(t_86);
v7 = t_87;
int64_t l_88 = v2->len; void *d_88 = (void *)v2->p;
{
for (v8 = 0; v8 < 4; v8++) {
int64_t t_89 = 36;
int64_t t_90 = 12;
int64_t t_91 = t_89 + t_90;
int64_t t_92 = v8;
int64_t t_93 = 4;
int64_t t_94 = t_92 * t_93;
int64_t t_95 = t_91 + t_94;
int64_t t_96 = INT64_C(0) + t_95;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_96, 0, 4, l_88), 1), 1, 1.0)) {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_97 = ((((int64_t)36 + (int64_t)12) + ((int64_t)v8 * (int64_t)4)) + (int64_t)v9);
static const struct { int32_t len; char d[5]; } s_98 = { 4, { 0,1,2,3,0 } };
int64_t t_99 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)((tn_str *)&s_98)->len, 0)) tn_panic(1, 16508782343, t_99, ((tn_str *)&s_98)->len);
int32_t t_100 = (uint8_t)((tn_str *)&s_98)->d[t_99];
S_vec4 t_101 = f_shader_at_mat4(v7, t_100);
static const struct { int32_t len; char d[5]; } s_102 = { 4, { 0,1,2,3,0 } };
int64_t t_103 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)((tn_str *)&s_102)->len, 0)) tn_panic(1, 16508782343, t_103, ((tn_str *)&s_102)->len);
int32_t t_104 = (uint8_t)((tn_str *)&s_102)->d[t_103];
float t_105 = f_shader_at_vec4(t_101, t_104);
((float *)d_88)[t_97] = t_105;
}
} else {
for (v9 = 0; v9 < 4; v9++) {
int64_t t_106 = ((((int64_t)36 + (int64_t)12) + ((int64_t)v8 * (int64_t)4)) + (int64_t)v9);
static const struct { int32_t len; char d[5]; } s_107 = { 4, { 0,1,2,3,0 } };
int64_t t_108 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)((tn_str *)&s_107)->len, 0)) tn_panic(1, 16508782343, t_108, ((tn_str *)&s_107)->len);
int32_t t_109 = (uint8_t)((tn_str *)&s_107)->d[t_108];
S_vec4 t_110 = f_shader_at_mat4(v7, t_109);
static const struct { int32_t len; char d[5]; } s_111 = { 4, { 0,1,2,3,0 } };
int64_t t_112 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)((tn_str *)&s_111)->len, 0)) tn_panic(1, 16508782343, t_112, ((tn_str *)&s_111)->len);
int32_t t_113 = (uint8_t)((tn_str *)&s_111)->d[t_112];
float t_114 = f_shader_at_vec4(t_110, t_113);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)l_88, 0)) tn_panic(1, 16508782343, t_106, l_88);
((float *)d_88)[t_106] = t_114;
}

}

}

}

tn_arr * t_115 = v0->f27;
int64_t t_116 = (int64_t)25;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)t_115->len, 0)) tn_panic(1, 16508782345, t_116, t_115->len);
float t_117 = ((float *)t_115->p)[t_116];
tn_arr * t_118 = v0->f27;
int64_t t_119 = ((int64_t)25 + (int64_t)1);
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)t_118->len, 0)) tn_panic(1, 16508782345, t_119, t_118->len);
float t_120 = ((float *)t_118->p)[t_119];
float t_121;
int64_t t_122 = f_fact_gpu(v3, 1);
uint8_t t_123 = (t_122 != INT64_C(0));
switch (t_123) {
case INT64_C(1):
{
t_121 = (1.0f);
break;
}
default: {
t_121 = (2.0f);
break;
}
}
float t_124;
int64_t t_125 = f_fact_gpu(v3, 2);
uint8_t t_126 = (t_125 != INT64_C(0));
switch (t_126) {
case INT64_C(1):
{
t_124 = (1.0f);
break;
}
default: {
t_124 = (0.0f);
break;
}
}
f__four_graph_cloud(v2, (36 + 28), t_117, t_120, t_121, t_124);
float t_127;
int64_t t_128 = ((int64_t)v5 + (int64_t)10);
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782346, t_128, v4->len);
float t_129 = ((float *)v4->p)[t_128];
uint8_t t_130 = (t_129 != (0.0f));
switch (t_130) {
case INT64_C(1):
{
t_127 = (1.0f);
break;
}
default: {
t_127 = (0.0f);
break;
}
}
int64_t t_131 = ((int64_t)v5 + (int64_t)11);
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782346, t_131, v4->len);
float t_132 = ((float *)v4->p)[t_131];
int64_t t_133 = ((int64_t)v5 + (int64_t)12);
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782346, t_133, v4->len);
float t_134 = ((float *)v4->p)[t_133];
int64_t t_135 = ((int64_t)v5 + (int64_t)13);
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)v4->len, 0)) tn_panic(1, 16508782346, t_135, v4->len);
float t_136 = ((float *)v4->p)[t_135];
f__four_graph_cloud(v2, (36 + 32), t_127, t_132, t_134, t_136);
int64_t l_137 = v2->len; void *d_137 = (void *)v2->p;
int64_t l_138 = v1->len; void *d_138 = (void *)v1->p;
int64_t t_139 = 36;
int64_t t_140 = 36;
int64_t t_141 = t_139 + t_140;
int64_t t_142 = INT64_C(0) + t_141;
tn_arr *r_143 = v0->f30; int64_t l_143 = r_143 ? r_143->len : 0; void *d_143 = r_143 ? r_143->p : 0;
int64_t t_144 = 36;
int64_t t_145 = 40;
int64_t t_146 = t_144 + t_145;
int64_t t_147 = INT64_C(0) + t_146;
int64_t t_148 = 4;
int64_t t_149 = INT64_C(0) + t_148;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_142, 0, 4, l_137) && tn_fits(INT64_C(0), 0, 4, l_143) && tn_fits(t_147, 0, 4, l_137) && tn_fits(t_149, 0, 4, l_138), 1), 1, 1.0)) {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_150 = (((int64_t)36 + (int64_t)36) + (int64_t)v10);
float t_151 = ((float *)d_143)[(int64_t)v10];
((float *)d_137)[t_150] = t_151;
int64_t t_152 = (((int64_t)36 + (int64_t)40) + (int64_t)v10);
float t_153 = ((float *)d_138)[((int64_t)4 + (int64_t)v10)];
((float *)d_137)[t_152] = t_153;
}
} else {
for (v10 = 0; v10 < 4; v10++) {
int64_t t_154 = (((int64_t)36 + (int64_t)36) + (int64_t)v10);
tn_arr * t_155 = v0->f30;
int64_t t_156 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_156 >= (uint64_t)t_155->len, 0)) tn_panic(1, 16508782348, t_156, t_155->len);
float t_157 = ((float *)t_155->p)[t_156];
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)l_137, 0)) tn_panic(1, 16508782348, t_154, l_137);
((float *)d_137)[t_154] = t_157;
int64_t t_158 = (((int64_t)36 + (int64_t)40) + (int64_t)v10);
int64_t t_159 = ((int64_t)4 + (int64_t)v10);
if (__builtin_expect((uint64_t)t_159 >= (uint64_t)l_138, 0)) tn_panic(1, 16508782349, t_159, l_138);
float t_160 = ((float *)d_138)[t_159];
if (__builtin_expect((uint64_t)t_158 >= (uint64_t)l_137, 0)) tn_panic(1, 16508782349, t_158, l_137);
((float *)d_137)[t_158] = t_160;
}

}

}
static inline S_vec4 f__column_graph_cloud(tn_arr * v0, int32_t v1) {
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_1), 0)) tn_panic(217, 16508782353, 0, 0);
int64_t t_2 = (int64_t)t_1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782353, t_2, v0->len);
float t_3 = ((float *)v0->p)[t_2];
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_4), 0)) tn_panic(217, 16508782353, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(t_4, 1, &t_5), 0)) tn_panic(217, 16508782353, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782353, t_6, v0->len);
float t_7 = ((float *)v0->p)[t_6];
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_8), 0)) tn_panic(217, 16508782353, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 2, &t_9), 0)) tn_panic(217, 16508782353, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782353, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v1, 4, &t_12), 0)) tn_panic(217, 16508782353, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, 3, &t_13), 0)) tn_panic(217, 16508782353, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782353, t_14, v0->len);
float t_15 = ((float *)v0->p)[t_14];
S_vec4 t_16 = f_shader_new_vec4_float_float_float_float(t_3, t_7, t_11, t_15);
return t_16;
}
static inline uint8_t f_audit_graph_cloud(S_graph_cloud_Cloud * v0, void * v1) {
tn_arr * v2;
S_gpu_Gpu * v3;
int64_t v4;
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
int64_t v8;
uint8_t v9;
tn_arr * v10;
tn_arr * v11;
tn_arr * v12;
int32_t v13;
int32_t v14;
tn_arr * v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v3 = t_2;
int64_t t_3 = (int64_t)3;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782363, t_3, v2->len);
int64_t t_4 = ((int64_t *)v2->p)[t_3];
uint8_t t_5 = (t_4 == INT64_C(0));
if (!t_5) {
uint8_t t_6 = f_healthy_gpu(v3);
t_5 = (!t_6);
}
uint8_t t_7 = t_5;
if (!t_7) {
int64_t t_8 = (int64_t)12;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782363, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
t_7 = (t_9 != INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)13;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782363, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
t_10 = (t_12 != INT64_C(0));
}
uint8_t t_13 = t_10;
if (!t_13) {
uint8_t t_14 = f_can_update_shared(v3);
t_13 = (!t_14);
}
if (t_13) {
return 0;
}
int64_t t_15 = (int64_t)1;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782364, t_15, v2->len);
int64_t t_16 = ((int64_t *)v2->p)[t_15];
v4 = t_16;
tn_arr * t_17 = tn_arr_fill(8, &(uint32_t){ INT64_C(0) }, 4, 16508782365);
v5 = t_17;
tn_arr * t_18 = tn_arr_fill(5, &(uint32_t){ INT64_C(0) }, 4, 16508782366);
v6 = t_18;
tn_arr * t_19 = tn_arr_fill(1, &(uint32_t){ INT64_C(0) }, 4, 16508782367);
v7 = t_19;
int64_t t_20 = (int64_t)62;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782368, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
if (__builtin_expect((int32_t)t_21 != t_21, 0)) tn_panic(17, 16508782368, t_21, 4);
uint8_t t_22 = f_now_gpu(v3, ((int32_t)t_21), v5);
uint8_t t_23 = (!t_22);
if (!t_23) {
int64_t t_24 = (int64_t)63;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782368, t_24, v2->len);
int64_t t_25 = ((int64_t *)v2->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 16508782368, t_25, 4);
uint8_t t_26 = f_now_gpu(v3, ((int32_t)t_25), v6);
t_23 = (!t_26);
}
uint8_t t_27 = t_23;
if (!t_27) {
int64_t t_28 = (int64_t)68;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782368, t_28, v2->len);
int64_t t_29 = ((int64_t *)v2->p)[t_28];
if (__builtin_expect((int32_t)t_29 != t_29, 0)) tn_panic(17, 16508782368, t_29, 4);
uint8_t t_30 = f_now_gpu(v3, ((int32_t)t_29), v7);
t_27 = (!t_30);
}
uint8_t t_31 = t_27;
if (!t_31) {
uint8_t t_32 = f_is_split(v5, v4);
t_31 = (!t_32);
}
if (t_31) {
return 0;
}
int64_t t_33 = (int64_t)6;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782369, t_33, v5->len);
int64_t t_34 = ((uint32_t *)v5->p)[t_33];
v8 = ((int64_t)t_34);
int64_t t_35 = (int64_t)6;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782370, t_35, v2->len);
int64_t t_36 = ((int64_t *)v2->p)[t_35];
v9 = (t_36 != INT64_C(0));
int64_t t_37 = (int64_t)15;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782372, t_37, v2->len);
int64_t t_38 = ((int64_t *)v2->p)[t_37];
uint8_t t_39 = (t_38 != INT64_C(0));
if (t_39) {
int64_t t_40 = (int64_t)0;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782372, t_40, v6->len);
int64_t t_41 = ((uint32_t *)v6->p)[t_40];
int64_t t_42;
uint8_t t_43 = v9;
switch (t_43) {
case INT64_C(1):
{
t_42 = INT64_C(6);
break;
}
default: {
t_42 = (v8 * INT64_C(6));
break;
}
}
uint8_t t_44 = (((int64_t)t_41) != t_42);
if (!t_44) {
int64_t t_45 = (int64_t)1;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782372, t_45, v6->len);
int64_t t_46 = ((uint32_t *)v6->p)[t_45];
int64_t t_47;
uint8_t t_48 = v9;
switch (t_48) {
case INT64_C(1):
{
t_47 = v8;
break;
}
default: {
t_47 = INT64_C(1);
break;
}
}
t_44 = (((int64_t)t_46) != t_47);
}
uint8_t t_49 = t_44;
if (!t_49) {
int64_t t_50 = (int64_t)2;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782372, t_50, v6->len);
int64_t t_51 = ((uint32_t *)v6->p)[t_50];
t_49 = (t_51 != INT64_C(0));
}
uint8_t t_52 = t_49;
if (!t_52) {
int64_t t_53 = (int64_t)3;
if (__builtin_expect((uint64_t)t_53 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782372, t_53, v6->len);
int64_t t_54 = ((uint32_t *)v6->p)[t_53];
t_52 = (t_54 != INT64_C(0));
}
uint8_t t_55 = t_52;
if (!t_55) {
int64_t t_56 = (int64_t)4;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782372, t_56, v6->len);
int64_t t_57 = ((uint32_t *)v6->p)[t_56];
t_55 = (t_57 != INT64_C(0));
}
t_39 = t_55;
}
if (t_39) {
return 0;
}
int64_t t_58 = (int64_t)0;
if (__builtin_expect((uint64_t)t_58 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782373, t_58, v5->len);
int64_t t_59 = ((uint32_t *)v5->p)[t_58];
if (__builtin_expect((int32_t)t_59 != t_59, 0)) tn_panic(17, 16508782373, t_59, 4);
tn_arr * t_60 = tn_arr_fill(((int32_t)t_59), &(uint32_t){ INT64_C(0) }, 4, 16508782373);
v10 = t_60;
int64_t t_61 = (int64_t)1;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782374, t_61, v5->len);
int64_t t_62 = ((uint32_t *)v5->p)[t_61];
if (__builtin_expect((int32_t)t_62 != t_62, 0)) tn_panic(17, 16508782374, t_62, 4);
tn_arr * t_63 = tn_arr_fill(((int32_t)t_62), &(uint32_t){ INT64_C(0) }, 4, 16508782374);
v11 = t_63;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782375, v4, 4);
int32_t t_64; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v4), 2, &t_64), 0)) tn_panic(217, 16508782375, 0, 0);
tn_arr * t_65 = tn_arr_fill(t_64, &(uint32_t){ INT64_C(0) }, 4, 16508782375);
v12 = t_65;
int32_t t_66 = v10->len;
uint8_t t_67 = (t_66 > 0);
if (t_67) {
int64_t t_68 = (int64_t)57;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782376, t_68, v2->len);
int64_t t_69 = ((int64_t *)v2->p)[t_68];
if (__builtin_expect((int32_t)t_69 != t_69, 0)) tn_panic(17, 16508782376, t_69, 4);
uint8_t t_70 = f_now_gpu(v3, ((int32_t)t_69), v10);
t_67 = (!t_70);
}
uint8_t t_71 = t_67;
if (!t_71) {
int32_t t_72 = v11->len;
uint8_t t_73 = (t_72 > 0);
if (t_73) {
int64_t t_74 = (int64_t)61;
if (__builtin_expect((uint64_t)t_74 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782376, t_74, v2->len);
int64_t t_75 = ((int64_t *)v2->p)[t_74];
if (__builtin_expect((int32_t)t_75 != t_75, 0)) tn_panic(17, 16508782376, t_75, 4);
uint8_t t_76 = f_now_gpu(v3, ((int32_t)t_75), v11);
t_73 = (!t_76);
}
t_71 = t_73;
}
uint8_t t_77 = t_71;
if (!t_77) {
int32_t t_78 = v10->len;
uint8_t t_79 = (t_78 > 0);
if (t_79) {
int64_t t_80 = (int64_t)56;
if (__builtin_expect((uint64_t)t_80 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782376, t_80, v2->len);
int64_t t_81 = ((int64_t *)v2->p)[t_80];
if (__builtin_expect((int32_t)t_81 != t_81, 0)) tn_panic(17, 16508782376, t_81, 4);
uint8_t t_82 = f_now_gpu(v3, ((int32_t)t_81), v12);
t_79 = (!t_82);
}
t_77 = t_79;
}
if (t_77) {
return 0;
}
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782377, v4, 4);
uint8_t t_83 = f__each_once(v10, v11, ((int32_t)v4));
if ((!t_83)) {
return 0;
}
for (;;) {
tn_arr * t_84 = v0->f32;
int32_t t_85 = t_84->len;
int32_t t_86 = v10->len;
if (!(t_85 < t_86)) break;
tn_arr * t_87 = v0->f32;
tn_del_alive(t_87, 0, 16508782378);
if (__builtin_expect(t_87->len == t_87->cap, 0)) tn_grow_in(t_87, 8, ks);
((int64_t *)t_87->p)[t_87->len++] = INT64_C(0);
}


int32_t t_88 = v10->len;
int32_t t_89 = t_88;
int64_t l_90 = v10->len; void *d_90 = (void *)v10->p;
int64_t l_91 = v12->len; void *d_91 = (void *)v12->p;
tn_arr *r_92 = v0->f32; int64_t l_92 = r_92 ? r_92->len : 0; void *d_92 = r_92 ? r_92->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_89, l_90) && tn_fits(INT64_C(0), 0, t_89, l_92), 1), 1, 1.0)) {
for (v13 = 0; v13 < t_89; v13++) {
int64_t t_93 = ((uint32_t *)d_90)[(int64_t)v13];
if (__builtin_expect((int32_t)t_93 != t_93, 0)) tn_panic(17, 16508782380, t_93, 4);
int32_t t_94; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_93), 2, &t_94), 0)) tn_panic(217, 16508782380, 0, 0);
v14 = t_94;
int64_t t_95 = (int64_t)v13;
int64_t t_96 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782381, t_96, l_91);
int64_t t_97 = ((uint32_t *)d_91)[t_96];
int32_t t_98; if (__builtin_expect(__builtin_add_overflow(v14, 1, &t_98), 0)) tn_panic(217, 16508782381, 0, 0);
int64_t t_99 = (int64_t)t_98;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782381, t_99, l_91);
int64_t t_100 = ((uint32_t *)d_91)[t_99];
int64_t t_101 = f_pair_gpu(t_97, t_100);
((int64_t *)d_92)[t_95] = t_101;
}
} else {
for (v13 = 0; v13 < t_89; v13++) {
int64_t t_102 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_90, 0)) tn_panic(1, 16508782380, t_102, l_90);
int64_t t_103 = ((uint32_t *)d_90)[t_102];
if (__builtin_expect((int32_t)t_103 != t_103, 0)) tn_panic(17, 16508782380, t_103, 4);
int32_t t_104; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_103), 2, &t_104), 0)) tn_panic(217, 16508782380, 0, 0);
v14 = t_104;
tn_arr * t_105 = v0->f32;
int64_t t_106 = (int64_t)v13;
int64_t t_107 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782381, t_107, l_91);
int64_t t_108 = ((uint32_t *)d_91)[t_107];
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(v14, 1, &t_109), 0)) tn_panic(217, 16508782381, 0, 0);
int64_t t_110 = (int64_t)t_109;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_91, 0)) tn_panic(1, 16508782381, t_110, l_91);
int64_t t_111 = ((uint32_t *)d_91)[t_110];
int64_t t_112 = f_pair_gpu(t_108, t_111);
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)t_105->len, 0)) tn_panic(1, 16508782381, t_106, t_105->len);
((int64_t *)t_105->p)[t_106] = t_112;
}

}

int64_t t_113 = (int64_t)50;
tn_arr * t_114 = v0->f32;
void * t_115 = f__long_graph_cloud(t_114, INT64_C(0));
int64_t t_116 = f_address_gpu(t_115);
if (__builtin_expect((uint64_t)t_113 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782383, t_113, v2->len);
((int64_t *)v2->p)[t_113] = t_116;
int64_t t_117 = (int64_t)51;
int32_t t_118 = v10->len;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782384, t_117, v2->len);
((int64_t *)v2->p)[t_117] = ((int64_t)t_118);
int64_t t_119 = (int64_t)0;
if (__builtin_expect((uint64_t)t_119 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782385, t_119, v5->len);
int64_t t_120 = ((uint32_t *)v5->p)[t_119];
int64_t t_121 = (int64_t)1;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782385, t_121, v5->len);
int64_t t_122 = ((uint32_t *)v5->p)[t_121];
int64_t t_123 = (int64_t)2;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782385, t_123, v5->len);
int64_t t_124 = ((uint32_t *)v5->p)[t_123];
int64_t t_125 = (int64_t)3;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782385, t_125, v5->len);
int64_t t_126 = ((uint32_t *)v5->p)[t_125];
int64_t t_127 = (int64_t)6;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782385, t_127, v5->len);
int64_t t_128 = ((uint32_t *)v5->p)[t_127];
int64_t t_129 = (int64_t)7;
if (__builtin_expect((uint64_t)t_129 >= (uint64_t)v5->len, 0)) tn_panic(1, 16508782385, t_129, v5->len);
int64_t t_130 = ((uint32_t *)v5->p)[t_129];
int64_t t_131 = (int64_t)0;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782385, t_131, v7->len);
int64_t t_132 = ((uint32_t *)v7->p)[t_131];
int64_t t_133 = (int64_t)0;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782385, t_133, v6->len);
int64_t t_134 = ((uint32_t *)v6->p)[t_133];
int64_t t_135 = (int64_t)1;
if (__builtin_expect((uint64_t)t_135 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782385, t_135, v6->len);
int64_t t_136 = ((uint32_t *)v6->p)[t_135];
int64_t t_137 = (int64_t)2;
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782385, t_137, v6->len);
int64_t t_138 = ((uint32_t *)v6->p)[t_137];
int64_t t_139 = (int64_t)3;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782385, t_139, v6->len);
int64_t t_140 = ((uint32_t *)v6->p)[t_139];
int64_t t_141 = (int64_t)4;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)v6->len, 0)) tn_panic(1, 16508782385, t_141, v6->len);
int64_t t_142 = ((uint32_t *)v6->p)[t_141];
tn_arr * t_143 = tn_del_arr_new(0, 13, 8, 5158, 16508782385);
((int64_t *)t_143->p)[0] = v4;
((int64_t *)t_143->p)[1] = t_120;
((int64_t *)t_143->p)[2] = t_122;
((int64_t *)t_143->p)[3] = t_124;
((int64_t *)t_143->p)[4] = t_126;
((int64_t *)t_143->p)[5] = t_128;
((int64_t *)t_143->p)[6] = t_130;
((int64_t *)t_143->p)[7] = t_132;
((int64_t *)t_143->p)[8] = t_134;
((int64_t *)t_143->p)[9] = t_136;
((int64_t *)t_143->p)[10] = t_138;
((int64_t *)t_143->p)[11] = t_140;
((int64_t *)t_143->p)[12] = t_142;
v15 = t_143;
void * t_144 = f__long_graph_cloud(v15, INT64_C(0));
f__copy_graph_cloud(v1, t_144, (INT64_C(13) * INT64_C(8)));
return 1;
}
static inline uint8_t f_is_split(tn_arr * v0, int64_t v1) {
int64_t v2;
int64_t t_1 = (int64_t)0;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782392, t_1, v0->len);
int64_t t_2 = ((uint32_t *)v0->p)[t_1];
v2 = ((int64_t)t_2);
uint8_t t_3 = (v2 <= v1);
if (t_3) {
int64_t t_4 = (int64_t)1;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_4, v0->len);
int64_t t_5 = ((uint32_t *)v0->p)[t_4];
t_3 = (((int64_t)t_5) == (v1 - v2));
}
uint8_t t_6 = t_3;
if (t_6) {
int64_t t_7 = (int64_t)6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_7, v0->len);
int64_t t_8 = ((uint32_t *)v0->p)[t_7];
t_6 = (((int64_t)t_8) <= v2);
}
uint8_t t_9 = t_6;
if (t_9) {
int64_t t_10 = (int64_t)7;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_10, v0->len);
int64_t t_11 = ((uint32_t *)v0->p)[t_10];
int64_t t_12 = (int64_t)6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_12, v0->len);
int64_t t_13 = ((uint32_t *)v0->p)[t_12];
t_9 = (((int64_t)t_11) <= (v2 - t_13));
}
uint8_t t_14 = t_9;
if (t_14) {
int64_t t_15 = (int64_t)2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_15, v0->len);
int64_t t_16 = ((uint32_t *)v0->p)[t_15];
t_14 = (((int64_t)t_16) <= v1);
}
uint8_t t_17 = t_14;
if (t_17) {
int64_t t_18 = (int64_t)3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_18, v0->len);
int64_t t_19 = ((uint32_t *)v0->p)[t_18];
int64_t t_20 = (int64_t)2;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v0->len, 0)) tn_panic(1, 16508782393, t_20, v0->len);
int64_t t_21 = ((uint32_t *)v0->p)[t_20];
t_17 = (((int64_t)t_19) <= (v1 - t_21));
}
return t_17;
}
static inline uint8_t f__each_once(tn_arr * v0, tn_arr * v1, int32_t v2) {
tn_arr * v3;
int64_t v4;
int64_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_fill(v2, &(uint8_t){ 0 }, 1, 5149, 16508782397);
v3 = t_2;
tn_arr * t_3 = v0;
int32_t t_4 = t_3->len;
int64_t l_5 = v3->len; void *d_5 = (void *)v3->p;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) {
v4 = ((uint32_t *)t_3->p)[it_3];
uint8_t t_6 = (((int64_t)v4) >= ((int64_t)v2));
if (!t_6) {
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782399, v4, 4);
int64_t t_7 = (int64_t)((int32_t)v4);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_5, 0)) tn_panic(1, 16508782399, t_7, l_5);
int32_t t_8 = ((tn_u8 *)d_5)[t_7];
t_6 = (t_8 != 0);
}
if (t_6) {
uint8_t t_9 = 0;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782400, v4, 4);
int64_t t_10 = (int64_t)((int32_t)v4);
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_5, 0)) tn_panic(1, 16508782400, t_10, l_5);
((tn_u8 *)d_5)[t_10] = 1;
}


tn_arr * t_11 = v1;
int32_t t_12 = t_11->len;
int64_t l_13 = v3->len; void *d_13 = (void *)v3->p;
for (int64_t it_11 = 0; it_11 < t_12; it_11++) {
v5 = ((uint32_t *)t_11->p)[it_11];
uint8_t t_14 = (((int64_t)v5) >= ((int64_t)v2));
if (!t_14) {
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 16508782403, v5, 4);
int64_t t_15 = (int64_t)((int32_t)v5);
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_13, 0)) tn_panic(1, 16508782403, t_15, l_13);
int32_t t_16 = ((tn_u8 *)d_13)[t_15];
t_14 = (t_16 != 0);
}
if (t_14) {
uint8_t t_17 = 0;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
if (__builtin_expect((int32_t)v5 != v5, 0)) tn_panic(17, 16508782404, v5, 4);
int64_t t_18 = (int64_t)((int32_t)v5);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_13, 0)) tn_panic(1, 16508782404, t_18, l_13);
((tn_u8 *)d_13)[t_18] = 1;
}


uint8_t t_19 = 1;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
static void f_weave(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t t_1 = v3->len;
int32_t t_2 = (t_1 / 32);
int64_t l_3 = v3->len; void *d_3 = (void *)v3->p;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->p;
int64_t l_5 = v1->len; void *d_5 = (void *)v1->p;
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
{
for (v4 = 0; v4 < t_2; v4++) {
int64_t t_7 = v4;
int64_t t_8 = 32;
int64_t t_9 = t_7 * t_8;
int64_t t_10 = INT64_C(0) + t_9;
int64_t t_11 = v4;
int64_t t_12 = 16;
int64_t t_13 = t_11 * t_12;
int64_t t_14 = INT64_C(0) + t_13;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_10, 0, 16, l_3) && tn_fits(t_14, 0, 16, l_4), 1), 1, 1.0)) {
for (v5 = 0; v5 < 16; v5++) {
int64_t t_15 = (((int64_t)v4 * (int64_t)32) + (int64_t)v5);
float t_16 = ((float *)d_4)[(((int64_t)v4 * (int64_t)16) + (int64_t)v5)];
((float *)d_3)[t_15] = t_16;
}
} else {
for (v5 = 0; v5 < 16; v5++) {
int64_t t_17 = (((int64_t)v4 * (int64_t)32) + (int64_t)v5);
int64_t t_18 = (((int64_t)v4 * (int64_t)16) + (int64_t)v5);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_4, 0)) tn_panic(1, 16508782416, t_18, l_4);
float t_19 = ((float *)d_4)[t_18];
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_3, 0)) tn_panic(1, 16508782416, t_17, l_3);
((float *)d_3)[t_17] = t_19;
}

}

int64_t t_20 = v4;
int64_t t_21 = 32;
int64_t t_22 = t_20 * t_21;
int64_t t_23 = 16;
int64_t t_24 = t_22 + t_23;
int64_t t_25 = INT64_C(0) + t_24;
int64_t t_26 = v4;
int64_t t_27 = 8;
int64_t t_28 = t_26 * t_27;
int64_t t_29 = INT64_C(0) + t_28;
int64_t t_30 = v4;
int64_t t_31 = 32;
int64_t t_32 = t_30 * t_31;
int64_t t_33 = 16;
int64_t t_34 = t_32 + t_33;
int64_t t_35 = 8;
int64_t t_36 = t_34 + t_35;
int64_t t_37 = INT64_C(0) + t_36;
int64_t t_38 = v4;
int64_t t_39 = 8;
int64_t t_40 = t_38 * t_39;
int64_t t_41 = INT64_C(0) + t_40;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(t_25, 0, 8, l_3) && tn_fits(t_29, 0, 8, l_5) && tn_fits(t_37, 0, 8, l_3) && tn_fits(t_41, 0, 8, l_6), 1), 1, 1.0)) {
for (v6 = 0; v6 < 8; v6++) {
int64_t t_42 = ((((int64_t)v4 * (int64_t)32) + (int64_t)16) + (int64_t)v6);
float t_43 = ((float *)d_5)[(((int64_t)v4 * (int64_t)8) + (int64_t)v6)];
((float *)d_3)[t_42] = t_43;
int64_t t_44 = (((((int64_t)v4 * (int64_t)32) + (int64_t)16) + (int64_t)8) + (int64_t)v6);
float t_45 = ((float *)d_6)[(((int64_t)v4 * (int64_t)8) + (int64_t)v6)];
((float *)d_3)[t_44] = t_45;
}
} else {
for (v6 = 0; v6 < 8; v6++) {
int64_t t_46 = ((((int64_t)v4 * (int64_t)32) + (int64_t)16) + (int64_t)v6);
int64_t t_47 = (((int64_t)v4 * (int64_t)8) + (int64_t)v6);
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_5, 0)) tn_panic(1, 16508782418, t_47, l_5);
float t_48 = ((float *)d_5)[t_47];
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_3, 0)) tn_panic(1, 16508782418, t_46, l_3);
((float *)d_3)[t_46] = t_48;
int64_t t_49 = (((((int64_t)v4 * (int64_t)32) + (int64_t)16) + (int64_t)8) + (int64_t)v6);
int64_t t_50 = (((int64_t)v4 * (int64_t)8) + (int64_t)v6);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_6, 0)) tn_panic(1, 16508782419, t_50, l_6);
float t_51 = ((float *)d_6)[t_50];
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_3, 0)) tn_panic(1, 16508782419, t_49, l_3);
((float *)d_3)[t_49] = t_51;
}

}

}

}

}
static inline uint8_t f_weave_owned(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6) {
int32_t v7;
int32_t v8;
int64_t v9;
int32_t v10;
int32_t v11;
int64_t v12;
int32_t v13;
int32_t t_1 = v0->len;
v7 = (t_1 / 32);
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_2, v1->len);
int64_t t_3 = ((uint32_t *)v1->p)[t_2];
uint8_t t_4 = (((int64_t)t_3) > ((int64_t)v7));
if (!t_4) {
int64_t t_5 = (int64_t)1;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_5, v1->len);
int64_t t_6 = ((uint32_t *)v1->p)[t_5];
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_7, v1->len);
int64_t t_8 = ((uint32_t *)v1->p)[t_7];
t_4 = (((int64_t)t_6) != (((int64_t)v7) - ((int64_t)t_8)));
}
uint8_t t_9 = t_4;
if (!t_9) {
int64_t t_10 = (int64_t)6;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_10, v1->len);
int64_t t_11 = ((uint32_t *)v1->p)[t_10];
int64_t t_12 = (int64_t)0;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_12, v1->len);
int64_t t_13 = ((uint32_t *)v1->p)[t_12];
t_9 = (t_11 > t_13);
}
uint8_t t_14 = t_9;
if (!t_14) {
int64_t t_15 = (int64_t)7;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_15, v1->len);
int64_t t_16 = ((uint32_t *)v1->p)[t_15];
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_17, v1->len);
int64_t t_18 = ((uint32_t *)v1->p)[t_17];
int64_t t_19 = (int64_t)6;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_19, v1->len);
int64_t t_20 = ((uint32_t *)v1->p)[t_19];
t_14 = (((int64_t)t_16) > (((int64_t)t_18) - t_20));
}
uint8_t t_21 = t_14;
if (!t_21) {
int32_t t_22 = v4->len;
int64_t t_23 = (int64_t)0;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_23, v1->len);
int64_t t_24 = ((uint32_t *)v1->p)[t_23];
t_21 = (((int64_t)((int64_t)t_22)) != ((int64_t)t_24));
}
uint8_t t_25 = t_21;
if (!t_25) {
int32_t t_26 = v3->len;
int64_t t_27 = (int64_t)1;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782427, t_27, v1->len);
int64_t t_28 = ((uint32_t *)v1->p)[t_27];
t_25 = (((int64_t)((int64_t)t_26)) != ((int64_t)t_28));
}
if (t_25) {
return 0;
}
uint8_t t_29 = f__each_once(v4, v3, v7);
if ((!t_29)) {
return 0;
}
int32_t t_30 = v7;
int64_t l_31 = v5->len; void *d_31 = (void *)v5->p;
int64_t l_32 = v6->len; void *d_32 = (void *)v6->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_30, l_31) && tn_fits(INT64_C(0), 0, t_30, l_32), 1), 1, 1.0)) {
for (v8 = 0; v8 < t_30; v8++) {
int64_t t_33 = (int64_t)v8;
((float *)d_31)[t_33] = (-1.0f);
int64_t t_34 = (int64_t)v8;
((int64_t *)d_32)[t_34] = INT64_C(0);
}
} else {
for (v8 = 0; v8 < t_30; v8++) {
int64_t t_35 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)l_31, 0)) tn_panic(1, 16508782430, t_35, l_31);
((float *)d_31)[t_35] = (-1.0f);
int64_t t_36 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_32, 0)) tn_panic(1, 16508782431, t_36, l_32);
((int64_t *)d_32)[t_36] = INT64_C(0);
}

}

tn_arr * t_37 = v3;
int32_t t_38 = t_37->len;
int64_t l_39 = v0->len; void *d_39 = (void *)v0->p;
for (int64_t it_37 = 0; it_37 < t_38; it_37++) {
v9 = ((uint32_t *)t_37->p)[it_37];
if (__builtin_expect((int32_t)v9 != v9, 0)) tn_panic(17, 16508782434, v9, 4);
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v9), 32, &t_40), 0)) tn_panic(217, 16508782434, 0, 0);
v10 = t_40;
int64_t t_41 = v10;
int64_t t_42 = INT64_C(0) + t_41;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits_int(t_42, 0, 32) && tn_fits(t_42, 0, 32, l_39), 1), 1, 1.0)) {
for (v11 = 0; v11 < 32; v11++) {
int64_t t_43 = ((int64_t)v10 + (int64_t)v11);
((float *)d_39)[t_43] = (0.0f);
}
} else {
for (v11 = 0; v11 < 32; v11++) {
int32_t t_44; if (__builtin_expect(__builtin_add_overflow(v10, v11, &t_44), 0)) tn_panic(217, 16508782435, 0, 0);
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_39, 0)) tn_panic(1, 16508782435, t_45, l_39);
((float *)d_39)[t_45] = (0.0f);
}

}

int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_46), 0)) tn_panic(217, 16508782436, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_39, 0)) tn_panic(1, 16508782436, t_47, l_39);
((float *)d_39)[t_47] = (-1.0f);
}


tn_arr * t_48 = v4;
int32_t t_49 = t_48->len;
int64_t l_50 = v6->len; void *d_50 = (void *)v6->p;
int64_t l_51 = v2->len; void *d_51 = (void *)v2->p;
int64_t l_52 = v5->len; void *d_52 = (void *)v5->p;
int64_t l_53 = v0->len; void *d_53 = (void *)v0->p;
for (int64_t it_48 = 0; it_48 < t_49; it_48++) {
v12 = ((uint32_t *)t_48->p)[it_48];
if (__builtin_expect((int32_t)v12 != v12, 0)) tn_panic(17, 16508782439, v12, 4);
v13 = ((int32_t)v12);
int64_t t_54 = (int64_t)v13;
int32_t t_55; if (__builtin_expect(__builtin_mul_overflow(v13, 2, &t_55), 0)) tn_panic(217, 16508782440, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_51, 0)) tn_panic(1, 16508782440, t_56, l_51);
int64_t t_57 = ((uint32_t *)d_51)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_mul_overflow(v13, 2, &t_58), 0)) tn_panic(217, 16508782440, 0, 0);
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(t_58, 1, &t_59), 0)) tn_panic(217, 16508782440, 0, 0);
int64_t t_60 = (int64_t)t_59;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_51, 0)) tn_panic(1, 16508782440, t_60, l_51);
int64_t t_61 = ((uint32_t *)d_51)[t_60];
int64_t t_62 = f_pair_gpu(t_57, t_61);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_50, 0)) tn_panic(1, 16508782440, t_54, l_50);
((int64_t *)d_50)[t_54] = t_62;
int64_t t_63 = (int64_t)v13;
int32_t t_64; if (__builtin_expect(__builtin_mul_overflow(v13, 32, &t_64), 0)) tn_panic(217, 16508782441, 0, 0);
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(t_64, 7, &t_65), 0)) tn_panic(217, 16508782441, 0, 0);
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_53, 0)) tn_panic(1, 16508782441, t_66, l_53);
float t_67 = ((float *)d_53)[t_66];
int32_t t_68; if (__builtin_expect(__builtin_mul_overflow(v13, 32, &t_68), 0)) tn_panic(217, 16508782441, 0, 0);
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(t_68, 3, &t_69), 0)) tn_panic(217, 16508782441, 0, 0);
int64_t t_70 = (int64_t)t_69;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)l_53, 0)) tn_panic(1, 16508782441, t_70, l_53);
float t_71 = ((float *)d_53)[t_70];
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_52, 0)) tn_panic(1, 16508782441, t_63, l_52);
((float *)d_52)[t_63] = (t_67 - t_71);
}


return 1;
}
static inline uint8_t f__finite_graph_cloud(float v0) {
return ((v0 - v0) == (0.0f));
}
static tn_arr * f__numbers_graph_cloud(int64_t v0, int64_t v1) {
tn_arr * v2;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16508782461, v1, 4);
tn_arr * t_1 = tn_del_arr_fill(((int32_t)v1), &(float){ (0.0f) }, 4, 5157, 16508782461);
v2 = t_1;
if ((v1 > INT64_C(0))) {
void * t_2 = f__number_graph_cloud(v2, INT64_C(0));
void * t_3 = f_pointer_gpu(v0);
f__copy_graph_cloud(t_2, t_3, (v1 * INT64_C(4)));
}
return v2;
}
static tn_arr * f__wholes_graph_cloud(int64_t v0, int64_t v1) {
tn_arr * v2;
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 16508782467, v1, 4);
tn_arr * t_1 = tn_arr_fill(((int32_t)v1), &(uint32_t){ INT64_C(0) }, 4, 16508782467);
v2 = t_1;
if ((v1 > INT64_C(0))) {
void * t_2 = f__word_graph_cloud(v2, INT64_C(0));
void * t_3 = f_pointer_gpu(v0);
f__copy_graph_cloud(t_2, t_3, (v1 * INT64_C(4)));
}
return v2;
}
static inline uint8_t f_restore(S_graph_cloud_Cloud * v0, tn_arr * v1) {
tn_arr * v2;
S_gpu_Gpu * v3;
int64_t v4;
tn_arr * v5;
tn_arr * v6;
tn_arr * v7;
tn_arr * v8;
uint8_t v9;
tn_arr * v10;
tn_arr * v11;
int64_t v12;
int32_t v13;
float v14;
tn_arr * v15;
tn_arr * v16;
tn_arr * v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
int64_t v22;
float v23;
double v24;
int32_t v25;
int32_t v26;
int32_t v27;
int32_t v28;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
v2 = t_1;
S_gpu_Gpu * t_2 = v0->f2;
v3 = t_2;
int64_t t_3 = (int64_t)40;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782475, t_3, v2->len);
((int64_t *)v2->p)[t_3] = INT64_C(0);
uint8_t t_4 = f_healthy_gpu(v3);
uint8_t t_5 = (!t_4);
if (!t_5) {
uint8_t t_6 = f_can_update_shared(v3);
t_5 = (!t_6);
}
uint8_t t_7 = t_5;
if (!t_7) {
int64_t t_8 = (int64_t)12;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
t_7 = (t_9 != INT64_C(0));
}
uint8_t t_10 = t_7;
if (!t_10) {
int64_t t_11 = (int64_t)13;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_11, v2->len);
int64_t t_12 = ((int64_t *)v2->p)[t_11];
t_10 = (t_12 != INT64_C(0));
}
uint8_t t_13 = t_10;
if (!t_13) {
int64_t t_14 = (int64_t)37;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
t_13 = (t_15 != INT64_C(0));
}
uint8_t t_16 = t_13;
if (!t_16) {
int64_t t_17 = (int64_t)18;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_17, v2->len);
int64_t t_18 = ((int64_t *)v2->p)[t_17];
t_16 = (t_18 != INT64_C(0));
}
uint8_t t_19 = t_16;
if (!t_19) {
int64_t t_20 = (int64_t)19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_20, v2->len);
int64_t t_21 = ((int64_t *)v2->p)[t_20];
t_19 = (t_21 != INT64_C(0));
}
uint8_t t_22 = t_19;
if (!t_22) {
int64_t t_23 = (int64_t)21;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_23, v2->len);
int64_t t_24 = ((int64_t *)v2->p)[t_23];
t_22 = (t_24 != INT64_C(0));
}
uint8_t t_25 = t_22;
if (!t_25) {
int64_t t_26 = (int64_t)20;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782476, t_26, v2->len);
int64_t t_27 = ((int64_t *)v2->p)[t_26];
t_25 = (t_27 != INT64_C(0));
}
if (t_25) {
return 0;
}
int64_t t_28 = (int64_t)7;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782477, t_28, v1->len);
int64_t t_29 = ((int64_t *)v1->p)[t_28];
v4 = t_29;
int64_t t_30 = (int64_t)0;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782478, t_30, v1->len);
int64_t t_31 = ((int64_t *)v1->p)[t_30];
tn_arr * t_32 = f__numbers_graph_cloud(t_31, (v4 * INT64_C(32)));
v5 = t_32;
int64_t t_33 = (int64_t)1;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782479, t_33, v1->len);
int64_t t_34 = ((int64_t *)v1->p)[t_33];
tn_arr * t_35 = f__numbers_graph_cloud(t_34, v4);
v6 = t_35;
int64_t t_36 = (int64_t)2;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782480, t_36, v1->len);
int64_t t_37 = ((int64_t *)v1->p)[t_36];
int64_t t_38 = ((int64_t)2 + (int64_t)1);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782480, t_38, v1->len);
int64_t t_39 = ((int64_t *)v1->p)[t_38];
tn_arr * t_40 = f__wholes_graph_cloud(t_37, t_39);
v7 = t_40;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782481, v4, 4);
tn_arr * t_41 = tn_del_arr_fill(((int32_t)v4), &(int64_t){ INT64_C(0) }, 8, 5158, 16508782481);
v8 = t_41;
void * t_42 = f__long_graph_cloud(v8, INT64_C(0));
int64_t t_43 = (int64_t)6;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782482, t_43, v1->len);
int64_t t_44 = ((int64_t *)v1->p)[t_43];
void * t_45 = f_pointer_gpu(t_44);
f__copy_graph_cloud(t_42, t_45, (v4 * INT64_C(8)));
int64_t t_46 = (int64_t)3;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782483, t_46, v2->len);
int64_t t_47 = ((int64_t *)v2->p)[t_46];
v9 = (t_47 != INT64_C(0));
int64_t t_48 = (int64_t)4;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782484, t_48, v1->len);
int64_t t_49 = ((int64_t *)v1->p)[t_48];
int64_t t_50;
uint8_t t_51 = v9;
switch (t_51) {
case INT64_C(1):
{
int64_t t_52 = ((int64_t)4 + (int64_t)1);
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782484, t_52, v1->len);
int64_t t_53 = ((int64_t *)v1->p)[t_52];
t_50 = t_53;
break;
}
default: {
t_50 = INT64_C(0);
break;
}
}
tn_arr * t_54 = f__wholes_graph_cloud(t_49, t_50);
v10 = t_54;
if (v9) {
int64_t t_55 = (int64_t)2;
if (__builtin_expect((uint64_t)t_55 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782486, t_55, v2->len);
int64_t t_56 = ((int64_t *)v2->p)[t_55];
if ((v4 > t_56)) {
return 0;
}
int64_t t_57 = (int64_t)1;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782487, t_57, v2->len);
int64_t t_58 = ((int64_t *)v2->p)[t_57];
if ((v4 != t_58)) {
int64_t t_59 = (int64_t)4;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782488, t_59, v2->len);
int64_t t_60 = ((int64_t *)v2->p)[t_59];
uint8_t t_61 = (t_60 == INT64_C(0));
if (!t_61) {
int64_t t_62 = (int64_t)2;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782488, t_62, v2->len);
int64_t t_63 = ((int64_t *)v2->p)[t_62];
int64_t t_64 = f_first_room(t_63);
int64_t t_65 = (int64_t)2;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782488, t_65, v2->len);
int64_t t_66 = ((int64_t *)v2->p)[t_65];
int64_t t_67 = f_next_room(t_64, v4, t_66);
t_61 = (t_67 != v4);
}
uint8_t t_68 = t_61;
if (!t_68) {
int64_t t_69 = (int64_t)1;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782488, t_69, v2->len);
int64_t t_70 = ((int64_t *)v2->p)[t_69];
uint8_t t_71 = f__replace(v0, v4, (v4 < t_70), 0);
t_68 = (!t_71);
}
if (t_68) {
return 0;
}
}
} else {
tn_arr * t_72 = v0->f10;
int32_t t_73 = t_72->len;
uint8_t t_74 = (v4 != ((int64_t)t_73));
if (!t_74) {
int32_t t_75 = v7->len;
t_74 = (((int64_t)t_75) > v4);
}
if (t_74) {
return 0;
}
tn_arr * t_76 = tn_del_arr_fill(((int32_t)v4), &(uint8_t){ 0 }, 1, 5149, 16508782492);
v11 = t_76;
tn_arr * t_77 = v7;
int32_t t_78 = t_77->len;
int64_t l_79 = v11->len; void *d_79 = (void *)v11->p;
for (int64_t it_77 = 0; it_77 < t_78; it_77++) {
v12 = ((uint32_t *)t_77->p)[it_77];
uint8_t t_80 = (((int64_t)v12) >= v4);
if (!t_80) {
if (__builtin_expect((int32_t)v12 != v12, 0)) tn_panic(17, 16508782494, v12, 4);
int64_t t_81 = (int64_t)((int32_t)v12);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_79, 0)) tn_panic(1, 16508782494, t_81, l_79);
int32_t t_82 = ((tn_u8 *)d_79)[t_81];
t_80 = (t_82 != 0);
}
if (t_80) {
return 0;
}
if (__builtin_expect((int32_t)v12 != v12, 0)) tn_panic(17, 16508782495, v12, 4);
int64_t t_83 = (int64_t)((int32_t)v12);
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_79, 0)) tn_panic(1, 16508782495, t_83, l_79);
((tn_u8 *)d_79)[t_83] = 1;
}


int32_t t_84 = ((int32_t)v4);
int64_t l_85 = v6->len; void *d_85 = (void *)v6->p;
int64_t l_86 = v11->len; void *d_86 = (void *)v11->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_84, l_85) && tn_fits(INT64_C(0), 0, t_84, l_86), 1), 1, 1.0)) {
for (v13 = 0; v13 < t_84; v13++) {
float t_87 = ((float *)d_85)[(int64_t)v13];
uint8_t t_88 = f__finite_graph_cloud(t_87);
uint8_t t_89 = (!t_88);
if (!t_89) {
int32_t t_90 = ((tn_u8 *)d_86)[(int64_t)v13];
float t_91 = ((float *)d_85)[(int64_t)v13];
t_89 = ((t_90 != 0) != (t_91 <= (0.0f)));
}
if (t_89) {
return 0;
}
}
} else {
for (v13 = 0; v13 < t_84; v13++) {
int64_t t_92 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_85, 0)) tn_panic(1, 16508782498, t_92, l_85);
float t_93 = ((float *)d_85)[t_92];
uint8_t t_94 = f__finite_graph_cloud(t_93);
uint8_t t_95 = (!t_94);
if (!t_95) {
int64_t t_96 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_86, 0)) tn_panic(1, 16508782498, t_96, l_86);
int32_t t_97 = ((tn_u8 *)d_86)[t_96];
int64_t t_98 = (int64_t)v13;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)l_85, 0)) tn_panic(1, 16508782498, t_98, l_85);
float t_99 = ((float *)d_85)[t_98];
t_95 = ((t_97 != 0) != (t_99 <= (0.0f)));
}
if (t_95) {
return 0;
}
}

}

tn_arr * t_100 = v5;
int32_t t_101 = t_100->len;
for (int64_t it_100 = 0; it_100 < t_101; it_100++) {
v14 = ((float *)t_100->p)[it_100];
uint8_t t_102 = f__finite_graph_cloud(v14);
if ((!t_102)) {
return 0;
}
}


}
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782504, v4, 4);
int32_t t_103; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v4), 16, &t_103), 0)) tn_panic(217, 16508782504, 0, 0);
tn_arr * t_104 = tn_del_arr_fill(t_103, &(float){ (0.0f) }, 4, 5157, 16508782504);
v15 = t_104;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782505, v4, 4);
int32_t t_105; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v4), 8, &t_105), 0)) tn_panic(217, 16508782505, 0, 0);
tn_arr * t_106 = tn_del_arr_fill(t_105, &(float){ (0.0f) }, 4, 5157, 16508782505);
v16 = t_106;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782506, v4, 4);
int32_t t_107; if (__builtin_expect(__builtin_mul_overflow(((int32_t)v4), 8, &t_107), 0)) tn_panic(217, 16508782506, 0, 0);
tn_arr * t_108 = tn_del_arr_fill(t_107, &(float){ (0.0f) }, 4, 5157, 16508782506);
v17 = t_108;
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782507, v4, 4);
int32_t t_109 = ((int32_t)v4);
int64_t l_110 = v6->len; void *d_110 = (void *)v6->p;
int64_t l_111 = v15->len; void *d_111 = (void *)v15->p;
int64_t l_112 = v5->len; void *d_112 = (void *)v5->p;
int64_t l_113 = v16->len; void *d_113 = (void *)v16->p;
int64_t l_114 = v17->len; void *d_114 = (void *)v17->p;
{
for (v18 = 0; v18 < t_109; v18++) {
uint8_t t_115 = v9;
if (t_115) {
int64_t t_116 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_110, 0)) tn_panic(1, 16508782508, t_116, l_110);
float t_117 = ((float *)d_110)[t_116];
t_115 = (t_117 <= (0.0f));
}
if (t_115) {
int32_t t_118; if (__builtin_expect(__builtin_mul_overflow(v18, 16, &t_118), 0)) tn_panic(217, 16508782509, 0, 0);
int32_t t_119; if (__builtin_expect(__builtin_add_overflow(t_118, 3, &t_119), 0)) tn_panic(217, 16508782509, 0, 0);
int64_t t_120 = (int64_t)t_119;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_111, 0)) tn_panic(1, 16508782509, t_120, l_111);
((float *)d_111)[t_120] = (-1.0f);
continue;
}
int64_t t_121 = v18;
int64_t t_122 = 16;
int64_t t_123 = t_121 * t_122;
int64_t t_124 = INT64_C(0) + t_123;
int64_t t_125 = v18;
int64_t t_126 = 32;
int64_t t_127 = t_125 * t_126;
int64_t t_128 = INT64_C(0) + t_127;
if (__builtin_expect_with_probability(__builtin_expect(t_123 == (int32_t)t_123 && tn_fits_int(t_124, 0, 16) && tn_fits(t_124, 0, 16, l_111) && t_127 == (int32_t)t_127 && tn_fits_int(t_128, 0, 16) && tn_fits(t_128, 0, 16, l_112), 1), 1, 1.0)) {
for (v19 = 0; v19 < 16; v19++) {
int64_t t_129 = (((int64_t)v18 * (int64_t)16) + (int64_t)v19);
float t_130 = ((float *)d_112)[(((int64_t)v18 * (int64_t)32) + (int64_t)v19)];
((float *)d_111)[t_129] = t_130;
}
} else {
for (v19 = 0; v19 < 16; v19++) {
int32_t t_131; if (__builtin_expect(__builtin_mul_overflow(v18, 16, &t_131), 0)) tn_panic(217, 16508782512, 0, 0);
int32_t t_132; if (__builtin_expect(__builtin_add_overflow(t_131, v19, &t_132), 0)) tn_panic(217, 16508782512, 0, 0);
int64_t t_133 = (int64_t)t_132;
int32_t t_134; if (__builtin_expect(__builtin_mul_overflow(v18, 32, &t_134), 0)) tn_panic(217, 16508782512, 0, 0);
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(t_134, v19, &t_135), 0)) tn_panic(217, 16508782512, 0, 0);
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)l_112, 0)) tn_panic(1, 16508782512, t_136, l_112);
float t_137 = ((float *)d_112)[t_136];
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)l_111, 0)) tn_panic(1, 16508782512, t_133, l_111);
((float *)d_111)[t_133] = t_137;
}

}

int64_t t_138 = v18;
int64_t t_139 = 8;
int64_t t_140 = t_138 * t_139;
int64_t t_141 = INT64_C(0) + t_140;
int64_t t_142 = v18;
int64_t t_143 = 32;
int64_t t_144 = t_142 * t_143;
int64_t t_145 = 16;
int64_t t_146 = t_144 + t_145;
int64_t t_147 = INT64_C(0) + t_146;
int64_t t_148 = v18;
int64_t t_149 = 8;
int64_t t_150 = t_148 * t_149;
int64_t t_151 = INT64_C(0) + t_150;
int64_t t_152 = v18;
int64_t t_153 = 32;
int64_t t_154 = t_152 * t_153;
int64_t t_155 = 16;
int64_t t_156 = t_154 + t_155;
int64_t t_157 = 8;
int64_t t_158 = t_156 + t_157;
int64_t t_159 = INT64_C(0) + t_158;
if (__builtin_expect_with_probability(__builtin_expect(t_140 == (int32_t)t_140 && tn_fits_int(t_141, 0, 8) && tn_fits(t_141, 0, 8, l_113) && t_144 == (int32_t)t_144 && t_146 == (int32_t)t_146 && tn_fits_int(t_147, 0, 8) && tn_fits(t_147, 0, 8, l_112) && t_150 == (int32_t)t_150 && tn_fits_int(t_151, 0, 8) && tn_fits(t_151, 0, 8, l_114) && t_154 == (int32_t)t_154 && t_156 == (int32_t)t_156 && t_158 == (int32_t)t_158 && tn_fits_int(t_159, 0, 8) && tn_fits(t_159, 0, 8, l_112), 1), 1, 1.0)) {
for (v20 = 0; v20 < 8; v20++) {
int64_t t_160 = (((int64_t)v18 * (int64_t)8) + (int64_t)v20);
float t_161 = ((float *)d_112)[((((int64_t)v18 * (int64_t)32) + (int64_t)16) + (int64_t)v20)];
((float *)d_113)[t_160] = t_161;
int64_t t_162 = (((int64_t)v18 * (int64_t)8) + (int64_t)v20);
float t_163 = ((float *)d_112)[(((((int64_t)v18 * (int64_t)32) + (int64_t)16) + (int64_t)8) + (int64_t)v20)];
((float *)d_114)[t_162] = t_163;
}
} else {
for (v20 = 0; v20 < 8; v20++) {
int32_t t_164; if (__builtin_expect(__builtin_mul_overflow(v18, 8, &t_164), 0)) tn_panic(217, 16508782514, 0, 0);
int32_t t_165; if (__builtin_expect(__builtin_add_overflow(t_164, v20, &t_165), 0)) tn_panic(217, 16508782514, 0, 0);
int64_t t_166 = (int64_t)t_165;
int32_t t_167; if (__builtin_expect(__builtin_mul_overflow(v18, 32, &t_167), 0)) tn_panic(217, 16508782514, 0, 0);
int32_t t_168; if (__builtin_expect(__builtin_add_overflow(t_167, 16, &t_168), 0)) tn_panic(217, 16508782514, 0, 0);
int32_t t_169; if (__builtin_expect(__builtin_add_overflow(t_168, v20, &t_169), 0)) tn_panic(217, 16508782514, 0, 0);
int64_t t_170 = (int64_t)t_169;
if (__builtin_expect((uint64_t)t_170 >= (uint64_t)l_112, 0)) tn_panic(1, 16508782514, t_170, l_112);
float t_171 = ((float *)d_112)[t_170];
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)l_113, 0)) tn_panic(1, 16508782514, t_166, l_113);
((float *)d_113)[t_166] = t_171;
int32_t t_172; if (__builtin_expect(__builtin_mul_overflow(v18, 8, &t_172), 0)) tn_panic(217, 16508782515, 0, 0);
int32_t t_173; if (__builtin_expect(__builtin_add_overflow(t_172, v20, &t_173), 0)) tn_panic(217, 16508782515, 0, 0);
int64_t t_174 = (int64_t)t_173;
int32_t t_175; if (__builtin_expect(__builtin_mul_overflow(v18, 32, &t_175), 0)) tn_panic(217, 16508782515, 0, 0);
int32_t t_176; if (__builtin_expect(__builtin_add_overflow(t_175, 16, &t_176), 0)) tn_panic(217, 16508782515, 0, 0);
int32_t t_177; if (__builtin_expect(__builtin_add_overflow(t_176, 8, &t_177), 0)) tn_panic(217, 16508782515, 0, 0);
int32_t t_178; if (__builtin_expect(__builtin_add_overflow(t_177, v20, &t_178), 0)) tn_panic(217, 16508782515, 0, 0);
int64_t t_179 = (int64_t)t_178;
if (__builtin_expect((uint64_t)t_179 >= (uint64_t)l_112, 0)) tn_panic(1, 16508782515, t_179, l_112);
float t_180 = ((float *)d_112)[t_179];
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)l_114, 0)) tn_panic(1, 16508782515, t_174, l_114);
((float *)d_114)[t_174] = t_180;
}

}

}

}

f__mark_graph_cloud(v0);
int64_t t_181 = (int64_t)12;
if (__builtin_expect((uint64_t)t_181 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782519, t_181, v2->len);
((int64_t *)v2->p)[t_181] = INT64_C(1);
f__dark_graph_cloud(v0);
f__lose_graph_cloud(v0);
if (v9) {
int64_t t_182 = (int64_t)23;
if (__builtin_expect((uint64_t)t_182 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782523, t_182, v2->len);
int64_t t_183 = ((int64_t *)v2->p)[t_182];
((int64_t *)v2->p)[t_182] = (t_183 + INT64_C(1));
int64_t t_184 = (int64_t)32;
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782524, t_184, v2->len);
((int64_t *)v2->p)[t_184] = INT64_C(0);
int64_t t_185 = (int64_t)31;
if (__builtin_expect((uint64_t)t_185 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782525, t_185, v2->len);
((int64_t *)v2->p)[t_185] = INT64_C(0);
int64_t t_186 = (int64_t)16;
if (__builtin_expect((uint64_t)t_186 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782526, t_186, v2->len);
((int64_t *)v2->p)[t_186] = INT64_C(0);
}
int64_t t_187 = (int64_t)53;
if (__builtin_expect((uint64_t)t_187 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782528, t_187, v2->len);
int64_t t_188 = ((int64_t *)v2->p)[t_187];
if (__builtin_expect((int32_t)t_188 != t_188, 0)) tn_panic(17, 16508782528, t_188, 4);
void * t_189 = f__number_graph_cloud(v15, INT64_C(0));
uint8_t t_190 = f_update_storage_at(v3, ((int32_t)t_188), t_189, (v4 * INT64_C(64)), INT64_C(0));
uint8_t t_191 = (!t_190);
if (!t_191) {
int64_t t_192 = (int64_t)65;
if (__builtin_expect((uint64_t)t_192 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782528, t_192, v2->len);
int64_t t_193 = ((int64_t *)v2->p)[t_192];
if (__builtin_expect((int32_t)t_193 != t_193, 0)) tn_panic(17, 16508782528, t_193, 4);
void * t_194 = f__number_graph_cloud(v16, INT64_C(0));
uint8_t t_195 = f_update_storage_at(v3, ((int32_t)t_193), t_194, (v4 * INT64_C(32)), INT64_C(0));
t_191 = (!t_195);
}
uint8_t t_196 = t_191;
if (!t_196) {
int64_t t_197 = (int64_t)69;
if (__builtin_expect((uint64_t)t_197 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782529, t_197, v2->len);
int64_t t_198 = ((int64_t *)v2->p)[t_197];
if (__builtin_expect((int32_t)t_198 != t_198, 0)) tn_panic(17, 16508782529, t_198, 4);
void * t_199 = f__number_graph_cloud(v17, INT64_C(0));
uint8_t t_200 = f_update_storage_at(v3, ((int32_t)t_198), t_199, (v4 * INT64_C(32)), INT64_C(0));
t_196 = (!t_200);
}
if (t_196) {
int64_t t_201;
uint8_t t_202 = v9;
switch (t_202) {
case INT64_C(1):
{
t_201 = INT64_C(22);
break;
}
default: {
t_201 = INT64_C(21);
break;
}
}
uint8_t t_203 = f__fail_graph_cloud(v0, t_201);
return t_203;
}
if (v9) {
if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782531, v4, 4);
int32_t t_204 = ((int32_t)v4);
int64_t l_205 = v6->len; void *d_205 = (void *)v6->p;
int64_t l_206 = v8->len; void *d_206 = (void *)v8->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_204, l_205) && tn_fits(INT64_C(0), 0, t_204, l_206), 1), 1, 1.0)) {
for (v21 = 0; v21 < t_204; v21++) {
float t_207 = ((float *)d_205)[(int64_t)v21];
if ((t_207 <= (0.0f))) {
int64_t t_208 = (int64_t)v21;
((int64_t *)d_206)[t_208] = INT64_C(0);
}
}
} else {
for (v21 = 0; v21 < t_204; v21++) {
int64_t t_209 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_209 >= (uint64_t)l_205, 0)) tn_panic(1, 16508782532, t_209, l_205);
float t_210 = ((float *)d_205)[t_209];
if ((t_210 <= (0.0f))) {
int64_t t_211 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_211 >= (uint64_t)l_206, 0)) tn_panic(1, 16508782532, t_211, l_206);
((int64_t *)d_206)[t_211] = INT64_C(0);
}
}

}

int32_t t_212 = v10->len;
v22 = ((int64_t)t_212);
int64_t t_213 = (int64_t)56;
if (__builtin_expect((uint64_t)t_213 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782535, t_213, v2->len);
int64_t t_214 = ((int64_t *)v2->p)[t_213];
if (__builtin_expect((int32_t)t_214 != t_214, 0)) tn_panic(17, 16508782535, t_214, 4);
void * t_215 = f__long_graph_cloud(v8, INT64_C(0));
uint8_t t_216 = f_update_storage_at(v3, ((int32_t)t_214), t_215, (v4 * INT64_C(8)), INT64_C(0));
uint8_t t_217 = (!t_216);
if (!t_217) {
int32_t t_218 = v7->len;
uint8_t t_219 = (t_218 > 0);
if (t_219) {
uint8_t t_220 = f__send_graph_cloud(v0, 61, v7);
t_219 = (!t_220);
}
t_217 = t_219;
}
uint8_t t_221 = t_217;
if (!t_221) {
uint8_t t_222 = (v22 > INT64_C(0));
if (t_222) {
uint8_t t_223 = f__send_graph_cloud(v0, 57, v10);
t_222 = (!t_223);
}
t_221 = t_222;
}
uint8_t t_224 = t_221;
if (!t_224) {
int64_t t_225 = (v4 - v22);
if (__builtin_expect((uint32_t)t_225 != t_225, 0)) tn_panic(17, 16508782536, t_225, 5);
tn_arr * t_226 = tn_arr_new(8, 4, 16508782536);
((uint32_t *)t_226->p)[0] = v22;
((uint32_t *)t_226->p)[1] = t_225;
((uint32_t *)t_226->p)[2] = INT64_C(0);
((uint32_t *)t_226->p)[3] = INT64_C(0);
((uint32_t *)t_226->p)[4] = v22;
((uint32_t *)t_226->p)[5] = v22;
((uint32_t *)t_226->p)[6] = INT64_C(0);
((uint32_t *)t_226->p)[7] = INT64_C(0);
uint8_t t_227 = f__send_graph_cloud(v0, 62, t_226);
t_224 = (!t_227);
}
uint8_t t_228 = t_224;
if (!t_228) {
int64_t t_229 = (v22 + INT64_C(63));
int64_t t_230 = INT64_C(64);
int64_t t_231 = INT64_C(1);
int64_t t_232 = (t_229 / t_230);
int64_t t_233 = t_232 > t_231 ? t_232 : t_231;
tn_arr * t_234 = tn_arr_new(3, 4, 16508782536);
((uint32_t *)t_234->p)[0] = t_233;
((uint32_t *)t_234->p)[1] = INT64_C(1);
((uint32_t *)t_234->p)[2] = INT64_C(1);
uint8_t t_235 = f__send_graph_cloud(v0, 59, t_234);
t_228 = (!t_235);
}
uint8_t t_236 = t_228;
if (!t_236) {
tn_arr * t_237 = tn_arr_new(5, 4, 16508782537);
((uint32_t *)t_237->p)[0] = INT64_C(0);
((uint32_t *)t_237->p)[1] = INT64_C(1);
((uint32_t *)t_237->p)[2] = INT64_C(0);
((uint32_t *)t_237->p)[3] = INT64_C(0);
((uint32_t *)t_237->p)[4] = INT64_C(0);
uint8_t t_238 = f__send_graph_cloud(v0, 63, t_237);
t_236 = (!t_238);
}
if (t_236) {
uint8_t t_239 = f__fail_graph_cloud(v0, INT64_C(22));
return t_239;
}
tn_ks = ks; tn_ksd = 0;
f__forget_guesses(v0);
tn_arr * t_240 = v6;
for (int64_t it_240 = 0; it_240 < t_240->len; it_240++) {
v23 = ((float *)t_240->p)[it_240];
if (((uint8_t)tn_lt_f32((0.0f), v23))) {
tn_arr * t_241 = v0->f23;
tn_del_alive(t_241, 0, 16508782540);
if (__builtin_expect(t_241->len == t_241->cap, 0)) tn_grow_in(t_241, 8, ks);
((double *)t_241->p)[t_241->len++] = ((double)v23);
}
}


tn_arr * t_242 = v0->f23;
tn_sort(t_242, 9);
tn_arr * t_243 = v0->f23;
tn_arr * t_244 = t_243;
for (int64_t it_244 = 0; it_244 < t_244->len; it_244++) {
v24 = ((double *)t_244->p)[it_244];
tn_arr * t_245 = v0->f24;
tn_del_alive(t_245, 0, 16508782543);
if (__builtin_expect(t_245->len == t_245->cap, 0)) tn_grow_in(t_245, 8, ks);
((int64_t *)t_245->p)[t_245->len++] = INT64_C(1);
}


int64_t t_246 = (int64_t)44;
if (__builtin_expect((uint64_t)t_246 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782544, t_246, v2->len);
((int64_t *)v2->p)[t_246] = v22;
int64_t t_247 = (int64_t)15;
int64_t t_248 = f_yes_gpu((v22 != INT64_C(0)));
if (__builtin_expect((uint64_t)t_247 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782545, t_247, v2->len);
((int64_t *)v2->p)[t_247] = t_248;
int64_t t_249 = (int64_t)16;
int64_t t_250 = f_yes_gpu((v22 == INT64_C(0)));
if (__builtin_expect((uint64_t)t_249 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782546, t_249, v2->len);
((int64_t *)v2->p)[t_249] = t_250;
tn_arr * t_251 = v0->f1;
int64_t t_252 = (int64_t)0;
if (__builtin_expect((uint64_t)t_252 >= (uint64_t)t_251->len, 0)) tn_panic(1, 16508782547, t_252, t_251->len);
((int64_t *)t_251->p)[t_252] = v22;
tn_arr * t_253 = v0->f1;
int64_t t_254 = (int64_t)35;
if (__builtin_expect((uint64_t)t_254 >= (uint64_t)t_253->len, 0)) tn_panic(1, 16508782548, t_254, t_253->len);
((int64_t *)t_253->p)[t_254] = INT64_C(0);
} else {
tn_arr * t_255 = v0->f11;
int32_t t_256 = t_255->len;
int32_t t_257 = t_256;
tn_arr *r_258 = v0->f11; int64_t l_258 = r_258 ? r_258->len : 0; void *d_258 = r_258 ? r_258->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_257, l_258), 1), 1, 1.0)) {
for (v25 = 0; v25 < t_257; v25++) {
int64_t t_259 = (int64_t)v25;
((int32_t *)d_258)[t_259] = 0;
}
} else {
for (v25 = 0; v25 < t_257; v25++) {
tn_arr * t_260 = v0->f11;
int64_t t_261 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_261 >= (uint64_t)t_260->len, 0)) tn_panic(1, 16508782550, t_261, t_260->len);
((int32_t *)t_260->p)[t_261] = 0;
}

}

if (__builtin_expect((int32_t)v4 != v4, 0)) tn_panic(17, 16508782551, v4, 4);
int32_t t_262 = ((int32_t)v4);
int64_t l_263 = v6->len; void *d_263 = (void *)v6->p;
int64_t l_264 = v8->len; void *d_264 = (void *)v8->p;
tn_arr *r_265 = v0->f10; int64_t l_265 = r_265 ? r_265->len : 0; void *d_265 = r_265 ? r_265->p : 0;
tn_arr *r_266 = v0->f12; int64_t l_266 = r_266 ? r_266->len : 0; void *d_266 = r_266 ? r_266->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_262, l_265) && tn_fits(INT64_C(0), 0, t_262, l_263) && tn_fits(INT64_C(0), 0, t_262, l_266) && tn_fits(INT64_C(0), 0, t_262, l_264), 1), 1, 1.0)) {
for (v26 = 0; v26 < t_262; v26++) {
int64_t t_267 = (int64_t)v26;
float t_268 = ((float *)d_263)[(int64_t)v26];
((float *)d_265)[t_267] = t_268;
int64_t t_269 = (int64_t)v26;
int64_t t_270 = ((int64_t *)d_264)[(int64_t)v26];
((int64_t *)d_266)[t_269] = t_270;
float t_271 = ((float *)d_263)[(int64_t)v26];
if (((uint8_t)tn_lt_f32((0.0f), t_271))) {
tn_arr * t_272 = v0->f11;
int64_t t_273 = (int64_t)(v26 / 64);
if (__builtin_expect((uint64_t)t_273 >= (uint64_t)t_272->len, 0)) tn_panic(1, 16508782554, t_273, t_272->len);
int32_t t_274 = ((int32_t *)t_272->p)[t_273];
int32_t t_275; if (__builtin_expect(__builtin_add_overflow(t_274, 1, &t_275), 0)) tn_panic(217, 16508782554, 0, 0);
((int32_t *)t_272->p)[t_273] = t_275;
}
}
} else {
for (v26 = 0; v26 < t_262; v26++) {
tn_arr * t_276 = v0->f10;
int64_t t_277 = (int64_t)v26;
int64_t t_278 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_278 >= (uint64_t)l_263, 0)) tn_panic(1, 16508782552, t_278, l_263);
float t_279 = ((float *)d_263)[t_278];
if (__builtin_expect((uint64_t)t_277 >= (uint64_t)t_276->len, 0)) tn_panic(1, 16508782552, t_277, t_276->len);
((float *)t_276->p)[t_277] = t_279;
tn_arr * t_280 = v0->f12;
int64_t t_281 = (int64_t)v26;
int64_t t_282 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_282 >= (uint64_t)l_264, 0)) tn_panic(1, 16508782553, t_282, l_264);
int64_t t_283 = ((int64_t *)d_264)[t_282];
if (__builtin_expect((uint64_t)t_281 >= (uint64_t)t_280->len, 0)) tn_panic(1, 16508782553, t_281, t_280->len);
((int64_t *)t_280->p)[t_281] = t_283;
int64_t t_284 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_284 >= (uint64_t)l_263, 0)) tn_panic(1, 16508782554, t_284, l_263);
float t_285 = ((float *)d_263)[t_284];
if (((uint8_t)tn_lt_f32((0.0f), t_285))) {
tn_arr * t_286 = v0->f11;
int64_t t_287 = (int64_t)(v26 / 64);
if (__builtin_expect((uint64_t)t_287 >= (uint64_t)t_286->len, 0)) tn_panic(1, 16508782554, t_287, t_286->len);
int32_t t_288 = ((int32_t *)t_286->p)[t_287];
int32_t t_289; if (__builtin_expect(__builtin_add_overflow(t_288, 1, &t_289), 0)) tn_panic(217, 16508782554, 0, 0);
((int32_t *)t_286->p)[t_287] = t_289;
}
}

}

int32_t t_290 = v7->len;
int32_t t_291 = t_290;
int64_t l_292 = v7->len; void *d_292 = (void *)v7->p;
tn_arr *r_293 = v0->f13; int64_t l_293 = r_293 ? r_293->len : 0; void *d_293 = r_293 ? r_293->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_291, l_293) && tn_fits(INT64_C(0), 0, t_291, l_292), 1), 1, 1.0)) {
for (v27 = 0; v27 < t_291; v27++) {
int64_t t_294 = (int64_t)v27;
int64_t t_295 = ((uint32_t *)d_292)[(int64_t)v27];
((uint32_t *)d_293)[t_294] = t_295;
}
} else {
for (v27 = 0; v27 < t_291; v27++) {
tn_arr * t_296 = v0->f13;
int64_t t_297 = (int64_t)v27;
int64_t t_298 = (int64_t)v27;
if (__builtin_expect((uint64_t)t_298 >= (uint64_t)l_292, 0)) tn_panic(1, 16508782556, t_298, l_292);
int64_t t_299 = ((uint32_t *)d_292)[t_298];
if (__builtin_expect((uint64_t)t_297 >= (uint64_t)t_296->len, 0)) tn_panic(1, 16508782556, t_297, t_296->len);
((uint32_t *)t_296->p)[t_297] = t_299;
}

}

int32_t t_300 = v16->len;
int32_t t_301 = t_300;
int64_t l_302 = v16->len; void *d_302 = (void *)v16->p;
tn_arr *r_303 = v0->f8; int64_t l_303 = r_303 ? r_303->len : 0; void *d_303 = r_303 ? r_303->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_301, l_303) && tn_fits(INT64_C(0), 0, t_301, l_302), 1), 1, 1.0)) {
for (v28 = 0; v28 < t_301; v28++) {
int64_t t_304 = (int64_t)v28;
float t_305 = ((float *)d_302)[(int64_t)v28];
((float *)d_303)[t_304] = t_305;
}
} else {
for (v28 = 0; v28 < t_301; v28++) {
tn_arr * t_306 = v0->f8;
int64_t t_307 = (int64_t)v28;
int64_t t_308 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_308 >= (uint64_t)l_302, 0)) tn_panic(1, 16508782557, t_308, l_302);
float t_309 = ((float *)d_302)[t_308];
if (__builtin_expect((uint64_t)t_307 >= (uint64_t)t_306->len, 0)) tn_panic(1, 16508782557, t_307, t_306->len);
((float *)t_306->p)[t_307] = t_309;
}

}

int64_t t_310 = (int64_t)22;
int32_t t_311 = v7->len;
if (__builtin_expect((uint64_t)t_310 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782558, t_310, v2->len);
((int64_t *)v2->p)[t_310] = ((int64_t)t_311);
int64_t t_312 = (int64_t)38;
int64_t t_313 = (int64_t)8;
if (__builtin_expect((uint64_t)t_313 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782559, t_313, v2->len);
int64_t t_314 = ((int64_t *)v2->p)[t_313];
if (__builtin_expect((uint64_t)t_312 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782559, t_312, v2->len);
((int64_t *)v2->p)[t_312] = t_314;
tn_arr * t_315 = v0->f1;
int64_t t_316 = (int64_t)0;
int64_t t_317 = (int64_t)22;
if (__builtin_expect((uint64_t)t_317 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782560, t_317, v2->len);
int64_t t_318 = ((int64_t *)v2->p)[t_317];
if (__builtin_expect((uint64_t)t_316 >= (uint64_t)t_315->len, 0)) tn_panic(1, 16508782560, t_316, t_315->len);
((int64_t *)t_315->p)[t_316] = (v4 - t_318);
}
int64_t t_319 = (int64_t)35;
int64_t t_320 = (int64_t)8;
if (__builtin_expect((uint64_t)t_320 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782562, t_320, v1->len);
int64_t t_321 = ((int64_t *)v1->p)[t_320];
if (__builtin_expect((uint64_t)t_319 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782562, t_319, v2->len);
((int64_t *)v2->p)[t_319] = t_321;
int64_t t_322 = (int64_t)36;
int64_t t_323 = (int64_t)9;
if (__builtin_expect((uint64_t)t_323 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782563, t_323, v1->len);
int64_t t_324 = ((int64_t *)v1->p)[t_323];
if (__builtin_expect((uint64_t)t_322 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782563, t_322, v2->len);
((int64_t *)v2->p)[t_322] = t_324;
int64_t t_325 = (int64_t)34;
int64_t t_326 = (int64_t)10;
if (__builtin_expect((uint64_t)t_326 >= (uint64_t)v1->len, 0)) tn_panic(1, 16508782564, t_326, v1->len);
int64_t t_327 = ((int64_t *)v1->p)[t_326];
if (__builtin_expect((uint64_t)t_325 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782564, t_325, v2->len);
((int64_t *)v2->p)[t_325] = t_327;
int64_t t_328 = (int64_t)12;
if (__builtin_expect((uint64_t)t_328 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782565, t_328, v2->len);
((int64_t *)v2->p)[t_328] = INT64_C(0);
int64_t t_329 = (int64_t)13;
if (__builtin_expect((uint64_t)t_329 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782566, t_329, v2->len);
((int64_t *)v2->p)[t_329] = INT64_C(0);
int64_t t_330 = (int64_t)43;
if (__builtin_expect((uint64_t)t_330 >= (uint64_t)v2->len, 0)) tn_panic(1, 16508782567, t_330, v2->len);
((int64_t *)v2->p)[t_330] = INT64_C(1);
return 1;
}
static inline int64_t f_operate_graph_cloud(S_graph_cloud_Cloud * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
void * v6;
int64_t v7;
int32_t v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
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
void * t_5 = f__long_graph_cloud(t_1, INT64_C(0));
int64_t t_6 = f_address_gpu(t_5);
return t_6;
}
S_gpu_Gpu * t_7 = v0->f2;
void * t_8 = t_7->f0;
v6 = t_8;
S_gpu_Gpu * t_9 = v0->f2;
t_9->f0 = v2;
v7 = INT64_C(0);
tn_arr * t_10 = v0->f0;
int64_t t_11 = (int64_t)43;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 16508782580, t_11, t_10->len);
((int64_t *)t_10->p)[t_11] = INT64_C(0);
tn_side sv0; tn_side_enter(&sv0);
char *m_12 = tn_mark();
int64_t dr_13 = tn_del_in();
{
for (v8 = 0; v8 < 1; v8++) { tn_release(m_12); tn_del_round(dr_13);
tn_ks = (ks ? ks : &sv0); tn_ksd = 0;
int64_t t_14 = f__work_graph_cloud(v0, v1, v3, v4, v5);
v7 = t_14;
}
tn_release(m_12); tn_del_round(dr_13);
}
tn_side_exit(&sv0); tn_del_out(dr_13);
S_gpu_Gpu * t_15 = v0->f2;
t_15->f0 = v6;
return v7;
}
static tn_arr * f__given_graph_cloud(void * v0, int32_t v1) {
tn_arr * v2;
tn_arr * t_1 = tn_del_arr_fill(v1, &(float){ (0.0f) }, 4, 5157, 16508782587);
v2 = t_1;
void * t_2 = f__number_graph_cloud(v2, INT64_C(0));
f__copy_graph_cloud(t_2, v0, (INT64_C(4) * ((int64_t)((int64_t)v1))));
return v2;
}
static inline int64_t f__work_graph_cloud(S_graph_cloud_Cloud * v0, uint8_t v1, int64_t v2, int64_t v3, void * v4) {
tn_arr * v5;
int32_t v6;
tn_arr * v7;
tn_arr * v8;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
uint8_t t_1 = v1;
switch (t_1) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
f_close_graph_cloud(v0);
break;
}
case INT64_C(2):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_2 = f_clear_graph_cloud(v0);
int64_t t_3 = f_yes_gpu(t_2);
return t_3;
break;
}
case INT64_C(3):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_4 = f_shuffle_graph_cloud(v0, v2);
int64_t t_5 = f_yes_gpu(t_4);
return t_5;
break;
}
case INT64_C(4):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_6 = f_clear_graph_cloud(v0);
if ((!t_6)) {
return INT64_C(0);
}
tn_arr * t_7 = v0->f0;
int64_t t_8 = (int64_t)35;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 16508782600, t_8, t_7->len);
((int64_t *)t_7->p)[t_8] = v2;
tn_arr * t_9 = v0->f0;
int64_t t_10 = (int64_t)36;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_9->len, 0)) tn_panic(1, 16508782601, t_10, t_9->len);
((int64_t *)t_9->p)[t_10] = INT64_C(0);
tn_arr * t_11 = v0->f0;
int64_t t_12 = (int64_t)34;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 16508782602, t_12, t_11->len);
((int64_t *)t_11->p)[t_12] = INT64_C(1);
return INT64_C(1);
break;
}
case INT64_C(5):
{
tn_arr * t_13 = f__given_graph_cloud(v4, 20);
tn_ks = ks; tn_ksd = 0;
uint8_t t_14 = f_burst_graph_cloud(v0, t_13, v2);
int64_t t_15 = f_yes_gpu(t_14);
return t_15;
break;
}
case INT64_C(6):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16508782606, v2, 4);
tn_arr * t_16 = f__given_graph_cloud(v4, 1);
int64_t t_17 = (int64_t)0;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 16508782606, t_17, t_16->len);
float t_18 = ((float *)t_16->p)[t_17];
f__parameter_graph_cloud(v0, ((int32_t)v2), t_18, (v3 != INT64_C(0)));
break;
}
case INT64_C(7):
{
uint8_t t_19 = f_kill_of(v0, v2);
int64_t t_20 = f_yes_gpu(t_19);
return t_20;
break;
}
case INT64_C(8):
{
tn_arr * t_21 = f__given_graph_cloud(v4, 28);
f_look_graph_cloud(v0, t_21);
break;
}
case INT64_C(9):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16508782609, v2, 4);
tn_arr * t_22 = f__given_graph_cloud(v4, 38);
uint8_t t_23 = f_depth_of_graph_cloud(v0, ((int32_t)v2), v3, t_22);
int64_t t_24 = f_yes_gpu(t_23);
return t_24;
break;
}
case INT64_C(10):
{
int64_t t_25 = (v2 & INT64_C(4294967295));
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 16508782610, t_25, 4);
int64_t t_26 = (v2 >> (32 & 63));
if (__builtin_expect((int32_t)t_26 != t_26, 0)) tn_panic(17, 16508782610, t_26, 4);
tn_arr * t_27 = f__given_graph_cloud(v4, 6);
uint8_t t_28 = f_drag_graph_cloud(v0, ((int32_t)t_25), ((int32_t)t_26), v3, t_27);
int64_t t_29 = f_yes_gpu(t_28);
return t_29;
break;
}
case INT64_C(11):
{
tn_arr * t_30 = f__given_graph_cloud(v4, 1);
int64_t t_31 = (int64_t)0;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 16508782611, t_31, t_30->len);
float t_32 = ((float *)t_30->p)[t_31];
tn_ks = ks; tn_ksd = 0;
int64_t t_33 = f_step_graph_cloud(v0, t_32);
return t_33;
break;
}
case INT64_C(12):
{
uint8_t t_34 = f_sort_far_graph_cloud(v0);
int64_t t_35 = f_yes_gpu(t_34);
return t_35;
break;
}
case INT64_C(13):
{
tn_arr * t_36 = f__given_graph_cloud(v4, 6);
v5 = t_36;
int64_t l_37 = v5->len; void *d_37 = (void *)v5->p;
tn_arr *r_38 = v0->f29; int64_t l_38 = r_38 ? r_38->len : 0; void *d_38 = r_38 ? r_38->p : 0;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, 6, l_38) && tn_fits(INT64_C(0), 0, 6, l_37), 1), 1, 1.0)) {
for (v6 = 0; v6 < 6; v6++) {
int64_t t_39 = (int64_t)v6;
float t_40 = ((float *)d_37)[(int64_t)v6];
((float *)d_38)[t_39] = t_40;
}
} else {
for (v6 = 0; v6 < 6; v6++) {
tn_arr * t_41 = v0->f29;
int64_t t_42 = (int64_t)v6;
int64_t t_43 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_37, 0)) tn_panic(1, 16508782615, t_43, l_37);
float t_44 = ((float *)d_37)[t_43];
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_41->len, 0)) tn_panic(1, 16508782615, t_42, t_41->len);
((float *)t_41->p)[t_42] = t_44;
}

}

break;
}
case INT64_C(14):
{
tn_arr * t_45 = f__given_graph_cloud(v4, (8 + (16 * 8)));
if (__builtin_expect((int32_t)v3 != v3, 0)) tn_panic(17, 16508782617, v3, 4);
uint8_t t_46 = f_show_graph_cloud(v0, t_45, ((int32_t)(v2 & INT64_C(65535))), ((v2 >> (16 & 63)) != INT64_C(0)), ((int32_t)v3));
int64_t t_47 = f_yes_gpu(t_46);
return t_47;
break;
}
case INT64_C(15):
{
f__mark_graph_cloud(v0);
break;
}
case INT64_C(16):
{
tn_arr * t_48 = tn_del_arr_fill(3, &(int64_t){ INT64_C(0) }, 8, 5158, 16508782620);
v7 = t_48;
void * t_49 = f__long_graph_cloud(v7, INT64_C(0));
f__copy_graph_cloud(t_49, v4, INT64_C(24));
int64_t t_50 = (int64_t)0;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782622, t_50, v7->len);
int64_t t_51 = ((int64_t *)v7->p)[t_50];
int64_t t_52 = (int64_t)1;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782622, t_52, v7->len);
int64_t t_53 = ((int64_t *)v7->p)[t_52];
int64_t t_54 = (int64_t)2;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v7->len, 0)) tn_panic(1, 16508782622, t_54, v7->len);
int64_t t_55 = ((int64_t *)v7->p)[t_54];
f_observed(v0, t_51, t_53, t_55, (v2 != INT64_C(0)));
break;
}
case INT64_C(17):
{
tn_ks = ks; tn_ksd = 0;
uint8_t t_56 = f_audit_graph_cloud(v0, v4);
int64_t t_57 = f_yes_gpu(t_56);
return t_57;
break;
}
case INT64_C(18):
{
tn_arr * t_58 = tn_del_arr_fill(11, &(int64_t){ INT64_C(0) }, 8, 5158, 16508782626);
v8 = t_58;
void * t_59 = f__long_graph_cloud(v8, INT64_C(0));
f__copy_graph_cloud(t_59, v4, (INT64_C(11) * INT64_C(8)));
tn_ks = ks; tn_ksd = 0;
uint8_t t_60 = f_restore(v0, v8);
int64_t t_61 = f_yes_gpu(t_60);
return t_61;
break;
}
case INT64_C(19):
{
f_broke(v0);
break;
}
case INT64_C(20):
{
if (__builtin_expect((int32_t)v2 != v2, 0)) tn_panic(17, 16508782631, v2, 4);
uint8_t t_62 = f__is_behind(v0, ((int32_t)v2));
int64_t t_63 = f_yes_gpu(t_62);
return t_63;
break;
}
default: __builtin_unreachable();
}
return INT64_C(1);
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
static inline S_vec4 f_shader_new_vec4_float_float_float_float(float v0, float v1, float v2, float v3) {
return ((S_vec4){ .f0 = v0, .f1 = v1, .f2 = v2, .f3 = v3 });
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
static inline int64_t f_graph_cloud_of_lambda(void * v0, uint8_t v1, void * v2, int64_t v3, int64_t v4, void * v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
S_graph_cloud_Cloud * t_1 = *(S_graph_cloud_Cloud * *)((char *)v0 + 8);
tn_ks = ks; tn_ksd = 0;
int64_t t_2 = f_operate_graph_cloud(t_1, v1, v2, v3, v4, v5);
return t_2;
}
typedef uint8_t CloudDo;
enum { CloudDo_FACTS = 0, CloudDo_CLOSE = 1, CloudDo_CLEAR = 2, CloudDo_SHUFFLE = 3, CloudDo_SEED_BIRTHS = 4, CloudDo_BURST = 5, CloudDo_PARAMETER = 6, CloudDo_KILL_OF = 7, CloudDo_VIEW = 8, CloudDo_DEPTH = 9, CloudDo_DRAG = 10, CloudDo_STEP = 11, CloudDo_SORT = 12, CloudDo_LIGHT = 13, CloudDo_DRAW = 14, CloudDo_MARK = 15, CloudDo_OBSERVED = 16, CloudDo_AUDIT = 17, CloudDo_RESTORE = 18, CloudDo_BREAK = 19, CloudDo_BEHIND = 20 };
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
#ifndef FL_TYPE_fl_fn_CloudDo_ptr_long_long_ptr__long
#define FL_TYPE_fl_fn_CloudDo_ptr_long_long_ptr__long
typedef struct { int64_t (*fn)(void *ctx, CloudDo, void *, int64_t, int64_t, void *); void *ctx; } fl_fn_CloudDo_ptr_long_long_ptr__long;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_CloudDo_ptr_long_long_ptr__long) == FL_ALIGNOF(void *));
#endif
fl_str nemi_fdg_cloud_text(int32_t code);
int64_t nemi_fdg_cloud_room(int64_t room, int64_t needed, int64_t limit);
fl_fn_CloudDo_ptr_long_long_ptr__long nemi_fdg_graph_cloud(void *door, fl_arr_long numbers, fl_arr_f32 wish, fl_str vertex, fl_str fragment, fl_str metal, void *host);
void nemi_fdg_cloud_weave(fl_arr_f32 states, fl_arr_f32 params, fl_arr_f32 attributes, fl_arr_f32 to);
bool nemi_fdg_cloud_weave_owned(fl_arr_f32 slots, fl_arr_u32 raw, fl_arr_u32 owners, fl_arr_u32 free, fl_arr_u32 alive, fl_arr_f32 left, fl_arr_long tokens);
static int64_t fl_shim_2e9536a2(void *ctx, CloudDo a0, void * a1, int64_t a2, int64_t a3, void * a4) {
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
__attribute__((visibility("default"))) fl_str nemi_fdg_cloud_text(int32_t fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int32_t q0 = (int32_t)(fl_a0);
		tn_str * x = f_cloud_text_view_cloud(q0);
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
__attribute__((visibility("default"))) int64_t nemi_fdg_cloud_room(int64_t fl_a0, int64_t fl_a1, int64_t fl_a2) {
	{
		tn_lib_ok(); // a short call
		int64_t x = f_cloud_room((int64_t)(fl_a0), (int64_t)(fl_a1), (int64_t)(fl_a2));
		return (int64_t)(x);
	}
}
__attribute__((visibility("default"))) fl_fn_CloudDo_ptr_long_long_ptr__long nemi_fdg_graph_cloud(void *fl_a0, fl_arr_long fl_a1, fl_arr_f32 fl_a2, fl_str fl_a3, fl_str fl_a4, fl_str fl_a5, void *fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_str * q4 = tn_lib_str((fl_a4).ptr, (fl_a4).len);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		void * q6 = (void *)(fl_a6);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		void * x = f_graph_cloud_of(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		fl_fn_CloudDo_ptr_long_long_ptr__long r = (fl_fn_CloudDo_ptr_long_long_ptr__long){ fl_shim_2e9536a2, x };
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	fl_fn_CloudDo_ptr_long_long_ptr__long r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) void nemi_fdg_cloud_weave(fl_arr_f32 fl_a0, fl_arr_f32 fl_a1, fl_arr_f32 fl_a2, fl_arr_f32 fl_a3) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len) && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			f_cloud_weave(&s0, &s1, &s2, &s3);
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
		int room = tn_lib_room(4);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(float));
		f_cloud_weave(q0, q1, q2, q3);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) bool nemi_fdg_cloud_weave_owned(fl_arr_f32 fl_a0, fl_arr_u32 fl_a1, fl_arr_u32 fl_a2, fl_arr_u32 fl_a3, fl_arr_u32 fl_a4, fl_arr_f32 fl_a5, fl_arr_long fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(7);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(float));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(uint32_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(uint32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(uint32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(uint32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int64_t));
		uint8_t x = f_cloud_weave_owned(q0, q1, q2, q3, q4, q5, q6);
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
