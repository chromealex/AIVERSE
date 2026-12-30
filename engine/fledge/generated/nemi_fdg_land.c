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
typedef struct S_gpu_draw_ShaderDesc S_gpu_draw_ShaderDesc;
typedef struct S_gpu_draw_Attribute S_gpu_draw_Attribute;
typedef struct S_gpu_draw_PipelineDesc S_gpu_draw_PipelineDesc;
typedef struct S_ground_cover_SeamVertex S_ground_cover_SeamVertex;
typedef struct S_ground_rings_Ring S_ground_rings_Ring;
typedef struct S_ground_rings_GroundBlock S_ground_rings_GroundBlock;
typedef struct S_ground_rings_BlockDraw S_ground_rings_BlockDraw;
typedef struct S_ground_rings__Part S_ground_rings__Part;
typedef struct S_land_passes_LandWear S_land_passes_LandWear;
typedef struct S_land_passes_LandTarget S_land_passes_LandTarget;
typedef struct S_land_passes_LandMade S_land_passes_LandMade;
typedef struct S_land_passes_LandAsk S_land_passes_LandAsk;
typedef struct S_land_passes_LandRoom S_land_passes_LandRoom;
typedef struct S_land_passes_LandMask S_land_passes_LandMask;
typedef struct S_land_passes_LandRun S_land_passes_LandRun;
typedef struct S_land_passes_LandSight S_land_passes_LandSight;
typedef struct S_land_passes_LandRuns S_land_passes_LandRuns;
typedef struct S_ivec2 S_ivec2;
struct S_gpu_draw_Attribute { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_Attribute) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_Attribute, f2) == 8, "layout");
_Static_assert(sizeof(struct S_gpu_draw_Attribute) == 12, "layout");
#endif
struct S_ground_cover_SeamVertex { float f0; float f1; float f2; float f3; float f4; float f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ground_cover_SeamVertex) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_cover_SeamVertex, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_cover_SeamVertex, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_cover_SeamVertex, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_cover_SeamVertex, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_cover_SeamVertex, f4) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_cover_SeamVertex, f5) == 20, "layout");
_Static_assert(sizeof(struct S_ground_cover_SeamVertex) == 24, "layout");
#endif
struct S_ground_rings_Ring { int64_t f0; int64_t f1; int64_t f2; int64_t f3; uint8_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ground_rings_Ring) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_Ring, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_Ring, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_Ring, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_Ring, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_Ring, f4) == 32, "layout");
_Static_assert(sizeof(struct S_ground_rings_Ring) == 40, "layout");
#endif
struct S_ground_rings_GroundBlock { int32_t f0; int32_t f1; int32_t f2; uint16_t f3; uint16_t f4; uint16_t f5; uint16_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ground_rings_GroundBlock) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f4) == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_GroundBlock, f6) == 18, "layout");
_Static_assert(sizeof(struct S_ground_rings_GroundBlock) == 20, "layout");
#endif
struct S_ground_rings_BlockDraw { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ground_rings_BlockDraw) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_BlockDraw, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_BlockDraw, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_BlockDraw, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings_BlockDraw, f3) == 12, "layout");
_Static_assert(sizeof(struct S_ground_rings_BlockDraw) == 16, "layout");
#endif
struct S_ground_rings__Part { double f0; double f1; double f2; double f3; double f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ground_rings__Part) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings__Part, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings__Part, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings__Part, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings__Part, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_ground_rings__Part, f4) == 32, "layout");
_Static_assert(sizeof(struct S_ground_rings__Part) == 40, "layout");
#endif
struct S_land_passes_LandWear { uint8_t f0; uint8_t f1; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandWear) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f1) == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f2) == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f3) == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f4) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f5) == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f6) == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f7) == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandWear, f8) == 8, "layout");
_Static_assert(sizeof(struct S_land_passes_LandWear) == 9, "layout");
#endif
struct S_land_passes_LandTarget { int32_t f0; int32_t f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandTarget) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandTarget, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandTarget, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandTarget, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandTarget, f3) == 12, "layout");
_Static_assert(sizeof(struct S_land_passes_LandTarget) == 16, "layout");
#endif
struct S_land_passes_LandMade { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandMade) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMade, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMade, f1) == 4, "layout");
_Static_assert(sizeof(struct S_land_passes_LandMade) == 8, "layout");
#endif
struct S_land_passes_LandAsk { int32_t f1; uint8_t f0; uint8_t f2; uint8_t f3; uint8_t f4; uint8_t f5; uint8_t f6; uint8_t f7; uint8_t f8; uint8_t f9; uint8_t f10; uint8_t f11; uint8_t f12; uint8_t f13; uint8_t f14; uint8_t f15; uint8_t f16; uint8_t f17; uint8_t f18; uint8_t f19; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandAsk) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f0) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f2) == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f3) == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f4) == 7, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f5) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f6) == 9, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f7) == 10, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f8) == 11, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f9) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f10) == 13, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f11) == 14, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f12) == 15, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f13) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f14) == 17, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f15) == 18, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f16) == 19, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f17) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f18) == 21, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandAsk, f19) == 22, "layout");
_Static_assert(sizeof(struct S_land_passes_LandAsk) == 24, "layout");
#endif
struct S_land_passes_LandRoom { int64_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandRoom) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRoom, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRoom, f1) == 8, "layout");
_Static_assert(sizeof(struct S_land_passes_LandRoom) == 16, "layout");
#endif
struct S_land_passes_LandMask { int64_t f0; float f1; int32_t f2; int32_t f3; int32_t f4; uint8_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandMask) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMask, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMask, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMask, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMask, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMask, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandMask, f5) == 24, "layout");
_Static_assert(sizeof(struct S_land_passes_LandMask) == 32, "layout");
#endif
struct S_land_passes_LandRun { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandRun) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRun, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRun, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRun, f2) == 8, "layout");
_Static_assert(sizeof(struct S_land_passes_LandRun) == 12, "layout");
#endif
struct S_land_passes_LandSight { int64_t f3; int64_t f4; int64_t f5; int32_t f0; int32_t f1; int32_t f2; uint8_t f6; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandSight) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f5) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f0) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f1) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f2) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandSight, f6) == 36, "layout");
_Static_assert(sizeof(struct S_land_passes_LandSight) == 40, "layout");
#endif
struct S_land_passes_LandRuns { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_land_passes_LandRuns) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRuns, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_land_passes_LandRuns, f1) == 4, "layout");
_Static_assert(sizeof(struct S_land_passes_LandRuns) == 8, "layout");
#endif
struct S_ivec2 { int32_t f0; int32_t f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_ivec2) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec2, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_ivec2, f1) == 4, "layout");
_Static_assert(sizeof(struct S_ivec2) == 8, "layout");
#endif
struct S_gpu_Gpu { void * f0; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_Gpu) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_Gpu, f0) == 0, "layout");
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
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define x_truncf truncf
#define NEMI_FLEDGE_PART
#include "../gpu.c"
static inline int32_t f_land_number(S_land_passes_LandWear v0);
static inline S_land_passes_LandTarget f_land_target(S_land_passes_LandWear v0, int32_t v1);
static inline S_land_passes_LandMade f_land_make(void * v0, S_land_passes_LandWear v1, int32_t v2, tn_str * v3, tn_str * v4, tn_str * v5);
static inline uint8_t f_land_may(S_land_passes_LandAsk v0);
static inline S_land_passes_LandWear f_land_look(S_land_passes_LandAsk v0, uint8_t v1, uint8_t v2, uint8_t v3);
static inline int32_t f_land_free(tn_arr * v0, int64_t v1);
static inline uint8_t f_land_good_mask(S_land_passes_LandMask v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f_land_good_seams(tn_arr * v0, tn_arr * v1);
static inline S_land_passes_LandRuns f_land_runs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_land_passes_LandSight v5, tn_arr * v6);
static inline int32_t f_land_words(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7);
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6);
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8);
static inline int64_t f_bits_gpu(float v0);
static void * f_nothing_gpu(void);
static inline int64_t f_yes_gpu(uint8_t v0);
static S_gpu_draw_ShaderDesc * f_Shader_desc(tn_str * v0, tn_str * v1, tn_str * v2, tn_str * v3, int32_t v4, int32_t v5);
static inline int64_t f__shader_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_ShaderDesc * v2);
static inline int32_t f_create_shader(S_gpu_Gpu * v0, S_gpu_draw_ShaderDesc * v1);
static S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3);
static inline int64_t f__pipeline_gpu_draw(S_gpu_Gpu * v0, int32_t v1, S_gpu_draw_PipelineDesc * v2);
static inline int32_t f_create_pipeline(S_gpu_Gpu * v0, S_gpu_draw_PipelineDesc * v1);
static inline uint8_t f_box_seen_ground_rings(double v0, double v1, double v2, double v3, double v4, double v5, tn_arr * v6, uint8_t v7);
static inline S_ground_rings__Part f__part_ground_rings(tn_arr * v0, int32_t v1, double v2);
static inline int32_t f__outside_ground_rings(S_ground_rings__Part v0, S_ground_rings__Part v1, S_ground_rings__Part v2, S_ground_rings__Part v3, uint8_t v4);
static inline double f__metres_ground_rings(int64_t v0);
static inline uint8_t f_seen_ground_rings(S_ground_rings_Ring v0, S_ground_rings_GroundBlock v1, int32_t v2, int32_t v3, tn_arr * v4, int64_t v5, int64_t v6, int64_t v7, uint8_t v8);
static inline S_ivec2 f_seen_from(S_ground_rings_Ring v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, tn_arr * v9, int64_t v10, int64_t v11, int64_t v12, uint8_t v13);
static inline uint8_t f__draw_seen(S_ground_rings_Ring v0, tn_arr * v1, int32_t v2, S_ground_rings_BlockDraw v3, int32_t v4, int32_t v5, int32_t v6, tn_arr * v7, int64_t v8, int64_t v9, int64_t v10, uint8_t v11);
static inline int32_t f_number_land_passes(S_land_passes_LandWear v0);
static inline int32_t f__one_land_passes(uint8_t v0);
static inline uint8_t f__wide_land_passes(S_land_passes_LandWear v0);
static inline int32_t f__slots_land_passes(S_land_passes_LandWear v0);
static inline int32_t f__uniforms_land_passes(S_land_passes_LandWear v0);
static inline S_land_passes_LandTarget f_target_land_passes(S_land_passes_LandWear v0, int32_t v1);
static tn_str * f__name_land_passes(S_land_passes_LandWear v0);
static tn_str * f__light_name(S_land_passes_LandWear v0);
static inline S_land_passes_LandMade f_make_land_passes(S_gpu_Gpu * v0, S_land_passes_LandWear v1, int32_t v2, tn_str * v3, tn_str * v4, tn_str * v5);
static inline uint8_t f__captures(uint8_t v0);
static inline uint8_t f_strict(uint8_t v0);
static inline uint8_t f_strict_grains(S_land_passes_LandAsk v0);
static inline uint8_t f_lit_land_passes(S_land_passes_LandAsk v0);
static inline uint8_t f_may_land_passes(S_land_passes_LandAsk v0);
static inline S_land_passes_LandWear f_look_land_passes(S_land_passes_LandAsk v0, uint8_t v1, uint8_t v2, uint8_t v3);
static inline int32_t f_free_room(tn_arr * v0, int64_t v1);
static inline uint8_t f_good_mask(S_land_passes_LandMask v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline uint8_t f__whole_land_passes(float v0, float v1);
static inline uint8_t f_good_seams(tn_arr * v0, tn_arr * v1);
static inline S_land_passes_LandRuns f_runs_land_passes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_land_passes_LandSight v5, tn_arr * v6);
static inline int32_t f__word_land_passes(float v0);
static inline int32_t f_words_land_passes(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7);
static inline S_ivec2 f_shader_new_ivec2_int_int(int32_t v0, int32_t v1);
static inline float f_shader_fn_trunc_float(float v0);
static inline int32_t f_land_number(S_land_passes_LandWear v0) {
int32_t t_1 = f_number_land_passes(v0);
return t_1;
}
static inline S_land_passes_LandTarget f_land_target(S_land_passes_LandWear v0, int32_t v1) {
S_land_passes_LandTarget t_1 = f_target_land_passes(v0, v1);
return t_1;
}
static inline S_land_passes_LandMade f_land_make(void * v0, S_land_passes_LandWear v1, int32_t v2, tn_str * v3, tn_str * v4, tn_str * v5) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_land_passes_LandMade t_2 = f_make_land_passes(t_1, v1, v2, v3, v4, v5);
return t_2;
}
static inline uint8_t f_land_may(S_land_passes_LandAsk v0) {
uint8_t t_1 = f_may_land_passes(v0);
return t_1;
}
static inline S_land_passes_LandWear f_land_look(S_land_passes_LandAsk v0, uint8_t v1, uint8_t v2, uint8_t v3) {
S_land_passes_LandWear t_1 = f_look_land_passes(v0, v1, v2, v3);
return t_1;
}
static inline int32_t f_land_free(tn_arr * v0, int64_t v1) {
int32_t t_1 = f_free_room(v0, v1);
return t_1;
}
static inline uint8_t f_land_good_mask(S_land_passes_LandMask v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
uint8_t t_1 = f_good_mask(v0, v1, v2, v3, v4);
return t_1;
}
static inline uint8_t f_land_good_seams(tn_arr * v0, tn_arr * v1) {
uint8_t t_1 = f_good_seams(v0, v1);
return t_1;
}
static inline S_land_passes_LandRuns f_land_runs(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_land_passes_LandSight v5, tn_arr * v6) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_ks = ks; tn_ksd = 0;
S_land_passes_LandRuns t_1 = f_runs_land_passes(v0, v1, v2, v3, v4, v5, v6);
return t_1;
}
static inline int32_t f_land_words(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7) {
int32_t t_1 = f_words_land_passes(v0, v1, v2, v3, v4, v5, v6, v7);
return t_1;
}
static inline int64_t f_make_gpu(void * v0, int32_t v1, int64_t v2, tn_arr * v3, void * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4, v5, s6); }
static inline int64_t f_sources_gpu(void * v0, int32_t v1, tn_arr * v2, tn_str * v3, tn_str * v4, tn_str * v5, tn_str * v6, tn_str * v7, tn_str * v8) { char b3[64]; char *s3 = tn_cstr_at(v3, b3, 3); char b4[64]; char *s4 = tn_cstr_at(v4, b4, 4); char b5[64]; char *s5 = tn_cstr_at(v5, b5, 5); char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); char b7[64]; char *s7 = tn_cstr_at(v7, b7, 7); char b8[64]; char *s8 = tn_cstr_at(v8, b8, 8); return x_nemi_gpu_shader(v0, v1, v2->p, s3, s4, s5, s6, s7, s8); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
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
tn_arr * t_9 = tn_del_arr_new(0, 5, 8, 5164, 95126815054);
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
static inline S_gpu_draw_PipelineDesc * f_pipeline_desc(int32_t v0, tn_arr * v1, int32_t v2, tn_str * v3) {
tn_arr * t_1 = tn_del_arr_new(0, 1, 4, 5160, 95126815137);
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
tn_arr * t_35 = tn_del_arr_new(0, 18, 8, 5164, 95126815142);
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
static inline uint8_t f_box_seen_ground_rings(double v0, double v1, double v2, double v3, double v4, double v5, tn_arr * v6, uint8_t v7) {
S_ground_rings__Part v8;
S_ground_rings__Part v9;
S_ground_rings__Part v10;
S_ground_rings__Part v11;
S_ground_rings__Part v12;
S_ground_rings__Part v13;
S_ground_rings__Part v14;
int32_t v15;
uint8_t t_1 = ((uint8_t)tn_lt_f64(v3, v0));
if (!t_1) {
t_1 = ((uint8_t)tn_lt_f64(v4, v1));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = ((uint8_t)tn_lt_f64(v5, v2));
}
if (t_2) {
return 1;
}
S_ground_rings__Part t_3 = f__part_ground_rings(v6, 0, v0);
v8 = t_3;
S_ground_rings__Part t_4 = f__part_ground_rings(v6, 0, v3);
v9 = t_4;
S_ground_rings__Part t_5 = f__part_ground_rings(v6, 4, v1);
v10 = t_5;
S_ground_rings__Part t_6 = f__part_ground_rings(v6, 4, v4);
v11 = t_6;
S_ground_rings__Part t_7 = f__part_ground_rings(v6, 8, v2);
v12 = t_7;
S_ground_rings__Part t_8 = f__part_ground_rings(v6, 8, v5);
v13 = t_8;
S_ground_rings__Part t_9 = f__part_ground_rings(v6, 12, (1.0));
v14 = t_9;
int32_t t_10 = f__outside_ground_rings(v8, v10, v12, v14, v7);
v15 = t_10;
if ((v15 != 0)) {
int32_t t_11 = f__outside_ground_rings(v8, v10, v13, v14, v7);
v15 = (v15 & t_11);
}
if ((v15 != 0)) {
int32_t t_12 = f__outside_ground_rings(v8, v11, v12, v14, v7);
v15 = (v15 & t_12);
}
if ((v15 != 0)) {
int32_t t_13 = f__outside_ground_rings(v8, v11, v13, v14, v7);
v15 = (v15 & t_13);
}
if ((v15 != 0)) {
int32_t t_14 = f__outside_ground_rings(v9, v10, v12, v14, v7);
v15 = (v15 & t_14);
}
if ((v15 != 0)) {
int32_t t_15 = f__outside_ground_rings(v9, v10, v13, v14, v7);
v15 = (v15 & t_15);
}
if ((v15 != 0)) {
int32_t t_16 = f__outside_ground_rings(v9, v11, v12, v14, v7);
v15 = (v15 & t_16);
}
if ((v15 != 0)) {
int32_t t_17 = f__outside_ground_rings(v9, v11, v13, v14, v7);
v15 = (v15 & t_17);
}
return (v15 == 0);
}
static inline S_ground_rings__Part f__part_ground_rings(tn_arr * v0, int32_t v1, double v2) {
double v3;
double v4;
double v5;
double v6;
int64_t t_1 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_1 >= (uint64_t)v0->len, 0)) tn_panic(1, 130778399010, t_1, v0->len);
float t_2 = ((float *)v0->p)[t_1];
v3 = (((double)t_2) * v2);
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 1, &t_3), 0)) tn_panic(217, 130778399011, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 130778399011, t_4, v0->len);
float t_5 = ((float *)v0->p)[t_4];
v4 = (((double)t_5) * v2);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_6), 0)) tn_panic(217, 130778399012, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v0->len, 0)) tn_panic(1, 130778399012, t_7, v0->len);
float t_8 = ((float *)v0->p)[t_7];
v5 = (((double)t_8) * v2);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_9), 0)) tn_panic(217, 130778399013, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v0->len, 0)) tn_panic(1, 130778399013, t_10, v0->len);
float t_11 = ((float *)v0->p)[t_10];
v6 = (((double)t_11) * v2);
double t_12 = fabs(v3);
double t_13 = fabs(v4);
double t_14 = fabs(v5);
double t_15 = fabs(v6);
return ((S_ground_rings__Part){ .f0 = v3, .f1 = v4, .f2 = v5, .f3 = v6, .f4 = ((t_12 + t_13) + (t_14 + t_15)) });
}
static inline int32_t f__outside_ground_rings(S_ground_rings__Part v0, S_ground_rings__Part v1, S_ground_rings__Part v2, S_ground_rings__Part v3, uint8_t v4) {
double v5;
double v6;
double v7;
double v8;
double v9;
double v10;
double v11;
double t_1 = v0.f4;
double t_2 = v1.f4;
double t_3 = v2.f4;
double t_4 = v3.f4;
v5 = ((1.0) + ((t_1 + t_2) + (t_3 + t_4)));
if ((!(v5 < (1e308)))) {
return 0;
}
v6 = (- ((v5 * (2e-6)) + (1e-5)));
double t_5 = v0.f0;
double t_6 = v1.f0;
double t_7 = v2.f0;
double t_8 = v3.f0;
v7 = ((t_5 + t_6) + (t_7 + t_8));
double t_9 = v0.f1;
double t_10 = v1.f1;
double t_11 = v2.f1;
double t_12 = v3.f1;
v8 = ((t_9 + t_10) + (t_11 + t_12));
double t_13 = v0.f2;
double t_14 = v1.f2;
double t_15 = v2.f2;
double t_16 = v3.f2;
v9 = ((t_13 + t_14) + (t_15 + t_16));
double t_17 = v0.f3;
double t_18 = v1.f3;
double t_19 = v2.f3;
double t_20 = v3.f3;
v10 = ((t_17 + t_18) + (t_19 + t_20));
double t_21;
uint8_t t_22 = v4;
switch (t_22) {
case INT64_C(1):
{
t_21 = v9;
break;
}
default: {
t_21 = (v10 + v9);
break;
}
}
v11 = t_21;
int32_t t_23;
uint8_t t_24 = ((uint8_t)tn_lt_f64((v10 + v7), v6));
switch (t_24) {
case INT64_C(1):
{
t_23 = 1;
break;
}
default: {
t_23 = 0;
break;
}
}
int32_t t_25;
uint8_t t_26 = ((uint8_t)tn_lt_f64((v10 - v7), v6));
switch (t_26) {
case INT64_C(1):
{
t_25 = 2;
break;
}
default: {
t_25 = 0;
break;
}
}
int32_t t_27;
uint8_t t_28 = ((uint8_t)tn_lt_f64((v10 + v8), v6));
switch (t_28) {
case INT64_C(1):
{
t_27 = 4;
break;
}
default: {
t_27 = 0;
break;
}
}
int32_t t_29;
uint8_t t_30 = ((uint8_t)tn_lt_f64((v10 - v8), v6));
switch (t_30) {
case INT64_C(1):
{
t_29 = 8;
break;
}
default: {
t_29 = 0;
break;
}
}
int32_t t_31;
uint8_t t_32 = ((uint8_t)tn_lt_f64(v11, v6));
switch (t_32) {
case INT64_C(1):
{
t_31 = 16;
break;
}
default: {
t_31 = 0;
break;
}
}
int32_t t_33;
uint8_t t_34 = ((uint8_t)tn_lt_f64((v10 - v9), v6));
switch (t_34) {
case INT64_C(1):
{
t_33 = 32;
break;
}
default: {
t_33 = 0;
break;
}
}
return (((((t_23 | t_25) | t_27) | t_29) | t_31) | t_33);
}
static inline double f__metres_ground_rings(int64_t v0) {
return ((double)(((float)v0) * (0.01f)));
}
static inline uint8_t f_seen_ground_rings(S_ground_rings_Ring v0, S_ground_rings_GroundBlock v1, int32_t v2, int32_t v3, tn_arr * v4, int64_t v5, int64_t v6, int64_t v7, uint8_t v8) {
float v9;
uint8_t t_1 = (v2 > v3);
if (!t_1) {
t_1 = (v5 < (- INT64_C(1000000000)));
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v5 > INT64_C(1000000000));
}
uint8_t t_3 = t_2;
if (!t_3) {
t_3 = (v7 < (- INT64_C(1000000000)));
}
uint8_t t_4 = t_3;
if (!t_4) {
t_4 = (v7 > INT64_C(1000000000));
}
uint8_t t_5 = t_4;
if (!t_5) {
t_5 = (v6 < INT64_C(-2147483648));
}
uint8_t t_6 = t_5;
if (!t_6) {
t_6 = (v6 > INT64_C(2147483647));
}
if (t_6) {
return 1;
}
v9 = (((float)v6) * (0.01f));
int64_t t_7 = v0.f0;
int32_t t_8 = v1.f3;
int64_t t_9 = v0.f2;
double t_10 = f__metres_ground_rings(((t_7 - v5) + (((int64_t)((int64_t)t_8)) * t_9)));
int64_t t_11 = v0.f1;
int32_t t_12 = v1.f4;
int64_t t_13 = v0.f2;
double t_14 = f__metres_ground_rings(((t_11 - v7) + (((int64_t)((int64_t)t_12)) * t_13)));
int64_t t_15 = v0.f0;
int32_t t_16 = v1.f5;
int64_t t_17 = v0.f2;
double t_18 = f__metres_ground_rings(((t_15 - v5) + (((int64_t)((int64_t)t_16)) * t_17)));
int64_t t_19 = v0.f1;
int32_t t_20 = v1.f6;
int64_t t_21 = v0.f2;
double t_22 = f__metres_ground_rings(((t_19 - v7) + (((int64_t)((int64_t)t_20)) * t_21)));
uint8_t t_23 = f_box_seen_ground_rings(t_10, ((double)((((float)v2) * (0.01f)) - v9)), t_14, t_18, ((double)((((float)v3) * (0.01f)) - v9)), t_22, v4, v8);
return t_23;
}
static inline S_ivec2 f_seen_from(S_ground_rings_Ring v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, int32_t v7, int32_t v8, tn_arr * v9, int64_t v10, int64_t v11, int64_t v12, uint8_t v13) {
int32_t v14;
int32_t v15;
v14 = v4;
for (;;) {
uint8_t t_1 = (v14 < v5);
if (t_1) {
int64_t t_2 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)v3->len, 0)) tn_panic(1, 130778399067, t_2, v3->len);
S_ground_rings_BlockDraw t_3 = ((S_ground_rings_BlockDraw *)v3->p)[t_2];
uint8_t t_4 = f__draw_seen(v0, v1, v2, t_3, v6, v7, v8, v9, v10, v11, v12, v13);
t_1 = (!t_4);
}
if (!t_1) break;
v14 = (v14 + 1);
}


if ((v14 == v5)) {
S_ivec2 t_5 = f_shader_new_ivec2_int_int(v5, v5);
return t_5;
}
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(v5, 1, &t_6), 0)) tn_panic(217, 130778399069, 0, 0);
v15 = t_6;
for (;;) {
uint8_t t_7 = (v15 > v14);
if (t_7) {
int64_t t_8 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 130778399070, t_8, v3->len);
S_ground_rings_BlockDraw t_9 = ((S_ground_rings_BlockDraw *)v3->p)[t_8];
uint8_t t_10 = f__draw_seen(v0, v1, v2, t_9, v6, v7, v8, v9, v10, v11, v12, v13);
t_7 = (!t_10);
}
if (!t_7) break;
v15 = (v15 - 1);
}


S_ivec2 t_11 = f_shader_new_ivec2_int_int(v14, v15);
return t_11;
}
static inline uint8_t f__draw_seen(S_ground_rings_Ring v0, tn_arr * v1, int32_t v2, S_ground_rings_BlockDraw v3, int32_t v4, int32_t v5, int32_t v6, tn_arr * v7, int64_t v8, int64_t v9, int64_t v10, uint8_t v11) {
int32_t t_1 = v3.f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v2, t_1, &t_2), 0)) tn_panic(217, 130778399075, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v1->len, 0)) tn_panic(1, 130778399075, t_3, v1->len);
S_ground_rings_GroundBlock t_4 = ((S_ground_rings_GroundBlock *)v1->p)[t_3];
int32_t t_5 = v3.f2;
int32_t t_6; if (__builtin_expect(__builtin_sub_overflow(t_5, v4, &t_6), 0)) tn_panic(217, 130778399075, 0, 0);
int32_t t_7 = v5 < t_6 ? v5 : t_6;
int32_t t_8 = v3.f3;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, v4, &t_9), 0)) tn_panic(217, 130778399075, 0, 0);
int32_t t_10 = v6 > t_9 ? v6 : t_9;
uint8_t t_11 = f_seen_ground_rings(v0, t_4, t_7, t_10, v7, v8, v9, v10, v11);
return t_11;
}
static inline int32_t f_number_land_passes(S_land_passes_LandWear v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
uint8_t v5;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2;
uint8_t t_3 = v0.f0;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(0):
{
t_2 = 0;
break;
}
case INT64_C(1):
{
t_2 = 1;
break;
}
case INT64_C(2):
{
t_2 = 2;
break;
}
case INT64_C(3):
{
t_2 = 3;
break;
}
case INT64_C(4):
{
t_2 = 4;
break;
}
case INT64_C(5):
{
t_2 = 5;
break;
}
default: __builtin_unreachable();
}
v1 = t_2;
int32_t t_5;
uint8_t t_6 = v0.f1;
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(0):
{
t_5 = 0;
break;
}
case INT64_C(1):
{
t_5 = 1;
break;
}
case INT64_C(2):
{
t_5 = 2;
break;
}
case INT64_C(3):
{
t_5 = 3;
break;
}
default: __builtin_unreachable();
}
v2 = t_5;
int32_t t_8;
uint8_t t_9 = v0.f2;
uint8_t t_10 = t_9;
switch (t_10) {
case INT64_C(0):
{
t_8 = 0;
break;
}
case INT64_C(1):
{
t_8 = 1;
break;
}
case INT64_C(2):
{
t_8 = 2;
break;
}
case INT64_C(3):
{
t_8 = 3;
break;
}
default: __builtin_unreachable();
}
v3 = t_8;
int32_t t_11; if (__builtin_expect(__builtin_mul_overflow(8, v2, &t_11), 0)) tn_panic(217, 15216934966, 0, 0);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, t_11, &t_12), 0)) tn_panic(217, 15216934966, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(32, v3, &t_13), 0)) tn_panic(217, 15216934966, 0, 0);
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(t_12, t_13, &t_14), 0)) tn_panic(217, 15216934966, 0, 0);
v4 = t_14;
uint8_t t_15 = v0.f3;
uint8_t t_16 = v0.f4;
uint8_t t_17 = v0.f5;
uint8_t t_18 = v0.f6;
uint8_t t_19 = v0.f7;
tn_arr * t_20 = tn_del_arr_new(0, 5, 1, 5167, 15216934967);
((tn_u8 *)t_20->p)[0] = t_15;
((tn_u8 *)t_20->p)[1] = t_16;
((tn_u8 *)t_20->p)[2] = t_17;
((tn_u8 *)t_20->p)[3] = t_18;
((tn_u8 *)t_20->p)[4] = t_19;
tn_arr * t_21 = t_20;
int32_t t_22 = t_21->len;
for (int64_t it_21 = 0; it_21 < t_22; it_21++) {
v5 = ((tn_u8 *)t_21->p)[it_21];
int32_t t_23; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_23), 0)) tn_panic(217, 15216934967, 0, 0);
int32_t t_24 = f__one_land_passes(v5);
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(t_23, t_24, &t_25), 0)) tn_panic(217, 15216934967, 0, 0);
v4 = t_25;
}


int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v4, 2, &t_26), 0)) tn_panic(217, 15216934968, 0, 0);
uint8_t t_27 = v0.f8;
uint8_t t_28 = t_27;
if (t_28) {
uint8_t t_29 = f__wide_land_passes(v0);
t_28 = t_29;
}
int32_t t_30 = f__one_land_passes(t_28);
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(t_26, t_30, &t_31), 0)) tn_panic(217, 15216934968, 0, 0);
int32_t t_32 = t_31;
tn_release(mark); tn_del_out(dr_1); return t_32;
}
static inline int32_t f__one_land_passes(uint8_t v0) {
int32_t t_1;
uint8_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = 1;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline uint8_t f__wide_land_passes(S_land_passes_LandWear v0) {
uint8_t t_1 = v0.f1;
uint8_t t_2 = (t_1 == 2);
if (!t_2) {
uint8_t t_3 = v0.f1;
t_2 = (t_3 == 3);
}
return t_2;
}
static inline int32_t f__slots_land_passes(S_land_passes_LandWear v0) {
int32_t v1;
uint8_t t_1 = v0.f0;
uint8_t t_2 = (t_1 == 4);
if (!t_2) {
uint8_t t_3 = v0.f0;
t_2 = (t_3 == 5);
}
if (t_2) {
int32_t t_4;
uint8_t t_5 = v0.f3;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = 0;
break;
}
default: {
t_4 = 2;
break;
}
}
return t_4;
}
uint8_t t_7 = v0.f2;
uint8_t t_8 = (t_7 == 2);
if (!t_8) {
uint8_t t_9 = v0.f2;
t_8 = (t_9 == 3);
}
if (t_8) {
return 15;
}
int32_t t_10;
uint8_t t_11 = v0.f4;
uint8_t t_12 = t_11;
if (t_12) {
uint8_t t_13 = v0.f0;
t_12 = (t_13 != 3);
}
uint8_t t_14 = t_12;
switch (t_14) {
case INT64_C(1):
{
t_10 = 13;
break;
}
default: {
t_10 = 7;
break;
}
}
v1 = t_10;
uint8_t t_15 = v0.f5;
int32_t t_16 = f__one_land_passes(t_15);
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v1, t_16, &t_17), 0)) tn_panic(217, 15216934983, 0, 0);
uint8_t t_18 = v0.f7;
int32_t t_19 = f__one_land_passes(t_18);
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(t_17, t_19, &t_20), 0)) tn_panic(217, 15216934983, 0, 0);
return t_20;
}
static inline int32_t f__uniforms_land_passes(S_land_passes_LandWear v0) {
uint8_t t_1 = v0.f0;
uint8_t t_2 = (t_1 == 4);
if (!t_2) {
uint8_t t_3 = v0.f0;
t_2 = (t_3 == 5);
}
if (t_2) {
return 1;
}
uint8_t t_4 = v0.f1;
if ((t_4 != 0)) {
return 8;
}
uint8_t t_5 = v0.f7;
uint8_t t_6 = t_5;
if (!t_6) {
uint8_t t_7 = v0.f2;
t_6 = (t_7 != 0);
}
if (t_6) {
return 7;
}
uint8_t t_8 = v0.f6;
if (t_8) {
return 6;
}
uint8_t t_9 = v0.f5;
if (t_9) {
return 5;
}
int32_t t_10;
uint8_t t_11 = v0.f4;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = 4;
break;
}
default: {
t_10 = 3;
break;
}
}
return t_10;
}
static inline S_land_passes_LandTarget f_target_land_passes(S_land_passes_LandWear v0, int32_t v1) {
int32_t v2;
int32_t t_1;
uint8_t t_2 = v0.f0;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(5):
{
t_1 = 0;
break;
}
case INT64_C(3):
{
t_1 = 0;
break;
}
case INT64_C(4):
{
t_1 = v1;
break;
}
case INT64_C(1):
{
t_1 = 12;
break;
}
case INT64_C(2):
{
t_1 = 12;
break;
}
case INT64_C(0):
{
int32_t t_4;
uint8_t t_5 = v0.f1;
uint8_t t_6 = (t_5 == 1);
if (!t_6) {
uint8_t t_7 = f__wide_land_passes(v0);
uint8_t t_8 = t_7;
if (t_8) {
uint8_t t_9 = v0.f8;
t_8 = t_9;
}
t_6 = t_8;
}
uint8_t t_10 = t_6;
switch (t_10) {
case INT64_C(1):
{
t_4 = 3;
break;
}
default: {
int32_t t_11;
uint8_t t_12 = v0.f1;
uint8_t t_13 = (t_12 != 0);
if (!t_13) {
uint8_t t_14 = v0.f2;
t_13 = (t_14 != 0);
}
uint8_t t_15 = t_13;
switch (t_15) {
case INT64_C(1):
{
t_11 = 12;
break;
}
default: {
t_11 = v1;
break;
}
}
t_4 = t_11;
break;
}
}
t_1 = t_4;
break;
}
default: __builtin_unreachable();
}
v2 = t_1;
int32_t t_16 = f__slots_land_passes(v0);
int32_t t_17 = f__uniforms_land_passes(v0);
uint8_t t_18 = f__wide_land_passes(v0);
return ((S_land_passes_LandTarget){ .f0 = t_16, .f1 = t_17, .f2 = v2, .f3 = t_18 });
}
static tn_str * f__name_land_passes(S_land_passes_LandWear v0) {
uint8_t v1;
uint8_t t_1 = v0.f2;
v1 = (t_1 != 0);
tn_str * t_2;
uint8_t t_3 = v0.f0;
uint8_t t_4 = t_3;
switch (t_4) {
case INT64_C(4):
{
tn_str * t_5;
uint8_t t_6 = v0.f3;
uint8_t t_7 = t_6;
switch (t_7) {
case INT64_C(1):
{
static const struct { int32_t len; char d[35]; } s_8 = { 34, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,116,114,97,110,115,105,116,105,111,110,32,115,117,114,102,97,99,101,0 } };
t_5 = ((tn_str *)&s_8);
break;
}
default: {
static const struct { int32_t len; char d[24]; } s_9 = { 23, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,115,117,114,102,97,99,101,0 } };
t_5 = ((tn_str *)&s_9);
break;
}
}
t_2 = t_5;
break;
}
case INT64_C(5):
{
tn_str * t_10;
uint8_t t_11 = v0.f3;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
static const struct { int32_t len; char d[33]; } s_13 = { 32, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,116,114,97,110,115,105,116,105,111,110,32,100,101,112,116,104,0 } };
t_10 = ((tn_str *)&s_13);
break;
}
default: {
static const struct { int32_t len; char d[22]; } s_14 = { 21, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,100,101,112,116,104,0 } };
t_10 = ((tn_str *)&s_14);
break;
}
}
t_2 = t_10;
break;
}
case INT64_C(3):
{
static const struct { int32_t len; char d[28]; } s_15 = { 27, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,86,84,32,102,101,101,100,98,97,99,107,0 } };
t_2 = ((tn_str *)&s_15);
break;
}
case INT64_C(1):
{
tn_str * t_16;
uint8_t t_17 = v1;
switch (t_17) {
case INT64_C(1):
{
static const struct { int32_t len; char d[40]; } s_18 = { 39, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,77,65,67,82,79,32,109,97,116,101,114,105,97,108,32,114,101,99,101,105,118,101,114,0 } };
t_16 = ((tn_str *)&s_18);
break;
}
default: {
static const struct { int32_t len; char d[34]; } s_19 = { 33, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,109,97,116,101,114,105,97,108,32,114,101,99,101,105,118,101,114,0 } };
t_16 = ((tn_str *)&s_19);
break;
}
}
t_2 = t_16;
break;
}
case INT64_C(2):
{
tn_str * t_20;
uint8_t t_21 = v1;
switch (t_21) {
case INT64_C(1):
{
static const struct { int32_t len; char d[39]; } s_22 = { 38, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,77,65,67,82,79,32,115,117,114,102,97,99,101,32,114,101,99,101,105,118,101,114,0 } };
t_20 = ((tn_str *)&s_22);
break;
}
default: {
static const struct { int32_t len; char d[33]; } s_23 = { 32, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,115,117,114,102,97,99,101,32,114,101,99,101,105,118,101,114,0 } };
t_20 = ((tn_str *)&s_23);
break;
}
}
t_2 = t_20;
break;
}
case INT64_C(0):
{
tn_str * t_24 = f__light_name(v0);
t_2 = t_24;
break;
}
default: __builtin_unreachable();
}
return t_2;
}
static tn_str * f__light_name(S_land_passes_LandWear v0) {
uint8_t t_1 = v0.f2;
if ((t_1 == 3)) {
static const struct { int32_t len; char d[33]; } s_2 = { 32, { 67,108,105,112,109,97,112,32,77,65,67,82,79,32,100,105,115,112,108,97,99,101,100,32,114,101,115,105,100,117,97,108,0 } };
return ((tn_str *)&s_2);
}
uint8_t t_3 = v0.f2;
if ((t_3 == 2)) {
static const struct { int32_t len; char d[31]; } s_4 = { 30, { 67,108,105,112,109,97,112,32,77,65,67,82,79,32,99,97,110,111,110,105,99,97,108,32,114,101,108,105,101,102,0 } };
return ((tn_str *)&s_4);
}
uint8_t t_5 = v0.f2;
if ((t_5 == 1)) {
static const struct { int32_t len; char d[30]; } s_6 = { 29, { 67,108,105,112,109,97,112,32,77,65,67,82,79,32,99,97,110,111,110,105,99,97,108,32,103,114,97,105,110,0 } };
return ((tn_str *)&s_6);
}
uint8_t t_7 = v0.f1;
if ((t_7 != 0)) {
static const struct { int32_t len; char d[30]; } s_8 = { 29, { 67,108,105,112,109,97,112,32,77,65,67,82,79,32,111,99,99,108,117,100,101,114,32,114,101,112,108,97,121,0 } };
return ((tn_str *)&s_8);
}
uint8_t t_9 = v0.f7;
if (t_9) {
static const struct { int32_t len; char d[29]; } s_10 = { 28, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,108,111,99,97,108,32,108,105,103,104,116,115,0 } };
return ((tn_str *)&s_10);
}
uint8_t t_11 = v0.f4;
if (t_11) {
static const struct { int32_t len; char d[23]; } s_12 = { 22, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,86,84,32,80,66,82,0 } };
return ((tn_str *)&s_12);
}
tn_str * t_13;
uint8_t t_14 = v0.f3;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
static const struct { int32_t len; char d[25]; } s_16 = { 24, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,80,66,82,32,115,101,97,109,0 } };
t_13 = ((tn_str *)&s_16);
break;
}
default: {
static const struct { int32_t len; char d[28]; } s_17 = { 27, { 71,101,111,109,101,116,114,121,67,108,105,112,109,97,112,32,80,66,82,32,115,117,114,102,97,99,101,0 } };
t_13 = ((tn_str *)&s_17);
break;
}
}
return t_13;
}
static inline S_land_passes_LandMade f_make_land_passes(S_gpu_Gpu * v0, S_land_passes_LandWear v1, int32_t v2, tn_str * v3, tn_str * v4, tn_str * v5) {
S_land_passes_LandTarget v6;
S_gpu_draw_ShaderDesc * v7;
int32_t v8;
tn_arr * v9;
tn_arr * v10;
S_gpu_draw_PipelineDesc * v11;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_land_passes_LandTarget t_2 = f_target_land_passes(v1, v2);
v6 = t_2;
tn_str * t_3 = f__name_land_passes(v1);
int32_t t_4 = v6.f0;
int32_t t_5 = v6.f1;
S_gpu_draw_ShaderDesc * t_6 = f_Shader_desc(v3, v4, v5, t_3, t_4, t_5);
v7 = t_6;
uint8_t t_7 = v1.f0;
uint8_t t_8 = (t_7 != 5);
if (t_8) {
uint8_t t_9 = v1.f0;
t_8 = (t_9 != 3);
}
uint8_t t_10 = t_8;
if (t_10) {
int32_t t_11 = v6.f2;
t_10 = (t_11 != 0);
}
uint8_t t_12 = t_10;
if (t_12) {
int32_t t_13 = v6.f2;
t_12 = (t_13 != 11);
}
v7->f8 = t_12;
int32_t t_14 = f_create_shader(v0, v7);
v8 = t_14;
if ((v8 == 0)) {
S_land_passes_LandMade t_15 = ((S_land_passes_LandMade){ .f0 = 0, .f1 = 0 });
tn_release(mark); tn_del_out(dr_1); return t_15;
}
tn_arr * t_16 = tn_arr_new(1, sizeof(S_gpu_draw_Attribute), 15216935040);
((S_gpu_draw_Attribute *)t_16->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 0, .f2 = 0 });
v9 = t_16;
tn_arr * t_17 = tn_arr_new(2, sizeof(S_gpu_draw_Attribute), 15216935041);
((S_gpu_draw_Attribute *)t_17->p)[0] = ((S_gpu_draw_Attribute){ .f0 = 0, .f1 = 2, .f2 = 0 });
((S_gpu_draw_Attribute *)t_17->p)[1] = ((S_gpu_draw_Attribute){ .f0 = 1, .f1 = 0, .f2 = 16 });
v10 = t_17;
tn_arr * t_18;
uint8_t t_19 = v1.f3;
uint8_t t_20 = t_19;
switch (t_20) {
case INT64_C(1):
{
t_18 = v10;
break;
}
default: {
t_18 = v9;
break;
}
}
int32_t t_21;
uint8_t t_22 = v1.f3;
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
t_21 = 24;
break;
}
default: {
t_21 = 8;
break;
}
}
tn_str * t_24 = f__name_land_passes(v1);
S_gpu_draw_PipelineDesc * t_25 = f_pipeline_desc(v8, t_18, t_21, t_24);
v11 = t_25;
v11->f4 = 2;
v11->f5 = 0;
tn_arr * t_26;
uint8_t t_27 = v6.f3;
uint8_t t_28 = t_27;
switch (t_28) {
case INT64_C(1):
{
int32_t t_29 = v6.f2;
tn_arr * t_30 = tn_del_arr_new(0, 2, 4, 5160, 15216935045);
((int32_t *)t_30->p)[0] = t_29;
((int32_t *)t_30->p)[1] = 3;
t_26 = t_30;
break;
}
default: {
int32_t t_31 = v6.f2;
tn_arr * t_32 = tn_del_arr_new(0, 1, 4, 5160, 15216935045);
((int32_t *)t_32->p)[0] = t_31;
t_26 = t_32;
break;
}
}
v11->f17 = t_26;
uint8_t t_33 = v1.f0;
v11->f9 = (t_33 != 5);
uint8_t t_34 = v1.f0;
v11->f10 = (t_34 == 5);
int32_t t_35 = f_create_pipeline(v0, v11);
S_land_passes_LandMade t_36 = ((S_land_passes_LandMade){ .f0 = v8, .f1 = t_35 });
tn_release(mark); tn_del_out(dr_1); return t_36;
}
static inline uint8_t f__captures(uint8_t v0) {
uint8_t t_1 = (v0 == 3);
if (!t_1) {
t_1 = (v0 == 4);
}
return t_1;
}
static inline uint8_t f_strict(uint8_t v0) {
uint8_t t_1 = (v0 != 0);
if (t_1) {
t_1 = (v0 != 1);
}
uint8_t t_2 = t_1;
if (t_2) {
t_2 = (v0 != 2);
}
return t_2;
}
static inline uint8_t f_strict_grains(S_land_passes_LandAsk v0) {
uint8_t t_1 = v0.f3;
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = v0.f16;
t_2 = t_3;
}
uint8_t t_4 = t_2;
if (t_4) {
uint8_t t_5 = v0.f0;
uint8_t t_6 = f__captures(t_5);
uint8_t t_7 = t_6;
if (!t_7) {
uint8_t t_8 = v0.f0;
t_7 = (t_8 == 9);
}
t_4 = t_7;
}
return t_4;
}
static inline uint8_t f_lit_land_passes(S_land_passes_LandAsk v0) {
uint8_t t_1 = v0.f8;
uint8_t t_2 = t_1;
if (t_2) {
uint8_t t_3 = v0.f0;
t_2 = (t_3 != 2);
}
return t_2;
}
static inline uint8_t f_may_land_passes(S_land_passes_LandAsk v0) {
uint8_t v1;
uint8_t v2;
uint8_t v3;
int32_t t_1 = v0.f1;
v1 = (t_1 == 12);
uint8_t t_2 = v1;
if (!t_2) {
int32_t t_3 = v0.f1;
t_2 = (t_3 == 0);
}
v2 = t_2;
uint8_t t_4 = v0.f0;
v3 = t_4;
uint8_t t_5 = f_strict(v3);
uint8_t t_6 = t_5;
if (t_6) {
t_6 = (v3 != 5);
}
uint8_t t_7 = t_6;
if (t_7) {
uint8_t t_8 = v0.f9;
uint8_t t_9 = (!t_8);
if (!t_9) {
uint8_t t_10 = v0.f4;
t_9 = t_10;
}
uint8_t t_11 = t_9;
if (!t_11) {
uint8_t t_12 = v0.f16;
uint8_t t_13 = t_12;
if (t_13) {
uint8_t t_14 = f_strict_grains(v0);
t_13 = (!t_14);
}
t_11 = t_13;
}
t_7 = t_11;
}
if (t_7) {
return 0;
}
uint8_t t_15 = f_strict_grains(v0);
uint8_t t_16 = t_15;
if (t_16) {
uint8_t t_17 = v0.f15;
uint8_t t_18 = t_17;
if (!t_18) {
uint8_t t_19 = v0.f18;
t_18 = t_19;
}
uint8_t t_20 = t_18;
if (!t_20) {
uint8_t t_21 = v0.f10;
t_20 = t_21;
}
uint8_t t_22 = t_20;
if (!t_22) {
uint8_t t_23 = v0.f13;
t_22 = t_23;
}
uint8_t t_24 = t_22;
if (!t_24) {
uint8_t t_25 = v0.f12;
t_24 = (!t_25);
}
uint8_t t_26 = t_24;
if (!t_26) {
uint8_t t_27 = v0.f19;
t_26 = t_27;
}
t_16 = t_26;
}
if (t_16) {
return 0;
}
uint8_t t_28 = (v3 == 9);
if (!t_28) {
t_28 = (v3 == 7);
}
uint8_t t_29 = t_28;
if (t_29) {
t_29 = (!v1);
}
if (t_29) {
return 0;
}
uint8_t t_30 = (v3 == 8);
if (!t_30) {
t_30 = (v3 == 6);
}
uint8_t t_31 = t_30;
if (t_31) {
t_31 = (!v2);
}
if (t_31) {
return 0;
}
uint8_t t_32 = v0.f6;
uint8_t t_33 = ((v3 == 8) != t_32);
if (!t_33) {
uint8_t t_34 = v0.f7;
t_33 = ((v3 == 2) != t_34);
}
if (t_33) {
return 0;
}
uint8_t t_35 = (v3 == 7);
if (t_35) {
uint8_t t_36 = v0.f10;
t_35 = t_36;
}
if (t_35) {
return 0;
}
uint8_t t_37 = (v3 == 5);
if (t_37) {
uint8_t t_38 = v0.f8;
uint8_t t_39 = t_38;
if (!t_39) {
uint8_t t_40 = v0.f4;
t_39 = t_40;
}
uint8_t t_41 = t_39;
if (!t_41) {
uint8_t t_42 = v0.f16;
t_41 = t_42;
}
uint8_t t_43 = t_41;
if (!t_43) {
uint8_t t_44 = v0.f5;
t_43 = t_44;
}
t_37 = t_43;
}
if (t_37) {
return 0;
}
uint8_t t_45 = f_strict(v3);
uint8_t t_46 = t_45;
if (t_46) {
uint8_t t_47 = f__captures(v3);
t_46 = (!t_47);
}
uint8_t t_48 = t_46;
if (t_48) {
uint8_t t_49 = v0.f2;
t_48 = (!t_49);
}
if (t_48) {
return 0;
}
uint8_t t_50 = (v3 == 2);
if (t_50) {
uint8_t t_51 = v0.f8;
t_50 = (!t_51);
}
if (t_50) {
return 0;
}
uint8_t t_52 = f_lit_land_passes(v0);
uint8_t t_53 = (!t_52);
if (!t_53) {
uint8_t t_54 = v0.f5;
uint8_t t_55 = t_54;
if (t_55) {
t_55 = (v3 != 1);
}
t_53 = t_55;
}
return t_53;
}
static inline S_land_passes_LandWear f_look_land_passes(S_land_passes_LandAsk v0, uint8_t v1, uint8_t v2, uint8_t v3) {
uint8_t v4;
uint8_t v5;
uint8_t v6;
uint8_t t_1;
uint8_t t_2 = v0.f0;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 5;
break;
}
case INT64_C(5):
{
t_1 = 5;
break;
}
case INT64_C(2):
{
t_1 = 3;
break;
}
case INT64_C(3):
{
t_1 = 1;
break;
}
case INT64_C(4):
{
t_1 = 2;
break;
}
default: {
uint8_t t_4;
uint8_t t_5 = v0.f8;
uint8_t t_6 = t_5;
switch (t_6) {
case INT64_C(1):
{
t_4 = 0;
break;
}
default: {
t_4 = 4;
break;
}
}
t_1 = t_4;
break;
}
}
v4 = t_1;
uint8_t t_7 = (v4 == 4);
if (!t_7) {
t_7 = (v4 == 5);
}
v5 = t_7;
uint8_t t_8;
uint8_t t_9 = (!v2);
switch (t_9) {
case INT64_C(1):
{
t_8 = 0;
break;
}
default: {
uint8_t t_10;
uint8_t t_11 = v0.f18;
uint8_t t_12 = t_11;
switch (t_12) {
case INT64_C(1):
{
t_10 = 3;
break;
}
default: {
uint8_t t_13;
uint8_t t_14 = v0.f17;
uint8_t t_15 = t_14;
switch (t_15) {
case INT64_C(1):
{
t_13 = 2;
break;
}
default: {
t_13 = 1;
break;
}
}
t_10 = t_13;
break;
}
}
t_8 = t_10;
break;
}
}
v6 = t_8;
uint8_t t_16 = (!v5);
if (t_16) {
uint8_t t_17 = v1;
if (!t_17) {
t_17 = (v4 == 3);
}
t_16 = t_17;
}
uint8_t t_18 = (!v5);
if (t_18) {
uint8_t t_19 = v0.f13;
t_18 = t_19;
}
uint8_t t_20 = (!v5);
if (t_20) {
t_20 = (v4 != 3);
}
uint8_t t_21 = t_20;
if (t_21) {
uint8_t t_22 = v0.f14;
t_21 = t_22;
}
uint8_t t_23 = v0.f0;
S_land_passes_LandWear t_24 = (S_land_passes_LandWear){ .f0 = v4, .f1 = 0, .f2 = v6, .f3 = v3, .f4 = t_16, .f5 = t_18, .f6 = t_21, .f7 = (t_23 == 8), .f8 = 0 };
return t_24;
}
static inline int32_t f_free_room(tn_arr * v0, int64_t v1) {
int32_t v2;
int32_t v3;
S_land_passes_LandRoom v4;
v2 = (-1);
int32_t t_1 = v0->len;
int32_t t_2 = t_1;
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_2, l_3), 1), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) {
S_land_passes_LandRoom t_4 = ((S_land_passes_LandRoom *)d_3)[(int64_t)v3];
v4 = t_4;
int32_t t_5 = v4.f1;
uint8_t t_6 = (t_5 >= 0);
if (t_6) {
int64_t t_7 = v4.f0;
t_6 = (t_7 <= v1);
}
uint8_t t_8 = t_6;
if (t_8) {
uint8_t t_9 = (v2 < 0);
if (!t_9) {
int32_t t_10 = v4.f1;
int64_t t_11 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 15216935125, t_11, l_3);
int32_t t_12 = ((S_land_passes_LandRoom *)d_3)[t_11].f1;
t_9 = (t_10 > t_12);
}
t_8 = t_9;
}
if (t_8) {
v2 = v3;
}
}
} else {
for (v3 = 0; v3 < t_2; v3++) {
int64_t t_13 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_3, 0)) tn_panic(1, 15216935124, t_13, l_3);
S_land_passes_LandRoom t_14 = ((S_land_passes_LandRoom *)d_3)[t_13];
v4 = t_14;
int32_t t_15 = v4.f1;
uint8_t t_16 = (t_15 >= 0);
if (t_16) {
int64_t t_17 = v4.f0;
t_16 = (t_17 <= v1);
}
uint8_t t_18 = t_16;
if (t_18) {
uint8_t t_19 = (v2 < 0);
if (!t_19) {
int32_t t_20 = v4.f1;
int64_t t_21 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_3, 0)) tn_panic(1, 15216935125, t_21, l_3);
int32_t t_22 = ((S_land_passes_LandRoom *)d_3)[t_21].f1;
t_19 = (t_20 > t_22);
}
t_18 = t_19;
}
if (t_18) {
v2 = v3;
}
}

}

return v2;
}
static inline uint8_t f_good_mask(S_land_passes_LandMask v0, int32_t v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
S_ground_rings_BlockDraw v6;
int32_t v7;
S_ground_rings_BlockDraw v8;
int32_t t_1 = v4->len;
uint8_t t_2 = (t_1 == 0);
if (t_2) {
int32_t t_3 = v0.f3;
t_2 = (t_3 == 0);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v0.f2;
t_4 = (t_5 == 0);
}
uint8_t t_6 = t_4;
if (!t_6) {
uint8_t t_7 = v0.f5;
t_6 = (!t_7);
}
uint8_t t_8 = t_6;
if (!t_8) {
int64_t t_9 = v0.f0;
t_8 = (t_9 <= INT64_C(0));
}
uint8_t t_10 = t_8;
if (!t_10) {
int64_t t_11 = v0.f0;
t_10 = (t_11 > INT64_C(409600));
}
if (t_10) {
return 0;
}
float t_12 = v0.f1;
uint8_t t_13 = (t_12 >= (0.0f));
if (t_13) {
float t_14 = v0.f1;
int32_t t_15; if (__builtin_expect(__builtin_sub_overflow(v1, 1, &t_15), 0)) tn_panic(217, 15216935142, 0, 0);
t_13 = (t_14 <= ((float)t_15));
}
uint8_t t_16 = (!t_13);
if (!t_16) {
int32_t t_17 = v0.f3;
int32_t t_18 = v0.f4;
t_16 = ((t_17 == 0) != (t_18 == 0));
}
uint8_t t_19 = t_16;
if (!t_19) {
int32_t t_20 = v0.f3;
uint8_t t_21 = (t_20 > 0);
if (t_21) {
float t_22 = v0.f1;
t_21 = (t_22 != (0.0f));
}
t_19 = t_21;
}
if (t_19) {
return 0;
}
int32_t t_23 = v4->len;
int32_t t_24 = t_23;
int64_t l_25 = v4->len; void *d_25 = (void *)v4->p;
int64_t l_26 = v2->len; void *d_26 = (void *)v2->p;
int64_t l_27 = v3->len; void *d_27 = (void *)v3->p;
int64_t t_28 = 1;
int64_t t_29 = INT64_C(0) - t_28;
if (__builtin_expect_with_probability(__builtin_expect(tn_fits(INT64_C(0), 0, t_24, l_25) && tn_fits(t_29, 0, t_24, l_25), 1), 1, 1.0)) {
for (v5 = 0; v5 < t_24; v5++) {
S_ground_rings_BlockDraw t_30 = ((S_ground_rings_BlockDraw *)d_25)[(int64_t)v5];
v6 = t_30;
int32_t t_31 = v6.f0;
uint8_t t_32 = (t_31 < 0);
if (!t_32) {
int32_t t_33 = v6.f0;
int32_t t_34 = v2->len;
t_32 = (t_33 >= t_34);
}
uint8_t t_35 = t_32;
if (!t_35) {
int32_t t_36 = v6.f2;
int32_t t_37 = v6.f3;
t_35 = (t_36 > t_37);
}
uint8_t t_38 = t_35;
if (!t_38) {
int32_t t_39 = v6.f2;
t_38 = (((int64_t)((int64_t)t_39)) < (- INT64_C(1000000)));
}
uint8_t t_40 = t_38;
if (!t_40) {
int32_t t_41 = v6.f3;
t_40 = (((int64_t)((int64_t)t_41)) > INT64_C(1000000));
}
if (t_40) {
return 0;
}
int32_t t_42 = v6.f0;
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)l_26, 0)) tn_panic(1, 15216935146, t_43, l_26);
int32_t t_44 = ((S_ground_rings_Ring *)d_26)[t_43].f4;
v7 = t_44;
int32_t t_45 = v6.f1;
uint8_t t_46 = (t_45 < 0);
if (!t_46) {
int32_t t_47 = v6.f1;
int64_t t_48 = (((int64_t)2 * (int64_t)v7) + (int64_t)3);
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_27, 0)) tn_panic(1, 15216935147, t_48, l_27);
int32_t t_49 = ((int32_t *)d_27)[t_48];
int64_t t_50 = (((int64_t)2 * (int64_t)v7) + (int64_t)1);
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_27, 0)) tn_panic(1, 15216935147, t_50, l_27);
int32_t t_51 = ((int32_t *)d_27)[t_50];
int32_t t_52; if (__builtin_expect(__builtin_sub_overflow(t_49, t_51, &t_52), 0)) tn_panic(217, 15216935147, 0, 0);
t_46 = (t_47 >= t_52);
}
if (t_46) {
return 0;
}
if ((v5 == 0)) {
continue;
}
S_ground_rings_BlockDraw t_53 = ((S_ground_rings_BlockDraw *)d_25)[((int64_t)v5 - (int64_t)1)];
v8 = t_53;
int32_t t_54 = v8.f0;
int32_t t_55 = v6.f0;
uint8_t t_56 = (t_54 > t_55);
if (!t_56) {
int32_t t_57 = v8.f0;
int32_t t_58 = v6.f0;
uint8_t t_59 = (t_57 == t_58);
if (t_59) {
int32_t t_60 = v8.f1;
int32_t t_61 = v6.f1;
t_59 = (t_60 >= t_61);
}
t_56 = t_59;
}
if (t_56) {
return 0;
}
}
} else {
for (v5 = 0; v5 < t_24; v5++) {
int64_t t_62 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_25, 0)) tn_panic(1, 15216935144, t_62, l_25);
S_ground_rings_BlockDraw t_63 = ((S_ground_rings_BlockDraw *)d_25)[t_62];
v6 = t_63;
int32_t t_64 = v6.f0;
uint8_t t_65 = (t_64 < 0);
if (!t_65) {
int32_t t_66 = v6.f0;
int32_t t_67 = v2->len;
t_65 = (t_66 >= t_67);
}
uint8_t t_68 = t_65;
if (!t_68) {
int32_t t_69 = v6.f2;
int32_t t_70 = v6.f3;
t_68 = (t_69 > t_70);
}
uint8_t t_71 = t_68;
if (!t_71) {
int32_t t_72 = v6.f2;
t_71 = (((int64_t)((int64_t)t_72)) < (- INT64_C(1000000)));
}
uint8_t t_73 = t_71;
if (!t_73) {
int32_t t_74 = v6.f3;
t_73 = (((int64_t)((int64_t)t_74)) > INT64_C(1000000));
}
if (t_73) {
return 0;
}
int32_t t_75 = v6.f0;
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)l_26, 0)) tn_panic(1, 15216935146, t_76, l_26);
int32_t t_77 = ((S_ground_rings_Ring *)d_26)[t_76].f4;
v7 = t_77;
int32_t t_78 = v6.f1;
uint8_t t_79 = (t_78 < 0);
if (!t_79) {
int32_t t_80 = v6.f1;
int64_t t_81 = (((int64_t)2 * (int64_t)v7) + (int64_t)3);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_27, 0)) tn_panic(1, 15216935147, t_81, l_27);
int32_t t_82 = ((int32_t *)d_27)[t_81];
int64_t t_83 = (((int64_t)2 * (int64_t)v7) + (int64_t)1);
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)l_27, 0)) tn_panic(1, 15216935147, t_83, l_27);
int32_t t_84 = ((int32_t *)d_27)[t_83];
int32_t t_85; if (__builtin_expect(__builtin_sub_overflow(t_82, t_84, &t_85), 0)) tn_panic(217, 15216935147, 0, 0);
t_79 = (t_80 >= t_85);
}
if (t_79) {
return 0;
}
if ((v5 == 0)) {
continue;
}
int64_t t_86 = ((int64_t)v5 - (int64_t)1);
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)l_25, 0)) tn_panic(1, 15216935149, t_86, l_25);
S_ground_rings_BlockDraw t_87 = ((S_ground_rings_BlockDraw *)d_25)[t_86];
v8 = t_87;
int32_t t_88 = v8.f0;
int32_t t_89 = v6.f0;
uint8_t t_90 = (t_88 > t_89);
if (!t_90) {
int32_t t_91 = v8.f0;
int32_t t_92 = v6.f0;
uint8_t t_93 = (t_91 == t_92);
if (t_93) {
int32_t t_94 = v8.f1;
int32_t t_95 = v6.f1;
t_93 = (t_94 >= t_95);
}
t_90 = t_93;
}
if (t_90) {
return 0;
}
}

}

return 1;
}
static inline uint8_t f__whole_land_passes(float v0, float v1) {
float t_1 = fabsf(v0);
uint8_t t_2 = (t_1 <= v1);
if (t_2) {
float t_3 = f_shader_fn_trunc_float(v0);
t_2 = (t_3 == v0);
}
return t_2;
}
static inline uint8_t f_good_seams(tn_arr * v0, tn_arr * v1) {
int64_t v2;
S_ground_cover_SeamVertex v3;
int64_t v4;
int64_t v5;
int32_t v6;
int32_t t_1 = v1->len;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
int32_t t_3 = v1->len;
t_2 = ((t_3 % 3) != 0);
}
uint8_t t_4 = t_2;
if (!t_4) {
int32_t t_5 = v1->len;
t_4 = ((t_5 / 3) > 262144);
}
uint8_t t_6 = t_4;
if (!t_6) {
int32_t t_7 = v0->len;
t_6 = (t_7 == 0);
}
uint8_t t_8 = t_6;
if (!t_8) {
int32_t t_9 = v0->len;
int32_t t_10 = v1->len;
t_8 = (t_9 > t_10);
}
if (t_8) {
return 0;
}
v2 = INT64_C(1000000000);
tn_arr * t_11 = v0;
int32_t t_12 = t_11->len;
for (int64_t it_11 = 0; it_11 < t_12; it_11++) {
v3 = ((S_ground_cover_SeamVertex *)t_11->p)[it_11];
float t_13 = v3.f0;
uint8_t t_14 = f__whole_land_passes(t_13, (15259.0f));
uint8_t t_15 = t_14;
if (t_15) {
float t_16 = v3.f1;
uint8_t t_17 = f__whole_land_passes(t_16, (15259.0f));
t_15 = t_17;
}
uint8_t t_18 = t_15;
if (t_18) {
float t_19 = v3.f2;
uint8_t t_20 = f__whole_land_passes(t_19, (65535.0f));
t_18 = t_20;
}
uint8_t t_21 = t_18;
if (t_21) {
float t_22 = v3.f3;
uint8_t t_23 = f__whole_land_passes(t_22, (65535.0f));
t_21 = t_23;
}
uint8_t t_24 = t_21;
if (t_24) {
float t_25 = v3.f4;
float t_26 = fabsf(t_25);
t_24 = (t_26 <= (10000.0f));
}
uint8_t t_27 = t_24;
if (t_27) {
float t_28 = v3.f5;
float t_29 = v3.f5;
t_27 = ((t_28 - t_29) == (0.0f));
}
if ((!t_27)) {
return 0;
}
float t_30 = v3.f0;
int64_t t_31 = tn_f2i(t_30);
float t_32 = v3.f2;
int64_t t_33 = tn_f2i(t_32);
v4 = ((t_31 * INT64_C(65536)) + t_33);
float t_34 = v3.f1;
int64_t t_35 = tn_f2i(t_34);
float t_36 = v3.f3;
int64_t t_37 = tn_f2i(t_36);
v5 = ((t_35 * INT64_C(65536)) + t_37);
uint8_t t_38 = (v4 < (- v2));
if (!t_38) {
t_38 = (v4 > v2);
}
uint8_t t_39 = t_38;
if (!t_39) {
t_39 = (v5 < (- v2));
}
uint8_t t_40 = t_39;
if (!t_40) {
t_40 = (v5 > v2);
}
if (t_40) {
return 0;
}
}


tn_arr * t_41 = v1;
int32_t t_42 = t_41->len;
for (int64_t it_41 = 0; it_41 < t_42; it_41++) {
v6 = ((int32_t *)t_41->p)[it_41];
uint8_t t_43 = (v6 < 0);
if (!t_43) {
int32_t t_44 = v0->len;
t_43 = (v6 >= t_44);
}
if (t_43) {
return 0;
}
}


return 1;
}
static inline S_land_passes_LandRuns f_runs_land_passes(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, S_land_passes_LandSight v5, tn_arr * v6) {
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_ivec2 v13;
S_ground_rings_GroundBlock v14;
S_ground_rings_GroundBlock v15;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
v7 = 0;
v8 = 0;
v9 = 0;
int64_t l_1 = v3->len; void *d_1 = (void *)v3->p;
int64_t l_2 = v0->len; void *d_2 = (void *)v0->p;
int64_t l_3 = v2->len; void *d_3 = (void *)v2->p;
int64_t l_4 = v1->len; void *d_4 = (void *)v1->p;
int64_t l_5 = v6->len; void *d_5 = (void *)v6->p;
for (;;) {
int32_t t_6 = v3->len;
if (!(v9 < t_6)) break;
int64_t t_7 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_1, 0)) tn_panic(1, 15216935194, t_7, l_1);
int32_t t_8 = ((S_ground_rings_BlockDraw *)d_1)[t_7].f0;
v10 = t_8;
v11 = (v9 + 1);
for (;;) {
int32_t t_9 = v3->len;
uint8_t t_10 = (v11 < t_9);
if (t_10) {
int64_t t_11 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_1, 0)) tn_panic(1, 15216935196, t_11, l_1);
int32_t t_12 = ((S_ground_rings_BlockDraw *)d_1)[t_11].f0;
t_10 = (t_12 == v10);
}
uint8_t t_13 = t_10;
if (t_13) {
int64_t t_14 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_1, 0)) tn_panic(1, 15216935196, t_14, l_1);
int32_t t_15 = ((S_ground_rings_BlockDraw *)d_1)[t_14].f1;
int32_t t_16; if (__builtin_expect(__builtin_sub_overflow(v11, 1, &t_16), 0)) tn_panic(217, 15216935196, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_1, 0)) tn_panic(1, 15216935196, t_17, l_1);
int32_t t_18 = ((S_ground_rings_BlockDraw *)d_1)[t_17].f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(t_18, 1, &t_19), 0)) tn_panic(217, 15216935196, 0, 0);
t_13 = (t_15 == t_19);
}
if (!t_13) break;
v11 = (v11 + 1);
}


int64_t t_20 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_2, 0)) tn_panic(1, 15216935197, t_20, l_2);
int32_t t_21 = ((S_ground_rings_Ring *)d_2)[t_20].f4;
int64_t t_22 = (((int64_t)2 * (int64_t)t_21) + (int64_t)1);
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_3, 0)) tn_panic(1, 15216935197, t_22, l_3);
int32_t t_23 = ((int32_t *)d_3)[t_22];
v12 = t_23;
int64_t t_24 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_2, 0)) tn_panic(1, 15216935198, t_24, l_2);
S_ground_rings_Ring t_25 = ((S_ground_rings_Ring *)d_2)[t_24];
int32_t t_26 = v5.f0;
int32_t t_27 = v5.f1;
int32_t t_28 = v5.f2;
int64_t t_29 = v5.f3;
int64_t t_30 = v5.f4;
int64_t t_31 = v5.f5;
uint8_t t_32 = v5.f6;
S_ivec2 t_33 = f_seen_from(t_25, v1, v12, v3, v9, v11, t_26, t_27, t_28, v4, t_29, t_30, t_31, t_32);
v13 = t_33;
int32_t t_34 = v13.f0;
if ((t_34 == v11)) {
int32_t t_35; if (__builtin_expect(__builtin_sub_overflow(v11, v9, &t_35), 0)) tn_panic(217, 15216935200, 0, 0);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v8, t_35, &t_36), 0)) tn_panic(217, 15216935200, 0, 0);
v8 = t_36;
} else {
int32_t t_37 = v13.f0;
int32_t t_38; if (__builtin_expect(__builtin_sub_overflow(t_37, v9, &t_38), 0)) tn_panic(217, 15216935202, 0, 0);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(t_38, v11, &t_39), 0)) tn_panic(217, 15216935202, 0, 0);
int32_t t_40; if (__builtin_expect(__builtin_sub_overflow(t_39, 1, &t_40), 0)) tn_panic(217, 15216935202, 0, 0);
int32_t t_41 = v13.f1;
int32_t t_42; if (__builtin_expect(__builtin_sub_overflow(t_40, t_41, &t_42), 0)) tn_panic(217, 15216935202, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v8, t_42, &t_43), 0)) tn_panic(217, 15216935202, 0, 0);
v8 = t_43;
int32_t t_44 = v13.f0;
int64_t t_45 = (int64_t)t_44;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_1, 0)) tn_panic(1, 15216935203, t_45, l_1);
int32_t t_46 = ((S_ground_rings_BlockDraw *)d_1)[t_45].f1;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v12, t_46, &t_47), 0)) tn_panic(217, 15216935203, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)l_4, 0)) tn_panic(1, 15216935203, t_48, l_4);
S_ground_rings_GroundBlock t_49 = ((S_ground_rings_GroundBlock *)d_4)[t_48];
v14 = t_49;
int32_t t_50 = v13.f1;
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_1, 0)) tn_panic(1, 15216935204, t_51, l_1);
int32_t t_52 = ((S_ground_rings_BlockDraw *)d_1)[t_51].f1;
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v12, t_52, &t_53), 0)) tn_panic(217, 15216935204, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_4, 0)) tn_panic(1, 15216935204, t_54, l_4);
S_ground_rings_GroundBlock t_55 = ((S_ground_rings_GroundBlock *)d_4)[t_54];
v15 = t_55;
int64_t t_56 = (int64_t)v7;
int32_t t_57 = v14.f0;
int32_t t_58 = v15.f0;
int32_t t_59 = v15.f1;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(t_58, t_59, &t_60), 0)) tn_panic(217, 15216935205, 0, 0);
int32_t t_61 = v14.f0;
int32_t t_62; if (__builtin_expect(__builtin_sub_overflow(t_60, t_61, &t_62), 0)) tn_panic(217, 15216935205, 0, 0);
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)l_5, 0)) tn_panic(1, 15216935205, t_56, l_5);
((S_land_passes_LandRun *)d_5)[t_56] = ((S_land_passes_LandRun){ .f0 = v10, .f1 = t_57, .f2 = t_62 });
int32_t t_63; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_63), 0)) tn_panic(217, 15216935206, 0, 0);
v7 = t_63;
}
v9 = v11;
}


return ((S_land_passes_LandRuns){ .f0 = v7, .f1 = v8 });
}
static inline int32_t f__word_land_passes(float v0) {
int64_t t_1 = f_bits_gpu(v0);
return ((int32_t)(t_1));
}
static inline int32_t f_words_land_passes(tn_arr * v0, tn_arr * v1, uint8_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, tn_arr * v7) {
int64_t v8;
int32_t v9;
int64_t v10;
float v11;
int32_t v12;
int32_t v13;
S_ground_rings_BlockDraw v14;
S_ground_cover_SeamVertex v15;
int32_t v16;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
int32_t t_3 = v1->len;
int32_t t_4 = v3->len;
int32_t t_5 = v4->len;
int64_t t_6 = (((int64_t)(((INT64_C(1) + (INT64_C(2) * ((int64_t)t_2))) + ((int64_t)t_3)) + INT64_C(5))) + ((int64_t)t_4)) + (INT64_C(4) * ((int64_t)((int64_t)t_5)));
int32_t t_7 = v5->len;
int32_t t_8 = v6->len;
v8 = ((t_6 + (INT64_C(6) * ((int64_t)((int64_t)t_7)))) + ((int64_t)t_8));
int32_t t_9 = v7->len;
if ((v8 > ((int64_t)t_9))) {
int32_t t_10 = 0;
tn_release(mark); tn_del_out(dr_1); return t_10;
}
int64_t t_11 = (int64_t)0;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)v7->len, 0)) tn_panic(1, 15216935222, t_11, v7->len);
((int32_t *)v7->p)[t_11] = 1;
v9 = 1;
tn_arr * t_12 = v0;
int32_t t_13 = t_12->len;
int64_t l_14 = v7->len; void *d_14 = (void *)v7->p;
if (tn_counts(v9, INT64_C(2), t_13)) {
for (int64_t it_12 = 0; it_12 < t_13; it_12++) {
v10 = ((int64_t *)t_12->p)[it_12];
int64_t t_15 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_14, 0)) tn_panic(1, 15216935225, t_15, l_14);
((int32_t *)d_14)[t_15] = ((int32_t)(v10));
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_16), 0)) tn_panic(217, 15216935226, 0, 0);
int64_t t_17 = (int64_t)t_16;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_14, 0)) tn_panic(1, 15216935226, t_17, l_14);
((int32_t *)d_14)[t_17] = ((int32_t)((v10 >> (32 & 63))));
v9 = (v9 + 2);
}

} else
for (int64_t it_12 = 0; it_12 < t_13; it_12++) {
v10 = ((int64_t *)t_12->p)[it_12];
int64_t t_18 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)l_14, 0)) tn_panic(1, 15216935225, t_18, l_14);
((int32_t *)d_14)[t_18] = ((int32_t)(v10));
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_19), 0)) tn_panic(217, 15216935226, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)l_14, 0)) tn_panic(1, 15216935226, t_20, l_14);
((int32_t *)d_14)[t_20] = ((int32_t)((v10 >> (32 & 63))));
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_21), 0)) tn_panic(217, 15216935227, 0, 0);
v9 = t_21;
}


tn_arr * t_22 = v1;
int32_t t_23 = t_22->len;
int64_t l_24 = v7->len; void *d_24 = (void *)v7->p;
if (tn_counts(v9, INT64_C(1), t_23)) {
for (int64_t it_22 = 0; it_22 < t_23; it_22++) {
v11 = ((float *)t_22->p)[it_22];
int64_t t_25 = (int64_t)v9;
int32_t t_26 = f__word_land_passes(v11);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_24, 0)) tn_panic(1, 15216935230, t_25, l_24);
((int32_t *)d_24)[t_25] = t_26;
v9 = (v9 + 1);
}

} else
for (int64_t it_22 = 0; it_22 < t_23; it_22++) {
v11 = ((float *)t_22->p)[it_22];
int64_t t_27 = (int64_t)v9;
int32_t t_28 = f__word_land_passes(v11);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)l_24, 0)) tn_panic(1, 15216935230, t_27, l_24);
((int32_t *)d_24)[t_27] = t_28;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_29), 0)) tn_panic(217, 15216935231, 0, 0);
v9 = t_29;
}


int32_t t_30 = f__one_land_passes(v2);
int32_t t_31 = v3->len;
int32_t t_32 = v4->len;
int32_t t_33 = v5->len;
int32_t t_34 = v6->len;
tn_arr * t_35 = tn_del_arr_new(0, 5, 4, 5160, 15216935233);
((int32_t *)t_35->p)[0] = t_30;
((int32_t *)t_35->p)[1] = (t_31 / 2);
((int32_t *)t_35->p)[2] = t_32;
((int32_t *)t_35->p)[3] = t_33;
((int32_t *)t_35->p)[4] = t_34;
tn_arr * t_36 = t_35;
int32_t t_37 = t_36->len;
int64_t l_38 = v7->len; void *d_38 = (void *)v7->p;
if (tn_counts(v9, INT64_C(1), t_37)) {
for (int64_t it_36 = 0; it_36 < t_37; it_36++) {
v12 = ((int32_t *)t_36->p)[it_36];
int64_t t_39 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_38, 0)) tn_panic(1, 15216935234, t_39, l_38);
((int32_t *)d_38)[t_39] = v12;
v9 = (v9 + 1);
}

} else
for (int64_t it_36 = 0; it_36 < t_37; it_36++) {
v12 = ((int32_t *)t_36->p)[it_36];
int64_t t_40 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_38, 0)) tn_panic(1, 15216935234, t_40, l_38);
((int32_t *)d_38)[t_40] = v12;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_41), 0)) tn_panic(217, 15216935235, 0, 0);
v9 = t_41;
}


tn_arr * t_42 = v3;
int32_t t_43 = t_42->len;
int64_t l_44 = v7->len; void *d_44 = (void *)v7->p;
if (tn_counts(v9, INT64_C(1), t_43)) {
for (int64_t it_42 = 0; it_42 < t_43; it_42++) {
v13 = ((int32_t *)t_42->p)[it_42];
int64_t t_45 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)l_44, 0)) tn_panic(1, 15216935238, t_45, l_44);
((int32_t *)d_44)[t_45] = v13;
v9 = (v9 + 1);
}

} else
for (int64_t it_42 = 0; it_42 < t_43; it_42++) {
v13 = ((int32_t *)t_42->p)[it_42];
int64_t t_46 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)l_44, 0)) tn_panic(1, 15216935238, t_46, l_44);
((int32_t *)d_44)[t_46] = v13;
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_47), 0)) tn_panic(217, 15216935239, 0, 0);
v9 = t_47;
}


tn_arr * t_48 = v4;
int32_t t_49 = t_48->len;
int64_t l_50 = v7->len; void *d_50 = (void *)v7->p;
if (tn_counts(v9, INT64_C(4), t_49)) {
for (int64_t it_48 = 0; it_48 < t_49; it_48++) {
v14 = ((S_ground_rings_BlockDraw *)t_48->p)[it_48];
int64_t t_51 = (int64_t)v9;
int32_t t_52 = v14.f0;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935242, t_51, l_50);
((int32_t *)d_50)[t_51] = t_52;
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_53), 0)) tn_panic(217, 15216935243, 0, 0);
int64_t t_54 = (int64_t)t_53;
int32_t t_55 = v14.f1;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935243, t_54, l_50);
((int32_t *)d_50)[t_54] = t_55;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_56), 0)) tn_panic(217, 15216935244, 0, 0);
int64_t t_57 = (int64_t)t_56;
int32_t t_58 = v14.f2;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935244, t_57, l_50);
((int32_t *)d_50)[t_57] = t_58;
int32_t t_59; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_59), 0)) tn_panic(217, 15216935245, 0, 0);
int64_t t_60 = (int64_t)t_59;
int32_t t_61 = v14.f3;
if (__builtin_expect((uint64_t)t_60 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935245, t_60, l_50);
((int32_t *)d_50)[t_60] = t_61;
v9 = (v9 + 4);
}

} else
for (int64_t it_48 = 0; it_48 < t_49; it_48++) {
v14 = ((S_ground_rings_BlockDraw *)t_48->p)[it_48];
int64_t t_62 = (int64_t)v9;
int32_t t_63 = v14.f0;
if (__builtin_expect((uint64_t)t_62 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935242, t_62, l_50);
((int32_t *)d_50)[t_62] = t_63;
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_64), 0)) tn_panic(217, 15216935243, 0, 0);
int64_t t_65 = (int64_t)t_64;
int32_t t_66 = v14.f1;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935243, t_65, l_50);
((int32_t *)d_50)[t_65] = t_66;
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_67), 0)) tn_panic(217, 15216935244, 0, 0);
int64_t t_68 = (int64_t)t_67;
int32_t t_69 = v14.f2;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935244, t_68, l_50);
((int32_t *)d_50)[t_68] = t_69;
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_70), 0)) tn_panic(217, 15216935245, 0, 0);
int64_t t_71 = (int64_t)t_70;
int32_t t_72 = v14.f3;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_50, 0)) tn_panic(1, 15216935245, t_71, l_50);
((int32_t *)d_50)[t_71] = t_72;
int32_t t_73; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_73), 0)) tn_panic(217, 15216935246, 0, 0);
v9 = t_73;
}


tn_arr * t_74 = v5;
int32_t t_75 = t_74->len;
int64_t l_76 = v7->len; void *d_76 = (void *)v7->p;
if (tn_counts(v9, INT64_C(6), t_75)) {
for (int64_t it_74 = 0; it_74 < t_75; it_74++) {
v15 = ((S_ground_cover_SeamVertex *)t_74->p)[it_74];
int64_t t_77 = (int64_t)v9;
float t_78 = v15.f0;
int32_t t_79 = f__word_land_passes(t_78);
if (__builtin_expect((uint64_t)t_77 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935249, t_77, l_76);
((int32_t *)d_76)[t_77] = t_79;
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_80), 0)) tn_panic(217, 15216935250, 0, 0);
int64_t t_81 = (int64_t)t_80;
float t_82 = v15.f1;
int32_t t_83 = f__word_land_passes(t_82);
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935250, t_81, l_76);
((int32_t *)d_76)[t_81] = t_83;
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_84), 0)) tn_panic(217, 15216935251, 0, 0);
int64_t t_85 = (int64_t)t_84;
float t_86 = v15.f2;
int32_t t_87 = f__word_land_passes(t_86);
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935251, t_85, l_76);
((int32_t *)d_76)[t_85] = t_87;
int32_t t_88; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_88), 0)) tn_panic(217, 15216935252, 0, 0);
int64_t t_89 = (int64_t)t_88;
float t_90 = v15.f3;
int32_t t_91 = f__word_land_passes(t_90);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935252, t_89, l_76);
((int32_t *)d_76)[t_89] = t_91;
int32_t t_92; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_92), 0)) tn_panic(217, 15216935253, 0, 0);
int64_t t_93 = (int64_t)t_92;
float t_94 = v15.f4;
int32_t t_95 = f__word_land_passes(t_94);
if (__builtin_expect((uint64_t)t_93 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935253, t_93, l_76);
((int32_t *)d_76)[t_93] = t_95;
int32_t t_96; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_96), 0)) tn_panic(217, 15216935254, 0, 0);
int64_t t_97 = (int64_t)t_96;
float t_98 = v15.f5;
int32_t t_99 = f__word_land_passes(t_98);
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935254, t_97, l_76);
((int32_t *)d_76)[t_97] = t_99;
v9 = (v9 + 6);
}

} else
for (int64_t it_74 = 0; it_74 < t_75; it_74++) {
v15 = ((S_ground_cover_SeamVertex *)t_74->p)[it_74];
int64_t t_100 = (int64_t)v9;
float t_101 = v15.f0;
int32_t t_102 = f__word_land_passes(t_101);
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935249, t_100, l_76);
((int32_t *)d_76)[t_100] = t_102;
int32_t t_103; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_103), 0)) tn_panic(217, 15216935250, 0, 0);
int64_t t_104 = (int64_t)t_103;
float t_105 = v15.f1;
int32_t t_106 = f__word_land_passes(t_105);
if (__builtin_expect((uint64_t)t_104 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935250, t_104, l_76);
((int32_t *)d_76)[t_104] = t_106;
int32_t t_107; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_107), 0)) tn_panic(217, 15216935251, 0, 0);
int64_t t_108 = (int64_t)t_107;
float t_109 = v15.f2;
int32_t t_110 = f__word_land_passes(t_109);
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935251, t_108, l_76);
((int32_t *)d_76)[t_108] = t_110;
int32_t t_111; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_111), 0)) tn_panic(217, 15216935252, 0, 0);
int64_t t_112 = (int64_t)t_111;
float t_113 = v15.f3;
int32_t t_114 = f__word_land_passes(t_113);
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935252, t_112, l_76);
((int32_t *)d_76)[t_112] = t_114;
int32_t t_115; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_115), 0)) tn_panic(217, 15216935253, 0, 0);
int64_t t_116 = (int64_t)t_115;
float t_117 = v15.f4;
int32_t t_118 = f__word_land_passes(t_117);
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935253, t_116, l_76);
((int32_t *)d_76)[t_116] = t_118;
int32_t t_119; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_119), 0)) tn_panic(217, 15216935254, 0, 0);
int64_t t_120 = (int64_t)t_119;
float t_121 = v15.f5;
int32_t t_122 = f__word_land_passes(t_121);
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_76, 0)) tn_panic(1, 15216935254, t_120, l_76);
((int32_t *)d_76)[t_120] = t_122;
int32_t t_123; if (__builtin_expect(__builtin_add_overflow(v9, 6, &t_123), 0)) tn_panic(217, 15216935255, 0, 0);
v9 = t_123;
}


tn_arr * t_124 = v6;
int32_t t_125 = t_124->len;
int64_t l_126 = v7->len; void *d_126 = (void *)v7->p;
if (tn_counts(v9, INT64_C(1), t_125)) {
for (int64_t it_124 = 0; it_124 < t_125; it_124++) {
v16 = ((int32_t *)t_124->p)[it_124];
int64_t t_127 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)l_126, 0)) tn_panic(1, 15216935258, t_127, l_126);
((int32_t *)d_126)[t_127] = v16;
v9 = (v9 + 1);
}

} else
for (int64_t it_124 = 0; it_124 < t_125; it_124++) {
v16 = ((int32_t *)t_124->p)[it_124];
int64_t t_128 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)l_126, 0)) tn_panic(1, 15216935258, t_128, l_126);
((int32_t *)d_126)[t_128] = v16;
int32_t t_129; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_129), 0)) tn_panic(217, 15216935259, 0, 0);
v9 = t_129;
}


int32_t t_130 = v9;
tn_release(mark); tn_del_out(dr_1); return t_130;
}
static inline S_ivec2 f_shader_new_ivec2_int_int(int32_t v0, int32_t v1) {
return ((S_ivec2){ .f0 = v0, .f1 = v1 });
}
static inline float f_shader_fn_trunc_float(float v0) { return x_truncf(v0); }
typedef uint8_t LandShows;
enum { LandShows_Light = 0, LandShows_Material = 1, LandShows_Surface = 2, LandShows_Pages = 3, LandShows_Plain = 4, LandShows_Depth = 5 };
typedef uint8_t LandTile;
enum { LandTile_None = 0, LandTile_Centre = 1, LandTile_Base = 2, LandTile_Candidate = 3 };
typedef uint8_t LandRelief;
enum { LandRelief_None = 0, LandRelief_Grains = 1, LandRelief_Heights = 2, LandRelief_Rest = 3 };
typedef uint8_t LandPass;
enum { LandPass_Colour = 0, LandPass_Depth = 1, LandPass_Pages = 2, LandPass_Material = 3, LandPass_Surface = 4, LandPass_Spot = 5, LandPass_Mirror = 6, LandPass_Still = 7, LandPass_Lamps = 8, LandPass_Receiver = 9 };
typedef struct Ring { int64_t x; int64_t z; int64_t step; int64_t size; uint8_t shape; } Ring; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Ring) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(Ring) == 8);
FL_STATIC_ASSERT(offsetof(Ring, x) == 0);
FL_STATIC_ASSERT(offsetof(Ring, z) == 8);
FL_STATIC_ASSERT(offsetof(Ring, step) == 16);
FL_STATIC_ASSERT(offsetof(Ring, size) == 24);
FL_STATIC_ASSERT(offsetof(Ring, shape) == 32);
typedef struct GroundBlock { int32_t first; int32_t count; int32_t area; uint16_t x0; uint16_t z0; uint16_t x1; uint16_t z1; } GroundBlock; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(GroundBlock) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(GroundBlock) == 4);
FL_STATIC_ASSERT(offsetof(GroundBlock, first) == 0);
FL_STATIC_ASSERT(offsetof(GroundBlock, count) == 4);
FL_STATIC_ASSERT(offsetof(GroundBlock, area) == 8);
FL_STATIC_ASSERT(offsetof(GroundBlock, x0) == 12);
FL_STATIC_ASSERT(offsetof(GroundBlock, z0) == 14);
FL_STATIC_ASSERT(offsetof(GroundBlock, x1) == 16);
FL_STATIC_ASSERT(offsetof(GroundBlock, z1) == 18);
typedef struct BlockDraw { int32_t level; int32_t block; int32_t low; int32_t high; } BlockDraw; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(BlockDraw) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(BlockDraw) == 4);
FL_STATIC_ASSERT(offsetof(BlockDraw, level) == 0);
FL_STATIC_ASSERT(offsetof(BlockDraw, block) == 4);
FL_STATIC_ASSERT(offsetof(BlockDraw, low) == 8);
FL_STATIC_ASSERT(offsetof(BlockDraw, high) == 12);
typedef struct SeamVertex { float x_high; float z_high; float x_low; float z_low; float height; float spare; } SeamVertex; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(SeamVertex) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(SeamVertex) == 4);
FL_STATIC_ASSERT(offsetof(SeamVertex, x_high) == 0);
FL_STATIC_ASSERT(offsetof(SeamVertex, z_high) == 4);
FL_STATIC_ASSERT(offsetof(SeamVertex, x_low) == 8);
FL_STATIC_ASSERT(offsetof(SeamVertex, z_low) == 12);
FL_STATIC_ASSERT(offsetof(SeamVertex, height) == 16);
FL_STATIC_ASSERT(offsetof(SeamVertex, spare) == 20);
typedef struct LandWear { LandShows shows; LandTile tile; LandRelief relief; bool seam; bool pages; bool far; bool fine; bool lamps; bool exact; } LandWear; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandWear) == 9);
FL_STATIC_ASSERT(FL_ALIGNOF(LandWear) == 1);
FL_STATIC_ASSERT(offsetof(LandWear, shows) == 0);
FL_STATIC_ASSERT(offsetof(LandWear, tile) == 1);
FL_STATIC_ASSERT(offsetof(LandWear, relief) == 2);
FL_STATIC_ASSERT(offsetof(LandWear, seam) == 3);
FL_STATIC_ASSERT(offsetof(LandWear, pages) == 4);
FL_STATIC_ASSERT(offsetof(LandWear, far) == 5);
FL_STATIC_ASSERT(offsetof(LandWear, fine) == 6);
FL_STATIC_ASSERT(offsetof(LandWear, lamps) == 7);
FL_STATIC_ASSERT(offsetof(LandWear, exact) == 8);
typedef struct LandTarget { int32_t slots; int32_t uniforms; int32_t format; bool places; } LandTarget; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandTarget) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(LandTarget) == 4);
FL_STATIC_ASSERT(offsetof(LandTarget, slots) == 0);
FL_STATIC_ASSERT(offsetof(LandTarget, uniforms) == 4);
FL_STATIC_ASSERT(offsetof(LandTarget, format) == 8);
FL_STATIC_ASSERT(offsetof(LandTarget, places) == 12);
typedef struct LandMade { int32_t shader; int32_t pipeline; } LandMade; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandMade) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(LandMade) == 4);
FL_STATIC_ASSERT(offsetof(LandMade, shader) == 0);
FL_STATIC_ASSERT(offsetof(LandMade, pipeline) == 4);
typedef struct LandAsk { int32_t format; LandPass pass; bool native; bool masked; bool recorded; bool sun; bool lamps; bool wishes; bool material; bool steady; bool paged; bool only_paged; bool direct; bool far; bool fine; bool moved; bool grains; bool heights; bool rest; bool exact; } LandAsk; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandAsk) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(LandAsk) == 4);
FL_STATIC_ASSERT(offsetof(LandAsk, format) == 0);
FL_STATIC_ASSERT(offsetof(LandAsk, pass) == 4);
FL_STATIC_ASSERT(offsetof(LandAsk, native) == 5);
FL_STATIC_ASSERT(offsetof(LandAsk, masked) == 6);
FL_STATIC_ASSERT(offsetof(LandAsk, recorded) == 7);
FL_STATIC_ASSERT(offsetof(LandAsk, sun) == 8);
FL_STATIC_ASSERT(offsetof(LandAsk, lamps) == 9);
FL_STATIC_ASSERT(offsetof(LandAsk, wishes) == 10);
FL_STATIC_ASSERT(offsetof(LandAsk, material) == 11);
FL_STATIC_ASSERT(offsetof(LandAsk, steady) == 12);
FL_STATIC_ASSERT(offsetof(LandAsk, paged) == 13);
FL_STATIC_ASSERT(offsetof(LandAsk, only_paged) == 14);
FL_STATIC_ASSERT(offsetof(LandAsk, direct) == 15);
FL_STATIC_ASSERT(offsetof(LandAsk, far) == 16);
FL_STATIC_ASSERT(offsetof(LandAsk, fine) == 17);
FL_STATIC_ASSERT(offsetof(LandAsk, moved) == 18);
FL_STATIC_ASSERT(offsetof(LandAsk, grains) == 19);
FL_STATIC_ASSERT(offsetof(LandAsk, heights) == 20);
FL_STATIC_ASSERT(offsetof(LandAsk, rest) == 21);
FL_STATIC_ASSERT(offsetof(LandAsk, exact) == 22);
typedef struct LandRoom { int64_t fence; int32_t worth; } LandRoom; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandRoom) == 16);
FL_STATIC_ASSERT(FL_ALIGNOF(LandRoom) == 8);
FL_STATIC_ASSERT(offsetof(LandRoom, fence) == 0);
FL_STATIC_ASSERT(offsetof(LandRoom, worth) == 8);
typedef struct LandMask { int64_t span; float cells; int32_t tiles; int32_t seams; int32_t points; bool version; } LandMask; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandMask) == 32);
FL_STATIC_ASSERT(FL_ALIGNOF(LandMask) == 8);
FL_STATIC_ASSERT(offsetof(LandMask, span) == 0);
FL_STATIC_ASSERT(offsetof(LandMask, cells) == 8);
FL_STATIC_ASSERT(offsetof(LandMask, tiles) == 12);
FL_STATIC_ASSERT(offsetof(LandMask, seams) == 16);
FL_STATIC_ASSERT(offsetof(LandMask, points) == 20);
FL_STATIC_ASSERT(offsetof(LandMask, version) == 24);
typedef struct LandRuns { int32_t runs; int32_t left_out; } LandRuns; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandRuns) == 8);
FL_STATIC_ASSERT(FL_ALIGNOF(LandRuns) == 4);
FL_STATIC_ASSERT(offsetof(LandRuns, runs) == 0);
FL_STATIC_ASSERT(offsetof(LandRuns, left_out) == 4);
typedef struct LandSight { int64_t x; int64_t y; int64_t z; int32_t room; int32_t low; int32_t high; bool half; } LandSight; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandSight) == 40);
FL_STATIC_ASSERT(FL_ALIGNOF(LandSight) == 8);
FL_STATIC_ASSERT(offsetof(LandSight, x) == 0);
FL_STATIC_ASSERT(offsetof(LandSight, y) == 8);
FL_STATIC_ASSERT(offsetof(LandSight, z) == 16);
FL_STATIC_ASSERT(offsetof(LandSight, room) == 24);
FL_STATIC_ASSERT(offsetof(LandSight, low) == 28);
FL_STATIC_ASSERT(offsetof(LandSight, high) == 32);
FL_STATIC_ASSERT(offsetof(LandSight, half) == 36);
typedef struct LandRun { int32_t level; int32_t first; int32_t count; } LandRun; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(LandRun) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(LandRun) == 4);
FL_STATIC_ASSERT(offsetof(LandRun, level) == 0);
FL_STATIC_ASSERT(offsetof(LandRun, first) == 4);
FL_STATIC_ASSERT(offsetof(LandRun, count) == 8);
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
#ifndef FL_TYPE_fl_arr_Ring
#define FL_TYPE_fl_arr_Ring
typedef struct { Ring *ptr; int64_t len; } fl_arr_Ring;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_Ring) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_GroundBlock
#define FL_TYPE_fl_arr_GroundBlock
typedef struct { GroundBlock *ptr; int64_t len; } fl_arr_GroundBlock;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_GroundBlock) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_BlockDraw
#define FL_TYPE_fl_arr_BlockDraw
typedef struct { BlockDraw *ptr; int64_t len; } fl_arr_BlockDraw;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_BlockDraw) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_SeamVertex
#define FL_TYPE_fl_arr_SeamVertex
typedef struct { SeamVertex *ptr; int64_t len; } fl_arr_SeamVertex;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_SeamVertex) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LandRoom
#define FL_TYPE_fl_arr_LandRoom
typedef struct { LandRoom *ptr; int64_t len; } fl_arr_LandRoom;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LandRoom) == FL_ALIGNOF(int64_t));
#endif
#ifndef FL_TYPE_fl_arr_LandRun
#define FL_TYPE_fl_arr_LandRun
typedef struct { LandRun *ptr; int64_t len; } fl_arr_LandRun;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_arr_LandRun) == FL_ALIGNOF(int64_t));
#endif
int32_t nemi_fdg_land_number(LandWear l);
LandTarget nemi_fdg_land_target(LandWear l, int32_t format);
LandMade nemi_fdg_land_make(void *door, LandWear l, int32_t format, fl_str vertex, fl_str fragment, fl_str metal);
bool nemi_fdg_land_may(LandAsk a);
LandWear nemi_fdg_land_look(LandAsk a, bool pages, bool grains, bool seam);
int32_t nemi_fdg_land_free(fl_arr_LandRoom rooms, int64_t done);
bool nemi_fdg_land_good_mask(LandMask m, int32_t q, fl_arr_Ring rings, fl_arr_int starts, fl_arr_BlockDraw draws);
bool nemi_fdg_land_good_seams(fl_arr_SeamVertex points, fl_arr_int order);
LandRuns nemi_fdg_land_runs(fl_arr_Ring rings, fl_arr_GroundBlock parts, fl_arr_int starts, fl_arr_BlockDraw draws, fl_arr_f32 view, LandSight s, fl_arr_LandRun a6);
int32_t nemi_fdg_land_words(fl_arr_long at, fl_arr_f32 look, bool shadow, fl_arr_int tiles, fl_arr_BlockDraw draws, fl_arr_SeamVertex points, fl_arr_int order, fl_arr_int a7);
static inline LandWear fl_out_LandWear(S_land_passes_LandWear v) { LandWear r; memcpy(&r, &v, sizeof r); return r; }
static inline S_land_passes_LandWear fl_in_LandWear(LandWear v) { S_land_passes_LandWear r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(LandWear) == sizeof(S_land_passes_LandWear));
static inline LandTarget fl_out_LandTarget(S_land_passes_LandTarget v) { LandTarget r; memcpy(&r, &v, sizeof r); return r; }
static inline LandMade fl_out_LandMade(S_land_passes_LandMade v) { LandMade r; memcpy(&r, &v, sizeof r); return r; }
static inline S_land_passes_LandAsk fl_in_LandAsk(LandAsk v) { S_land_passes_LandAsk r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(LandAsk) == sizeof(S_land_passes_LandAsk));
static inline S_land_passes_LandMask fl_in_LandMask(LandMask v) { S_land_passes_LandMask r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(LandMask) == sizeof(S_land_passes_LandMask));
static inline LandRuns fl_out_LandRuns(S_land_passes_LandRuns v) { LandRuns r; memcpy(&r, &v, sizeof r); return r; }
static inline S_land_passes_LandSight fl_in_LandSight(LandSight v) { S_land_passes_LandSight r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(LandSight) == sizeof(S_land_passes_LandSight));
__attribute__((visibility("default"))) int32_t nemi_fdg_land_number(LandWear fl_a0) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_land_passes_LandWear q0 = fl_in_LandWear(fl_a0);
		int32_t x = f_land_number(q0);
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
__attribute__((visibility("default"))) LandTarget nemi_fdg_land_target(LandWear fl_a0, int32_t fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_land_passes_LandWear q0 = fl_in_LandWear(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		S_land_passes_LandTarget x = f_land_target(q0, q1);
		tn_lib_ok();
		LandTarget r = fl_out_LandTarget(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	LandTarget r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) LandMade nemi_fdg_land_make(void *fl_a0, LandWear fl_a1, int32_t fl_a2, fl_str fl_a3, fl_str fl_a4, fl_str fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_land_passes_LandWear q1 = fl_in_LandWear(fl_a1);
		int32_t q2 = (int32_t)(fl_a2);
		tn_str * q3 = tn_lib_str((fl_a3).ptr, (fl_a3).len);
		tn_str * q4 = tn_lib_str((fl_a4).ptr, (fl_a4).len);
		tn_str * q5 = tn_lib_str((fl_a5).ptr, (fl_a5).len);
		S_land_passes_LandMade x = f_land_make(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		LandMade r = fl_out_LandMade(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	LandMade r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) bool nemi_fdg_land_may(LandAsk fl_a0) {
	{
		tn_lib_ok(); // a short call
		uint8_t x = f_land_may(fl_in_LandAsk(fl_a0));
		return ((x) != 0);
	}
}
__attribute__((visibility("default"))) LandWear nemi_fdg_land_look(LandAsk fl_a0, bool fl_a1, bool fl_a2, bool fl_a3) {
	{
		tn_lib_ok(); // a short call
		S_land_passes_LandWear x = f_land_look(fl_in_LandAsk(fl_a0), (uint8_t)((fl_a1) != 0), (uint8_t)((fl_a2) != 0), (uint8_t)((fl_a3) != 0));
		return fl_out_LandWear(x);
	}
}
__attribute__((visibility("default"))) int32_t nemi_fdg_land_free(fl_arr_LandRoom fl_a0, int64_t fl_a1) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a0.ptr, fl_a0.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			int32_t x = f_land_free(&s0, (int64_t)(fl_a1));
			tn_guard = b.before;
			tn_lib_ok(); // a short call
			return (int32_t)(x);
		}
		tn_guard = b.before;
		tn_lib_stopped();
		int32_t none;
		memset(&none, 0, sizeof none);
		return none;
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int64_t q1 = (int64_t)(fl_a1);
		tn_arr * q0 = tn_lib_view((fl_a0).ptr, (fl_a0).len, sizeof(S_land_passes_LandRoom));
		int32_t x = f_land_free(q0, q1);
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
__attribute__((visibility("default"))) bool nemi_fdg_land_good_mask(LandMask fl_a0, int32_t fl_a1, fl_arr_Ring fl_a2, fl_arr_int fl_a3, fl_arr_BlockDraw fl_a4) {
	if (TN_LIKELY(tn_lib_ready && tn_lib_whole(fl_a2.ptr, fl_a2.len) && tn_lib_whole(fl_a3.ptr, fl_a3.len) && tn_lib_whole(fl_a4.ptr, fl_a4.len))) {
		tn_arr s2 = { (tn_len)fl_a2.len, (tn_len)fl_a2.len, (void *)fl_a2.ptr };
		tn_arr s3 = { (tn_len)fl_a3.len, (tn_len)fl_a3.len, (void *)fl_a3.ptr };
		tn_arr s4 = { (tn_len)fl_a4.len, (tn_len)fl_a4.len, (void *)fl_a4.ptr };
		tn_lib_brief_frame b;
		b.before = tn_guard;
		if (!sigsetjmp(b.j, 0)) {
			tn_guard = &b.j;
			uint8_t x = f_land_good_mask(fl_in_LandMask(fl_a0), (int32_t)(fl_a1), &s2, &s3, &s4);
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
		S_land_passes_LandMask q0 = fl_in_LandMask(fl_a0);
		int32_t q1 = (int32_t)(fl_a1);
		int room = tn_lib_room(3);
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(S_ground_rings_Ring));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_ground_rings_BlockDraw));
		uint8_t x = f_land_good_mask(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) bool nemi_fdg_land_good_seams(fl_arr_SeamVertex fl_a0, fl_arr_int fl_a1) {
	if (TN_LIKELY(tn_lib_whole(fl_a0.ptr, fl_a0.len) && tn_lib_whole(fl_a1.ptr, fl_a1.len))) {
		tn_arr s0 = { (tn_len)fl_a0.len, (tn_len)fl_a0.len, (void *)fl_a0.ptr };
		tn_arr s1 = { (tn_len)fl_a1.len, (tn_len)fl_a1.len, (void *)fl_a1.ptr };
		tn_lib_ok(); // a short call
		uint8_t x = f_land_good_seams(&s0, &s1);
		return ((x) != 0);
	}
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		int room = tn_lib_room(2);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_ground_cover_SeamVertex));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int32_t));
		uint8_t x = f_land_good_seams(q0, q1);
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
__attribute__((visibility("default"))) LandRuns nemi_fdg_land_runs(fl_arr_Ring fl_a0, fl_arr_GroundBlock fl_a1, fl_arr_int fl_a2, fl_arr_BlockDraw fl_a3, fl_arr_f32 fl_a4, LandSight fl_a5, fl_arr_LandRun fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		S_land_passes_LandSight q5 = fl_in_LandSight(fl_a5);
		int room = tn_lib_room(6);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(S_ground_rings_Ring));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(S_ground_rings_GroundBlock));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(S_ground_rings_BlockDraw));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(S_land_passes_LandRun));
		S_land_passes_LandRuns x = f_land_runs(q0, q1, q2, q3, q4, q5, q6);
		tn_lib_ok();
		LandRuns r = fl_out_LandRuns(x);
		tn_lib_leave_num(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	LandRuns r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_land_words(fl_arr_long fl_a0, fl_arr_f32 fl_a1, bool fl_a2, fl_arr_int fl_a3, fl_arr_BlockDraw fl_a4, fl_arr_SeamVertex fl_a5, fl_arr_int fl_a6, fl_arr_int fl_a7) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		int room = tn_lib_room(7);
		tn_arr * q0 = tn_lib_view_in(&room, (fl_a0).ptr, (fl_a0).len, sizeof(int64_t));
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(float));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int32_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(S_ground_rings_BlockDraw));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(S_ground_cover_SeamVertex));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q7 = tn_lib_view_in(&room, (fl_a7).ptr, (fl_a7).len, sizeof(int32_t));
		int32_t x = f_land_words(q0, q1, q2, q3, q4, q5, q6, q7);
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
