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
typedef struct S_passes_DrawnWith S_passes_DrawnWith;
typedef struct S_gpu_Gpu S_gpu_Gpu;
typedef struct S_json_Reader S_json_Reader;
typedef struct S_frame_graph_FrameGraph S_frame_graph_FrameGraph;
typedef struct S_frame_graph_Ran S_frame_graph_Ran;
typedef struct S_frame_graph_Taken S_frame_graph_Taken;
typedef struct S_frame_plan_FramePicture S_frame_plan_FramePicture;
typedef struct S_frame_plan_FrameUse S_frame_plan_FrameUse;
typedef struct S_frame_plan_FrameSlot S_frame_plan_FrameSlot;
typedef struct S_frame_plan_FramePlan S_frame_plan_FramePlan;
typedef struct S_json_tree_Tree S_json_tree_Tree;
typedef struct S_post_compositor_Compositor S_post_compositor_Compositor;
typedef struct S_post_compositor_CompositorEnd S_post_compositor_CompositorEnd;
typedef struct S_post_draw_Drawing S_post_draw_Drawing;
typedef struct S_post_draw_Picture S_post_draw_Picture;
typedef struct S_post_draw_StepGraph S_post_draw_StepGraph;
typedef struct S_post_store_Store S_post_store_Store;
typedef struct S_post_store__Sum S_post_store__Sum;
typedef struct S_gpu_draw_TextureDesc S_gpu_draw_TextureDesc;
typedef struct S_gpu_draw_TextureInfo S_gpu_draw_TextureInfo;
typedef struct S_gpu_draw_PassDesc S_gpu_draw_PassDesc;
#if __SIZEOF_POINTER__ == 8
typedef struct S_collections_Heap__640b85ba_3 S_collections_Heap__640b85ba_3;
#else
typedef struct S_collections_Heap__4d16e6a3_3 S_collections_Heap__4d16e6a3_3;
#endif
typedef struct { int32_t tag; } tn_enum;
struct S_passes_DrawnWith { int64_t f0; int32_t f1; int32_t f2; uint8_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_passes_DrawnWith) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_passes_DrawnWith, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_passes_DrawnWith, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_passes_DrawnWith, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_passes_DrawnWith, f3) == 16, "layout");
_Static_assert(sizeof(struct S_passes_DrawnWith) == 24, "layout");
#endif
struct S_frame_plan_FramePicture { int32_t f0; int32_t f1; int32_t f2; int32_t f3; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_frame_plan_FramePicture) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePicture, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePicture, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePicture, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePicture, f3) == 12, "layout");
_Static_assert(sizeof(struct S_frame_plan_FramePicture) == 16, "layout");
#endif
struct S_frame_plan_FrameUse { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_frame_plan_FrameUse) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameUse, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameUse, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameUse, f2) == 8, "layout");
_Static_assert(sizeof(struct S_frame_plan_FrameUse) == 12, "layout");
#endif
struct S_frame_plan_FrameSlot { int64_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_frame_plan_FrameSlot) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameSlot, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameSlot, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameSlot, f2) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameSlot, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameSlot, f4) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FrameSlot, f5) == 24, "layout");
_Static_assert(sizeof(struct S_frame_plan_FrameSlot) == 32, "layout");
#endif
struct S_post_compositor_CompositorEnd { int32_t f0; int32_t f1; int32_t f2; int32_t f3; int32_t f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_post_compositor_CompositorEnd) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_CompositorEnd, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_CompositorEnd, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_CompositorEnd, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_CompositorEnd, f3) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_CompositorEnd, f4) == 16, "layout");
_Static_assert(sizeof(struct S_post_compositor_CompositorEnd) == 20, "layout");
#endif
struct S_post_draw_Picture { int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_post_draw_Picture) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Picture, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Picture, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Picture, f2) == 8, "layout");
_Static_assert(sizeof(struct S_post_draw_Picture) == 12, "layout");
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
typedef struct { int32_t tag; int32_t v0_0; } E_9212486c;
#if __SIZEOF_POINTER__ == 8
_Static_assert(sizeof(E_9212486c) == 8, "layout");
_Static_assert(__builtin_offsetof(E_9212486c, v0_0) == 4, "layout");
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
#else
struct S_json_Reader { tn_str * f0; int32_t f1; int32_t f2; tn_str * f3; int32_t f4; tn_str * f6; tn_str * f7; tn_arr * f8; tn_arr * f9; tn_arr * f10; uint8_t f5; };
#endif
struct S_frame_graph_FrameGraph { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_frame_graph_FrameGraph) + 7) / 8 == 5, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_FrameGraph, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_FrameGraph, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_FrameGraph, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_FrameGraph, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_FrameGraph, f4) == 32, "layout");
struct S_frame_graph_Ran { tn_str * f0; tn_arr * f2; tn_arr * f3; int32_t f1; };
_Static_assert((sizeof(struct S_frame_graph_Ran) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Ran, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Ran, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Ran, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Ran, f1) == 24, "layout");
#else
struct S_frame_graph_Ran { tn_str * f0; int32_t f1; tn_arr * f2; tn_arr * f3; };
#endif
struct S_frame_graph_Taken { tn_str * f0; tn_arr * f1; tn_arr * f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_frame_graph_Taken) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Taken, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Taken, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_graph_Taken, f2) == 16, "layout");
struct S_frame_plan_FramePlan { tn_arr * f0; tn_arr * f1; tn_arr * f2; int64_t f3; };
_Static_assert((sizeof(struct S_frame_plan_FramePlan) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePlan, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePlan, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePlan, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_frame_plan_FramePlan, f3) == 24, "layout");
struct S_json_tree_Tree { tn_str * f1; tn_arr * f2; tn_arr * f3; int32_t f0; };
_Static_assert((sizeof(struct S_json_tree_Tree) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f1) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f2) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f3) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_json_tree_Tree, f0) == 24, "layout");
#else
struct S_frame_plan_FramePlan { int64_t f3; tn_arr * f0; tn_arr * f1; tn_arr * f2; };
struct S_json_tree_Tree { int32_t f0; tn_str * f1; tn_arr * f2; tn_arr * f3; };
#endif
struct S_post_compositor_Compositor { tn_arr * f0; tn_arr * f1; tn_arr * f2; tn_arr * f3; tn_arr * f4; int32_t f5; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_post_compositor_Compositor) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_Compositor, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_Compositor, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_Compositor, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_Compositor, f3) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_Compositor, f4) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_post_compositor_Compositor, f5) == 40, "layout");
struct S_post_draw_Drawing { S_post_store_Store * f0; int64_t f1; tn_arr * f2; tn_str * f6; int32_t f3; int32_t f5; uint8_t f4; };
_Static_assert((sizeof(struct S_post_draw_Drawing) + 7) / 8 == 6, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f2) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f6) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f3) == 32, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f5) == 36, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_Drawing, f4) == 40, "layout");
#else
struct S_post_draw_Drawing { int64_t f1; S_post_store_Store * f0; tn_arr * f2; int32_t f3; int32_t f5; tn_str * f6; uint8_t f4; };
#endif
struct S_post_draw_StepGraph { S_frame_graph_FrameGraph * f0; tn_arr * f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_post_draw_StepGraph) + 7) / 8 == 3, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_StepGraph, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_StepGraph, f1) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_post_draw_StepGraph, f2) == 16, "layout");
#endif
struct S_post_store_Store { S_gpu_Gpu * f0; tn_arr * f1; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_post_store_Store) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store_Store, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store_Store, f1) == 8, "layout");
#endif
struct S_post_store__Sum { int64_t f3; int64_t f4; int32_t f0; int32_t f1; int32_t f2; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_post_store__Sum) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store__Sum, f3) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store__Sum, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store__Sum, f0) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store__Sum, f1) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_post_store__Sum, f2) == 24, "layout");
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
struct S_gpu_draw_PassDesc { int32_t f0; int32_t f1; float f4; float f5; float f6; float f7; float f8; uint8_t f2; uint8_t f3; uint8_t f9; };
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(struct S_gpu_draw_PassDesc) + 7) / 8 == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f1) == 4, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f4) == 8, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f5) == 12, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f6) == 16, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f7) == 20, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f8) == 24, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f2) == 28, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f3) == 29, "layout");
_Static_assert(__builtin_offsetof(struct S_gpu_draw_PassDesc, f9) == 30, "layout");
struct S_collections_Heap__640b85ba_3 { tn_arr * f0; uint8_t f1; };
_Static_assert((sizeof(struct S_collections_Heap__640b85ba_3) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(struct S_collections_Heap__640b85ba_3, f0) == 0, "layout");
_Static_assert(__builtin_offsetof(struct S_collections_Heap__640b85ba_3, f1) == 8, "layout");
#else
struct S_collections_Heap__4d16e6a3_3 { tn_arr * f0; uint8_t f1; };
#endif
typedef struct { int32_t tag; int32_t f0; } V_c7488975;
#if __SIZEOF_POINTER__ == 8
_Static_assert((sizeof(V_c7488975) + 7) / 8 == 1, "layout");
_Static_assert(__builtin_offsetof(V_c7488975, f0) == 4, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_11;
_Static_assert((sizeof(V_93a359bc_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_11, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_11;
_Static_assert((sizeof(V_caa9cd69_11) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_11, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_12;
_Static_assert((sizeof(V_93a359bc_12) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_12, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_13;
_Static_assert((sizeof(V_93a359bc_13) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_13, f0) == 8, "layout");
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_d67427f5;
_Static_assert((sizeof(V_d67427f5) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_d67427f5, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_48;
_Static_assert((sizeof(V_93a359bc_48) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_48, f0) == 8, "layout");
typedef struct { int32_t tag; tn_arr * f0; } V_caa9cd69_31;
_Static_assert((sizeof(V_caa9cd69_31) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_caa9cd69_31, f0) == 8, "layout");
typedef struct { int32_t tag; S_frame_plan_FramePlan * f0; } V_ebd13450;
_Static_assert((sizeof(V_ebd13450) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_ebd13450, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_131;
_Static_assert((sizeof(V_93a359bc_131) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_131, f0) == 8, "layout");
typedef struct { int32_t tag; S_post_compositor_Compositor * f0; } V_c8126f47;
_Static_assert((sizeof(V_c8126f47) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_c8126f47, f0) == 8, "layout");
typedef struct { int32_t tag; tn_str * f0; } V_93a359bc_132;
_Static_assert((sizeof(V_93a359bc_132) + 7) / 8 == 2, "layout");
_Static_assert(__builtin_offsetof(V_93a359bc_132, f0) == 8, "layout");
#else
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_11;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_11;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_12;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_13;
typedef struct { int32_t tag; S_json_tree_Tree * f0; } V_929f09d7;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_48;
typedef struct { int32_t tag; tn_arr * f0; } V_9cbc26ad_31;
typedef struct { int32_t tag; S_frame_plan_FramePlan * f0; } V_09f24735;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_131;
typedef struct { int32_t tag; S_post_compositor_Compositor * f0; } V_b7540f78;
typedef struct { int32_t tag; tn_str * f0; } V_ea9277c9_132;
#endif
static const tn_enum tags[] = { {0}, {1}, {2}, {3}, {4}, {5}, {6}, {7}, {8}, {9}, {10}, {11}, {12}, {13}, {14}, {15}, {16}, {17}, {18}, {19}, {20}, {21}, {22}, {23}, {24}, {25}, {26}, {27}, {28}, {29}, {30}, {31}, {32}, {33}, {34}, {35}, {36}, {37}, {38}, {39}, {40}, {41}, {42}, {43}, {44}, {45} };
#define TN_S2(x) #x
#define TN_S1(x) TN_S2(x)
#define NEMI_FLEDGE_PART
#include "../gpu.c"
#define x_fdg_encoding_copy fdg_encoding_copy
#define x_fdg_json_plain fdg_json_plain
#define x_fdg_json_same fdg_json_same
#define x_fdg_json_slot fdg_json_slot
#define x_fdg_json_closing fdg_json_closing
#define x_fdg_json_unescape fdg_json_unescape
static S_post_store_Store * f__store_passes(void * v0, tn_arr * v1);
static void f_store_wait(void * v0, tn_arr * v1, int32_t v2);
static void f_store_collect(void * v0, tn_arr * v1, int64_t v2);
static void f_store_release(void * v0, tn_arr * v1, uint8_t v2);
static inline int64_t f_store_size(void * v0, tn_arr * v1, int32_t v2, int32_t v3, uint8_t v4);
static inline int32_t f_store_retire_others(void * v0, tn_arr * v1, tn_arr * v2);
static inline int32_t f_store_target(void * v0, tn_arr * v1, int64_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, uint8_t v7, tn_str * v8);
static inline int32_t f_store_depth(void * v0, tn_arr * v1, int64_t v2, int32_t v3, int32_t v4, uint8_t v5);
static inline uint8_t f_store_storage(void * v0, tn_arr * v1, int64_t v2);
static inline uint8_t f_store_other_scene(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static void f_store_drop_others(void * v0, tn_arr * v1);
static void f_store_waiting(void * v0, tn_arr * v1, tn_arr * v2);
static void f_store_memory(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static S_post_draw_Drawing * f__drawing(void * v0, tn_arr * v1, tn_arr * v2, S_passes_DrawnWith v3);
static inline int32_t f_post_pass(void * v0, tn_arr * v1, S_passes_DrawnWith v2, S_post_draw_Picture v3, int32_t v4, tn_arr * v5, tn_arr * v6);
static tn_str * f_post_run_steps(void * v0, tn_arr * v1, tn_arr * v2, S_passes_DrawnWith v3, S_post_draw_Picture v4, tn_arr * v5, tn_arr * v6, int32_t v7, int32_t v8, tn_arr * v9);
static tn_enum * f_compositor_read(tn_str * v0, tn_arr * v1, void * v2);
static inline S_post_compositor_CompositorEnd f_compositor_run(void * v0, tn_arr * v1, S_passes_DrawnWith v2, S_post_draw_Picture v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, float v7, float v8, tn_arr * v9, void * v10, void * v11);
static inline int32_t f_compositor_program(int32_t v0);
static inline uint8_t f__ok_graphs(int32_t v0, int32_t v1);
static inline uint8_t f_valid_graphs(tn_arr * v0);
static tn_enum * f_topological(tn_arr * v0);
static tn_arr * f_bytes_encoding(tn_str * v0);
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3);
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4);
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4);
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5);
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6);
static inline int64_t f_bits_gpu(float v0);
static inline int64_t f_yes_gpu(uint8_t v0);
static inline int64_t f_pair_gpu(int64_t v0, int64_t v1);
static inline uint8_t f_healthy_gpu(S_gpu_Gpu * v0);
static inline int64_t f_fence_gpu(S_gpu_Gpu * v0);
static inline int64_t f_done_fence(S_gpu_Gpu * v0);
static inline uint8_t f_can_gpu(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_can_with(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3);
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
static S_frame_graph_FrameGraph * f_graph_frame_graph(void);
static inline int32_t f_add_picture(S_frame_graph_FrameGraph * v0, tn_str * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5);
static inline int32_t f_add_pass(S_frame_graph_FrameGraph * v0, tn_str * v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5);
static tn_enum * f_plan_frame_graph(S_frame_graph_FrameGraph * v0);
static inline int32_t f_device_format(int32_t v0);
static tn_arr * f__starts_frame_graph(S_frame_graph_FrameGraph * v0);
static tn_str * f_mismatch(S_frame_graph_FrameGraph * v0, S_frame_plan_FramePlan * v1);
static tn_str * f_refusal_frame_graph(S_gpu_Gpu * v0, S_frame_graph_FrameGraph * v1, tn_arr * v2);
static inline int64_t f_name_number(tn_str * v0);
static S_frame_graph_Taken * f_take_frame_graph(S_post_store_Store * v0, int64_t v1, S_frame_graph_FrameGraph * v2, S_frame_plan_FramePlan * v3);
static S_frame_graph_Ran * f_run_plan(S_post_store_Store * v0, int64_t v1, S_frame_graph_FrameGraph * v2, S_frame_plan_FramePlan * v3, tn_arr * v4, uint8_t v5, void * v6, void * v7);
static inline int32_t f_pixel_bytes_frame_plan(int32_t v0);
static inline int32_t f__same_names(tn_arr * v0);
static tn_enum * f_plan_frame_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3);
static void f__share_frame_plan(tn_arr * v0, S_frame_plan_FramePlan * v1);
static S_json_tree_Tree * f_nothing_json_tree(void);
static S_json_tree_Tree * f_flag_json_tree(uint8_t v0);
static S_json_tree_Tree * f_text_json_tree(tn_str * v0);
static S_json_tree_Tree * f_literal_json_tree(tn_str * v0);
static S_json_tree_Tree * f_list_json_tree(tn_arr * v0);
static S_json_tree_Tree * f_object_json_tree(tn_arr * v0, tn_arr * v1);
static S_json_tree_Tree * f__value_json_tree(S_json_Reader * v0);
static tn_enum * f_read_json_tree(tn_str * v0);
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static inline uint8_t f_has_name_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static S_json_tree_Tree * f_part_json_tree(S_json_tree_Tree * v0, tn_str * v1);
static tn_str * f_text_of_json_tree(S_json_tree_Tree * v0, tn_str * v1, tn_str * v2);
static inline double f_number_of_json_tree(S_json_tree_Tree * v0);
static tn_arr * f__names_post_compositor(void);
static tn_enum * f__fault_post_compositor(tn_str * v0);
static inline double f__number_post_compositor(S_json_tree_Tree * v0, double v1);
static tn_enum * f__find_post_compositor(S_post_compositor_Compositor * v0, tn_str * v1);
static tn_enum * f_read_post_compositor(S_json_tree_Tree * v0, void * v1);
static tn_enum * f__declare(S_post_compositor_Compositor * v0, S_frame_graph_FrameGraph * v1, tn_str * v2, int32_t v3, int32_t v4, uint8_t v5);
static tn_enum * f__pass_post_compositor(S_post_compositor_Compositor * v0, S_frame_graph_FrameGraph * v1, S_json_tree_Tree * v2, int32_t v3, tn_arr * v4, void * v5);
static inline S_post_compositor_CompositorEnd f__nothing_post_compositor(S_post_draw_Picture v0, int32_t v1, int32_t v2);
static inline int32_t f_program_of(int32_t v0);
static inline S_post_compositor_CompositorEnd f_compose_post_compositor(S_post_draw_Drawing * v0, S_post_draw_Picture v1, S_post_compositor_Compositor * v2, tn_arr * v3, float v4, float v5, void * v6, void * v7);
static inline int32_t f_format_of(S_post_draw_Drawing * v0);
static inline S_post_draw_Picture f_target_post_draw(S_post_draw_Drawing * v0, int32_t v1, int32_t v2, int32_t v3);
static void f__open_post_draw(S_post_draw_Drawing * v0, S_post_draw_Picture v1, int32_t v2, int32_t v3);
static void f__ready_post_draw(S_post_draw_Drawing * v0, int32_t v1, int32_t v2, int32_t v3);
static inline uint8_t f_pass_over(S_post_draw_Drawing * v0, S_post_draw_Picture v1, int32_t v2, tn_arr * v3, tn_arr * v4);
static void f__step_numbers(S_post_draw_Drawing * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4);
static inline uint8_t f__is_down(int32_t v0);
static inline int32_t f_run_steps(S_post_draw_Drawing * v0, S_post_draw_Picture v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6);
static inline int32_t f__have_post_draw(S_post_draw_Drawing * v0, S_post_draw_Picture v1, int32_t v2);
static S_post_draw_StepGraph * f_step_graph(S_post_draw_Picture v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, uint8_t v6);
static inline int32_t f_run_step_graph(S_post_draw_Drawing * v0, S_post_draw_Picture v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, uint8_t v7);
static inline uint8_t f__graph_step(S_post_draw_Drawing * v0, S_post_draw_StepGraph * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7);
static inline int32_t f__end_post_store(S_post_store_Store * v0);
static inline int32_t f_add_post_store(S_post_store_Store * v0, int64_t v1, int64_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int64_t v7, int64_t v8, int64_t v9);
static void f__sweep_post_store(S_post_store_Store * v0);
static void f__destroy_post_store(S_post_store_Store * v0, int32_t v1);
static inline int32_t f_find_key(S_post_store_Store * v0, int64_t v1, int64_t v2);
static void f_wait_for(S_post_store_Store * v0, int32_t v1, int64_t v2);
static void f__destroy_size(S_post_store_Store * v0, int64_t v1);
static void f_collect_post_store(S_post_store_Store * v0, int64_t v1);
static void f_release_post_store(S_post_store_Store * v0, uint8_t v1);
static void f__retire_post_store(S_post_store_Store * v0, int32_t v1);
static inline int64_t f_known_size(S_post_store_Store * v0, int32_t v1, int32_t v2);
static inline int64_t f_size_of_post_store(S_post_store_Store * v0, int32_t v1, int32_t v2);
static inline int32_t f_retire_others(S_post_store_Store * v0, tn_arr * v1);
static inline uint8_t f__has_size(tn_arr * v0, int64_t v1, int64_t v2);
static void f__trade(S_post_store_Store * v0, int32_t v1, int32_t v2);
static inline uint8_t f__is_post_store(S_post_store_Store * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static inline int32_t f_target_post_store(S_post_store_Store * v0, int64_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, uint8_t v6, tn_str * v7);
static inline int32_t f_texture_of(S_post_store_Store * v0, int64_t v1, int32_t v2);
static inline int32_t f_depth_post_store(S_post_store_Store * v0, int64_t v1, int32_t v2, int32_t v3, uint8_t v4);
static inline uint8_t f_give_storage(S_post_store_Store * v0, int32_t v1);
static inline uint8_t f_prepare_other_scene(S_post_store_Store * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_drop_other_scenes(S_post_store_Store * v0);
static inline uint8_t f__is_retired(S_post_store_Store * v0, int64_t v1);
static inline int64_t f__bytes_post_store(S_gpu_Gpu * v0, int32_t v1);
static void f_count_waiting_post_store(S_post_store_Store * v0, tn_arr * v1);
static S_post_store__Sum * f__of_size(S_post_store_Store * v0, int64_t v1, uint8_t v2);
static void f_count_memory(S_post_store_Store * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4);
static inline int32_t f_pixel_bytes_gpu_owned(int32_t v0);
static void f_copy_core(tn_arr * v0, tn_str * v1, int64_t v2);
static S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4);
static inline int32_t f_create_texture(S_gpu_Gpu * v0, S_gpu_draw_TextureDesc * v1, tn_arr * v2);
static tn_arr * f__texture_cells(S_gpu_draw_TextureDesc * v0, int64_t v1);
static void f_destroy_texture(S_gpu_Gpu * v0, int32_t v1);
static E_5baa3b28 f_texture_info(S_gpu_Gpu * v0, int32_t v1);
static inline uint8_t f_copy_color(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static S_gpu_draw_PassDesc * f_pass_desc(int32_t v0, int32_t v1);
static void f_begin_pass(S_gpu_Gpu * v0, S_gpu_draw_PassDesc * v1);
static void f_end_pass(S_gpu_Gpu * v0);
static void f_viewport(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4);
static void f_set_pipeline(S_gpu_Gpu * v0, int32_t v1);
static void f_set_vertices(S_gpu_Gpu * v0, int32_t v1, int64_t v2);
static void f_set_texture(S_gpu_Gpu * v0, int32_t v1, int32_t v2);
static void f_set_floats(S_gpu_Gpu * v0, int32_t v1, tn_arr * v2);
static void f_draw_gpu_draw(S_gpu_Gpu * v0, int64_t v1, int64_t v2);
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
#if __SIZEOF_POINTER__ == 8
static S_collections_Heap__640b85ba_3 * f_heap_int_(void);
static void f_heap_push_int_(S_collections_Heap__640b85ba_3 * v0, int32_t v1);
static inline int32_t f_heap_len_int_(S_collections_Heap__640b85ba_3 * v0);
static E_9212486c f_heap_pop_int_(S_collections_Heap__640b85ba_3 * v0);
static void f_sift_up_int_(S_collections_Heap__640b85ba_3 * v0, int32_t v1);
static void f_sift_hole_int_(S_collections_Heap__640b85ba_3 * v0, int32_t v1);
#else
static S_collections_Heap__4d16e6a3_3 * f_heap_int_(void);
static void f_heap_push_int_(S_collections_Heap__4d16e6a3_3 * v0, int32_t v1);
static inline int32_t f_heap_len_int_(S_collections_Heap__4d16e6a3_3 * v0);
static E_9212486c f_heap_pop_int_(S_collections_Heap__4d16e6a3_3 * v0);
static void f_sift_up_int_(S_collections_Heap__4d16e6a3_3 * v0, int32_t v1);
static void f_sift_hole_int_(S_collections_Heap__4d16e6a3_3 * v0, int32_t v1);
#endif
static inline int32_t f_run_step_graph_lambda_post_draw(void * v0, int32_t v1);
static inline uint8_t f_run_step_graph_lambda_post_draw_n(void * v0, int32_t v1, tn_arr * v2);
struct c_mesh_reduce_48 { int32_t * p_216; tn_u8 *o_216; tn_arr * v0; };
static void w_mesh_reduce_48(void *c_, int64_t lo, int64_t hi, int64_t *acc, int64_t base) {
struct c_mesh_reduce_48 *c = c_;
int32_t * p_216 = c->p_216; tn_u8 *o_216 = c->o_216;
tn_arr * v0 = c->v0;
int32_t v2;
for (int64_t i_216 = lo; i_216 < hi; i_216++) {
v2 = p_216[i_216];
int32_t t_217 = v0->len;
uint8_t t_218 = f__ok_graphs(v2, t_217);
if (!t_218) { *acc = 1; return; }
}
}
typedef struct { int64_t none; S_frame_plan_FramePlan * v1; } c_mesh_reduce_397;
static inline uint8_t l_mesh_reduce_24(c_mesh_reduce_397 *c, int32_t v4, int32_t v5) {
S_frame_plan_FramePlan * v1 = c->v1;
tn_arr * t_1 = v1->f1;
int64_t t_2 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 73349988490, t_2, t_1->len);
int32_t t_3 = ((S_frame_plan_FrameUse *)t_1->p)[t_2].f0;
tn_arr * t_4 = v1->f1;
int64_t t_5 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 73349988490, t_5, t_4->len);
int32_t t_6 = ((S_frame_plan_FrameUse *)t_4->p)[t_5].f0;
uint8_t t_7 = (t_3 < t_6);
if (!t_7) {
tn_arr * t_8 = v1->f1;
int64_t t_9 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_8->len, 0)) tn_panic(1, 73349988490, t_9, t_8->len);
int32_t t_10 = ((S_frame_plan_FrameUse *)t_8->p)[t_9].f0;
tn_arr * t_11 = v1->f1;
int64_t t_12 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_11->len, 0)) tn_panic(1, 73349988490, t_12, t_11->len);
int32_t t_13 = ((S_frame_plan_FrameUse *)t_11->p)[t_12].f0;
uint8_t t_14 = (t_10 == t_13);
if (t_14) {
t_14 = (v4 < v5);
}
t_7 = t_14;
}
uint8_t r = t_7;
return r;
}
TN_SORT_BY(s_mesh_reduce_24, int32_t, c_mesh_reduce_397, l_mesh_reduce_24)
static inline S_post_store_Store * f__store_passes(void * v0, tn_arr * v1) {
S_gpu_Gpu * t_1 = tn_alloc(sizeof(S_gpu_Gpu));
t_1->f0 = v0;
S_post_store_Store * t_2 = tn_alloc(sizeof(S_post_store_Store));
t_2->f0 = t_1;
t_2->f1 = v1;
return t_2;
}
static void f_store_wait(void * v0, tn_arr * v1, int32_t v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_post_store_Store * t_2 = f__store_passes(v0, v1);
f_wait_for(t_2, v2, INT64_C(0));
tn_release(mark); tn_del_out(dr_1);
}
static void f_store_collect(void * v0, tn_arr * v1, int64_t v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_post_store_Store * t_2 = f__store_passes(v0, v1);
f_collect_post_store(t_2, v2);
tn_release(mark); tn_del_out(dr_1);
}
static void f_store_release(void * v0, tn_arr * v1, uint8_t v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_post_store_Store * t_2 = f__store_passes(v0, v1);
f_release_post_store(t_2, v2);
tn_release(mark); tn_del_out(dr_1);
}
static inline int64_t f_store_size(void * v0, tn_arr * v1, int32_t v2, int32_t v3, uint8_t v4) {
S_post_store_Store * v5;
S_post_store_Store * t_1 = f__store_passes(v0, v1);
v5 = t_1;
int64_t t_2;
uint8_t t_3 = v4;
switch (t_3) {
case INT64_C(1):
{
int64_t t_4 = f_size_of_post_store(v5, v2, v3);
t_2 = t_4;
break;
}
default: {
int64_t t_5 = f_known_size(v5, v2, v3);
t_2 = t_5;
break;
}
}
return t_2;
}
static inline int32_t f_store_retire_others(void * v0, tn_arr * v1, tn_arr * v2) {
S_post_store_Store * t_1 = f__store_passes(v0, v1);
int32_t t_2 = f_retire_others(t_1, v2);
return t_2;
}
static inline int32_t f_store_target(void * v0, tn_arr * v1, int64_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, uint8_t v7, tn_str * v8) {
S_post_store_Store * t_1 = f__store_passes(v0, v1);
int32_t t_2 = f_target_post_store(t_1, v2, v3, v4, v5, v6, v7, v8);
return t_2;
}
static inline int32_t f_store_depth(void * v0, tn_arr * v1, int64_t v2, int32_t v3, int32_t v4, uint8_t v5) {
S_post_store_Store * t_1 = f__store_passes(v0, v1);
int32_t t_2 = f_depth_post_store(t_1, v2, v3, v4, v5);
return t_2;
}
static inline uint8_t f_store_storage(void * v0, tn_arr * v1, int64_t v2) {
S_post_store_Store * v3;
S_post_store_Store * t_1 = f__store_passes(v0, v1);
v3 = t_1;
int32_t t_2 = f_find_key(v3, v2, INT64_C(0));
uint8_t t_3 = f_give_storage(v3, t_2);
return t_3;
}
static inline uint8_t f_store_other_scene(void * v0, tn_arr * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
S_post_store_Store * t_1 = f__store_passes(v0, v1);
uint8_t t_2 = f_prepare_other_scene(t_1, v2, v3, v4, v5);
return t_2;
}
static void f_store_drop_others(void * v0, tn_arr * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_post_store_Store * t_2 = f__store_passes(v0, v1);
f_drop_other_scenes(t_2);
tn_release(mark); tn_del_out(dr_1);
}
static void f_store_waiting(void * v0, tn_arr * v1, tn_arr * v2) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_post_store_Store * t_2 = f__store_passes(v0, v1);
f_count_waiting_post_store(t_2, v2);
tn_release(mark); tn_del_out(dr_1);
}
static void f_store_memory(void * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_post_store_Store * t_2 = f__store_passes(v0, v1);
f_count_memory(t_2, v2, v3, v4, v5);
tn_release(mark); tn_del_out(dr_1);
}
static S_post_draw_Drawing * f__drawing(void * v0, tn_arr * v1, tn_arr * v2, S_passes_DrawnWith v3) {
S_post_store_Store * t_1 = f__store_passes(v0, v1);
int64_t t_2 = v3.f0;
int32_t t_3 = v3.f1;
uint8_t t_4 = v3.f3;
int32_t t_5 = v3.f2;
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
S_post_draw_Drawing * t_7 = tn_alloc(sizeof(S_post_draw_Drawing));
t_7->f0 = t_1;
t_7->f1 = t_2;
t_7->f2 = v2;
t_7->f3 = t_3;
t_7->f4 = t_4;
t_7->f5 = t_5;
t_7->f6 = ((tn_str *)&s_6);
return t_7;
}
static inline int32_t f_post_pass(void * v0, tn_arr * v1, S_passes_DrawnWith v2, S_post_draw_Picture v3, int32_t v4, tn_arr * v5, tn_arr * v6) {
S_post_draw_Drawing * v7;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 4623, 13740539970);
S_post_draw_Drawing * t_3 = f__drawing(v0, v1, t_2, v2);
v7 = t_3;
uint8_t t_4 = f_pass_over(v7, v3, v4, v5, v6);
int32_t t_5 = v7->f5;
int32_t t_6 = t_5;
tn_release(mark); tn_del_out(dr_1); return t_6;
}
static tn_str * f_post_run_steps(void * v0, tn_arr * v1, tn_arr * v2, S_passes_DrawnWith v3, S_post_draw_Picture v4, tn_arr * v5, tn_arr * v6, int32_t v7, int32_t v8, tn_arr * v9) {
S_post_draw_Drawing * v10;
int32_t v11;
S_post_draw_Drawing * t_1 = f__drawing(v0, v1, v2, v3);
v10 = t_1;
int32_t t_2 = v5->len;
v11 = (t_2 / 6);
int64_t t_3 = (int64_t)1;
int32_t t_4;
uint8_t t_5 = (v8 == 0);
switch (t_5) {
case INT64_C(1):
{
int32_t t_6 = f_run_steps(v10, v4, v5, v6, 0, v11, v7);
t_4 = t_6;
break;
}
default: {
int32_t t_7 = f_run_step_graph(v10, v4, v5, v6, 0, v11, v7, (v8 == 2));
t_4 = t_7;
break;
}
}
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v9->len, 0)) tn_panic(1, 13740539980, t_3, v9->len);
((int32_t *)v9->p)[t_3] = t_4;
int64_t t_8 = (int64_t)0;
int32_t t_9 = v10->f5;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v9->len, 0)) tn_panic(1, 13740539981, t_8, v9->len);
((int32_t *)v9->p)[t_8] = t_9;
tn_str * t_10 = v10->f6;
return t_10;
}
static tn_enum * f_compositor_read(tn_str * v0, tn_arr * v1, void * v2) {
tn_str * v3;
S_json_tree_Tree * v4;
tn_str * v5;
S_post_compositor_Compositor * v6;
S_post_compositor_Compositor * v7;
int32_t v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
S_post_compositor_Compositor * t_1;
S_json_tree_Tree * t_2;
tn_enum * t_3 = f_read_json_tree(v0);
tn_enum * t_4 = t_3;
switch (t_4->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v4 = ((V_d67427f5 *)t_4)->f0;
#else
v4 = ((V_929f09d7 *)t_4)->f0;
#endif
t_2 = v4;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_48 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_12));
#else
v3 = ((V_ea9277c9_48 *)t_4)->f0;
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_5)->f0 = v3;
#else
((V_ea9277c9_12 *)t_5)->f0 = v3;
#endif
return t_5;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
tn_enum * t_6 = f_read_post_compositor(t_2, v2);
tn_enum * t_7 = t_6;
switch (t_7->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_c8126f47 *)t_7)->f0;
#else
v6 = ((V_b7540f78 *)t_7)->f0;
#endif
t_1 = v6;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_132 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_93a359bc_12));
#else
v5 = ((V_ea9277c9_132 *)t_7)->f0;
tn_enum * t_8 = tn_alloc(sizeof(V_ea9277c9_12));
#endif
t_8->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_12 *)t_8)->f0 = v5;
#else
((V_ea9277c9_12 *)t_8)->f0 = v5;
#endif
return t_8;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v7 = t_1;
tn_arr * t_9 = v7->f4;
int32_t t_10 = t_9->len;
int32_t t_11 = t_10;
int64_t l_12 = v1->len; void *d_12 = (void *)v1->p;
tn_arr *r_13 = v7->f4; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_11, l_12) && tn_fits(INT64_C(0), 0, t_11, l_13), 1, 1.0)) {
for (v8 = 0; v8 < t_11; v8++) { 
int64_t t_14 = (int64_t)v8;
float t_15 = ((float *)d_13)[(int64_t)v8];
((float *)d_12)[t_14] = t_15;
}
} else {
for (v8 = 0; v8 < t_11; v8++) { 
int64_t t_16 = (int64_t)v8;
tn_arr * t_17 = v7->f4;
int64_t t_18 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 13740539988, t_18, t_17->len);
float t_19 = ((float *)t_17->p)[t_18];
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)l_12, 0)) tn_panic(1, 13740539988, t_16, l_12);
((float *)d_12)[t_16] = t_19;
}

}

tn_arr * t_20 = v7->f0;
int32_t t_21 = t_20->len;
tn_arr * t_22 = v7->f3;
int32_t t_23 = t_22->len;
int32_t t_24 = v7->f5;
tn_arr * t_25 = tn_del_arr_new(0, 3, 4, 4623, 13740539989);
((int32_t *)t_25->p)[0] = t_21;
((int32_t *)t_25->p)[1] = t_23;
((int32_t *)t_25->p)[2] = t_24;
v9 = t_25;
tn_arr * t_26 = v7->f1;
tn_arr * t_27 = v7->f2;
tn_arr * t_28 = v7->f3;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_29 = tn_arr_new(3, 8, 13740539990);
#else
tn_arr * t_29 = tn_arr_new(3, 4, 13740539990);
#endif
((tn_arr * *)t_29->p)[0] = t_26;
((tn_arr * *)t_29->p)[1] = t_27;
((tn_arr * *)t_29->p)[2] = t_28;
tn_arr * t_30 = t_29;
for (int64_t it_30 = 0; it_30 < t_30->len; it_30++) { 
v10 = ((tn_arr * *)t_30->p)[it_30];
tn_arr * t_31 = v10;
for (int64_t it_31 = 0; it_31 < t_31->len; it_31++) { 
v11 = ((int32_t *)t_31->p)[it_31];
tn_del_alive(v9, 0, 13740539990);
if (__builtin_expect(v9->len == v9->cap, 0)) tn_grow(v9, 4);
((int32_t *)v9->p)[v9->len++] = v11;
}


}


#if __SIZEOF_POINTER__ == 8
tn_enum * t_32 = tn_alloc(sizeof(V_caa9cd69_11));
#else
tn_enum * t_32 = tn_alloc(sizeof(V_9cbc26ad_11));
#endif
t_32->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_11 *)t_32)->f0 = v9;
#else
((V_9cbc26ad_11 *)t_32)->f0 = v9;
#endif
return t_32;
}
static inline S_post_compositor_CompositorEnd f_compositor_run(void * v0, tn_arr * v1, S_passes_DrawnWith v2, S_post_draw_Picture v3, tn_arr * v4, tn_arr * v5, tn_arr * v6, float v7, float v8, tn_arr * v9, void * v10, void * v11) {
S_post_draw_Drawing * v12;
int32_t v13;
int32_t v14;
S_post_compositor_Compositor * v15;
S_post_compositor_CompositorEnd v16;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4623, 13740539995);
S_post_draw_Drawing * t_2 = f__drawing(v0, v1, t_1, v2);
v12 = t_2;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)v4->len, 0)) tn_panic(1, 13740539996, t_3, v4->len);
int32_t t_4 = ((int32_t *)v4->p)[t_3];
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(t_4, 3, &t_5), 0)) tn_panic(217, 13740539996, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(3, t_5, &t_6), 0)) tn_panic(217, 13740539996, 0, 0);
v13 = t_6;
int64_t t_7 = (int64_t)1;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v4->len, 0)) tn_panic(1, 13740539997, t_7, v4->len);
int32_t t_8 = ((int32_t *)v4->p)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(t_8, 4, &t_9), 0)) tn_panic(217, 13740539997, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v13, t_9, &t_10), 0)) tn_panic(217, 13740539997, 0, 0);
v14 = t_10;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_11 = tn_arr_new(0, 8, 13740539998);
#else
tn_arr * t_11 = tn_arr_new(0, 4, 13740539998);
#endif
tn_arr * t_12 = tn_arr_slice(v4, 3, (int64_t)v13, 4, 13740539998);
tn_arr * t_13 = tn_arr_slice(v4, v13, (int64_t)v14, 4, 13740539998);
int64_t t_14 = (int64_t)1;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v4->len, 0)) tn_panic(1, 13740539998, t_14, v4->len);
int32_t t_15 = ((int32_t *)v4->p)[t_14];
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v14, t_15, &t_16), 0)) tn_panic(217, 13740539998, 0, 0);
tn_arr * t_17 = tn_arr_slice(v4, v14, (int64_t)t_16, 4, 13740539998);
int64_t t_18 = (int64_t)2;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)v4->len, 0)) tn_panic(1, 13740539998, t_18, v4->len);
int32_t t_19 = ((int32_t *)v4->p)[t_18];
S_post_compositor_Compositor * t_20 = tn_alloc(sizeof(S_post_compositor_Compositor));
t_20->f0 = t_11;
t_20->f1 = t_12;
t_20->f2 = t_13;
t_20->f3 = t_17;
t_20->f4 = v5;
t_20->f5 = t_19;
v15 = t_20;
S_post_compositor_CompositorEnd t_21 = f_compose_post_compositor(v12, v3, v15, v6, v7, v8, v10, v11);
v16 = t_21;
int64_t t_22 = (int64_t)0;
int32_t t_23 = v12->f5;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)v9->len, 0)) tn_panic(1, 13740540000, t_22, v9->len);
((int32_t *)v9->p)[t_22] = t_23;
return v16;
}
static inline int32_t f_compositor_program(int32_t v0) {
int32_t t_1 = f_program_of(v0);
return t_1;
}
static inline uint8_t f__ok_graphs(int32_t v0, int32_t v1) {
uint8_t t_1 = (v0 >= 0);
if (t_1) {
t_1 = (v0 < v1);
}
return t_1;
}
static inline uint8_t f_valid_graphs(tn_arr * v0) {
tn_arr * v1;
int32_t v2;
tn_arr *x_1 = v0;
int64_t n_1 = x_1->len;
tn_arr * *p_1 = x_1->p;
uint8_t t_1 = 1;
for (int64_t i_1 = 0; i_1 < n_1; i_1++) {
v1 = p_1[i_1];
tn_arr *x_2 = v1;
int64_t n_2 = x_2->len;
int32_t *p_2 = x_2->p;
uint8_t t_2 = 1;
struct c_mesh_reduce_48 c_mesh_reduce_48 = { p_2, 0, v0 };
if (tn_par(w_mesh_reduce_48, &c_mesh_reduce_48, sizeof c_mesh_reduce_48, n_2, 14, 1)) {
t_2 = !tn_par_any();
} else {
for (int64_t i_2 = 0; i_2 < n_2; i_2++) {
v2 = p_2[i_2];
int32_t t_3 = v0->len;
uint8_t t_4 = f__ok_graphs(v2, t_3);
if (!t_4) { t_2 = 0; break; }
}
}
if (!t_2) { t_1 = 0; break; }
}
return t_1;
}
static tn_enum * f_topological(tn_arr * v0) {
tn_arr * v1;
tn_arr * v2;
int32_t v3;
#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_3 * v4;
#else
S_collections_Heap__4d16e6a3_3 * v4;
#endif
int32_t v5;
tn_arr * v6;
int32_t v7;
int32_t v8;
int32_t v9;
uint8_t t_1 = f_valid_graphs(v0);
if ((!t_1)) {
return ((tn_enum *)&tags[1]);
}
int32_t t_2 = v0->len;
tn_arr * t_3 = tn_arr_fill(t_2, &(int32_t){ 0 }, 4, 49106911316);
v1 = t_3;
tn_arr * t_4 = v0;
int32_t t_5 = t_4->len;
int64_t l_6 = v1->len; void *d_6 = (void *)v1->p;
for (int64_t it_4 = 0; it_4 < t_5; it_4++) { 
v2 = ((tn_arr * *)t_4->p)[it_4];
tn_arr * t_7 = v2;
int32_t t_8 = t_7->len;
for (int64_t it_7 = 0; it_7 < t_8; it_7++) { 
v3 = ((int32_t *)t_7->p)[it_7];
int64_t t_9 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_6, 0)) tn_panic(1, 49106911318, t_9, l_6);
int32_t t_10 = ((int32_t *)d_6)[t_9];
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, 1, &t_11), 0)) tn_panic(217, 49106911318, 0, 0);
((int32_t *)d_6)[t_9] = t_11;
}


}


#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_3 * t_12 = f_heap_int_();
#else
S_collections_Heap__4d16e6a3_3 * t_12 = f_heap_int_();
#endif
v4 = t_12;
int32_t t_13 = v0->len;
int32_t t_14 = t_13;
tn_side sv0; tn_side_enter(&sv0);
char *m_15 = tn_mark();
int64_t dr_16 = tn_del_in();
{
for (v5 = 0; v5 < t_14; v5++) { tn_release(m_15); tn_del_round(dr_16);
int64_t t_17 = (int64_t)v5;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)v1->len, 0)) tn_panic(1, 49106911322, t_17, v1->len);
int32_t t_18 = ((int32_t *)v1->p)[t_17];
if ((t_18 == 0)) {
tn_ks = &sv0; tn_ksd = 0;
f_heap_push_int_(v4, v5);
}
}
tn_release(m_15); tn_del_round(dr_16);
}
tn_side_exit(&sv0); tn_del_out(dr_16);
tn_arr * t_19 = tn_del_arr_new(0, 0, 4, 4623, 49106911324);
v6 = t_19;
tn_side sv1; tn_side_enter(&sv1);
char *m_20 = tn_mark();
int64_t dr_21 = tn_del_in();
for (;;) { tn_release(m_20); tn_del_round(dr_21);
int32_t t_22 = f_heap_len_int_(v4);
if (!(t_22 > 0)) break;
int32_t t_23;
E_9212486c t_24 = f_heap_pop_int_(v4);
E_9212486c t_25 = t_24;
switch (t_25.tag) {
case INT64_C(0):
{
v7 = t_25.v0_0;
t_23 = v7;
break;
}
case INT64_C(1):
{
t_23 = 0;
break;
}
default: __builtin_unreachable();
}
v8 = t_23;
tn_del_alive(v6, 0, 49106911327);
if (__builtin_expect(v6->len == v6->cap, 0)) tn_grow_in(v6, 4, &sv1);
((int32_t *)v6->p)[v6->len++] = v8;
int64_t t_26 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)v0->len, 0)) tn_panic(1, 49106911328, t_26, v0->len);
tn_arr * t_27 = ((tn_arr * *)v0->p)[t_26];
tn_arr * t_28 = t_27;
tn_side sv2; tn_side_enter(&sv2);
char *m_29 = tn_mark();
int64_t dr_30 = tn_del_in();
for (int64_t it_28 = 0; it_28 < t_28->len; it_28++) { tn_release(m_29); tn_del_round(dr_30);
v9 = ((int32_t *)t_28->p)[it_28];
int64_t t_31 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v1->len, 0)) tn_panic(1, 49106911329, t_31, v1->len);
int32_t t_32 = ((int32_t *)v1->p)[t_31];
int32_t t_33; if (__builtin_expect(__builtin_sub_overflow(t_32, 1, &t_33), 0)) tn_panic(217, 49106911329, 0, 0);
((int32_t *)v1->p)[t_31] = t_33;
int64_t t_34 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v1->len, 0)) tn_panic(1, 49106911330, t_34, v1->len);
int32_t t_35 = ((int32_t *)v1->p)[t_34];
if ((t_35 == 0)) {
tn_ks = &sv1; tn_ksd = 0;
f_heap_push_int_(v4, v9);
}
}
tn_release(m_29); tn_del_round(dr_30);
tn_side_exit(&sv2); tn_del_out(dr_30);
}
tn_release(m_20); tn_del_round(dr_21);
tn_side_exit(&sv1); tn_del_out(dr_21);
int32_t t_36 = v6->len;
int32_t t_37 = v0->len;
if ((t_36 < t_37)) {
return ((tn_enum *)&tags[1]);
}
#if __SIZEOF_POINTER__ == 8
tn_enum * t_38 = tn_alloc(sizeof(V_caa9cd69_31));
#else
tn_enum * t_38 = tn_alloc(sizeof(V_9cbc26ad_31));
#endif
t_38->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_caa9cd69_31 *)t_38)->f0 = v6;
#else
((V_9cbc26ad_31 *)t_38)->f0 = v6;
#endif
return t_38;
}
static tn_arr * f_bytes_encoding(tn_str * v0) {
tn_arr * v1;
int32_t t_1 = v0->len;
tn_arr * t_2 = tn_arr_fill(t_1, &(uint8_t){ 0 }, 1, 41607495741);
v1 = t_2;
int32_t t_3 = v0->len;
f_copy_core(v1, v0, ((int64_t)t_3));
return v1;
}
static inline int64_t f_ask_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3) { return x_nemi_gpu_ask(v0, v1, v2, v3); }
static inline int64_t f_row_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4) { return x_nemi_gpu_row(v0, v1, v2, v3, v4->p); }
static inline int64_t f_float_uniforms(void * v0, int32_t v1, int32_t v2, tn_arr * v3, int64_t v4) { return x_nemi_gpu_uniforms(v0, v1, v2, v3->p, v4); }
static inline int64_t f_answer_gpu(void * v0, int32_t v1, int64_t v2, int64_t v3, tn_arr * v4, int64_t v5) { return x_nemi_gpu_data(v0, v1, v2, v3, v4->p, v5); }
static inline int64_t f_make_of(void * v0, int32_t v1, int64_t v2, tn_arr * v3, tn_arr * v4, int64_t v5, tn_str * v6) { char b6[64]; char *s6 = tn_cstr_at(v6, b6, 6); return x_nemi_gpu_make(v0, v1, v2, v3->p, v4->p, v5, s6); }
static inline int64_t f_bits_gpu(float v0) { return x_nemi_gpu_bits(v0); }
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
static inline int64_t f_done_fence(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 37, INT64_C(4), INT64_C(0));
return t_2;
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
static inline S_json_Reader * f_reader_json(tn_str * v0) {
int32_t t_1 = v0->len;
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_3 = { 0, { 0 } };
static const struct { int32_t len; char d[1]; } s_4 = { 0, { 0 } };
tn_arr * t_5 = tn_del_arr_new(0, 1, 8, 4628, 27581743132);
((double *)t_5->p)[0] = (0.0);
tn_arr * t_6 = tn_del_arr_new(0, 1, 8, 4627, 27581743132);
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
static inline S_frame_graph_FrameGraph * f_graph_frame_graph(void) {
tn_arr * t_1 = tn_arr_new(0, sizeof(S_frame_plan_FramePicture), 8086618152);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_2 = tn_arr_new(0, 8, 8086618152);
tn_arr * t_3 = tn_arr_new(0, 8, 8086618152);
#else
tn_arr * t_2 = tn_arr_new(0, 4, 8086618152);
tn_arr * t_3 = tn_arr_new(0, 4, 8086618152);
#endif
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 4623, 8086618152);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 4623, 8086618152);
S_frame_graph_FrameGraph * t_6 = tn_alloc(sizeof(S_frame_graph_FrameGraph));
t_6->f0 = t_1;
t_6->f1 = t_2;
t_6->f2 = t_3;
t_6->f3 = t_4;
t_6->f4 = t_5;
return t_6;
}
static inline int32_t f_add_picture(S_frame_graph_FrameGraph * v0, tn_str * v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5) {
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, sizeof(S_frame_plan_FramePicture), ks);
((S_frame_plan_FramePicture *)t_1->p)[t_1->len++] = ((S_frame_plan_FramePicture){ .f0 = v2, .f1 = v3, .f2 = v4, .f3 = v5 });
tn_arr * t_2 = v0->f1;
tn_str * t_3 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 8, ks);
#else
if (__builtin_expect(t_2->len == t_2->cap, 0)) tn_grow_in(t_2, 4, ks);
#endif
((tn_str * *)t_2->p)[t_2->len++] = t_3;
tn_arr * t_4 = v0->f1;
int32_t t_5 = t_4->len;
return (t_5 - 1);
}
static inline int32_t f_add_pass(S_frame_graph_FrameGraph * v0, tn_str * v1, int32_t v2, tn_arr * v3, tn_arr * v4, tn_arr * v5) {
tn_arr * v6;
int32_t v7;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f2;
tn_str * t_2 = tn_keep_ks(v1, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 8, ks);
#else
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
#endif
((tn_str * *)t_1->p)[t_1->len++] = t_2;
tn_arr * t_3 = v0->f3;
tn_del_alive(t_3, 0, 8086618162);
if (__builtin_expect(t_3->len == t_3->cap, 0)) tn_grow_in(t_3, 4, ks);
((int32_t *)t_3->p)[t_3->len++] = v2;
tn_arr * t_4 = v0->f4;
int32_t t_5 = v3->len;
tn_del_alive(t_4, 0, 8086618163);
if (__builtin_expect(t_4->len == t_4->cap, 0)) tn_grow_in(t_4, 4, ks);
((int32_t *)t_4->p)[t_4->len++] = t_5;
tn_arr * t_6 = v0->f4;
int32_t t_7 = v4->len;
tn_del_alive(t_6, 0, 8086618164);
if (__builtin_expect(t_6->len == t_6->cap, 0)) tn_grow_in(t_6, 4, ks);
((int32_t *)t_6->p)[t_6->len++] = t_7;
tn_arr * t_8 = v0->f4;
int32_t t_9 = v5->len;
tn_del_alive(t_8, 0, 8086618165);
if (__builtin_expect(t_8->len == t_8->cap, 0)) tn_grow_in(t_8, 4, ks);
((int32_t *)t_8->p)[t_8->len++] = t_9;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_10 = tn_arr_new(3, 8, 8086618166);
#else
tn_arr * t_10 = tn_arr_new(3, 4, 8086618166);
#endif
((tn_arr * *)t_10->p)[0] = v3;
((tn_arr * *)t_10->p)[1] = v4;
((tn_arr * *)t_10->p)[2] = v5;
tn_arr * t_11 = t_10;
for (int64_t it_11 = 0; it_11 < t_11->len; it_11++) { 
v6 = ((tn_arr * *)t_11->p)[it_11];
tn_arr * t_12 = v6;
for (int64_t it_12 = 0; it_12 < t_12->len; it_12++) { 
v7 = ((int32_t *)t_12->p)[it_12];
tn_arr * t_13 = v0->f4;
tn_del_alive(t_13, 0, 8086618166);
if (__builtin_expect(t_13->len == t_13->cap, 0)) tn_grow_in(t_13, 4, ks);
((int32_t *)t_13->p)[t_13->len++] = v7;
}


}


tn_arr * t_14 = v0->f2;
int32_t t_15 = t_14->len;
return (t_15 - 1);
}
static tn_enum * f_plan_frame_graph(S_frame_graph_FrameGraph * v0) {
tn_arr * t_1 = v0->f0;
tn_arr * t_2 = v0->f1;
tn_arr * t_3 = v0->f2;
tn_arr * t_4 = v0->f4;
tn_enum * t_5 = f_plan_frame_plan(t_1, t_2, t_3, t_4);
return t_5;
}
static inline int32_t f_device_format(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 0);
switch (t_2) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 == 1);
switch (t_4) {
case INT64_C(1):
{
t_3 = 12;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v0 == 4);
switch (t_6) {
case INT64_C(1):
{
t_5 = 2;
break;
}
default: {
t_5 = (-1);
break;
}
}
t_3 = t_5;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static tn_arr * f__starts_frame_graph(S_frame_graph_FrameGraph * v0) {
tn_arr * v1;
int32_t v2;
tn_str * v3;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4623, 8086618176);
v1 = t_1;
v2 = 0;
tn_arr * t_2 = v0->f2;
tn_arr * t_3 = t_2;
for (int64_t it_3 = 0; it_3 < t_3->len; it_3++) { 
v3 = ((tn_str * *)t_3->p)[it_3];
tn_del_alive(v1, 0, 8086618179);
if (__builtin_expect(v1->len == v1->cap, 0)) tn_grow(v1, 4);
((int32_t *)v1->p)[v1->len++] = v2;
tn_arr * t_4 = v0->f4;
int64_t t_5 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 8086618180, t_5, t_4->len);
int32_t t_6 = ((int32_t *)t_4->p)[t_5];
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(3, t_6, &t_7), 0)) tn_panic(217, 8086618180, 0, 0);
tn_arr * t_8 = v0->f4;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_9), 0)) tn_panic(217, 8086618180, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 8086618180, t_10, t_8->len);
int32_t t_11 = ((int32_t *)t_8->p)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(t_7, t_11, &t_12), 0)) tn_panic(217, 8086618180, 0, 0);
tn_arr * t_13 = v0->f4;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_14), 0)) tn_panic(217, 8086618180, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 8086618180, t_15, t_13->len);
int32_t t_16 = ((int32_t *)t_13->p)[t_15];
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(t_12, t_16, &t_17), 0)) tn_panic(217, 8086618180, 0, 0);
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v2, t_17, &t_18), 0)) tn_panic(217, 8086618180, 0, 0);
v2 = t_18;
}


return v1;
}
static tn_str * f_mismatch(S_frame_graph_FrameGraph * v0, S_frame_plan_FramePlan * v1) {
int32_t v2;
tn_arr * v3;
int32_t v4;
tn_arr * t_1 = v1->f1;
int32_t t_2 = t_1->len;
tn_arr * t_3 = v0->f0;
int32_t t_4 = t_3->len;
uint8_t t_5 = (t_2 != t_4);
if (!t_5) {
tn_arr * t_6 = v1->f0;
int32_t t_7 = t_6->len;
tn_arr * t_8 = v0->f2;
int32_t t_9 = t_8->len;
t_5 = (t_7 != t_9);
}
if (t_5) {
static const struct { int32_t len; char d[55]; } s_10 = { 54, { 80,82,73,83,77,65,32,100,105,115,112,97,116,99,104,58,32,105,110,118,97,108,105,100,32,111,114,32,105,110,99,111,109,112,97,116,105,98,108,101,32,99,111,109,112,105,108,101,100,32,112,108,97,110,0 } };
return ((tn_str *)&s_10);
}
tn_arr * t_11 = v0->f0;
int32_t t_12 = t_11->len;
int32_t t_13 = t_12;
char *m_14 = tn_mark();
int64_t dr_15 = tn_del_in();
tn_arr *r_16 = v0->f0; int64_t l_16 = r_16 ? r_16->len : 0; void *d_16 = r_16 ? r_16->p : 0;
tn_arr *r_17 = v1->f1; int64_t l_17 = r_17 ? r_17->len : 0; void *d_17 = r_17 ? r_17->p : 0;
tn_arr *r_18 = v1->f1; int64_t l_18 = r_18 ? r_18->len : 0; void *d_18 = r_18 ? r_18->p : 0;
tn_arr *r_19 = v0->f1; int64_t l_19 = r_19 ? r_19->len : 0; void *d_19 = r_19 ? r_19->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_13, l_16) && tn_fits(INT64_C(0), 0, t_13, l_17) && tn_fits(INT64_C(0), 0, t_13, l_18) && tn_fits(INT64_C(0), 0, t_13, l_19), 1, 1.0)) {
for (v2 = 0; v2 < t_13; v2++) { tn_release(m_14); tn_del_round(dr_15);
int64_t t_20 = (int64_t)v2;
int32_t t_21 = ((S_frame_plan_FramePicture *)d_16)[t_20].f3;
uint8_t t_22 = ((t_21 & 1) == 0);
if (t_22) {
int64_t t_23 = (int64_t)v2;
int32_t t_24 = ((S_frame_plan_FrameUse *)d_17)[t_23].f2;
uint8_t t_25 = (t_24 < 0);
if (!t_25) {
int64_t t_26 = (int64_t)v2;
int32_t t_27 = ((S_frame_plan_FrameUse *)d_18)[t_26].f2;
tn_arr * t_28 = v1->f2;
int32_t t_29 = t_28->len;
t_25 = (t_27 >= t_29);
}
t_22 = t_25;
}
if (t_22) {
static const struct { int32_t len; char d[44]; } s_30 = { 43, { 80,82,73,83,77,65,32,100,105,115,112,97,116,99,104,58,32,109,105,115,115,105,110,103,32,105,110,116,101,114,110,97,108,32,115,108,111,116,32,102,111,114,32,0 } };
tn_str * t_31 = ((tn_str * *)d_19)[(int64_t)v2];
tn_str * t_32 = tn_concat(((tn_str *)&s_30), t_31);
tn_str * t_33 = t_32;
tn_del_out(dr_15);
return t_33;
}
}
} else {
for (v2 = 0; v2 < t_13; v2++) { tn_release(m_14); tn_del_round(dr_15);
tn_arr * t_34 = v0->f0;
int64_t t_35 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 8086618189, t_35, t_34->len);
int32_t t_36 = ((S_frame_plan_FramePicture *)t_34->p)[t_35].f3;
uint8_t t_37 = ((t_36 & 1) == 0);
if (t_37) {
tn_arr * t_38 = v1->f1;
int64_t t_39 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 8086618189, t_39, t_38->len);
int32_t t_40 = ((S_frame_plan_FrameUse *)t_38->p)[t_39].f2;
uint8_t t_41 = (t_40 < 0);
if (!t_41) {
tn_arr * t_42 = v1->f1;
int64_t t_43 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 8086618189, t_43, t_42->len);
int32_t t_44 = ((S_frame_plan_FrameUse *)t_42->p)[t_43].f2;
tn_arr * t_45 = v1->f2;
int32_t t_46 = t_45->len;
t_41 = (t_44 >= t_46);
}
t_37 = t_41;
}
if (t_37) {
static const struct { int32_t len; char d[44]; } s_47 = { 43, { 80,82,73,83,77,65,32,100,105,115,112,97,116,99,104,58,32,109,105,115,115,105,110,103,32,105,110,116,101,114,110,97,108,32,115,108,111,116,32,102,111,114,32,0 } };
tn_arr * t_48 = v0->f1;
int64_t t_49 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)t_48->len, 0)) tn_panic(1, 8086618189, t_49, t_48->len);
tn_str * t_50 = ((tn_str * *)t_48->p)[t_49];
tn_str * t_51 = tn_concat(((tn_str *)&s_47), t_50);
tn_str * t_52 = t_51;
tn_del_out(dr_15);
return t_52;
}
}
tn_release(m_14); tn_del_round(dr_15);
}
 tn_del_out(dr_15);
tn_arr * t_53 = v0->f2;
int32_t t_54 = t_53->len;
tn_arr * t_55 = tn_arr_fill(t_54, &(uint8_t){ 0 }, 1, 8086618191);
v3 = t_55;
tn_arr * t_56 = v1->f0;
tn_arr * t_57 = t_56;
int32_t t_58 = t_57->len;
int64_t l_59 = v3->len; void *d_59 = (void *)v3->p;
for (int64_t it_57 = 0; it_57 < t_58; it_57++) { 
v4 = ((int32_t *)t_57->p)[it_57];
uint8_t t_60 = (v4 < 0);
if (!t_60) {
int32_t t_61 = v3->len;
t_60 = (v4 >= t_61);
}
uint8_t t_62 = t_60;
if (!t_62) {
int64_t t_63 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)l_59, 0)) tn_panic(1, 8086618193, t_63, l_59);
uint8_t t_64 = ((tn_u8 *)d_59)[t_63];
t_62 = t_64;
}
if (t_62) {
static const struct { int32_t len; char d[46]; } s_65 = { 45, { 80,82,73,83,77,65,32,100,105,115,112,97,116,99,104,58,32,105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,32,112,97,115,115,32,73,68,0 } };
return ((tn_str *)&s_65);
}
int64_t t_66 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)l_59, 0)) tn_panic(1, 8086618194, t_66, l_59);
((tn_u8 *)d_59)[t_66] = 1;
}


static const struct { int32_t len; char d[1]; } s_67 = { 0, { 0 } };
return ((tn_str *)&s_67);
}
static tn_str * f_refusal_frame_graph(S_gpu_Gpu * v0, S_frame_graph_FrameGraph * v1, tn_arr * v2) {
int32_t v3;
S_frame_plan_FramePicture v4;
uint8_t v5;
int32_t v6;
tn_arr * v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
S_frame_plan_FramePicture v12;
S_frame_plan_FramePicture v13;
tn_arr * t_1 = v1->f0;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
char *m_5 = tn_mark();
int64_t dr_6 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
for (v3 = 0; v3 < t_3; v3++) { tn_release(m_5); tn_del_round(dr_6);
tn_arr * t_7 = v1->f0;
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 8086618202, t_8, t_7->len);
S_frame_plan_FramePicture t_9 = ((S_frame_plan_FramePicture *)t_7->p)[t_8];
v4 = t_9;
int32_t t_10 = v4.f3;
v5 = ((t_10 & 1) != 0);
int32_t t_11 = v4.f0;
int32_t t_12 = f_device_format(t_11);
v6 = t_12;
uint8_t t_13 = (v6 < 0);
if (!t_13) {
uint8_t t_14 = (!v5);
if (t_14) {
uint8_t t_15 = f_can_with(v0, 10, v6, 0);
t_14 = (!t_15);
}
t_13 = t_14;
}
if (t_13) {
static const struct { int32_t len; char d[36]; } s_16 = { 35, { 80,82,73,83,77,65,32,82,72,73,58,32,117,110,115,117,112,112,111,114,116,101,100,32,102,111,114,109,97,116,32,102,111,114,32,0 } };
tn_arr * t_17 = v1->f1;
int64_t t_18 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_17->len, 0)) tn_panic(1, 8086618205, t_18, t_17->len);
tn_str * t_19 = ((tn_str * *)t_17->p)[t_18];
tn_str * t_20 = tn_concat(((tn_str *)&s_16), t_19);
tn_str * t_21 = t_20;
tn_del_out(dr_6);
return t_21;
}
uint8_t t_22 = v5;
if (t_22) {
int32_t t_23 = v2->len;
uint8_t t_24 = (v3 >= t_23);
if (!t_24) {
int32_t t_25 = ((int32_t *)d_4)[(int64_t)v3];
t_24 = (t_25 == 0);
}
t_22 = t_24;
}
if (t_22) {
static const struct { int32_t len; char d[30]; } s_26 = { 29, { 80,82,73,83,77,65,32,82,72,73,58,32,109,105,115,115,105,110,103,32,101,120,116,101,114,110,97,108,32,0 } };
tn_arr * t_27 = v1->f1;
int64_t t_28 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 8086618206, t_28, t_27->len);
tn_str * t_29 = ((tn_str * *)t_27->p)[t_28];
tn_str * t_30 = tn_concat(((tn_str *)&s_26), t_29);
tn_str * t_31 = t_30;
tn_del_out(dr_6);
return t_31;
}
}
} else {
for (v3 = 0; v3 < t_3; v3++) { tn_release(m_5); tn_del_round(dr_6);
tn_arr * t_32 = v1->f0;
int64_t t_33 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_32->len, 0)) tn_panic(1, 8086618202, t_33, t_32->len);
S_frame_plan_FramePicture t_34 = ((S_frame_plan_FramePicture *)t_32->p)[t_33];
v4 = t_34;
int32_t t_35 = v4.f3;
v5 = ((t_35 & 1) != 0);
int32_t t_36 = v4.f0;
int32_t t_37 = f_device_format(t_36);
v6 = t_37;
uint8_t t_38 = (v6 < 0);
if (!t_38) {
uint8_t t_39 = (!v5);
if (t_39) {
uint8_t t_40 = f_can_with(v0, 10, v6, 0);
t_39 = (!t_40);
}
t_38 = t_39;
}
if (t_38) {
static const struct { int32_t len; char d[36]; } s_41 = { 35, { 80,82,73,83,77,65,32,82,72,73,58,32,117,110,115,117,112,112,111,114,116,101,100,32,102,111,114,109,97,116,32,102,111,114,32,0 } };
tn_arr * t_42 = v1->f1;
int64_t t_43 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_42->len, 0)) tn_panic(1, 8086618205, t_43, t_42->len);
tn_str * t_44 = ((tn_str * *)t_42->p)[t_43];
tn_str * t_45 = tn_concat(((tn_str *)&s_41), t_44);
tn_str * t_46 = t_45;
tn_del_out(dr_6);
return t_46;
}
uint8_t t_47 = v5;
if (t_47) {
int32_t t_48 = v2->len;
uint8_t t_49 = (v3 >= t_48);
if (!t_49) {
int64_t t_50 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_50 >= (uint64_t)l_4, 0)) tn_panic(1, 8086618206, t_50, l_4);
int32_t t_51 = ((int32_t *)d_4)[t_50];
t_49 = (t_51 == 0);
}
t_47 = t_49;
}
if (t_47) {
static const struct { int32_t len; char d[30]; } s_52 = { 29, { 80,82,73,83,77,65,32,82,72,73,58,32,109,105,115,115,105,110,103,32,101,120,116,101,114,110,97,108,32,0 } };
tn_arr * t_53 = v1->f1;
int64_t t_54 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 8086618206, t_54, t_53->len);
tn_str * t_55 = ((tn_str * *)t_53->p)[t_54];
tn_str * t_56 = tn_concat(((tn_str *)&s_52), t_55);
tn_str * t_57 = t_56;
tn_del_out(dr_6);
return t_57;
}
}
tn_release(m_5); tn_del_round(dr_6);
}
 tn_del_out(dr_6);
tn_arr * t_58 = f__starts_frame_graph(v1);
v7 = t_58;
tn_arr * t_59 = v1->f2;
int32_t t_60 = t_59->len;
int32_t t_61 = t_60;
int64_t l_62 = v7->len; void *d_62 = (void *)v7->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_61, l_62), 1, 1.0)) {
for (v8 = 0; v8 < t_61; v8++) { 
int32_t t_63 = ((int32_t *)d_62)[(int64_t)v8];
v9 = t_63;
tn_arr * t_64 = v1->f4;
int64_t t_65 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_64->len, 0)) tn_panic(1, 8086618211, t_65, t_64->len);
int32_t t_66 = ((int32_t *)t_64->p)[t_65];
v10 = t_66;
tn_arr * t_67 = v1->f4;
int32_t t_68; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_68), 0)) tn_panic(217, 8086618212, 0, 0);
int64_t t_69 = (int64_t)t_68;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_67->len, 0)) tn_panic(1, 8086618212, t_69, t_67->len);
int32_t t_70 = ((int32_t *)t_67->p)[t_69];
v11 = t_70;
tn_arr * t_71 = v1->f3;
int64_t t_72 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 8086618213, t_72, t_71->len);
int32_t t_73 = ((int32_t *)t_71->p)[t_72];
if ((t_73 == 2)) {
uint8_t t_74 = (v10 != 1);
if (!t_74) {
t_74 = (v11 != 1);
}
if (t_74) {
static const struct { int32_t len; char d[53]; } s_75 = { 52, { 80,82,73,83,77,65,32,82,72,73,58,32,67,111,112,121,32,114,101,113,117,105,114,101,115,32,101,120,97,99,116,108,121,32,111,110,101,32,114,101,97,100,32,97,110,100,32,119,114,105,116,101,0 } };
return ((tn_str *)&s_75);
}
tn_arr * t_76 = v1->f0;
tn_arr * t_77 = v1->f4;
int32_t t_78; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_78), 0)) tn_panic(217, 8086618215, 0, 0);
int64_t t_79 = (int64_t)t_78;
if (__builtin_expect((uint64_t)t_79 >= (uint64_t)t_77->len, 0)) tn_panic(1, 8086618215, t_79, t_77->len);
int32_t t_80 = ((int32_t *)t_77->p)[t_79];
int64_t t_81 = (int64_t)t_80;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_76->len, 0)) tn_panic(1, 8086618215, t_81, t_76->len);
S_frame_plan_FramePicture t_82 = ((S_frame_plan_FramePicture *)t_76->p)[t_81];
v12 = t_82;
tn_arr * t_83 = v1->f0;
tn_arr * t_84 = v1->f4;
int32_t t_85; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_85), 0)) tn_panic(217, 8086618216, 0, 0);
int64_t t_86 = (int64_t)t_85;
if (__builtin_expect((uint64_t)t_86 >= (uint64_t)t_84->len, 0)) tn_panic(1, 8086618216, t_86, t_84->len);
int32_t t_87 = ((int32_t *)t_84->p)[t_86];
int64_t t_88 = (int64_t)t_87;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_83->len, 0)) tn_panic(1, 8086618216, t_88, t_83->len);
S_frame_plan_FramePicture t_89 = ((S_frame_plan_FramePicture *)t_83->p)[t_88];
v13 = t_89;
int32_t t_90 = v12.f0;
uint8_t t_91 = (t_90 != 0);
if (!t_91) {
int32_t t_92 = v13.f0;
t_91 = (t_92 != 0);
}
uint8_t t_93 = t_91;
if (!t_93) {
int32_t t_94 = v12.f1;
int32_t t_95 = v13.f1;
t_93 = (t_94 != t_95);
}
uint8_t t_96 = t_93;
if (!t_96) {
int32_t t_97 = v12.f2;
int32_t t_98 = v13.f2;
t_96 = (t_97 != t_98);
}
if (t_96) {
static const struct { int32_t len; char d[54]; } s_99 = { 53, { 80,82,73,83,77,65,32,82,72,73,58,32,99,111,112,121,67,111,108,111,114,32,114,101,113,117,105,114,101,115,32,109,97,116,99,104,105,110,103,32,82,71,66,65,56,32,116,97,114,103,101,116,115,0 } };
return ((tn_str *)&s_99);
}
} else {
tn_arr * t_100 = v1->f3;
int64_t t_101 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_100->len, 0)) tn_panic(1, 8086618218, t_101, t_100->len);
int32_t t_102 = ((int32_t *)t_100->p)[t_101];
if ((t_102 == 1)) {
uint8_t t_103 = f_can_gpu(v0, 0);
if ((!t_103)) {
static const struct { int32_t len; char d[42]; } s_104 = { 41, { 80,82,73,83,77,65,32,82,72,73,58,32,99,111,109,112,117,116,101,32,117,110,115,117,112,112,111,114,116,101,100,32,111,110,32,100,101,118,105,99,101,0 } };
return ((tn_str *)&s_104);
}
} else {
if ((v11 != 1)) {
static const struct { int32_t len; char d[55]; } s_105 = { 54, { 80,82,73,83,77,65,32,82,72,73,58,32,114,97,115,116,101,114,32,99,117,114,114,101,110,116,108,121,32,114,101,113,117,105,114,101,115,32,111,110,101,32,99,111,108,111,114,32,111,117,116,112,117,116,0 } };
return ((tn_str *)&s_105);
}
tn_arr * t_106 = v1->f0;
tn_arr * t_107 = v1->f4;
int32_t t_108; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_108), 0)) tn_panic(217, 8086618222, 0, 0);
int32_t t_109; if (__builtin_expect(__builtin_add_overflow(t_108, v10, &t_109), 0)) tn_panic(217, 8086618222, 0, 0);
int64_t t_110 = (int64_t)t_109;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)t_107->len, 0)) tn_panic(1, 8086618222, t_110, t_107->len);
int32_t t_111 = ((int32_t *)t_107->p)[t_110];
int64_t t_112 = (int64_t)t_111;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_106->len, 0)) tn_panic(1, 8086618222, t_112, t_106->len);
int32_t t_113 = ((S_frame_plan_FramePicture *)t_106->p)[t_112].f0;
if ((t_113 == 4)) {
static const struct { int32_t len; char d[46]; } s_114 = { 45, { 80,82,73,83,77,65,32,82,72,73,58,32,100,101,112,116,104,45,111,110,108,121,32,114,97,115,116,101,114,32,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,0 } };
return ((tn_str *)&s_114);
}
}
}
}
} else {
for (v8 = 0; v8 < t_61; v8++) { 
int64_t t_115 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_115 >= (uint64_t)l_62, 0)) tn_panic(1, 8086618210, t_115, l_62);
int32_t t_116 = ((int32_t *)d_62)[t_115];
v9 = t_116;
tn_arr * t_117 = v1->f4;
int64_t t_118 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)t_117->len, 0)) tn_panic(1, 8086618211, t_118, t_117->len);
int32_t t_119 = ((int32_t *)t_117->p)[t_118];
v10 = t_119;
tn_arr * t_120 = v1->f4;
int32_t t_121; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_121), 0)) tn_panic(217, 8086618212, 0, 0);
int64_t t_122 = (int64_t)t_121;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)t_120->len, 0)) tn_panic(1, 8086618212, t_122, t_120->len);
int32_t t_123 = ((int32_t *)t_120->p)[t_122];
v11 = t_123;
tn_arr * t_124 = v1->f3;
int64_t t_125 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)t_124->len, 0)) tn_panic(1, 8086618213, t_125, t_124->len);
int32_t t_126 = ((int32_t *)t_124->p)[t_125];
if ((t_126 == 2)) {
uint8_t t_127 = (v10 != 1);
if (!t_127) {
t_127 = (v11 != 1);
}
if (t_127) {
static const struct { int32_t len; char d[53]; } s_128 = { 52, { 80,82,73,83,77,65,32,82,72,73,58,32,67,111,112,121,32,114,101,113,117,105,114,101,115,32,101,120,97,99,116,108,121,32,111,110,101,32,114,101,97,100,32,97,110,100,32,119,114,105,116,101,0 } };
return ((tn_str *)&s_128);
}
tn_arr * t_129 = v1->f0;
tn_arr * t_130 = v1->f4;
int32_t t_131; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_131), 0)) tn_panic(217, 8086618215, 0, 0);
int64_t t_132 = (int64_t)t_131;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)t_130->len, 0)) tn_panic(1, 8086618215, t_132, t_130->len);
int32_t t_133 = ((int32_t *)t_130->p)[t_132];
int64_t t_134 = (int64_t)t_133;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)t_129->len, 0)) tn_panic(1, 8086618215, t_134, t_129->len);
S_frame_plan_FramePicture t_135 = ((S_frame_plan_FramePicture *)t_129->p)[t_134];
v12 = t_135;
tn_arr * t_136 = v1->f0;
tn_arr * t_137 = v1->f4;
int32_t t_138; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_138), 0)) tn_panic(217, 8086618216, 0, 0);
int64_t t_139 = (int64_t)t_138;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)t_137->len, 0)) tn_panic(1, 8086618216, t_139, t_137->len);
int32_t t_140 = ((int32_t *)t_137->p)[t_139];
int64_t t_141 = (int64_t)t_140;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)t_136->len, 0)) tn_panic(1, 8086618216, t_141, t_136->len);
S_frame_plan_FramePicture t_142 = ((S_frame_plan_FramePicture *)t_136->p)[t_141];
v13 = t_142;
int32_t t_143 = v12.f0;
uint8_t t_144 = (t_143 != 0);
if (!t_144) {
int32_t t_145 = v13.f0;
t_144 = (t_145 != 0);
}
uint8_t t_146 = t_144;
if (!t_146) {
int32_t t_147 = v12.f1;
int32_t t_148 = v13.f1;
t_146 = (t_147 != t_148);
}
uint8_t t_149 = t_146;
if (!t_149) {
int32_t t_150 = v12.f2;
int32_t t_151 = v13.f2;
t_149 = (t_150 != t_151);
}
if (t_149) {
static const struct { int32_t len; char d[54]; } s_152 = { 53, { 80,82,73,83,77,65,32,82,72,73,58,32,99,111,112,121,67,111,108,111,114,32,114,101,113,117,105,114,101,115,32,109,97,116,99,104,105,110,103,32,82,71,66,65,56,32,116,97,114,103,101,116,115,0 } };
return ((tn_str *)&s_152);
}
} else {
tn_arr * t_153 = v1->f3;
int64_t t_154 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_154 >= (uint64_t)t_153->len, 0)) tn_panic(1, 8086618218, t_154, t_153->len);
int32_t t_155 = ((int32_t *)t_153->p)[t_154];
if ((t_155 == 1)) {
uint8_t t_156 = f_can_gpu(v0, 0);
if ((!t_156)) {
static const struct { int32_t len; char d[42]; } s_157 = { 41, { 80,82,73,83,77,65,32,82,72,73,58,32,99,111,109,112,117,116,101,32,117,110,115,117,112,112,111,114,116,101,100,32,111,110,32,100,101,118,105,99,101,0 } };
return ((tn_str *)&s_157);
}
} else {
if ((v11 != 1)) {
static const struct { int32_t len; char d[55]; } s_158 = { 54, { 80,82,73,83,77,65,32,82,72,73,58,32,114,97,115,116,101,114,32,99,117,114,114,101,110,116,108,121,32,114,101,113,117,105,114,101,115,32,111,110,101,32,99,111,108,111,114,32,111,117,116,112,117,116,0 } };
return ((tn_str *)&s_158);
}
tn_arr * t_159 = v1->f0;
tn_arr * t_160 = v1->f4;
int32_t t_161; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_161), 0)) tn_panic(217, 8086618222, 0, 0);
int32_t t_162; if (__builtin_expect(__builtin_add_overflow(t_161, v10, &t_162), 0)) tn_panic(217, 8086618222, 0, 0);
int64_t t_163 = (int64_t)t_162;
if (__builtin_expect((uint64_t)t_163 >= (uint64_t)t_160->len, 0)) tn_panic(1, 8086618222, t_163, t_160->len);
int32_t t_164 = ((int32_t *)t_160->p)[t_163];
int64_t t_165 = (int64_t)t_164;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)t_159->len, 0)) tn_panic(1, 8086618222, t_165, t_159->len);
int32_t t_166 = ((S_frame_plan_FramePicture *)t_159->p)[t_165].f0;
if ((t_166 == 4)) {
static const struct { int32_t len; char d[46]; } s_167 = { 45, { 80,82,73,83,77,65,32,82,72,73,58,32,100,101,112,116,104,45,111,110,108,121,32,114,97,115,116,101,114,32,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,0 } };
return ((tn_str *)&s_167);
}
}
}
}

}

static const struct { int32_t len; char d[1]; } s_168 = { 0, { 0 } };
return ((tn_str *)&s_168);
}
static inline int64_t f_name_number(tn_str * v0) {
uint64_t v1;
int32_t v2;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
v1 = UINT64_C(14695981039346656037);
tn_arr * t_2 = f_bytes_encoding(v0);
tn_arr * t_3 = t_2;
int32_t t_4 = t_3->len;
for (int64_t it_3 = 0; it_3 < t_4; it_3++) { 
v2 = ((tn_u8 *)t_3->p)[it_3];
v1 = ((v1 ^ ((uint64_t)((int64_t)v2))) * UINT64_C(1099511628211));
}


int64_t t_5 = (((int64_t)(v1 >> (1 & 63))) + INT64_C(1));
tn_release(mark); tn_del_out(dr_1); return t_5;
}
static S_frame_graph_Taken * f_take_frame_graph(S_post_store_Store * v0, int64_t v1, S_frame_graph_FrameGraph * v2, S_frame_plan_FramePlan * v3) {
S_frame_graph_Taken * v4;
tn_arr * v5;
int32_t v6;
int32_t v7;
int32_t v8;
tn_arr * v9;
tn_arr * v10;
int32_t v11;
S_frame_plan_FrameSlot v12;
int32_t v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
int32_t v23;
S_frame_plan_FrameSlot v24;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 4623, 8086618246);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 4630, 8086618246);
S_frame_graph_Taken * t_4 = tn_alloc(sizeof(S_frame_graph_Taken));
t_4->f0 = ((tn_str *)&s_1);
t_4->f1 = t_2;
t_4->f2 = t_3;
v4 = t_4;
tn_arr * t_5 = v3->f2;
int32_t t_6 = t_5->len;
tn_arr * t_7 = tn_arr_fill(t_6, &(int64_t){ ((int64_t)INT64_C(0)) }, 8, 8086618247);
v5 = t_7;
tn_arr * t_8 = v2->f0;
int32_t t_9 = t_8->len;
int32_t t_10 = t_9;
int64_t l_11 = v5->len; void *d_11 = (void *)v5->p;
{
for (v6 = 0; v6 < t_10; v6++) { 
tn_arr * t_12 = v3->f1;
int64_t t_13 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 8086618249, t_13, t_12->len);
int32_t t_14 = ((S_frame_plan_FrameUse *)t_12->p)[t_13].f2;
v7 = t_14;
uint8_t t_15 = (v7 < 0);
if (!t_15) {
tn_arr * t_16 = v2->f0;
int64_t t_17 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 8086618250, t_17, t_16->len);
int32_t t_18 = ((S_frame_plan_FramePicture *)t_16->p)[t_17].f3;
t_15 = ((t_18 & 1) != 0);
}
uint8_t t_19 = t_15;
if (!t_19) {
tn_arr * t_20 = v2->f0;
int64_t t_21 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 8086618250, t_21, t_20->len);
int32_t t_22 = ((S_frame_plan_FramePicture *)t_20->p)[t_21].f3;
t_19 = ((t_22 & 2) == 0);
}
if (t_19) {
continue;
}
int32_t t_23 = v5->len;
uint8_t t_24 = (v7 >= t_23);
if (!t_24) {
int64_t t_25 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_11, 0)) tn_panic(1, 8086618251, t_25, l_11);
int64_t t_26 = ((int64_t *)d_11)[t_25];
t_24 = (t_26 != INT64_C(0));
}
if (t_24) {
static const struct { int32_t len; char d[42]; } s_27 = { 41, { 80,82,73,83,77,65,32,112,111,111,108,58,32,105,110,118,97,108,105,100,32,104,105,115,116,111,114,121,32,115,108,111,116,32,109,97,112,112,105,110,103,0 } };
v4->f0 = ((tn_str *)&s_27);
return v4;
}
int64_t t_28 = (int64_t)v7;
tn_arr * t_29 = v2->f1;
int64_t t_30 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 8086618255, t_30, t_29->len);
tn_str * t_31 = ((tn_str * *)t_29->p)[t_30];
int64_t t_32 = f_name_number(t_31);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_11, 0)) tn_panic(1, 8086618255, t_28, l_11);
((int64_t *)d_11)[t_28] = t_32;
}

}

tn_arr * t_33 = v0->f1;
int64_t t_34 = (int64_t)0;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 8086618257, t_34, t_33->len);
int64_t t_35 = ((int64_t *)t_33->p)[t_34];
if (__builtin_expect((int32_t)t_35 != t_35, 0)) tn_panic(17, 8086618257, t_35, 4);
v8 = ((int32_t)t_35);
tn_arr * t_36 = tn_arr_fill(v8, &(uint8_t){ 0 }, 1, 8086618258);
v9 = t_36;
tn_arr * t_37 = tn_del_arr_new(0, 0, 4, 4623, 8086618259);
v10 = t_37;
tn_arr * t_38 = v3->f2;
int32_t t_39 = t_38->len;
int32_t t_40 = t_39;
tn_side sv0; tn_side_enter(&sv0);
char *m_41 = tn_mark();
int64_t dr_42 = tn_del_in();
{
for (v11 = 0; v11 < t_40; v11++) { tn_release(m_41); tn_del_round(dr_42);
tn_arr * t_43 = v3->f2;
int64_t t_44 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 8086618261, t_44, t_43->len);
S_frame_plan_FrameSlot t_45 = ((S_frame_plan_FrameSlot *)t_43->p)[t_44];
v12 = t_45;
int32_t t_46 = v12.f1;
int32_t t_47 = f_device_format(t_46);
v13 = t_47;
v14 = (-1);
int32_t t_48 = v8;
int64_t l_49 = v9->len; void *d_49 = (void *)v9->p;
int64_t l_50 = v5->len; void *d_50 = (void *)v5->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_48, l_49), 1, 1.0)) {
for (v15 = 0; v15 < t_48; v15++) { 
int32_t t_51; if (__builtin_expect(__builtin_mul_overflow(v15, 9, &t_51), 0)) tn_panic(217, 8086618265, 0, 0);
int32_t t_52; if (__builtin_expect(__builtin_add_overflow(4, t_51, &t_52), 0)) tn_panic(217, 8086618265, 0, 0);
v16 = t_52;
tn_arr * t_53 = v0->f1;
int64_t t_54 = ((int64_t)v16 + (int64_t)0);
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)t_53->len, 0)) tn_panic(1, 8086618266, t_54, t_53->len);
int64_t t_55 = ((int64_t *)t_53->p)[t_54];
uint8_t t_56 = (t_55 != v1);
if (!t_56) {
tn_arr * t_57 = v0->f1;
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v16, 1, &t_58), 0)) tn_panic(217, 8086618266, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_57->len, 0)) tn_panic(1, 8086618266, t_59, t_57->len);
int64_t t_60 = ((int64_t *)t_57->p)[t_59];
t_56 = (t_60 != INT64_C(-3));
}
uint8_t t_61 = t_56;
if (!t_61) {
uint8_t t_62 = ((tn_u8 *)d_49)[(int64_t)v15];
t_61 = t_62;
}
if (t_61) {
continue;
}
tn_arr * t_63 = v0->f1;
int32_t t_64; if (__builtin_expect(__builtin_add_overflow(v16, 5, &t_64), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_65 = (int64_t)t_64;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)t_63->len, 0)) tn_panic(1, 8086618267, t_65, t_63->len);
int64_t t_66 = ((int64_t *)t_63->p)[t_65];
uint8_t t_67 = (t_66 == ((int64_t)v13));
if (t_67) {
tn_arr * t_68 = v0->f1;
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(v16, 3, &t_69), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_70 = (int64_t)t_69;
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_68->len, 0)) tn_panic(1, 8086618267, t_70, t_68->len);
int64_t t_71 = ((int64_t *)t_68->p)[t_70];
int32_t t_72 = v12.f2;
t_67 = (t_71 == ((int64_t)t_72));
}
uint8_t t_73 = t_67;
if (t_73) {
tn_arr * t_74 = v0->f1;
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v16, 4, &t_75), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_76 = (int64_t)t_75;
if (__builtin_expect((uint64_t)t_76 >= (uint64_t)t_74->len, 0)) tn_panic(1, 8086618267, t_76, t_74->len);
int64_t t_77 = ((int64_t *)t_74->p)[t_76];
int32_t t_78 = v12.f3;
t_73 = (t_77 == ((int64_t)t_78));
}
uint8_t t_79 = t_73;
if (t_79) {
tn_arr * t_80 = v0->f1;
int32_t t_81; if (__builtin_expect(__builtin_add_overflow(v16, 8, &t_81), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_82 = (int64_t)t_81;
if (__builtin_expect((uint64_t)t_82 >= (uint64_t)t_80->len, 0)) tn_panic(1, 8086618267, t_82, t_80->len);
int64_t t_83 = ((int64_t *)t_80->p)[t_82];
int64_t t_84 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_84 >= (uint64_t)l_50, 0)) tn_panic(1, 8086618267, t_84, l_50);
int64_t t_85 = ((int64_t *)d_50)[t_84];
t_79 = (t_83 == t_85);
}
if (t_79) {
v14 = v15;
break;
}
}
} else {
for (v15 = 0; v15 < t_48; v15++) { 
int32_t t_86; if (__builtin_expect(__builtin_mul_overflow(v15, 9, &t_86), 0)) tn_panic(217, 8086618265, 0, 0);
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(4, t_86, &t_87), 0)) tn_panic(217, 8086618265, 0, 0);
v16 = t_87;
tn_arr * t_88 = v0->f1;
int64_t t_89 = ((int64_t)v16 + (int64_t)0);
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)t_88->len, 0)) tn_panic(1, 8086618266, t_89, t_88->len);
int64_t t_90 = ((int64_t *)t_88->p)[t_89];
uint8_t t_91 = (t_90 != v1);
if (!t_91) {
tn_arr * t_92 = v0->f1;
int32_t t_93; if (__builtin_expect(__builtin_add_overflow(v16, 1, &t_93), 0)) tn_panic(217, 8086618266, 0, 0);
int64_t t_94 = (int64_t)t_93;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_92->len, 0)) tn_panic(1, 8086618266, t_94, t_92->len);
int64_t t_95 = ((int64_t *)t_92->p)[t_94];
t_91 = (t_95 != INT64_C(-3));
}
uint8_t t_96 = t_91;
if (!t_96) {
int64_t t_97 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_97 >= (uint64_t)l_49, 0)) tn_panic(1, 8086618266, t_97, l_49);
uint8_t t_98 = ((tn_u8 *)d_49)[t_97];
t_96 = t_98;
}
if (t_96) {
continue;
}
tn_arr * t_99 = v0->f1;
int32_t t_100; if (__builtin_expect(__builtin_add_overflow(v16, 5, &t_100), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_101 = (int64_t)t_100;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)t_99->len, 0)) tn_panic(1, 8086618267, t_101, t_99->len);
int64_t t_102 = ((int64_t *)t_99->p)[t_101];
uint8_t t_103 = (t_102 == ((int64_t)v13));
if (t_103) {
tn_arr * t_104 = v0->f1;
int32_t t_105; if (__builtin_expect(__builtin_add_overflow(v16, 3, &t_105), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_106 = (int64_t)t_105;
if (__builtin_expect((uint64_t)t_106 >= (uint64_t)t_104->len, 0)) tn_panic(1, 8086618267, t_106, t_104->len);
int64_t t_107 = ((int64_t *)t_104->p)[t_106];
int32_t t_108 = v12.f2;
t_103 = (t_107 == ((int64_t)t_108));
}
uint8_t t_109 = t_103;
if (t_109) {
tn_arr * t_110 = v0->f1;
int32_t t_111; if (__builtin_expect(__builtin_add_overflow(v16, 4, &t_111), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_112 = (int64_t)t_111;
if (__builtin_expect((uint64_t)t_112 >= (uint64_t)t_110->len, 0)) tn_panic(1, 8086618267, t_112, t_110->len);
int64_t t_113 = ((int64_t *)t_110->p)[t_112];
int32_t t_114 = v12.f3;
t_109 = (t_113 == ((int64_t)t_114));
}
uint8_t t_115 = t_109;
if (t_115) {
tn_arr * t_116 = v0->f1;
int32_t t_117; if (__builtin_expect(__builtin_add_overflow(v16, 8, &t_117), 0)) tn_panic(217, 8086618267, 0, 0);
int64_t t_118 = (int64_t)t_117;
if (__builtin_expect((uint64_t)t_118 >= (uint64_t)t_116->len, 0)) tn_panic(1, 8086618267, t_118, t_116->len);
int64_t t_119 = ((int64_t *)t_116->p)[t_118];
int64_t t_120 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)l_50, 0)) tn_panic(1, 8086618267, t_120, l_50);
int64_t t_121 = ((int64_t *)d_50)[t_120];
t_115 = (t_119 == t_121);
}
if (t_115) {
v14 = v15;
break;
}
}

}

if ((v14 >= 0)) {
int64_t t_122 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_122 >= (uint64_t)v9->len, 0)) tn_panic(1, 8086618273, t_122, v9->len);
((tn_u8 *)v9->p)[t_122] = 1;
int32_t t_123; if (__builtin_expect(__builtin_mul_overflow(v14, 9, &t_123), 0)) tn_panic(217, 8086618274, 0, 0);
int32_t t_124; if (__builtin_expect(__builtin_add_overflow(4, t_123, &t_124), 0)) tn_panic(217, 8086618274, 0, 0);
v17 = t_124;
tn_arr * t_125 = v4->f1;
tn_arr * t_126 = v0->f1;
int32_t t_127; if (__builtin_expect(__builtin_add_overflow(v17, 2, &t_127), 0)) tn_panic(217, 8086618275, 0, 0);
int64_t t_128 = (int64_t)t_127;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)t_126->len, 0)) tn_panic(1, 8086618275, t_128, t_126->len);
int64_t t_129 = ((int64_t *)t_126->p)[t_128];
if (__builtin_expect((int32_t)t_129 != t_129, 0)) tn_panic(17, 8086618275, t_129, 4);
tn_del_alive(t_125, 0, 8086618275);
if (__builtin_expect(t_125->len == t_125->cap, 0)) tn_grow_in(t_125, 4, &sv0);
((int32_t *)t_125->p)[t_125->len++] = ((int32_t)t_129);
tn_arr * t_130 = v4->f2;
int64_t t_131 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)v5->len, 0)) tn_panic(1, 8086618276, t_131, v5->len);
int64_t t_132 = ((int64_t *)v5->p)[t_131];
uint8_t t_133 = (t_132 != INT64_C(0));
if (t_133) {
tn_arr * t_134 = v0->f1;
int32_t t_135; if (__builtin_expect(__builtin_add_overflow(v17, 7, &t_135), 0)) tn_panic(217, 8086618276, 0, 0);
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)t_134->len, 0)) tn_panic(1, 8086618276, t_136, t_134->len);
int64_t t_137 = ((int64_t *)t_134->p)[t_136];
t_133 = ((t_137 & INT64_C(2)) != INT64_C(0));
}
tn_del_alive(t_130, 0, 8086618276);
if (__builtin_expect(t_130->len == t_130->cap, 0)) tn_grow_in(t_130, 1, &sv0);
((tn_u8 *)t_130->p)[t_130->len++] = t_133;
continue;
}
int32_t t_138;
uint8_t t_139 = (v13 == 2);
switch (t_139) {
case INT64_C(1):
{
t_138 = 0;
break;
}
default: {
t_138 = 1;
break;
}
}
v18 = t_138;
S_gpu_Gpu * t_140 = v0->f0;
int32_t t_141 = v12.f2;
int32_t t_142 = v12.f3;
static const struct { int32_t len; char d[23]; } s_143 = { 22, { 80,82,73,83,77,65,32,103,114,97,112,104,32,116,114,97,110,115,105,101,110,116,0 } };
S_gpu_draw_TextureDesc * t_144 = f_texture_desc(t_141, t_142, v13, (4 | v18), ((tn_str *)&s_143));
tn_arr * t_145 = tn_del_arr_new(0, 0, 1, 4618, 8086618280);
int32_t t_146 = f_create_texture(t_140, t_144, t_145);
v19 = t_146;
if ((v19 == 0)) {
tn_arr * t_147 = v10;
int32_t t_148 = t_147->len;
for (int64_t it_147 = 0; it_147 < t_148; it_147++) { 
v20 = ((int32_t *)t_147->p)[it_147];
S_gpu_Gpu * t_149 = v0->f0;
f_destroy_texture(t_149, v20);
}


static const struct { int32_t len; char d[47]; } s_150 = { 46, { 80,82,73,83,77,65,32,112,111,111,108,58,32,116,97,114,103,101,116,32,97,108,108,111,99,97,116,105,111,110,32,102,97,105,108,101,100,32,97,116,32,115,108,111,116,32,0 } };
_Alignas(8) char b_151[72];
tn_str * t_152 = tn_str_int_at(b_151, v11);
tn_str * t_153 = tn_concat(((tn_str *)&s_150), t_152);
tn_str * t_154 = tn_keep_str(t_153, &sv0);
v4->f0 = t_154;
S_frame_graph_Taken * t_155 = v4;
tn_side_exit(&sv0);
S_frame_graph_Taken * t_156 = t_155;
tn_del_out(dr_42);
return t_156;
}
tn_del_alive(v10, 0, 8086618286);
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow_in(v10, 4, &sv0);
((int32_t *)v10->p)[v10->len++] = v11;
tn_del_alive(v10, 0, 8086618287);
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow_in(v10, 4, &sv0);
((int32_t *)v10->p)[v10->len++] = v19;
tn_arr * t_157 = v4->f1;
tn_del_alive(t_157, 0, 8086618288);
if (__builtin_expect(t_157->len == t_157->cap, 0)) tn_grow_in(t_157, 4, &sv0);
((int32_t *)t_157->p)[t_157->len++] = v19;
tn_arr * t_158 = v4->f2;
tn_del_alive(t_158, 0, 8086618289);
if (__builtin_expect(t_158->len == t_158->cap, 0)) tn_grow_in(t_158, 1, &sv0);
((tn_u8 *)t_158->p)[t_158->len++] = 0;
}
tn_release(m_41); tn_del_round(dr_42);
}
tn_side_exit(&sv0); tn_del_out(dr_42);
int32_t t_159 = v8;
int64_t l_160 = v9->len; void *d_160 = (void *)v9->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_159, l_160), 1, 1.0)) {
for (v21 = 0; v21 < t_159; v21++) { 
int32_t t_161; if (__builtin_expect(__builtin_mul_overflow(v21, 9, &t_161), 0)) tn_panic(217, 8086618292, 0, 0);
int32_t t_162; if (__builtin_expect(__builtin_add_overflow(4, t_161, &t_162), 0)) tn_panic(217, 8086618292, 0, 0);
v22 = t_162;
tn_arr * t_163 = v0->f1;
int64_t t_164 = ((int64_t)v22 + (int64_t)0);
if (__builtin_expect((uint64_t)t_164 >= (uint64_t)t_163->len, 0)) tn_panic(1, 8086618293, t_164, t_163->len);
int64_t t_165 = ((int64_t *)t_163->p)[t_164];
uint8_t t_166 = (t_165 != v1);
if (!t_166) {
tn_arr * t_167 = v0->f1;
int32_t t_168; if (__builtin_expect(__builtin_add_overflow(v22, 1, &t_168), 0)) tn_panic(217, 8086618293, 0, 0);
int64_t t_169 = (int64_t)t_168;
if (__builtin_expect((uint64_t)t_169 >= (uint64_t)t_167->len, 0)) tn_panic(1, 8086618293, t_169, t_167->len);
int64_t t_170 = ((int64_t *)t_167->p)[t_169];
t_166 = (t_170 != INT64_C(-3));
}
if (t_166) {
continue;
}
tn_arr * t_171 = v0->f1;
int32_t t_172; if (__builtin_expect(__builtin_add_overflow(v22, 7, &t_172), 0)) tn_panic(217, 8086618294, 0, 0);
int64_t t_173 = (int64_t)t_172;
tn_arr * t_174 = v0->f1;
int32_t t_175; if (__builtin_expect(__builtin_add_overflow(v22, 7, &t_175), 0)) tn_panic(217, 8086618294, 0, 0);
int64_t t_176 = (int64_t)t_175;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)t_174->len, 0)) tn_panic(1, 8086618294, t_176, t_174->len);
int64_t t_177 = ((int64_t *)t_174->p)[t_176];
int64_t t_178;
uint8_t t_179 = ((tn_u8 *)d_160)[(int64_t)v21];
uint8_t t_180 = t_179;
switch (t_180) {
case INT64_C(1):
{
t_178 = INT64_C(1);
break;
}
default: {
t_178 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)t_171->len, 0)) tn_panic(1, 8086618294, t_173, t_171->len);
((int64_t *)t_171->p)[t_173] = ((t_177 & INT64_C(2)) | t_178);
}
} else {
for (v21 = 0; v21 < t_159; v21++) { 
int32_t t_181; if (__builtin_expect(__builtin_mul_overflow(v21, 9, &t_181), 0)) tn_panic(217, 8086618292, 0, 0);
int32_t t_182; if (__builtin_expect(__builtin_add_overflow(4, t_181, &t_182), 0)) tn_panic(217, 8086618292, 0, 0);
v22 = t_182;
tn_arr * t_183 = v0->f1;
int64_t t_184 = ((int64_t)v22 + (int64_t)0);
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)t_183->len, 0)) tn_panic(1, 8086618293, t_184, t_183->len);
int64_t t_185 = ((int64_t *)t_183->p)[t_184];
uint8_t t_186 = (t_185 != v1);
if (!t_186) {
tn_arr * t_187 = v0->f1;
int32_t t_188; if (__builtin_expect(__builtin_add_overflow(v22, 1, &t_188), 0)) tn_panic(217, 8086618293, 0, 0);
int64_t t_189 = (int64_t)t_188;
if (__builtin_expect((uint64_t)t_189 >= (uint64_t)t_187->len, 0)) tn_panic(1, 8086618293, t_189, t_187->len);
int64_t t_190 = ((int64_t *)t_187->p)[t_189];
t_186 = (t_190 != INT64_C(-3));
}
if (t_186) {
continue;
}
tn_arr * t_191 = v0->f1;
int32_t t_192; if (__builtin_expect(__builtin_add_overflow(v22, 7, &t_192), 0)) tn_panic(217, 8086618294, 0, 0);
int64_t t_193 = (int64_t)t_192;
tn_arr * t_194 = v0->f1;
int32_t t_195; if (__builtin_expect(__builtin_add_overflow(v22, 7, &t_195), 0)) tn_panic(217, 8086618294, 0, 0);
int64_t t_196 = (int64_t)t_195;
if (__builtin_expect((uint64_t)t_196 >= (uint64_t)t_194->len, 0)) tn_panic(1, 8086618294, t_196, t_194->len);
int64_t t_197 = ((int64_t *)t_194->p)[t_196];
int64_t t_198;
int64_t t_199 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_199 >= (uint64_t)l_160, 0)) tn_panic(1, 8086618294, t_199, l_160);
uint8_t t_200 = ((tn_u8 *)d_160)[t_199];
uint8_t t_201 = t_200;
switch (t_201) {
case INT64_C(1):
{
t_198 = INT64_C(1);
break;
}
default: {
t_198 = INT64_C(0);
break;
}
}
if (__builtin_expect((uint64_t)t_193 >= (uint64_t)t_191->len, 0)) tn_panic(1, 8086618294, t_193, t_191->len);
((int64_t *)t_191->p)[t_193] = ((t_197 & INT64_C(2)) | t_198);
}

}

int32_t t_202 = v10->len;
int32_t t_203 = (t_202 / 2);
int64_t l_204 = v10->len; void *d_204 = (void *)v10->p;
int64_t l_205 = v5->len; void *d_205 = (void *)v5->p;
int64_t t_206 = INT64_C(0) * 2;
int64_t t_207 = INT64_C(0) * 2;
int64_t t_208 = 1;
int64_t t_209 = t_207 + t_208;
int64_t t_210 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(tn_fits(t_206, (int64_t)(0) * 2, ((int64_t)(t_203) - 1) * 2 + 1, l_204) && tn_fits(t_209, (int64_t)(0) * 2, ((int64_t)(t_203) - 1) * 2 + 1, l_204) && tn_fits(t_210, (int64_t)(0) * 2, ((int64_t)(t_203) - 1) * 2 + 1, l_204), 1, 1.0)) {
for (v23 = 0; v23 < t_203; v23++) { 
tn_arr * t_211 = v3->f2;
int32_t t_212 = ((int32_t *)d_204)[((int64_t)2 * (int64_t)v23)];
int64_t t_213 = (int64_t)t_212;
if (__builtin_expect((uint64_t)t_213 >= (uint64_t)t_211->len, 0)) tn_panic(1, 8086618297, t_213, t_211->len);
S_frame_plan_FrameSlot t_214 = ((S_frame_plan_FrameSlot *)t_211->p)[t_213];
v24 = t_214;
int32_t t_215 = ((int32_t *)d_204)[(((int64_t)2 * (int64_t)v23) + (int64_t)1)];
int32_t t_216 = v24.f2;
int32_t t_217 = v24.f3;
int32_t t_218 = v24.f1;
int32_t t_219 = f_device_format(t_218);
int32_t t_220 = ((int32_t *)d_204)[((int64_t)2 * (int64_t)v23)];
int64_t t_221 = (int64_t)t_220;
if (__builtin_expect((uint64_t)t_221 >= (uint64_t)l_205, 0)) tn_panic(1, 8086618298, t_221, l_205);
int64_t t_222 = ((int64_t *)d_205)[t_221];
int32_t t_223 = f_add_post_store(v0, v1, INT64_C(-3), t_215, t_216, t_217, t_219, INT64_C(0), INT64_C(1), t_222);
}
} else {
for (v23 = 0; v23 < t_203; v23++) { 
tn_arr * t_224 = v3->f2;
int64_t t_225 = ((int64_t)2 * (int64_t)v23);
if (__builtin_expect((uint64_t)t_225 >= (uint64_t)l_204, 0)) tn_panic(1, 8086618297, t_225, l_204);
int32_t t_226 = ((int32_t *)d_204)[t_225];
int64_t t_227 = (int64_t)t_226;
if (__builtin_expect((uint64_t)t_227 >= (uint64_t)t_224->len, 0)) tn_panic(1, 8086618297, t_227, t_224->len);
S_frame_plan_FrameSlot t_228 = ((S_frame_plan_FrameSlot *)t_224->p)[t_227];
v24 = t_228;
int64_t t_229 = (((int64_t)2 * (int64_t)v23) + (int64_t)1);
if (__builtin_expect((uint64_t)t_229 >= (uint64_t)l_204, 0)) tn_panic(1, 8086618298, t_229, l_204);
int32_t t_230 = ((int32_t *)d_204)[t_229];
int32_t t_231 = v24.f2;
int32_t t_232 = v24.f3;
int32_t t_233 = v24.f1;
int32_t t_234 = f_device_format(t_233);
int64_t t_235 = ((int64_t)2 * (int64_t)v23);
if (__builtin_expect((uint64_t)t_235 >= (uint64_t)l_204, 0)) tn_panic(1, 8086618298, t_235, l_204);
int32_t t_236 = ((int32_t *)d_204)[t_235];
int64_t t_237 = (int64_t)t_236;
if (__builtin_expect((uint64_t)t_237 >= (uint64_t)l_205, 0)) tn_panic(1, 8086618298, t_237, l_205);
int64_t t_238 = ((int64_t *)d_205)[t_237];
int32_t t_239 = f_add_post_store(v0, v1, INT64_C(-3), t_230, t_231, t_232, t_234, INT64_C(0), INT64_C(1), t_238);
}

}

return v4;
}
static S_frame_graph_Ran * f_run_plan(S_post_store_Store * v0, int64_t v1, S_frame_graph_FrameGraph * v2, S_frame_plan_FramePlan * v3, tn_arr * v4, uint8_t v5, void * v6, void * v7) {
S_frame_graph_Ran * v8;
S_frame_graph_Taken * v9;
int32_t v10;
int32_t v11;
uint8_t v12;
tn_arr * v13;
int32_t v14;
int32_t v15;
int32_t v16;
uint8_t v17;
S_gpu_draw_PassDesc * v18;
int32_t v19;
int32_t v20;
tn_str * t_1 = f_mismatch(v2, v3);
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 4623, 8086618342);
tn_arr * t_3 = tn_del_arr_new(0, 0, 1, 4630, 8086618342);
S_frame_graph_Ran * t_4 = tn_alloc(sizeof(S_frame_graph_Ran));
t_4->f0 = t_1;
t_4->f1 = 0;
t_4->f2 = t_2;
t_4->f3 = t_3;
v8 = t_4;
tn_str * t_5 = v8->f0;
static const struct { int32_t len; char d[1]; } s_6 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_5, ((tn_str *)&s_6)))) {
S_gpu_Gpu * t_7 = v0->f0;
tn_str * t_8 = f_refusal_frame_graph(t_7, v2, v4);
v8->f0 = t_8;
}
tn_str * t_9 = v8->f0;
static const struct { int32_t len; char d[1]; } s_10 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_9, ((tn_str *)&s_10)))) {
return v8;
}
S_frame_graph_Taken * t_11 = f_take_frame_graph(v0, v1, v2, v3);
v9 = t_11;
tn_str * t_12 = v9->f0;
v8->f0 = t_12;
tn_str * t_13 = v8->f0;
static const struct { int32_t len; char d[1]; } s_14 = { 0, { 0 } };
if (((uint8_t)!tn_streq(t_13, ((tn_str *)&s_14)))) {
return v8;
}
tn_arr * t_15 = v2->f0;
int32_t t_16 = t_15->len;
int32_t t_17 = t_16;
{
for (v10 = 0; v10 < t_17; v10++) { 
tn_arr * t_18 = v3->f1;
int64_t t_19 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 8086618349, t_19, t_18->len);
int32_t t_20 = ((S_frame_plan_FrameUse *)t_18->p)[t_19].f2;
v11 = t_20;
tn_arr * t_21 = v2->f0;
int64_t t_22 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)t_21->len, 0)) tn_panic(1, 8086618350, t_22, t_21->len);
int32_t t_23 = ((S_frame_plan_FramePicture *)t_21->p)[t_22].f3;
v12 = ((t_23 & 1) != 0);
tn_arr * t_24 = v8->f2;
int32_t t_25;
uint8_t t_26 = v12;
switch (t_26) {
case INT64_C(1):
{
int64_t t_27 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v4->len, 0)) tn_panic(1, 8086618351, t_27, v4->len);
int32_t t_28 = ((int32_t *)v4->p)[t_27];
t_25 = t_28;
break;
}
default: {
tn_arr * t_29 = v9->f1;
int64_t t_30 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_29->len, 0)) tn_panic(1, 8086618351, t_30, t_29->len);
int32_t t_31 = ((int32_t *)t_29->p)[t_30];
t_25 = t_31;
break;
}
}
tn_del_alive(t_24, 0, 8086618351);
if (__builtin_expect(t_24->len == t_24->cap, 0)) tn_grow(t_24, 4);
((int32_t *)t_24->p)[t_24->len++] = t_25;
tn_arr * t_32 = v8->f3;
uint8_t t_33 = (!v12);
if (t_33) {
tn_arr * t_34 = v9->f2;
int64_t t_35 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_34->len, 0)) tn_panic(1, 8086618352, t_35, t_34->len);
uint8_t t_36 = ((tn_u8 *)t_34->p)[t_35];
t_33 = t_36;
}
tn_del_alive(t_32, 0, 8086618352);
if (__builtin_expect(t_32->len == t_32->cap, 0)) tn_grow(t_32, 1);
((tn_u8 *)t_32->p)[t_32->len++] = t_33;
}

}

tn_arr * t_37 = f__starts_frame_graph(v2);
v13 = t_37;
tn_arr * t_38 = v3->f0;
tn_arr * t_39 = t_38;
for (int64_t it_39 = 0; it_39 < t_39->len; it_39++) { 
v14 = ((int32_t *)t_39->p)[it_39];
int64_t t_40 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v13->len, 0)) tn_panic(1, 8086618356, t_40, v13->len);
int32_t t_41 = ((int32_t *)v13->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(t_41, 3, &t_42), 0)) tn_panic(217, 8086618356, 0, 0);
v15 = t_42;
int32_t t_43;
tn_arr * t_44 = v2->f4;
int64_t t_45 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_45 >= (uint64_t)v13->len, 0)) tn_panic(1, 8086618357, t_45, v13->len);
int32_t t_46 = ((int32_t *)v13->p)[t_45];
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(t_46, 1, &t_47), 0)) tn_panic(217, 8086618357, 0, 0);
int64_t t_48 = (int64_t)t_47;
if (__builtin_expect((uint64_t)t_48 >= (uint64_t)t_44->len, 0)) tn_panic(1, 8086618357, t_48, t_44->len);
int32_t t_49 = ((int32_t *)t_44->p)[t_48];
uint8_t t_50 = (t_49 > 0);
switch (t_50) {
case INT64_C(1):
{
tn_arr * t_51 = v8->f2;
tn_arr * t_52 = v2->f4;
tn_arr * t_53 = v2->f4;
int64_t t_54 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v13->len, 0)) tn_panic(1, 8086618357, t_54, v13->len);
int32_t t_55 = ((int32_t *)v13->p)[t_54];
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_53->len, 0)) tn_panic(1, 8086618357, t_56, t_53->len);
int32_t t_57 = ((int32_t *)t_53->p)[t_56];
int32_t t_58; if (__builtin_expect(__builtin_add_overflow(v15, t_57, &t_58), 0)) tn_panic(217, 8086618357, 0, 0);
int64_t t_59 = (int64_t)t_58;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)t_52->len, 0)) tn_panic(1, 8086618357, t_59, t_52->len);
int32_t t_60 = ((int32_t *)t_52->p)[t_59];
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_51->len, 0)) tn_panic(1, 8086618357, t_61, t_51->len);
int32_t t_62 = ((int32_t *)t_51->p)[t_61];
t_43 = t_62;
break;
}
default: {
t_43 = 0;
break;
}
}
v16 = t_43;
v17 = 0;
tn_arr * t_63 = v2->f3;
int64_t t_64 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 8086618359, t_64, t_63->len);
int32_t t_65 = ((int32_t *)t_63->p)[t_64];
if ((t_65 == 2)) {
S_gpu_Gpu * t_66 = v0->f0;
tn_arr * t_67 = v8->f2;
tn_arr * t_68 = v2->f4;
int64_t t_69 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 8086618359, t_69, t_68->len);
int32_t t_70 = ((int32_t *)t_68->p)[t_69];
int64_t t_71 = (int64_t)t_70;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)t_67->len, 0)) tn_panic(1, 8086618359, t_71, t_67->len);
int32_t t_72 = ((int32_t *)t_67->p)[t_71];
uint8_t t_73 = f_copy_color(t_66, t_72, v16);
v17 = t_73;
} else {
tn_arr * t_74 = v2->f3;
int64_t t_75 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 8086618359, t_75, t_74->len);
int32_t t_76 = ((int32_t *)t_74->p)[t_75];
if ((t_76 == 1)) {
{
for (v19 = 0; v19 < 1; v19++) { 
tn_arr * t_77 = v8->f2;
uint8_t t_78 = ((uint8_t (*)(void *, int32_t, tn_arr *))*(void **)v7)(v7, v14, t_77);
v17 = t_78;
}

}

} else {
int32_t t_79 = ((int32_t (*)(void *, int32_t))*(void **)v6)(v6, v14);
S_gpu_draw_PassDesc * t_80 = f_pass_desc(v16, t_79);
v18 = t_80;
v18->f2 = v5;
v18->f3 = v5;
v18->f4 = (0.0f);
v18->f5 = (0.0f);
v18->f6 = (0.0f);
S_gpu_Gpu * t_81 = v0->f0;
f_begin_pass(t_81, v18);
{
for (v20 = 0; v20 < 1; v20++) { 
tn_arr * t_82 = v8->f2;
uint8_t t_83 = ((uint8_t (*)(void *, int32_t, tn_arr *))*(void **)v7)(v7, v14, t_82);
v17 = t_83;
}

}

S_gpu_Gpu * t_84 = v0->f0;
f_end_pass(t_84);
}
}
if ((!v17)) {
static const struct { int32_t len; char d[38]; } s_85 = { 37, { 80,82,73,83,77,65,32,100,105,115,112,97,116,99,104,58,32,99,97,108,108,98,97,99,107,32,102,97,105,108,101,100,32,102,111,114,32,0 } };
tn_arr * t_86 = v2->f2;
int64_t t_87 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_87 >= (uint64_t)t_86->len, 0)) tn_panic(1, 8086618371, t_87, t_86->len);
tn_str * t_88 = ((tn_str * *)t_86->p)[t_87];
tn_str * t_89 = tn_concat(((tn_str *)&s_85), t_88);
v8->f0 = t_89;
return v8;
}
int32_t t_90 = v8->f1;
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(t_90, 1, &t_91), 0)) tn_panic(217, 8086618374, 0, 0);
v8->f1 = t_91;
}


return v8;
}
static inline int32_t f_pixel_bytes_frame_plan(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 1);
switch (t_2) {
case INT64_C(1):
{
t_1 = 8;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 >= 0);
if (t_4) {
t_4 = (v0 <= 4);
}
uint8_t t_5 = t_4;
switch (t_5) {
case INT64_C(1):
{
t_3 = 4;
break;
}
default: {
t_3 = 0;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline int32_t f__same_names(tn_arr * v0) {
int32_t v1;
int32_t v2;
tn_map * v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v0->len;
if ((t_2 <= 24)) {
int32_t t_3 = v0->len;
int32_t t_4 = t_3;
int64_t l_5 = v0->len; void *d_5 = (void *)v0->p;
{
for (v1 = 0; v1 < t_4; v1++) { 
int64_t t_6 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_5, 0)) tn_panic(1, 73349988393, t_6, l_5);
tn_str * t_7 = ((tn_str * *)d_5)[t_6];
static const struct { int32_t len; char d[1]; } s_8 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_7, ((tn_str *)&s_8)))) {
int32_t t_9 = v1;
tn_release(mark); tn_del_out(dr_1); return t_9;
}
int32_t t_10 = v1;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_10, l_5), 1, 1.0)) {
for (v2 = 0; v2 < t_10; v2++) { 
tn_str * t_11 = ((tn_str * *)d_5)[(int64_t)v2];
int64_t t_12 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_5, 0)) tn_panic(1, 73349988394, t_12, l_5);
tn_str * t_13 = ((tn_str * *)d_5)[t_12];
if (((uint8_t)tn_streq(t_11, t_13))) {
int32_t t_14 = v1;
tn_release(mark); tn_del_out(dr_1); return t_14;
}
}
} else {
for (v2 = 0; v2 < t_10; v2++) { 
int64_t t_15 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)l_5, 0)) tn_panic(1, 73349988394, t_15, l_5);
tn_str * t_16 = ((tn_str * *)d_5)[t_15];
int64_t t_17 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)l_5, 0)) tn_panic(1, 73349988394, t_17, l_5);
tn_str * t_18 = ((tn_str * *)d_5)[t_17];
if (((uint8_t)tn_streq(t_16, t_18))) {
int32_t t_19 = v1;
tn_release(mark); tn_del_out(dr_1); return t_19;
}
}

}

}

}

int32_t t_20 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_20;
}
tn_map * t_21 = tn_map_new(0);
v3 = t_21;
int32_t t_22 = v0->len;
int32_t t_23 = t_22;
int64_t l_24 = v0->len; void *d_24 = (void *)v0->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_23, l_24), 1, 1.0)) {
for (v4 = 0; v4 < t_23; v4++) { 
tn_str * t_25 = ((tn_str * *)d_24)[(int64_t)v4];
static const struct { int32_t len; char d[1]; } s_26 = { 0, { 0 } };
uint8_t t_27 = ((uint8_t)tn_streq(t_25, ((tn_str *)&s_26)));
if (!t_27) {
tn_str * t_28 = ((tn_str * *)d_24)[(int64_t)v4];
uint8_t t_29 = tn_map_find(v3, (int64_t)t_28, 1) != 0;
t_27 = t_29;
}
if (t_27) {
int32_t t_30 = v4;
tn_release(mark); tn_del_out(dr_1); return t_30;
}
tn_str * t_31 = ((tn_str * *)d_24)[(int64_t)v4];
*(uint8_t *)tn_map_put(v3, (int64_t)t_31, 1) = 1;
}
} else {
for (v4 = 0; v4 < t_23; v4++) { 
int64_t t_32 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)l_24, 0)) tn_panic(1, 73349988400, t_32, l_24);
tn_str * t_33 = ((tn_str * *)d_24)[t_32];
static const struct { int32_t len; char d[1]; } s_34 = { 0, { 0 } };
uint8_t t_35 = ((uint8_t)tn_streq(t_33, ((tn_str *)&s_34)));
if (!t_35) {
int64_t t_36 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_24, 0)) tn_panic(1, 73349988400, t_36, l_24);
tn_str * t_37 = ((tn_str * *)d_24)[t_36];
uint8_t t_38 = tn_map_find(v3, (int64_t)t_37, 1) != 0;
t_35 = t_38;
}
if (t_35) {
int32_t t_39 = v4;
tn_release(mark); tn_del_out(dr_1); return t_39;
}
int64_t t_40 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)l_24, 0)) tn_panic(1, 73349988401, t_40, l_24);
tn_str * t_41 = ((tn_str * *)d_24)[t_40];
*(uint8_t *)tn_map_put(v3, (int64_t)t_41, 1) = 1;
}

}

int32_t t_42 = (-1);
tn_release(mark); tn_del_out(dr_1); return t_42;
}
static tn_enum * f_plan_frame_plan(tn_arr * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3) {
int32_t v4;
int32_t v5;
int32_t v6;
int32_t v7;
S_frame_plan_FramePicture v8;
int32_t v9;
tn_arr * v10;
int32_t v11;
int32_t v12;
tn_arr * v13;
int32_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int32_t v20;
int32_t v21;
int32_t v22;
tn_arr * v23;
uint8_t v24;
int32_t v25;
int32_t v26;
int32_t v27;
int32_t v28;
int32_t v29;
int32_t v30;
int32_t v31;
int32_t v32;
int32_t v33;
int32_t v34;
int32_t v35;
int32_t v36;
int32_t v37;
S_frame_plan_FramePlan * v38;
int32_t v39;
tn_arr * v40;
int32_t v41;
int32_t v42;
int32_t v43;
int32_t v44;
int32_t t_1 = v0->len;
v4 = t_1;
int32_t t_2 = v2->len;
v5 = t_2;
uint8_t t_3 = (v4 > 65535);
if (!t_3) {
t_3 = (v5 > 65535);
}
if (t_3) {
static const struct { int32_t len; char d[39]; } s_4 = { 38, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,110,111,100,101,32,99,111,117,110,116,32,101,120,99,101,101,100,115,32,54,53,53,51,53,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_5 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_5 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_5->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_5)->f0 = ((tn_str *)&s_4);
#else
((V_ea9277c9_131 *)t_5)->f0 = ((tn_str *)&s_4);
#endif
return t_5;
}
int32_t t_6 = f__same_names(v1);
v6 = t_6;
int32_t t_7 = v4;
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
int64_t l_9 = v0->len; void *d_9 = (void *)v0->p;
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_7, l_8) && tn_fits(INT64_C(0), 0, t_7, l_9), 1, 1.0)) {
for (v7 = 0; v7 < t_7; v7++) { tn_release(m_10); tn_del_round(dr_11);
if ((v7 == v6)) {
static const struct { int32_t len; char d[46]; } s_12 = { 45, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,100,117,112,108,105,99,97,116,101,47,101,109,112,116,121,32,114,101,115,111,117,114,99,101,32,110,97,109,101,32,39,0 } };
tn_str * t_13 = ((tn_str * *)d_8)[(int64_t)v7];
static const struct { int32_t len; char d[2]; } s_14 = { 1, { 39,0 } };
tn_str * t_15 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_12), t_13, ((tn_str *)&s_14) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_16 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_16 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_16->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_16)->f0 = t_15;
#else
((V_ea9277c9_131 *)t_16)->f0 = t_15;
#endif
tn_enum * t_17 = t_16;
tn_del_out(dr_11);
return t_17;
}
S_frame_plan_FramePicture t_18 = ((S_frame_plan_FramePicture *)d_9)[(int64_t)v7];
v8 = t_18;
int32_t t_19 = v8.f1;
uint8_t t_20 = (t_19 <= 0);
if (!t_20) {
int32_t t_21 = v8.f2;
t_20 = (t_21 <= 0);
}
uint8_t t_22 = t_20;
if (!t_22) {
int32_t t_23 = v8.f1;
t_22 = (t_23 > 16384);
}
uint8_t t_24 = t_22;
if (!t_24) {
int32_t t_25 = v8.f2;
t_24 = (t_25 > 16384);
}
if (t_24) {
static const struct { int32_t len; char d[25]; } s_26 = { 24, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,114,101,115,111,117,114,99,101,32,39,0 } };
tn_str * t_27 = ((tn_str * *)d_8)[(int64_t)v7];
static const struct { int32_t len; char d[25]; } s_28 = { 24, { 39,32,104,97,115,32,105,110,118,97,108,105,100,32,100,105,109,101,110,115,105,111,110,115,0 } };
tn_str * t_29 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_26), t_27, ((tn_str *)&s_28) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_30 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_30 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_30->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_30)->f0 = t_29;
#else
((V_ea9277c9_131 *)t_30)->f0 = t_29;
#endif
tn_enum * t_31 = t_30;
tn_del_out(dr_11);
return t_31;
}
}
} else {
for (v7 = 0; v7 < t_7; v7++) { tn_release(m_10); tn_del_round(dr_11);
if ((v7 == v6)) {
static const struct { int32_t len; char d[46]; } s_32 = { 45, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,100,117,112,108,105,99,97,116,101,47,101,109,112,116,121,32,114,101,115,111,117,114,99,101,32,110,97,109,101,32,39,0 } };
int64_t t_33 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_8, 0)) tn_panic(1, 73349988413, t_33, l_8);
tn_str * t_34 = ((tn_str * *)d_8)[t_33];
static const struct { int32_t len; char d[2]; } s_35 = { 1, { 39,0 } };
tn_str * t_36 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_32), t_34, ((tn_str *)&s_35) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_37 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_37 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_37->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_37)->f0 = t_36;
#else
((V_ea9277c9_131 *)t_37)->f0 = t_36;
#endif
tn_enum * t_38 = t_37;
tn_del_out(dr_11);
return t_38;
}
int64_t t_39 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)l_9, 0)) tn_panic(1, 73349988414, t_39, l_9);
S_frame_plan_FramePicture t_40 = ((S_frame_plan_FramePicture *)d_9)[t_39];
v8 = t_40;
int32_t t_41 = v8.f1;
uint8_t t_42 = (t_41 <= 0);
if (!t_42) {
int32_t t_43 = v8.f2;
t_42 = (t_43 <= 0);
}
uint8_t t_44 = t_42;
if (!t_44) {
int32_t t_45 = v8.f1;
t_44 = (t_45 > 16384);
}
uint8_t t_46 = t_44;
if (!t_46) {
int32_t t_47 = v8.f2;
t_46 = (t_47 > 16384);
}
if (t_46) {
static const struct { int32_t len; char d[25]; } s_48 = { 24, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,114,101,115,111,117,114,99,101,32,39,0 } };
int64_t t_49 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_49 >= (uint64_t)l_8, 0)) tn_panic(1, 73349988415, t_49, l_8);
tn_str * t_50 = ((tn_str * *)d_8)[t_49];
static const struct { int32_t len; char d[25]; } s_51 = { 24, { 39,32,104,97,115,32,105,110,118,97,108,105,100,32,100,105,109,101,110,115,105,111,110,115,0 } };
tn_str * t_52 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_48), t_50, ((tn_str *)&s_51) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_53 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_53 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_53->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_53)->f0 = t_52;
#else
((V_ea9277c9_131 *)t_53)->f0 = t_52;
#endif
tn_enum * t_54 = t_53;
tn_del_out(dr_11);
return t_54;
}
}
tn_release(m_10); tn_del_round(dr_11);
}
 tn_del_out(dr_11);
int32_t t_55 = f__same_names(v2);
v9 = t_55;
if ((v9 >= 0)) {
static const struct { int32_t len; char d[42]; } s_56 = { 41, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,100,117,112,108,105,99,97,116,101,47,101,109,112,116,121,32,112,97,115,115,32,110,97,109,101,32,39,0 } };
int64_t t_57 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v2->len, 0)) tn_panic(1, 73349988418, t_57, v2->len);
tn_str * t_58 = ((tn_str * *)v2->p)[t_57];
static const struct { int32_t len; char d[2]; } s_59 = { 1, { 39,0 } };
tn_str * t_60 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_56), t_58, ((tn_str *)&s_59) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_61 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_61 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_61->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_61)->f0 = t_60;
#else
((V_ea9277c9_131 *)t_61)->f0 = t_60;
#endif
return t_61;
}
tn_arr * t_62 = tn_del_arr_new(0, 0, 4, 4623, 73349988419);
v10 = t_62;
v11 = 0;
int32_t t_63 = v5;
{
for (v12 = 0; v12 < t_63; v12++) { 
tn_del_alive(v10, 0, 73349988422);
if (__builtin_expect(v10->len == v10->cap, 0)) tn_grow(v10, 4);
((int32_t *)v10->p)[v10->len++] = v11;
int64_t t_64 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988423, t_64, v3->len);
int32_t t_65 = ((int32_t *)v3->p)[t_64];
int32_t t_66; if (__builtin_expect(__builtin_add_overflow(3, t_65, &t_66), 0)) tn_panic(217, 73349988423, 0, 0);
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_67), 0)) tn_panic(217, 73349988423, 0, 0);
int64_t t_68 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988423, t_68, v3->len);
int32_t t_69 = ((int32_t *)v3->p)[t_68];
int32_t t_70; if (__builtin_expect(__builtin_add_overflow(t_66, t_69, &t_70), 0)) tn_panic(217, 73349988423, 0, 0);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_71), 0)) tn_panic(217, 73349988423, 0, 0);
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988423, t_72, v3->len);
int32_t t_73 = ((int32_t *)v3->p)[t_72];
int32_t t_74; if (__builtin_expect(__builtin_add_overflow(t_70, t_73, &t_74), 0)) tn_panic(217, 73349988423, 0, 0);
int32_t t_75; if (__builtin_expect(__builtin_add_overflow(v11, t_74, &t_75), 0)) tn_panic(217, 73349988423, 0, 0);
v11 = t_75;
}

}

tn_arr * t_76 = tn_arr_fill(v4, &(int32_t){ (-1) }, 4, 73349988425);
v13 = t_76;
int32_t t_77 = v5;
int64_t l_78 = v10->len; void *d_78 = (void *)v10->p;
int64_t l_79 = v3->len; void *d_79 = (void *)v3->p;
int64_t l_80 = v2->len; void *d_80 = (void *)v2->p;
int64_t l_81 = v13->len; void *d_81 = (void *)v13->p;
int64_t l_82 = v1->len; void *d_82 = (void *)v1->p;
char *m_83 = tn_mark();
int64_t dr_84 = tn_del_in();
{
for (v14 = 0; v14 < t_77; v14++) { tn_release(m_83); tn_del_round(dr_84);
int64_t t_85 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)l_78, 0)) tn_panic(1, 73349988427, t_85, l_78);
int32_t t_86 = ((int32_t *)d_78)[t_85];
v15 = t_86;
int32_t t_87; if (__builtin_expect(__builtin_add_overflow(v15, 3, &t_87), 0)) tn_panic(217, 73349988428, 0, 0);
v16 = t_87;
int64_t t_88 = (int64_t)v15;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_79, 0)) tn_panic(1, 73349988429, t_88, l_79);
int32_t t_89 = ((int32_t *)d_79)[t_88];
int32_t t_90; if (__builtin_expect(__builtin_add_overflow(v16, t_89, &t_90), 0)) tn_panic(217, 73349988429, 0, 0);
v17 = t_90;
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v15, 1, &t_91), 0)) tn_panic(217, 73349988430, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_79, 0)) tn_panic(1, 73349988430, t_92, l_79);
int32_t t_93 = ((int32_t *)d_79)[t_92];
int32_t t_94; if (__builtin_expect(__builtin_add_overflow(v17, t_93, &t_94), 0)) tn_panic(217, 73349988430, 0, 0);
int32_t t_95 = t_94;
char *m_96 = tn_mark();
int64_t dr_97 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v17, t_95, l_79), 1, 1.0)) {
for (v18 = v17; v18 < t_95; v18++) { tn_release(m_96); tn_del_round(dr_97);
int32_t t_98 = ((int32_t *)d_79)[(int64_t)v18];
v19 = t_98;
uint8_t t_99 = (v19 < 0);
if (!t_99) {
t_99 = (v19 >= v4);
}
if (t_99) {
static const struct { int32_t len; char d[21]; } s_100 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_101 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_101 >= (uint64_t)l_80, 0)) tn_panic(1, 73349988432, t_101, l_80);
tn_str * t_102 = ((tn_str * *)d_80)[t_101];
static const struct { int32_t len; char d[29]; } s_103 = { 28, { 39,32,119,114,105,116,101,115,32,97,110,32,105,110,118,97,108,105,100,32,114,101,115,111,117,114,99,101,0 } };
tn_str * t_104 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_100), t_102, ((tn_str *)&s_103) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_105 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_105 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_105->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_105)->f0 = t_104;
#else
((V_ea9277c9_131 *)t_105)->f0 = t_104;
#endif
tn_enum * t_106 = t_105;
tn_del_out(dr_84);
return t_106;
}
int64_t t_107 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_81, 0)) tn_panic(1, 73349988433, t_107, l_81);
int32_t t_108 = ((int32_t *)d_81)[t_107];
if ((t_108 >= 0)) {
static const struct { int32_t len; char d[46]; } s_109 = { 45, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,109,117,108,116,105,112,108,101,32,119,114,105,116,101,114,115,32,102,111,114,32,114,101,115,111,117,114,99,101,32,39,0 } };
int64_t t_110 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_82, 0)) tn_panic(1, 73349988433, t_110, l_82);
tn_str * t_111 = ((tn_str * *)d_82)[t_110];
static const struct { int32_t len; char d[2]; } s_112 = { 1, { 39,0 } };
tn_str * t_113 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_109), t_111, ((tn_str *)&s_112) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_114 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_114 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_114->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_114)->f0 = t_113;
#else
((V_ea9277c9_131 *)t_114)->f0 = t_113;
#endif
tn_enum * t_115 = t_114;
tn_del_out(dr_84);
return t_115;
}
int64_t t_116 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_116 >= (uint64_t)l_81, 0)) tn_panic(1, 73349988434, t_116, l_81);
((int32_t *)d_81)[t_116] = v14;
}
} else {
for (v18 = v17; v18 < t_95; v18++) { tn_release(m_96); tn_del_round(dr_97);
int64_t t_117 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_79, 0)) tn_panic(1, 73349988431, t_117, l_79);
int32_t t_118 = ((int32_t *)d_79)[t_117];
v19 = t_118;
uint8_t t_119 = (v19 < 0);
if (!t_119) {
t_119 = (v19 >= v4);
}
if (t_119) {
static const struct { int32_t len; char d[21]; } s_120 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_121 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)l_80, 0)) tn_panic(1, 73349988432, t_121, l_80);
tn_str * t_122 = ((tn_str * *)d_80)[t_121];
static const struct { int32_t len; char d[29]; } s_123 = { 28, { 39,32,119,114,105,116,101,115,32,97,110,32,105,110,118,97,108,105,100,32,114,101,115,111,117,114,99,101,0 } };
tn_str * t_124 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_120), t_122, ((tn_str *)&s_123) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_125 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_125 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_125->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_125)->f0 = t_124;
#else
((V_ea9277c9_131 *)t_125)->f0 = t_124;
#endif
tn_enum * t_126 = t_125;
tn_del_out(dr_84);
return t_126;
}
int64_t t_127 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_127 >= (uint64_t)l_81, 0)) tn_panic(1, 73349988433, t_127, l_81);
int32_t t_128 = ((int32_t *)d_81)[t_127];
if ((t_128 >= 0)) {
static const struct { int32_t len; char d[46]; } s_129 = { 45, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,109,117,108,116,105,112,108,101,32,119,114,105,116,101,114,115,32,102,111,114,32,114,101,115,111,117,114,99,101,32,39,0 } };
int64_t t_130 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_82, 0)) tn_panic(1, 73349988433, t_130, l_82);
tn_str * t_131 = ((tn_str * *)d_82)[t_130];
static const struct { int32_t len; char d[2]; } s_132 = { 1, { 39,0 } };
tn_str * t_133 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_129), t_131, ((tn_str *)&s_132) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_134 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_134 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_134->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_134)->f0 = t_133;
#else
((V_ea9277c9_131 *)t_134)->f0 = t_133;
#endif
tn_enum * t_135 = t_134;
tn_del_out(dr_84);
return t_135;
}
int64_t t_136 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)l_81, 0)) tn_panic(1, 73349988434, t_136, l_81);
((int32_t *)d_81)[t_136] = v14;
}
tn_release(m_96); tn_del_round(dr_97);
}
 tn_del_out(dr_97);
int32_t t_137 = v17;
char *m_138 = tn_mark();
int64_t dr_139 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v16, t_137, l_79), 1, 1.0)) {
for (v20 = v16; v20 < t_137; v20++) { tn_release(m_138); tn_del_round(dr_139);
int32_t t_140 = ((int32_t *)d_79)[(int64_t)v20];
v21 = t_140;
uint8_t t_141 = (v21 < 0);
if (!t_141) {
t_141 = (v21 >= v4);
}
if (t_141) {
static const struct { int32_t len; char d[21]; } s_142 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_143 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_143 >= (uint64_t)l_80, 0)) tn_panic(1, 73349988438, t_143, l_80);
tn_str * t_144 = ((tn_str * *)d_80)[t_143];
static const struct { int32_t len; char d[28]; } s_145 = { 27, { 39,32,114,101,97,100,115,32,97,110,32,105,110,118,97,108,105,100,32,114,101,115,111,117,114,99,101,0 } };
tn_str * t_146 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_142), t_144, ((tn_str *)&s_145) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_147 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_147 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_147->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_147)->f0 = t_146;
#else
((V_ea9277c9_131 *)t_147)->f0 = t_146;
#endif
tn_enum * t_148 = t_147;
tn_del_out(dr_84);
return t_148;
}
int64_t t_149 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_149 >= (uint64_t)l_81, 0)) tn_panic(1, 73349988439, t_149, l_81);
int32_t t_150 = ((int32_t *)d_81)[t_149];
if ((t_150 == v14)) {
static const struct { int32_t len; char d[21]; } s_151 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_152 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_80, 0)) tn_panic(1, 73349988439, t_152, l_80);
tn_str * t_153 = ((tn_str * *)d_80)[t_152];
static const struct { int32_t len; char d[21]; } s_154 = { 20, { 39,32,114,101,97,100,115,32,97,110,100,32,119,114,105,116,101,115,32,39,0 } };
int64_t t_155 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_155 >= (uint64_t)l_82, 0)) tn_panic(1, 73349988439, t_155, l_82);
tn_str * t_156 = ((tn_str * *)d_82)[t_155];
static const struct { int32_t len; char d[33]; } s_157 = { 32, { 39,32,40,117,115,101,32,97,32,110,101,119,32,112,105,110,103,45,112,111,110,103,32,114,101,115,111,117,114,99,101,41,0 } };
tn_str * t_158 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_151), t_153, ((tn_str *)&s_154), t_156, ((tn_str *)&s_157) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_159 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_159 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_159->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_159)->f0 = t_158;
#else
((V_ea9277c9_131 *)t_159)->f0 = t_158;
#endif
tn_enum * t_160 = t_159;
tn_del_out(dr_84);
return t_160;
}
}
} else {
for (v20 = v16; v20 < t_137; v20++) { tn_release(m_138); tn_del_round(dr_139);
int64_t t_161 = (int64_t)v20;
if (__builtin_expect((uint64_t)t_161 >= (uint64_t)l_79, 0)) tn_panic(1, 73349988437, t_161, l_79);
int32_t t_162 = ((int32_t *)d_79)[t_161];
v21 = t_162;
uint8_t t_163 = (v21 < 0);
if (!t_163) {
t_163 = (v21 >= v4);
}
if (t_163) {
static const struct { int32_t len; char d[21]; } s_164 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_165 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_165 >= (uint64_t)l_80, 0)) tn_panic(1, 73349988438, t_165, l_80);
tn_str * t_166 = ((tn_str * *)d_80)[t_165];
static const struct { int32_t len; char d[28]; } s_167 = { 27, { 39,32,114,101,97,100,115,32,97,110,32,105,110,118,97,108,105,100,32,114,101,115,111,117,114,99,101,0 } };
tn_str * t_168 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_164), t_166, ((tn_str *)&s_167) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_169 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_169 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_169->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_169)->f0 = t_168;
#else
((V_ea9277c9_131 *)t_169)->f0 = t_168;
#endif
tn_enum * t_170 = t_169;
tn_del_out(dr_84);
return t_170;
}
int64_t t_171 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_171 >= (uint64_t)l_81, 0)) tn_panic(1, 73349988439, t_171, l_81);
int32_t t_172 = ((int32_t *)d_81)[t_171];
if ((t_172 == v14)) {
static const struct { int32_t len; char d[21]; } s_173 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_174 = (int64_t)v14;
if (__builtin_expect((uint64_t)t_174 >= (uint64_t)l_80, 0)) tn_panic(1, 73349988439, t_174, l_80);
tn_str * t_175 = ((tn_str * *)d_80)[t_174];
static const struct { int32_t len; char d[21]; } s_176 = { 20, { 39,32,114,101,97,100,115,32,97,110,100,32,119,114,105,116,101,115,32,39,0 } };
int64_t t_177 = (int64_t)v21;
if (__builtin_expect((uint64_t)t_177 >= (uint64_t)l_82, 0)) tn_panic(1, 73349988439, t_177, l_82);
tn_str * t_178 = ((tn_str * *)d_82)[t_177];
static const struct { int32_t len; char d[33]; } s_179 = { 32, { 39,32,40,117,115,101,32,97,32,110,101,119,32,112,105,110,103,45,112,111,110,103,32,114,101,115,111,117,114,99,101,41,0 } };
tn_str * t_180 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_173), t_175, ((tn_str *)&s_176), t_178, ((tn_str *)&s_179) }, 5);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_181 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_181 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_181->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_181)->f0 = t_180;
#else
((V_ea9277c9_131 *)t_181)->f0 = t_180;
#endif
tn_enum * t_182 = t_181;
tn_del_out(dr_84);
return t_182;
}
}
tn_release(m_138); tn_del_round(dr_139);
}
 tn_del_out(dr_139);
}
tn_release(m_83); tn_del_round(dr_84);
}
 tn_del_out(dr_84);
int32_t t_183 = v4;
int64_t l_184 = v13->len; void *d_184 = (void *)v13->p;
int64_t l_185 = v0->len; void *d_185 = (void *)v0->p;
int64_t l_186 = v1->len; void *d_186 = (void *)v1->p;
char *m_187 = tn_mark();
int64_t dr_188 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_183, l_184) && tn_fits(INT64_C(0), 0, t_183, l_185) && tn_fits(INT64_C(0), 0, t_183, l_186), 1, 1.0)) {
for (v22 = 0; v22 < t_183; v22++) { tn_release(m_187); tn_del_round(dr_188);
int32_t t_189 = ((int32_t *)d_184)[(int64_t)v22];
uint8_t t_190 = (t_189 < 0);
if (t_190) {
int64_t t_191 = (int64_t)v22;
int32_t t_192 = ((S_frame_plan_FramePicture *)d_185)[t_191].f3;
t_190 = ((t_192 & 1) == 0);
}
if (t_190) {
static const struct { int32_t len; char d[43]; } s_193 = { 42, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,116,114,97,110,115,105,101,110,116,47,104,105,115,116,111,114,121,32,114,101,115,111,117,114,99,101,32,39,0 } };
tn_str * t_194 = ((tn_str * *)d_186)[(int64_t)v22];
static const struct { int32_t len; char d[18]; } s_195 = { 17, { 39,32,104,97,115,32,110,111,32,112,114,111,100,117,99,101,114,0 } };
tn_str * t_196 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_193), t_194, ((tn_str *)&s_195) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_197 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_197 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_197->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_197)->f0 = t_196;
#else
((V_ea9277c9_131 *)t_197)->f0 = t_196;
#endif
tn_enum * t_198 = t_197;
tn_del_out(dr_188);
return t_198;
}
}
} else {
for (v22 = 0; v22 < t_183; v22++) { tn_release(m_187); tn_del_round(dr_188);
int64_t t_199 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_199 >= (uint64_t)l_184, 0)) tn_panic(1, 73349988443, t_199, l_184);
int32_t t_200 = ((int32_t *)d_184)[t_199];
uint8_t t_201 = (t_200 < 0);
if (t_201) {
int64_t t_202 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_202 >= (uint64_t)l_185, 0)) tn_panic(1, 73349988443, t_202, l_185);
int32_t t_203 = ((S_frame_plan_FramePicture *)d_185)[t_202].f3;
t_201 = ((t_203 & 1) == 0);
}
if (t_201) {
static const struct { int32_t len; char d[43]; } s_204 = { 42, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,116,114,97,110,115,105,101,110,116,47,104,105,115,116,111,114,121,32,114,101,115,111,117,114,99,101,32,39,0 } };
int64_t t_205 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_205 >= (uint64_t)l_186, 0)) tn_panic(1, 73349988443, t_205, l_186);
tn_str * t_206 = ((tn_str * *)d_186)[t_205];
static const struct { int32_t len; char d[18]; } s_207 = { 17, { 39,32,104,97,115,32,110,111,32,112,114,111,100,117,99,101,114,0 } };
tn_str * t_208 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_204), t_206, ((tn_str *)&s_207) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_209 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_209 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_209->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_209)->f0 = t_208;
#else
((V_ea9277c9_131 *)t_209)->f0 = t_208;
#endif
tn_enum * t_210 = t_209;
tn_del_out(dr_188);
return t_210;
}
}
tn_release(m_187); tn_del_round(dr_188);
}
 tn_del_out(dr_188);
#if __SIZEOF_POINTER__ == 8
tn_arr * t_211 = tn_arr_new(0, 8, 73349988446);
#else
tn_arr * t_211 = tn_arr_new(0, 4, 73349988446);
#endif
v23 = t_211;
v24 = 1;
int32_t t_212 = v5;
int64_t l_213 = v10->len; void *d_213 = (void *)v10->p;
int64_t l_214 = v3->len; void *d_214 = (void *)v3->p;
int64_t l_215 = v2->len; void *d_215 = (void *)v2->p;
int64_t l_216 = v13->len; void *d_216 = (void *)v13->p;
char *m_217 = tn_mark();
int64_t dr_218 = tn_del_in();
{
for (v25 = 0; v25 < t_212; v25++) { tn_release(m_217); tn_del_round(dr_218);
int64_t t_219 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_219 >= (uint64_t)l_213, 0)) tn_panic(1, 73349988449, t_219, l_213);
int32_t t_220 = ((int32_t *)d_213)[t_219];
v26 = t_220;
int32_t t_221; if (__builtin_expect(__builtin_add_overflow(v26, 3, &t_221), 0)) tn_panic(217, 73349988450, 0, 0);
int64_t t_222 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_222 >= (uint64_t)l_214, 0)) tn_panic(1, 73349988450, t_222, l_214);
int32_t t_223 = ((int32_t *)d_214)[t_222];
int32_t t_224; if (__builtin_expect(__builtin_add_overflow(t_221, t_223, &t_224), 0)) tn_panic(217, 73349988450, 0, 0);
int32_t t_225; if (__builtin_expect(__builtin_add_overflow(v26, 1, &t_225), 0)) tn_panic(217, 73349988450, 0, 0);
int64_t t_226 = (int64_t)t_225;
if (__builtin_expect((uint64_t)t_226 >= (uint64_t)l_214, 0)) tn_panic(1, 73349988450, t_226, l_214);
int32_t t_227 = ((int32_t *)d_214)[t_226];
int32_t t_228; if (__builtin_expect(__builtin_add_overflow(t_224, t_227, &t_228), 0)) tn_panic(217, 73349988450, 0, 0);
v27 = t_228;
int32_t t_229; if (__builtin_expect(__builtin_add_overflow(v26, 2, &t_229), 0)) tn_panic(217, 73349988451, 0, 0);
int64_t t_230 = (int64_t)t_229;
if (__builtin_expect((uint64_t)t_230 >= (uint64_t)l_214, 0)) tn_panic(1, 73349988451, t_230, l_214);
int32_t t_231 = ((int32_t *)d_214)[t_230];
int32_t t_232; if (__builtin_expect(__builtin_add_overflow(v27, t_231, &t_232), 0)) tn_panic(217, 73349988451, 0, 0);
int32_t t_233 = t_232;
char *m_234 = tn_mark();
int64_t dr_235 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), v27, t_233, l_214), 1, 1.0)) {
for (v28 = v27; v28 < t_233; v28++) { tn_release(m_234); tn_del_round(dr_235);
int32_t t_236 = ((int32_t *)d_214)[(int64_t)v28];
v29 = t_236;
uint8_t t_237 = (v29 < 0);
if (!t_237) {
t_237 = (v29 >= v5);
}
uint8_t t_238 = t_237;
if (!t_238) {
t_238 = (v29 == v25);
}
if (t_238) {
static const struct { int32_t len; char d[21]; } s_239 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_240 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_240 >= (uint64_t)l_215, 0)) tn_panic(1, 73349988453, t_240, l_215);
tn_str * t_241 = ((tn_str * *)d_215)[t_240];
static const struct { int32_t len; char d[36]; } s_242 = { 35, { 39,32,104,97,115,32,105,110,118,97,108,105,100,47,115,101,108,102,32,97,102,116,101,114,32,100,101,112,101,110,100,101,110,99,121,0 } };
tn_str * t_243 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_239), t_241, ((tn_str *)&s_242) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_244 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_244 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_244->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_244)->f0 = t_243;
#else
((V_ea9277c9_131 *)t_244)->f0 = t_243;
#endif
tn_enum * t_245 = t_244;
tn_del_out(dr_218);
return t_245;
}
if ((v29 > v25)) {
v24 = 0;
}
}
} else {
for (v28 = v27; v28 < t_233; v28++) { tn_release(m_234); tn_del_round(dr_235);
int64_t t_246 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_246 >= (uint64_t)l_214, 0)) tn_panic(1, 73349988452, t_246, l_214);
int32_t t_247 = ((int32_t *)d_214)[t_246];
v29 = t_247;
uint8_t t_248 = (v29 < 0);
if (!t_248) {
t_248 = (v29 >= v5);
}
uint8_t t_249 = t_248;
if (!t_249) {
t_249 = (v29 == v25);
}
if (t_249) {
static const struct { int32_t len; char d[21]; } s_250 = { 20, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,112,97,115,115,32,39,0 } };
int64_t t_251 = (int64_t)v25;
if (__builtin_expect((uint64_t)t_251 >= (uint64_t)l_215, 0)) tn_panic(1, 73349988453, t_251, l_215);
tn_str * t_252 = ((tn_str * *)d_215)[t_251];
static const struct { int32_t len; char d[36]; } s_253 = { 35, { 39,32,104,97,115,32,105,110,118,97,108,105,100,47,115,101,108,102,32,97,102,116,101,114,32,100,101,112,101,110,100,101,110,99,121,0 } };
tn_str * t_254 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_250), t_252, ((tn_str *)&s_253) }, 3);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_255 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_255 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_255->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_255)->f0 = t_254;
#else
((V_ea9277c9_131 *)t_255)->f0 = t_254;
#endif
tn_enum * t_256 = t_255;
tn_del_out(dr_218);
return t_256;
}
if ((v29 > v25)) {
v24 = 0;
}
}
tn_release(m_234); tn_del_round(dr_235);
}
 tn_del_out(dr_235);
int32_t t_257; if (__builtin_expect(__builtin_add_overflow(v26, 3, &t_257), 0)) tn_panic(217, 73349988456, 0, 0);
int32_t t_258; if (__builtin_expect(__builtin_add_overflow(v26, 3, &t_258), 0)) tn_panic(217, 73349988456, 0, 0);
int64_t t_259 = (int64_t)v26;
if (__builtin_expect((uint64_t)t_259 >= (uint64_t)l_214, 0)) tn_panic(1, 73349988456, t_259, l_214);
int32_t t_260 = ((int32_t *)d_214)[t_259];
int32_t t_261; if (__builtin_expect(__builtin_add_overflow(t_258, t_260, &t_261), 0)) tn_panic(217, 73349988456, 0, 0);
int32_t t_262 = t_261;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_257, t_262, l_214), 1, 1.0)) {
for (v30 = t_257; v30 < t_262; v30++) { 
int32_t t_263 = ((int32_t *)d_214)[(int64_t)v30];
int64_t t_264 = (int64_t)t_263;
if (__builtin_expect((uint64_t)t_264 >= (uint64_t)l_216, 0)) tn_panic(1, 73349988456, t_264, l_216);
int32_t t_265 = ((int32_t *)d_216)[t_264];
if ((t_265 > v25)) {
v24 = 0;
}
}
} else {
for (v30 = t_257; v30 < t_262; v30++) { 
int64_t t_266 = (int64_t)v30;
if (__builtin_expect((uint64_t)t_266 >= (uint64_t)l_214, 0)) tn_panic(1, 73349988456, t_266, l_214);
int32_t t_267 = ((int32_t *)d_214)[t_266];
int64_t t_268 = (int64_t)t_267;
if (__builtin_expect((uint64_t)t_268 >= (uint64_t)l_216, 0)) tn_panic(1, 73349988456, t_268, l_216);
int32_t t_269 = ((int32_t *)d_216)[t_268];
if ((t_269 > v25)) {
v24 = 0;
}
}

}

}
tn_release(m_217); tn_del_round(dr_218);
}
 tn_del_out(dr_218);
if ((!v24)) {
int32_t t_270 = v5;
{
for (v31 = 0; v31 < t_270; v31++) { 
tn_arr * t_271 = tn_del_arr_new(0, 0, 4, 4623, 73349988459);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(v23->len == v23->cap, 0)) tn_grow(v23, 8);
#else
if (__builtin_expect(v23->len == v23->cap, 0)) tn_grow(v23, 4);
#endif
((tn_arr * *)v23->p)[v23->len++] = t_271;
}

}

int32_t t_272 = v5;
{
for (v32 = 0; v32 < t_272; v32++) { 
int64_t t_273 = (int64_t)v32;
if (__builtin_expect((uint64_t)t_273 >= (uint64_t)v10->len, 0)) tn_panic(1, 73349988461, t_273, v10->len);
int32_t t_274 = ((int32_t *)v10->p)[t_273];
v33 = t_274;
int32_t t_275; if (__builtin_expect(__builtin_add_overflow(v33, 3, &t_275), 0)) tn_panic(217, 73349988462, 0, 0);
int64_t t_276 = (int64_t)v33;
if (__builtin_expect((uint64_t)t_276 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988462, t_276, v3->len);
int32_t t_277 = ((int32_t *)v3->p)[t_276];
int32_t t_278; if (__builtin_expect(__builtin_add_overflow(t_275, t_277, &t_278), 0)) tn_panic(217, 73349988462, 0, 0);
int32_t t_279; if (__builtin_expect(__builtin_add_overflow(v33, 1, &t_279), 0)) tn_panic(217, 73349988462, 0, 0);
int64_t t_280 = (int64_t)t_279;
if (__builtin_expect((uint64_t)t_280 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988462, t_280, v3->len);
int32_t t_281 = ((int32_t *)v3->p)[t_280];
int32_t t_282; if (__builtin_expect(__builtin_add_overflow(t_278, t_281, &t_282), 0)) tn_panic(217, 73349988462, 0, 0);
v34 = t_282;
int32_t t_283; if (__builtin_expect(__builtin_add_overflow(v33, 2, &t_283), 0)) tn_panic(217, 73349988463, 0, 0);
int64_t t_284 = (int64_t)t_283;
if (__builtin_expect((uint64_t)t_284 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988463, t_284, v3->len);
int32_t t_285 = ((int32_t *)v3->p)[t_284];
int32_t t_286; if (__builtin_expect(__builtin_add_overflow(v34, t_285, &t_286), 0)) tn_panic(217, 73349988463, 0, 0);
int32_t t_287 = t_286;
{
for (v35 = v34; v35 < t_287; v35++) { 
int64_t t_288 = (int64_t)v35;
if (__builtin_expect((uint64_t)t_288 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988463, t_288, v3->len);
int32_t t_289 = ((int32_t *)v3->p)[t_288];
int64_t t_290 = (int64_t)t_289;
if (__builtin_expect((uint64_t)t_290 >= (uint64_t)v23->len, 0)) tn_panic(1, 73349988463, t_290, v23->len);
tn_arr * t_291 = ((tn_arr * *)v23->p)[t_290];
tn_del_alive(t_291, 0, 73349988463);
if (__builtin_expect(t_291->len == t_291->cap, 0)) tn_grow(t_291, 4);
((int32_t *)t_291->p)[t_291->len++] = v32;
}

}

int32_t t_292; if (__builtin_expect(__builtin_add_overflow(v33, 3, &t_292), 0)) tn_panic(217, 73349988464, 0, 0);
int32_t t_293; if (__builtin_expect(__builtin_add_overflow(v33, 3, &t_293), 0)) tn_panic(217, 73349988464, 0, 0);
int64_t t_294 = (int64_t)v33;
if (__builtin_expect((uint64_t)t_294 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988464, t_294, v3->len);
int32_t t_295 = ((int32_t *)v3->p)[t_294];
int32_t t_296; if (__builtin_expect(__builtin_add_overflow(t_293, t_295, &t_296), 0)) tn_panic(217, 73349988464, 0, 0);
int32_t t_297 = t_296;
{
for (v36 = t_292; v36 < t_297; v36++) { 
int64_t t_298 = (int64_t)v36;
if (__builtin_expect((uint64_t)t_298 >= (uint64_t)v3->len, 0)) tn_panic(1, 73349988465, t_298, v3->len);
int32_t t_299 = ((int32_t *)v3->p)[t_298];
int64_t t_300 = (int64_t)t_299;
if (__builtin_expect((uint64_t)t_300 >= (uint64_t)v13->len, 0)) tn_panic(1, 73349988465, t_300, v13->len);
int32_t t_301 = ((int32_t *)v13->p)[t_300];
v37 = t_301;
if ((v37 >= 0)) {
int64_t t_302 = (int64_t)v37;
if (__builtin_expect((uint64_t)t_302 >= (uint64_t)v23->len, 0)) tn_panic(1, 73349988466, t_302, v23->len);
tn_arr * t_303 = ((tn_arr * *)v23->p)[t_302];
tn_del_alive(t_303, 0, 73349988466);
if (__builtin_expect(t_303->len == t_303->cap, 0)) tn_grow(t_303, 4);
((int32_t *)t_303->p)[t_303->len++] = v32;
}
}

}

}

}

}
tn_arr * t_304 = tn_del_arr_new(0, 0, 4, 4623, 73349988470);
tn_arr * t_305 = tn_arr_fill(v4, (S_frame_plan_FrameUse[]){ ((S_frame_plan_FrameUse){ .f0 = (-1), .f1 = (-1), .f2 = (-1) }) }, sizeof(S_frame_plan_FrameUse), 73349988470);
tn_arr * t_306 = tn_arr_new(0, sizeof(S_frame_plan_FrameSlot), 73349988470);
S_frame_plan_FramePlan * t_307 = tn_alloc(sizeof(S_frame_plan_FramePlan));
t_307->f0 = t_304;
t_307->f1 = t_305;
t_307->f2 = t_306;
t_307->f3 = INT64_C(0);
v38 = t_307;
if (v24) {
int32_t t_308 = v5;
{
for (v39 = 0; v39 < t_308; v39++) { 
tn_arr * t_309 = v38->f0;
tn_del_alive(t_309, 0, 73349988472);
if (__builtin_expect(t_309->len == t_309->cap, 0)) tn_grow(t_309, 4);
((int32_t *)t_309->p)[t_309->len++] = v39;
}

}

} else {
tn_enum * t_310 = f_topological(v23);
tn_enum * t_311 = t_310;
switch (t_311->tag) {
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v40 = ((V_caa9cd69_31 *)t_311)->f0;
#else
v40 = ((V_9cbc26ad_31 *)t_311)->f0;
#endif
v38->f0 = v40;
break;
}
case INT64_C(1):
{
static const struct { int32_t len; char d[50]; } s_312 = { 49, { 80,82,73,83,77,65,32,103,114,97,112,104,58,32,99,121,99,108,101,32,100,101,116,101,99,116,101,100,32,105,110,32,112,97,115,115,32,100,101,112,101,110,100,101,110,99,105,101,115,0 } };
#if __SIZEOF_POINTER__ == 8
tn_enum * t_313 = tn_alloc(sizeof(V_93a359bc_131));
#else
tn_enum * t_313 = tn_alloc(sizeof(V_ea9277c9_131));
#endif
t_313->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_131 *)t_313)->f0 = ((tn_str *)&s_312);
#else
((V_ea9277c9_131 *)t_313)->f0 = ((tn_str *)&s_312);
#endif
return t_313;
break;
}
default: __builtin_unreachable();
}
}
int32_t t_314 = v5;
int64_t l_315 = v10->len; void *d_315 = (void *)v10->p;
int64_t l_316 = v3->len; void *d_316 = (void *)v3->p;
{
for (v41 = 0; v41 < t_314; v41++) { 
tn_arr * t_317 = v38->f0;
int64_t t_318 = (int64_t)v41;
if (__builtin_expect((uint64_t)t_318 >= (uint64_t)t_317->len, 0)) tn_panic(1, 73349988475, t_318, t_317->len);
int32_t t_319 = ((int32_t *)t_317->p)[t_318];
int64_t t_320 = (int64_t)t_319;
if (__builtin_expect((uint64_t)t_320 >= (uint64_t)l_315, 0)) tn_panic(1, 73349988475, t_320, l_315);
int32_t t_321 = ((int32_t *)d_315)[t_320];
v42 = t_321;
int32_t t_322; if (__builtin_expect(__builtin_add_overflow(v42, 3, &t_322), 0)) tn_panic(217, 73349988476, 0, 0);
int32_t t_323; if (__builtin_expect(__builtin_add_overflow(v42, 3, &t_323), 0)) tn_panic(217, 73349988476, 0, 0);
int64_t t_324 = (int64_t)v42;
if (__builtin_expect((uint64_t)t_324 >= (uint64_t)l_316, 0)) tn_panic(1, 73349988476, t_324, l_316);
int32_t t_325 = ((int32_t *)d_316)[t_324];
int32_t t_326; if (__builtin_expect(__builtin_add_overflow(t_323, t_325, &t_326), 0)) tn_panic(217, 73349988476, 0, 0);
int32_t t_327; if (__builtin_expect(__builtin_add_overflow(v42, 1, &t_327), 0)) tn_panic(217, 73349988476, 0, 0);
int64_t t_328 = (int64_t)t_327;
if (__builtin_expect((uint64_t)t_328 >= (uint64_t)l_316, 0)) tn_panic(1, 73349988476, t_328, l_316);
int32_t t_329 = ((int32_t *)d_316)[t_328];
int32_t t_330; if (__builtin_expect(__builtin_add_overflow(t_326, t_329, &t_330), 0)) tn_panic(217, 73349988476, 0, 0);
int32_t t_331 = t_330;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), t_322, t_331, l_316), 1, 1.0)) {
for (v43 = t_322; v43 < t_331; v43++) { 
int32_t t_332 = ((int32_t *)d_316)[(int64_t)v43];
v44 = t_332;
tn_arr * t_333 = v38->f1;
int64_t t_334 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_334 >= (uint64_t)t_333->len, 0)) tn_panic(1, 73349988478, t_334, t_333->len);
int32_t t_335 = ((S_frame_plan_FrameUse *)t_333->p)[t_334].f0;
if ((t_335 < 0)) {
tn_arr * t_336 = v38->f1;
int64_t t_337 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_337 >= (uint64_t)t_336->len, 0)) tn_panic(1, 73349988478, t_337, t_336->len);
((S_frame_plan_FrameUse *)t_336->p)[t_337].f0 = v41;
}
tn_arr * t_338 = v38->f1;
int64_t t_339 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_339 >= (uint64_t)t_338->len, 0)) tn_panic(1, 73349988479, t_339, t_338->len);
((S_frame_plan_FrameUse *)t_338->p)[t_339].f1 = v41;
}
} else {
for (v43 = t_322; v43 < t_331; v43++) { 
int64_t t_340 = (int64_t)v43;
if (__builtin_expect((uint64_t)t_340 >= (uint64_t)l_316, 0)) tn_panic(1, 73349988477, t_340, l_316);
int32_t t_341 = ((int32_t *)d_316)[t_340];
v44 = t_341;
tn_arr * t_342 = v38->f1;
int64_t t_343 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_343 >= (uint64_t)t_342->len, 0)) tn_panic(1, 73349988478, t_343, t_342->len);
int32_t t_344 = ((S_frame_plan_FrameUse *)t_342->p)[t_343].f0;
if ((t_344 < 0)) {
tn_arr * t_345 = v38->f1;
int64_t t_346 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_346 >= (uint64_t)t_345->len, 0)) tn_panic(1, 73349988478, t_346, t_345->len);
((S_frame_plan_FrameUse *)t_345->p)[t_346].f0 = v41;
}
tn_arr * t_347 = v38->f1;
int64_t t_348 = (int64_t)v44;
if (__builtin_expect((uint64_t)t_348 >= (uint64_t)t_347->len, 0)) tn_panic(1, 73349988479, t_348, t_347->len);
((S_frame_plan_FrameUse *)t_347->p)[t_348].f1 = v41;
}

}

}

}

f__share_frame_plan(v0, v38);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_349 = tn_alloc(sizeof(V_ebd13450));
#else
tn_enum * t_349 = tn_alloc(sizeof(V_09f24735));
#endif
t_349->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_ebd13450 *)t_349)->f0 = v38;
#else
((V_09f24735 *)t_349)->f0 = v38;
#endif
return t_349;
}
static void f__share_frame_plan(tn_arr * v0, S_frame_plan_FramePlan * v1) {
tn_arr * v2;
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
S_frame_plan_FramePicture v7;
S_frame_plan_FrameUse v8;
uint8_t v9;
int32_t v10;
int32_t v11;
S_frame_plan_FrameSlot v12;
int64_t v13;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4623, 73349988488);
v2 = t_1;
int32_t t_2 = v0->len;
int32_t t_3 = t_2;
{
for (v3 = 0; v3 < t_3; v3++) { 
int64_t t_4 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v0->len, 0)) tn_panic(1, 73349988489, t_4, v0->len);
int32_t t_5 = ((S_frame_plan_FramePicture *)v0->p)[t_4].f3;
uint8_t t_6 = ((t_5 & 1) == 0);
if (t_6) {
tn_arr * t_7 = v1->f1;
int64_t t_8 = (int64_t)v3;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 73349988489, t_8, t_7->len);
int32_t t_9 = ((S_frame_plan_FrameUse *)t_7->p)[t_8].f0;
t_6 = (t_9 >= 0);
}
if (t_6) {
tn_del_alive(v2, 0, 73349988489);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 4);
((int32_t *)v2->p)[v2->len++] = v3;
}
}

}

c_mesh_reduce_397 q_10 = { 0, v1 };
s_mesh_reduce_24(&q_10, v2, 0);
tn_arr * t_11 = v2;
for (int64_t it_11 = 0; it_11 < t_11->len; it_11++) { 
v6 = ((int32_t *)t_11->p)[it_11];
int64_t t_12 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v0->len, 0)) tn_panic(1, 73349988492, t_12, v0->len);
S_frame_plan_FramePicture t_13 = ((S_frame_plan_FramePicture *)v0->p)[t_12];
v7 = t_13;
tn_arr * t_14 = v1->f1;
int64_t t_15 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 73349988493, t_15, t_14->len);
S_frame_plan_FrameUse t_16 = ((S_frame_plan_FrameUse *)t_14->p)[t_15];
v8 = t_16;
int32_t t_17 = v7.f3;
uint8_t t_18 = ((t_17 & 2) != 0);
if (!t_18) {
int32_t t_19 = v7.f3;
t_18 = ((t_19 & 4) == 0);
}
v9 = t_18;
v10 = (-1);
if ((!v9)) {
tn_arr * t_20 = v1->f2;
int32_t t_21 = t_20->len;
int32_t t_22 = t_21;
tn_arr *r_23 = v1->f2; int64_t l_23 = r_23 ? r_23->len : 0; void *d_23 = r_23 ? r_23->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_22, l_23), 1, 1.0)) {
for (v11 = 0; v11 < t_22; v11++) { 
S_frame_plan_FrameSlot t_24 = ((S_frame_plan_FrameSlot *)d_23)[(int64_t)v11];
v12 = t_24;
int32_t t_25 = v12.f5;
uint8_t t_26 = (t_25 == 0);
if (t_26) {
int32_t t_27 = v12.f4;
int32_t t_28 = v8.f0;
t_26 = (t_27 < t_28);
}
uint8_t t_29 = t_26;
if (t_29) {
int32_t t_30 = v12.f1;
int32_t t_31 = v7.f0;
t_29 = (t_30 == t_31);
}
uint8_t t_32 = t_29;
if (t_32) {
int32_t t_33 = v12.f2;
int32_t t_34 = v7.f1;
t_32 = (t_33 == t_34);
}
uint8_t t_35 = t_32;
if (t_35) {
int32_t t_36 = v12.f3;
int32_t t_37 = v7.f2;
t_35 = (t_36 == t_37);
}
if (t_35) {
v10 = v11;
break;
}
}
} else {
for (v11 = 0; v11 < t_22; v11++) { 
tn_arr * t_38 = v1->f2;
int64_t t_39 = (int64_t)v11;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_38->len, 0)) tn_panic(1, 73349988498, t_39, t_38->len);
S_frame_plan_FrameSlot t_40 = ((S_frame_plan_FrameSlot *)t_38->p)[t_39];
v12 = t_40;
int32_t t_41 = v12.f5;
uint8_t t_42 = (t_41 == 0);
if (t_42) {
int32_t t_43 = v12.f4;
int32_t t_44 = v8.f0;
t_42 = (t_43 < t_44);
}
uint8_t t_45 = t_42;
if (t_45) {
int32_t t_46 = v12.f1;
int32_t t_47 = v7.f0;
t_45 = (t_46 == t_47);
}
uint8_t t_48 = t_45;
if (t_48) {
int32_t t_49 = v12.f2;
int32_t t_50 = v7.f1;
t_48 = (t_49 == t_50);
}
uint8_t t_51 = t_48;
if (t_51) {
int32_t t_52 = v12.f3;
int32_t t_53 = v7.f2;
t_51 = (t_52 == t_53);
}
if (t_51) {
v10 = v11;
break;
}
}

}

}
if ((v10 < 0)) {
tn_arr * t_54 = v1->f2;
int32_t t_55 = t_54->len;
v10 = t_55;
int32_t t_56 = v7.f1;
int32_t t_57 = v7.f2;
int32_t t_58 = v7.f0;
int32_t t_59 = f_pixel_bytes_frame_plan(t_58);
v13 = ((((int64_t)((int64_t)t_56)) * ((int64_t)((int64_t)t_57))) * ((int64_t)((int64_t)t_59)));
tn_arr * t_60 = v1->f2;
int32_t t_61 = v7.f0;
int32_t t_62 = v7.f1;
int32_t t_63 = v7.f2;
int32_t t_64 = v8.f1;
int32_t t_65;
uint8_t t_66 = v9;
switch (t_66) {
case INT64_C(1):
{
t_65 = 1;
break;
}
default: {
t_65 = 0;
break;
}
}
if (__builtin_expect(t_60->len == t_60->cap, 0)) tn_grow_in(t_60, sizeof(S_frame_plan_FrameSlot), ks);
((S_frame_plan_FrameSlot *)t_60->p)[t_60->len++] = ((S_frame_plan_FrameSlot){ .f0 = v13, .f1 = t_61, .f2 = t_62, .f3 = t_63, .f4 = t_64, .f5 = t_65 });
int64_t t_67 = v1->f3;
v1->f3 = (t_67 + v13);
} else {
tn_arr * t_68 = v1->f2;
int64_t t_69 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)t_68->len, 0)) tn_panic(1, 73349988510, t_69, t_68->len);
int32_t t_70 = v8.f1;
((S_frame_plan_FrameSlot *)t_68->p)[t_69].f4 = t_70;
}
tn_arr * t_71 = v1->f1;
int64_t t_72 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 73349988511, t_72, t_71->len);
((S_frame_plan_FrameUse *)t_71->p)[t_72].f2 = v10;
}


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
tn_enum * t_6 = tn_alloc(sizeof(V_93a359bc_48));
#else
tn_enum * t_6 = tn_alloc(sizeof(V_ea9277c9_48));
#endif
t_6->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_48 *)t_6)->f0 = t_5;
#else
((V_ea9277c9_48 *)t_6)->f0 = t_5;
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
static inline int32_t f_place_json_tree(S_json_tree_Tree * v0, tn_str * v1) {
int32_t v2;
tn_arr * t_1 = v0->f2;
int32_t t_2 = t_1->len;
int32_t t_3 = t_2;
tn_arr *r_4 = v0->f2; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_3, l_4), 1, 1.0)) {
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
static inline tn_arr * f__names_post_compositor(void) {
static const struct { int32_t len; char d[11]; } s_1 = { 10, { 100,111,119,110,115,97,109,112,108,101,0 } };
static const struct { int32_t len; char d[7]; } s_2 = { 6, { 98,114,105,103,104,116,0 } };
static const struct { int32_t len; char d[6]; } s_3 = { 5, { 98,108,117,114,88,0 } };
static const struct { int32_t len; char d[6]; } s_4 = { 5, { 98,108,117,114,89,0 } };
static const struct { int32_t len; char d[4]; } s_5 = { 3, { 97,100,100,0 } };
static const struct { int32_t len; char d[12]; } s_6 = { 11, { 115,104,97,100,101,114,71,114,97,112,104,0 } };
#if __SIZEOF_POINTER__ == 8
tn_arr * t_7 = tn_arr_new(6, 8, 46506442773);
#else
tn_arr * t_7 = tn_arr_new(6, 4, 46506442773);
#endif
((tn_str * *)t_7->p)[0] = ((tn_str *)&s_1);
((tn_str * *)t_7->p)[1] = ((tn_str *)&s_2);
((tn_str * *)t_7->p)[2] = ((tn_str *)&s_3);
((tn_str * *)t_7->p)[3] = ((tn_str *)&s_4);
((tn_str * *)t_7->p)[4] = ((tn_str *)&s_5);
((tn_str * *)t_7->p)[5] = ((tn_str *)&s_6);
return t_7;
}
static inline tn_enum * f__fault_post_compositor(tn_str * v0) {
static const struct { int32_t len; char d[20]; } s_1 = { 19, { 112,111,115,116,102,120,46,99,111,109,112,111,115,105,116,111,114,58,32,0 } };
tn_str * t_2 = tn_concat(((tn_str *)&s_1), v0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_3 = tn_alloc(sizeof(V_93a359bc_13));
#else
tn_enum * t_3 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_3->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_3)->f0 = t_2;
#else
((V_ea9277c9_13 *)t_3)->f0 = t_2;
#endif
return t_3;
}
static inline double f__number_post_compositor(S_json_tree_Tree * v0, double v1) {
double t_1;
int32_t t_2 = v0->f0;
uint8_t t_3 = (t_2 == 2);
switch (t_3) {
case INT64_C(1):
{
double t_4 = f_number_of_json_tree(v0);
t_1 = t_4;
break;
}
default: {
t_1 = v1;
break;
}
}
return t_1;
}
static tn_enum * f__find_post_compositor(S_post_compositor_Compositor * v0, tn_str * v1) {
int32_t v2;
tn_str * v3;
tn_arr * t_1 = v0->f0;
int32_t t_2 = (int32_t)tn_index_str(t_1, (int64_t)v1);
v2 = t_2;
if ((v2 < 0)) {
static const struct { int32_t len; char d[16]; } s_3 = { 15, { 117,110,107,110,111,119,110,32,116,97,114,103,101,116,32,0 } };
tn_str * t_4 = tn_concat(((tn_str *)&s_3), v1);
tn_enum * t_5 = f__fault_post_compositor(t_4);
tn_enum * t_6 = t_5;
switch (t_6->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v3 = ((V_93a359bc_13 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_93a359bc_11));
#else
v3 = ((V_ea9277c9_13 *)t_6)->f0;
tn_enum * t_7 = tn_alloc(sizeof(V_ea9277c9_11));
#endif
t_7->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_11 *)t_7)->f0 = v3;
#else
((V_ea9277c9_11 *)t_7)->f0 = v3;
#endif
return t_7;
break;
}
default: __builtin_unreachable();
}
}
tn_enum * t_8 = tn_alloc(sizeof(V_c7488975));
t_8->tag = 0;
((V_c7488975 *)t_8)->f0 = v2;
return t_8;
}
static tn_enum * f_read_post_compositor(S_json_tree_Tree * v0, void * v1) {
S_post_compositor_Compositor * v2;
S_json_tree_Tree * v3;
S_json_tree_Tree * v4;
tn_str * v5;
S_frame_graph_FrameGraph * v6;
tn_str * v7;
S_json_tree_Tree * v8;
tn_str * v9;
S_json_tree_Tree * v10;
double v11;
tn_str * v12;
tn_str * v13;
S_json_tree_Tree * v14;
double v15;
tn_str * v16;
tn_str * v17;
tn_str * v18;
int32_t v19;
tn_str * v20;
tn_arr * v21;
int32_t v22;
tn_str * v23;
tn_str * v24;
tn_str * v25;
S_frame_plan_FramePlan * v26;
int32_t v27;
int32_t v28;
int32_t v29;
tn_str * v30;
#if __SIZEOF_POINTER__ == 8
tn_arr * t_1 = tn_arr_new(0, 8, 46506442797);
#else
tn_arr * t_1 = tn_arr_new(0, 4, 46506442797);
#endif
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 4623, 46506442797);
tn_arr * t_3 = tn_del_arr_new(0, 0, 4, 4623, 46506442797);
tn_arr * t_4 = tn_del_arr_new(0, 0, 4, 4623, 46506442797);
tn_arr * t_5 = tn_del_arr_new(0, 0, 4, 4626, 46506442797);
S_post_compositor_Compositor * t_6 = tn_alloc(sizeof(S_post_compositor_Compositor));
t_6->f0 = t_1;
t_6->f1 = t_2;
t_6->f2 = t_3;
t_6->f3 = t_4;
t_6->f4 = t_5;
t_6->f5 = 0;
v2 = t_6;
static const struct { int32_t len; char d[8]; } s_7 = { 7, { 116,97,114,103,101,116,115,0 } };
S_json_tree_Tree * t_8 = f_part_json_tree(v0, ((tn_str *)&s_7));
v3 = t_8;
static const struct { int32_t len; char d[7]; } s_9 = { 6, { 112,97,115,115,101,115,0 } };
S_json_tree_Tree * t_10 = f_part_json_tree(v0, ((tn_str *)&s_9));
v4 = t_10;
int32_t t_11 = v3->f0;
uint8_t t_12 = (t_11 != 4);
if (!t_12) {
tn_arr * t_13 = v3->f3;
int32_t t_14 = t_13->len;
t_12 = (t_14 == 0);
}
uint8_t t_15 = t_12;
if (!t_15) {
tn_arr * t_16 = v3->f3;
int32_t t_17 = t_16->len;
t_15 = (t_17 > 12);
}
uint8_t t_18 = t_15;
if (!t_18) {
int32_t t_19 = v4->f0;
t_18 = (t_19 != 4);
}
uint8_t t_20 = t_18;
if (!t_20) {
tn_arr * t_21 = v4->f3;
int32_t t_22 = t_21->len;
tn_arr * t_23 = v3->f3;
int32_t t_24 = t_23->len;
t_20 = (t_22 != t_24);
}
if (t_20) {
static const struct { int32_t len; char d[52]; } s_25 = { 51, { 101,120,112,101,99,116,101,100,32,49,-30,-128,-109,49,50,32,116,97,114,103,101,116,115,32,97,110,100,32,111,110,101,32,112,114,111,100,117,99,101,114,32,112,101,114,32,116,97,114,103,101,116,0 } };
tn_enum * t_26 = f__fault_post_compositor(((tn_str *)&s_25));
tn_enum * t_27 = t_26;
switch (t_27->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v5 = ((V_93a359bc_13 *)t_27)->f0;
tn_enum * t_28 = tn_alloc(sizeof(V_93a359bc_132));
#else
v5 = ((V_ea9277c9_13 *)t_27)->f0;
tn_enum * t_28 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_28->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_28)->f0 = v5;
#else
((V_ea9277c9_132 *)t_28)->f0 = v5;
#endif
return t_28;
break;
}
default: __builtin_unreachable();
}
}
S_frame_graph_FrameGraph * t_29 = f_graph_frame_graph();
v6 = t_29;
static const struct { int32_t len; char d[6]; } s_30 = { 5, { 115,99,101,110,101,0 } };
tn_enum * t_31 = f__declare(v2, v6, ((tn_str *)&s_30), 1, (-1), 1);
tn_enum * t_32 = t_31;
switch (t_32->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v7 = ((V_93a359bc_13 *)t_32)->f0;
tn_enum * t_33 = tn_alloc(sizeof(V_93a359bc_132));
#else
v7 = ((V_ea9277c9_13 *)t_32)->f0;
tn_enum * t_33 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_33->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_33)->f0 = v7;
#else
((V_ea9277c9_132 *)t_33)->f0 = v7;
#endif
return t_33;
break;
}
default: __builtin_unreachable();
}
static const struct { int32_t len; char d[8]; } s_34 = { 7, { 115,111,117,114,99,101,115,0 } };
S_json_tree_Tree * t_35 = f_part_json_tree(v0, ((tn_str *)&s_34));
v8 = t_35;
static const struct { int32_t len; char d[8]; } s_36 = { 7, { 115,111,117,114,99,101,115,0 } };
uint8_t t_37 = f_has_name_json_tree(v0, ((tn_str *)&s_36));
uint8_t t_38 = t_37;
if (t_38) {
int32_t t_39 = v8->f0;
uint8_t t_40 = (t_39 != 4);
if (!t_40) {
tn_arr * t_41 = v8->f3;
int32_t t_42 = t_41->len;
t_40 = (t_42 > 8);
}
t_38 = t_40;
}
if (t_38) {
static const struct { int32_t len; char d[38]; } s_43 = { 37, { 101,120,112,101,99,116,101,100,32,97,116,32,109,111,115,116,32,101,105,103,104,116,32,99,97,109,101,114,97,32,115,111,117,114,99,101,115,0 } };
tn_enum * t_44 = f__fault_post_compositor(((tn_str *)&s_43));
tn_enum * t_45 = t_44;
switch (t_45->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v9 = ((V_93a359bc_13 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_93a359bc_132));
#else
v9 = ((V_ea9277c9_13 *)t_45)->f0;
tn_enum * t_46 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_46->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_46)->f0 = v9;
#else
((V_ea9277c9_132 *)t_46)->f0 = v9;
#endif
return t_46;
break;
}
default: __builtin_unreachable();
}
}
tn_arr * t_47 = v8->f3;
tn_arr * t_48 = t_47;
tn_side sv0; tn_side_enter(&sv0);
char *m_49 = tn_mark();
int64_t dr_50 = tn_del_in();
for (int64_t it_48 = 0; it_48 < t_48->len; it_48++) { tn_release(m_49); tn_del_round(dr_50);
v10 = ((S_json_tree_Tree * *)t_48->p)[it_48];
static const struct { int32_t len; char d[12]; } s_51 = { 11, { 99,97,109,101,114,97,73,110,112,117,116,0 } };
S_json_tree_Tree * t_52 = f_part_json_tree(v10, ((tn_str *)&s_51));
double t_53 = f__number_post_compositor(t_52, (-1.0));
v11 = t_53;
uint8_t t_54 = (v11 >= (0.0));
if (t_54) {
t_54 = ((uint8_t)tn_lt_f64(v11, ((double)8)));
}
uint8_t t_55 = t_54;
if (t_55) {
double t_56 = floor(v11);
t_55 = (v11 == t_56);
}
if ((!t_55)) {
static const struct { int32_t len; char d[64]; } s_57 = { 63, { 99,97,109,101,114,97,73,110,112,117,116,32,109,117,115,116,32,105,110,100,101,120,32,116,104,101,32,99,97,109,101,114,97,32,100,101,112,101,110,100,101,110,99,121,32,108,105,115,116,32,40,48,32,116,104,114,111,117,103,104,32,55,41,0 } };
tn_enum * t_58 = f__fault_post_compositor(((tn_str *)&s_57));
tn_enum * t_59 = t_58;
switch (t_59->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_13 *)t_59)->f0;
#else
v12 = ((V_ea9277c9_13 *)t_59)->f0;
#endif
tn_str * t_60 = tn_keep_str(v12, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_61 = tn_alloc_in(&sv0, sizeof(V_93a359bc_132));
#else
tn_enum * t_61 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_132));
#endif
t_61->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_61)->f0 = t_60;
#else
((V_ea9277c9_132 *)t_61)->f0 = t_60;
#endif
tn_enum * t_62 = t_61;
tn_side_exit(&sv0);
tn_enum * t_63 = t_62;
tn_del_out(dr_50);
return t_63;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[3]; } s_64 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_65 = { 0, { 0 } };
tn_str * t_66 = f_text_of_json_tree(v10, ((tn_str *)&s_64), ((tn_str *)&s_65));
int32_t t_67 = tn_f2i32(v11);
tn_ks = &sv0; tn_ksd = 0;
tn_enum * t_68 = f__declare(v2, v6, t_66, 1, t_67, 1);
tn_enum * t_69 = t_68;
switch (t_69->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v13 = ((V_93a359bc_13 *)t_69)->f0;
#else
v13 = ((V_ea9277c9_13 *)t_69)->f0;
#endif
tn_str * t_70 = tn_keep_str(v13, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_71 = tn_alloc_in(&sv0, sizeof(V_93a359bc_132));
#else
tn_enum * t_71 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_132));
#endif
t_71->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_71)->f0 = t_70;
#else
((V_ea9277c9_132 *)t_71)->f0 = t_70;
#endif
tn_enum * t_72 = t_71;
tn_side_exit(&sv0);
tn_enum * t_73 = t_72;
tn_del_out(dr_50);
return t_73;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_49); tn_del_round(dr_50);
tn_side_exit(&sv0); tn_del_out(dr_50);
tn_arr * t_74 = v3->f3;
tn_arr * t_75 = t_74;
tn_side sv1; tn_side_enter(&sv1);
char *m_76 = tn_mark();
int64_t dr_77 = tn_del_in();
for (int64_t it_75 = 0; it_75 < t_75->len; it_75++) { tn_release(m_76); tn_del_round(dr_77);
v14 = ((S_json_tree_Tree * *)t_75->p)[it_75];
double t_78;
static const struct { int32_t len; char d[8]; } s_79 = { 7, { 100,105,118,105,115,111,114,0 } };
uint8_t t_80 = f_has_name_json_tree(v14, ((tn_str *)&s_79));
uint8_t t_81 = t_80;
switch (t_81) {
case INT64_C(1):
{
static const struct { int32_t len; char d[8]; } s_82 = { 7, { 100,105,118,105,115,111,114,0 } };
S_json_tree_Tree * t_83 = f_part_json_tree(v14, ((tn_str *)&s_82));
double t_84 = f__number_post_compositor(t_83, (0.0));
t_78 = t_84;
break;
}
default: {
t_78 = (1.0);
break;
}
}
v15 = t_78;
uint8_t t_85 = (v15 == (1.0));
if (!t_85) {
t_85 = (v15 == (2.0));
}
uint8_t t_86 = t_85;
if (!t_86) {
t_86 = (v15 == (4.0));
}
uint8_t t_87 = t_86;
if (!t_87) {
t_87 = (v15 == (8.0));
}
if ((!t_87)) {
static const struct { int32_t len; char d[23]; } s_88 = { 22, { 105,110,118,97,108,105,100,32,116,97,114,103,101,116,32,100,105,118,105,115,111,114,0 } };
tn_enum * t_89 = f__fault_post_compositor(((tn_str *)&s_88));
tn_enum * t_90 = t_89;
switch (t_90->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v16 = ((V_93a359bc_13 *)t_90)->f0;
#else
v16 = ((V_ea9277c9_13 *)t_90)->f0;
#endif
tn_str * t_91 = tn_keep_str(v16, &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_92 = tn_alloc_in(&sv1, sizeof(V_93a359bc_132));
#else
tn_enum * t_92 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_132));
#endif
t_92->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_92)->f0 = t_91;
#else
((V_ea9277c9_132 *)t_92)->f0 = t_91;
#endif
tn_enum * t_93 = t_92;
tn_side_exit(&sv1);
tn_enum * t_94 = t_93;
tn_del_out(dr_77);
return t_94;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[3]; } s_95 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_96 = { 0, { 0 } };
tn_str * t_97 = f_text_of_json_tree(v14, ((tn_str *)&s_95), ((tn_str *)&s_96));
int32_t t_98 = tn_f2i32(v15);
tn_ks = &sv1; tn_ksd = 0;
tn_enum * t_99 = f__declare(v2, v6, t_97, t_98, (-1), 0);
tn_enum * t_100 = t_99;
switch (t_100->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_93a359bc_13 *)t_100)->f0;
#else
v17 = ((V_ea9277c9_13 *)t_100)->f0;
#endif
tn_str * t_101 = tn_keep_str(v17, &sv1);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_102 = tn_alloc_in(&sv1, sizeof(V_93a359bc_132));
#else
tn_enum * t_102 = tn_alloc_in(&sv1, sizeof(V_ea9277c9_132));
#endif
t_102->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_102)->f0 = t_101;
#else
((V_ea9277c9_132 *)t_102)->f0 = t_101;
#endif
tn_enum * t_103 = t_102;
tn_side_exit(&sv1);
tn_enum * t_104 = t_103;
tn_del_out(dr_77);
return t_104;
break;
}
default: __builtin_unreachable();
}
}
tn_release(m_76); tn_del_round(dr_77);
tn_side_exit(&sv1); tn_del_out(dr_77);
int32_t t_105;
static const struct { int32_t len; char d[7]; } s_106 = { 6, { 111,117,116,112,117,116,0 } };
static const struct { int32_t len; char d[1]; } s_107 = { 0, { 0 } };
tn_str * t_108 = f_text_of_json_tree(v0, ((tn_str *)&s_106), ((tn_str *)&s_107));
tn_enum * t_109 = f__find_post_compositor(v2, t_108);
tn_enum * t_110 = t_109;
switch (t_110->tag) {
case INT64_C(0):
{
v19 = ((V_c7488975 *)t_110)->f0;
t_105 = v19;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v18 = ((V_93a359bc_11 *)t_110)->f0;
tn_enum * t_111 = tn_alloc(sizeof(V_93a359bc_132));
#else
v18 = ((V_ea9277c9_11 *)t_110)->f0;
tn_enum * t_111 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_111->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_111)->f0 = v18;
#else
((V_ea9277c9_132 *)t_111)->f0 = v18;
#endif
return t_111;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v2->f5 = t_105;
tn_arr * t_112 = v6->f0;
int32_t t_113 = v2->f5;
int64_t t_114 = (int64_t)t_113;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_112->len, 0)) tn_panic(1, 46506442818, t_114, t_112->len);
int32_t t_115 = ((S_frame_plan_FramePicture *)t_112->p)[t_114].f3;
uint8_t t_116 = ((t_115 & 1) != 0);
if (!t_116) {
tn_arr * t_117 = v2->f1;
int32_t t_118 = v2->f5;
int32_t t_119; if (__builtin_expect(__builtin_mul_overflow(t_118, 3, &t_119), 0)) tn_panic(217, 46506442818, 0, 0);
int64_t t_120 = (int64_t)t_119;
if (__builtin_expect((uint64_t)t_120 >= (uint64_t)t_117->len, 0)) tn_panic(1, 46506442818, t_120, t_117->len);
int32_t t_121 = ((int32_t *)t_117->p)[t_120];
t_116 = (t_121 != 1);
}
if (t_116) {
static const struct { int32_t len; char d[40]; } s_122 = { 39, { 111,117,116,112,117,116,32,109,117,115,116,32,98,101,32,97,32,102,117,108,108,45,114,101,115,111,108,117,116,105,111,110,32,116,97,114,103,101,116,0 } };
tn_enum * t_123 = f__fault_post_compositor(((tn_str *)&s_122));
tn_enum * t_124 = t_123;
switch (t_124->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v20 = ((V_93a359bc_13 *)t_124)->f0;
tn_enum * t_125 = tn_alloc(sizeof(V_93a359bc_132));
#else
v20 = ((V_ea9277c9_13 *)t_124)->f0;
tn_enum * t_125 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_125->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_125)->f0 = v20;
#else
((V_ea9277c9_132 *)t_125)->f0 = v20;
#endif
return t_125;
break;
}
default: __builtin_unreachable();
}
}
tn_arr * t_126 = v2->f0;
int32_t t_127 = t_126->len;
tn_arr * t_128 = tn_arr_fill(t_127, &(uint8_t){ 0 }, 1, 46506442819);
v21 = t_128;
tn_arr * t_129 = v4->f3;
int32_t t_130 = t_129->len;
int32_t t_131 = t_130;
{
for (v22 = 0; v22 < t_131; v22++) { 
tn_arr * t_132 = v4->f3;
int64_t t_133 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_133 >= (uint64_t)t_132->len, 0)) tn_panic(1, 46506442820, t_133, t_132->len);
S_json_tree_Tree * t_134 = ((S_json_tree_Tree * *)t_132->p)[t_133];
tn_enum * t_135 = f__pass_post_compositor(v2, v6, t_134, v22, v21, v1);
tn_enum * t_136 = t_135;
switch (t_136->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v23 = ((V_93a359bc_13 *)t_136)->f0;
tn_enum * t_137 = tn_alloc(sizeof(V_93a359bc_132));
#else
v23 = ((V_ea9277c9_13 *)t_136)->f0;
tn_enum * t_137 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_137->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_137)->f0 = v23;
#else
((V_ea9277c9_132 *)t_137)->f0 = v23;
#endif
return t_137;
break;
}
default: __builtin_unreachable();
}
}

}

tn_enum * t_138 = f_plan_frame_graph(v6);
tn_enum * t_139 = t_138;
switch (t_139->tag) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v24 = ((V_93a359bc_131 *)t_139)->f0;
#else
v24 = ((V_ea9277c9_131 *)t_139)->f0;
#endif
tn_enum * t_140 = f__fault_post_compositor(v24);
tn_enum * t_141 = t_140;
switch (t_141->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v25 = ((V_93a359bc_13 *)t_141)->f0;
tn_enum * t_142 = tn_alloc(sizeof(V_93a359bc_132));
#else
v25 = ((V_ea9277c9_13 *)t_141)->f0;
tn_enum * t_142 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_142->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_142)->f0 = v25;
#else
((V_ea9277c9_132 *)t_142)->f0 = v25;
#endif
return t_142;
break;
}
default: __builtin_unreachable();
}
break;
}
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v26 = ((V_ebd13450 *)t_139)->f0;
#else
v26 = ((V_09f24735 *)t_139)->f0;
#endif
tn_arr * t_143 = v26->f0;
tn_arr * t_144 = t_143;
for (int64_t it_144 = 0; it_144 < t_144->len; it_144++) { 
v27 = ((int32_t *)t_144->p)[it_144];
tn_arr * t_145 = v2->f3;
tn_del_alive(t_145, 0, 46506442824);
if (__builtin_expect(t_145->len == t_145->cap, 0)) tn_grow(t_145, 4);
((int32_t *)t_145->p)[t_145->len++] = v27;
}


tn_arr * t_146 = v2->f0;
int32_t t_147 = t_146->len;
int32_t t_148 = t_147;
int64_t t_149 = INT64_C(0) * 3;
int64_t t_150 = 2;
int64_t t_151 = t_149 + t_150;
tn_arr *r_152 = v2->f1; int64_t l_152 = r_152 ? r_152->len : 0; void *d_152 = r_152 ? r_152->p : 0;
tn_arr *r_153 = v26->f1; int64_t l_153 = r_153 ? r_153->len : 0; void *d_153 = r_153 ? r_153->p : 0;
if (__builtin_expect_with_probability(tn_fits_int(t_149, (int64_t)(0) * 3, ((int64_t)(t_148) - 1) * 3 + 1) && tn_fits_int(t_151, (int64_t)(0) * 3, ((int64_t)(t_148) - 1) * 3 + 1) && tn_fits(t_151, (int64_t)(0) * 3, ((int64_t)(t_148) - 1) * 3 + 1, l_152) && tn_fits(INT64_C(0), 0, t_148, l_153), 1, 1.0)) {
for (v28 = 0; v28 < t_148; v28++) { 
int64_t t_154 = (((int64_t)v28 * (int64_t)3) + (int64_t)2);
int64_t t_155 = (int64_t)v28;
int32_t t_156 = ((S_frame_plan_FrameUse *)d_153)[t_155].f2;
((int32_t *)d_152)[t_154] = t_156;
}
} else {
for (v28 = 0; v28 < t_148; v28++) { 
tn_arr * t_157 = v2->f1;
int32_t t_158; if (__builtin_expect(__builtin_mul_overflow(v28, 3, &t_158), 0)) tn_panic(217, 46506442825, 0, 0);
int32_t t_159; if (__builtin_expect(__builtin_add_overflow(t_158, 2, &t_159), 0)) tn_panic(217, 46506442825, 0, 0);
int64_t t_160 = (int64_t)t_159;
tn_arr * t_161 = v26->f1;
int64_t t_162 = (int64_t)v28;
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)t_161->len, 0)) tn_panic(1, 46506442825, t_162, t_161->len);
int32_t t_163 = ((S_frame_plan_FrameUse *)t_161->p)[t_162].f2;
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)t_157->len, 0)) tn_panic(1, 46506442825, t_160, t_157->len);
((int32_t *)t_157->p)[t_160] = t_163;
}

}

break;
}
default: __builtin_unreachable();
}
int32_t t_164 = v21->len;
int32_t t_165 = t_164;
int64_t l_166 = v21->len; void *d_166 = (void *)v21->p;
char *m_167 = tn_mark();
int64_t dr_168 = tn_del_in();
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 1, t_165, l_166), 1, 1.0)) {
for (v29 = 1; v29 < t_165; v29++) { tn_release(m_167); tn_del_round(dr_168);
uint8_t t_169 = ((tn_u8 *)d_166)[(int64_t)v29];
int32_t t_170 = v2->f5;
if ((t_169 == (v29 == t_170))) {
static const struct { int32_t len; char d[54]; } s_171 = { 53, { 101,120,112,101,99,116,101,100,32,97,32,115,105,110,103,108,101,32,111,117,116,112,117,116,32,97,110,100,32,110,111,32,100,105,115,99,111,110,110,101,99,116,101,100,32,98,114,97,110,99,104,101,115,0 } };
tn_enum * t_172 = f__fault_post_compositor(((tn_str *)&s_171));
tn_enum * t_173 = t_172;
switch (t_173->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v30 = ((V_93a359bc_13 *)t_173)->f0;
tn_enum * t_174 = tn_alloc(sizeof(V_93a359bc_132));
#else
v30 = ((V_ea9277c9_13 *)t_173)->f0;
tn_enum * t_174 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_174->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_174)->f0 = v30;
#else
((V_ea9277c9_132 *)t_174)->f0 = v30;
#endif
tn_enum * t_175 = t_174;
tn_del_out(dr_168);
return t_175;
break;
}
default: __builtin_unreachable();
}
}
}
} else {
for (v29 = 1; v29 < t_165; v29++) { tn_release(m_167); tn_del_round(dr_168);
int64_t t_176 = (int64_t)v29;
if (__builtin_expect((uint64_t)t_176 >= (uint64_t)l_166, 0)) tn_panic(1, 46506442828, t_176, l_166);
uint8_t t_177 = ((tn_u8 *)d_166)[t_176];
int32_t t_178 = v2->f5;
if ((t_177 == (v29 == t_178))) {
static const struct { int32_t len; char d[54]; } s_179 = { 53, { 101,120,112,101,99,116,101,100,32,97,32,115,105,110,103,108,101,32,111,117,116,112,117,116,32,97,110,100,32,110,111,32,100,105,115,99,111,110,110,101,99,116,101,100,32,98,114,97,110,99,104,101,115,0 } };
tn_enum * t_180 = f__fault_post_compositor(((tn_str *)&s_179));
tn_enum * t_181 = t_180;
switch (t_181->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v30 = ((V_93a359bc_13 *)t_181)->f0;
tn_enum * t_182 = tn_alloc(sizeof(V_93a359bc_132));
#else
v30 = ((V_ea9277c9_13 *)t_181)->f0;
tn_enum * t_182 = tn_alloc(sizeof(V_ea9277c9_132));
#endif
t_182->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_132 *)t_182)->f0 = v30;
#else
((V_ea9277c9_132 *)t_182)->f0 = v30;
#endif
tn_enum * t_183 = t_182;
tn_del_out(dr_168);
return t_183;
break;
}
default: __builtin_unreachable();
}
}
}
tn_release(m_167); tn_del_round(dr_168);
}
 tn_del_out(dr_168);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_184 = tn_alloc(sizeof(V_c8126f47));
#else
tn_enum * t_184 = tn_alloc(sizeof(V_b7540f78));
#endif
t_184->tag = 0;
#if __SIZEOF_POINTER__ == 8
((V_c8126f47 *)t_184)->f0 = v2;
#else
((V_b7540f78 *)t_184)->f0 = v2;
#endif
return t_184;
}
static tn_enum * f__declare(S_post_compositor_Compositor * v0, S_frame_graph_FrameGraph * v1, tn_str * v2, int32_t v3, int32_t v4, uint8_t v5) {
tn_str * v6;
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
static const struct { int32_t len; char d[1]; } s_1 = { 0, { 0 } };
uint8_t t_2 = ((uint8_t)tn_streq(v2, ((tn_str *)&s_1)));
if (!t_2) {
int32_t t_3 = v2->len;
t_2 = (t_3 > 96);
}
uint8_t t_4 = t_2;
if (!t_4) {
tn_arr * t_5 = v0->f0;
int32_t t_6 = (int32_t)tn_index_str(t_5, (int64_t)v2);
t_4 = (t_6 >= 0);
}
if (t_4) {
static const struct { int32_t len; char d[29]; } s_7 = { 28, { 105,110,118,97,108,105,100,32,111,114,32,100,117,112,108,105,99,97,116,101,32,116,97,114,103,101,116,32,0 } };
tn_str * t_8 = tn_concat(((tn_str *)&s_7), v2);
tn_enum * t_9 = f__fault_post_compositor(t_8);
tn_enum * t_10 = t_9;
switch (t_10->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v6 = ((V_93a359bc_13 *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_93a359bc_13));
#else
v6 = ((V_ea9277c9_13 *)t_10)->f0;
tn_enum * t_11 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_11->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_11)->f0 = v6;
#else
((V_ea9277c9_13 *)t_11)->f0 = v6;
#endif
return t_11;
break;
}
default: __builtin_unreachable();
}
}
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 46506442835, 0, 0);
if (__builtin_expect(v3 == 0, 0)) tn_panic(2, 46506442835, 0, 0);
int32_t t_12;
uint8_t t_13 = v5;
switch (t_13) {
case INT64_C(1):
{
t_12 = 1;
break;
}
default: {
t_12 = 0;
break;
}
}
tn_ks = ks; tn_ksd = 0;
int32_t t_14 = f_add_picture(v1, v2, 1, (8 / v3), (8 / v3), (4 | t_12));
tn_arr * t_15 = v0->f0;
tn_str * t_16 = tn_keep_ks(v2, ks);
#if __SIZEOF_POINTER__ == 8
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 8, ks);
#else
if (__builtin_expect(t_15->len == t_15->cap, 0)) tn_grow_in(t_15, 4, ks);
#endif
((tn_str * *)t_15->p)[t_15->len++] = t_16;
tn_arr * t_17 = v0->f1;
tn_del_alive(t_17, 0, 46506442837);
if (__builtin_expect(t_17->len == t_17->cap, 0)) tn_grow_in(t_17, 4, ks);
((int32_t *)t_17->p)[t_17->len++] = v3;
tn_arr * t_18 = v0->f1;
tn_del_alive(t_18, 0, 46506442838);
if (__builtin_expect(t_18->len == t_18->cap, 0)) tn_grow_in(t_18, 4, ks);
((int32_t *)t_18->p)[t_18->len++] = v4;
tn_arr * t_19 = v0->f1;
tn_del_alive(t_19, 0, 46506442839);
if (__builtin_expect(t_19->len == t_19->cap, 0)) tn_grow_in(t_19, 4, ks);
((int32_t *)t_19->p)[t_19->len++] = (-1);
return ((tn_enum *)&tags[0]);
}
static tn_enum * f__pass_post_compositor(S_post_compositor_Compositor * v0, S_frame_graph_FrameGraph * v1, S_json_tree_Tree * v2, int32_t v3, tn_arr * v4, void * v5) {
tn_str * v6;
int32_t v7;
tn_str * v8;
double v9;
tn_str * v10;
S_json_tree_Tree * v11;
tn_str * v12;
tn_str * v13;
tn_str * v14;
tn_arr * v15;
S_json_tree_Tree * v16;
tn_str * v17;
int32_t v18;
int32_t v19;
tn_str * v20;
int32_t v21;
int32_t v22;
tn_str * v23;
tn_str * v24;
static const struct { int32_t len; char d[3]; } s_1 = { 2, { 111,112,0 } };
static const struct { int32_t len; char d[1]; } s_2 = { 0, { 0 } };
tn_str * t_3 = f_text_of_json_tree(v2, ((tn_str *)&s_1), ((tn_str *)&s_2));
v6 = t_3;
tn_arr * t_4 = f__names_post_compositor();
int32_t t_5 = (int32_t)tn_index_str(t_4, (int64_t)v6);
v7 = t_5;
if ((v7 < 0)) {
static const struct { int32_t len; char d[19]; } s_6 = { 18, { 117,110,107,110,111,119,110,32,111,112,101,114,97,116,105,111,110,32,0 } };
tn_str * t_7 = tn_concat(((tn_str *)&s_6), v6);
tn_enum * t_8 = f__fault_post_compositor(t_7);
tn_enum * t_9 = t_8;
switch (t_9->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v8 = ((V_93a359bc_13 *)t_9)->f0;
tn_enum * t_10 = tn_alloc(sizeof(V_93a359bc_13));
#else
v8 = ((V_ea9277c9_13 *)t_9)->f0;
tn_enum * t_10 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_10->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_10)->f0 = v8;
#else
((V_ea9277c9_13 *)t_10)->f0 = v8;
#endif
return t_10;
break;
}
default: __builtin_unreachable();
}
}
double t_11;
static const struct { int32_t len; char d[7]; } s_12 = { 6, { 97,109,111,117,110,116,0 } };
uint8_t t_13 = f_has_name_json_tree(v2, ((tn_str *)&s_12));
uint8_t t_14 = t_13;
switch (t_14) {
case INT64_C(1):
{
static const struct { int32_t len; char d[7]; } s_15 = { 6, { 97,109,111,117,110,116,0 } };
S_json_tree_Tree * t_16 = f_part_json_tree(v2, ((tn_str *)&s_15));
double t_17 = f__number_post_compositor(t_16, (-1.0));
t_11 = t_17;
break;
}
default: {
t_11 = (1.0);
break;
}
}
v9 = t_11;
uint8_t t_18 = (v9 >= (0.0));
if (t_18) {
t_18 = (v9 <= (16.0));
}
if ((!t_18)) {
static const struct { int32_t len; char d[32]; } s_19 = { 31, { 97,109,111,117,110,116,32,109,117,115,116,32,98,101,32,98,101,116,119,101,101,110,32,48,32,97,110,100,32,49,54,0 } };
tn_enum * t_20 = f__fault_post_compositor(((tn_str *)&s_19));
tn_enum * t_21 = t_20;
switch (t_21->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v10 = ((V_93a359bc_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_93a359bc_13));
#else
v10 = ((V_ea9277c9_13 *)t_21)->f0;
tn_enum * t_22 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_22->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_22)->f0 = v10;
#else
((V_ea9277c9_13 *)t_22)->f0 = v10;
#endif
return t_22;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[7]; } s_23 = { 6, { 105,110,112,117,116,115,0 } };
S_json_tree_Tree * t_24 = f_part_json_tree(v2, ((tn_str *)&s_23));
v11 = t_24;
int32_t t_25 = v11->f0;
uint8_t t_26 = (t_25 != 4);
if (!t_26) {
tn_arr * t_27 = v11->f3;
int32_t t_28 = t_27->len;
int32_t t_29;
uint8_t t_30 = (v7 == 4);
switch (t_30) {
case INT64_C(1):
{
t_29 = 2;
break;
}
default: {
t_29 = 1;
break;
}
}
t_26 = (t_28 != t_29);
}
if (t_26) {
static const struct { int32_t len; char d[28]; } s_31 = { 27, { 117,110,101,120,112,101,99,116,101,100,32,105,110,112,117,116,32,99,111,117,110,116,32,102,111,114,32,0 } };
tn_str * t_32 = tn_concat(((tn_str *)&s_31), v6);
tn_enum * t_33 = f__fault_post_compositor(t_32);
tn_enum * t_34 = t_33;
switch (t_34->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v12 = ((V_93a359bc_13 *)t_34)->f0;
tn_enum * t_35 = tn_alloc(sizeof(V_93a359bc_13));
#else
v12 = ((V_ea9277c9_13 *)t_34)->f0;
tn_enum * t_35 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_35->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_35)->f0 = v12;
#else
((V_ea9277c9_13 *)t_35)->f0 = v12;
#endif
return t_35;
break;
}
default: __builtin_unreachable();
}
}
static const struct { int32_t len; char d[3]; } s_36 = { 2, { 105,100,0 } };
static const struct { int32_t len; char d[1]; } s_37 = { 0, { 0 } };
tn_str * t_38 = f_text_of_json_tree(v2, ((tn_str *)&s_36), ((tn_str *)&s_37));
v13 = t_38;
static const struct { int32_t len; char d[1]; } s_39 = { 0, { 0 } };
uint8_t t_40 = ((uint8_t)tn_streq(v13, ((tn_str *)&s_39)));
if (!t_40) {
int32_t t_41 = v13->len;
t_40 = (t_41 > 96);
}
if (t_40) {
static const struct { int32_t len; char d[16]; } s_42 = { 15, { 105,110,118,97,108,105,100,32,112,97,115,115,32,105,100,0 } };
tn_enum * t_43 = f__fault_post_compositor(((tn_str *)&s_42));
tn_enum * t_44 = t_43;
switch (t_44->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_93a359bc_13 *)t_44)->f0;
tn_enum * t_45 = tn_alloc(sizeof(V_93a359bc_13));
#else
v14 = ((V_ea9277c9_13 *)t_44)->f0;
tn_enum * t_45 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_45->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_45)->f0 = v14;
#else
((V_ea9277c9_13 *)t_45)->f0 = v14;
#endif
return t_45;
break;
}
default: __builtin_unreachable();
}
}
tn_arr * t_46 = tn_del_arr_new(0, 0, 4, 4623, 46506442852);
v15 = t_46;
tn_arr * t_47 = v11->f3;
tn_arr * t_48 = t_47;
tn_side sv0; tn_side_enter(&sv0);
char *m_49 = tn_mark();
int64_t dr_50 = tn_del_in();
for (int64_t it_48 = 0; it_48 < t_48->len; it_48++) { tn_release(m_49); tn_del_round(dr_50);
v16 = ((S_json_tree_Tree * *)t_48->p)[it_48];
int32_t t_51;
tn_str * t_52;
int32_t t_53 = v16->f0;
uint8_t t_54 = (t_53 == 3);
switch (t_54) {
case INT64_C(1):
{
tn_str * t_55 = v16->f1;
t_52 = t_55;
break;
}
default: {
static const struct { int32_t len; char d[1]; } s_56 = { 0, { 0 } };
t_52 = ((tn_str *)&s_56);
break;
}
}
tn_enum * t_57 = f__find_post_compositor(v0, t_52);
tn_enum * t_58 = t_57;
switch (t_58->tag) {
case INT64_C(0):
{
v18 = ((V_c7488975 *)t_58)->f0;
t_51 = v18;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v17 = ((V_93a359bc_11 *)t_58)->f0;
#else
v17 = ((V_ea9277c9_11 *)t_58)->f0;
#endif
tn_str * t_59 = tn_keep_str(v17, &sv0);
#if __SIZEOF_POINTER__ == 8
tn_enum * t_60 = tn_alloc_in(&sv0, sizeof(V_93a359bc_13));
#else
tn_enum * t_60 = tn_alloc_in(&sv0, sizeof(V_ea9277c9_13));
#endif
t_60->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_60)->f0 = t_59;
#else
((V_ea9277c9_13 *)t_60)->f0 = t_59;
#endif
tn_enum * t_61 = t_60;
tn_side_exit(&sv0);
tn_enum * t_62 = t_61;
tn_del_out(dr_50);
return t_62;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v19 = t_51;
tn_del_alive(v15, 0, 46506442855);
if (__builtin_expect(v15->len == v15->cap, 0)) tn_grow_in(v15, 4, &sv0);
((int32_t *)v15->p)[v15->len++] = v19;
int64_t t_63 = (int64_t)v19;
if (__builtin_expect((uint64_t)t_63 >= (uint64_t)v4->len, 0)) tn_panic(1, 46506442856, t_63, v4->len);
((tn_u8 *)v4->p)[t_63] = 1;
}
tn_release(m_49); tn_del_round(dr_50);
tn_side_exit(&sv0); tn_del_out(dr_50);
int32_t t_64;
static const struct { int32_t len; char d[7]; } s_65 = { 6, { 116,97,114,103,101,116,0 } };
static const struct { int32_t len; char d[1]; } s_66 = { 0, { 0 } };
tn_str * t_67 = f_text_of_json_tree(v2, ((tn_str *)&s_65), ((tn_str *)&s_66));
tn_enum * t_68 = f__find_post_compositor(v0, t_67);
tn_enum * t_69 = t_68;
switch (t_69->tag) {
case INT64_C(0):
{
v21 = ((V_c7488975 *)t_69)->f0;
t_64 = v21;
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v20 = ((V_93a359bc_11 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_93a359bc_13));
#else
v20 = ((V_ea9277c9_11 *)t_69)->f0;
tn_enum * t_70 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_70->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_70)->f0 = v20;
#else
((V_ea9277c9_13 *)t_70)->f0 = v20;
#endif
return t_70;
__builtin_unreachable();
break;
}
default: __builtin_unreachable();
}
v22 = t_64;
tn_arr * t_71 = v1->f0;
int64_t t_72 = (int64_t)v22;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 46506442859, t_72, t_71->len);
int32_t t_73 = ((S_frame_plan_FramePicture *)t_71->p)[t_72].f3;
if (((t_73 & 1) != 0)) {
static const struct { int32_t len; char d[30]; } s_74 = { 29, { 101,120,116,101,114,110,97,108,32,105,110,112,117,116,115,32,97,114,101,32,114,101,97,100,45,111,110,108,121,0 } };
tn_enum * t_75 = f__fault_post_compositor(((tn_str *)&s_74));
tn_enum * t_76 = t_75;
switch (t_76->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v23 = ((V_93a359bc_13 *)t_76)->f0;
tn_enum * t_77 = tn_alloc(sizeof(V_93a359bc_13));
#else
v23 = ((V_ea9277c9_13 *)t_76)->f0;
tn_enum * t_77 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_77->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_77)->f0 = v23;
#else
((V_ea9277c9_13 *)t_77)->f0 = v23;
#endif
return t_77;
break;
}
default: __builtin_unreachable();
}
}
tn_arr * t_78 = tn_del_arr_new(0, 1, 4, 4623, 46506442860);
((int32_t *)t_78->p)[0] = v22;
tn_arr * t_79 = tn_del_arr_new(0, 0, 4, 4623, 46506442860);
int32_t t_80 = f_add_pass(v1, v13, 0, v15, t_78, t_79);
tn_arr * t_81 = v0->f2;
tn_del_alive(t_81, 0, 46506442861);
if (__builtin_expect(t_81->len == t_81->cap, 0)) tn_grow(t_81, 4);
((int32_t *)t_81->p)[t_81->len++] = v7;
tn_arr * t_82 = v0->f2;
int64_t t_83 = (int64_t)0;
if (__builtin_expect((uint64_t)t_83 >= (uint64_t)v15->len, 0)) tn_panic(1, 46506442862, t_83, v15->len);
int32_t t_84 = ((int32_t *)v15->p)[t_83];
tn_del_alive(t_82, 0, 46506442862);
if (__builtin_expect(t_82->len == t_82->cap, 0)) tn_grow(t_82, 4);
((int32_t *)t_82->p)[t_82->len++] = t_84;
tn_arr * t_85 = v0->f2;
int32_t t_86;
int32_t t_87 = v15->len;
uint8_t t_88 = (t_87 > 1);
switch (t_88) {
case INT64_C(1):
{
int64_t t_89 = (int64_t)1;
if (__builtin_expect((uint64_t)t_89 >= (uint64_t)v15->len, 0)) tn_panic(1, 46506442863, t_89, v15->len);
int32_t t_90 = ((int32_t *)v15->p)[t_89];
t_86 = t_90;
break;
}
default: {
t_86 = (-1);
break;
}
}
tn_del_alive(t_85, 0, 46506442863);
if (__builtin_expect(t_85->len == t_85->cap, 0)) tn_grow(t_85, 4);
((int32_t *)t_85->p)[t_85->len++] = t_86;
tn_arr * t_91 = v0->f2;
tn_del_alive(t_91, 0, 46506442864);
if (__builtin_expect(t_91->len == t_91->cap, 0)) tn_grow(t_91, 4);
((int32_t *)t_91->p)[t_91->len++] = v22;
tn_arr * t_92 = v0->f4;
tn_del_alive(t_92, 0, 46506442865);
if (__builtin_expect(t_92->len == t_92->cap, 0)) tn_grow(t_92, 4);
((float *)t_92->p)[t_92->len++] = ((float)v9);
uint8_t t_93 = (v7 == 5);
if (t_93) {
uint8_t t_94 = ((uint8_t (*)(void *, int32_t))*(void **)v5)(v5, v3);
t_93 = (!t_94);
}
if (t_93) {
static const struct { int32_t len; char d[33]; } s_95 = { 32, { 116,104,101,32,115,104,97,100,101,114,32,103,114,97,112,104,32,99,97,110,32,110,111,116,32,98,101,32,117,115,101,100,0 } };
tn_enum * t_96 = f__fault_post_compositor(((tn_str *)&s_95));
tn_enum * t_97 = t_96;
switch (t_97->tag) {
case INT64_C(0):
{
break;
}
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v24 = ((V_93a359bc_13 *)t_97)->f0;
tn_enum * t_98 = tn_alloc(sizeof(V_93a359bc_13));
#else
v24 = ((V_ea9277c9_13 *)t_97)->f0;
tn_enum * t_98 = tn_alloc(sizeof(V_ea9277c9_13));
#endif
t_98->tag = 1;
#if __SIZEOF_POINTER__ == 8
((V_93a359bc_13 *)t_98)->f0 = v24;
#else
((V_ea9277c9_13 *)t_98)->f0 = v24;
#endif
return t_98;
break;
}
default: __builtin_unreachable();
}
}
return ((tn_enum *)&tags[0]);
}
static inline S_post_compositor_CompositorEnd f__nothing_post_compositor(S_post_draw_Picture v0, int32_t v1, int32_t v2) {
int32_t t_1 = v0.f0;
int32_t t_2 = v0.f1;
int32_t t_3 = v0.f2;
return ((S_post_compositor_CompositorEnd){ .f0 = t_1, .f1 = t_2, .f2 = t_3, .f3 = v1, .f4 = v2 });
}
static inline int32_t f_program_of(int32_t v0) {
int32_t t_1;
uint8_t t_2 = (v0 == 1);
switch (t_2) {
case INT64_C(1):
{
t_1 = 0;
break;
}
default: {
int32_t t_3;
uint8_t t_4 = (v0 == 0);
switch (t_4) {
case INT64_C(1):
{
t_3 = 1;
break;
}
default: {
int32_t t_5;
uint8_t t_6 = (v0 == 4);
switch (t_6) {
case INT64_C(1):
{
t_5 = 2;
break;
}
default: {
t_5 = 3;
break;
}
}
t_3 = t_5;
break;
}
}
t_1 = t_3;
break;
}
}
return t_1;
}
static inline S_post_compositor_CompositorEnd f_compose_post_compositor(S_post_draw_Drawing * v0, S_post_draw_Picture v1, S_post_compositor_Compositor * v2, tn_arr * v3, float v4, float v5, void * v6, void * v7) {
tn_arr * v8;
int32_t v9;
int32_t v10;
S_gpu_draw_TextureInfo v11;
int32_t v12;
S_post_draw_Picture v13;
tn_arr * v14;
tn_arr * v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
S_post_draw_Picture v20;
tn_arr * v21;
tn_arr * v22;
int32_t v23;
int32_t v24;
float v25;
int32_t v26;
S_post_draw_Picture v27;
tn_arr * t_1 = tn_arr_new(1, sizeof(S_post_draw_Picture), 46506442891);
((S_post_draw_Picture *)t_1->p)[0] = v1;
v8 = t_1;
tn_arr * t_2 = v2->f1;
int32_t t_3 = t_2->len;
int32_t t_4 = (t_3 / 3);
{
for (v9 = 1; v9 < t_4; v9++) { 
tn_arr * t_5 = v2->f1;
int64_t t_6 = (((int64_t)v9 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_5->len, 0)) tn_panic(1, 46506442893, t_6, t_5->len);
int32_t t_7 = ((int32_t *)t_5->p)[t_6];
v10 = t_7;
if ((v10 >= 0)) {
int64_t t_8 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v3->len, 0)) tn_panic(1, 46506442895, t_8, v3->len);
int32_t t_9 = ((int32_t *)v3->p)[t_8];
if ((t_9 == 0)) {
S_post_compositor_CompositorEnd t_10 = f__nothing_post_compositor(v1, 1, v9);
return t_10;
}
S_post_store_Store * t_11 = v0->f0;
S_gpu_Gpu * t_12 = t_11->f0;
int64_t t_13 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)v3->len, 0)) tn_panic(1, 46506442896, t_13, v3->len);
int32_t t_14 = ((int32_t *)v3->p)[t_13];
E_5baa3b28 t_15 = f_texture_info(t_12, t_14);
E_5baa3b28 t_16 = t_15;
switch (t_16.tag) {
case INT64_C(0):
{
v11 = t_16.v0_0;
int32_t t_17 = v11.f0;
uint8_t t_18 = (t_17 <= 0);
if (!t_18) {
int32_t t_19 = v11.f1;
t_18 = (t_19 <= 0);
}
uint8_t t_20 = t_18;
if (!t_20) {
int32_t t_21 = v11.f2;
uint8_t t_22 = (t_21 != 12);
if (t_22) {
int32_t t_23 = v11.f2;
t_22 = (t_23 != 0);
}
t_20 = t_22;
}
if (t_20) {
S_post_compositor_CompositorEnd t_24 = f__nothing_post_compositor(v1, 1, v9);
return t_24;
}
int64_t t_25 = (int64_t)v10;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)v3->len, 0)) tn_panic(1, 46506442898, t_25, v3->len);
int32_t t_26 = ((int32_t *)v3->p)[t_25];
int32_t t_27 = v11.f0;
int32_t t_28 = v11.f1;
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, sizeof(S_post_draw_Picture));
((S_post_draw_Picture *)v8->p)[v8->len++] = ((S_post_draw_Picture){ .f0 = t_26, .f1 = t_27, .f2 = t_28 });
break;
}
case INT64_C(1):
{
S_post_compositor_CompositorEnd t_29 = f__nothing_post_compositor(v1, 1, v9);
return t_29;
break;
}
default: __builtin_unreachable();
}
continue;
}
tn_arr * t_30 = v2->f1;
int64_t t_31 = ((int64_t)v9 * (int64_t)3);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_30->len, 0)) tn_panic(1, 46506442902, t_31, t_30->len);
int32_t t_32 = ((int32_t *)t_30->p)[t_31];
v12 = t_32;
tn_arr * t_33 = v2->f1;
int64_t t_34 = (((int64_t)v9 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 46506442903, t_34, t_33->len);
int32_t t_35 = ((int32_t *)t_33->p)[t_34];
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(256, t_35, &t_36), 0)) tn_panic(217, 46506442903, 0, 0);
int32_t t_37 = v1.f1;
if (__builtin_expect(v12 == 0, 0)) tn_panic(2, 46506442903, 0, 0);
if (__builtin_expect(v12 == -1 && t_37 == INT32_MIN, 0)) tn_panic(3, 46506442903, 0, 0);
int32_t t_38 = v1.f2;
if (__builtin_expect(v12 == 0, 0)) tn_panic(2, 46506442903, 0, 0);
if (__builtin_expect(v12 == -1 && t_38 == INT32_MIN, 0)) tn_panic(3, 46506442903, 0, 0);
S_post_draw_Picture t_39 = f_target_post_draw(v0, t_36, (t_37 / v12), (t_38 / v12));
v13 = t_39;
int32_t t_40 = v13.f0;
uint8_t t_41 = (t_40 == 0);
if (!t_41) {
S_post_store_Store * t_42 = v0->f0;
int64_t t_43 = v0->f1;
int32_t t_44 = v13.f1;
int32_t t_45 = v13.f2;
int32_t t_46 = f_depth_post_store(t_42, t_43, t_44, t_45, 1);
t_41 = (t_46 == 0);
}
if (t_41) {
S_post_compositor_CompositorEnd t_47 = f__nothing_post_compositor(v1, 2, v9);
return t_47;
}
if (__builtin_expect(v8->len == v8->cap, 0)) tn_grow(v8, sizeof(S_post_draw_Picture));
((S_post_draw_Picture *)v8->p)[v8->len++] = v13;
}

}

tn_arr * t_48 = v2->f3;
int32_t t_49 = t_48->len;
tn_arr * t_50 = tn_arr_fill(t_49, &(int32_t){ 0 }, 4, 46506442907);
v14 = t_50;
tn_arr * t_51 = v2->f3;
int32_t t_52 = t_51->len;
int32_t t_53; if (__builtin_expect(__builtin_mul_overflow(4, t_52, &t_53), 0)) tn_panic(217, 46506442908, 0, 0);
tn_arr * t_54 = tn_arr_fill(t_53, &(int32_t){ 0 }, 4, 46506442908);
v15 = t_54;
tn_arr * t_55 = v2->f3;
tn_arr * t_56 = t_55;
for (int64_t it_56 = 0; it_56 < t_56->len; it_56++) { 
v16 = ((int32_t *)t_56->p)[it_56];
int64_t t_57 = (int64_t)v16;
int32_t t_58 = ((int32_t (*)(void *, int32_t))*(void **)v6)(v6, v16);
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)v14->len, 0)) tn_panic(1, 46506442910, t_57, v14->len);
((int32_t *)v14->p)[t_57] = t_58;
int64_t t_59 = (int64_t)v16;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)v14->len, 0)) tn_panic(1, 46506442911, t_59, v14->len);
int32_t t_60 = ((int32_t *)v14->p)[t_59];
if ((t_60 == 0)) {
S_post_compositor_CompositorEnd t_61 = f__nothing_post_compositor(v1, 3, v16);
return t_61;
}
tn_arr * t_62 = v2->f2;
int32_t t_63; if (__builtin_expect(__builtin_mul_overflow(v16, 4, &t_63), 0)) tn_panic(217, 46506442912, 0, 0);
int64_t t_64 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_62->len, 0)) tn_panic(1, 46506442912, t_64, t_62->len);
int32_t t_65 = ((int32_t *)t_62->p)[t_64];
if ((t_65 != 5)) {
continue;
}
{
for (v17 = 0; v17 < 4; v17++) { 
int32_t t_66; if (__builtin_expect(__builtin_mul_overflow(4, v16, &t_66), 0)) tn_panic(217, 46506442914, 0, 0);
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_66, v17, &t_67), 0)) tn_panic(217, 46506442914, 0, 0);
int64_t t_68 = (int64_t)t_67;
int32_t t_69 = ((int32_t (*)(void *, int32_t, int32_t))*(void **)v7)(v7, v16, v17);
if (__builtin_expect((uint64_t)t_68 >= (uint64_t)v15->len, 0)) tn_panic(1, 46506442914, t_68, v15->len);
((int32_t *)v15->p)[t_68] = t_69;
int32_t t_70; if (__builtin_expect(__builtin_mul_overflow(4, v16, &t_70), 0)) tn_panic(217, 46506442915, 0, 0);
int32_t t_71; if (__builtin_expect(__builtin_add_overflow(t_70, v17, &t_71), 0)) tn_panic(217, 46506442915, 0, 0);
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)v15->len, 0)) tn_panic(1, 46506442915, t_72, v15->len);
int32_t t_73 = ((int32_t *)v15->p)[t_72];
if ((t_73 < 0)) {
S_post_compositor_CompositorEnd t_74 = f__nothing_post_compositor(v1, 3, v16);
return t_74;
}
}

}

}


tn_arr * t_75 = v2->f3;
tn_arr * t_76 = t_75;
int32_t t_77 = t_76->len;
int64_t l_78 = v8->len; void *d_78 = (void *)v8->p;
int64_t l_79 = v15->len; void *d_79 = (void *)v15->p;
int64_t l_80 = v14->len; void *d_80 = (void *)v14->p;
char *m_81 = tn_mark();
int64_t dr_82 = tn_del_in();
for (int64_t it_76 = 0; it_76 < t_77; it_76++) { tn_release(m_81); tn_del_round(dr_82);
v18 = ((int32_t *)t_76->p)[it_76];
tn_arr * t_83 = v2->f2;
int32_t t_84; if (__builtin_expect(__builtin_mul_overflow(v18, 4, &t_84), 0)) tn_panic(217, 46506442919, 0, 0);
int64_t t_85 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_83->len, 0)) tn_panic(1, 46506442919, t_85, t_83->len);
int32_t t_86 = ((int32_t *)t_83->p)[t_85];
v19 = t_86;
tn_arr * t_87 = v2->f2;
int32_t t_88; if (__builtin_expect(__builtin_mul_overflow(v18, 4, &t_88), 0)) tn_panic(217, 46506442920, 0, 0);
int32_t t_89; if (__builtin_expect(__builtin_add_overflow(t_88, 1, &t_89), 0)) tn_panic(217, 46506442920, 0, 0);
int64_t t_90 = (int64_t)t_89;
if (__builtin_expect((uint64_t)t_90 >= (uint64_t)t_87->len, 0)) tn_panic(1, 46506442920, t_90, t_87->len);
int32_t t_91 = ((int32_t *)t_87->p)[t_90];
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)l_78, 0)) tn_panic(1, 46506442920, t_92, l_78);
S_post_draw_Picture t_93 = ((S_post_draw_Picture *)d_78)[t_92];
v20 = t_93;
int32_t t_94 = v20.f0;
tn_arr * t_95 = tn_del_arr_new(0, 2, 4, 4623, 46506442921);
((int32_t *)t_95->p)[0] = 0;
((int32_t *)t_95->p)[1] = t_94;
v21 = t_95;
int32_t t_96 = v20.f1;
int32_t t_97 = v20.f2;
tn_arr * t_98 = tn_del_arr_new(0, 4, 4, 4626, 46506442922);
((float *)t_98->p)[0] = ((1.0f) / ((float)t_96));
((float *)t_98->p)[1] = ((1.0f) / ((float)t_97));
((float *)t_98->p)[2] = v4;
((float *)t_98->p)[3] = (0.0f);
v22 = t_98;
if ((v19 == 5)) {
int32_t t_99 = (38 * 4);
{
for (v23 = 0; v23 < t_99; v23++) { 
tn_del_alive(v22, 0, 46506442924);
if (__builtin_expect(v22->len == v22->cap, 0)) tn_grow(v22, 4);
((float *)v22->p)[v22->len++] = (0.0f);
}

}

int64_t t_100 = ((int64_t)14 * (int64_t)4);
if (__builtin_expect((uint64_t)t_100 >= (uint64_t)v22->len, 0)) tn_panic(1, 46506442925, t_100, v22->len);
((float *)v22->p)[t_100] = v5;
{
for (v24 = 0; v24 < 4; v24++) { 
int32_t t_101; if (__builtin_expect(__builtin_mul_overflow(4, v18, &t_101), 0)) tn_panic(217, 46506442927, 0, 0);
int32_t t_102; if (__builtin_expect(__builtin_add_overflow(t_101, v24, &t_102), 0)) tn_panic(217, 46506442927, 0, 0);
int64_t t_103 = (int64_t)t_102;
if (__builtin_expect((uint64_t)t_103 >= (uint64_t)l_79, 0)) tn_panic(1, 46506442927, t_103, l_79);
int32_t t_104 = ((int32_t *)d_79)[t_103];
if ((t_104 == 0)) {
continue;
}
tn_del_alive(v21, 0, 46506442928);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow(v21, 4);
((int32_t *)v21->p)[v21->len++] = (5 + v24);
int32_t t_105; if (__builtin_expect(__builtin_mul_overflow(4, v18, &t_105), 0)) tn_panic(217, 46506442929, 0, 0);
int32_t t_106; if (__builtin_expect(__builtin_add_overflow(t_105, v24, &t_106), 0)) tn_panic(217, 46506442929, 0, 0);
int64_t t_107 = (int64_t)t_106;
if (__builtin_expect((uint64_t)t_107 >= (uint64_t)l_79, 0)) tn_panic(1, 46506442929, t_107, l_79);
int32_t t_108 = ((int32_t *)d_79)[t_107];
tn_del_alive(v21, 0, 46506442929);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow(v21, 4);
((int32_t *)v21->p)[v21->len++] = t_108;
}

}

} else {
tn_arr * t_109 = v2->f4;
int64_t t_110 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)t_109->len, 0)) tn_panic(1, 46506442932, t_110, t_109->len);
float t_111 = ((float *)t_109->p)[t_110];
v25 = t_111;
float t_112;
uint8_t t_113 = (v19 == 3);
switch (t_113) {
case INT64_C(1):
{
t_112 = (0.0f);
break;
}
default: {
t_112 = v25;
break;
}
}
tn_del_alive(v22, 0, 46506442933);
if (__builtin_expect(v22->len == v22->cap, 0)) tn_grow(v22, 4);
((float *)v22->p)[v22->len++] = t_112;
float t_114;
uint8_t t_115 = (v19 == 3);
switch (t_115) {
case INT64_C(1):
{
t_114 = v25;
break;
}
default: {
float t_116;
uint8_t t_117 = (v19 == 1);
switch (t_117) {
case INT64_C(1):
{
t_116 = (0.5f);
break;
}
default: {
t_116 = (0.0f);
break;
}
}
t_114 = t_116;
break;
}
}
tn_del_alive(v22, 0, 46506442934);
if (__builtin_expect(v22->len == v22->cap, 0)) tn_grow(v22, 4);
((float *)v22->p)[v22->len++] = t_114;
{
for (v26 = 0; v26 < 6; v26++) { 
tn_del_alive(v22, 0, 46506442935);
if (__builtin_expect(v22->len == v22->cap, 0)) tn_grow(v22, 4);
((float *)v22->p)[v22->len++] = (0.0f);
}

}

if ((v19 == 4)) {
tn_del_alive(v21, 0, 46506442937);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow(v21, 4);
((int32_t *)v21->p)[v21->len++] = 1;
tn_arr * t_118 = v2->f2;
int32_t t_119; if (__builtin_expect(__builtin_mul_overflow(v18, 4, &t_119), 0)) tn_panic(217, 46506442938, 0, 0);
int32_t t_120; if (__builtin_expect(__builtin_add_overflow(t_119, 2, &t_120), 0)) tn_panic(217, 46506442938, 0, 0);
int64_t t_121 = (int64_t)t_120;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)t_118->len, 0)) tn_panic(1, 46506442938, t_121, t_118->len);
int32_t t_122 = ((int32_t *)t_118->p)[t_121];
int64_t t_123 = (int64_t)t_122;
if (__builtin_expect((uint64_t)t_123 >= (uint64_t)l_78, 0)) tn_panic(1, 46506442938, t_123, l_78);
int32_t t_124 = ((S_post_draw_Picture *)d_78)[t_123].f0;
tn_del_alive(v21, 0, 46506442938);
if (__builtin_expect(v21->len == v21->cap, 0)) tn_grow(v21, 4);
((int32_t *)v21->p)[v21->len++] = t_124;
}
}
tn_arr * t_125 = v2->f2;
int32_t t_126; if (__builtin_expect(__builtin_mul_overflow(v18, 4, &t_126), 0)) tn_panic(217, 46506442941, 0, 0);
int32_t t_127; if (__builtin_expect(__builtin_add_overflow(t_126, 3, &t_127), 0)) tn_panic(217, 46506442941, 0, 0);
int64_t t_128 = (int64_t)t_127;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)t_125->len, 0)) tn_panic(1, 46506442941, t_128, t_125->len);
int32_t t_129 = ((int32_t *)t_125->p)[t_128];
int64_t t_130 = (int64_t)t_129;
if (__builtin_expect((uint64_t)t_130 >= (uint64_t)l_78, 0)) tn_panic(1, 46506442941, t_130, l_78);
S_post_draw_Picture t_131 = ((S_post_draw_Picture *)d_78)[t_130];
int64_t t_132 = (int64_t)v18;
if (__builtin_expect((uint64_t)t_132 >= (uint64_t)l_80, 0)) tn_panic(1, 46506442941, t_132, l_80);
int32_t t_133 = ((int32_t *)d_80)[t_132];
uint8_t t_134 = f_pass_over(v0, t_131, t_133, v22, v21);
}
tn_release(m_81); tn_del_round(dr_82);
 tn_del_out(dr_82);
int32_t t_135 = v2->f5;
int64_t t_136 = (int64_t)t_135;
if (__builtin_expect((uint64_t)t_136 >= (uint64_t)v8->len, 0)) tn_panic(1, 46506442943, t_136, v8->len);
S_post_draw_Picture t_137 = ((S_post_draw_Picture *)v8->p)[t_136];
v27 = t_137;
int32_t t_138 = v27.f0;
int32_t t_139 = v27.f1;
int32_t t_140 = v27.f2;
return ((S_post_compositor_CompositorEnd){ .f0 = t_138, .f1 = t_139, .f2 = t_140, .f3 = 0, .f4 = 0 });
}
static inline int32_t f_format_of(S_post_draw_Drawing * v0) {
int32_t t_1;
uint8_t t_2 = v0->f4;
uint8_t t_3 = t_2;
switch (t_3) {
case INT64_C(1):
{
t_1 = 12;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline S_post_draw_Picture f_target_post_draw(S_post_draw_Drawing * v0, int32_t v1, int32_t v2, int32_t v3) {
int32_t v4;
S_post_store_Store * t_1 = v0->f0;
int64_t t_2 = v0->f1;
int32_t t_3 = f_format_of(v0);
static const struct { int32_t len; char d[14]; } s_4 = { 13, { 112,111,115,116,102,120,32,116,97,114,103,101,116,0 } };
int32_t t_5 = f_target_post_store(t_1, t_2, v1, v2, v3, t_3, 1, ((tn_str *)&s_4));
v4 = t_5;
S_post_store_Store * t_6 = v0->f0;
tn_arr * t_7 = t_6->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_8), 0)) tn_panic(217, 37547409436, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 37547409436, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
if (__builtin_expect((int32_t)t_10 != t_10, 0)) tn_panic(17, 37547409436, t_10, 4);
int32_t t_11 = 1 > v2 ? 1 : v2;
int32_t t_12 = 1 > v3 ? 1 : v3;
return ((S_post_draw_Picture){ .f0 = ((int32_t)t_10), .f1 = t_11, .f2 = t_12 });
}
static void f__open_post_draw(S_post_draw_Drawing * v0, S_post_draw_Picture v1, int32_t v2, int32_t v3) {
S_gpu_draw_PassDesc * v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = v1.f0;
S_gpu_draw_PassDesc * t_3 = f_pass_desc(t_2, v2);
v4 = t_3;
v4->f4 = (0.0f);
v4->f5 = (0.0f);
v4->f6 = (0.0f);
S_post_store_Store * t_4 = v0->f0;
S_gpu_Gpu * t_5 = t_4->f0;
f_begin_pass(t_5, v4);
int32_t t_6 = v1.f1;
int32_t t_7 = v1.f2;
f__ready_post_draw(v0, t_6, t_7, v3);
tn_release(mark); tn_del_out(dr_1);
}
static void f__ready_post_draw(S_post_draw_Drawing * v0, int32_t v1, int32_t v2, int32_t v3) {
S_post_store_Store * t_1 = v0->f0;
S_gpu_Gpu * t_2 = t_1->f0;
f_viewport(t_2, 0, 0, v1, v2);
S_post_store_Store * t_3 = v0->f0;
S_gpu_Gpu * t_4 = t_3->f0;
f_set_pipeline(t_4, v3);
S_post_store_Store * t_5 = v0->f0;
S_gpu_Gpu * t_6 = t_5->f0;
int32_t t_7 = v0->f3;
f_set_vertices(t_6, t_7, INT64_C(0));
}
static inline uint8_t f_pass_over(S_post_draw_Drawing * v0, S_post_draw_Picture v1, int32_t v2, tn_arr * v3, tn_arr * v4) {
int32_t v5;
int32_t t_1 = v1.f0;
uint8_t t_2 = (t_1 == 0);
if (!t_2) {
t_2 = (v2 == 0);
}
if (t_2) {
return 0;
}
S_post_store_Store * t_3 = v0->f0;
int64_t t_4 = v0->f1;
int32_t t_5 = v1.f1;
int32_t t_6 = v1.f2;
int32_t t_7 = f_depth_post_store(t_3, t_4, t_5, t_6, 1);
f__open_post_draw(v0, v1, t_7, v2);
S_post_store_Store * t_8 = v0->f0;
S_gpu_Gpu * t_9 = t_8->f0;
f_set_floats(t_9, 0, v3);
int32_t t_10 = v4->len;
int32_t t_11 = (t_10 / 2);
int64_t l_12 = v4->len; void *d_12 = (void *)v4->p;
int64_t t_13 = INT64_C(0) * 2;
int64_t t_14 = INT64_C(0) * 2;
int64_t t_15 = 1;
int64_t t_16 = t_14 + t_15;
if (__builtin_expect_with_probability(tn_fits(t_13, (int64_t)(0) * 2, ((int64_t)(t_11) - 1) * 2 + 1, l_12) && tn_fits(t_16, (int64_t)(0) * 2, ((int64_t)(t_11) - 1) * 2 + 1, l_12), 1, 1.0)) {
for (v5 = 0; v5 < t_11; v5++) { 
S_post_store_Store * t_17 = v0->f0;
S_gpu_Gpu * t_18 = t_17->f0;
int32_t t_19 = ((int32_t *)d_12)[((int64_t)2 * (int64_t)v5)];
int32_t t_20 = ((int32_t *)d_12)[(((int64_t)2 * (int64_t)v5) + (int64_t)1)];
f_set_texture(t_18, t_19, t_20);
}
} else {
for (v5 = 0; v5 < t_11; v5++) { 
S_post_store_Store * t_21 = v0->f0;
S_gpu_Gpu * t_22 = t_21->f0;
int64_t t_23 = ((int64_t)2 * (int64_t)v5);
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)l_12, 0)) tn_panic(1, 37547409460, t_23, l_12);
int32_t t_24 = ((int32_t *)d_12)[t_23];
int64_t t_25 = (((int64_t)2 * (int64_t)v5) + (int64_t)1);
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)l_12, 0)) tn_panic(1, 37547409460, t_25, l_12);
int32_t t_26 = ((int32_t *)d_12)[t_25];
f_set_texture(t_22, t_24, t_26);
}

}

S_post_store_Store * t_27 = v0->f0;
S_gpu_Gpu * t_28 = t_27->f0;
f_draw_gpu_draw(t_28, INT64_C(3), INT64_C(0));
S_post_store_Store * t_29 = v0->f0;
S_gpu_Gpu * t_30 = t_29->f0;
f_end_pass(t_30);
int32_t t_31 = v0->f5;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(t_31, 1, &t_32), 0)) tn_panic(217, 37547409463, 0, 0);
v0->f5 = t_32;
return 1;
}
static void f__step_numbers(S_post_draw_Drawing * v0, tn_arr * v1, int32_t v2, tn_arr * v3, int32_t v4) {
uint8_t v5;
int32_t v6;
uint8_t t_1 = (v2 == 17);
if (!t_1) {
t_1 = (v2 == 23);
}
uint8_t t_2 = t_1;
if (!t_2) {
t_2 = (v2 == 24);
}
v5 = t_2;
int64_t l_3 = v1->len; void *d_3 = (void *)v1->p;
int64_t l_4 = v3->len; void *d_4 = (void *)v3->p;
int64_t t_5 = v4;
int64_t t_6 = 20;
int64_t t_7 = t_5 * t_6;
int64_t t_8 = INT64_C(0) + t_7;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 20, l_3) && t_7 == (int32_t)t_7 && tn_fits_int(t_8, 0, 20) && tn_fits(t_8, 0, 20, l_4), 1, 1.0)) {
for (v6 = 0; v6 < 20; v6++) { 
int64_t t_9 = (int64_t)v6;
float t_10 = ((float *)d_4)[(((int64_t)v4 * (int64_t)20) + (int64_t)v6)];
((float *)d_3)[t_9] = t_10;
}
} else {
for (v6 = 0; v6 < 20; v6++) { 
int64_t t_11 = (int64_t)v6;
int32_t t_12; if (__builtin_expect(__builtin_mul_overflow(v4, 20, &t_12), 0)) tn_panic(217, 37547409473, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(t_12, v6, &t_13), 0)) tn_panic(217, 37547409473, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409473, t_14, l_4);
float t_15 = ((float *)d_4)[t_14];
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)l_3, 0)) tn_panic(1, 37547409473, t_11, l_3);
((float *)d_3)[t_11] = t_15;
}

}

S_post_store_Store * t_16 = v0->f0;
S_gpu_Gpu * t_17 = t_16->f0;
void * t_18 = t_17->f0;
int64_t t_19;
uint8_t t_20 = v5;
switch (t_20) {
case INT64_C(1):
{
t_19 = INT64_C(56);
break;
}
default: {
int64_t t_21;
uint8_t t_22 = (v2 == 8);
switch (t_22) {
case INT64_C(1):
{
t_21 = INT64_C(20);
break;
}
default: {
t_21 = INT64_C(12);
break;
}
}
t_19 = t_21;
break;
}
}
int64_t t_23 = f_float_uniforms(t_18, 95, 0, v1, (INT64_C(4) * t_19));
}
static inline uint8_t f__is_down(int32_t v0) {
uint8_t t_1 = (v0 >= 10);
if (t_1) {
t_1 = (v0 < 20);
}
return t_1;
}
static inline int32_t f_run_steps(S_post_draw_Drawing * v0, S_post_draw_Picture v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6) {
tn_arr * v7;
int32_t v8;
int32_t v9;
S_post_draw_Picture v10;
int32_t v11;
int32_t v12;
tn_arr * t_1 = tn_arr_fill(56, &(float){ (0.0f) }, 4, 37547409481);
v7 = t_1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v4, v5, &t_2), 0)) tn_panic(217, 37547409482, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
{
for (v8 = v4; v8 < t_3; v8++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v8, 6, &t_5), 0)) tn_panic(217, 37547409483, 0, 0);
v9 = t_5;
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v9, 1, &t_6), 0)) tn_panic(217, 37547409484, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409484, t_7, l_4);
int32_t t_8 = ((int32_t *)d_4)[t_7];
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v9, 2, &t_9), 0)) tn_panic(217, 37547409484, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409484, t_10, l_4);
int32_t t_11 = ((int32_t *)d_4)[t_10];
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v9, 3, &t_12), 0)) tn_panic(217, 37547409484, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409484, t_13, l_4);
int32_t t_14 = ((int32_t *)d_4)[t_13];
S_post_draw_Picture t_15 = f_target_post_draw(v0, t_8, t_11, t_14);
v10 = t_15;
S_post_store_Store * t_16 = v0->f0;
int64_t t_17 = v0->f1;
int32_t t_18 = v10.f1;
int32_t t_19 = v10.f2;
int32_t t_20 = f_depth_post_store(t_16, t_17, t_18, t_19, 1);
v11 = t_20;
tn_arr * t_21 = v0->f2;
int64_t t_22 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_22 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409486, t_22, l_4);
int32_t t_23 = ((int32_t *)d_4)[t_22];
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_21->len, 0)) tn_panic(1, 37547409486, t_24, t_21->len);
int32_t t_25 = ((int32_t *)t_21->p)[t_24];
v12 = t_25;
int32_t t_26 = v10.f0;
uint8_t t_27 = (t_26 == 0);
if (!t_27) {
t_27 = (v12 == 0);
}
if (t_27) {
continue;
}
f__open_post_draw(v0, v10, v11, v12);
int64_t t_28 = (int64_t)v9;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409489, t_28, l_4);
int32_t t_29 = ((int32_t *)d_4)[t_28];
f__step_numbers(v0, v7, t_29, v3, v8);
S_post_store_Store * t_30 = v0->f0;
S_gpu_Gpu * t_31 = t_30->f0;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v9, 4, &t_32), 0)) tn_panic(217, 37547409490, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409490, t_33, l_4);
int32_t t_34 = ((int32_t *)d_4)[t_33];
int32_t t_35 = f__have_post_draw(v0, v1, t_34);
f_set_texture(t_31, 0, t_35);
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_36), 0)) tn_panic(217, 37547409491, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409491, t_37, l_4);
int32_t t_38 = ((int32_t *)d_4)[t_37];
if ((t_38 != (-2))) {
S_post_store_Store * t_39 = v0->f0;
S_gpu_Gpu * t_40 = t_39->f0;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v9, 5, &t_41), 0)) tn_panic(217, 37547409491, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)l_4, 0)) tn_panic(1, 37547409491, t_42, l_4);
int32_t t_43 = ((int32_t *)d_4)[t_42];
int32_t t_44 = f__have_post_draw(v0, v1, t_43);
f_set_texture(t_40, 1, t_44);
}
S_post_store_Store * t_45 = v0->f0;
S_gpu_Gpu * t_46 = t_45->f0;
f_draw_gpu_draw(t_46, INT64_C(3), INT64_C(0));
S_post_store_Store * t_47 = v0->f0;
S_gpu_Gpu * t_48 = t_47->f0;
f_end_pass(t_48);
int32_t t_49 = v0->f5;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(t_49, 1, &t_50), 0)) tn_panic(217, 37547409494, 0, 0);
v0->f5 = t_50;
}

}

int32_t t_51 = f__have_post_draw(v0, v1, v6);
return t_51;
}
static inline int32_t f__have_post_draw(S_post_draw_Drawing * v0, S_post_draw_Picture v1, int32_t v2) {
int32_t t_1;
uint8_t t_2 = (v2 == (-1));
switch (t_2) {
case INT64_C(1):
{
int32_t t_3 = v1.f0;
t_1 = t_3;
break;
}
default: {
S_post_store_Store * t_4 = v0->f0;
int64_t t_5 = v0->f1;
int32_t t_6 = f_texture_of(t_4, t_5, v2);
t_1 = t_6;
break;
}
}
return t_1;
}
static S_post_draw_StepGraph * f_step_graph(S_post_draw_Picture v0, int32_t v1, tn_arr * v2, int32_t v3, int32_t v4, int32_t v5, uint8_t v6) {
S_frame_graph_FrameGraph * v7;
S_post_draw_StepGraph * v8;
tn_map * v9;
int32_t v10;
int32_t v11;
int32_t v12;
int32_t v13;
int32_t v14;
int32_t v15;
tn_arr * v16;
S_frame_graph_FrameGraph * t_1 = f_graph_frame_graph();
v7 = t_1;
tn_arr * t_2 = tn_del_arr_new(0, 0, 4, 4623, 37547409510);
S_post_draw_StepGraph * t_3 = tn_alloc(sizeof(S_post_draw_StepGraph));
t_3->f0 = v7;
t_3->f1 = t_2;
t_3->f2 = 0;
v8 = t_3;
tn_map * t_4 = tn_map_new(0);
v9 = t_4;
static const struct { int32_t len; char d[7]; } s_5 = { 6, { 115,111,117,114,99,101,0 } };
int32_t t_6 = v0.f1;
int32_t t_7 = v0.f2;
int32_t t_8 = f_add_picture(v7, ((tn_str *)&s_5), v1, t_6, t_7, (1 | 4));
*(int32_t *)tn_map_put(v9, (int64_t)(-1), 0) = t_8;
int32_t t_9 = v4;
tn_side sv0; tn_side_enter(&sv0);
char *m_10 = tn_mark();
int64_t dr_11 = tn_del_in();
{
for (v10 = 0; v10 < t_9; v10++) { tn_release(m_10); tn_del_round(dr_11);
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v3, v10, &t_12), 0)) tn_panic(217, 37547409514, 0, 0);
int32_t t_13; if (__builtin_expect(__builtin_mul_overflow(t_12, 6, &t_13), 0)) tn_panic(217, 37547409514, 0, 0);
v11 = t_13;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v11, 4, &t_14), 0)) tn_panic(217, 37547409515, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409515, t_15, v2->len);
int32_t t_16 = ((int32_t *)v2->p)[t_15];
int32_t t_17 = *(int32_t *)tn_map_at(v9, (int64_t)t_16, 0, 37547409515);
v12 = t_17;
int32_t t_18;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_19), 0)) tn_panic(217, 37547409516, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409516, t_20, v2->len);
int32_t t_21 = ((int32_t *)v2->p)[t_20];
uint8_t t_22 = (t_21 == (-2));
switch (t_22) {
case INT64_C(1):
{
t_18 = (-1);
break;
}
default: {
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v11, 5, &t_23), 0)) tn_panic(217, 37547409516, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409516, t_24, v2->len);
int32_t t_25 = ((int32_t *)v2->p)[t_24];
int32_t t_26 = *(int32_t *)tn_map_at(v9, (int64_t)t_25, 0, 37547409516);
t_18 = t_26;
break;
}
}
v13 = t_18;
int32_t t_27;
uint8_t t_28 = v6;
if (t_28) {
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_29), 0)) tn_panic(217, 37547409517, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409517, t_30, v2->len);
int32_t t_31 = ((int32_t *)v2->p)[t_30];
uint8_t t_32 = f__is_down(t_31);
t_28 = t_32;
}
uint8_t t_33 = t_28;
switch (t_33) {
case INT64_C(1):
{
t_27 = 0;
break;
}
default: {
t_27 = 1;
break;
}
}
v14 = (4 | t_27);
static const struct { int32_t len; char d[6]; } s_34 = { 5, { 115,116,101,112,45,0 } };
_Alignas(8) char b_35[72];
tn_str * t_36 = tn_str_int_at(b_35, v10);
static const struct { int32_t len; char d[8]; } s_37 = { 7, { 45,111,117,116,112,117,116,0 } };
tn_str * t_38 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_34), t_36, ((tn_str *)&s_37) }, 3);
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v11, 2, &t_39), 0)) tn_panic(217, 37547409518, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409518, t_40, v2->len);
int32_t t_41 = ((int32_t *)v2->p)[t_40];
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v11, 3, &t_42), 0)) tn_panic(217, 37547409518, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409518, t_43, v2->len);
int32_t t_44 = ((int32_t *)v2->p)[t_43];
tn_ks = &sv0; tn_ksd = 0;
int32_t t_45 = f_add_picture(v7, t_38, v1, t_41, t_44, v14);
v15 = t_45;
int32_t t_46; if (__builtin_expect(__builtin_add_overflow(v11, 1, &t_46), 0)) tn_panic(217, 37547409519, 0, 0);
int64_t t_47 = (int64_t)t_46;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409519, t_47, v2->len);
int32_t t_48 = ((int32_t *)v2->p)[t_47];
*(int32_t *)tn_map_put_in(v9, (int64_t)t_48, 0, &sv0) = v15;
tn_arr * t_49 = v8->f1;
tn_del_alive(t_49, 0, 37547409520);
if (__builtin_expect(t_49->len == t_49->cap, 0)) tn_grow_in(t_49, 4, &sv0);
((int32_t *)t_49->p)[t_49->len++] = v12;
tn_arr * t_50 = v8->f1;
tn_del_alive(t_50, 0, 37547409521);
if (__builtin_expect(t_50->len == t_50->cap, 0)) tn_grow_in(t_50, 4, &sv0);
((int32_t *)t_50->p)[t_50->len++] = v13;
tn_arr * t_51 = v8->f1;
tn_del_alive(t_51, 0, 37547409522);
if (__builtin_expect(t_51->len == t_51->cap, 0)) tn_grow_in(t_51, 4, &sv0);
((int32_t *)t_51->p)[t_51->len++] = v15;
tn_arr * t_52 = tn_del_arr_new(0, 1, 4, 4623, 37547409523);
((int32_t *)t_52->p)[0] = v12;
v16 = t_52;
if ((v13 >= 0)) {
tn_del_alive(v16, 0, 37547409524);
if (__builtin_expect(v16->len == v16->cap, 0)) tn_grow(v16, 4);
((int32_t *)v16->p)[v16->len++] = v13;
}
static const struct { int32_t len; char d[6]; } s_53 = { 5, { 115,116,101,112,45,0 } };
_Alignas(8) char b_54[72];
tn_str * t_55 = tn_str_int_at(b_54, v10);
tn_str * t_56 = tn_concat(((tn_str *)&s_53), t_55);
tn_arr * t_57 = tn_del_arr_new(0, 1, 4, 4623, 37547409525);
((int32_t *)t_57->p)[0] = v15;
tn_arr * t_58 = tn_del_arr_new(0, 0, 4, 4623, 37547409525);
tn_ks = &sv0; tn_ksd = 0;
int32_t t_59 = f_add_pass(v7, t_56, 0, v16, t_57, t_58);
}
tn_release(m_10); tn_del_round(dr_11);
}
tn_side_exit(&sv0); tn_del_out(dr_11);
int32_t t_60 = *(int32_t *)tn_map_at(v9, (int64_t)v5, 0, 37547409527);
v8->f2 = t_60;
return v8;
}
static inline int32_t f_run_step_graph(S_post_draw_Drawing * v0, S_post_draw_Picture v1, tn_arr * v2, tn_arr * v3, int32_t v4, int32_t v5, int32_t v6, uint8_t v7) {
int32_t v8;
S_post_draw_StepGraph * v9;
tn_enum * v10;
uint8_t v11;
tn_arr * v12;
tn_arr * v13;
tn_str * v14;
S_frame_plan_FramePlan * v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
tn_arr * v20;
int32_t v21;
int32_t v22;
tn_arr * v23;
S_frame_graph_Ran * v24;
int32_t t_1;
uint8_t t_2 = v0->f4;
uint8_t t_3 = t_2;
switch (t_3) {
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
v8 = t_1;
S_post_draw_StepGraph * t_4;
int32_t t_5 = v1.f0;
uint8_t t_6 = (t_5 != 0);
switch (t_6) {
case INT64_C(1):
{
S_post_draw_StepGraph * t_7 = f_step_graph(v1, v8, v2, v4, v5, v6, v7);
t_4 = t_7;
break;
}
default: {
S_frame_graph_FrameGraph * t_8 = f_graph_frame_graph();
tn_arr * t_9 = tn_del_arr_new(0, 0, 4, 4623, 37547409534);
S_post_draw_StepGraph * t_10 = tn_alloc(sizeof(S_post_draw_StepGraph));
t_10->f0 = t_8;
t_10->f1 = t_9;
t_10->f2 = 0;
t_4 = t_10;
break;
}
}
v9 = t_4;
S_frame_graph_FrameGraph * t_11 = v9->f0;
tn_enum * t_12 = f_plan_frame_graph(t_11);
v10 = t_12;
int32_t t_13 = v1.f0;
v11 = (t_13 != 0);
S_frame_graph_FrameGraph * t_14 = v9->f0;
tn_arr * t_15 = t_14->f0;
int32_t t_16 = t_15->len;
tn_arr * t_17 = tn_arr_fill(t_16, &(int32_t){ 0 }, 4, 37547409537);
v12 = t_17;
tn_arr * t_18 = tn_del_arr_new(0, 0, 4, 4623, 37547409538);
v13 = t_18;
tn_enum * t_19 = v10;
switch (t_19->tag) {
case INT64_C(1):
{
#if __SIZEOF_POINTER__ == 8
v14 = ((V_93a359bc_131 *)t_19)->f0;
#else
v14 = ((V_ea9277c9_131 *)t_19)->f0;
#endif
v11 = 0;
break;
}
case INT64_C(0):
{
#if __SIZEOF_POINTER__ == 8
v15 = ((V_ebd13450 *)t_19)->f0;
#else
v15 = ((V_09f24735 *)t_19)->f0;
#endif
if (v11) {
int64_t t_20 = (int64_t)0;
int32_t t_21 = v1.f0;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)v12->len, 0)) tn_panic(1, 37547409543, t_20, v12->len);
((int32_t *)v12->p)[t_20] = t_21;
int32_t t_22 = v5;
{
for (v16 = 0; v16 < t_22; v16++) { 
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, v16, &t_23), 0)) tn_panic(217, 37547409545, 0, 0);
int32_t t_24; if (__builtin_expect(__builtin_mul_overflow(t_23, 6, &t_24), 0)) tn_panic(217, 37547409545, 0, 0);
v17 = t_24;
uint8_t t_25 = v7;
if (t_25) {
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v17, 1, &t_26), 0)) tn_panic(217, 37547409546, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409546, t_27, v2->len);
int32_t t_28 = ((int32_t *)v2->p)[t_27];
uint8_t t_29 = f__is_down(t_28);
t_25 = t_29;
}
if ((!t_25)) {
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v17, 1, &t_30), 0)) tn_panic(217, 37547409547, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409547, t_31, v2->len);
int32_t t_32 = ((int32_t *)v2->p)[t_31];
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v17, 2, &t_33), 0)) tn_panic(217, 37547409547, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409547, t_34, v2->len);
int32_t t_35 = ((int32_t *)v2->p)[t_34];
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v17, 3, &t_36), 0)) tn_panic(217, 37547409547, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409547, t_37, v2->len);
int32_t t_38 = ((int32_t *)v2->p)[t_37];
S_post_draw_Picture t_39 = f_target_post_draw(v0, t_32, t_35, t_38);
int32_t t_40 = t_39.f0;
v18 = t_40;
tn_arr * t_41 = v9->f1;
int32_t t_42; if (__builtin_expect(__builtin_mul_overflow(3, v16, &t_42), 0)) tn_panic(217, 37547409548, 0, 0);
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(t_42, 2, &t_43), 0)) tn_panic(217, 37547409548, 0, 0);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_41->len, 0)) tn_panic(1, 37547409548, t_44, t_41->len);
int32_t t_45 = ((int32_t *)t_41->p)[t_44];
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)v12->len, 0)) tn_panic(1, 37547409548, t_46, v12->len);
((int32_t *)v12->p)[t_46] = v18;
uint8_t t_47 = v11;
if (t_47) {
t_47 = (v18 != 0);
}
v11 = t_47;
}
S_post_store_Store * t_48 = v0->f0;
int64_t t_49 = v0->f1;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v17, 2, &t_50), 0)) tn_panic(217, 37547409551, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409551, t_51, v2->len);
int32_t t_52 = ((int32_t *)v2->p)[t_51];
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(v17, 3, &t_53), 0)) tn_panic(217, 37547409551, 0, 0);
int64_t t_54 = (int64_t)t_53;
if (__builtin_expect((uint64_t)t_54 >= (uint64_t)v2->len, 0)) tn_panic(1, 37547409551, t_54, v2->len);
int32_t t_55 = ((int32_t *)v2->p)[t_54];
int32_t t_56 = f_depth_post_store(t_48, t_49, t_52, t_55, 1);
v19 = t_56;
tn_del_alive(v13, 0, 37547409552);
if (__builtin_expect(v13->len == v13->cap, 0)) tn_grow(v13, 4);
((int32_t *)v13->p)[v13->len++] = v19;
uint8_t t_57 = v11;
if (t_57) {
t_57 = (v19 != 0);
}
v11 = t_57;
}

}

}
if (v11) {
tn_arr * t_58 = tn_arr_fill(56, &(float){ (0.0f) }, 4, 37547409557);
v20 = t_58;
S_post_store_Store * t_59 = v0->f0;
int64_t t_60 = v0->f1;
S_frame_graph_FrameGraph * t_61 = v9->f0;
#if __SIZEOF_POINTER__ == 8
void * t_62 = tn_alloc(16);
#else
void * t_62 = tn_alloc(12);
#endif
*(void **)t_62 = (void *)f_run_step_graph_lambda_post_draw;
*(tn_arr * *)((char *)t_62 + 8) = v13;
#if __SIZEOF_POINTER__ == 8
void * t_63 = tn_alloc(52);
#else
void * t_63 = tn_alloc(32);
#endif
*(void **)t_63 = (void *)f_run_step_graph_lambda_post_draw_n;
*(S_post_draw_Drawing * *)((char *)t_63 + 8) = v0;
#if __SIZEOF_POINTER__ == 8
*(S_post_draw_StepGraph * *)((char *)t_63 + 16) = v9;
*(tn_arr * *)((char *)t_63 + 24) = v20;
*(tn_arr * *)((char *)t_63 + 32) = v2;
*(tn_arr * *)((char *)t_63 + 40) = v3;
*(int32_t *)((char *)t_63 + 48) = v4;
#else
*(S_post_draw_StepGraph * *)((char *)t_63 + 12) = v9;
*(tn_arr * *)((char *)t_63 + 16) = v20;
*(tn_arr * *)((char *)t_63 + 20) = v2;
*(tn_arr * *)((char *)t_63 + 24) = v3;
*(int32_t *)((char *)t_63 + 28) = v4;
#endif
S_frame_graph_Ran * t_64 = f_run_plan(t_59, t_60, t_61, v15, v12, 1, t_62, t_63);
v24 = t_64;
int32_t t_65 = v0->f5;
int32_t t_66 = v24->f1;
int32_t t_67; if (__builtin_expect(__builtin_add_overflow(t_65, t_66, &t_67), 0)) tn_panic(217, 37547409559, 0, 0);
v0->f5 = t_67;
tn_str * t_68 = v24->f0;
static const struct { int32_t len; char d[1]; } s_69 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_68, ((tn_str *)&s_69)))) {
tn_arr * t_70 = v24->f2;
int32_t t_71 = v9->f2;
int64_t t_72 = (int64_t)t_71;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_70->len, 0)) tn_panic(1, 37547409560, t_72, t_70->len);
int32_t t_73 = ((int32_t *)t_70->p)[t_72];
return t_73;
}
tn_str * t_74 = v0->f6;
static const struct { int32_t len; char d[1]; } s_75 = { 0, { 0 } };
if (((uint8_t)tn_streq(t_74, ((tn_str *)&s_75)))) {
tn_str * t_76 = v24->f0;
v0->f6 = t_76;
}
int32_t t_77 = v24->f1;
if ((t_77 > 0)) {
return 0;
}
}
break;
}
default: __builtin_unreachable();
}
int32_t t_78 = f_run_steps(v0, v1, v2, v3, v4, v5, v6);
return t_78;
}
static inline uint8_t f__graph_step(S_post_draw_Drawing * v0, S_post_draw_StepGraph * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4, int32_t v5, int32_t v6, tn_arr * v7) {
int32_t v8;
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v5, v6, &t_1), 0)) tn_panic(217, 37547409570, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_mul_overflow(t_1, 6, &t_2), 0)) tn_panic(217, 37547409570, 0, 0);
v8 = t_2;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v8, 2, &t_3), 0)) tn_panic(217, 37547409571, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)v3->len, 0)) tn_panic(1, 37547409571, t_4, v3->len);
int32_t t_5 = ((int32_t *)v3->p)[t_4];
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(v8, 3, &t_6), 0)) tn_panic(217, 37547409571, 0, 0);
int64_t t_7 = (int64_t)t_6;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)v3->len, 0)) tn_panic(1, 37547409571, t_7, v3->len);
int32_t t_8 = ((int32_t *)v3->p)[t_7];
tn_arr * t_9 = v0->f2;
int64_t t_10 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v3->len, 0)) tn_panic(1, 37547409571, t_10, v3->len);
int32_t t_11 = ((int32_t *)v3->p)[t_10];
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_9->len, 0)) tn_panic(1, 37547409571, t_12, t_9->len);
int32_t t_13 = ((int32_t *)t_9->p)[t_12];
f__ready_post_draw(v0, t_5, t_8, t_13);
int64_t t_14 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 37547409572, t_14, v3->len);
int32_t t_15 = ((int32_t *)v3->p)[t_14];
int32_t t_16; if (__builtin_expect(__builtin_add_overflow(v5, v6, &t_16), 0)) tn_panic(217, 37547409572, 0, 0);
f__step_numbers(v0, v2, t_15, v4, t_16);
S_post_store_Store * t_17 = v0->f0;
S_gpu_Gpu * t_18 = t_17->f0;
tn_arr * t_19 = v1->f1;
int32_t t_20; if (__builtin_expect(__builtin_mul_overflow(3, v6, &t_20), 0)) tn_panic(217, 37547409573, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 37547409573, t_21, t_19->len);
int32_t t_22 = ((int32_t *)t_19->p)[t_21];
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)v7->len, 0)) tn_panic(1, 37547409573, t_23, v7->len);
int32_t t_24 = ((int32_t *)v7->p)[t_23];
f_set_texture(t_18, 0, t_24);
tn_arr * t_25 = v1->f1;
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(3, v6, &t_26), 0)) tn_panic(217, 37547409574, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 37547409574, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_25->len, 0)) tn_panic(1, 37547409574, t_28, t_25->len);
int32_t t_29 = ((int32_t *)t_25->p)[t_28];
if ((t_29 >= 0)) {
S_post_store_Store * t_30 = v0->f0;
S_gpu_Gpu * t_31 = t_30->f0;
tn_arr * t_32 = v1->f1;
int32_t t_33; if (__builtin_expect(__builtin_mul_overflow(3, v6, &t_33), 0)) tn_panic(217, 37547409574, 0, 0);
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, 1, &t_34), 0)) tn_panic(217, 37547409574, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_32->len, 0)) tn_panic(1, 37547409574, t_35, t_32->len);
int32_t t_36 = ((int32_t *)t_32->p)[t_35];
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)v7->len, 0)) tn_panic(1, 37547409574, t_37, v7->len);
int32_t t_38 = ((int32_t *)v7->p)[t_37];
f_set_texture(t_31, 1, t_38);
}
S_post_store_Store * t_39 = v0->f0;
S_gpu_Gpu * t_40 = t_39->f0;
f_draw_gpu_draw(t_40, INT64_C(3), INT64_C(0));
return 1;
}
static inline int32_t f__end_post_store(S_post_store_Store * v0) {
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352243, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352243, t_3, 4);
int32_t t_4; if (__builtin_expect(__builtin_mul_overflow(((int32_t)t_3), 9, &t_4), 0)) tn_panic(217, 6073352243, 0, 0);
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(4, t_4, &t_5), 0)) tn_panic(217, 6073352243, 0, 0);
return t_5;
}
static inline int32_t f_add_post_store(S_post_store_Store * v0, int64_t v1, int64_t v2, int32_t v3, int32_t v4, int32_t v5, int32_t v6, int64_t v7, int64_t v8, int64_t v9) {
int32_t v10;
int32_t t_1 = f__end_post_store(v0);
v10 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = ((int64_t)v10 + (int64_t)0);
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 6073352247, t_3, t_2->len);
((int64_t *)t_2->p)[t_3] = v1;
tn_arr * t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v10, 1, &t_5), 0)) tn_panic(217, 6073352248, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 6073352248, t_6, t_4->len);
((int64_t *)t_4->p)[t_6] = v2;
tn_arr * t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_8), 0)) tn_panic(217, 6073352249, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352249, t_9, t_7->len);
((int64_t *)t_7->p)[t_9] = ((int64_t)v3);
tn_arr * t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_11), 0)) tn_panic(217, 6073352250, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 6073352250, t_12, t_10->len);
((int64_t *)t_10->p)[t_12] = ((int64_t)v4);
tn_arr * t_13 = v0->f1;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v10, 4, &t_14), 0)) tn_panic(217, 6073352251, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 6073352251, t_15, t_13->len);
((int64_t *)t_13->p)[t_15] = ((int64_t)v5);
tn_arr * t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v10, 5, &t_17), 0)) tn_panic(217, 6073352252, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352252, t_18, t_16->len);
((int64_t *)t_16->p)[t_18] = ((int64_t)v6);
tn_arr * t_19 = v0->f1;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v10, 6, &t_20), 0)) tn_panic(217, 6073352253, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 6073352253, t_21, t_19->len);
((int64_t *)t_19->p)[t_21] = v7;
tn_arr * t_22 = v0->f1;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v10, 7, &t_23), 0)) tn_panic(217, 6073352254, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_22->len, 0)) tn_panic(1, 6073352254, t_24, t_22->len);
((int64_t *)t_22->p)[t_24] = v8;
tn_arr * t_25 = v0->f1;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v10, 8, &t_26), 0)) tn_panic(217, 6073352255, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 6073352255, t_27, t_25->len);
((int64_t *)t_25->p)[t_27] = v9;
tn_arr * t_28 = v0->f1;
int64_t t_29 = (int64_t)0;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)t_28->len, 0)) tn_panic(1, 6073352256, t_29, t_28->len);
int64_t t_30 = ((int64_t *)t_28->p)[t_29];
((int64_t *)t_28->p)[t_29] = (t_30 + INT64_C(1));
return v10;
}
static void f__sweep_post_store(S_post_store_Store * v0) {
int32_t v1;
int32_t v2;
int32_t v3;
int32_t v4;
v1 = 4;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352263, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352263, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v2 = 0; v2 < t_4; v2++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v2, 9, &t_5), 0)) tn_panic(217, 6073352264, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352264, 0, 0);
v3 = t_6;
tn_arr * t_7 = v0->f1;
int64_t t_8 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352265, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 < INT64_C(0))) {
continue;
}
if ((v1 != v3)) {
int64_t t_10 = v1;
int64_t t_11 = INT64_C(0) + t_10;
tn_arr *r_12 = v0->f1; int64_t l_12 = r_12 ? r_12->len : 0; void *d_12 = r_12 ? r_12->p : 0;
int64_t t_13 = v3;
int64_t t_14 = INT64_C(0) + t_13;
tn_arr *r_15 = v0->f1; int64_t l_15 = r_15 ? r_15->len : 0; void *d_15 = r_15 ? r_15->p : 0;
if (__builtin_expect_with_probability(tn_fits_int(t_11, 0, 9) && tn_fits(t_11, 0, 9, l_12) && tn_fits_int(t_14, 0, 9) && tn_fits(t_14, 0, 9, l_15), 1, 1.0)) {
for (v4 = 0; v4 < 9; v4++) { 
int64_t t_16 = ((int64_t)v1 + (int64_t)v4);
int64_t t_17 = ((int64_t *)d_15)[((int64_t)v3 + (int64_t)v4)];
((int64_t *)d_12)[t_16] = t_17;
}
} else {
for (v4 = 0; v4 < 9; v4++) { 
tn_arr * t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v1, v4, &t_19), 0)) tn_panic(217, 6073352266, 0, 0);
int64_t t_20 = (int64_t)t_19;
tn_arr * t_21 = v0->f1;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, v4, &t_22), 0)) tn_panic(217, 6073352266, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 6073352266, t_23, t_21->len);
int64_t t_24 = ((int64_t *)t_21->p)[t_23];
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_18->len, 0)) tn_panic(1, 6073352266, t_20, t_18->len);
((int64_t *)t_18->p)[t_20] = t_24;
}

}

}
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v1, 9, &t_25), 0)) tn_panic(217, 6073352267, 0, 0);
v1 = t_25;
}

}

tn_arr * t_26 = v0->f1;
int64_t t_27 = (int64_t)0;
int64_t t_28 = (((int64_t)v1) - INT64_C(4));
int64_t t_29 = INT64_C(9);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 6073352269, t_27, t_26->len);
((int64_t *)t_26->p)[t_27] = (t_28 / t_29);
}
static void f__destroy_post_store(S_post_store_Store * v0, int32_t v1) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_2), 0)) tn_panic(217, 6073352273, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352273, t_3, t_1->len);
int64_t t_4 = ((int64_t *)t_1->p)[t_3];
if ((t_4 != INT64_C(0))) {
S_gpu_Gpu * t_5 = v0->f0;
tn_arr * t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_7), 0)) tn_panic(217, 6073352273, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 6073352273, t_8, t_6->len);
int64_t t_9 = ((int64_t *)t_6->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 6073352273, t_9, 4);
f_destroy_texture(t_5, ((int32_t)t_9));
}
tn_arr * t_10 = v0->f1;
int64_t t_11 = ((int64_t)v1 + (int64_t)0);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 6073352274, t_11, t_10->len);
((int64_t *)t_10->p)[t_11] = INT64_C(-1);
}
static inline int32_t f_find_key(S_post_store_Store * v0, int64_t v1, int64_t v2) {
int32_t v3;
int32_t v4;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352278, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352278, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v3 = 0; v3 < t_4; v3++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 9, &t_5), 0)) tn_panic(217, 6073352279, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352279, 0, 0);
v4 = t_6;
tn_arr * t_7 = v0->f1;
int64_t t_8 = ((int64_t)v4 + (int64_t)0);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352280, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
uint8_t t_10 = (t_9 == v1);
if (t_10) {
tn_arr * t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_12), 0)) tn_panic(217, 6073352280, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 6073352280, t_13, t_11->len);
int64_t t_14 = ((int64_t *)t_11->p)[t_13];
t_10 = (t_14 == v2);
}
if (t_10) {
return v4;
}
}

}

return (-1);
}
static void f_wait_for(S_post_store_Store * v0, int32_t v1, int64_t v2) {
if ((v1 != 0)) {
S_gpu_Gpu * t_1 = v0->f0;
int64_t t_2 = f_fence_gpu(t_1);
int32_t t_3 = f_add_post_store(v0, INT64_C(0), INT64_C(-4), v1, 0, 0, 0, t_2, v2, INT64_C(0));
}
}
static void f__destroy_size(S_post_store_Store * v0, int64_t v1) {
int32_t v2;
int32_t v3;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352291, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352291, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v2 = 0; v2 < t_4; v2++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v2, 9, &t_5), 0)) tn_panic(217, 6073352292, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352292, 0, 0);
v3 = t_6;
tn_arr * t_7 = v0->f1;
int64_t t_8 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352293, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 == v1)) {
f__destroy_post_store(v0, v3);
}
}

}

}
static void f_collect_post_store(S_post_store_Store * v0, int64_t v1) {
uint8_t v2;
int32_t v3;
int32_t v4;
int64_t v5;
int64_t v6;
if ((v1 == INT64_C(0))) {
return;
}
v2 = 0;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352300, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352300, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v3 = 0; v3 < t_4; v3++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 9, &t_5), 0)) tn_panic(217, 6073352301, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352301, 0, 0);
v4 = t_6;
tn_arr * t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_8), 0)) tn_panic(217, 6073352302, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352302, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
v5 = t_10;
tn_arr * t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_12), 0)) tn_panic(217, 6073352303, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 6073352303, t_13, t_11->len);
int64_t t_14 = ((int64_t *)t_11->p)[t_13];
v6 = t_14;
tn_arr * t_15 = v0->f1;
int64_t t_16 = ((int64_t)v4 + (int64_t)0);
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_15->len, 0)) tn_panic(1, 6073352304, t_16, t_15->len);
int64_t t_17 = ((int64_t *)t_15->p)[t_16];
uint8_t t_18 = (t_17 < INT64_C(0));
if (!t_18) {
t_18 = (v6 == INT64_C(0));
}
uint8_t t_19 = t_18;
if (!t_19) {
t_19 = (v6 > v1);
}
uint8_t t_20 = t_19;
if (!t_20) {
uint8_t t_21 = (v5 == INT64_C(-4));
if (!t_21) {
uint8_t t_22 = (v5 == INT64_C(-5));
if (t_22) {
tn_arr * t_23 = v0->f1;
int32_t t_24; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_24), 0)) tn_panic(217, 6073352304, 0, 0);
int64_t t_25 = (int64_t)t_24;
if (__builtin_expect((uint64_t)t_25 >= (uint64_t)t_23->len, 0)) tn_panic(1, 6073352304, t_25, t_23->len);
int64_t t_26 = ((int64_t *)t_23->p)[t_25];
t_22 = (t_26 == INT64_C(1));
}
t_21 = t_22;
}
t_20 = (!t_21);
}
if (t_20) {
continue;
}
if ((v5 == INT64_C(-4))) {
f__destroy_post_store(v0, v4);
} else {
tn_arr * t_27 = v0->f1;
int64_t t_28 = ((int64_t)v4 + (int64_t)0);
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_27->len, 0)) tn_panic(1, 6073352305, t_28, t_27->len);
int64_t t_29 = ((int64_t *)t_27->p)[t_28];
f__destroy_size(v0, t_29);
}
v2 = 1;
}

}

if (v2) {
f__sweep_post_store(v0);
}
}
static void f_release_post_store(S_post_store_Store * v0, uint8_t v1) {
int32_t v2;
int32_t v3;
int64_t v4;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352313, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352313, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v2 = 0; v2 < t_4; v2++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v2, 9, &t_5), 0)) tn_panic(217, 6073352314, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352314, 0, 0);
v3 = t_6;
tn_arr * t_7 = v0->f1;
int64_t t_8 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352315, t_8, t_7->len);
int64_t t_9 = ((int64_t *)t_7->p)[t_8];
if ((t_9 < INT64_C(0))) {
continue;
}
tn_arr * t_10 = v0->f1;
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_11), 0)) tn_panic(217, 6073352316, 0, 0);
int64_t t_12 = (int64_t)t_11;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)t_10->len, 0)) tn_panic(1, 6073352316, t_12, t_10->len);
int64_t t_13 = ((int64_t *)t_10->p)[t_12];
v4 = t_13;
uint8_t t_14 = v1;
if (!t_14) {
t_14 = (v4 == INT64_C(-4));
}
if (t_14) {
f__destroy_post_store(v0, v3);
} else {
uint8_t t_15 = (v4 == INT64_C(-5));
if (t_15) {
tn_arr * t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 7, &t_17), 0)) tn_panic(217, 6073352317, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352317, t_18, t_16->len);
int64_t t_19 = ((int64_t *)t_16->p)[t_18];
t_15 = (t_19 == INT64_C(1));
}
if (t_15) {
tn_arr * t_20 = v0->f1;
int64_t t_21 = ((int64_t)v3 + (int64_t)0);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 6073352317, t_21, t_20->len);
int64_t t_22 = ((int64_t *)t_20->p)[t_21];
f__destroy_size(v0, t_22);
}
}
}

}

f__sweep_post_store(v0);
}
static void f__retire_post_store(S_post_store_Store * v0, int32_t v1) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_2), 0)) tn_panic(217, 6073352325, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352325, t_3, t_1->len);
((int64_t *)t_1->p)[t_3] = INT64_C(1);
tn_arr * t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v1, 6, &t_5), 0)) tn_panic(217, 6073352326, 0, 0);
int64_t t_6 = (int64_t)t_5;
S_gpu_Gpu * t_7 = v0->f0;
int64_t t_8 = f_fence_gpu(t_7);
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 6073352326, t_6, t_4->len);
((int64_t *)t_4->p)[t_6] = t_8;
}
static inline int64_t f_known_size(S_post_store_Store * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352331, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352331, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v3 = 0; v3 < t_4; v3++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 9, &t_5), 0)) tn_panic(217, 6073352332, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352332, 0, 0);
v4 = t_6;
tn_arr * t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_8), 0)) tn_panic(217, 6073352333, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352333, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
uint8_t t_11 = (t_10 == INT64_C(-5));
if (t_11) {
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_13), 0)) tn_panic(217, 6073352333, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 6073352333, t_14, t_12->len);
int64_t t_15 = ((int64_t *)t_12->p)[t_14];
t_11 = (t_15 == INT64_C(0));
}
uint8_t t_16 = t_11;
if (t_16) {
tn_arr * t_17 = v0->f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_18), 0)) tn_panic(217, 6073352333, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 6073352333, t_19, t_17->len);
int64_t t_20 = ((int64_t *)t_17->p)[t_19];
t_16 = (t_20 == ((int64_t)v1));
}
uint8_t t_21 = t_16;
if (t_21) {
tn_arr * t_22 = v0->f1;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_23), 0)) tn_panic(217, 6073352333, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_22->len, 0)) tn_panic(1, 6073352333, t_24, t_22->len);
int64_t t_25 = ((int64_t *)t_22->p)[t_24];
t_21 = (t_25 == ((int64_t)v2));
}
if (t_21) {
tn_arr * t_26 = v0->f1;
int64_t t_27 = ((int64_t)v4 + (int64_t)0);
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_26->len, 0)) tn_panic(1, 6073352333, t_27, t_26->len);
int64_t t_28 = ((int64_t *)t_26->p)[t_27];
return t_28;
}
}

}

return INT64_C(0);
}
static inline int64_t f_size_of_post_store(S_post_store_Store * v0, int32_t v1, int32_t v2) {
int32_t v3;
int32_t v4;
int32_t v5;
int32_t v6;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)2;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352339, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
((int64_t *)t_1->p)[t_2] = (t_3 + INT64_C(1));
S_gpu_Gpu * t_4 = v0->f0;
int64_t t_5 = f_done_fence(t_4);
f_collect_post_store(v0, t_5);
v3 = (-1);
v4 = 0;
tn_arr * t_6 = v0->f1;
int64_t t_7 = (int64_t)0;
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)t_6->len, 0)) tn_panic(1, 6073352343, t_7, t_6->len);
int64_t t_8 = ((int64_t *)t_6->p)[t_7];
if (__builtin_expect((int32_t)t_8 != t_8, 0)) tn_panic(17, 6073352343, t_8, 4);
int32_t t_9 = ((int32_t)t_8);
if (tn_counts_in(v4, INT64_C(1), 0, t_9)) {
for (v5 = 0; v5 < t_9; v5++) { 
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v5, 9, &t_10), 0)) tn_panic(217, 6073352344, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(4, t_10, &t_11), 0)) tn_panic(217, 6073352344, 0, 0);
v6 = t_11;
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_13), 0)) tn_panic(217, 6073352345, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 6073352345, t_14, t_12->len);
int64_t t_15 = ((int64_t *)t_12->p)[t_14];
uint8_t t_16 = (t_15 != INT64_C(-5));
if (!t_16) {
tn_arr * t_17 = v0->f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v6, 7, &t_18), 0)) tn_panic(217, 6073352345, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 6073352345, t_19, t_17->len);
int64_t t_20 = ((int64_t *)t_17->p)[t_19];
t_16 = (t_20 != INT64_C(0));
}
if (t_16) {
continue;
}
tn_arr * t_21 = v0->f1;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_22), 0)) tn_panic(217, 6073352346, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 6073352346, t_23, t_21->len);
int64_t t_24 = ((int64_t *)t_21->p)[t_23];
uint8_t t_25 = (t_24 == ((int64_t)v1));
if (t_25) {
tn_arr * t_26 = v0->f1;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_27), 0)) tn_panic(217, 6073352346, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_26->len, 0)) tn_panic(1, 6073352346, t_28, t_26->len);
int64_t t_29 = ((int64_t *)t_26->p)[t_28];
t_25 = (t_29 == ((int64_t)v2));
}
if (t_25) {
tn_arr * t_30 = v0->f1;
int32_t t_31; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_31), 0)) tn_panic(217, 6073352347, 0, 0);
int64_t t_32 = (int64_t)t_31;
tn_arr * t_33 = v0->f1;
int64_t t_34 = (int64_t)2;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 6073352347, t_34, t_33->len);
int64_t t_35 = ((int64_t *)t_33->p)[t_34];
if (__builtin_expect((uint64_t)t_32 >= (uint64_t)t_30->len, 0)) tn_panic(1, 6073352347, t_32, t_30->len);
((int64_t *)t_30->p)[t_32] = t_35;
tn_arr * t_36 = v0->f1;
int64_t t_37 = ((int64_t)v6 + (int64_t)0);
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_36->len, 0)) tn_panic(1, 6073352348, t_37, t_36->len);
int64_t t_38 = ((int64_t *)t_36->p)[t_37];
return t_38;
}
v4 = (v4 + 1);
uint8_t t_39 = (v3 < 0);
if (!t_39) {
tn_arr * t_40 = v0->f1;
int32_t t_41; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_41), 0)) tn_panic(217, 6073352351, 0, 0);
int64_t t_42 = (int64_t)t_41;
if (__builtin_expect((uint64_t)t_42 >= (uint64_t)t_40->len, 0)) tn_panic(1, 6073352351, t_42, t_40->len);
int64_t t_43 = ((int64_t *)t_40->p)[t_42];
tn_arr * t_44 = v0->f1;
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_45), 0)) tn_panic(217, 6073352351, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_44->len, 0)) tn_panic(1, 6073352351, t_46, t_44->len);
int64_t t_47 = ((int64_t *)t_44->p)[t_46];
t_39 = (t_43 < t_47);
}
if (t_39) {
v3 = v6;
}
}
} else {
for (v5 = 0; v5 < t_9; v5++) { 
int32_t t_48; if (__builtin_expect(__builtin_mul_overflow(v5, 9, &t_48), 0)) tn_panic(217, 6073352344, 0, 0);
int32_t t_49; if (__builtin_expect(__builtin_add_overflow(4, t_48, &t_49), 0)) tn_panic(217, 6073352344, 0, 0);
v6 = t_49;
tn_arr * t_50 = v0->f1;
int32_t t_51; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_51), 0)) tn_panic(217, 6073352345, 0, 0);
int64_t t_52 = (int64_t)t_51;
if (__builtin_expect((uint64_t)t_52 >= (uint64_t)t_50->len, 0)) tn_panic(1, 6073352345, t_52, t_50->len);
int64_t t_53 = ((int64_t *)t_50->p)[t_52];
uint8_t t_54 = (t_53 != INT64_C(-5));
if (!t_54) {
tn_arr * t_55 = v0->f1;
int32_t t_56; if (__builtin_expect(__builtin_add_overflow(v6, 7, &t_56), 0)) tn_panic(217, 6073352345, 0, 0);
int64_t t_57 = (int64_t)t_56;
if (__builtin_expect((uint64_t)t_57 >= (uint64_t)t_55->len, 0)) tn_panic(1, 6073352345, t_57, t_55->len);
int64_t t_58 = ((int64_t *)t_55->p)[t_57];
t_54 = (t_58 != INT64_C(0));
}
if (t_54) {
continue;
}
tn_arr * t_59 = v0->f1;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v6, 3, &t_60), 0)) tn_panic(217, 6073352346, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_59->len, 0)) tn_panic(1, 6073352346, t_61, t_59->len);
int64_t t_62 = ((int64_t *)t_59->p)[t_61];
uint8_t t_63 = (t_62 == ((int64_t)v1));
if (t_63) {
tn_arr * t_64 = v0->f1;
int32_t t_65; if (__builtin_expect(__builtin_add_overflow(v6, 4, &t_65), 0)) tn_panic(217, 6073352346, 0, 0);
int64_t t_66 = (int64_t)t_65;
if (__builtin_expect((uint64_t)t_66 >= (uint64_t)t_64->len, 0)) tn_panic(1, 6073352346, t_66, t_64->len);
int64_t t_67 = ((int64_t *)t_64->p)[t_66];
t_63 = (t_67 == ((int64_t)v2));
}
if (t_63) {
tn_arr * t_68 = v0->f1;
int32_t t_69; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_69), 0)) tn_panic(217, 6073352347, 0, 0);
int64_t t_70 = (int64_t)t_69;
tn_arr * t_71 = v0->f1;
int64_t t_72 = (int64_t)2;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)t_71->len, 0)) tn_panic(1, 6073352347, t_72, t_71->len);
int64_t t_73 = ((int64_t *)t_71->p)[t_72];
if (__builtin_expect((uint64_t)t_70 >= (uint64_t)t_68->len, 0)) tn_panic(1, 6073352347, t_70, t_68->len);
((int64_t *)t_68->p)[t_70] = t_73;
tn_arr * t_74 = v0->f1;
int64_t t_75 = ((int64_t)v6 + (int64_t)0);
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)t_74->len, 0)) tn_panic(1, 6073352348, t_75, t_74->len);
int64_t t_76 = ((int64_t *)t_74->p)[t_75];
return t_76;
}
int32_t t_77; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_77), 0)) tn_panic(217, 6073352350, 0, 0);
v4 = t_77;
uint8_t t_78 = (v3 < 0);
if (!t_78) {
tn_arr * t_79 = v0->f1;
int32_t t_80; if (__builtin_expect(__builtin_add_overflow(v6, 6, &t_80), 0)) tn_panic(217, 6073352351, 0, 0);
int64_t t_81 = (int64_t)t_80;
if (__builtin_expect((uint64_t)t_81 >= (uint64_t)t_79->len, 0)) tn_panic(1, 6073352351, t_81, t_79->len);
int64_t t_82 = ((int64_t *)t_79->p)[t_81];
tn_arr * t_83 = v0->f1;
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v3, 6, &t_84), 0)) tn_panic(217, 6073352351, 0, 0);
int64_t t_85 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_83->len, 0)) tn_panic(1, 6073352351, t_85, t_83->len);
int64_t t_86 = ((int64_t *)t_83->p)[t_85];
t_78 = (t_82 < t_86);
}
if (t_78) {
v3 = v6;
}
}

}

if ((v4 >= 3)) {
f__retire_post_store(v0, v3);
}
tn_arr * t_87 = v0->f1;
int64_t t_88 = (int64_t)1;
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)t_87->len, 0)) tn_panic(1, 6073352354, t_88, t_87->len);
int64_t t_89 = ((int64_t *)t_87->p)[t_88];
((int64_t *)t_87->p)[t_88] = (t_89 + INT64_C(1));
tn_arr * t_90 = v0->f1;
int64_t t_91 = (int64_t)1;
if (__builtin_expect((uint64_t)t_91 >= (uint64_t)t_90->len, 0)) tn_panic(1, 6073352355, t_91, t_90->len);
int64_t t_92 = ((int64_t *)t_90->p)[t_91];
tn_arr * t_93 = v0->f1;
int64_t t_94 = (int64_t)2;
if (__builtin_expect((uint64_t)t_94 >= (uint64_t)t_93->len, 0)) tn_panic(1, 6073352355, t_94, t_93->len);
int64_t t_95 = ((int64_t *)t_93->p)[t_94];
int32_t t_96 = f_add_post_store(v0, t_92, INT64_C(-5), 0, v1, v2, 0, t_95, INT64_C(0), INT64_C(0));
tn_arr * t_97 = v0->f1;
int64_t t_98 = (int64_t)1;
if (__builtin_expect((uint64_t)t_98 >= (uint64_t)t_97->len, 0)) tn_panic(1, 6073352356, t_98, t_97->len);
int64_t t_99 = ((int64_t *)t_97->p)[t_98];
return t_99;
}
static inline int32_t f_retire_others(S_post_store_Store * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
v2 = 0;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352362, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352362, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
if (tn_counts_in(v2, INT64_C(1), 0, t_4)) {
for (v3 = 0; v3 < t_4; v3++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v3, 9, &t_5), 0)) tn_panic(217, 6073352363, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352363, 0, 0);
v4 = t_6;
tn_arr * t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_8), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352364, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
uint8_t t_11 = (t_10 != INT64_C(-5));
if (!t_11) {
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_13), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 6073352364, t_14, t_12->len);
int64_t t_15 = ((int64_t *)t_12->p)[t_14];
t_11 = (t_15 != INT64_C(0));
}
uint8_t t_16 = t_11;
if (!t_16) {
tn_arr * t_17 = v0->f1;
int32_t t_18; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_18), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_19 = (int64_t)t_18;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_17->len, 0)) tn_panic(1, 6073352364, t_19, t_17->len);
int64_t t_20 = ((int64_t *)t_17->p)[t_19];
tn_arr * t_21 = v0->f1;
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_22), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_23 = (int64_t)t_22;
if (__builtin_expect((uint64_t)t_23 >= (uint64_t)t_21->len, 0)) tn_panic(1, 6073352364, t_23, t_21->len);
int64_t t_24 = ((int64_t *)t_21->p)[t_23];
uint8_t t_25 = f__has_size(v1, t_20, t_24);
t_16 = t_25;
}
if (t_16) {
continue;
}
f__retire_post_store(v0, v4);
v2 = (v2 + 1);
}
} else {
for (v3 = 0; v3 < t_4; v3++) { 
int32_t t_26; if (__builtin_expect(__builtin_mul_overflow(v3, 9, &t_26), 0)) tn_panic(217, 6073352363, 0, 0);
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(4, t_26, &t_27), 0)) tn_panic(217, 6073352363, 0, 0);
v4 = t_27;
tn_arr * t_28 = v0->f1;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_29), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 6073352364, t_30, t_28->len);
int64_t t_31 = ((int64_t *)t_28->p)[t_30];
uint8_t t_32 = (t_31 != INT64_C(-5));
if (!t_32) {
tn_arr * t_33 = v0->f1;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_34), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_35 = (int64_t)t_34;
if (__builtin_expect((uint64_t)t_35 >= (uint64_t)t_33->len, 0)) tn_panic(1, 6073352364, t_35, t_33->len);
int64_t t_36 = ((int64_t *)t_33->p)[t_35];
t_32 = (t_36 != INT64_C(0));
}
uint8_t t_37 = t_32;
if (!t_37) {
tn_arr * t_38 = v0->f1;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v4, 3, &t_39), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_38->len, 0)) tn_panic(1, 6073352364, t_40, t_38->len);
int64_t t_41 = ((int64_t *)t_38->p)[t_40];
tn_arr * t_42 = v0->f1;
int32_t t_43; if (__builtin_expect(__builtin_add_overflow(v4, 4, &t_43), 0)) tn_panic(217, 6073352364, 0, 0);
int64_t t_44 = (int64_t)t_43;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_42->len, 0)) tn_panic(1, 6073352364, t_44, t_42->len);
int64_t t_45 = ((int64_t *)t_42->p)[t_44];
uint8_t t_46 = f__has_size(v1, t_41, t_45);
t_37 = t_46;
}
if (t_37) {
continue;
}
f__retire_post_store(v0, v4);
int32_t t_47; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_47), 0)) tn_panic(217, 6073352366, 0, 0);
v2 = t_47;
}

}

return v2;
}
static inline uint8_t f__has_size(tn_arr * v0, int64_t v1, int64_t v2) {
int32_t v3;
int32_t t_1 = v0->len;
int32_t t_2 = (t_1 / 2);
int64_t l_3 = v0->len; void *d_3 = (void *)v0->p;
int64_t t_4 = INT64_C(0) * 2;
if (__builtin_expect_with_probability(tn_fits(t_4, (int64_t)(0) * 2, ((int64_t)(t_2) - 1) * 2 + 1, l_3), 1, 1.0)) {
for (v3 = 0; v3 < t_2; v3++) { 
int32_t t_5 = ((int32_t *)d_3)[((int64_t)2 * (int64_t)v3)];
uint8_t t_6 = (((int64_t)t_5) == v1);
if (t_6) {
int64_t t_7 = (((int64_t)2 * (int64_t)v3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_7 >= (uint64_t)l_3, 0)) tn_panic(1, 6073352372, t_7, l_3);
int32_t t_8 = ((int32_t *)d_3)[t_7];
t_6 = (((int64_t)t_8) == v2);
}
if (t_6) {
return 1;
}
}
} else {
for (v3 = 0; v3 < t_2; v3++) { 
int64_t t_9 = ((int64_t)2 * (int64_t)v3);
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_3, 0)) tn_panic(1, 6073352372, t_9, l_3);
int32_t t_10 = ((int32_t *)d_3)[t_9];
uint8_t t_11 = (((int64_t)t_10) == v1);
if (t_11) {
int64_t t_12 = (((int64_t)2 * (int64_t)v3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_3, 0)) tn_panic(1, 6073352372, t_12, l_3);
int32_t t_13 = ((int32_t *)d_3)[t_12];
t_11 = (((int64_t)t_13) == v2);
}
if (t_11) {
return 1;
}
}

}

return 0;
}
static void f__trade(S_post_store_Store * v0, int32_t v1, int32_t v2) {
int32_t v3;
int64_t v4;
int32_t t_1 = (7 + 1);
int64_t t_2 = v1;
int64_t t_3 = INT64_C(0) + t_2;
tn_arr *r_4 = v0->f1; int64_t l_4 = r_4 ? r_4->len : 0; void *d_4 = r_4 ? r_4->p : 0;
int64_t t_5 = v1;
int64_t t_6 = INT64_C(0) + t_5;
tn_arr *r_7 = v0->f1; int64_t l_7 = r_7 ? r_7->len : 0; void *d_7 = r_7 ? r_7->p : 0;
int64_t t_8 = v2;
int64_t t_9 = INT64_C(0) + t_8;
tn_arr *r_10 = v0->f1; int64_t l_10 = r_10 ? r_10->len : 0; void *d_10 = r_10 ? r_10->p : 0;
int64_t t_11 = v2;
int64_t t_12 = INT64_C(0) + t_11;
tn_arr *r_13 = v0->f1; int64_t l_13 = r_13 ? r_13->len : 0; void *d_13 = r_13 ? r_13->p : 0;
if (__builtin_expect_with_probability(tn_fits_int(t_3, 2, t_1) && tn_fits(t_3, 2, t_1, l_4) && tn_fits_int(t_6, 2, t_1) && tn_fits(t_6, 2, t_1, l_7) && tn_fits_int(t_9, 2, t_1) && tn_fits(t_9, 2, t_1, l_10) && tn_fits_int(t_12, 2, t_1) && tn_fits(t_12, 2, t_1, l_13), 1, 1.0)) {
for (v3 = 2; v3 < t_1; v3++) { 
int64_t t_14 = ((int64_t *)d_4)[((int64_t)v1 + (int64_t)v3)];
v4 = t_14;
int64_t t_15 = ((int64_t)v1 + (int64_t)v3);
int64_t t_16 = ((int64_t *)d_10)[((int64_t)v2 + (int64_t)v3)];
((int64_t *)d_7)[t_15] = t_16;
int64_t t_17 = ((int64_t)v2 + (int64_t)v3);
((int64_t *)d_13)[t_17] = v4;
}
} else {
for (v3 = 2; v3 < t_1; v3++) { 
tn_arr * t_18 = v0->f1;
int32_t t_19; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_19), 0)) tn_panic(217, 6073352380, 0, 0);
int64_t t_20 = (int64_t)t_19;
if (__builtin_expect((uint64_t)t_20 >= (uint64_t)t_18->len, 0)) tn_panic(1, 6073352380, t_20, t_18->len);
int64_t t_21 = ((int64_t *)t_18->p)[t_20];
v4 = t_21;
tn_arr * t_22 = v0->f1;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v1, v3, &t_23), 0)) tn_panic(217, 6073352381, 0, 0);
int64_t t_24 = (int64_t)t_23;
tn_arr * t_25 = v0->f1;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_26), 0)) tn_panic(217, 6073352381, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 6073352381, t_27, t_25->len);
int64_t t_28 = ((int64_t *)t_25->p)[t_27];
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_22->len, 0)) tn_panic(1, 6073352381, t_24, t_22->len);
((int64_t *)t_22->p)[t_24] = t_28;
tn_arr * t_29 = v0->f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v2, v3, &t_30), 0)) tn_panic(217, 6073352382, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 6073352382, t_31, t_29->len);
((int64_t *)t_29->p)[t_31] = v4;
}

}

}
static inline uint8_t f__is_post_store(S_post_store_Store * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
tn_arr * t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_2), 0)) tn_panic(217, 6073352387, 0, 0);
int64_t t_3 = (int64_t)t_2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352387, t_3, t_1->len);
int64_t t_4 = ((int64_t *)t_1->p)[t_3];
uint8_t t_5 = (t_4 != INT64_C(0));
if (t_5) {
tn_arr * t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_7), 0)) tn_panic(217, 6073352387, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 6073352387, t_8, t_6->len);
int64_t t_9 = ((int64_t *)t_6->p)[t_8];
t_5 = (t_9 == ((int64_t)v2));
}
uint8_t t_10 = t_5;
if (t_10) {
tn_arr * t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_12), 0)) tn_panic(217, 6073352387, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 6073352387, t_13, t_11->len);
int64_t t_14 = ((int64_t *)t_11->p)[t_13];
t_10 = (t_14 == ((int64_t)v3));
}
uint8_t t_15 = t_10;
if (t_15) {
tn_arr * t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v1, 5, &t_17), 0)) tn_panic(217, 6073352387, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352387, t_18, t_16->len);
int64_t t_19 = ((int64_t *)t_16->p)[t_18];
t_15 = (t_19 == ((int64_t)v4));
}
return t_15;
}
static inline int32_t f_target_post_store(S_post_store_Store * v0, int64_t v1, int32_t v2, int32_t v3, int32_t v4, int32_t v5, uint8_t v6, tn_str * v7) {
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int32_t t_2 = 1 > v3 ? 1 : v3;
v8 = t_2;
int32_t t_3 = 1 > v4 ? 1 : v4;
v9 = t_3;
int32_t t_4 = f_find_key(v0, v1, ((int64_t)v2));
v10 = t_4;
if ((v10 < 0)) {
int32_t t_5 = f_add_post_store(v0, v1, ((int64_t)v2), 0, 0, 0, 0, INT64_C(0), INT64_C(0), INT64_C(0));
v10 = t_5;
}
uint8_t t_6 = f__is_post_store(v0, v10, v8, v9, v5);
if (t_6) {
int32_t t_7 = v10;
tn_release(mark); tn_del_out(dr_1); return t_7;
}
if ((v2 == 0)) {
int32_t t_8 = f_find_key(v0, v1, INT64_C(75));
v11 = t_8;
uint8_t t_9 = (v11 >= 0);
if (t_9) {
uint8_t t_10 = f__is_post_store(v0, v11, v8, v9, v5);
t_9 = t_10;
}
if (t_9) {
f__trade(v0, v10, v11);
int32_t t_11 = v10;
tn_release(mark); tn_del_out(dr_1); return t_11;
}
}
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_13), 0)) tn_panic(217, 6073352404, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 6073352404, t_14, t_12->len);
int64_t t_15 = ((int64_t *)t_12->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 6073352404, t_15, 4);
f_wait_for(v0, ((int32_t)t_15), INT64_C(0));
tn_arr * t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v10, 2, &t_17), 0)) tn_panic(217, 6073352405, 0, 0);
int64_t t_18 = (int64_t)t_17;
S_gpu_Gpu * t_19 = v0->f0;
int32_t t_20;
uint8_t t_21 = v6;
switch (t_21) {
case INT64_C(1):
{
t_20 = 1;
break;
}
default: {
t_20 = 0;
break;
}
}
S_gpu_draw_TextureDesc * t_22 = f_texture_desc(v8, v9, v5, (4 | t_20), v7);
tn_arr * t_23 = tn_del_arr_new(0, 0, 1, 4618, 6073352405);
int32_t t_24 = f_create_texture(t_19, t_22, t_23);
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352405, t_18, t_16->len);
((int64_t *)t_16->p)[t_18] = ((int64_t)t_24);
tn_arr * t_25 = v0->f1;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v10, 3, &t_26), 0)) tn_panic(217, 6073352406, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 6073352406, t_27, t_25->len);
((int64_t *)t_25->p)[t_27] = ((int64_t)v8);
tn_arr * t_28 = v0->f1;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v10, 4, &t_29), 0)) tn_panic(217, 6073352407, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 6073352407, t_30, t_28->len);
((int64_t *)t_28->p)[t_30] = ((int64_t)v9);
tn_arr * t_31 = v0->f1;
int32_t t_32; if (__builtin_expect(__builtin_add_overflow(v10, 5, &t_32), 0)) tn_panic(217, 6073352408, 0, 0);
int64_t t_33 = (int64_t)t_32;
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)t_31->len, 0)) tn_panic(1, 6073352408, t_33, t_31->len);
((int64_t *)t_31->p)[t_33] = ((int64_t)v5);
tn_arr * t_34 = v0->f1;
int32_t t_35; if (__builtin_expect(__builtin_add_overflow(v10, 7, &t_35), 0)) tn_panic(217, 6073352409, 0, 0);
int64_t t_36 = (int64_t)t_35;
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)t_34->len, 0)) tn_panic(1, 6073352409, t_36, t_34->len);
((int64_t *)t_34->p)[t_36] = INT64_C(0);
int32_t t_37 = v10;
tn_release(mark); tn_del_out(dr_1); return t_37;
}
static inline int32_t f_texture_of(S_post_store_Store * v0, int64_t v1, int32_t v2) {
int32_t v3;
int32_t t_1 = f_find_key(v0, v1, ((int64_t)v2));
v3 = t_1;
int32_t t_2;
uint8_t t_3 = (v3 < 0);
switch (t_3) {
case INT64_C(1):
{
t_2 = 0;
break;
}
default: {
tn_arr * t_4 = v0->f1;
int32_t t_5; if (__builtin_expect(__builtin_add_overflow(v3, 2, &t_5), 0)) tn_panic(217, 6073352415, 0, 0);
int64_t t_6 = (int64_t)t_5;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)t_4->len, 0)) tn_panic(1, 6073352415, t_6, t_4->len);
int64_t t_7 = ((int64_t *)t_4->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 6073352415, t_7, 4);
t_2 = ((int32_t)t_7);
break;
}
}
return t_2;
}
static inline int32_t f_depth_post_store(S_post_store_Store * v0, int64_t v1, int32_t v2, int32_t v3, uint8_t v4) {
int64_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2;
uint8_t t_3 = v4;
switch (t_3) {
case INT64_C(1):
{
t_2 = INT64_C(-2);
break;
}
default: {
t_2 = INT64_C(-1);
break;
}
}
v5 = t_2;
tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 6073352421, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 6073352421, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
{
for (v6 = 0; v6 < t_7; v6++) { 
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(v6, 9, &t_8), 0)) tn_panic(217, 6073352422, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(4, t_8, &t_9), 0)) tn_panic(217, 6073352422, 0, 0);
v7 = t_9;
tn_arr * t_10 = v0->f1;
int64_t t_11 = ((int64_t)v7 + (int64_t)0);
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_10->len, 0)) tn_panic(1, 6073352423, t_11, t_10->len);
int64_t t_12 = ((int64_t *)t_10->p)[t_11];
uint8_t t_13 = (t_12 == v1);
if (t_13) {
tn_arr * t_14 = v0->f1;
int32_t t_15; if (__builtin_expect(__builtin_add_overflow(v7, 1, &t_15), 0)) tn_panic(217, 6073352423, 0, 0);
int64_t t_16 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_16 >= (uint64_t)t_14->len, 0)) tn_panic(1, 6073352423, t_16, t_14->len);
int64_t t_17 = ((int64_t *)t_14->p)[t_16];
t_13 = (t_17 == v5);
}
uint8_t t_18 = t_13;
if (t_18) {
tn_arr * t_19 = v0->f1;
int32_t t_20; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_20), 0)) tn_panic(217, 6073352423, 0, 0);
int64_t t_21 = (int64_t)t_20;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_19->len, 0)) tn_panic(1, 6073352423, t_21, t_19->len);
int64_t t_22 = ((int64_t *)t_19->p)[t_21];
t_18 = (t_22 == ((int64_t)v2));
}
uint8_t t_23 = t_18;
if (t_23) {
tn_arr * t_24 = v0->f1;
int32_t t_25; if (__builtin_expect(__builtin_add_overflow(v7, 4, &t_25), 0)) tn_panic(217, 6073352423, 0, 0);
int64_t t_26 = (int64_t)t_25;
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)t_24->len, 0)) tn_panic(1, 6073352423, t_26, t_24->len);
int64_t t_27 = ((int64_t *)t_24->p)[t_26];
t_23 = (t_27 == ((int64_t)v3));
}
if (t_23) {
tn_arr * t_28 = v0->f1;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_29), 0)) tn_panic(217, 6073352423, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 6073352423, t_30, t_28->len);
int64_t t_31 = ((int64_t *)t_28->p)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 6073352423, t_31, 4);
int32_t t_32 = ((int32_t)t_31);
tn_release(mark); tn_del_out(dr_1); return t_32;
}
}

}

S_gpu_Gpu * t_33 = v0->f0;
static const struct { int32_t len; char d[13]; } s_34 = { 12, { 112,111,115,116,102,120,32,100,101,112,116,104,0 } };
S_gpu_draw_TextureDesc * t_35 = f_texture_desc(v2, v3, 2, 4, ((tn_str *)&s_34));
tn_arr * t_36 = tn_del_arr_new(0, 0, 1, 4618, 6073352425);
int32_t t_37 = f_create_texture(t_33, t_35, t_36);
v8 = t_37;
int32_t t_38 = f_add_post_store(v0, v1, v5, v8, v2, v3, 2, INT64_C(0), INT64_C(0), INT64_C(0));
int32_t t_39 = v8;
tn_release(mark); tn_del_out(dr_1); return t_39;
}
static inline uint8_t f_give_storage(S_post_store_Store * v0, int32_t v1) {
int32_t v2;
int32_t v3;
int32_t v4;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
tn_arr * t_2 = v0->f1;
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_3), 0)) tn_panic(217, 6073352432, 0, 0);
int64_t t_4 = (int64_t)t_3;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_2->len, 0)) tn_panic(1, 6073352432, t_4, t_2->len);
int64_t t_5 = ((int64_t *)t_2->p)[t_4];
if (((t_5 & INT64_C(1)) == INT64_C(0))) {
tn_arr * t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_7), 0)) tn_panic(217, 6073352433, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 6073352433, t_8, t_6->len);
((int64_t *)t_6->p)[t_8] = INT64_C(1);
tn_arr * t_9 = v0->f1;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v1, 3, &t_10), 0)) tn_panic(217, 6073352434, 0, 0);
int64_t t_11 = (int64_t)t_10;
if (__builtin_expect((uint64_t)t_11 >= (uint64_t)t_9->len, 0)) tn_panic(1, 6073352434, t_11, t_9->len);
int64_t t_12 = ((int64_t *)t_9->p)[t_11];
if (__builtin_expect((int32_t)t_12 != t_12, 0)) tn_panic(17, 6073352434, t_12, 4);
v2 = ((int32_t)t_12);
tn_arr * t_13 = v0->f1;
int32_t t_14; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_14), 0)) tn_panic(217, 6073352435, 0, 0);
int64_t t_15 = (int64_t)t_14;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_13->len, 0)) tn_panic(1, 6073352435, t_15, t_13->len);
int64_t t_16 = ((int64_t *)t_13->p)[t_15];
if (__builtin_expect((int32_t)t_16 != t_16, 0)) tn_panic(17, 6073352435, t_16, 4);
v3 = ((int32_t)t_16);
S_gpu_Gpu * t_17 = v0->f0;
static const struct { int32_t len; char d[38]; } s_18 = { 37, { 112,111,115,116,102,120,32,110,97,116,105,118,101,32,72,68,82,32,77,65,67,82,79,32,115,116,111,114,97,103,101,32,115,99,101,110,101,0 } };
S_gpu_draw_TextureDesc * t_19 = f_texture_desc(v2, v3, 12, ((4 | 1) | 32), ((tn_str *)&s_18));
tn_arr * t_20 = tn_del_arr_new(0, 0, 1, 4618, 6073352436);
int32_t t_21 = f_create_texture(t_17, t_19, t_20);
v4 = t_21;
if ((v4 != 0)) {
tn_arr * t_22 = v0->f1;
int32_t t_23; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_23), 0)) tn_panic(217, 6073352438, 0, 0);
int64_t t_24 = (int64_t)t_23;
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)t_22->len, 0)) tn_panic(1, 6073352438, t_24, t_22->len);
int64_t t_25 = ((int64_t *)t_22->p)[t_24];
if (__builtin_expect((int32_t)t_25 != t_25, 0)) tn_panic(17, 6073352438, t_25, 4);
f_wait_for(v0, ((int32_t)t_25), INT64_C(0));
tn_arr * t_26 = v0->f1;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(v1, 2, &t_27), 0)) tn_panic(217, 6073352439, 0, 0);
int64_t t_28 = (int64_t)t_27;
if (__builtin_expect((uint64_t)t_28 >= (uint64_t)t_26->len, 0)) tn_panic(1, 6073352439, t_28, t_26->len);
((int64_t *)t_26->p)[t_28] = ((int64_t)v4);
tn_arr * t_29 = v0->f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_30), 0)) tn_panic(217, 6073352440, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 6073352440, t_31, t_29->len);
((int64_t *)t_29->p)[t_31] = (INT64_C(1) | INT64_C(2));
}
}
tn_arr * t_32 = v0->f1;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v1, 7, &t_33), 0)) tn_panic(217, 6073352443, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 6073352443, t_34, t_32->len);
int64_t t_35 = ((int64_t *)t_32->p)[t_34];
uint8_t t_36 = ((t_35 & INT64_C(2)) != INT64_C(0));
tn_release(mark); tn_del_out(dr_1); return t_36;
}
static inline uint8_t f_prepare_other_scene(S_post_store_Store * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
int64_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
int64_t t_2 = f_known_size(v0, v1, v2);
v5 = t_2;
if ((v5 == INT64_C(0))) {
uint8_t t_3 = 0;
tn_release(mark); tn_del_out(dr_1); return t_3;
}
int32_t t_4 = f_find_key(v0, v5, INT64_C(0));
v6 = t_4;
uint8_t t_5 = (v6 < 0);
if (!t_5) {
tn_arr * t_6 = v0->f1;
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_7), 0)) tn_panic(217, 6073352451, 0, 0);
int64_t t_8 = (int64_t)t_7;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)t_6->len, 0)) tn_panic(1, 6073352451, t_8, t_6->len);
int64_t t_9 = ((int64_t *)t_6->p)[t_8];
t_5 = (t_9 == INT64_C(0));
}
uint8_t t_10 = t_5;
if (!t_10) {
tn_arr * t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v6, 5, &t_12), 0)) tn_panic(217, 6073352451, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 6073352451, t_13, t_11->len);
int64_t t_14 = ((int64_t *)t_11->p)[t_13];
t_10 = (t_14 != ((int64_t)v3));
}
uint8_t t_15 = t_10;
if (!t_15) {
int32_t t_16 = f_depth_post_store(v0, v5, v1, v2, 0);
t_15 = (t_16 == 0);
}
if (t_15) {
uint8_t t_17 = 0;
tn_release(mark); tn_del_out(dr_1); return t_17;
}
int32_t t_18 = f_find_key(v0, v5, INT64_C(75));
v7 = t_18;
if ((v7 < 0)) {
int32_t t_19 = f_add_post_store(v0, v5, INT64_C(75), 0, 0, 0, 0, INT64_C(0), INT64_C(0), INT64_C(0));
v7 = t_19;
}
uint8_t t_20 = f__is_post_store(v0, v7, v1, v2, v4);
if (t_20) {
uint8_t t_21 = 1;
tn_release(mark); tn_del_out(dr_1); return t_21;
}
S_gpu_Gpu * t_22 = v0->f0;
static const struct { int32_t len; char d[33]; } s_23 = { 32, { 80,82,73,83,77,65,32,76,105,118,101,80,97,116,99,104,32,97,108,116,101,114,110,97,116,101,32,115,99,101,110,101,0 } };
S_gpu_draw_TextureDesc * t_24 = f_texture_desc(v1, v2, v4, (4 | 1), ((tn_str *)&s_23));
tn_arr * t_25 = tn_del_arr_new(0, 0, 1, 4618, 6073352455);
int32_t t_26 = f_create_texture(t_22, t_24, t_25);
v8 = t_26;
if ((v8 == 0)) {
uint8_t t_27 = 0;
tn_release(mark); tn_del_out(dr_1); return t_27;
}
tn_arr * t_28 = v0->f1;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_29), 0)) tn_panic(217, 6073352457, 0, 0);
int64_t t_30 = (int64_t)t_29;
if (__builtin_expect((uint64_t)t_30 >= (uint64_t)t_28->len, 0)) tn_panic(1, 6073352457, t_30, t_28->len);
int64_t t_31 = ((int64_t *)t_28->p)[t_30];
if (__builtin_expect((int32_t)t_31 != t_31, 0)) tn_panic(17, 6073352457, t_31, 4);
f_wait_for(v0, ((int32_t)t_31), INT64_C(0));
tn_arr * t_32 = v0->f1;
int32_t t_33; if (__builtin_expect(__builtin_add_overflow(v7, 2, &t_33), 0)) tn_panic(217, 6073352458, 0, 0);
int64_t t_34 = (int64_t)t_33;
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_32->len, 0)) tn_panic(1, 6073352458, t_34, t_32->len);
((int64_t *)t_32->p)[t_34] = ((int64_t)v8);
tn_arr * t_35 = v0->f1;
int32_t t_36; if (__builtin_expect(__builtin_add_overflow(v7, 3, &t_36), 0)) tn_panic(217, 6073352459, 0, 0);
int64_t t_37 = (int64_t)t_36;
if (__builtin_expect((uint64_t)t_37 >= (uint64_t)t_35->len, 0)) tn_panic(1, 6073352459, t_37, t_35->len);
((int64_t *)t_35->p)[t_37] = ((int64_t)v1);
tn_arr * t_38 = v0->f1;
int32_t t_39; if (__builtin_expect(__builtin_add_overflow(v7, 4, &t_39), 0)) tn_panic(217, 6073352460, 0, 0);
int64_t t_40 = (int64_t)t_39;
if (__builtin_expect((uint64_t)t_40 >= (uint64_t)t_38->len, 0)) tn_panic(1, 6073352460, t_40, t_38->len);
((int64_t *)t_38->p)[t_40] = ((int64_t)v2);
tn_arr * t_41 = v0->f1;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v7, 5, &t_42), 0)) tn_panic(217, 6073352461, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_41->len, 0)) tn_panic(1, 6073352461, t_43, t_41->len);
((int64_t *)t_41->p)[t_43] = ((int64_t)v4);
tn_arr * t_44 = v0->f1;
int32_t t_45; if (__builtin_expect(__builtin_add_overflow(v7, 7, &t_45), 0)) tn_panic(217, 6073352462, 0, 0);
int64_t t_46 = (int64_t)t_45;
if (__builtin_expect((uint64_t)t_46 >= (uint64_t)t_44->len, 0)) tn_panic(1, 6073352462, t_46, t_44->len);
((int64_t *)t_44->p)[t_46] = INT64_C(0);
uint8_t t_47 = 1;
tn_release(mark); tn_del_out(dr_1); return t_47;
}
static void f_drop_other_scenes(S_post_store_Store * v0) {
int32_t v1;
int32_t v2;
tn_arr * t_1 = v0->f1;
int64_t t_2 = (int64_t)0;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 6073352467, t_2, t_1->len);
int64_t t_3 = ((int64_t *)t_1->p)[t_2];
if (__builtin_expect((int32_t)t_3 != t_3, 0)) tn_panic(17, 6073352467, t_3, 4);
int32_t t_4 = ((int32_t)t_3);
{
for (v1 = 0; v1 < t_4; v1++) { 
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v1, 9, &t_5), 0)) tn_panic(217, 6073352468, 0, 0);
int32_t t_6; if (__builtin_expect(__builtin_add_overflow(4, t_5, &t_6), 0)) tn_panic(217, 6073352468, 0, 0);
v2 = t_6;
tn_arr * t_7 = v0->f1;
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_8), 0)) tn_panic(217, 6073352469, 0, 0);
int64_t t_9 = (int64_t)t_8;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)t_7->len, 0)) tn_panic(1, 6073352469, t_9, t_7->len);
int64_t t_10 = ((int64_t *)t_7->p)[t_9];
uint8_t t_11 = (t_10 != INT64_C(75));
if (!t_11) {
tn_arr * t_12 = v0->f1;
int64_t t_13 = ((int64_t)v2 + (int64_t)0);
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_12->len, 0)) tn_panic(1, 6073352469, t_13, t_12->len);
int64_t t_14 = ((int64_t *)t_12->p)[t_13];
uint8_t t_15 = f__is_retired(v0, t_14);
t_11 = t_15;
}
if (t_11) {
continue;
}
tn_arr * t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v2, 2, &t_17), 0)) tn_panic(217, 6073352470, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352470, t_18, t_16->len);
int64_t t_19 = ((int64_t *)t_16->p)[t_18];
if (__builtin_expect((int32_t)t_19 != t_19, 0)) tn_panic(17, 6073352470, t_19, 4);
f_wait_for(v0, ((int32_t)t_19), INT64_C(0));
tn_arr * t_20 = v0->f1;
int64_t t_21 = ((int64_t)v2 + (int64_t)0);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)t_20->len, 0)) tn_panic(1, 6073352471, t_21, t_20->len);
((int64_t *)t_20->p)[t_21] = INT64_C(-1);
}

}

f__sweep_post_store(v0);
}
static inline uint8_t f__is_retired(S_post_store_Store * v0, int64_t v1) {
int32_t v2;
int32_t t_1 = f_find_key(v0, v1, INT64_C(-5));
v2 = t_1;
uint8_t t_2 = (v2 >= 0);
if (t_2) {
tn_arr * t_3 = v0->f1;
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v2, 7, &t_4), 0)) tn_panic(217, 6073352478, 0, 0);
int64_t t_5 = (int64_t)t_4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_3->len, 0)) tn_panic(1, 6073352478, t_5, t_3->len);
int64_t t_6 = ((int64_t *)t_3->p)[t_5];
t_2 = (t_6 == INT64_C(1));
}
return t_2;
}
static inline int64_t f__bytes_post_store(S_gpu_Gpu * v0, int32_t v1) {
S_gpu_draw_TextureInfo v2;
int32_t v3;
E_5baa3b28 t_1 = f_texture_info(v0, v1);
E_5baa3b28 t_2 = t_1;
switch (t_2.tag) {
case INT64_C(0):
{
v2 = t_2.v0_0;
int32_t t_3 = v2.f2;
int32_t t_4 = f_pixel_bytes_gpu_owned(t_3);
v3 = t_4;
int32_t t_5 = v2.f0;
uint8_t t_6 = (t_5 > 0);
if (t_6) {
int32_t t_7 = v2.f1;
t_6 = (t_7 > 0);
}
uint8_t t_8 = t_6;
if (t_8) {
t_8 = (v3 > 0);
}
if (t_8) {
int32_t t_9 = v2.f0;
int32_t t_10 = v2.f1;
return ((((int64_t)((int64_t)t_9)) * ((int64_t)t_10)) * ((int64_t)v3));
}
break;
}
case INT64_C(1):
{
break;
}
default: __builtin_unreachable();
}
return INT64_C(-1);
}
static void f_count_waiting_post_store(S_post_store_Store * v0, tn_arr * v1) {
int32_t v2;
int32_t v3;
int32_t v4;
int64_t v5;
uint8_t v6;
int64_t v7;
uint8_t v8;
int32_t v9;
int32_t v10;
int64_t v11;
int64_t v12;
int64_t l_1 = v1->len; void *d_1 = (void *)v1->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 11, l_1), 1, 1.0)) {
for (v2 = 0; v2 < 11; v2++) { 
int64_t t_2 = (int64_t)v2;
((int64_t *)d_1)[t_2] = INT64_C(0);
}
} else {
for (v2 = 0; v2 < 11; v2++) { 
int64_t t_3 = (int64_t)v2;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)l_1, 0)) tn_panic(1, 6073352497, t_3, l_1);
((int64_t *)d_1)[t_3] = INT64_C(0);
}

}

tn_arr * t_4 = v0->f1;
int64_t t_5 = (int64_t)0;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)t_4->len, 0)) tn_panic(1, 6073352498, t_5, t_4->len);
int64_t t_6 = ((int64_t *)t_4->p)[t_5];
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 6073352498, t_6, 4);
int32_t t_7 = ((int32_t)t_6);
int64_t l_8 = v1->len; void *d_8 = (void *)v1->p;
{
for (v3 = 0; v3 < t_7; v3++) { 
int32_t t_9; if (__builtin_expect(__builtin_mul_overflow(v3, 9, &t_9), 0)) tn_panic(217, 6073352499, 0, 0);
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(4, t_9, &t_10), 0)) tn_panic(217, 6073352499, 0, 0);
v4 = t_10;
tn_arr * t_11 = v0->f1;
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v4, 1, &t_12), 0)) tn_panic(217, 6073352500, 0, 0);
int64_t t_13 = (int64_t)t_12;
if (__builtin_expect((uint64_t)t_13 >= (uint64_t)t_11->len, 0)) tn_panic(1, 6073352500, t_13, t_11->len);
int64_t t_14 = ((int64_t *)t_11->p)[t_13];
v5 = t_14;
if ((v5 == INT64_C(-5))) {
int32_t t_15;
tn_arr * t_16 = v0->f1;
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_17), 0)) tn_panic(217, 6073352502, 0, 0);
int64_t t_18 = (int64_t)t_17;
if (__builtin_expect((uint64_t)t_18 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352502, t_18, t_16->len);
int64_t t_19 = ((int64_t *)t_16->p)[t_18];
uint8_t t_20 = (t_19 == INT64_C(1));
switch (t_20) {
case INT64_C(1):
{
t_15 = 1;
break;
}
default: {
t_15 = 0;
break;
}
}
int64_t t_21 = (int64_t)t_15;
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352502, t_21, l_8);
int64_t t_22 = ((int64_t *)d_8)[t_21];
((int64_t *)d_8)[t_21] = (t_22 + INT64_C(1));
continue;
}
uint8_t t_23 = (v5 == INT64_C(-3));
if (!t_23) {
uint8_t t_24 = (v5 == INT64_C(-4));
if (t_24) {
tn_arr * t_25 = v0->f1;
int32_t t_26; if (__builtin_expect(__builtin_add_overflow(v4, 7, &t_26), 0)) tn_panic(217, 6073352505, 0, 0);
int64_t t_27 = (int64_t)t_26;
if (__builtin_expect((uint64_t)t_27 >= (uint64_t)t_25->len, 0)) tn_panic(1, 6073352505, t_27, t_25->len);
int64_t t_28 = ((int64_t *)t_25->p)[t_27];
t_24 = (t_28 == INT64_C(1));
}
t_23 = t_24;
}
v6 = t_23;
tn_arr * t_29 = v0->f1;
int32_t t_30; if (__builtin_expect(__builtin_add_overflow(v4, 6, &t_30), 0)) tn_panic(217, 6073352506, 0, 0);
int64_t t_31 = (int64_t)t_30;
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)t_29->len, 0)) tn_panic(1, 6073352506, t_31, t_29->len);
int64_t t_32 = ((int64_t *)t_29->p)[t_31];
v7 = t_32;
v8 = (v5 == INT64_C(-4));
if ((!v8)) {
tn_arr * t_33 = v0->f1;
int64_t t_34 = ((int64_t)v4 + (int64_t)0);
if (__builtin_expect((uint64_t)t_34 >= (uint64_t)t_33->len, 0)) tn_panic(1, 6073352509, t_34, t_33->len);
int64_t t_35 = ((int64_t *)t_33->p)[t_34];
int32_t t_36 = f_find_key(v0, t_35, INT64_C(-5));
v9 = t_36;
tn_arr * t_37 = v0->f1;
int32_t t_38; if (__builtin_expect(__builtin_add_overflow(v9, 7, &t_38), 0)) tn_panic(217, 6073352510, 0, 0);
int64_t t_39 = (int64_t)t_38;
if (__builtin_expect((uint64_t)t_39 >= (uint64_t)t_37->len, 0)) tn_panic(1, 6073352510, t_39, t_37->len);
int64_t t_40 = ((int64_t *)t_37->p)[t_39];
v8 = (t_40 == INT64_C(1));
tn_arr * t_41 = v0->f1;
int32_t t_42; if (__builtin_expect(__builtin_add_overflow(v9, 6, &t_42), 0)) tn_panic(217, 6073352511, 0, 0);
int64_t t_43 = (int64_t)t_42;
if (__builtin_expect((uint64_t)t_43 >= (uint64_t)t_41->len, 0)) tn_panic(1, 6073352511, t_43, t_41->len);
int64_t t_44 = ((int64_t *)t_41->p)[t_43];
v7 = t_44;
}
uint8_t t_45 = (!v8);
if (t_45) {
t_45 = (!v6);
}
if (t_45) {
continue;
}
uint8_t t_46 = v8;
if (t_46) {
t_46 = (v5 != INT64_C(-3));
}
if (t_46) {
int64_t t_47 = (int64_t)10;
if (__builtin_expect((uint64_t)t_47 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352514, t_47, l_8);
int64_t t_48 = ((int64_t *)d_8)[t_47];
((int64_t *)d_8)[t_47] = (t_48 + INT64_C(1));
}
tn_arr * t_49 = v0->f1;
int32_t t_50; if (__builtin_expect(__builtin_add_overflow(v4, 2, &t_50), 0)) tn_panic(217, 6073352515, 0, 0);
int64_t t_51 = (int64_t)t_50;
if (__builtin_expect((uint64_t)t_51 >= (uint64_t)t_49->len, 0)) tn_panic(1, 6073352515, t_51, t_49->len);
int64_t t_52 = ((int64_t *)t_49->p)[t_51];
if (__builtin_expect((int32_t)t_52 != t_52, 0)) tn_panic(17, 6073352515, t_52, 4);
v10 = ((int32_t)t_52);
if ((v10 == 0)) {
continue;
}
S_gpu_Gpu * t_53 = v0->f0;
int64_t t_54 = f__bytes_post_store(t_53, v10);
v11 = t_54;
int64_t t_55 = INT64_C(0);
int64_t t_56 = t_55 > v11 ? t_55 : v11;
v12 = t_56;
if (v8) {
int32_t t_57;
uint8_t t_58 = (v7 != INT64_C(0));
switch (t_58) {
case INT64_C(1):
{
t_57 = 2;
break;
}
default: {
t_57 = 3;
break;
}
}
int64_t t_59 = (int64_t)t_57;
if (__builtin_expect((uint64_t)t_59 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352520, t_59, l_8);
int64_t t_60 = ((int64_t *)d_8)[t_59];
((int64_t *)d_8)[t_59] = (t_60 + INT64_C(1));
int64_t t_61 = (int64_t)9;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352521, t_61, l_8);
int64_t t_62 = ((int64_t *)d_8)[t_61];
((int64_t *)d_8)[t_61] = (t_62 + v12);
}
if (v6) {
int32_t t_63;
uint8_t t_64 = v8;
switch (t_64) {
case INT64_C(1):
{
t_63 = 4;
break;
}
default: {
t_63 = 5;
break;
}
}
int64_t t_65 = (int64_t)t_63;
if (__builtin_expect((uint64_t)t_65 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352524, t_65, l_8);
int64_t t_66 = ((int64_t *)d_8)[t_65];
((int64_t *)d_8)[t_65] = (t_66 + INT64_C(1));
int32_t t_67;
uint8_t t_68 = v8;
switch (t_68) {
case INT64_C(1):
{
t_67 = 8;
break;
}
default: {
t_67 = 7;
break;
}
}
int64_t t_69 = (int64_t)t_67;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352525, t_69, l_8);
int64_t t_70 = ((int64_t *)d_8)[t_69];
((int64_t *)d_8)[t_69] = (t_70 + v12);
if ((v11 < INT64_C(0))) {
int64_t t_71 = (int64_t)6;
if (__builtin_expect((uint64_t)t_71 >= (uint64_t)l_8, 0)) tn_panic(1, 6073352526, t_71, l_8);
int64_t t_72 = ((int64_t *)d_8)[t_71];
((int64_t *)d_8)[t_71] = (t_72 + INT64_C(1));
}
}
}

}

}
static S_post_store__Sum * f__of_size(S_post_store_Store * v0, int64_t v1, uint8_t v2) {
S_post_store__Sum * v3;
int32_t v4;
int32_t v5;
int64_t v6;
int32_t v7;
int64_t v8;
S_post_store__Sum * t_1 = tn_alloc(sizeof(S_post_store__Sum));
t_1->f0 = 0;
t_1->f1 = 0;
t_1->f2 = 0;
t_1->f3 = INT64_C(0);
t_1->f4 = INT64_C(0);
v3 = t_1;
tn_arr * t_2 = v0->f1;
int64_t t_3 = (int64_t)0;
if (__builtin_expect((uint64_t)t_3 >= (uint64_t)t_2->len, 0)) tn_panic(1, 6073352538, t_3, t_2->len);
int64_t t_4 = ((int64_t *)t_2->p)[t_3];
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 6073352538, t_4, 4);
int32_t t_5 = ((int32_t)t_4);
{
for (v4 = 0; v4 < t_5; v4++) { 
int32_t t_6; if (__builtin_expect(__builtin_mul_overflow(v4, 9, &t_6), 0)) tn_panic(217, 6073352539, 0, 0);
int32_t t_7; if (__builtin_expect(__builtin_add_overflow(4, t_6, &t_7), 0)) tn_panic(217, 6073352539, 0, 0);
v5 = t_7;
tn_arr * t_8 = v0->f1;
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_9), 0)) tn_panic(217, 6073352540, 0, 0);
int64_t t_10 = (int64_t)t_9;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 6073352540, t_10, t_8->len);
int64_t t_11 = ((int64_t *)t_8->p)[t_10];
v6 = t_11;
tn_arr * t_12 = v0->f1;
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_13), 0)) tn_panic(217, 6073352541, 0, 0);
int64_t t_14 = (int64_t)t_13;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)t_12->len, 0)) tn_panic(1, 6073352541, t_14, t_12->len);
int64_t t_15 = ((int64_t *)t_12->p)[t_14];
if (__builtin_expect((int32_t)t_15 != t_15, 0)) tn_panic(17, 6073352541, t_15, 4);
v7 = ((int32_t)t_15);
tn_arr * t_16 = v0->f1;
int64_t t_17 = ((int64_t)v5 + (int64_t)0);
if (__builtin_expect((uint64_t)t_17 >= (uint64_t)t_16->len, 0)) tn_panic(1, 6073352542, t_17, t_16->len);
int64_t t_18 = ((int64_t *)t_16->p)[t_17];
uint8_t t_19 = (t_18 != v1);
if (!t_19) {
t_19 = (v6 == INT64_C(-5));
}
uint8_t t_20 = t_19;
if (!t_20) {
t_20 = (v7 == 0);
}
if (t_20) {
continue;
}
int64_t t_21;
uint8_t t_22 = v2;
if (!t_22) {
t_22 = (v6 == INT64_C(-3));
}
uint8_t t_23 = t_22;
switch (t_23) {
case INT64_C(1):
{
S_gpu_Gpu * t_24 = v0->f0;
int64_t t_25 = f__bytes_post_store(t_24, v7);
t_21 = t_25;
break;
}
default: {
t_21 = INT64_C(-1);
break;
}
}
v8 = t_21;
int32_t t_26 = v3->f0;
int32_t t_27; if (__builtin_expect(__builtin_add_overflow(t_26, 1, &t_27), 0)) tn_panic(217, 6073352544, 0, 0);
v3->f0 = t_27;
if ((v8 < INT64_C(0))) {
int32_t t_28 = v3->f1;
int32_t t_29; if (__builtin_expect(__builtin_add_overflow(t_28, 1, &t_29), 0)) tn_panic(217, 6073352545, 0, 0);
v3->f1 = t_29;
}
int64_t t_30 = v3->f3;
int64_t t_31 = INT64_C(0);
int64_t t_32 = t_31 > v8 ? t_31 : v8;
v3->f3 = (t_30 + t_32);
if ((v6 == INT64_C(-3))) {
int32_t t_33 = v3->f2;
int32_t t_34; if (__builtin_expect(__builtin_add_overflow(t_33, 1, &t_34), 0)) tn_panic(217, 6073352548, 0, 0);
v3->f2 = t_34;
int64_t t_35 = v3->f4;
int64_t t_36 = INT64_C(0);
int64_t t_37 = t_36 > v8 ? t_36 : v8;
v3->f4 = (t_35 + t_37);
}
}

}

return v3;
}
static void f_count_memory(S_post_store_Store * v0, tn_arr * v1, tn_arr * v2, tn_arr * v3, tn_arr * v4) {
uint8_t v5;
int32_t v6;
int32_t v7;
int32_t v8;
int32_t v9;
int32_t v10;
int32_t v11;
int32_t v12;
S_post_store__Sum * v13;
uint8_t v14;
int32_t v15;
int32_t v16;
int32_t v17;
int32_t v18;
int32_t v19;
int64_t v20;
int64_t v21;
int32_t v22;
int32_t v23;
int32_t v24;
int32_t v25;
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
S_gpu_Gpu * t_2 = v0->f0;
uint8_t t_3 = f_healthy_gpu(t_2);
v5 = t_3;
int32_t t_4 = v1->len;
v6 = (t_4 / 3);
int32_t t_5; if (__builtin_expect(__builtin_mul_overflow(v6, 10, &t_5), 0)) tn_panic(217, 6073352567, 0, 0);
int32_t t_6 = t_5;
int64_t l_7 = v3->len; void *d_7 = (void *)v3->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, t_6, l_7), 1, 1.0)) {
for (v7 = 0; v7 < t_6; v7++) { 
int64_t t_8 = (int64_t)v7;
((int64_t *)d_7)[t_8] = INT64_C(0);
}
} else {
for (v7 = 0; v7 < t_6; v7++) { 
int64_t t_9 = (int64_t)v7;
if (__builtin_expect((uint64_t)t_9 >= (uint64_t)l_7, 0)) tn_panic(1, 6073352567, t_9, l_7);
((int64_t *)d_7)[t_9] = INT64_C(0);
}

}

int64_t l_10 = v4->len; void *d_10 = (void *)v4->p;
if (__builtin_expect_with_probability(tn_fits(INT64_C(0), 0, 11, l_10), 1, 1.0)) {
for (v8 = 0; v8 < 11; v8++) { 
int64_t t_11 = (int64_t)v8;
((int64_t *)d_10)[t_11] = INT64_C(0);
}
} else {
for (v8 = 0; v8 < 11; v8++) { 
int64_t t_12 = (int64_t)v8;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_10, 0)) tn_panic(1, 6073352568, t_12, l_10);
((int64_t *)d_10)[t_12] = INT64_C(0);
}

}

int32_t t_13 = v6;
int64_t l_14 = v1->len; void *d_14 = (void *)v1->p;
int64_t l_15 = v3->len; void *d_15 = (void *)v3->p;
{
for (v9 = 0; v9 < t_13; v9++) { 
int32_t t_16 = v6;
int64_t t_17 = INT64_C(0) * 3;
int64_t t_18 = 1;
int64_t t_19 = t_17 + t_18;
if (__builtin_expect_with_probability(tn_fits(t_19, (int64_t)(0) * 3, ((int64_t)(t_16) - 1) * 3 + 1, l_14), 1, 1.0)) {
for (v10 = 0; v10 < t_16; v10++) { 
int64_t t_20 = ((int64_t *)d_14)[(((int64_t)v10 * (int64_t)3) + (int64_t)1)];
int64_t t_21 = (((int64_t)v9 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_21 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_21, l_14);
int64_t t_22 = ((int64_t *)d_14)[t_21];
uint8_t t_23 = (t_20 == t_22);
if (t_23) {
int64_t t_24 = (((int64_t)v10 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_24 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_24, l_14);
int64_t t_25 = ((int64_t *)d_14)[t_24];
int64_t t_26 = (((int64_t)v9 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_26 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_26, l_14);
int64_t t_27 = ((int64_t *)d_14)[t_26];
t_23 = (t_25 == t_27);
}
if (t_23) {
int32_t t_28; if (__builtin_expect(__builtin_mul_overflow(v9, 10, &t_28), 0)) tn_panic(217, 6073352570, 0, 0);
int64_t t_29 = (int64_t)t_28;
if (__builtin_expect((uint64_t)t_29 >= (uint64_t)l_15, 0)) tn_panic(1, 6073352570, t_29, l_15);
int64_t t_30 = ((int64_t *)d_15)[t_29];
((int64_t *)d_15)[t_29] = (t_30 + INT64_C(1));
}
}
} else {
for (v10 = 0; v10 < t_16; v10++) { 
int64_t t_31 = (((int64_t)v10 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_31 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_31, l_14);
int64_t t_32 = ((int64_t *)d_14)[t_31];
int64_t t_33 = (((int64_t)v9 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_33 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_33, l_14);
int64_t t_34 = ((int64_t *)d_14)[t_33];
uint8_t t_35 = (t_32 == t_34);
if (t_35) {
int64_t t_36 = (((int64_t)v10 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_36 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_36, l_14);
int64_t t_37 = ((int64_t *)d_14)[t_36];
int64_t t_38 = (((int64_t)v9 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_38 >= (uint64_t)l_14, 0)) tn_panic(1, 6073352570, t_38, l_14);
int64_t t_39 = ((int64_t *)d_14)[t_38];
t_35 = (t_37 == t_39);
}
if (t_35) {
int32_t t_40; if (__builtin_expect(__builtin_mul_overflow(v9, 10, &t_40), 0)) tn_panic(217, 6073352570, 0, 0);
int64_t t_41 = (int64_t)t_40;
if (__builtin_expect((uint64_t)t_41 >= (uint64_t)l_15, 0)) tn_panic(1, 6073352570, t_41, l_15);
int64_t t_42 = ((int64_t *)d_15)[t_41];
((int64_t *)d_15)[t_41] = (t_42 + INT64_C(1));
}
}

}

}

}

tn_arr * t_43 = v0->f1;
int64_t t_44 = (int64_t)0;
if (__builtin_expect((uint64_t)t_44 >= (uint64_t)t_43->len, 0)) tn_panic(1, 6073352572, t_44, t_43->len);
int64_t t_45 = ((int64_t *)t_43->p)[t_44];
if (__builtin_expect((int32_t)t_45 != t_45, 0)) tn_panic(17, 6073352572, t_45, 4);
int32_t t_46 = ((int32_t)t_45);
int64_t l_47 = v4->len; void *d_47 = (void *)v4->p;
int64_t l_48 = v1->len; void *d_48 = (void *)v1->p;
int64_t l_49 = v3->len; void *d_49 = (void *)v3->p;
char *m_50 = tn_mark();
int64_t dr_51 = tn_del_in();
{
for (v11 = 0; v11 < t_46; v11++) { tn_release(m_50); tn_del_round(dr_51);
int32_t t_52; if (__builtin_expect(__builtin_mul_overflow(v11, 9, &t_52), 0)) tn_panic(217, 6073352573, 0, 0);
int32_t t_53; if (__builtin_expect(__builtin_add_overflow(4, t_52, &t_53), 0)) tn_panic(217, 6073352573, 0, 0);
v12 = t_53;
tn_arr * t_54 = v0->f1;
int32_t t_55; if (__builtin_expect(__builtin_add_overflow(v12, 1, &t_55), 0)) tn_panic(217, 6073352574, 0, 0);
int64_t t_56 = (int64_t)t_55;
if (__builtin_expect((uint64_t)t_56 >= (uint64_t)t_54->len, 0)) tn_panic(1, 6073352574, t_56, t_54->len);
int64_t t_57 = ((int64_t *)t_54->p)[t_56];
uint8_t t_58 = (t_57 != INT64_C(-5));
if (!t_58) {
tn_arr * t_59 = v0->f1;
int32_t t_60; if (__builtin_expect(__builtin_add_overflow(v12, 7, &t_60), 0)) tn_panic(217, 6073352574, 0, 0);
int64_t t_61 = (int64_t)t_60;
if (__builtin_expect((uint64_t)t_61 >= (uint64_t)t_59->len, 0)) tn_panic(1, 6073352574, t_61, t_59->len);
int64_t t_62 = ((int64_t *)t_59->p)[t_61];
t_58 = (t_62 != INT64_C(0));
}
if (t_58) {
continue;
}
tn_arr * t_63 = v0->f1;
int64_t t_64 = ((int64_t)v12 + (int64_t)0);
if (__builtin_expect((uint64_t)t_64 >= (uint64_t)t_63->len, 0)) tn_panic(1, 6073352575, t_64, t_63->len);
int64_t t_65 = ((int64_t *)t_63->p)[t_64];
S_post_store__Sum * t_66 = f__of_size(v0, t_65, v5);
v13 = t_66;
int64_t t_67 = (int64_t)0;
if (__builtin_expect((uint64_t)t_67 >= (uint64_t)l_47, 0)) tn_panic(1, 6073352576, t_67, l_47);
int64_t t_68 = ((int64_t *)d_47)[t_67];
((int64_t *)d_47)[t_67] = (t_68 + INT64_C(1));
int64_t t_69 = (int64_t)2;
if (__builtin_expect((uint64_t)t_69 >= (uint64_t)l_47, 0)) tn_panic(1, 6073352577, t_69, l_47);
int64_t t_70 = ((int64_t *)d_47)[t_69];
int32_t t_71 = v13->f0;
((int64_t *)d_47)[t_69] = (t_70 + ((int64_t)t_71));
int64_t t_72 = (int64_t)3;
if (__builtin_expect((uint64_t)t_72 >= (uint64_t)l_47, 0)) tn_panic(1, 6073352578, t_72, l_47);
int64_t t_73 = ((int64_t *)d_47)[t_72];
int32_t t_74 = v13->f1;
((int64_t *)d_47)[t_72] = (t_73 + ((int64_t)t_74));
int64_t t_75 = (int64_t)5;
if (__builtin_expect((uint64_t)t_75 >= (uint64_t)l_47, 0)) tn_panic(1, 6073352579, t_75, l_47);
int64_t t_76 = ((int64_t *)d_47)[t_75];
int64_t t_77 = v13->f3;
((int64_t *)d_47)[t_75] = (t_76 + t_77);
v14 = 0;
int32_t t_78 = v6;
int64_t t_79 = INT64_C(0) * 3;
int64_t t_80 = 1;
int64_t t_81 = t_79 + t_80;
if (__builtin_expect_with_probability(tn_fits(t_81, (int64_t)(0) * 3, ((int64_t)(t_78) - 1) * 3 + 1, l_48), 1, 1.0)) {
for (v15 = 0; v15 < t_78; v15++) { 
int64_t t_82 = ((int64_t *)d_48)[(((int64_t)v15 * (int64_t)3) + (int64_t)1)];
tn_arr * t_83 = v0->f1;
int32_t t_84; if (__builtin_expect(__builtin_add_overflow(v12, 3, &t_84), 0)) tn_panic(217, 6073352582, 0, 0);
int64_t t_85 = (int64_t)t_84;
if (__builtin_expect((uint64_t)t_85 >= (uint64_t)t_83->len, 0)) tn_panic(1, 6073352582, t_85, t_83->len);
int64_t t_86 = ((int64_t *)t_83->p)[t_85];
uint8_t t_87 = (t_82 != t_86);
if (!t_87) {
int64_t t_88 = (((int64_t)v15 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_88 >= (uint64_t)l_48, 0)) tn_panic(1, 6073352582, t_88, l_48);
int64_t t_89 = ((int64_t *)d_48)[t_88];
tn_arr * t_90 = v0->f1;
int32_t t_91; if (__builtin_expect(__builtin_add_overflow(v12, 4, &t_91), 0)) tn_panic(217, 6073352582, 0, 0);
int64_t t_92 = (int64_t)t_91;
if (__builtin_expect((uint64_t)t_92 >= (uint64_t)t_90->len, 0)) tn_panic(1, 6073352582, t_92, t_90->len);
int64_t t_93 = ((int64_t *)t_90->p)[t_92];
t_87 = (t_89 != t_93);
}
if (t_87) {
continue;
}
v14 = 1;
int32_t t_94; if (__builtin_expect(__builtin_mul_overflow(v15, 10, &t_94), 0)) tn_panic(217, 6073352584, 0, 0);
v16 = t_94;
int32_t t_95; if (__builtin_expect(__builtin_add_overflow(v16, 1, &t_95), 0)) tn_panic(217, 6073352585, 0, 0);
int64_t t_96 = (int64_t)t_95;
int32_t t_97 = v13->f0;
if (__builtin_expect((uint64_t)t_96 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352585, t_96, l_49);
((int64_t *)d_49)[t_96] = ((int64_t)t_97);
int32_t t_98; if (__builtin_expect(__builtin_add_overflow(v16, 4, &t_98), 0)) tn_panic(217, 6073352586, 0, 0);
int64_t t_99 = (int64_t)t_98;
int32_t t_100 = v13->f1;
if (__builtin_expect((uint64_t)t_99 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352586, t_99, l_49);
((int64_t *)d_49)[t_99] = ((int64_t)t_100);
int32_t t_101; if (__builtin_expect(__builtin_add_overflow(v16, 5, &t_101), 0)) tn_panic(217, 6073352587, 0, 0);
int64_t t_102 = (int64_t)t_101;
int64_t t_103 = v13->f3;
if (__builtin_expect((uint64_t)t_102 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352587, t_102, l_49);
((int64_t *)d_49)[t_102] = t_103;
int32_t t_104; if (__builtin_expect(__builtin_add_overflow(v16, 8, &t_104), 0)) tn_panic(217, 6073352588, 0, 0);
int64_t t_105 = (int64_t)t_104;
int64_t t_106 = v13->f4;
if (__builtin_expect((uint64_t)t_105 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352588, t_105, l_49);
((int64_t *)d_49)[t_105] = t_106;
int32_t t_107; if (__builtin_expect(__builtin_add_overflow(v16, 9, &t_107), 0)) tn_panic(217, 6073352589, 0, 0);
int64_t t_108 = (int64_t)t_107;
int32_t t_109 = v13->f2;
if (__builtin_expect((uint64_t)t_108 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352589, t_108, l_49);
((int64_t *)d_49)[t_108] = ((int64_t)t_109);
}
} else {
for (v15 = 0; v15 < t_78; v15++) { 
int64_t t_110 = (((int64_t)v15 * (int64_t)3) + (int64_t)1);
if (__builtin_expect((uint64_t)t_110 >= (uint64_t)l_48, 0)) tn_panic(1, 6073352582, t_110, l_48);
int64_t t_111 = ((int64_t *)d_48)[t_110];
tn_arr * t_112 = v0->f1;
int32_t t_113; if (__builtin_expect(__builtin_add_overflow(v12, 3, &t_113), 0)) tn_panic(217, 6073352582, 0, 0);
int64_t t_114 = (int64_t)t_113;
if (__builtin_expect((uint64_t)t_114 >= (uint64_t)t_112->len, 0)) tn_panic(1, 6073352582, t_114, t_112->len);
int64_t t_115 = ((int64_t *)t_112->p)[t_114];
uint8_t t_116 = (t_111 != t_115);
if (!t_116) {
int64_t t_117 = (((int64_t)v15 * (int64_t)3) + (int64_t)2);
if (__builtin_expect((uint64_t)t_117 >= (uint64_t)l_48, 0)) tn_panic(1, 6073352582, t_117, l_48);
int64_t t_118 = ((int64_t *)d_48)[t_117];
tn_arr * t_119 = v0->f1;
int32_t t_120; if (__builtin_expect(__builtin_add_overflow(v12, 4, &t_120), 0)) tn_panic(217, 6073352582, 0, 0);
int64_t t_121 = (int64_t)t_120;
if (__builtin_expect((uint64_t)t_121 >= (uint64_t)t_119->len, 0)) tn_panic(1, 6073352582, t_121, t_119->len);
int64_t t_122 = ((int64_t *)t_119->p)[t_121];
t_116 = (t_118 != t_122);
}
if (t_116) {
continue;
}
v14 = 1;
int32_t t_123; if (__builtin_expect(__builtin_mul_overflow(v15, 10, &t_123), 0)) tn_panic(217, 6073352584, 0, 0);
v16 = t_123;
int32_t t_124; if (__builtin_expect(__builtin_add_overflow(v16, 1, &t_124), 0)) tn_panic(217, 6073352585, 0, 0);
int64_t t_125 = (int64_t)t_124;
int32_t t_126 = v13->f0;
if (__builtin_expect((uint64_t)t_125 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352585, t_125, l_49);
((int64_t *)d_49)[t_125] = ((int64_t)t_126);
int32_t t_127; if (__builtin_expect(__builtin_add_overflow(v16, 4, &t_127), 0)) tn_panic(217, 6073352586, 0, 0);
int64_t t_128 = (int64_t)t_127;
int32_t t_129 = v13->f1;
if (__builtin_expect((uint64_t)t_128 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352586, t_128, l_49);
((int64_t *)d_49)[t_128] = ((int64_t)t_129);
int32_t t_130; if (__builtin_expect(__builtin_add_overflow(v16, 5, &t_130), 0)) tn_panic(217, 6073352587, 0, 0);
int64_t t_131 = (int64_t)t_130;
int64_t t_132 = v13->f3;
if (__builtin_expect((uint64_t)t_131 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352587, t_131, l_49);
((int64_t *)d_49)[t_131] = t_132;
int32_t t_133; if (__builtin_expect(__builtin_add_overflow(v16, 8, &t_133), 0)) tn_panic(217, 6073352588, 0, 0);
int64_t t_134 = (int64_t)t_133;
int64_t t_135 = v13->f4;
if (__builtin_expect((uint64_t)t_134 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352588, t_134, l_49);
((int64_t *)d_49)[t_134] = t_135;
int32_t t_136; if (__builtin_expect(__builtin_add_overflow(v16, 9, &t_136), 0)) tn_panic(217, 6073352589, 0, 0);
int64_t t_137 = (int64_t)t_136;
int32_t t_138 = v13->f2;
if (__builtin_expect((uint64_t)t_137 >= (uint64_t)l_49, 0)) tn_panic(1, 6073352589, t_137, l_49);
((int64_t *)d_49)[t_137] = ((int64_t)t_138);
}

}

if ((!v14)) {
int64_t t_139 = (int64_t)1;
if (__builtin_expect((uint64_t)t_139 >= (uint64_t)l_47, 0)) tn_panic(1, 6073352592, t_139, l_47);
int64_t t_140 = ((int64_t *)d_47)[t_139];
((int64_t *)d_47)[t_139] = (t_140 + INT64_C(1));
int64_t t_141 = (int64_t)6;
if (__builtin_expect((uint64_t)t_141 >= (uint64_t)l_47, 0)) tn_panic(1, 6073352593, t_141, l_47);
int64_t t_142 = ((int64_t *)d_47)[t_141];
int64_t t_143 = v13->f3;
((int64_t *)d_47)[t_141] = (t_142 + t_143);
}
}
tn_release(m_50); tn_del_round(dr_51);
}
 tn_del_out(dr_51);
int32_t t_144 = v2->len;
int32_t t_145 = (t_144 / 3);
int64_t l_146 = v2->len; void *d_146 = (void *)v2->p;
int64_t l_147 = v4->len; void *d_147 = (void *)v4->p;
int64_t l_148 = v1->len; void *d_148 = (void *)v1->p;
int64_t l_149 = v3->len; void *d_149 = (void *)v3->p;
{
for (v17 = 0; v17 < t_145; v17++) { 
int64_t t_150 = (((int64_t)3 * (int64_t)v17) + (int64_t)2);
if (__builtin_expect((uint64_t)t_150 >= (uint64_t)l_146, 0)) tn_panic(1, 6073352597, t_150, l_146);
int64_t t_151 = ((int64_t *)d_146)[t_150];
if (__builtin_expect((int32_t)t_151 != t_151, 0)) tn_panic(17, 6073352597, t_151, 4);
v18 = ((int32_t)t_151);
if ((v18 == 0)) {
continue;
}
int64_t t_152 = (((int64_t)3 * (int64_t)v17) + (int64_t)1);
if (__builtin_expect((uint64_t)t_152 >= (uint64_t)l_146, 0)) tn_panic(1, 6073352599, t_152, l_146);
int64_t t_153 = ((int64_t *)d_146)[t_152];
if (__builtin_expect((int32_t)t_153 != t_153, 0)) tn_panic(17, 6073352599, t_153, 4);
v19 = ((int32_t)t_153);
int64_t t_154;
uint8_t t_155 = v5;
switch (t_155) {
case INT64_C(1):
{
S_gpu_Gpu * t_156 = v0->f0;
int64_t t_157 = f__bytes_post_store(t_156, v18);
t_154 = t_157;
break;
}
default: {
t_154 = INT64_C(-1);
break;
}
}
v20 = t_154;
int64_t t_158 = INT64_C(0);
int64_t t_159 = t_158 > v20 ? t_158 : v20;
v21 = t_159;
int64_t t_160 = (int64_t)2;
if (__builtin_expect((uint64_t)t_160 >= (uint64_t)l_147, 0)) tn_panic(1, 6073352602, t_160, l_147);
int64_t t_161 = ((int64_t *)d_147)[t_160];
((int64_t *)d_147)[t_160] = (t_161 + INT64_C(1));
if ((v20 < INT64_C(0))) {
int64_t t_162 = (int64_t)3;
if (__builtin_expect((uint64_t)t_162 >= (uint64_t)l_147, 0)) tn_panic(1, 6073352603, t_162, l_147);
int64_t t_163 = ((int64_t *)d_147)[t_162];
((int64_t *)d_147)[t_162] = (t_163 + INT64_C(1));
}
if ((v19 == 2)) {
int64_t t_164 = (int64_t)9;
if (__builtin_expect((uint64_t)t_164 >= (uint64_t)l_147, 0)) tn_panic(1, 6073352605, t_164, l_147);
int64_t t_165 = ((int64_t *)d_147)[t_164];
((int64_t *)d_147)[t_164] = (t_165 + v21);
continue;
}
int64_t t_166 = (int64_t)7;
if (__builtin_expect((uint64_t)t_166 >= (uint64_t)l_147, 0)) tn_panic(1, 6073352608, t_166, l_147);
int64_t t_167 = ((int64_t *)d_147)[t_166];
((int64_t *)d_147)[t_166] = (t_167 + v21);
if ((v19 == 1)) {
int64_t t_168 = (int64_t)8;
if (__builtin_expect((uint64_t)t_168 >= (uint64_t)l_147, 0)) tn_panic(1, 6073352609, t_168, l_147);
int64_t t_169 = ((int64_t *)d_147)[t_168];
((int64_t *)d_147)[t_168] = (t_169 + v21);
}
int32_t t_170 = v6;
int64_t t_171 = INT64_C(0) * 3;
if (__builtin_expect_with_probability(tn_fits(t_171, (int64_t)(0) * 3, ((int64_t)(t_170) - 1) * 3 + 1, l_148), 1, 1.0)) {
for (v22 = 0; v22 < t_170; v22++) { 
int64_t t_172 = ((int64_t *)d_148)[((int64_t)v22 * (int64_t)3)];
int64_t t_173 = ((int64_t)3 * (int64_t)v17);
if (__builtin_expect((uint64_t)t_173 >= (uint64_t)l_146, 0)) tn_panic(1, 6073352611, t_173, l_146);
int64_t t_174 = ((int64_t *)d_146)[t_173];
if ((t_172 != t_174)) {
continue;
}
int32_t t_175; if (__builtin_expect(__builtin_mul_overflow(v22, 10, &t_175), 0)) tn_panic(217, 6073352612, 0, 0);
v23 = t_175;
int32_t t_176;
uint8_t t_177 = (v19 == 1);
switch (t_177) {
case INT64_C(1):
{
t_176 = 3;
break;
}
default: {
t_176 = 2;
break;
}
}
int32_t t_178; if (__builtin_expect(__builtin_add_overflow(v23, t_176, &t_178), 0)) tn_panic(217, 6073352613, 0, 0);
int64_t t_179 = (int64_t)t_178;
if (__builtin_expect((uint64_t)t_179 >= (uint64_t)l_149, 0)) tn_panic(1, 6073352613, t_179, l_149);
int64_t t_180 = ((int64_t *)d_149)[t_179];
((int64_t *)d_149)[t_179] = (t_180 + INT64_C(1));
int32_t t_181;
uint8_t t_182 = (v19 == 1);
switch (t_182) {
case INT64_C(1):
{
t_181 = 7;
break;
}
default: {
t_181 = 6;
break;
}
}
int32_t t_183; if (__builtin_expect(__builtin_add_overflow(v23, t_181, &t_183), 0)) tn_panic(217, 6073352614, 0, 0);
int64_t t_184 = (int64_t)t_183;
if (__builtin_expect((uint64_t)t_184 >= (uint64_t)l_149, 0)) tn_panic(1, 6073352614, t_184, l_149);
int64_t t_185 = ((int64_t *)d_149)[t_184];
((int64_t *)d_149)[t_184] = (t_185 + v21);
if ((v20 < INT64_C(0))) {
int32_t t_186; if (__builtin_expect(__builtin_add_overflow(v23, 4, &t_186), 0)) tn_panic(217, 6073352615, 0, 0);
int64_t t_187 = (int64_t)t_186;
if (__builtin_expect((uint64_t)t_187 >= (uint64_t)l_149, 0)) tn_panic(1, 6073352615, t_187, l_149);
int64_t t_188 = ((int64_t *)d_149)[t_187];
((int64_t *)d_149)[t_187] = (t_188 + INT64_C(1));
}
}
} else {
for (v22 = 0; v22 < t_170; v22++) { 
int64_t t_189 = ((int64_t)v22 * (int64_t)3);
if (__builtin_expect((uint64_t)t_189 >= (uint64_t)l_148, 0)) tn_panic(1, 6073352611, t_189, l_148);
int64_t t_190 = ((int64_t *)d_148)[t_189];
int64_t t_191 = ((int64_t)3 * (int64_t)v17);
if (__builtin_expect((uint64_t)t_191 >= (uint64_t)l_146, 0)) tn_panic(1, 6073352611, t_191, l_146);
int64_t t_192 = ((int64_t *)d_146)[t_191];
if ((t_190 != t_192)) {
continue;
}
int32_t t_193; if (__builtin_expect(__builtin_mul_overflow(v22, 10, &t_193), 0)) tn_panic(217, 6073352612, 0, 0);
v23 = t_193;
int32_t t_194;
uint8_t t_195 = (v19 == 1);
switch (t_195) {
case INT64_C(1):
{
t_194 = 3;
break;
}
default: {
t_194 = 2;
break;
}
}
int32_t t_196; if (__builtin_expect(__builtin_add_overflow(v23, t_194, &t_196), 0)) tn_panic(217, 6073352613, 0, 0);
int64_t t_197 = (int64_t)t_196;
if (__builtin_expect((uint64_t)t_197 >= (uint64_t)l_149, 0)) tn_panic(1, 6073352613, t_197, l_149);
int64_t t_198 = ((int64_t *)d_149)[t_197];
((int64_t *)d_149)[t_197] = (t_198 + INT64_C(1));
int32_t t_199;
uint8_t t_200 = (v19 == 1);
switch (t_200) {
case INT64_C(1):
{
t_199 = 7;
break;
}
default: {
t_199 = 6;
break;
}
}
int32_t t_201; if (__builtin_expect(__builtin_add_overflow(v23, t_199, &t_201), 0)) tn_panic(217, 6073352614, 0, 0);
int64_t t_202 = (int64_t)t_201;
if (__builtin_expect((uint64_t)t_202 >= (uint64_t)l_149, 0)) tn_panic(1, 6073352614, t_202, l_149);
int64_t t_203 = ((int64_t *)d_149)[t_202];
((int64_t *)d_149)[t_202] = (t_203 + v21);
if ((v20 < INT64_C(0))) {
int32_t t_204; if (__builtin_expect(__builtin_add_overflow(v23, 4, &t_204), 0)) tn_panic(217, 6073352615, 0, 0);
int64_t t_205 = (int64_t)t_204;
if (__builtin_expect((uint64_t)t_205 >= (uint64_t)l_149, 0)) tn_panic(1, 6073352615, t_205, l_149);
int64_t t_206 = ((int64_t *)d_149)[t_205];
((int64_t *)d_149)[t_205] = (t_206 + INT64_C(1));
}
}

}

}

}

int64_t t_207 = (int64_t)4;
int64_t t_208 = (int64_t)5;
if (__builtin_expect((uint64_t)t_208 >= (uint64_t)v4->len, 0)) tn_panic(1, 6073352618, t_208, v4->len);
int64_t t_209 = ((int64_t *)v4->p)[t_208];
int64_t t_210 = (int64_t)7;
if (__builtin_expect((uint64_t)t_210 >= (uint64_t)v4->len, 0)) tn_panic(1, 6073352618, t_210, v4->len);
int64_t t_211 = ((int64_t *)v4->p)[t_210];
int64_t t_212 = (int64_t)9;
if (__builtin_expect((uint64_t)t_212 >= (uint64_t)v4->len, 0)) tn_panic(1, 6073352618, t_212, v4->len);
int64_t t_213 = ((int64_t *)v4->p)[t_212];
if (__builtin_expect((uint64_t)t_207 >= (uint64_t)v4->len, 0)) tn_panic(1, 6073352618, t_207, v4->len);
((int64_t *)v4->p)[t_207] = ((t_209 + t_211) + t_213);
tn_arr * t_214 = v0->f1;
int64_t t_215 = (int64_t)0;
if (__builtin_expect((uint64_t)t_215 >= (uint64_t)t_214->len, 0)) tn_panic(1, 6073352619, t_215, t_214->len);
int64_t t_216 = ((int64_t *)t_214->p)[t_215];
if (__builtin_expect((int32_t)t_216 != t_216, 0)) tn_panic(17, 6073352619, t_216, 4);
int32_t t_217 = ((int32_t)t_216);
int64_t l_218 = v4->len; void *d_218 = (void *)v4->p;
{
for (v24 = 0; v24 < t_217; v24++) { 
int32_t t_219; if (__builtin_expect(__builtin_mul_overflow(v24, 9, &t_219), 0)) tn_panic(217, 6073352620, 0, 0);
int32_t t_220; if (__builtin_expect(__builtin_add_overflow(4, t_219, &t_220), 0)) tn_panic(217, 6073352620, 0, 0);
v25 = t_220;
tn_arr * t_221 = v0->f1;
int32_t t_222; if (__builtin_expect(__builtin_add_overflow(v25, 1, &t_222), 0)) tn_panic(217, 6073352621, 0, 0);
int64_t t_223 = (int64_t)t_222;
if (__builtin_expect((uint64_t)t_223 >= (uint64_t)t_221->len, 0)) tn_panic(1, 6073352621, t_223, t_221->len);
int64_t t_224 = ((int64_t *)t_221->p)[t_223];
uint8_t t_225 = (t_224 == INT64_C(-4));
if (t_225) {
tn_arr * t_226 = v0->f1;
int32_t t_227; if (__builtin_expect(__builtin_add_overflow(v25, 7, &t_227), 0)) tn_panic(217, 6073352621, 0, 0);
int64_t t_228 = (int64_t)t_227;
if (__builtin_expect((uint64_t)t_228 >= (uint64_t)t_226->len, 0)) tn_panic(1, 6073352621, t_228, t_226->len);
int64_t t_229 = ((int64_t *)t_226->p)[t_228];
t_225 = (t_229 == INT64_C(1));
}
if (t_225) {
int64_t t_230 = (int64_t)10;
if (__builtin_expect((uint64_t)t_230 >= (uint64_t)l_218, 0)) tn_panic(1, 6073352621, t_230, l_218);
int64_t t_231 = ((int64_t *)d_218)[t_230];
S_gpu_Gpu * t_232 = v0->f0;
tn_arr * t_233 = v0->f1;
int32_t t_234; if (__builtin_expect(__builtin_add_overflow(v25, 2, &t_234), 0)) tn_panic(217, 6073352621, 0, 0);
int64_t t_235 = (int64_t)t_234;
if (__builtin_expect((uint64_t)t_235 >= (uint64_t)t_233->len, 0)) tn_panic(1, 6073352621, t_235, t_233->len);
int64_t t_236 = ((int64_t *)t_233->p)[t_235];
if (__builtin_expect((int32_t)t_236 != t_236, 0)) tn_panic(17, 6073352621, t_236, 4);
int64_t t_237 = f__bytes_post_store(t_232, ((int32_t)t_236));
int64_t t_238 = INT64_C(0);
int64_t t_239 = t_238 > t_237 ? t_238 : t_237;
if (__builtin_expect((uint64_t)t_230 >= (uint64_t)l_218, 0)) tn_panic(1, 6073352621, t_230, l_218);
((int64_t *)d_218)[t_230] = (t_231 + t_239);
}
}

}

tn_release(mark); tn_del_out(dr_1);
}
static inline int32_t f_pixel_bytes_gpu_owned(int32_t v0) {
int32_t t_1;
int32_t t_2 = v0;
switch (t_2) {
case INT64_C(1):
{
t_1 = 1;
break;
}
case INT64_C(20):
case INT64_C(12):
{
t_1 = 8;
break;
}
case INT64_C(3):
{
t_1 = 16;
break;
}
case INT64_C(19):
case INT64_C(0):
case INT64_C(11):
case INT64_C(2):
{
t_1 = 4;
break;
}
default: {
t_1 = 0;
break;
}
}
return t_1;
}
static inline void f_copy_core(tn_arr * v0, tn_str * v1, int64_t v2) { x_fdg_encoding_copy(v0->p, (const char *)v1->d, v2); }
static inline S_gpu_draw_TextureDesc * f_texture_desc(int32_t v0, int32_t v1, int32_t v2, int32_t v3, tn_str * v4) {
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4623, 16156459124);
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
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16156459128, t_7, 4);
int32_t t_8 = ((int32_t)t_7);
tn_release(mark); tn_del_out(dr_1); return t_8;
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
tn_arr * t_12 = tn_del_arr_new(0, 10, 8, 4627, 16156459137);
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
tn_del_alive(v2, 0, 16156459140);
if (__builtin_expect(v2->len == v2->cap, 0)) tn_grow(v2, 8);
((int64_t *)v2->p)[v2->len++] = ((int64_t)v4);
v3 = (v3 + ((int64_t)v4));
}


if (__builtin_expect(!(v3 <= v1), 0)) tn_assert_cmp(16156459143, tn_str_int(v3), tn_str_int(v1));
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
tn_arr * t_2 = tn_arr_fill(5, &(int64_t){ INT64_C(0) }, 8, 16156459218);
v2 = t_2;
void * t_3 = v0->f0;
int64_t t_4 = f_answer_gpu(t_3, 67, ((int64_t)v1), INT64_C(0), v2, INT64_C(40));
if ((t_4 == INT64_C(0))) {
E_5baa3b28 t_5 = ((E_5baa3b28){ .tag = 1 });
tn_release(mark); tn_del_out(dr_1); return t_5;
}
int64_t t_6 = (int64_t)0;
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)v2->len, 0)) tn_panic(1, 16156459220, t_6, v2->len);
int64_t t_7 = ((int64_t *)v2->p)[t_6];
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 16156459220, t_7, 4);
int64_t t_8 = (int64_t)1;
if (__builtin_expect((uint64_t)t_8 >= (uint64_t)v2->len, 0)) tn_panic(1, 16156459220, t_8, v2->len);
int64_t t_9 = ((int64_t *)v2->p)[t_8];
if (__builtin_expect((int32_t)t_9 != t_9, 0)) tn_panic(17, 16156459220, t_9, 4);
int64_t t_10 = (int64_t)2;
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)v2->len, 0)) tn_panic(1, 16156459220, t_10, v2->len);
int64_t t_11 = ((int64_t *)v2->p)[t_10];
if (__builtin_expect((int32_t)t_11 != t_11, 0)) tn_panic(17, 16156459220, t_11, 4);
int64_t t_12 = (int64_t)3;
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)v2->len, 0)) tn_panic(1, 16156459220, t_12, v2->len);
int64_t t_13 = ((int64_t *)v2->p)[t_12];
if (__builtin_expect((int32_t)t_13 != t_13, 0)) tn_panic(17, 16156459220, t_13, 4);
int64_t t_14 = (int64_t)4;
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v2->len, 0)) tn_panic(1, 16156459220, t_14, v2->len);
int64_t t_15 = ((int64_t *)v2->p)[t_14];
S_gpu_draw_TextureInfo t_16 = (S_gpu_draw_TextureInfo){ .f0 = ((int32_t)t_7), .f1 = ((int32_t)t_9), .f2 = ((int32_t)t_11), .f3 = ((int32_t)t_13), .f4 = (t_15 != INT64_C(0)) };
E_5baa3b28 t_17 = ((E_5baa3b28){ .tag = 0, .v0_0 = t_16 });
tn_release(mark); tn_del_out(dr_1); return t_17;
}
static inline uint8_t f_copy_color(S_gpu_Gpu * v0, int32_t v1, int32_t v2) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 69, ((int64_t)v1), ((int64_t)v2));
return (t_2 != INT64_C(0));
}
static inline S_gpu_draw_PassDesc * f_pass_desc(int32_t v0, int32_t v1) {
S_gpu_draw_PassDesc * t_1 = tn_alloc(sizeof(S_gpu_draw_PassDesc));
t_1->f0 = v0;
t_1->f1 = v1;
t_1->f2 = 1;
t_1->f3 = 1;
t_1->f4 = (0.1f);
t_1->f5 = (0.1f);
t_1->f6 = (0.12f);
t_1->f7 = (1.0f);
t_1->f8 = (1.0f);
t_1->f9 = 0;
return t_1;
}
static void f_begin_pass(S_gpu_Gpu * v0, S_gpu_draw_PassDesc * v1) {
char *mark = tn_mark();
int64_t dr_1 = tn_del_in();
void * t_2 = v0->f0;
int32_t t_3 = v1->f0;
int32_t t_4 = v1->f1;
uint8_t t_5 = v1->f2;
int64_t t_6 = f_yes_gpu(t_5);
uint8_t t_7 = v1->f3;
int64_t t_8 = f_yes_gpu(t_7);
uint8_t t_9 = v1->f9;
int64_t t_10 = f_yes_gpu(t_9);
float t_11 = v1->f4;
int64_t t_12 = f_bits_gpu(t_11);
float t_13 = v1->f5;
int64_t t_14 = f_bits_gpu(t_13);
float t_15 = v1->f6;
int64_t t_16 = f_bits_gpu(t_15);
float t_17 = v1->f7;
int64_t t_18 = f_bits_gpu(t_17);
float t_19 = v1->f8;
int64_t t_20 = f_bits_gpu(t_19);
tn_arr * t_21 = tn_del_arr_new(0, 10, 8, 4627, 16156459477);
((int64_t *)t_21->p)[0] = ((int64_t)t_3);
((int64_t *)t_21->p)[1] = ((int64_t)t_4);
((int64_t *)t_21->p)[2] = t_6;
((int64_t *)t_21->p)[3] = t_8;
((int64_t *)t_21->p)[4] = t_10;
((int64_t *)t_21->p)[5] = t_12;
((int64_t *)t_21->p)[6] = t_14;
((int64_t *)t_21->p)[7] = t_16;
((int64_t *)t_21->p)[8] = t_18;
((int64_t *)t_21->p)[9] = t_20;
int64_t t_22 = f_row_gpu(t_2, 85, INT64_C(0), INT64_C(0), t_21);
tn_release(mark); tn_del_out(dr_1);
}
static void f_end_pass(S_gpu_Gpu * v0) {
void * t_1 = v0->f0;
int64_t t_2 = f_ask_gpu(t_1, 87, INT64_C(0), INT64_C(0));
}
static void f_viewport(S_gpu_Gpu * v0, int32_t v1, int32_t v2, int32_t v3, int32_t v4) {
void * t_1 = v0->f0;
int64_t t_2 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_3 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
uint8_t t_4 = f_set_gpu_list(t_1, 8, INT64_C(0), t_2, t_3);
if ((!t_4)) {
void * t_5 = v0->f0;
int64_t t_6 = f_pair_gpu(((int64_t)v1), ((int64_t)v2));
int64_t t_7 = f_pair_gpu(((int64_t)v3), ((int64_t)v4));
int64_t t_8 = f_ask_gpu(t_5, 88, t_6, t_7);
}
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
static void f_draw_gpu_draw(S_gpu_Gpu * v0, int64_t v1, int64_t v2) {
void * t_1 = v0->f0;
uint8_t t_2 = f_act_gpu_list(t_1, 5, v1, (v2 & INT64_C(4294967295)), INT64_C(0));
if ((!t_2)) {
void * t_3 = v0->f0;
int64_t t_4 = f_ask_gpu(t_3, 96, v1, v2);
}
}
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
if (tn_counts_in(v2, INT64_C(1), 0, t_13)) {
for (v4 = 0; v4 < t_13; v4++) { 
tn_str * t_14 = v0->f0;
int64_t t_15 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_15 >= (uint64_t)t_14->len, 0)) tn_panic(1, 16894656546, t_15, t_14->len);
int32_t t_16 = (uint8_t)t_14->d[t_15];
if ((t_16 == 10)) {
v2 = (v2 + 1);
v3 = 1;
} else {
int32_t t_17; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_17), 0)) tn_panic(217, 16894656550, 0, 0);
v3 = t_17;
}
}
} else {
for (v4 = 0; v4 < t_13; v4++) { 
tn_str * t_18 = v0->f0;
int64_t t_19 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_19 >= (uint64_t)t_18->len, 0)) tn_panic(1, 16894656546, t_19, t_18->len);
int32_t t_20 = (uint8_t)t_18->d[t_19];
if ((t_20 == 10)) {
int32_t t_21; if (__builtin_expect(__builtin_add_overflow(v2, 1, &t_21), 0)) tn_panic(217, 16894656547, 0, 0);
v2 = t_21;
v3 = 1;
} else {
int32_t t_22; if (__builtin_expect(__builtin_add_overflow(v3, 1, &t_22), 0)) tn_panic(217, 16894656550, 0, 0);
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
if (__builtin_expect((uint64_t)t_10 >= (uint64_t)t_8->len, 0)) tn_panic(1, 16894656561, t_10, t_8->len);
int32_t t_11 = (uint8_t)t_8->d[t_10];
tn_str * t_12 = tn_chr(t_11, 16894656561);
static const struct { int32_t len; char d[2]; } s_13 = { 1, { 96,0 } };
tn_str * t_14 = tn_concat_n((tn_str *[]){ ((tn_str *)&s_6), v1, ((tn_str *)&s_7), t_12, ((tn_str *)&s_13) }, 5);
tn_ks = ks; tn_ksd = ksd;
f_fail(v0, t_14);
}
}
static inline uint8_t f_close_core(S_json_Reader * v0) {
int32_t t_1 = v0->f1;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(t_1, 1, &t_2), 0)) tn_panic(217, 16894656566, 0, 0);
v0->f1 = t_2;
int32_t t_3 = v0->f4;
int32_t t_4; if (__builtin_expect(__builtin_sub_overflow(t_3, 1, &t_4), 0)) tn_panic(217, 16894656567, 0, 0);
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
if (__builtin_expect((int32_t)t_4 != t_4, 0)) tn_panic(17, 16894656578, t_4, 4);
v6 = ((int32_t)t_4);
int64_t t_5 = (int64_t)v6;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)v3->len, 0)) tn_panic(1, 16894656579, t_5, v3->len);
tn_str * t_6 = ((tn_str * *)v3->p)[t_5];
v7 = t_6;
int32_t t_7 = v7->len;
int32_t t_8; if (__builtin_expect(__builtin_sub_overflow(v2, v1, &t_8), 0)) tn_panic(217, 16894656580, 0, 0);
uint8_t t_9 = (t_7 == t_8);
if (t_9) {
int32_t t_10 = v7->len;
uint8_t t_11 = f_same_core(v4, v5, ((int64_t)((int64_t)v1)), ((int64_t)(((int64_t)v2) - ((int64_t)v1))), v7, ((int64_t)((int64_t)t_10)));
t_9 = t_11;
}
if (t_9) {
return v7;
}
tn_str * t_12 = tn_slice(v4, v1, (int64_t)v2, 16894656581);
v8 = t_12;
int32_t t_13 = v7->len;
if ((t_13 == 0)) {
int64_t t_14 = (int64_t)v6;
tn_str * t_15 = tn_keep_ks(v8, ks);
if (__builtin_expect((uint64_t)t_14 >= (uint64_t)v3->len, 0)) tn_panic(1, 16894656582, t_14, v3->len);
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
int32_t t_1; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_1), 0)) tn_panic(217, 16894656587, 0, 0);
if ((t_1 > v2)) {
return (-1);
}
v3 = 0;
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(v1, 4, &t_2), 0)) tn_panic(217, 16894656589, 0, 0);
int32_t t_3 = t_2;
int64_t l_4 = v0->len; void *d_4 = (void *)v0->d;
{
for (v4 = v1; v4 < t_3; v4++) { 
int64_t t_5 = (int64_t)v4;
if (__builtin_expect((uint64_t)t_5 >= (uint64_t)l_4, 0)) tn_panic(1, 16894656590, t_5, l_4);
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
int32_t t_10; if (__builtin_expect(__builtin_mul_overflow(v3, 16, &t_10), 0)) tn_panic(217, 16894656600, 0, 0);
int32_t t_11; if (__builtin_expect(__builtin_add_overflow(t_10, v6, &t_11), 0)) tn_panic(217, 16894656600, 0, 0);
v3 = t_11;
}

}

return v3;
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
if (__builtin_expect((int32_t)v1 != v1, 0)) tn_panic(17, 18471714852, v1, 4);
int32_t t_1; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)v1), &t_1), 0)) tn_panic(217, 18471714852, 0, 0);
int32_t t_2; if (__builtin_expect(__builtin_add_overflow(8, t_1, &t_2), 0)) tn_panic(217, 18471714852, 0, 0);
v6 = t_2;
f__set_gpu_list(v0, v6, (((int64_t)((int64_t)v2)) | ((int64_t)((uint64_t)v3 << (32 & 63)))));
int32_t t_3; if (__builtin_expect(__builtin_add_overflow(v6, 1, &t_3), 0)) tn_panic(217, 18471714854, 0, 0);
f__set_gpu_list(v0, t_3, v4);
int32_t t_4; if (__builtin_expect(__builtin_add_overflow(v6, 2, &t_4), 0)) tn_panic(217, 18471714855, 0, 0);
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
if (__builtin_expect((int32_t)t_6 != t_6, 0)) tn_panic(17, 18471714883, t_6, 4);
int32_t t_7; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_6), &t_7), 0)) tn_panic(217, 18471714883, 0, 0);
int32_t t_8; if (__builtin_expect(__builtin_add_overflow(8, t_7, &t_8), 0)) tn_panic(217, 18471714883, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(t_8, 1, &t_9), 0)) tn_panic(217, 18471714883, 0, 0);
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
if (__builtin_expect((int32_t)t_7 != t_7, 0)) tn_panic(17, 18471714915, t_7, 4);
int32_t t_8; if (__builtin_expect(__builtin_mul_overflow(3, ((int32_t)t_7), &t_8), 0)) tn_panic(217, 18471714915, 0, 0);
int32_t t_9; if (__builtin_expect(__builtin_add_overflow(8, t_8, &t_9), 0)) tn_panic(217, 18471714915, 0, 0);
v5 = t_9;
int32_t t_10; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_10), 0)) tn_panic(217, 18471714916, 0, 0);
int64_t t_11 = f__get_gpu_list(v0, t_10);
if ((((t_11 + INT64_C(7)) & INT64_C(-8)) == v3)) {
int32_t t_12; if (__builtin_expect(__builtin_add_overflow(v5, 2, &t_12), 0)) tn_panic(217, 18471714917, 0, 0);
f__set_gpu_list(v0, t_12, v2);
int32_t t_13; if (__builtin_expect(__builtin_add_overflow(v5, 1, &t_13), 0)) tn_panic(217, 18471714918, 0, 0);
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
#if __SIZEOF_POINTER__ == 8
static inline S_collections_Heap__640b85ba_3 * f_heap_int_(void) {
#else
static inline S_collections_Heap__4d16e6a3_3 * f_heap_int_(void) {
#endif
tn_arr * v0;
tn_arr * t_1 = tn_del_arr_new(0, 0, 4, 4623, 99170124006);
v0 = t_1;
#if __SIZEOF_POINTER__ == 8
S_collections_Heap__640b85ba_3 * t_2 = tn_alloc(sizeof(S_collections_Heap__640b85ba_3));
#else
S_collections_Heap__4d16e6a3_3 * t_2 = tn_alloc(sizeof(S_collections_Heap__4d16e6a3_3));
#endif
t_2->f0 = v0;
t_2->f1 = 0;
return t_2;
}
#if __SIZEOF_POINTER__ == 8
static void f_heap_push_int_(S_collections_Heap__640b85ba_3 * v0, int32_t v1) {
#else
static void f_heap_push_int_(S_collections_Heap__4d16e6a3_3 * v0, int32_t v1) {
#endif
tn_side *ks = tn_ks; int64_t ksd = tn_ksd; tn_ks = 0; tn_ksd = 0; (void)ksd;
tn_arr * t_1 = v0->f0;
tn_del_alive(t_1, 0, 99170124028);
if (__builtin_expect(t_1->len == t_1->cap, 0)) tn_grow_in(t_1, 4, ks);
((int32_t *)t_1->p)[t_1->len++] = v1;
tn_arr * t_2 = v0->f0;
int32_t t_3 = t_2->len;
f_sift_up_int_(v0, (t_3 - 1));
}
#if __SIZEOF_POINTER__ == 8
static inline int32_t f_heap_len_int_(S_collections_Heap__640b85ba_3 * v0) {
#else
static inline int32_t f_heap_len_int_(S_collections_Heap__4d16e6a3_3 * v0) {
#endif
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
return t_2;
}
#if __SIZEOF_POINTER__ == 8
static E_9212486c f_heap_pop_int_(S_collections_Heap__640b85ba_3 * v0) {
#else
static E_9212486c f_heap_pop_int_(S_collections_Heap__4d16e6a3_3 * v0) {
#endif
int32_t v1;
int32_t v2;
int32_t v3;
tn_arr * t_1 = v0->f0;
int32_t t_2 = t_1->len;
v1 = t_2;
if ((v1 == 0)) {
return ((E_9212486c){ .tag = 1 });
}
tn_arr * t_3 = v0->f0;
int64_t t_4 = (int64_t)0;
if (__builtin_expect((uint64_t)t_4 >= (uint64_t)t_3->len, 0)) tn_panic(1, 99170124037, t_4, t_3->len);
int32_t t_5 = ((int32_t *)t_3->p)[t_4];
v2 = t_5;
tn_arr * t_6 = v0->f0;
if (__builtin_expect(t_6->len == 0, 0)) tn_panic(4, 99170124038, 0, 0);
int32_t t_7 = ((int32_t *)t_6->p)[--t_6->len];
v3 = t_7;
if ((v1 > 1)) {
f_sift_hole_int_(v0, v3);
}
return ((E_9212486c){ .tag = 0, .v0_0 = v2 });
}
#if __SIZEOF_POINTER__ == 8
static void f_sift_up_int_(S_collections_Heap__640b85ba_3 * v0, int32_t v1) {
#else
static void f_sift_up_int_(S_collections_Heap__4d16e6a3_3 * v0, int32_t v1) {
#endif
tn_arr * v2;
int64_t v3;
int32_t v4;
int64_t v5;
int32_t v6;
int64_t v7;
int32_t v8;
tn_arr * t_1 = v0->f0;
v2 = t_1;
v3 = ((int64_t)v1);
if (__builtin_expect((uint64_t)v3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16290676965, v3, v2->len);
int32_t t_2 = ((int32_t *)v2->p)[v3];
v4 = t_2;
uint8_t t_3 = v0->f1;
if (t_3) {
int64_t l_4 = v2->len; void *d_4 = (void *)v2->p;
for (;;) { 
if (!(v3 > INT64_C(0))) break;
v5 = ((v3 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v5 >= (uint64_t)l_4, 0)) tn_panic(1, 16290676969, v5, l_4);
int32_t t_5 = ((int32_t *)d_4)[v5];
v6 = t_5;
if ((v6 >= v4)) {
break;
}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)l_4, 0)) tn_panic(1, 16290676973, v3, l_4);
((int32_t *)d_4)[v3] = v6;
v3 = v5;
}


} else {
int64_t l_6 = v2->len; void *d_6 = (void *)v2->p;
for (;;) { 
if (!(v3 > INT64_C(0))) break;
v7 = ((v3 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v7 >= (uint64_t)l_6, 0)) tn_panic(1, 16290676979, v7, l_6);
int32_t t_7 = ((int32_t *)d_6)[v7];
v8 = t_7;
if ((v8 <= v4)) {
break;
}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)l_6, 0)) tn_panic(1, 16290676983, v3, l_6);
((int32_t *)d_6)[v3] = v8;
v3 = v7;
}


}
if (__builtin_expect((uint64_t)v3 >= (uint64_t)v2->len, 0)) tn_panic(1, 16290676987, v3, v2->len);
((int32_t *)v2->p)[v3] = v4;
}
#if __SIZEOF_POINTER__ == 8
static void f_sift_hole_int_(S_collections_Heap__640b85ba_3 * v0, int32_t v1) {
#else
static void f_sift_hole_int_(S_collections_Heap__4d16e6a3_3 * v0, int32_t v1) {
#endif
tn_arr * v2;
int64_t v3;
int64_t v4;
int64_t v5;
int32_t v6;
int32_t v7;
int64_t v8;
int32_t v9;
int64_t v10;
int32_t v11;
int32_t v12;
int64_t v13;
int32_t v14;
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
if (__builtin_expect((uint64_t)v5 >= (uint64_t)l_4, 0)) tn_panic(1, 16290677051, v5, l_4);
int32_t t_5 = ((int32_t *)d_4)[v5];
v6 = t_5;
if (((v5 + INT64_C(1)) < v3)) {
int64_t t_6 = (v5 + INT64_C(1));
if (__builtin_expect((uint64_t)t_6 >= (uint64_t)l_4, 0)) tn_panic(1, 16290677053, t_6, l_4);
int32_t t_7 = ((int32_t *)d_4)[t_6];
v7 = t_7;
if ((v7 > v6)) {
v5 = (v5 + INT64_C(1));
v6 = v7;
}
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_4, 0)) tn_panic(1, 16290677059, v4, l_4);
((int32_t *)d_4)[v4] = v6;
v4 = v5;
}


int64_t l_8 = v2->len; void *d_8 = (void *)v2->p;
for (;;) { 
if (!(v4 > INT64_C(0))) break;
v8 = ((v4 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v8 >= (uint64_t)l_8, 0)) tn_panic(1, 16290677064, v8, l_8);
int32_t t_9 = ((int32_t *)d_8)[v8];
v9 = t_9;
if ((v9 >= v1)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_8, 0)) tn_panic(1, 16290677068, v4, l_8);
((int32_t *)d_8)[v4] = v9;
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
if (__builtin_expect((uint64_t)v10 >= (uint64_t)l_10, 0)) tn_panic(1, 16290677077, v10, l_10);
int32_t t_11 = ((int32_t *)d_10)[v10];
v11 = t_11;
if (((v10 + INT64_C(1)) < v3)) {
int64_t t_12 = (v10 + INT64_C(1));
if (__builtin_expect((uint64_t)t_12 >= (uint64_t)l_10, 0)) tn_panic(1, 16290677079, t_12, l_10);
int32_t t_13 = ((int32_t *)d_10)[t_12];
v12 = t_13;
if ((v12 < v11)) {
v10 = (v10 + INT64_C(1));
v11 = v12;
}
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_10, 0)) tn_panic(1, 16290677085, v4, l_10);
((int32_t *)d_10)[v4] = v11;
v4 = v10;
}


int64_t l_14 = v2->len; void *d_14 = (void *)v2->p;
for (;;) { 
if (!(v4 > INT64_C(0))) break;
v13 = ((v4 - INT64_C(1)) >> (1 & 63));
if (__builtin_expect((uint64_t)v13 >= (uint64_t)l_14, 0)) tn_panic(1, 16290677090, v13, l_14);
int32_t t_15 = ((int32_t *)d_14)[v13];
v14 = t_15;
if ((v14 <= v1)) {
break;
}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)l_14, 0)) tn_panic(1, 16290677094, v4, l_14);
((int32_t *)d_14)[v4] = v14;
v4 = v13;
}


}
if (__builtin_expect((uint64_t)v4 >= (uint64_t)v2->len, 0)) tn_panic(1, 16290677098, v4, v2->len);
((int32_t *)v2->p)[v4] = v1;
}
static inline int32_t f_run_step_graph_lambda_post_draw(void * v0, int32_t v1) {
tn_arr * t_1 = *(tn_arr * *)((char *)v0 + 8);
int64_t t_2 = (int64_t)v1;
if (__builtin_expect((uint64_t)t_2 >= (uint64_t)t_1->len, 0)) tn_panic(1, 37547409558, t_2, t_1->len);
int32_t t_3 = ((int32_t *)t_1->p)[t_2];
return t_3;
}
static inline uint8_t f_run_step_graph_lambda_post_draw_n(void * v0, int32_t v1, tn_arr * v2) {
S_post_draw_Drawing * t_1 = *(S_post_draw_Drawing * *)((char *)v0 + 8);
#if __SIZEOF_POINTER__ == 8
S_post_draw_StepGraph * t_2 = *(S_post_draw_StepGraph * *)((char *)v0 + 16);
tn_arr * t_3 = *(tn_arr * *)((char *)v0 + 24);
tn_arr * t_4 = *(tn_arr * *)((char *)v0 + 32);
tn_arr * t_5 = *(tn_arr * *)((char *)v0 + 40);
int32_t t_6 = *(int32_t *)((char *)v0 + 48);
#else
S_post_draw_StepGraph * t_2 = *(S_post_draw_StepGraph * *)((char *)v0 + 12);
tn_arr * t_3 = *(tn_arr * *)((char *)v0 + 16);
tn_arr * t_4 = *(tn_arr * *)((char *)v0 + 20);
tn_arr * t_5 = *(tn_arr * *)((char *)v0 + 24);
int32_t t_6 = *(int32_t *)((char *)v0 + 28);
#endif
uint8_t t_7 = f__graph_step(t_1, t_2, t_3, t_4, t_5, t_6, v1, v2);
return t_7;
}
typedef struct DrawnWith { int64_t owner; int32_t triangle; int32_t passes; bool hdr; } DrawnWith; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(DrawnWith) == 24);
FL_STATIC_ASSERT(FL_ALIGNOF(DrawnWith) == 8);
FL_STATIC_ASSERT(offsetof(DrawnWith, owner) == 0);
FL_STATIC_ASSERT(offsetof(DrawnWith, triangle) == 8);
FL_STATIC_ASSERT(offsetof(DrawnWith, passes) == 12);
FL_STATIC_ASSERT(offsetof(DrawnWith, hdr) == 16);
typedef struct Picture { int32_t texture; int32_t width; int32_t height; } Picture; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(Picture) == 12);
FL_STATIC_ASSERT(FL_ALIGNOF(Picture) == 4);
FL_STATIC_ASSERT(offsetof(Picture, texture) == 0);
FL_STATIC_ASSERT(offsetof(Picture, width) == 4);
FL_STATIC_ASSERT(offsetof(Picture, height) == 8);
typedef struct CompositorEnd { int32_t texture; int32_t width; int32_t height; int32_t fault; int32_t missing; } CompositorEnd; /* fields: largest first, as Fledge keeps them */
FL_STATIC_ASSERT(sizeof(CompositorEnd) == 20);
FL_STATIC_ASSERT(FL_ALIGNOF(CompositorEnd) == 4);
FL_STATIC_ASSERT(offsetof(CompositorEnd, texture) == 0);
FL_STATIC_ASSERT(offsetof(CompositorEnd, width) == 4);
FL_STATIC_ASSERT(offsetof(CompositorEnd, height) == 8);
FL_STATIC_ASSERT(offsetof(CompositorEnd, fault) == 12);
FL_STATIC_ASSERT(offsetof(CompositorEnd, missing) == 16);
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
#ifndef FL_TYPE_fl_fn_int__bool
#define FL_TYPE_fl_fn_int__bool
typedef struct { bool (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__bool;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__bool) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int__int
#define FL_TYPE_fl_fn_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t); void *ctx; } fl_fn_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int__int) == FL_ALIGNOF(void *));
#endif
#ifndef FL_TYPE_fl_fn_int_int__int
#define FL_TYPE_fl_fn_int_int__int
typedef struct { int32_t (*fn)(void *ctx, int32_t, int32_t); void *ctx; } fl_fn_int_int__int;
FL_STATIC_ASSERT(FL_ALIGNOF(fl_fn_int_int__int) == FL_ALIGNOF(void *));
#endif
void nemi_fdg_store_collect(void *door, fl_arr_long rows, int64_t done);
void nemi_fdg_store_release(void *door, fl_arr_long rows, bool all);
int64_t nemi_fdg_store_size(void *door, fl_arr_long rows, int32_t width, int32_t height, bool make);
int32_t nemi_fdg_store_retire_others(void *door, fl_arr_long rows, fl_arr_int sizes);
int32_t nemi_fdg_store_target(void *door, fl_arr_long rows, int64_t owner, int32_t role, int32_t width, int32_t height, int32_t format, bool smooth, fl_str label);
int32_t nemi_fdg_store_depth(void *door, fl_arr_long rows, int64_t owner, int32_t width, int32_t height, bool scratch);
bool nemi_fdg_store_storage(void *door, fl_arr_long rows, int64_t owner);
bool nemi_fdg_store_other_scene(void *door, fl_arr_long rows, int32_t width, int32_t height, int32_t format, int32_t other);
void nemi_fdg_store_drop_others(void *door, fl_arr_long rows);
void nemi_fdg_store_waiting(void *door, fl_arr_long rows, fl_arr_long a2);
void nemi_fdg_store_memory(void *door, fl_arr_long rows, fl_arr_long views, fl_arr_long owned, fl_arr_long view_out, fl_arr_long a5);
int32_t nemi_fdg_post_pass(void *door, fl_arr_long rows, DrawnWith w, Picture to, int32_t pipeline, fl_arr_f32 numbers, fl_arr_int textures);
fl_str nemi_fdg_post_run_steps(void *door, fl_arr_long rows, fl_arr_int pipelines, DrawnWith w, Picture source, fl_arr_int steps, fl_arr_f32 numbers, int32_t result, int32_t way, fl_arr_int drawn);
int32_t nemi_fdg_compositor_program(int32_t does);
static inline S_passes_DrawnWith fl_in_DrawnWith(DrawnWith v) { S_passes_DrawnWith r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(DrawnWith) == sizeof(S_passes_DrawnWith));
static inline S_post_draw_Picture fl_in_Picture(Picture v) { S_post_draw_Picture r; memcpy(&r, &v, sizeof r); return r; }
FL_STATIC_ASSERT(sizeof(Picture) == sizeof(S_post_draw_Picture));
static inline CompositorEnd fl_out_CompositorEnd(S_post_compositor_CompositorEnd v) { CompositorEnd r; memcpy(&r, &v, sizeof r); return r; }
static uint8_t fl_tramp_5159a156(void *self, int32_t b0) {
	bool r = ((bool (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (uint8_t)((r) != 0);
}
static int32_t fl_tramp_d487c60e(void *self, int32_t b0) {
	int32_t r = ((int32_t (*)(void *, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0));
	return (int32_t)(r);
}
static int32_t fl_tramp_7e75f311(void *self, int32_t b0, int32_t b1) {
	int32_t r = ((int32_t (*)(void *, int32_t, int32_t))((void **)self)[1])(((void **)self)[2], (int32_t)(b0), (int32_t)(b1));
	return (int32_t)(r);
}
__attribute__((visibility("default"))) void nemi_fdg_store_wait(void *fl_a0, fl_arr_long fl_a1, int32_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q2 = (int32_t)(fl_a2);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_store_wait(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_store_collect(void *fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_store_collect(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_store_release(void *fl_a0, fl_arr_long fl_a1, bool fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		uint8_t q2 = (uint8_t)((fl_a2) != 0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_store_release(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int64_t nemi_fdg_store_size(void *fl_a0, fl_arr_long fl_a1, int32_t fl_a2, int32_t fl_a3, bool fl_a4) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		uint8_t q4 = (uint8_t)((fl_a4) != 0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int64_t x = f_store_size(q0, q1, q2, q3, q4);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_store_retire_others(void *fl_a0, fl_arr_long fl_a1, fl_arr_int fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		int32_t x = f_store_retire_others(q0, q1, q2);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_store_target(void *fl_a0, fl_arr_long fl_a1, int64_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5, int32_t fl_a6, bool fl_a7, fl_str fl_a8) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q2 = (int64_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		int32_t q6 = (int32_t)(fl_a6);
		uint8_t q7 = (uint8_t)((fl_a7) != 0);
		tn_str * q8 = tn_lib_str((fl_a8).ptr, (fl_a8).len);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int32_t x = f_store_target(q0, q1, q2, q3, q4, q5, q6, q7, q8);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_store_depth(void *fl_a0, fl_arr_long fl_a1, int64_t fl_a2, int32_t fl_a3, int32_t fl_a4, bool fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q2 = (int64_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		uint8_t q5 = (uint8_t)((fl_a5) != 0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		int32_t x = f_store_depth(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) bool nemi_fdg_store_storage(void *fl_a0, fl_arr_long fl_a1, int64_t fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int64_t q2 = (int64_t)(fl_a2);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		uint8_t x = f_store_storage(q0, q1, q2);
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
__attribute__((visibility("default"))) bool nemi_fdg_store_other_scene(void *fl_a0, fl_arr_long fl_a1, int32_t fl_a2, int32_t fl_a3, int32_t fl_a4, int32_t fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int32_t q2 = (int32_t)(fl_a2);
		int32_t q3 = (int32_t)(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int32_t q5 = (int32_t)(fl_a5);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		uint8_t x = f_store_other_scene(q0, q1, q2, q3, q4, q5);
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
__attribute__((visibility("default"))) void nemi_fdg_store_drop_others(void *fl_a0, fl_arr_long fl_a1) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		f_store_drop_others(q0, q1);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_store_waiting(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int room = tn_lib_room(2);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		f_store_waiting(q0, q1, q2);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) void nemi_fdg_store_memory(void *fl_a0, fl_arr_long fl_a1, fl_arr_long fl_a2, fl_arr_long fl_a3, fl_arr_long fl_a4, fl_arr_long fl_a5) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		int room = tn_lib_room(5);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int64_t));
		tn_arr * q3 = tn_lib_view_in(&room, (fl_a3).ptr, (fl_a3).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int64_t));
		f_store_memory(q0, q1, q2, q3, q4, q5);
		tn_lib_ok();
		tn_lib_leave_num(&fr);
	} else tn_lib_failed(&fr);
}
__attribute__((visibility("default"))) int32_t nemi_fdg_post_pass(void *fl_a0, fl_arr_long fl_a1, DrawnWith fl_a2, Picture fl_a3, int32_t fl_a4, fl_arr_f32 fl_a5, fl_arr_int fl_a6) {
	tn_lib_frame fr;
	tn_lib_enter_num(&fr);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_passes_DrawnWith q2 = fl_in_DrawnWith(fl_a2);
		S_post_draw_Picture q3 = fl_in_Picture(fl_a3);
		int32_t q4 = (int32_t)(fl_a4);
		int room = tn_lib_room(3);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		int32_t x = f_post_pass(q0, q1, q2, q3, q4, q5, q6);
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
__attribute__((visibility("default"))) fl_str nemi_fdg_post_run_steps(void *fl_a0, fl_arr_long fl_a1, fl_arr_int fl_a2, DrawnWith fl_a3, Picture fl_a4, fl_arr_int fl_a5, fl_arr_f32 fl_a6, int32_t fl_a7, int32_t fl_a8, fl_arr_int fl_a9) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_passes_DrawnWith q3 = fl_in_DrawnWith(fl_a3);
		S_post_draw_Picture q4 = fl_in_Picture(fl_a4);
		int32_t q7 = (int32_t)(fl_a7);
		int32_t q8 = (int32_t)(fl_a8);
		int room = tn_lib_room(5);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q2 = tn_lib_view_in(&room, (fl_a2).ptr, (fl_a2).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(int32_t));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(float));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		tn_str * x = f_post_run_steps(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9);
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
__attribute__((visibility("default"))) int32_t nemi_fdg_compositor_read(fl_str fl_a0, fl_arr_f32 fl_a1, fl_fn_int__bool fl_a2, fl_arr_int *fl_out) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		tn_str * q0 = tn_lib_str((fl_a0).ptr, (fl_a0).len);
		void * q2 = tn_lib_closure((void *)fl_tramp_5159a156, (void *)(fl_a2).fn, (fl_a2).ctx);
		tn_arr * q1 = tn_lib_view((fl_a1).ptr, (fl_a1).len, sizeof(float));
		int32_t r;
		tn_enum * x = f_compositor_read(q0, q1, q2);
		tn_lib_ok();
#if __SIZEOF_POINTER__ == 8
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_int){ (int32_t *)(((V_caa9cd69_11 *)x)->f0)->p, (((V_caa9cd69_11 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_93a359bc_12 *)x)->f0)->d, (((V_93a359bc_12 *)x)->f0)->len, -1); r = 1; }
#else
		if (((tn_enum *)x)->tag == 0) { if (fl_out) *fl_out = (fl_arr_int){ (int32_t *)(((V_9cbc26ad_11 *)x)->f0)->p, (((V_9cbc26ad_11 *)x)->f0)->len }; r = 0; }
		else { tn_lib_fail((((V_ea9277c9_12 *)x)->f0)->d, (((V_ea9277c9_12 *)x)->f0)->len, -1); r = 1; }
#endif
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	int32_t r;
	r = 101;
	return r;
}
__attribute__((visibility("default"))) CompositorEnd nemi_fdg_compositor_run(void *fl_a0, fl_arr_long fl_a1, DrawnWith fl_a2, Picture fl_a3, fl_arr_int fl_a4, fl_arr_f32 fl_a5, fl_arr_int fl_a6, float fl_a7, float fl_a8, fl_arr_int fl_a9, fl_fn_int__int fl_a10, fl_fn_int_int__int fl_a11) {
	tn_lib_frame fr;
	tn_lib_enter(&fr, 1);
	if (!sigsetjmp(fr.j, 0)) {
		tn_lib_globals_ready();
		void * q0 = (void *)(fl_a0);
		S_passes_DrawnWith q2 = fl_in_DrawnWith(fl_a2);
		S_post_draw_Picture q3 = fl_in_Picture(fl_a3);
		float q7 = (float)(fl_a7);
		float q8 = (float)(fl_a8);
		void * q10 = tn_lib_closure((void *)fl_tramp_d487c60e, (void *)(fl_a10).fn, (fl_a10).ctx);
		void * q11 = tn_lib_closure((void *)fl_tramp_7e75f311, (void *)(fl_a11).fn, (fl_a11).ctx);
		int room = tn_lib_room(5);
		tn_arr * q1 = tn_lib_view_in(&room, (fl_a1).ptr, (fl_a1).len, sizeof(int64_t));
		tn_arr * q4 = tn_lib_view_in(&room, (fl_a4).ptr, (fl_a4).len, sizeof(int32_t));
		tn_arr * q5 = tn_lib_view_in(&room, (fl_a5).ptr, (fl_a5).len, sizeof(float));
		tn_arr * q6 = tn_lib_view_in(&room, (fl_a6).ptr, (fl_a6).len, sizeof(int32_t));
		tn_arr * q9 = tn_lib_view_in(&room, (fl_a9).ptr, (fl_a9).len, sizeof(int32_t));
		S_post_compositor_CompositorEnd x = f_compositor_run(q0, q1, q2, q3, q4, q5, q6, q7, q8, q9, q10, q11);
		tn_lib_ok();
		CompositorEnd r = fl_out_CompositorEnd(x);
		tn_lib_leave(&fr);
		return r;
	}
	tn_lib_failed(&fr);
	CompositorEnd r;
	memset(&r, 0, sizeof r);
	return r;
}
__attribute__((visibility("default"))) int32_t nemi_fdg_compositor_program(int32_t fl_a0) {
	tn_lib_ok();
	int32_t x = f_compositor_program((int32_t)(fl_a0));
	return (int32_t)(x);
}
